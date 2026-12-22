


































































#include <stdio.h>
#include <memory.h>
#include <lfs.h>



































void bits_8to6(unsigned char *idata, const int iw, const int ih)
{
   int i, isize;
   unsigned char *iptr;

   isize = iw * ih;
   iptr = idata;
   for(i = 0; i < isize; i++){

      *iptr++ >>= 2;
   }
}





















void gray2bin(const int thresh, const int less_pix, const int greater_pix,
              unsigned char *bdata, const int iw, const int ih)
{
   int i;

   for(i = 0; i < iw*ih; i++){
      if(bdata[i] >= thresh)
         bdata[i] = (unsigned char)greater_pix;
      else
         bdata[i] = (unsigned char)less_pix;
   }
}


























int pad_uchar_image(unsigned char **optr, int *ow, int *oh,
                    unsigned char *idata, const int iw, const int ih,
                    const int pad, const int pad_value)
{
   unsigned char *pdata, *pptr, *iptr;
   int i, pw, ph;
   int pad2, psize;


   pad2 = pad<<1;


   pw = iw + pad2;
   ph = ih + pad2;
   psize = pw * ph;


   pdata = (unsigned char *)g_malloc(psize * sizeof(unsigned char));


   memset(pdata, pad_value, psize);


   iptr = idata;
   pptr = pdata + (pad * pw) + pad;
   for(i = 0; i < ih; i++){
      memcpy(pptr, iptr, iw);
      iptr += iw;
      pptr += pw;
   }

   *optr = pdata;
   *ow = pw;
   *oh = ph;
   return(0);
}

















void fill_holes(unsigned char *bdata, const int iw, const int ih)
{
   int ix, iy, iw2;
   unsigned char *lptr, *mptr, *rptr, *tptr, *bptr, *sptr;


   sptr = bdata + 1;

   for(iy = 0; iy < ih; iy++){

      lptr = sptr-1;
      mptr = sptr;
      rptr = sptr+1;

      for(ix = 1; ix < iw-1; ix++){

         if((*lptr != *mptr) && (*lptr == *rptr)){

            *mptr = *lptr;


            lptr+=2;
            mptr+=2;
            rptr+=2;

            ix++;
         }
         else{

            lptr++;
            mptr++;
            rptr++;
         }
      }

      sptr += iw;
   }


   iw2 = iw<<1;

   sptr = bdata + iw;

   for(ix = 0; ix < iw; ix++){

      tptr = sptr-iw;
      mptr = sptr;
      bptr = sptr+iw;

      for(iy = 1; iy < ih-1; iy++){

         if((*tptr != *mptr) && (*tptr == *bptr)){

            *mptr = *tptr;


            tptr+=iw2;
            mptr+=iw2;
            bptr+=iw2;

            iy++;
         }
         else{

            tptr+=iw;
            mptr+=iw;
            bptr+=iw;
         }
      }

      sptr++;
   }
}






















int free_path(const int x1, const int y1, const int x2, const int y2,
              unsigned char *bdata, const int iw, const int ih,
              const LFSPARMS *lfsparms)
{
   int *x_list, *y_list, num;
   int ret;
   int i, trans, preval, nextval;


   if((ret = line_points(&x_list, &y_list, &num, x1, y1, x2, y2)))
      return(ret);


   trans = 0;

   preval = *(bdata+(y1*iw)+x1);


   for(i = 1; i < num; i++){

      nextval = *(bdata+(y_list[i]*iw)+x_list[i]);


      if(nextval != preval){

         trans++;

         if(trans > lfsparms->maxtrans){

            g_free(x_list);
            g_free(y_list);

            return(FALSE);
         }


         preval = nextval;
      }


   }



   g_free(x_list);
   g_free(y_list);


   return(TRUE);
}




























int search_in_direction(int *ox, int *oy, int *oex, int *oey, const int pix,
                const int strt_x, const int strt_y,
                const double delta_x, const double delta_y, const int maxsteps,
                unsigned char *bdata, const int iw, const int ih)
{

   int i, x, y, px, py;
   double fx, fy;


   px = strt_x;
   py = strt_y;

   fx = (double)strt_x;
   fy = (double)strt_y;


   for(i = 0; i < maxsteps; i++){


      fx += delta_x;
      fy += delta_y;

      x = sround(fx);
      y = sround(fy);


      if((x < 0) || (x >= iw) ||
         (y < 0) || (y >= ih)){

         *ox = -1;
         *oy = -1;
         *oex = -1;
         *oey = -1;
         return(FALSE);
      }


      if(*(bdata+(y*iw)+x) == pix){








         fix_edge_pixel_pair(&x, &y, &px, &py, bdata, iw, ih);


         *ox = x;
         *oy = y;
         *oex = px;
         *oey = py;
         return(TRUE);
      }



      px = x;
      py = y;
   }


   *ox = -1;
   *oy = -1;
   *oex = -1;
   *oey = -1;
   return(FALSE);
}

