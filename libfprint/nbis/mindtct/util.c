




































































#include <stdio.h>
#include <lfs.h>












int maxv(const int *list, const int num)
{
   int i;
   int maxval;



   maxval = list[0];


   for(i = 1; i < num; i++){

      if(list[i] > maxval)

         maxval = list[i];

   }


   return(maxval);
}












int minv(const int *list, const int num)
{
   int i;
   int minval;



   minval = list[0];


   for(i = 1; i < num; i++){

      if(list[i] < minval)

         minval = list[i];

   }


   return(minval);
}




















int minmaxs(int **ominmax_val, int **ominmax_type, int **ominmax_i,
            int *ominmax_alloc, int *ominmax_num,
            const int *items, const int num)
{
   int i, diff, state, start, loc;
   int *minmax_val, *minmax_type, *minmax_i, minmax_alloc, minmax_num;




   if(num < 3){


      *ominmax_alloc = 0;
      *ominmax_num = 0;
      return(0);
   }




   minmax_alloc = num - 2;

   minmax_val = (int *)g_malloc(minmax_alloc * sizeof(int));
   minmax_type = (int *)g_malloc(minmax_alloc * sizeof(int));
   minmax_i = (int *)g_malloc(minmax_alloc * sizeof(int));


   minmax_num = 0;


   i = 0;


   diff = items[1] - items[0];
   if(diff > 0)
      state = 1;
   else if (diff < 0)
      state = -1;
   else
      state = 0;


   start = 0;


   i++;


   while(i < num-1){


      diff = items[i+1] - items[i];

      if(diff > 0){

         if(state == 1){

            start = i;
         }

         else if (state == -1){


            loc = (start + i)/2;

            minmax_val[minmax_num] = items[loc];

            minmax_type[minmax_num] = -1;

            minmax_i[minmax_num++] = loc;

            state = 1;

            start = i;
         }


         else {

            if(i-start > 1){


               loc = (start + i)/2;

               minmax_val[minmax_num] = items[loc];

               minmax_type[minmax_num] = -1;

               minmax_i[minmax_num++] = loc;

               state = 1;

               start = i;
            }

            else{

               state = 1;

               start = i;
            }
         }
      }

      else if(diff < 0){

         if(state == -1){

            start = i;
         }

         else if (state == 1){


            loc = (start + i)/2;

            minmax_val[minmax_num] = items[loc];

            minmax_type[minmax_num] = 1;

            minmax_i[minmax_num++] = loc;

            state = -1;

            start = i;
         }


         else {

            if(i-start > 1){


               loc = (start + i)/2;

               minmax_val[minmax_num] = items[loc];

               minmax_type[minmax_num] = 1;

               minmax_i[minmax_num++] = loc;

               state = -1;

               start = i;
            }

            else{

               state = -1;

               start = i;
            }
         }
      }



      i++;
   }


   *ominmax_val   = minmax_val;
   *ominmax_type  = minmax_type;
   *ominmax_i     = minmax_i;
   *ominmax_alloc = minmax_alloc;
   *ominmax_num   = minmax_num;


   return(0);
}














double distance(const int x1, const int y1, const int x2, const int y2)
{
   double dx, dy, dist;


   dx = (double)(x1 - x2);

   dy = (double)(y1 - y2);

   dist = (dx*dx) + (dy*dy);

   dist = sqrt(dist);


   return(dist);
}














double squared_distance(const int x1, const int y1, const int x2, const int y2)
{
   double dx, dy, dist;


   dx = (double)(x1 - x2);

   dy = (double)(y1 - y2);

   dist = (dx*dx) + (dy*dy);


   return(dist);
}














int  in_int_list(const int item, const int *list, const int len)
{
   int i;


   for(i = 0; i < len; i++){

      if(list[i] == item)

         return(i);
   }



   return(-1);
}
































int find_incr_position_dbl(const double val, double *list, const int num)
{
   int i;


   for(i = 0; i < num; i++){

      if(val < list[i])


         return(i);



   }



   return(i);
}














double angle2line(const int fx, const int fy, const int tx, const int ty)
{
   double dx, dy, theta;


   dy = (double)(fy - ty);
   dx = (double)(tx - fx);

   if((fabs(dx) < MIN_SLOPE_DELTA) && (fabs(dy) < MIN_SLOPE_DELTA))
      theta = 0.0;

   else
      theta = atan2(dy, dx);


   return(theta);
}
















int line2direction(const int fx, const int fy,
                   const int tx, const int ty, const int ndirs)
{
   double theta, pi_factor;
   int idir, full_ndirs;
   static double pi2 = M_PI*2.0;





   theta = angle2line(ty, tx, fy, fx);


   theta += pi2;
   theta = fmod(theta, pi2);




   full_ndirs = ndirs<<1;

   pi_factor = (double)full_ndirs/pi2;

   theta *= pi_factor;


   theta = trunc_dbl_precision(theta, TRUNC_SCALE);
   idir = sround(theta);

   idir %= full_ndirs;


   return(idir);
}















int closest_dir_dist(const int dir1, const int dir2, const int ndirs)
{
   int d1, d2, dist;


   dist = INVALID_DIR;



   if((dir1 >= 0)&&(dir2 >= 0)){



      d1 = abs(dir2 - dir1);
      d2 = ndirs - d1;
      dist = min(d1, d2);
   }




   return(dist);
}

