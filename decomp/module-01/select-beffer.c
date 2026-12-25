#include "../include/world-tags.h"
#include "../include/frame-buffer.h"
#include "../include/event.h"
#include "../include/geometry.h"
#include "../include/runtime-globals.h"
/* Original small global/call leaves.
   Guest declarations are for ARM byte comparison, not host interfaces. */
extern int tempsaveditemcount;



extern long long MC_knlCurrentTime(void);
extern void SetTag(unsigned char *bits, int bit, unsigned value);
extern unsigned GetTag(const unsigned char *bits, int bit);
extern int GetScreenSizeX(void), GetScreenSizeY(void), GetGold(void);
/* SelectBeffer 0x20a48, 16 bytes */
void SelectBeffer(void *buffer) { SelectedSceenberffer.pointer = buffer; }
/* GetTempSavedItemCount 0x5017c, 16 bytes */
int GetTempSavedItemCount(void) { return tempsaveditemcount; }
/* InitWINE_RAND 0x16158, 32 bytes */
void InitWINE_RAND(int seed) { Next_Seed = MC_knlCurrentTime() + seed; }
/* SetDungeonTetleportTag 0x23090, 28 bytes */
void SetDungeonTetleportTag(int id) {
    unsigned char *tag = DungeonTelePortTag;
    if (id <= 12) {
        SetTag(tag, id, 1);
        return;
    }
    SetTag(tag, 13, 1);
}
/* GetDungeonTetleportTag 0x230ac, 28 bytes */
unsigned GetDungeonTetleportTag(int id) {
    unsigned char *tag = DungeonTelePortTag;
    if (id <= 12) return GetTag(tag, id);
    return GetTag(tag, 13);
}
/* GetEventDialogWidth 0x42168, 28 bytes */
int GetEventDialogWidth(int kind) { return kind == 1 ? ScreenSize.values[0] : GetScreenSizeX(); }
/* GetEventDialogPosY 0x42184, 24 bytes */
int GetEventDialogPosY(void) { return GetScreenSizeY() - DESet.record.dialogHeight; }
/* GetSendMaxGold 0x64100, 24 bytes */
int GetSendMaxGold(void) { return GetGold() > 100000 ? 100000 : GetGold(); }
