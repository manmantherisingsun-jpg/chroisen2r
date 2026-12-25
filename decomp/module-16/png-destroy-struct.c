#include "../include/particle.h"
#include "../include/png.h"
#include "../include/popup.h"
/* Small Thumb leaves at ELF >= 0x70000. Guest prototypes are for the
   ARM byte comparison; callees that this file also defines live in
   decomp/module-18/png-get-uint-31.c so their calls stay external. */

struct FrameBuffer8 {
    int a;
    int b;
};



extern void MC_knlFree(void *);
extern void *MC_knlAlloc(unsigned);
extern int WINEconnect(void);
extern int WINEclose(void);
extern void getResource(void);
extern void WINEVibrate(void);
extern void WINEPlaySound(void);
extern int SetTimer(int);
extern int WINEsendmsg(void *, int);
extern int getResourceSize(int);
extern void QuestValCheck_GetItemTotal(void);
extern void NPChasCompletingQuest(void);
extern void NPChasRequestQuest(void);
extern int MC_knlGetTotalMemory(void);
extern int MC_knlGetFreeMemory(void);
extern int inflateInit2_(void *, int, const char *, int);
extern int IsCompleteSubQuest(int);
extern unsigned crc32(unsigned, const void *, unsigned);
extern void ClosePopup(void);
extern void Free(void *);
extern unsigned char NewSubQuestPopupStr[];

extern void KeyBossAlert(int);
extern int GetMenuStateVal2(int);
extern int GetMenuStateVal(int);
extern void SetMenuStateVal(int, int);
extern void KeyEnemyTownTeleport(int);
extern void KeyDungeonTelePort(int);
extern void KeyHairStyle(int);

extern unsigned char atteff[];
extern void KeyExtreamSkillSelect2(int);

/* png_destroy_struct 0x7cf86, 12 bytes */
void png_destroy_struct(void *png) {
    if (png) MC_knlFree(png);
}

/* png_set_error_fn 0x7cf92, 12 bytes */
void png_set_error_fn(PngState *png, void *error_ptr, void *error_fn, void *warning_fn) {
    if (png) {
        png->errorContext = error_ptr;
        png->errorFunction = error_fn;
        png->warningFunction = warning_fn;
    }
}

/* png_read_data 0x7d0ea, 12 bytes */
void png_read_data(PngState *png, void *data, int length) {
    if (png->read) png->read(png, data, length);
}

/* png_malloc 0x7cf9e, 16 bytes */
void *png_malloc(void *png, unsigned size) {
    if (png == 0 || size == 0) return 0;
    return MC_knlAlloc(size);
}

/* png_free 0x7cfd8, 18 bytes */
void png_free(void *png, void *ptr) {
    if (png != 0 && ptr != 0) MC_knlFree(ptr);
}

/* Operand order is the one GCC -Os keeps in r2 then r1. The product is the
   same either way around. */
/* zcalloc 0x96e64, 12 bytes */
void *zcalloc(void *opaque, unsigned size, unsigned items) {
    (void)opaque;
    return MC_knlAlloc(size * items);
}

/* zcfree 0x96e70, 10 bytes */
void zcfree(void *opaque, void *ptr) {
    (void)opaque;
    MC_knlFree(ptr);
}

/* png_get_uint_32 0x7d0ca, 22 bytes */
unsigned png_get_uint_32(unsigned char *buffer) {
    unsigned value = ((unsigned)buffer[0] << 24) + ((unsigned)buffer[1] << 16) + buffer[3];
    return value + ((unsigned)buffer[2] << 8);
}

/* CheckQuest 0x7fa18, 16 bytes */
void CheckQuest(void) {
    QuestValCheck_GetItemTotal();
    NPChasCompletingQuest();
    NPChasRequestQuest();
}

/* inflateInit_ 0x98400, 16 bytes */
int inflateInit_(void *stream, const char *version, int stream_size) {
    return inflateInit2_(stream, 15, version, stream_size);
}

/* png_reset_crc 0x7d0f6, 20 bytes */
void png_reset_crc(PngState *png) { png->crc = crc32(0, 0, 0); }

/* IsCompletePrecedeQuest 0x7e9f0, 24 bytes */
int IsCompletePrecedeQuest(int id) {
    int result = 1;
    if (id != 10000) result = IsCompleteSubQuest(id);
    return result;
}

/* KeyNewSubQuestPopup 0x80a20, 28 bytes */
void KeyNewSubQuestPopup(int key) {
    if (key == -5) {
        ClosePopup();
        Free(NewSubQuestPopupStr);
    }
}

/* TouchNewSubQuestPopup 0x80a3c, 28 bytes */
void TouchNewSubQuestPopup(int area) {
    if (area == 0) {
        ClosePopup();
        Free(NewSubQuestPopupStr);
    }
}

/* TouchBossAlert 0x7dd44, 32 bytes */
void TouchBossAlert(int area) {
    if (area == PopupState.values[0])
        KeyBossAlert(-5);
    else
        PopupState.values[0] = area;
}

/* OperateAttackecEffect 0x9381c, 36 bytes */
void OperateAttackecEffect(void) {
    int offset = 0;
    do {
        unsigned char *entry = atteff + offset;
        if (entry[4]) entry[4] = (unsigned char)(entry[4] - 1);
        offset += 6;
    } while (offset != 60);
}

/* TouchExtreamSkillSelect2 0x969ec, 36 bytes */
void TouchExtreamSkillSelect2(unsigned area) {
    if (area <= 1) KeyExtreamSkillSelect2(area == (unsigned)PopupState.values[0] ? -5 : -3);
}

/* TouchEnemyTownTelePort 0x71128, 34 bytes */
void TouchEnemyTownTelePort(int area) {
    if ((unsigned)area <= 5) {
        SetMenuStateVal(area + 2 * GetMenuStateVal2(2), 2);
        KeyEnemyTownTeleport(-5);
    }
}

/* TouchDungeonTelePort 0x712c8, 34 bytes */
void TouchDungeonTelePort(int area) {
    if ((unsigned)area <= 5) {
        SetMenuStateVal(area + 2 * GetMenuStateVal2(2), 2);
        KeyDungeonTelePort(-5);
    }
}

/* TouchHairStyle 0x96d6c, 34 bytes */
void TouchHairStyle(int area) {
    if (area == GetMenuStateVal(2))
        KeyHairStyle(-5);
    else
        SetMenuStateVal(area, 2);
}
