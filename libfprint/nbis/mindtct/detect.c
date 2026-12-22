






























































#include <stdio.h>
#include <lfs.h>
#include <mytime.h>
#include <log.h>



































































int lfs_detect_minutiae_V2(MINUTIAE **ominutiae,
                        int **odmap, int **olcmap, int **olfmap, int **ohcmap,
                        int *omw, int *omh,
                        unsigned char **obdata, int *obw, int *obh,
                        unsigned char *idata, const int iw, const int ih,
                        const LFSPARMS *lfsparms)
{
   unsigned char *pdata, *bdata;
   int pw, ph, bw, bh;
   DIR2RAD *dir2rad;
   DFTWAVES *dftwaves;
   ROTGRIDS *dftgrids;
   ROTGRIDS *dirbingrids;
   int *direction_map, *low_contrast_map, *low_flow_map, *high_curve_map;
   int mw, mh;
   int ret, maxpad;
   MINUTIAE *minutiae;

   set_timer(total_timer);






   if((ret = open_logfile()))

      return(ret);



   maxpad = get_max_padding_V2(lfsparms->windowsize, lfsparms->windowoffset,
                          lfsparms->dirbin_grid_w, lfsparms->dirbin_grid_h);



   if((ret = init_dir2rad(&dir2rad, lfsparms->num_directions))){

      return(ret);
   }



   if((ret = init_dftwaves(&dftwaves, g_dft_coefs, lfsparms->num_dft_waves,
                        lfsparms->windowsize))){

      free_dir2rad(dir2rad);
      return(ret);
   }



   if((ret = init_rotgrids(&dftgrids, iw, ih, maxpad,
                        lfsparms->start_dir_angle, lfsparms->num_directions,
                        lfsparms->windowsize, lfsparms->windowsize,
                        RELATIVE2ORIGIN))){

      free_dir2rad(dir2rad);
      free_dftwaves(dftwaves);
      return(ret);
   }


   if(maxpad > 0){
      if((ret = pad_uchar_image(&pdata, &pw, &ph, idata, iw, ih,
                             maxpad, lfsparms->pad_value))){

         free_dir2rad(dir2rad);
         free_dftwaves(dftwaves);
         free_rotgrids(dftgrids);
         return(ret);
      }
   }
   else{

      pdata = (unsigned char *)g_malloc(iw * ih);
      memcpy(pdata, idata, iw*ih);
      pw = iw;
      ph = ih;
   }







   bits_8to6(pdata, pw, ph);

   print2log("\nINITIALIZATION AND PADDING DONE\n");




   set_timer(imap_timer);


   if((ret = gen_image_maps(&direction_map, &low_contrast_map,
                    &low_flow_map, &high_curve_map, &mw, &mh,
                    pdata, pw, ph, dir2rad, dftwaves, dftgrids, lfsparms))){

      free_dir2rad(dir2rad);
      free_dftwaves(dftwaves);
      free_rotgrids(dftgrids);
      g_free(pdata);
      return(ret);
   }

   free_dir2rad(dir2rad);
   free_dftwaves(dftwaves);
   free_rotgrids(dftgrids);

   print2log("\nMAPS DONE\n");

   time_accum(imap_timer, imap_time);




   set_timer(bin_timer);



   if((ret = init_rotgrids(&dirbingrids, iw, ih, maxpad,
                        lfsparms->start_dir_angle, lfsparms->num_directions,
                        lfsparms->dirbin_grid_w, lfsparms->dirbin_grid_h,
                        RELATIVE2CENTER))){

      g_free(pdata);
      g_free(direction_map);
      g_free(low_contrast_map);
      g_free(low_flow_map);
      g_free(high_curve_map);
      return(ret);
   }


   if((ret = binarize_V2(&bdata, &bw, &bh,
                      pdata, pw, ph, direction_map, mw, mh,
                      dirbingrids, lfsparms))){

      g_free(pdata);
      g_free(direction_map);
      g_free(low_contrast_map);
      g_free(low_flow_map);
      g_free(high_curve_map);
      free_rotgrids(dirbingrids);
      return(ret);
   }


   free_rotgrids(dirbingrids);



   if((iw != bw) || (ih != bh)){

      g_free(pdata);
      g_free(direction_map);
      g_free(low_contrast_map);
      g_free(low_flow_map);
      g_free(high_curve_map);
      g_free(bdata);
      fprintf(stderr, "ERROR : lfs_detect_minutiae_V2 :");
      fprintf(stderr,"binary image has bad dimensions : %d, %d\n",
              bw, bh);
      return(-581);
   }

   print2log("\nBINARIZATION DONE\n");

   time_accum(bin_timer, bin_time);




   set_timer(minutia_timer);



   gray2bin(1, 1, 0, bdata, iw, ih);


   if((ret = alloc_minutiae(&minutiae, MAX_MINUTIAE))){
      return(ret);
   }


   if((ret = detect_minutiae_V2(minutiae, bdata, iw, ih,
                             direction_map, low_flow_map, high_curve_map,
                             mw, mh, lfsparms))){

      g_free(pdata);
      g_free(direction_map);
      g_free(low_contrast_map);
      g_free(low_flow_map);
      g_free(high_curve_map);
      g_free(bdata);
      return(ret);
   }

   time_accum(minutia_timer, minutia_time);

   set_timer(rm_minutia_timer);

   if((ret = remove_false_minutia_V2(minutiae, bdata, iw, ih,
                       direction_map, low_flow_map, high_curve_map, mw, mh,
                       lfsparms))){

      g_free(pdata);
      g_free(direction_map);
      g_free(low_contrast_map);
      g_free(low_flow_map);
      g_free(high_curve_map);
      g_free(bdata);
      free_minutiae(minutiae);
      return(ret);
   }

   print2log("\nMINUTIA DETECTION DONE\n");

   time_accum(rm_minutia_timer, rm_minutia_time);




   set_timer(ridge_count_timer);

   if((ret = count_minutiae_ridges(minutiae, bdata, iw, ih, lfsparms))){

      g_free(pdata);
      g_free(direction_map);
      g_free(low_contrast_map);
      g_free(low_flow_map);
      g_free(high_curve_map);
      free_minutiae(minutiae);
      return(ret);
   }


   print2log("\nNEIGHBOR RIDGE COUNT DONE\n");

   time_accum(ridge_count_timer, ridge_count_time);







   gray2bin(1, 255, 0, bdata, iw, ih);


   g_free(pdata);


   *odmap = direction_map;
   *olcmap = low_contrast_map;
   *olfmap = low_flow_map;
   *ohcmap = high_curve_map;
   *omw = mw;
   *omh = mh;
   *obdata = bdata;
   *obw = bw;
   *obh = bh;
   *ominutiae = minutiae;

   time_accum(total_timer, total_time);






   print_time(stderr, "TIMER: MAPS time   = %f (secs)\n", imap_time);

   print_time(stderr, "TIMER: Binarization time   = %f (secs)\n", bin_time);

   print_time(stderr, "TIMER: Minutia Detection time   = %f (secs)\n",
              minutia_time);

   print_time(stderr, "TIMER: Minutia Removal time   = %f (secs)\n",
              rm_minutia_time);

   print_time(stderr, "TIMER: Neighbor Ridge Counting time   = %f (secs)\n",
              ridge_count_time);

   print_time(stderr, "TIMER: Total time   = %f (secs)\n", total_time);


   if((ret = close_logfile()))
      return(ret);

   return(0);
}

