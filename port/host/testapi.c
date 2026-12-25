/* test API for the exact-source port (host code; enabled by --testapi, off by default).
   State is read from the original globals through the matched headers, compiled
   with C2R_PORT=1 so record layouts agree with the game objects on i386 and x86_64. Commands that change game
   state run between two ticks and call the game's own functions where one exists. Nothing in decomp/ changes.

   Readout-only use (state, peek, --testapi-state) never writes game memory: replays keep their hashes. */
#include "testapi.h"
#include <errno.h>
#include <execinfo.h>
#include <fcntl.h>
#include <signal.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/prctl.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#include <zlib.h>

#define C2R_PORT 1
#include "../../decomp/include/dungeon.h"
#include "../../decomp/include/entity.h"
#include "../../decomp/include/event-globals.h"
#include "../../decomp/include/event-state.h"
#include "../../decomp/include/item-tables.h"
#include "../../decomp/include/map.h"
#include "../../decomp/include/map-move.h"
#include "../../decomp/include/menu.h"
#include "../../decomp/include/player.h"
#include "../../decomp/include/popup.h"
#include "../../decomp/include/quest.h"
#include "../../decomp/include/selected-items.h"
#include "../../decomp/include/skill.h"
#include "../../decomp/include/world-globals.h"

/* Original functions (matched source). */
extern void SetMapMovewithFade(int map, int facing, int x, int y, int fade);
extern void SetCompleteSubQuest(int id);
extern int LoadSubQuest(int id);
extern int getItemKind(int kind, unsigned number, int count);
extern int GetLevelExp(int level);
extern void UpdateCharacterData(void);
extern void SetMenuStateVal(int menu, int value);
extern void SetAttackEnemy(int attacker, int damage);
extern int LoadSubQuestEvent(int id, int mode);
extern unsigned char NetProcessing;
extern int GetGold(void);                       /* GetValDECODE(Xion.words[0], MyGoldKey), pure */
extern int SetValENCODE(int *slot, int value); /* draws WINE_RAND for the new key */
extern int MyGoldKey;
extern long long Next_Seed; /* WINE_RAND's state (decomp/data/module-01.c) */
extern int gMapMoveCount;
extern unsigned char SelectedShortCut; /* hotbar page 0/1, 100+ while the page slides */
extern int GetItemSlotNum(int kind, int number);
extern void SetShortCut(int slot, unsigned char kind, unsigned char number, unsigned short icon);
struct TestapiDropRow { /* DropItem (decomp/module-11/check-drop-item.c), 54 bytes */
    unsigned short x, y, timer;
    unsigned char body[40];
    unsigned char kind, unk_2f, number, unk_31, strengthen, unk_33, unk_34, unk_35;
};
extern struct TestapiDropRow DropItem[];

/* Host (main.c). */
extern void port_tick(void);
extern const unsigned short *port_framebuffer(void);
extern unsigned long long port_ticks(void);
extern unsigned long long port_virtual_ms(void);
extern int port_write_png(const char *path);
extern const char *port_out_dir(void);

/* A file name without a directory part goes into --out. */
static const char *out_path(const char *name, char *buf, size_t size) {
    if (strchr(name, '/')) return name;
    snprintf(buf, size, "%s/%s", port_out_dir(), name);
    return buf;
}

int testapi_enabled, testapi_speed = 1;
static int stateEvery, hangSeconds = 30, stallTicks, stallQuit, stallFb, strict, rssEvery = 500, rssLimitMb, pipeMode;
static int god, traceEnts;
static long rssKb, peakRssKb;

/* ---- shared table (snapshots and the root's role) --------------------------------------------- */
typedef struct Shared {
    pid_t root, active;
    volatile int done, code;
    int count;
    struct { char name[48]; pid_t pid; int used; } snaps[64];
} Shared;
static Shared *shared;
static int isRoot = 1;

/* ---- output -------------------------------------------------------------------------------- */
static char out[1 << 17];
static size_t outLen;
static void put(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
static void put(const char *fmt, ...) {
    va_list ap;
    int n;
    if (outLen >= sizeof out - 1) return;
    va_start(ap, fmt);
    n = vsnprintf(out + outLen, sizeof out - outLen, fmt, ap);
    va_end(ap);
    if (n > 0) outLen += (size_t)n < sizeof out - outLen ? (size_t)n : sizeof out - outLen - 1;
}
static void put_string(const char *s, size_t max) {
    size_t i;
    put("\"");
    for (i = 0; i < max && s[i]; i++) {
        unsigned char c = (unsigned char)s[i];
        if (c == '"' || c == '\\') put("\\%c", c);
        else if (c < 32 || c >= 127) put("\\u%04x", c);
        else put("%c", c);
    }
    put("\"");
}
static void flush_line(void) {
    out[outLen++] = '\n';
    fwrite(out, 1, outLen, stdout);
    fflush(stdout);
    outLen = 0;
}
/* Signal-safe variant: write(2) instead of stdio. */
static void flush_line_raw(void) {
    out[outLen++] = '\n';
    if (write(1, out, outLen) < 0) {}
    outLen = 0;
}

/* ---- state ---------------------------------------------------------------------------------- */
static unsigned long framebuffer_sum(void) {
    extern int port_width(void); /* 800 unless --width (viewport.h) */
    return adler32(0, (const unsigned char *)port_framebuffer(), (uInt)(port_width() * 480 * 2));
}
static void sample_rss(void) {
    FILE *f = fopen("/proc/self/statm", "r");
    long size, resident;
    if (f && fscanf(f, "%ld %ld", &size, &resident) == 2) {
        rssKb = resident * (sysconf(_SC_PAGESIZE) / 1024);
        if (rssKb > peakRssKb) peakRssKb = rssKb;
    }
    if (f) fclose(f);
}
static int is_dead(void) { return MenuState.records[0].value == 16 || gEntity.entities[0].health <= 0; }
/* Hotbar slots (bit 0-4 page 0, bit 5-9 page 1) whose skill is on cooldown. */
static int hotbar_cooling(void) {
    int slot, bits = 0;
    for (slot = 0; slot < 10; slot++) {
        int number = ShortCutInfoNumber[slot];
        if (ShortCutInfoKind[slot] == 1 && number < 250 && number % 50 < gSkillCount[number / 50] &&
            pSkill.groups[number / 50][number % 50].cooldown)
            bits |= 1 << slot;
    }
    return bits;
}

static int enemy_count(void) {
    int i, n = 0;
    for (i = 1; i < gEntityCount && i < 25; i++)
        /* GetEntityKindGroup: type 1..13 = enemies (group 2), 0/200 = player side, 255 = NPC. */
        if (gEntity.entities[i].type >= 1 && gEntity.entities[i].type <= 13 && gEntity.entities[i].health > 0) n++;
    return n;
}
static int drop_count(void) {
    int i, n = 0;
    for (i = 0; i < 15; i++) n += DropItem[i].kind != 0;
    return n;
}
static int quest_active(int id) {
    int i;
    for (i = 0; i < 8; i++)
        if (Quest.records[i].id == id && id != 65535) return 1;
    return 0;
}
static int quest_done(int id) {
    return id >= 0 && id < 320 && (Xion.record.completedQuests[id >> 3] >> (id & 7) & 1);
}
static int item_count(int kind, int number) {
    int i, n = 0;
    for (i = 0; i < 125; i++)
        if (Xion.record.items[i].kind == kind && (number < 0 || Xion.record.items[i].number == number))
            n += Xion.record.items[i].countCode ? Xion.record.items[i].countCode : 1;
    return n;
}

/* Named scalars: state fields, predicates and peek. */
static int scalar(const char *name, long *value) {
    const Entity *p = &gEntity.entities[0];
    long v;
    if (!strcmp(name, "tick")) v = (long)port_ticks();
    else if (!strcmp(name, "ms")) v = (long)(port_virtual_ms() % 1000000000ull);
    else if (!strcmp(name, "menu")) v = MenuState.records[0].value;
    else if (!strcmp(name, "menuSel")) v = MenuState.records[0].selection;
    else if (!strcmp(name, "menuDepth")) v = MenuStateDepth;
    else if (!strcmp(name, "popup")) v = gPopup[0];
    else if (!strcmp(name, "map")) v = cumap.id;
    else if (!strcmp(name, "mapW")) v = cumap.width;
    else if (!strcmp(name, "mapH")) v = cumap.height;
    else if (!strcmp(name, "mapKind")) v = cumap.kind;
    else if (!strcmp(name, "nextMap")) v = Xion.record.map;
    else if (!strcmp(name, "fade")) v = Xion.record.fade;
    else if (!strcmp(name, "x")) v = p->x;
    else if (!strcmp(name, "y")) v = p->y;
    else if (!strcmp(name, "tx")) v = p->x / 20;
    else if (!strcmp(name, "ty")) v = p->y / 20;
    else if (!strcmp(name, "facing")) v = p->facing;
    else if (!strcmp(name, "ai")) v = p->aiState;
    else if (!strcmp(name, "aiSub")) v = p->aiSubState;
    else if (!strcmp(name, "hp")) v = p->health;
    else if (!strcmp(name, "hpMax")) v = p->maximumHealth;
    else if (!strcmp(name, "mp")) v = (long)Xion.record.mana;
    else if (!strcmp(name, "mpMax")) v = (long)Xion.record.maxMana;
    else if (!strcmp(name, "level")) v = p->level;
    else if (!strcmp(name, "exp")) v = Xion.record.levelExperience;
    else if (!strcmp(name, "expNext")) v = Xion.record.nextLevelExperience;
    else if (!strcmp(name, "gold")) v = GetGold();
    else if (!strcmp(name, "expTotal")) v = Xion.record.totalExperience;
    else if (!strcmp(name, "job")) v = Xion.record.job;
    else if (!strcmp(name, "jobAdv")) v = Xion.record.jobAdvancement;
    else if (!strcmp(name, "weaponKind")) v = Xion.record.weaponKind;
    else if (!strcmp(name, "rebirth")) v = Xion.record.rebirth;
    else if (!strcmp(name, "rebirthLevel")) v = Xion.record.rebirthLevel;
    else if (!strcmp(name, "extreme")) v = Xion.record.extreme;
    else if (!strcmp(name, "attrPoints")) v = Xion.record.attributePoints;
    else if (!strcmp(name, "skillPoints")) v = Xion.record.skillPoints;
    else if (!strcmp(name, "dead")) v = is_dead();
    else if (!strcmp(name, "mainQuest")) v = Xion.record.mainQuest;
    else if (!strcmp(name, "questAction")) v = Xion.record.questAction;
    else if (!strcmp(name, "event")) v = (int)Xion.record.event;
    else if (!strcmp(name, "eventFlags")) v = (long)Xion.record.eventFlags;
    else if (!strcmp(name, "npc")) v = Xion.record.npc;
    else if (!strcmp(name, "eventOn")) v = nEventFlag != 0;
    else if (!strcmp(name, "eventFlag")) v = nEventFlag;
    else if (!strcmp(name, "eventKind")) v = EventScriptKind;
    else if (!strcmp(name, "eventPos")) v = EventScriptPos;
    else if (!strcmp(name, "eventLen")) v = EventScriptLength;
    else if (!strcmp(name, "dialog")) v = dialogpos;
    else if (!strcmp(name, "net")) v = NetProcessing;
    else if (!strcmp(name, "dungeon")) v = MyDungeon.active;
    else if (!strcmp(name, "enemies")) v = enemy_count();
    else if (!strcmp(name, "drops")) v = drop_count();
    else if (!strcmp(name, "hotbar")) v = SelectedShortCut;
    else if (!strcmp(name, "hotbarCooling")) v = hotbar_cooling();
    else if (!strcmp(name, "entities")) v = gEntityCount;
    else if (!strcmp(name, "exitCount")) v = gMapMoveCount;
    else if (!strcmp(name, "rssKb")) v = rssKb;
    else if (!strcmp(name, "fb")) v = (long)framebuffer_sum();
    else return 0;
    *value = v;
    return 1;
}
static const char *const briefFields[] = {
    "tick", "ms", "menu", "menuSel", "menuDepth", "popup", "map", "mapW", "mapH", "mapKind", "nextMap", "fade",
    "x", "y", "facing", "ai", "aiSub", "hp", "hpMax", "mp", "mpMax", "level", "exp", "expNext", "expTotal", "gold", "job",
    "jobAdv", "rebirth", "dead", "mainQuest", "questAction", "event", "eventOn", "eventKind", "eventPos",
    "eventLen", "dialog", "net", "dungeon", "enemies", "drops", "entities", "exitCount", "rssKb"};

static void put_state(int brief) {
    unsigned i;
    long v;
    put("{\"ev\":\"state\"");
    for (i = 0; i < sizeof briefFields / sizeof *briefFields; i++)
        if (scalar(briefFields[i], &v)) put(",\"%s\":%ld", briefFields[i], v);
    put(",\"fb\":\"%08lx\"", framebuffer_sum());
    put(",\"menuStack\":[");
    for (i = 0; i <= (unsigned)MenuStateDepth && i < 10; i++) put("%s%d", i ? "," : "", MenuState.records[i].value);
    put("]");
    if (brief && traceEnts) {
        /* --testapi-trace: the random state and every entity row in each brief line, to bisect
           arch or build divergences tick by tick. Readout only. */
        int s;
        put(",\"seed\":\"%016llx\",\"ents\":[", (unsigned long long)Next_Seed);
        for (s = 0; s < gEntityCount && s < 25; s++) {
            const Entity *e = &gEntity.entities[s];
            put("%s[%d,%u,%u,%d,%u,%u,%d,%d,%d,%d,%d,%u,%u,%u]", s ? "," : "", s, e->type, e->partKind, e->id,
                e->aiState, e->aiSubState, e->x, e->y, e->health, e->maximumHealth, e->level, e->kind,
                e->weaponKind, e->facing);
        }
        put("]");
    }
    if (!brief) {
        int s, first = 1;
        put(",\"quests\":[");
        for (s = 0; s < 8; s++) {
            const QuestRecord *q = &Quest.records[s];
            if (q->id == 65535 || (s && q->id == 0)) continue;
            put("%s{\"slot\":%d,\"id\":%u,\"main\":%u,\"type\":%u,\"map\":%u,\"a\":%u,\"b\":%u,\"c\":%u,"
                "\"npc\":%u,\"job\":%u,\"altType\":%u,\"altA\":%u,\"altNpc\":%u,\"altJob\":%u,\"altMap\":%u,"
                "\"req\":%u,\"cur\":%u,\"altReq\":%u,\"next\":%u,\"name\":",
                first ? "" : ",", s, q->id, q->mainQuest, q->primaryType, q->primaryMap, q->primaryA, q->primaryB,
                q->primaryC, q->npc, q->job, q->alternateType, q->alternateA, q->alternateNpc, q->alternateJob,
                q->alternateMap, q->required, q->current, q->alternateRequired, q->nextQuest);
            put_string(q->name, sizeof q->name);
            put("}");
            first = 0;
        }
        put("],\"completed\":[");
        for (s = 0, first = 1; s < 320; s++)
            if (quest_done(s)) put("%s%d", first ? "" : ",", s), first = 0;
        put("],\"inv\":{\"items\":[");
        for (s = 0, first = 1, i = 0; s < 125; s++) {
            const Item *it = &Xion.record.items[s];
            if (!it->kind) continue;
            put("%s[%d,%u,%u,%u,%u,%u]", first ? "" : ",", s, it->kind, it->grade, it->number, it->strengthen,
                it->countCode);
            first = 0;
            i++;
        }
        put("],\"n\":%u},\"equip\":[", i);
        for (s = 0; s < 10; s++) put("%s%u", s ? "," : "", Xion.record.equipment[s]);
        put("],\"ents\":[");
        for (s = 0; s < gEntityCount && s < 25; s++) {
            const Entity *e = &gEntity.entities[s];
            put("%s[%d,%u,%u,%d,%u,%u,%d,%d,%d,%d,%d,%u,%u,%u]", s ? "," : "", s, e->type, e->partKind, e->id,
                e->aiState, e->aiSubState, e->x, e->y, e->health, e->maximumHealth, e->level, e->kind,
                e->weaponKind, e->facing);
        }
        put("],\"exits\":[");
        for (s = 0; s < gMapMoveCount && s < 10; s++) {
            const MapMove *m = &gMapMove.records[s];
            put("%s[%u,%u,%u,%u,%u,%u,%u,%u,%u,%u]", s ? "," : "", m->destination, m->x, m->y, m->width, m->height,
                m->facing, m->destinationKind, m->destinationX, m->destinationY, m->gate);
        }
        put("],\"drops\":[");
        for (s = 0, first = 1; s < 15; s++)
            if (DropItem[s].kind)
                put("%s[%u,%u,%u,%u]", first ? "" : ",", DropItem[s].x, DropItem[s].y, DropItem[s].kind,
                    DropItem[s].number),
                    first = 0;
        put("],\"peakRssKb\":%ld", peakRssKb);
    }
    put("}");
}
static void print_state(int brief) {
    put_state(brief);
    flush_line();
}

/* ---- detectors ------------------------------------------------------------------------------ */
static volatile int inTick;
static volatile time_t tickStarted;
static unsigned long lastPrint;
static unsigned long long stallSince;
static unsigned long stallPrint;
static int stalled;

static void kill_parked(void) {
    int i;
    if (!shared) return;
    for (i = 0; i < shared->count; i++)
        if (!shared->snaps[i].used && shared->snaps[i].pid > 0) kill(shared->snaps[i].pid, SIGKILL);
}
static void report_done(int code) {
    if (shared) shared->code = code, shared->done = 1;
    if (isRoot) kill_parked();
}

static time_t wall(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec;
}
static void on_alarm(int sig) {
    void *frames[64];
    int n;
    (void)sig;
    /* time() is the host's virtual clock override: the watchdog uses the monotonic clock. */
    if (!inTick || hangSeconds <= 0 || wall() - tickStarted < hangSeconds) return;
    put("{\"ev\":\"hang\",\"seconds\":%d,\"state\":", hangSeconds);
    put_state(1);
    put("}");
    flush_line_raw();
    if (write(2, "\n*** hang; backtrace:\n", 22) < 0) {}
    n = backtrace(frames, 64);
    backtrace_symbols_fd(frames, n, 2);
    report_done(124);
    _exit(124);
}
static void arm_watchdog(void) {
    struct itimerval it = {{1, 0}, {1, 0}};
    struct sigaction sa;
    if (hangSeconds <= 0) return;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = on_alarm;
    sa.sa_flags = SA_RESTART;
    sigaction(SIGALRM, &sa, NULL);
    setitimer(ITIMER_REAL, &it, NULL);
}

void testapi_crash(int sig) {
    put("{\"ev\":\"crash\",\"signal\":%d,\"state\":", sig);
    put_state(1);
    put("}");
    flush_line_raw();
    report_done(128 + sig);
}

static unsigned long fingerprint(void) {
    unsigned i;
    long v;
    /* Game state only (an animated screen is not progress); --testapi-stall-fb adds the frame. */
    unsigned long h = stallFb ? framebuffer_sum() : 0;
    for (i = 0; i < sizeof briefFields / sizeof *briefFields; i++)
        if (strcmp(briefFields[i], "tick") && strcmp(briefFields[i], "ms") && strcmp(briefFields[i], "rssKb") &&
            scalar(briefFields[i], &v))
            h = h * 1000003ul ^ (unsigned long)v;
    return h;
}

void testapi_tick_begin(void) {
    tickStarted = wall();
    inTick = 1;
    if (god && gEntity.entities[0].health < gEntity.entities[0].maximumHealth)
        gEntity.entities[0].health = gEntity.entities[0].maximumHealth;
}
void testapi_tick_end(void) {
    unsigned long long t = port_ticks();
    inTick = 0;
    if (god && gEntity.entities[0].health < gEntity.entities[0].maximumHealth)
        gEntity.entities[0].health = gEntity.entities[0].maximumHealth;
    if (rssEvery > 0 && t % (unsigned)rssEvery == 0) {
        sample_rss();
        if (rssLimitMb > 0 && rssKb > rssLimitMb * 1024L) {
            put("{\"ev\":\"rss\",\"rssKb\":%ld,\"limitMb\":%d,\"state\":", rssKb, rssLimitMb);
            put_state(1);
            put("}");
            flush_line();
            exit(testapi_finish(126));
        }
    }
    if (stateEvery > 0 && t % (unsigned)stateEvery == 0) print_state(1), lastPrint = (unsigned long)t;
    if (stallTicks > 0) {
        unsigned long f = fingerprint();
        if (f != stallPrint) stallPrint = f, stallSince = t, stalled = 0;
        else if (!stalled && t - stallSince >= (unsigned)stallTicks) {
            stalled = 1;
            put("{\"ev\":\"stall\",\"ticks\":%llu,\"since\":%llu,\"state\":", t - stallSince, stallSince);
            put_state(0);
            put("}");
            flush_line();
            if (stallQuit) exit(testapi_finish(125));
        }
    }
}

/* ---- commands ------------------------------------------------------------------------------- */
static int failed;
static void ok(const char *cmd, const char *fmt, ...) __attribute__((format(printf, 2, 3)));
static void ok(const char *cmd, const char *fmt, ...) {
    put("{\"ev\":\"ok\",\"cmd\":\"%s\"", cmd);
    if (fmt) {
        char extra[512];
        va_list ap;
        va_start(ap, fmt);
        vsnprintf(extra, sizeof extra, fmt, ap);
        va_end(ap);
        put(",%s", extra);
    }
    put("}");
    flush_line();
}
static void err(const char *cmd, const char *msg) {
    put("{\"ev\":\"err\",\"cmd\":\"%s\",\"msg\":", cmd);
    put_string(msg, 300);
    put("}");
    flush_line();
    failed = 1;
}

/* Game-state edits run with the hang watchdog armed, like a tick. */
#define PlayerWords Xion.words
#define GAME_CALL(stmt) (testapi_tick_mark(1), (stmt), testapi_tick_mark(0))
static void testapi_tick_mark(int on) {
    if (on) tickStarted = wall();
    inTick = on;
}

static void set_bit(unsigned char *bits, int index, int value) {
    if (value) bits[index >> 3] |= (unsigned char)(1 << (index & 7));
    else bits[index >> 3] &= (unsigned char)~(1 << (index & 7));
}

static int setflag(const char *name, int n, long a, long b) {
    long v = n == 1 ? a : b;
    int index = (int)a;
    if (n == 2) {
        if (!strcmp(name, "popupQuest") && index >= 0 && index < 320) set_bit(Xion.record.popupQuests, index, (int)b);
        else if (!strcmp(name, "completed") && index >= 0 && index < 320)
            set_bit(Xion.record.completedQuests, index, (int)b);
        else if (!strcmp(name, "sudden") && index >= 0 && index < 30) Xion.record.sudden[index] = (unsigned char)b;
        else if (!strcmp(name, "titleCount") && index >= 0 && index < 30) Xion.record.titleCounts[index] = (unsigned short)b;
        else if (!strcmp(name, "bag") && index >= 0 && index < 5) Xion.record.bagCapacity[index] = (unsigned char)b;
        else return 0;
        return 1;
    }
    if (!strcmp(name, "event")) Xion.record.event = (unsigned)v;
    else if (!strcmp(name, "eventFlags")) Xion.record.eventFlags = (unsigned)v;
    else if (!strcmp(name, "npc")) Xion.record.npc = (int)v;
    else if (!strcmp(name, "questAction")) Xion.record.questAction = (short)v;
    else if (!strcmp(name, "mainQuest")) Xion.record.mainQuest = (short)v;
    else if (!strcmp(name, "job")) Xion.record.job = (unsigned char)v;
    else if (!strcmp(name, "jobAdv")) Xion.record.jobAdvancement = (unsigned char)v;
    else if (!strcmp(name, "weaponKind")) Xion.record.weaponKind = (unsigned char)v;
    else if (!strcmp(name, "rebirth")) Xion.record.rebirth = (unsigned char)v;
    else if (!strcmp(name, "rebirthLevel")) Xion.record.rebirthLevel = (unsigned char)v;
    else if (!strcmp(name, "extreme")) Xion.record.extreme = (unsigned char)v;
    else if (!strcmp(name, "attrPoints")) Xion.record.attributePoints = (unsigned short)v;
    else if (!strcmp(name, "skillPoints")) Xion.record.skillPoints = (unsigned short)v;
    else if (!strcmp(name, "exp")) Xion.record.levelExperience = (int)v;
    else if (!strcmp(name, "hp")) gEntity.entities[0].health = (int)v;
    else if (!strcmp(name, "mp")) Xion.record.mana = (unsigned)v;
    else return 0;
    return 1;
}

/* Predicates: comparisons joined by && and ||. */
static int term(const char *text, int *value) {
    char name[64], op[3] = {0};
    long lhs, rhs;
    int a, b, used = 0;
    while (*text == ' ') text++;
    if (sscanf(text, "quest(%d)%n", &a, &used) == 1 && used) lhs = quest_active(a);
    else if (sscanf(text, "done(%d)%n", &a, &used) == 1 && used) lhs = quest_done(a);
    else if (sscanf(text, "item(%d,%d)%n", &a, &b, &used) == 2 && used) lhs = item_count(a, b);
    else if (sscanf(text, "item(%d)%n", &a, &used) == 1 && used) lhs = item_count(a, -1);
    else if (sscanf(text, "%63[A-Za-z]%n", name, &used) == 1 && scalar(name, &lhs)) {}
    else return 0;
    text += used;
    while (*text == ' ') text++;
    if (!*text) { *value = lhs != 0; return 1; }
    if (sscanf(text, "%2[=!<>]%ld", op, &rhs) != 2) return 0;
    if (!strcmp(op, "==")) *value = lhs == rhs;
    else if (!strcmp(op, "!=")) *value = lhs != rhs;
    else if (!strcmp(op, "<")) *value = lhs < rhs;
    else if (!strcmp(op, "<=")) *value = lhs <= rhs;
    else if (!strcmp(op, ">")) *value = lhs > rhs;
    else if (!strcmp(op, ">=")) *value = lhs >= rhs;
    else return 0;
    return 1;
}
/* Returns -1 on a parse error. */
static int predicate(const char *text) {
    char buf[512], *alt, *altSave, *conj, *conjSave;
    int any = 0;
    snprintf(buf, sizeof buf, "%s", text);
    for (alt = strtok_r(buf, "|", &altSave); alt; alt = strtok_r(NULL, "|", &altSave)) {
        int all = 1;
        for (conj = strtok_r(alt, "&", &conjSave); conj; conj = strtok_r(NULL, "&", &conjSave)) {
            int v;
            if (strspn(conj, " ") == strlen(conj)) continue;
            if (!term(conj, &v)) return -1;
            all &= v;
        }
        any |= all;
    }
    return any;
}

static void wait_until(char *args) {
    char *timeoutAt = strstr(args, " timeout ");
    long timeout = 3000, waited = 0;
    int v;
    if (timeoutAt) timeout = atol(timeoutAt + 9), *timeoutAt = 0;
    if ((v = predicate(args)) < 0) { err("wait-until", "bad predicate"); return; }
    while (!v && waited < timeout) {
        port_tick();
        waited++;
        v = predicate(args);
    }
    put("{\"ev\":\"wait\",\"ok\":%s,\"ticks\":%ld,\"pred\":", v ? "true" : "false", waited);
    put_string(args, 300);
    put(",\"state\":");
    put_state(v);
    put("}");
    flush_line();
    if (!v) failed = 1;
}

/* cumap.collision is a bitmap of 10 px cells, (2 * width) x (2 * height), bit set = BLOCKED: IsMovableSmallBlock
   returns 1 off the map, and every cell a player stood on is 0 (IsMovableSmallBlock, decomp/module-11/map-drop-item-count.c; LoadMap allocates (width * height + 1) / 2 bytes). */
static void collision(const char *name) {
    char buf[1024];
    const char *path = out_path(name, buf, sizeof buf);
    FILE *f;
    int x, y, w = cumap.width * 2, h = cumap.height * 2;
    if (!cumap.collision || w <= 0 || h <= 0) { err("collision", "no map loaded"); return; }
    if (!(f = fopen(path, "w"))) { err("collision", "cannot write file"); return; }
    fprintf(f, "%d %d\n", w, h);
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            int index = y * w + x;
            fputc(cumap.collision[index >> 3] >> (index & 7) & 1 ? '1' : '0', f);
        }
        fputc('\n', f);
    }
    fclose(f);
    ok("collision", "\"path\":\"%s\",\"w\":%d,\"h\":%d,\"cell\":10,\"map\":%u", path, w, h, cumap.id);
}

/* ---- snapshots ------------------------------------------------------------------------------ */
static void become_active(void) {
    shared->active = getpid();
    arm_watchdog(); /* interval timers do not survive fork */
}
static void park(int slot) {
    sigset_t set;
    struct timespec second = {1, 0};
    sigemptyset(&set);
    sigaddset(&set, SIGUSR1);
    isRoot = 0;
    for (;;) {
        int sig = sigtimedwait(&set, NULL, &second);
        if (sig == SIGUSR1 && shared->snaps[slot].used) break;
        if (shared->done || (kill(shared->root, 0) < 0 && errno == ESRCH)) _exit(0);
    }
    become_active();
    put("{\"ev\":\"restore\",\"name\":");
    put_string(shared->snaps[slot].name, sizeof shared->snaps[slot].name);
    put(",\"pid\":%d,\"tick\":%llu}", (int)getpid(), port_ticks());
    flush_line();
}
static void snapshot(const char *name) {
    pid_t pid;
    int slot = shared->count;
    if (slot >= 64) { err("snapshot", "64 snapshots used"); return; }
    fflush(stdout);
    fflush(stderr);
    {
        size_t len = strnlen(name, sizeof shared->snaps[slot].name - 1);
        memcpy(shared->snaps[slot].name, name, len);
        shared->snaps[slot].name[len] = 0;
    }
    shared->snaps[slot].used = 0;
    shared->snaps[slot].pid = 0;
    shared->count++;
    pid = fork();
    if (pid < 0) { shared->count--; err("snapshot", strerror(errno)); return; }
    if (pid == 0) { park(slot); return; }
    shared->snaps[slot].pid = pid;
    ok("snapshot", "\"name\":\"%s\",\"pid\":%d,\"tick\":%llu", shared->snaps[slot].name, (int)pid, port_ticks());
}
static int proc_alive(pid_t pid) {
    char path[64], text[256], *close;
    FILE *f;
    size_t n;
    snprintf(path, sizeof path, "/proc/%d/stat", (int)pid);
    if (!(f = fopen(path, "r"))) return 0;
    n = fread(text, 1, sizeof text - 1, f);
    fclose(f);
    text[n] = 0;
    close = strrchr(text, ')');
    return close && close[1] == ' ' && close[2] != 'Z' && close[2] != 'X';
}
static void restore(const char *name) {
    int i, slot = -1;
    pid_t pid;
    for (i = shared->count - 1; i >= 0; i--)
        if (!strcmp(shared->snaps[i].name, name) && !shared->snaps[i].used && shared->snaps[i].pid > 0) { slot = i; break; }
    if (slot < 0) { err("restore", "no parked snapshot with that name"); return; }
    fflush(stdout);
    fflush(stderr);
    pid = shared->snaps[slot].pid;
    shared->snaps[slot].used = 1;
    shared->active = pid;
    kill(pid, SIGUSR1);
    if (!isRoot) _exit(0);
    /* The root hands over and supervises: it exits with the code of the last active game process. */
    {
        struct itimerval off = {{0, 0}, {0, 0}};
        struct timespec pause = {0, 5000000};
        setitimer(ITIMER_REAL, &off, NULL);
        for (;;) {
            while (waitpid(-1, NULL, WNOHANG) > 0) {}
            if (shared->done) { kill_parked(); exit(shared->code); }
            if (!proc_alive(shared->active) && !shared->done) {
                put("{\"ev\":\"exit\",\"code\":137,\"msg\":\"active process %d died without reporting\"}",
                    (int)shared->active);
                flush_line();
                kill_parked();
                exit(137);
            }
            nanosleep(&pause, NULL);
        }
    }
}

/* ---- entry points used by main.c ------------------------------------------------------------ */
int testapi_arg(int argc, char **argv, int *i) {
    const char *a = argv[*i];
    int more = *i + 1 < argc;
    if (!strcmp(a, "--testapi")) return testapi_enabled = 1;
    if (!strncmp(a, "--testapi-", 10) && !testapi_enabled) {
        fprintf(stderr, "%s needs --testapi first\n", a);
        return -1;
    }
    if (!strcmp(a, "--testapi-state") && more) stateEvery = atoi(argv[++*i]);
    else if (!strcmp(a, "--testapi-hang") && more) hangSeconds = atoi(argv[++*i]);
    else if (!strcmp(a, "--testapi-stall") && more) stallTicks = atoi(argv[++*i]);
    else if (!strcmp(a, "--testapi-stall-quit")) stallQuit = 1;
    else if (!strcmp(a, "--testapi-stall-fb")) stallFb = 1;
    else if (!strcmp(a, "--testapi-trace")) traceEnts = 1;
    else if (!strcmp(a, "--testapi-rss") && more) rssEvery = atoi(argv[++*i]);
    else if (!strcmp(a, "--testapi-rss-limit") && more) rssLimitMb = atoi(argv[++*i]);
    else if (!strcmp(a, "--testapi-strict")) strict = 1;
    else return 0;
    return 1;
}

void testapi_start(int pipe) {
    sigset_t set;
    pipeMode = pipe;
    shared = mmap(NULL, sizeof *shared, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (shared == MAP_FAILED) { perror("testapi mmap"); exit(1); }
    memset(shared, 0, sizeof *shared);
    shared->root = shared->active = getpid();
    prctl(PR_SET_CHILD_SUBREAPER, 1);
    sigemptyset(&set);
    sigaddset(&set, SIGUSR1); /* parked snapshots take it with sigtimedwait */
    sigprocmask(SIG_BLOCK, &set, NULL);
    sample_rss();
    arm_watchdog();
}

/* One script line from fd with read(2): no stdio read-ahead, so a forked process continues at the shared
   offset (files) or the next unread byte (pipes). Returns 0 at end of input. */
int testapi_getline(int fd, char *line, int size) {
    int n = 0;
    char c;
    for (;;) {
        ssize_t r = read(fd, &c, 1);
        if (r < 0 && errno == EINTR) continue;
        if (r <= 0) break;
        if (n < size - 1) line[n++] = c;
        if (c == '\n') break;
    }
    line[n] = 0;
    return n > 0;
}

static void strip(char *s) {
    size_t n = strlen(s);
    while (n && (s[n - 1] == '\n' || s[n - 1] == '\r' || s[n - 1] == ' ')) s[--n] = 0;
}

/* Returns 0 when the line is not a testapi command (main.c handles it), 1 when handled, 2 for quit (*code). */
int testapi_command(const char *raw, int *code) {
    char line[512], word[32], text[400];
    long a = 0, b = 0, c = 0;
    int n;
    snprintf(line, sizeof line, "%s", raw);
    strip(line);
    n = sscanf(line, "%31s %ld %ld %ld", word, &a, &b, &c);
    if (n < 1 || word[0] == '#') return 0;
    failed = 0;
    if (!strcmp(word, "quit")) {
        *code = n >= 2 ? (int)a : 0;
        return 2;
    } else if (!strcmp(word, "state")) {
        print_state(strstr(line, "brief") != NULL);
    } else if (!strcmp(word, "peek")) {
        char *save, *name = strtok_r(line + 4, " ", &save);
        long v;
        put("{\"ev\":\"peek\"");
        for (; name; name = strtok_r(NULL, " ", &save))
            if (scalar(name, &v)) put(",\"%s\":%ld", name, v);
            else put(",\"%s\":null", name);
        put("}");
        flush_line();
    } else if (!strcmp(word, "warp")) {
        if (n < 4) err("warp", "usage: warp MAP X Y [FACING]");
        else if (MenuState.records[0].value != 2) err("warp", "not in the field (menu != 2)");
        else {
            long facing = 0;
            sscanf(line, "%*s %*d %*d %*d %ld", &facing);
            /* The map-exit path of MapMoveCheck: SetMapMovewithFade(destination, kind/facing, x, y, 5). */
            GAME_CALL(SetMapMovewithFade((int)a, (int)facing, (int)b, (int)c, 5));
            ok("warp", "\"map\":%ld,\"x\":%ld,\"y\":%ld", a, b, c);
        }
    } else if (!strcmp(word, "setquest")) {
        char what[16] = "", mode[16] = "";
        long id = 0, value = 0;
        int k = sscanf(line, "%*s %15s %15s %ld", what, mode, &value);
        if (k >= 2 && !strcmp(what, "main")) {
            id = atol(mode);
            if (strstr(line, " run")) Xion.record.mainQuest = (short)(id - 1), Xion.record.questAction = 1;
            else Xion.record.mainQuest = (short)id, Xion.record.questAction = 0;
            ok("setquest", "\"main\":%ld", id);
        } else if (k >= 2) {
            id = atol(what);
            if (id < 0 || id >= 320) err("setquest", "quest id out of range");
            else if (!strcmp(mode, "done")) GAME_CALL(SetCompleteSubQuest((int)id)), ok("setquest", "\"done\":%ld", id);
            else if (!strcmp(mode, "undone"))
                set_bit(Xion.record.completedQuests, (int)id, 0), ok("setquest", "\"undone\":%ld", id);
            else if (!strcmp(mode, "accept")) {
                int slot;
                GAME_CALL(slot = LoadSubQuest((int)id));
                if (slot < 0) err("setquest", "LoadSubQuest refused (no free slot or no such quest)");
                else ok("setquest", "\"accept\":%ld,\"slot\":%d", id, slot);
            } else if (!strcmp(mode, "count") && k == 3 && id < 8) {
                Quest.records[id].current = (unsigned char)value;
                ok("setquest", "\"slot\":%ld,\"count\":%ld", id, value);
            } else err("setquest", "usage: setquest main N [run] | setquest ID done|undone|accept | setquest SLOT count N");
        } else err("setquest", "usage: setquest main N [run] | setquest ID done|undone|accept | setquest SLOT count N");
    } else if (!strcmp(word, "setflag")) {
        char name[32];
        long x = 0, y = 0;
        int k = sscanf(line, "%*s %31s %ld %ld", name, &x, &y);
        if (k < 2 || !setflag(name, k - 1, x, y)) err("setflag", "unknown name or bad arguments");
        else ok("setflag", "\"name\":\"%s\"", name);
    } else if (!strcmp(word, "event")) {
        if (n < 2) err("event", "usage: event N");
        else {
            Xion.record.event = (unsigned)a;
            GAME_CALL(SetMenuStateVal(7, 0));
            ok("event", "\"event\":%ld", a);
        }
    } else if (!strcmp(word, "give")) {
        int slot;
        if (n < 3) err("give", "usage: give KIND NUMBER [COUNT]");
        else {
            GAME_CALL(slot = getItemKind((int)a, (unsigned)b, n >= 4 ? (int)c : 1));
            if (slot < 0) err("give", "getItemKind refused (bag full or bad item)");
            else ok("give", "\"slot\":%d", slot);
        }
    } else if (!strcmp(word, "shortcut")) {
        /* KeyShortCut's assignment: a skill (kind 1, group * 50 + index) or a bag item of kind 32 (kind 2). */
        int icon = -1, item;
        if (n >= 4 && b == 1 && c >= 0 && c < 200 && c % 50 < gSkillCount[c / 50])
            icon = pSkill.groups[c / 50][c % 50].icon + 10000;
        else if (n >= 4 && b == 2 && c >= 0 && c < 256 && (item = GetItemSlotNum(32, (int)c)) >= 0) {
            pSelectedItem.items[0] = &Xion.record.items[item]; /* LoadShortCutImage draws the item the bag has selected */
            icon = Xion.record.items[item].icon;
        }
        if (icon < 0 || a < 0 || a > 9) err("shortcut", "usage: shortcut SLOT 1 SKILL | shortcut SLOT 2 ITEM (in the bag)");
        else {
            GAME_CALL(SetShortCut((int)a, (unsigned char)b, (unsigned char)c, (unsigned short)icon));
            ok("shortcut", "\"slot\":%ld", a);
        }
    } else if (!strcmp(word, "gold")) {
        if (n < 2) err("gold", "usage: gold N");
        else {
            /* AddGold's store: gold is kept encoded under MyGoldKey. */
            GAME_CALL(MyGoldKey = SetValENCODE(&PlayerWords[0], (int)a));
            ok("gold", "\"gold\":%d", GetGold());
        }
    } else if (!strcmp(word, "level")) {
        if (n < 2 || a < 1 || a > 32767) err("level", "usage: level N");
        else {
            int old = gEntity.entities[0].level, total = 0, k;
            /* GetExp's bookkeeping: total experience = the sum of the levels below, nothing into this one;
               each level gained gives 3 attribute points and 1 skill point as a level-up does. */
            for (k = 1; k < a; k++) total += GetLevelExp(k);
            gEntity.entities[0].level = (short)a;
            Xion.record.totalExperience = total;
            Xion.record.levelExperience = 0;
            Xion.record.nextLevelExperience = GetLevelExp((int)a);
            if (a > old) {
                Xion.record.attributePoints = (unsigned short)(Xion.record.attributePoints + 3 * (a - old));
                Xion.record.skillPoints = (unsigned short)(Xion.record.skillPoints + (a - old));
            }
            GAME_CALL(UpdateCharacterData());
            gEntity.entities[0].health = gEntity.entities[0].maximumHealth;
            Xion.record.mana = Xion.record.maxMana;
            ok("level", "\"level\":%ld,\"hpMax\":%d", a, gEntity.entities[0].maximumHealth);
        }
    } else if (!strcmp(word, "hurt")) {
        /* The game's own enemy-hit path to the player: evasion and guard rolls, hit cooldown (3 frames),
           revival chance, and at 0 HP the death screen (SetMenuStateVal(16, 0)). */
        int attacker = n >= 3 ? (int)b : 0;
        if (n < 2 || a < 0 || attacker < 0 || attacker >= 25) err("hurt", "usage: hurt DAMAGE [ATTACKER]");
        else {
            int before = gEntity.entities[0].health;
            GAME_CALL(SetAttackEnemy(attacker, (int)a));
            ok("hurt", "\"hp\":%d,\"before\":%d,\"menu\":%d", gEntity.entities[0].health, before,
               MenuState.records[0].value);
        }
    } else if (!strcmp(word, "subevent")) {
        /* LoadSubQuestEvent(ID, MODE): the side-quest event row (sev0/sev1 EVnnn.txt or data/subevN.dat), staged
           as KeySubQuestCoplete (mode 0) and QuestValCheck_NPC (mode 1) do. 1 staged, 0 no row, -1 slot 7 busy. */
        int result;
        if (n < 3 || a < 0 || (b != 0 && b != 1)) err("subevent", "usage: subevent ID 0|1");
        else {
            GAME_CALL(result = LoadSubQuestEvent((int)a, (int)b));
            ok("subevent", "\"id\":%ld,\"mode\":%ld,\"result\":%d", a, b, result);
        }
    } else if (!strcmp(word, "heal")) {
        gEntity.entities[0].health = gEntity.entities[0].maximumHealth;
        Xion.record.mana = Xion.record.maxMana;
        ok("heal", NULL);
    } else if (!strcmp(word, "god")) {
        god = strstr(line, " on") != NULL;
        ok("god", "\"on\":%d", god);
    } else if (!strcmp(word, "speed")) {
        testapi_speed = n >= 2 && a > 0 ? (int)a : 1;
        ok("speed", "\"speed\":%d", testapi_speed);
    } else if (!strcmp(word, "snapshot") && sscanf(line, "%*s %399s", text) == 1) {
        snapshot(text);
    } else if (!strcmp(word, "restore") && sscanf(line, "%*s %399s", text) == 1) {
        restore(text);
    } else if (!strcmp(word, "screenshot") && sscanf(line, "%*s %399s", text) == 1) {
        char buf[1024];
        const char *path = out_path(text, buf, sizeof buf);
        if (port_write_png(path)) ok("screenshot", "\"path\":\"%s\",\"fb\":\"%08lx\"", path, framebuffer_sum());
        else err("screenshot", "cannot write PNG");
    } else if (!strcmp(word, "collision") && sscanf(line, "%*s %399s", text) == 1) {
        collision(text);
    } else if (!strcmp(word, "selftest")) {
        /* Detector proofs: a wild write (crash detector) or a spin inside a marked game call (hang detector). */
        if (strstr(line, " crash")) {
            raise(SIGSEGV);
        } else if (strstr(line, " hang")) {
            testapi_tick_mark(1);
            for (;;) {}
        } else err("selftest", "usage: selftest crash|hang");
    } else if (!strcmp(word, "wait-until")) {
        wait_until(line + 10);
    } else return 0;
    if (failed && strict) {
        *code = 3;
        return 2;
    }
    return 1;
}

/* Pipe mode: answer a base replay command (tick → state brief, others → ok). */
void testapi_ack(const char *word) {
    if (!pipeMode) return;
    if (!strcmp(word, "tick")) print_state(1);
    else ok(word, NULL);
}

int testapi_finish(int code) {
    struct itimerval off = {{0, 0}, {0, 0}};
    setitimer(ITIMER_REAL, &off, NULL);
    sample_rss();
    put("{\"ev\":\"exit\",\"code\":%d,\"tick\":%llu,\"rssKb\":%ld,\"peakRssKb\":%ld,\"pid\":%d}", code, port_ticks(),
        rssKb, peakRssKb, (int)getpid());
    flush_line();
    fflush(stderr);
    report_done(code);
    if (!isRoot) _exit(code);
    return code;
}
