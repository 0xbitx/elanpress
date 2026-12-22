








































































#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <bozorth.h>



int bozorth_probe_init( struct xyt_struct * pstruct )
{
int sim;
int msim;





bz_comp(
	pstruct->nrows,
	pstruct->xcol,
	pstruct->ycol,
	pstruct->thetacol,
	&sim,
	scols,
	scolpt );

msim = sim;



bz_find( &msim, scolpt );



if ( msim < FDD )
	msim = ( sim > FDD ) ? FDD : sim;





return msim;
}



int bozorth_gallery_init( struct xyt_struct * gstruct )
{
int fim;
int mfim;




bz_comp(
	gstruct->nrows,
	gstruct->xcol,
	gstruct->ycol,
	gstruct->thetacol,
	&fim,
	fcols,
	fcolpt );

mfim = fim;



bz_find( &mfim, fcolpt );



if ( mfim < FDD )
	mfim = ( fim > FDD ) ? FDD : fim;





return mfim;
}



int bozorth_to_gallery(
		int probe_len,
		struct xyt_struct * pstruct,
		struct xyt_struct * gstruct
		)
{
int np;
int gallery_len;

gallery_len = bozorth_gallery_init( gstruct );
np = bz_match( probe_len, gallery_len );
return bz_match_score( np, pstruct, gstruct );
}



