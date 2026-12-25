#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/file-state.h"
#include "../include/file.h"
#include "../include/runtime-globals.h"
/* PLT callers below . Callees stay external. */
extern int FileOpen(char *path, int mode);
extern void FileClose(void);
extern int FileRead(void *dst, int size);



extern intptr_t InData;
extern intptr_t MC_knlAlloc(int size);
extern void MC_knlFree(intptr_t handle);
extern void *getDPtr(intptr_t handle);
#ifndef C2R_PORT
extern void *memcpy(void *dst, const void *src, unsigned size);
#endif
extern void WMI_Decode(unsigned char *src, int size, char *image, char *plus4, char *plus8, char *plus10);
extern void WMI_AlphaDecode(unsigned char *src, int size, char *image, char *plus4, char *plus8, char *plus10);

/* PackedImageLoad_s 0x45160, 88 bytes */
void PackedImageLoad_s(char *image, char *path) {
    int wide = 200 << 3;
    int next = 201 << 3;
    if (FileOpen(path, 1) == 0) return;
    if (FileSize > 0)
        WMI_Decode(FilePoint.data, FileSize, image + wide, image + 0x644, image + next, image + 0x64a);
    FileClose();
}

/* PackedImageLoad 0x45230, 188 bytes */
void PackedImageLoad(char *image, char *path, int limit) {
    int header;
    int first;
    int second;
    int index = 0;
    intptr_t handle;
    int count;
    if (FileOpen(path, 1) == 0) return;
    FileRead(&header, 4);
    handle = MC_knlAlloc(header << 3);
    InData = handle;
    FileRead(getDPtr(handle), header << 3);
    while (1) {
        count = limit;
        if (count > header) count = header;
        handle = InData;
        if (index >= count) break;
        memcpy(&first, (char *)getDPtr(handle) + (index << 3), 4);
        memcpy(&second, (char *)getDPtr(InData) + (index << 3) + 4, 4);
        if (first > 0)
            WMI_Decode(FilePoint.data + FilePos + second, first, image, image + 4, image + 8, image + 10);
        index++;
        image += 16;
    }
    MC_knlFree(handle);
    FileClose();
}

/* PackedAlphaImageLoad 0x452ec, 188 bytes */
void PackedAlphaImageLoad(char *image, char *path, int limit) {
    int header;
    int first;
    int second;
    int index = 0;
    intptr_t handle;
    int count;
    if (FileOpen(path, 1) == 0) return;
    FileRead(&header, 4);
    handle = MC_knlAlloc(header << 3);
    InData = handle;
    FileRead(getDPtr(handle), header << 3);
    while (1) {
        count = limit;
        if (count > header) count = header;
        handle = InData;
        if (index >= count) break;
        memcpy(&first, (char *)getDPtr(handle) + (index << 3), 4);
        memcpy(&second, (char *)getDPtr(InData) + (index << 3) + 4, 4);
        if (first > 0)
            WMI_AlphaDecode(FilePoint.data + FilePos + second, first, image, image + 4, image + 8, image + 10);
        index++;
        image += 16;
    }
    MC_knlFree(handle);
    FileClose();
}



/* LoadEnemyKindA 0x31070, 56 bytes */
void LoadEnemyKindA(void) {
    FileOpen("data/enmkinda.dat", 1);
    memcpy(EnemyKindData, FilePoint.data + 3, 0x79e);
    FileClose();
}

