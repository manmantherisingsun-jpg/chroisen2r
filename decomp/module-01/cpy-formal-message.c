#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/file-state.h"
#include "../include/file.h"
#include "../include/entity.h"
#include "../include/allocation-pointer-api.h"
/* PLT callers below . Guest declarations for ARM comparison. */
#ifndef C2R_PORT
extern void *memcpy(void *dst, const void *src, unsigned size);
extern void *memset(void *dst, int value, unsigned size);
#endif

/* CpyFormalMessage 0x18298, 32 bytes */
void CpyFormalMessage(unsigned char *dst, const unsigned char *src) {
    if (src[1]) {
        dst[3] = src[3];
        dst[1] = src[1];
        dst[0] = src[0];
        memcpy(dst + 4, src + 4, 50);
    }
}

extern unsigned char NetData[];

/* setNetData 0x18ea4, 52 bytes */
void setNetData(int index, const unsigned char *src) {
    unsigned char *base = NetData;
    int shift = index << 4;
    unsigned char *dst = base + shift;
    memcpy(dst, src + 4, 8);
    dst[8] = src[12];
    dst[9] = src[14];
    dst = base + shift + 8;
    dst[2] = src[15];
    dst[3] = src[16];
}




/* FileRead 0x451f8, 56 bytes */
int FileRead(void *dst, int size) {
    memcpy(dst, (char *)getDPtr(FilePoint.allocation) + FilePos, (unsigned)size);
    FilePos = size + FilePos;
    return size;
}
