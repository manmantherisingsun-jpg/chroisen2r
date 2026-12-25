#include "../include/wine-drawing.h"
#include "../include/primitive.h"
#include "../include/image.h"
#include "../include/geometry.h"
#include "../include/frame-buffer.h"
typedef struct DropRecord {
    unsigned short x;
    unsigned short y;
    short timer;
    char name[40];
    Byte kind;
    Byte unk_2f;
    Byte number;
    Byte grade;
    Byte strengthen;
    Byte unk_33;
    Byte unk_34;
    Byte unk_35;
} DropRecord;

_Static_assert(sizeof(DropRecord) == 54, "drop slot stride");
_Static_assert(__builtin_offsetof(DropRecord, kind) == 46, "drop kind");
extern DropRecord DropItem[15];


/* DrawDropItem -- shadow plus a kind-specific sixth of the pickup sprite sheet. */
void DrawDropItem(int index)
{
    /* The pickup sheet contains six horizontal frames. */
    if (!DropItem[index].kind) return;
    WINE_DrawImage24Fastest(&I_Default24[66],DropItem[index].x - I_Default24[66].width / 2 - RelPos.values[0],DropItem[index].y - I_Default24[66].height / 2 + 1 - RelPos.values[1],getOffScreen());
    if (DropItem[index].kind < 13) {
        WINE_DrawImage24(&I_Default24[84],
                         DropItem[index].x - (short)(I_Default24[84].width / 12) - RelPos.values[0],
                         DropItem[index].y - RelPos.values[1] - 18,
                         (short)(I_Default24[84].width / 6),I_Default24[84].height,0,0,0,32,getOffScreen());
    } else if (DropItem[index].kind == 25) {
        WINE_DrawImage24(&I_Default24[84],
                         DropItem[index].x - (short)(I_Default24[84].width / 12) - RelPos.values[0],
                         DropItem[index].y - RelPos.values[1] - 18,
                         (short)(I_Default24[84].width / 6),I_Default24[84].height,I_Default24[84].width * 4 / 6,0,0,32,getOffScreen());
    } else if (DropItem[index].kind == 26) {
        WINE_DrawImage24(&I_Default24[84],
                         DropItem[index].x - (short)(I_Default24[84].width / 12) - RelPos.values[0],
                         DropItem[index].y - RelPos.values[1] - 18,
                         (short)(I_Default24[84].width / 6),I_Default24[84].height,1 * I_Default24[84].width / 6,0,0,32,getOffScreen());
    } else if (DropItem[index].kind < 17 || (unsigned)(DropItem[index].kind - 27) < 2) {
        WINE_DrawImage24(&I_Default24[84],
                         DropItem[index].x - (short)(I_Default24[84].width / 12) - RelPos.values[0],
                         DropItem[index].y - RelPos.values[1] - 18,
                         (short)(I_Default24[84].width / 6),I_Default24[84].height,2 * I_Default24[84].width / 6,0,0,32,getOffScreen());
    } else if (DropItem[index].kind < 25) {
        WINE_DrawImage24(&I_Default24[84],
                         DropItem[index].x - (short)(I_Default24[84].width / 12) - RelPos.values[0],
                         DropItem[index].y - RelPos.values[1] - 18,
                         (short)(I_Default24[84].width / 6),I_Default24[84].height,3 * I_Default24[84].width / 6,0,0,32,getOffScreen());
    } else {
        WINE_DrawImage24(&I_Default24[84],
                         DropItem[index].x - (short)(I_Default24[84].width / 12) - RelPos.values[0] - 1,
                         DropItem[index].y - RelPos.values[1] - 18,
                         (short)(I_Default24[84].width / 6),I_Default24[84].height,I_Default24[84].width * 5 / 6,0,0,32,getOffScreen());
    }
}
