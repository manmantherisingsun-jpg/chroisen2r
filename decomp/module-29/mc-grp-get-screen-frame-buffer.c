#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#endif

/* Not here: MC_grpFillRect (its unit flag
   -fno-tree-reassoc) and MC_fsOpen (defined returning int, while its in-object caller _Z12MC_fsIsExistPal and
   every MC_fs sibling use a void * handle; the void * spelling changes its bytes). */
#include "../include/frame-buffer.h"
#include "../include/graphics-globals.h"
#include "../include/particle.h"
#include "../include/png.h"
#include "../include/popup.h"
#include "../include/player.h"
#include "../include/quest.h"
#include "../include/map.h"

#ifndef C2R_PORT
extern int strcmp(const char *, const char *);
#endif
extern void WINEGetPhoneNumber(void *, int), WINEGetPhoneModel(void *, int);
/* Screen buffer, gold send, and the millisecond clock. Separate from the
   alloc wrappers so those calls stay external. */
#ifndef C2R_PORT
void *malloc(unsigned size);
void *memcpy(void *dst, const void *src, unsigned size);
long clock(void);
long time(long *unused);
#endif
extern unsigned char gNetData[];
extern char chTargetUserID[];
extern char chSendGold[];
extern void NetRequest(int kind, int a, int b);

/* MC_grpGetScreenFrameBuffer 0x98474, 96 bytes */
FrameBuffer *MC_grpGetScreenFrameBuffer(void) {
    FrameBuffer *buffer;
    if (pt_screenbuffer.pointer == 0)
        pt_screenbuffer.pointer = malloc((unsigned)m_ScreenBufferHeight * (unsigned)m_ScreenBufferWidth << 1);
    buffer = malloc(sizeof *buffer);
    buffer->width = m_ScreenBufferWidth;
    st_ScreenGrpFrameBuffer = buffer;
    buffer->pixels = pt_screenbuffer.pointer;
    buffer->height = m_ScreenBufferHeight;
    buffer->clipX = 0;
    buffer->clipY = 0;
    return buffer;
}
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
extern void getResource(const char *name, void *output, unsigned size);
extern void WINEVibrate(void);
extern void WINEPlaySound(const char *name, int a, int b);
extern int SetTimer(int);
extern int WINEsendmsg(void *, int);
extern int getResourceSize(const char *);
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

/* MC_grpInitContext 0x984d4, 6 bytes */
void MC_grpInitContext(int *context) { context[8] = 255; }
/* PLT leaves, ELF >= 0x58000. Libc calls stay external symbols. */
#ifndef C2R_PORT
void abort(void) __attribute__((noreturn));
void *calloc(unsigned count, unsigned size);
void free(void *ptr);
void *memset(void *dst, int value, unsigned size);
unsigned strlen(const char *text);
long ftell(void *file);
int fclose(void *file);
int fseek(void *file, long offset, int whence);
unsigned fread(void *dst, unsigned size, unsigned count, void *file);
unsigned fwrite(const void *src, unsigned size, unsigned count, void *file);
#endif

/* MC_grpCreateOffScreenFrameBuffer 0x984dc, 64 bytes */
FrameBuffer *MC_grpCreateOffScreenFrameBuffer(int width, int height) {
    FrameBuffer *buffer = malloc(sizeof *buffer);
    unsigned count = (unsigned)width * (unsigned)height;
    buffer->width = m_ScreenBufferWidth;
    buffer->height = m_ScreenBufferHeight;
    buffer->clipX = 0;
    buffer->clipY = 0;
    buffer->pixels = malloc(count << 1);
    return buffer;
}

/* MC_grpGetDisplayInfo 0x9851c, 6 bytes */
void MC_grpGetDisplayInfo(int unused, int *info) { *info = 16; }
/* Thumb leaves at ELF >= 0x70000. Callees stay extern so their BL
   relocations resolve against the original defined symbols. */


extern unsigned char I_HairCut[];
extern int GetTouchArea(int x, int y);
extern void KeyCharacterSelect(int);
extern void *png_malloc(void *, unsigned);
extern void *png_create_struct(int);
extern void png_info_init_3(void **, int);
extern void png_crc_read(void *, void *, unsigned);
extern int png_crc_error(void *);
extern void png_buffer_read_data(PngState *png, void *data, int length);
extern void IndexedImageFree(void *);
struct ZState {
    char unk_0000[52];
    void *window;
};
struct ZStream {
    char unk_0000[28];
    struct ZState *state;
    void *zalloc;
    void (*zfree)(void *, void *);
    void *opaque;
};

/* MC_grpSetContext 0x98522, 40 bytes */
void MC_grpSetContext(int *ctx, int key, int *value) {
    if (key == 4) ctx[8] = (intptr_t)value;
    else if (key == 1) ctx[5] = (intptr_t)value;
    else if (key == 0) {
        ctx[1] = value[0];
        ctx[2] = value[1];
        ctx[3] = value[2];
        ctx[4] = value[3];
    }
}

/* MC_knlDefTimer 0x9854a, 2 bytes */
void MC_knlDefTimer(void *timer, void (*callback)(void *)) {}

/* MC_knlSetTimer 0x9854c, 12 bytes */
int MC_knlSetTimer(int id, int zero, long long interval, int extra) {
    SetTimer((int)interval);
    return 0;
}

/* MC_grpCopyFrameBuffer 0x98558, 22 bytes */
void MC_grpCopyFrameBuffer(FrameBuffer *dst, int x, int y, int width, int height,
                           FrameBuffer *src, int srcX, int srcY, GraphicContext *context) {
    unsigned count = (unsigned)width;
    (void)x;
    (void)y;
    count *= (unsigned)height;
    count <<= 1;
    memcpy(dst->pixels, src->pixels, count);
}

/* MC_grpFlushLcd 0x98570, 32 bytes */
void MC_grpFlushLcd(int context, FrameBuffer *src, int x, int y, int width, int height) {
    unsigned wide = (unsigned)width;
    unsigned high = (unsigned)height;
    void *screen = pt_screenbuffer.pointer;
    (void)context;
    (void)x;
    (void)y;
    memcpy(screen, src->pixels, high * wide << 1);
}

/* MC_knlGetResourceID 0x98590, 18 bytes */
int MC_knlGetResourceID(const char *id, int *out) {
    int size = getResourceSize(id);
    *out = size;
    return size ? 0 : -1;
}

/* MC_knlGetResourceID_test 0x985a2, 18 bytes */
int MC_knlGetResourceID_test(const char *id, int *out) {
    int size = getResourceSize(id);
    *out = size;
    return size ? 0 : -1;
}

/* MC_knlAlloc 0x985b4, 12 bytes */
void *MC_knlAlloc(unsigned size) { return calloc(1, size); }

/* MC_knlCalloc 0x985c0, 12 bytes */
void *MC_knlCalloc(unsigned size) { return calloc(1, size); }

/* MC_knlFree 0x985cc, 8 bytes */
void MC_knlFree(void *block) { free(block); }

/* MC_knlGetResource 0x985d4, 10 bytes */
int MC_knlGetResource(const char *name, void *output, unsigned size) {
    getResource(name, output, size);
    return 0;
}
/* Math and framebuffer leaves called by platform and drawing helpers.
 * WINE_ATAN 0x8fe6c, MC_grpGetPixelFromRGB 0x985de,
 * MC_grpGetImageProperty 0x985fe. */
extern int WINE_TAN(int);

/* MC_grpGetPixelFromRGB 0x985de, 32 bytes */
unsigned MC_grpGetPixelFromRGB(int red, int green, int blue) {
    if (green > 255) green = 255;
    green <<= 8;
    if (blue > 255) blue = 255;
    unsigned pixel = green | blue;
    if (red > 255) red = 255;
    return (red << 16) | pixel;
}

/* MC_grpGetImageProperty 0x985fe, 24 bytes */
unsigned MC_grpGetImageProperty(unsigned *image, int property) {
    /* Preserve the original stack reload in only the second property arm. */
    unsigned * volatile saved = image;
    if (property == 4) {
        return image[0];
    }
    if (property == 5) {
        return saved[1];
    }
    return 0;
}

/* MC_grpGetImageFrameBuffer 0x98616, 6 bytes */
void MC_grpGetImageFrameBuffer(struct FrameBuffer8 buffer) { (void)buffer; }

/* MC_knlGetFreeMemory 0x98758, 4 bytes */
int MC_knlGetFreeMemory(void) { return 0; }

/* MC_knlGetTotalMemory 0x9875c, 4 bytes */
int MC_knlGetTotalMemory(void) { return 0; }

/* MC_mdaSetMuteState 0x98760, 4 bytes */
int MC_mdaSetMuteState(int kind, int mute) { return 0; }

/* MC_knlCurrentTime 0x98768, 64 bytes */
long long MC_knlCurrentTime(void) {
    long ticks = clock();
    long now = time(0);
    return (long long)now * 1000 + ticks % 1000;
}

/* MC_grpDestroyOffScreenFrameBuffer 0x987a8, 2 bytes */
void MC_grpDestroyOffScreenFrameBuffer(FrameBuffer *buffer) {}

/* MC_fsWrite 0x987aa, 28 bytes */
unsigned MC_fsWrite(intptr_t file, const void *src, unsigned size) {
    if ((uintptr_t)file + 1 <= 1) return 0u - 1u;
    return fwrite(src, size, 1, (void *)file);
}

/* _Z14MC_fsAvailablev 0x987c8, 8 bytes */
int _Z14MC_fsAvailablev(void) { return 10000000; }

/* _Z9MC_fsListPaS_ll 0x987d0, 4 bytes */
int _Z9MC_fsListPaS_ll(void) { return 0; }

/* MC_fsRead 0x98870, 26 bytes */
unsigned MC_fsRead(intptr_t file, void *dst, unsigned size) {
    if ((uintptr_t)file + 1 <= 1) return 0;
    return fread(dst, size, 1, (void *)file);
}
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
extern int sprintf(char *, const char *, ...);
#endif
extern const char *getDocumentFolder(void);
#ifndef C2R_PORT
extern void *fopen(const char *, const char *);
#endif
#ifdef C2R_PORT
extern int remove(const char *);
#else
extern int remove(const char *), puts(const char *);
#endif
extern int WINE_COS(int), WINE_SIN(int);
extern int IsMovable(unsigned char *map, int x, int y);

/* MC_fsRemove 0x9888c, 104 bytes */
int MC_fsRemove(const char *name) {
    char path[1024];
    memset(path, 0, sizeof path);
    sprintf(path, "%s/%s", getDocumentFolder(), name);
    puts(path);
    return remove(path);
}

/* _Z10MC_fsMkDirPal 0x988f4, 4 bytes */
int _Z10MC_fsMkDirPal(void) { return 0; }

/* MC_fsTell 0x988f8, 16 bytes */
int MC_fsTell(intptr_t file) {
    if ((uintptr_t)file + 1 > 1) ftell((void *)file);
    return 0;
}

/* MC_fsClose 0x98908, 16 bytes */
int MC_fsClose(intptr_t file) {
    if ((uintptr_t)file + 1 > 1) fclose((void *)file);
    return 0;
}
#ifndef C2R_PORT
char *strcpy(char *dst, const char *src);
#endif
extern intptr_t MC_fsOpen(char *path, int mode, int extra);
extern int MC_fsClose(intptr_t file);

/* _Z12MC_fsIsExistPal 0x98918, 80 bytes */
int _Z12MC_fsIsExistPal(const char *path) {
    char buf[256];
    intptr_t file;
    memset(buf, 0, 256);
    strcpy(buf, path);
    file = MC_fsOpen(buf, 1, 1);
    if (file != -1) {
        MC_fsClose(file);
        return 1;
    }
    return -1;
}

/* MC_fsSeek 0x98968, 18 bytes */
int MC_fsSeek(intptr_t file, long offset, int whence) {
    if ((uintptr_t)file + 1 <= 1) return 0;
    return fseek((void *)file, offset, whence);
}

/* MC_mdaVibrator 0x9897a, 10 bytes */
int MC_mdaVibrator(int duration, int enable) {
    WINEVibrate();
    return 0;
}

/* MC_miscBackLight 0x98984, 4 bytes */
int MC_miscBackLight(int a, int b, int c, int d) { return 0; }

/* MC_knlExit 0x98988, 2 bytes */
void MC_knlExit(void) {}
/* The Java reference has no exported name; relocate it through the BSS boundary. */
extern void *javaObject __attribute__((visibility("hidden")));
__asm__(".set javaObject, __bss_start + 4");
typedef struct JavaEnv { void **functions; }
 JavaEnv;
extern JavaEnv *GetEnv(void);
typedef void *(*GetClass)(JavaEnv *, void *);
typedef void *(*GetMethod)(JavaEnv *, void *, const char *, const char *);
typedef void (*CallVoid)(JavaEnv *, void *, void *, ...);
typedef int (*CallInt)(JavaEnv *, void *, void *, ...);
typedef void *(*CallObject)(JavaEnv *, void *, void *, ...);
typedef void (*DeleteRef)(JavaEnv *, void *);
typedef void *(*NewString)(JavaEnv *, const char *);
typedef void *(*NewArray)(JavaEnv *, int);
typedef void (*SetArray)(JavaEnv *, void *, int, int, const void *);
typedef void *(*GetBytes)(JavaEnv *, void *, unsigned char *);
typedef void (*ReleaseBytes)(JavaEnv *, void *, void *, int);
typedef int (*ArrayLength)(JavaEnv *, void *);
extern int __android_log_print(int, const char *, const char *, ...);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
extern unsigned strlen(const char *);
#endif
#define CLASS_ID(method, signature) \
    void *klass = ((GetClass)env->functions[31])(env, javaObject); \
    void *id = ((GetMethod)env->functions[33])(env, klass, method, signature)
#define DROP(ref) ((DeleteRef)env->functions[23])(env, ref)
#define VOID_CALL(...) ((CallVoid)env->functions[61])(env, javaObject, id, __VA_ARGS__)

/* OEMC_knlExecuteEx 0x9898a, 8 bytes */
int OEMC_knlExecuteEx(int kind, int command, ...) { return 0; }

/* OEMC_grpChangeDisplaySettings 0x98992, 4 bytes */
int OEMC_grpChangeDisplaySettings(void) { return 0; }

/* OEMC_grpSupportDisplayModes 0x98996, 4 bytes */
int OEMC_grpSupportDisplayModes(void) { return 0; }

/* MC_knlGetSystemProperty 0x9899c, 64 bytes */
int MC_knlGetSystemProperty(const char *name, void *output, int size) {
    if (!strcmp(name, "PHONENUMBER")) {
        WINEGetPhoneNumber(output, size);
    } else if (!strcmp(name, "PHONEMODEL")) {
        WINEGetPhoneModel(output, size);
    }
    return 0;
}

/* MC_mdaClipCreate 0x989dc, 4 bytes */
int MC_mdaClipCreate(void) { return 0; }

/* MC_mdaClipPutData 0x989e0, 4 bytes */
int MC_mdaClipPutData(void) { return 0; }

/* MC_mdaClipSetVolume 0x989e4, 4 bytes */
int MC_mdaClipSetVolume(void) { return 0; }

/* MC_mdaPlay 0x989e8, 10 bytes */
int MC_mdaPlay(char *name, int loop, int extra) {
    WINEPlaySound(name, loop, extra);
    return 0;
}

/* MC_mdaStop 0x989f2, 4 bytes */
int MC_mdaStop(int clip) { return 0; }

/* MC_netConnect 0x989f6, 8 bytes */
int MC_netConnect(int (*callback)(int, int, int), int extra) { return WINEconnect(); }

/* MC_netClose 0x989fe, 8 bytes */
int MC_netClose(void) { return WINEclose(); }

/* MC_netSocketClose 0x98a06, 4 bytes */
int MC_netSocketClose(int fd) { return 0; }

/* MC_netSocketConnect 0x98a0a, 4 bytes */
int MC_netSocketConnect(int fd, int address, int port, int (*callback)(int, int, int), int extra) { return 0; }

/* MC_utilHtons 0x98a0e, 4 bytes */
int MC_utilHtons(int value) { return 0; }

/* MC_utilInetAddrInt 0x98a12, 4 bytes */
int MC_utilInetAddrInt(const char *address) { return 0; }

/* MC_netSocket 0x98a16, 4 bytes */
int MC_netSocket(int domain, int type) { return 0; }

/* MC_netSocketWrite 0x98a1a, 12 bytes */
int MC_netSocketWrite(int unused, void *buffer, int length) { return WINEsendmsg(buffer, length); }

/* MC_netSocketRead 0x98a26, 4 bytes */
int MC_netSocketRead(int fd, unsigned char *buffer, int size) { return 0; }

/* WINE_printf 0x98a2a, 2 bytes */
void WINE_printf(void) {}
