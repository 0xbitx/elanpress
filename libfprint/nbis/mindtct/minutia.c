



































































































#include <stdio.h>
#include <lfs.h>














int alloc_minutiae(MINUTIAE **ominutiae, const int DEFAULT_BOZORTH_MINUTIAE)
{
   MINUTIAE *minutiae;

   minutiae = (MINUTIAE *)g_malloc(sizeof(MINUTIAE));
   minutiae->list = (MINUTIA **)g_malloc(DEFAULT_BOZORTH_MINUTIAE * sizeof(MINUTIA *));

   minutiae->alloc = DEFAULT_BOZORTH_MINUTIAE;
   minutiae->num = 0;

   *ominutiae = minutiae;
   return(0);
}
















int realloc_minutiae(MINUTIAE *minutiae, const int incr_minutiae)
{
   minutiae->alloc += incr_minutiae;
   minutiae->list = (MINUTIA **)g_realloc(minutiae->list,
                                          minutiae->alloc * sizeof(MINUTIA *));

   return(0);
}















































int detect_minutiae_V2(MINUTIAE *minutiae,
            unsigned char *bdata, const int iw, const int ih,
            int *direction_map, int *low_flow_map, int *high_curve_map,
            const int mw, const int mh,
            const LFSPARMS *lfsparms)
{
   int ret;
   int *pdirection_map, *plow_flow_map, *phigh_curve_map;


   if((ret = pixelize_map(&pdirection_map, iw, ih, direction_map, mw, mh,
                         lfsparms->blocksize))){
      return(ret);
   }

   if((ret = pixelize_map(&plow_flow_map, iw, ih, low_flow_map, mw, mh,
                         lfsparms->blocksize))){
      g_free(pdirection_map);
      return(ret);
   }

   if((ret = pixelize_map(&phigh_curve_map, iw, ih, high_curve_map, mw, mh,
                         lfsparms->blocksize))){
      g_free(pdirection_map);
      g_free(plow_flow_map);
      return(ret);
   }

   if((ret = scan4minutiae_horizontally_V2(minutiae, bdata, iw, ih,
                 pdirection_map, plow_flow_map, phigh_curve_map, lfsparms))){
      g_free(pdirection_map);
      g_free(plow_flow_map);
      g_free(phigh_curve_map);
      return(ret);
   }

   if((ret = scan4minutiae_vertically_V2(minutiae, bdata, iw, ih,
                 pdirection_map, plow_flow_map, phigh_curve_map, lfsparms))){
      g_free(pdirection_map);
      g_free(plow_flow_map);
      g_free(phigh_curve_map);
      return(ret);
   }


   g_free(pdirection_map);
   g_free(plow_flow_map);
   g_free(phigh_curve_map);


   return(0);
}




















int update_minutiae(MINUTIAE *minutiae, MINUTIA *minutia,
                   unsigned char *bdata, const int iw, const int ih,
                   const LFSPARMS *lfsparms)
{
   int i, ret, dy, dx, delta_dir;
   int qtr_ndirs, full_ndirs;



   if(minutiae->num >= minutiae->alloc){
      if((ret = realloc_minutiae(minutiae, MAX_MINUTIAE)))
         return(ret);
   }





   qtr_ndirs = lfsparms->num_directions>>2;


   full_ndirs = lfsparms->num_directions<<1;


   if(minutiae->num > 0){

      for(i = 0; i < minutiae->num; i++){


         dx = abs(minutiae->list[i]->x - minutia->x);
         if(dx < lfsparms->max_minutia_delta){


            dy = abs(minutiae->list[i]->y - minutia->y);
            if(dy < lfsparms->max_minutia_delta){

               if(minutiae->list[i]->type == minutia->type){



                  delta_dir = abs(minutiae->list[i]->direction -
                                  minutia->direction);
                  delta_dir = min(delta_dir, full_ndirs-delta_dir);

                  if(delta_dir <= qtr_ndirs){


                     if((dx==0) && (dy==0)){


                        return(IGNORE);
                     }




                     if(search_contour(minutia->x, minutia->y,
                               lfsparms->max_minutia_delta,
                               minutiae->list[i]->x, minutiae->list[i]->y,
                               minutiae->list[i]->ex, minutiae->list[i]->ey,
                               SCAN_CLOCKWISE, bdata, iw, ih)){



                        return(IGNORE);
                     }



                     if(search_contour(minutia->x, minutia->y,
                               lfsparms->max_minutia_delta,
                               minutiae->list[i]->x, minutiae->list[i]->y,
                               minutiae->list[i]->ex, minutiae->list[i]->ey,
                               SCAN_COUNTER_CLOCKWISE, bdata, iw, ih)){



                        return(IGNORE);
                     }






                  }
               }
            }
         }
      }
   }


   minutiae->list[minutiae->num] = minutia;
   (minutiae->num)++;



   return(0);
}























int update_minutiae_V2(MINUTIAE *minutiae, MINUTIA *minutia,
                   const int scan_dir, const int dmapval,
                   unsigned char *bdata, const int iw, const int ih,
                   const LFSPARMS *lfsparms)
{
   int i, ret, dy, dx, delta_dir;
   int qtr_ndirs, full_ndirs;
   int map_scan_dir;



   if(minutiae->num >= minutiae->alloc){
      if((ret = realloc_minutiae(minutiae, MAX_MINUTIAE)))
         return(ret);
   }





   qtr_ndirs = lfsparms->num_directions>>2;


   full_ndirs = lfsparms->num_directions<<1;


   if(minutiae->num > 0){

      for(i = minutiae->num-1; i >= 0; i--){


         dx = abs(minutiae->list[i]->x - minutia->x);
         if(dx < lfsparms->max_minutia_delta){


            dy = abs(minutiae->list[i]->y - minutia->y);
            if(dy < lfsparms->max_minutia_delta){

               if(minutiae->list[i]->type == minutia->type){



                  delta_dir = abs(minutiae->list[i]->direction -
                                  minutia->direction);
                  delta_dir = min(delta_dir, full_ndirs-delta_dir);

                  if(delta_dir <= qtr_ndirs){


                     if((dx==0) && (dy==0)){


                        return(IGNORE);
                     }




                     if(search_contour(minutia->x, minutia->y,
                               lfsparms->max_minutia_delta,
                               minutiae->list[i]->x, minutiae->list[i]->y,
                               minutiae->list[i]->ex, minutiae->list[i]->ey,
                               SCAN_CLOCKWISE, bdata, iw, ih) ||
                        search_contour(minutia->x, minutia->y,
                               lfsparms->max_minutia_delta,
                               minutiae->list[i]->x, minutiae->list[i]->y,
                               minutiae->list[i]->ex, minutiae->list[i]->ey,
                               SCAN_COUNTER_CLOCKWISE, bdata, iw, ih)){

                        if(dmapval >= 0){


                           map_scan_dir = choose_scan_direction(dmapval,
                                                    lfsparms->num_directions);


                           if(map_scan_dir == scan_dir){


                              if((ret = remove_minutia(i, minutiae))){
                                 return(ret);
                              }

                           }
                           else



                              return(IGNORE);
                        }
                        else{





                           return(IGNORE);
                        }
                     }






                  }
               }
            }
         }
      }
   }



   minutiae->list[minutiae->num] = minutia;
   (minutiae->num)++;



   return(0);
}
















int sort_minutiae_y_x(MINUTIAE *minutiae, const int iw, const int ih)
{
   int *ranks, *order;
   int i, ret;
   MINUTIA **newlist;



   ranks = (int *)g_malloc(minutiae->num * sizeof(int));


   for(i = 0; i < minutiae->num; i++)
      ranks[i] = (minutiae->list[i]->y * iw) + minutiae->list[i]->x;


   if((ret = sort_indices_int_inc(&order, ranks, minutiae->num))){
      g_free(ranks);
      return(ret);
   }


   newlist = (MINUTIA **)g_malloc(minutiae->num * sizeof(MINUTIA *));


   for(i = 0; i < minutiae->num; i++)
      newlist[i] = minutiae->list[order[i]];


   g_free(minutiae->list);

   minutiae->list = newlist;


   g_free(order);
   g_free(ranks);


   return(0);
}
















int sort_minutiae_x_y(MINUTIAE *minutiae, const int iw, const int ih)
{
   int *ranks, *order;
   int i, ret;
   MINUTIA **newlist;



   ranks = (int *)g_malloc(minutiae->num * sizeof(int));


   for(i = 0; i < minutiae->num; i++)
      ranks[i] = (minutiae->list[i]->x * iw) + minutiae->list[i]->y;


   if((ret = sort_indices_int_inc(&order, ranks, minutiae->num))){
      g_free(ranks);
      return(ret);
   }


   newlist = (MINUTIA **)g_malloc(minutiae->num * sizeof(MINUTIA *));


   for(i = 0; i < minutiae->num; i++)
      newlist[i] = minutiae->list[order[i]];


   g_free(minutiae->list);

   minutiae->list = newlist;


   g_free(order);
   g_free(ranks);


   return(0);
}
















int rm_dup_minutiae(MINUTIAE *minutiae)
{
   int i, ret;
   MINUTIA *minutia1, *minutia2;




   for(i = minutiae->num-1; i > 0; i--){
      minutia1 = minutiae->list[i];
      minutia2 = minutiae->list[i-1];

      if((minutia1->x == minutia2->x) &&
         (minutia1->y == minutia2->y)){

         if((ret = remove_minutia(i-1, minutiae)))
            return(ret);

      }
   }


   return(0);
}




























































int create_minutia(MINUTIA **ominutia, const int x_loc, const int y_loc,
                   const int x_edge, const int y_edge, const int idir,
                   const double reliability,
                   const int type, const int appearing, const int feature_id)
{
   MINUTIA *minutia;


   minutia = (MINUTIA *)g_malloc(sizeof(MINUTIA));


   minutia->x = x_loc;
   minutia->y = y_loc;
   minutia->ex = x_edge;
   minutia->ey = y_edge;
   minutia->direction = idir;
   minutia->reliability = reliability;
   minutia->type = type;
   minutia->appearing = appearing;
   minutia->feature_id = feature_id;
   minutia->nbrs = (int *)NULL;
   minutia->ridge_counts = (int *)NULL;
   minutia->num_nbrs = 0;


   *ominutia = minutia;

   return(0);
}









void free_minutiae(MINUTIAE *minutiae)
{
   int i;


   for(i = 0; i < minutiae->num; i++)
      free_minutia(minutiae->list[i]);

   g_free(minutiae->list);


   g_free(minutiae);
}









void free_minutia(MINUTIA *minutia)
{

   if(minutia->nbrs != (int *)NULL)
      g_free(minutia->nbrs);
   if(minutia->ridge_counts != (int *)NULL)
      g_free(minutia->ridge_counts);


   g_free(minutia);
}















int remove_minutia(const int index, MINUTIAE *minutiae)
{
   int fr, to;


   if((index < 0) && (index >= minutiae->num)){
      fprintf(stderr, "ERROR : remove_minutia : index out of range\n");
      return(-380);
   }


   free_minutia(minutiae->list[index]);



   for(to = index, fr = index+1; fr < minutiae->num; to++, fr++)
      minutiae->list[to] = minutiae->list[fr];


   minutiae->num--;


   return(0);
}




































int minutia_type(const int feature_pix)
{
   int type;


   if(feature_pix == 0)

      type = BIFURCATION;

   else

      type = RIDGE_ENDING;


   return(type);
}




















int is_minutia_appearing(const int x_loc, const int y_loc,
                         const int x_edge, const int y_edge)
{




   if(x_edge < x_loc)
      return(APPEARING);

   if(x_edge > x_loc)
      return(DISAPPEARING);



   if(y_edge < y_loc)
      return(APPEARING);

   if(y_edge > y_loc)
      return(DISAPPEARING);


   fprintf(stderr,
           "ERROR : is_minutia_appearing : bad configuration of pixels\n");
   return(-240);
}















int choose_scan_direction(const int imapval, const int ndirs)
{
   int qtr_ndirs;


   qtr_ndirs = ndirs>>2;




   if((imapval <= qtr_ndirs) || (imapval > (qtr_ndirs*3)))
      return(SCAN_HORIZONTAL);



   else
      return(SCAN_VERTICAL);

}
















































































int scan4minutiae_horizontally_V2(MINUTIAE *minutiae,
                unsigned char *bdata, const int iw, const int ih,
                int *pdirection_map, int *plow_flow_map, int *phigh_curve_map,
                const LFSPARMS *lfsparms)
{
   int sx, sy, ex, ey, cx, cy, x2;
   unsigned char *p1ptr, *p2ptr;
   int possible[NFEATURES], nposs;
   int ret;


   sx = 0;
   ex = iw;
   sy = 0;
   ey = ih;


   cy = sy;

   while(cy+1 < ey){

      cx = sx;

      while(cx < ex){


         p1ptr = bdata+(cy*iw)+cx;
         p2ptr = bdata+((cy+1)*iw)+cx;


         if(match_1st_pair(*p1ptr, *p2ptr, possible, &nposs)){

            cx++;
            p1ptr++;
            p2ptr++;

            if(cx < ex){


               if(match_2nd_pair(*p1ptr, *p2ptr, possible, &nposs)){

                  x2 = cx;

                  skip_repeated_horizontal_pair(&cx, ex, &p1ptr, &p2ptr,
                                                    iw, ih);

                  if(cx < ex){


                     if(match_3rd_pair(*p1ptr, *p2ptr, possible, &nposs)){

                        if((ret = process_horizontal_scan_minutia_V2(minutiae,
                                         cx, cy, x2, possible[0],
                                         bdata, iw, ih, pdirection_map,
                                         plow_flow_map, phigh_curve_map,
                                         lfsparms))){



                           if(ret < 0)
                              return(ret);

                        }
                     }





                     if(*p1ptr != *p2ptr){


                        cx--;
                     }





                  }
               }




            }
         }

         else{

            cx++;
         }
      }

      cy++;
   }


   return(0);
}



















































int scan4minutiae_vertically_V2(MINUTIAE *minutiae,
                unsigned char *bdata, const int iw, const int ih,
                int *pdirection_map, int *plow_flow_map, int *phigh_curve_map,
                const LFSPARMS *lfsparms)
{
   int sx, sy, ex, ey, cx, cy, y2;
   unsigned char *p1ptr, *p2ptr;
   int possible[NFEATURES], nposs;
   int ret;


   sx = 0;
   ex = iw;
   sy = 0;
   ey = ih;


   cx = sx;

   while(cx+1 < ex){

      cy = sy;

      while(cy < ey){


         p1ptr = bdata+(cy*iw)+cx;
         p2ptr = p1ptr+1;


         if(match_1st_pair(*p1ptr, *p2ptr, possible, &nposs)){

            cy++;
            p1ptr+=iw;
            p2ptr+=iw;

            if(cy < ey){


               if(match_2nd_pair(*p1ptr, *p2ptr, possible, &nposs)){

                  y2 = cy;

                  skip_repeated_vertical_pair(&cy, ey, &p1ptr, &p2ptr,
                                                  iw, ih);

                  if(cy < ey){


                     if(match_3rd_pair(*p1ptr, *p2ptr, possible, &nposs)){

                        if((ret = process_vertical_scan_minutia_V2(minutiae,
                                         cx, cy, y2, possible[0],
                                         bdata, iw, ih, pdirection_map,
                                         plow_flow_map, phigh_curve_map,
                                         lfsparms))){



                           if(ret < 0)
                              return(ret);

                        }
                     }





                     if(*p1ptr != *p2ptr){


                        cy--;
                     }





                  }
               }




            }
         }

         else{

            cy++;
         }
      }

      cx++;
   }


   return(0);
}
















































































































































































































































int process_horizontal_scan_minutia_V2(MINUTIAE *minutiae,
                 const int cx, const int cy,
                 const int x2, const int feature_id,
                 unsigned char *bdata, const int iw, const int ih,
                 int *pdirection_map, int *plow_flow_map, int *phigh_curve_map,
                 const LFSPARMS *lfsparms)
{
   MINUTIA *minutia;
   int x_loc, y_loc;
   int x_edge, y_edge;
   int idir, ret;
   int dmapval, fmapval, cmapval;
   double reliability;




   x_loc = (cx + x2)>>1;


   x_edge = x_loc;




   if(g_feature_patterns[feature_id].appearing){

      y_loc = cy+1;

      y_edge = cy;
   }

   else{

      y_loc = cy;

      y_edge = cy+1;
   }

   dmapval = *(pdirection_map+(y_loc*iw)+x_loc);
   fmapval = *(plow_flow_map+(y_loc*iw)+x_loc);
   cmapval = *(phigh_curve_map+(y_loc*iw)+x_loc);


   if(dmapval == INVALID_DIR)

      return(IGNORE);


   if(cmapval){

      if((ret = adjust_high_curvature_minutia_V2(&idir, &x_loc, &y_loc,
                           &x_edge, &y_edge, x_loc, y_loc, x_edge, y_edge,
                           bdata, iw, ih, plow_flow_map, minutiae, lfsparms))){

         return(ret);
      }

   }

   else{

      idir = get_low_curvature_direction(SCAN_HORIZONTAL,
                     g_feature_patterns[feature_id].appearing, dmapval,
                     lfsparms->num_directions);
   }


   if(fmapval)
      reliability = MEDIUM_RELIABILITY;
   else


      reliability = HIGH_RELIABILITY;


   if((ret = create_minutia(&minutia, x_loc, y_loc, x_edge, y_edge, idir,
                     reliability,
                     g_feature_patterns[feature_id].type,
                     g_feature_patterns[feature_id].appearing, feature_id)))

      return(ret);


   ret = update_minutiae_V2(minutiae, minutia, SCAN_HORIZONTAL,
                            dmapval, bdata, iw, ih, lfsparms);


   if(ret != 0)

      free_minutia(minutia);


   return(0);
}

























































int process_vertical_scan_minutia_V2(MINUTIAE *minutiae,
                 const int cx, const int cy,
                 const int y2, const int feature_id,
                 unsigned char *bdata, const int iw, const int ih,
                 int *pdirection_map, int *plow_flow_map, int *phigh_curve_map,
                 const LFSPARMS *lfsparms)
{
   MINUTIA *minutia;
   int x_loc, y_loc;
   int x_edge, y_edge;
   int idir, ret;
   int dmapval, fmapval, cmapval;
   double reliability;




   if(g_feature_patterns[feature_id].appearing){

      x_loc = cx+1;

      x_edge = cx;
   }

   else{

      x_loc = cx;

      x_edge = cx+1;
   }




   y_loc = (cy + y2)>>1;

   y_edge = y_loc;

   dmapval = *(pdirection_map+(y_loc*iw)+x_loc);
   fmapval = *(plow_flow_map+(y_loc*iw)+x_loc);
   cmapval = *(phigh_curve_map+(y_loc*iw)+x_loc);


   if(dmapval == INVALID_DIR)

      return(IGNORE);


   if(cmapval){

      if((ret = adjust_high_curvature_minutia_V2(&idir, &x_loc, &y_loc,
                           &x_edge, &y_edge, x_loc, y_loc, x_edge, y_edge,
                           bdata, iw, ih, plow_flow_map, minutiae, lfsparms))){

         return(ret);
      }

   }

   else{

      idir = get_low_curvature_direction(SCAN_VERTICAL,
                     g_feature_patterns[feature_id].appearing, dmapval,
                     lfsparms->num_directions);
   }


   if(fmapval)
      reliability = MEDIUM_RELIABILITY;
   else


      reliability = HIGH_RELIABILITY;


   if((ret = create_minutia(&minutia, x_loc, y_loc, x_edge, y_edge, idir,
                     reliability,
                     g_feature_patterns[feature_id].type,
                     g_feature_patterns[feature_id].appearing, feature_id)))

      return(ret);


   ret = update_minutiae_V2(minutiae, minutia, SCAN_VERTICAL,
                            dmapval, bdata, iw, ih, lfsparms);


   if(ret != 0)

      free_minutia(minutia);


   return(0);
}











































































int adjust_high_curvature_minutia_V2(int *oidir, int *ox_loc, int *oy_loc,
              int *ox_edge, int *oy_edge,
              const int x_loc, const int y_loc,
              const int x_edge, const int y_edge,
              unsigned char *bdata, const int iw, const int ih,
              int *plow_flow_map, MINUTIAE *minutiae, const LFSPARMS *lfsparms)
{
   int ret;
   int *contour_x, *contour_y, *contour_ex, *contour_ey, ncontour;
   int min_i;
   double min_theta;
   int feature_pix;
   int mid_x, mid_y, mid_pix;
   int idir;
   int half_contour, angle_edge;


   half_contour = lfsparms->high_curve_half_contour;





   angle_edge = half_contour>>1;


   feature_pix = *(bdata + (y_loc * iw) + x_loc);


   if((ret = get_high_curvature_contour(&contour_x, &contour_y,
                         &contour_ex, &contour_ey, &ncontour, half_contour,
                         x_loc, y_loc, x_edge, y_edge, bdata, iw, ih))){







      if(ret == LOOP_FOUND){





















         if((ret = is_loop_clockwise(contour_x, contour_y, ncontour, TRUE))){

            free_contour(contour_x, contour_y, contour_ex, contour_ey);

            if(ret < 0)

               return(ret);

            return(IGNORE);
         }




         ret = process_loop_V2(minutiae, contour_x, contour_y,
                            contour_ex, contour_ey, ncontour,
                            bdata, iw, ih, plow_flow_map, lfsparms);





         free_contour(contour_x, contour_y, contour_ex, contour_ey);


         if(ret == 0)



            return(IGNORE);



         return(ret);
      }



      return(ret);
   }




   if(ncontour == 0)
      return(IGNORE);





   if((ret = min_contour_theta(&min_i, &min_theta, angle_edge,
                              contour_x, contour_y, ncontour))){

      free_contour(contour_x, contour_y, contour_ex, contour_ey);


      return(ret);
   }


   if(min_theta >= lfsparms->max_high_curve_theta){

      free_contour(contour_x, contour_y, contour_ex, contour_ey);

      return(IGNORE);
   }




   mid_x = (contour_x[min_i-angle_edge] + contour_x[min_i+angle_edge])>>1;
   mid_y = (contour_y[min_i-angle_edge] + contour_y[min_i+angle_edge])>>1;
   mid_pix = *(bdata + (mid_y * iw) + mid_x);

   if(mid_pix != feature_pix){

      free_contour(contour_x, contour_y, contour_ex, contour_ey);

      return(IGNORE);
   }



   idir = line2direction(contour_x[min_i], contour_y[min_i],
                         mid_x, mid_y, lfsparms->num_directions);


   *oidir = idir;
   *ox_loc = contour_x[min_i];
   *oy_loc = contour_y[min_i];
   *ox_edge = contour_ex[min_i];
   *oy_edge = contour_ey[min_i];


   free_contour(contour_x, contour_y, contour_ex, contour_ey);


   return(0);
}

















int get_low_curvature_direction(const int scan_dir, const int appearing,
                                const int imapval, const int ndirs)
{
   int idir;


   idir = imapval;







   if(imapval <= (ndirs>>1)){

      if(scan_dir == SCAN_HORIZONTAL){

         if(appearing){








            idir += ndirs;
         }










      }


      else{

         if(!appearing){








            idir += ndirs;
         }










      }
   }



   else{

      if(scan_dir == SCAN_HORIZONTAL){

         if(!appearing){








            idir += ndirs;
         }










      }


      else{

         if(!appearing){








            idir += ndirs;
         }










      }
   }


   return(idir);
}

