/* Merchant adapter for the unchanged bulk_sell built-in. The mod owns marks.
   The host owns the frozen inventory, price checks and one-shot popup. */
#include "game-files.h"
#include "port-mods.h"
#include <stdio.h>
#include <string.h>
#define C2R_PORT 1
#include "../../decomp/include/entity.h"
#include "../../decomp/include/geometry.h"
#include "../../decomp/include/item-state.h"
#include "../../decomp/include/map.h"
#include "../../decomp/include/menu.h"
#include "../../decomp/include/menu-state.h"
#include "../../decomp/include/player.h"
#include "../../decomp/include/popup.h"
#include "../../decomp/include/quest.h"
#include "../../decomp/include/runtime-globals.h"
#include "../../decomp/include/text.h"
#include "../../decomp/include/wine-drawing.h"

extern int GetMenuStateVal(int), GetGold(void), GetItCount(const Item *);
extern int getSelectedNpcMenu(int,int), port_game_pending(void);
extern void SetMenuStateVal(int,int), SetpSelectedItem(Item *), TouchSell(int);
extern void AddGold(int), TrashItem(Item *,int), CallPopup(int,int,int), ClosePopup(void);
extern void DrawUIBox24(Image24 *,int,int,int,int,int);
extern void TextDraw_F(const char *,int,int,int,int,int,int);
#define GOLD_LIMIT 1999999999u

typedef struct Merchant {
    C2rMerchantSnapshot view;
    C2rSaleQuote sale;
    C2rItemRemovalRequest requests[125];
    Player before;
    int goldKey, npc, map, slot, modal, popup;
    unsigned marks, presentation;
    int x,y,scale;
    char hint[160];
} Merchant;
static Merchant shop;
static uint64_t serial, clockMs;
static struct {
    int area,x,y,held,cancelled;
    uint64_t start,session,revision;
} press;

static int selling(void) {
    int npc=Xion.record.npc;
    return GetMenuStateVal(0)==12 && (MenuStateDepth==2 || MenuStateDepth==3) &&
        npc>0 && npc<25 && (unsigned)GetMenuStateVal(1)<25 &&
        getSelectedNpcMenu(gEntity.entities[npc].dialogue,GetMenuStateVal(1))==6;
}
static int unchanged(void) {
    Player *a=&shop.before,*b=&Xion.record;
    return shop.view.session && shop.npc==b->npc && shop.slot==SelectedSaveSlot &&
        shop.map==cumap.id && a->gold==b->gold && shop.goldKey==MyGoldKey &&
        !memcmp(a->equipment,b->equipment,sizeof b->equipment) &&
        !memcmp(a->items,b->items,sizeof b->items) &&
        !memcmp(a->bagCapacity,b->bagCapacity,sizeof b->bagCapacity);
}
static C2rMerchantItem describe(unsigned i) {
    const Item *item=&Xion.record.items[i];
    unsigned k=item->kind;
    C2rMerchantItem r={.slot=i,.bag=i/25,.kind=k,.id=item->number,.level=item->level,
        .grade=item->grade,.strength=item->strengthen,.occupied=!!k,
        .quantity=k>=32 ? (unsigned)GetItCount(item) : 1};
    unsigned p=0;
    if (!k) p|=C2R_MERCHANT_EMPTY;
    if (i%25>=Xion.record.bagCapacity[i/25]) p|=C2R_MERCHANT_LOCKED;
    if (!r.quantity || !k) p|=C2R_MERCHANT_KIND;
    for (int j=0;j<10;j++) if (Xion.record.equipment[j]==i) p|=C2R_MERCHANT_EQUIPPED;
    if (k && k<32) {
        if (r.grade>=3) p|=C2R_MERCHANT_GRADE;
        if (r.strength) p|=C2R_MERCHANT_STRENGTH;
        if (item->options[0] || item->options[1] || item->options[2]) p|=C2R_MERCHANT_ENCHANT;
        if (item->prefix || item->prefixValue) p|=C2R_MERCHANT_PREFIX;
        if (item->flags!=255) p|=C2R_MERCHANT_SET;
    }
    if (!memchr(item->name,0,sizeof item->name)) p|=C2R_MERCHANT_NAME;
    else memcpy(r.name,item->name,sizeof item->name);
    uint64_t price=item->price;
    if (k>=32 && k<=34) price*=r.quantity;
    if (price>UINT32_MAX-3) p|=C2R_MERCHANT_PRICE;
    else r.price=(price+3)/4;
    r.protection=p;
    r.eligible=!(p & ~C2R_MERCHANT_VALUABLE);
    if (!r.eligible) snprintf(r.reason,sizeof r.reason,"%s",
        !k ? "Empty" : p&C2R_MERCHANT_LOCKED ? "Locked bag cell" :
        p&C2R_MERCHANT_NAME ? "Invalid item name" : p&C2R_MERCHANT_PRICE ?
        "Unsupported item price" : "Invalid item quantity");
    return r;
}
static int refresh(void) {
    if (!selling()) return 0;
    C2rMerchantSnapshot *s=&shop.view;
    unsigned bag=GetMenuStateVal(2),cell=MenuStateDepth==3 ? GetMenuStateVal(3) : 0;
    if (bag>=5 || cell>=Xion.record.bagCapacity[bag] || (unsigned)GetGold()>GOLD_LIMIT) return 0;
    for (int i=0;i<5;i++) if (Xion.record.bagCapacity[i]>25) return 0;
    for (int i=0;i<10;i++)
        if (Xion.record.equipment[i]!=255 && Xion.record.equipment[i]>=125) return 0;
    if (!unchanged()) {
        if (!s->session || shop.slot!=SelectedSaveSlot || shop.npc!=Xion.record.npc || shop.map!=cumap.id)
            s->session=++serial;
        s->revision=++serial;
        s->size=sizeof *s;
        s->version=C2R_MERCHANT_VERSION;
        s->gold=GetGold();
        for (int i=0;i<5;i++) s->capacities[i]=Xion.record.bagCapacity[i];
        for (int i=0;i<125;i++) s->items[i]=describe(i);
        shop.before=Xion.record;
        shop.goldKey=MyGoldKey;
        shop.slot=SelectedSaveSlot;
        shop.npc=Xion.record.npc;
        shop.map=cumap.id;
        shop.sale.id=0;
    }
    s->depth=MenuStateDepth;
    s->active_bag=bag;
    s->cursor=cell;
    return 1;
}
static void deny(void *context,const char *reason) {
    int *denied=context;
    if (!*denied) port_game_notice(reason,6);
    *denied=1;
}
static int protected_items(unsigned phase,unsigned count) {
    C2rItemRemovalSnapshot s={.size=sizeof s,.version=C2R_ITEM_REMOVAL_VERSION,
        .main_progress=(unsigned short)Xion.record.mainQuest};
    for (unsigned i=0;i<125;i++) {
        C2rMerchantItem *r=&shop.view.items[i];
        s.items[i]=(C2rItemRemovalItem){i,r->kind,r->id,r->quantity,i%25<shop.view.capacities[i/25]};
    }
    for (unsigned i=0;i<8;i++) {
        QuestRecord *q=&Quest.records[i];
        s.quests[i]=(C2rItemRemovalQuest){i,q->id,q->primaryType,q->primaryA,q->primaryB,
            q->primaryC,q->required,q->current};
    }
    int denied=0;
    C2rItemRemovalEvent event={sizeof event,C2R_ITEM_REMOVAL_VERSION,C2R_ITEM_REMOVAL_BULK_SALE,
        phase,&s,shop.requests,count,&denied,deny};
    port_mods_event("item_removal_policy",&event);
    return denied;
}
static C2rMerchantStatus quote(void *ctx,uint64_t session,uint64_t revision,
                               const uint32_t *slots,size_t n,C2rSaleQuote *out) {
    shop.sale.id=0;
    if (!shop.modal || !unchanged() || shop.view.session!=session || shop.view.revision!=revision)
        return C2R_MERCHANT_STALE;
    if (!slots || !out || !n || n>125) return C2R_MERCHANT_INVALID;
    if (port_game_pending()) return C2R_MERCHANT_PENDING;
    C2rSaleQuote q={.size=sizeof q,.version=C2R_MERCHANT_VERSION,.count=n};
    unsigned char used[125]={0};
    for (size_t i=0;i<n;i++) {
        unsigned slot=slots[i];
        if (slot>=125 || used[slot]++) return C2R_MERCHANT_INVALID;
        C2rMerchantItem *r=&shop.view.items[slot];
        if (!r->eligible) return C2R_MERCHANT_PROTECTED;
        shop.requests[i]=(C2rItemRemovalRequest){slot,r->quantity};
        q.total+=r->price;
        if (r->protection&C2R_MERCHANT_VALUABLE) q.valuable_count++;
        if (r->kind>=32) { q.stack_count++; q.stack_quantity+=r->quantity; }
    }
    if (shop.view.gold+q.total>GOLD_LIMIT) return C2R_MERCHANT_GOLD_LIMIT;
    if (protected_items(C2R_ITEM_REMOVAL_PREVIEW,n)) return C2R_MERCHANT_PROTECTED;
    q.id=++serial;
    *out=shop.sale=q;
    return C2R_MERCHANT_OK;
}
static C2rMerchantStatus commit(void *ctx,uint64_t id,C2rSaleQuote *out) {
    C2rSaleQuote q=shop.sale;
    shop.sale.id=0;
    if (!id || id!=q.id || !shop.modal || shop.popup!=11 || !selling() ||
        !unchanged() || port_game_pending()) return C2R_MERCHANT_STALE;
    if (protected_items(C2R_ITEM_REMOVAL_COMMIT,q.count)) return C2R_MERCHANT_PROTECTED;
    long long seed=Next_Seed;
    QuestStorage quests=Quest;
    for (unsigned i=0;i<q.count;i++) {
        unsigned slot=shop.requests[i].slot;
        AddGold(shop.view.items[slot].price);
        TrashItem(&Xion.record.items[slot],shop.requests[i].quantity);
    }
    if ((unsigned)GetGold()!=shop.view.gold+q.total) {
        Xion.record=shop.before;
        Quest=quests;
        MyGoldKey=shop.goldKey;
        Next_Seed=seed;
        return C2R_MERCHANT_REFUSED;
    }
    *out=q;
    return C2R_MERCHANT_OK;
}
static C2rMerchantStatus cancel(void *ctx) { shop.sale.id=0; return C2R_MERCHANT_OK; }
static C2rMerchantStatus claim(void *ctx,int on) {
    if (on && (gPopup[0] || port_game_pending())) return C2R_MERCHANT_BUSY;
    shop.modal=on;
    return cancel(ctx);
}
static C2rMerchantStatus popup(void *ctx,unsigned kind) {
    if (!shop.modal || (kind==11 && !shop.sale.id)) return C2R_MERCHANT_STALE;
    if (shop.popup && gPopup[0]==shop.popup) ClosePopup();
    shop.popup=0;
    if (kind) {
        if (gPopup[0]) return C2R_MERCHANT_BUSY;
        CallPopup(kind,1,0);
        PopupState.values[0]=1;
        shop.popup=kind;
    }
    return C2R_MERCHANT_OK;
}
static void mark(void *ctx,unsigned cell) { if (cell<25) shop.marks|=1u<<cell; }
static void hint(void *ctx,const char *text) { snprintf(shop.hint,sizeof shop.hint,"%s",text); }
static int dispatch(C2rMerchantOp op,int key) {
    C2rMerchantEvent e={.size=sizeof e,.version=C2R_MERCHANT_VERSION,.op=op,.key=key,
        .snapshot=shop.view.session ? &shop.view : NULL,.quote=quote,.commit=commit,
        .cancel=cancel,.claim_modal=claim,.popup=popup,.popup_kind=shop.popup,
        .choice=PopupState.values[0],.mark=mark,.hint=hint,.now_ms=clockMs};
    port_mods_event("merchant",&e);
    if (op==C2R_MERCHANT_DRAW) shop.presentation=e.presentation;
    return e.handled;
}
int port_game_sell_key(int key,int dialog) {
    if (!port_game_enabled("bulk_sell") || (dialog && (!shop.popup || gPopup[0]!=shop.popup))) return 0;
    if (!refresh()) return shop.modal;
    return dispatch(C2R_MERCHANT_ACTION,key);
}
int port_game_sell_text(char *text,int size) {
    if (shop.popup!=11 || !shop.sale.id) return 0;
    C2rSaleQuote q=shop.sale;
    char valuable[80]="",stacks[80]="";
    if (q.valuable_count) snprintf(valuable,sizeof valuable,"incl. %u valuable item%s\\n",
        q.valuable_count,q.valuable_count==1?"":"s");
    if (q.stack_count) snprintf(stacks,sizeof stacks,"incl. %u stack%s (%u pcs)\\n",
        q.stack_count,q.stack_count==1?"":"s",q.stack_quantity);
    snprintf(text,size,"%u items:|06%llu Gold|\\n%s%s%s",q.count,(unsigned long long)q.total,
        valuable,stacks,ppStr.rows[13]);
    return 1;
}

static void label(const char *text,int x,int y,int scale) {
    TextDraw_F(text,x+RelPos.values[0],y+RelPos.values[1],1,9,scale,1);
}
void port_game_sell_draw(int x,int y,int scale) {
    if (!port_game_enabled("bulk_sell") || gPopup[0] || !refresh()) return;
    shop.x=x; shop.y=y; shop.scale=scale;
    shop.marks=0;
    shop.hint[0]=0;
    dispatch(C2R_MERCHANT_DRAW,0);
    if (!shop.hint[0]) return;
    for (int i=0;i<25;i++) if (shop.marks&(1u<<i))
        WINE_DrawImage24Fastest(&I_MainUI24[109],x+scale*(38+i%5*40)-1,y+scale*(27+i/5*39)-1,getOffScreen());
    int right=x+240*scale+12, top=y+10;
    DrawUIBox24(&I_Default24[8],right,top,136,84,2);
    char title[160];
    snprintf(title,sizeof title,"%s",(shop.presentation&8)?"Cannot select":shop.hint);
    char *total=strchr(title,'(');
    if (total) {
        *total++=0;
        total[strcspn(total,")")]=0;
        label(total,right+68,top+34,1);
    }
    label(title,right+68,top+10,2);
    label("#",right+68,top+58,1);
    if (shop.modal) {
        DrawUIBox24(&I_Default24[8],right,top+94,136,48,2);
        label("Cancel",right+68,top+105,2);
    }
    if (shop.presentation&8) {
        DrawUIBox24(&I_Default24[23],x+10,y+292,460,48,2);
        label(shop.hint,x+240,y+307,1);
    }
    if (shop.presentation&4) {
        DrawUIBox24(&I_Default24[23],x+10,y+176,460,96,2);
        label("Hold an item or tap Select",x+240,y+194,1);
        label("to sell several at once",x+240,y+218,1);
        label("Hold for half a second",x+240,y+242,1);
    }
}

static int hit(int x,int y) {
    int s=shop.scale;
    if (!s) return 0;
    x-=shop.x; y-=shop.y;
    if (x>=240*s+12 && x<240*s+148) {
        if (y>=10 && y<94) return 36;
        if (shop.modal && y>=104 && y<152) return 37;
    }
    if (x<40*s || x>=240*s || y<32*s || y>=227*s) return 0;
    return 11+(y-32*s)/(39*s)*5+(x-40*s)/(40*s);
}
static void focus(int cell) {
    SetMenuStateVal(cell,3);
    SetpSelectedItem(&Xion.record.items[GetMenuStateVal(2)*25+cell]);
}
static void check_hold(void) {
    if (!press.area || press.cancelled || press.held) return;
    if (gPopup[0] || press.session!=shop.view.session || press.revision!=shop.view.revision) {
        press.cancelled=1;
        return;
    }
    int cell=press.area-11;
    if (cell>=25 || clockMs-press.start<500 || !shop.view.items[shop.view.active_bag*25+cell].occupied ||
        (unsigned)cell>=shop.view.capacities[shop.view.active_bag]) return;
    press.held=1;
    focus(cell);
    port_game_sell_key(36,0);
}
void port_game_merchant_tick(uint64_t now) {
    clockMs=now;
    if (!shop.view.session) return;
    if (!port_game_enabled("bulk_sell") || !refresh()) {
        shop.view.session=0;
        dispatch(C2R_MERCHANT_SYNC,0);
        memset(&shop,0,sizeof shop);
        press.area=0;
        return;
    }
    check_hold();
}
int port_game_merchant_input(int event,int x,int y,uint64_t now) {
    if (!shop.view.session || !port_game_enabled("bulk_sell")) return 0;
    clockMs=now;
    if (event==2) {
        press.cancelled=1;
        if (x==35 && !gPopup[0]) return port_game_sell_key(x,0);
    }
    if (event<23 || event>25 || !refresh()) return 0;
    int area=hit(x,y);
    if (event==23) {
        if (!area || gPopup[0]) return 0;
        press.area=area;
        press.x=x; press.y=y;
        press.start=now;
        press.held=press.cancelled=0;
        press.session=shop.view.session; press.revision=shop.view.revision;
        return 1;
    }
    if (!press.area) return 0;
    long long dx=x-press.x,dy=y-press.y;
    if (area!=press.area || dx*dx+dy*dy>144) press.cancelled=1;
    check_hold();
    if (event==24) {
        press.area=0;
        if (!press.held && !press.cancelled) {
            if (area>=36) port_game_sell_key(area==36?37:-16,0);
            else if ((unsigned)(area-11)<shop.view.capacities[shop.view.active_bag]) {
                if (shop.modal) { focus(area-11); port_game_sell_key(-5,0); }
                else TouchSell(area);
            }
        }
    }
    return 1;
}
