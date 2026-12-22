







































































#include <stdio.h>
#include <lfs.h>






























int allocate_contour(int **ocontour_x, int **ocontour_y,
                     int **ocontour_ex, int **ocontour_ey, const int ncontour)
{
   int *contour_x, *contour_y, *contour_ex, *contour_ey;

   ASSERT_SIZE_MUL(ncontour, sizeof(int));


   contour_x = (int *)g_malloc(ncontour * sizeof(int));


   contour_y = (int *)g_malloc(ncontour * sizeof(int));


   contour_ex = (int *)g_malloc(ncontour * sizeof(int));


   contour_ey = (int *)g_malloc(ncontour * sizeof(int));


   *ocontour_x = contour_x;
   *ocontour_y = contour_y;
   *ocontour_ex = contour_ex;
   *ocontour_ey = contour_ey;


   return(0);
}



















void free_contour(int *contour_x, int *contour_y,
                  int *contour_ex, int *contour_ey)
{
   g_free(contour_x);
   g_free(contour_y);
   g_free(contour_ex);
   g_free(contour_ey);
}









































int get_high_curvature_contour(int **ocontour_x, int **ocontour_y,
                 int **ocontour_ex, int **ocontour_ey, int *oncontour,
                 const int half_contour,
                 const int x_loc, const int y_loc,
                 const int x_edge, const int y_edge,
                 unsigned char *bdata, const int iw, const int ih)
{
   int max_contour;
   int *half1_x, *half1_y, *half1_ex, *half1_ey, nhalf1;
   int *half2_x, *half2_y, *half2_ex, *half2_ey, nhalf2;
   int *contour_x, *contour_y, *contour_ex, *contour_ey, ncontour;
   int i, j, ret;



   max_contour = (half_contour<<1) + 1;


   *oncontour = 0;


   if((ret = trace_contour(&half1_x, &half1_y, &half1_ex, &half1_ey, &nhalf1,
                  half_contour, x_loc, y_loc, x_loc, y_loc, x_edge, y_edge,
                  SCAN_CLOCKWISE, bdata, iw, ih))){


      if(ret == IGNORE)

         return(0);


      if(ret == LOOP_FOUND){




         ncontour = nhalf1+1;

         if((ret = allocate_contour(&contour_x, &contour_y,
                                   &contour_ex, &contour_ey, ncontour))){


            free_contour(half1_x, half1_y, half1_ex, half1_ey);

            return(ret);
         }



         contour_x[0] = x_loc;
         contour_y[0] = y_loc;
         contour_ex[0] = x_edge;
         contour_ey[0] = y_edge;


         for(i = 1, j = nhalf1-1; i < ncontour; i++, j--){
             contour_x[i] = half1_x[j];
             contour_y[i] = half1_y[j];
             contour_ex[i] = half1_ex[j];
             contour_ey[i] = half1_ey[j];
         }


         free_contour(half1_x, half1_y, half1_ex, half1_ey);


         *ocontour_x = contour_x;
         *ocontour_y = contour_y;
         *ocontour_ex = contour_ex;
         *ocontour_ey = contour_ey;
         *oncontour = ncontour;


         return(LOOP_FOUND);
      }



      return(ret);
   }


   if(nhalf1 < half_contour){

      free_contour(half1_x, half1_y, half1_ex, half1_ey);

      return(0);
   }





   if((ret = trace_contour(&half2_x, &half2_y, &half2_ex, &half2_ey, &nhalf2,
                  half_contour, half1_x[nhalf1-1], half1_y[nhalf1-1],
                  x_loc, y_loc, x_edge, y_edge,
                 SCAN_COUNTER_CLOCKWISE, bdata, iw, ih))){


      if(ret == IGNORE){

         free_contour(half1_x, half1_y, half1_ex, half1_ey);

         return(0);
      }


      if(ret != LOOP_FOUND){

         free_contour(half1_x, half1_y, half1_ex, half1_ey);

         return(ret);
      }
   }


   if((ret != LOOP_FOUND) && (nhalf2 < half_contour)){

      free_contour(half1_x, half1_y, half1_ex, half1_ey);
      free_contour(half2_x, half2_y, half2_ex, half2_ey);

      return(0);
   }








   if((ret = allocate_contour(&contour_x, &contour_y,
                             &contour_ex, &contour_ey, max_contour))){


      free_contour(half1_x, half1_y, half1_ex, half1_ey);
      free_contour(half2_x, half2_y, half2_ex, half2_ey);

      return(ret);
   }


   ncontour = 0;






   for(i = 0, j = nhalf1-1; i < nhalf1; i++, j--){
      contour_x[i] = half1_x[j];
      contour_y[i] = half1_y[j];
      contour_ex[i] = half1_ex[j];
      contour_ey[i] = half1_ey[j];
      ncontour++;
   }


   free_contour(half1_x, half1_y, half1_ex, half1_ey);


   contour_x[nhalf1] = x_loc;
   contour_y[nhalf1] = y_loc;
   contour_ex[nhalf1] = x_edge;
   contour_ey[nhalf1] = y_edge;
   ncontour++;


   for(i = 0, j = nhalf1+1; i < nhalf2; i++, j++){
      contour_x[j] = half2_x[i];
      contour_y[j] = half2_y[i];
      contour_ex[j] = half2_ex[i];
      contour_ey[j] = half2_ey[i];
      ncontour++;
   }


   free_contour(half2_x, half2_y, half2_ex, half2_ey);


   *ocontour_x = contour_x;
   *ocontour_y = contour_y;
   *ocontour_ex = contour_ex;
   *ocontour_ey = contour_ey;
   *oncontour = ncontour;



   return(ret);
}







































int get_centered_contour(int **ocontour_x, int **ocontour_y,
                 int **ocontour_ex, int **ocontour_ey, int *oncontour,
                 const int half_contour,
                 const int x_loc, const int y_loc,
                 const int x_edge, const int y_edge,
                 unsigned char *bdata, const int iw, const int ih)
{
   int max_contour;
   int *half1_x, *half1_y, *half1_ex, *half1_ey, nhalf1;
   int *half2_x, *half2_y, *half2_ex, *half2_ey, nhalf2;
   int *contour_x, *contour_y, *contour_ex, *contour_ey, ncontour;
   int i, j, ret;

   g_assert (half_contour > 0);



   max_contour = (half_contour<<1) + 1;


   *oncontour = 0;


   ret = trace_contour(&half1_x, &half1_y, &half1_ex, &half1_ey, &nhalf1,
                  half_contour, x_loc, y_loc, x_loc, y_loc, x_edge, y_edge,
                  SCAN_CLOCKWISE, bdata, iw, ih);


   if(ret < 0){

      return(ret);
   }


   if(ret == IGNORE)

      return(IGNORE);


   if(ret == LOOP_FOUND){

      free_contour(half1_x, half1_y, half1_ex, half1_ey);

      return(LOOP_FOUND);
   }


   if(nhalf1 < half_contour){

      free_contour(half1_x, half1_y, half1_ex, half1_ey);

      return(INCOMPLETE);
   }





   ret = trace_contour(&half2_x, &half2_y, &half2_ex, &half2_ey, &nhalf2,
                  half_contour, half1_x[nhalf1-1], half1_y[nhalf1-1],
                  x_loc, y_loc, x_edge, y_edge,
                 SCAN_COUNTER_CLOCKWISE, bdata, iw, ih);


   if(ret < 0){

      free_contour(half1_x, half1_y, half1_ex, half1_ey);

      return(ret);
   }


   if(ret == IGNORE){

      free_contour(half1_x, half1_y, half1_ex, half1_ey);

      return(IGNORE);
   }


   if(ret == LOOP_FOUND){

      free_contour(half1_x, half1_y, half1_ex, half1_ey);
      free_contour(half2_x, half2_y, half2_ex, half2_ey);

      return(LOOP_FOUND);
   }


   if(nhalf2 < half_contour){

      free_contour(half1_x, half1_y, half1_ex, half1_ey);
      free_contour(half2_x, half2_y, half2_ex, half2_ey);

      return(INCOMPLETE);
   }






   if((ret = allocate_contour(&contour_x, &contour_y,
                             &contour_ex, &contour_ey, max_contour))){


      free_contour(half1_x, half1_y, half1_ex, half1_ey);
      free_contour(half2_x, half2_y, half2_ex, half2_ey);

      return(ret);
   }


   ncontour = 0;






   for(i = 0, j = nhalf1-1; i < nhalf1; i++, j--){
      contour_x[i] = half1_x[j];
      contour_y[i] = half1_y[j];
      contour_ex[i] = half1_ex[j];
      contour_ey[i] = half1_ey[j];
      ncontour++;
   }


   free_contour(half1_x, half1_y, half1_ex, half1_ey);


   contour_x[nhalf1] = x_loc;
   contour_y[nhalf1] = y_loc;
   contour_ex[nhalf1] = x_edge;
   contour_ey[nhalf1] = y_edge;
   ncontour++;


   for(i = 0, j = nhalf1+1; i < nhalf2; i++, j++){
      contour_x[j] = half2_x[i];
      contour_y[j] = half2_y[i];
      contour_ex[j] = half2_ex[i];
      contour_ey[j] = half2_ey[i];
      ncontour++;
   }


   free_contour(half2_x, half2_y, half2_ex, half2_ey);


   *ocontour_x = contour_x;
   *ocontour_y = contour_y;
   *ocontour_ex = contour_ex;
   *ocontour_ey = contour_ey;
   *oncontour = ncontour;


   return(0);
}








































int trace_contour(int **ocontour_x, int **ocontour_y,
                  int **ocontour_ex, int **ocontour_ey, int *oncontour,
                  const int max_len, const int x_loop, const int y_loop,
                  const int x_loc, const int y_loc,
                  const int x_edge, const int y_edge,
                  const int scan_clock,
                  unsigned char *bdata, const int iw, const int ih)
{
   int *contour_x, *contour_y, *contour_ex, *contour_ey, ncontour;
   int cur_x_loc, cur_y_loc;
   int cur_x_edge, cur_y_edge;
   int next_x_loc, next_y_loc;
   int next_x_edge, next_y_edge;
   int i, ret;


   if(*(bdata+(y_loc*iw)+x_loc) ==
      *(bdata+(y_edge*iw)+x_edge))

      return(IGNORE);


   if((ret = allocate_contour(&contour_x, &contour_y,
                     &contour_ex, &contour_ey, max_len))){

      return(ret);
   }


   ncontour = 0;


   cur_x_loc = x_loc;
   cur_y_loc = y_loc;
   cur_x_edge = x_edge;
   cur_y_edge = y_edge;


   for(i = 0; i < max_len; i++){

      if(next_contour_pixel(&next_x_loc, &next_y_loc,
                            &next_x_edge, &next_y_edge,
                            cur_x_loc, cur_y_loc,
                            cur_x_edge, cur_y_edge,
                            scan_clock, bdata, iw, ih)){



         if((next_x_loc == x_loop) && (next_y_loc == y_loop)){


            *ocontour_x = contour_x;
            *ocontour_y = contour_y;
            *ocontour_ex = contour_ex;
            *ocontour_ey = contour_ey;
            *oncontour = ncontour;
            return(LOOP_FOUND);
         }



         contour_x[i] = next_x_loc;
         contour_y[i] = next_y_loc;
         contour_ex[i] = next_x_edge;
         contour_ey[i] = next_y_edge;

         ncontour++;


         cur_x_loc = next_x_loc;
         cur_y_loc = next_y_loc;
         cur_x_edge = next_x_edge;
         cur_y_edge = next_y_edge;
      }

      else{


         *ocontour_x = contour_x;
         *ocontour_y = contour_y;
         *ocontour_ex = contour_ex;
         *ocontour_ey = contour_ey;
         *oncontour = ncontour;


         return(0);
      }
   }




   *ocontour_x = contour_x;
   *ocontour_y = contour_y;
   *ocontour_ex = contour_ex;
   *ocontour_ey = contour_ey;
   *oncontour = ncontour;


   return(0);
}

































int search_contour(const int x_search, const int y_search,
                   const int search_len,
                   const int x_loc, const int y_loc,
                   const int x_edge, const int y_edge,
                   const int scan_clock,
                   unsigned char *bdata, const int iw, const int ih)
{
   int cur_x_loc, cur_y_loc;
   int cur_x_edge, cur_y_edge;
   int next_x_loc, next_y_loc;
   int next_x_edge, next_y_edge;
   int i;


   cur_x_loc = x_loc;
   cur_y_loc = y_loc;
   cur_x_edge = x_edge;
   cur_y_edge = y_edge;


   for(i = 0; i < search_len; i++){

      if(next_contour_pixel(&next_x_loc, &next_y_loc,
                            &next_x_edge, &next_y_edge,
                            cur_x_loc, cur_y_loc,
                            cur_x_edge, cur_y_edge,
                            scan_clock, bdata, iw, ih)){


         if((next_x_loc == x_search) && (next_y_loc == y_search)){

            return(FOUND);
         }


         cur_x_loc = next_x_loc;
         cur_y_loc = next_y_loc;
         cur_x_edge = next_x_edge;
         cur_y_edge = next_y_edge;
      }

      else{

         return(NOT_FOUND);
      }
   }



   return(NOT_FOUND);
}






































int next_contour_pixel(int *next_x_loc, int *next_y_loc,
                int *next_x_edge, int *next_y_edge,
                const int cur_x_loc, const int cur_y_loc,
                const int cur_x_edge, const int cur_y_edge,
                const int scan_clock,
                unsigned char *bdata, const int iw, const int ih)
{
   int feature_pix, edge_pix;
   int prev_nbr_pix, prev_nbr_x, prev_nbr_y;
   int cur_nbr_pix, cur_nbr_x, cur_nbr_y;
   int ni, nx, ny, npix;
   int nbr_i, i;


   feature_pix = *(bdata + (cur_y_loc * iw) + cur_x_loc);

   edge_pix = *(bdata + (cur_y_edge * iw) + cur_x_edge);








   nbr_i = start_scan_nbr(cur_x_loc, cur_y_loc, cur_x_edge, cur_y_edge);


   cur_nbr_x = cur_x_edge;
   cur_nbr_y = cur_y_edge;
   cur_nbr_pix = edge_pix;


   for(i = 0; i < 8; i++){


      prev_nbr_x = cur_nbr_x;
      prev_nbr_y = cur_nbr_y;
      prev_nbr_pix = cur_nbr_pix;


      nbr_i = next_scan_nbr(nbr_i, scan_clock);




      cur_nbr_x = cur_x_loc + g_nbr8_dx[nbr_i];
      cur_nbr_y = cur_y_loc + g_nbr8_dy[nbr_i];


      if((cur_nbr_x < 0) || (cur_nbr_x >= iw) ||
         (cur_nbr_y < 0) || (cur_nbr_y >= ih))

         return(FALSE);


      cur_nbr_pix = *(bdata + (cur_nbr_y * iw) + cur_nbr_x);





      if((cur_nbr_pix == feature_pix) && (prev_nbr_pix == edge_pix)){




         if(nbr_i % 2){

            ni = next_scan_nbr(nbr_i, scan_clock);
            nx = cur_x_loc + g_nbr8_dx[ni];
            ny = cur_y_loc + g_nbr8_dy[ni];

            if((nx < 0) || (nx >= iw) ||
               (ny < 0) || (ny >= ih))

               return(FALSE);
            npix = *(bdata + (ny * iw) + nx);



            if(npix == feature_pix){

               *next_x_loc = cur_nbr_x;
               *next_y_loc = cur_nbr_y;
               *next_x_edge = prev_nbr_x;
               *next_y_edge = prev_nbr_y;

               return(TRUE);
            }

            else{



               cur_nbr_x = nx;
               cur_nbr_y = ny;
               cur_nbr_pix = npix;

               nbr_i = ni;

               i++;
            }
         }

         else{

            *next_x_loc = cur_nbr_x;
            *next_y_loc = cur_nbr_y;
            *next_x_edge = prev_nbr_x;
            *next_y_edge = prev_nbr_y;

            return(TRUE);
         }
      }
   }






   return(FALSE);
}




















int start_scan_nbr(const int x_prev, const int y_prev,
                   const int x_next, const int y_next)
{
   if((x_prev==x_next) && (y_next > y_prev))
      return(SOUTH);
   else if ((x_prev==x_next) && (y_next < y_prev))
      return(NORTH);
   else if ((x_next > x_prev) && (y_prev==y_next))
      return(EAST);
   else if ((x_next < x_prev) && (y_prev==y_next))
      return(WEST);



   return(INVALID_DIR);
}













int next_scan_nbr(const int nbr_i, const int scan_clock)
{
   int new_i;


   if(scan_clock == SCAN_CLOCKWISE)

      new_i = (nbr_i+1)%8;

   else




      new_i = (nbr_i+7)%8;


   return(new_i);
}





























int min_contour_theta(int *omin_i, double *omin_theta,
                      const int angle_edge,  const int *contour_x,
                      const int *contour_y, const int ncontour)
{
   int pleft, pcenter, pright;
   double theta1, theta2, dtheta;
   int min_i;
   double min_theta;


   if(ncontour < (angle_edge<<1)+1)

      return(IGNORE);


   min_theta = M_PI;


   min_theta = trunc_dbl_precision(min_theta, TRUNC_SCALE);
   min_i = -1;


   pleft = 0;

   pcenter = angle_edge;

   pright = pcenter + angle_edge;


   while(pright < ncontour){

      theta1 = angle2line(contour_x[pcenter],contour_y[pcenter],
                          contour_x[pleft],contour_y[pleft]);

      theta2 = angle2line(contour_x[pcenter],contour_y[pcenter],
                          contour_x[pright],contour_y[pright]);



      dtheta = fabs(theta2 - theta1);
      dtheta = min(dtheta, (M_PI*2.0)-dtheta);


      dtheta = trunc_dbl_precision(dtheta, TRUNC_SCALE);


      if(dtheta < min_theta){
         min_i = pcenter;
         min_theta = dtheta;
      }


      pleft++;
      pcenter++;
      pright++;
   }



   if(min_i == -1){
      *omin_i = ncontour>>1;
      *omin_theta = min_theta;
   }
   else{

      *omin_i = min_i;
      *omin_theta = min_theta;
   }


   return(0);
}
















void contour_limits(int *xmin, int *ymin, int *xmax, int *ymax,
           const int *contour_x, const int *contour_y, const int ncontour)
{

   *xmin = minv(contour_x, ncontour);

   *ymin = minv(contour_y, ncontour);

   *xmax = maxv(contour_x, ncontour);

   *ymax = maxv(contour_y, ncontour);
}

























void fix_edge_pixel_pair(int *feat_x, int *feat_y, int *edge_x, int *edge_y,
                         unsigned char *bdata, const int iw, const int ih)
{
   int dx, dy;
   int px, py, cx, cy;
   int feature_pix;


   feature_pix = *(bdata + ((*feat_y) * iw) + (*feat_x));


   cx = *feat_x;
   cy = *feat_y;
   px = *edge_x;
   py = *edge_y;


   dx = px - cx;
   dy = py - cy;








   if((abs(dx)==1) && (abs(dy)==1)){






















      if(*(bdata+(py*iw)+(px-dx)) != feature_pix)

         px -= dx;

      else if(*(bdata+((py-dy)*iw)+px) != feature_pix)

         py -= dy;

      else{


         cy += dy;
      }


      *feat_x = cx;
      *feat_y = cy;
      *edge_x = px;
      *edge_y = py;
   }


}
