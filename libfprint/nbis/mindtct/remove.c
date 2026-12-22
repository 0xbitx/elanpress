












































































#include <stdio.h>
#include <lfs.h>
#include <log.h>















































int remove_false_minutia_V2(MINUTIAE *minutiae,
           unsigned char *bdata, const int iw, const int ih,
           int *direction_map, int *low_flow_map, int *high_curve_map,
           const int mw, const int mh, const LFSPARMS *lfsparms)
{
   int ret;


   if((ret = sort_minutiae_y_x(minutiae, iw, ih))){
      return(ret);
   }




   if((ret = remove_islands_and_lakes(minutiae, bdata, iw, ih, lfsparms))){
      return(ret);
   }



   if((ret = remove_holes(minutiae, bdata, iw, ih, lfsparms))){
      return(ret);
   }



   if((ret = remove_pointing_invblock_V2(minutiae, direction_map, mw, mh,
                                        lfsparms))){
      return(ret);
   }



   if((ret = remove_near_invblock_V2(minutiae, direction_map, mw, mh,
                                    lfsparms))){
      return(ret);
   }



   if((ret = remove_or_adjust_side_minutiae_V2(minutiae, bdata, iw, ih,
                                  direction_map, mw, mh, lfsparms))){
      return(ret);
   }


   if((ret = remove_hooks(minutiae, bdata, iw, ih, lfsparms))){
      return(ret);
   }


   if((ret = remove_overlaps(minutiae, bdata, iw, ih, lfsparms))){
      return(ret);
   }


   if((ret = remove_malformations(minutiae, bdata, iw, ih,
                                 low_flow_map, mw, mh, lfsparms))){
      return(ret);
   }



   if((ret = remove_pores_V2(minutiae,  bdata, iw, ih,
                            direction_map, low_flow_map, high_curve_map,
                            mw, mh, lfsparms))){
      return(ret);
   }


   if((ret = remove_perimeter_pts(minutiae, bdata, iw, ih, lfsparms))) {
      return (ret);
   }

   return(0);
}

















int remove_holes(MINUTIAE *minutiae,
                 unsigned char *bdata, const int iw, const int ih,
                 const LFSPARMS *lfsparms)
{
   int i, ret;
   MINUTIA *minutia;

   print2log("\nREMOVING HOLES:\n");

   i = 0;

   while(i < minutiae->num){

      minutia = minutiae->list[i];

      if(minutia->type == BIFURCATION){

         ret = on_loop(minutia, lfsparms->small_loop_len, bdata, iw, ih);

         if((ret == LOOP_FOUND) || (ret == IGNORE)){

            print2log("%d,%d RM\n", minutia->x, minutia->y);


            if((ret = remove_minutia(i, minutiae))){

               return(ret);
            }


         }

         else if (ret == FALSE){

            i++;
         }

         else{

            return(ret);
         }
      }

      else{

         i++;
      }
   }


   return(0);
}



















int remove_hooks(MINUTIAE *minutiae,
                 unsigned char *bdata, const int iw, const int ih,
                 const LFSPARMS *lfsparms)
{
   int *to_remove;
   int i, f, s, ret;
   int delta_y, full_ndirs, qtr_ndirs, deltadir, min_deltadir;
   MINUTIA *minutia1, *minutia2;
   double dist;

   print2log("\nREMOVING HOOKS:\n");




   to_remove = (int *)calloc(minutiae->num, sizeof(int));
   if(to_remove == (int *)NULL){
      fprintf(stderr, "ERROR : remove_hooks : calloc : to_remove\n");
      return(-640);
   }


   full_ndirs = lfsparms->num_directions<<1;

   qtr_ndirs = lfsparms->num_directions>>2;







   min_deltadir = (3 * qtr_ndirs) - 1;

   f = 0;

   while(f < minutiae->num-1){


      if(!to_remove[f]){

         print2log("\n");


         minutia1 = minutiae->list[f];

         s = f+1;
         while(s < minutiae->num){

            minutia2 = minutiae->list[s];

            print2log("1:%d(%d,%d)%d 2:%d(%d,%d)%d ",
                      f, minutia1->x, minutia1->y, minutia1->type,
                      s, minutia2->x, minutia2->y, minutia2->type);







            if(*(bdata+(minutia1->y*iw)+minutia1->x) != minutia1->type){
               print2log("\n");

               break;
            }


            if(*(bdata+(minutia2->y*iw)+minutia2->x) != minutia2->type)

               to_remove[s] = TRUE;


            if(!to_remove[s]){


               delta_y = minutia2->y - minutia1->y;

               if(delta_y <= lfsparms->max_rmtest_dist){

                  print2log("1DY ");


                  dist = distance(minutia1->x, minutia1->y,
                                  minutia2->x, minutia2->y);

                  if(dist <= lfsparms->max_rmtest_dist){

                     print2log("2DS ");



                     if((deltadir = closest_dir_dist(minutia1->direction,
                                    minutia2->direction, full_ndirs)) ==
                                    INVALID_DIR){
                        g_free(to_remove);
                        fprintf(stderr,
                                "ERROR : remove_hooks : INVALID direction\n");
                        return(-641);
                     }



                     if(deltadir > min_deltadir){

                        print2log("3DD ");


                        if(minutia1->type != minutia2->type){



                           ret = on_hook(minutia1, minutia2,
                                         lfsparms->max_hook_len,
                                         bdata, iw, ih);


                           if(ret == HOOK_FOUND){

                              print2log("4HK RM\n");


                              to_remove[f] = TRUE;

                              to_remove[s] = TRUE;
                           }

                           else if (ret == IGNORE){

                              print2log("RM\n");


                              to_remove[f] = TRUE;


                              break;
                           }

                           else if (ret < 0){
                              g_free(to_remove);
                              return(ret);
                           }


                           else
                              print2log("\n");
                        }
                        else
                           print2log("\n");

                     }
                     else
                        print2log("\n");
                  }
                  else
                     print2log("\n");
               }


               else{

                  print2log("\n");


                  break;
               }

            }
            else
               print2log("\n");


            s++;
         }

      }


      f++;
   }




   for(i = minutiae->num-1; i >= 0; i--){

      if(to_remove[i]){

         if((ret = remove_minutia(i, minutiae))){
            g_free(to_remove);
            return(ret);
         }
      }
   }


   g_free(to_remove);


   return(0);
}













































int remove_islands_and_lakes(MINUTIAE *minutiae,
                      unsigned char *bdata, const int iw, const int ih,
                      const LFSPARMS *lfsparms)
{
   int *to_remove;
   int i, f, s, ret;
   int delta_y, full_ndirs, qtr_ndirs, deltadir, min_deltadir;
   int *loop_x, *loop_y, *loop_ex, *loop_ey, nloop;
   MINUTIA *minutia1, *minutia2;
   double dist;
   int dist_thresh, half_loop;

   print2log("\nREMOVING ISLANDS AND LAKES:\n");

   dist_thresh = lfsparms->max_rmtest_dist;
   half_loop = lfsparms->max_half_loop;




   to_remove = (int *)calloc(minutiae->num, sizeof(int));
   if(to_remove == (int *)NULL){
      fprintf(stderr,
              "ERROR : remove_islands_and_lakes : calloc : to_remove\n");
      return(-610);
   }


   full_ndirs = lfsparms->num_directions<<1;

   qtr_ndirs = lfsparms->num_directions>>2;







   min_deltadir = (3 * qtr_ndirs) - 1;


   f = 0;
   while(f < minutiae->num-1){


      if(!to_remove[f]){

         print2log("\n");


         minutia1 = minutiae->list[f];


         s = f+1;
         while(s < minutiae->num){

            minutia2 = minutiae->list[s];


            if(minutia2->type == minutia1->type){

               print2log("1:%d(%d,%d)%d 2:%d(%d,%d)%d ",
                         f, minutia1->x, minutia1->y, minutia1->type,
                         s, minutia2->x, minutia2->y, minutia2->type);








               if(*(bdata+(minutia1->y*iw)+minutia1->x) != minutia1->type){
                  print2log("\n");


                  break;
               }



               if(*(bdata+(minutia2->y*iw)+minutia2->x) != minutia2->type)

                  to_remove[s] = TRUE;


               if(!to_remove[s]){


                  delta_y = minutia2->y - minutia1->y;

                  if(delta_y <= dist_thresh){

                     print2log("1DY ");



                     dist = distance(minutia1->x, minutia1->y,
                                     minutia2->x, minutia2->y);


                     if(dist <= dist_thresh){

                        print2log("2DS ");



                        if((deltadir = closest_dir_dist(minutia1->direction,
                                       minutia2->direction, full_ndirs)) ==
                                       INVALID_DIR){
                           g_free(to_remove);
                           fprintf(stderr,
                     "ERROR : remove_islands_and_lakes : INVALID direction\n");
                           return(-611);
                        }




                        if(deltadir > min_deltadir){

                           print2log("3DD ");






                           ret = on_island_lake(&loop_x, &loop_y,
                                           &loop_ex, &loop_ey, &nloop,
                                           minutia1, minutia2,
                                           half_loop, bdata, iw, ih);

                           if(ret == LOOP_FOUND){

                              print2log("4IL RM\n");


                              if((ret = fill_loop(loop_x, loop_y, nloop,
                                                 bdata, iw, ih))){
                                 free_contour(loop_x, loop_y,
                                              loop_ex, loop_ey);
                                 g_free(to_remove);
                                 return(ret);
                              }

                              to_remove[f] = TRUE;

                              to_remove[s] = TRUE;

                              free_contour(loop_x,loop_y,loop_ex,loop_ey);
                           }

                           else if (ret == IGNORE){

                              print2log("RM\n");


                              to_remove[f] = TRUE;


                              break;
                           }

                           else if (ret < 0){
                              g_free(to_remove);
                              return(ret);
                           }
                           else
                              print2log("\n");
                        }
                        else
                           print2log("\n");
                     }
                     else
                        print2log("\n");
                  }


                  else{

                     print2log("\n");


                     break;
                  }
               }
               else
                  print2log("\n");

            }


            s++;
         }

      }


      f++;
   }




   for(i = minutiae->num-1; i >= 0; i--){

      if(to_remove[i]){

         if((ret = remove_minutia(i, minutiae))){
            g_free(to_remove);
            return(ret);
         }
      }
   }


   g_free(to_remove);


   return(0);
}
































int remove_malformations(MINUTIAE *minutiae,
                         unsigned char *bdata, const int iw, const int ih,
                         int *low_flow_map, const int mw, const int mh,
                         const LFSPARMS *lfsparms)
{
   int i, j, ret;
   MINUTIA *minutia;
   int *contour_x, *contour_y, *contour_ex, *contour_ey, ncontour;
   int ax1, ay1, bx1, by1;
   int ax2, ay2, bx2, by2;
   int *x_list, *y_list, num;
   double a_dist, b_dist, ratio;
   int fmapval, removed;
   int blk_x, blk_y;

   print2log("\nREMOVING MALFORMATIONS:\n");

   for(i = minutiae->num-1; i >= 0; i--){
      minutia = minutiae->list[i];
      ret = trace_contour(&contour_x, &contour_y,
                          &contour_ex, &contour_ey, &ncontour,
                          lfsparms->malformation_steps_2,
                          minutia->x, minutia->y,
                          minutia->x, minutia->y, minutia->ex, minutia->ey,
                          SCAN_COUNTER_CLOCKWISE, bdata, iw, ih);


      if(ret < 0){

         return(ret);
      }



      if((ret == IGNORE) ||
         (ret == LOOP_FOUND) ||
         (ncontour < lfsparms->malformation_steps_2)){

         if((ret == LOOP_FOUND) ||
            (ncontour < lfsparms->malformation_steps_2))

            free_contour(contour_x, contour_y, contour_ex, contour_ey);

         print2log("%d,%d RMA\n", minutia->x, minutia->y);


         if((ret = remove_minutia(i, minutiae)))

            return(ret);
      }

      else{

         ax1 = contour_x[lfsparms->malformation_steps_1-1];
         ay1 = contour_y[lfsparms->malformation_steps_1-1];


         bx1 = contour_x[lfsparms->malformation_steps_2-1];
         by1 = contour_y[lfsparms->malformation_steps_2-1];


         free_contour(contour_x, contour_y, contour_ex, contour_ey);

         ret = trace_contour(&contour_x, &contour_y,
                          &contour_ex, &contour_ey, &ncontour,
                          lfsparms->malformation_steps_2,
                          minutia->x, minutia->y,
                          minutia->x, minutia->y, minutia->ex, minutia->ey,
                          SCAN_CLOCKWISE, bdata, iw, ih);


         if(ret < 0){

            return(ret);
         }



         if((ret == IGNORE) ||
            (ret == LOOP_FOUND) ||
            (ncontour < lfsparms->malformation_steps_2)){

            if((ret == LOOP_FOUND) ||
               (ncontour < lfsparms->malformation_steps_2))

               free_contour(contour_x, contour_y, contour_ex, contour_ey);

            print2log("%d,%d RMB\n", minutia->x, minutia->y);


            if((ret = remove_minutia(i, minutiae)))

               return(ret);
         }

         else{

            ax2 = contour_x[lfsparms->malformation_steps_1-1];
            ay2 = contour_y[lfsparms->malformation_steps_1-1];


            bx2 = contour_x[lfsparms->malformation_steps_2-1];
            by2 = contour_y[lfsparms->malformation_steps_2-1];


            free_contour(contour_x, contour_y, contour_ex, contour_ey);


            a_dist = distance(ax1, ay1, ax2, ay2);
            b_dist = distance(bx1, by1, bx2, by2);


            blk_x = minutia->x/lfsparms->blocksize;
            blk_y = minutia->y/lfsparms->blocksize;

            removed = FALSE;


            if((a_dist == 0.0) || (b_dist == 0.0)){

               print2log("%d,%d RMMAL1\n", minutia->x, minutia->y);
               if((ret = remove_minutia(i, minutiae)))

                  return(ret);
               removed = TRUE;
            }

            if(!removed){

               fmapval = *(low_flow_map+(blk_y*mw)+blk_x);
               if(fmapval){


                  if(b_dist > lfsparms->max_malformation_dist){

                     print2log("%d,%d RMMAL2\n", minutia->x, minutia->y);
                     if((ret = remove_minutia(i, minutiae)))

                        return(ret);
                     removed = TRUE;
                  }
               }
            }

            if(!removed){

               if((ret = line_points(&x_list, &y_list, &num,
                                     bx1, by1, bx2, by2)))
                  return(ret);

               for(j = 0; j < num; j++){

                  if(*(bdata+(y_list[j]*iw)+x_list[j]) != minutia->type){

                     ratio = b_dist / a_dist;


                     ratio = trunc_dbl_precision(ratio, TRUNC_SCALE);

                     if(ratio > lfsparms->min_malformation_ratio){


                        print2log("%d,%d RMMAL3 (%f)\n",
                                  minutia->x, minutia->y, ratio);
                        if((ret = remove_minutia(i, minutiae))){
                           g_free(x_list);
                           g_free(y_list);

                           return(ret);
                        }

                        break;
                     }
                  }
               }

               g_free(x_list);
               g_free(y_list);

            }
         }
      }
   }

   return(0);
}







































int remove_near_invblock_V2(MINUTIAE *minutiae, int *direction_map,
                const int mw, const int mh, const LFSPARMS *lfsparms)
{
   int i, ret;
   int ni, nbx, nby, nvalid;
   int ix, iy, sbi, ebi;
   int bx, by, px, py;
   int removed;
   MINUTIA *minutia;
   int lo_margin, hi_margin;








































   static int startblk[9] = { 6, 0, 0,
                              6,-1, 2,
                              4, 4, 2 };

   static int endblk[9] =   { 8, 0, 2,
                              6,-1, 2,
                              6, 4, 4 };











   static int blkdx[9] = {  0, 1, 1, 1, 0,-1,-1,-1, 0 };
   static int blkdy[9] = { -1,-1, 0, 1, 1, 1, 0,-1,-1 };

   print2log("\nREMOVING MINUTIA NEAR INVALID BLOCKS:\n");


   if(lfsparms->inv_block_margin > (lfsparms->blocksize>>1)){

      fprintf(stderr,
        "ERROR : remove_near_invblock_V2 : margin too large for blocksize\n");
      return(-620);
   }



   lo_margin = lfsparms->inv_block_margin;
   hi_margin = lfsparms->blocksize - lfsparms->inv_block_margin - 1;

   i = 0;

   while(i < minutiae->num){

      minutia = minutiae->list[i];


      bx = minutia->x/lfsparms->blocksize;
      by = minutia->y/lfsparms->blocksize;









      px = minutia->x % lfsparms->blocksize;
      py = minutia->y % lfsparms->blocksize;



      if(px < lo_margin)
         ix = 0;

      else if(px > hi_margin)
         ix = 2;

      else
         ix = 1;



      if(py < lo_margin)
         iy = 0;

      else if(py > hi_margin)
         iy = 2;

      else
         iy = 1;


      removed = FALSE;


      if((ix != 1) || (iy != 1)){


         sbi = *(startblk+(iy*3)+ix);

         ebi = *(endblk+(iy*3)+ix);


         for(ni = sbi; ni <= ebi; ni++){


            nbx = bx + blkdx[ni];
            nby = by + blkdy[ni];


            if((nbx < 0) || (nbx >= mw) ||
               (nby < 0) || (nby >= mh)){

               print2log("%d,%d RM1\n", minutia->x, minutia->y);








               if((ret = remove_minutia(i, minutiae)))


                  return(ret);

               removed = TRUE;

               break;
            }

            else if (*(direction_map+(nby*mw)+nbx) == INVALID_DIR){


               nvalid = num_valid_8nbrs(direction_map, nbx, nby, mw, mh);


               if(nvalid < lfsparms->rm_valid_nbr_min){

                  print2log("%d,%d RM2\n", minutia->x, minutia->y);


                  if((ret = remove_minutia(i, minutiae)))


                     return(ret);

                  removed = TRUE;

                  break;
               }


            }


         }

      }


      if(!removed)

         i++;


   }


   return(0);
}







































int remove_pointing_invblock_V2(MINUTIAE *minutiae,
                             int *direction_map, const int mw, const int mh,
                             const LFSPARMS *lfsparms)
{
   int i, ret;
   int delta_x, delta_y, dmapval;
   int nx, ny, bx, by;
   MINUTIA *minutia;
   double pi_factor, theta;
   double dx, dy;

   print2log("\nREMOVING MINUTIA POINTING TO INVALID BLOCKS:\n");


   pi_factor = M_PI / (double)lfsparms->num_directions;

   i = 0;

   while(i < minutiae->num){

      minutia = minutiae->list[i];

      theta = minutia->direction * pi_factor;

      dx = sin(theta) * (double)(lfsparms->trans_dir_pix);
      dy = cos(theta) * (double)(lfsparms->trans_dir_pix);


      dx = trunc_dbl_precision(dx, TRUNC_SCALE);
      dy = trunc_dbl_precision(dy, TRUNC_SCALE);
      delta_x = sround(dx);
      delta_y = sround(dy);

      nx = minutia->x - delta_x;
      ny = minutia->y + delta_y;

      bx = (int)(nx / lfsparms->blocksize);
      by = (int)(ny / lfsparms->blocksize);



      bx = max(0, bx);
      bx = min(mw-1, bx);
      by = max(0, by);
      by = min(mh-1, by);


      dmapval = *(direction_map+(by*mw)+bx);


      if(dmapval == INVALID_DIR){

         print2log("%d,%d RM\n", minutia->x, minutia->y);


         if((ret = remove_minutia(i, minutiae))){
            return(ret);
         }

      }
      else{

         i++;
      }
   }


   return(0);
}

static void mark_minutiae_in_range(MINUTIAE *minutiae, int *to_remove, int x, int y,
                                   const LFSPARMS *lfsparms)
{
    int i, dist;
    for (i = 0; i < minutiae->num; i++) {
        if (to_remove[i])
            continue;
        dist = (int)sqrt((x - minutiae->list[i]->x) * (x - minutiae->list[i]->x) +
                         (y - minutiae->list[i]->y) * (y - minutiae->list[i]->y));
        if (dist < lfsparms->min_pp_distance) {
            to_remove[i] = 1;
        }
    }
}



















int remove_perimeter_pts(MINUTIAE *minutiae,
                       unsigned char *bdata, const int iw, const int ih,
                       const LFSPARMS *lfsparms)
{
    int i, j, ret, *to_remove;
    int *left, *left_up, *left_down;
    int *right, *right_up, *right_down;
    int removed = 0;
    int left_min, right_max;

    if (!lfsparms->remove_perimeter_pts)
        return(0);

    to_remove = calloc(minutiae->num, sizeof(int));
    left = calloc(ih, sizeof(int));
    left_up = calloc(ih, sizeof(int));
    left_down = calloc(ih, sizeof(int));
    right = calloc(ih, sizeof(int));
    right_up = calloc(ih, sizeof(int));
    right_down = calloc(ih, sizeof(int));


    left_min = iw - 1;
    right_max = 0;
    for (i = 0; i < ih; i++) {
        for (j = 0; j < left_min; j++) {
            if ((bdata[i * iw + j] != 0)) {
                left_min = j;
                break;
            }
        }
        if (left_min == (iw - 1))
            left_down[i] = -1;
        else
            left_down[i] = left_min;
        for (j = iw - 1; j >= right_max; j--) {
            if ((bdata[i * iw + j] != 0)) {
                right_max = j;
                break;
            }
        }
        if (right_max == 0)
            right_down[i] = -1;
        else
            right_down[i] = right_max;
    }


    left_min = iw - 1;
    right_max = 0;
    for (i = ih - 1; i >= 0; i--) {
        for (j = 0; j < left_min; j++) {
            if ((bdata[i * iw + j] != 0)) {
                left_min = j;
                break;
            }
        }
        if (left_min == (iw - 1))
            left_up[i] = -1;
        else
            left_up[i] = left_min;
        for (j = iw - 1; j >= right_max; j--) {
            if ((bdata[i * iw + j] != 0)) {
                right_max = j;
                break;
            }
        }
        if (right_max == 0)
            right_up[i] = -1;
        else
            right_up[i] = right_max;
    }


    left_min = left_down[ih - 1];
    right_max = right_down[ih - 1];
    for (i = 0; i < ih; i++) {
        if (left_down[i] != left_min)
            left[i] = left_down[i];
        else
            left[i] = left_up[i];

        if (right_down[i] != right_max)
            right[i] = right_down[i];
        else
            right[i] = right_up[i];
    }
    free(left_up);
    free(left_down);
    free(right_up);
    free(right_down);


    for (i = 0; i < ih; i++) {
        if (left[i] != -1)
            mark_minutiae_in_range(minutiae, to_remove, left[i], i, lfsparms);
        if (right[i] != -1)
            mark_minutiae_in_range(minutiae, to_remove, right[i], i, lfsparms);
    }

    free(left);
    free(right);

    for (i = minutiae->num - 1; i >= 0; i--) {

        if (to_remove[i]){
            removed ++;

            if((ret = remove_minutia(i, minutiae))){
                free(to_remove);
                return(ret);
            }
        }
    }

    free(to_remove);

    return (0);
}





















int remove_overlaps(MINUTIAE *minutiae,
                    unsigned char *bdata, const int iw, const int ih,
                    const LFSPARMS *lfsparms)
{
   int *to_remove;
   int i, f, s, ret;
   int delta_y, full_ndirs, qtr_ndirs, deltadir, min_deltadir;
   MINUTIA *minutia1, *minutia2;
   double dist;
   int joindir, opp1dir, half_ndirs;

   print2log("\nREMOVING OVERLAPS:\n");




   to_remove = (int *)calloc(minutiae->num, sizeof(int));
   if(to_remove == (int *)NULL){
      fprintf(stderr, "ERROR : remove_overlaps : calloc : to_remove\n");
      return(-650);
   }


   full_ndirs = lfsparms->num_directions<<1;

   qtr_ndirs = lfsparms->num_directions>>2;

   half_ndirs = lfsparms->num_directions>>1;







   min_deltadir = (3 * qtr_ndirs) - 1;

   f = 0;

   while(f < minutiae->num-1){


      if(!to_remove[f]){

         print2log("\n");


         minutia1 = minutiae->list[f];

         s = f+1;
         while(s < minutiae->num){

            minutia2 = minutiae->list[s];

            print2log("1:%d(%d,%d)%d 2:%d(%d,%d)%d ",
                      f, minutia1->x, minutia1->y, minutia1->type,
                      s, minutia2->x, minutia2->y, minutia2->type);







            if(*(bdata+(minutia1->y*iw)+minutia1->x) != minutia1->type){
               print2log("\n");

               break;
            }


            if(*(bdata+(minutia2->y*iw)+minutia2->x) != minutia2->type)

               to_remove[s] = TRUE;


            if(!to_remove[s]){


               delta_y = minutia2->y - minutia1->y;

               if(delta_y <= lfsparms->max_overlap_dist){

                  print2log("1DY ");


                  dist = distance(minutia1->x, minutia1->y,
                                  minutia2->x, minutia2->y);

                  if(dist <= lfsparms->max_overlap_dist){

                     print2log("2DS ");



                     if((deltadir = closest_dir_dist(minutia1->direction,
                                    minutia2->direction, full_ndirs)) ==
                                    INVALID_DIR){
                        g_free(to_remove);
                        fprintf(stderr,
                           "ERROR : remove_overlaps : INVALID direction\n");
                        return(-651);
                     }



                     if(deltadir > min_deltadir){

                        print2log("3DD ");


                        if(minutia1->type == minutia2->type){






                           joindir = line2direction(minutia1->x, minutia1->y,
                                                    minutia2->x, minutia2->y,
                                                    lfsparms->num_directions);


                           opp1dir = (minutia1->direction+
                                      lfsparms->num_directions)%full_ndirs;



                           joindir = abs(opp1dir - joindir);
                           joindir = min(joindir, full_ndirs - joindir);

                           print2log("joindir=%d dist=%f ", joindir,dist);




                           if(((joindir <= half_ndirs) ||
                               (dist <= lfsparms->max_overlap_join_dist)) &&
                               free_path(minutia1->x, minutia1->y,
                                         minutia2->x, minutia2->y,
                                         bdata, iw, ih, lfsparms)){

                              print2log("4OV RM\n");



                              to_remove[f] = TRUE;

                              to_remove[s] = TRUE;
                           }


                           else
                              print2log("\n");
                        }
                        else
                           print2log("\n");

                     }
                     else
                        print2log("\n");
                  }
                  else
                     print2log("\n");
               }


               else{

                  print2log("\n");


                  break;
               }

            }
            else
               print2log("\n");


            s++;
         }

      }


      f++;
   }




   for(i = minutiae->num-1; i >= 0; i--){

      if(to_remove[i]){

         if((ret = remove_minutia(i, minutiae))){
            g_free(to_remove);
            return(ret);
         }
      }
   }


   g_free(to_remove);


   return(0);
}















































int remove_pores_V2(MINUTIAE *minutiae,
                    unsigned char *bdata, const int iw, const int ih,
                    int *direction_map, int *low_flow_map,
                    int *high_curve_map, const int mw, const int mh,
                    const LFSPARMS *lfsparms)
{
   int i, ret;
   int removed, blk_x, blk_y;
   int rx, ry;
   int px, py, pex, pey, bx, by, dx, dy;
   int qx, qy, qex, qey, ax, ay, cx, cy;
   MINUTIA *minutia;
   double pi_factor, theta, sin_theta, cos_theta;
   double ab2, cd2, ratio;
   int *contour_x, *contour_y, *contour_ex, *contour_ey, ncontour;
   double drx, dry;
































   print2log("\nREMOVING PORES:\n");


   pi_factor = M_PI/(double)lfsparms->num_directions;


   i = 0;

   while(i < minutiae->num){

      minutia = minutiae->list[i];


      removed = FALSE;


      blk_x = minutia->x / lfsparms->blocksize;
      blk_y = minutia->y / lfsparms->blocksize;



      if((*(low_flow_map+(blk_y*mw)+blk_x) ||
          *(high_curve_map+(blk_y*mw)+blk_x)) &&
         (*(direction_map+(blk_y*mw)+blk_x) >= 0)){

         theta = (double)minutia->direction * pi_factor;

         sin_theta = sin(theta);
         cos_theta = cos(theta);


         drx = (double)minutia->x -
                     (sin_theta * (double)lfsparms->pores_trans_r);
         dry = (double)minutia->y +
                     (cos_theta * (double)lfsparms->pores_trans_r);


         drx = trunc_dbl_precision(drx, TRUNC_SCALE);
         dry = trunc_dbl_precision(dry, TRUNC_SCALE);
         rx = sround(drx);
         ry = sround(dry);


         if(*(bdata+(ry*iw)+rx) != minutia->type){






            if(search_in_direction(&px, &py, &pex, &pey,
                                   minutia->type,
                                   rx, ry, -cos_theta, -sin_theta,
                                   lfsparms->pores_perp_steps,
                                   bdata, iw, ih)){


               ret = trace_contour(&contour_x, &contour_y,
                                   &contour_ex, &contour_ey, &ncontour,
                                   lfsparms->pores_steps_fwd,
                                   px, py, px, py, pex, pey,
                                   SCAN_COUNTER_CLOCKWISE, bdata, iw, ih);


               if(ret < 0){

                  return(ret);
               }



               if((ret == IGNORE) ||
                  (ret == LOOP_FOUND) ||
                  (ncontour < lfsparms->pores_steps_fwd)){

                  if((ret == LOOP_FOUND) ||
                     (ncontour < lfsparms->pores_steps_fwd))

                     free_contour(contour_x, contour_y,
                                  contour_ex, contour_ey);

                  print2log("%d,%d RMB\n", minutia->x, minutia->y);


                  if((ret = remove_minutia(i, minutiae)))

                     return(ret);

                  removed = TRUE;
               }

               else{

                  bx = contour_x[ncontour-1];
                  by = contour_y[ncontour-1];

                  free_contour(contour_x, contour_y,
                               contour_ex, contour_ey);



                  ret = trace_contour(&contour_x, &contour_y,
                                      &contour_ex, &contour_ey, &ncontour,
                                      lfsparms->pores_steps_bwd,
                                      px, py, px, py, pex, pey,
                                      SCAN_CLOCKWISE, bdata, iw, ih);


                  if(ret < 0){

                     return(ret);
                  }



                  if((ret == IGNORE) ||
                     (ret == LOOP_FOUND) ||
                     (ncontour < lfsparms->pores_steps_bwd)){

                     if((ret == LOOP_FOUND) ||
                        (ncontour < lfsparms->pores_steps_bwd))

                        free_contour(contour_x, contour_y,
                                     contour_ex, contour_ey);

                     print2log("%d,%d RMD\n", minutia->x, minutia->y);


                     if((ret = remove_minutia(i, minutiae)))

                        return(ret);

                     removed = TRUE;
                  }

                  else{

                     dx = contour_x[ncontour-1];
                     dy = contour_y[ncontour-1];

                     free_contour(contour_x, contour_y,
                                  contour_ex, contour_ey);






                     if(search_in_direction(&qx, &qy, &qex, &qey,
                                            minutia->type,
                                            rx, ry, cos_theta, sin_theta,
                                            lfsparms->pores_perp_steps,
                                            bdata, iw, ih)){



                        ret = trace_contour(&contour_x, &contour_y,
                                    &contour_ex, &contour_ey, &ncontour,
                                    lfsparms->pores_steps_fwd,
                                    qx, qy, qx, qy, qex, qey,
                                    SCAN_CLOCKWISE, bdata, iw, ih);


                        if(ret < 0){

                           return(ret);
                        }



                        if((ret == IGNORE) ||
                           (ret == LOOP_FOUND) ||
                           (ncontour < lfsparms->pores_steps_fwd)){

                           if((ret == LOOP_FOUND) ||
                              (ncontour < lfsparms->pores_steps_fwd))

                              free_contour(contour_x, contour_y,
                                           contour_ex, contour_ey);

                           print2log("%d,%d RMA\n", minutia->x, minutia->y);


                           if((ret = remove_minutia(i, minutiae)))

                              return(ret);

                           removed = TRUE;
                        }

                        else{

                           ax = contour_x[ncontour-1];
                           ay = contour_y[ncontour-1];

                           free_contour(contour_x, contour_y,
                                        contour_ex, contour_ey);




                           ret = trace_contour(&contour_x, &contour_y,
                                    &contour_ex, &contour_ey, &ncontour,
                                    lfsparms->pores_steps_bwd,
                                    qx, qy, qx, qy, qex, qey,
                                    SCAN_COUNTER_CLOCKWISE, bdata, iw, ih);


                           if(ret < 0){

                              return(ret);
                           }



                           if((ret == IGNORE) ||
                              (ret == LOOP_FOUND) ||
                              (ncontour < lfsparms->pores_steps_bwd)){

                              if((ret == LOOP_FOUND) ||
                                 (ncontour < lfsparms->pores_steps_bwd))

                                 free_contour(contour_x, contour_y,
                                              contour_ex, contour_ey);

                              print2log("%d,%d RMC\n",
                                        minutia->x, minutia->y);


                              if((ret = remove_minutia(i, minutiae)))

                                 return(ret);

                              removed = TRUE;
                           }

                           else{

                              cx = contour_x[ncontour-1];
                              cy = contour_y[ncontour-1];

                              free_contour(contour_x, contour_y,
                                           contour_ex, contour_ey);



                              ab2 = squared_distance(ax, ay, bx, by);


                              cd2 = squared_distance(cx, cy, dx, dy);


                              if(cd2 > lfsparms->pores_min_dist2){

                                 ratio = ab2 / cd2;


                                 if(ratio <= lfsparms->pores_max_ratio){

                                    print2log("%d,%d ",
                                              minutia->x, minutia->y);
      print2log("R=%d,%d P=%d,%d B=%d,%d D=%d,%d Q=%d,%d A=%d,%d C=%d,%d ",
              rx, ry, px, py, bx, by, dx, dy, qx, qy, ax, ay, cx, cy);
                                    print2log("RMRATIO %f\n", ratio);


                                    if((ret = remove_minutia(i, minutiae)))

                                       return(ret);

                                    removed = TRUE;
                                 }


                              }
                           }
                        }
                     }

                     else{

                        print2log("%d,%d RMQ\n", minutia->x, minutia->y);


                        if((ret = remove_minutia(i, minutiae)))

                           return(ret);

                        removed = TRUE;
                     }
                  }
               }
            }

            else{

               print2log("%d,%d RMP\n", minutia->x, minutia->y);


               if((ret = remove_minutia(i, minutiae)))

                  return(ret);

               removed = TRUE;
            }
         }

      }


      if(!removed)

         i++;


   }


   return(0);
}











































int remove_or_adjust_side_minutiae_V2(MINUTIAE *minutiae,
                 unsigned char *bdata, const int iw, const int ih,
                 int *direction_map, const int mw, const int mh,
                 const LFSPARMS *lfsparms)
{
   int i, j, ret;
   MINUTIA *minutia;
   double pi_factor, theta, sin_theta, cos_theta;
   int *contour_x, *contour_y, *contour_ex, *contour_ey, ncontour;
   int *rot_y, minloc;
   int *minmax_val, *minmax_i, *minmax_type, minmax_alloc, minmax_num;
   double drot_y;
   int bx, by;

   print2log("\nADJUSTING SIDE MINUTIA:\n");



   rot_y = (int *)g_malloc(((lfsparms->side_half_contour << 1) + 1) * sizeof(int));


   pi_factor = M_PI / (double)lfsparms->num_directions;

   i = 0;

   while(i < minutiae->num){

      minutia = minutiae->list[i];



      ret = get_centered_contour(&contour_x, &contour_y,
                         &contour_ex, &contour_ey, &ncontour,
                         lfsparms->side_half_contour,
                         minutia->x, minutia->y, minutia->ex, minutia->ey,
                         bdata, iw, ih);


      if(ret < 0){

         g_free(rot_y);

         return(ret);
      }



      if((ret == LOOP_FOUND) ||
         (ret == IGNORE) ||
         (ret == INCOMPLETE)){

         print2log("%d,%d RM1\n", minutia->x, minutia->y);


         if((ret = remove_minutia(i, minutiae))){

            g_free(rot_y);

            return(ret);
         }


      }

      else{






















         theta = (double)minutia->direction * pi_factor;

         sin_theta = sin(theta);
         cos_theta = cos(theta);

         for(j = 0; j < ncontour; j++){


             drot_y = ((double)contour_x[j] * sin_theta) -
                               ((double)contour_y[j] * cos_theta);


             drot_y = trunc_dbl_precision(drot_y, TRUNC_SCALE);
             rot_y[j] = sround(drot_y);
         }



         if((ret = minmaxs(&minmax_val, &minmax_type, &minmax_i,
                          &minmax_alloc, &minmax_num,
                          rot_y, ncontour))){

            g_free(rot_y);
            free_contour(contour_x, contour_y, contour_ex, contour_ey);

            return(ret);
         }



         if((minmax_num == 1) &&
            (minmax_type[0] == -1)){

            print2log("%d,%d ", minutia->x, minutia->y);


            minutia->x = contour_x[minmax_i[0]];
            minutia->y = contour_y[minmax_i[0]];
            minutia->ex = contour_ex[minmax_i[0]];
            minutia->ey = contour_ey[minmax_i[0]];


            bx = minutia->x/lfsparms->blocksize;
            by = minutia->y/lfsparms->blocksize;
            if(*(direction_map+(by*mw)+bx) == INVALID_DIR){

               if((ret = remove_minutia(i, minutiae))){

                  g_free(rot_y);
                  free_contour(contour_x, contour_y, contour_ex, contour_ey);
                  if(minmax_alloc > 0){
                     g_free(minmax_val);
                     g_free(minmax_type);
                     g_free(minmax_i);
                  }

                  return(ret);
               }



               print2log("RM2\n");
            }
            else{

               i++;
               print2log("AD1 %d,%d\n", minutia->x, minutia->y);
            }

         }

         else if((minmax_num == 3) &&
                 (minmax_type[0] == -1)){

            if(minmax_val[0] < minmax_val[2])
               minloc = minmax_i[0];
            else
               minloc = minmax_i[2];

            print2log("%d,%d ", minutia->x, minutia->y);


            minutia->x = contour_x[minloc];
            minutia->y = contour_y[minloc];
            minutia->ex = contour_ex[minloc];
            minutia->ey = contour_ey[minloc];


            bx = minutia->x/lfsparms->blocksize;
            by = minutia->y/lfsparms->blocksize;
            if(*(direction_map+(by*mw)+bx) == INVALID_DIR){

               if((ret = remove_minutia(i, minutiae))){

                  g_free(rot_y);
                  free_contour(contour_x, contour_y, contour_ex, contour_ey);
                  if(minmax_alloc > 0){
                     g_free(minmax_val);
                     g_free(minmax_type);
                     g_free(minmax_i);
                  }

                  return(ret);
               }



               print2log("RM3\n");
            }
            else{

               i++;
               print2log("AD2 %d,%d\n", minutia->x, minutia->y);
            }
         }

         else{

            print2log("%d,%d RM4\n", minutia->x, minutia->y);


            if((ret = remove_minutia(i, minutiae))){

               g_free(rot_y);
               free_contour(contour_x, contour_y, contour_ex, contour_ey);
               if(minmax_alloc > 0){
                  g_free(minmax_val);
                  g_free(minmax_type);
                  g_free(minmax_i);
               }

               return(ret);
            }


         }


         free_contour(contour_x, contour_y, contour_ex, contour_ey);
         if(minmax_alloc > 0){
            g_free(minmax_val);
            g_free(minmax_type);
            g_free(minmax_i);
         }
      }
   }


   g_free(rot_y);


   return(0);
}

