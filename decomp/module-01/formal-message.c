#ifdef C2R_PORT
#include <string.h>
#endif

#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
extern char *strcpy(char *, const char *);
#endif

typedef struct Message {
    unsigned char index;
    unsigned char timer;
    unsigned char unk_2;
    unsigned char color;
    char first[50];
    char second[50];
} Message;

extern Message MyFM[10];

/* FormalMessage (0x1823c): fill one formal-message slot. */
void FormalMessage(const char *first, const char *second, int index, int timer, unsigned char color) {
    MyFM[index].index = index;
    memset(MyFM[index].first, 0, 50);
    memset(MyFM[index].second, 0, 50);
    strcpy(MyFM[index].first, first);
    strcpy(MyFM[index].second, second);
    MyFM[index].timer = timer;
    MyFM[index].color = color;
}
