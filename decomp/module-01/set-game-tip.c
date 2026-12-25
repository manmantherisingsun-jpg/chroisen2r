#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/file.h"
/* SetGameTip (0x1eaa0), called by the loading-screen tip selector. */

extern FileAllocation  GameTip;
extern _Bool FileOpen(const char *path, int mode);
extern void FileClose(void), Free(void *), Alloc(int, void *);
#ifdef C2R_PORT
extern int WINE_RAND(int);
#else
extern int WINE_RAND(int), sprintf(char *,const char *,...);
#endif
#ifndef C2R_PORT
extern void *memcpy(void *,const void *,unsigned), *memset(void *,int,unsigned);
#endif
/* SetGameTip 0x1eaa0, 152 bytes */
void SetGameTip(void) {
    FileOpen("data/gametip.dat", 1);
    unsigned char *data = FilePoint.data;
    int count = (data[1] + (data[2] << 8)) / 4;
    int index = WINE_RAND(count - 1);
    data = FilePoint.data;
    unsigned char *table = data + index * 4;
    int offset = table[1] + (table[2] << 8);
    unsigned char *tip = data + offset;
    int length = tip[0] + (tip[1] << 8);
    Free(&GameTip);
    Alloc(length + 13, &GameTip);
    memset(GameTip.data, 0, length + 13);
    sprintf((char *)GameTip.data, "|15[Tip %02d]| ", index);
    memcpy(GameTip.data + 13, tip + 2, length);
    GameTip.data[length + 13] = 0;
    FileClose();
}
