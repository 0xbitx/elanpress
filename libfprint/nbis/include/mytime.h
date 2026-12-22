











































#ifndef _MYTIME_H
#define _MYTIME_H




#ifdef TIMER
#include <sys/types.h>
#endif

#ifdef __MSYS__
#include <sys/time.h>
#else
#include <sys/times.h>
#endif

#ifdef TIMER
#define set_timer(_timer_); \
   {  \
      _timer_ = ticks();
#else
#define set_timer(_timer_);
#endif

#ifdef TIMER
#define time_accum(_timer_, _var_); \
      _var_ += (ticks() - _timer_)/(float)ticksPerSec(); \
   }
#else
#define time_accum(_timer_, _var_);
#endif

#ifdef TIMER
#define print_time(_fp_, _fmt_, _var_); \
    fprintf(_fp_, _fmt_, _var_);
#else
#define print_time(_fp_, _fmt_, _var_);
#endif

extern clock_t ticks(void);
extern int ticksPerSec(void);

extern clock_t total_timer;
extern float total_time;

extern clock_t imap_timer;
extern float imap_time;

extern clock_t bin_timer;
extern float bin_time;

extern clock_t minutia_timer;
extern float minutia_time;

extern clock_t rm_minutia_timer;
extern float rm_minutia_time;

extern clock_t ridge_count_timer;
extern float ridge_count_time;

#endif

