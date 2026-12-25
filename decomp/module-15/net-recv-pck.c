#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/network-state.h"
#include "../include/network-globals.h"
/* The pinned freestanding toolchain has no C library headers. */
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
#endif

struct NetPacket {
    unsigned char *data;
    uintptr_t handle;
    unsigned int size;
};



extern unsigned char NetDelay;
extern unsigned char NetProcessing;
extern unsigned char NetRequestKind;
extern struct NetPacket receivepacket;
extern struct NetPacket sendpacket;
extern int MC_netSocketRead(int, unsigned char *, int);
extern unsigned char *getDPtr(uintptr_t);
extern void Free(struct NetPacket *);
extern void NetBackword(unsigned int);

int netRecvPck(void)
{
    unsigned char buffer[3676];
    unsigned char *data;
    unsigned int kind;
    int count;

    memset(buffer, 0, sizeof(buffer));
    if (RsvPacketSize == 0) {
        count = MC_netSocketRead(sockFD, buffer, 8);
        recvsize = buffer[2] + ((long int)buffer[3] << 8);
    } else {
        count = MC_netSocketRead(sockFD, buffer, (int)((unsigned int)recvsize - (unsigned int)RsvPacketSize));
    }
    if (count == -19 || count == -7) {
        NetDelay = 10;
    }
    if (count == -19 || count == -7 || count == -10)
        return count;
    if (count < 0) {
        NetProcessing = 0;
        NetBackword(NetRequestKind);
        Free(&receivepacket);
        Free(&sendpacket);
        return -1;
    }
    if (count == 0)
        return -1;
    receivepacket.data = getDPtr(receivepacket.handle);
    memcpy(receivepacket.data + RsvPacketSize, buffer, count);
    RsvPacketSize += count;
    data = getDPtr(receivepacket.handle);
    receivepacket.data = data;
    if (RsvPacketSize < recvsize && (RsvPacketSize != 1 || data[0] != '0')) {
        kind = NetRequestKind;
        if (!((kind - 26U < 5U && RsvPacketSize == 8) ||
              (kind == 2 && RsvPacketSize > 0 && data[0] == '0')))
            return -1;
    }
    if (data[0] != '0')
        return 0;
    if (NetRequestKind == 2) {
        NetProcessing = 0;
        NetBackword(2);
    }
    return -1;
}
