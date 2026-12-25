#include "../include/entity.h"
#include "../include/player.h"
#include "../include/entity-motion.h"
#include "../include/frame-buffer.h"

enum { PREVIEW_WEAPON_STRIDE = 160, PREVIEW_SET_INDEX = 2 };

/* DrawXion 0x947e8, 116 bytes */
void DrawXion(int x, int y, int effect) {
    MotionFrame *frames = gEntityKindData[0].frames;
    unsigned short index =
        gEntity.entities[0].skills[Xion.record.weaponKind * PREVIEW_WEAPON_STRIDE + PREVIEW_SET_INDEX];
    MotionSet *sets = gEntityKindData[0].sets;
    MotionStep *steps = sets[index].steps;
    unsigned frame = steps[0].frame;
    MotionFrame *motion = &frames[frame];
    int alpha = (effect - 1) * 64;
    void *screen = getOffScreen();
    DrawMotion(0, motion, x, y, 0, 0, 0, 0, 0, alpha, screen);
}
