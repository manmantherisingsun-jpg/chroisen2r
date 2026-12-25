#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/text.h"

#ifndef C2R_PORT
extern char *strcpy(char *,const char *);
#endif
/* GetItemKindName 0x48f4c, 640 bytes */
void GetItemKindName(unsigned kind,char *out) {
 char names[34][1000];
 strcpy(names[0],ppStr.text+347000);
 strcpy(names[1],ppStr1.text+347000);
 strcpy(names[2],ppStr2.text+347000);
 strcpy(names[3],ppStr3.text+347000);
 strcpy(names[4],ppStr1.text+346000);
 strcpy(names[5],ppStr2.text+346000);
 strcpy(names[6],ppStr3.text+346000);
 strcpy(names[7],ppStr1.text+345000);
 strcpy(names[8],ppStr2.text+345000);
 strcpy(names[9],ppStr3.text+345000);
 strcpy(names[10],ppStr.text+348000);
 strcpy(names[11],ppStr1.text+348000);
 strcpy(names[12],ppStr2.text+348000);
 strcpy(names[13],ppStr3.text+348000);
 strcpy(names[14],ppStr1.text+343000);
 strcpy(names[15],ppStr2.text+343000);
 strcpy(names[16],ppStr3.text+343000);
 strcpy(names[17],ppStr1.text+342000);
 strcpy(names[18],ppStr2.text+342000);
 strcpy(names[19],ppStr3.text+342000);
 strcpy(names[20],ppStr.text+349000);
 strcpy(names[21],ppStr1.text+349000);
 strcpy(names[22],ppStr2.text+349000);
 strcpy(names[23],ppStr3.text+349000);
 strcpy(names[24],ppStr1.text+340000);
 strcpy(names[25],ppStr2.text+340000);
 strcpy(names[26],ppStr3.text+340000);
 strcpy(names[27],ppStr1.text+339000);
 strcpy(names[28],ppStr2.text+339000);
 strcpy(names[29],ppStr3.text+339000);
 strcpy(names[30],ppStr.text+350000);
 strcpy(names[31],ppStr1.text+350000);
 strcpy(names[32],ppStr2.text+350000);
 if(kind-1<34) strcpy(out,names[kind-1]);
}
