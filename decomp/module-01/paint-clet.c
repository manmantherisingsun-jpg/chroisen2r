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
/* Small leaves below . Guest declarations for ARM comparison. */
extern void TimerCB(int first, int second);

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

/* paintClet 0x2924c, 12 bytes */
void paintClet(void) { TimerCB(0, 0); }

/* TouchFusion2 0x15a14, 24 bytes */
void TouchFusion2(int touch) {
    PopupState.values[0] = touch;
    KeyFusion2(-5);
}

/* TouchSMSRequestion 0x20f3c, 28 bytes */
void TouchSMSRequestion(unsigned touch) {
    if (touch <= 1) {
        PopupState.values[0] = touch;
        KeySMSRequestion(-5);
    }
}

/* TouchExtreamModeCall1 0x2363c, 28 bytes */
void TouchExtreamModeCall1(unsigned touch) {
    if (!touch) {
        PopupState.values[0] = touch;
        KeyExtreamModeCall1(-5);
    }
}

/* TouchDungeonInPopup 0x2cbc8, 28 bytes */
void TouchDungeonInPopup(unsigned touch) {
    if (touch <= 3) {
        PopupState.values[0] = touch;
        KeyDungeonInPopup(-5);
    }
}

/* vibration 0x15498, 32 bytes */
void vibration(int duration, int enable) {
    if (MyOption.bytes[0x5b] && enable) MC_mdaVibrator(duration, enable);
}

/* TouchAlzzaPopup 0x24448, 32 bytes */
void TouchAlzzaPopup(int touch) {
    if (touch == PopupState.values[0]) KeyAlzzaPopup(-5);
    else PopupState.values[0] = touch;
}

/* KeyQuestPrizeStatPotint 0x1bc90, 36 bytes */
void KeyQuestPrizeStatPotint(int key) {
    if (key == -5) {
        Xion.halves[0x43a8]++;
        ClosePopup();
    }
}

/* KeyQuestPrizeSkillPotint 0x1be38, 36 bytes */
void KeyQuestPrizeSkillPotint(int key) {
    if (key == -5) {
        Xion.halves[0x43a9]++;
        ClosePopup();
    }
}

/* GetGold 0x1791c, 40 bytes */
int GetGold(void) {
    int value = GetValDECODE(Xion.words[0], MyGoldKey);
    return value & (~value >> 31);
}

/* TouchQuestPrizeSelectItem 0x1b814, 44 bytes */
void TouchQuestPrizeSelectItem(int touch) {
    int limit = PopupState.values[1];
    if (touch < 0) return;
    if (touch >= limit) return;
    if (PopupState.values[0] == touch) KeyQuestPrizeSelectItem(-5);
    else PopupState.values[0] = touch;
}

/* TouchExtreamModeCall2 0x23b90, 44 bytes */
void TouchExtreamModeCall2(int touch) {
    if (touch == 0) {
        PopupState.values[0] = touch;
        KeyExtreamModeCall2(-5);
    } else if (touch == 1) {
        PopupState.values[0] = touch;
        KeyExtreamModeCall2(-5);
    }
}

/* TouchDungeonInfo 0x2c780, 44 bytes */
void TouchDungeonInfo(int touch) {
    if (touch != 0) {
        if (touch == 1) {
            PopupState.values[0] = touch;
            KeyDungeonInfo(-5);
        }
    } else {
        PopupState.values[0] = touch;
        KeyDungeonInfo(-5);
    }
}

/* setAlpha 0x13c14, 44 bytes */
void setAlpha(int value) {
    if (value <= 0) value = 0;
    else if (value > 254) value = 255;
    My_Alpha = (unsigned char)value;
    graphicContext.values[8] = value;
}

/* FillRectShiftAll 0x156e0, 44 bytes */
void FillRectShiftAll(int color) {
    if (!color) return;
    FillRectShift(RelPos.values[0], RelPos.values[1], GetScreenSizeX(), GetScreenSizeY(), color);
}

/* mediaCB 0x1984c, 44 bytes */
void mediaCB(int unused, int state) {
    g_pClip_state = (unsigned char)state;
    if (state == -2) {
        SoundStop();
        SPTimer = MC_knlCurrentTime();
    }
}

/* WINE_SetTimer 0x290bc, 36 bytes */
void WINE_SetTimer(int id, int unused, long long interval) {
    if (cutimer != interval) {
        cutimer = interval;
        MC_knlSetTimer(id, 0, interval, 0);
    }
}

extern int IsSealedSaveDataSlot(unsigned slot);
/* getSealedSlotCount 0x158f8, 56 bytes */
int getSealedSlotCount(void) {
    int sealed = IsSealedSaveDataSlot(0);
    sealed += IsSealedSaveDataSlot(1);
    sealed += IsSealedSaveDataSlot(2);
    sealed += IsSealedSaveDataSlot(3);
    sealed += IsSealedSaveDataSlot(4);
    sealed += IsSealedSaveDataSlot(5);
    return 6 - sealed;
}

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
extern struct EffSetS EffSet;
/* EffectSetClear 0x32a68, 36 bytes */
void EffectSetClear(void) {
    struct EffSlot *slot = EffSet.slot;
    struct EffSlot *end = slot + 20;
    do {
        slot->a = 255;
        slot->b = 0;
        slot->c = 0;
        slot++;
    } while (slot != end);
}
