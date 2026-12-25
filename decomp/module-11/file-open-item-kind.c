#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

/* FileOpenItemKind (0x4845c), called by item table readers. */
extern int FileOpen(const char *, int);
/* FileOpenItemKind 0x4845c, 156 bytes */
int FileOpenItemKind(int kind) {
    if ((unsigned)kind - 1u < 12) {
        FileOpen("data/item0.dat", 1);
    } else if (kind < 25) {
        FileOpen("data/item1.dat", 1);
    } else if (kind == 25) {
        FileOpen("data/item2.dat", 1);
    } else if (kind == 26) {
        FileOpen("data/item3.dat", 1);
    } else if (kind < 30) {
        FileOpen("data/item4.dat", 1);
    } else if (kind == 30) {
        FileOpen("data/item5.dat", 1);
    } else if (kind == 31) {
        FileOpen("data/item6.dat", 1);
    } else if (kind == 32) {
        FileOpen("data/item7.dat", 1);
    } else if (kind == 33) {
        FileOpen("data/item8.dat", 1);
    } else if (kind == 34) {
        FileOpen("data/item12.dat", 1);
    } else {
        return 0;
    }
    return 1;
}
#include "../include/language.h"
/* FileOpenItemKind1 (0x484f8), opens translated item tables. */

extern int FileOpen(const char *, int);
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
#endif
/* FileOpenItemKind1 0x484f8, 316 bytes */
int FileOpenItemKind1(int kind) {
    char directory[256];
    char path[256];
    if (nLanguage == 1) {
        strcpy(directory, "ko");
    } else if (nLanguage == 2) {
        strcpy(directory, "jp");
    } else if (nLanguage == 4) {
        strcpy(directory, "ch1");
    } else if (nLanguage == 5) {
        strcpy(directory, "ch2");
    } else if (nLanguage == 3) {
        strcpy(directory, "tha");
    }
    if ((unsigned)kind - 1u < 12) {
        sprintf(path, "data/%s/item0.dat", directory);
    } else if (kind < 25) {
        sprintf(path, "data/%s/item1.dat", directory);
    } else if (kind == 25) {
        sprintf(path, "data/%s/item2.dat", directory);
    } else if (kind == 26) {
        sprintf(path, "data/%s/item3.dat", directory);
    } else if (kind < 30) {
        sprintf(path, "data/%s/item4.dat", directory);
    } else if (kind == 30) {
        sprintf(path, "data/%s/item5.dat", directory);
    } else if (kind == 31) {
        sprintf(path, "data/%s/item6.dat", directory);
    } else if (kind == 32) {
        sprintf(path, "data/%s/item7.dat", directory);
    } else if (kind == 33) {
        sprintf(path, "data/%s/item8.dat", directory);
    } else if (kind == 34) {
        sprintf(path, "data/%s/item12.dat", directory);
    } else {
        return 0;
    }
    FileOpen(path, 1);
    return 1;
}
