































































#include <stdio.h>
#include <lfs.h>















int match_1st_pair(unsigned char p1, unsigned char p2,
                   int *possible, int *nposs)
{
   int i;


   *nposs = 0;


   for(i = 0; i < NFEATURES; i++){

      if((p1==g_feature_patterns[i].first[0]) &&
         (p2==g_feature_patterns[i].first[1])){

         possible[*nposs] = i;

         (*nposs)++;
      }
   }


   return(*nposs);
}

















int match_2nd_pair(unsigned char p1, unsigned char p2,
                   int *possible, int *nposs)
{
   int i;
   int tnposs;


   tnposs = *nposs;

   *nposs = 0;


   if(p1 == p2)

      return(*nposs);


   for(i = 0; i < tnposs; i++){

      if((p1==g_feature_patterns[possible[i]].second[0]) &&
         (p2==g_feature_patterns[possible[i]].second[1])){

         possible[*nposs] = possible[i];

         (*nposs)++;
      }
   }


   return(*nposs);
}

















int match_3rd_pair(unsigned char p1, unsigned char p2,
                   int *possible, int *nposs)
{
   int i;
   int tnposs;


   tnposs = *nposs;

   *nposs = 0;


   for(i = 0; i < tnposs; i++){

      if((p1==g_feature_patterns[possible[i]].third[0]) &&
         (p2==g_feature_patterns[possible[i]].third[1])){

         possible[*nposs] = possible[i];

         (*nposs)++;
      }
   }


   return(*nposs);
}




















void skip_repeated_horizontal_pair(int *cx, const int ex,
                   unsigned char **p1ptr, unsigned char **p2ptr,
                   const int iw, const int ih)
{
   int old1, old2;


   old1 = **p1ptr;
   old2 = **p2ptr;


   (*cx)++;
   (*p1ptr)++;
   (*p2ptr)++;


   while(*cx < ex){


      if((**p1ptr != old1) || (**p2ptr != old2))

         return;

      (*cx)++;
      (*p1ptr)++;
      (*p2ptr)++;
   }
}




















void skip_repeated_vertical_pair(int *cy, const int ey,
                   unsigned char **p1ptr, unsigned char **p2ptr,
                   const int iw, const int ih)
{
   int old1, old2;


   old1 = **p1ptr;
   old2 = **p2ptr;


   (*cy)++;
   (*p1ptr)+=iw;
   (*p2ptr)+=iw;


   while(*cy < ey){


      if((**p1ptr != old1) || (**p2ptr != old2))

         return;

      (*cy)++;
      (*p1ptr)+=iw;
      (*p2ptr)+=iw;
   }
}

