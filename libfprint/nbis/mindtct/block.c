

































































#include <stdio.h>
#include <lfs.h>

































int block_offsets(int **optr, int *ow, int *oh,
          const int iw, const int ih, const int pad, const int blocksize)
{
   int *blkoffs, bx, by, bw, bh, bi, bsize;
   int blkrow_start, blkrow_size, offset;
   int lastbw, lastbh;
   int pad2, pw;


   if((iw < blocksize) || (ih < blocksize)){
      fprintf(stderr,
         "ERROR : block_offsets : image must be at least %d by %d in size\n",
              blocksize, blocksize);
      return(-80);
   }


   pad2 = pad<<1;
   pw = iw + pad2;




   bw = (int)ceil(iw / (double)blocksize);
   bh = (int)ceil(ih / (double)blocksize);


   bsize = bw*bh;


   lastbw = bw - 1;

   lastbh = bh - 1;


   blkoffs = (int *)g_malloc(bsize * sizeof(int));


   bi = 0;





   blkrow_start = (pad * pw) + pad;


   blkrow_size = pw * blocksize;


   for(by = 0; by < lastbh; by++){


      offset = blkrow_start;

      for(bx = 0; bx < lastbw; bx++){

         blkoffs[bi++] = offset;

         offset += blocksize;
      }





      blkoffs[bi++] = blkrow_start + iw - blocksize;

      blkrow_start += blkrow_size;
   }




   blkrow_start = ((pad + ih - blocksize) * pw) + pad;

   offset = blkrow_start;

   for(bx = 0; bx < lastbw; bx++){

      blkoffs[bi++] = offset;

      offset += blocksize;
   }




   blkoffs[bi++] = blkrow_start + iw - blocksize;

   *optr = blkoffs;
   *ow = bw;
   *oh = bh;
   return(0);
}






















int low_contrast_block(const int blkoffset, const int blocksize,
                       unsigned char *pdata, const int pw, const int ph,
                       const LFSPARMS *lfsparms)
{
   int pixtable[IMG_6BIT_PIX_LIMIT], numpix;
   int px, py, pi;
   unsigned char *sptr, *pptr;
   int delta;
   double tdbl;
   int prctmin = 0, prctmax = 0, prctthresh;
   int pixsum, found;

   numpix = blocksize*blocksize;
   memset(pixtable, 0, IMG_6BIT_PIX_LIMIT*sizeof(int));

   tdbl = (lfsparms->percentile_min_max/100.0) * (double)(numpix-1);
   tdbl = trunc_dbl_precision(tdbl, TRUNC_SCALE);
   prctthresh = sround(tdbl);

   sptr = pdata+blkoffset;
   for(py = 0; py < blocksize; py++){
      pptr = sptr;
      for(px = 0; px < blocksize; px++){
         pixtable[*pptr]++;
         pptr++;
      }
      sptr += pw;
   }

   pi = 0;
   pixsum = 0;
   found = FALSE;
   while(pi < IMG_6BIT_PIX_LIMIT){
      pixsum += pixtable[pi];
      if(pixsum >= prctthresh){
         prctmin = pi;
         found = TRUE;
         break;
      }
      pi++;
   }
   if(!found){
      fprintf(stderr,
              "ERROR : low_contrast_block : min percentile pixel not found\n");
      return(-510);
   }

   pi = IMG_6BIT_PIX_LIMIT-1;
   pixsum = 0;
   found = FALSE;
   while(pi >= 0){
      pixsum += pixtable[pi];
      if(pixsum >= prctthresh){
         prctmax = pi;
         found = TRUE;
         break;
      }
      pi--;
   }
   if(!found){
      fprintf(stderr,
              "ERROR : low_contrast_block : max percentile pixel not found\n");
      return(-511);
   }

   delta = prctmax - prctmin;

   if(delta < lfsparms->min_contrast_delta)
      return(TRUE);
   else
      return(FALSE);
}




























int find_valid_block(int *nbr_dir, int *nbr_x, int *nbr_y,
                     int *direction_map, int *low_contrast_map,
                     const int sx, const int sy,
                     const int mw, const int mh,
                     const int x_incr, const int y_incr)
{
   int x, y, dir;


   x = sx + x_incr;
   y = sy + y_incr;


   while((x >= 0) && (x < mw) && (y >= 0) && (y < mh)){

      if(*(low_contrast_map+(y*mw)+x))
         return(NOT_FOUND);


      if((dir = *(direction_map+(y*mw)+x)) >= 0){
         *nbr_dir = dir;
         *nbr_x = x;
         *nbr_y = y;
         return(FOUND);
      }


      x += x_incr;
      y += y_incr;
   }



   return(NOT_FOUND);
}














void set_margin_blocks(int *map, const int mw, const int mh,
                    const int margin_value)
{
   int x, y;
   int *ptr1, *ptr2;

   ptr1 = map;
   ptr2 = map+((mh-1)*mw);
   for(x = 0; x < mw; x++){
      *ptr1++ = margin_value;
      *ptr2++ = margin_value;
   }

   ptr1 = map + mw;
   ptr2 = map + mw + mw - 1;
   for(y = 1; y < mh-1; y++){
      *ptr1 = margin_value;
      *ptr2 = margin_value;
      ptr1 += mw;
      ptr2 += mw;
   }

}

