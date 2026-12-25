#include "../include/map.h"
#include "../include/world-state.h"
#include "../include/options.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/menu-globals.h"








extern int FillRectShiftAll(int), WINE_Flush(void), LoadMap(void *, int, int, int);
extern int SetAIState(int, int);
extern void DecideRelPos(void), AdmobMainView(void);

static int CountAdView(int *counter) {
    if (*counter < 2) {
        if (gEntity.entities[0].level > 5)
            ++*counter;
        return 0;
    }
    *counter = 0;
    return 1;
}

/* LoadMapFadeOut 0x29320, 404 bytes */
int LoadMapFadeOut(void) {
    if (Xion.record.fade > 0) {
        Xion.record.fade--;
        FillRectShiftAll(96);
        WINE_Flush();
        if (Xion.record.fade == 4) {
            LoadMap(&cumap, Xion.record.map, 1, 0);
        } else if (Xion.record.fade == 3) {
            LoadMap(&cumap, Xion.record.map, 2, 0);
        } else if (Xion.record.fade == 2) {
            LoadMap(&cumap, Xion.record.map, 4, 0);
        } else if (Xion.record.fade == 1) {
            LoadMap(&cumap, Xion.record.map, 8, 0);
        }
        if (Xion.record.fade == 0) {
            LoadMap(&cumap, Xion.record.map, 16, 0);
            gEntity.entities[0].facing = Xion.record.direction;
            gEntity.entities[0].x = Xion.record.mapX * 20;
            gEntity.entities[0].y = Xion.record.mapY * 20;
            Xion.record.x = gEntity.entities[0].x;
            Xion.record.y = gEntity.entities[0].y;
            SetAIState(0, 0);
            DecideRelPos();
            if (MyOption.record.adViewEnabled == 1) {
                if ((prevMapKind == 0 && cumap.kind == 1 && CountAdView(&nAdViewVal_vp))
                    || (prevMapKind == 1 && cumap.kind == 0 && CountAdView(&nAdViewVal_pv)))
                    AdmobMainView();
            }
        }
        return 1;
    }
    return 0;
}
