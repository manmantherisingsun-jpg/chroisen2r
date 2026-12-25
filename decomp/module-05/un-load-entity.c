#ifdef C2R_PORT
#include <stdlib.h>
#include <string.h>
#endif

/* obj05 (0x305f4-0x3daa8), original-module unit: 48 of its 113 functions in retail address order, bodies
 * verbatim from their registered units. Retail compiled DrawEntity after LoadEntityKindData in one translation unit;
 * GCC 4.8 reload's need_dce flag (never reset) then runs a post-reload DCE for every later function, which
 * DrawEntity's bytes need. The other 65 functions stay in their units: their local types
 * conflict with this unit's. */
#include "../include/allocation-pointer-api.h"
#include "../include/file.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/language.h"
#include "../include/item-state.h"
#include "../include/frame-buffer.h"
#include "../include/enemy-town.h"
#include "../include/menu-state.h"
#include "../include/graphics-state.h"
#include "../include/options.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/world-globals.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"
#include "../include/runtime-globals.h"
#include "../include/item-banks.h"
#include "../include/file-state.h"
#include "../include/balance.h"
#include "../include/dungeon.h"
#include "../include/world-tags.h"
#include "../include/item-tables.h"
#include "../include/world-map.h"
#include "../include/world-state.h"
#include "../include/quest.h"
#include "../include/primitive.h"
#include "../include/comparison.h"
#include "../include/map.h"
#include "../include/image.h"
#include "../include/event.h"
#include "../include/derivative.h"

/* UnLoadEntity 0x305f4, 2 bytes */
void UnLoadEntity(void) {}

/* LoadEntityKindData (0x30c5c), called by entity creation to read kind metadata. */
#include <stddef.h>

extern int FileOpen(const char *, int);

extern void FileClose(void);

#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned), *memset(void *, int, unsigned);
#endif

_Static_assert(sizeof(Entity) == 0x1104, "entity stride");

_Static_assert(offsetof(Entity, name) == 0x10a7, "entity name offset");

_Static_assert(offsetof(Entity, speed) == 0x10e3, "entity kind metadata offset");

int LoadEntityKindData(int slot, unsigned kind, unsigned variant) {
    Entity *owner = gEntity.entities + slot;
    int index;
    int result = 0;
    int found = 9999;
    int rows;
    unsigned char *data;
    int offset;
    int count;
    unsigned length;
    int stride;
    int content;
    FileOpen("data/enmkindb.dat", 1);
    data = FilePoint.data;
    rows = (data[1] + data[2] * 256) >> 2;
    index = 0;
    while (index < rows) {
        unsigned char *source = data + (data[index * 4 + 1] + data[index * 4 + 2] * 256);
        if (source[0] == kind && source[1] == variant) {
            short scale;
            unsigned nameLength;
            owner->speed = source[2];
            owner->sightRange = source[3];
            owner->unk_10e5 = source[4];
            owner->unk_10e6 = source[5];
            owner->unk_10e7 = source[6];
            owner->collisionRadius = source[10];
            scale = source[11] + source[12] * 256;
            if (scale != 0) {
                owner->probability = scale;
            } else {
                owner->probability = 100;
            }
            owner->attackChoices[0] = source[13];
            owner->attackChoices[1] = source[14];
            owner->attackChoices[2] = source[15];
            nameLength = source[16];
            memset(owner->title, 0, 16);
            if (nLanguage == 0) {
                memset(owner->name, 0, 16);
                memcpy(owner->name, source + 18, nameLength);
            }
            if (Xion.record.extreme == 1) {
                int value;
                owner->speed += 5;
                value = owner->sightRange * 2;
                if (value > 255) {
                    value = 255;
                }
                owner->sightRange = value;
                owner->unk_10e5 >>= 1;
                owner->unk_10e6 = (owner->unk_10e6 * 2) / 3;
                owner->unk_10e7 = (owner->unk_10e7 * 2) / 3;
            }
            result = 1;
            found = index;
            break;
        }
        index++;
    }
    FileClose();
    if (nLanguage == 0 || result != 1) {
        return result;
    }
    offset = 0;
    count = 0;
    if (nLanguage == 1) {
        FileOpen("data/ko/enmkindb.dat", 1);
    } else if (nLanguage == 2) {
        FileOpen("data/jp/enmkindb.dat", 1);
    } else if (nLanguage == 4) {
        FileOpen("data/ch1/enmkindb.dat", 1);
    } else if (nLanguage == 5) {
        FileOpen("data/ch2/enmkindb.dat", 1);
    } else if (nLanguage == 3) {
        FileOpen("data/tha/enmkindb.dat", 1);
    }
    data = FilePoint.data;
    memcpy(&count, data, 4);
    stride = (data[4] + 1) * 4;
    content = stride * count + 5;
    index = found * stride;
    memcpy(&length, data + index + 9, 4);
    memcpy(&offset, data + index + 5, 4);
    content += offset;
    memset(owner->name, 0, 16);
    memcpy(owner->name, data + content, length);
    FileClose();
    return result;
}

/* CleanEntityData 0x30eb8, 2 bytes */
void CleanEntityData(void) {}

extern void TimerCB(int timer);

extern void KeyFusion2(int key), KeySMSRequestion(int key), KeyExtreamModeCall1(int key),
    KeyDungeonInPopup(int key), KeyAlzzaPopup(int key), KeyQuestPrizeSelectItem(int key),
    KeyExtreamModeCall2(int key), KeyDungeonInfo(int key), ClosePopup(void);

extern int GetValDECODE(int value, int key);

extern void MC_mdaVibrator(int duration, int enable);

extern int GetScreenSizeX(void), GetScreenSizeY(void);

extern void FillRectShift(int x, int y, int width, int height, int color);

extern void SoundStop(void);

extern long long MC_knlCurrentTime(void);

extern void MC_knlSetTimer(int id, int zero, long long interval, int extra);

extern int str_width(const void *input, int scale);

extern int GetAIState(int slot);

extern int IsSealedSaveDataSlot(unsigned slot);

struct EffSlot {
    unsigned char a;
    char unused;
    unsigned char b, c;
    char rest[8];
};

struct EffSetS {
    char pad[7];
    struct EffSlot slot[20];
};

extern struct EffSetS EffSet;

/* FreeEntity 0x30ebc, 36 bytes */
void FreeEntity(int slot) {
    gEntity.entities[slot].active = 0;
    gEntity.entities[slot].dialogue = 0;
}

/* hasPartsIndex 0x310a8, 52 bytes */
int hasPartsIndex(const unsigned char *item, int id, int which) {
    int index = 0;
    int matches = index;
    int count = item[0x10d0];
    while (index < count) {
        if (*(const unsigned short *)(item + (index << 1) + 0x34) == id) {
            if (matches == which) return *(const unsigned short *)(item + (index + 0x38) * 2);
            matches++;
        }
        index++;
    }
    return -1;
}

/* GetSelectedPartsIndex 0x310dc, 40 bytes */
int GetSelectedPartsIndex(const unsigned char *item, int id) {
    int count = item[0x10d0];
    int index = 0;
    while (index < count) {
        if (*(const unsigned short *)(item + (index << 1) + 0x34) == id) return index;
        index++;
    }
    return -1;
}

/* getAttackRect 0x31e98, 158 bytes. rect = { left, right, top, bottom } around (x, y). */
void getAttackRect(unsigned direction, int x, int y, int reach, int length, int radius, int *rect) {
    switch (direction) {
    case 0:
        reach = 48 - reach;
        x -= radius * 10;
        rect[0] = x;
        rect[2] = y + (reach - length) * 10;
        rect[1] = x + radius * 20;
        rect[3] = y + reach * 10;
        break;
    case 1:
        rect[0] = x + (reach - 48) * 10;
        y -= radius * 10;
        rect[2] = y;
        reach = reach - 48 + length;
        rect[1] = x + reach * 10;
        rect[3] = y + radius * 20;
        break;
    case 2:
        x -= radius * 10;
        rect[2] = y + (reach - 48) * 10;
        rect[0] = x;
        rect[1] = x + radius * 20;
        rect[3] = y + (reach - 48 + length) * 10;
        break;
    case 3:
        reach = 48 - reach;
        rect[0] = x + (reach - length) * 10;
        y -= radius * 10;
        rect[2] = y;
        rect[1] = x + reach * 10;
        rect[3] = y + radius * 20;
        break;
    }
}

extern int FrameDelay;

extern int WINE_RAND(int);

void OperateAttackKindEtc(int kind, int value, int duration, int offset) {
    switch (kind) {
    case 251: InGmaeBlackOut = value; break;
    case 252: InGmaeWhiteOut = value; break;
    case 253: DecideRelPosDelay = value; break;
    case 254:
        FrameDelay = value * (int)cutimer / 10; break;
    case 255:
        if (value > 3) value = WINE_RAND(30);
        switch (value) {
        case 1:
            Xion.record.cameraShake[0] = offset;
            Xion.record.cameraShake[1] = offset; break;
        case 2: {
            int neg = -offset;
            Xion.record.cameraShake[0] = neg;
            Xion.record.cameraShake[1] = offset;
        } break;
        case 0: Xion.record.cameraShake[1] = offset; break;
        case 3: Xion.record.cameraShake[0] = offset; break;
        }
        Xion.record.cameraShake[2] = duration;
    }
}

/* PullEntity 0x320ec, 84 bytes */
void PullEntity(int source, int target) {
    Entity *from = &gEntity.entities[source];
    Entity *to = &gEntity.entities[target];
    /* Magnitude is the wrapped (unsigned) negation of the pulled part byte. */
    unsigned magnitude = -from->frameValue1;
    to->facing = (from->facing + 2) & 3;
    switch (from->facing) {
    case 0:
        to->velocityY = -magnitude;
        break;
    case 1:
        to->velocityX = magnitude;
        break;
    case 2:
        to->velocityY = magnitude;
        break;
    case 3:
        to->velocityX = -magnitude;
        break;
    default:
        return;
    }
}

/* ChangeCostume 0x32140, 2 bytes */
void ChangeCostume(void) {}

/* Leaves below . Callees and globals stay external. */

struct VmFns {
    void *fn[8];
};

extern struct VmFns **gvm;

extern unsigned short Cursor[3], CursorTarget[3];

extern void GetpItem(void *item, int mode), ClosePopup(void);

/* The vm functions receive the gvm slot itself, not the dereferenced table. */
typedef void (*VmGetEnvFn)(struct VmFns **vm, void **env, int version);

typedef void (*VmAttachFn)(struct VmFns **vm, void **env);

/* GetNextControlStack 0x32608, 60 bytes */
int GetNextControlStack(int slot) {
    Entity *entity = &gEntity.entities[slot];
    int saved = entity->controlQueue[0];
    int index = 0;
    do {
        index++;
        entity->controlQueue[index - 1] = entity->controlQueue[index];
    } while (index != 6);
    return saved;
}

/* PLT callers below . Guest declarations for ARM comparison. */
#ifndef C2R_PORT
extern void *memcpy(void *dst, const void *src, unsigned size);
#endif

#ifndef C2R_PORT
extern void *memset(void *dst, int value, unsigned size);
#endif

extern unsigned char NetData[];

/* InitEntity 0x3266c, 40 bytes */
void InitEntity(int slot) {
    Entity *entity = &gEntity.entities[slot];
    memset(entity->controlQueue, 0, 7);
}

/* Guest entity slots have stride 0x1104. Original GetAIState (0x34710),
   SetAIStateKey (0x346b0), GetAISubStateFrame (0x34dc4),
   SetMotionState (0x35200), InitEntitys (0x32694). */

extern void InitEntity(int slot);

/* InitEntitys 0x32694, 18 bytes */
void InitEntitys(void) { int slot = 0; do { InitEntity(slot); slot++; } while (slot != 25); }

/* SetEnemyStat: level an enemy and derive its attack (unk_24/unk_28) and health from the BAL_T curves.
   keepLevel skips the rebirth level bonus. */
void SetEnemyStat(int index, int level, int keepLevel) {
    Entity *enemy = &gEntity.entities[index];
    int attack;
    int health;
    unsigned char type;

    if (Xion.record.rebirth && keepLevel == 0) {
        if (MyDungeon.active) {
            if (MyDungeon.mode == 1)
                level += Xion.record.rebirthLevel - 10;
            else if (MyDungeon.mode == 2)
                level += Xion.record.rebirthLevel + 10;
        } else
            level += Xion.record.rebirthLevel;
    }
    enemy->level = level;
    attack = (level * BAL_T.values[34] + BAL_T.values[35]) *
                 ((level * BAL_T.values[30] / 10 + BAL_T.values[31] / 10) * BAL_T.values[36] + BAL_T.values[37]) / 100 +
             level * BAL_T.values[38] / 10 + BAL_T.values[39] / 10 + 1;
    health = (level * BAL_T.values[45] / 10 + BAL_T.values[46] / 10) *
                 ((level * BAL_T.values[32] / 10 + BAL_T.values[33] / 10) * BAL_T.values[47] / 10 + BAL_T.values[48] / 10) +
             BAL_T.values[49] / 10 + 1;
    type = enemy->type;
    switch (type) {
    case 1:
        attack = attack * 8 / 10;
        health = health * 3 / 10;
        break;
    case 3:
        if (MyDungeon.mode) {
            attack = attack * 11 / 10;
            health = health * 18 / 10;
        } else
            health = health * 12 / 10;
        break;
    case 4:
        attack = attack * 11 / 10;
        health = 3 * health;
        break;
    case 5:
        attack = attack * 11 / 10;
        health = 7 * health / 2;
        break;
    case 6:
        attack = attack * 12 / 10;
        health = health * 4;
        break;
    case 7:
        attack = attack * 12 / 10;
        health = 9 * health / 2;
        break;
    case 8:
        enemy->maximumHealth = 1;
        enemy->health = 1;
        return;
    case 9:
        attack = attack * 13 / 10;
        health = 5 * health;
        break;
    case 10:
        attack = attack * 13 / 10;
        health = 5 * health;
        break;
    case 11:
        attack = attack * 14 / 10;
        health = 5 * health;
        break;
    case 12:
        attack = attack * 15 / 10;
        health = 6 * health;
        break;
    case 13:
        attack = attack * 24 / 10;
        health = 20 * health;
        break;
    case 200:
        attack = Xion.record.magicalAttackMax;
        break;
    }
    health = health * 150 / 100;
    if (MyDungeon.active == 1 && MyDungeon.mode == 0) {
        attack = attack * 9 / 10;
        health = health / 2;
    }
    if (Xion.record.extreme == 1)
        attack = attack * 11 / 10;
    enemy->signedUnk28 = attack;
    enemy->minimumAttack = attack;
    enemy->maximumHealth = health;
    if (type != 200 || enemy->id == enemy->originalId)
        enemy->health = health;
}

/* DrawEntityName 0x32c94, 32 bytes */
int DrawEntityName(int index) { return str_width(TEMPchar.text, m_scale); }

/*
================
SetXionStatFirst
================
*/
int SetXionStatFirst(int job) {
    switch (job / 3) {
    case 0:
        Xion.record.baseStats[0] = 5;
        Xion.record.baseStats[1] = 1;
        Xion.record.baseStats[2] = 1;
        Xion.record.baseStats[3] = 3;
        Xion.record.baseStats[4] = 3;
        break;
    case 1:
        Xion.record.baseStats[0] = 3;
        Xion.record.baseStats[1] = 1;
        Xion.record.baseStats[2] = 4;
        Xion.record.baseStats[3] = 2;
        Xion.record.baseStats[4] = 3;
        break;
    case 2:
        Xion.record.baseStats[0] = 3;
        Xion.record.baseStats[1] = 2;
        Xion.record.baseStats[2] = 3;
        Xion.record.baseStats[3] = 3;
        Xion.record.baseStats[4] = 2;
        break;
    case 3:
        Xion.record.baseStats[0] = 1;
        Xion.record.baseStats[1] = 6;
        Xion.record.baseStats[2] = 1;
        Xion.record.baseStats[3] = 2;
        Xion.record.baseStats[4] = 3;
        break;
    }
    return Xion.record.baseStats[0] + Xion.record.baseStats[1] + Xion.record.baseStats[2] + Xion.record.baseStats[3] + Xion.record.baseStats[4];
}

#ifndef C2R_PORT
typedef unsigned int size_t;
#endif

extern unsigned char AliceItem[] __attribute__((aligned(4)));

extern unsigned char PrevQuest[] __attribute__((aligned(4)));

extern unsigned char TelePortTag[] __attribute__((aligned(4)));

extern int alicebufftime;

extern void CheckTitleName(unsigned kind, unsigned variant, int amount);

extern int FreeSkill();

extern int GetExp();

extern int InitGameData();

extern void LoadSkill(int job, int sourceGroup, unsigned char group);

extern int SetEquip();

extern int SetItCount();

extern int SetTag();

extern int SetValENCODE();

extern int SetXionStatFirst();

extern int UpdateCharacterData();

extern int getItemKind(int kind,unsigned number,int count);

#ifndef C2R_PORT
extern void *memset(void *,int,size_t);
#endif

void setXionFirst(int job)

{
  int slot;
  Player *player;
  int k;

  InitGameData();
  gEntity.entities[0].level = 1;
  player = &Xion.record;
  memset(player,0,sizeof(Xion.record));
  player->graper[0] = 1;
  player->graper[1] = 1;
  player->graper[2] = 1;
  player->job = (Byte)job;
  player->weaponKind = (Byte)job;
  WMap.column = 2;
  WMap.row = 9;
  TelePortTag[0] = 0;
  memset(EnemyTownTelePortTag,0,3);
  DungeonTelePortTag[0] = 0;
  DungeonTelePortTag[1] = 0;
  SetTag(TelePortTag,0,1);
  player->eventFlags = 0;
  player->questAction = 0;
  memset(player->equipment,0xff,sizeof(player->equipment));
  memset(ShortCutInfoNumber,0,10);
  memset(ShortCutInfoKind,0,10);
  memset(Quest.bytes,0,sizeof(Quest.bytes));
  memset(PrevQuest,0,0x40);
  player->bagCapacity[0] = 0x19;
  player->bagCapacity[1] = 10;
  arenatag = 0;
  player->itemAttributePointsGranted = 0;
  player->itemSkillPointsGranted = 0;
  player->townIndex = 0;
  for (k = 0; k < 125; k++) {
    SetItCount(&player->items[k],0);
  }
  memset(AliceItem,0,0x450);
  alicebufftime = 0;
  alicebuffboost = 0;
  SetXionStatFirst(job);
  switch(job / 3) {
  case 0:
    getItemKind(1,1,1);
    getItemKind(2,1,1);
    getItemKind(3,1,1);
    getItemKind(0xf,1,1);
    getItemKind(0x13,1,1);
    getItemKind(0x17,1,1);
    break;
  case 1:
    getItemKind(4,1,1);
    getItemKind(5,1,1);
    getItemKind(6,1,1);
    getItemKind(0x10,1,1);
    getItemKind(0x14,1,1);
    getItemKind(0x18,1,1);
    getItemKind(0x19,1,1);
    break;
  case 2:
    getItemKind(7,1,1);
    getItemKind(8,1,1);
    getItemKind(9,1,1);
    getItemKind(0xe,1,1);
    getItemKind(0x12,1,1);
    getItemKind(0x16,1,1);
    break;
  case 3:
    getItemKind(10,1,1);
    getItemKind(0xb,1,1);
    getItemKind(0xc,1,1);
    getItemKind(0xd,1,1);
    getItemKind(0x11,1,1);
    getItemKind(0x15,1,1);
    break;
  }
  slot = job % 3;
  SetEquip(&player->items[slot]);
  SetEquip(&player->items[3]);
  SetEquip(&player->items[4]);
  SetEquip(&player->items[5]);
  if (job == 3) {
    SetEquip(&player->items[6]);
  }
  MyGoldKey = SetValENCODE(player,0);
  player->baseSpriteVariant = 2;
  GetExp(1);
  FreeSkill(1);
  FreeSkill(2);
  FreeSkill(3);
  LoadSkill(player->job,player->jobAdvancement,player->jobAdvancement);
  UpdateCharacterData();
  CheckTitleName(1,-1,1);
  gEntity.entities[0].health = gEntity.entities[0].maximumHealth;
  player->mana = player->maxMana;
  for (k = 1; k < 8; k++) {
    memset(&Quest.records[k],0,sizeof(QuestRecord));
    Quest.records[k].id = 65535;
  }
  return;
}

extern int GetMotionState(int slot);

int CompareXionStatCompare(void) {
    if (CompareXion.baseStats[0] != Xion.record.baseStats[0]) return 1;
    if (CompareXion.baseStats[1] != Xion.record.baseStats[1]) return 1;
    if (CompareXion.baseStats[2] != Xion.record.baseStats[2]) return 1;
    if (CompareXion.baseStats[3] != Xion.record.baseStats[3]) return 1;
    return CompareXion.baseStats[4] != Xion.record.baseStats[4];
}

/* getEntityCount 0x33c28, 56 bytes */
int getEntityCount(void) {
    int count = 0;
    int offset = count;
    unsigned char *base = (unsigned char *)gEntity.entities;
    do {
        unsigned char *p = base + offset;
        unsigned char flag = p[0x10d1];
        count += flag != 0;
        offset += 0x1104;
    } while (offset != 0x1a964);
    return count;
}

/* getEnemyAttackKind 0x33c60, 132 bytes */
int getEnemyAttackKind(int slot) {
    Entity *entity = &gEntity.entities[slot];
    int kind = entity->type;
    if (kind == 2) {
        if (WINE_RAND(3) == 0) {
            return entity->attackChoices[1];
        } else {
            return entity->attackChoices[0];
        }
    } else if (kind == 200) {
        if (entity->kind == 37) {
            return entity->attackChoices[0];
        }
        /* The hint selects branch layout without excluding either random result. */
        if (__builtin_expect(WINE_RAND(1) == 1, 1)) {
            return entity->attackChoices[1];
        } else {
            return entity->attackChoices[0];
        }
    } else if (kind == 3) {
        if (WINE_RAND(1) == 0) {
            return entity->attackChoices[0];
        } else {
            return entity->attackChoices[1];
        }
    } else {
        int roll = WINE_RAND(2);
        if (roll == 0) {
            return entity->attackChoices[0];
        }
        if (roll == 1) {
            return entity->attackChoices[1];
        }
        return entity->attackChoices[2];
    }
}

#ifndef C2R_PORT
extern int abs(int);
#endif

/* EnemyDirectDecide 0x33d50, 344 bytes: face an enemy toward its target. `facing` takes the diagonal
   quadrant, `unk_10db` the dominant axis (0 up, 1 right, 2 down, 3 left); close enough to the target, it
   mirrors the target's own facing. */
void EnemyDirectDecide(int index)
{
    int target = gEntity.entities[index].targetIndex;

    if (gEntity.entities[target].xy[0] > gEntity.entities[index].xy[0]) {
        if (gEntity.entities[target].xy[1] > gEntity.entities[index].xy[1])
            gEntity.entities[index].facing = 1;
        else
            gEntity.entities[index].facing = 0;
    } else if (gEntity.entities[target].xy[1] > gEntity.entities[index].xy[1])
        gEntity.entities[index].facing = 2;
    else
        gEntity.entities[index].facing = 3;
    if (abs(gEntity.entities[target].xy[0] - gEntity.entities[index].xy[0])
        > abs(gEntity.entities[target].xy[1] - gEntity.entities[index].xy[1])) {
        if (gEntity.entities[target].xy[0] > gEntity.entities[index].xy[0])
            gEntity.entities[index].dominantDirection = 1;
        else
            gEntity.entities[index].dominantDirection = 3;
    } else if (gEntity.entities[target].xy[1] > gEntity.entities[index].xy[1])
        gEntity.entities[index].dominantDirection = 2;
    else
        gEntity.entities[index].dominantDirection = 0;
    if (gEntity.entities[target].xy[0] - gEntity.entities[index].xy[0] > -15
        && gEntity.entities[target].xy[0] - gEntity.entities[index].xy[0] < 15
        && gEntity.entities[target].xy[1] - gEntity.entities[index].xy[1] > -15
        && gEntity.entities[target].xy[1] - gEntity.entities[index].xy[1] < 15)
        gEntity.entities[index].dominantDirection = (gEntity.entities[target].facing + 2) & 3;
}

/* IsVisible (0x33ea8), called by enemy navigation for ten-pixel line samples. */

extern int IsMovable(void *, int, int);

/* IsVisible 0x33ea8, 276 bytes */
int IsVisible(unsigned short x, unsigned short y, unsigned short target_x, unsigned short target_y) {
    int dx = abs(x - target_x);
    int dy = abs(y - target_y);
    int slope;
    int start;
    int intercept;
    int position;
    if (dx < 10 && dy < 10) return 1;
    if (dx > dy && dx >= 10) {
        slope = (target_y - y) * 100 / (target_x - x);
        unsigned short initial = x;
        if (x > target_x) initial = target_x;
        start = initial;
        start = 10 * (start / 10);
        intercept = y * 100 - slope * x;
        position = start;
        do {
            if (!IsMovable(&cumap, position, (slope * position + intercept) / 100)) return 0;
            position += 10;
        } while (position - start <= dx);
    } else {
        slope = (target_x - x) * 100 / (target_y - y);
        unsigned short initial = y;
        if (y > target_y) initial = target_y;
        start = initial;
        start = 10 * (start / 10);
        intercept = x * 100 - slope * y;
        position = start;
        do {
            if (!IsMovable(&cumap, (slope * position + intercept) / 100, position)) return 0;
            position += 10;
        } while (position - start <= dy);
    }
    return 1;
}

#define NO_ROUTE 10000          /* best detour length while nothing was found */

/* One search position around the target in polar form: radius in pixels, angle in 1/36 degree steps. */
typedef struct PolarPos {
    int radius;
    int angle;
}
 PolarPos;

extern int IsVisible(unsigned short, unsigned short, unsigned short, unsigned short);

extern int IsVisibleRound(unsigned short, unsigned short, unsigned short, unsigned short, int);

extern void RotatePos(int, int, int *, int *, int);

extern int DistanceCheck(int, int, unsigned short, unsigned short);

/* getTraceRoute 0x34214, 428 bytes: plan a route for an entity to (x, y). Straight when the way is clear;
   otherwise search rings of 10..390 pixels in 36 directions for a corner visible from both ends and keep
   the shortest detour. Returns 0 when there is none. */
int getTraceRoute(int index, unsigned short x, unsigned short y)
{
    Entity *entity;
    int best;
    int top;
    int distance;
    int i;
    PolarPos polar;     /* search position around the target */
    int corner[2];
    int bestCorner[2];  /* corner of the shortest detour so far */

    entity = &gEntity.entities[index];
    for (i = 0; i < 20; i++)
        gEntity.entities[index].routeHalves[i] = -1;
    gEntity.entities[index].routeHalves[0] = x;
    gEntity.entities[index].routeHalves[1] = y;
    if (IsVisible(gEntity.entities[index].xy[0], gEntity.entities[index].xy[1], x, y) == 1)
        return 1;
    best = NO_ROUTE;
    for (polar.radius = 10; polar.radius != 400; polar.radius += 10) {
        top = y - polar.radius;
        for (polar.angle = 0; polar.angle != 36 * 360; polar.angle += 360) {
            corner[0] = x;
            corner[1] = top;
            RotatePos(x, y, &corner[0], &corner[1], polar.angle / 36);
            if (IsVisibleRound(x, y, corner[0], corner[1], 5) == 1
                && IsVisibleRound(corner[0], corner[1], gEntity.entities[index].xy[0],
                                  gEntity.entities[index].xy[1], 5) == 1) {
                distance = polar.radius + DistanceCheck(x, y, corner[0], corner[1]);
                if (best > distance) {
                    bestCorner[0] = corner[0];
                    bestCorner[1] = corner[1];
                    best = distance;
                }
            }
        }
    }
    if (best == NO_ROUTE) {
        for (i = 0; i < 20; i++)
            entity->routeHalves[i] = -1;
        return 0;
    }
    gEntity.entities[index].routeHalves[0] = bestCorner[0];
    gEntity.entities[index].routeHalves[1] = bestCorner[1];
    gEntity.entities[index].routeHalves[2] = x;
    gEntity.entities[index].routeHalves[3] = y;
    IsVisible(gEntity.entities[index].xy[0], gEntity.entities[index].xy[1], bestCorner[0], bestCorner[1]);
    return 1;
}

/* DecideCrossDirect 0x3445c: face the entity toward the quadrant that holds (x, y). */
void DecideCrossDirect(int slot, int x, int y) {
    if (x < gEntity.entities[slot].xy[0] && y < gEntity.entities[slot].xy[1]) gEntity.entities[slot].facing = 3;
    else if (x >= gEntity.entities[slot].xy[0] && y < gEntity.entities[slot].xy[1]) gEntity.entities[slot].facing = 0;
    else if (x < gEntity.entities[slot].xy[0]) gEntity.entities[slot].facing = 2;
    else gEntity.entities[slot].facing = 1;
}
/* HasControl; DistanceCheck;
   GetCrossDirect. */
extern int GetAIState(int slot), SQR(int value), ROOT(long long value);

/* GetCrossDirect 0x344b4, 26 bytes */
int GetCrossDirect(int x1, int y1, int x2, int y2) {
    if (x2 < x1) {
        if (y2 >= y1) return 2;
        return 3;
    }
    return y2 < y1 ? 0 : 1;
}

/* DecideDirect 0x344d0: face the entity toward (x, y) along the dominant axis. */
void DecideDirect(int slot, int x, int y) {
    int dx = x - gEntity.entities[slot].xy[0];
    int dy = y - gEntity.entities[slot].xy[1];
    if ((dx < 0 ? -dx : dx) > (dy < 0 ? -dy : dy)) {
        if (dx > 0) gEntity.entities[slot].facing = 1;
        else gEntity.entities[slot].facing = 3;
    } else {
        if (dy > 0) gEntity.entities[slot].facing = 2;
        else gEntity.entities[slot].facing = 0;
    }
}

/* getEnemyName 0x34534, 324 bytes */
int getEnemyName(void *destination, unsigned kind, unsigned variant) {
    unsigned char *data, *cursor;
    int index, entries, found, offset, count, stride, contentBase;
    unsigned length;
    FileOpen("data/enmkindb.dat", 1);
    data = FilePoint.data;
    entries = (data[1] + data[2] * 256) / 4;
    cursor = data + 1;
    index = 0;
    while (index < entries) {
        unsigned char *pos = cursor;
        cursor += 4;
        unsigned char *entry = data + (pos[0] + pos[1] * 256);
        if (entry[0] == kind && entry[1] == variant) {
            int originalLength = entry[16];
            found = 1;
            if (nLanguage == 0) {
                memcpy(destination, entry + 18, originalLength);
            }
            goto loaded;
        }
        index++;
    }
    found = 0;
    index = 9999;
loaded:
    FileClose();
    if (nLanguage == 0) {
        return found;
    }
    if (found != 1) {
        return found;
    }
    offset = 0;
    count = 0;
    if (nLanguage == 1) {
        FileOpen("data/ko/enmkindb.dat", 1);
    } else if (nLanguage == 2) {
        FileOpen("data/jp/enmkindb.dat", 1);
    } else if (nLanguage == 4) {
        FileOpen("data/ch1/enmkindb.dat", 1);
    } else if (nLanguage == 5) {
        FileOpen("data/ch2/enmkindb.dat", 1);
    } else if (nLanguage == 3) {
        FileOpen("data/tha/enmkindb.dat", 1);
    }
    data = FilePoint.data;
    memcpy(&count, data, 4);
    stride = (data[4] + 1) * 4;
    index *= stride;
    contentBase = stride * count;
    memcpy(&length, data + index + 9, 4);
    memcpy(&offset, data + index + 5, 4);
    int position = contentBase + 5 + offset;
    memset(destination, 0, 4);
    memcpy(destination, FilePoint.data + position, length);
    FileClose();
    return found;
}

/* SetAIStateKey 0x346b0, 32 bytes */
void SetAIStateKey(int slot, short key) { gEntity.entities[slot].aiKey = key; }

/* More leaves below . Callees stay external. */
extern int WINE_ROOT(int value);

extern void KeyPopupSelectCount(int key);

void SetEntityMotionFrame(int frame, int slot) {
    gEntity.entities[slot].parts.motionFrame = (unsigned char)frame;
    if (frame > 0) return;
    gEntity.entities[slot].frameMode3 = 0;
    gEntity.entities[slot].frameMode2 = 0;
    gEntity.entities[slot].stepFlagFirst = 0;
    gEntity.entities[slot].stepFlagSecond = 0;
    gEntity.entities[slot].unk_1100 = 0;
}

/* GetAIState 0x34710, 32 bytes */
int GetAIState(int slot) { return gEntity.entities[slot].aiState; }

/* DrawEntityInfoScaled 0x34730.
   The visible flag is the entity byte at +0x10df.
   GetAIState is called again for each compare; the original does not reuse one result. */

extern int GetAIState(int index);

extern int GetMenuStateVal(int which);

extern void DrawEntityNameScaled(int index);

/* DrawEntityInfoScaled 0x34730, 116 bytes */
void DrawEntityInfoScaled(void) {
    int index;
    for (index = 1; index < gEntityCount; index++) {
        if (GetAIState(index) == 0x32) continue;
        if (gEntity.entities[index].nameAlpha != 0 && GetMenuStateVal(0) == 2 &&
            GetAIState(index) != 3 && GetAIState(index) != 0x23 && GetAIState(index) != 0x32)
            DrawEntityNameScaled(index);
    }
}

#ifndef C2R_PORT
_Static_assert(sizeof(int) == 4 && sizeof(long) == 4 && sizeof(void *) == 4, "ARM32 matching widths");
#endif

extern int getSkillVal(int);

extern int GetAIState(int);

int GetEntityDMG(int actor, int explicit_damage, int mode)
{
    int physical, magical, low, physical_weight, magic_weight, recall_weight;
    int damage;
    int percent;
    unsigned target;

    if (mode == 1)
        return explicit_damage;
    if (!gEntity.entities[actor].type) {
        low = gEntity.entities[actor].minimumAttack;
        physical = low + WINE_RAND(gEntity.entities[actor].maximumAttack - low);
    } else
        return gEntity.entities[actor].maximumAttack;
    low = Xion.record.magicalAttackMin;
    magical = low + WINE_RAND(Xion.record.magicalAttackMax - low);
    physical_weight = getSkillVal(0x97);
    magic_weight = getSkillVal(0x98);
    recall_weight = getSkillVal(0xc1);
    if (magic_weight < recall_weight)
        magic_weight = getSkillVal(0xc1);
    else
        magic_weight = getSkillVal(0x98);
    if (physical_weight) {
        damage = physical * physical_weight;
        if (magic_weight) {
            damage = damage / 100;
            magical = magical * magic_weight / 100;
            damage += magical;
        } else {
            damage = damage / 100;
        }
    } else if (magic_weight) {
        damage = magical * magic_weight / 100;
    } else {
        damage = magical;
        if (gEntity.entities[actor].signedUnk28 > (int)Xion.record.magicalAttackMax)
            damage = physical;
        else if ((unsigned)(Xion.record.job - 9) < 3 &&
                 GetAIState(actor) > 4 && GetAIState(actor) < 10)
            damage = physical;
    }
    target = gEntity.entities[actor].targetIndex;
    if (target != 255 && gEntity.entities[target].level >
        gEntity.entities[actor].level)
        damage = damage * ((int)Xion.record.unk_8816[4] + 100) / 100;
    percent = gEntity.entities[actor].frameAttributes[6];
    if (percent)
        return damage * percent / 100;
    return damage;
}

/* ImpactEntityVector (0x34b14), called by combat knockback. */

extern int GetAIState(int), WINE_RAND(int), __aeabi_idiv(int,int);

extern void ChangeToVector(int *,int *,int);

/* ImpactEntityVector 0x34b14, 148 bytes */
void ImpactEntityVector(int unused_a, int unused_b, int slot, int force, int flag, int dx, int dy) {
    if (dx == 0 && dy == 0) {
        return;
    }
    Entity *entity = &gEntity.entities[slot];
    if (GetAIState(slot) == 4 && flag == 0) {
        entity->verticalVelocity = 0;
    }
    int magnitude = force;
    magnitude += WINE_RAND(force / 5);
    magnitude += __aeabi_idiv(force, -10);
    int vx = dx;
    int vy = dy;
    ChangeToVector(&vx, &vy, magnitude);
    if (vx >= 0) {
        if (vy >= 0) {
            entity->facing = 3;
        }
        else {
            entity->facing = 2;
        }
    } else {
        if (vy >= 0) {
            entity->facing = 0;
        }
        else {
            entity->facing = 1;
        }
    }
    entity->velocityX = vx;
    entity->velocityY = vy;
}

/* HasControl 0x34ba8, 16 bytes */
int HasControl(void) { return GetAIState(0) != 4; }

/* getArriveEntityCount 0x34bb8, 48 bytes */
int getArriveEntityCount(void) {
    int index = 1;
    int count = 0;
    while (index < gEntityCount) {
        count += (unsigned)(GetAIState(index) - 50) > 0;
        index++;
    }
    return count;
}

#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
#endif

/* EnemyMove takes three arguments; its body never reads r3. */
extern int EnemyMove(int, int, int);

/* EnemyTrace 0x34d58: step toward the head route point; on success pop it (the original
   moves eighteen bytes down by one point). Returns whether the route is exhausted. */
int EnemyTrace(int slot) {
    int arrived = 1;
    if (gEntity.entities[slot].route[0].coordinates.x != -1) {
        arrived = 0;
        if (EnemyMove(slot, (unsigned short) gEntity.entities[slot].route[0].coordinates.x,
                      (unsigned short) gEntity.entities[slot].routeHalves[1])) {
            memcpy(&gEntity.entities[slot].route[0], &gEntity.entities[slot].route[1], 18);
            arrived = gEntity.entities[slot].route[0].coordinates.x == -1;
        }
    }
    return arrived;
}

/* GetAISubStateFrame 0x34dc4, 36 bytes */
int GetAISubStateFrame(int slot) { return gEntity.entities[slot].aiSubFrame; }

/* SetMotionState 0x35200, 32 bytes */
void SetMotionState(int slot, short value) { gEntity.entities[slot].motionState = value; }

extern void SetAttackedEffect(int x, int y, int kind);

extern void SetAniDigit(int number, int x, int y, int kind, int flag);

/* The old-style call preserves the original Thumb argument setup order. */
extern int SetAIState();

/* SetAttackEnemyToEnemy 0x3537c, 220 bytes */
void SetAttackEnemyToEnemy(int unused, int idx, int value) {
    Entity *e = &gEntity.entities[idx];
    int ex = e->x;
    int rx = WINE_RAND(10);
    int ey = e->y;
    int ry = WINE_RAND(30);
    int x = ex + rx - 5;
    int y = ey - ry + 5;
    int d;
    SetAttackedEffect(x, y, 1);
    d = value - e->signedUnk2c;
    if (d < 0)
        d = WINE_RAND(2) + 1;
    SetAniDigit(d, e->x, e->y - e->height, 0, 6);
    if (WINE_RAND(3) == 1) {
        if (GetAIState(0) <= 10 || GetAIState(0) > 34)
            SetAIState(0, 2);
    }
    {
        int v = e->health - d;
        if (v < 0)
            e->health = 0;
        else
            e->health = v;
    }
    if (gEnemyTown.wave != 255) {
        gEnemyTown.hits++;
    }
    if (e->health == 0)
        SetAIState(idx, 58);
}

/* GetMotionState 0x35458, 228 bytes */
int GetMotionState(int slot) {
    int aiState = GetAIState(slot);
    int result;
    if (gEntity.entities[slot].type == 0 && (unsigned)(aiState - 20) <= 14) {
        return gEntity.entities[slot].unsignedMotionState;
    }
    switch (aiState) {
    case 0:
    case 53:
    case 55:
    case 62:
        result = 0;
        break;
    case 56: {
        unsigned kind = gEntity.entities[slot].selectedAttack;
        if (kind == 0) {
            result = 5;
        } else if (kind == 1) {
            result = 6;
        } else if (kind == 2) {
            result = 7;
        } else if (kind == 3) {
            result = 8;
        } else if (kind == 4) {
            result = 9;
        } else {
            result = 10;
        }
        break;
    }
    case 2:
    case 57:
    case 58:
    case 59:
    case 60:
    case 61:
        result = 2;
        break;
    case 51:
    case 54:
    case 70:
        result = 1;
        break;
    case 35:
        result = 4;
        break;
    case 3:
        result = 3;
        break;
    case 50:
        result = 50;
        break;
    default:
        result = aiState;
        break;
    }
    if (gEntity.entities[slot].type == 0) {
        result += gEntity.entities[slot].weaponKind * 40;
    }
    return result;
}

/* local copy of include/entity-motion.h with the proposed MotionStep layout */

typedef struct MotionPart {
    unsigned short image;
    unsigned char position[3];
    unsigned char flags[2];
}
 __attribute__((packed)) MotionPart;

typedef struct MotionFrame {
    unsigned char count;
    MotionPart *parts;
}
 MotionFrame;

typedef struct MotionStep {
    unsigned char bodyPart;
    unsigned short frame;
    MotionFrame unk_4;  /* proposed header change: count/parts pair has MotionFrame's layout */
}
 MotionStep;

typedef struct MotionSet {
    int count;
    MotionStep *steps;
}
 MotionSet;

typedef struct MotionGrid {
    unsigned char unk_0[2];
    unsigned char width;
    unsigned char height;
    void *data;
}
 MotionGrid;

typedef struct EntityKindDataRecord {
    MotionFrame *frames;
    MotionSet *sets;
    MotionGrid *grids;
    unsigned char kind;
    unsigned char unk_d;
    unsigned short unk_e;
    unsigned short setCount;
    unsigned short frameCount;
    unsigned short gridCount;
    unsigned short unk_16;
    unsigned char *gridKinds;
    unsigned char imageCount;
    unsigned short *imageSizes;
    unsigned char *imageHeights;
    void *images[10];
    void *frameData;
}
 EntityKindDataRecord;

extern EntityKindDataRecord gEntityKindData[20];

_Static_assert(sizeof(MotionPart) == 7, "entity motion part stride");

#ifndef C2R_PORT
_Static_assert(sizeof(MotionFrame) == 8, "entity motion frame stride");
#endif

#ifndef C2R_PORT
_Static_assert(sizeof(MotionStep) == 12, "entity motion step stride");
#endif

#ifndef C2R_PORT
_Static_assert(sizeof(MotionSet) == 8, "entity motion set stride");
#endif

#ifndef C2R_PORT
_Static_assert(sizeof(MotionGrid) == 8, "entity motion grid stride");
#endif

#ifndef C2R_PORT
_Static_assert(sizeof(EntityKindDataRecord) == 0x54, "entity kind data stride");
#endif

_Static_assert(__builtin_offsetof(MotionStep, frame) == 2, "motion step frame index");

#ifndef C2R_PORT
_Static_assert(__builtin_offsetof(MotionStep, unk_4) == 4, "motion step parts");
#endif

#ifndef C2R_PORT
_Static_assert(__builtin_offsetof(EntityKindDataRecord, frameData) == 0x50, "entity kind frame data");
#endif

extern void DrawMotion(int, MotionFrame *, int, int, int, int, int, int, int, int, void *);

enum {
    AI_STATE_HIT = 2,
    AI_STATE_SPAWN = 3,
    AI_STATE_DEFEATED = 35,
    AI_STATE_HIDDEN = 50,
    AI_STATE_BOSS_CAST = 53,
    AI_STATE_FADE_OUT = 58,
    AI_STATE_FADE_IN = 59,
    AI_STATE_SPARK = 60,
    AI_STATE_GLOW = 61,
    ENTITY_TYPE_BOSS = 13,
    EFFECT_IMAGE_FLAG = 0x8000,
    COLOR_KEY = 0xf81f
};

extern unsigned char Ani12[];

extern int frame;

extern FileAllocation patterndata;

extern Image24 I_Effect[];

extern unsigned short Blend[][512];

extern int GetMotionState(int), GetAIState(int), GetAISubState(int), GetAISubStateFrame(int);

extern int GetStanceChangeSkillIndex(int, int, int);

extern void SetTouchAreaNewEx(int, int, int, int, int, int);

extern void DrawEffectSet(int image, int frame, signed char op, int x, int y, int absolute);

extern void WINE_DrawImage24Fastest(Image24 *, int, int, void *);

extern void WINE_DrawImage24alpha(Image24 *, int, int, int, int, int, int, int, int, int, void *);

extern void WINE_DrawImageEffect(Image24 *, int, int, int, int, int, int, int, void *, int, int, int, void *);

extern void WINE_DrawImageEffectScale(Image24 *, int, int, int, int, void *, int, int, int, void *);

extern int EffectStackCheck(int);

extern int getimageIndex(MotionPart *), getspotX(MotionPart *), getspotY(MotionPart *);

extern int getPartAlpha(MotionPart *), getPartOp(MotionPart *), getPartEffect(MotionPart *);

extern int getPartColor(MotionPart *), getPartRotate(MotionPart *), getPartScale(MotionPart *);

extern int getPartsIndex(MotionPart *), getPartIndex(MotionPart *);

/* DrawEntity 0x355c8, 2216 bytes */
void DrawEntity(int index, int alpha, int motionModeBase, int pass)
{
    Entity *entity = &gEntity.entities[index];
    EntityKindDataRecord *kind = &gEntityKindData[entity->partKind];
    int motion = GetMotionState(index);
    int tint1;
    int fade;
    int bodyPart;
    int tint2;
    MotionFrame *motionFrame;
    int tint3;
    int scale;
    int drawAlpha;
    MotionStep *step;
    int i;
    unsigned short shape;
    int flags;
    MotionFrame *partList;
    MotionSet *set;

    if (index == 0) {
        SetTouchAreaNewEx(m_ScopeRate * (entity->x - 18 - RelPos.values[0]) / 100,
                          m_ScopeRate * (entity->y - 50 - RelPos.values[1]) / 100,
                          m_ScopeRate * 36 / 100 / m_scale,
                          m_ScopeRate * 56 / 100 / m_scale, 0, 2);
    }
    set = &kind->sets[GetStanceChangeSkillIndex(index, motion, entity->facing)];
    if (gEntity.entities[index].type != 0 && motion * 4 + entity->facing >= kind->setCount)
        return;
    if (entity->skills[motion * 4 + entity->facing] > kind->setCount)
        return;
    if (DESet.record.noWeapon == 1 && motion == 0 && index == 0)
        set = &kind->sets[entity->facing + 4];

    if (GetAIState(index) == AI_STATE_SPAWN && index != 0) {
        step = &set->steps[4];
        motionFrame = &kind->frames[step->frame];
        partList = &step->unk_4;
        bodyPart = step->bodyPart;
        tint2 = entity->motionFrame * -2;
    } else if (GetAIState(index) == AI_STATE_DEFEATED && index != 0) {
        step = set->steps;
        motionFrame = &kind->frames[step->frame];
        partList = &step->unk_4;
        bodyPart = step->bodyPart;
        tint2 = entity->actionFrame * -7;
    } else {
        if (entity->motionFrame >= kind->sets[GetStanceChangeSkillIndex(index, GetMotionState(index), entity->facing)].count)
            return;
        step = &set->steps[entity->motionFrame];
        motionFrame = &kind->frames[step->frame];
        partList = &step->unk_4;
        bodyPart = step->bodyPart;
        tint2 = 0;
    }

    shape = DESet.record.shapeOverride;
    drawAlpha = alpha;
    if (shape != 0 && index == 0 && shape < kind->frameCount) {
        motionFrame = &kind->frames[shape];
    } else if (GetAIState(index) == AI_STATE_HIT) {
        if (entity->actionFrame == 0)
            tint2 = 200;
        else if (entity->actionFrame == 1)
            tint2 = 120;
        else if (entity->actionFrame == 2)
            tint2 = 60;
        else if (entity->actionFrame == 3)
            tint2 = 20;
    } else if (GetAIState(index) == AI_STATE_FADE_OUT) {
        drawAlpha = entity->actionFrame * -30;
    } else if (GetAIState(index) == AI_STATE_FADE_IN) {
        tint2 = entity->actionFrame * 30;
    }

    fade = DESet.record.fadePhase[index];
    if (fade >= 1 && fade <= 9) {
        drawAlpha = fade * -25;
        tint2 = fade * -3;
    } else if (fade == 10 || fade == 30) {
        return;
    } else if (fade >= 21 && fade <= 29) {
        drawAlpha = (fade - 30) * 25;
        tint2 = (fade - 30) * 3;
    }

    tint1 = tint2;
    tint3 = tint2;
    switch (GetAISubState(index)) {
    default:
        flags = 0;
        break;
    case 2:
        flags = 16;
        break;
    case 20:
        switch (GetAISubState(index)) {
        default:
            flags = 0;
            break;
        case 5:
            flags = 0;
            drawAlpha = -192;
            tint3 = tint2 = tint1 = 0;
            break;
        case 4:
            flags = 0;
            drawAlpha = -72;
            tint3 = tint2 = tint1 = 60;
            break;
        case 3:
            flags = 0;
            drawAlpha = 0;
            tint3 = tint2 = tint1 = 200;
            break;
        case 2:
            flags = 0;
            drawAlpha = 0;
            tint3 = tint2 = tint1 = 120;
            break;
        case 1:
            flags = 0;
            drawAlpha = 0;
            tint3 = tint2 = tint1 = 60;
            break;
        case 0:
            flags = 0;
            drawAlpha = 0;
            tint3 = tint2 = tint1 = 20;
            break;
        }
        break;
    case 3:
        flags = 0;
        tint2 = 50;
        break;
    case 9:
        flags = 0;
        tint3 = tint1 = -20;
        break;
    case 4:
        flags = 0;
        tint1 = 50;
        break;
    case 5:
        flags = 0;
        if (gEntity.entities[index].aiSubFrame & 1)
            tint3 = tint2 = tint1 = -30;
        else
            tint3 = tint2 = tint1 = 100;
        break;
    case 6:
        tint3 = 50;
        flags = 19;
        tint2 = 50;
        tint1 = 150;
        break;
    case 7:
        flags = 0;
        tint3 = tint2 = tint1 = -10;
        break;
    case 8:
        flags = 0;
        tint3 = tint2 = tint1 = 50;
        break;
    }

    scale = 128;
    if (entity->frameAttributes[5] != 0)
        scale = (entity->frameAttributes[5] << 7) / entity->frameAttributes[7];
    if (GetAISubState(index) == 13)
        scale = 100 - GetAISubStateFrame(index) * 20;
    CHECKcount++;
    if (GetAIState(index) == AI_STATE_HIDDEN)
        return;
    if (GetAIState(index) == AI_STATE_GLOW)
        DrawEffectSet(114, entity->actionFrame, 0, entity->x, entity->y + entity->seed / -10000, 0);
    if (entity->type == ENTITY_TYPE_BOSS) {
        if (GetAIState(index) == AI_STATE_BOSS_CAST) {
            unsigned char (*rows)[55] = (unsigned char (*)[55])patterndata.data;
            DrawEffectSet(rows[entity->pattern * 3 + (entity->phase & 3)][entity->selectedAttack + 20],
                          entity->actionFrame, 0, entity->x, entity->y + entity->seed / -10000, 0);
        }
        if ((entity->phase & 3) == 1)
            tint1 = Ani12[frame % 12] + 20;
    }

    for (i = 0; i <= partList->count; i++) {
        if (i == bodyPart && pass == 0) {
            if (alpha == 0) {
                if (drawAlpha != 0)
                    WINE_DrawImage24alpha(&I_Default24[46], entity->x - RelPos.values[0] - I_Default24[46].width / 2,
                                          entity->y - RelPos.values[1] - I_Default24[46].height / 2,
                                          I_Default24[46].width, I_Default24[46].height, 0, 0, 0, 32,
                                          (unsigned short)(drawAlpha + 255), getOffScreen());
                else
                    WINE_DrawImage24Fastest(&I_Default24[46], entity->x - RelPos.values[0] - I_Default24[46].width / 2,
                                            entity->y - RelPos.values[1] - I_Default24[46].height / 2, getOffScreen());
            }
            if (DESet.record.zPosition[index] != 0) {
                DrawMotion(index, motionFrame, entity->x - RelPos.values[0],
                           entity->y - RelPos.values[1] - DESet.record.zPosition[index],
                           0, 0, 0, drawAlpha, flags, motionModeBase * 16 + 1, getOffScreen());
            } else if (entity->seed != 0) {
                DrawMotion(index, motionFrame, entity->x - RelPos.values[0],
                           entity->y - RelPos.values[1] + entity->seed / -10000,
                           tint1, tint2, tint3, drawAlpha, flags, motionModeBase * 16 + 1, getOffScreen());
            } else {
                DrawMotion(index, motionFrame, entity->x - RelPos.values[0], entity->y - RelPos.values[1],
                           tint1, tint2, tint3, drawAlpha, flags, motionModeBase * 16 + 1, getOffScreen());
            }
        }
        if (i == partList->count)
            break;
        if (&partList->parts[i] != 0 && alpha == 0 && pass == 1) {
            int image = getimageIndex(&partList->parts[i]);
            int x = getspotX(&partList->parts[i]) - 250 + entity->x;
            int y = getspotY(&partList->parts[i]) - 250 + entity->y + entity->seed / -10000;
            int op;
            int effect;
            int color;
            int rotate;
            int partScale;
            getPartAlpha(&partList->parts[i]);
            op = getPartOp(&partList->parts[i]);
            effect = getPartEffect(&partList->parts[i]);
            color = getPartColor(&partList->parts[i]);
            rotate = getPartRotate(&partList->parts[i]);
            partScale = getPartScale(&partList->parts[i]);
            if (image < EFFECT_IMAGE_FLAG) {
                getPartsIndex(&partList->parts[i]);
                getPartIndex(&partList->parts[i]);
            } else {
                image = EffectStackCheck(image - EFFECT_IMAGE_FLAG);
                if (partScale == 1)
                    WINE_DrawImageEffectScale(&I_Effect[image], x - RelPos.values[0], y - RelPos.values[1],
                                              rotate, effect, Blend[effect], op * scale >> 7, color, COLOR_KEY, getOffScreen());
                else
                    WINE_DrawImageEffect(&I_Effect[image], x - RelPos.values[0], y - RelPos.values[1],
                                         I_Effect[image].width, I_Effect[image].height, 0, 0, rotate,
                                         Blend[effect], op * scale >> 7, color, COLOR_KEY, getOffScreen());
            }
        }
    }
    if (GetAIState(index) == AI_STATE_SPARK)
        DrawEffectSet(100, entity->actionFrame, 0, entity->x, entity->y, 0);
}

#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
#endif

extern int GetAIState(int), GetMenuStateVal(int);

extern void DrawEntity(int, int, int, int);

/* DrawEneitys 0x35e70, 344 bytes */
/* Draws the active entities whose y lies in [low, high), sorted by y (simple
 * exchange sort). The player (slot 0) is drawn 64 px left when its unk_1101
 * flag is set. NEAR (3 bytes): retail addresses y in the sort as
 * (entity + 0xfea) + 4; see the o18 report. */
void DrawEneitys(int unused, int low, int high) {
    int list[25];
    int scan, count, i, j;
    memset(list, 0, sizeof list);
    count = 0;
    for (scan = 0; scan < 25; scan++) {
        if (gEntity.entities[scan].active && gEntity.entities[scan].xy[1] >= low && gEntity.entities[scan].xy[1] < high)
            list[count++] = scan;
    }
    if (count > 1) {
        for (i = 0; i < count - 1; i++) {
            for (j = i + 1; j < count; j++) {
                int a = list[i];
                if (gEntity.entities[a].xy[1] > gEntity.entities[list[j]].xy[1]) {
                    list[i] = list[j];
                    list[j] = a;
                }
            }
        }
    }
    for (i = 0; i < count; i++) {
        int n = list[i];
        if (GetAIState(n) != 50 && DESet.record.hidden[n] != 1 &&
            (gEntity.entities[n].invulnerabilityTimer == 0 || GetMenuStateVal(0) != 2)) {
            if (!gEntity.entities[0].hitCooldown || n != 0) DrawEntity(n, 0, 0, 0);
            else DrawEntity(n, -64, 0, 0);
        }
    }
}

extern int GetAIState(int), GetMotionState(int);

/* GetMotionsIndex 0x36118, 100 bytes */
int GetMotionsIndex(int slot) {
    /* The native halfword load is signed, including the rejection of negatives. */
    if (gEntity.entities[slot].type == 0 && (short)Xion.halves[0x43a2] > 0 &&
        GetAIState(slot) <= 7 && GetAIState(slot) > 4) {
        return GetAIState(slot) + 1000;
    }
    return GetMotionState(slot);
}

_Static_assert(__builtin_offsetof(Entity, type) == 0x10f5,
               "entity kind offset");

/* IsHeatableEntity 0x3617c, 80 bytes */
int IsHeatableEntity(int slot) {
    unsigned char kind;
    if (GetAIState(slot) == 3) return 0;
    if (GetAIState(slot) == 35) return 0;
    if (GetAIState(slot) == 50) return 0;
    kind = gEntity.entities[slot].type;
    return kind == 200 ? 0 : kind != 255;
}

#define ENTITY_TYPE_NO_REGEN 200
#define ENTITY_TYPE_BOSS 13
#define ENTITY_TYPE_ELITE 2     /* invented reading: the rarer variant a regenerated enemy can roll */
#define ENTITY_TYPE_CHAMPION 7  /* invented reading */
#define AI_STATE_DEAD 50
#define AI_SUBSTATE_SUMMONED 21 /* invented reading: summoned enemies never come back */
#define AI_SUBSTATE_RESPAWN 20
#define NO_WAVE 255

extern int GetAIState(int), GetAISubState(int), WINE_RAND(int), SetAIState(int, int);

extern void SetAISubState(int, int, int, int), SetEnemyStat(int, int, int);

extern int getGenableRaandomPos(void *, int, int, int, int, int);

/* RegenEnemy 0x36494, 520 bytes: bring a dead enemy back. In an enemy-town fight it respawns at once
   near the spawn point; elsewhere after a random wait, possibly as a stronger variant. Returns 1 when it
   came back. */
int RegenEnemy(int index)
{
    int roll;
    int type;

    if (index > 25)
        return 0;
    if (gEntity.entities[index].type == ENTITY_TYPE_NO_REGEN)
        return 0;
    if (GetAIState(index) != AI_STATE_DEAD)
        return 0;
    if (GetAISubState(index) == AI_SUBSTATE_SUMMONED)
        return 0;
    if (DESet.record.blockRegen == 1)
        return 0;
    if (arenatag == 1)
        return 0;
    if (MyDungeon.active == 1)
        return 0;
    if (gEnemyTown.wave != NO_WAVE) {
        SetAIState(index, 0);
        gEntity.entities[index].health = gEntity.entities[index].maximumHealth;
        SetAISubState(index, AI_SUBSTATE_RESPAWN, 5, 0);
        getGenableRaandomPos(&cumap, index, gEnemyTown.spawnX - 3, gEnemyTown.spawnY - 3, 6, 6);
        return 1;
    }
    if (gEntity.entities[index].actionFrame < 100) {
        if (Xion.record.extreme == 0)
            return 0;
        if (gEntity.entities[index].actionFrame < 50 && Xion.record.extreme == 1)
            return 0;
    }
    if (gEntity.entities[index].type == ENTITY_TYPE_BOSS && MyDungeon.cleared == 1)
        return 0;
    roll = WINE_RAND(100);
    if (Xion.record.extreme == 1)
        roll = WINE_RAND(60);
    if (roll != 50)
        return 0;
    SetAIState(index, 0);
    type = gEntity.entities[index].type;
    if ((type >= 4 && type <= 7) || type == ENTITY_TYPE_ELITE) {
        roll = WINE_RAND(100);
        if (Xion.record.extreme == 1)
            roll = WINE_RAND(50);
        if (roll < 3) {
            switch (WINE_RAND(100) % 4) {
            case 0:
            case 1:
            case 2:
            case 3:
                gEntity.entities[index].type = ENTITY_TYPE_CHAMPION;
                break;
            }
        } else
            gEntity.entities[index].type = ENTITY_TYPE_ELITE;
    }
    SetEnemyStat(index, gEntity.entities[index].level, 1);
    SetAISubState(index, AI_SUBSTATE_RESPAWN, 5, 0);
    gEntity.entities[index].xy[0] = gEntity.entities[index].baseXY[0];
    gEntity.entities[index].xy[1] = gEntity.entities[index].baseXY[1];
    return 1;
}

extern int IsHeatableEntity(int);

extern int GetScreenSizeX(void);

extern int GetScreenSizeY(void);

/* GetAttackAbleEntityInScreen 0x36fd0, 316 bytes: a random entity that can be hit and stands inside the
   viewport, or -1 when there is none (100 random draws after a full scan proved one exists). */
int GetAttackAbleEntityInScreen(void)
{
    int i;
    int none;
    int tries;
    int index;

    if (gEntityCount == 1)
        return -1;
    none = 1;
    for (i = 1; i < gEntityCount; i++) {
        if (IsHeatableEntity(i) == 1
            && gEntity.entities[i].xy[0] >= RelPos.values[0]
            && gEntity.entities[i].xy[1] >= RelPos.values[1]
            && gEntity.entities[i].xy[0] < RelPos.values[0] + GetScreenSizeX()
            && gEntity.entities[i].xy[1] < RelPos.values[1] + GetScreenSizeY())
            none = 0;
    }
    if (none == 1)
        return -1;
    for (tries = 100; tries != 0; tries--) {
        index = WINE_RAND(gEntityCount - 2) + 1;
        if (IsHeatableEntity(index) == 1
            && gEntity.entities[index].xy[0] >= RelPos.values[0]
            && gEntity.entities[index].xy[1] >= RelPos.values[1]
            && gEntity.entities[index].xy[0] < RelPos.values[0] + GetScreenSizeX()
            && gEntity.entities[index].xy[1] < RelPos.values[1] + GetScreenSizeY())
            return index;
    }
    return -1;
}

extern int GetDerivativeCount(int, int), GetDerivativeNumber(int, int);

extern void CallEffectSet(int, int, int, int, int);

extern int GetEntityDMG(int, int, int);

extern int SetAttack(int, int, int, int);

extern void SetMenuStateVal(int, int);

extern void vibration(int, int);

extern int gEntityCount;

/* SetAttackEnemy: resolve an enemy hit on the player (entity 0): guard, dodge, the mana shield
   derivative (kind 93), damage reduction, health loss, revival and death. */
void SetAttackEnemy(int attacker, int damage)
{
    int roll;
    int remaining;
    int shield;
    int i;
    short level;
    short dodge;
    int x;
    int y;
    unsigned char revival;

    if (gEntity.entities[0].invulnerabilityTimer != 0)
        return;
    if (gEntity.entities[0].hitCooldown != 0)
        return;
    gEntity.entities[0].hitCooldown = 3;
    if (gEntity.entities[0].stepFlagSecond != 0)
        return;
    roll = WINE_RAND(500);
    level = gEntity.entities[0].level;
    if (gEntity.entities[attacker].level > level)
        roll = roll * (100 - Xion.record.unk_8816[4]) / 100;
    if (roll < (int)Xion.record.evasion * BAL_T.values[12] / 10 + level * BAL_T.values[13] / 10 +
                   BAL_T.values[14] / 10) {
        SetAniDigit(damage, gEntity.entities[0].xy[0], gEntity.entities[0].xy[1] - gEntity.entities[0].height, 0, 7);
        return;
    }
    if (GetDerivativeCount(93, 0) != 0) {
        shield = GetDerivativeNumber(93, 0);
        remaining = (unsigned short)gDerivative.records[shield].speed - damage;
        if (remaining > 0)
            gDerivative.records[shield].speed = remaining;
        else
            gDerivative.records[shield].active = 0;
        SetAniDigit(damage, gEntity.entities[0].xy[0], gEntity.entities[0].xy[1] - gEntity.entities[0].height, 0, 8);
        return;
    } else {
        roll = WINE_RAND(1000);
        if (gEntity.entities[attacker].level > gEntity.entities[0].level)
            roll = (100 - Xion.record.unk_8816[4]) * roll / 100;
        dodge = Xion.record.guardRatePermille;
        if (dodge > 500)
            dodge = 500;
        if (roll < dodge) {
            x = gEntity.entities[0].xy[0];
            i = WINE_RAND(10);
            y = gEntity.entities[0].xy[1];
            roll = WINE_RAND(10);
            CallEffectSet(144, x + i - 5, y + roll - 25, 0, 1);
            SetAniDigit(damage, gEntity.entities[0].xy[0], gEntity.entities[0].xy[1] - gEntity.entities[0].height, 0, 8);
            return;
        } else {
            x = gEntity.entities[0].xy[0];
            i = WINE_RAND(10);
            y = gEntity.entities[0].xy[1];
            roll = WINE_RAND(30);
            SetAttackedEffect(x + i - 5, y - roll + 5, 1);
            if ((short)Xion.record.damageReductionPermille != 0)
                damage = damage * (1000 - (short)Xion.record.damageReductionPermille) / 1000;
            if ((short)Xion.record.enemyAttackReductionPermille != 0)
                damage = damage * (1000 - (short)Xion.record.enemyAttackReductionPermille) / 1000;
            if (gEntity.entities[attacker].level > gEntity.entities[0].level)
                damage = damage * (100 - Xion.record.unk_8816[4]) / 100;
            damage -= gEntity.entities[0].signedUnk2c;
            if (damage < 0)
                damage = WINE_RAND(2) + 1;
            SetAniDigit(damage, gEntity.entities[0].xy[0], gEntity.entities[0].xy[1] - gEntity.entities[0].height, 0, 6);
            if (WINE_RAND(3) == 1 && (GetAIState(0) < 11 || GetAIState(0) > 34))
                SetAIState(0, 2);
            if (DESet.record.noDamage == 1)
                return;
            if ((short)Xion.record.damageReductionPermille != 0)
                damage = damage * (1000 - (short)Xion.record.damageReductionPermille) / 1000;
            damage = gEntity.entities[0].health - damage;
            if (damage < 0)
                gEntity.entities[0].health = 0;
            else
                gEntity.entities[0].health = damage;
            if (gEnemyTown.wave != 255)
                gEnemyTown.hits++;
            if (gEntity.entities[0].health == 0) {
                revival = Xion.record.unk_8816[1];
                if (revival > WINE_RAND(99)) {
                    CallEffectSet(106, gEntity.entities[0].xy[0], gEntity.entities[0].xy[1], 0, 1);
                    SetAniDigit(gEntity.entities[0].maximumHealth, gEntity.entities[0].xy[0],
                                gEntity.entities[0].xy[1] - gEntity.entities[0].height, 0, 3);
                    gEntity.entities[0].health = gEntity.entities[0].maximumHealth;
                    for (i = 1; i < gEntityCount; i++)
                        if (IsHeatableEntity(i))
                            SetAttack(0, i, GetEntityDMG(0, 0, 0) / 2, 1);
                    return;
                }
                subframe = 0;
                SetMenuStateVal(16, 0);
                Xion.record.deathSelection = 0;
                vibration(100, 200);
            } else {
                vibration(30, 100);
            }
            return;
        }
    }
}

/* GetEntityDirectKind 0x38e34, 64 bytes */
int GetEntityDirectKind(int slot) {
    unsigned char kind = gEntity.entities[slot].type;
    switch (kind) {
    case 0:
        return 1;
    case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 8: case 9: case 10: case 11: case 12: case 13:
    case 200: case 255:
        return 2;
    default:
        return 0;
    }
}
