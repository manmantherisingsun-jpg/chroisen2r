#include "../include/port-integer.h"
#include "../include/menu-state.h"
#include "../include/effects.h"
#include "../include/skill.h"
#include "../include/graphics-globals.h"
#include "../include/menu-globals.h"
#include "../include/frame-buffer.h"


extern void DrawEffectSet(int, int, int, int, int, int);

/* DrawEffectSets 0x32afc, 64 bytes */
void DrawEffectSets(void) {
    int index;
    for (index = 0; index < 20; index++) {
        unsigned char *cursor = (unsigned char *)EffSet.records + index * 12 + 7;
        signed char age = (signed char)*(unsigned char *)((uintptr_t)cursor);
        if (age >= 0)
            DrawEffectSet(*(short *)((uintptr_t)cursor - 3), age, 0,
                          *(short *)((uintptr_t)cursor - 7),
                          *(short *)((uintptr_t)cursor - 5),
                          *(unsigned char *)((uintptr_t)cursor + 1));
    }
}

extern int DisplayInfo;



/* ModeSearch 0x15448, 80 bytes */
void ModeSearch(void) {
    if (DisplayInfo == 16) {
        getOffScreen();
        LcdMode = 1;
        ClearVal = 0xf81f;
        ClearVal2 = 0xfff7;
    } else {
        LcdMode = 2;
        ClearVal = 0xf81f;
        ClearVal2 = 0xfff7;
    }
}





/* getSkillIndexInAll 0x92f30, 84 bytes */
int getSkillIndexInAll(int kind, int offset) {
    int group;
    for (group = 0; group < 4; group++) {
        int index;
        for (index = 0; index < gSkillCount[group]; index++) {
            if (pSkill.groups[group][index].family == kind)
                return(index + offset) + (group << 16);
        }
    }
    return -1;
}
