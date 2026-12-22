

































































#include <stdio.h>
#include <lfs.h>

































int dft_dir_powers(double **powers, unsigned char *pdata,
               const int blkoffset, const int pw, const int ph,
               const DFTWAVES *dftwaves, const ROTGRIDS *dftgrids)
{
   int w, dir;
   int *rowsums;
   unsigned char *blkptr;



   if(dftgrids->grid_w != dftgrids->grid_h){
      fprintf(stderr, "ERROR : dft_dir_powers : DFT grids must be square\n");
      return(-90);
   }
   rowsums = (int *)g_malloc(dftgrids->grid_w * sizeof(int));
   memset(rowsums, 0, dftgrids->grid_w * sizeof(int));


   for(dir = 0; dir < dftgrids->ngrids; dir++){

      blkptr = pdata + blkoffset;
      sum_rot_block_rows(rowsums, blkptr,
                         dftgrids->grids[dir], dftgrids->grid_w);


      for(w = 0; w < dftwaves->nwaves; w++){
         dft_power(&(powers[w][dir]), rowsums,
                   dftwaves->waves[w], dftwaves->wavelen);
      }
   }


   g_free(rowsums);

   return(0);
}


















void sum_rot_block_rows(int *rowsums, const unsigned char *blkptr,
                        const int *grid_offsets, const int blocksize)
{
   int ix, iy, gi;


   gi = 0;


   for(iy = 0; iy < blocksize; iy++){


      rowsums[iy] = 0;

      for(ix = 0; ix < blocksize; ix++){

         rowsums[iy] += *(blkptr + grid_offsets[gi]);
         gi++;
      }
   }
}


















void dft_power(double *power, const int *rowsums,
               const DFTWAVE *wave, const int wavelen)
{
   int i;
   double cospart, sinpart;


   cospart = 0.0;
   sinpart = 0.0;


   for(i = 0; i < wavelen; i++){


      cospart += (rowsums[i] * wave->cos[i]);
      sinpart += (rowsums[i] * wave->sin[i]);
   }


   *power = (cospart * cospart) + (sinpart * sinpart);
}






































int dft_power_stats(int *wis, double *powmaxs, int *powmax_dirs,
                     double *pownorms, double **powers,
                     const int fw, const int tw, const int ndirs)
{
   int w, i;
   int ret;

   for(w = fw, i = 0; w < tw; w++, i++){
      get_max_norm(&(powmaxs[i]), &(powmax_dirs[i]),
                    &(pownorms[i]), powers[w], ndirs);
   }


   if((ret = sort_dft_waves(wis, powmaxs, pownorms, tw-fw)))
      return(ret);

   return(0);
}






















void get_max_norm(double *powmax, int *powmax_dir,
               double *pownorm, const double *power_vector, const int ndirs)
{
   int dir;
   double max_v, powsum;
   int max_i;
   double powmean;


   max_v = power_vector[0];
   max_i = 0;


   powsum = power_vector[0];


   for(dir = 1; dir < ndirs; dir++){
      powsum += power_vector[dir];
      if(power_vector[dir] > max_v){
         max_v = power_vector[dir];
         max_i = dir;
      }
   }

   *powmax = max_v;
   *powmax_dir = max_i;



   powmean = max(powsum, MIN_POWER_SUM)/(double)ndirs;

   *pownorm = *powmax / powmean;
}




















int sort_dft_waves(int *wis, const double *powmaxs, const double *pownorms,
                   const int nstats)
{
   int i;
   double *pownorms2;


   pownorms2 = (double *)g_malloc(nstats * sizeof(double));

   for(i = 0; i < nstats; i++){

      wis[i] = i;

      pownorms2[i] = powmaxs[i] * pownorms[i];
   }


   bubble_sort_double_dec_2(pownorms2, wis, nstats);


   g_free(pownorms2);

   return(0);
}

