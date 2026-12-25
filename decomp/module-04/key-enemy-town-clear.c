#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/item-state.h"
#include "../include/frame-buffer.h"
#include "../include/enemy-town.h"
#include "../include/menu-state.h"
#include "../include/graphics-state.h"
#include "../include/options.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/world-globals.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"
#include "../include/runtime-globals.h"
#include "../include/map.h"
#include "../include/file.h"
#include "../include/world-state.h"
#include "../include/wine-drawing.h"
#include "../include/image.h"
#include "../include/primitive.h"
#include "../include/item.h"
#include "../include/item-banks.h"
#include "../include/item-globals.h"
#include "../include/item-icon-state.h"
#include "../include/selected-items.h"
#include "../include/effects.h"
#include "../include/input-state.h"
#include "../include/default-images.h"
#include "../include/world-tags.h"
#include "../include/npc-kind.h"
#include "../include/event.h"
#include "../include/dungeon.h"
#include "../include/audio-globals.h"
#include "../include/event-state.h"
#include "../include/file-state.h"
#include "../include/event-globals.h"

extern Image24 I_EnemyTown24[8];
extern void TimerCB(int timer);
extern void KeyFusion2(int key), KeySMSRequestion(int key), KeyExtreamModeCall1(int key),
    KeyDungeonInPopup(int key), KeyAlzzaPopup(int key), KeyQuestPrizeSelectItem(int key),
    KeyExtreamModeCall2(int key), KeyDungeonInfo(int key), ClosePopup(void);
extern int GetValDECODE(int value, int key);
extern void MC_mdaVibrator(int duration, int enable);
extern int GetScreenSizeX(void), GetScreenSizeY(void);
extern void FillRectShift(int x, int y, int width, int height, int color);
extern void SoundStop(void);
extern long long MC_knlCurrentTime(void);
extern void MC_knlSetTimer(int id, int zero, long long interval, int extra);
extern int str_width(const void *input, int scale);
extern int GetAIState(int slot);
extern int IsSealedSaveDataSlot(unsigned slot);
struct EffSlot {
    unsigned char a;
    char unused;
    unsigned char b, c;
    char rest[8];
};
struct EffSetS {
    char pad[7];
    struct EffSlot slot[20];
};
#include <stddef.h>
struct Map;
extern struct Map cumap;
extern int WINE_RAND(int limit);
extern void LoadEntity(int entity, int type, int kind, int variant);
extern void SetEnemyStat(int entity, int level, int mode);
extern void getGenableRaandomPos(struct Map *map, int entity, int x, int y, int width, int height);
extern void SetAIState(int entity, int state);
extern void FreeEntityData(void);
extern void LoadEntitysImage(void);
_Static_assert(sizeof(EnemyTown) == 40, "enemy-town allocation");
_Static_assert(offsetof(EnemyTown, kinds) == 18, "enemy kinds");
_Static_assert(sizeof(Entity) == 4356, "actor stride");
extern int WINE_RAND(int);
extern int IsMovable(unsigned char *map, int x, int y);
/* Retail keeps "data/enmtown.dat" in the merged string pool (0x9f079); the named array in its own section stored it twice. */
#include "../include/enemy-town.h"
#ifndef C2R_PORT
_Static_assert(sizeof(int) == 4 && sizeof(long) == 4 && sizeof(void *) == 4, "ARM32 matching widths");
#endif
extern _Bool FileOpen(const char *path, int mode);
extern void FileClose(void);
extern int LoadEvent(int event);
extern void SetEnemyTownGenPoint(int, int);
/* Packed-image loaders..0x4f96c. */
extern void PackedImageLoad(void *, const char *, int);
extern void CallPopupDelay(int, int, int, int), LoadEnemyTownImage(void);
/* Image free loops below . An index walk lets -Os hoist the end pointer. */
struct ImageSlot {
    int words[4];
};
extern Image24 I_TouchUI[51], I_EnemyTown24[8], I_Dungeon24[10], I_Dungeon[3], I_Strenthen[5], I_Strenthen24[5];
extern void ImageFree(Image24 *slot);
/* A typed killed count preserves its load before the target spill. */





extern int WINE_RAND(int), RegenEnemy(int), GetMenuStateVal(int);
extern void SetEnemyTownGenPoint(int,int), getGenableRaandomPos(struct Map *,int,int,int,int,int);
extern Image24 I_Default[];
extern unsigned char Blend[];
enum {
    ENEMY_TOWN_TABS = 4,
    TAB_NAME_LENGTH = 50,
    MART_COLUMNS = 5,
    MART_ROWS = 5,
    SLOT_SIZE = 38,
    ICON_FRAMES = 3,       /* I_Default[3] is a strip of three equal frames */
    TOKEN_PRICE = 9000     /* invented name: the grid shows price / 9000, at least 1 */
};
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetMenuStateDepth(void), GetMenuStateVal(int), GetMenuStateVal2(int);
extern int GetItemCount(int, int);
extern void DrawMainBase(int);
extern void DrawUIBox24WidthAlpha2(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawScrollBar(int, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void TextDrawSentence(const char *, int, int, int, int, int, int, int, int, int, int, int);
extern void SetTouchArea(short x,short y,short width,short height,int margin,int index);
extern void SetTouchAreaNewEx(int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);
extern void DrawItemIcon(Image24 *, int, int, int);
extern int DrawDigit24(Image24 *, int, int, unsigned, int, int, int, int);
extern int DrawItemName(Item *, int, int, int, int, int, int, int, int);
extern void DrawItemDescript(Item *, int, int, int, int);
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
extern int sprintf(char *, const char *, ...);
#endif
extern int IsMovable(unsigned char *map, int x, int y);
extern void ChangeToVector(int *x, int *y, int scale);
extern int DistanceCheck(int x1, int y1, int x2, int y2);
extern int MovePosX(const unsigned short *map, int delta, unsigned short *x, unsigned short *y, int mode);
extern int MovePosY(const Map *map, int delta, unsigned short *x, unsigned short *y, int mode);
extern int EnemyMove(int slot, int heading, int facing);
extern int IsHeatableEntity(int slot);
extern void SetAIState(int slot, int state);
extern int WINE_RAND(int span);
extern int GetItemCount(int kind, int index);
extern void CallPopup(int kind, int first, int second);
extern int GetMenuStateVal(int slot);
extern int SaveData(int slot);
extern void LoadSelectedItemIcon(Item **items, int count);
extern void LoadItemIcon(void *dest, int kind, int frame);
extern void CheckTitleName(unsigned kind, unsigned variant, int amount);
extern void QuestValCheck_ETC(int kind);
extern void FrameGoCursor(void);

extern struct {
    unsigned short x;
    unsigned short y;
    unsigned short frame;
}
 Cursor;
/* Slice strides retain separate position bases and the +4 signed loads. */
struct PosX { short pad[2], value, tail; };
struct PosY { short pad[2], value; };
extern int getSelectedNpcMenu(int, int), LoadMartItem(int, int, int, int, int);
extern void SetSound(unsigned char value);
extern void SetMenuStateVal(int, int), SetMenuStateVal2(int, int);
extern void LoadItemIcon(void *, int, int), SetpSelectedItem(Item *), BuyEnemyTownItem(void);
extern int GetMenuStateDepth(void),GetMenuStateVal(int),GetMenuStateVal2(int);
extern void SetMenuStateVal(int,int),KeyEnemyTownItem(int),SetpSelectedItem(Item *),LoadItemIcon(void *,int,int);
extern int getSelectedNpcMenu(int,int),LoadMartItem(int,int,int,int,int);
/* Enemy-town clear popup, driven by PopupFrame.value (one step per call):
   0-5 the box pops open, 6-11 the result line slides in, 12-23 the counters
   fade in, 24-29 the clear mark fades in, 30-35 the rank badge settles,
   36-41 the three buttons fade in, then the popup waits for a choice. */
enum {
    POP_END = 6,
    SLIDE_END = 12,
    COUNT_FADE_END = 24,
    MARK_FADE_END = 30,
    RANK_END = 36,
    BUTTON_FADE_END = 42,
    LAST_FRAME = 100,
    BOX_ALPHA = 225,
    CURSOR_ARROW = 170,
    BUTTONS = 3
};
extern Image24 I_EnemyTown24[8];
extern unsigned char Ani6[6];
extern void DrawUIBox24alpha(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24Width(Image24 *, int, int, int);
extern void DrawUIBox24WidthAlpha(Image24 *, int, int, int, int, int);
extern int DrawDigit24(Image24 *, int, int, unsigned, int, int, int, int);
   /* returns the drawn width */
extern int DrawDigit24alpha(Image24 *, int, int, unsigned, int, int, int, int, int);
extern void WINESetCursor(int, int, int);
/* Enemy-town completion input. */






extern unsigned char   PopupStr[];
extern void ClosePopup(void), SetTempSavedItem(int, int, int), InitEnemyTown(void);
extern void SetMapMovewithFade(int map, int a, int b, int c, int fade);
extern void FreeEnemyTownImage(void);
extern void CallPopup(int kind, int first, int second);
extern void CheckTitleName(unsigned kind, unsigned variant, int amount);
extern void SetTag(void *, int, int);
extern void getMapName(void *, int), QuestValCheck_EnemyTownClear(int);
extern int getItemKind(int kind,unsigned number,int count);
extern int GetTag(void *, int);

/*
================
KeyEnemyTownClear
================
*/
void KeyEnemyTownClear(int key) {
    if (PopupState.values[1] == 0) {
        switch (key) {
        case -5:
            PopupState.values[1] = 1;
            PopupFrame.signedValue = 100;
            break;
        case -4:
            PopupState.values[0] = (PopupState.values[0] + 1) % 3;
            break;
        case -3:
            PopupState.values[0] = (PopupState.values[0] + 2) % 3;
            break;
        }
    } else if (key == -16 || key == -5) {
        int map;
        int direction;
        short x;
        short y;
        ClosePopup();
        if (getItemKind(33, 179, markcount) < 0) {
            SetTempSavedItem(33, 179, markcount);
        }
        InitEnemyTown();
        map = cumap.id;
        direction = gEntity.entities[0].facing;
        x = gEntity.entities[0].x / 20;
        y = gEntity.entities[0].y / 20;
        SetMapMovewithFade(map, direction, x, y, 5);
        FreeEnemyTownImage();
        CheckTitleName(16, 0, 1);
        if (GetTag(EnemyTownTelePortTag, gEnemyTown.tableIndex) == 0) {
            SetTag(EnemyTownTelePortTag, gEnemyTown.tableIndex, 1);
            CallPopup(191, gEnemyTown.tableIndex, 0);
            getMapName(PopupStr, cumap.id);
        }
        QuestValCheck_EnemyTownClear(gEnemyTown.tableIndex);
    }
}
/* More leaves below . Guest declarations for ARM comparison. */



extern long long SPTimer;
extern void SoundPlay(int id, int mode);
extern void CallPopup(int kind, int first, int second);
extern void ClosePopup(void);
extern int WINE_ATAN_approximate(int dx, int dy);
extern void KeyEnemyTownClear(int key);
extern int arenatag;
extern void Free(void *block), FreeDungeonUI(void);
extern void WINEStopSound(void), MC_mdaStop(int clip);
extern Image24 I_Logo[6], I_EMO[7], I_Map24[8];
extern struct KindData {
    int a, b, c;
    unsigned char flag;
    char rest[71];
}
 gEntityKindData[20];

/* TouchEnemyTownClear 0x30578, 60 bytes */
void TouchEnemyTownClear(unsigned touch) {
    if (!PopupState.values[1]) {
        if (touch <= 2) {
            PopupState.values[0] = (int)touch;
            PopupState.values[1] = 1;
            PopupFrame.value = 100;
        }
    } else if (!touch) KeyEnemyTownClear(-5);
}
extern void FileClose(void);
extern void getMapName(void *, int);
extern void SetAIState(int, int);
extern int pEventScript[3];
extern void LoadIllust(int id, int index);
extern void LoadEmoticon(void);
extern void resetEvent(int);
extern void RunEvent(void);
extern void Alloc(int, void *);
extern void *SysEvent[3];
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
#endif

/* getEnemyTownName 0x305b4, 64 bytes */
void getEnemyTownName(unsigned char *dest, int town) {
    unsigned char *record;
    int value;
    FileOpen("data/enmtown.dat", 1);
    record = FilePoint.data;
    record += town * 0xe + 3;
    value = record[0] + (record[1] << 8);
    FileClose();
    getMapName(dest, value);
}
