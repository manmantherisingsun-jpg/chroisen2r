#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/network-state.h"
#include "../include/file.h"
#include "../include/text.h"
enum { SAVE_UPLOAD_REQUEST = 23, PACKET_CAPACITY = 3676, SAVE_CHUNK_SIZE = 600 };


struct NetworkData {
    unsigned char unk_0[184];
    FileAllocation upload;
    unsigned short uploadSize;
    unsigned char uploadSlot;
    unsigned char uploadPart;
    unsigned char uploadParts;
};
extern struct NetworkData gNetData;
extern FileAllocation sendpacket, receivepacket;
extern int  sendPacketSize;
extern long long NetStepTime[];
extern unsigned char NetProcStep, NetProcessing, NetDelay, NetRequestKind;

extern void Free(FileAllocation *), Alloc(int, FileAllocation *);
extern _Bool FileOpen(const char *path, int mode);
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
#endif
extern long long MC_knlCurrentTime(void);
/* NetRequestV 0x68620, 312 bytes */
void NetRequestV(int kind, int argument, int extra) {
    Free(&sendpacket);
    Free(&receivepacket);
    Alloc(PACKET_CAPACITY, &sendpacket);
    Alloc(PACKET_CAPACITY, &receivepacket);
    if (kind == SAVE_UPLOAD_REQUEST && !gNetData.uploadPart) {
        int size;
        sprintf(TEMPchar.text, "save%d.dat", argument);
        FileOpen(TEMPchar.text, 1);
        size = FilePoint.size;
        gNetData.uploadSize = size;
        gNetData.upload.data = FilePoint.data;
        gNetData.upload.allocation = FilePoint.allocation;
        gNetData.upload.size = size;
        gNetData.uploadSlot = extra;
        gNetData.uploadPart = 0;
        gNetData.uploadParts = ((size & 0xffff) + SAVE_CHUNK_SIZE - 1) / SAVE_CHUNK_SIZE;
    }
    NetStepTime[0] = MC_knlCurrentTime();
    NetProcessing = 1;
    NetProcStep = 1;
    NetDelay = 0;
    NetRequestKind = kind;
    sendPacketSize = 0;
    RsvPacketSize = 0;
    NetRequestParam[0] = argument;
    NetRequestParam[1] = extra;
}
