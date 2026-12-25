#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/file.h"
#include "../include/world-globals.h"
#include "../include/allocation-pointer-api.h"
#ifndef C2R_PORT
_Static_assert(sizeof(int) == 4 && sizeof(long) == 4 && sizeof(void *) == 4, "ARM32 matching widths");
#endif
/* LoadBossAIPattern (0x3e8bc), called when loading boss AI assets.
   data/pattern.dat starts with one kind-count byte; every pattern kind owns
   three 55-byte records (Alloc stores MaxPatternKind * 3 * sizeof(BossAIPattern)),
   so a record is four 10-byte AI lanes followed by fifteen trailing bytes.
   DrawEntity and EnemyMove walk the same allocation as 55-byte rows and read the
   lane at +20 and the byte at +40 that this loader fills.

   An open-coded byte spelling lets GCC fold
   `(base + byteOffset) + 10` into `base + (byteOffset + 10)`;
   no pointer cast is needed. The trailing fifteen bytes are
   plain byte stores through one destination pointer (`adds r6,r2,r6`, 0x3e95a). */
typedef struct BossAIPattern {
    unsigned char lanes[4][10];
    unsigned char tail[15];
} BossAIPattern;
_Static_assert(sizeof(BossAIPattern) == 55, "boss AI pattern record");

extern FileAllocation patterndata;

extern _Bool FileOpen(const char *path, int mode);
extern void FileClose(void);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
#endif
/* Copies one 10-byte AI lane into a 55-byte record. */
static inline void CopyLane(unsigned char *record, int lane, const unsigned char *source) {
    memcpy(record + lane * 10, source, 10);
}
void LoadBossAIPattern(void) {
    int i;
    int offset;
    FileOpen("data/pattern.dat", 1);
    MaxPatternKind = FilePoint.data[1] / 3;
    Alloc(MaxPatternKind * 3 * sizeof(BossAIPattern), &patterndata);
    offset = 3;
    for (i = 0; i < MaxPatternKind * 3; i++) {
        int destination = offset - 3;
        unsigned char *out;
        unsigned char *in;
        CopyLane(patterndata.data + destination, 0, &FilePoint.data[offset]);
        CopyLane(patterndata.data + destination, 1, &FilePoint.data[offset + 10]);
        CopyLane(patterndata.data + destination, 2, &FilePoint.data[offset + 20]);
        CopyLane(patterndata.data + destination, 3, &FilePoint.data[offset + 30]);
        out = patterndata.data + destination;
        in = FilePoint.data + offset;
        out[40] = in[40];
        out[42] = in[41];
        out[43] = in[42];
        out[41] = in[43];
        out[44] = in[44];
        out[45] = in[45];
        out[46] = in[46];
        out[47] = in[47];
        out[48] = in[48];
        out[49] = in[49];
        out[50] = in[50];
        out[51] = in[51];
        out[52] = in[52];
        out[53] = in[53];
        out[54] = in[54];
        /* A sizeof step keeps the byte cursor a separate induction variable,
           as retail does, without a per-unit -fno-ivopts. */
        offset += sizeof(BossAIPattern);
    }
    FileClose();
}
