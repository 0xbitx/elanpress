











































#ifndef _SUNRAST_H
#define _SUNRAST_H












typedef struct sunrasterhdr {
	int	magic;
	int	width;
	int	height;
	int	depth;
	int	raslength;
	int	rastype;
	int	maptype;
	int	maplength;

} SUNHEAD;

#define	SUN_MAGIC	0x59a66a95


#define SUN_STANDARD	1
#define SUN_RUN_LENGTH	2
#define SUN_FORMAT_RGB	3
#define SUN_FORMAT_TIFF	4
#define SUN_FORMAT_IFF	5


#define MAP_RAW		2
#define MAP_NONE	0
#define MAP_EQUAL_RGB	1








extern int ReadSunRaster(const char *, SUNHEAD **, unsigned char **, int *,
                         unsigned char **, int *, int *, int *, int *);
extern int WriteSunRaster(char *, unsigned char *, const int, const int,
                         const int);

#endif
