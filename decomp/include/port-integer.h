#ifndef MATCHING_PORT_INTEGER_H
#define MATCHING_PORT_INTEGER_H

#ifdef C2R_PORT
#include <stdint.h>
#else
/* The matching compiler has no host libc sysroot. These are its native
   pointer-width integer types (int/unsigned int on the retail ARM ABI). */
typedef __INTPTR_TYPE__ intptr_t;
typedef __UINTPTR_TYPE__ uintptr_t;
#endif

#endif
