#ifdef C2R_PORT
#include_next <stdlib.h>
#endif

/* Declaration stand-in for the bionic <stdlib.h> the zlib unit includes. */
#include <stddef.h>
#ifndef C2R_PORT
void *malloc(size_t);
void *calloc(size_t, size_t);
void free(void *);
#endif
