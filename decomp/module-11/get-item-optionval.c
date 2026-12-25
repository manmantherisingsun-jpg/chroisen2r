#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/text.h"
#include "../include/player.h"

enum {
    OPTION_KINDS = 140,
    OPTION_NAME_LENGTH = 1000,
    OPTION_TEXT_LENGTH = 256
};

#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
extern int sprintf(char *, const char *, ...);
#endif

/* getItemOptionval 0x4ba0c, 3260 bytes
 * mode 1: name, 2: coloured name, 3: value, 4: name and value, other: coloured name and value. */
void getItemOptionval(int mode, char *dest, int option, int value, int color)
{
    char optionNames[OPTION_KINDS][OPTION_NAME_LENGTH];
    char name[OPTION_TEXT_LENGTH];
    char text[OPTION_TEXT_LENGTH];

    strcpy(optionNames[0], " ");
    strcpy(optionNames[1], ppStr.rows[674]);
    strcpy(optionNames[2], ppStr1.rows[674]);
    strcpy(optionNames[3], ppStr2.rows[674]);
    strcpy(optionNames[4], ppStr3.rows[674]);
    strcpy(optionNames[5], ppStr.rows[675]);
    strcpy(optionNames[6], ppStr1.rows[675]);
    strcpy(optionNames[7], ppStr2.rows[675]);
    strcpy(optionNames[8], ppStr3.rows[675]);
    strcpy(optionNames[9], ppStr.rows[676]);
    strcpy(optionNames[10], ppStr.rows[677]);
    strcpy(optionNames[11], ppStr1.rows[677]);
    strcpy(optionNames[12], ppStr2.rows[677]);
    strcpy(optionNames[13], ppStr3.rows[677]);
    strcpy(optionNames[14], ppStr.rows[678]);
    strcpy(optionNames[15], " ");
    strcpy(optionNames[16], " ");
    strcpy(optionNames[17], " ");
    strcpy(optionNames[18], " ");
    strcpy(optionNames[19], " ");
    strcpy(optionNames[20], ppStr.rows[679]);
    strcpy(optionNames[21], ppStr1.rows[679]);
    strcpy(optionNames[22], " ");
    strcpy(optionNames[23], " ");
    strcpy(optionNames[24], " ");
    strcpy(optionNames[25], " ");
    strcpy(optionNames[26], " ");
    strcpy(optionNames[27], " ");
    strcpy(optionNames[28], " ");
    strcpy(optionNames[29], " ");
    strcpy(optionNames[30], ppStr.rows[680]);
    strcpy(optionNames[31], ppStr1.rows[680]);
    strcpy(optionNames[32], ppStr2.rows[680]);
    strcpy(optionNames[33], ppStr3.rows[680]);
    strcpy(optionNames[34], ppStr.rows[681]);
    strcpy(optionNames[35], ppStr1.rows[681]);
    strcpy(optionNames[36], " ");
    strcpy(optionNames[37], " ");
    strcpy(optionNames[38], ppStr2.rows[681]);
    strcpy(optionNames[39], " ");
    strcpy(optionNames[40], " ");
    strcpy(optionNames[41], " ");
    strcpy(optionNames[42], " ");
    strcpy(optionNames[43], " ");
    strcpy(optionNames[44], " ");
    strcpy(optionNames[45], " ");
    strcpy(optionNames[46], " ");
    strcpy(optionNames[47], " ");
    strcpy(optionNames[48], " ");
    strcpy(optionNames[49], " ");
    strcpy(optionNames[50], ppStr.rows[682]);
    strcpy(optionNames[51], ppStr1.rows[682]);
    strcpy(optionNames[52], ppStr2.rows[682]);
    strcpy(optionNames[53], ppStr3.rows[682]);
    strcpy(optionNames[54], ppStr.rows[683]);
    strcpy(optionNames[55], " ");
    strcpy(optionNames[56], " ");
    strcpy(optionNames[57], " ");
    strcpy(optionNames[58], " ");
    strcpy(optionNames[59], " ");
    strcpy(optionNames[60], ppStr.rows[684]);
    strcpy(optionNames[61], ppStr1.rows[684]);
    strcpy(optionNames[62], ppStr2.rows[684]);
    strcpy(optionNames[63], ppStr3.rows[684]);
    strcpy(optionNames[64], ppStr.rows[685]);
    strcpy(optionNames[65], ppStr1.rows[685]);
    strcpy(optionNames[66], ppStr2.rows[685]);
    strcpy(optionNames[67], ppStr3.rows[685]);
    strcpy(optionNames[68], ppStr.rows[686]);
    strcpy(optionNames[69], ppStr1.rows[686]);
    strcpy(optionNames[70], ppStr.rows[687]);
    strcpy(optionNames[71], ppStr1.rows[687]);
    strcpy(optionNames[72], ppStr2.rows[687]);
    strcpy(optionNames[73], ppStr3.rows[687]);
    strcpy(optionNames[74], ppStr.rows[688]);
    strcpy(optionNames[75], ppStr1.rows[688]);
    strcpy(optionNames[76], ppStr2.rows[688]);
    strcpy(optionNames[77], ppStr3.rows[688]);
    strcpy(optionNames[78], ppStr.rows[689]);
    strcpy(optionNames[79], ppStr1.rows[689]);
    strcpy(optionNames[80], ppStr.rows[690]);
    strcpy(optionNames[81], ppStr1.rows[690]);
    strcpy(optionNames[82], ppStr2.rows[690]);
    strcpy(optionNames[83], ppStr3.rows[690]);
    strcpy(optionNames[84], ppStr.rows[691]);
    strcpy(optionNames[85], " ");
    strcpy(optionNames[86], " ");
    strcpy(optionNames[87], " ");
    strcpy(optionNames[88], " ");
    strcpy(optionNames[89], " ");
    strcpy(optionNames[90], " ");
    strcpy(optionNames[91], ppStr.rows[692]);
    strcpy(optionNames[92], ppStr1.rows[692]);
    strcpy(optionNames[93], ppStr2.rows[692]);
    strcpy(optionNames[94], ppStr3.rows[692]);
    strcpy(optionNames[95], ppStr.rows[693]);
    strcpy(optionNames[96], ppStr1.rows[693]);
    strcpy(optionNames[97], ppStr2.rows[693]);
    strcpy(optionNames[98], ppStr3.rows[693]);
    strcpy(optionNames[99], ppStr.rows[694]);
    strcpy(optionNames[100], ppStr.rows[695]);
    strcpy(optionNames[101], ppStr1.rows[695]);
    strcpy(optionNames[102], ppStr2.rows[695]);
    strcpy(optionNames[103], ppStr3.rows[695]);
    strcpy(optionNames[104], ppStr.rows[696]);
    strcpy(optionNames[105], ppStr1.rows[696]);
    strcpy(optionNames[106], ppStr2.rows[696]);
    strcpy(optionNames[107], ppStr3.rows[696]);
    strcpy(optionNames[108], ppStr.rows[697]);
    strcpy(optionNames[109], ppStr1.rows[697]);
    strcpy(optionNames[110], ppStr.rows[698]);
    strcpy(optionNames[111], ppStr1.rows[698]);
    strcpy(optionNames[112], ppStr2.rows[698]);
    strcpy(optionNames[113], ppStr3.rows[698]);
    strcpy(optionNames[114], ppStr.rows[699]);
    strcpy(optionNames[115], ppStr1.rows[699]);
    strcpy(optionNames[116], ppStr2.rows[699]);
    strcpy(optionNames[117], ppStr3.rows[699]);
    strcpy(optionNames[118], ppStr.rows[700]);
    strcpy(optionNames[119], ppStr1.rows[700]);
    strcpy(optionNames[120], ppStr.rows[701]);
    strcpy(optionNames[121], ppStr1.rows[701]);
    strcpy(optionNames[122], ppStr2.rows[701]);
    strcpy(optionNames[123], ppStr3.rows[701]);
    strcpy(optionNames[124], ppStr.rows[702]);
    strcpy(optionNames[125], ppStr1.rows[702]);
    strcpy(optionNames[126], ppStr2.rows[702]);
    strcpy(optionNames[127], ppStr3.rows[702]);
    strcpy(optionNames[128], ppStr.rows[703]);
    strcpy(optionNames[129], ppStr1.rows[703]);
    strcpy(optionNames[130], ppStr.rows[704]);
    strcpy(optionNames[131], ppStr1.rows[704]);
    strcpy(optionNames[132], ppStr2.rows[704]);
    strcpy(optionNames[133], ppStr3.rows[704]);
    strcpy(optionNames[134], " ");
    strcpy(optionNames[135], " ");
    strcpy(optionNames[136], " ");
    strcpy(optionNames[137], " ");
    strcpy(optionNames[138], " ");
    strcpy(optionNames[139], " ");

    if (option > 150)
        option -= 60;
    else if (option < 0)
        return;
    if (option >= OPTION_KINDS)
        return;
    strcpy(name, optionNames[option]);
    if (option < 20 || option == 127)
        sprintf(text, "+%d", value);
    else if (option == 20)
        strcpy(text, "+1");
    else if (option == 21)
        strcpy(text, "x2");
    else if (option < 50)
        sprintf(text, "+%d.%d%%", value / 10, value % 10);
    else if (option < 60)
        sprintf(text, "-%d.%d%%", value / 10, value % 10);
    else if (option == 91 || option == 92 || option == 120 || option == 122 || option == 128)
        sprintf(text, "%d%%", value);
    else if (option == 110)
        sprintf(text, " %d%s", value / 10, ppStr.rows[389]);
    else if (option == 118)
        sprintf(text, " %d%s", value / 10 + 1, ppStr.rows[389]);
    else if (option == 111 || option == 126)
        sprintf(text, " %d%s", value, ppStr.rows[390]);
    else if (option == 112)
        sprintf(text, " %d", value / 10);
    else if (option == 130 || option == 131)
        sprintf(text, " %d", value);
    else if (option == 113)
        sprintf(text, " %d%s", value, ppStr.rows[391]);
    else if (option == 115 || option == 124)
        sprintf(text, " %d", value * (int)Xion.record.magicalAttackMax / 100);
    else if (option == 116)
        sprintf(text, " %d%s", value / 10 + 1, ppStr.rows[392]);
    else if (option == 117)
        sprintf(text, " %s %d%s", ppStr.rows[393], value / 10, ppStr1.rows[393]);
    else if (option == 125)
        sprintf(text, " %d%s", value / 10, ppStr.rows[389]);
    else if (option == 119)
        sprintf(text, " %d.%d%s", value / 12, value % 12 * 10 / 12, ppStr.rows[390]);
    else if (option == 121 || option == 129)
        sprintf(text, " %d.%dm", value / 10, value % 10);
    else if (option == 133)
        sprintf(text, "%d%%", value);
    else
        sprintf(text, "+%d%%", value);

    if (mode == 1)
        strcpy(dest, name);
    else if (mode == 2)
        sprintf(dest, "|%02d%s|", color, name);
    else if (mode == 3)
        strcpy(dest, text);
    else if (mode == 4)
        sprintf(dest, "%s%s", name, text);
    else
        sprintf(dest, "|%02d%s%s|", color, name, text);
}
