#ifndef MATCHING_MENU_H
#define MATCHING_MENU_H

typedef struct MenuEntry {
    int value;
    int selection;
    int frame;
} MenuEntry;

typedef struct MenuStorage {
    MenuEntry records[10];
} MenuStorage;

typedef struct StateTransition {
    int menu;
    int unk_4;
    int ticks;
} StateTransition;

_Static_assert(sizeof(MenuEntry) == 12, "menu record stride");
_Static_assert(__builtin_offsetof(MenuEntry, frame) == 8, "menu frame");
_Static_assert(sizeof(MenuStorage) == 120, "menu bank allocation");
_Static_assert(sizeof(StateTransition) == 12, "state transition allocation");

extern MenuStorage MenuState;
extern StateTransition NextState;
extern int MenuStateDepth;

#endif
