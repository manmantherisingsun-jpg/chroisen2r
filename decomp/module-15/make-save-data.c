#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/text.h"
#include "../include/runtime-globals.h"
/* MakeSaveData (0x6a4bc), persists one network save-data record. */

extern unsigned char *receivepacket;

extern void Alloc(unsigned, void *);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
extern int sprintf(char *, const char *, ...);
#endif
extern intptr_t MC_fsOpen(const char *, int, int);
extern int MC_fsWrite(intptr_t , const void *, unsigned), MC_fsClose(intptr_t );
/* MakeSaveData 0x6a4bc, 124 bytes */
void MakeSaveData(int kind, int slot) {
    FileAllocation *owner = &ffdata;
    int offset;
    char *path;
    intptr_t file;
    if (slot == 0) {
        Alloc(3600, owner);
    }
    offset = slot * 600;
    memcpy(owner->data + offset, receivepacket + 12, 600);
    path = TEMPchar.text;
    sprintf(path, "save%d_%d.dat", kind, slot);
    file = MC_fsOpen(path, 8, 1);
    MC_fsWrite(file, owner->data + offset, 600);
    MC_fsClose(file);
}
