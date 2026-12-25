#ifdef C2R_PORT
#include_next <string.h>
#endif

/* Declaration stand-in for the bionic <string.h> the zlib unit includes; no
   original sysroot is available to the scorer. Declarations only. */
#include <stddef.h>
#ifndef C2R_PORT
void *memcpy(void *, const void *, size_t);
void *memset(void *, int, size_t);
int memcmp(const void *, const void *, size_t);
size_t strlen(const char *);
#endif
