

























































#include <bozorth.h>





int colp[ COLP_SIZE_1 ][ COLP_SIZE_2 ];




int scols[ SCOLS_SIZE_1 ][ COLS_SIZE_2 ];

int fcols[ FCOLS_SIZE_1 ][ COLS_SIZE_2 ];

int * scolpt[ SCOLPT_SIZE ];

int * fcolpt[ FCOLPT_SIZE ];

int sc[ SC_SIZE ];

int yl[ YL_SIZE_1 ][ YL_SIZE_2 ];





#ifdef TARGET_OS
   int rq[ RQ_SIZE ];
   int tq[ TQ_SIZE ];
   int zz[ ZZ_SIZE ];

   int rx[ RX_SIZE ];
   int mm[ MM_SIZE ];
   int nn[ NN_SIZE ];

   int qq[ QQ_SIZE ];

   int rk[ RK_SIZE ];

   int cp[ CP_SIZE ];
   int rp[ RP_SIZE ];

   int rf[RF_SIZE_1][RF_SIZE_2];
   int cf[CF_SIZE_1][CF_SIZE_2];

   int bz_y[20000];
#else
   int rq[ RQ_SIZE ] = {};
   int tq[ TQ_SIZE ] = {};
   int zz[ ZZ_SIZE ] = {};

   int rx[ RX_SIZE ] = {};
   int mm[ MM_SIZE ] = {};
   int nn[ NN_SIZE ] = {};

   int qq[ QQ_SIZE ] = {};

   int rk[ RK_SIZE ] = {};

   int cp[ CP_SIZE ] = {};
   int rp[ RP_SIZE ] = {};

   int rf[RF_SIZE_1][RF_SIZE_2] = {};
   int cf[CF_SIZE_1][CF_SIZE_2] = {};

   int bz_y[20000] = {};
#endif

