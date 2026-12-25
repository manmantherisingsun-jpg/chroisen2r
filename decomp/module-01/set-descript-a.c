#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/primitive.h"
#include "../include/file-state.h"
#include "../include/language.h"
#include "../include/graphics-globals.h"

#include <stddef.h>

typedef struct {
    char *data;
    void *allocation;
    int size;
} DescriptionFile;

/* Same local record as setDescript (decomp/module-01/set-descript.c): description-state.h
   declares lineHeight as a halfword, but both setters store one byte at +0x1c. */
typedef struct {
    DescriptionFile file;
    unsigned short unk_c;
    unsigned short lines;
    int x;
    int y;
    short width;
    unsigned short height;
    unsigned char lineHeight;
    unsigned char unk_1d[3];
    unsigned short *page;
    unsigned *position;
    unsigned char kind;
    unsigned char outline;
    unsigned char unk_2a[2];
    unsigned char single;
    unsigned char next;
    unsigned char border;
} DescriptionRecord;
#ifndef C2R_PORT
_Static_assert(offsetof(DescriptionRecord, lines) == 14, "description line count");
_Static_assert(offsetof(DescriptionRecord, lineHeight) == 28, "description line height");
_Static_assert(offsetof(DescriptionRecord, position) == 36, "description scroll owner");
_Static_assert(offsetof(DescriptionRecord, single) == 44, "description mode offset");
_Static_assert(offsetof(DescriptionRecord, border) == 46, "description border offset");
#endif
extern DescriptionRecord Descript;

extern int nAgreeScrollLine[400];       /* 0x4c1f40: first text position of each row */

#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
#endif
extern intptr_t MC_fsOpen(const char *, int, int);
extern int IsCorrectFilePointer(intptr_t );
extern void MC_fsClose(intptr_t ), MC_fsRead();
extern int MC_fsSeek(intptr_t , int, int);
extern _Bool FileOpen(const char *path, int mode);
extern void FileClose(void), Alloc(unsigned, void *), Free(void *);
extern int FileRead();
extern char *getDPtr(void *);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned), *memset(void *, int, unsigned);
extern size_t strlen(const char *);
#endif
extern int str_len(char *, int), str_widthA(char *, int, int), NextWord_width(char *, int);

/* A forced line break ("\r\n") marks the line length with this value. */
#define LINE_BREAK 10000

/* A UTF-8 continuation byte, 10xxxxxx. */
#define IS_UTF8_TRAIL(b) ((unsigned char)(b) >= 0x80 && (unsigned char)(b) < 0xc0)

/* setDescriptA 0x21a04, 1144 bytes: load Describ<resource> whole into Descript
   and record where each wrapped row starts (nAgreeScrollLine). */
void setDescriptA(int resource, int section, int x, int y, int width, int height, int lineHeight,
                  int kind, int outline, unsigned short *page, unsigned *position)
{
    DescriptionFile file;
    char line[200];
    char glyph[200];
    char candidate[400];
    intptr_t handle;
    int maxChars;
    int size;
    char *text;
    int length;
    int i;
    int lines;
    unsigned short used;
    int bytes;
    unsigned char c;

    if (resource > 10 || lineHeight == 0)
        return;
    if (position != 0)
        *position = 0;
    Descript.single = 0;
    Descript.border = 0;
    if (nLanguage == 0)
        sprintf(line, "Describ%d.dat", resource);
    else
        sprintf(line, "/ko/Describ%d.txt", resource);
    handle = MC_fsOpen(line, 1, 1);
    if (!IsCorrectFilePointer(handle)) {
        if (nLanguage == 0)
            sprintf(line, "data/Describ%d.dat", resource);
        else if (nLanguage == 1)
            sprintf(line, "data/ko/Describ%d.txt", resource);
        else if (nLanguage == 2)
            sprintf(line, "data/jp/Describ%d.txt", resource);
        else if (nLanguage == 4)
            sprintf(line, "data/ch1/Describ%d.txt", resource);
        else if (nLanguage == 5)
            sprintf(line, "data/ch2/Describ%d.txt", resource);
        else if (nLanguage == 3)
            sprintf(line, "data/tha/Describ%d.txt", resource);
        MC_fsClose(handle);
        FileOpen(line, 1);
        Alloc(FileSize, &file);
        FileRead(file.data, FileSize);
        FileClose();
    } else {
        MC_fsSeek(handle, 0, 2);
        FileSize = 255;
        Alloc(255, &file);
        MC_fsSeek(handle, 0, 0);
        MC_fsRead(handle, file.data, FileSize);
        MC_fsClose(handle);
    }
    if (nLanguage == 0)
        maxChars = (width - m_scale * 16) / 12;
    else if (nLanguage == 1)
        maxChars = (width - m_scale * 16) / 24 * 2;
    else {
        maxChars = 0;
        if (nLanguage >= 2 && nLanguage <= 5)
            maxChars = (width - m_scale * 16) / 24 * 3;
    }
    file.data = getDPtr(file.allocation);
    if (Descript.next == 0)
        Descript.next = 1;
    size = FileSize;
    Free(&Descript);
    Alloc(size + 1, &Descript);
    file.data = getDPtr(file.allocation);
    memset(Descript.file.data, 0, size + 1);
    memcpy(Descript.file.data, file.data, size);
    text = Descript.file.data;
    memset(line, 0, 200);
    memset(glyph, 0, 200);
    Descript.file.data = getDPtr(Descript.file.allocation);
    length = str_len(text, 1);
    used = 0;
    lines = 0;
    i = 0;
    while (i < length) {
        memset(glyph, 0, 200);
        c = text[i];
        if (c == '\r' && text[i + 1] == '\n') {
            i += 2;
            bytes = 0;
            used = LINE_BREAK;
        } else if (nLanguage == 0 || nLanguage == 1) {
            glyph[0] = c;
            if (c > 160) {
                glyph[1] = text[i + 1];
                i += 2;
                bytes = 2;
            } else {
                i++;
                bytes = 1;
            }
        } else {
            bytes = 0;
            if (nLanguage == 2 || nLanguage == 3) {
                if (c < 0x80) {
                    glyph[0] = text[i++];
                    bytes = 1;
                } else if (c >= 0xc0 && c < 0xe0 && IS_UTF8_TRAIL(text[i + 1])) {
                    glyph[0] = text[i++];
                    glyph[1] = text[i++];
                    bytes = 2;
                } else if (c >= 0xe0 && c < 0xf0 && IS_UTF8_TRAIL(text[i + 1]) &&
                           IS_UTF8_TRAIL(text[i + 2])) {
                    glyph[0] = text[i++];
                    glyph[1] = text[i++];
                    glyph[2] = text[i++];
                    bytes = 3;
                } else if (c >= 0xf0 && c < 0xf8 && IS_UTF8_TRAIL(text[i + 1]) &&
                           IS_UTF8_TRAIL(text[i + 2]) && IS_UTF8_TRAIL(text[i + 3])) {
                    glyph[0] = text[i++];
                    glyph[1] = text[i++];
                    glyph[2] = text[i++];
                    glyph[3] = text[i++];
                    bytes = 4;
                } else {
                    glyph[0] = text[i++];
                    bytes = 1;
                }
            }
        }
        sprintf(candidate, "%s%s", line, glyph);
        if (used == LINE_BREAK ||
            (strlen(candidate) > maxChars &&
             str_widthA(candidate, 1, 1) + NextWord_width(text + i + 1, 1) >= width - 16)) {
            if (text[i] == '\r' && text[i + 1] == '\n' && used != LINE_BREAK)
                i += 2;
            if (glyph[0] == ' ' && i != 0)
                bytes = 0;
            lines++;
            nAgreeScrollLine[lines] = i;
            used = 0;
            memset(line, 0, 200);
        }
        memcpy(line + used, glyph, bytes);
        used += bytes;
    }
    if (used != 0)
        lines++;
    Descript.lines = lines;
    Descript.x = x;
    Descript.y = y;
    Descript.width = width;
    Descript.height = height;
    Descript.page = page;
    Descript.position = position;
    Descript.lineHeight = lineHeight;
    Descript.kind = kind;
    Descript.outline = outline;
    Free(&file);
}
