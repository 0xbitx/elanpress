































































#include <stdio.h>
#include <lfs.h>

















int alloc_shape(SHAPE **oshape, const int xmin, const int ymin,
                  const int xmax, const int ymax)
{
   SHAPE *shape;
   int alloc_rows, alloc_pts;
   int i, y;



   alloc_rows = ymax - ymin + 1;




   alloc_pts = xmax - xmin + 1;


   shape = (SHAPE *)g_malloc(sizeof(SHAPE));



   shape->rows = (ROW **)g_malloc(alloc_rows * sizeof(ROW *));


   shape->ymin = ymin;
   shape->ymax = ymax;


   shape->alloc = alloc_rows;
   shape->nrows = alloc_rows;


   for(i = 0, y = ymin; i < alloc_rows; i++, y++){


      shape->rows[i] = (ROW *)g_malloc(sizeof(ROW));


      shape->rows[i]->xs = (int *)g_malloc(alloc_pts * sizeof(int));


      shape->rows[i]->y = y;
      shape->rows[i]->alloc = alloc_pts;

      shape->rows[i]->npts = 0;
   }


   *oshape = shape;


   return(0);
}









void free_shape(SHAPE *shape)
{
   int i;


   for(i = 0; i < shape->alloc; i++){

      g_free(shape->rows[i]->xs);

      g_free(shape->rows[i]);
   }


   g_free(shape->rows);

   g_free(shape);
}





























int shape_from_contour(SHAPE **oshape, const int *contour_x,
                        const int *contour_y, const int ncontour)
{
   SHAPE *shape;
   ROW *row;
   int ret, i, xmin, ymin, xmax, ymax;


   contour_limits(&xmin, &ymin, &xmax, &ymax,
                  contour_x, contour_y, ncontour);


   if((ret = alloc_shape(&shape, xmin, ymin, xmax, ymax)))

      return(ret);


   for(i = 0; i < ncontour; i++){




      row = shape->rows[contour_y[i]-ymin];





      if(in_int_list(contour_x[i], row->xs, row->npts) < 0){

         if(row->npts >= row->alloc){


            g_free(shape);
            fprintf(stderr,
                    "ERROR : shape_from_contour : row overflow\n");
            return(-260);
         }



         row->xs[row->npts++] = contour_x[i];
      }

   }


   for(i = 0; i < shape->nrows; i++)

      sort_row_on_x(shape->rows[i]);


   *oshape = shape;


   return(0);
}











void sort_row_on_x(ROW *row)
{



   bubble_sort_int_inc(row->xs, row->npts);
}

