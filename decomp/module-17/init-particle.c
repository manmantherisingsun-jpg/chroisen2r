#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <stdlib.h>
#include <string.h>
#endif

#include "../include/wine-drawing.h"
/* original object 17 (0x78748-0x7cf40, InitParticle .. DrawDerivative) as one unit, except DrawReverse and
   OperateAniDigit, which keep their own units: their per-unit flags (-fno-if-conversion; the OperateAniDigit
   scheduler flags) change other functions of this object, so the whole object cannot use them. The 22
   functions are in retail address order, each body unchanged from its registered exact unit. Retail anchors this
   object's read-only data in block 0xa4268 (DrawMotionBlur +0, DrawAniDigit +40, OperateDerivative +76). */
#include <stddef.h>
#include "../include/player.h"
#include "../include/geometry.h"
#include "../include/image.h"
#include "../include/effects.h"
#include "../include/entity.h"
#include "../include/map.h"
#include "../include/item-state.h"
#include "../include/world-globals.h"
#include "../include/derivative.h"
#include "../include/combat-feedback.h"
#include "../include/frame-buffer.h"
#include "../include/particle.h"
#include "../include/skill.h"
#include "../include/file.h"
#include "../include/menu-state.h"

#define PARTICLE_CAPACITY 100
#define PARTICLE_UNUSED 255
#define PARTICLE_FRACTION_BITS 10
#define SKILLS_PER_GROUP 50U
#define UNUSED_SKILL 255
#define SIGN(v) ((v) > 0 ? 1 : (v) < 0 ? -1 : 0)
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

enum { ANI_DIGIT_COUNT = 20 };

enum {
    DERIVATIVE_SLOTS = 20,
    DERIVATIVE_MARK = 46   /* I_Default24 image drawn over a derivative's destination */
};

/* .dynsym sizes: I_Default24 1600 bytes (100 images), I_Effect 480 bytes (30 images), Blend 10240 bytes (ten
   1024-byte tables), Ani12 12 bytes. */
extern Image24 I_Default24[100];
extern Image24 I_Effect[30];
extern unsigned char Blend[10240];
extern unsigned char Ani12[12];
extern unsigned char LastRunSkill[];

extern int WINE_RAND(int maximum);
extern int WINE_SIN(int angle), WINE_COS(int angle);
#ifndef C2R_PORT
extern unsigned strlen(const char *);
extern void *memcpy(void *, const void *, unsigned);
extern int abs(int);
#endif
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetScreenSizeX(void), GetScreenSizeY(void);
extern int GetMenuStateVal(int);
extern int DrawAlphabet2(unsigned char glyph, int x, int y, int extra, int draw);
extern int GetSkillLevel(int group, int index);
extern int getFormalEquationVal(int level, int power, int base, int scale);
extern unsigned __aeabi_uidiv(unsigned, unsigned);
extern int getChiper(int);





extern int EffectStackCheck(int index);
extern void DrawEffectSet(int, int, int, int, int, int);
extern int OperateAttackKind(int, int, int, int, int, int, int, int, int, int, int, int, int);
extern void OperateAttackKindEtc(int kind, int value, int duration, int offset);
extern int CallEffectSet(int kind, int x, int y, int mode, int extra);
/* No prototype in scope: retail passes the short coordinates without narrowing them
   (default argument promotions), unlike callers that see CallEffectSetFrame's (short, short, short,
   unsigned char, int, int) definition. */
extern void CallEffectSetFrame();
extern void ChangeToVector(int *x, int *y, int scale);
extern int DistanceCheck(int x1, int y1, int x2, int y2);
extern void GetDirecVal(unsigned direction, int value, int *x, int *y);
extern void RotatePosEllipe(int centerX, int centerY, int *x, int *y, int angle);
extern void RotatePosNormal(int centerX, int centerY, short *x, short *y, int angle);
extern void PullOnPivot(int x, int y, short *px, short *py, int scale);
extern int GetClosestBeatableEnemy(int x, int y, int *distance);
extern int GetAttackAbleEntityInScreen(void);
extern _Bool FileOpen(const char *path, int mode);
extern void FileClose(void);
extern void *MC_knlCalloc(unsigned), *getDPtr(void *);

/* InitParticle 0x78748, 36 bytes */
void InitParticle(void) {
    int offset = 0;
    do {
        Particle.bytes[offset + 62] = 255;
        offset += 68;
    } while (offset != 6800);
}

/* CreateParticle 0x7876c, 120 bytes */
void CreateParticle(int kind, int x, int y, int z, int vx, int vy, int vz,
                    int unused, int life, int mark, int flag) {
    int index;
    for (index = 0; index < 100; index++) {
        if (Particle.records[index].kind == 255) {
            Particle.records[index].lifetime = life;
            Particle.records[index].mark = mark;
            Particle.records[index].kind = kind;
            Particle.records[index].x = x << 10;
            Particle.records[index].y = y << 10;
            Particle.records[index].z = -(z << 10);
            Particle.records[index].vectorX = vx << 10;
            Particle.records[index].vectorY = vy << 10;
            Particle.records[index].vectorZ = vz << 10;
            Particle.records[index].elapsed = 0;
            Particle.records[index].frame = WINE_RAND(36) + 20;
            Particle.records[index].flag = flag;
            return;
        }
    }
}

/* CreateParticle2 0x787e4, 128 bytes */
void CreateParticle2(int kind, int x, int y, int z, int vx, int vy, int vz,
                    int unused, int life, int mark, int flag, int tail) {
    int index;
    for (index = 0; index < 100; index++) {
        if (Particle.records[index].kind == 255) {
            Particle.records[index].lifetime = life;
            Particle.records[index].mark = mark;
            Particle.records[index].kind = kind;
            Particle.records[index].x = x << 10;
            Particle.records[index].y = y << 10;
            Particle.records[index].z = -(z << 10);
            Particle.records[index].vectorX = vx << 10;
            Particle.records[index].vectorY = vy << 10;
            Particle.records[index].vectorZ = vz << 10;
            Particle.records[index].elapsed = WINE_RAND(10);
            Particle.records[index].frame = WINE_RAND(10) + 20;
            Particle.records[index].flag = flag;
            Particle.records[index].amount = tail;
            return;
        }
    }
}

/* CreateParticleEx (0x78864): initialize the first unused particle slot. */
void CreateParticleEx(int kind, int x, int y, int z, int ax, int ay, int az,
                      int vx, int vy, int vz, int unused, int life, int mark, int flag) {
    int index = 0;
    do {
        if (Particle.records[index].kind == PARTICLE_UNUSED) {
            Particle.records[index].lifetime = life;
            Particle.records[index].mark = mark;
            Particle.records[index].kind = kind;
            Particle.records[index].x = x << PARTICLE_FRACTION_BITS;
            Particle.records[index].y = y << PARTICLE_FRACTION_BITS;
            Particle.records[index].z = -(z << PARTICLE_FRACTION_BITS);
            Particle.records[index].unk_18[3] = ax << PARTICLE_FRACTION_BITS;
            Particle.records[index].unk_18[4] = ay << PARTICLE_FRACTION_BITS;
            Particle.records[index].unk_18[5] = -(az << PARTICLE_FRACTION_BITS);
            Particle.records[index].vectorX = vx << PARTICLE_FRACTION_BITS;
            Particle.records[index].vectorY = vy << PARTICLE_FRACTION_BITS;
            Particle.records[index].vectorZ = vz << PARTICLE_FRACTION_BITS;
            Particle.records[index].elapsed = 0;
            Particle.records[index].frame = WINE_RAND(10) + 20;
            Particle.records[index].flag = flag;
            return;
        }
        index++;
    } while (index != PARTICLE_CAPACITY);
}

/* OperateParticle 0x788f0, 2 bytes */
void OperateParticle(void) {}

/* DrawCritical 0x78938, 132 bytes */
void DrawCritical(int displacement) {
    char text[100] = "Ciritical";
    int index;
    int cursor = -45;
    for (index = 0; index < (int)strlen(text); index++) {
        unsigned char letter = text[index];
        int x = GetHScreenSizeX() + cursor + displacement;
        int y = GetHScreenSizeY();
        cursor += DrawAlphabet2(letter, x, y - 80, 5 - displacement, 1);
    }
}

/* DrawMotionBlur 0x789bc, 224 bytes */
void DrawMotionBlur(void) {
    int table[10] = {1, 2, 3, 2, 1, 2, 4, 8, 4, 2};   /* shift per level, then width per level */
    int shift = table[Xion.bytes[0x882a]];
    int width = table[Xion.bytes[0x882a] + 5];
    unsigned short *pixels = getOffScreen()->pixels;
    int y, x, j;
    for (y = 0; y < GetScreenSizeY(); y++) {
        unsigned short *source = pixels + y * GetScreenSizeX();
        source = (unsigned short *)((uintptr_t)source + width * 2);
        for (x = width; x < GetScreenSizeX(); x++, source++) {
            unsigned short *p = source;
            for (j = x - width + 1; j <= x; j++) {
                int a = p[-1];
                int b = *source;
                int value = (((a | (a << 16)) & 0x07e0f81f) * (width - 1) +
                             ((b | (b << 16)) & 0x07e0f81f)) >> shift;
                *p = (value & 0xfffff81f) | ((value & 0x07e00000) >> 16);
                p--;
            }
        }
    }
    Xion.bytes[0x882a]--;
}

/* getSkillVal 0x78a9c, 192 bytes */
int getSkillVal(unsigned kind)
{
    int slot;
    for (slot = 0; slot < 3; slot++) {
        unsigned char encoded = LastRunSkill[slot];
        if (encoded != UNUSED_SKILL) {
            unsigned group = encoded / SKILLS_PER_GROUP;
            unsigned index = encoded % SKILLS_PER_GROUP;
            SkillRecord *row = pSkill.groups[group] + index;
            int field;
            int level;
            SkillRecord *current;
            if (row->kinds[0] == kind) {
                field = 0;
            } else if (row->kinds[1] == kind) {
                field = 1;
            } else if (row->kinds[2] == kind) {
                field = 2;
            } else {
                continue;
            }
            level = GetSkillLevel(group, index);
            encoded = LastRunSkill[slot];
            group = encoded / SKILLS_PER_GROUP;
            index = encoded % SKILLS_PER_GROUP;
            current = pSkill.groups[group] + index;
            return getFormalEquationVal(level, current->equations[field], current->values[field], current->parameters[field]);
        }
    }
    return 0;
}

/* getSkillValInTaable 0x78b5c, 140 bytes */
int getSkillValInTaable(unsigned kind)
{
    int group;
    for (group = 0; group < 4; group++) {
        int index;
        for (index = 0; index < gSkillCount[group]; index++) {
            int field;
            for (field = 0; field < 3; field++) {
                if (pSkill.groups[group][index].kinds[field] == kind) {
                    return getFormalEquationVal(GetSkillLevel(group, index),
                                                pSkill.groups[group][index].equations[field],
                                                pSkill.groups[group][index].values[field],
                                                pSkill.groups[group][index].parameters[field]);
                }
            }
        }
    }
    return 0;
}

/* getSkillValIndex 0x78be8, 172 bytes */
int getSkillValIndex(unsigned kind, int group, int selected) {
    unsigned char family = pSkill.groups[group][selected].family;
    int index;
    int total = 0;
    for (index = 0; index < gSkillCount[group]; index++) {
        if (pSkill.groups[group][index].family == family) {
            int field;
            for (field = 0; field < 3; field++) {
                if (pSkill.groups[group][index].kinds[field] == kind) {
                    int level = GetSkillLevel(group, index);
                    SkillRecord *row = pSkill.groups[group] + index;
                    total += getFormalEquationVal(level, row->equations[field], row->values[field], row->parameters[field]);
                }
            }
        }
    }
    return total;
}
/* getSkillIndex 0x92f18, 24 bytes */
static inline int getSkillIndex(int group, int index) {
    return pSkill.groups[group][index].family;
}

/* SetLastRunSkill 0x78c94, 436 bytes */
void SetLastRunSkill(int skill) {
    int i;
    int count;
    LastRunSkill[0] = 255;
    LastRunSkill[1] = 255;
    LastRunSkill[2] = 255;
    if (skill < 50) {
        count = 0;
        for (i = 0; i < gSkillCount[0]; i++) {
            if (getSkillIndex(i / 50, i % 50) == getSkillIndex(skill / 50, skill % 50)) {
                LastRunSkill[count++] = i;
            }
        }
    } else if (skill < 100) {
        count = 0;
        for (i = 50; gSkillCount[1] + 49 >= i; i++) {
            if (getSkillIndex(i / 50, i % 50) == getSkillIndex(1, skill % 50)) {
                LastRunSkill[count++] = i;
            }
        }
    } else if (skill < 150) {
        count = 0;
        for (i = 100; gSkillCount[2] + 99 >= i; i++) {
            if (getSkillIndex(i / 50, i % 50) == getSkillIndex(2, skill % 50)) {
                LastRunSkill[count++] = i;
            }
        }
    } else if (skill < 200) {
        count = 0;
        for (i = 150; gSkillCount[3] + 149 >= i; i++) {
            if (getSkillIndex(i / 50, i % 50) == getSkillIndex(3, skill % 50)) {
                LastRunSkill[count++] = i;
            }
        }
    }
}

/* SetAniDigit (0x78e48), called by combat digit presentation. */
/* SetAniDigit 0x78e48, 56 bytes */
void SetAniDigit(int number, int x, int y, int kind, int flag) {
    int index;
    for (index = 0; index < 20; index++) {
        int offset = index * 16;
        struct AniDigit *row = &AniDigit[index];
        if (row->age == 0) {
            row->age = 1;
            row->kind = kind;
            row->x = x;
            row->y = y;
            *(int *)((uintptr_t)AniDigit + offset) = number;
            row->flag = flag;
            return;
        }
    }
}

/* DrawParticle -- : move every live particle by its kind and draw it. */
void DrawParticle(void)

{
  int i;
  int x;
  int y;
  int z;
  int vectorX;
  int vectorY;
  int vectorZ;
  int centerX;
  int centerY;
  int offsetY;
  int cosine;
  int sine;
  int distance;
  int effect;
  int direction;
  int jitter;

  for (i = 0; i < 100; i++) {
    if (Particle.records[i].kind == 255) continue;
    switch (Particle.records[i].kind) {
    case 0:
      Particle.records[i].x += Particle.records[i].vectorX;
      Particle.records[i].y += Particle.records[i].vectorY;
      Particle.records[i].z += Particle.records[i].vectorZ;
      if (Particle.records[i].vectorX != 0) Particle.records[i].vectorX -= Particle.records[i].vectorX >> 3;
      if (Particle.records[i].vectorY != 0) Particle.records[i].vectorY -= Particle.records[i].vectorY >> 3;
      if (Particle.records[i].vectorZ != 0) Particle.records[i].vectorZ -= Particle.records[i].vectorZ >> 3;
      if (Particle.records[i].z < 0) Particle.records[i].vectorZ += 1024;
      if (Particle.records[i].z > 0) {
        Particle.records[i].vectorZ = Particle.records[i].vectorZ * -5 >> 3;
        Particle.records[i].vectorX >>= 1;
        Particle.records[i].vectorY >>= 1;
        Particle.records[i].frame -= 3;
        if (Particle.records[i].frame <= 2) {
          Particle.records[i].kind = 255;
          Particle.records[i].x = 0;
          Particle.records[i].y = 0;
        }
      }
      if (Particle.records[i].z < 0 && Particle.records[i].frame < 32) Particle.records[i].frame++;
      Particle.records[i].elapsed++;
      break;
    case 1:
      x = Particle.records[i].x;
      y = Particle.records[i].y;
      z = Particle.records[i].z;
      if (Particle.records[i].elapsed == 0) {
        Particle.records[i].unk_18[3] = x;
        Particle.records[i].unk_18[4] = y;
        Particle.records[i].unk_18[5] = z;
      }
      vectorX = Particle.records[i].vectorX;
      vectorY = Particle.records[i].vectorY;
      vectorZ = Particle.records[i].vectorZ;
      if (vectorX != 0) vectorX -= vectorX >> 3;
      if (vectorY != 0) vectorY -= vectorY >> 3;
      if (vectorZ != 0) vectorZ -= vectorZ >> 3;
      if (z < 0) vectorZ += 1024;
      x += vectorX;
      y += vectorY;
      z += vectorZ;
      if (z > 0) {
        vectorZ = vectorZ * -5 >> 3;
        vectorX >>= 1;
        vectorY >>= 1;
        z = -z;
      }
      Particle.records[i].vectorX = vectorX;
      Particle.records[i].vectorY = vectorY;
      Particle.records[i].vectorZ = vectorZ;
      Particle.records[i].x = x;
      Particle.records[i].y = y;
      Particle.records[i].z = z;
      if (Particle.records[i].elapsed <= 4) Particle.records[i].frame += 1;
      else Particle.records[i].frame -= 2;
      if (Particle.records[i].frame <= 2) {
        Particle.records[i].kind = 255;
        Particle.records[i].x = 0;
        Particle.records[i].y = 0;
      }
      Particle.records[i].elapsed++;
      break;
    case 2:
      if (Particle.records[i].vectorX != 0) Particle.records[i].vectorX -= Particle.records[i].vectorX >> 3;
      if (Particle.records[i].vectorY != 0) Particle.records[i].vectorY -= Particle.records[i].vectorY >> 3;
      if (Particle.records[i].vectorZ != 0) Particle.records[i].vectorZ -= Particle.records[i].vectorZ >> 3;
      Particle.records[i].x += Particle.records[i].vectorX;
      Particle.records[i].y += Particle.records[i].vectorY;
      Particle.records[i].z += Particle.records[i].vectorZ;
      if (--Particle.records[i].frame <= 2) {
        Particle.records[i].kind = 255;
        Particle.records[i].x = 0;
        Particle.records[i].y = 0;
      }
      Particle.records[i].elapsed++;
      jitter = WINE_RAND(3);
      if (jitter == 0) Particle.records[i].lifetime--;
      else if (jitter == 1) Particle.records[i].lifetime++;
      if (Particle.records[i].lifetime < 490) Particle.records[i].lifetime = 490;
      if (Particle.records[i].lifetime > 495) Particle.records[i].lifetime = 495;
      if (WINE_RAND(3) == 0) {
        if (Particle.records[i].mark == 5) Particle.records[i].mark = 0;
        else Particle.records[i].mark = 5;
      }
      break;
    case 3:
      direction = WINE_RAND(9);
      if (direction == 4) Particle.records[i].x++;
      else if (direction == 3) Particle.records[i].x--;
      else if (direction == 2) Particle.records[i].y++;
      else if (direction == 1) Particle.records[i].x--;
      Particle.records[i].elapsed++;
      break;
    case 4:
    case 5:
      Particle.records[i].x += Particle.records[i].vectorX;
      Particle.records[i].y += Particle.records[i].vectorY;
      Particle.records[i].z += Particle.records[i].vectorZ;
      if (Particle.records[i].vectorX != 0) Particle.records[i].vectorX -= Particle.records[i].vectorX >> 3;
      if (Particle.records[i].vectorY != 0) Particle.records[i].vectorY -= Particle.records[i].vectorY >> 3;
      if (Particle.records[i].vectorZ != 0) Particle.records[i].vectorZ -= Particle.records[i].vectorZ >> 3;
      distance = DistanceCheck(Particle.records[i].x >> 10,Particle.records[i].y >> 10,gEntity.entities[0].x,gEntity.entities[0].y);
      if (distance <= 9) {
        if (Particle.records[i].kind == 4) {
          SetAniDigit(Particle.records[i].amount,gEntity.entities[0].x,
                      gEntity.entities[0].y - gEntity.entities[0].height,0,3);
          gEntity.entities[0].health += Particle.records[i].amount;
          if (gEntity.entities[0].health > gEntity.entities[0].maximumHealth)
            gEntity.entities[0].health = gEntity.entities[0].maximumHealth;
        }
        else {
          SetAniDigit(Particle.records[i].amount,gEntity.entities[0].x,
                      gEntity.entities[0].y - gEntity.entities[0].height,0,4);
          Xion.record.manaResource.current += Particle.records[i].amount;
          if (Xion.record.manaResource.current > Xion.record.manaResource.maximum)
            Xion.record.manaResource.current = Xion.record.manaResource.maximum;
        }
        Particle.records[i].kind = 255;
      }
      else if (distance <= 99) {
        Particle.records[i].vectorX -= ((Particle.records[i].x >> 10) - gEntity.entities[0].x) * 1000 / distance;
        Particle.records[i].vectorY -= ((Particle.records[i].y >> 10) - gEntity.entities[0].y) * 1000 / distance;
        Particle.records[i].vectorZ -= ((Particle.records[i].z >> 10) + 20) * 1000 / distance;
      }
      if (Particle.records[i].z > 0) {
        Particle.records[i].vectorZ = Particle.records[i].vectorZ * -5 >> 3;
        Particle.records[i].vectorX >>= 1;
        Particle.records[i].vectorY >>= 1;
        Particle.records[i].frame -= 3;
        if (Particle.records[i].frame <= 2) {
          Particle.records[i].kind = 255;
          Particle.records[i].x = 0;
          Particle.records[i].y = 0;
        }
      }
      if (Particle.records[i].z < 0 && Particle.records[i].frame < 32) Particle.records[i].frame++;
      Particle.records[i].elapsed++;
      break;
    case 6:
    case 7:
      if (Particle.records[i].vectorX != 0) Particle.records[i].vectorX -= Particle.records[i].vectorX >> 2;
      if (Particle.records[i].vectorY != 0) Particle.records[i].vectorY -= Particle.records[i].vectorY >> 2;
      if (Particle.records[i].vectorZ != 0) Particle.records[i].vectorZ -= Particle.records[i].vectorZ >> 2;
      Particle.records[i].x += Particle.records[i].vectorX;
      Particle.records[i].y += Particle.records[i].vectorY;
      Particle.records[i].z += Particle.records[i].vectorZ;
      Particle.records[i].elapsed++;
      distance = DistanceCheck(Particle.records[i].x >> 10,Particle.records[i].y >> 10,gEntity.entities[0].x,gEntity.entities[0].y);
      if (distance <= 9) {
        if (Particle.records[i].kind == 6) {
          SetAniDigit(Particle.records[i].amount,gEntity.entities[0].x,
                      gEntity.entities[0].y - gEntity.entities[0].height,0,3);
          gEntity.entities[0].health += Particle.records[i].amount;
          if (gEntity.entities[0].health > gEntity.entities[0].maximumHealth)
            gEntity.entities[0].health = gEntity.entities[0].maximumHealth;
        }
        else {
          SetAniDigit(Particle.records[i].amount,gEntity.entities[0].x,
                      gEntity.entities[0].y - gEntity.entities[0].height,0,4);
          Xion.record.manaResource.current += Particle.records[i].amount;
          if (Xion.record.manaResource.current > Xion.record.manaResource.maximum)
            Xion.record.manaResource.current = Xion.record.manaResource.maximum;
        }
        Particle.records[i].kind = 255;
      }
      else if (distance <= 149) {
        Particle.records[i].vectorX -= ((Particle.records[i].x >> 10) - gEntity.entities[0].x) * 2000 / distance;
        Particle.records[i].vectorY -= ((Particle.records[i].y >> 10) - gEntity.entities[0].y) * 2000 / distance;
        Particle.records[i].vectorZ -= ((Particle.records[i].z >> 10) + 20) * 1000 / distance;
      }
      break;
    case 100:
      cosine = WINE_COS(5);
      sine = WINE_SIN(5);
      x = Particle.records[i].x;
      centerX = Particle.records[i].unk_18[3];
      centerY = Particle.records[i].unk_18[4];
      offsetY = (Particle.records[i].y - centerY) >> 5;
      Particle.records[i].x = ((((x - centerX) >> 5) * cosine + offsetY * sine * 2 + (centerX >> 5) * 10000) /
              10000) << 5;
      Particle.records[i].y = ((((centerX - x) >> 5) * sine + offsetY * cosine * 2 + (centerY >> 5) * 20000) /
              20000) << 5;
      break;
    }
    if ((Particle.records[i].x >> 10) > cumap.width * 20 ||
        (Particle.records[i].y >> 10) + (Particle.records[i].z >> 10) > cumap.height * 20 ||
        (Particle.records[i].x >> 10) < 0 ||
        (Particle.records[i].y >> 10) + (Particle.records[i].z >> 10) < 0) {
      Particle.records[i].kind = 255;
      Particle.records[i].x = 0;
      Particle.records[i].y = 0;
    }
    if (Particle.records[i].kind >= 4 && Particle.records[i].kind <= 7) {
      effect = EffectStackCheck(Particle.records[i].lifetime);
      WINE_DrawImageEffect(&I_Effect[effect],(Particle.records[i].x >> 10) - RelPos.values[0],
                           (Particle.records[i].y >> 10) + (Particle.records[i].z >> 10) + WINE_SIN(Particle.records[i].elapsed * 12) / 1000 -
                           RelPos.values[1],
                           I_Effect[effect].width,I_Effect[effect].height,0,0,0,
                           &Blend[Particle.records[i].mark << 10],(Ani12[Particle.records[i].elapsed % 12] >> 2) + 24,Particle.records[i].flag,
                           ClearVal,getOffScreen());
    }
    else if (Particle.records[i].kind < 100) {
      effect = EffectStackCheck(Particle.records[i].lifetime);
      WINE_DrawImageEffect(&I_Effect[effect],(Particle.records[i].x >> 10) - RelPos.values[0],
                           (Particle.records[i].y >> 10) + (Particle.records[i].z >> 10) - RelPos.values[1],
                           I_Effect[effect].width,I_Effect[effect].height,0,0,0,
                           &Blend[Particle.records[i].mark << 10],Ani12[Particle.records[i].elapsed % 12],Particle.records[i].flag,ClearVal,
                           getOffScreen());
    }
    else if (Particle.records[i].kind != 255) {
      WINE_DrawImageEffect(&I_Default[Particle.records[i].lifetime],(Particle.records[i].x >> 10) - RelPos.values[0],
                           (Particle.records[i].y >> 10) + (Particle.records[i].z >> 10) - RelPos.values[1],
                           I_Default[Particle.records[i].lifetime].width,I_Default[Particle.records[i].lifetime].height,0,0,0,
                           &Blend[Particle.records[i].mark << 10],Particle.records[i].frame,0,ClearVal,getOffScreen());
    }
  }
}

/* DrawAniDigit 0x796cc, 2838 bytes: every live animated number, one digit image per place.
   Every digit loop places digit j at x + j * step from the row's left edge, like the kind 5/6 arms;
   ivopts then produces retail's decrementing column (and its register and stack-slot allocation). */
void DrawAniDigit(void)
{
    int i, count;

    for (i = 0; i < ANI_DIGIT_COUNT; i++) {
        if (AniDigit[i].age == 0) {
            continue;
        }
        count = getChiper(AniDigit[i].number);
        if (AniDigit[i].flag == 1) {
            int alphas[9] = {64, 128, 128, 192, 192, 255, 128, 128, 64};
            int j, length, y, width, number, x;

            length = count * 10;
            y = AniDigit[i].y - RelPos.values[1] - I_Default24[63].height;
            width = I_Default24[63].width / 10;
            x = AniDigit[i].x - length / 2 - RelPos.values[0];
            number = AniDigit[i].number;
            for (j = count - 1; j >= 0; j--) {
                if (AniDigit[i].age == j + 1) {
                    WINE_DrawImage24alpha(&I_Default24[63], x + j * 10, y + 12, width, I_Default24[63].height - 12, width * (number % 10), 0, 0, 32, alphas[AniDigit[i].age], getOffScreen());
                } else if (AniDigit[i].age == j + 2) {
                    WINE_DrawImage24alpha(&I_Default24[63], x + j * 10, y + 6, width, I_Default24[63].height - 6, width * (number % 10), 0, 0, 32, alphas[AniDigit[i].age], getOffScreen());
                } else if (AniDigit[i].age == j + 3) {
                    WINE_DrawImage24alpha(&I_Default24[63], x + j * 10, y - 2, width, I_Default24[63].height, width * (number % 10), 0, 0, 32, alphas[AniDigit[i].age], getOffScreen());
                } else if (AniDigit[i].age > j + 3) {
                    WINE_DrawImage24alpha(&I_Default24[63], x + j * 10, y, width, I_Default24[63].height, width * (number % 10), 0, 0, 32, alphas[AniDigit[i].age], getOffScreen());
                }
                number /= 10;
            }
        } else if (AniDigit[i].flag == 2) {
            int j, length, y, width, number, x;

            length = count * 10;
            y = AniDigit[i].y - RelPos.values[1] - I_Default24[62].height;
            width = I_Default24[62].width / 10;
            x = AniDigit[i].x - length / 2 - RelPos.values[0];
            number = AniDigit[i].number;
            for (j = count - 1; j >= 0; j--) {
                if (AniDigit[i].age == j + 1) {
                    WINE_DrawImage24(&I_Default24[62], x + j * 10, y + 12, width, I_Default24[62].height - 12, width * (number % 10), 0, 0, 32, getOffScreen());
                } else if (AniDigit[i].age == j + 2) {
                    WINE_DrawImage24(&I_Default24[62], x + j * 10, y + 6, width, I_Default24[62].height - 6, width * (number % 10), 0, 0, 32, getOffScreen());
                } else if (AniDigit[i].age == j + 3) {
                    WINE_DrawImage24(&I_Default24[62], x + j * 10, y - 2, width, I_Default24[62].height, width * (number % 10), 0, 0, 32, getOffScreen());
                } else if (AniDigit[i].age > j + 3) {
                    WINE_DrawImage24(&I_Default24[62], x + j * 10, y, width, I_Default24[62].height, width * (number % 10), 0, 0, 32, getOffScreen());
                }
                number /= 10;
            }
        } else if (AniDigit[i].flag == 3) {
            int j, length, y, width, number, x;

            length = count * 7;
            y = AniDigit[i].y - RelPos.values[1] - I_Default24[51].height;
            width = I_Default24[51].width / 10;
            x = AniDigit[i].x - length / 2 - RelPos.values[0];
            number = AniDigit[i].number;
            for (j = count - 1; j >= 0; j--) {
                if (AniDigit[i].age == 1) {
                    WINE_DrawImage24(&I_Default24[51], x + j * 7, y + 12, width, I_Default24[51].height - 12, width * (number % 10), 0, 0, 32, getOffScreen());
                } else if (AniDigit[i].age == 2) {
                    WINE_DrawImage24(&I_Default24[51], x + j * 7, y + 6, width, I_Default24[51].height - 6, width * (number % 10), 0, 0, 32, getOffScreen());
                } else if (AniDigit[i].age == 3) {
                    WINE_DrawImage24(&I_Default24[51], x + j * 7, y - 2, width, I_Default24[51].height, width * (number % 10), 0, 0, 32, getOffScreen());
                } else if (AniDigit[i].age > 3) {
                    WINE_DrawImage24(&I_Default24[51], x + j * 7, y, width, I_Default24[51].height, width * (number % 10), 0, 0, 32, getOffScreen());
                }
                number /= 10;
            }
        } else if (AniDigit[i].flag == 4) {
            int j, length, y, width, number, x;

            length = count * 7;
            y = AniDigit[i].y - RelPos.values[1] - I_Default24[50].height;
            width = I_Default24[50].width / 10;
            x = AniDigit[i].x - length / 2 - RelPos.values[0];
            number = AniDigit[i].number;
            for (j = count - 1; j >= 0; j--) {
                if (AniDigit[i].age == 1) {
                    WINE_DrawImage24(&I_Default24[50], x + j * 7, y + 12, width, I_Default24[50].height - 12, width * (number % 10), 0, 0, 32, getOffScreen());
                } else if (AniDigit[i].age == 2) {
                    WINE_DrawImage24(&I_Default24[50], x + j * 7, y + 6, width, I_Default24[50].height - 6, width * (number % 10), 0, 0, 32, getOffScreen());
                } else if (AniDigit[i].age == 3) {
                    WINE_DrawImage24(&I_Default24[50], x + j * 7, y - 2, width, I_Default24[50].height, width * (number % 10), 0, 0, 32, getOffScreen());
                } else if (AniDigit[i].age > 3) {
                    WINE_DrawImage24(&I_Default24[50], x + j * 7, y, width, I_Default24[50].height, width * (number % 10), 0, 0, 32, getOffScreen());
                }
                number /= 10;
            }
        } else if (AniDigit[i].flag == 5) {
            int step, extra, x, y, width, number, j;
            Image24 *image;

            if (AniDigit[i].age < 4) {
                if (AniDigit[i].age < 2) {
                    extra = 1000;
                } else if (AniDigit[i].age == 2) {
                    extra = 200;
                } else {
                    extra = 100;
                }
                step = 14;
                x = AniDigit[i].x - step * count / 2 - RelPos.values[0] - count;
                y = AniDigit[i].y - RelPos.values[1] - I_Default24[65].height + count / 2;
                image = &I_Default24[65];
            } else if (AniDigit[i].age == 4) {
                step = 13;
                x = AniDigit[i].x - step * count / 2 - RelPos.values[0] - count / 2;
                image = &I_Default24[64];
                y = AniDigit[i].y - RelPos.values[1] - I_Default24[64].height + count / 4;
                extra = 30;
            } else {
                step = 10;
                x = AniDigit[i].x - step * count / 2 - RelPos.values[0];
                image = &I_Default24[64];
                y = AniDigit[i].y - RelPos.values[1] - I_Default24[64].height;
                extra = 0;
            }
            width = image->width / 10;
            number = AniDigit[i].number;
            for (j = count - 1; j >= 0; j--) {
                WINE_DrawImage24alpha(image, x + j * step, y + AniDigit[i].age * AniDigit[i].age / -6, width, image->height, width * (number % 10), 0, 0, extra + 32, MIN(255, 400 - AniDigit[i].age * 25), getOffScreen());
                number /= 10;
            }
        } else if (AniDigit[i].flag == 6) {
            int step, extra, x, y, width, number, j;
            Image24 *image;

            if (AniDigit[i].age < 4) {
                if (AniDigit[i].age < 2) {
                    extra = 1000;
                } else if (AniDigit[i].age == 2) {
                    extra = 200;
                } else {
                    extra = 100;
                }
                step = 14;
                x = AniDigit[i].x - step * count / 2 - RelPos.values[0] - count;
                y = AniDigit[i].y - RelPos.values[1] - I_Default24[65].height + count / 2;
                image = &I_Default24[65];
            } else if (AniDigit[i].age == 4) {
                step = 13;
                x = AniDigit[i].x - step * count / 2 - RelPos.values[0] - count / 2;
                image = &I_Default24[64];
                y = AniDigit[i].y - RelPos.values[1] - I_Default24[64].height + count / 4;
                extra = 30;
            } else {
                step = 10;
                x = AniDigit[i].x - step * count / 2 - RelPos.values[0];
                image = &I_Default24[64];
                y = AniDigit[i].y - RelPos.values[1] - I_Default24[64].height;
                extra = 0;
            }
            width = image->width / 10;
            number = AniDigit[i].number;
            for (j = count - 1; j >= 0; j--) {
                WINE_DrawImage24coloralpha(image, x + j * step, y + AniDigit[i].age * AniDigit[i].age / -6, width, image->height, width * (number % 10), 0, 0, 12, extra + 32, MIN(255, 400 - AniDigit[i].age * 25), getOffScreen());
                number /= 10;
            }
        } else if (AniDigit[i].flag == 7) {
            int x, y;

            x = AniDigit[i].x - RelPos.values[0] - I_Default24[61].width / 2;
            y = AniDigit[i].y - RelPos.values[1] - I_Default24[61].height + AniDigit[i].age * AniDigit[i].age / -6;
            WINE_DrawImage24alpha(&I_Default24[61], x, y, I_Default24[61].width, I_Default24[61].height, 0, 0, 0, 32, MIN(255, 400 - AniDigit[i].age * 25), getOffScreen());
        } else if (AniDigit[i].flag == 8) {
            int x, y;

            x = AniDigit[i].x - RelPos.values[0] - I_Default24[79].width / 2;
            y = AniDigit[i].y - RelPos.values[1] - I_Default24[79].height + AniDigit[i].age * AniDigit[i].age / -6;
            WINE_DrawImage24alpha(&I_Default24[79], x, y, I_Default24[79].width, I_Default24[79].height, 0, 0, 0, 32, MIN(255, 400 - AniDigit[i].age * 25), getOffScreen());
        } else if (AniDigit[i].flag > 9) {
            int j, length, y, width, number, x;

            length = count * 14;
            y = AniDigit[i].y - RelPos.values[1] - I_Default24[65].height;
            width = I_Default24[65].width / 10;
            x = AniDigit[i].x - length / 2 - RelPos.values[0];
            number = AniDigit[i].number;
            for (j = count - 1; j >= 0; j--) {
                WINE_DrawImage24coloralpha(&I_Default24[65], x + j * 14, y, width, I_Default24[65].height, width * (number % 10), 0, 0, 12, MAX(100 - AniDigit[i].age * 10, 32), MIN(255, 500 - AniDigit[i].age * 50), getOffScreen());
                number /= 10;
            }
        }
    }
}

/* InitDerivative (0x7a25c), called by map initialization. */
void InitDerivative(void) {
    int index;
    for (index = 0; index < 20; index++)
        gDerivative.records[index].active = 0;
}

/* GetDerivativeCount 0x7a27c, 64 bytes */
int GetDerivativeCount(int kind, int variant) {
    int index;
    int count = 0;
    for (index = 0; index < 20; index++) {
        if (gDerivative.records[index].active > 0 && gDerivative.records[index].kind == kind)
            count += gDerivative.records[index].variant == variant;
    }
    return count;
}

/* GetDerivativeNumber (0x7a2bc), called by map object queries. */
/* GetDerivativeNumber 0x7a2bc, 64 bytes */
int GetDerivativeNumber(int kind, int variant) {
    int index;
    for (index = 0; index < 20; index++) {
        DerivativeRecord *row = gDerivative.records + index;
        if (row->active > 0 && row->kind == kind && row->variant == variant)
            return index;
    }
    return -1;
}

void SetDerivative(int kind, int frame, int destinationX, int destinationY, int z, int p6, int angle, int p8, int p9, int x, int y, int speed, int lifetime, int p14, int p15, int variant, int p17) {
    int index;
    for (index = 0; index < 20; index++) {
        if (gDerivative.records[index].active <= 0) {
            gDerivative.records[index].frame = frame;
            gDerivative.records[index].kind = kind;
            gDerivative.records[index].active = lifetime;
            gDerivative.records[index].elapsed = 0;
            if (lifetime == 0) {
                gDerivative.records[index].active = EffectSet.frames[gDerivative.records[index].frame];
            }
            gDerivative.records[index].speed = speed;
            gDerivative.records[index].repeatCount = p15;
            gDerivative.records[index].facing = p6;
            gDerivative.records[index].x = x;
            gDerivative.records[index].y = y;
            gDerivative.records[index].z = (unsigned short)z;
            gDerivative.records[index].destination[1] = destinationY;
            gDerivative.records[index].angle = angle;
            gDerivative.records[index].velocityY = p8;
            gDerivative.records[index].destination[0] = destinationX;
            gDerivative.records[index].destinationZ = (unsigned short)z;
            gDerivative.records[index].velocityZ = p9;
            gDerivative.records[index].variant = variant;
            gDerivative.records[index].unk_20 = p14;
            gDerivative.records[index].targetIndex = p17;
            break;
        }
    }
}

void SetDerivativeVector(int kind, int attribute, int x, int y,
                         int z, int extra, int magnitude, int vectorX, int vectorY,
                         int speed, int active, int flags, int variant, int tail) {
    int index;
    for (index = 0; index < 20; index++) {
        if (gDerivative.records[index].active < 1) {
            gDerivative.records[index].attribute = attribute;
            gDerivative.records[index].kind = kind;
            gDerivative.records[index].elapsed = 0;
            gDerivative.records[index].active = active;
            gDerivative.records[index].unk_20 = flags;
            if (active == 0) {
                gDerivative.records[index].active = EffectSet.frames[gDerivative.records[index].attribute];
            }
            gDerivative.records[index].speed = speed;
            gDerivative.records[index].repeatCount = variant;
            gDerivative.records[index].x = x;
            gDerivative.records[index].y = y;
            gDerivative.records[index].z = (unsigned short)z;
            gDerivative.records[index].facing = extra;
            ChangeToVector(&vectorX, &vectorY, magnitude);
            gDerivative.records[index].vectorX = vectorX;
            gDerivative.records[index].unk_4 = 0;
            gDerivative.records[index].vectorY = vectorY;
            gDerivative.records[index].velocityY = 0;
            gDerivative.records[index].angle = magnitude;
            gDerivative.records[index].velocityZ = 0;
            gDerivative.records[index].destination[0] = x + vectorX;
            gDerivative.records[index].destination[1] = y + vectorY;
            gDerivative.records[index].destinationZ = (unsigned short)z;
            gDerivative.records[index].variant = tail;
            return;
        }
    }
}

/* LoadDerivative 0x7a450, 176 bytes */
void LoadDerivative(void) {
    int i;
    FileOpen("data/derivate.dat", 1);
    gDerivativeFrameAttributeCount = FilePoint.data[1] + FilePoint.data[2] * 256;
    pDerivativeFrameAttribute = getDPtr(MC_knlCalloc(gDerivativeFrameAttributeCount * 10));
    for (i = 0; i < gDerivativeFrameAttributeCount; i++) {
        unsigned char *source = FilePoint.data + i * 10 + 3;
        DerivativeFrameAttribute *row;
        pDerivativeFrameAttribute[i].kind = source[0];
        pDerivativeFrameAttribute[i].frame = source[1];
        pDerivativeFrameAttribute[i].unk_2 = source[2];
        pDerivativeFrameAttribute[i].unk_3 = source[3];
        row = pDerivativeFrameAttribute + i;
        row->unk_4 = source[4];
        row->unk_5 = source[5];
        row->unk_6 = source[6];
        row->unk_7 = source[7];
        row->unk_8 = source[8];
        row->unk_9 = source[9];
    }
    FileClose();
}

/* OperateDerivative 0x7a500, 9684 bytes: advance every live derivative (thrown or spawned
   attack pieces) by one frame, fire the frame attributes of its animation, and run its
   kind-specific motion. Derivatives that leave the map are retired.

   The map-bounds guard sits after the loop, behind the function's `return`, and jumps back to the
   loop increment. That is the block order retail was compiled from: reload hands out
   its spill registers round-robin in the order increment, retire, width test, vertical tests, left
   test, and block reordering then pulls [left][width][retire] in front of the increment and leaves the
   vertical tests behind it. The same guard written inside the loop body compiles 91 bytes away. */
void OperateDerivative(void)
{
    int approach[6] = {-3, 15, 50, 85, 103, 100};   /* kind 0x5c: percent of the way to the target */
    int i;
    int j;
    int hit;
    int target;
    int dx;
    int dy;
    int px;
    int py;
    short sx;
    short sy;

    if (GetMenuStateVal(0) != 2)
        return;
    for (i = 0; i < 20; i++) {
        if (gDerivative.records[i].active <= 0)
            continue;
        hit = 0;
        for (j = 0; j < gDerivativeFrameAttributeCount; j++) {
            if (pDerivativeFrameAttribute[j].kind == gDerivative.records[i].kind &&
                pDerivativeFrameAttribute[j].frame == abs(EffectSet.frames[gDerivative.records[i].attribute] - gDerivative.records[i].active) % EffectSet.frames[gDerivative.records[i].attribute]) {
                hit = OperateAttackKind(pDerivativeFrameAttribute[j].unk_5, pDerivativeFrameAttribute[j].unk_6, pDerivativeFrameAttribute[j].unk_7, pDerivativeFrameAttribute[j].unk_8, gDerivative.records[i].variant, 0,
                                        gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], pDerivativeFrameAttribute[j].unk_2, pDerivativeFrameAttribute[j].unk_3, pDerivativeFrameAttribute[j].unk_4,
                                        gDerivative.records[i].speed, 1);
                OperateAttackKindEtc(pDerivativeFrameAttribute[j].unk_5, pDerivativeFrameAttribute[j].unk_6, pDerivativeFrameAttribute[j].unk_7, pDerivativeFrameAttribute[j].unk_8);
                break;
            }
        }
        switch (gDerivative.records[i].kind) {
        case 0:
            if (hit == 1) {
                gDerivative.records[i].active = 0;
                CallEffectSet(0x22, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1] + gDerivative.records[i].destinationZ, 0, 1);
            }
            gDerivative.records[i].active--;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            if (gDerivative.records[i].active == 0)
                gDerivative.records[i].active = EffectSet.frames[gDerivative.records[i].attribute];
            break;
        case 1:
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            gDerivative.records[i].active--;
            if (gDerivative.records[i].active < 6)
                SetDerivative(0x61, 0x1f, gDerivative.records[i].destination[0] + (50 - WINE_RAND(1) * 100) + WINE_RAND(10) - 5,
                              gDerivative.records[i].destination[1] + (50 - WINE_RAND(1) * 100) + WINE_RAND(10) - 5, gDerivative.records[i].destinationZ,
                              gDerivative.records[i].facing, 0, 0, 0, 0, 0, gDerivative.records[i].speed, 0, 0, 0, gDerivative.records[i].variant, 0);
            break;
        case 2:
            gDerivative.records[i].elapsed++;
            if (gDerivative.records[i].targetIndex < gEntityCount) {
                px = gEntity.entities[gDerivative.records[i].targetIndex].xy[0];
                py = gEntity.entities[gDerivative.records[i].targetIndex].xy[1];
            } else {
                px = gDerivative.records[i].x;
                py = gDerivative.records[i].y;
            }
            gDerivative.records[i].destination[0] = (gDerivative.records[i].x * (7 - gDerivative.records[i].elapsed) + px * gDerivative.records[i].elapsed) / 7;
            gDerivative.records[i].destination[1] = (gDerivative.records[i].y * (7 - gDerivative.records[i].elapsed) + py * gDerivative.records[i].elapsed) / 7;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            gDerivative.records[i].velocityZ += 11;
            if (gDerivative.records[i].elapsed == 7) {
                gDerivative.records[i].active = 0;
                SetDerivative(10, 0x1e, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], 0, gDerivative.records[i].facing, 0, 0, 0, 0, 0,
                              gDerivative.records[i].speed, 0, 0, 1, gDerivative.records[i].variant, 0);
            }
            break;
        case 3:
            gDerivative.records[i].active--;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            gDerivative.records[i].angle /= 2;
            gDerivative.records[i].velocityY /= 2;
            gDerivative.records[i].velocityZ /= 2;
            break;
        case 5:
            gDerivative.records[i].active--;
            if (gDerivative.records[i].active == 3 && gDerivative.records[i].repeatCount != 0)
                SetDerivative(5, gDerivative.records[i].attribute, gDerivative.records[i].destination[0] + gDerivative.records[i].angle, gDerivative.records[i].destination[1] + gDerivative.records[i].velocityY, 0,
                              gDerivative.records[i].facing, gDerivative.records[i].angle, gDerivative.records[i].velocityY, 0, 0, 0, gDerivative.records[i].speed, 0, 0, gDerivative.records[i].repeatCount - 1,
                              gDerivative.records[i].variant, 0);
            break;
        case 6:
            gDerivative.records[i].active--;
            if (gDerivative.records[i].active != 4 || gDerivative.records[i].repeatCount == 0)
                continue;
            SetDerivative(6, gDerivative.records[i].attribute,
                          WINE_RAND(GetScreenSizeX()) - GetHScreenSizeX() + gEntity.entities[0].x,
                          WINE_RAND(GetScreenSizeY()) - GetHScreenSizeY() + gEntity.entities[0].y,
                          0, gDerivative.records[i].facing, gDerivative.records[i].angle, gDerivative.records[i].velocityY, 0, 0, 0, gDerivative.records[i].speed, 0, 0, gDerivative.records[i].repeatCount - 1,
                          gDerivative.records[i].variant, 0);
            continue;
        case 7:
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            {
                /* retail tests the decremented time and stores it only while it is still running */
                short remaining = gDerivative.records[i].active - 1;
                if (remaining != 0)
                    gDerivative.records[i].active = remaining;
                else {
                    gDerivative.records[i].active = 0;
                    CallEffectSet(0x105, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1] + gDerivative.records[i].destinationZ, 0, 0);
                }
            }
            break;
        case 8:
            if (hit == 1)
                gDerivative.records[i].active = 0;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            gDerivative.records[i].active--;
            break;
        case 9:
            gDerivative.records[i].active--;
            if (gDerivative.records[i].active == 0 && gDerivative.records[i].repeatCount != 0)
                SetDerivative(9, gDerivative.records[i].attribute, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], 0, gDerivative.records[i].facing, gDerivative.records[i].angle,
                              gDerivative.records[i].velocityY, 0, 0, 0, gDerivative.records[i].speed, 0, 0, gDerivative.records[i].repeatCount - 1, gDerivative.records[i].variant, 0);
            break;
        case 0x5e:
            gDerivative.records[i].elapsed++;
            dx = gDerivative.records[i].destination[0] - gEntity.entities[0].x;
            dy = gDerivative.records[i].destination[1] - gEntity.entities[0].y;
            ChangeToVector(&dx, &dy, 20);
            gDerivative.records[i].angle -= dx;
            gDerivative.records[i].velocityY -= dy;
            gDerivative.records[i].active--;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            gDerivative.records[i].angle -= SIGN(gDerivative.records[i].angle);
            gDerivative.records[i].velocityY -= SIGN(gDerivative.records[i].velocityY);
            gDerivative.records[i].velocityZ -= SIGN(gDerivative.records[i].velocityZ);
            if (gDerivative.records[i].active == 0)
                gDerivative.records[i].active = EffectSet.frames[gDerivative.records[i].attribute];
            /* sic: here and in kinds 0x5f, 0x7b and 0x7c retail measures against the derivative's own y */
            if (gDerivative.records[i].elapsed > 30 &&
                DistanceCheck(gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], gEntity.entities[0].x, gDerivative.records[i].destination[1]) < 20) {
                gEntity.entities[0].health += gDerivative.records[i].speed;
                if (gEntity.entities[0].health > gEntity.entities[0].maximumHealth)
                    gEntity.entities[0].health = gEntity.entities[0].maximumHealth;
                CallEffectSet(0x76, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], 0, 0);
                SetAniDigit(gDerivative.records[i].speed, gEntity.entities[0].x, gEntity.entities[0].y - gEntity.entities[0].height, 0, 3);
                gDerivative.records[i].active = 0;
            }
            break;
        case 0x5f:
            gDerivative.records[i].elapsed++;
            dx = gDerivative.records[i].destination[0] - gEntity.entities[0].x;
            dy = gDerivative.records[i].destination[1] - gEntity.entities[0].y;
            ChangeToVector(&dx, &dy, 20);
            gDerivative.records[i].angle -= dx;
            gDerivative.records[i].velocityY -= dy;
            gDerivative.records[i].active--;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            gDerivative.records[i].angle -= SIGN(gDerivative.records[i].angle);
            gDerivative.records[i].velocityY -= SIGN(gDerivative.records[i].velocityY);
            gDerivative.records[i].velocityZ -= SIGN(gDerivative.records[i].velocityZ);
            if (gDerivative.records[i].active == 0)
                gDerivative.records[i].active = EffectSet.frames[gDerivative.records[i].attribute];
            if (gDerivative.records[i].elapsed > 30 &&
                DistanceCheck(gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], gEntity.entities[0].x, gDerivative.records[i].destination[1]) < 20) {
                Xion.record.manaResource.current += gDerivative.records[i].speed;
                if (Xion.record.manaResource.current > Xion.record.manaResource.maximum)
                    Xion.record.manaResource.current = Xion.record.manaResource.maximum;
                CallEffectSet(0xc1, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], 0, 0);
                SetAniDigit(gDerivative.records[i].speed, gEntity.entities[0].x, gEntity.entities[0].y - gEntity.entities[0].height, 0, 4);
                gDerivative.records[i].active = 0;
            }
            break;
        case 0x6c:
            gDerivative.records[i].active--;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            if (gDerivative.records[i].active == 0 && gDerivative.records[i].repeatCount != 0)
                SetDerivative(0x6c, gDerivative.records[i].attribute, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], 0, gDerivative.records[i].facing, gDerivative.records[i].angle,
                              gDerivative.records[i].velocityY, 0, 0, 0, gDerivative.records[i].speed, 0, 0, gDerivative.records[i].repeatCount - 1, gDerivative.records[i].variant, 0);
            break;
        case 0x6d:
            gDerivative.records[i].active--;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            if (gDerivative.records[i].active == 0)
                gDerivative.records[i].active = EffectSet.frames[gDerivative.records[i].attribute];
            if (gDerivative.records[i].destinationZ > 0) {
                Xion.record.cameraShake[1] = 10;
                Xion.record.cameraShake[2] = 10;
                gDerivative.records[i].active = 0;
                px = gDerivative.records[i].destination[0];
                py = gDerivative.records[i].destination[1];
                SetDerivative(0x62, 0x1e, px - 50, py, 0, gDerivative.records[i].facing, 0, 0, 0, 0, 0, gDerivative.records[i].speed, 0, 0, 0, gDerivative.records[i].variant, 0);
                SetDerivative(0x62, 0x1e, px + 50, py, 0, gDerivative.records[i].facing, 0, 0, 0, 0, 0, gDerivative.records[i].speed, 0, 0, 0, gDerivative.records[i].variant, 0);
                SetDerivative(0x62, 0x1e, px, py - 50, 0, gDerivative.records[i].facing, 0, 0, 0, 0, 0, gDerivative.records[i].speed, 0, 0, 0, gDerivative.records[i].variant, 0);
                SetDerivative(0x62, 0x1e, px, py + 50, 0, gDerivative.records[i].facing, 0, 0, 0, 0, 0, gDerivative.records[i].speed, 0, 0, 0, gDerivative.records[i].variant, 0);
            }
            break;
        case 0x6f:
            gDerivative.records[i].active--;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            if (gDerivative.records[i].active == 0)
                gDerivative.records[i].active = EffectSet.frames[gDerivative.records[i].attribute];
            if (gDerivative.records[i].destinationZ <= 0)
                continue;
            SetDerivative(0x6e, 0xa4, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], 0, gDerivative.records[i].facing, 0, 0, 0, 0, 0, gDerivative.records[i].speed,
                          0, 0, 0, gDerivative.records[i].variant, 0);
            if (gDerivative.records[i].repeatCount != 0) {
                switch (WINE_RAND(3)) {
                case 0:
                    px = WINE_RAND(GetHScreenSizeX() - 40) + 40;
                    py = WINE_RAND(GetHScreenSizeY() - 40) + 40;
                    break;
                case 1:
                    px = WINE_RAND(GetHScreenSizeX() - 40) + GetHScreenSizeX();
                    py = WINE_RAND(GetHScreenSizeY() - 40) + 40;
                    break;
                case 2:
                    px = WINE_RAND(GetHScreenSizeX() - 40) + 40;
                    py = WINE_RAND(GetHScreenSizeY() - 40) + GetHScreenSizeY();
                    break;
                case 3:
                    px = WINE_RAND(GetHScreenSizeX() - 40) + GetHScreenSizeX();
                    py = WINE_RAND(GetHScreenSizeY() - 40) + GetHScreenSizeY();
                    break;
                }
                switch (WINE_RAND(3)) {
                case 0:
                    SetDerivative(0x6f, 0x95, px - 250 + RelPos.values[0], py + RelPos.values[1], -250,
                                  gDerivative.records[i].facing, 25, 0, 25, 0, 0, gDerivative.records[i].speed, 0, 0, gDerivative.records[i].repeatCount - 1, gDerivative.records[i].variant, 0);
                    break;
                case 1:
                    SetDerivative(0x6f, 0x95, px + 250 + RelPos.values[0], py + RelPos.values[1], -250,
                                  gDerivative.records[i].facing, -25, 0, 25, 0, 0, gDerivative.records[i].speed, 0, 0, gDerivative.records[i].repeatCount - 1, gDerivative.records[i].variant, 0);
                    break;
                case 2:
                    SetDerivative(0x6f, 0x92, px - 250 + RelPos.values[0], py + RelPos.values[1], -250,
                                  gDerivative.records[i].facing, 25, 0, 25, 0, 0, gDerivative.records[i].speed, 0, 0, gDerivative.records[i].repeatCount - 1, gDerivative.records[i].variant, 0);
                    break;
                case 3:
                    SetDerivative(0x6f, 0x93, px + 250 + RelPos.values[0], py + RelPos.values[1], -250,
                                  gDerivative.records[i].facing, -25, 0, 25, 0, 0, gDerivative.records[i].speed, 0, 0, gDerivative.records[i].repeatCount - 1, gDerivative.records[i].variant, 0);
                    break;
                }
            }
            gDerivative.records[i].active = 0;
            continue;
        case 0x70:
            gDerivative.records[i].active--;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            gDerivative.records[i].angle += SIGN(gDerivative.records[i].angle);
            gDerivative.records[i].velocityY += SIGN(gDerivative.records[i].velocityY);
            if (gDerivative.records[i].active == 0)
                gDerivative.records[i].active = EffectSet.frames[gDerivative.records[i].attribute];
            break;
        case 0x74:
            gDerivative.records[i].active--;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            if (gDerivative.records[i].active == 0)
                gDerivative.records[i].active = EffectSet.frames[gDerivative.records[i].attribute];
            break;
        case 0x75:
            gDerivative.records[i].active--;
            px = gDerivative.records[i].destination[0];
            py = gDerivative.records[i].destination[1];
            RotatePosEllipe(gDerivative.records[i].x, gDerivative.records[i].y, &px, &py, 8);
            gDerivative.records[i].destination[0] = px;
            gDerivative.records[i].destination[1] = py;
            PullOnPivot(gDerivative.records[i].x, gDerivative.records[i].y, &gDerivative.records[i].destination[0], &gDerivative.records[i].destination[1], -1);
            if (gDerivative.records[i].active == 0 && gDerivative.records[i].repeatCount != 0)
                SetDerivative(0x75, 0xbd, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], 0, gDerivative.records[i].facing, 0, 0, 0, gDerivative.records[i].x, gDerivative.records[i].y,
                              gDerivative.records[i].speed, 0, 0, gDerivative.records[i].repeatCount - 1, gDerivative.records[i].variant, 0);
            break;
        case 0x76:
            /* Retail keeps the enemy distance in dx's stack slot */
            target = GetClosestBeatableEnemy(gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], &dx);
            if (target > 0 && dx < 100) {
                if (gDerivative.records[i].destination[0] != gEntity.entities[target].xy[0])
                    gDerivative.records[i].angle += 50 / (gEntity.entities[target].xy[0] - gDerivative.records[i].destination[0]);
                if (gDerivative.records[i].destination[1] != gEntity.entities[target].xy[1])
                    gDerivative.records[i].velocityY += 50 / (gEntity.entities[target].xy[1] - gDerivative.records[i].destination[1]);
            }
            gDerivative.records[i].active--;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            if (gDerivative.records[i].active == 0)
                gDerivative.records[i].active = EffectSet.frames[gDerivative.records[i].attribute];
            if (hit == 1)
                gDerivative.records[i].active = 0;
            break;
        case 0x78:
            if ((gDerivative.records[i].active & 1) == 0)
                CallEffectSet(WINE_RAND(1) + 0xc3, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1] + gDerivative.records[i].destinationZ, 0, 0);
            CallEffectSet(WINE_RAND(5) + 0xc5, gDerivative.records[i].destination[0] + WINE_RAND(20),
                          gDerivative.records[i].destination[1] + gDerivative.records[i].destinationZ + WINE_RAND(20), 0, 0);
            CallEffectSet(WINE_RAND(5) + 0xc5, gDerivative.records[i].destination[0] + WINE_RAND(20),
                          gDerivative.records[i].destination[1] + gDerivative.records[i].destinationZ - WINE_RAND(20), 0, 0);
            CallEffectSet(WINE_RAND(5) + 0xc5, gDerivative.records[i].destination[0] - WINE_RAND(20),
                          gDerivative.records[i].destination[1] + gDerivative.records[i].destinationZ + WINE_RAND(20), 0, 0);
            CallEffectSet(WINE_RAND(5) + 0xc5, gDerivative.records[i].destination[0] - WINE_RAND(20),
                          gDerivative.records[i].destination[1] + gDerivative.records[i].destinationZ - WINE_RAND(20), 0, 0);
            gDerivative.records[i].active--;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            break;
        case 0x79:
            gDerivative.records[i].elapsed++;
            gDerivative.records[i].active--;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            gDerivative.records[i].angle /= 2;
            gDerivative.records[i].velocityY /= 2;
            if (gDerivative.records[i].active == 0)
                gDerivative.records[i].active = EffectSet.frames[gDerivative.records[i].attribute];
            if (hit == 1 || gDerivative.records[i].elapsed > 49) {
                CallEffectSet(0x22, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1] + gDerivative.records[i].destinationZ, 0, 0);
                gDerivative.records[i].active = 0;
            }
            break;
        case 0x7a:
            gDerivative.records[i].active--;
            if (gDerivative.records[i].repeatCount == 0 || gDerivative.records[i].active != 2)
                break;
            switch (WINE_RAND(3)) {
            case 0:
                px = WINE_RAND(GetHScreenSizeX() - 40) + 40;
                py = WINE_RAND(GetHScreenSizeY() - 40) + 40;
                break;
            case 1:
                px = WINE_RAND(GetHScreenSizeX() - 40) + GetHScreenSizeX();
                py = WINE_RAND(GetHScreenSizeY() - 40) + 40;
                break;
            case 2:
                px = WINE_RAND(GetHScreenSizeX() - 40) + 40;
                py = WINE_RAND(GetHScreenSizeY() - 40) + GetHScreenSizeY();
                break;
            case 3:
                px = WINE_RAND(GetHScreenSizeX() - 40) + GetHScreenSizeX();
                py = WINE_RAND(GetHScreenSizeY() - 40) + GetHScreenSizeY();
                break;
            }
            switch (WINE_RAND(2)) {
            case 0:
                SetDerivative(0x7a, 0x39, px + RelPos.values[0], py + RelPos.values[1], 0, gDerivative.records[i].facing, 0, 0, 0,
                              0, 0, gDerivative.records[i].speed, 0, 0, gDerivative.records[i].repeatCount - 1, gDerivative.records[i].variant, 0);
                break;
            case 1:
                SetDerivative(0x7a, 0x3e, px + RelPos.values[0], py + RelPos.values[1], 0, gDerivative.records[i].facing, 0, 0, 0,
                              0, 0, gDerivative.records[i].speed, 0, 0, gDerivative.records[i].repeatCount - 1, gDerivative.records[i].variant, 0);
                break;
            case 2:
                SetDerivative(0x7a, 0xb4, px + RelPos.values[0], py + RelPos.values[1], 0, gDerivative.records[i].facing, 0, 0, 0,
                              0, 0, gDerivative.records[i].speed, 0, 0, gDerivative.records[i].repeatCount - 1, gDerivative.records[i].variant, 0);
                break;
            }
            break;
        case 0x7b:
            gDerivative.records[i].elapsed++;
            gDerivative.records[i].active--;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            if (gDerivative.records[i].active == 1)
                gDerivative.records[i].active = EffectSet.frames[gDerivative.records[i].attribute];
            else if (gDerivative.records[i].active != 0 && gDerivative.records[i].elapsed > 30 &&
                     DistanceCheck(gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], gEntity.entities[0].x, gDerivative.records[i].destination[1]) < 50) {
                CallEffectSet(0xce, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], 0, 0);
                SetAniDigit(gDerivative.records[i].speed, gEntity.entities[0].x, gEntity.entities[0].y - gEntity.entities[0].height, 0, 4);
                gDerivative.records[i].active = 1;
                Xion.record.manaResource.current += gDerivative.records[i].speed;
                if (Xion.record.manaResource.current > Xion.record.manaResource.maximum)
                    Xion.record.manaResource.current = Xion.record.manaResource.maximum;
            }
            break;
        case 0x7c:
            gDerivative.records[i].elapsed++;
            gDerivative.records[i].active--;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            if (gDerivative.records[i].active == 1)
                gDerivative.records[i].active = EffectSet.frames[gDerivative.records[i].attribute];
            else if (gDerivative.records[i].active != 0 && gDerivative.records[i].elapsed > 30 &&
                     DistanceCheck(gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], gEntity.entities[0].x, gDerivative.records[i].destination[1]) < 50) {
                CallEffectSet(0xcf, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], 0, 0);
                SetAniDigit(gDerivative.records[i].speed, gEntity.entities[0].x, gEntity.entities[0].y - gEntity.entities[0].height, 0, 4);
                gDerivative.records[i].active = 1;
                gEntity.entities[0].health += gDerivative.records[i].speed;
                if (gEntity.entities[0].health > gEntity.entities[0].maximumHealth)
                    gEntity.entities[0].health = gEntity.entities[0].maximumHealth;
            }
            break;
        case 0x7e:
            gDerivative.records[i].elapsed++;
            gDerivative.records[i].active--;
            GetDirecVal(gDerivative.records[i].x % 4, 1, &px, &py);
            gDerivative.records[i].angle -= px;
            gDerivative.records[i].velocityY -= py;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            continue;
        case 0x7f:
            gDerivative.records[i].elapsed++;
            gDerivative.records[i].active--;
            gDerivative.records[i].angle -= gDerivative.records[i].x;
            gDerivative.records[i].velocityY -= gDerivative.records[i].y;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            continue;
        case 0x82:
            gDerivative.records[i].active--;
            if (gDerivative.records[i].active != gDerivative.records[i].unk_20 || gDerivative.records[i].repeatCount == 0)
                continue;
            RotatePosNormal(gDerivative.records[i].x, gDerivative.records[i].y, &gDerivative.records[i].destination[0], &gDerivative.records[i].destination[1], 30);
            SetDerivative(gDerivative.records[i].kind, gDerivative.records[i].attribute, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], gDerivative.records[i].destinationZ, gDerivative.records[i].facing, 0,
                          0, 0, gDerivative.records[i].x, gDerivative.records[i].y, gDerivative.records[i].speed, 0, gDerivative.records[i].unk_20, gDerivative.records[i].repeatCount - 1, gDerivative.records[i].variant, 0);
            continue;
        case 0x83:
            gDerivative.records[i].active--;
            if (gDerivative.records[i].active != gDerivative.records[i].unk_20 || gDerivative.records[i].repeatCount == 0)
                continue;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            px = (40 - gDerivative.records[i].repeatCount) * WINE_COS((40 - gDerivative.records[i].repeatCount) * 40) / 8000;
            SetDerivative(gDerivative.records[i].kind, gDerivative.records[i].attribute, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1] + px, gDerivative.records[i].destinationZ,
                          gDerivative.records[i].facing, gDerivative.records[i].angle, gDerivative.records[i].velocityY, 0, gDerivative.records[i].x, gDerivative.records[i].y, gDerivative.records[i].speed, 0, gDerivative.records[i].unk_20, gDerivative.records[i].repeatCount - 1,
                          gDerivative.records[i].variant, 0);
            continue;
        case 0x89:
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            if (gDerivative.records[i].angle != 0)
                gDerivative.records[i].angle += gDerivative.records[i].angle / abs(gDerivative.records[i].angle);
            if (gDerivative.records[i].velocityY != 0)
                gDerivative.records[i].velocityY += gDerivative.records[i].velocityY / abs(gDerivative.records[i].velocityY);
            gDerivative.records[i].active--;
            break;
        case 0x8b:
            gDerivative.records[i].active--;
            if (gDerivative.records[i].active == gDerivative.records[i].unk_20 && gDerivative.records[i].repeatCount != 0)
                SetDerivative(gDerivative.records[i].kind, gDerivative.records[i].attribute, gDerivative.records[i].destination[0] + gDerivative.records[i].angle, gDerivative.records[i].destination[1] + gDerivative.records[i].velocityY, 0,
                              gDerivative.records[i].facing, gDerivative.records[i].angle, gDerivative.records[i].velocityY, 0, 0, 0, gDerivative.records[i].speed, 0, gDerivative.records[i].active, gDerivative.records[i].repeatCount - 1,
                              gDerivative.records[i].variant, 0);
            break;
        case 0x60:
            gDerivative.records[i].active--;
            if (gDerivative.records[i].active == gDerivative.records[i].unk_20 && gDerivative.records[i].repeatCount != 0) {
                if (gDerivative.records[i].attribute == 0xde)
                    SetDerivative(gDerivative.records[i].kind, 0xdf, gDerivative.records[i].destination[0] + gDerivative.records[i].angle, gDerivative.records[i].destination[1] + gDerivative.records[i].velocityY, 0,
                                  gDerivative.records[i].facing, gDerivative.records[i].angle, gDerivative.records[i].velocityY, 0, 0, 0, gDerivative.records[i].speed, 0, gDerivative.records[i].active, gDerivative.records[i].repeatCount - 1,
                                  gDerivative.records[i].variant, 0);
                else
                    SetDerivative(gDerivative.records[i].kind, 0xde, gDerivative.records[i].destination[0] + gDerivative.records[i].angle, gDerivative.records[i].destination[1] + gDerivative.records[i].velocityY, 0,
                                  gDerivative.records[i].facing, gDerivative.records[i].angle, gDerivative.records[i].velocityY, 0, 0, 0, gDerivative.records[i].speed, 0, gDerivative.records[i].active, gDerivative.records[i].repeatCount - 1,
                                  gDerivative.records[i].variant, 0);
            }
            break;
        case 0x8d: {
            int k;

            gDerivative.records[i].active--;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            gDerivative.records[i].angle /= 2;
            gDerivative.records[i].velocityY /= 2;
            gDerivative.records[i].velocityZ /= 2;
            if (gDerivative.records[i].active == 0) {
                SetDerivative(0xcb, 0xff, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], 0, gDerivative.records[i].facing, 0, 0, 0, 0, 0, gDerivative.records[i].speed,
                              0, 0, 5, gDerivative.records[i].variant, 0);
                for (k = 0; k < 10; k++)
                    CallEffectSetFrame(0xfe, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1] - 29 - k * 58, 0, k % 3, 15);
            }
            break;
        }
        case 0x93:
            gDerivative.records[i].active--;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            if (gDerivative.records[i].active == 5)
                SetDerivative(0x94, 0x5c, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], 0, gDerivative.records[i].facing, 0, 0, 0, 0, 0, gDerivative.records[i].speed,
                              0, 0, 0, gDerivative.records[i].variant, 0);
            break;
        case 0x5d:
            gDerivative.records[i].elapsed++;
            gDerivative.records[i].active--;
            px = gDerivative.records[i].destination[0];
            py = gDerivative.records[i].destination[1] * 2;
            RotatePosEllipe(0, 0, &px, &py, 15);
            ChangeToVector(&px, &py, 30);
            gDerivative.records[i].destination[0] = px;
            gDerivative.records[i].destination[1] = py / 2;
            continue;
        case 0x95:
            gDerivative.records[i].active--;
            if (gDerivative.records[i].active != gDerivative.records[i].unk_20)
                continue;
            SetDerivative(0x5d, 0x117, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], gDerivative.records[i].destinationZ, 0, gDerivative.records[i].facing, 0, 0,
                          0, 0, gDerivative.records[i].speed, gDerivative.records[i].velocityZ, 0, 0, gDerivative.records[i].variant, 0);
            continue;
        case 0x5c:
            gDerivative.records[i].elapsed++;
            gDerivative.records[i].active--;
            px = gDerivative.records[i].elapsed % 40;
            switch (px) {
            case 10:
                py = GetAttackAbleEntityInScreen();
                gDerivative.records[i].targetIndex = py;
                if (py == -1)
                    gDerivative.records[i].targetIndex = gDerivative.records[i].variant;
                /* fall through */
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
                gDerivative.records[i].destination[0] = ((100 - approach[px - 10]) * gDerivative.records[i].x +
                                  approach[px - 10] * gEntity.entities[gDerivative.records[i].targetIndex].xy[0]) / 100;
                gDerivative.records[i].destination[1] = ((100 - approach[px - 10]) * gDerivative.records[i].y +
                                  approach[px - 10] * gEntity.entities[gDerivative.records[i].targetIndex].xy[1]) / 100;
                break;
            case 16:
                gDerivative.records[i].x = gEntity.entities[gDerivative.records[i].targetIndex].xy[0];
                gDerivative.records[i].y = gEntity.entities[gDerivative.records[i].targetIndex].xy[1];
                break;
            case 22:
                if (gDerivative.records[i].targetIndex != gDerivative.records[i].variant)
                    SetDerivative(9, 0x39, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], 0, gDerivative.records[i].facing, 0, 0, 0, 0, 0, gDerivative.records[i].speed,
                                  0, 0, 0, gDerivative.records[i].variant, 0);
                break;
            }
            continue;
        case 0x9b:
            gDerivative.records[i].active--;
            if (gDerivative.records[i].active != gDerivative.records[i].unk_20)
                continue;
            SetDerivative(0x5c, 0x117, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], gDerivative.records[i].destinationZ, gDerivative.records[i].facing, 0, 0, 0,
                          gDerivative.records[i].x, gDerivative.records[i].y, gDerivative.records[i].speed, gDerivative.records[i].velocityZ, 0, 0, gDerivative.records[i].variant, 0);
            continue;
        case 0xa0:
            gDerivative.records[i].elapsed++;
            gDerivative.records[i].active--;
            if (gDerivative.records[i].active == gDerivative.records[i].unk_20 && gDerivative.records[i].repeatCount != 0)
                SetDerivativeVector(gDerivative.records[i].kind, gDerivative.records[i].attribute, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], 0, gDerivative.records[i].facing, gDerivative.records[i].angle,
                                    gDerivative.records[i].vectorX, gDerivative.records[i].vectorY, gDerivative.records[i].speed, 0, gDerivative.records[i].active, gDerivative.records[i].repeatCount - 1, gDerivative.records[i].variant);
            break;
        case 0xa1:
            gDerivative.records[i].elapsed++;
            gDerivative.records[i].active--;
            if (gDerivative.records[i].active == gDerivative.records[i].unk_20 && gDerivative.records[i].repeatCount != 0)
                SetDerivativeVector(0xa2, 0x39, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], 0, gDerivative.records[i].facing, gDerivative.records[i].angle,
                                    gDerivative.records[i].vectorX, gDerivative.records[i].vectorY, gDerivative.records[i].speed, 10, gDerivative.records[i].active, gDerivative.records[i].repeatCount - 1, gDerivative.records[i].variant);
            break;
        case 0xa2:
            gDerivative.records[i].active--;
            break;
        case 0xa4:
            gDerivative.records[i].active--;
            if (gDerivative.records[i].active == gDerivative.records[i].unk_20 && gDerivative.records[i].repeatCount != 0) {
                px = gDerivative.records[i].destination[0];
                py = gDerivative.records[i].destination[1];
                RotatePosEllipe(gDerivative.records[i].x, gDerivative.records[i].y, &px, &py, gDerivative.records[i].angle);
                sx = px;
                sy = py;
                PullOnPivot(gDerivative.records[i].x, gDerivative.records[i].y, &sx, &sx, gDerivative.records[i].velocityY);   /* sic: sy is never pulled */
                SetDerivative(gDerivative.records[i].kind, gDerivative.records[i].attribute, sx, sy, 0, 0, gDerivative.records[i].angle, gDerivative.records[i].velocityY, 0, gDerivative.records[i].x, gDerivative.records[i].y, gDerivative.records[i].speed, 0,
                              gDerivative.records[i].unk_20, gDerivative.records[i].repeatCount - 1, gDerivative.records[i].variant, 0);
            }
            break;
        case 0xa7:
            gDerivative.records[i].elapsed++;
            gDerivative.records[i].active--;
            if (gDerivative.records[i].active == gDerivative.records[i].unk_20 && gDerivative.records[i].repeatCount != 0)
                SetDerivativeVector(0xa8, 0x1e, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], 0, gDerivative.records[i].facing, 0, 0, 0, gDerivative.records[i].speed,
                                    0, 0, gDerivative.records[i].repeatCount - 1, gDerivative.records[i].variant);
            break;
        case 0xaa:
            if (hit == 1)
                gDerivative.records[i].active = 0;
            gDerivative.records[i].active--;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            px = gDerivative.records[i].destination[0] - gEntity.entities[gDerivative.records[i].targetIndex].xy[0];
            py = gDerivative.records[i].destination[1] - gEntity.entities[gDerivative.records[i].targetIndex].xy[1];
            ChangeToVector(&px, &py, 1);
            gDerivative.records[i].angle -= px;
            gDerivative.records[i].velocityY -= py;
            if (gDerivative.records[i].active == 0)
                gDerivative.records[i].active = EffectSet.frames[gDerivative.records[i].attribute];
            break;
        case 0xac:
            gDerivative.records[i].active--;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            if (gDerivative.records[i].active == 0)
                gDerivative.records[i].active = EffectSet.frames[gDerivative.records[i].attribute];
            if (gDerivative.records[i].destinationZ > 0) {
                SetDerivative(0x60, 0xa4, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], 0, gDerivative.records[i].facing, 0, 0, 0, 0, 0, gDerivative.records[i].speed,
                              0, 0, 0, gDerivative.records[i].variant, 0);
                gDerivative.records[i].active = 0;
            }
            continue;
        case 0xb0:
            gDerivative.records[i].elapsed++;
            gDerivative.records[i].active--;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            gDerivative.records[i].angle /= 2;
            gDerivative.records[i].velocityY /= 2;
            break;
        case 0xb1:
            if (hit == 1)
                gDerivative.records[i].active = 0;
            gDerivative.records[i].elapsed++;
            gDerivative.records[i].active--;
            if (gDerivative.records[i].active == gDerivative.records[i].unk_20)
                SetDerivative(gDerivative.records[i].kind, gDerivative.records[i].attribute, gDerivative.records[i].destination[0] + gDerivative.records[i].angle, gDerivative.records[i].destination[1] + gDerivative.records[i].velocityY,
                              gDerivative.records[i].destinationZ, gDerivative.records[i].facing, gDerivative.records[i].angle, gDerivative.records[i].velocityY, 0, 0, 0, gDerivative.records[i].speed, 0, gDerivative.records[i].active, 0,
                              gDerivative.records[i].variant, gDerivative.records[i].targetIndex);
            break;
        case 0xb2:
            gDerivative.records[i].active--;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            gDerivative.records[i].velocityZ += 8;
            if (gDerivative.records[i].destinationZ > 0) {
                gDerivative.records[i].velocityZ = -(gDerivative.records[i].velocityZ / 2);
                gDerivative.records[i].destinationZ = -gDerivative.records[i].destinationZ;
            }
            if (hit != 0) {
                if (WINE_RAND(1) != 0)
                    gDerivative.records[i].velocityZ = -(gDerivative.records[i].velocityZ / 2);
                else {
                    gDerivative.records[i].angle = -(gDerivative.records[i].angle / 2);
                    gDerivative.records[i].velocityY = -(gDerivative.records[i].velocityY / 2);
                }
            }
            break;
        case 0xb3:
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            if (gDerivative.records[i].destinationZ > 0) {
                gDerivative.records[i].active = 0;
                SetDerivative(0xb, 0x1e, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], 0, gDerivative.records[i].facing, 0, 0, 0, 0, 0, gDerivative.records[i].speed,
                              0, 0, 0, gDerivative.records[i].variant, gDerivative.records[i].targetIndex);
            }
            break;
        case 0xb5:
            gDerivative.records[i].active--;
            if (gDerivative.records[i].active == 0)
                SetDerivative(0xb6, gDerivative.records[i].unk_20, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], 0, gDerivative.records[i].facing, 0, 0, 0, 0, 0, gDerivative.records[i].speed,
                              0, 0, 0, gDerivative.records[i].variant, gDerivative.records[i].targetIndex);
            break;
        case 0xcb:
            gDerivative.records[i].elapsed++;
            gDerivative.records[i].active--;
            if (gDerivative.records[i].active == EffectSet.frames[gDerivative.records[i].attribute] - 3 && gDerivative.records[i].repeatCount != 0) {
                gDerivative.records[i].active = EffectSet.frames[gDerivative.records[i].attribute];
                gDerivative.records[i].repeatCount--;
            }
            break;
        case 0xcc:
            gDerivative.records[i].elapsed++;
            gDerivative.records[i].active--;
            if (gDerivative.records[i].active == EffectSet.frames[gDerivative.records[i].attribute] - 3 && gDerivative.records[i].repeatCount != 0) {
                gDerivative.records[i].active = EffectSet.frames[gDerivative.records[i].attribute];
                gDerivative.records[i].repeatCount--;
            }
            break;
        case 0xd2:
            gDerivative.records[i].elapsed++;
            gDerivative.records[i].active--;
            if (gDerivative.records[i].active == gDerivative.records[i].unk_20 && gDerivative.records[i].repeatCount != 0) {
                RotatePosNormal(gDerivative.records[i].x, gDerivative.records[i].y, &gDerivative.records[i].destination[0], &gDerivative.records[i].destination[1], 30);
                SetDerivative(gDerivative.records[i].kind, gDerivative.records[i].attribute, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], gDerivative.records[i].destinationZ, gDerivative.records[i].facing,
                              gDerivative.records[i].angle, gDerivative.records[i].velocityY, 0, gDerivative.records[i].x, gDerivative.records[i].y, gDerivative.records[i].speed, 0, gDerivative.records[i].unk_20, gDerivative.records[i].repeatCount - 1, gDerivative.records[i].variant,
                              gDerivative.records[i].targetIndex);
            }
            break;
        case 0xd3:
            gDerivative.records[i].elapsed++;
            gDerivative.records[i].active--;
            if (gDerivative.records[i].active == gDerivative.records[i].unk_20 && gDerivative.records[i].repeatCount != 0)
                SetDerivative(gDerivative.records[i].kind, gDerivative.records[i].attribute, gDerivative.records[i].destination[0] + gDerivative.records[i].angle, gDerivative.records[i].destination[1] + gDerivative.records[i].velocityY,
                              gDerivative.records[i].destinationZ, gDerivative.records[i].facing, gDerivative.records[i].angle, gDerivative.records[i].velocityY, 0, 0, 0, gDerivative.records[i].speed, 0, gDerivative.records[i].active,
                              gDerivative.records[i].repeatCount - 1, gDerivative.records[i].variant, gDerivative.records[i].targetIndex);
            break;
        case 0xd4:
            gDerivative.records[i].active--;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            gDerivative.records[i].velocityZ += 8;
            if (gDerivative.records[i].velocityZ > 0 && gDerivative.records[i].velocityZ <= 8) {
                switch (i % 4) {
                case 0:
                    gDerivative.records[i].destination[0] = WINE_RAND(GetHScreenSizeX() * 4 / 5) + RelPos.values[0];
                    gDerivative.records[i].destination[1] = WINE_RAND(GetHScreenSizeY() * 4 / 5) + RelPos.values[1];
                    break;
                case 1:
                    gDerivative.records[i].destination[0] = WINE_RAND(GetHScreenSizeX() * 4 / 5) + RelPos.values[0] + GetHScreenSizeX();
                    gDerivative.records[i].destination[1] = WINE_RAND(GetHScreenSizeY() * 4 / 5) + RelPos.values[1];
                    break;
                case 2:
                    gDerivative.records[i].destination[0] = WINE_RAND(GetHScreenSizeX() * 4 / 5) + RelPos.values[0];
                    gDerivative.records[i].destination[1] = WINE_RAND(GetHScreenSizeY() * 4 / 5) + RelPos.values[1] + GetHScreenSizeY();
                    break;
                case 3:
                    gDerivative.records[i].destination[0] = WINE_RAND(GetHScreenSizeX() * 4 / 5) + RelPos.values[0] + GetHScreenSizeX();
                    gDerivative.records[i].destination[1] = WINE_RAND(GetHScreenSizeY() * 4 / 5) + RelPos.values[1] + GetHScreenSizeY();
                    break;
                }
            }
            if (gDerivative.records[i].destinationZ > 0) {
                SetDerivative(0x5b, 0x29, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1], gDerivative.records[i].destinationZ, 0, gDerivative.records[i].facing, 0, 0, 0,
                              0, gDerivative.records[i].speed, 0, gDerivative.records[i].unk_20, 0, gDerivative.records[i].variant, gDerivative.records[i].targetIndex);
                gDerivative.records[i].active = 0;
            }
            break;
        default:
            gDerivative.records[i].active--;
            gDerivative.records[i].destination[0] += gDerivative.records[i].angle;
            gDerivative.records[i].destination[1] += gDerivative.records[i].velocityY;
            gDerivative.records[i].destinationZ += gDerivative.records[i].velocityZ;
            break;
        }
        goto checkBounds;
nextRecord:
        continue;
    }
    return;

retire:
    gDerivative.records[i].active = 0;
    goto nextRecord;

checkWidth:
    if (gDerivative.records[i].destination[0] < cumap.width * 20 && gDerivative.records[i].destination[1] >= 0 &&
        gDerivative.records[i].destination[1] < cumap.height * 20)
        goto nextRecord;
    goto retire;

checkBounds:
    if (gDerivative.records[i].destination[0] >= 0)
        goto checkWidth;
    goto retire;
}

void DrawDerivative(void)
{
    int i;

    for (i = 0; i != DERIVATIVE_SLOTS; i++) {
        if (gDerivative.records[i].active <= 0)
            continue;
        switch (gDerivative.records[i].kind) {
        case 1:
            if (gDerivative.records[i].active < 10) {
                DrawEffectSet(gDerivative.records[i].frame, gDerivative.records[i].active, gDerivative.records[i].active * 3 - 30, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1] + gDerivative.records[i].destinationZ, 0);
                WINE_DrawImage24alpha(&I_Default24[DERIVATIVE_MARK],
                                      gDerivative.records[i].destination[0] - RelPos.values[0] - I_Default24[DERIVATIVE_MARK].width / 2,
                                      gDerivative.records[i].destination[1] - RelPos.values[1] - I_Default24[DERIVATIVE_MARK].height / 2,
                                      I_Default24[DERIVATIVE_MARK].width, I_Default24[DERIVATIVE_MARK].height,
                                      0, 0, 0, 32, gDerivative.records[i].active * 25, getOffScreen());
            } else {
                DrawEffectSet(gDerivative.records[i].frame, gDerivative.records[i].active, 0, gDerivative.records[i].destination[0], gDerivative.records[i].destination[1] + gDerivative.records[i].destinationZ, 0);
                WINE_DrawImage24Fastest(&I_Default24[DERIVATIVE_MARK],
                                        gDerivative.records[i].destination[0] - RelPos.values[0] - I_Default24[DERIVATIVE_MARK].width / 2,
                                        gDerivative.records[i].destination[1] - RelPos.values[1] - I_Default24[DERIVATIVE_MARK].height / 2,
                                        getOffScreen());
            }
            break;
        case 0:
        case 2:
        case 102:
            if (gDerivative.records[i].active < 4) {
                DrawEffectSet(gDerivative.records[i].frame, EffectSet.frames[gDerivative.records[i].frame] - gDerivative.records[i].active % EffectSet.frames[gDerivative.records[i].frame] - 1, (gDerivative.records[i].active - 4) * 8, gDerivative.records[i].destination[0],
                              gDerivative.records[i].destination[1] + gDerivative.records[i].destinationZ, 0);
                WINE_DrawImage24alpha(&I_Default24[DERIVATIVE_MARK],
                                      gDerivative.records[i].destination[0] - RelPos.values[0] - I_Default24[DERIVATIVE_MARK].width / 2,
                                      gDerivative.records[i].destination[1] - RelPos.values[1] - I_Default24[DERIVATIVE_MARK].height / 2,
                                      I_Default24[DERIVATIVE_MARK].width, I_Default24[DERIVATIVE_MARK].height,
                                      0, 0, 0, 32, gDerivative.records[i].active * 32, getOffScreen());
            } else {
                DrawEffectSet(gDerivative.records[i].frame, EffectSet.frames[gDerivative.records[i].frame] - gDerivative.records[i].active % EffectSet.frames[gDerivative.records[i].frame] - 1, 0, gDerivative.records[i].destination[0],
                              gDerivative.records[i].destination[1] + gDerivative.records[i].destinationZ, 0);
                WINE_DrawImage24alpha(&I_Default24[DERIVATIVE_MARK],
                                      gDerivative.records[i].destination[0] - RelPos.values[0] - I_Default24[DERIVATIVE_MARK].width / 2,
                                      gDerivative.records[i].destination[1] - RelPos.values[1] - I_Default24[DERIVATIVE_MARK].height / 2,
                                      I_Default24[DERIVATIVE_MARK].width, I_Default24[DERIVATIVE_MARK].height,
                                      0, 0, 0, 32, 128, getOffScreen());
            }
            break;
        case 93:
        case 149:
            DrawEffectSet(gDerivative.records[i].frame, EffectSet.frames[gDerivative.records[i].frame] - gDerivative.records[i].active % EffectSet.frames[gDerivative.records[i].frame] - 1, 0,
                          gEntity.entities[gDerivative.records[i].variant].xy[0] + gDerivative.records[i].destination[0],
                          gEntity.entities[gDerivative.records[i].variant].xy[1] + gDerivative.records[i].destination[1] + gDerivative.records[i].destinationZ, 0);
            WINE_DrawImage24Fastest(&I_Default24[DERIVATIVE_MARK],
                                    gEntity.entities[gDerivative.records[i].variant].xy[0] + gDerivative.records[i].destination[0]
                                        - RelPos.values[0] - I_Default24[DERIVATIVE_MARK].width / 2,
                                    gEntity.entities[gDerivative.records[i].variant].xy[1] + gDerivative.records[i].destination[1]
                                        - RelPos.values[1] - I_Default24[DERIVATIVE_MARK].height / 2,
                                    getOffScreen());
            break;
        case 92:
        case 121:
        case 123:
        case 124:
        case 178:
        case 179:
            DrawEffectSet(gDerivative.records[i].frame, EffectSet.frames[gDerivative.records[i].frame] - gDerivative.records[i].active % EffectSet.frames[gDerivative.records[i].frame] - 1, 0, gDerivative.records[i].destination[0],
                          gDerivative.records[i].destination[1] + gDerivative.records[i].destinationZ, 0);
            WINE_DrawImage24Fastest(&I_Default24[DERIVATIVE_MARK],
                                    gDerivative.records[i].destination[0] - RelPos.values[0] - I_Default24[DERIVATIVE_MARK].width / 2,
                                    gDerivative.records[i].destination[1] - RelPos.values[1] - I_Default24[DERIVATIVE_MARK].height / 2,
                                    getOffScreen());
            break;
        default:
            DrawEffectSet(gDerivative.records[i].frame, EffectSet.frames[gDerivative.records[i].frame] - gDerivative.records[i].active % EffectSet.frames[gDerivative.records[i].frame] - 1, 0, gDerivative.records[i].destination[0],
                          gDerivative.records[i].destination[1] + gDerivative.records[i].destinationZ, 0);
            break;
        }
    }
}
