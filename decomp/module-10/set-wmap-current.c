#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/world-map.h"
#include "../include/map.h"
#include "../include/file.h"
#include "../include/language.h"
#include "../include/input-state.h"
#include "../include/menu-state.h"
#include "../include/menu-globals.h"
#include "../include/primitive.h"
#include "../include/text.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/dungeon.h"
#include "../include/runtime-globals.h"

extern int FileOpen(const char *,int);
extern void Free(FileAllocation *);
void setWmapCurrent(int release) {
    if(!WMap.files[0].data) {
        FileOpen("data/world.dat",1);
        WMap.files[0]=FilePoint;
        WMap.columns=WMap.files[0].data[0]>>2;
        WMap.rows=WMap.files[0].data[1];
        FilePoint.data=0;FilePoint.allocation=0;FilePoint.size=0;
        FileOpen("data/mapname.dat",1);
        WMap.files[1]=FilePoint;
        FilePoint.data=0;FilePoint.allocation=0;FilePoint.size=0;
        if(nLanguage) {
            if(nLanguage==1)FileOpen("data/ko/mapname.dat",1);
            else if(nLanguage==2)FileOpen("data/jp/mapname.dat",1);
            else if(nLanguage==4)FileOpen("data/ch1/mapname.dat",1);
            else if(nLanguage==5)FileOpen("data/ch2/mapname.dat",1);
            else if(nLanguage==3)FileOpen("data/tha/mapname.dat",1);
            WMap.files[2]=FilePoint;
            FilePoint.data=0;FilePoint.allocation=0;FilePoint.size=0;
        }
    }
    {
        unsigned char height = WMap.rows;
        unsigned char *data = WMap.files[0].data;
        int width = WMap.columns;
        int row, col;
        unsigned short map = cumap.id;
        unsigned short range = map - 500;
        unsigned short group = map / 20;
        for (row = 0; row < height; row++) {
            for (col = 0; col < width; col++) {
                /* world.dat cell: map id (little-endian), zone; same idiom as DrawSubWayMap */
                unsigned char *cell = data + (row * width + col) * 4 + 3;
                unsigned short code = cell[0] + cell[1] * 256;
                if (code != 9999) {
                    unsigned char zone = cell[2];
                    if (code == map) {
                        WMap.column = col;
                        WMap.row = row;
                        WMap.currentZone = zone;
                        WMap.selectedZone = zone;
                        return;
                    }
                    /* maps 500-578 also accept the first map of their group of 20 */
                    if (range < 79 && group * 20 == code) {
                        WMap.column = col;
                        WMap.row = row;
                        WMap.currentZone = zone;
                        WMap.selectedZone = zone;
                        return;
                    }
                }
            }
        }
    }
    if (release == 1) {
        Free(WMap.files + 2);
        Free(WMap.files + 1);
        Free(WMap.files);
    }
}

#ifndef C2R_PORT
typedef unsigned int size_t;
#endif

extern long long RunCheckTime;
extern unsigned char SelectedShortCut;

#ifndef C2R_PORT
extern void *memset(void *, int, size_t);
#endif
extern long long MC_knlCurrentTime(void);
extern int GetAIState(int), SetAIState(int, int), NpcCheck(void), CheckDropItem(void);
extern void SetAIStateKey(int slot, short key);
extern void QuestValCheck_ETC(int), AddControlStack(int), RunShortCut(int);
extern void UpdateCharacterData(void), SetMenuStateVal(int, int), WINESetCursor(int, int, int);
extern void CallPopup(int kind, int first, int second);
extern void SetCompareXion(int), LoadMainUI(void), LoadTitleNameStr(void);
extern int SaveData(int slot);
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void FormalMessage2(const char *text, int unused, int color);
extern void setWmapCurrent(int), SetSubWayMapLimit(void), LoadMapUI(void);

/* KeyGAMING 0x47e74, 1160 bytes */
/* field keys: quick-slot shortcuts, talk/pick up, moves with double-tap running, menus, save, map. */
void KeyGAMING(int key) {
    switch (key) {
    case 49:
        RunShortCut(0);
        break;
    case 51:
        RunShortCut(1);
        break;
    case 55:
        RunShortCut(2);
        break;
    case 57:
        RunShortCut(3);
        break;
    case 48:
        RunShortCut(4);
        break;
    case -5:
        if (GetAIState(0) == 4) break;
        if (gEntity.entities[0].stepFlagFirst != 0) break;
        if (NpcCheck() != 0) break;
        if (CheckDropItem() != 0) break;
        AddControlStack(5);
        QuestValCheck_ETC(8);
        break;
    case -1:
        if (GetAIState(0) == 4) break;
        if (gEntity.entities[0].stepFlagFirst != 0) break;
        RunCheckTime2 = MC_knlCurrentTime();
        if (RunCheckTime2 - RunCheckTime < 400 && gEntity.entities[0].facing == 0 && GetAIState(0) != 10 && TouchState == 0) {
            RunCheckTime = 0;
            SetAIStateKey(0, 10);
            QuestValCheck_ETC(7);
        } else {
            SetAIState(0, 1);
            RunCheckTime = RunCheckTime2;
            QuestValCheck_ETC(6);
        }
        gEntity.entities[0].facing = 0;
        memset(gEntity.entities[0].controlQueue, 0, 7);
        break;
    case -4:
        if (GetAIState(0) == 4) break;
        if (gEntity.entities[0].stepFlagFirst != 0) break;
        RunCheckTime2 = MC_knlCurrentTime();
        if (RunCheckTime2 - RunCheckTime < 400 && gEntity.entities[0].facing == 1 && GetAIState(0) != 10 && TouchState == 0) {
            RunCheckTime = 0;
            SetAIStateKey(0, 10);
            QuestValCheck_ETC(7);
        } else {
            SetAIState(0, 1);
            RunCheckTime = RunCheckTime2;
            QuestValCheck_ETC(6);
        }
        gEntity.entities[0].facing = 1;
        memset(gEntity.entities[0].controlQueue, 0, 7);
        break;
    case -2:
        if (GetAIState(0) == 4) break;
        if (gEntity.entities[0].stepFlagFirst != 0) break;
        RunCheckTime2 = MC_knlCurrentTime();
        if (RunCheckTime2 - RunCheckTime < 400 && gEntity.entities[0].facing == 2 && GetAIState(0) != 10 && TouchState == 0) {
            RunCheckTime = 0;
            SetAIStateKey(0, 10);
            QuestValCheck_ETC(7);
        } else {
            SetAIState(0, 1);
            RunCheckTime = RunCheckTime2;
            QuestValCheck_ETC(6);
        }
        gEntity.entities[0].facing = 2;
        memset(gEntity.entities[0].controlQueue, 0, 7);
        break;
    case -3:
        if (GetAIState(0) == 4) break;
        if (gEntity.entities[0].stepFlagFirst != 0) break;
        RunCheckTime2 = MC_knlCurrentTime();
        if (RunCheckTime2 - RunCheckTime < 400 && gEntity.entities[0].facing == 3 && GetAIState(0) != 10 && TouchState == 0) {
            RunCheckTime = 0;
            SetAIStateKey(0, 10);
            QuestValCheck_ETC(7);
        } else {
            SetAIState(0, 1);
            RunCheckTime = RunCheckTime2;
            QuestValCheck_ETC(6);
        }
        gEntity.entities[0].facing = 3;
        memset(gEntity.entities[0].controlQueue, 0, 7);
        break;
    case -16:
        UpdateCharacterData();
        SetMenuStateVal(9, 0);
        SetMenuStateVal(0, 1);
        WINESetCursor(GetHScreenSizeX() - 100, GetHScreenSizeY() - 110, 0);
        SetCompareXion(0);
        LoadMainUI();
        LoadTitleNameStr();
        nViewVal = 5;
        nViewFlag = 1;
        if (cumap.kind == 0) nAdViewVal_Menu++;
        break;
    case -10:
        if (MyDungeon.active != 0) {
            CallPopup(204, 0, 0);
            break;
        }
        if (SaveData(SelectedSaveSlot) == 1) {
            FormalMessage2(ppStr.rows[2], 0, 2);
            if (cumap.kind == 0) nAdViewVal_Save++;
        }
        break;
    case 42:
        if (Xion.record.minimapMode == 0) {
            Xion.record.minimapMode = 1;
        } else if (MyDungeon.active != 0) {
            if (Xion.record.minimapMode == 1) {
                Xion.record.minimapMode = 2;
            } else {
                SetMenuStateVal(15, 0);
                MyDungeon.viewOffsetX = 0;
                Xion.record.minimapMode = 0;
                MyDungeon.viewOffsetY = 0;
            }
        } else {
            setWmapCurrent(0);
            WMap.cellWidth = 100;
            WMap.cellHeight = 80;
            WMap.scrollX = WMap.column * WMap.cellWidth - 30 - GetHScreenSizeX();
            WMap.scrollY = WMap.row * WMap.cellHeight - 30 - GetHScreenSizeY();
            SetSubWayMapLimit();
            SetMenuStateVal(13, 0);
            LoadMapUI();
        }
        break;
    case 35:
        if (SelectedShortCut <= 10) SelectedShortCut += 100;
        break;
    }
}
