



































































#include <stdio.h>
#include <lfs.h>























































int binarize_V2(unsigned char **odata, int *ow, int *oh,
          unsigned char *pdata, const int pw, const int ph,
          int *direction_map, const int mw, const int mh,
          const ROTGRIDS *dirbingrids, const LFSPARMS *lfsparms)
{
   unsigned char *bdata;
   int i, bw, bh, ret;


   if((ret = binarize_image_V2(&bdata, &bw, &bh, pdata, pw, ph,
                            direction_map, mw, mh,
                            lfsparms->blocksize, dirbingrids))){
      return(ret);
   }



   for(i = 0; i < lfsparms->num_fill_holes; i++)
      fill_holes(bdata, bw, bh);


   *odata = bdata;
   *ow = bw;
   *oh = bh;
   return(0);
}




















































int binarize_image_V2(unsigned char **odata, int *ow, int *oh,
                   unsigned char *pdata, const int pw, const int ph,
                   const int *direction_map, const int mw, const int mh,
                   const int blocksize, const ROTGRIDS *dirbingrids)
{
   int ix, iy, bw, bh, bx, by, mapval;
   unsigned char *bdata, *bptr;
   unsigned char *pptr, *spptr;


   bw = pw - (dirbingrids->pad<<1);
   bh = ph - (dirbingrids->pad<<1);

   bdata = (unsigned char *)g_malloc(bw * bh * sizeof(unsigned char));

   bptr = bdata;
   spptr = pdata + (dirbingrids->pad * pw) + dirbingrids->pad;
   for(iy = 0; iy < bh; iy++){

      pptr = spptr;
      for(ix = 0; ix < bw; ix++){


         bx = (int)(ix/blocksize);
         by = (int)(iy/blocksize);

         mapval = *(direction_map + (by*mw) + bx);

         if(mapval == INVALID_DIR)

            *bptr = WHITE_PIXEL;

         else

            *bptr = dirbinarize(pptr, mapval, dirbingrids);


         pptr++;
         bptr++;
      }

      spptr += pw;
   }

   *odata = bdata;
   *ow = bw;
   *oh = bh;
   return(0);
}



















int dirbinarize(const unsigned char *pptr, const int idir,
                const ROTGRIDS *dirbingrids)
{
   int gx, gy, gi, cy;
   int rsum, gsum, csum = 0;
   int *grid;
   double dcy;


   grid = dirbingrids->grids[idir];

   dcy = (dirbingrids->grid_h-1)/(double)2.0;


   dcy = trunc_dbl_precision(dcy, TRUNC_SCALE);
   cy = sround(dcy);

   gi = 0;

   gsum = 0;


   for(gy = 0; gy < dirbingrids->grid_h; gy++){

      rsum = 0;

      for(gx = 0; gx < dirbingrids->grid_w; gx++){

         rsum += *(pptr+grid[gi]);

         gi++;
      }

      gsum += rsum;

      if(gy == cy)
         csum = rsum;
   }



   if((csum * dirbingrids->grid_h) < gsum)

      return(BLACK_PIXEL);
   else

      return(WHITE_PIXEL);
}

























