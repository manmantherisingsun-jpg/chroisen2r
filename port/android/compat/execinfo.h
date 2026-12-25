/* bionic declares backtrace() only from API 33 (minSdk is 29). port/host/main.c's crash handler
   prints a backtrace; on Android the tombstone/logcat carries it instead. Host code. */
#ifndef C2R_ANDROID_EXECINFO_H
#define C2R_ANDROID_EXECINFO_H
static inline int backtrace(void **frames, int size) { (void)frames; (void)size; return 0; }
static inline void backtrace_symbols_fd(void *const *frames, int size, int fd) { (void)frames; (void)size; (void)fd; }
#endif
