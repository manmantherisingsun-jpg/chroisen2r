#ifdef C2R_PORT
#include_next <errno.h>
#else
/* Declaration stand-in for the bionic <errno.h> the zlib unit includes. */
extern int errno;
#endif
