



























































#include <stdio.h>
#include <lfs.h>



















int line_points(int **ox_list, int **oy_list, int *onum,
                const int x1, const int y1, const int x2, const int y2)
{
   int asize;
   int dx, dy, adx, ady;
   int x_incr, y_incr;
   int i, inx, iny, intx, inty;
   double x_factor, y_factor;
   double rx, ry;
   int ix, iy;
   int *x_list, *y_list;


   asize = max(abs(x2-x1)+2, abs(y2-y1)+2);


   x_list = (int *)g_malloc(asize * sizeof(int));
   y_list = (int *)g_malloc(asize * sizeof(int));


   dx = x2 - x1;
   dy = y2 - y1;


   if(dx >= 0)
      x_incr = 1;
   else
      x_incr = -1;

   if(dy >= 0)
      y_incr = 1;
   else
      y_incr = -1;


   adx = abs(dx);
   ady = abs(dy);


   if(adx > ady)
      inx = 1;
   else
      inx = 0;


   if(ady > adx)
      iny = 1;
   else
      iny = 0;




















   intx = 1 - iny;
   inty = 1 - inx;





   x_factor = (inx * x_incr) + (iny * ((double)dx/max(1, ady)));





   y_factor = (iny * y_incr) + (inx * ((double)dy/max(1, adx)));


   ix = x1;
   iy = y1;

   rx = (double)x1;
   ry = (double)y1;


   i = 0;


   x_list[i] = x1;
   y_list[i++] = y1;

   while((ix != x2) || (iy != y2)){

      if(i >= asize){
         fprintf(stderr, "ERROR : line_points : coord list overflow\n");
         g_free(x_list);
         g_free(y_list);
         return(-412);
      }

      rx += x_factor;
      ry += y_factor;



      rx = trunc_dbl_precision(rx, TRUNC_SCALE);
      ry = trunc_dbl_precision(ry, TRUNC_SCALE);



      ix = (intx * (ix + x_incr)) + (iny * (int)(rx + 0.5));
      iy = (inty * (iy + y_incr)) + (inx * (int)(ry + 0.5));


      x_list[i] = ix;
      y_list[i++] = iy;
   }


   *ox_list = x_list;
   *oy_list = y_list;
   *onum = i;


   return(0);
}
