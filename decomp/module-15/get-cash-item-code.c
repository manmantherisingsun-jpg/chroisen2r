#ifdef C2R_PORT
#include <string.h>
#endif

/* In one unit their local tables are anchored constants at anchor + 0 (prices), + 40 (names),
   + 192 (digits) and + 232 (header limits), so the prefix copies those units carried to reach the offsets are gone. */
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
#endif
/* getCashItemCode 0x6a5bc, 112 bytes */
int getCashItemCode(int amount, char *output, int kind) {
    int prices[10] = {1000, 1000, 1000, 3000, 5000, 10000, 30000, 50000, 1000, 1000};
    char names[10][15] = {"recover", "fusion", "10chro", "30chro", "50chro", "100chro", "300chro",
                          "500chro", "protect", "advfree"};
    if (kind >= 0) {
        strcpy(output, names[kind]);
        return kind;
    }
    amount = (amount + 1) * 10;
    for (kind = 2; kind < 9; kind++) {
        if (prices[kind] == amount) {
            strcpy(output, names[kind]);
            return kind;
        }
    }
    return -1;
}
/* ChangePhoneNumber (0x6a62c), called while encoding account save data. */
/* ChangePhoneNumber 0x6a62c, 60 bytes */
void ChangePhoneNumber(unsigned char *phone) {
    unsigned digits[10] = {83, 84, 82, 87, 81, 85, 80, 88, 86, 79};
    int i;
    for (i = 0; i < 12; i++) {
        unsigned digit = phone[i] - 48;
        if (digit < 10) {
            phone[i] = digits[digit];
        }
    }
}
extern unsigned char *receivepacket;
extern unsigned char NetRequestKind;
extern int getBPServerGameID(void);
extern void NetForword(int,int,int);
/* NetHeaderCheck 0x6c9cc, 180 bytes */
void NetHeaderCheck(void) {
    int limits[66] = {
        0,12,12,12,1016,12,12,12,12,12,12,12,12,12,176,184,184,0,0,0,0,0,0,0,0,0,0,0,12,12,12,24,12,0,12,12,12,1016,12,12,256,256,336,336,12,12,12,176,184,184,0,0,0,0,0,0,0,0,0,0,0,12,12,172,24,12
    };
    unsigned char *packet=receivepacket;
    if (packet[0]!='K'||packet[1]!='P') { NetForword(NetRequestKind,2,11); return; }
    int size=packet[2]+(packet[3]<<8);
    if ((size<limits[NetRequestKind]||size>limits[33+NetRequestKind])&&size!=8) { NetForword(NetRequestKind,2,12); return; }
    if (getBPServerGameID()!=receivepacket[4]) { NetForword(NetRequestKind,2,13); return; }
    if ((unsigned)(receivepacket[6]-1)>31) { NetForword(NetRequestKind,2,14); return; }
    unsigned status=receivepacket[7];
    if (status>15) { NetForword(NetRequestKind,2,15); return; }
    if (status) NetForword(NetRequestKind,2,status+100);
    else NetForword(NetRequestKind,1,0);
}
