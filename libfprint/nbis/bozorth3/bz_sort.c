



































































#include <stdio.h>
#include <bozorth.h>








int sort_x_y( const void * a, const void * b )
{
struct minutiae_struct * af;
struct minutiae_struct * bf;

af = (struct minutiae_struct *) a;
bf = (struct minutiae_struct *) b;

if ( af->col[0] < bf->col[0] )
	return -1;
if ( af->col[0] > bf->col[0] )
	return 1;

if ( af->col[1] < bf->col[1] )
	return -1;
if ( af->col[1] > bf->col[1] )
	return 1;

return 0;
}






































