/* SetXionBaseCostume (0x922f0), called by equipment changes and player creation. */
/* SetXionBaseCostume 0x922f0, 168 bytes */
void SetXionBaseCostume(unsigned char *entity, int kind) {
    switch (kind) {
    case 1:
        *(unsigned short *)(entity + 172) = 246;
        break;
    case 2:
        *(unsigned short *)(entity + 172) = 367;
        break;
    case 3:
        *(unsigned short *)(entity + 172) = 307;
        break;
    case 4:
        *(unsigned short *)(entity + 172) = 211;
        break;
    case 5:
        *(unsigned short *)(entity + 172) = 487;
        break;
    case 6:
        *(unsigned short *)(entity + 172) = 637;
        break;
    case 7:
        *(unsigned short *)(entity + 172) = 1;
        break;
    case 8:
        *(unsigned short *)(entity + 172) = 667;
        break;
    case 9:
        *(unsigned short *)(entity + 172) = 420;
        break;
    case 10:
        *(unsigned short *)(entity + 172) = 583;
        break;
    case 11:
        *(unsigned short *)(entity + 172) = 127;
        break;
    case 12:
        *(unsigned short *)(entity + 172) = 61;
        break;
    case 13:
    case 14:
    case 15:
    case 16:
        *(unsigned short *)(entity + 178) = 96;
        break;
    case 17:
    case 18:
    case 19:
    case 20:
        *(unsigned short *)(entity + 182) = 96;
        break;
    case 21:
    case 22:
    case 23:
    case 24:
        *(unsigned short *)(entity + 180) = 96;
        break;
    case 25:
        *(unsigned short *)(entity + 174) = 0;
        break;
    case 26:
        *(unsigned short *)(entity + 176) = 0;
        break;
    case 30:
        *(unsigned short *)(entity + 184) = 0;
        break;
    case 31:
        *(unsigned short *)(entity + 186) = 0;
        break;
    }
}
