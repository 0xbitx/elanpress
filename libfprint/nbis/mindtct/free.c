





























































#include <stdio.h>
#include <lfs.h>








void free_dir2rad(DIR2RAD *dir2rad)
{
   g_free(dir2rad->cos);
   g_free(dir2rad->sin);
   g_free(dir2rad);
}









void free_dftwaves(DFTWAVES *dftwaves)
{
   int i;

   for(i = 0; i < dftwaves->nwaves; i++){
       g_free(dftwaves->waves[i]->cos);
       g_free(dftwaves->waves[i]->sin);
       g_free(dftwaves->waves[i]);
   }
   g_free(dftwaves->waves);
   g_free(dftwaves);
}









void free_rotgrids(ROTGRIDS *rotgrids)
{
   int i;

   for(i = 0; i < rotgrids->ngrids; i++)
      g_free(rotgrids->grids[i]);
   g_free(rotgrids->grids);
   g_free(rotgrids);
}









void free_dir_powers(double **powers, const int nwaves)
{
   int w;

   for(w = 0; w < nwaves; w++)
      g_free(powers[w]);

   g_free(powers);
}

