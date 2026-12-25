#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/map.h"
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
extern int sprintf(char *, const char *, ...);
#endif
extern const char *getDocumentFolder(void);
#ifndef C2R_PORT
extern void *fopen(const char *, const char *);
#endif
#ifdef C2R_PORT
extern int remove(const char *);
#else
extern int remove(const char *), puts(const char *);
#endif
/* MC_fsOpen 0x987d4, 156 bytes */
intptr_t MC_fsOpen(const char *name, int mode, int unused) {
    char path[1024];
    memset(path, 0, sizeof path);
    sprintf(path, "%s/%s", getDocumentFolder(), name);
    void *file;
    if (mode == 1) file = fopen(path, "rb");
    else if (mode == 4) file = fopen(path, "wb");
    else if (mode == 8) file = fopen(path, "wb+");
    else return -1;
    return file ? (intptr_t)file : -1;
}
extern int WINE_COS(int), WINE_SIN(int);

extern int IsMovable(void *, int, int);
/* RotatePosEntity 0x1c390, 180 bytes */
void RotatePosEntity(int cx, int cy, short *x, short *y, int angle) {
    int cosine = WINE_COS(angle);
    int sine = WINE_SIN(angle);
    int ox = *x, dy = *y - cy;
    int nx = ((ox - cx) * cosine + dy * sine * 2 + cx * 10000) / 10000;
    int ny = ((cx - ox) * sine + dy * cosine * 2 + cy * 20000) / 20000;
    if (IsMovable(&cumap, nx, ny) && nx <= cumap.width * 20 && nx >= 0 && ny <= cumap.height * 20 && ny >= 0) {
        *x = nx; *y = ny;
    }
}
