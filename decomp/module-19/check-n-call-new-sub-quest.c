#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/file.h"
#include "../include/player.h"
#include "../include/allocation-pointer-api.h"

extern FileAllocation NewSubQuestPopupStr;
extern _Bool FileOpen(const char *path, int mode);
#ifdef C2R_PORT
extern int IsNewSubQuestPopupCall(int);
#else
extern int IsNewSubQuestPopupCall(int), strcmp(const char *, const char *);
#endif
extern void FileClose(void), SetNewSubQuestPopupCall(int), getNPCName(char *, int, int);
extern void getNPCJobName(char *, int, int), getMapName(char *, int);
extern void CallPopup(int kind, int first, int second);
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned), *memcpy(void *, const void *, unsigned);
extern unsigned strlen(const char *);
extern int sprintf(char *, const char *, ...);
#endif

/* CheckNCallNewSubQuest: list up to ten sub-quests that just became available (quest 0: those opened by
   the current main quest; otherwise those unlocked by finishing `quest`) and show them in a popup. */
void CheckNCallNewSubQuest(int quest) {
    int npc[10], job[10], map[10];
    char name[50], title[50], place[50], temp[256], output[300];
    int i, j, n, ok, count = 0;
    unsigned char *entry;

    FileOpen("data/squest.dat", 1);
    n = (FilePoint.data[1] + FilePoint.data[2] * 256) >> 2;
    for (i = 0; i < n; i++) {
        entry = FilePoint.data + (FilePoint.data[i * 4 + 2] * 256 + FilePoint.data[i * 4 + 1]);
        if (quest == 0) {
            if (entry[0] && entry[0] + 1 == Xion.record.mainQuest && entry[2] + entry[3] * 256 == 10000 &&
                !IsNewSubQuestPopupCall(i) && entry[6] == 1) {
                map[count] = entry[7] + entry[8] * 256;
                npc[count] = entry[28];
                job[count] = entry[29];
                count++;
                SetNewSubQuestPopupCall(i);
            }
        } else if (entry[0] && quest == entry[2] + entry[3] * 256 && !IsNewSubQuestPopupCall(i)) {
            map[count] = entry[7] + entry[8] * 256;
            npc[count] = entry[28];
            job[count] = entry[29];
            count++;
            SetNewSubQuestPopupCall(i);
        }
        if (count == 10) break;
    }
    FileClose();
    if (count) {
        memset(output, 0, 300);
        for (i = 0; i < count; i++) {
            ok = 1;
            for (j = 0; j < i; j++)
                if (npc[i] == npc[j] && job[i] == job[j]) ok = 0;
            if (ok == 1) {
                memset(name, 0, 50);
                memset(title, 0, 50);
                memset(place, 0, 50);
                getNPCName(name, npc[i], job[i]);
                getNPCJobName(title, npc[i], job[i]);
                getMapName(place, map[i]);
                if (name[0]) {
                    if (!strcmp(title, "0"))
                        sprintf(temp, "%s%s - %s\\n", output, name, place);
                    else
                        sprintf(temp, "%s%s %s - %s\\n", output, title, name, place);
                    memcpy(output, temp, strlen(temp));
                    output[strlen(temp)] = 0;
                }
            }
        }
        Alloc(strlen(output) + 1, &NewSubQuestPopupStr);
        memset(NewSubQuestPopupStr.data, 0, NewSubQuestPopupStr.size);
        memcpy(NewSubQuestPopupStr.data, output, strlen(output));
        CallPopup(133, 0, 0);
    }
}
