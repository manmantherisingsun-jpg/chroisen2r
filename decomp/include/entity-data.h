/* Guest entity asset records used by LoadEntityData (0x3070c) and
 * FreeEntityData (0x30ee0), called by entity load/unload services. */
#ifndef MATCHING_ENTITY_DATA_H
#define MATCHING_ENTITY_DATA_H
#include <stddef.h>
typedef struct __attribute__((packed)) {
    unsigned char image[2];
    unsigned char position[3];
    unsigned char flags[2];
} EntityPart;
typedef struct {
    unsigned char count;
    unsigned char unknown_0001[3];
    EntityPart *parts;
} EntityFrame;
typedef struct {
    unsigned char unknown_0000;
    unsigned char unknown_0001;
    unsigned char position[2];
    unsigned char count;
    unsigned char unknown_0005[3];
    EntityPart *parts;
} EntityAnimation;
typedef struct {
    int count;
    EntityAnimation *animations;
} EntityAnimationSet;
typedef struct {
    unsigned char unknown_0000[2];
    unsigned char width;
    unsigned char height;
    void *data;
} EntityGrid;
typedef struct {
    EntityFrame *frames;
    EntityAnimationSet *sets;
    EntityGrid *grids;
    unsigned char kind;
    unsigned char unknown_000d;
    unsigned char unknown_000e[2];
    unsigned short setCount;
    unsigned short frameCount;
    unsigned short gridCount;
    unsigned short unknown_0016;
    unsigned char *gridKinds;
    unsigned char imageCount;
    unsigned char unknown_001d[3];
    unsigned short *imageSizes;
    unsigned char *imageHeights;
    void *images[10];
    void *frameData;
} EntityKindRecord;
_Static_assert(sizeof(EntityPart) == 7, "entity part stride");
#ifndef C2R_PORT
_Static_assert(sizeof(EntityAnimation) == 12, "entity animation stride");
_Static_assert(sizeof(EntityKindRecord) == 0x54, "entity asset owner stride");
_Static_assert(offsetof(EntityKindRecord, frameData) == 0x50, "entity frame data offset");
#endif
extern int gEntityKindData[];
extern int gEntityCount;
extern struct { unsigned char unknown_0000[0x10d2]; unsigned char kind; unsigned char unknown_10d3[0x31]; } gEntity[];
extern void MC_knlFree(void *);
#endif
