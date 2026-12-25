#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/network-state.h"
#include "../include/file-state.h"
#include "../include/file.h"
#include "../include/text.h"
/* NetRequest (, Thumb, 456 bytes). */


typedef struct RequestData {
    unsigned char unk_0[184];
    FileAllocation file;
    unsigned short count;
    unsigned char selection;
    unsigned char loaded;
    unsigned char pages;
    unsigned char unk_c9[35];
} RequestData;

#ifndef C2R_PORT
_Static_assert(sizeof(RequestData) == 236, "network request allocation");
#endif
_Static_assert(__builtin_offsetof(RequestData, file) == 184, "request upload allocation");
#ifndef C2R_PORT
_Static_assert(__builtin_offsetof(RequestData, count) == 196, "request upload size");
_Static_assert(__builtin_offsetof(RequestData, loaded) == 199, "request upload flag");
#endif

extern FileAllocation sendpacket, receivepacket;
extern RequestData gNetData;

extern int  sendPacketSize;
extern long long NetStepTime[8];
extern unsigned char NetProcessing, NetProcStep, NetDelay, NetRequestKind;


extern void Free(FileAllocation *buffer);
extern void Alloc(int size, FileAllocation *buffer);
extern int CanSave(void);
extern void FormalMessage2(const char *text, int unused, int color);
#ifndef C2R_PORT
extern int sprintf(char *destination, const char *format, ...);
#endif
/* The third call-site word is present although this platform body ignores it. */
extern intptr_t MC_fsOpen(const char *path, int mode, int option);
extern unsigned int MC_fsRead(intptr_t file, void *destination, unsigned int size);
extern int MC_fsSeek(intptr_t file, long offset, int origin);
extern int MC_fsClose(intptr_t file);
extern long long MC_knlCurrentTime(void);

void NetRequest(int kind, int first, int second)
{
    int refusal;
    intptr_t file;
    int size;

#ifdef C2R_PORT
    extern int port_game_chro_open(int);
    if (port_game_chro_open(kind)) return;
#endif
    Free(&sendpacket);
    Free(&receivepacket);
    Alloc(3676, &sendpacket);
    Alloc(3676, &receivepacket);
    if ((unsigned int)kind - 5U < 2U || kind == 8) {
        refusal = CanSave();
        switch (refusal) {
        case 1:
            FormalMessage2(ppStr.text + 511000, 0, 2);
            return;
        case 2:
            FormalMessage2(ppStr.text + 512000, 0, 2);
            return;
        case 3:
            FormalMessage2(ppStr.text + 513000, 0, 2);
            return;
        }
    }
    if (kind == 23 && gNetData.loaded == 0) {
        sprintf(TEMPchar.text, "save%d.dat", first);
        file = MC_fsOpen(TEMPchar.text, 1, 1);
        MC_fsRead(file, &FileSize, 4);
        Alloc((int)FileSize, &FilePoint);
        MC_fsSeek(file, 0, 0);
        MC_fsRead(file, FilePoint.data, FileSize);
        MC_fsClose(file);
        size = FilePoint.size;
        gNetData.count = (unsigned short)size;
        gNetData.file.data = FilePoint.data;
        gNetData.file.allocation = FilePoint.allocation;
        gNetData.file.size = FilePoint.size;
        gNetData.selection = (unsigned char)((unsigned int)second + 1U);
        gNetData.loaded = 0;
        gNetData.pages = (unsigned char)(((int)(unsigned short)size + 599) / 600);
    }
    NetStepTime[0] = MC_knlCurrentTime();
    NetProcessing = 1;
    NetProcStep = 1;
    NetDelay = 0;
    NetRequestKind = (unsigned char)kind;
    sendPacketSize = 0;
    RsvPacketSize = 0;
    NetRequestParam[0] = first;
    NetRequestParam[1] = second;
}
