#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/text.h"
/* getJobName (0x17414), called by character selection and job-name drawing. */

#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
#endif
/* getJobName 0x17414, 756 bytes */
void getJobName(char *destination, unsigned job, int tier, int english) {
    if (!english) {
        switch (tier) {
        case 0:
            switch ((int)job / 3) {
            case 0:
                strcpy(destination, ppStr.rows[215]);
                break;
            case 1:
                strcpy(destination, ppStr.rows[216]);
                break;
            case 2:
                strcpy(destination, ppStr.rows[217]);
                break;
            case 3:
                strcpy(destination, ppStr.rows[218]);
                break;
            }
            break;
        case 1:
            switch (job) {
            case 0:
                strcpy(destination, ppStr.rows[219]);
                break;
            case 1:
                strcpy(destination, ppStr.rows[220]);
                break;
            case 2:
                strcpy(destination, ppStr.rows[221]);
                break;
            case 3:
                strcpy(destination, ppStr.rows[222]);
                break;
            case 4:
                strcpy(destination, ppStr.rows[223]);
                break;
            case 5:
                strcpy(destination, ppStr.rows[224]);
                break;
            case 6:
                strcpy(destination, ppStr.rows[225]);
                break;
            case 7:
                strcpy(destination, ppStr.rows[226]);
                break;
            case 8:
                strcpy(destination, ppStr.rows[227]);
                break;
            case 9:
                strcpy(destination, ppStr.rows[228]);
                break;
            case 10:
                strcpy(destination, ppStr.rows[229]);
                break;
            case 11:
                strcpy(destination, ppStr.rows[230]);
                break;
            }
            break;
        case 2:
            switch (job) {
            case 0:
                strcpy(destination, ppStr.rows[231]);
                break;
            case 1:
                strcpy(destination, ppStr.rows[232]);
                break;
            case 2:
                strcpy(destination, ppStr.rows[233]);
                break;
            case 3:
                strcpy(destination, ppStr.rows[234]);
                break;
            case 4:
                strcpy(destination, ppStr.rows[235]);
                break;
            case 5:
                strcpy(destination, ppStr.rows[236]);
                break;
            case 6:
                strcpy(destination, ppStr.rows[237]);
                break;
            case 7:
                strcpy(destination, ppStr.rows[238]);
                break;
            case 8:
                strcpy(destination, ppStr.rows[239]);
                break;
            case 9:
                strcpy(destination, ppStr.rows[240]);
                break;
            case 10:
                strcpy(destination, ppStr.rows[241]);
                break;
            case 11:
                strcpy(destination, ppStr.rows[242]);
                break;
            }
            break;
        }
    } else {
        switch (tier) {
        case 0:
            switch ((int)job / 3) {
            case 0:
                strcpy(destination, "Slasher");
                break;
            case 1:
                strcpy(destination, "Templer");
                break;
            case 2:
                strcpy(destination, "Fighter");
                break;
            case 3:
                strcpy(destination, "Magician");
                break;
            }
            break;
        case 1:
            switch (job) {
            case 0:
                strcpy(destination, "Warrior");
                break;
            case 1:
                strcpy(destination, "Berserker");
                break;
            case 2:
                strcpy(destination, "Crasher");
                break;
            case 3:
                strcpy(destination, "Silver Knight");
                break;
            case 4:
                strcpy(destination, "Shadow Knight");
                break;
            case 5:
                strcpy(destination, "Soul Slayer");
                break;
            case 6:
                strcpy(destination, "Rogue");
                break;
            case 7:
                strcpy(destination, "Grappler");
                break;
            case 8:
                strcpy(destination, "Shooter");
                break;
            case 9:
                strcpy(destination, "Wizard");
                break;
            case 10:
                strcpy(destination, "Summoner");
                break;
            case 11:
                strcpy(destination, "Heretic");
                break;
            }
            break;
        case 2:
            switch (job) {
            case 0:
                strcpy(destination, "Demolition");
                break;
            case 1:
                strcpy(destination, "Blood Emperor");
                break;
            case 2:
                strcpy(destination, "Apocalypse");
                break;
            case 3:
                strcpy(destination, "Silver Wing");
                break;
            case 4:
                strcpy(destination, "Undertaker");
                break;
            case 5:
                strcpy(destination, "Necro Slayer");
                break;
            case 6:
                strcpy(destination, "Assassin");
                break;
            case 7:
                strcpy(destination, "Quaker");
                break;
            case 8:
                strcpy(destination, "Shooting Star");
                break;
            case 9:
                strcpy(destination, "Sage");
                break;
            case 10:
                strcpy(destination, "Overlord");
                break;
            case 11:
                strcpy(destination, "Hell Bringer");
                break;
            }
            break;
        }
    }
}
