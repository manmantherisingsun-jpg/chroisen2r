#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/runtime-globals.h"
/* Calls CpyFormalMessage, so that leaf stays in another unit. */
#ifndef C2R_PORT
extern void *memset(void *dst, int value, unsigned size);
extern char *strcpy(char *dst, const char *src);
#endif
extern void CpyFormalMessage(unsigned char *dst, const unsigned char *src);


/* FormalMessage2 0x184f0, 104 bytes */
void FormalMessage2(const char *text, int unused, int color) {
    unsigned char *base = FM_getItem;
    uintptr_t slot = (uintptr_t)base + 312;
    uintptr_t end = (uintptr_t)base - 104;
    (void)unused;
    do {
        CpyFormalMessage((unsigned char *)(slot + 104), (unsigned char *)slot);
        slot -= 104;
    } while (slot != end);
    if (base[417] > 5) base[417] = 5;
    if (base[105] > 0x25) base[105] = 0x25;
    memset(base + 4, 0, 50);
    strcpy((char *)base + 4, text);
    base[3] = (unsigned char)color;
    base[1] = 0x28;
}
