
































































#include <stdio.h>
#include <lfs.h>


















int sort_indices_int_inc(int **optr, int *ranks, const int num)
{
   int *order;
   int i;


   order = (int *)g_malloc(num * sizeof(int));

   for(i = 0; i < num; i++)
      order[i] = i;


   bubble_sort_int_inc_2(ranks, order, num);


   *optr = order;

   return(0);
}


































void bubble_sort_int_inc_2(int *ranks, int *items, const int len)
{
   int done = 0;
   int i, p, n, trank, titem;


   n = len;



   while(!done){

      done = TRUE;


      for (i=1, p = 0; i<n; i++, p++){

         if(ranks[p] > ranks[i]){

            trank = ranks[i];
            ranks[i] = ranks[p];
            ranks[p] = trank;

            titem = items[i];
            items[i] = items[p];
            items[p] = titem;

            done = FALSE;
         }

      }

      n--;
   }
}
















void bubble_sort_double_inc_2(double *ranks, int *items, const int len)
{
   int done = 0;
   int i, p, n, titem;
   double trank;


   n = len;



   while(!done){

      done = TRUE;


      for (i=1, p = 0; i<n; i++, p++){

         if(ranks[p] > ranks[i]){

            trank = ranks[i];
            ranks[i] = ranks[p];
            ranks[p] = trank;

            titem = items[i];
            items[i] = items[p];
            items[p] = titem;

            done = FALSE;
         }

      }

      n--;
   }
}

















void bubble_sort_double_dec_2(double *ranks, int *items,  const int len)
{
   int done = 0;
   int i, p, n, titem;
   double trank;

   n = len;
   while(!done){
      done = 1;
      for (i=1, p = 0;i<n;i++, p++){

         if(ranks[p] < ranks[i]){

            trank = ranks[i];
            ranks[i] = ranks[p];
            ranks[p] = trank;

            titem = items[i];
            items[i] = items[p];
            items[p] = titem;
            done = 0;
         }
      }
      n--;
   }
}












void bubble_sort_int_inc(int *ranks, const int len)
{
   int done = 0;
   int i, p, n;
   int trank;


   n = len;



   while(!done){

      done = TRUE;


      for (i=1, p = 0; i<n; i++, p++){

         if(ranks[p] > ranks[i]){

            trank = ranks[i];
            ranks[i] = ranks[p];
            ranks[p] = trank;

            done = FALSE;
         }

      }

      n--;
   }
}

