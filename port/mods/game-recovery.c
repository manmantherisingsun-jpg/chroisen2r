/* Slot storage and the field-only Quest Recovery service. The review is
   read-only, including when per-save storage has yet to migrate. */
#include "game-recovery.h"
#include "game-files.h"
#include "port-mods.h"
#include "../host/apk.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <zlib.h>
#define C2R_PORT 1
#include "../../decomp/include/entity.h"
#include "../../decomp/include/menu-state.h"
#include "../../decomp/include/player.h"
#include "../../decomp/include/quest.h"
#include "../../decomp/include/popup.h"
#include "../../decomp/include/item-banks.h"
#include "../../decomp/include/stored-items.h"
#include "../../decomp/include/options.h"
#include "../../decomp/include/map.h"
#include "../../decomp/include/runtime-globals.h"

extern int GetItCount(const Item *), GetIdleSlotNum(void), CanSave(void);
extern int getItemKind(int,unsigned,int), GetItemCount(unsigned,unsigned);
extern unsigned char SuddenQuestData[30][4];

static int per_slot(void) {
    int slot = SelectedSaveSlot;
    return port_mods_filter_int("storage_file",0,1,&slot) == 1;
}
static int storage_read(ExtraInventoryBank *data,int slot) {
    char path[GAME_PATH];
    if (!game_file_path(path,slot ? "%s/exinven%u.dat" : "%s/exinven.dat",SelectedSaveSlot)) return -1;
    struct stat st;
#ifdef _WIN32
    if (stat(path,&st))
#else
    if (lstat(path,&st))
#endif
        return errno == ENOENT ? 0 : -1;
    if (!S_ISREG(st.st_mode) || st.st_size != sizeof *data) return -1;
    FILE *f = fopen(path,"rb");
    if (!f) return -1;
    int ok = fread(data,1,sizeof *data,f)==sizeof *data && fgetc(f)==EOF && !ferror(f);
    fclose(f);
    return ok ? 1 : -1;
}
static int storageError;
int port_game_storage_error(void) { return storageError; }
int port_game_storage(int save) {
    char path[GAME_PATH];
    storageError = 0;
    if (!per_slot()) return 0;
    if (!game_file_path(path,"%s/exinven%u.dat",SelectedSaveSlot)) goto fail;
    if (save) {
        if (!game_publish(path,&ExinvenData,sizeof ExinvenData,0)) goto fail;
    } else {
        ExtraInventoryBank bank = {0};
        int found = storage_read(&bank,1);
        if (found < 0) goto fail;
        if (!found && (storage_read(&bank,0)<0 || !game_publish(path,&bank,sizeof bank,1))) goto fail;
        ExinvenData = bank;
    }
    return 1;
fail:
    storageError = 1;
    port_game_message("Cannot access per-save Storage");
    return 1;
}

static uint32_t word(const unsigned char *p) {
    uint32_t v;
    memcpy(&v,p,4);
    return v;
}
/* 1 when rewards may still be pending for the slot. 0.1.x wrote saveN.pending even for an empty
   queue: admit only the canonical empty CPPQ inside an intact CPRJ, or a missing file. */
int port_game_pending(void) {
    char path[GAME_PATH];
    struct stat st;
    if (tempsaveditemcount || !game_file_path(path,"%s/.pending-reward-journal",SelectedSaveSlot) ||
        !stat(path,&st) || errno!=ENOENT || !game_file_path(path,"%s/save%u.pending",SelectedSaveSlot)) return 1;
    FILE *f = fopen(path,"rb");
    if (!f) return errno != ENOENT;
    unsigned char packet[8192];
    size_t n = fread(packet,1,sizeof packet,f);
    int bad = ferror(f);
    fclose(f);
    if (bad || n >= sizeof packet || n < 16+150+16+4 || memcmp(packet,"CPRJ\1",5) ||
        packet[5]!=SelectedSaveSlot || packet[6] || packet[7] || word(packet+8)!=n-186 ||
        word(packet+12)!=16 || word(packet+16)!=word(packet+8) ||
        crc32(0,packet,n-4)!=word(packet+n-4)) return 1;
    unsigned char *q = packet+n-20;
    return memcmp(q,"CPPQ\1\0\0\0\0\0\20\0",12) || crc32(0,q,12)!=word(q+12);
}

typedef struct Offer {
    Player player;
    QuestStorage quests;
    EntityBank actors;
    OptionsStorage options;
    ExtraInventoryBank bank;
    int slot, map, perSlot, source;
    unsigned char definition[255];
} Offer;
static Offer offer;
static int live;
void port_game_recovery_cancel(void) { live = 0; }

/* Item offset fields wrap beyond 64 KiB. Walk payload lengths as the
   original loader does. */
static int inventory_valid(Offer *o) {
    unsigned char known[34][256] = {{0}};
    for (int i=0;i<=8;i++) {
        char path[64];
        snprintf(path,sizeof path,"assets/data/item%d.dat",i);
        long length;
        unsigned char *data = apk_read(path,&length);
        if (!data || length<5) { free(data); return 0; }
        /* ZIPW is inside the APK entry. Keep the game's FilePoint untouched. */
        if (length>=8 && !memcmp(data+4,"ZIPW",4)) {
            uLongf size=word(data);
            unsigned char *expanded=size<=1024*1024 ? malloc(size) : NULL;
            int ok=expanded && uncompress(expanded,&size,data+8,length-8)==Z_OK &&
                size==word(data) && size>=5;
            free(data);
            if (!ok) { free(expanded); return 0; }
            data=expanded;
            length=(long)size;
        }
        unsigned pos = data[1]+256u*data[2], start=pos;
        for (unsigned j=3; j<start && start<=(unsigned)length; j+=4) {
            unsigned size = data[j];
            if (size<24 || pos+size>(unsigned)length) break;
            const unsigned char *r = data+pos;
            if (r[0]<=33 && r[1]+256*r[2]<351) {
                known[r[0]][r[4]]=1;
                if (r[0]==33 && r[4]==149) memcpy(o->definition,r,size);
            }
            pos+=size;
        }
        free(data);
    }
    if (!known[33][149]) return 0;
    for (int i=0;i<250;i++) {
        Item *item = i<125 ? &Xion.record.items[i] : &o->bank.records[i-125];
        if (!item->kind) continue;
        if (item->kind>33 || !known[item->kind][item->number]) return 0;
        if ((i<125 ? (unsigned)GetItCount(item) : item->countCode)>99) return 0;
    }
    return 1;
}

static const char *inspect(Offer *o) {
    PortGameState state;
    port_game_state(&state);
    if (state.menu!=2 || !state.ended || state.fading || state.blocked || state.dungeon ||
        Xion.record.questAction || CanSave() || port_game_pending()) return "Recovery context unavailable";
    for (int i=0;i<5;i++)
        if (gPopup[i] || PopupReadyFrame[i]) return "Close other windows first";
    QuestRecord *q = &Quest.records[0];
    C2rQuestRecoveryEvent event = {.size=sizeof event,.version=C2R_QUEST_RECOVERY_VERSION,
        .phase=C2R_QUEST_RECOVERY_QUERY,.snapshot={sizeof event.snapshot,C2R_QUEST_RECOVERY_VERSION,
        Xion.record.mainQuest,q->primaryType,q->primaryA,q->primaryB,q->primaryC,q->required}};
    port_mods_event(C2R_QUEST_RECOVERY_EVENT,&event);
    if (!event.available || event.rule.quantity!=1 || event.rule.kind!=33 || event.rule.id!=149 ||
        event.rule.main_progress!=70 || strcmp(event.rule.key,"ralph-helmet-main70"))
        return "No recovery available for this quest";
    if (q->current<q->required && q->alternateNpc==255 && q->alternateJob==255)
        return "Grant would automatically hand in the quest";
    for (int i=0;i<30;i++)
        if (SuddenQuestData[i][0]==2 && SuddenQuestData[i][1]==149) return "Unexpected sudden quest effect";
    for (int i=0;i<5;i++) if (Xion.record.bagCapacity[i]>25) return "Invalid carried capacity";
    o->slot=SelectedSaveSlot;
    o->map=cumap.id;
    o->perSlot=per_slot();
    o->source=storage_read(&o->bank,o->perSlot);
    if (o->perSlot && !o->source && (o->source=storage_read(&o->bank,0))==1) o->source=2;
    if (o->source<0) return "Storage inaccessible";
    for (int i=0;i<125;i++) {
        Item *a=&Xion.record.items[i], *b=&o->bank.records[i];
        if ((a->kind==33 && a->number==149) || (b->kind==33 && b->number==149))
            return "Item already carried or stored";
    }
    if (GetIdleSlotNum()<0) return "No free unlocked carried slot";
    if (!inventory_valid(o)) return "Invalid item identity or count";
    o->player=Xion.record;
    o->quests=Quest;
    o->actors=gEntity;
    o->options=MyOption;
    return NULL;
}

int port_game_recovery_review(char *message,size_t size) {
    memset(&offer,0,sizeof offer);
    const char *error=inspect(&offer);
    live=!error;
    snprintf(message,size,"%s",error ? error : "Replace Ralph's Helmet and save?");
    return live;
}
int port_game_recovery_confirm(char *message,size_t size) {
    static Offer check;
    int issued=live;
    live=0;
    memset(&check,0,sizeof check);
    if (!issued || inspect(&check) || memcmp(&check,&offer,sizeof offer)) {
        snprintf(message,size,"Recovery offer changed");
        return 0;
    }
    long long seed=Next_Seed;
    int slot=getItemKind(33,149,1);
    int ok=(unsigned)slot<125 && GetItemCount(33,149)==1 && !tempsaveditemcount;
    if (ok) {
        check.player.items[slot]=Xion.record.items[slot];
        for (int i=0;i<8;i++) {
            QuestRecord *q=&check.quests.records[i];
            if (q->id!=65535 && q->primaryType==5 && q->primaryA==33 && q->primaryB==149 &&
                q->current<q->required) q->current=1;
        }
        ok=!memcmp(&check.player,&Xion.record,sizeof check.player) &&
            !memcmp(&check.quests,&Quest,sizeof Quest) && game_checkpoint();
    }
    if (!ok) {
        Xion.record=offer.player;
        gEntity=offer.actors;
        Quest=offer.quests;
        Next_Seed=seed;
    }
    snprintf(message,size,"%s",ok ? "Recovery saved" : "Recovery rejected and rolled back");
    return ok;
}
