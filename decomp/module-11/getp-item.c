#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/text.h"
#include "../include/player.h"
#include "../include/language.h"
#include "../include/item.h"





extern int IsCountableItem(unsigned char kind);
extern int GetItCount(const struct Item *item);
extern int getItemKind(int kind,unsigned number,int count);
extern int IsExistItem(const struct Item *item);
extern void FormalMessage2(const char *text, int unused, int color);
extern int QuestValCheck_GetItem(unsigned kind, unsigned item, int unused);
extern void CheckTitleName(unsigned kind, unsigned variant, int amount);
#ifndef C2R_PORT
extern char *strcpy(char *destination, const char *source);
extern int sprintf(char *destination, const char *format, ...);
extern void *memcpy(void *destination, const void *source, unsigned size);
#endif
/* Descriptive helper name for the shared bag/slot lookup. */
static struct Item *GetInventoryItem(struct Player *inventory, int bag, int slot) {
    return &inventory->items[bag * 25 + slot];
}
int GetpItem(struct Item *item,int message) {
    int result=IsCountableItem(item->kind);
    int group,slot;
    struct Item *destination;
    if(result==1) {
        if(getItemKind(item->kind,item->number,GetItCount(item))) {
            if(GetItCount(item)>1) {
                if(!nLanguage)sprintf(TEMPchar.text,"%s %d",item->name,GetItCount(item));
                else sprintf(TEMPchar.text,"%s x %d",item->name,GetItCount(item));
            }else strcpy(TEMPchar.text,item->name);
            FormalMessage2(TEMPchar.text,0,item->grade);
            QuestValCheck_GetItem(item->kind,item->number,GetItCount(item));
            goto done;
        }
    }else{
        for(group=0;group<5;group++) {
            for(slot=0;slot<Xion.record.bagCapacity[group];slot++) {
                destination=GetInventoryItem(&Xion.record,group,slot);
                if(!IsExistItem(destination)) {
                    memcpy(destination,item,0x114);
                    FormalMessage2(item->name,0,item->grade);
                    QuestValCheck_GetItem(item->kind,item->number,GetItCount(item));
                    result=1;
                    CheckTitleName(15,item->grade,GetItCount(item));
                    goto done;
                }
            }
        }
    }
    result=0;
    if(message==1)FormalMessage2(ppStr.text+0x514c8,0,6);
done:
    return result;
}
