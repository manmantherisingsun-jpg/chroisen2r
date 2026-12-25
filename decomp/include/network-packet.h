#ifndef MATCHING_NETWORK_PACKET_H
#define MATCHING_NETWORK_PACKET_H

typedef struct ItemSendPacket {
    unsigned char kind;
    unsigned char level;
    unsigned char grade;
    unsigned char number;
    unsigned char unk_4[4];
    unsigned char options[3];
    unsigned char prefix;
    unsigned char values[3];
    unsigned char prefixValue;
    unsigned char count;
    unsigned char strengthen;
    unsigned char unk_12[184];
    char recipient[12];
    unsigned char unk_d6[22];
} ItemSendPacket;

typedef union NetPacketStorage {
    ItemSendPacket sendItem;
    unsigned char bytes[236];
    unsigned words[59];
} NetPacketStorage;

_Static_assert(sizeof(ItemSendPacket) == 236, "item send packet extent");
_Static_assert(sizeof(NetPacketStorage) == 236, "network packet allocation");
_Static_assert(__builtin_offsetof(ItemSendPacket, options) == 8, "packet option kinds");
_Static_assert(__builtin_offsetof(ItemSendPacket, values) == 12, "packet option values");
_Static_assert(__builtin_offsetof(ItemSendPacket, count) == 16, "packet item count");
_Static_assert(__builtin_offsetof(ItemSendPacket, recipient) == 202, "packet recipient");

extern NetPacketStorage gNetData;
extern unsigned char chTargetUserID[15];

#endif
