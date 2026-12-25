#include "../include/map.h"
#include "../include/dungeon.h"
#include "../include/file.h"
#include "../include/entity.h"
/* LoadDungeon (0x2ae80), called by SetDungeon. */




extern void FileOpen(const char *,int), FileClose(void), MakeDungeon(void), LoadDungeonUI(void);
/* LoadDungeon 0x2ae80, 192 bytes */
void LoadDungeon(int unused_kind) {
    FileOpen("data/dungeon.dat",1);
    unsigned char *data = FilePoint.data;
    unsigned char *row = data + data[0] * MyDungeon.index + 3;
    int index;
    unsigned short *door;
    for (index = 0; index < 6; index++) {
        MyDungeon.enemyKinds[index] = row[index * 2];
        MyDungeon.enemyIds[index] = row[index * 2 + 1];
    }
    MyDungeon.bossKind = row[12];
    MyDungeon.bossId = row[13];
    MyDungeon.secondBoss = row[14];
    MyDungeon.secondBossId = row[15];
    MyDungeon.flags = row[16];
    MyDungeon.gold = row[17] + (row[18] << 8) + (row[19] << 16) + (row[20] << 24);
    MyDungeon.minimumLevel = row[21];
    MyDungeon.maximumLevel = row[22];
    door = MyDungeon.roomMaps;
    for (index = 23; index < 53; index += 2) {
        *door++ = row[index] + (row[index + 1] << 8);
    }
    FileClose();
    MakeDungeon();
}
