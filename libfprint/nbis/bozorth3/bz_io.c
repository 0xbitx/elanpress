



























































































#include <string.h>
#include <ctype.h>
#include <sys/time.h>
#include <bozorth.h>






static char program_buffer[ 1024 ];
static char * pfile;
static char * gfile;








char * get_progname( void )
{
return program_buffer;
}


char * get_probe_filename( void )
{
return pfile;
}


char * get_gallery_filename( void )
{
return gfile;
}




























#ifdef PARALLEL_SEARCH
int fd_readable( int fd )
{
int retval;
fd_set rfds;
struct timeval tv;


FD_ZERO( &rfds );
FD_SET( fd, &rfds );
tv.tv_sec = 0;
tv.tv_usec = 0;

retval = select( fd+1, &rfds, NULL, NULL, &tv );

if ( retval < 0 ) {
   perror( "select() failed" );
   return 0;
}

if ( FD_ISSET( fd, &rfds ) ) {

   return 1;
}


return 0;
}
#endif
