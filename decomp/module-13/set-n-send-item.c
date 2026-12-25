#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/selected-items.h"
#include "../include/network-packet.h"

#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
#endif
extern void NetRequest(int, int, int);

/* SetNSendItem 0x63978, 112 bytes */
void SetNSendItem(void) {
    const Item *item = pSelectedItem.items[0];
    gNetData.sendItem.kind = item->kind;
    gNetData.sendItem.number = item->number;
    gNetData.sendItem.grade = item->grade;
    gNetData.sendItem.level = item->level;
    gNetData.sendItem.options[0] = item->options[0];
    gNetData.sendItem.options[1] = item->options[1];
    gNetData.sendItem.options[2] = item->options[2];
    gNetData.sendItem.values[0] = item->values[0];
    gNetData.sendItem.values[1] = item->values[1];
    /* The gift path leaves the third option value in the packet untouched. */
    gNetData.sendItem.prefix = item->prefix;
    gNetData.sendItem.prefixValue = item->prefixValue;
    gNetData.sendItem.count = 1;
    gNetData.sendItem.strengthen = item->strengthen;
    memcpy(gNetData.sendItem.recipient, chTargetUserID, 12);
    NetRequest(5, 0, 0);
}
