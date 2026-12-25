#include "../include/file.h"
#include "../include/language.h"
/* LoadTitleNameStr (0x5f160), called by title menu initialization. */


extern FileAllocation  pTitleStr;
extern _Bool FileOpen(const char *path, int mode);
/* LoadTitleNameStr 0x5f160, 144 bytes */
void LoadTitleNameStr(void) {
    if (nLanguage == 0) {
        FileOpen("data/titlestr.dat", 1);
    }
    else if (nLanguage == 1) {
        FileOpen("data/ko/titlestr.dat", 1);
    }
    else if (nLanguage == 2) {
        FileOpen("data/jp/titlestr.dat", 1);
    }
    else if (nLanguage == 4) {
        FileOpen("data/ch1/titlestr.dat", 1);
    }
    else if (nLanguage == 5) {
        FileOpen("data/ch2/titlestr.dat", 1);
    }
    else if (nLanguage == 3) {
        FileOpen("data/tha/titlestr.dat", 1);
    }
    pTitleStr.data = FilePoint.data;
    pTitleStr.allocation = FilePoint.allocation;
    pTitleStr.size = FilePoint.size;
    FilePoint.data = 0;
    FilePoint.allocation = 0;
    FilePoint.size = 0;
}
