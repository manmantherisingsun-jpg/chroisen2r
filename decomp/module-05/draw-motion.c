#include "../include/wine-drawing.h"
#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/image.h"
#include "../include/entity.h"
#include "../include/entity-motion.h"
#include "../include/event.h"
#include "../include/item.h"
#include "../include/player.h"

/* A part's projected position, in screen pixels. */
typedef struct ScreenPoint {
    int x;
    int y;
} ScreenPoint;

enum {
    EFFECT_IMAGE_FLAG = 0x8000,   /* motion images at or above this index are effect images */
    COLOR_KEY = 0xf81f,
    NO_PART = 63,
    NO_EQUIPMENT = 0xff,
    WEAPON_SLOT = 3,              /* Xion.record.equipment[3]: the equipped weapon */
    SKILL_AFTERIMAGE = 160,
    MODE_SHADOW_PASS = 1,
    MODE_PULSE_OFF = 0x10,        /* mode bit: draw no costume pulse */
    MODE_DOUBLE = 0x40            /* mode bit: spot offsets are doubled */
};

/* Declared here with their .dynsym sizes until the shared headers carry them. */
extern int frame;                       /* 0x4c8360 [4] */
extern unsigned char Ani8[8];           /* 0x4c8260 [8] */
extern unsigned char Ani20[20];         /* 0x4c7f78 [20] */
extern Image24 I_Effect[30];            /* 0x4c57f0 [480] */
extern unsigned short Blend[10][512];   /* 0x4b4500 [10240] */
extern int gLoadingPartsNumber[120];    /* 0x4c5bb0 [480] */

extern int getSkillVal(int);
extern int WINE_RAND(int);
extern int EffectStackCheck(int);
extern int getimageIndex(MotionPart *), getspotX(MotionPart *), getspotY(MotionPart *);
extern int getPartAlpha(MotionPart *), getPartOp(MotionPart *), getPartEffect(MotionPart *);
extern int getPartColor(MotionPart *), getPartRotate(MotionPart *), getPartScale(MotionPart *);
extern int getPartsIndex(MotionPart *), getPartIndex(MotionPart *);
extern int hasPartsIndex(Entity *, int, int), GetSelectedPartsIndex(Entity *, int);
extern void DrawParts(MotionGrid *, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, void *);



/* DrawMotion 0x318e8, 1456 bytes: draw one motion frame of entity `index` at (x, y): effect images,
   costume parts with their pulse, and the player's strengthened-weapon glow. */
void DrawMotion(int index, MotionFrame *motion, int x, int y, int tint1, int tint2, int tint3, int alpha,
                int flags, int mode, void *target)
{
    Entity *entity = &gEntity.entities[index];
    EntityKindDataRecord *kind = &gEntityKindData[gEntity.entities[index].parts.partKind];
    int i = 0;

    if (flags == 0 && mode == MODE_SHADOW_PASS && index == 0 && getSkillVal(SKILL_AFTERIMAGE) != 0)
        DrawMotion(0, &kind->frames[entity->previousShape], entity->previousX - RelPos.values[0], entity->previousY - RelPos.values[1],
                   -20, -20, -20, alpha, 0, 0, target);

    for (; i < motion->count; i++) {
        int image = getimageIndex(&motion->parts[i]);
        ScreenPoint spot;
        spot.x = getspotX(&motion->parts[i]);
        spot.y = getspotY(&motion->parts[i]);
        int doubled = mode & MODE_DOUBLE;
        int partAlpha;
        int op;
        int effect;
        int color;
        int rotate;
        int scale;

        if (doubled == 0) {
            spot.x = spot.x - 250 + x;
            spot.y = spot.y - 250 + y;
        } else {
            spot.x = (getspotX(&motion->parts[i]) - 250) * 2 + x;
            spot.y = (getspotY(&motion->parts[i]) - 250) * 2 + y;
        }
        partAlpha = getPartAlpha(&motion->parts[i]);
        op = 0;
        if (getPartOp(&motion->parts[i]) > 0)
            op = getPartOp(&motion->parts[i]);
        effect = getPartEffect(&motion->parts[i]);
        color = getPartColor(&motion->parts[i]);
        rotate = getPartRotate(&motion->parts[i]);
        scale = getPartScale(&motion->parts[i]);

        if (image < EFFECT_IMAGE_FLAG) {
            int category = getPartsIndex(&motion->parts[i]);
            int partIndex = getPartIndex(&motion->parts[i]);
            int loaded;
            int number;
            int sheet;
            int weapon;
            unsigned char level;
            MotionGrid *grids;
            MotionGrid *grid;

            /* events can hide the player's weapon */
            if (DESet.record.noWeapon == 1 && index == 0
                && (category == 14 || category == 17 || (category >= 16 && category <= 23) || (category >= 30 && category <= 33)))
                continue;
            if (partIndex == NO_PART)
                continue;
            loaded = hasPartsIndex(entity, category, 0);
            if (loaded == -1 || I_Parts[loaded].frames == 0)
                continue;
            number = gLoadingPartsNumber[loaded];
            if (effect == 0) {
                effect = entity->costumeEffects[GetSelectedPartsIndex(entity, category)] & 15;
                if (effect != 0) {
                    if (mode & MODE_PULSE_OFF)
                        continue;
                    color = entity->costumeEffects[loaded] >> 4;
                    op = Ani20[frame % 20] - 1;
                }
            }
            grids = kind->grids;
            if (I_Parts[loaded].widths == 0)
                continue;
            partAlpha += alpha;
            sheet = number % 10000 / 100;
            DrawParts(&grids[category], sheet, loaded, partIndex, spot.x, spot.y, 0, rotate, effect, flags,
                      color, partAlpha, op, tint1, tint2, tint3, scale, doubled, target);

            /* the player's strengthened weapon glows */
            if (index != 0)
                continue;
            if (Xion.record.items[Xion.record.equipment[WEAPON_SLOT]].strengthen == 0 || Xion.record.equipment[WEAPON_SLOT] == NO_EQUIPMENT)
                continue;
            if (!(category == 14 || (category >= 16 && category <= 17) || (category >= 19 && category <= 23) || (category >= 30 && category <= 33)))
                continue;
            weapon = hasPartsIndex(entity, category, 1);
            if (weapon == -1)
                continue;
            grid = &kind->grids[category];
            if (I_Parts[weapon].widths == 0)
                continue;
            level = Xion.record.items[Xion.record.equipment[WEAPON_SLOT]].strengthen;
            if (level < 6) {
                DrawParts(grid, sheet, weapon, partIndex, spot.x, spot.y, 3, rotate, 3, flags,
                          0, partAlpha, (Ani8[frame % 8] - 16) * level / 4, tint1, tint2, tint3, scale, doubled, target);
            } else if (level >= 6 && level <= 12) {
                DrawParts(grid, sheet, weapon, partIndex, spot.x, spot.y, 3, rotate, 3, flags,
                          (level - 5) / 2 + 1, partAlpha, Ani8[frame % 8], tint1, tint2, tint3, scale, doubled, target);
            } else {
                int count = (level - 10) / 2 > 3 ? 3 : (level - 10) / 2;
                int spread;
                int k;
                int range;


                spread = 10 / count;
                range = spread + 5;
                for (k = 0; k < count; k++) {
                    int jitter = Xion.record.items[Xion.record.equipment[WEAPON_SLOT]].strengthen - 11;
                    int glow = WINE_RAND(range);

                    if (jitter > 5)
                        jitter = 5;
                    spot.x += WINE_RAND(jitter) - jitter / 2;
                    spot.y += WINE_RAND(jitter) - jitter / 2;
                    DrawParts(grid, sheet, weapon, partIndex, spot.x, spot.y, 3, rotate, 3, flags,
                              15, partAlpha, glow + spread + 5, tint1, tint2, tint3, scale, doubled, target);
                }
            }
        } else {
            image -= EFFECT_IMAGE_FLAG;
            if (scale == 1) {
                if (EffectStackCheck(image) > 0)
                    WINE_DrawImageEffectScale(&I_Effect[image], spot.x, spot.y, rotate, effect, (unsigned char *)Blend[effect], op, color, COLOR_KEY, target);
            } else {
                if (EffectStackCheck(image) > 0)
                    WINE_DrawImageEffect(&I_Effect[image], spot.x, spot.y, I_Effect[image].width, I_Effect[image].height, 0, 0, rotate,
                                         Blend[effect], op, color, COLOR_KEY, target);
            }
        }
    }
}
