#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/event.h"
#include "../include/text.h"
/* setIllust (0x40834), called by dialogue illustration selection. */


#ifndef C2R_PORT
extern char * strcpy(char *, const char *);
extern int strcmp(const char *, const char *);
#endif
extern void LoadIllust(unsigned char, int);
/* setIllust 0x40834, 304 bytes */
int setIllust(const char * name) {
    /* Word storage avoids the character-array canary absent from the target. */
    unsigned names[14][10];
    unsigned i;
    strcpy((char *) names[0], ppStr.text + 0x50cf8);
    strcpy((char *) names[1], ppStr1.text + 0x50cf8);
    strcpy((char *) names[2], ppStr2.text + 0x50cf8);
    strcpy((char *) names[3], ppStr3.text + 0x50cf8);
    strcpy((char *) names[4], ppStr1.text + 0x510e0);
    strcpy((char *) names[5], ppStr2.text + 0x510e0);
    strcpy((char *) names[6], ppStr3.text + 0x510e0);
    strcpy((char *) names[7], ppStr1.text + 0x514c8);
    strcpy((char *) names[8], ppStr2.text + 0x514c8);
    strcpy((char *) names[9], ppStr3.text + 0x514c8);
    strcpy((char *) names[10], ppStr1.text + 0x518b0);
    strcpy((char *) names[11], ppStr2.text + 0x518b0);
    strcpy((char *) names[12], ppStr3.text + 0x518b0);
    strcpy((char *) names[13], ppStr1.text + 0x51c98);
    for (i = 0; i < 14; i++) {
        if (strcmp(name, (char *) names[i]) == 0) {
            if (i == 0) {
                return 0;
            }
            if (DESet.bytes[0x49c] == i) {
                return 1;
            }
            LoadIllust((unsigned char) i, 1);
            DESet.bytes[0x49c] = i;
            return 1;
        }
    }
    return 255;
}
