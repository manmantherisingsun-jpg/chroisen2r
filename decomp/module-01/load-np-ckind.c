#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/npc-kind.h"
#include "../include/file.h"
#include "../include/text.h"
#include "../include/language.h"
#include "../include/allocation-pointer-api.h"
/* LoadNPCkind 0x22aa8, 768 bytes: world setup allocates and loads the NPC records
 * and their localized names. */
#include <stddef.h>

extern int FileOpen(const char *, int), GetTagUint(void *, int);
extern void FileClose(void), SetTagUint(void *, int, int);
extern void *MC_knlAlloc(unsigned);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned), *memset(void *, int, unsigned);
extern char *strcpy(char *, const char *);
#endif
_Static_assert(sizeof(NpcKind) == 88, "NPC record stride");
_Static_assert(offsetof(NpcKind, title) == 47, "NPC title offset");
void LoadNPCkind(void) {
    int order[166];
    unsigned char buffer[60];
    int i;
    int count;
    int length;
    int offset;
    unsigned char columns;
    int stride;
    int contentBase;
    int field;
    for (i = 0; i < 166; i++) {
        order[i] = 9999;
    }
    FileOpen("data/npckind.dat", 1);
    NPCkindCount = (FilePoint.data[1] + FilePoint.data[2] * 256) >> 2;
    NPCkind = getDPtr(MC_knlAlloc(NPCkindCount * 88));
    for (i = 0; i < NPCkindCount; i++) {
        unsigned char *data = FilePoint.data;
        NpcKind *row;
        unsigned short nameLength;
        unsigned short titleLength;
        memcpy(buffer, data + (data[i * 4 + 2] * 256 + data[i * 4 + 1]),
               data[i * 4 + 3] + data[i * 4 + 4] * 256);
        row = &NPCkind[i];
        row->kind = buffer[0];
        row->index = buffer[1];
        row->job = buffer[2];
        row->flags = buffer[3] + buffer[4] * 256 + buffer[5] * 65536 + buffer[6] * 16777216;
        if (GetTagUint(&NPCkind[i], 23) != 0) {
            SetTagUint(&NPCkind[i], 23, 0);
        }
        order[i] = i;
        if (nLanguage == 0) {
            memset(NPCkind[i].name, 0, 40);
            nameLength = buffer[7] + buffer[8] * 256;
            memcpy(NPCkind[i].name, buffer + 9, nameLength);
            memset(NPCkind[i].title, 0, 40);
            titleLength = buffer[9 + nameLength] + buffer[10 + nameLength] * 256;
            memcpy(NPCkind[i].title, buffer + 11 + nameLength, titleLength);
        }
    }
    FileClose();
    if (nLanguage == 0) {
        return;
    }
    if (nLanguage == 1) {
        strcpy(TEMPchar.text, "data/ko/npckind.dat");
    } else if (nLanguage == 2) {
        strcpy(TEMPchar.text, "data/jp/npckind.dat");
    } else if (nLanguage == 4) {
        strcpy(TEMPchar.text, "data/ch1/npckind.dat");
    } else if (nLanguage == 5) {
        strcpy(TEMPchar.text, "data/ch2/npckind.dat");
    } else if (nLanguage == 3) {
        strcpy(TEMPchar.text, "data/tha/npckind.dat");
    }
    FileOpen(TEMPchar.text, 1);
    memcpy(&count, FilePoint.data, 4);
    columns = FilePoint.data[4];
    stride = (columns + 1) * 4;
    contentBase = stride * count + 5;
    for (i = 0; i < 166; i++) {
        if (order[i] != 9999) {
            int consumed = 0;
            for (field = 0; field < columns; field++) {
                unsigned char *data = FilePoint.data;
                int rowOffset = stride * order[i];
                memcpy(&length, data + rowOffset + 9 + field * 4, 4);
                memcpy(&offset, data + rowOffset + 5, 4);
                offset = contentBase + offset + consumed;
                if (field == 0) {
                    memset(NPCkind[i].name, 0, 40);
                    memcpy(NPCkind[i].name, FilePoint.data + offset, length);
                } else {
                    memset(NPCkind[i].title, 0, 40);
                    memcpy(NPCkind[i].title, FilePoint.data + offset, length);
                }
                consumed += length;
            }
        }
    }
    FileClose();
}
