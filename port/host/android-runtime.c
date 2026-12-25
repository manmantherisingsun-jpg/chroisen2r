/* the Android runtime pieces the matched source links against. Host code.
   __aeabi_idiv/__aeabi_uidiv are called by name in five matched units. */
#include <stdarg.h>
#include <stdio.h>
int __aeabi_idiv(int a, int b) { return a / b; }
unsigned __aeabi_uidiv(unsigned a, unsigned b) { return a / b; }

/* Android liblog: printed only with C2R_LOG set in the environment. */
#include <stdlib.h>
int __android_log_print(int prio, const char *tag, const char *fmt, ...) {
    static int enabled = -1;
    va_list ap;
    int n;
    if (enabled < 0) enabled = getenv("C2R_LOG") != NULL;
    if (!enabled) return 0;
    va_start(ap, fmt);
    fprintf(stderr, "[%d %s] ", prio, tag);
    n = vfprintf(stderr, fmt, ap);
    fputc('\n', stderr);
    va_end(ap);
    return n;
}
