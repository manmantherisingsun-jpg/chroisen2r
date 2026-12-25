#ifdef C2R_PORT
#include <string.h>
#endif

/* Store order controls register lifetimes across the packet header writes. */
union Packet { unsigned char raw[256]; struct { unsigned char type,option,mode,command; unsigned char prefix[88]; int code; } detail; };
extern union Packet gNetData;
#ifndef C2R_PORT
extern char *strcpy(char *,const char *);
extern void *memset(void *,int,unsigned int);
#endif
extern void NetRequestV(int,int,int);
/* NetRandonRequest 0x68758, 388 bytes */
void NetRandonRequest(int kind) {
    switch(kind) {
    case 1: {  NetRequestV(1,0,0); break; }
    case 2: {  NetRequestV(2,0,0); break; }
    case 3: {  NetRequestV(3,0,0); break; }
    case 4: {  NetRequestV(4,0,0); break; }
    case 5: { unsigned char *data=gNetData.raw; strcpy((char *)data+202,"01073840928"); memset(data,0,18); data[0]=1; data[3]=3; NetRequestV(5,0,0); break; }
    case 6: { unsigned char *data=gNetData.raw; strcpy((char *)data+202,"01073840928"); strcpy((char *)data+214,"99234"); data[0]=1; data[3]=3; NetRequestV(6,0,0); break; }
    case 7: {  NetRequestV(7,0,0); break; }
    case 8: {  NetRequestV(8,64,0); break; }
    case 9: { gNetData.raw[225]=1; gNetData.raw[227]=1; gNetData.raw[228]=5; gNetData.raw[231]=0; NetRequestV(9,0,0); break; }
    case 10: {  NetRequestV(10,1,0); break; }
    case 11: { gNetData.detail.type=1; gNetData.detail.command=3; gNetData.detail.option=5; gNetData.detail.mode=1; gNetData.detail.code=10009; NetRequestV(11,0,0); break; }
    case 12: {  NetRequestV(12,0,0); break; }
    case 13: {  NetRequestV(13,0,0); break; }
    case 14: { *(int *)(gNetData.raw+24)=1; *(int *)(gNetData.raw+20)=1; *(int *)(gNetData.raw+28)=500; NetRequestV(14,0,0); break; }
    case 15: { *(int *)(gNetData.raw+20)=1; *(int *)(gNetData.raw+32)=12354; NetRequestV(15,0,0); break; }
    case 16: { *(int *)(gNetData.raw+20)=1; NetRequestV(16,0,0); break; }
    case 17: {  NetRequestV(17,0,0); break; }
    case 18: {  NetRequestV(18,0,0); break; }
    case 19: {  NetRequestV(19,0,0); break; }
    case 20: {  NetRequestV(20,0,0); break; }
    case 21: {  NetRequestV(21,0,0); break; }
    case 22: {  NetRequestV(22,0,0); break; }
    case 23: {  NetRequestV(23,0,0); break; }
    case 24: {  NetRequestV(24,0,0); break; }
    case 25: {  NetRequestV(25,0,0); break; }
    case 26: { gNetData.raw[198]=1; NetRequestV(26,0,0); break; }
    case 27: { gNetData.raw[198]=0; NetRequestV(27,0,0); break; }
    }
}
