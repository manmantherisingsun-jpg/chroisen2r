#ifndef MATCHING_ENTITY_MOTION_H
#define MATCHING_ENTITY_MOTION_H

typedef struct MotionPart {
    unsigned short image;
    unsigned char position[3];
    unsigned char flags[2];
} __attribute__((packed)) MotionPart;
typedef struct MotionFrame {
    unsigned char count;
    MotionPart *parts;
} MotionFrame;
typedef struct MotionStep {
    unsigned char bodyPart;
    unsigned short frame;
#if defined(C2R_PORT) && __SIZEOF_POINTER__ == 8
    /* LP64 port: DrawEntity reads count/parts as an embedded MotionFrame (offset 4 with 4-byte pointers); with
       8-byte pointers that frame starts at 8, so count moves there too. Unchanged for ARM and i386. */
    unsigned char portPad[4];
#endif
    unsigned char count;
    MotionPart *parts;
} MotionStep;
typedef struct MotionSet {
    int count;
    MotionStep *steps;
} MotionSet;
/* One cell of a motion grid: a part's signed x/y offset in one frame. */
typedef struct PartPosition {
    signed char x;
    signed char y;
} PartPosition;
typedef struct MotionGrid {
    unsigned char image[2];
    unsigned char width;
    unsigned char height;
    PartPosition *data;
} MotionGrid;
typedef struct EntityKindDataRecord {
    MotionFrame *frames;
    MotionSet *sets;
    MotionGrid *grids;
    unsigned char kind;
    unsigned char unk_d;
    unsigned short unk_e;
    unsigned short setCount;
    unsigned short frameCount;
    unsigned short gridCount;
    unsigned short unk_16;
    unsigned char *gridKinds;
    unsigned char imageCount;
    unsigned short *imageSizes;
    unsigned char *imageHeights;
    void *images[10];
    void *frameData;
} EntityKindDataRecord;
extern EntityKindDataRecord gEntityKindData[20];

_Static_assert(sizeof(MotionPart) == 7, "entity motion part stride");
#ifndef C2R_PORT
_Static_assert(sizeof(MotionFrame) == 8, "entity motion frame stride");
_Static_assert(sizeof(MotionStep) == 12, "entity motion step stride");
_Static_assert(sizeof(MotionSet) == 8, "entity motion set stride");
#endif
_Static_assert(sizeof(PartPosition) == 2, "motion grid cell");
#ifndef C2R_PORT
_Static_assert(sizeof(MotionGrid) == 8, "entity motion grid stride");
_Static_assert(sizeof(EntityKindDataRecord) == 0x54, "entity kind data stride");
#endif
_Static_assert(__builtin_offsetof(MotionStep, frame) == 2, "motion step frame index");
#ifndef C2R_PORT
_Static_assert(__builtin_offsetof(MotionStep, parts) == 8, "motion step parts");
_Static_assert(__builtin_offsetof(EntityKindDataRecord, frameData) == 0x50, "entity kind frame data");
#endif

extern void DrawMotion(int, MotionFrame *, int, int, int, int, int, int, int, int, void *);

#endif
