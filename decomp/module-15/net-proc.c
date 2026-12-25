#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/network-state.h"
#include "../include/network-globals.h"
struct Packet {
    void *data;
    void *allocation;
    int size;
};
extern struct Packet receivepacket, sendpacket;
extern long long NetStepTime[8];
extern unsigned char NetProcStep, NetRequestKind, NetProcessing, NetDelay;
extern int sendPacketSize;
extern long long MC_knlCurrentTime(void);
extern void DrawNetWait(void), closeSocket(void), Free(struct Packet *);
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
#endif
extern void NetForword(int, int, int), MakePacketSmart(int);
extern int NetConnectCB(int, int, int), SocketConnectCB(int, int, int);
extern int MC_netConnect(int (*)(int, int, int), int);
extern int MC_utilInetAddrInt(const char *), MC_utilHtons(int);
extern int MC_netSocketConnect(int, int, int, int (*)(int, int, int), int);
extern int netWritePck(void);

/* NetProc 0x6c5b8, 548 bytes */
void NetProc(void)
{
    long long now = MC_knlCurrentTime();
    int result;
    if (now - NetStepTime[NetProcStep - 1] > 60000) {
        closeSocket();
        memset(NetStepTime, 0, sizeof(NetStepTime));
        NetForword(NetRequestKind, 2, NetProcStep);
        NetProcessing = 0;
        return;
    }
    DrawNetWait();
    if (NetDelay) {
        NetDelay--;
        return;
    }
    if (NetProcessing == 2) {
        if (now - NetStepTime[0] > 2000) {
            if (NetRequestKind >= 4)
                NetForword(NetRequestKind, 2, 0);
            else
                NetForword(NetRequestKind, 1, 0);
        }
        return;
    }
    if (NetProcStep == 1) {
        if (MC_netConnect(NetConnectCB, 0) >= 0) {
            NetStepTime[4] = MC_knlCurrentTime();
            NetProcStep = 5;
            MakePacketSmart(NetRequestKind);
            sendPacketSize = 0;
        }
        NetDelay = 3;
    } else if (NetProcStep == 2) {
        return;
    } else if (NetProcStep == 3) {
        {
            int address = MC_utilInetAddrInt("211.42.134.201");
            int port = MC_utilHtons((short)55000);
            result = MC_netSocketConnect(sockFD, address, port, SocketConnectCB, 0);
        }
        if (result == 0) {
            NetProcStep = 4;
            NetStepTime[3] = MC_knlCurrentTime();
        } else if (result == -10) {
            SocketConnectCB(0, 0, 0);
            NetStepTime[3] = MC_knlCurrentTime();
        } else {
            if (result != -7 && result != -19) {
                NetProcessing = 0;
                Free(&receivepacket);
                Free(&sendpacket);
                memset(NetStepTime, 0, sizeof(NetStepTime));
            }
            goto setNetDelay;
        }
    setNetDelay:
        NetDelay = 3;
    } else if (NetProcStep == 4) {
        return;
    } else if (NetProcStep == 5) {
        if (netWritePck() == 0) {
            NetProcStep = 6;
            NetStepTime[5] = MC_knlCurrentTime();
            NetForword(NetRequestKind, 0, 0);
            if (NetRequestKind == 2 && NetRequestParam[0] == 1) {
                NetProcessing = 0;
                memset(NetStepTime, 0, sizeof(NetStepTime));
                closeSocket();
            }
        }
        NetDelay = 10;
    } else if (NetProcStep == 7) {
        if (netWritePck() == 0) {
            NetProcStep = 8;
            NetStepTime[7] = MC_knlCurrentTime();
        }
    }
}
