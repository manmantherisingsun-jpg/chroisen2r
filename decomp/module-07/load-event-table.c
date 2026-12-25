#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/event-state.h"
#include "../include/file-state.h"
#include "../include/file.h"
#include "../include/event-globals.h"
/* Small data-shuffling helpers with literal string pools.
   getEnemyTownName 0x305b4, LoadEventTable 0x44bb8, LoadSysEV 0x4210c. */

extern int FileOpen(const char *, int);
extern int FileClose(void);

extern void getMapName(unsigned char *, int);

extern void SetAIState(int, int);
extern FileAllocation pEventScript;

extern void LoadIllust(int id, int index);
extern void LoadEmoticon(void);
extern void resetEvent(int);
extern void RunEvent(void);

extern void Alloc(int, void *);

extern FileAllocation SysEvent;

#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
#endif

/* LoadEventTable 0x44bb8, 88 bytes */
int LoadEventTable(int kind) {
    SetAIState(0, 0);
    EventScriptLength = pEventScript.size;
    EventScriptPos = 0;
    EventScriptKind = kind;
    LoadIllust(0, 0);
    LoadEmoticon();
    resetEvent(0);
    RunEvent();
    return 1;
}

/* LoadSysEV 0x4210c, 92 bytes */
void LoadSysEV(void) {
    FileOpen("data/sysev.dat", 1);
    Alloc(FileSize - 3, &SysEvent);
    SysEventCount = FilePoint.data[1];
    memcpy(SysEvent.data, FilePoint.data + 3, FileSize - 3);
    FileClose();
}
