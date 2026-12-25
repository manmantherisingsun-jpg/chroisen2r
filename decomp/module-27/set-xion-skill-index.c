#include "../include/port-integer.h"
#include "../include/file-state.h"
#include "../include/entity.h"
/* File helpers at or above 0x58000.
   FileDebug 0x88b04, GetFileDebug 0x88b30, SetXionSkillIndex 0x925d8.
   HasSaveData stays in decomp/module-01/has-save-data.c. */

extern intptr_t MC_fsOpen(char *path, int mode, int extra);
extern void MC_fsWrite(intptr_t file, void *buf, int size);
extern void MC_fsRead(intptr_t file, void *buf, int size);
extern void MC_fsClose(intptr_t file);

extern _Bool FileOpen(const char *path, int mode);
extern void FileRead(void *, int);
extern void FileClose(void);



/* SetXionSkillIndex 0x925d8, 68 bytes */
void SetXionSkillIndex(int index) {
    FileOpen("data/skill0.dat", 1);
    FilePos = 3;
    FileRead(gEntity.entities[index].skills, sizeof(gEntity.entities[index].skills));
    FileClose();
}
