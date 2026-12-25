#include "../include/dungeon.h"

/* Dungeon room guest layout: original , 0x2ab00,
   0x2ab6c, 0x2b074, 0x2b39c. */


/* GetDungeonRoomClear 0x2aaa4, 36 bytes */
int GetDungeonRoomClear(int x, int y) { return (MyDungeon.rooms[y * MyDungeon.width + x].kind >> 4) & 1; }
/* GetDungeonRoomEnemyCount 0x2ab00, 32 bytes */
int GetDungeonRoomEnemyCount(int x, int y) { return MyDungeon.rooms[y * MyDungeon.width + x].count; }
/* GetDungeonRoomKInd 0x2ab6c, 36 bytes */
int GetDungeonRoomKInd(int x, int y) { return MyDungeon.rooms[x + y * MyDungeon.width].kind & 15; }
/* GetDungeonRoomLink 0x2b074, 32 bytes */
int GetDungeonRoomLink(int x, int y) { return MyDungeon.rooms[x + y * MyDungeon.width].link; }
/* GetDungeonMapNum 0x2b39c, 20 bytes */
unsigned GetDungeonMapNum(int slot) { return MyDungeon.roomMaps[slot - 1]; }

/* SetDungeonRoomClear (0x2aa64), SetDungeonRoomEnemyCount (0x2aac8),
   SetDungeonRoomKind (0x2ab20), SetDungeonRoomLink (0x2ab90). */
/* SetDungeonRoomClear 0x2aa64, 64 bytes */
void SetDungeonRoomClear(int x, int y) {
    if (x >= 0 && y >= 0 && x < MyDungeon.width && y < MyDungeon.height) {
        DungeonRoom *room = &MyDungeon.rooms[y * MyDungeon.width + x];
        room->kind = (room->kind & 15) + 16;
    }
}
/* SetDungeonRoomEnemyCount 0x2aac8, 56 bytes */
void SetDungeonRoomEnemyCount(int x, int y, unsigned char count) {
    if (x >= 0 && y >= 0 && x < MyDungeon.width && y < MyDungeon.height)
        MyDungeon.rooms[y * MyDungeon.width + x].count = count;
}
/* SetDungeonRoomKind 0x2ab20, 76 bytes */
int SetDungeonRoomKind(int x, int y, unsigned char kind) {
    if (x >= 0 && y >= 0 && x < MyDungeon.width && y < MyDungeon.height) {
        DungeonRoom *room = &MyDungeon.rooms[y * MyDungeon.width + x];
        int masked = kind & 15;
        room->kind = masked + (room->kind & 240);
        return 1;
    }
    return -1;
}
/* SetDungeonRoomLink 0x2ab90, 64 bytes */
int SetDungeonRoomLink(int x, int y, unsigned char link) {
    if (x >= 0 && y >= 0 && x < MyDungeon.width && y < MyDungeon.height) {
        MyDungeon.rooms[y * MyDungeon.width + x].link = link;
        return 1;
    }
    return -1;
}
