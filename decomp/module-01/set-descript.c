#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif

#include "../include/file-state.h"
#include "../include/text.h"
#include "../include/language.h"
#include "../include/graphics-globals.h"

#include <stddef.h>

typedef struct {
    char *data;
    void *allocation;
    int size;
} DescriptionFile;

/* The fields setDescript fills; LoadDescript (exact) uses the same file/flag layout. */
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

#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
extern int atoi(const char *) __attribute__((pure));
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
extern int str_width(const void *input, int scale);
extern int str_len(char *, int), NextWord_width(char *, int);
extern void LoadSkill(int job, int sourceGroup, unsigned char group);
extern void LoadSkillIcon(int);
extern int DrawSimpleSkillDescrib(int, int, int, int, int, int);

/* A forced line break ("\r\n") marks the line length with this value. */
#define LINE_BREAK 10000

/* A UTF-8 continuation byte, 10xxxxxx. */
#define IS_UTF8_TRAIL(b) ((unsigned char)(b) >= 0x80 && (unsigned char)(b) < 0xc0)

/* setDescript 0x21364, 1696 bytes: load section `section` of Describ<resource> into Descript and
   count its wrapped lines for a box of the given width. */
void setDescript(int resource, int section, int x, int y, int width, int height, int lineHeight,
                 int kind, int outline, unsigned short *page, unsigned *position)
{
    DescriptionFile file;
    char line[152];
    intptr_t handle;
    unsigned start;
    int end;
    int i;
    int maxChars;
    int lines;
    unsigned short length;
    char *text;
    unsigned char c;

    if (resource > 11 || lineHeight == 0)
        return;
    if (position != 0)
        *position = 0;
    Descript.single = 0;
    Descript.border = 0;
    if (nLanguage == 0)
        sprintf(line, "Describ%d.dat", resource);
    else
        sprintf(line, "ko/Describ%d.txt", resource);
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
    text = file.data;
    start = -1;
    end = -1;
    for (i = 0; i < FileSize; i++) {
        if (text[i] == '/' && text[i + 1] == '/') {
            if (start != (unsigned)-1 && end == -1)
                end = i - 2;
            i += 2;
            memset(TEMPchar.text, 0, 255);
            memcpy(TEMPchar.text, text + i, 2);
            if (start != (unsigned)-1 && end != -1)
                Descript.next = atoi(TEMPchar.text) + 1;
            if (atoi(TEMPchar.text) == section) {
                while (text[i - 1] != '\r' && text[i] != '\n') {
                    if (text[i] == '/') {
                        if (text[i + 1] == 's')
                            Descript.single = 1;
                        else if (text[i + 1] == 'b')
                            Descript.border = 1;
                    }
                    i++;
                }
                start = i + 1;
            }
        }
    }
    if (Descript.next == 0)
        Descript.next = 1;
    if (end == -1)
        end = FileSize;
    Free(&Descript);
    Alloc(end - start + 1, &Descript);
    file.data = getDPtr(file.allocation);
    if (start == (unsigned)-1)
        start = 0;
    memset(Descript.file.data, 0, end - start + 1);
    memcpy(Descript.file.data, file.data + start, end - start);
    text = Descript.file.data;
    memset(line, 0, 150);
    if (nLanguage == 0 || nLanguage == 1) {
        length = 0;
        lines = 0;
        i = 0;
        while (i < str_len(text, 1)) {
            if (Descript.file.data[i] == '/' && Descript.file.data[i + 1] == 'l' && Descript.file.data[i + 2] == 's') {
                int skill = (Descript.file.data[i + 3] - '0') * 10 + (Descript.file.data[i + 4] - '0');
                LoadSkill(skill % 12, skill / 12 + 1, 4);
                LoadSkillIcon(4);
                lines += DrawSimpleSkillDescrib(0, 0, 0, -1, 15, 1);
                i += 7;
            } else if (text[i] == '\r' && text[i + 1] == '\n') {
                i += 2;
                length = LINE_BREAK;
            } else if ((unsigned char)text[i] > 160) {
                line[length++] = text[i++];
                line[length++] = text[i++];
            } else {
                line[length++] = text[i++];
            }
            if (length == LINE_BREAK ||
                (strlen(line) > maxChars &&
                 str_width(line, m_scale) + NextWord_width(text + i + 1, m_scale) >= width - m_scale * 16)) {
                if (text[i] == '\r' && text[i + 1] == '\n' && length != LINE_BREAK)
                    i += 2;
                length = 0;
                if (text[i] == ' ')
                    i++;
                lines++;
                memset(line, 0, 150);
            }
        }
    } else {
        length = 0;
        lines = 0;
        if (nLanguage == 2 || nLanguage == 3) {
            i = 0;
            while (i < str_len(text, 1)) {
                if (Descript.file.data[i] == '/' && Descript.file.data[i + 1] == 'l' &&
                    Descript.file.data[i + 2] == 's') {
                    int skill = (Descript.file.data[i + 3] - '0') * 10 + (Descript.file.data[i + 4] - '0');
                    LoadSkill(skill % 12, skill / 12 + 1, 4);
                    LoadSkillIcon(4);
                    lines += DrawSimpleSkillDescrib(0, 0, 0, -1, 15, 1);
                    i += 7;
                } else if (text[i] == '\r' && text[i + 1] == '\n') {
                    i += 2;
                    length = LINE_BREAK;
                } else {
                    c = text[i];
                    if (c & 0x80) {
                        if (c >= 0xc0 && c < 0xe0 && IS_UTF8_TRAIL(text[i + 1])) {
                            line[length++] = text[i++];
                            line[length++] = text[i++];
                        } else if (c >= 0xe0 && c < 0xf0 && IS_UTF8_TRAIL(text[i + 1]) &&
                                   IS_UTF8_TRAIL(text[i + 2])) {
                            line[length++] = text[i++];
                            line[length++] = text[i++];
                            line[length++] = text[i++];
                        } else if (c >= 0xf0 && c < 0xf8 && IS_UTF8_TRAIL(text[i + 1]) &&
                                   IS_UTF8_TRAIL(text[i + 2]) && IS_UTF8_TRAIL(text[i + 3])) {
                            line[length++] = text[i++];
                            line[length++] = text[i++];
                            line[length++] = text[i++];
                            line[length++] = text[i++];
                        } else {
                            line[length++] = text[i++];
                        }
                    } else {
                        line[length++] = text[i++];
                    }
                }
                if (length == LINE_BREAK ||
                    (strlen(line) > maxChars &&
                     str_width(line, m_scale) + NextWord_width(text + i + 1, m_scale) >= width - m_scale * 16)) {
                    if (text[i] == '\r' && text[i + 1] == '\n' && length != LINE_BREAK)
                        i += 2;
                    length = 0;
                    if (text[i] == ' ')
                        i++;
                    lines++;
                    memset(line, 0, 150);
                }
            }
        }
    }
    if (length != 0)
        lines++;
    Descript.lines = lines;
    Descript.height = height;
    Descript.x = x;
    Descript.y = y;
    Descript.kind = kind;
    Descript.outline = outline;
    Descript.width = width;
    Descript.page = page;
    Descript.position = position;
    Descript.lineHeight = lineHeight;
    Free(&file);
}
