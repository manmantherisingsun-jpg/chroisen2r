#include "../include/network-globals.h"


struct Packet {
    void *data;
    void *allocation;
    int size;
};
extern struct Packet receivepacket, sendpacket;

extern void NetForword(int, int, int);

extern void Free(struct Packet *);

/* NetBackword */
void NetBackword(int kind) {
    NetForword(kind, 2, 0);
    switch (kind) {
    case 10:
        NetPage[1] = NetPage[0];
        break;
    case 16:
        NetPage[1] = NetPage[0];
        break;
    case 9:
        NetPage[1] = NetPage[0];
        break;
    }
    Free(&receivepacket);
    Free(&sendpacket);
}
