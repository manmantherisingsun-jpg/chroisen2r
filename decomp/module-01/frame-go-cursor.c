#include "../include/item-banks.h"
#include "../include/entity.h"
#include "../include/popup.h"
/* Leaves below . Callees and globals stay external. */



struct VmFns {
    void *fn[8];
};
extern struct VmFns **gvm;

extern unsigned short Cursor[3], CursorTarget[3];




extern void GetpItem(void *item, int mode), ClosePopup(void);

/* The vm functions receive the gvm slot itself, not the dereferenced table. */
typedef void (*VmGetEnvFn)(struct VmFns **vm, void **env, int version);
typedef void (*VmAttachFn)(struct VmFns **vm, void **env);

/* GetEnv 0x125c4, 52 bytes */
void *GetEnv(void) {
    /* The target leaves this slot uninitialized; zeroing it emits an extra store. */
    void *env;
    struct VmFns *fns = *gvm;
    ((VmGetEnvFn)fns->fn[6])(gvm, &env, 0x10004);
    if (!env) {
        fns = *gvm;
        ((VmAttachFn)fns->fn[4])(gvm, &env);
    }
    return env;
}

/* FrameGoCursor 0x170a8, 72 bytes */
void FrameGoCursor(void) {
    int offset = 0;
    int scale = 3;
    do {
        unsigned short *cursor = (unsigned short *)((char *)Cursor + offset);
        unsigned short current = *cursor;
        unsigned short target = *(unsigned short *)((char *)CursorTarget + offset);
        if (current != target) {
            int blended = ((int)current + scale * (int)target) >> 2;
            /* The cast keeps the original 32-bit (low - target) + 1 sum;
               without it GCC reassociates to low + (1 - target). */
            int diff = (int)(unsigned short)blended - target;
            if ((unsigned)diff + 1 > 2)
                *cursor = (unsigned short)blended;
            else
                *cursor = target;
        }
        offset += 2;
    } while (offset != 6);
}

/* KeyQuestPrizeAllItem 0x1bad0, 60 bytes */
void KeyQuestPrizeAllItem(int key) {
    int index = 0;
    if (key + 5) return;
    while (index < PopupState.records[0].second) {
        GetpItem(&SelectItem.records[index], 0);
        index++;
    }
    ClosePopup();
}

/* CallPopupDelay 0x15e6c, 76 bytes */
void CallPopupDelay(int kind, int first, int second, int delay) {
    int index = 0;
    unsigned char slot;
    do {
        slot = gPopup[index];
        if (slot == 0) goto found;
        index++;
    } while (index != 5);
    return;
found:
    gPopup[index] = (unsigned char)kind;
    PopupState.records[index].first = first;
    PopupState.records[index].second = second;
    PopupReadyFrame[index] = (unsigned char)delay;
    PopupFrame.value = slot;
}
