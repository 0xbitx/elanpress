




































































#include <morph.h>
#include <string.h>
















void erode_charimage_2(unsigned char *inp, unsigned char *out,
                     const int iw, const int ih)
{
   int row, col;
   unsigned char *itr = inp, *otr = out;

   memcpy(out, inp, iw*ih);


   for ( row = 0 ; row < ih ; row++ )
      for ( col = 0 ; col < iw ; col++ )
      {
         if (*itr)
         {


            if (!(get_west8_2 ((char *)itr, col        , 1 ) &&
                  get_east8_2 ((char *)itr, col, iw    , 1 ) &&
                  get_north8_2((char *)itr, row, iw    , 1 ) &&
                  get_south8_2((char *)itr, row, iw, ih, 1)))
               *otr = 0;
         }
         itr++ ; otr++;
      }
}















void dilate_charimage_2(unsigned char *inp, unsigned char *out,
                      const int iw, const int ih)
{
   int row, col;
   unsigned char *itr = inp, *otr = out;

   memcpy(out, inp, iw*ih);


   for ( row = 0 ; row < ih ; row++ )
      for ( col = 0 ; col < iw ; col++ )
      {
         if (!*itr)
         {


            if (get_west8_2 ((char *)itr, col        , 0) ||
                get_east8_2 ((char *)itr, col, iw    , 0) ||
                get_north8_2((char *)itr, row, iw    , 0) ||
                get_south8_2((char *)itr, row, iw, ih, 0))
               *otr = 1;
         }
         itr++ ; otr++;
      }
}

















char get_south8_2(char *ptr, const int row, const int iw, const int ih,
                  const int failcode)
{
   if (row >= ih-1)
      return failcode;

   return *(ptr+iw);
}
















char get_north8_2(char *ptr, const int row, const int iw,
                  const int failcode)
{
   if (row < 1)
      return failcode;

   return *(ptr-iw);
}
















char get_east8_2(char *ptr, const int col, const int iw,
                 const int failcode)
{
   if (col >= iw-1)
      return failcode;

   return *(ptr+ 1);
}















char get_west8_2(char *ptr, const int col, const int failcode)
{
   if (col < 1)
      return failcode;

   return *(ptr- 1);
}
