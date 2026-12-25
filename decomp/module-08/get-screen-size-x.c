#include "../include/frame-buffer.h"
#include "../include/event.h"
#include "../include/geometry.h"
/* Original screen selection, 0x45410, 0x45450, 0x45494. */


#if MATCH_SCREEN == 0
/* GetScreenSizeX 0x453d0, 64 bytes */
int GetScreenSizeX(void) {
    int *size;
    if (DESet.record.mainMenu == 1 || SelectedSceenberffer.value != 1) size = ScreenSize.values;
    else size = ScreenSize_Scoped.values;
    return size[0];
}
#endif
#if MATCH_SCREEN == 1
/* GetScreenSizeY 0x45410, 64 bytes */
int GetScreenSizeY(void) {
    /* Shared return body cross-jumped by GCC; see GetHScreenSizeY below. */
    if (DESet.record.mainMenu == 1) return ScreenSize.values[1];
    if (SelectedSceenberffer.value != 1) return ScreenSize.values[1];
    return ScreenSize_Scoped.values[1];
}
#endif
#if MATCH_SCREEN == 2
/* GetHScreenSizeX 0x45450, 68 bytes */
int GetHScreenSizeX(void) {
    int *size;
    if (DESet.record.mainMenu == 1 || SelectedSceenberffer.value != 1) size = ScreenSize.values;
    else size = ScreenSize_Scoped.values;
    return size[0] >> 1;
}
#endif
#if MATCH_SCREEN == 3
/* GetHScreenSizeY 0x45494, 68 bytes */
int GetHScreenSizeY(void) {
    /* Two returns with the same body: GCC cross-jumps the shared tail and keeps
       the no-pointer-local layout (68-byte target instead of a 72-byte spill). */
    if (DESet.record.mainMenu == 1) return ScreenSize.values[1] >> 1;
    if (SelectedSceenberffer.value != 1) return ScreenSize.values[1] >> 1;
    return ScreenSize_Scoped.values[1] >> 1;
}
#endif
