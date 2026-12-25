#include "../include/buff.h"
#include "../include/dungeon.h"
#include "../include/map-move.h"
#include "../include/menu-state.h"
#include "../include/item-state.h"
#include "../include/menu.h"
#include "../include/player.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"
#include "../include/menu-globals.h"
#include "../include/runtime-globals.h"


extern int BuffUItempPos, alicebufftime;


extern int  FrameDelay;

extern void SetMenuStateVal(int, int), CallPopup(int, int), SetDungeon(int);
extern int GetIdleSlotCount(void), GetItemCount(int, int), WINE_RAND(int);

int GetNextState(void) {
    if (NextState.ticks < -9) return 0;
    --NextState.ticks;
    if (NextState.ticks == 1) SetMenuStateVal(NextState.menu, NextStateDepth);
    if (NextStateFadeEffect == 1) {
        int alpha;
        if (NextState.ticks >= 0) alpha = 5 - NextState.ticks;
        else {
            if (NextState.ticks < -4) goto done;
            alpha = NextState.ticks + 5;
        }
        alpha *= 51;
        if ((unsigned char)alpha < Xion.bytes[0x8829]) alpha = Xion.bytes[0x8829];
        Xion.bytes[0x8829] = alpha;
    }
 done:
    return NextState.ticks;
}
int DungeonIn(int index) {

    int result = 0;
    if (gPopup[0] != 0) return 0;
    unsigned char status = MyDungeon.active;
    /* Each arm recomputes gMapMove; the target does not share one pointer. */
    if (status == 0) {
        MapMove *move = &gMapMove.records[index];
        if (move->gate > 199) {
            CallPopup(201, 0);
            SetDungeon(move->gate - 200);
            result = 1;
        }
    } else {
        if (PopupState.values[0] != 0) return 0;
        if (status != 1) return 0;
        if (gMapMove.records[index].gate != 0) return 0;
        CallPopup(200, 0);
        result = 1;
    }
    return result;
}
int IsGrapable(int kind, int number, int level) {
    if (!GetIdleSlotCount() || !GetItemCount(33, 224)) return 0;
    unsigned char value;
    if (kind < 32) value = Xion.bytes[0x883b];
    else if (kind == 32) value = Xion.bytes[0x883c];
    else {
        if (kind != 33) return 0;
        if ((unsigned)(number - 180) < 12) value = Xion.bytes[0x883c];
        else value = Xion.bytes[0x883d];
    }
    if (!value) return 0;
    return value <= level;
}
void TouchBuff(int x, int y) {
    int delta = y - BuffUItempPos;
    if (alicebufftime) {
        if (x >= 0 && x < m_scale * 22 && delta >= 0 && delta <= m_scale * 22) {
            alicebuffToolTip = 20; return;
        }
        x += m_scale * -22;
    }
    int width = m_scale * 22;
    int i;
    for (i = 0; i != 6; ++i) {
        if (x >= 0 && x < width && delta >= 0 && delta <= width) {
            Buff.records[i].tooltip = 20; break;
        }
        x += m_scale * -22;
    }
}
void OperateAttackKindEtc(int kind, int value, int duration, int offset) {
    switch (kind) {
    case 251: InGmaeBlackOut = value; break;
    case 252: InGmaeWhiteOut = value; break;
    case 253: DecideRelPosDelay = value; break;
    case 254:
        /* The original delay calculation uses only the timer's low 32 bits. */
        FrameDelay = value * (int)cutimer / 10; break;
    case 255:
        if (value > 3) value = WINE_RAND(30);
        switch (value) {
        case 1: Xion.bytes[0x878a] = offset; goto vertical;
        case 2: Xion.bytes[0x878a] = -offset; goto vertical;
        case 0:
        vertical: Xion.bytes[0x878b] = offset; break;
        case 3: Xion.bytes[0x878a] = offset; break;
        }
        Xion.bytes[0x878c] = duration;
    }
}
