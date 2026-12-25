#include "../include/port-integer.h"
#include "../include/png.h"
#include "../include/zlib-state.h"
#include "../include/quest.h"
#include "../include/player.h"
#include "../include/image.h"
/* Thumb leaves at ELF >= 0x70000. Callees stay extern so their BL
   relocations resolve against the original defined symbols. */


extern PartImage I_HairCut[6];
extern int GetTouchArea(int x, int y);
extern void KeyCharacterSelect(int);
extern void *png_malloc(void *, unsigned);
extern void *png_create_struct(int);
extern void png_info_init_3(void **, int);
extern void png_crc_read(void *, void *, unsigned);
extern int png_crc_error(void *);
extern void png_buffer_read_data(PngState *png, void *data, int length);
extern void IndexedImageFree(void *);




/* AddOptionVal 0x918f8, 40 bytes */
void AddOptionVal(int kind, int value, int *options, int multiplier) {
    if (kind == 0) return;
    if (kind == 20) value = 1;
    else kind -= kind < 6;
    options[kind] += value * multiplier;
}

/* FreeHairStyle 0x96dd0, 32 bytes */
void FreeHairStyle(void) {
    int i = 0;
    do {
        IndexedImageFree(&I_HairCut[i]);
        i++;
    } while (i != 6);
}

/* png_set_read_fn 0x7cff4, 40 bytes */
void png_set_read_fn(PngState *png, void *io_ptr, void *read_fn) {
    if (png == 0) return;
    png->ioContext = io_ptr;
    if (read_fn) png->readFunction = read_fn;
    else png->readFunction = (void *)png_buffer_read_data;
    if (png->writeFunction) png->writeFunction = 0;
}

/* png_create_info_struct 0x7d0ac, 30 bytes */
void *png_create_info_struct(void *png) {
    void *info;
    if (png == 0) return 0;
    info = png_create_struct(2);
    if (info) png_info_init_3(&info, sizeof(PngInfo));
    return info;
}



/* png_zalloc 0x7cfae, 42 bytes */
void *png_zalloc(PngState *png, unsigned items, unsigned size) {
    unsigned saved = png->flags;
    if (items > 0xffffffffu / size) return 0;
    void *block = png_malloc(png, items * size);
    png->flags = saved;
    return block;
}

/* HasDungeonBossQuest 0x7dd64, 56 bytes */
int HasDungeonBossQuest(void) {
    int i = 0;
    do {
        unsigned char *record = Quest.bytes + i;
        if (*(unsigned short *)(record + 12) != 0xffff && record[23] == 10) return 1;
        i += 0x210;
    } while (i != 0x1080);
    return 0;
}

/* IsEquipedpItem 0x93138, 56 bytes */
int IsEquipedpItem(unsigned char *item) {
    int i = 0;
    do {
        unsigned char *record = Xion.bytes + Xion.bytes[0x882e + i] * 0x114 + 0x30;
        if (item == record) return 1;
        i++;
    } while (i != 9);
    return 0;
}

/* inflateEnd 0x96e7a, 48 bytes */
int inflateEnd(struct ZStream *strm) {
    if (strm == 0 || strm->state == 0 || strm->zfree == 0) return -2;
    if (strm->state->window) strm->zfree(strm->opaque, strm->state->window);
    strm->zfree(strm->opaque, strm->state);
    strm->state = 0;
    return 0;
}

/* TouchCharacterSelect 0x84bf0, 28 bytes */
void TouchCharacterSelect(int x, int y) {
    int area = GetTouchArea(x, y);
    int key;
    if (area == 0) key = 3;
    else {
        if (area != 1) return;
        key = 4;
    }
    KeyCharacterSelect(-key);
}

/* getItemCostumKind 0x92494, 78 bytes */
int getItemCostumKind(int kind) {
    unsigned span = (unsigned)kind - 1u;
    if (span <= 11u) return 0;
    span -= 12u;
    if (span <= 3u) return 3;
    span -= 4u;
    if (span <= 3u) return 5;
    span -= 4u;
    if (span <= 3u) return 4;
    if (kind == 25) return 1;
    if (kind == 26) return 2;
    span -= 6u;
    if (span <= 2u) return 8;
    if (kind == 30) return 6;
    return kind == 31 ? 7 : -1;
}

/* inflateReset 0x98320, 72 bytes */
int inflateReset(struct ZStream *strm) {
    struct ZState *state;
    if (strm == 0 || strm->state == 0) return -2;
    state = strm->state;
    state->total = 0;
    strm->adler = 1;
    strm->total_out = 0;
    strm->total_in = 0;
    strm->msg = 0;
    state->dmax = 0x8000;
    state->mode = 0;
    state->last = 0;
    state->havedict = 0;
    state->head = 0;
    state->wsize = 0;
    state->whave = 0;
    state->write = 0;
    state->hold = 0;
    state->bits = 0;
    state->lencode = state->distcode = state->next = state->codes;
    return 0;
}

/* png_crc_finish 0x7d1a4, 52 bytes */
int png_crc_finish(PngState *png, unsigned skip) {
    unsigned chunk = png->inputBufferSize;
    while (skip > chunk) {
        png_crc_read(png, png->inputBuffer, png->inputBufferSize);
        skip -= chunk;
    }
    if (skip) png_crc_read(png, png->inputBuffer, skip);
    return png_crc_error(png) != 0;
}
