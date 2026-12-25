#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/file.h"
#include "../include/network-state.h"
#include "../include/network-globals.h"

extern int sendPacketSize;
extern FileAllocation sendpacket;
extern FileAllocation receivepacket;

void *getDPtr(void *allocation);
int MC_netSocketWrite(int fd, void *buf, int n);
#ifndef C2R_PORT
void *memset(void *d, int v, unsigned n);
#endif

/* netWritePck 0x6a538, 132 bytes */
int netWritePck(void) {
    int diff = BasepacketSize - sendPacketSize;
    void *buf = getDPtr(sendpacket.allocation);
    sendpacket.data = buf;
    if (diff <= 0) return -1;
    int wrote = MC_netSocketWrite(sockFD, (char *)buf + sendPacketSize, diff);
    if (wrote < 0) return wrote;
    sendPacketSize = sendPacketSize + wrote;
    if (BasepacketSize != sendPacketSize) return -1;
    void *incoming = getDPtr(receivepacket.allocation);
    receivepacket.data = incoming;
    memset(incoming, 48, 4);
    BasepacketSize = 0;
    return 0;
}

extern unsigned char NetProcStep;
extern unsigned char NetProcessing;
extern unsigned char NetRequestKind;
extern long long NetStepTime[8];
extern void MakePacket(int kind, int flag);
extern void Free(void *p);
extern long long MC_knlCurrentTime(void);

/* SocketConnectCB 0x6af54, 140 bytes */
int SocketConnectCB(int ignored, int status) {
    if (NetProcStep > 4) return status;
    if (status >= 0) {
        NetProcStep = 5;
        NetStepTime[4] = MC_knlCurrentTime();
        MakePacket(NetRequestKind, 1);
        sendPacketSize = 0;
        return status;
    }
    NetProcessing = 0;
    Free(&receivepacket);
    Free(&sendpacket);
    memset(&NetStepTime, 0, 64);
    return status;
}
