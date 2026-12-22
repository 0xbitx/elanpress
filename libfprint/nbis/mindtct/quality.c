

































































#include <stdio.h>
#include <math.h>
#include <lfs.h>





































int gen_quality_map(int **oqmap, int *direction_map, int *low_contrast_map,
                    int *low_flow_map, int *high_curve_map,
                    const int map_w, const int map_h)
{

   int *QualMap;
   int thisX, thisY;
   int compX, compY;
   int arrayPos, arrayPos2;
   int QualOffset;

   ASSERT_SIZE_MUL(map_w, map_h);
   ASSERT_SIZE_MUL(map_w * map_h, sizeof(int));

   QualMap = (int *)g_malloc(map_w * map_h * sizeof(int));


   for(thisY=0; thisY<map_h; thisY++){

      for(thisX=0; thisX<map_w; thisX++) {

         arrayPos=(thisY*map_w)+thisX;

         if(low_contrast_map[arrayPos] || direction_map[arrayPos]<0)

            QualMap[arrayPos]=0;
         else{



            if(low_flow_map[arrayPos] || high_curve_map[arrayPos])

               QualMap[arrayPos] = 3;

            else

               QualMap[arrayPos]=4;


            if(thisY < NEIGHBOR_DELTA || thisY > map_h - 1 - NEIGHBOR_DELTA ||
               thisX < NEIGHBOR_DELTA || thisX > map_w - 1 - NEIGHBOR_DELTA)

               QualMap[arrayPos]=1;

            else{

               QualOffset=0;

               for(compY=thisY-NEIGHBOR_DELTA;
                   compY<=thisY+NEIGHBOR_DELTA;compY++){


                  for(compX=thisX-NEIGHBOR_DELTA;
                      compX<=thisX+NEIGHBOR_DELTA;compX++) {

                     arrayPos2 = (compY*map_w)+compX;


                    if(low_contrast_map[arrayPos2] ||
                        direction_map[arrayPos2]<0) {

                        QualOffset=-2;

                        break;
                     }


                     else if(low_flow_map[arrayPos2] ||
                             high_curve_map[arrayPos2]) {

                        QualOffset=min(QualOffset,-1);
                     }
                  }
               }

               QualMap[arrayPos]+=QualOffset;
            }
         }
      }
   }


   *oqmap = QualMap;

   return(0);
}
























int combined_minutia_quality(MINUTIAE *minutiae,
             int *quality_map, const int mw, const int mh, const int blocksize,
             unsigned char *idata, const int iw, const int ih, const int id,
             const double ppmm)
{
   int ret, i, index, radius_pix;
   int *pquality_map, qmap_value;
   MINUTIA *minutia;
   double gs_reliability, reliability;


   if(id != 8){
      fprintf(stderr, "ERROR : combined_miutia_quality : ");
      fprintf(stderr, "image must pixel depth = %d must be 8 ", id);
      fprintf(stderr, "to compute reliability\n");
      return(-2);
   }


   radius_pix = sround(RADIUS_MM * ppmm);


   if((ret = pixelize_map(&pquality_map, iw, ih,
                         quality_map, mw, mh, blocksize))){
      return(ret);
   }


   for(i = 0; i < minutiae->num; i++){

      minutia = minutiae->list[i];


      gs_reliability = grayscale_reliability(minutia,
                                             idata, iw, ih, radius_pix);



      index = (minutia->y * iw) + minutia->x;

      qmap_value = pquality_map[index];


      switch(qmap_value){

         case 4 :
            reliability = 0.50 + (0.49 * gs_reliability);
            break;

         case 3 :
            reliability = 0.25 + (0.24 * gs_reliability);
            break;

         case 2 :
            reliability = 0.10 + (0.14 * gs_reliability);
            break;

         case 1 :
            reliability = 0.05 + (0.04 * gs_reliability);
            break;

         case 0 :
            reliability = 0.01;
            break;

         default:
            fprintf(stderr, "ERROR : combined_miutia_quality : ");
            fprintf(stderr, "unexpected quality map value %d ", qmap_value);
            fprintf(stderr, "not in range [0..4]\n");
            g_free(pquality_map);
            return(-3);
      }
      minutia->reliability = reliability;
   }


   g_free(pquality_map);


   return(0);
}


























double grayscale_reliability(MINUTIA *minutia, unsigned char *idata,
                             const int iw, const int ih, const int radius_pix)
{
   double mean, stdev;
   double reliability;

   get_neighborhood_stats(&mean, &stdev, minutia, idata, iw, ih, radius_pix);

   reliability = min((stdev>IDEALSTDEV ? 1.0 : stdev/(double)IDEALSTDEV),
                         (1.0-(fabs(mean-IDEALMEAN)/(double)IDEALMEAN)));

   return(reliability);
}





















void get_neighborhood_stats(double *mean, double *stdev, MINUTIA *minutia,
                     unsigned char *idata, const int iw, const int ih,
                     const int radius_pix)
{
   int i, x, y, rows, cols;
   int n = 0, sumX = 0, sumXX = 0;
   int histogram[256];


   memset(histogram, 0, 256 * sizeof(int));


   x = minutia->x;
   y = minutia->y;




   if ((x < radius_pix) || (x > iw-radius_pix-1) ||
       (y < radius_pix) || (y > ih-radius_pix-1)) {
      *mean = 0.0;
      *stdev = 0.0;
      return;

   }


   for(rows = y - radius_pix;
       rows <= y + radius_pix;
       rows++){

      for(cols = x - radius_pix;
          cols <= x + radius_pix;
          cols++){

         histogram[*(idata+(rows * iw)+cols)]++;
      }
   }


   for(i = 0; i < 256; i++){
      if(histogram[i]){

         sumX += (i * histogram[i]);

         sumXX += (i * i * histogram[i]);

         n += histogram[i];
      }
   }


   *mean = sumX/(double)n;

   *stdev = sqrt((sumXX/(double)n) - ((*mean)*(*mean)));
}



















