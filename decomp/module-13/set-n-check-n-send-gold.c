#ifdef C2R_PORT
#include <stdlib.h>
#include <string.h>
#include <time.h>
#endif

#include "../include/frame-buffer.h"
#include "../include/graphics-globals.h"
/* Screen buffer, gold send, and the millisecond clock. Separate from the
   alloc wrappers so those calls stay external. */
#ifndef C2R_PORT
void *malloc(unsigned size);
void *memcpy(void *dst, const void *src, unsigned size);
long clock(void);
long time(long *unused);
#endif

extern unsigned char gNetData[];
extern char chTargetUserID[];
extern char chSendGold[];
extern void NetRequest(int kind, int a, int b);

/* SetNCheckNSendGold 0x63f64, 64 bytes */
void SetNCheckNSendGold(void) {
    memcpy(gNetData + 0xca, chTargetUserID, 12);
    memcpy(gNetData + 0xd6, chSendGold, 10);
    NetRequest(6, 0, 0);
}
