/* the game side of the port mod loader (host code). Reads original globals through the matched
   source's own headers, so record layouts are right on i386 and x86_64, and calls original functions only
   between ticks. Nothing here changes matched code. */
#include "port-mods.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* The matched units are compiled with -DC2R_PORT=1; read their records with the same layout. */
#define C2R_PORT 1
#include "../../decomp/include/dungeon.h"
#include "../../decomp/include/entity.h"
#include "../../decomp/include/map.h"
#include "../../decomp/include/menu-state.h"
#include "../../decomp/include/options.h"
#include "../../decomp/include/player.h"
#include "../../decomp/include/popup.h"

extern int GetMenuStateVal(int which);
extern int CheckDropItem(void);
extern int CanSave(void);
extern int SaveData(int slot);
extern void FormalMessage2(const char *text, int unused, int color);
extern int FrameDelay;
extern unsigned char NetProcessing;
extern int nEventFlag;
extern unsigned char SelectedShortCut;

void port_game_state(PortGameState *s) {
    memset(s, 0, sizeof *s);
    s->menu = GetMenuStateVal(0);
    s->speed = MyOption.record.gameSpeed;
    s->frameDelay = FrameDelay;
    s->blocked = NetProcessing != 0;
    s->popup = gPopup[0] != 0;
    s->fading = Xion.record.fade > 0; /* LoadMapFadeOut is running */
    s->ended = nEventFlag == 0;
    s->dungeon = MyDungeon.active != 0;
    s->loaded = s->menu == 2 || s->menu == 3 || s->menu == 7 || s->menu == 16;
    s->map = cumap.id;
    s->level = gEntity.entities[0].level;
}

/* The SAVE key's transaction (KeyGAMING case -10, decomp/module-10/set-wmap-current.c) without its refusal popups: an
   autosave that the original would refuse is skipped silently. Returns 1 when save<slot>.dat was written. */
int port_game_save(void) {
    if (GetMenuStateVal(0) != 2 || MyDungeon.active != 0 || CanSave() != 0) return 0;
    return SaveData(SelectedSaveSlot) == 1;
}

/* The game's own top-of-screen message (FormalMessage2, the "Saved" line); text is ASCII, which the
   game's EUC-KR text path draws unchanged. color: 2 is the SAVE message's color. */
void port_game_notice(const char *text, unsigned color) {
    static char copy[128];
    if (!text) return;
    strncpy(copy, text, sizeof copy - 1); /* the game keeps the pointer until the message expires */
    FormalMessage2(copy, 0, (int)color);
}
void port_game_message(const char *text) { port_game_notice(text, 2); }

/* Only the automatic call changes the distance gate in CheckDropItem. */
unsigned port_pickup_radius;
void port_game_try_pickup(unsigned range) {
    static unsigned calls, picked;
    static int trace = -1;
    if (trace < 0) trace = getenv("C2R_MODS_TRACE") != NULL;
    if (range > 2) return;
    port_pickup_radius = range == 1 ? 96 : range == 2 ? 160 : 0;
    calls++;
    if (CheckDropItem()) picked++;
    port_pickup_radius = 0;
    if (trace && (calls == 1 || calls % 25 == 0 || picked))
        fprintf(stderr, "mods trace: try_pickup call %u, picked %u\n", calls, picked), picked = 0;
}

/* KeyGAMING 35 (decomp/module-10/set-wmap-current.c) adds 100 to the hotbar page and the frame code (decomp/module-05/frame-go-entitys.c) counts it out in 9
   frames: 100 + page up to 108/109, then the page flips and it goes on from 110/111 to 116/117. RunShortCut reads
   past its table until then. With "hotbar_switch_animation" off, land on the page the count would end on. */
void port_game_hotbar(void) {
    if (SelectedShortCut < 100 || port_mods_filter_int("hotbar_switch_animation", 1, 0, NULL)) return;
    SelectedShortCut = (unsigned char)((SelectedShortCut < 110 ? SelectedShortCut ^ 1 : SelectedShortCut) & 1);
}

void port_game_drop_tick(int frame) {
    C2rTick tick = {(unsigned)frame};
    port_mods_event("drop_tick", &tick);
}

int port_game_book_choice(void) {
    return !port_mods_filter_int("strengthen_protection_default", 1, 0, NULL);
}
int port_game_instant(void) {
    return !port_mods_filter_int("strengthen_animation", 1, 0, NULL);
}
