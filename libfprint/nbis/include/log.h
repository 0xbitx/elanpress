











































#ifndef _LOG_H
#define _LOG_H




#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>

#ifdef LOG_REPORT

#define LOG_FILE     "log.txt"
#endif


extern int open_logfile(void);
extern int close_logfile(void);
extern void print2log(char *, ...);

#endif
