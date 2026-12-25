#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/dungeon.h"
#include "../include/map-move.h"
#include "../include/player.h"
#include "../include/graphics-globals.h"


extern void Free(void *), MakeDungeon(void), MapMoveToDungeon(int,int,int), CallPopup(int,int,int);
extern int GetDungeonRoomKInd(int,int), GetDungeonRoomClear(int,int);
/* MapMoveDugeon 0x2b488, 240 bytes */
void MapMoveDugeon(int kind, int index) {
    unsigned char *dungeon = (unsigned char *)&MyDungeon;
    if (kind == 255) {
        Free(dungeon + 8);
        dungeon[176] = index;
        MakeDungeon();
        int x, y;
        for (x = 0; x < dungeon[153]; x++) {
            for (y = 0; y < dungeon[154]; y++) {
                if (GetDungeonRoomKInd(x,y) == 2) {
                    dungeon[155] = x;
                    dungeon += 152;
                    dungeon[4] = y;
                    MapMoveToDungeon(x,y,dungeon[0]); return;
                }
            }
        }
    } else {
        if (!GetDungeonRoomClear(dungeon[155],dungeon[156])) return;
        int room = GetDungeonRoomKInd(dungeon[155],dungeon[156]);
        if (room == 2 && ((dungeon[152] + 2) & 3) == gMapMove.records[index].facing) { CallPopup(200,0,0); return; }
        int direction = gMapMove.records[index].facing;
        switch (direction) {
        case 0: dungeon[156]--; break;
        case 1: dungeon[155]++; break;
        case 2: dungeon[156]++; break;
        case 3: dungeon[155]--; break;
        }
        MapMoveToDungeon(dungeon[155],dungeon[156],direction);
    }
}
extern int getItemKind(int kind,unsigned number,int count);
extern int GetIdleSlotCount(void), GetItCount(void *), GetMenuStateVal(int);
#ifndef C2R_PORT
extern void *memcpy(void *,const void *,unsigned), *memset(void *,int,unsigned);
#endif
extern void LoadItemIcon(void *,int,int), SetpSelectedItem(void *), CallPopupFirst(int,int,int);
extern int tempsaveditemcount;
extern unsigned char TempSavedItem[];

/* GetTempSavedItem 0x53c3c, 240 bytes */
void GetTempSavedItem(void) {
    int idle = GetIdleSlotCount();
    if (tempsaveditemcount < 0) tempsaveditemcount = 0;
    else if (tempsaveditemcount > 10) tempsaveditemcount = 10;
    int count = idle;
    if (idle > tempsaveditemcount) count = tempsaveditemcount;
    int i;
    for (i = 0; i < count; i++) {
        unsigned char *item = TempSavedItem;
        int kind = item[260], id = item[262];
        int quantity = GetItCount(item);
        getItemKind(kind, id, quantity);
        /* The native shift loop reloads the count and increments the outer index. */
        while (tempsaveditemcount > 1) { memcpy(item, item + 276, 276); i++; }
        memset(item + (tempsaveditemcount - 1) * 276, 0, 276);
        tempsaveditemcount--;
    }
    if (count > 0) {
        int bag = GetMenuStateVal(2);
        int capacity = Xion.bytes[bag + 0x87fd];
        LoadItemIcon(Xion.bytes + 48, capacity, GetMenuStateVal(2) * 25);
        int page = GetMenuStateVal(2);
        int slot = page * 25 + GetMenuStateVal(3);
        SetpSelectedItem(Xion.bytes + 48 + slot * 276);
        CallPopupFirst(95,4,0);
    }
}
extern intptr_t MC_fsOpen(const char *,int,int), MC_fsWrite(intptr_t ,const void *,unsigned), MC_fsClose(intptr_t );
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);

extern unsigned char NetNotice[];
extern void setDescript(int,void *,int,int,int,int,int,int,int,unsigned short *,void *);
/* GetNetNotice 0x6a1cc, 212 bytes */
void GetNetNotice(void *data) {
    if (!data) {
        NetNotice[8] = 1;
        int x = GetHScreenSizeX() - 95 * m_scale;
        int y = GetHScreenSizeY() - 80 * m_scale;
        setDescript(8,data,x,y,190*m_scale,150*m_scale,15*m_scale,1,9,0,NetNotice);
    } else {
        intptr_t file = MC_fsOpen("Describ9.dat",8,1);
        MC_fsWrite(file,data,1000); MC_fsClose(file);
        NetNotice[8] = 1;
        int x = GetHScreenSizeX() - 95 * m_scale;
        int y = GetHScreenSizeY() - 80 * m_scale;
        setDescript(9,0,x,y,190*m_scale,150*m_scale,15*m_scale,1,9,0,NetNotice);
    }
}
