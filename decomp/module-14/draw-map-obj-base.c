#include "../include/wine-drawing.h"
#include "../include/map.h"
#include "../include/geometry.h"
#include "../include/image.h"
#include "../include/frame-buffer.h"
#include <stddef.h>

enum {
    OBJECT_IMAGE_COUNT = 256,
    BLEND_PLANE_BYTES = 32 * 32,
    BLEND_PLANE_COUNT = 10,
    BLEND_ADDITIVE_PLANE = 3
};

_Static_assert(offsetof(MapObject, y) == 4, "object Y offset");
extern MapObject *getOBJ(Map *map, int index, int kind);
extern Image24 I_OBJ[OBJECT_IMAGE_COUNT];
extern unsigned char Blend[BLEND_PLANE_COUNT * BLEND_PLANE_BYTES];



/* DrawMapOBJBase 0x645c8, 152 bytes */
void DrawMapOBJBase(Map *map, int index, int kind) {
    MapObject *object = getOBJ(map, index, kind);
    if (object) {
        unsigned flags = object->flags;
        if (((flags & 15) >> 1) == 0 && object->kind > 199) {
            Image24 *image = I_OBJ + object->kind;
            int x = object->x - RelPos.values[0];
            int y = object->y - RelPos.values[1];
            int width = image->width;
            int height = image->height;
            void *screen = getOffScreen();
            WINE_DrawImageEffect_refrection(image, x, y, width, height,
                0, 0, (flags & 1) << 2,
                Blend + BLEND_ADDITIVE_PLANE * BLEND_PLANE_BYTES,
                32, 0, 0, -1, 0, screen);
        }
    }
}
