#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/dungeon.h"
#include "../include/text.h"
#ifndef C2R_PORT
extern int sprintf(char *,const char *,...);
#endif
extern _Bool FileOpen(const char *path, int mode);
extern int FileClose(), Alloc(), WINE_RAND();
extern int SetDungeonRoomLink(),SetDungeonRoomKind(),GetDungeonRoomKInd(),SetDungeonRoomEnemyCount();
/* MakeDungeon -- decode the room graph, retain a boss room, and populate enemies. */
void MakeDungeon(void)
{
    int x,y,bossCount = 0,chosen,bossIndex = 0,count;
    char *name = TEMPchar.text;
    if (!MyDungeon.mode && (MyDungeon.flags & 2)) {
        sprintf(name,"data/dun%02d_0.dat",MyDungeon.index);
    } else {
        sprintf(name,"data/dun%02d_1.dat",MyDungeon.index);
    }
    FileOpen(name,1);
    MyDungeon.width = FilePoint.data[0];
    MyDungeon.height = FilePoint.data[1];
    Alloc(MyDungeon.width * MyDungeon.height * 3,&MyDungeon.roomAllocation);
    for (y = 0; y < MyDungeon.height; y++) {
        /* The original uses height for both clear-loop limits. */
        for (x = 0; x < MyDungeon.height; x++) {
            MyDungeon.rooms[y * MyDungeon.width + x].kind = 0;
            MyDungeon.rooms[y * MyDungeon.width + x].link = 0;
            MyDungeon.rooms[y * MyDungeon.width + x].count = 0;
        }
    }
    for (x = 0; x < MyDungeon.width; x++) {
        for (y = 0; y < MyDungeon.height; y++) {
            SetDungeonRoomLink(x,y,FilePoint.data[y * FilePoint.data[0] + x + 3] & 15);
            SetDungeonRoomKind(x,y,FilePoint.data[y * FilePoint.data[0] + x + 3] >> 4);
            bossCount += GetDungeonRoomKInd(x,y) == 4;
        }
    }
    FileClose();
    chosen = WINE_RAND(bossCount - 1);
    for (x = 0; x < MyDungeon.width; x++) {
        for (y = 0; y < MyDungeon.height; y++) {
            if (GetDungeonRoomKInd(x,y) == 4) {
                if (bossIndex != chosen) {
                    if (WINE_RAND(1) == 0) SetDungeonRoomKind(x,y,3);
                    else SetDungeonRoomKind(x,y,5);
                }
                bossIndex++;
            }
        }
    }
    MyDungeon.counts[0] = 0;
    MyDungeon.counts[1] = 0;
    MyDungeon.counts[2] = 0;
    MyDungeon.counts[3] = 0;
    MyDungeon.counts[4] = 0;
    MyDungeon.counts[5] = 0;
    MyDungeon.bossTotal = 0;
    MyDungeon.bossesDead = 0;
    for (x = 0; x < MyDungeon.width; x++) {
        for (y = 0; y < MyDungeon.height; y++) {
            switch (GetDungeonRoomKInd(x,y)) {
            case 1:
            case 2:
                if (!MyDungeon.mode) count = WINE_RAND(6) + 5;
                else count = WINE_RAND(6) + 10;
                SetDungeonRoomEnemyCount(x,y,count);
                MyDungeon.counts[0] += count;
                break;
            case 3:
                count = WINE_RAND(2) + 1;
                SetDungeonRoomEnemyCount(x,y,count);
                MyDungeon.counts[2] += count;
                break;
            case 4:
                SetDungeonRoomEnemyCount(x,y,1);
                MyDungeon.bossTotal++;
                if (MyDungeon.secondBoss) {
                    SetDungeonRoomEnemyCount(x,y,2);
                    MyDungeon.bossTotal++;
                }
                break;
            case 5:
                count = WINE_RAND(2) + 2;
                SetDungeonRoomEnemyCount(x,y,count);
                MyDungeon.counts[4] += count;
                break;
            }
        }
    }
}
