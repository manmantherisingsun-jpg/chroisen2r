/* SetXionCostume (0x92398), selects character appearance during entity loading.
   Both switches are written out case by case: grouping labels makes GCC fold the
   low cases into a shorter table than the original 12-entry one. */
/* SetXionCostume 0x92398, 252 bytes */
void SetXionCostume(unsigned char *entity, int mode) {
    unsigned short *parts = (unsigned short *)(entity + 0xac);
    parts[6] = 0;
    parts[7] = 0;
    if (mode == 0) {
        /* parts[2] is cleared in every case so GCC hoists it into the table
           header, matching the original. */
        switch (entity[0x10de]) {
        case 0: parts[2] = 0; parts[3] = 60; parts[4] = 60; parts[5] = 60; break;
        case 1: parts[2] = 0; parts[3] = 60; parts[4] = 60; parts[5] = 60; break;
        case 2: parts[2] = 0; parts[3] = 60; parts[4] = 60; parts[5] = 60; break;
        case 3: parts[2] = 0; parts[3] = 80; parts[4] = 80; parts[5] = 80; break;
        case 4: parts[2] = 0; parts[3] = 80; parts[4] = 80; parts[5] = 80; break;
        case 5: parts[2] = 0; parts[3] = 80; parts[4] = 80; parts[5] = 80; break;
        case 6: parts[2] = 0; parts[3] = 40; parts[4] = 40; parts[5] = 40; break;
        case 7: parts[2] = 0; parts[3] = 40; parts[4] = 40; parts[5] = 40; break;
        case 8: parts[2] = 0; parts[3] = 40; parts[4] = 40; parts[5] = 40; break;
        case 9: parts[2] = 0; parts[3] = 15; parts[4] = 15; parts[5] = 15; break;
        case 10: parts[2] = 0; parts[3] = 15; parts[4] = 15; parts[5] = 15; break;
        case 11: parts[2] = 0; parts[3] = 15; parts[4] = 15; parts[5] = 15; break;
        }
    } else if (mode == 1) {
        parts[3]++;
        parts[4]++;
        parts[5]++;
        if (parts[3] > 215) {
            parts[3] = 0;
            parts[4] = 0;
            parts[5] = 0;
        }
    } else if (mode == 2) {
        /* Increment first: GCC lays the branches out the other way round. */
        if ((unsigned short)(parts[2] + 1) <= 108) {
            parts[2]++;
        } else {
            parts[2] = 0;
        }
    }
    parts[1] = 0;
    switch (entity[0x10de]) {
    case 0: parts[0] = 240; break;
    case 1: parts[0] = 360; break;
    case 2: parts[0] = 300; break;
    case 3: parts[0] = 180; parts[1] = 60; break;
    case 4: parts[0] = 480; break;
    case 5: parts[0] = 600; break;
    case 6: parts[0] = 0; break;
    case 7: parts[0] = 660; break;
    case 8: parts[0] = 420; break;
    case 9: parts[0] = 540; break;
    case 10: parts[0] = 120; break;
    case 11: parts[0] = 60; break;
    }
}
