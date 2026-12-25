#include "../include/wine-drawing.h"
#include "../include/map.h"
#include "../include/geometry.h"
#include "../include/image.h"
#include "../include/effects.h"
#include "../include/menu-state.h"
#include "../include/graphics-state.h"
#include "../include/frame-buffer.h"
#include <stddef.h>

/* Same family as the exact DrawMapOBJBase (decomp/module-14/draw-map-obj-base.c). */
enum {
    OBJECT_IMAGE_COUNT = 256,
    BLEND_PLANE_BYTES = 32 * 32,
    BLEND_PLANE_COUNT = 10,
    BLEND_LIGHT_PLANE = 4,
    OBJECT_EFFECT_KIND = 200
};

/* Object flags byte: bit 0 mirrors, bits 1..3 select the drawing type, bits 4..7 are the frame/colour. */
enum {
    OBJECT_TYPE_IMAGE = 0,
    OBJECT_TYPE_HIDDEN = 1,
    OBJECT_TYPE_ALPHA = 2,
    OBJECT_TYPE_EFFECT_SET = 7
};

extern MapObject *getOBJ(Map *map, int index, int kind);
extern Image24 I_OBJ[OBJECT_IMAGE_COUNT];
extern Image24 I_ALPHAOBJtemp[];
extern Image24 I_Effect[30];
extern unsigned char Blend[BLEND_PLANE_COUNT][BLEND_PLANE_BYTES];

extern int WINE_RAND(int);
extern int EffectStackCheck(int);




extern void DrawEffectSet(int image, int frame, signed char op, int x, int y, int absolute);

/* DrawMapOBJ 0x64660, 576 bytes */
void DrawMapOBJ(Map *map, int index, int kind)
{
    MapObject *object = getOBJ(map, index, kind);
    unsigned flags;
    unsigned type;

    if (object == NULL) return;
    flags = object->flags;
    type = (flags >> 1) & 7;
    if (type == OBJECT_TYPE_IMAGE) {
        Image24 *image;
        unsigned frame = flags >> 4;
        unsigned id = object->kind;
        short x = object->x;
        short y = object->y;
        if (id >= OBJECT_EFFECT_KIND) {
            image = &I_OBJ[id];
            WINE_DrawImageEffect(image, x - RelPos.values[0], y - RelPos.values[1], image->width, image->height, 0, 0, (flags & 1) << 2,
                Blend[BLEND_LIGHT_PLANE], 32, 0, 0, getOffScreen());
        } else if (frame == 0) {
            image = &I_OBJ[id];
            WINE_DrawImageFaster(image, x - RelPos.values[0], y - RelPos.values[1], image->width,
                image->height, 0, 0, flags & 1, ClearVal, getOffScreen());
        } else {
            image = &I_OBJ[id];
            WINE_DrawImageColor(image, x - RelPos.values[0], y - RelPos.values[1], image->width,
                image->height, 0, 0, (flags & 1) << 2, 255, 32, 32, 32, frame, ClearVal,
                getOffScreen());
        }
    } else if (type == OBJECT_TYPE_HIDDEN) {
        return;
    } else if (type == OBJECT_TYPE_ALPHA) {
        WINE_DrawAlphaOBJ(&I_ALPHAOBJtemp[object->kind], object->x - RelPos.values[0],
            object->y - RelPos.values[1], flags & 1, getOffScreen());
    } else if (type != OBJECT_TYPE_EFFECT_SET) {
        EffectStackCheck(object->kind);
        WINE_DrawImageEffect(I_Effect, object->x - RelPos.values[0], object->y - RelPos.values[1],
            I_Effect[0].width, I_Effect[0].height, 0, 0, (object->flags & 1) << 2,
            Blend[((object->flags >> 1) & 7) - 1], 32, 0, 0, getOffScreen());
    } else {
        if ((flags >> 4) == 0)
            object->flags = flags + WINE_RAND(EffectSet.frames[object->kind] - 1) * 16;
        DrawEffectSet(object->kind, (object->flags >> 4) + effsetframe, 0, object->x, object->y, 0);
    }
}
