#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/file.h"
#include "../include/file-state.h"
#include "../include/text.h"
#include "../include/entity-motion.h"
/* LoadEntityData (0x3070c): reads data/entNNN.dat into gEntityKindData[slot]. */
extern void *MC_knlAlloc(unsigned);
extern void Alloc(int, FileAllocation *);
extern void Free(FileAllocation *);
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
#endif
extern _Bool FileOpen(const char *path, int mode);
extern void FileRead(void *, int);
extern void FileClose(void);
extern void LoadEntityFrameData(int, int);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned), *memset(void *, int, unsigned);
#endif
void LoadEntityData(int slot, int kind) {
    EntityKindDataRecord *owner = &gEntityKindData[slot];
    char *name = TEMPchar.text;
    FileAllocation file;
    int i;
    int j;
    int k;
    int position = 10;
    int count;
    unsigned short kindWord;
    sprintf(name, "data/ent%03d.dat", kind);
    FileOpen(name, 1);
    Alloc(FileSize, &file);
    FileRead(file.data, FileSize);
    FileClose();
    memcpy(&kindWord, file.data, 2);
    owner->kind = kindWord;
    memcpy(&owner->unk_e, file.data + 2, 2);
    memcpy(&owner->setCount, file.data + 4, 2);
    memcpy(&owner->frameCount, file.data + 6, 2);
    memcpy(&owner->gridCount, file.data + 8, 2);
    owner->frames = MC_knlAlloc(owner->frameCount * sizeof *owner->frames);
    memset(owner->frames, 0, owner->frameCount * sizeof *owner->frames);
    for (i = 0; i < owner->frameCount; i++) {
        memcpy(&owner->frames[i], file.data + position, 2);
        position += 2;
        if (owner->frames[i].count) {
            owner->frames[i].parts = MC_knlAlloc(owner->frames[i].count * 7);
            for (j = 0; j < owner->frames[i].count; j++) {
                memcpy(&owner->frames[i].parts[j].image, file.data + position, 2);
                memcpy(owner->frames[i].parts[j].position, file.data + position + 2, 3);
                memcpy(owner->frames[i].parts[j].flags, file.data + position + 5, 2);
                position += 7;
            }
        }
    }
    owner->sets = MC_knlAlloc(owner->setCount * sizeof *owner->sets);
    for (i = 0; i < owner->setCount; i++) {
        /* retail reads the step count before reloading owner->sets for the store */
        count = file.data[position];
        position++;
        owner->sets[i].count = count;
        if (owner->sets[i].count) {
            owner->sets[i].steps = MC_knlAlloc(owner->sets[i].count * sizeof *owner->sets[i].steps);
            for (j = 0; j < owner->sets[i].count; j++) {
                owner->sets[i].steps[j].bodyPart = file.data[position];
                memcpy(&owner->sets[i].steps[j].frame, file.data + position + 1, 2);
                memcpy(&owner->sets[i].steps[j].count, file.data + position + 3, 1);
                position += 4;
                if (owner->sets[i].steps[j].count) {
                    owner->sets[i].steps[j].parts = MC_knlAlloc(owner->sets[i].steps[j].count * 7);
                    for (k = 0; k < owner->sets[i].steps[j].count; k++) {
                        memcpy(&owner->sets[i].steps[j].parts[k].image, file.data + position, 2);
                        memcpy(owner->sets[i].steps[j].parts[k].position, file.data + position + 2, 3);
                        memcpy(owner->sets[i].steps[j].parts[k].flags, file.data + position + 5, 2);
                        position += 7;
                    }
                } else {
                    owner->sets[i].steps[j].parts = 0;
                }
            }
        }
    }
    owner->grids = MC_knlAlloc(owner->gridCount * sizeof *owner->grids);
    for (i = 0; i < owner->gridCount; i++) {
        memcpy(owner->grids[i].image, file.data + position, 2);
        memcpy(&owner->grids[i].width, file.data + position + 2, 1);
        memcpy(&owner->grids[i].height, file.data + position + 3, 1);
        position += 4;
        owner->grids[i].data = MC_knlAlloc(owner->grids[i].width * owner->grids[i].height * 2);
        memcpy(owner->grids[i].data, file.data + position, owner->grids[i].width * owner->grids[i].height * 2);
        position += owner->grids[i].width * owner->grids[i].height * 2;
    }
    owner->gridKinds = MC_knlAlloc(owner->gridCount);
    memcpy(owner->gridKinds, file.data + position, owner->gridCount);
    position += owner->gridCount;
    owner->imageCount = file.data[position];
    position++;
    owner->imageSizes = MC_knlAlloc(owner->imageCount * 2);
    memcpy(owner->imageSizes, file.data + position, owner->imageCount * 2);
    position += owner->imageCount * 2;
    owner->imageHeights = MC_knlAlloc(owner->imageCount);
    memcpy(owner->imageHeights, file.data + position, owner->imageCount);
    position += owner->imageCount;
    for (i = 0; i < owner->imageCount; i++) {
        if (owner->imageSizes[i] * owner->imageHeights[i]) {
            owner->images[i] = MC_knlAlloc(owner->imageSizes[i] * owner->imageHeights[i]);
            memcpy(owner->images[i], file.data + position, owner->imageSizes[i] * owner->imageHeights[i]);
            position += owner->imageSizes[i] * owner->imageHeights[i];
        }
    }
    Free(&file);
    LoadEntityFrameData(slot, kind);
}
