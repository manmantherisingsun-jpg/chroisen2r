#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/text.h"

extern struct {unsigned char kind; unsigned short value; unsigned char type,rest[3];} *ptitleval;
#ifndef C2R_PORT
extern char *strcpy(char *,const char *);
extern int sprintf(char *,const char *,...);
#endif
/* GetTitleNameCondition 0x5f7a4, 444 bytes */
void GetTitleNameCondition(char *out,int index) {
    char names[17][1000];
    strcpy(names[0]," ");
    strcpy(names[1],ppStr.text+0x76a70);
    strcpy(names[2],ppStr1.text+0x76a70);
    strcpy(names[3],ppStr2.text+0x76a70);
    strcpy(names[4],ppStr3.text+0x76a70);
    strcpy(names[5],ppStr1.text+0x76688);
    strcpy(names[6],ppStr2.text+0x76688);
    strcpy(names[7],ppStr2.text+0x76688);
    strcpy(names[8],ppStr1.text+0x762a0);
    strcpy(names[9],ppStr2.text+0x762a0);
    strcpy(names[10],ppStr2.text+0x762a0);
    strcpy(names[11],ppStr.text+0x76e58);
    strcpy(names[12],ppStr1.text+0x76e58);
    strcpy(names[13],ppStr2.text+0x76e58);
    strcpy(names[14],ppStr3.text+0x76e58);
    strcpy(names[15],ppStr1.text+0x77240);
    strcpy(names[16],ppStr2.text+0x77240);
    if(ptitleval[index].type==1) sprintf(out,"%s %d",names[1],(unsigned)ptitleval[index].value);
    sprintf(out,"%s %d",names[ptitleval[index].type],(unsigned)ptitleval[index].value);
}
