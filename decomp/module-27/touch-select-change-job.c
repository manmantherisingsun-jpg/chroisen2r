#include "../include/player.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"



extern void KeySelectChangeJob(int), KeySelectChangeJobTemp(int);
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void setDescript(int,int,int,int,int,int,int,int,int,unsigned short *,void *);
/* TouchSelectChangeJob 0x94508, 164 bytes */
void TouchSelectChangeJob(unsigned area) {
    if (area > 2) {
        return;
    }
    if (PopupState.values[0] == area) {
        KeySelectChangeJob(-5);
        return;
    }
    PopupState.values[0] = area;
    PopupState.values[1] = 0;
    unsigned char job = area + (unsigned)Xion.record.job / 3 * 3;
    int x = GetHScreenSizeX() - 95 * m_scale;
    int y = GetHScreenSizeY() - 40 * m_scale;
    setDescript(4, job, x, y, 187 * m_scale, 140 * m_scale,
                15 * m_scale, 1, 10, 0, PopupState.values + 1);
}
/* TouchSelectChangeJobTemp 0x94744, 164 bytes */
void TouchSelectChangeJobTemp(unsigned area) {
    if (area > 2) {
        return;
    }
    if (PopupState.values[0] == area) {
        KeySelectChangeJobTemp(-5);
        return;
    }
    PopupState.values[0] = area;
    PopupState.values[1] = 0;
    unsigned char job = area + (unsigned)Xion.record.job / 3 * 3;
    int x = GetHScreenSizeX() - 95 * m_scale;
    int y = GetHScreenSizeY() - 40 * m_scale;
    setDescript(4, job, x, y, 187 * m_scale, 140 * m_scale,
                15 * m_scale, 1, 10, 0, PopupState.values + 1);
}
