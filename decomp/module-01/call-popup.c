#include "../include/popup.h"





/* CallPopup 0x15c44, 76 bytes */
void CallPopup(int kind, int first, int second)
{
    int index;
    unsigned char empty;
    for (index = 0; index < 5; index++) {
        empty = gPopup[index];
        if (empty == 0) {
            break;
        }
    }
    if (index == 5) {
        return;
    }
    gPopup[index] = kind;
    PopupState.records[index].first = first;
    PopupState.records[index].second = second;
    PopupReadyFrame[index] = 0;
    PopupFrame.value = 0;
}
