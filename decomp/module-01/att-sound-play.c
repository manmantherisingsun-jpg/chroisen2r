#include "../include/entity-motion.h"
#include "../include/image.h"
#include "../include/npc-kind.h"
#include "../include/event.h"
#include "../include/dungeon.h"
#include "../include/options.h"
#include "../include/popup.h"
#include "../include/audio-globals.h"
#include "../include/runtime-globals.h"
/* More leaves below . Guest declarations for ARM comparison. */



extern long long SPTimer;
extern long long MC_knlCurrentTime(void);
extern void SoundPlay(int id, int mode);

extern void CallPopup(int kind, int first, int second);
extern void ClosePopup(void);
extern int WINE_ATAN_approximate(int dx, int dy);



extern void KeyEnemyTownClear(int key);
extern int arenatag;
extern void Free(void *block), FreeDungeonUI(void);

extern void WINEStopSound(void), MC_mdaStop(int clip);
extern Image24 I_Logo[6], I_EMO[7], I_Option24[15], I_Map24[8];
extern void ImageFree(Image24 *image);

/* AttSoundPlay 0x19818, 52 bytes */
void AttSoundPlay(int id) {
    if (id >= 0 && MyOption.bytes[0x59]) {
        SoundPlay(id + 100, 0);
        SPTimer = MC_knlCurrentTime();
    }
}

/* KeyExtreamModeCall1 0x23608, 52 bytes */
void KeyExtreamModeCall1(int key) {
    if (key != -5) {
        if (key < -5 || key > -3) return;
        PopupState.values[0] ^= 1;
    } else {
        CallPopup(231, 1, 0);
        ClosePopup();
    }
}

/* GetRelRectInDirect 0x1c2f0, 48 bytes */
int GetRelRectInDirect(int x1, int y1, int x2, int y2, int direct) {
    int angle = WINE_ATAN_approximate(x2 - x1, y2 - y1);
    if (direct == 2) goto add180;
    if (direct == 3) goto add90;
    if (direct == 1) angle += 270;
    goto done;
add180:
    angle += 180;
    goto done;
add90:
    angle += 90;
done:
    return angle % 360;
}

/* getNPCIndex 0x195a8, 60 bytes */
int getNPCIndex(int kind, int sub) {
    int count = NPCkindCount;
    unsigned char *entry = (unsigned char *)NPCkind;
    int index = 0;
    while (index < count) {
        if (kind == entry[4] && sub == entry[5]) return index;
        index++;
        entry += 88;
    }
    return -1;
}

/* CanSave 0x18738, 68 bytes */
int CanSave(void) {
    int blocked = DESet.bytes[0x4a4];
    if (blocked == 1) return blocked;
    if (arenatag) return 2;
    if (MyDungeon.active == 1) return 3;
    return 0;
}

/* UnSetDungeon 0x2aa2c, 56 bytes */
void UnSetDungeon(void) {
    MyDungeon.index = 255;
    MyDungeon.active = 0;
    MyDungeon.mode = 0;
    MyDungeon.timer = 0;
    MyDungeon.clearTimer = 0;
    MyDungeon.cleared = 0;
    Free(&MyDungeon.roomAllocation);
    FreeDungeonUI();
}

/* SoundStop 0x197dc, 60 bytes */
void SoundStop(void) {
    lastbgm = 255;
    Cu_BGM = 255;
    WINEStopSound();
    if (g_pClip) {
        MC_mdaStop(g_pClip);
        g_pClip = 0;
    }
}

/* getEnemyKindNum 0x34678, 56 bytes */
int getEnemyKindNum(int kind) {
    if (kind == 1) return 0;
    if (kind == 2) return 1;
    if (kind == 3) return 2;
    if ((unsigned)(kind - 4) <= 4) return 3;
    if ((unsigned)(kind - 9) <= 3) return 4;
    return kind == 13 ? 5 : -1;
}

/* GetDirecVal 0x31f36, 32 bytes */
void GetDirecVal(unsigned direction, int value, int *x, int *y) {
    *y = 0;
    *x = 0;
    switch (direction) {
    case 0:
        *y = -value;
        break;
    case 1:
        *x = value;
        break;
    case 2:
        *y = value;
        break;
    case 3:
        *x = -value;
        break;
    }
}

/* InitEntityDatas 0x32644, 40 bytes */
#ifdef C2R_PORT
/* Port body: the same four stores per record through EntityKindDataRecord; the retail spelling below walks the
   records with ARM's 84-byte stride and int stores, which do not hold pointers on LP64. */
void InitEntityDatas(void) {
    int index = 0;
    do {
        gEntityKindData[index].kind = 255;
        gEntityKindData[index].frames = 0;
        gEntityKindData[index].sets = 0;
        gEntityKindData[index].grids = 0;
    } while (++index != 20);
}
#else
void InitEntityDatas(void) {
    int offset = 0;
    do {
        unsigned char *entry = (unsigned char *)gEntityKindData + offset;
        offset += 84;
        entry[12] = 255;
        *(int *)entry = 0;
        *(int *)(entry + 4) = 0;
        *(int *)(entry + 8) = 0;
    } while (offset != 1680);
}
#endif

/* FreeLogo 0x2984c, 32 bytes */
void FreeLogo(void) {
    int index = 0;
    do {
        ImageFree(&I_Logo[index]);
        index++;
    } while (index != 6);
}

/* FreeEmoticon 0x29888, 32 bytes */
void FreeEmoticon(void) {
    int index = 0;
    do {
        ImageFree(&I_EMO[index]);
        index++;
    } while (index != 7);
}

/* FreeOptionImage 0x29dec, 32 bytes */
void FreeOptionImage(void) {
    int index = 0;
    do {
        ImageFree(&I_Option24[index]);
        index++;
    } while (index != 15);
}

/* FreeWorldMapImage 0x2a6a8, 32 bytes */
void FreeWorldMapImage(void) {
    int index = 0;
    do {
        ImageFree(&I_Map24[index]);
        index++;
    } while (index != 8);
}
