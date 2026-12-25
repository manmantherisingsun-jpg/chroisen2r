#ifdef C2R_PORT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif

#include "../include/png.h"
#include "../include/frame-buffer.h"
#include "../include/player.h"
#include "../include/graphics-globals.h"
/* PLT leaves, ELF >= 0x58000. Libc calls stay external symbols. */
#ifndef C2R_PORT
void abort(void) __attribute__((noreturn));
void *calloc(unsigned count, unsigned size);
void free(void *ptr);
void *malloc(unsigned size);
void *memcpy(void *dst, const void *src, unsigned size);
void *memset(void *dst, int value, unsigned size);
unsigned strlen(const char *text);
long ftell(void *file);
int fclose(void *file);
int fseek(void *file, long offset, int whence);
unsigned fread(void *dst, unsigned size, unsigned count, void *file);
unsigned fwrite(const void *src, unsigned size, unsigned count, void *file);
#endif

/* png_memcpy_check 0x7d2d6, 14 bytes */
void png_memcpy_check(void *png, void *dst, const void *src, unsigned size) {
    (void)png;
    memcpy(dst, src, size);
}

/* png_memset_check 0x7d2e4, 14 bytes */
void png_memset_check(void *png, void *dst, int value, unsigned size) {
    (void)png;
    memset(dst, value, size);
}

/* InitNewGame 0x919b0, 28 bytes */
void InitNewGame(void) { memset(Xion.bytes, 0, 0x8844); }

/* TelNumCheck 0x63fa4, 36 bytes */
int TelNumCheck(signed char *text) {
    int ok = 0;
    int index = 0;
    if (strlen((char *)text) > 9 && text[index] == '0') {
        index = 1;
        ok = text[index] == '1';
    }
    return ok;
}



/* png_buffer_read_data 0x7cf40, 26 bytes */
void png_buffer_read_data(PngState *png, void *data, int length) {
    if (png == 0) return;
    memcpy(data, png->cursor, (unsigned)length);
    png->cursor += length;
}
