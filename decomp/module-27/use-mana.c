#include "../include/player.h"


/* UseMana 0x922d0, 32 bytes */
void UseMana(int cost) {
    if (Xion.words[5] > cost)
        Xion.words[5] = Xion.words[5] - cost;
    else
        Xion.words[5] = 0;
}
