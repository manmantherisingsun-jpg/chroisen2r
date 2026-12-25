#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/allocation-pointer-api.h"
#include "../include/event-state.h"
#include "../include/file-state.h"
#include "../include/language.h"
#include "../include/quest.h"
#include "../include/text.h"
#include "../include/entity.h"

#ifndef C2R_PORT
typedef unsigned int size_t;
extern void *memcpy(void *, const void *, size_t), *memset(void *, int, size_t);
#endif
#ifdef C2R_PORT
extern int FileOpen(const char *, int);
#else
extern int sprintf(char *, const char *, ...), FileOpen(const char *, int);
#endif
extern intptr_t MC_fsOpen(const char *, int, int);
extern _Bool IsCorrectFilePointer(intptr_t );
extern int MC_fsSeek(intptr_t , int, int);
extern unsigned MC_fsTell(intptr_t );
extern int MC_fsRead();
extern void MC_fsClose(intptr_t );
extern void FileClose(void);
extern int SetAIState();
extern void EndNpcMenu(void), EffectSetClear(void), SetMenuStateVal(int, int), LoadEventTable(int);

/* LoadSubQuestEvent (0x44c10, 648 bytes): loads side-quest event script
   `index` of bank `bank` into pEventScript, from a loose text file when one
   exists, otherwise from the bank's packed data file. Bank 0 waits until the
   last quest slot is free. */
int LoadSubQuestEvent(int index, int bank)
{
    char path[256];
    intptr_t file;
    unsigned length;
    int count;

    if (bank == 0) {
        if (Quest.records[7].id != 65535)
            return -1;
        sprintf(path, "sev0/EV%03d.txt", index);
    } else {
        sprintf(path, "sev1/EV%03d.txt", index);
    }
    file = MC_fsOpen(path, 1, 1);
    if (!IsCorrectFilePointer(file)) {
        if (nLanguage == 0) {
            unsigned char *entry;
            unsigned char *source;

            sprintf(TEMPchar.text, "data/subev%d.dat", bank);
            if (!FileOpen(TEMPchar.text, 1))
                return 0;
            count = (FilePoint.data[1] + FilePoint.data[2] * 256) >> 2;
            if (index < 0 || index >= count) {
                FileClose();
                return 0;
            }
            entry = FilePoint.data + index * 4;
            source = FilePoint.data + (entry[1] + entry[2] * 256 + 2);
            length = entry[3] + entry[4] * 256;
            Alloc(length + 1, &pEventScript);
            memset(pEventScript.data, 0, length + 1);
            memcpy(pEventScript.data, source, length);
            FileClose();
        } else {
            int offset;
            unsigned char *data;
            int stride;
            int start;

            offset = 0;
            if (nLanguage == 1)
                sprintf(TEMPchar.text, "data/ko/subev%d.dat", bank);
            else if (nLanguage == 2)
                sprintf(TEMPchar.text, "data/jp/subev%d.dat", bank);
            else if (nLanguage == 4)
                sprintf(TEMPchar.text, "data/ch1/subev%d.dat", bank);
            else if (nLanguage == 5)
                sprintf(TEMPchar.text, "data/ch2/subev%d.dat", bank);
            else if (nLanguage == 3)
                sprintf(TEMPchar.text, "data/tha/subev%d.dat", bank);
            if (!FileOpen(TEMPchar.text, 1))
                return 0;
            data = FilePoint.data;
            memcpy(&count, data, 4);
            if (index < 0 || index >= count) {
                FileClose();
                return 0;
            }
            stride = (data[4] + 1) * 4;
            memcpy(&length, data + stride * index + 9, 4);
            memcpy(&offset, data + stride * index + 5, 4);
            start = count * stride + 5 + offset;
            Alloc(length + 1, &pEventScript);
            memset(pEventScript.data, 0, length + 1);
            memcpy(pEventScript.data, FilePoint.data + start, length);
            FileClose();
        }
    } else {
        MC_fsSeek(file, 0, 2);
        FileSize = MC_fsTell(file);
        Alloc(FileSize, &pEventScript);
        MC_fsSeek(file, 0, 0);
        MC_fsRead(file, pEventScript.data, FileSize);
        MC_fsClose(file);
        EventScriptLength = FileSize;
    }
    SetAIState(0, 0);
    gEntity.entities[0].hitCooldown = 0;
    EndNpcMenu();
    EffectSetClear();
    SetMenuStateVal(7, 0);
    LoadEventTable(0);
    return 1;
}
