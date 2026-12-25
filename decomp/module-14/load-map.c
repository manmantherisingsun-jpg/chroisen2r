#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/primitive.h"
#include "../include/file.h"
#include "../include/text.h"
#include "../include/player.h"
#include "../include/dungeon.h"
#include "../include/options.h"
#include "../include/enemy-town.h"
#include "../include/world-state.h"
#include "../include/combat-feedback.h"
/* LoadMap (0x65adc): loads data/mapNNN.dat into a map record and runs the map-entry steps
 * selected by the flag bits (1 file, 4 enemies, 8 map state, 16 images and messages). */

/* Map record as include/map.h, with the image-bank selectors as three 3-byte groups
 * (retail copies and loads them group by group). */
typedef struct MapObject {
    unsigned char kind;
    unsigned char flags;
    short x;
    short y;
} MapObject;

typedef struct MapEffect {
    unsigned char kind;
    unsigned char frame;
    unsigned short x;
    unsigned short y;
} MapEffect;

typedef struct Map {
    unsigned short id;
    unsigned short width;
    unsigned short height;
    unsigned short exitCount;
    FileAllocation exits;
    union {
        FileAllocation tileAllocation;
        struct {
            unsigned char *tiles;
            void *tileOwner;
            int tileBytes;
        };
    };
    unsigned char unk_20[12];
    union {
        FileAllocation effectAllocation;
        struct {
            MapEffect *effects;
            void *effectOwner;
            int effectBytes;
        };
    };
    union {
        FileAllocation objectAllocation;
        struct {
            union {
                MapObject *objects;
                unsigned char *objectBytes;
            };
            void *objectOwner;
            int objectSize;
        };
    };
    union {
        FileAllocation depthAllocation;
        struct {
            signed char *heightAdjust;
            void *depthOwner;
            int depthBytes;
        };
    };
    FileAllocation foreground;
    union {
        FileAllocation collisionAllocation;
        struct {
            unsigned char *collision;
            void *collisionOwner;
            int collisionBytes;
        };
    };
    unsigned char unk_68[12];
    unsigned short objectCount;
    unsigned short foregroundCount;
    unsigned short effectCount;
    char name[40];
    unsigned char imageSets[3][3]; /* background, object and alpha-object image banks */
    unsigned char metadata[3];
    unsigned char kind;
    unsigned char hideMap;
} Map;

_Static_assert(sizeof(MapObject) == 6, "map object stride");
_Static_assert(sizeof(MapEffect) == 6, "map effect stride");
#ifndef C2R_PORT
_Static_assert(sizeof(Map) == 176, "map record allocation");
#endif
_Static_assert(__builtin_offsetof(Map, width) == 2, "map width");
#ifndef C2R_PORT
_Static_assert(__builtin_offsetof(Map, tiles) == 20, "map tile data");
_Static_assert(__builtin_offsetof(Map, effects) == 44, "map effect records");
_Static_assert(__builtin_offsetof(Map, objects) == 56, "map object records");
_Static_assert(__builtin_offsetof(Map, heightAdjust) == 68, "map object depths");
_Static_assert(__builtin_offsetof(Map, collision) == 92, "map collision data");
_Static_assert(__builtin_offsetof(Map, effectCount) == 120, "map effect count");
_Static_assert(__builtin_offsetof(Map, name) == 122, "map name");
_Static_assert(__builtin_offsetof(Map, imageSets) == 162, "map image selectors");
_Static_assert(__builtin_offsetof(Map, kind) == 174, "map kind");
#endif

extern Map cumap;

/* Ground drops (CheckDropItem): 54-byte records, `kind` 0 frees the slot. */
typedef struct DropRow {
    unsigned short x;
    unsigned short y;
    unsigned short timer;
    unsigned char body[40];
    unsigned char kind;
    unsigned char unk_2f[7];
} DropRow;
_Static_assert(sizeof(DropRow) == 54, "drop stride");
extern DropRow DropItem[15];


extern Map oldmap;
extern unsigned char TelePortTag[];
extern int gMapMoveCount;
extern int GameTipFrame;

extern void Alloc(unsigned, FileAllocation *);
extern unsigned char *getDPtr(void *);
extern _Bool FileOpen(const char *path, int mode);
extern void FileClose(void);
extern void FreeMap(Map *);
extern int GetRandomMap(void);
extern void LoadEnemys(int);
extern void setWmapCurrent(int);
extern void InitEnemyTown(void);
extern void CheckQuest(void);
extern int getMapNameNkind(char *, int, unsigned char *);
extern void InitParticle(void);
extern void InitDerivative(void);
extern void SetQuestCheck_Location(void);
extern void SetTag(unsigned char *, int, unsigned);
extern void LoadMapImage(Map *, Map *, int);
extern void SoundPlay(int, int);
extern int GetMenuStateVal(int);
extern void FormalMessage(const char *first, const char *second, int index, int timer, unsigned char color);
extern void getMapName(char *, int);
extern void SetMapMove(void);
extern void ChangeScope(int);
extern void QuestValCheck_Map(int);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
extern void *memset(void *, int, unsigned);
extern int sprintf(char *, const char *, ...);
#endif

void LoadMap(Map *map, int id, int flags, int mode) {
    unsigned char *data;
    void *handle;
    int offset;
    int i;

    if (flags & 1) {
        for (i = 0; i < 15; i++) {
            DropItem[i].kind = 0;
        }
        if (id == 10000) {
            id = GetRandomMap();
        }
        memcpy(oldmap.imageSets[0], map->imageSets[0], 3);
        memcpy(oldmap.imageSets[1], map->imageSets[1], 3);
        memcpy(oldmap.imageSets[2], map->imageSets[2], 3);
        FilePoint.data = 0;
        sprintf(TEMPchar.text, "data/map%03d.dat", id);
        FileOpen(TEMPchar.text, 1);
        data = FilePoint.data;
        if (data == 0) {
            return;
        }
        handle = FilePoint.allocation;
        FreeMap(map);
        map->id = id;
        memcpy(&map->exitCount, data, 4);
        offset = 4;
        if (map->exitCount != 0) {
            Alloc(map->exitCount * 2, &map->exits);
            data = getDPtr(handle);
            memcpy(map->exits.data, data + offset, map->exitCount * 2);
            offset += map->exitCount * 2;
        }
        memcpy(map->imageSets[0], data + offset, 3);
        memcpy(map->imageSets[1], data + offset + 3, 3);
        memcpy(&map->width, data + offset + 6, 4);
        offset += 10;
        Alloc(map->width * map->height, &map->tileAllocation);
        data = getDPtr(handle);
        memcpy(map->tiles, data + offset, map->width * map->height);
        offset += map->width * map->height;
        memcpy(&map->effectCount, data + offset, 2);
        Alloc((map->effectCount + 1) * 6, &map->effectAllocation);
        data = getDPtr(handle);
        offset += 2;
        memcpy(map->effects, data + offset, map->effectCount * 6);
        offset += map->effectCount * 6;
        memcpy(&map->objectCount, data + offset, 2);
        offset += 2;
        Alloc((map->objectCount + 1) * 6, &map->objectAllocation);
        data = getDPtr(handle);
        memcpy(map->objects, data + offset, map->objectCount * 6);
        offset += map->objectCount * 6;
        memcpy(&map->foregroundCount, data + offset, 2);
        Alloc((map->foregroundCount + 1) * 6, &map->foreground);
        data = getDPtr(handle);
        offset += 2;
        memcpy(map->foreground.data, data + offset, map->foregroundCount * 6);
        offset += map->foregroundCount * 6;
        Alloc((map->width * map->height + 1) >> 1, &map->collisionAllocation);
        data = getDPtr(handle);
        memcpy(map->collision, data + offset, (map->width * map->height + 1) >> 1);
        offset += (map->width * map->height + 1) >> 1;
        Alloc(map->objectCount, &map->depthAllocation);
        data = getDPtr(handle);
        offset += 32;
        memcpy(map->heightAdjust, data + offset, map->objectCount);
        offset += map->objectCount;
        memcpy(map->imageSets[2], data + offset, 3);
        memcpy(map->metadata, data + offset + 3, 3);
        FileClose();
    }
    if (flags & 4) {
        LoadEnemys(mode & 3);
        gWarpCount = 0;
        setWmapCurrent(1);
    }
    if (flags & 8) {
        InitEnemyTown();
        CheckQuest();
        memset(cumap.name, 0, 40);
        Xion.record.unk_8806[0] = getMapNameNkind(cumap.name, cumap.id, &cumap.kind);
        InitParticle();
        InitDerivative();
        for (i = 0; i < 20; i++) {
            AniDigit[i].age = 0;
        }
        SetQuestCheck_Location();
        gEnemyTown.wave = 255;
        if (cumap.id == 500) {
            Xion.record.townIndex = 0;
        } else if (cumap.id == 520) {
            SetTag(TelePortTag, 1, 1);
            Xion.record.townIndex = 1;
        } else if (cumap.id == 540) {
            SetTag(TelePortTag, 2, 1);
            Xion.record.townIndex = 2;
        } else if (cumap.id == 560) {
            SetTag(TelePortTag, 3, 1);
            Xion.record.townIndex = 3;
        } else if (cumap.id == 580) {
            SetTag(TelePortTag, 4, 1);
            Xion.record.townIndex = 4;
        } else if (cumap.id == 590) {
            SetTag(TelePortTag, 5, 1);
            Xion.record.townIndex = 5;
        }
    }
    if (flags & 16) {
        LoadMapImage(map, &oldmap, flags);
        SoundPlay(Xion.record.unk_8806[0], 1);
        if (GetMenuStateVal(0) == 2) {
            if (MyDungeon.active == 0) {
                FormalMessage(cumap.name, "", 4, 25, 1);
            } else {
                memset(TEMPchar.text, 0, 255);
                getMapName(TEMPchar.text, MyDungeon.index + 1100);
                FormalMessage(TEMPchar.text, "", 4, 25, 1);
            }
        }
        if ((mode & 4) == 0) {
            if (MyDungeon.active == 0) {
                SetMapMove();
            }
        } else {
            gMapMoveCount = 0;
        }
        GameTipFrame = 1;
        ChangeScope(MyOption.record.zoomLevel);
        QuestValCheck_Map(cumap.id);
    }
}
