#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif

#include "../include/file-state.h"
#include "../include/text.h"
/* LoadDescript (0x211b8), used by the scrollable description panels. */
#include <stddef.h>
typedef struct {
    char *data;
    void *allocation;
    int size;
} DescriptionFile;
typedef struct {
    DescriptionFile file;
    unsigned short unk_c;
    unsigned short lines;
    int x;
    int y;
    short width;
    unsigned short height;
    unsigned char lineHeight;
    unsigned char unk_1d[3];
    unsigned short *page;
    unsigned *position;
    unsigned char kind;
    unsigned char outline;
    unsigned char unk_2a[2];
    unsigned char single;
    unsigned char next;
    unsigned char border;
} DescriptionRecord;
#ifndef C2R_PORT
_Static_assert(offsetof(DescriptionRecord, single) == 44, "description mode offset");
_Static_assert(offsetof(DescriptionRecord, border) == 46, "description border offset");
#endif
extern DescriptionRecord Descript;


#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...), atoi(const char *);
#endif
extern intptr_t MC_fsOpen(const char *, int, int);
extern int IsCorrectFilePointer(intptr_t );
extern void MC_fsClose(intptr_t ), MC_fsRead();
extern int MC_fsSeek(intptr_t , int, int);
extern _Bool FileOpen(const char *path, int mode);
extern void FileClose(void), Alloc(unsigned, void *), Free(void *);
extern int FileRead();
extern char *getDPtr(void *);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned), *memset(void *, int, unsigned);
#endif
/* LoadDescript 0x211b8, 428 bytes */
void LoadDescript(int resource, int section) {
    DescriptionFile file;
    char *scratch = TEMPchar.text;
    char *data;
    intptr_t handle;
    unsigned start = -1;
    int end = -1;
    int i;
    sprintf(scratch, "Describ%d.dat", resource);
    handle = MC_fsOpen(scratch, 1, 1);
    if (!IsCorrectFilePointer(handle)) {
        sprintf(scratch, "data/Describ%d.dat", resource);
        MC_fsClose(handle);
        FileOpen(scratch, 1);
        Alloc(FileSize, &file);
        FileRead(file.data, FileSize);
        FileClose();
    } else {
        MC_fsSeek(handle, 0, 2);
        FileSize = 255;
        Alloc(255, &file);
        MC_fsSeek(handle, 0, 0);
        MC_fsRead(handle, file.data, FileSize);
        MC_fsClose(handle);
    }
    file.data = getDPtr(file.allocation);
    data = file.data;
    for (i = 0; i < FileSize; i++) {
        /* Integer cursors retain the independent header and source bases. */
        intptr_t header = (intptr_t)data + i;
        if (((char *)header)[0] == '/' && ((char *)header)[1] == '/') {
            if (start != (unsigned)-1 && end == -1) {
                end = i - 2;
            }
            memset(scratch, 0, 255);
            i += 2;
            memcpy(scratch, data + i, 2);
            if (start != (unsigned)-1 && end != -1) {
                Descript.next = atoi(scratch);
            }
            if (atoi(scratch) == section) {
                while (((char *)header)[1] != '\r' && ((char *)header)[2] != '\n') {
                    if (((char *)header)[2] == '/') {
                        if (((char *)header)[3] == 's') {
                            Descript.single = 1;
                        } else if (((char *)header)[3] == 'b') {
                            Descript.border = 1;
                        }
                    }
                    i++;
                    header++;
                }
                start = i + 1;
            }
        }
    }
    if (end == -1) {
        end = FileSize;
    }
    Free(&Descript);
    Alloc(end - start + 1, &Descript);
    file.data = getDPtr(file.allocation);
    if (start == (unsigned)-1) {
        start = 0;
    }
    memcpy(Descript.file.data, file.data + start, end - start);
}
