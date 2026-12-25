/* Mods as the 8th button of the game's own SYSTEM (Settings) tab, as in 0.1.32 (host code, not
   recovered).

   The original draws seven buttons in a two-column grid. This file adds button 7 "Mods" (bottom right) with
   the same art, cursor and a 150 x I_Default24[9].height hit area at (w/2 + 22, h/2 + 136). At depth 2 the
   cursor moves over eight rows (up +6, down +2, mod 8; left/right flip the column) and confirming row 7 opens
   the Mods menu. Back from Mods returns to this tab with row 7 selected.

   Here DrawMainMenuSubMenu and KeyMainMenuSubmenu are link-time wraps (tools/src/port-build.ts DEFINITION_WRAPS
   renames the selected definitions to C2R_orig_<name>); the matched source is not edited. Touch needs no
   wrap: the 8th button registers touch area 13 (index 6 + button, the original's own numbering), and the
   original TouchMainMenuSubmenu selects row area - 6 and confirms it through the wrapped KeyMainMenuSubmenu.
   The wrappers and the C2R_orig_ references are weak, so a build without the wrap list keeps the matched
   definitions. With the loader off (--no-mods) each wrapper calls the original unchanged.

   Opening Mods: the in-game menu's Mods tab, through port/app/app-overlay.c app_overlay_show(0) on the
   desktop and port/android/jni/android-menu.c C2R_AndroidOpenMods on Android. Both pause the game over the
   unchanged menu state, so closing the menu returns to SYSTEM with row 7 selected. */
#include <string.h>
#define C2R_PORT 1
#include "../../decomp/include/port-integer.h"
#include "../../decomp/include/wine-drawing.h"
#include "../../decomp/include/geometry.h"
#include "../../decomp/include/graphics-globals.h"
#include "../../decomp/include/image.h"
#include "../../decomp/include/text.h"

#define WEAK __attribute__((weak))

enum { MODS_ROW = 7, SETTINGS_ROWS = 8 };

extern WEAK void C2R_orig_DrawMainMenuSubMenu(void);
extern WEAK void C2R_orig_KeyMainMenuSubmenu(int key);
/* port/mods/port-mods.c: 1 once the loader opened (not with --no-mods). */
extern WEAK int port_mods_loader_on(void);
/* Desktop SDL3 builds: port/app/app-overlay.c (tab 0 = Mods). Android: port/android/jni/android-menu.c. */
extern WEAK void app_overlay_show(int tab);
extern WEAK void C2R_AndroidOpenMods(void);

extern Image24 I_Default24[100];
extern Image24 I_MainUI24[139];
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetMenuStateDepth(void), GetMenuStateVal(int);
extern void SetMenuStateVal(int, int);
extern void DrawUIBox24Width(Image24 *, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);

static int loader_on(void) { return port_mods_loader_on && port_mods_loader_on(); }

static void open_mods(void) {
    if (C2R_AndroidOpenMods) C2R_AndroidOpenMods();
    else if (app_overlay_show) app_overlay_show(0);
}

/* The original, then its own button body once more for i = 7 with the label "Mods". */
WEAK void DrawMainMenuSubMenu(void) {
    int x, y;
    const int i = MODS_ROW;
    C2R_orig_DrawMainMenuSubMenu();
    if (!loader_on() || GetMenuStateDepth() > 2) return;
    x = GetHScreenSizeX() - m_scale * 120;
    y = GetHScreenSizeY() - m_scale * 68;
    if (GetMenuStateVal(2) == i && GetMenuStateDepth() == 2) {
        DrawUIBox24Width(&I_MainUI24[123], x + m_scale * 27 + (i & 1) * 100 * m_scale,
                         y + (i >> 1) * 45 * m_scale - m_scale * 2 - 1, m_scale * 82);
        TextDraw_F("Mods", x + m_scale * 68 + (i & 1) * 100 * m_scale + RelPos.values[0],
                   y + m_scale * 11 + (i >> 1) * 45 * m_scale + RelPos.values[1], 15, 10, m_scale, 1);
        WINESetCursorTarget(x + m_scale * 68 + (i & 1) * 100 * m_scale, y + m_scale * 23 + (i >> 1) * 45 * m_scale,
                            170);
    } else {
        DrawUIBox24Width(&I_Default24[9], x + m_scale * 29 + (i & 1) * 100 * m_scale, y + (i >> 1) * 45 * m_scale,
                         m_scale * 78);
        TextDraw_F("Mods", x + m_scale * 68 + (i & 1) * 100 * m_scale + RelPos.values[0],
                   y + m_scale * 11 + (i >> 1) * 45 * m_scale + RelPos.values[1], 1, 10, m_scale, 1);
    }
    SetTouchArea(x + m_scale * 31 + (i & 1) * 100 * m_scale, y + m_scale + (i >> 1) * 45 * m_scale, m_scale * 75,
                 I_Default24[9].height, m_scale * 5, i + 6);
}

/* At depth 2 the cursor covers eight rows; confirming row 7 opens Mods. Other keys go to the original. */
WEAK void KeyMainMenuSubmenu(int key) {
    unsigned row; /* unsigned, so a missed tap's negative row still wraps into 0..7 */
    if (loader_on() && GetMenuStateDepth() == 2) {
        row = (unsigned)GetMenuStateVal(2);
        if (key == -5 && row == MODS_ROW) {
            open_mods();
            return;
        }
        if (key == -1 || key == -2) {
            SetMenuStateVal((int)((row + (key == -1 ? SETTINGS_ROWS - 2 : 2)) % SETTINGS_ROWS), 2);
            return;
        }
        if (key == -3 || key == -4) {
            SetMenuStateVal((int)(row ^ 1), 2);
            return;
        }
    }
    C2R_orig_KeyMainMenuSubmenu(key);
}
