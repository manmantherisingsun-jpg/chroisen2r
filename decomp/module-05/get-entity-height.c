#include "../include/image.h"
#include "../include/entity.h"
#include "../include/entity-motion.h"

extern int gLoadingPartsNumber[120];
extern int getimageIndex(MotionPart *), getspotX(MotionPart *), getspotY(MotionPart *);
extern int getPartsIndex(MotionPart *), getPartIndex(MotionPart *), hasPartsIndex(Entity *, int, int);
extern unsigned getPartRotate(MotionPart *);

/* getEntityHeight: height of an entity's standing frame above its feet, from the highest drawn part. */
int getEntityHeight(int index) {
    Entity *entity = &gEntity.entities[index];
    EntityKindDataRecord *kind = &gEntityKindData[gEntity.entities[index].parts.partKind];
    MotionFrame *frame = kind->frames;
    int part;
    int best = -1000;
    int offset = 0;
    int image;
    int y;
    int category;
    int partIndex;
    int loaded;
    int step;
    int height;
    unsigned rotate;
    MotionGrid *grid;

    for (part = 0; part < frame->count; part++) {
        image = getimageIndex(&frame->parts[part]);
        getspotX(&frame->parts[part]);
        y = getspotY(&frame->parts[part]);
        rotate = getPartRotate(&frame->parts[part]);
        if (image > 32767) continue;
        category = getPartsIndex(&frame->parts[part]);
        partIndex = getPartIndex(&frame->parts[part]);
        if (partIndex == 63) continue;
        loaded = hasPartsIndex(entity, category, 0);
        if (loaded == 65535 || loaded == -1) continue;
        if (!I_Parts[loaded].frames || !I_Parts[loaded].widths) continue;
        step = gLoadingPartsNumber[loaded] % 10000 / 100;
        grid = &kind->grids[category];
        if (step == 0)
            offset = 0;
        else {
            switch (rotate) {
            case 0:
                offset = grid->data[grid->width * step + partIndex].y;
                break;
            case 1:
                offset = grid->data[grid->width * step + partIndex].x;
                break;
            case 2:
                offset = grid->data[partIndex].y - grid->data[grid->width * step + partIndex].y -
                         I_Parts[loaded].heights[partIndex];
                break;
            case 3:
                offset = grid->data[partIndex].x - grid->data[grid->width * step + partIndex].x -
                         I_Parts[loaded].widths[partIndex];
                break;
            case 4:
                offset = grid->data[grid->width * step + partIndex].y;
                break;
            case 5:
                offset = grid->data[partIndex].x - grid->data[grid->width * step + partIndex].x -
                         I_Parts[loaded].widths[partIndex];
                break;
            case 6:
                offset = grid->data[partIndex].y - grid->data[grid->width * step + partIndex].y -
                         I_Parts[loaded].heights[partIndex];
                break;
            case 7:
                offset = grid->data[grid->width * step + partIndex].x;
                break;
            }
        }
        y = y - 250 + offset;
        height = -y;
        if (best < height && height <= 149) best = height;
    }
    return best;
}
