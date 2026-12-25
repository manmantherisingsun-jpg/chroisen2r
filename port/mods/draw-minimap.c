/* the minimap hooks that big_minimap uses (host code, not recovered).

   The dungeon minimap layer ("dungeon_map", visible in the field with an active dungeon and minimap
   mode 2) is offered to "hud_draw"; a mod that handles it draws instead of the original.
   c2r_game_draw_layer renders the original layer into the mod's image with the HUD origin moved to (x, y).
   "hud_layout" may replace the MAP button's touch rectangle (HUD table slot 10) while the field HUD
   (mask 0x20f7f, menu 2 or 7, no popup) is up.

   Here: DrawDungeonMiniMap (decomp/module-14/draw-dungeon-mini-map.c, called only by DrawUI) and SetTouchUIArea
   (decomp/module-21/set-touch-ui-area.c, called only by the per-frame reset in decomp/module-01/init-frame.c) are link-time
   wraps (tools/src/port-build.ts DEFINITION_WRAPS renames the original definitions to C2R_orig_<name>); the
   matched source is not edited. The layer render swaps the descriptor that getOffScreen() returns for the
   mod's image, runs the original at the moved origin, and restores it.
   The wrappers and the C2R_orig_ references are weak: without the wrap list this file is dead code. */
#include "port-mods.h"
#include <stdint.h>
#include <string.h>
#define C2R_PORT 1
#include "../../decomp/include/port-integer.h"
#include "../../decomp/include/frame-buffer.h"
#include "../../decomp/include/geometry.h"
#include "../../decomp/include/dungeon.h"
#include "../../decomp/include/player.h"
#include "../../decomp/include/popup.h"
#include "../../decomp/include/graphics-globals.h"

#define WEAK __attribute__((weak))

extern WEAK void C2R_orig_DrawDungeonMiniMap(int x, int y);
extern WEAK void C2R_orig_SetTouchUIArea(void);
extern int GetMenuStateVal(int depth);
extern int GetDpadFuncVal(int menu);
extern short TouchAreaEx[19][4];

static int layerActive;  /* inside a "hud_draw" dispatch from the wrapper */

/* The "dungeon_map" layer: the screen size, the dungeon grid size and whether the minimap is showing. */
static C2rHudLayer hud_layer(void) {
    C2rHudLayer layer;
    memset(&layer, 0, sizeof layer);
    layer.name = "dungeon_map";
    layer.width = ScreenSize.values[0];
    layer.height = ScreenSize.values[1];
    layer.columns = MyDungeon.width;
    layer.rows = MyDungeon.height;
    layer.visible = GetMenuStateVal(0) == 2 && MyDungeon.active == 1 && Xion.record.minimapMode == 2;
    return layer;
}

/* c2r_game_draw_layer (installed by port-mods.c): the original layer drawn into target with the HUD origin
   at (x, y). DrawUI passes touchPositions[14] - 20 * m_scale; the same offset is applied here. */
int port_draw_layer(C2rImage *target, int x, int y) {
    ScreenImage *screen, saved;
    if (!layerActive || !target || !target->pixels || target->width < 1 || target->height < 1) return 0;
    screen = getOffScreen();
    saved = *screen;
    screen->pixels = target->pixels;
    screen->width = (short)target->width;
    screen->height = (short)target->height;
    C2R_orig_DrawDungeonMiniMap(x - m_scale * 20, y - m_scale * 20);
    *screen = saved;
    return 1;
}

WEAK void DrawDungeonMiniMap(int x, int y) {
    C2rHudLayer layer;
    C2rImage image;
    ScreenImage *screen;
    if (!port_mods_active()) {
        C2R_orig_DrawDungeonMiniMap(x, y);
        return;
    }
    screen = getOffScreen();
    image.width = screen->width;
    image.height = screen->height;
    image.pixels = screen->pixels;
    layer = hud_layer();
    layer.screen = &image;
    layerActive = 1;
    port_mods_event("hud_draw", &layer);
    layerActive = 0;
    if (!layer.handled) C2R_orig_DrawDungeonMiniMap(x, y);
}

/* After the original laid out the HUD touch areas, "hud_layout" may replace the MAP button's (slot 10). */
WEAK void SetTouchUIArea(void) {
    C2rHudLayer layer;
    int menu;
    C2R_orig_SetTouchUIArea();
    if (!port_mods_active()) return;
    menu = GetMenuStateVal(0);
    if ((menu != 2 && menu != 7) || gPopup[0] || GetDpadFuncVal(menu) != 0x20f7f) return;
    layer = hud_layer();
    port_mods_event("hud_layout", &layer);
    if (!layer.handled) return;
    TouchAreaEx[10][0] = (short)layer.rect[0];
    TouchAreaEx[10][1] = (short)layer.rect[1];
    TouchAreaEx[10][2] = (short)(layer.rect[0] + layer.rect[2] - 1);
    TouchAreaEx[10][3] = (short)(layer.rect[1] + layer.rect[3] - 1);
}
