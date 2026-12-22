




























































#include <log.h>






int open_logfile(void)
{
#ifdef LOG_REPORT
      fprintf(stderr, "ERROR : open_logfile : fopen : %s\n", LOG_FILE);
      return(-1);
   }
#endif

   return(0);
}



void print2log(char *fmt, ...)
{
#ifdef LOG_REPORT
   va_list ap;

   va_start(ap, fmt);
   va_end(ap);
#endif
}



int close_logfile(void)
{
#ifdef LOG_REPORT
      fprintf(stderr, "ERROR : close_logfile : fclose : %s\n", LOG_FILE);
      return(-1);
   }
#endif

   return(0);
}

