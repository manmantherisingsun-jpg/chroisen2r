#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/allocation-pointer-api.h"
#include "../include/event-state.h"
#include "../include/file-state.h"
#include "../include/language.h"
#include "../include/event-globals.h"
/* LoadEvent (0x43170), called by event transitions and script loading. */




#ifdef C2R_PORT
extern int FileOpen(const char *, int);
#else
extern int sprintf(char *, const char *, ...), FileOpen(const char *, int);
#endif
extern intptr_t MC_fsOpen(const char *, int, int);
extern int IsCorrectFilePointer(intptr_t ), MC_fsSeek(intptr_t , int, int);
extern unsigned MC_fsTell(intptr_t );
extern int MC_fsRead();
extern void MC_fsClose(intptr_t );
extern void FileClose(void);
extern int FileRead();
extern int SetAIState();
extern void LoadIllust(int id, int index);
extern void LoadEmoticon(void), SetMenuStateVal(int, int);
extern void resetEvent(int), RunEvent(void), EffectSetClear(void);
/* LoadEvent 0x43170, 488 bytes */
int LoadEvent(int event) {
    char path[256];
    intptr_t file;
    if (nLanguage == 0) {
        sprintf(path, "ev/EV%03d.txt", event);
    } else if (nLanguage == 1) {
        sprintf(path, "data/ko/EV%03d.txt", event);
    } else if (nLanguage == 2) {
        sprintf(path, "data/jp/EV%03d.txt", event);
    } else if (nLanguage == 4) {
        sprintf(path, "data/ch1/EV%03d.txt", event);
    } else if (nLanguage == 5) {
        sprintf(path, "data/ch2/EV%03d.txt", event);
    } else if (nLanguage == 3) {
        sprintf(path, "data/tha/EV%03d.txt", event);
    }
    file = MC_fsOpen(path, 1, 1);
    if (!IsCorrectFilePointer(file)) {
        if (nLanguage == 0) {
            sprintf(path, "data/EV%03d.dat", event);
        } else if (nLanguage == 1) {
            sprintf(path, "data/ko/EV%03d.txt", event);
        } else if (nLanguage == 2) {
            sprintf(path, "data/jp/EV%03d.txt", event);
        } else if (nLanguage == 4) {
            sprintf(path, "data/ch1/EV%03d.txt", event);
        } else if (nLanguage == 5) {
            sprintf(path, "data/ch2/EV%03d.txt", event);
        } else if (nLanguage == 3) {
            sprintf(path, "data/tha/EV%03d.txt", event);
        }
        if (!FileOpen(path, 1)) {
            return 0;
        }
        Alloc(FileSize, &pEventScript);
        FileRead(pEventScript.data, FileSize);
        FileClose();
        EventScriptLength = FileSize;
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
    EventScriptPos = 0;
    EventScriptKind = 0;
    LoadIllust(0, 0);
    LoadEmoticon();
    SetMenuStateVal(7, 0);
    resetEvent(0);
    RunEvent();
    EffectSetClear();
    return 1;
}
