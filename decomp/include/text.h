#ifndef MATCHING_TEXT_H
#define MATCHING_TEXT_H

enum {
    TEXT_TABLE_ROWS = 800,
    TEXT_ROW_LENGTH = 1000,
    TEMP_TEXT_SIZE = 255
};

typedef union TextTable {
    char rows[TEXT_TABLE_ROWS][TEXT_ROW_LENGTH];
    char text[TEXT_TABLE_ROWS * TEXT_ROW_LENGTH];
    unsigned char bytes[TEXT_TABLE_ROWS * TEXT_ROW_LENGTH];
} TextTable;

typedef union TempTextStorage {
    char text[TEMP_TEXT_SIZE];
    unsigned char bytes[TEMP_TEXT_SIZE];
} TempTextStorage;

_Static_assert(sizeof(TextTable) == 800000, "translation table storage");
_Static_assert(sizeof(TempTextStorage) == 255, "temporary text storage");

extern TextTable ppStr;
extern TextTable ppStr1;
extern TextTable ppStr2;
extern TextTable ppStr3;
extern TempTextStorage TEMPchar;

#endif
