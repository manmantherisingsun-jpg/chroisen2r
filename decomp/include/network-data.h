#ifndef MATCHING_NETWORK_DATA_H
#define MATCHING_NETWORK_DATA_H

#include "file.h"

typedef struct NetData {
    unsigned char unk_0[184];
    /* NetRequestV keeps the live file allocation here while sending its chunks. */
    FileAllocation transferFile;
    unsigned short transferSize;
    unsigned char uploadSlot;
    unsigned char uploadPart;
    unsigned char transferCount;
    unsigned char unk_c9;
    char recipient[12];
    unsigned char unk_d6[22];
} NetData;

#ifndef C2R_PORT
_Static_assert(sizeof(NetData) == 236, "network data extent");
#endif
_Static_assert(__builtin_offsetof(NetData, transferFile) == 184, "network transfer file");
#ifndef C2R_PORT
_Static_assert(__builtin_offsetof(NetData, transferSize) == 196, "network transfer size");
_Static_assert(__builtin_offsetof(NetData, transferCount) == 200, "network transfer count");
_Static_assert(__builtin_offsetof(NetData, recipient) == 202, "network recipient");
_Static_assert(__alignof__(NetData) == 4, "network data alignment");
#endif

extern NetData gNetData;

#endif
