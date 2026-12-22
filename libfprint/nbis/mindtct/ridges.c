




































































#include <stdio.h>
#include <lfs.h>
#include <log.h>




















int count_minutiae_ridges(MINUTIAE *minutiae,
                      unsigned char *bdata, const int iw, const int ih,
                      const LFSPARMS *lfsparms)
{
   int ret;
   int i;

   print2log("\nFINDING NBRS AND COUNTING RIDGES:\n");


   if((ret = sort_minutiae_x_y(minutiae, iw, ih))){
      return(ret);
   }


   if((ret = rm_dup_minutiae(minutiae))){
      return(ret);
   }


   for(i = 0; i < minutiae->num-1; i++){



      if((ret = count_minutia_ridges(i, minutiae, bdata, iw, ih, lfsparms))){
         return(ret);
      }
   }


   return(0);
}



















int count_minutia_ridges(const int first, MINUTIAE *minutiae,
                      unsigned char *bdata, const int iw, const int ih,
                      const LFSPARMS *lfsparms)
{
   int i, ret, *nbr_list, *nbr_nridges, nnbrs;

   g_assert (lfsparms->max_nbrs > 0);


   nbr_list = NULL;
   if((ret = find_neighbors(&nbr_list, &nnbrs, lfsparms->max_nbrs,
                           first, minutiae))){
      if (nbr_list != NULL)
         g_free(nbr_list);
      return(ret);
   }

   print2log("NBRS FOUND: %d,%d = %d\n", minutiae->list[first]->x,
              minutiae->list[first]->y, nnbrs);


   if(nnbrs == 0){

      return(0);
   }


   if((ret = sort_neighbors(nbr_list, nnbrs, first, minutiae))){
      g_free(nbr_list);
      return(ret);
   }



   nbr_nridges = (int *)g_malloc(nnbrs * sizeof(int));


   for(i = 0; i < nnbrs; i++){

      ret = ridge_count(first, nbr_list[i], minutiae, bdata, iw, ih, lfsparms);

      if(ret < 0){

         g_free(nbr_list);
         g_free(nbr_nridges);

         return(ret);
      }


      nbr_nridges[i] = ret;
   }


   minutiae->list[first]->nbrs = nbr_list;
   minutiae->list[first]->ridge_counts = nbr_nridges;
   minutiae->list[first]->num_nbrs = nnbrs;


   return(0);
}





















int find_neighbors(int **onbr_list, int *onnbrs, const int max_nbrs,
                   const int first, MINUTIAE *minutiae)
{
   int ret, second, last_nbr;
   MINUTIA *minutia1, *minutia2;
   int *nbr_list, nnbrs;
   double *nbr_sqr_dists, xdist, xdist2;


   nbr_list = (int *)g_malloc(max_nbrs * sizeof(int));



   nbr_sqr_dists = (double *)g_malloc(max_nbrs * sizeof(double));


   nnbrs = 0;

   second = first + 1;

   last_nbr = max_nbrs - 1;







   while(second < minutiae->num){

      minutia1 = minutiae->list[first];
      minutia2 = minutiae->list[second];


      xdist = minutia2->x - minutia1->x;
      xdist2 = xdist * xdist;



      if((nnbrs < max_nbrs) ||
         (xdist2 < nbr_sqr_dists[last_nbr])){

         if((ret = update_nbr_dists(nbr_list, nbr_sqr_dists, &nnbrs, max_nbrs,
                          first, second, minutiae))){
            g_free(nbr_sqr_dists);
            g_free(nbr_list);
            return(ret);
         }
      }



      else

         break;


       second++;
   }


   g_free(nbr_sqr_dists);


   if(nnbrs == 0){

      g_free(nbr_list);
      *onnbrs = 0;
   }

   else{
      *onbr_list = nbr_list;
      *onnbrs = nnbrs;
   }


   return(0);
}



























int update_nbr_dists(int *nbr_list, double *nbr_sqr_dists,
                      int *nnbrs, const int max_nbrs,
                      const int first, const int second, MINUTIAE *minutiae)
{
   double dist2;
   MINUTIA *minutia1, *minutia2;
   int pos, last_nbr;


   last_nbr = max_nbrs - 1;


   minutia1 = minutiae->list[first];
   minutia2 = minutiae->list[second];


   dist2 = squared_distance(minutia1->x, minutia1->y,
                            minutia2->x, minutia2->y);




   if((*nnbrs < max_nbrs) ||
      (dist2 < nbr_sqr_dists[last_nbr])){


      pos = find_incr_position_dbl(dist2, nbr_sqr_dists, *nnbrs);


      if(pos >= max_nbrs){
         fprintf(stderr,
         "ERROR : update_nbr_dists : illegal position for new neighbor\n");
         return(-470);
      }


      if(insert_neighbor(pos, second, dist2,
                         nbr_list, nbr_sqr_dists, nnbrs, max_nbrs))
         return(-471);


      return(0);
   }



   else
      return(0);

}

























int insert_neighbor(const int pos, const int nbr_index, const double nbr_dist2,
                    int *nbr_list, double *nbr_sqr_dists,
                    int *nnbrs, const int max_nbrs)
{
   int i;

   g_assert (pos >= 0);




   if((pos > *nnbrs) ||
      (pos >= max_nbrs)){
      fprintf(stderr,
              "ERROR : insert_neighbor : insertion point exceeds lists\n");
      return(-480);
   }


   if(*nnbrs < max_nbrs){


      i = *nnbrs-1;
      (*nnbrs)++;
   }

   else if(*nnbrs == max_nbrs)


      i = *nnbrs-2;


   else{
      fprintf(stderr,
              "ERROR : insert_neighbor : overflow in neighbor lists\n");
      return(-481);
   }


   while(i >= pos){

      nbr_list[i+1] = nbr_list[i];
      nbr_sqr_dists[i+1] = nbr_sqr_dists[i];
      i--;
   }



   nbr_list[pos] = nbr_index;
   nbr_sqr_dists[pos] = nbr_dist2;


   return(0);
}




















int sort_neighbors(int *nbr_list, const int nnbrs, const int first,
                   MINUTIAE *minutiae)
{
   double *join_thetas, theta;
   int i;
   static double pi2 = M_PI*2.0;



   join_thetas = (double *)g_malloc(nnbrs * sizeof(double));

   for(i = 0; i < nnbrs; i++){




      theta = angle2line(minutiae->list[nbr_list[i]]->y,
                         minutiae->list[nbr_list[i]]->x,
                         minutiae->list[first]->y,
                         minutiae->list[first]->x);


      theta += pi2;
      theta = fmod(theta, pi2);
      join_thetas[i] = theta;
   }


   bubble_sort_double_inc_2(join_thetas, nbr_list, nnbrs);


   g_free(join_thetas);


   return(0);
}



















int ridge_count(const int first, const int second, MINUTIAE *minutiae,
                unsigned char *bdata, const int iw, const int ih,
                const LFSPARMS *lfsparms)
{
   MINUTIA *minutia1, *minutia2;
   int i, ret, found;
   int *xlist, *ylist, num;
   int ridge_count, ridge_start, ridge_end;
   int prevpix, curpix;

   minutia1 = minutiae->list[first];
   minutia2 = minutiae->list[second];


   if((minutia1->x == minutia2->x) &&
      (minutia1->y == minutia2->y))

     return(0);



   if((ret = line_points(&xlist, &ylist, &num,
                        minutia1->x, minutia1->y, minutia2->x, minutia2->y))){
      return(ret);
   }



   if(num == 0){
      g_free(xlist);
      g_free(ylist);
      return(0);
   }



   prevpix = *(bdata+(ylist[0]*iw)+xlist[0]);
   i = 1;
   found = FALSE;
   while(i < num){
      curpix = *(bdata+(ylist[i]*iw)+xlist[i]);
      if(curpix != prevpix){
         found = TRUE;
         break;
      }
      i++;
   }


   if(!found){
      g_free(xlist);
      g_free(ylist);
      return(0);
   }


   ridge_count = 0;

   print2log("RIDGE COUNT: %d,%d to %d,%d ", minutia1->x, minutia1->y,
                                               minutia2->x, minutia2->y);


   while(i < num){

      if(!find_transition(&i, 0, 1, xlist, ylist, num, bdata, iw, ih)){

         g_free(xlist);
         g_free(ylist);

         print2log("\n");


         return(ridge_count);
      }


      ridge_start = i;

      print2log(": RS %d,%d ", xlist[i], ylist[i]);


      if(!find_transition(&i, 1, 0, xlist, ylist, num, bdata, iw, ih)){

         g_free(xlist);
         g_free(ylist);

         print2log("\n");


         return(ridge_count);
      }


      ridge_end = i;

      print2log("; RE %d,%d ", xlist[i], ylist[i]);








      ret = validate_ridge_crossing(ridge_start, ridge_end,
                                    xlist, ylist, num, bdata, iw, ih,
                                    lfsparms->max_ridge_steps);


      if(ret < 0){
         g_free(xlist);
         g_free(ylist);

         return(ret);
      }

      print2log("; V%d ", ret);


      if(ret){


         ridge_count++;
      }



   }


   g_free(xlist);
   g_free(ylist);

   print2log("\n");


   return(ridge_count);
}
























int find_transition(int *iptr, const int pix1, const int pix2,
                    const int *xlist, const int *ylist, const int num,
                    unsigned char *bdata, const int iw, const int ih)
{
   int i, j;


   i = *iptr;

   j = i+1;


   while(i < num-1){

      if((*(bdata+(ylist[i]*iw)+xlist[i]) == pix1) &&
         (*(bdata+(ylist[j]*iw)+xlist[j]) == pix2)){


         *iptr = j;


         return(TRUE);
      }


      i++;
      j++;
   }




   *iptr = num;
   return(FALSE);
}


























int validate_ridge_crossing(const int ridge_start, const int ridge_end,
                            const int *xlist, const int *ylist, const int num,
                            unsigned char *bdata, const int iw, const int ih,
                            const int max_ridge_steps)
{
   int ret;
   int feat_x, feat_y, edge_x, edge_y;
   int *contour_x, *contour_y, *contour_ex, *contour_ey, ncontour;


   feat_x = xlist[ridge_end];
   feat_y = ylist[ridge_end];
   edge_x = xlist[ridge_end-1];
   edge_y = ylist[ridge_end-1];


   fix_edge_pixel_pair(&feat_x, &feat_y, &edge_x, &edge_y,
                       bdata, iw, ih);









   ret = trace_contour(&contour_x, &contour_y,
                       &contour_ex, &contour_ey, &ncontour,
                       max_ridge_steps,
                       xlist[ridge_start-1], ylist[ridge_start-1],
                       feat_x, feat_y, edge_x, edge_y,
                       SCAN_CLOCKWISE, bdata, iw, ih);

   if(ret < 0)

      return(ret);




   if(ret != IGNORE)
      free_contour(contour_x, contour_y, contour_ex, contour_ey);





   if((ret != IGNORE) &&
      (ret != LOOP_FOUND)){



      ret = trace_contour(&contour_x, &contour_y,
                          &contour_ex, &contour_ey, &ncontour,
                          max_ridge_steps,
                          xlist[ridge_start-1], ylist[ridge_start-1],
                          feat_x, feat_y, edge_x, edge_y,
                          SCAN_COUNTER_CLOCKWISE, bdata, iw, ih);

      if(ret < 0)

         return(ret);




      if(ret != IGNORE)
         free_contour(contour_x, contour_y, contour_ex, contour_ey);


      if((ret != IGNORE) &&
         (ret != LOOP_FOUND)){

         return(TRUE);
      }

   }



   return(FALSE);
}
