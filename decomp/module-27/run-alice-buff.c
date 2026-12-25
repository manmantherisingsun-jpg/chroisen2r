#ifdef C2R_PORT
#include <string.h>
#endif

/* Instruction bytes match. The shared GOT anchor is R_ARM_BASE_PREL, which the scorer rejects, so this unit stays unregistered. */
#ifndef C2R_PORT
void *memset(void *d, int v, unsigned n);
#endif
extern int alicebufftime;
extern unsigned char AliceItem[];
extern void setNextAliceBuff(void);
extern void LoadAliceItemIcon(void);
extern void UpdateCharacterData(void);

/* runAliceBuff 0x956a8, 104 bytes */
void runAliceBuff(void) {
    int timer = alicebufftime;
    if (timer == 0) {
        if (AliceItem[0x218] != 0) {
            setNextAliceBuff();
            LoadAliceItemIcon();
            UpdateCharacterData();
        }
        return;
    }
    if (timer <= 0) return;
    if (timer == 1 && AliceItem[0x218] == 0) {
        memset(AliceItem, 0, 138u << 3);
        LoadAliceItemIcon();
        UpdateCharacterData();
    }
    alicebufftime = alicebufftime - 1;
}
