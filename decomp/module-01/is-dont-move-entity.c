#include "../include/wine-drawing.h"
#include "../include/frame-buffer.h"
#include "../include/effects.h"
#include "../include/map.h"
#include "../include/selected-items.h"
#include "../include/menu-state.h"
#include "../include/input-state.h"
#include "../include/entity.h"

#include "../include/player.h"
#include "../include/runtime-globals.h"
/* Entity and menu leaves below . Callees stay external. */
/* The target addresses the position as entity + 0xfe8 plus 4 for x and
   entity + 0xfea plus 4 for y: GCC's split for elements [0] and [1] of a
   short array whose union sits at a non-8-aligned offset (0xfec). */





extern int IsMovable(Map *map, int x, int y);
extern void ChangeToVector(int *x, int *y, int scale);
extern int DistanceCheck(int x1, int y1, int x2, int y2);
extern int MovePosX(const unsigned short *map, int delta, unsigned short *x, unsigned short *y, int mode);
extern int MovePosY(const Map *map, int delta, unsigned short *x, unsigned short *y, int mode);
extern int EnemyMove(int slot, int heading, int facing);
extern int IsHeatableEntity(int slot);
extern void SetAIState(int slot, int state);
extern int WINE_RAND(int span);
extern int GetItemCount(int kind, int index);
extern void CallPopup(int kind, int first, int second);
extern int GetMenuStateVal(int slot);
extern int SaveData(int slot);
extern void LoadSelectedItemIcon(unsigned char *item, int flag);
extern void LoadItemIcon(unsigned char *dest, int kind, int frame);
extern void CheckTitleName(unsigned kind, unsigned variant, int amount);
extern void QuestValCheck_ETC(int kind);
extern void FrameGoCursor(void);






extern struct {
    unsigned short x;
    unsigned short y;
    unsigned short frame;
} Cursor;






int IsDontMoveEntity(int slot) {
    if (IsMovable(&cumap, gEntity.entities[slot].xy[0], gEntity.entities[slot].xy[1] + 1) == 1) return 0;
    if (IsMovable(&cumap, gEntity.entities[slot].xy[0], gEntity.entities[slot].xy[1] - 1) == 1) return 0;
    if (IsMovable(&cumap, gEntity.entities[slot].xy[0] + 1, gEntity.entities[slot].xy[1]) == 1) return 0;
    if (IsMovable(&cumap, gEntity.entities[slot].xy[0] - 1, gEntity.entities[slot].xy[1]) == 1) return 0;
    return IsMovable(&cumap, gEntity.entities[slot].xy[0], gEntity.entities[slot].xy[1]) != 1;
}
