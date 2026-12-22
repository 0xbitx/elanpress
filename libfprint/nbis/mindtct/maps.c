
























































































#include <stdio.h>
#include <lfs.h>
#include <morph.h>
#include <log.h>
































int gen_image_maps(int **odmap, int **olcmap, int **olfmap, int **ohcmap,
              int *omw, int *omh,
              unsigned char *pdata, const int pw, const int ph,
              const DIR2RAD *dir2rad, const DFTWAVES *dftwaves,
              const ROTGRIDS *dftgrids, const LFSPARMS *lfsparms)
{
   int *direction_map, *low_contrast_map, *low_flow_map, *high_curve_map;
   int mw, mh, iw, ih;
   int *blkoffs;
   int ret;



   if(dftgrids->grid_w != dftgrids->grid_h){
      fprintf(stderr,
              "ERROR : gen_image_maps : DFT grids must be square\n");
      return(-540);
   }

   iw = pw - (dftgrids->pad<<1);
   ih = ph - (dftgrids->pad<<1);
   if((ret = block_offsets(&blkoffs, &mw, &mh, iw, ih,
                        dftgrids->pad, lfsparms->blocksize))){
      return(ret);
   }


   if((ret = gen_initial_maps(&direction_map, &low_contrast_map,
                              &low_flow_map, blkoffs, mw, mh,
                              pdata, pw, ph, dftwaves, dftgrids, lfsparms))){

      g_free(blkoffs);
      return(ret);
   }

   if((ret = morph_TF_map(low_flow_map, mw, mh, lfsparms))){
      g_free(direction_map);
      g_free(low_contrast_map);
      g_free(low_flow_map);
      return(ret);
   }


   remove_incon_dirs(direction_map, mw, mh, dir2rad, lfsparms);



   smooth_direction_map(direction_map, low_contrast_map, mw, mh,
                           dir2rad, lfsparms);


   if((ret = interpolate_direction_map(direction_map, low_contrast_map,
                                       mw, mh, lfsparms))){
      g_free(direction_map);
      g_free(low_contrast_map);
      g_free(low_flow_map);
      return(ret);
   }





   remove_incon_dirs(direction_map, mw, mh, dir2rad, lfsparms);


   smooth_direction_map(direction_map, low_contrast_map, mw, mh,
                           dir2rad, lfsparms);


   set_margin_blocks(direction_map, mw, mh, INVALID_DIR);


   if((ret = gen_high_curve_map(&high_curve_map, direction_map, mw, mh,
                                lfsparms))){
      g_free(direction_map);
      g_free(low_contrast_map);
      g_free(low_flow_map);
      return(ret);
   }


   g_free(blkoffs);

   *odmap = direction_map;
   *olcmap = low_contrast_map;
   *olfmap = low_flow_map;
   *ohcmap = high_curve_map;
   *omw = mw;
   *omh = mh;
   return(0);
}






































int gen_initial_maps(int **odmap, int **olcmap, int **olfmap,
                int *blkoffs, const int mw, const int mh,
                unsigned char *pdata, const int pw, const int ph,
                const DFTWAVES *dftwaves, const  ROTGRIDS *dftgrids,
                const LFSPARMS *lfsparms)
{
   int *direction_map, *low_contrast_map, *low_flow_map;
   int bi, bsize, blkdir;
   int *wis, *powmax_dirs;
   double **powers, *powmaxs, *pownorms;
   int nstats;
   int ret;
   int dft_offset;
   int xminlimit, xmaxlimit, yminlimit, ymaxlimit;
   int win_x, win_y, low_contrast_offset;

   print2log("INITIAL MAP\n");


   ASSERT_INT_MUL(mw, mh);
   bsize = mw * mh;


   direction_map = (int *)g_malloc(bsize * sizeof(int));

   memset(direction_map, INVALID_DIR, bsize * sizeof(int));


   low_contrast_map = (int *)g_malloc(bsize * sizeof(int));

   memset(low_contrast_map, 0, bsize * sizeof(int));


   low_flow_map = (int *)g_malloc(bsize * sizeof(int));

   memset(low_flow_map, 0, bsize * sizeof(int));


   if((ret = alloc_dir_powers(&powers, dftwaves->nwaves, dftgrids->ngrids))){

      g_free(direction_map);
      g_free(low_contrast_map);
      g_free(low_flow_map);
      return(ret);
   }




   nstats = dftwaves->nwaves - 1;
   if((ret = alloc_power_stats(&wis, &powmaxs, &powmax_dirs,
                            &pownorms, nstats))){

      g_free(direction_map);
      g_free(low_contrast_map);
      g_free(low_flow_map);
      free_dir_powers(powers, dftwaves->nwaves);
      return(ret);
   }



   xminlimit = dftgrids->pad;
   yminlimit = dftgrids->pad;
   xmaxlimit = pw - dftgrids->pad - lfsparms->windowsize - 1;
   ymaxlimit = ph - dftgrids->pad - lfsparms->windowsize - 1;


   for(bi = 0; bi < bsize; bi++){


      dft_offset = blkoffs[bi] - (lfsparms->windowoffset * pw) -
                      lfsparms->windowoffset;


      win_x = dft_offset % pw;
      win_y = (int)(dft_offset / pw);



      win_x = max(xminlimit, win_x);
      win_x = min(xmaxlimit, win_x);
      win_y = max(yminlimit, win_y);
      win_y = min(ymaxlimit, win_y);
      low_contrast_offset = (win_y * pw) + win_x;

      print2log("   BLOCK %2d (%2d, %2d) ", bi, bi%mw, bi/mw);


      if((ret = low_contrast_block(low_contrast_offset, lfsparms->windowsize,
                                  pdata, pw, ph, lfsparms))){

         if(ret < 0){
            g_free(direction_map);
            g_free(low_contrast_map);
            g_free(low_flow_map);
            free_dir_powers(powers, dftwaves->nwaves);
            g_free(wis);
            g_free(powmaxs);
            g_free(powmax_dirs);
            g_free(pownorms);
            return(ret);
         }


         print2log("LOW CONTRAST\n");
         low_contrast_map[bi] = TRUE;

      }

      else {
         print2log("\n");


         if((ret = dft_dir_powers(powers, pdata, low_contrast_offset, pw, ph,
                               dftwaves, dftgrids))){

            g_free(direction_map);
            g_free(low_contrast_map);
            g_free(low_flow_map);
            free_dir_powers(powers, dftwaves->nwaves);
            g_free(wis);
            g_free(powmaxs);
            g_free(powmax_dirs);
            g_free(pownorms);
            return(ret);
         }




         if((ret = dft_power_stats(wis, powmaxs, powmax_dirs, pownorms, powers,
                                1, dftwaves->nwaves, dftgrids->ngrids))){

            g_free(direction_map);
            g_free(low_contrast_map);
            g_free(low_flow_map);
            free_dir_powers(powers, dftwaves->nwaves);
            g_free(wis);
            g_free(powmaxs);
            g_free(powmax_dirs);
            g_free(pownorms);
            return(ret);
         }

#ifdef LOG_REPORT
         {  int _w;
            fprintf(logfp, "      Power\n");
            for(_w = 0; _w < nstats; _w++){

               fprintf(logfp, "         wis[%d] %d %12.3f %2d %9.3f %12.3f\n",
                    _w, wis[_w]+1,
                    powmaxs[wis[_w]], powmax_dirs[wis[_w]], pownorms[wis[_w]],
                    powers[0][powmax_dirs[wis[_w]]]);
            }
         }
#endif


         blkdir = primary_dir_test(powers, wis, powmaxs, powmax_dirs,
                                  pownorms, nstats, lfsparms);

         if(blkdir != INVALID_DIR)
            direction_map[bi] = blkdir;
         else{

            blkdir = secondary_fork_test(powers, wis, powmaxs, powmax_dirs,
                                  pownorms, nstats, lfsparms);
            if(blkdir != INVALID_DIR)
               direction_map[bi] = blkdir;

            else

               low_flow_map[bi] = TRUE;
         }

      }
   }


   free_dir_powers(powers, dftwaves->nwaves);
   g_free(wis);
   g_free(powmaxs);
   g_free(powmax_dirs);
   g_free(pownorms);

   *odmap = direction_map;
   *olcmap = low_contrast_map;
   *olfmap = low_flow_map;
   return(0);
}


























int interpolate_direction_map(int *direction_map, int *low_contrast_map,
                      const int mw, const int mh, const LFSPARMS *lfsparms)
{
   int x, y, new_dir;
   int n_dir, e_dir, s_dir, w_dir;
   int n_dist = 0, e_dist = 0, s_dist = 0, w_dist = 0, total_dist;
   int n_found, e_found, s_found, w_found, total_found;
   int n_delta = 0, e_delta = 0, s_delta = 0, w_delta = 0, total_delta;
   int nbr_x, nbr_y;
   int *omap, *dptr, *cptr, *optr;
   double avr_dir;

   print2log("INTERPOLATE DIRECTION MAP\n");


   ASSERT_SIZE_MUL(mw, mh);
   ASSERT_SIZE_MUL(mw * mh, sizeof(int));
   omap = (int *)g_malloc(mw * mh * sizeof(int));


   dptr = direction_map;
   cptr = low_contrast_map;
   optr = omap;


   for(y = 0; y < mh; y++){
      for(x = 0; x < mw; x++){


         if((!*cptr) && (*dptr == INVALID_DIR)){


            total_found = 0;
            total_dist = 0;


            if((n_found = find_valid_block(&n_dir, &nbr_x, &nbr_y,
                                            direction_map, low_contrast_map,
                                            x, y, mw, mh, 0, -1)) == FOUND){

               n_dist = y - nbr_y;

               total_dist += n_dist;

               total_found++;
            }


            if((e_found = find_valid_block(&e_dir, &nbr_x, &nbr_y,
                                            direction_map, low_contrast_map,
                                            x, y, mw, mh, 1, 0)) == FOUND){

               e_dist = nbr_x - x;

               total_dist += e_dist;

               total_found++;
            }


            if((s_found = find_valid_block(&s_dir, &nbr_x, &nbr_y,
                                            direction_map, low_contrast_map,
                                            x, y, mw, mh, 0, 1)) == FOUND){

               s_dist = nbr_y - y;

               total_dist += s_dist;

               total_found++;
            }


            if((w_found = find_valid_block(&w_dir, &nbr_x, &nbr_y,
                                            direction_map, low_contrast_map,
                                            x, y, mw, mh, -1, 0)) == FOUND){

               w_dist = x - nbr_x;

               total_dist += w_dist;

               total_found++;
            }


            if(total_found >= lfsparms->min_interpolate_nbrs){



               total_delta = 0.0;

               if(n_found){
                  n_delta = total_dist - n_dist;
                  total_delta += n_delta;
               }

               if(e_found){
                  e_delta = total_dist - e_dist;
                  total_delta += e_delta;
               }

               if(s_found){
                  s_delta = total_dist - s_dist;
                  total_delta += s_delta;
               }

               if(w_found){
                  w_delta = total_dist - w_dist;
                  total_delta += w_delta;
               }

               avr_dir = 0.0;

               if(n_found){
                  avr_dir += (n_dir*(n_delta/(double)total_delta));
               }
               if(e_found){
                  avr_dir += (e_dir*(e_delta/(double)total_delta));
               }
               if(s_found){
                  avr_dir += (s_dir*(s_delta/(double)total_delta));
               }
               if(w_found){
                  avr_dir += (w_dir*(w_delta/(double)total_delta));
               }



               avr_dir = trunc_dbl_precision(avr_dir, TRUNC_SCALE);


               new_dir = sround(avr_dir);

               print2log("   Block %d,%d INTERP numnbs=%d newdir=%d\n",
                       x, y, total_found, new_dir);

               *optr = new_dir;
            }
            else{

               *optr = *dptr;
            }
         }
         else{

            *optr = *dptr;
         }


         dptr++;
         cptr++;
         optr++;
      }
   }


   memcpy(direction_map, omap, mw*mh*sizeof(int));

   g_free(omap);


   return(0);
}















int morph_TF_map(int *tfmap, const int mw, const int mh,
                 const LFSPARMS *lfsparms)
{
   unsigned char *cimage, *mimage, *cptr;
   int *mptr;
   int i;

   ASSERT_INT_MUL(mw, mh);


   cimage = (unsigned char *)g_malloc(mw * mh);

   mimage = (unsigned char *)g_malloc(mw * mh);

   cptr = cimage;
   mptr = tfmap;
   for(i = 0; i < mw*mh; i++){
      *cptr++ = *mptr++;
   }

   dilate_charimage_2(cimage, mimage, mw, mh);
   dilate_charimage_2(mimage, cimage, mw, mh);
   erode_charimage_2(cimage, mimage, mw, mh);
   erode_charimage_2(mimage, cimage, mw, mh);

   cptr = cimage;
   mptr = tfmap;
   for(i = 0; i < mw*mh; i++){
      *mptr++ = *cptr++;
   }

   g_free(cimage);
   g_free(mimage);

   return(0);
}




















int pixelize_map(int **omap, const int iw, const int ih,
                  int *imap, const int mw, const int mh, const int blocksize)
{
   int *pmap;
   int ret, x, y;
   int *blkoffs, bw, bh, bi;
   int *spptr, *pptr;

   ASSERT_SIZE_MUL(iw, ih);
   ASSERT_SIZE_MUL(iw * ih, sizeof(int));

   pmap = (int *)g_malloc(iw * ih * sizeof(int));

   if((ret = block_offsets(&blkoffs, &bw, &bh, iw, ih, 0, blocksize))){
      g_free(pmap);
      return(ret);
   }

   if((bw != mw) || (bh != mh)){
      g_free(blkoffs);
      g_free(pmap);
      fprintf(stderr,
         "ERROR : pixelize_map : block dimensions do not match\n");
      return(-591);
   }

   for(bi = 0; bi < mw*mh; bi++){
      spptr = pmap + blkoffs[bi];
      for(y = 0; y < blocksize; y++){
         pptr = spptr;
         for(x = 0; x < blocksize; x++){
            *pptr++ = imap[bi];
         }
         spptr += iw;
      }
   }


   g_free(blkoffs);

   *omap = pmap;


   return(0);
}















void smooth_direction_map(int *direction_map, int *low_contrast_map,
                 const int mw, const int mh,
                 const DIR2RAD *dir2rad, const LFSPARMS *lfsparms)
{
   int mx, my;
   int *dptr, *cptr;
   int avrdir, nvalid;
   double dir_strength;

   print2log("SMOOTH DIRECTION MAP\n");


   dptr = direction_map;
   cptr = low_contrast_map;


   for(my = 0; my < mh; my++){
      for(mx = 0; mx < mw; mx++){

         if(!*cptr){




            average_8nbr_dir(&avrdir, &dir_strength, &nvalid,
                             direction_map, mx, my, mw, mh, dir2rad);



            if(dir_strength >= lfsparms->dir_strength_min){

               if(*dptr != INVALID_DIR){

                  if(nvalid >= lfsparms->rmv_valid_nbr_min){

#ifdef LOG_REPORT
                     fprintf(logfp, "   BLOCK %2d (%2d, %2d)\n",
                             mx+(my*mw), mx, my);
                     fprintf(logfp, "      Average NBR :   %2d %6.3f %d\n",
                             avrdir, dir_strength, nvalid);
                     fprintf(logfp, "      1. Valid NBR (%d >= %d)\n",
                             nvalid, lfsparms->rmv_valid_nbr_min);
                     fprintf(logfp, "      Valid Direction = %d\n", *dptr);
                     fprintf(logfp, "      Smoothed Direction = %d\n", avrdir);
#endif


                     *dptr = avrdir;
                  }
               }

               else{


                  if(nvalid >= lfsparms->smth_valid_nbr_min){

#ifdef LOG_REPORT
                     fprintf(logfp, "   BLOCK %2d (%2d, %2d)\n",
                             mx+(my*mw), mx, my);
                     fprintf(logfp, "      Average NBR :   %2d %6.3f %d\n",
                             avrdir, dir_strength, nvalid);
                     fprintf(logfp, "      2. Invalid NBR (%d >= %d)\n",
                             nvalid, lfsparms->smth_valid_nbr_min);
                     fprintf(logfp, "      Invalid Direction = %d\n", *dptr);
                     fprintf(logfp, "      Smoothed Direction = %d\n", avrdir);
#endif


                     *dptr = avrdir;
                  }
               }
            }
         }



         dptr++;
         cptr++;
      }
   }
}

















int gen_high_curve_map(int **ohcmap, int *direction_map,
                   const int mw, const int mh, const LFSPARMS *lfsparms)
{
   int *high_curve_map, mapsize;
   int *hptr, *dptr;
   int bx, by;
   int nvalid, cmeasure, vmeasure;

   ASSERT_INT_MUL(mw, mh);
   mapsize = mw*mh;


   ASSERT_SIZE_MUL(mapsize, sizeof(int));
   high_curve_map = (int *)g_malloc(mapsize * sizeof(int));

   memset(high_curve_map, 0, mapsize*sizeof(int));

   hptr = high_curve_map;
   dptr = direction_map;


   for(by = 0; by < mh; by++){

      for(bx = 0; bx < mw; bx++){


         nvalid = num_valid_8nbrs(direction_map, bx, by, mw, mh);


         if(nvalid > 0){

            if(*dptr == INVALID_DIR){

               if(nvalid >= lfsparms->vort_valid_nbr_min){

                  vmeasure = vorticity(direction_map, bx, by, mw, mh,
                                       lfsparms->num_directions);

                  if(vmeasure >= lfsparms->highcurv_vorticity_min)

                     *hptr = TRUE;
               }
            }

            else{

               cmeasure = curvature(direction_map, bx, by, mw, mh,
                                    lfsparms->num_directions);

               if(cmeasure >= lfsparms->highcurv_curvature_min)
                  *hptr = TRUE;
            }
         }


         dptr++;
         hptr++;

      }
   }


   *ohcmap = high_curve_map;


   return(0);
}








































































int primary_dir_test(double **powers, const int *wis,
            const double *powmaxs, const int *powmax_dirs,
            const double *pownorms, const int nstats,
            const LFSPARMS *lfsparms)
{
   int w;

   print2log("      Primary\n");


   for(w = 0; w < nstats; w++){

      if((powmaxs[wis[w]] > lfsparms->powmax_min) &&

         (pownorms[wis[w]] > lfsparms->pownorm_min) &&



         (powers[0][powmax_dirs[wis[w]]] <= lfsparms->powmax_max)){

#ifdef LOG_REPORT

            fprintf(logfp,
                     "         Selected Wave = %d\n", wis[w]+1);
            fprintf(logfp,
                    "         1. Power Magnitude (%12.3f > %12.3f)\n",
                   powmaxs[wis[w]], lfsparms->powmax_min);
            fprintf(logfp,
                    "         2. Norm Power Magnitude (%9.3f > %9.3f)\n",
                    pownorms[wis[w]], lfsparms->pownorm_min);
            fprintf(logfp,
                    "         3. Low Freq Wave Magnitude (%12.3f <= %12.3f)\n",
                    powers[0][powmax_dirs[wis[w]]], lfsparms->powmax_max);
            fprintf(logfp,
                    "         PASSED\n");
            fprintf(logfp,
                    "         Selected Direction = %d\n",
                    powmax_dirs[wis[w]]);
#endif


            return(powmax_dirs[wis[w]]);

      }
   }



#ifdef LOG_REPORT
   fprintf(logfp, "         1. Power Magnitude ( > %12.3f)\n",
           lfsparms->powmax_min);
   fprintf(logfp, "         2. Norm Power Magnitude ( > %9.3f)\n",
           lfsparms->pownorm_min);
   fprintf(logfp, "         3. Low Freq Wave Magnitude ( <= %12.3f)\n",
           lfsparms->powmax_max);
   fprintf(logfp, "         FAILED\n");
#endif

   return(INVALID_DIR);
}
























int secondary_fork_test(double **powers, const int *wis,
            const double *powmaxs, const int *powmax_dirs,
            const double *pownorms, const int nstats,
            const LFSPARMS *lfsparms)
{
   int ldir, rdir;
   double fork_pownorm_min, fork_pow_thresh;

#ifdef LOG_REPORT
{  int firstpart = 0;
   fprintf(logfp, "      Secondary\n");
#endif


   fork_pownorm_min = lfsparms->fork_pct_pownorm * lfsparms->pownorm_min;


   if((powmaxs[wis[0]] > lfsparms->powmax_min) &&


      (pownorms[wis[0]] >= fork_pownorm_min) &&



      (powers[0][powmax_dirs[wis[0]]] <= lfsparms->powmax_max)){

#ifdef LOG_REPORT

      firstpart = 1;
      fprintf(logfp,
              "         Selected Wave = %d\n", wis[0]+1);
      fprintf(logfp,
              "         1. Power Magnitude (%12.3f > %12.3f)\n",
             powmaxs[wis[0]], lfsparms->powmax_min);
      fprintf(logfp,
              "         2. Norm Power Magnitude (%9.3f >= %9.3f)\n",
             pownorms[wis[0]], fork_pownorm_min);
      fprintf(logfp,
              "         3. Low Freq Wave Magnitude (%12.3f <= %12.3f)\n",
              powers[0][powmax_dirs[wis[0]]], lfsparms->powmax_max);
#endif


      rdir = (powmax_dirs[wis[0]] + lfsparms->fork_interval) %
                lfsparms->num_directions;





      ldir = (powmax_dirs[wis[0]] + lfsparms->num_directions -
                 lfsparms->fork_interval) % lfsparms->num_directions;

      print2log("         Left = %d, Current = %d, Right = %d\n",
              ldir, powmax_dirs[wis[0]], rdir);



      fork_pow_thresh = powmaxs[wis[0]] * lfsparms->fork_pct_powmax;










      if(((powers[wis[0]+1][ldir] <= fork_pow_thresh) ||
          (powers[wis[0]+1][rdir] <= fork_pow_thresh)) &&
         ((powers[wis[0]+1][ldir] > fork_pow_thresh) ||
          (powers[wis[0]+1][rdir] > fork_pow_thresh))){

#ifdef LOG_REPORT
         fprintf(logfp,
                 "         4. Left Power Magnitude (%12.3f > %12.3f)\n",
                 powers[wis[0]+1][ldir], fork_pow_thresh);
         fprintf(logfp,
                 "         5. Right Power Magnitude (%12.3f > %12.3f)\n",
                 powers[wis[0]+1][rdir], fork_pow_thresh);
         fprintf(logfp, "         PASSED\n");
         fprintf(logfp,
                 "         Selected Direction = %d\n", powmax_dirs[wis[0]]);
#endif



         return(powmax_dirs[wis[0]]);
      }
   }



#ifdef LOG_REPORT
   if(!firstpart){
      fprintf(logfp,
              "         1. Power Magnitude ( > %12.3f)\n",
              lfsparms->powmax_min);
      fprintf(logfp,
              "         2. Norm Power Magnitude ( > %9.3f)\n",
              fork_pownorm_min);
      fprintf(logfp,
              "         3. Low Freq Wave Magnitude ( <= %12.3f)\n",
              lfsparms->powmax_max);
   }
   else{
      fprintf(logfp, "         4. Left Power Magnitude (%12.3f > %12.3f)\n",
              powers[wis[0]+1][ldir], fork_pow_thresh);
      fprintf(logfp, "         5. Right Power Magnitude (%12.3f > %12.3f)\n",
              powers[wis[0]+1][rdir], fork_pow_thresh);
   }
   fprintf(logfp, "         FAILED\n");
}
#endif

   return(INVALID_DIR);
}



















void remove_incon_dirs(int *imap, const int mw, const int mh,
             const DIR2RAD *dir2rad, const LFSPARMS *lfsparms)
{
   int cx, cy;
   int *iptr;
   int nremoved;
   int lbox, rbox, tbox, bbox;

#ifdef LOG_REPORT
{  int numpass = 0;
   fprintf(logfp, "REMOVE MAP\n");
#endif


   cx = mw>>1;
   cy = mh>>1;


   do{

#ifdef LOG_REPORT

      ++numpass;
      fprintf(logfp, "   PASS = %d\n", numpass);
#endif


      nremoved = 0;


      iptr = imap + (cy * mw) + cx;

      if((*iptr != INVALID_DIR)&&
         (remove_dir(imap, cx, cy, mw, mh, dir2rad, lfsparms))){


         *iptr = INVALID_DIR;

         nremoved++;
      }


      lbox = cx-1;
      tbox = cy-1;
      rbox = cx+1;
      bbox = cy+1;


      while((lbox >= 0) || (rbox < mw) || (tbox >= 0) || (bbox < mh)){


         if(tbox >= 0)
            nremoved += test_top_edge(lbox, tbox, rbox, bbox, imap, mw, mh,
                             dir2rad, lfsparms);


         if(rbox < mw)
            nremoved += test_right_edge(lbox, tbox, rbox, bbox, imap, mw, mh,
                             dir2rad, lfsparms);


         if(bbox < mh)
            nremoved += test_bottom_edge(lbox, tbox, rbox, bbox, imap, mw, mh,
                             dir2rad, lfsparms);


         if(lbox >=0)
            nremoved += test_left_edge(lbox, tbox, rbox, bbox, imap, mw, mh,
                             dir2rad, lfsparms);


         lbox--;
         tbox--;
         rbox++;
         bbox++;
      }
   }while(nremoved);

#ifdef LOG_REPORT
}
#endif

}






















int test_top_edge(const int lbox, const int tbox, const int rbox,
                  const int bbox, int *imap, const int mw, const int mh,
                  const DIR2RAD *dir2rad, const LFSPARMS *lfsparms)
{
   int bx, by, sx, ex;
   int *iptr, *sptr, *eptr;
   int nremoved;


   nremoved = 0;



   sx = max(lbox, 0);
   sptr = imap + (tbox*mw) + sx;




   ex = min(rbox-1, mw-1);
   eptr = imap + (tbox*mw) + ex;


   for(iptr = sptr, bx = sx, by = tbox;
       iptr <= eptr;
       iptr++, bx++){

      if((*iptr != INVALID_DIR)&&
         (remove_dir(imap, bx, by, mw, mh, dir2rad, lfsparms))){

         *iptr = INVALID_DIR;

         nremoved++;
      }
   }


   return(nremoved);
}






















int test_right_edge(const int lbox, const int tbox, const int rbox,
                    const int bbox, int *imap, const int mw, const int mh,
                    const DIR2RAD *dir2rad, const LFSPARMS *lfsparms)
{
   int bx, by, sy, ey;
   int *iptr, *sptr, *eptr;
   int nremoved;


   nremoved = 0;



   sy = max(tbox, 0);
   sptr = imap + (sy*mw) + rbox;




   ey = min(bbox-1,mh-1);
   eptr = imap + (ey*mw) + rbox;


   for(iptr = sptr, bx = rbox, by = sy;
       iptr <= eptr;
       iptr+=mw, by++){

      if((*iptr != INVALID_DIR)&&
         (remove_dir(imap, bx, by, mw, mh, dir2rad, lfsparms))){

         *iptr = INVALID_DIR;

         nremoved++;
      }
   }


   return(nremoved);
}





















int test_bottom_edge(const int lbox, const int tbox, const int rbox,
                     const int bbox, int *imap, const int mw, const int mh,
                     const DIR2RAD *dir2rad, const LFSPARMS *lfsparms)
{
   int bx, by, sx, ex;
   int *iptr, *sptr, *eptr;
   int nremoved;


   nremoved = 0;



   sx = min(rbox, mw-1);
   sptr = imap + (bbox*mw) + sx;




   ex = max(lbox-1, 0);
   eptr = imap + (bbox*mw) + ex;


   for(iptr = sptr, bx = sx, by = bbox;
       iptr >= eptr;
       iptr--, bx--){

      if((*iptr != INVALID_DIR)&&
         (remove_dir(imap, bx, by, mw, mh, dir2rad, lfsparms))){

         *iptr = INVALID_DIR;

         nremoved++;
      }
   }


   return(nremoved);
}






















int test_left_edge(const int lbox, const int tbox, const int rbox,
                   const int bbox, int *imap, const int mw, const int mh,
                   const DIR2RAD *dir2rad, const LFSPARMS *lfsparms)
{
   int bx, by, sy, ey;
   int *iptr, *sptr, *eptr;
   int nremoved;


   nremoved = 0;




   sy = min(bbox, mh-1);
   sptr = imap + (sy*mw) + lbox;




   ey = max(tbox-1, 0);
   eptr = imap + (ey*mw) + lbox;


   for(iptr = sptr, bx = lbox, by = sy;
       iptr >= eptr;
       iptr-=mw, by--){

      if((*iptr != INVALID_DIR)&&
         (remove_dir(imap, bx, by, mw, mh, dir2rad, lfsparms))){

         *iptr = INVALID_DIR;

         nremoved++;
      }
   }


   return(nremoved);
}


















int remove_dir(int *imap, const int mx, const int my,
               const int mw, const int mh, const DIR2RAD *dir2rad,
               const LFSPARMS *lfsparms)
{
   int avrdir, nvalid, dist;
   double dir_strength;




   average_8nbr_dir(&avrdir, &dir_strength, &nvalid, imap, mx, my, mw, mh,
                    dir2rad);


   if(nvalid < lfsparms->rmv_valid_nbr_min){

#ifdef LOG_REPORT
      fprintf(logfp, "      BLOCK %2d (%2d, %2d)\n",
              mx+(my*mw), mx, my);
      fprintf(logfp, "         Average NBR :   %2d %6.3f %d\n",
              avrdir, dir_strength, nvalid);
      fprintf(logfp, "         1. Valid NBR (%d < %d)\n",
              nvalid, lfsparms->rmv_valid_nbr_min);
#endif

      return(1);
   }



   if(dir_strength >= lfsparms->dir_strength_min){




      dist = abs(avrdir - *(imap+(my*mw)+mx));
      dist = min(dist, dir2rad->ndirs-dist);
      if(dist > lfsparms->dir_distance_max){

#ifdef LOG_REPORT
         fprintf(logfp, "      BLOCK %2d (%2d, %2d)\n",
                 mx+(my*mw), mx, my);
         fprintf(logfp, "         Average NBR :   %2d %6.3f %d\n",
                 avrdir, dir_strength, nvalid);
         fprintf(logfp, "         1. Valid NBR (%d < %d)\n",
                 nvalid, lfsparms->rmv_valid_nbr_min);
         fprintf(logfp, "         2. Direction Strength (%6.3f >= %6.3f)\n",
                 dir_strength, lfsparms->dir_strength_min);
         fprintf(logfp, "         Current Dir =  %d, Average Dir = %d\n",
                 *(imap+(my*mw)+mx), avrdir);
         fprintf(logfp, "         3. Direction Distance (%d > %d)\n",
                 dist, lfsparms->dir_distance_max);
#endif

         return(2);
      }
   }




   return(0);
}





















void average_8nbr_dir(int *avrdir, double *dir_strength, int *nvalid,
                      int *imap, const int mx, const int my,
                      const int mw, const int mh,
                      const DIR2RAD *dir2rad)
{
   int *iptr;
   int e,w,n,s;
   double cospart, sinpart;
   double pi2, pi_factor, theta;
   double avr;


   e = mx+1;
   w = mx-1;
   n = my-1;
   s = my+1;


   *nvalid = 0;
   cospart = 0.0;
   sinpart = 0.0;



   if((w >= 0) && (n >= 0)){
      iptr = imap + (n*mw) + w;

      if(*iptr != INVALID_DIR){

         cospart += dir2rad->cos[*iptr];
         sinpart += dir2rad->sin[*iptr];

         (*nvalid)++;
      }
   }



   if(n >= 0){
      iptr = imap + (n*mw) + mx;

      if(*iptr != INVALID_DIR){

         cospart += dir2rad->cos[*iptr];
         sinpart += dir2rad->sin[*iptr];

         (*nvalid)++;
      }
   }



   if((e < mw) && (n >= 0)){
      iptr = imap + (n*mw) + e;

      if(*iptr != INVALID_DIR){

         cospart += dir2rad->cos[*iptr];
         sinpart += dir2rad->sin[*iptr];

         (*nvalid)++;
      }
   }



   if(e < mw){
      iptr = imap + (my*mw) + e;

      if(*iptr != INVALID_DIR){

         cospart += dir2rad->cos[*iptr];
         sinpart += dir2rad->sin[*iptr];

         (*nvalid)++;
      }
   }



   if((e < mw) && (s < mh)){
      iptr = imap + (s*mw) + e;

      if(*iptr != INVALID_DIR){

         cospart += dir2rad->cos[*iptr];
         sinpart += dir2rad->sin[*iptr];

         (*nvalid)++;
      }
   }



   if(s < mh){
      iptr = imap + (s*mw) + mx;

      if(*iptr != INVALID_DIR){

         cospart += dir2rad->cos[*iptr];
         sinpart += dir2rad->sin[*iptr];

         (*nvalid)++;
      }
   }



   if((w >= 0) && (s < mh)){
      iptr = imap + (s*mw) + w;

      if(*iptr != INVALID_DIR){

         cospart += dir2rad->cos[*iptr];
         sinpart += dir2rad->sin[*iptr];

         (*nvalid)++;
      }
   }



   if(w >= 0){
      iptr = imap + (my*mw) + w;

      if(*iptr != INVALID_DIR){

         cospart += dir2rad->cos[*iptr];
         sinpart += dir2rad->sin[*iptr];

         (*nvalid)++;
      }
   }


   if(*nvalid == 0){

      *dir_strength = 0;
      *avrdir = INVALID_DIR;
      return;
   }


   cospart /= (double)(*nvalid);
   sinpart /= (double)(*nvalid);




   *dir_strength = (cospart * cospart) + (sinpart * sinpart);


   *dir_strength = trunc_dbl_precision(*dir_strength, TRUNC_SCALE);


   if(*dir_strength < DIR_STRENGTH_MIN){

      *dir_strength = 0;
      *avrdir = INVALID_DIR;
      return;
   }





   theta = atan2(sinpart, cospart);



   pi2 = 2*M_PI;
   theta += pi2;
   theta = fmod(theta, pi2);





   pi_factor = pi2/(double)dir2rad->ndirs;



   avr = theta / pi_factor;


   avr = trunc_dbl_precision(avr, TRUNC_SCALE);
   *avrdir = sround(avr);


   *avrdir %= dir2rad->ndirs;
}















int num_valid_8nbrs(int *imap, const int mx, const int my,
                    const int mw, const int mh)
{
   int e_ind, w_ind, n_ind, s_ind;
   int nvalid;


   nvalid = 0;


   e_ind = mx+1;
   w_ind = mx-1;
   n_ind = my-1;
   s_ind = my+1;



   if((w_ind >= 0) && (n_ind >= 0) && (*(imap + (n_ind*mw) + w_ind) >= 0))

      nvalid++;


   if((n_ind >= 0) && (*(imap + (n_ind*mw) + mx) >= 0))
      nvalid++;


   if((n_ind >= 0) && (e_ind < mw) && (*(imap + (n_ind*mw) + e_ind) >= 0))
      nvalid++;


   if((e_ind < mw) && (*(imap + (my*mw) + e_ind) >= 0))
      nvalid++;


   if((e_ind < mw) && (s_ind < mh) && (*(imap + (s_ind*mw) + e_ind) >= 0))
      nvalid++;


   if((s_ind < mh) && (*(imap + (s_ind*mw) + mx) >= 0))
      nvalid++;


   if((w_ind >= 0) && (s_ind < mh) && (*(imap + (s_ind*mw) + w_ind) >= 0))
      nvalid++;


   if((w_ind >= 0) && (*(imap + (my*mw) + w_ind) >= 0))
      nvalid++;


   return(nvalid);
}






















































int vorticity(int *imap, const int mx, const int my,
              const int mw, const int mh, const int ndirs)
{
   int e_ind, w_ind, n_ind, s_ind;
   int nw_val, n_val, ne_val, e_val, se_val, s_val, sw_val, w_val;
   int vmeasure;


   e_ind = mx+1;
   w_ind = mx-1;
   n_ind = my-1;
   s_ind = my+1;



   if((w_ind >= 0) && (n_ind >= 0))

      nw_val = *(imap + (n_ind*mw) + w_ind);
   else

      nw_val = INVALID_DIR;


   if(n_ind >= 0)
      n_val = *(imap + (n_ind*mw) + mx);
   else
      n_val = INVALID_DIR;


   if((n_ind >= 0) && (e_ind < mw))
      ne_val = *(imap + (n_ind*mw) + e_ind);
   else
      ne_val = INVALID_DIR;


   if(e_ind < mw)
      e_val = *(imap + (my*mw) + e_ind);
   else
      e_val = INVALID_DIR;


   if((e_ind < mw) && (s_ind < mh))
      se_val = *(imap + (s_ind*mw) + e_ind);
   else
      se_val = INVALID_DIR;


   if(s_ind < mh)
      s_val = *(imap + (s_ind*mw) + mx);
   else
      s_val = INVALID_DIR;


   if((w_ind >= 0) && (s_ind < mh))
      sw_val = *(imap + (s_ind*mw) + w_ind);
   else
      sw_val = INVALID_DIR;


   if(w_ind >= 0)
      w_val = *(imap + (my*mw) + w_ind);
   else
      w_val = INVALID_DIR;





   vmeasure = 0;


   accum_nbr_vorticity(&vmeasure, nw_val, n_val, ndirs);


   accum_nbr_vorticity(&vmeasure, n_val, ne_val, ndirs);


   accum_nbr_vorticity(&vmeasure, ne_val, e_val, ndirs);


   accum_nbr_vorticity(&vmeasure, e_val, se_val, ndirs);


   accum_nbr_vorticity(&vmeasure, se_val, s_val, ndirs);


   accum_nbr_vorticity(&vmeasure, s_val, sw_val, ndirs);


   accum_nbr_vorticity(&vmeasure, sw_val, w_val, ndirs);


   accum_nbr_vorticity(&vmeasure, w_val, nw_val, ndirs);


   return(vmeasure);
}













void accum_nbr_vorticity(int *vmeasure, const int dir1, const int dir2,
                         const int ndirs)
{
   int dist;




   if((dir1 != dir2) && (dir1 >= 0)&&(dir2 >= 0)){


      dist = dir2 - dir1;







       if(dist < 0)
         dist += ndirs;


      if(dist > (ndirs>>1))

         (*vmeasure)--;
      else

         (*vmeasure)++;
   }


}

















int curvature(int *imap, const int mx, const int my,
              const int mw, const int mh, const int ndirs)
{
   int *iptr;
   int e_ind, w_ind, n_ind, s_ind;
   int nw_val, n_val, ne_val, e_val, se_val, s_val, sw_val, w_val;
   int cmeasure, dist;


   e_ind = mx+1;
   w_ind = mx-1;
   n_ind = my-1;
   s_ind = my+1;



   if((w_ind >= 0) && (n_ind >= 0))

      nw_val = *(imap + (n_ind*mw) + w_ind);
   else

      nw_val = INVALID_DIR;


   if(n_ind >= 0)
      n_val = *(imap + (n_ind*mw) + mx);
   else
      n_val = INVALID_DIR;


   if((n_ind >= 0) && (e_ind < mw))
      ne_val = *(imap + (n_ind*mw) + e_ind);
   else
      ne_val = INVALID_DIR;


   if(e_ind < mw)
      e_val = *(imap + (my*mw) + e_ind);
   else
      e_val = INVALID_DIR;


   if((e_ind < mw) && (s_ind < mh))
      se_val = *(imap + (s_ind*mw) + e_ind);
   else
      se_val = INVALID_DIR;


   if(s_ind < mh)
      s_val = *(imap + (s_ind*mw) + mx);
   else
      s_val = INVALID_DIR;


   if((w_ind >= 0) && (s_ind < mh))
      sw_val = *(imap + (s_ind*mw) + w_ind);
   else
      sw_val = INVALID_DIR;


   if(w_ind >= 0)
      w_val = *(imap + (my*mw) + w_ind);
   else
      w_val = INVALID_DIR;





   iptr = imap + (my*mw) + mx;



   cmeasure = -1;



   dist = closest_dir_dist(*iptr, nw_val, ndirs);

   if(dist > cmeasure)
      cmeasure = dist;


   dist = closest_dir_dist(*iptr, n_val, ndirs);
   if(dist > cmeasure)
      cmeasure = dist;


   dist = closest_dir_dist(*iptr, ne_val, ndirs);
   if(dist > cmeasure)
      cmeasure = dist;


   dist = closest_dir_dist(*iptr, e_val, ndirs);
   if(dist > cmeasure)
      cmeasure = dist;


   dist = closest_dir_dist(*iptr, se_val, ndirs);
   if(dist > cmeasure)
      cmeasure = dist;


   dist = closest_dir_dist(*iptr, s_val, ndirs);
   if(dist > cmeasure)
      cmeasure = dist;


   dist = closest_dir_dist(*iptr, sw_val, ndirs);
   if(dist > cmeasure)
      cmeasure = dist;


   dist = closest_dir_dist(*iptr, w_val, ndirs);
   if(dist > cmeasure)
      cmeasure = dist;



   return(cmeasure);
}
