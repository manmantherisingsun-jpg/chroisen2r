#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/image.h"
#include "../include/menu.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/runtime-globals.h"
#ifndef C2R_PORT
_Static_assert(sizeof(int) == 4 && sizeof(long) == 4 && sizeof(void *) == 4, "ARM32 matching widths");
#endif
/* LoadInfo (0x41f6c), called by help page navigation. */

extern Image24 I_Info;
extern Image24 I_Infobg;

extern unsigned long long MC_knlCurrentTime(void);
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
#endif
extern void LoadimgData(Image24 *, const char *);
extern int GetHScreenSizeX(void);
extern int GetHScreenSizeY(void);
extern void setDescript(int, int, int, int, int, int, int, int, int, void *, void *);

void LoadInfo(int page)
{
    int background;
    int foreground;
    int x;
    int scale;
    int y;
    char *path;
    const char *format;

    if (page == 0) {
        foreground = page;
        background = 8;
    } else if (page == 1) {
        foreground = page;
        background = 9;
    } else if (page == 2) {
        foreground = 0;
        background = 8;
    } else if (page == 3) {
        foreground = 2;
        background = 9;
    } else if (page == 4) {
        foreground = 0;
        background = 8;
    } else if (page == 5) {
        foreground = 0;
        background = 5;
    } else if (page == 6) {
        foreground = 0;
        background = 6;
    } else if ((unsigned)page - 7 < 2) {
        foreground = 0;
        background = 7;
    } else if (page == 9) {
        foreground = 0;
        background = 9;
    } else if (page == 10) {
        foreground = 0;
        background = 8;
    } else if (page == 11) {
        foreground = 3;
        background = 9;
    } else if (page == 12) {
        foreground = 0;
        background = 8;
    } else if (page == 13) {
        foreground = 0;
        background = 9;
    } else if (page == 14) {
        foreground = 0;
        background = 8;
    } else if (page == 15) {
        foreground = 0;
        background = 9;
    } else if (page == 16) {
        foreground = 0;
        background = 4;
    } else if (page == 17) {
        foreground = 0;
        background = 8;
    } else if (page == 20) {
        foreground = page;
        background = 8;
    } else if (page == 21) {
        foreground = page;
        background = 8;
    } else {
        foreground = 999;
        background = 999;
    }

    LoadTime[0] = MC_knlCurrentTime();
    path = TEMPchar.text;
    format = "image/info%02d.dat";
    sprintf(path, format, foreground);
    LoadimgData(&I_Info, path);
    LoadTime[1] = MC_knlCurrentTime();
    LoadTime[2] = MC_knlCurrentTime();
    sprintf(path, format, background);
    LoadimgData(&I_Infobg, path);
    LoadTime[3] = MC_knlCurrentTime();
    LoadTime[4] = MC_knlCurrentTime();
    x = GetHScreenSizeX();
    scale = m_scale;
    x = x - scale * 134;
    y = GetHScreenSizeY();
    setDescript(11, page, x, y - m_scale * 82,
                m_scale * 266, m_scale * 160, 18, 1, 9, &MenuState.records[3].value, &MenuState.records[3].selection);
    LoadTime[5] = MC_knlCurrentTime();
}
