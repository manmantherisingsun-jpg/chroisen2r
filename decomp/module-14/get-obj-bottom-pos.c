#include "../include/map.h"
#include "../include/image.h"







extern Image24 I_OBJ[];

/* getOBJBottomPos 0x648a0, 56 bytes */
int getOBJBottomPos(Map *map, int index) {
    int kind = cumap.objects[index].kind;
    int bottom = I_OBJ[kind].height;
    return bottom + map->objects[index].y - map->heightAdjust[index];
}
