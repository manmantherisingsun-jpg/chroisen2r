#ifdef C2R_PORT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif

#include "../include/primitive.h"
#include "../include/options.h"
#include "../include/graphics-state.h"
/* MakePacket (0x6a66c): builds request `type` in the send buffer: the "KP" header, the game id,
 * the packet type, then the request body (user key, phone, carrier code, version, ...).
 * `arg` is the request's one-byte argument. */

/* Plain records (see LoadData's note on byte-view unions and alias analysis). */
typedef struct FileBlock {
    char *data;
    void *allocation;
    int size;
} FileBlock;

/* Device header: phone number and model from the system properties (as App_Main's). */
typedef struct DeviceHeader {
    char phoneNumber[40];
    char phoneModel[11];
} DeviceHeader;

/* Request/reply scratch shared by the network screens (layout as KeyPopup's view). */
typedef struct NetworkData {
    unsigned char unk_0[4];
    int unk_4[42];           /* [4], [5] dungeon key, [6], [7], [12 + n] request values */
    int unk_ac;              /* cash item */
    int unk_b0;              /* cash item kind */
    int unk_b4;
    char *transferData;  /* the file NetRequestV is sending */
    void *transferOwner;
    int transferBytes;
    unsigned short transferSize;
    unsigned char unk_c6;
    unsigned char unk_c7;    /* chunk index */
    unsigned char transferCount;
    unsigned char unk_c9;
    char recipient[12];
    char unk_d6[11];
    unsigned char unk_e1;
    unsigned char unk_e2;
    unsigned char unk_e3;
    unsigned char unk_e4;
    unsigned char unk_e5;
    unsigned char unk_e6;
    unsigned char unk_e7;
    unsigned char unk_e8;
    unsigned char unk_e9;
    unsigned char unk_ea;
    unsigned char unk_eb;
} NetworkData;
#ifndef C2R_PORT
_Static_assert(sizeof(NetworkData) == 236, "network data extent");
_Static_assert(__builtin_offsetof(NetworkData, transferSize) == 0xc4, "transfer size");
_Static_assert(__builtin_offsetof(NetworkData, recipient) == 0xca, "recipient");
_Static_assert(__builtin_offsetof(NetworkData, unk_e1) == 0xe1, "search bytes");
#endif

extern FileBlock sendpacket;
extern NetworkData gNetData;
extern DeviceHeader MyHeader;
extern int NetRequestParam;
extern int BasepacketSize;
extern unsigned char chUserID[12];

extern void *getDPtr(void *);
extern int getBPServerGameID(void);
extern int getCashItemCode(int, char *, int);
extern int getDungeonNetDBIndex(int, int);
#ifndef C2R_PORT
extern int atoi(const char *);
extern void *memcpy(void *, const void *, unsigned);
extern void *memset(void *, int, unsigned);
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
extern unsigned strlen(const char *);
#endif

void MakePacket(int type, int arg) {
    char *p;
    int value;
    char version[8];
    char game[12];
    char userKey[12];
    char carrier[16];
    char itemCode[16];
    int size;
    int remaining;
    int c;
    int code;

    strcpy(game, "Pinkppink");
    sendpacket.data = getDPtr(sendpacket.allocation);
    memset(sendpacket.data, 0, sendpacket.size);
    memset(version, 0, 6);
    memset(carrier, 0, 13);
    memset(itemCode, 0, 13);
    memcpy(userKey, MyOption.record.userId, 12);
    switch (m_Carrier) {
    case 0:
        strcpy(carrier, "OA00275886");
        break;
    case 1:
        strcpy(carrier, "OA00283189");
        break;
    case 2:
        strcpy(carrier, "OA00290131");
        break;
    case 3:
        strcpy(carrier, "OA00275886");
        break;
    case 10:
        strcpy(carrier, "8100F035");
        break;
    case 11:
        strcpy(carrier, "8100FC61");
        break;
    case 12:
        strcpy(carrier, "810106B0");
        /* fall through: retail copies the code twice */
    case 14:
        strcpy(carrier, "810106B0");
        break;
    case 20:
        strcpy(carrier, "Q02010131996");
        break;
    case 21:
        strcpy(carrier, "Q02010146431");
        break;
    case 22:
        strcpy(carrier, "Q02010158528");
        break;
    case 23:
        strcpy(carrier, "QAC010179144");
        break;
    case 30:
        strcpy(carrier, "GOOGLEPLAY");
        break;
    case 31:
        strcpy(carrier, "GOOGLEFREE");
        break;
    case 32:
        strcpy(carrier, "GOOGLEFULL");
        break;
    case 40:
        strcpy(carrier, "IPHONE");
        break;
    case 41:
        strcpy(carrier, "IPHONEFREE");
        break;
    }
    sprintf(version, "1.%d.%d", 0, 6);
    sendpacket.data[0] = 'K';
    sendpacket.data[1] = 'P';
    sendpacket.data[2] = 60;
    sendpacket.data[3] = 0;
    sendpacket.data[4] = getBPServerGameID();
    p = sendpacket.data;
    p[5] = 0;
    p[6] = type;
    p[7] = 0;
    switch (type) {
    case 1:
        BasepacketSize = 100;
        p[2] = 100;
        p = sendpacket.data;
        memcpy(p + 8, userKey, 12);
        memcpy(p + 20, MyHeader.phoneModel, 11);
        memcpy(p + 32, carrier, 13);
        memcpy(p + 44, version, 6);
        switch (m_Carrier) {
        case 0:
            p[49] = 'S';
            break;
        case 1:
            p[49] = 'S';
            p[50] = 'F';
            break;
        case 2:
            p[49] = 'S';
            p[50] = 'U';
            break;
        case 10:
            p[49] = 'K';
            break;
        case 11:
            p[49] = 'K';
            p[50] = 'F';
            break;
        case 12:
            p[49] = 'K';
            p[50] = 'U';
            break;
        case 20:
            p[49] = 'L';
            break;
        case 21:
            p[49] = 'L';
            p[50] = 'F';
            break;
        case 22:
            p[49] = 'L';
            p[50] = 'U';
            break;
        case 23:
            p[49] = 'L';
            p[50] = 'A';
            break;
        case 30:
            p[49] = 'G';
            break;
        case 31:
            p[49] = 'G';
            p[50] = 'F';
            break;
        case 32:
            p[49] = 'G';
            p[50] = 'U';
            break;
        case 40:
            p[49] = 'I';
            break;
        case 41:
            p[49] = 'I';
            p[50] = 'F';
            break;
        }
        p[56] = arg;
        memcpy(p + 60, MyHeader.phoneNumber, 40);
        if (MyOption.record.userId[0] == 0) {
            memcpy(p + 8, chUserID, 12);
        }
        break;
    case 2:
        BasepacketSize = 25;
        p[2] = 25;
        p = sendpacket.data;
        memcpy(p + 8, userKey, 12);
        p[20] = 1;
        p[21] = arg;
        break;
    case 3:
        if (gNetData.unk_b0 == 502) {
            getCashItemCode(gNetData.unk_ac, itemCode, 1);
        } else if (gNetData.unk_b0 == 501) {
            getCashItemCode(gNetData.unk_ac, itemCode, 0);
        } else if (gNetData.unk_b0 == 500) {
            getCashItemCode(gNetData.unk_ac, itemCode, 8);
        } else if (gNetData.unk_b0 == 11) {
            getCashItemCode(gNetData.unk_ac, itemCode, 9);
        } else if (getCashItemCode(gNetData.unk_ac, itemCode, -1) < 0) {
            break;
        }
        BasepacketSize = 52;
        sendpacket.data[2] = 52;
        p = sendpacket.data;
        memcpy(p + 8, userKey, 12);
        p[20] = arg;
        if (gNetData.unk_b0 == 11) {
            strcpy(itemCode, "advfree");
        }
        memcpy(p + 24, itemCode, 13);
        value = gNetData.unk_b0;
        if (value < 100) {
            value++;
        }
        if (m_Carrier > 9) {
            if (m_Carrier < 20) {
                value += 10000;
            } else if (m_Carrier < 30) {
                value += 20000;
            } else if (m_Carrier < 40) {
                value += 30000;
            }
        }
        sprintf(p + 36, "%d", value);
        code = gNetData.unk_ac;
        p = sendpacket.data;
        p[48] = code;
        p[49] = code >> 8;
        p[50] = code >> 16;
        p[51] = code >> 24;
        break;
    case 4:
        BasepacketSize = 60;
        p[2] = 60;
        p = sendpacket.data;
        memcpy(p + 8, userKey, 12);
        memcpy(p + 20, MyHeader.phoneModel, 11);
        memcpy(p + 32, carrier, 13);
        memcpy(p + 44, version, 6);
        p[56] = arg;
        break;
    case 5:
        BasepacketSize = 52;
        p[2] = 52;
        p = sendpacket.data;
        memcpy(p + 8, userKey, 12);
        memcpy(p + 20, gNetData.recipient, 12);
        memcpy(p + 32, &gNetData, 18);
        break;
    case 6:
        BasepacketSize = 52;
        p[2] = 52;
        p = sendpacket.data;
        memcpy(p + 8, userKey, 12);
        memcpy(p + 20, gNetData.recipient, 12);
        p[32] = 50;
        value = atoi(gNetData.unk_d6);
        memcpy(p + 33, &value, strlen(gNetData.unk_d6));
        sendpacket.data[37] = 2;
        memcpy(sendpacket.data + 41, userKey, 12);
        break;
    case 7:
        BasepacketSize = 24;
        p[2] = 24;
        p = sendpacket.data;
        memcpy(p + 8, userKey, 12);
        value = gNetData.unk_e7 + 1;
        memcpy(sendpacket.data + 20, &value, 4);
        break;
    case 8:
        BasepacketSize = 24;
        p[2] = 24;
        p = sendpacket.data;
        memcpy(p + 8, userKey, 12);
        memcpy(p + 20, &NetRequestParam, 4);
        break;
    case 9:
        BasepacketSize = 29;
        p[2] = 29;
        p = sendpacket.data;
        memcpy(p + 8, userKey, 12);
        p[20] = gNetData.unk_e1;
        p[21] = gNetData.unk_e3;
        p[22] = gNetData.unk_e4;
        p[23] = gNetData.unk_e5;
        p[24] = gNetData.unk_e6;
        p[25] = gNetData.unk_e7;
        p[26] = 0;
        break;
    case 10:
        BasepacketSize = 28;
        p[2] = 28;
        p = sendpacket.data;
        memcpy(p + 8, userKey, 12);
        p[20] = gNetData.unk_e7;
        p[21] = 0;
        p[22] = 0;
        p[23] = 0;
        p[24] = 0;
        break;
    case 11:
        BasepacketSize = 44;
        p[2] = 44;
        p = sendpacket.data;
        memcpy(p + 8, userKey, 12);
        memcpy(p + 20, &gNetData, 18);
        memcpy(p + 40, &gNetData.unk_4[22], 40);
        break;
    case 12:
    case 13:
        BasepacketSize = 24;
        p[2] = 24;
        p = sendpacket.data;
        memcpy(p + 8, userKey, 12);
        memcpy(p + 20, &gNetData.unk_4[NetRequestParam + 12], 4);
        break;
    case 14:
        BasepacketSize = 28;
        p[2] = 28;
        memcpy(sendpacket.data + 8, userKey, 12);
        value = getDungeonNetDBIndex(gNetData.unk_4[4], gNetData.unk_4[5]);
        memcpy(sendpacket.data + 20, &value, 4);
        memcpy(sendpacket.data + 24, &gNetData.unk_4[6], 4);
        break;
    case 15:
        BasepacketSize = 44;
        p[2] = 44;
        memcpy(sendpacket.data + 8, userKey, 12);
        value = getDungeonNetDBIndex(gNetData.unk_4[4], gNetData.unk_4[5]);
        memcpy(sendpacket.data + 20, &value, 4);
        value = 719999 - gNetData.unk_4[7];
        memcpy(sendpacket.data + 24, &value, 4);
        value = 0;
        memcpy(sendpacket.data + 28, &value, 4);
        memcpy(sendpacket.data + 32, &value, 4);
        memcpy(sendpacket.data + 36, &value, 4);
        memcpy(sendpacket.data + 40, &value, 4);
        break;
    case 23:
        BasepacketSize = 636;
        size = 636;
        remaining = gNetData.transferSize + gNetData.unk_c7 * -600;
        if (remaining <= 600) {
            size = remaining + 36;
        }
        p[2] = BasepacketSize;
        sendpacket.data[3] = BasepacketSize >> 8;
        p = sendpacket.data;
        memcpy(p + 8, userKey, 12);
        p[20] = gNetData.unk_c6;
        p[24] = gNetData.unk_c7;
        p[28] = gNetData.transferCount;
        memcpy(p + 32, &gNetData.transferSize, 2);
        memcpy(sendpacket.data + 36, gNetData.transferData, size - 36);
        break;
    case 26:
        BasepacketSize = 28;
        p[2] = 28;
        p = sendpacket.data;
        memcpy(p + 8, userKey, 12);
        p[20] = gNetData.unk_c6;
        memcpy(p + 24, &NetRequestParam, 4);
        break;
    case 27:
        BasepacketSize = 24;
        p[2] = 24;
        p = sendpacket.data;
        memcpy(p + 8, userKey, 12);
        p[20] = gNetData.unk_c6;
        break;
    case 28:
        BasepacketSize = 32;
        p[2] = 32;
        p = sendpacket.data;
        memcpy(p + 8, userKey, 12);
        c = gNetData.unk_e9;
        if (c == 2) {
            p[20] = 0;
        } else if (c == 3) {
            p[20] = 0;
        } else {
            p[20] = c;
        }
        memcpy(p + 24, &gNetData.unk_b4, 4);
        sendpacket.data[28] = gNetData.unk_ea;
        break;
    case 29:
        BasepacketSize = 38;
        p[2] = 38;
        p = sendpacket.data;
        memcpy(p + 8, userKey, 12);
        c = gNetData.unk_e9;
        if (c == 2) {
            p[20] = 0;
        } else if (c == 3) {
            p[20] = 0;
        } else {
            p[20] = c;
        }
        memcpy(p + 24, &gNetData.unk_b4, 4);
        break;
    case 16:
    case 30:
        BasepacketSize = 24;
        p[2] = 24;
        memcpy(sendpacket.data + 8, userKey, 12);
        value = getDungeonNetDBIndex(gNetData.unk_4[4], gNetData.unk_4[5]);
        memcpy(sendpacket.data + 20, &value, 4);
        break;
    case 24:
    case 25:
    case 32:
        BasepacketSize = 20;
        p[2] = 20;
        memcpy(sendpacket.data + 8, userKey, 12);
        break;
    case 31:
        BasepacketSize = 48;
        p[2] = 48;
        memcpy(sendpacket.data + 8, MyHeader.phoneNumber, 40);
        break;
    }
}
