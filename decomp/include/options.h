#ifndef MATCHING_OPTIONS_H
#define MATCHING_OPTIONS_H

typedef struct OptionsRecord {
    short touchPositions[22][2];
    unsigned char musicVolume;
    unsigned char effectVolume;
    unsigned char gameSpeed;
    unsigned char vibration;
    unsigned char shakeScale;
    unsigned char termsAccepted;
    unsigned char adViewEnabled;
    unsigned char unk_5f;
    unsigned char unk_60[3];
    unsigned char unk_63;
    unsigned char unk_64;
    unsigned char unk_65;
    unsigned char unk_66;
    unsigned char rotatedInput;
    unsigned char brightness;
    unsigned char smsEventAnswered;
    unsigned char padMode;
    unsigned char zoomLevel;
    unsigned char rebirthUnlock;
    unsigned char firstConnectionGiftDone;
    unsigned char userInfoCreated;
    unsigned char uiSide;
    unsigned char uiLayout;
    unsigned char unk_71;
    unsigned char openSaveSlotMask;
    unsigned char userId[32];
    unsigned char extraBags;
    unsigned char unk_94;
    unsigned char grabberNoticeSeen;
} OptionsRecord;

typedef union OptionsStorage {
    OptionsRecord record;
    unsigned char bytes[150];
    char text[150];
    short signedHalves[75];
    unsigned short halves[75];
} OptionsStorage;

_Static_assert(__builtin_offsetof(OptionsRecord, touchPositions) == 0, "option touchPositions offset");
_Static_assert(__builtin_offsetof(OptionsRecord, musicVolume) == 88, "option unk_58 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, effectVolume) == 89, "option unk_59 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, gameSpeed) == 90, "option unk_5a offset");
_Static_assert(__builtin_offsetof(OptionsRecord, vibration) == 91, "option unk_5b offset");
_Static_assert(__builtin_offsetof(OptionsRecord, shakeScale) == 92, "option unk_5c offset");
_Static_assert(__builtin_offsetof(OptionsRecord, termsAccepted) == 93, "option unk_5d offset");
_Static_assert(__builtin_offsetof(OptionsRecord, adViewEnabled) == 94, "option unk_5e offset");
_Static_assert(__builtin_offsetof(OptionsRecord, unk_5f) == 95, "option unk_5f offset");
_Static_assert(__builtin_offsetof(OptionsRecord, unk_60) == 96, "option unk_60 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, unk_63) == 99, "option unk_63 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, unk_64) == 100, "option unk_64 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, unk_65) == 101, "option unk_65 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, unk_66) == 102, "option unk_66 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, rotatedInput) == 103, "option rotatedInput offset");
_Static_assert(__builtin_offsetof(OptionsRecord, brightness) == 104, "option unk_68 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, smsEventAnswered) == 105, "option unk_69 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, padMode) == 106, "option unk_6a offset");
_Static_assert(__builtin_offsetof(OptionsRecord, zoomLevel) == 107, "option unk_6b offset");
_Static_assert(__builtin_offsetof(OptionsRecord, rebirthUnlock) == 108, "option unk_6c offset");
_Static_assert(__builtin_offsetof(OptionsRecord, firstConnectionGiftDone) == 109, "option unk_6d offset");
_Static_assert(__builtin_offsetof(OptionsRecord, userInfoCreated) == 110, "option unk_6e offset");
_Static_assert(__builtin_offsetof(OptionsRecord, uiSide) == 111, "option uiSide offset");
_Static_assert(__builtin_offsetof(OptionsRecord, uiLayout) == 112, "option uiLayout offset");
_Static_assert(__builtin_offsetof(OptionsRecord, unk_71) == 113, "option unk_71 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, openSaveSlotMask) == 114, "option unk_72 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, userId) == 115, "option unk_73 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, extraBags) == 147, "option extraBags offset");
_Static_assert(__builtin_offsetof(OptionsRecord, unk_94) == 148, "option unk_94 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, grabberNoticeSeen) == 149, "option unk_95 offset");
_Static_assert(sizeof(OptionsRecord) == 150, "saved option record");
_Static_assert(sizeof(OptionsStorage) == 150, "option allocation");

extern OptionsStorage MyOption __attribute__((aligned(4)));

#endif
