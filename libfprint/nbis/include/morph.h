











































#ifndef __MORPH_H__
#define __MORPH_H__




extern void erode_charimage_2(unsigned char *, unsigned char *,
                     const int, const int);
extern void dilate_charimage_2(unsigned char *, unsigned char *,
                     const int, const int);
extern char get_south8_2(char *, const int, const int, const int, const int);
extern char get_north8_2(char *, const int, const int, const int);
extern char get_east8_2(char *, const int, const int, const int);
extern char get_west8_2(char *, const int, const int);

#endif
