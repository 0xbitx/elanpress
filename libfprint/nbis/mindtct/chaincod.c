



























































#include <stdio.h>
#include <lfs.h>






















int chain_code_loop(int **ochain, int *onchain,
               const int *contour_x, const int *contour_y, const int ncontour)
{
   int *chain;
   int i, j, dx, dy;


   if(ncontour <= 3){


      *onchain = 0;
      return(0);
   }





   chain = (int *)g_malloc(ncontour * sizeof(int));



   for(i = 0, j=1; i < ncontour-1; i++, j++){

      dx = contour_x[j] - contour_x[i];

      dy = contour_y[j] - contour_y[i];



      chain[i] = *(g_chaincodes_nbr8+((dy+1)*NBR8_DIM)+dx+1);
   }



   dx = contour_x[0] - contour_x[i];
   dy = contour_y[0] - contour_y[i];
   chain[i] = *(g_chaincodes_nbr8+((dy+1)*NBR8_DIM)+dx+1);


   *ochain = chain;
   *onchain = ncontour;


   return(0);
}




















int is_chain_clockwise(const int *chain, const int nchain,
                       const int default_ret)
{
   int i, j, d, sum;


   sum = 0;




   for(i = 0, j =1; i < nchain-1; i++, j++){

      d = chain[j] - chain[i];





      if(d >= 4)
         d -= 8;




      else if (d <= -4)
         d += 8;


      sum += d;
   }



   d = chain[0] - chain[i];
   if(d >= 4)
      d -= 8;
   else if (d <= -4)
      d += 8;
   sum += d;



   if(sum == 0)
      return(default_ret);

   else if(sum > 0)


      return(FALSE);

   else


      return(TRUE);
}
