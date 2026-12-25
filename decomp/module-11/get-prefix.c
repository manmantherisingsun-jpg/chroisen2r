#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/text.h"

#ifndef C2R_PORT
extern char *strcpy(char *dest,const char *source);
#endif
/* getPrefix 0x49384, 1240 bytes */
void getPrefix(char *dest, unsigned prefix) {
    char prefixNames[74][1000];
    strcpy(prefixNames[0], " ");
    strcpy(prefixNames[1], ppStr.rows[351]);
    strcpy(prefixNames[2], ppStr1.rows[351]);
    strcpy(prefixNames[3], ppStr2.rows[351]);
    strcpy(prefixNames[4], ppStr3.rows[351]);
    strcpy(prefixNames[5], ppStr1.rows[358]);
    strcpy(prefixNames[6], " ");
    strcpy(prefixNames[7], ppStr2.rows[358]);
    strcpy(prefixNames[8], ppStr3.rows[358]);
    strcpy(prefixNames[9], ppStr1.rows[359]);
    strcpy(prefixNames[10], ppStr.rows[352]);
    strcpy(prefixNames[11], " ");
    strcpy(prefixNames[12], " ");
    strcpy(prefixNames[13], ppStr1.rows[352]);
    strcpy(prefixNames[14], ppStr2.rows[352]);
    strcpy(prefixNames[15], " ");
    strcpy(prefixNames[16], " ");
    strcpy(prefixNames[17], " ");
    strcpy(prefixNames[18], " ");
    strcpy(prefixNames[19], " ");
    strcpy(prefixNames[20], " ");
    strcpy(prefixNames[21], " ");
    strcpy(prefixNames[22], " ");
    strcpy(prefixNames[23], " ");
    strcpy(prefixNames[24], " ");
    strcpy(prefixNames[25], " ");
    strcpy(prefixNames[26], " ");
    strcpy(prefixNames[27], " ");
    strcpy(prefixNames[28], " ");
    strcpy(prefixNames[29], " ");
    strcpy(prefixNames[30], ppStr.rows[353]);
    strcpy(prefixNames[31], ppStr1.rows[353]);
    strcpy(prefixNames[32], ppStr2.rows[353]);
    strcpy(prefixNames[33], ppStr3.rows[353]);
    strcpy(prefixNames[34], ppStr1.rows[361]);
    strcpy(prefixNames[35], " ");
    strcpy(prefixNames[36], " ");
    strcpy(prefixNames[37], " ");
    strcpy(prefixNames[38], " ");
    strcpy(prefixNames[39], " ");
    strcpy(prefixNames[40], " ");
    strcpy(prefixNames[41], " ");
    strcpy(prefixNames[42], " ");
    strcpy(prefixNames[43], " ");
    strcpy(prefixNames[44], " ");
    strcpy(prefixNames[45], " ");
    strcpy(prefixNames[46], " ");
    strcpy(prefixNames[47], " ");
    strcpy(prefixNames[48], " ");
    strcpy(prefixNames[49], " ");
    strcpy(prefixNames[50], ppStr.rows[354]);
    strcpy(prefixNames[51], ppStr1.rows[354]);
    strcpy(prefixNames[52], " ");
    strcpy(prefixNames[53], ppStr2.rows[354]);
    strcpy(prefixNames[54], ppStr3.rows[354]);
    strcpy(prefixNames[55], " ");
    strcpy(prefixNames[56], " ");
    strcpy(prefixNames[57], " ");
    strcpy(prefixNames[58], " ");
    strcpy(prefixNames[59], " ");
    strcpy(prefixNames[60], ppStr.rows[355]);
    strcpy(prefixNames[61], ppStr1.rows[355]);
    strcpy(prefixNames[62], ppStr2.rows[355]);
    strcpy(prefixNames[63], ppStr3.rows[355]);
    strcpy(prefixNames[64], ppStr1.rows[363]);
    strcpy(prefixNames[65], ppStr2.rows[363]);
    strcpy(prefixNames[66], ppStr3.rows[363]);
    strcpy(prefixNames[67], ppStr1.rows[364]);
    strcpy(prefixNames[68], ppStr2.rows[364]);
    strcpy(prefixNames[69], ppStr3.rows[364]);
    strcpy(prefixNames[70], ppStr.rows[356]);
    strcpy(prefixNames[71], ppStr1.rows[356]);
    strcpy(prefixNames[72], ppStr2.rows[356]);
    strcpy(prefixNames[73], ppStr3.rows[356]);
    if (prefix - 1 < 73) {
        strcpy(dest, prefixNames[prefix]);
    }
}
