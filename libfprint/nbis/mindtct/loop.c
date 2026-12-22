








































































#include <stdio.h>
#include <lfs.h>












































int on_loop(const MINUTIA *minutia, const int max_loop_len,
            unsigned char *bdata, const int iw, const int ih)
{
   int ret;
   int *contour_x, *contour_y, *contour_ex, *contour_ey, ncontour;



   ret = trace_contour(&contour_x, &contour_y,
                       &contour_ex, &contour_ey, &ncontour, max_loop_len,
                       minutia->x, minutia->y, minutia->x, minutia->y,
                       minutia->ex, minutia->ey,
                       SCAN_CLOCKWISE, bdata, iw, ih);


   if(ret == IGNORE)
      return(ret);


   if(ret == LOOP_FOUND){
      free_contour(contour_x, contour_y, contour_ex, contour_ey);
      return(LOOP_FOUND);
   }



   if(ret == 0){
      free_contour(contour_x, contour_y, contour_ex, contour_ey);
      return(FALSE);
   }


   return(ret);
}


























int on_island_lake(int **ocontour_x, int **ocontour_y,
                   int **ocontour_ex, int **ocontour_ey, int *oncontour,
                   const MINUTIA *minutia1, const MINUTIA *minutia2,
                   const int max_half_loop,
                   unsigned char *bdata, const int iw, const int ih)
{
   int i, l, ret;
   int *contour1_x, *contour1_y, *contour1_ex, *contour1_ey, ncontour1;
   int *contour2_x, *contour2_y, *contour2_ex, *contour2_ey, ncontour2;
   int *loop_x, *loop_y, *loop_ex, *loop_ey, nloop;




   ret = trace_contour(&contour1_x, &contour1_y,
                       &contour1_ex, &contour1_ey, &ncontour1, max_half_loop,
                       minutia2->x, minutia2->y, minutia1->x, minutia1->y,
                       minutia1->ex, minutia1->ey,
                       SCAN_CLOCKWISE, bdata, iw, ih);


   if(ret == IGNORE)
      return(ret);


   if(ret == LOOP_FOUND){





      ret = trace_contour(&contour2_x, &contour2_y,
                        &contour2_ex, &contour2_ey, &ncontour2, max_half_loop,
                        minutia1->x, minutia1->y, minutia2->x, minutia2->y,
                        minutia2->ex, minutia2->ey,
                        SCAN_CLOCKWISE, bdata, iw, ih);


      if(ret == IGNORE){
         free_contour(contour1_x, contour1_y, contour1_ex, contour1_ey);
         return(ret);
      }


      if(ret == LOOP_FOUND){



         nloop = ncontour1 + ncontour2 + 2;


         if((ret = allocate_contour(&loop_x, &loop_y, &loop_ex, &loop_ey,
                                   nloop))){
            free_contour(contour1_x, contour1_y, contour1_ex, contour1_ey);
            free_contour(contour2_x, contour2_y, contour2_ex, contour2_ey);
            return(ret);
         }


         l = 0;
         loop_x[l] = minutia1->x;
         loop_y[l] = minutia1->y;
         loop_ex[l] = minutia1->ex;
         loop_ey[l++] = minutia1->ey;

         for(i = 0; i < ncontour1; i++){
            loop_x[l] = contour1_x[i];
            loop_y[l] = contour1_y[i];
            loop_ex[l] = contour1_ex[i];
            loop_ey[l++] = contour1_ey[i];
         }

         loop_x[l] = minutia2->x;
         loop_y[l] = minutia2->y;
         loop_ex[l] = minutia2->ex;
         loop_ey[l++] = minutia2->ey;

         for(i = 0; i < ncontour2; i++){
            loop_x[l] = contour2_x[i];
            loop_y[l] = contour2_y[i];
            loop_ex[l] = contour2_ex[i];
            loop_ey[l++] = contour2_ey[i];
         }


         free_contour(contour1_x, contour1_y, contour1_ex, contour1_ey);
         free_contour(contour2_x, contour2_y, contour2_ex, contour2_ey);


         *ocontour_x = loop_x;
         *ocontour_y = loop_y;
         *ocontour_ex = loop_ex;
         *ocontour_ey = loop_ey;
         *oncontour = nloop;


         return(LOOP_FOUND);
      }




      if(ret == 0){

         free_contour(contour1_x, contour1_y, contour1_ex, contour1_ey);
         free_contour(contour2_x, contour2_y, contour2_ex, contour2_ey);

         return(FALSE);
      }


      free_contour(contour1_x, contour1_y, contour1_ex, contour1_ey);
      return(ret);
   }




   if(ret == 0){
      free_contour(contour1_x, contour1_y, contour1_ex, contour1_ey);

      return(FALSE);
   }


   return(ret);
}



















int on_hook(const MINUTIA *minutia1, const MINUTIA *minutia2,
            const int max_hook_len,
            unsigned char *bdata, const int iw, const int ih)
{
   int ret;
   int *contour_x, *contour_y, *contour_ex, *contour_ey, ncontour;









   ret = trace_contour(&contour_x, &contour_y,
                       &contour_ex, &contour_ey, &ncontour, max_hook_len,
                       minutia2->x, minutia2->y, minutia1->ex, minutia1->ey,
                       minutia1->x, minutia1->y,
                       SCAN_CLOCKWISE, bdata, iw, ih);


   if(ret == IGNORE)
      return(ret);


   if(ret == LOOP_FOUND){
      free_contour(contour_x, contour_y, contour_ex, contour_ey);
      return(HOOK_FOUND);
   }


   if(ret != 0)
      return(ret);







   free_contour(contour_x, contour_y, contour_ex, contour_ey);



   ret = trace_contour(&contour_x, &contour_y,
                       &contour_ex, &contour_ey, &ncontour, max_hook_len,
                       minutia2->x, minutia2->y, minutia1->ex, minutia1->ey,
                       minutia1->x, minutia1->y,
                       SCAN_COUNTER_CLOCKWISE, bdata, iw, ih);


   if(ret == IGNORE)
      return(ret);


   if(ret == LOOP_FOUND){
      free_contour(contour_x, contour_y, contour_ex, contour_ey);
      return(HOOK_FOUND);
   }




   if(ret == 0){
      free_contour(contour_x, contour_y, contour_ex, contour_ey);

      return(FALSE);
   }


   return(ret);
}





















int is_loop_clockwise(const int *contour_x, const int *contour_y,
                         const int ncontour, const int default_ret)
{
   int ret;
   int *chain, nchain;


   if((ret = chain_code_loop(&chain, &nchain,
                             contour_x, contour_y, ncontour)))

      return(ret);


   if(nchain == 0){



      return(default_ret);
   }




   ret = is_chain_clockwise(chain, nchain, default_ret);


   g_free(chain);
   return(ret);
}

























































int process_loop_V2(MINUTIAE *minutiae,
             const int *contour_x, const int *contour_y,
             const int *contour_ex, const int *contour_ey, const int ncontour,
             unsigned char *bdata, const int iw, const int ih,
             int *plow_flow_map, const LFSPARMS *lfsparms)
{
   int idir, type, appearing;
   double min_dist, max_dist;
   int min_fr, max_fr, min_to, max_to;
   int mid_x, mid_y, mid_pix;
   int feature_pix;
   int ret;
   MINUTIA *minutia;
   int fmapval;
   double reliability;


   if(ncontour <= 0)
      return(0);


   if(ncontour > lfsparms->min_loop_len){

      feature_pix = *(bdata + (contour_y[0] * iw) + contour_x[0]);



      get_loop_aspect(&min_fr, &min_to, &min_dist,
                      &max_fr, &max_to, &max_dist,
                      contour_x, contour_y, ncontour);



      if((min_dist < lfsparms->min_loop_aspect_dist) ||
         ((max_dist/min_dist) >= lfsparms->min_loop_aspect_ratio)){





         mid_x = (contour_x[max_fr]+contour_x[max_to])>>1;
         mid_y = (contour_y[max_fr]+contour_y[max_to])>>1;
         mid_pix = *(bdata + (mid_y * iw) + mid_x);

         if(mid_pix == feature_pix){





            idir = line2direction(contour_x[max_fr], contour_y[max_fr],
                                  contour_x[max_to], contour_y[max_to],
                                  lfsparms->num_directions);

            type = minutia_type(feature_pix);

            if((appearing = is_minutia_appearing(
                           contour_x[max_fr], contour_y[max_fr],
                           contour_ex[max_fr], contour_ey[max_fr])) < 0){

               return(appearing);
            }


            fmapval = *(plow_flow_map+(contour_y[max_fr]*iw)+
                                          contour_x[max_fr]);


            if(fmapval)
               reliability = MEDIUM_RELIABILITY;
            else

               reliability = HIGH_RELIABILITY;


            if((ret = create_minutia(&minutia,
                                    contour_x[max_fr], contour_y[max_fr],
                                    contour_ex[max_fr], contour_ey[max_fr],
                                    idir, reliability,
                                    type, appearing, LOOP_ID))){

               return(ret);
            }


            ret = update_minutiae(minutiae, minutia, bdata, iw, ih, lfsparms);


            if(ret == IGNORE)

               free_minutia(minutia);






            idir += lfsparms->num_directions;
            idir %= (lfsparms->num_directions<<1);




            if((appearing = is_minutia_appearing(
                           contour_x[max_to], contour_y[max_to],
                           contour_ex[max_to], contour_ey[max_to])) < 0){

               return(appearing);
            }


            fmapval = *(plow_flow_map+(contour_y[max_to]*iw)+
                                          contour_x[max_to]);


            if(fmapval)
               reliability = MEDIUM_RELIABILITY;
            else

               reliability = HIGH_RELIABILITY;


            if((ret = create_minutia(&minutia,
                                    contour_x[max_to], contour_y[max_to],
                                    contour_ex[max_to], contour_ey[max_to],
                                    idir, reliability,
                                    type, appearing, LOOP_ID))){

               return(ret);
            }



            ret = update_minutiae(minutiae, minutia, bdata, iw, ih, lfsparms);


            if(ret == IGNORE)

               free_minutia(minutia);


            return(0);

         }
      }
   }



   ret = fill_loop(contour_x, contour_y, ncontour, bdata, iw, ih);


   return(ret);
}




















void get_loop_aspect(int *omin_fr, int *omin_to, double *omin_dist,
              int *omax_fr, int *omax_to, double *omax_dist,
              const int *contour_x, const int *contour_y, const int ncontour)
{
   int halfway, limit;
   int i, j;
   double dist;
   double min_dist, max_dist;
   int min_i, max_i, min_j, max_j;


   halfway = ncontour>>1;



   i = 0;
   j = halfway;

   dist = squared_distance(contour_x[i], contour_y[i],
                           contour_x[j], contour_y[j]);


   min_dist = dist;
   min_i = i;
   min_j = j;
   max_dist = dist;
   max_i = i;
   max_j = j;

   i++;

   j++;
   j %= ncontour;









   if(ncontour % 2)

      limit = ncontour;

   else

      limit = halfway;


   while(i < limit){

      dist = squared_distance(contour_x[i], contour_y[i],
                              contour_x[j], contour_y[j]);

      if(dist < min_dist){
         min_dist = dist;
         min_i = i;
         min_j = j;
      }
      if(dist > max_dist){
         max_dist = dist;
         max_i = i;
         max_j = j;
      }

      i++;

      j++;
      j %= ncontour;
   }


   *omin_fr = min_i;
   *omin_to = min_j;
   *omin_dist = min_dist;
   *omax_fr = max_i;
   *omax_to = max_j;
   *omax_dist = max_dist;
}

























int fill_loop(const int *contour_x, const int *contour_y,
                 const int ncontour, unsigned char *bdata,
                 const int iw, const int ih)
{
    SHAPE *shape;
    int ret, i, j, x, nx, y;
    int lastj;
    int next_pix, feature_pix, edge_pix;


    if((ret = shape_from_contour(&shape, contour_x, contour_y, ncontour)))

       return(ret);



    feature_pix = *(bdata+(contour_y[0]*iw)+contour_x[0]);



    if(feature_pix)
       edge_pix = 0;
    else
       edge_pix = 1;


    for(i = 0; i < shape->nrows; i++){

       y = shape->rows[i]->y;




       if(shape->rows[i]->npts < 1){

          free_shape(shape);
          fprintf(stderr,
          "WARNING : fill_loop : unexpected shape, preempting loop fill\n");

          return(0);
       }


       j = 0;

       x = shape->rows[i]->xs[j];

       *(bdata+(y*iw)+x) = edge_pix;

       lastj = shape->rows[i]->npts - 1;

       while(j < lastj){










          x++;
          next_pix = *(bdata+(y*iw)+x);


          if(next_pix == edge_pix){


             j++;


             x = shape->rows[i]->xs[j];
             *(bdata+(y*iw)+x) = edge_pix;


          }



          else{

             j++;




             nx = shape->rows[i]->xs[j];



             fill_partial_row(edge_pix, x, nx, y, bdata, iw, ih);
         }





     }
   }

   free_shape(shape);


   return(0);
}



















void fill_partial_row(const int fill_pix, const int frx, const int tox,
          const int y, unsigned char *bdata, const int iw, const int ih)
{
   int x;
   unsigned char *bptr;


   bptr = bdata+(y*iw)+frx;



   for(x = frx; x <= tox; x++){

      *bptr = fill_pix;

      bptr++;
   }
}








































void flood_fill4(const int fill_pix, const int x, const int y,
                 unsigned char *bdata, const int iw, const int ih)
{
   unsigned char *pptr;
   int y_north, y_south, x_east, x_west;


   pptr =  bdata + (y*iw) + x;

   if(*pptr != fill_pix){

      *pptr = fill_pix;




      y_north = y-1;
      y_south = y+1;
      x_west = x-1;
      x_east = x+1;


      if(y_north >= 0)
         flood_fill4(fill_pix, x, y_north, bdata, iw, ih);


      if(x_east < iw)
         flood_fill4(fill_pix, x_east, y, bdata, iw, ih);


      if(y_south < ih)
         flood_fill4(fill_pix, x, y_south, bdata, iw, ih);


      if(x_west >= 0)
         flood_fill4(fill_pix, x_west, y, bdata, iw, ih);
   }


}
