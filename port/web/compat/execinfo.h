/* an empty backtrace() for the web build, the same stub as port/android/compat/execinfo.h: port/host/main.c's
   crash handler calls it, and here it prints nothing. Host code. */
#ifndef C2R_OWN_EXECINFO_H
#define C2R_OWN_EXECINFO_H
static inline int backtrace(void **frames, int size) { (void)frames; (void)size; return 0; }
static inline void backtrace_symbols_fd(void *const *frames, int size, int fd) { (void)frames; (void)size; (void)fd; }
#endif
