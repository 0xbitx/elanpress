


































































#include <stdio.h>
#include <lfs.h>
















int init_dir2rad(DIR2RAD **optr, const int ndirs)
{
   DIR2RAD *dir2rad;
   int i;
   double theta, pi_factor;
   double cs, sn;


   dir2rad = (DIR2RAD *)g_malloc(sizeof(DIR2RAD));


   dir2rad->ndirs = ndirs;


   dir2rad->cos = (double *)g_malloc(ndirs * sizeof(double));


   dir2rad->sin = (double *)g_malloc(ndirs * sizeof(double));



   pi_factor = 2.0*M_PI/(double)ndirs;


   for (i = 0; i < ndirs; ++i) {
      theta = (double)(i * pi_factor);
      cs = cos(theta);
      sn = sin(theta);


      cs = trunc_dbl_precision(cs, TRUNC_SCALE);
      sn = trunc_dbl_precision(sn, TRUNC_SCALE);
      dir2rad->cos[i] = cs;
      dir2rad->sin[i] = sn;
   }

   *optr = dir2rad;
   return(0);
}


















int init_dftwaves(DFTWAVES **optr, const double *dft_coefs,
                  const int nwaves, const int blocksize)
{
   DFTWAVES *dftwaves;
   int i, j;
   double pi_factor, freq, x;
   double *cptr, *sptr;


   dftwaves = (DFTWAVES *)g_malloc(sizeof(DFTWAVES));


   dftwaves->nwaves = nwaves;

   dftwaves->wavelen = blocksize;


   dftwaves->waves = (DFTWAVE **)g_malloc(nwaves * sizeof(DFTWAVE *));
   if(dftwaves == (DFTWAVES *)NULL){

      g_free(dftwaves);
      fprintf(stderr, "ERROR : init_dftwaves : malloc : dftwaves->waves\n");
      return(-21);
   }




   pi_factor = 2.0*M_PI/(double)blocksize;


   for (i = 0; i < nwaves; ++i) {

      dftwaves->waves[i] = (DFTWAVE *)g_malloc(sizeof(DFTWAVE));

      dftwaves->waves[i]->cos = (double *)g_malloc(blocksize * sizeof(double));

      dftwaves->waves[i]->sin = (double *)g_malloc(blocksize * sizeof(double));


      cptr = dftwaves->waves[i]->cos;
      sptr = dftwaves->waves[i]->sin;


      freq = pi_factor * dft_coefs[i];


      for (j = 0; j < blocksize; ++j) {

         x = freq * (double)j;

         *cptr++ = cos(x);
         *sptr++ = sin(x);
      }
   }

   *optr = dftwaves;
   return(0);
}




















































int get_max_padding_V2(const int map_windowsize, const int map_windowoffset,
                       const int dirbin_grid_w, const int dirbin_grid_h)
{
   int dft_pad, dirbin_pad, max_pad;
   double diag;
   double pad;













































   diag = sqrt((double)(2.0 * map_windowsize * map_windowsize));
   pad = (diag-map_windowsize)/(double)2.0;


   pad = trunc_dbl_precision(pad, TRUNC_SCALE);

   dft_pad = sround(pad) + map_windowoffset;




   diag = sqrt((double)((dirbin_grid_w*dirbin_grid_w)+
                        (dirbin_grid_h*dirbin_grid_h)));


   pad = (diag-1)/(double)2.0;


   pad = trunc_dbl_precision(pad, TRUNC_SCALE);
   dirbin_pad = sround(pad);

   max_pad = max(dft_pad, dirbin_pad);




   return(max_pad);
}




























int init_rotgrids(ROTGRIDS **optr, const int iw, const int ih, const int ipad,
                  const double start_dir_angle, const int ndirs,
                  const int grid_w, const int grid_h, const int relative2)
{
   ROTGRIDS *rotgrids;
   double pi_offset, pi_incr;
   int dir, ix, iy, grid_size, pw, grid_pad, min_dim;
   int *grid;
   double diag, theta, cs, sn, cx, cy;
   double fxm, fym, fx, fy;
   int ixt, iyt;
   double pad;


   rotgrids = (ROTGRIDS *)g_malloc(sizeof(ROTGRIDS));


   rotgrids->ngrids = ndirs;
   rotgrids->grid_w = grid_w;
   rotgrids->grid_h = grid_h;
   rotgrids->start_angle = start_dir_angle;
   rotgrids->relative2 = relative2;


   diag = sqrt((double)((grid_w*grid_w)+(grid_h*grid_h)));
   switch(relative2){
      case RELATIVE2CENTER:

         pad = (diag-1)/(double)2.0;


         pad = trunc_dbl_precision(pad, TRUNC_SCALE);
         grid_pad = sround(pad);
         break;
      case RELATIVE2ORIGIN:

         min_dim = min(grid_w, grid_h);


         pad = (diag-min_dim)/(double)2.0;


         pad = trunc_dbl_precision(pad, TRUNC_SCALE);
         grid_pad = sround(pad);
         break;
      default:
         fprintf(stderr,
                 "ERROR : init_rotgrids : Illegal relative flag : %d\n",
                 relative2);
         g_free(rotgrids);
         return(-31);
   }


   if(ipad == UNDEFINED)

      rotgrids->pad = grid_pad;
   else{


      if(ipad < grid_pad){

         fprintf(stderr, "ERROR : init_rotgrids : Pad passed is too small\n");
         g_free(rotgrids);
         return(-32);
      }

      rotgrids->pad = ipad;
   }


   grid_size = grid_w * grid_h;


   pw = iw + (rotgrids->pad<<1);


   cx = (grid_w-1)/(double)2.0;
   cy = (grid_h-1)/(double)2.0;


   rotgrids->grids = (int **)g_malloc(ndirs * sizeof(int *));


   pi_offset = start_dir_angle;
   pi_incr = M_PI/(double)ndirs;


   for (dir = 0, theta = pi_offset;
        dir < ndirs; dir++, theta += pi_incr) {


      rotgrids->grids[dir] = (int *)g_malloc(grid_size * sizeof(int));


      grid = rotgrids->grids[dir];


      cs = cos(theta);
      sn = sin(theta);


































      for (iy = 0; iy < grid_h; ++iy) {

         fxm = -1.0 * ((iy - cy) * sn);
         fym = ((iy - cy) * cs);



         if(relative2 == RELATIVE2ORIGIN){
            fxm += cx;
            fym += cy;
         }


         for (ix = 0; ix < grid_w; ++ix) {


             fx = fxm + ((ix - cx) * cs);
             fy = fym + ((ix - cx) * sn);


             fx = trunc_dbl_precision(fx, TRUNC_SCALE);
             fy = trunc_dbl_precision(fy, TRUNC_SCALE);
             ixt = sround(fx);
             iyt = sround(fy);





             *grid++ = ixt + (iyt * pw);
         }
      }
   }

   *optr = rotgrids;
   return(0);
}

















int alloc_dir_powers(double ***opowers, const int nwaves, const int ndirs)
{
   int w;
   double **powers;


   powers = (double **)g_malloc(nwaves * sizeof(double *));

   for(w = 0; w < nwaves; w++){

      powers[w] = (double *)g_malloc(ndirs * sizeof(double));
   }

   *opowers = powers;
   return(0);
}





























int alloc_power_stats(int **owis, double **opowmaxs, int **opowmax_dirs,
                      double **opownorms, const int nstats)
{
   int *wis, *powmax_dirs;
   double *powmaxs, *pownorms;

   ASSERT_SIZE_MUL(nstats, sizeof(int));
   ASSERT_SIZE_MUL(nstats, sizeof(double));


   wis = (int *)g_malloc(nstats * sizeof(int));


   powmaxs = (double *)g_malloc(nstats * sizeof(double));


   powmax_dirs = (int *)g_malloc(nstats * sizeof(int));


   pownorms = (double *)g_malloc(nstats * sizeof(double));

   *owis = wis;
   *opowmaxs = powmaxs;
   *opowmax_dirs = powmax_dirs;
   *opownorms = pownorms;
   return(0);
}



