#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/allocation-pointer-api.h"
#include "../include/file-state.h"
/* FileOpen (0x44fac), opens resource/file bytes and expands the ZIPW wrapper.
   It returns IsCorrectFilePointer's _Bool (exact in decomp/module-01/sqr.c) or true, so the result is _Bool.
   Every caller passes a mode argument (1); retail never reads it.
   Success leaves FilePoint naming the loaded (and maybe expanded) block, FileSize holding its
   length and FilePos reset; a failure returns 0 with FilePoint untouched. Each success arm resets
   the read cursor itself, which is why retail's tail (0x450b0: store 0 to FilePos, store 1 to the
   result slot and reload it for the return) is reached from both arms. */
#include <stddef.h>

#ifndef C2R_PORT
extern void *memset(void *, int, unsigned), *memcpy(void *, const void *, unsigned);
#endif
extern intptr_t MC_fsOpen(const char *, int, int);
extern _Bool IsCorrectFilePointer(intptr_t value);
extern int MC_knlGetResourceID(const char *, unsigned *);
extern int MC_knlGetResource(const char *, void *, unsigned);
extern int MC_fsSeek(intptr_t , int, int), MC_fsTell(intptr_t );
extern int MC_fsRead(intptr_t , void *, unsigned), MC_fsClose(intptr_t );
extern void Free(FileAllocation *);
extern void *MC_knlAlloc(unsigned);
extern void MC_knlFree(void *);
extern int uncompress(void *, unsigned *, const void *, unsigned);
/* FileOpen 0x44fac, 292 bytes */
_Bool FileOpen(const char *path, int mode) {
    unsigned header[3];
    FileAllocation input = {0, 0, 0};
    intptr_t file;
    _Bool valid;
    unsigned *size;
    memset(header, 0, sizeof header);
    file = MC_fsOpen(path, 1, 1);
    valid = IsCorrectFilePointer(file);
    size = (unsigned *)&FileSize;
    if (valid == 0) {
        if (MC_knlGetResourceID(path, size) < 0) {
            goto done;
        }
        Alloc(*size, &input);
        MC_knlGetResource(path, input.data, *size);
    } else {
        MC_fsSeek(file, 0, 2);
        *size = MC_fsTell(file);
        Alloc(*size, &input);
        MC_fsSeek(file, 0, 0);
        MC_fsRead(file, input.data, *size);
        MC_fsClose(file);
    }
    memcpy(header, getDPtr(input.allocation), 8);
    if (header[1] == 0x5750495a) {
        unsigned expanded = header[0];
        if (FilePoint.allocation) {
            MC_knlFree(FilePoint.allocation);
        }
        FilePoint.allocation = MC_knlAlloc(header[0]);
        FilePoint.data = getDPtr(FilePoint.allocation);
        input.data = getDPtr(input.allocation);
        uncompress(FilePoint.data, &expanded, input.data + 8, (unsigned)*size - 8);
        *size = expanded;
        FilePoint.size = expanded;
        Free(&input);
        FilePos = 0;
    } else {
        FilePoint.allocation = input.allocation;
        FilePoint.data = getDPtr(input.allocation);
        FilePoint.size = input.size;
        *size = input.size;
        FilePos = 0;
    }
    valid = 1;
done:
    return valid;
}
