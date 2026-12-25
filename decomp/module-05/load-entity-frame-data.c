#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/file-state.h"
#include "../include/file.h"
/* LoadEntityFrameData (0x305f8), called after an entity kind's asset load. */
#include "../include/entity-data.h"


extern int FileOpen(const char *, int);
extern void FileClose(void);
extern int FileRead(void *, unsigned);
#ifdef C2R_PORT
extern void *MC_knlAlloc(unsigned);
#else
extern void *MC_knlAlloc(unsigned), *memcpy(void *, const void *, unsigned);
#endif
void LoadEntityFrameData(int kind, unsigned variant) {
    EntityKindRecord *owner = (EntityKindRecord *)gEntityKindData + kind;
    if (variant == 0) {
        if (FileOpen("data/frame0.dat", 1) != 0) {
            owner->frameData = MC_knlAlloc(FileSize);
            FileRead(owner->frameData, FileSize);
        } else {
            owner->frameData = 0;
            return;
        }
    } else {
        unsigned char *source;
        unsigned char recordSize;
        unsigned stride;
        long count;
        long i;
        long offset;
        long found;
        long output;
        if (owner->frameData != 0) {
            MC_knlFree(owner->frameData);
        }
        FileOpen("data/enmframe.dat", 1);
        source = FilePoint.data;
        found = 0;
        recordSize = source[0];
        stride = recordSize;
        count = source[1] + source[2] * 256;
        source += 3;
        i = 0;
        while (i < count) {
            unsigned key = source[0];
            i++;
            source += stride;
            found += variant == key;
        }
        if (found == 0) {
            FileClose();
            return;
        } else {
            unsigned char *data = MC_knlAlloc(found * stride + 3);
            owner->frameData = data;
            data[0] = recordSize;
            ((unsigned char *)owner->frameData)[1] = found;
            ((unsigned char *)owner->frameData)[2] = found >> 8;
            offset = 3;
            output = 0;
            for (i = 0; i < count; i++) {
                source = FilePoint.data + offset;
                if (variant == source[0]) {
                    int destination = output * stride + 3;
                    memcpy((unsigned char *)owner->frameData + destination, source, stride);
                    int next = output * stride + 4;
                    ((unsigned char *)owner->frameData)[destination] =
                        ((unsigned char *)owner->frameData)[next];
                    ((unsigned char *)owner->frameData)[next] = 0;
                    output++;
                }
                offset += stride;
            }
        }
    }
    FileClose();
}
