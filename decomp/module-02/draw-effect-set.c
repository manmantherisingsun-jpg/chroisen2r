#include "../include/wine-drawing.h"
#include "../include/effects.h"
#include "../include/geometry.h"
#include "../include/image.h"
extern Image24 I_Effect[30];
extern unsigned char Blend[10][1024];

extern int getimageIndex(void *), getspotX(void *), getspotY(void *), getPartAlpha(void *);
extern int getPartOp(void *), getPartEffect(void *), getPartColor(void *), getPartRotate(void *);
extern int getPartScale(void *), EffectStackCheck(int);



/* DrawEffectSet 0x2965c, 496 bytes: draw frame `frame` of effect set `image` at (x, y), every part
   that names an effect image; `op` is added to each part's alpha.

   The scale path gives WINE_DrawImageEffectScale the effect in its `skipZero` argument as a byte:
   retail stores `effect & 0xff` there (`movs r2,#255` 0x297ac, `ands r1,r2` 0x297b0) while the Blend
   row keeps the raw int (`lsls r4,#10` at 0x29728). `effectByte` keeps those two uses apart, as the
   function's other byte-valued getter results (color, rotate) already are. */
void DrawEffectSet(int image, int frame, signed char op, int x, int y, int absolute)
{
    unsigned char count = EffectSet.frames[image];
    int i;

    if (count) {
        frame = (frame + count * 100) % count;
        for (i = 0; i < EffectSet.parts[image][frame]; i++) {
            EffectPart *part = &EffectSet.data[image][frame][i];
            if (part) {
                int index = getimageIndex(part);
                if (index > 32767) {
                    int px = getspotX(part) - 250 + x, py = getspotY(part) - 250 + y;
                    int pop, effect, scale, slot;
                    unsigned char color, rotate, effectByte;

                    getPartAlpha(part);
                    pop = getPartOp(part);
                    effect = getPartEffect(part);
                    effectByte = effect;
                    color = getPartColor(part);
                    rotate = getPartRotate(part);
                    scale = getPartScale(part);
                    slot = EffectStackCheck(index - 32768);
                    if (slot != -1) {
                        if (!absolute) {
                            if (scale == 1) {
                                px -= RelPos.values[0];
                                py -= RelPos.values[1];
                                WINE_DrawImageEffectScale(&I_Effect[slot], px, py, rotate, effectByte, Blend[effect],
                                                          (unsigned char)(pop + op), color, 0xf81f, getOffScreen());
                            } else {
                                px -= RelPos.values[0];
                                py -= RelPos.values[1];
                                WINE_DrawImageEffect(&I_Effect[slot], px, py, I_Effect[slot].width, I_Effect[slot].height, 0, 0,
                                                     rotate, Blend[effect], (unsigned char)(pop + op), color, 0xf81f,
                                                     getOffScreen());
                            }
                        } else {
                            if (scale == 1)
                                WINE_DrawImageEffectScale(&I_Effect[slot], px, py, rotate, effectByte, Blend[effect],
                                                          (unsigned char)(pop + op), color, 0xf81f, getOffScreen());
                            else
                                WINE_DrawImageEffect(&I_Effect[slot], px, py, I_Effect[slot].width, I_Effect[slot].height, 0, 0,
                                                     rotate, Blend[effect], (unsigned char)(pop + op), color, 0xf81f,
                                                     getOffScreen());
                        }
                    }
                }
            }
        }
    }
}
