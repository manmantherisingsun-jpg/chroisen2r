#include "../include/geometry.h"
#include "../include/text.h"
/* DrawSkillType (0x5afc8), called by skill description panels. */


extern void TextDraw(void *,int,int,int,int,int,int);
/* DrawSkillType 0x5afc8, 112 bytes */
void DrawSkillType(int kind, int x, int y, int color) {
    switch (kind) {
    case 1:
        TextDraw(ppStr.bytes + 0x6d600, x + RelPos.values[0], y + RelPos.values[1], color, 0xf81f, 3, 0);
        break;
    case 2:
        TextDraw(ppStr.bytes + 0x6d9e8, x + RelPos.values[0], y + RelPos.values[1], color, 0xf81f, 3, 0);
        break;
    case 3:
        TextDraw(ppStr.bytes + 0x6ddd0, x + RelPos.values[0], y + RelPos.values[1], color, 0xf81f, 3, 0);
        break;
    case 4:
        TextDraw(ppStr.bytes + 0x6e1b8, x + RelPos.values[0], y + RelPos.values[1], color, 0xf81f, 3, 0);
        break;
    case 5:
        TextDraw(ppStr.bytes + 0x6e5a0, x + RelPos.values[0], y + RelPos.values[1], color, 0xf81f, 3, 0);
        break;
    }
}
