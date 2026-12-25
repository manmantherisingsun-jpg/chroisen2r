#ifndef MATCHING_FILE_H
#define MATCHING_FILE_H

typedef struct FileAllocation {
    unsigned char *data;
    void *allocation; /* MC_knlAlloc handle; getDPtr(allocation) gives data */
    int size;
} FileAllocation;

#ifndef C2R_PORT
_Static_assert(sizeof(FileAllocation) == 12, "file allocation record");
_Static_assert(__builtin_offsetof(FileAllocation, allocation) == 4, "file allocation owner");
_Static_assert(__builtin_offsetof(FileAllocation, size) == 8, "file allocation size");
#endif

extern FileAllocation FilePoint;
extern FileAllocation GameTip;

#endif
