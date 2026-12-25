#ifndef MATCHING_POPUP_H
#define MATCHING_POPUP_H

typedef struct PopupRecord {
    int first;
    int second;
} PopupRecord;

typedef union PopupData {
    int values[10];
    unsigned unsignedValues[10];
    PopupRecord records[5];
} PopupData;

_Static_assert(sizeof(PopupRecord) == 8, "popup record stride");
_Static_assert(__builtin_offsetof(PopupRecord, second) == 4, "popup second value");
_Static_assert(sizeof(PopupData) == 40, "popup storage");

typedef union PopupFrameStorage {
    unsigned short value;
    short signedValue;
    unsigned char bytes[2];
} PopupFrameStorage;

_Static_assert(sizeof(PopupFrameStorage) == 2, "popup frame allocation");

extern PopupData PopupState;
extern unsigned char gPopup[5];
extern unsigned char PopupReadyFrame[5];
extern PopupFrameStorage PopupFrame;

#endif
