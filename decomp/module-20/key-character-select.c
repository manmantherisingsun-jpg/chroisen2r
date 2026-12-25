#include "../include/menu-state.h"
#include "../include/event-state.h"
#include "../include/menu.h"
#include "../include/graphics-globals.h"

extern int GetHScreenSizeX(void);
extern int GetHScreenSizeY(void);
extern int GetScreenSizeX(void);
extern int GetScreenSizeY(void);
extern int GetMenuStateVal(int);
extern int GetMenuStateVal2(int);
extern void SetMenuStateVal(int, int);
extern void SetMenuStateVal2(int, int);
extern void SetNextState(int, int, int, int);
extern void setDescript(int, int, int, int, int, int, int, int, int, unsigned short *, int *);

/* KeyCharacterSelect 0x84a94, 348 bytes */
void KeyCharacterSelect(int key)
{
    switch (key) {
    case -5:
        nEventVal = 50;
        nEventVal_D = MenuState.records[1].value;
        nEventFlag = 1;
        SetNextState(7, 0, 5, 1);
        break;
    case -4:
        SetMenuStateVal((GetMenuStateVal(1) + 1) % 4, 1);
        {
            int width = GetScreenSizeX();
            int height = GetScreenSizeY();
            /* Each arrow case owns its own landscape/portrait description copy. */
            if (width > height) {
                int selected = GetMenuStateVal(1);
                int x = GetHScreenSizeX() - m_scale * 110;
                int y = GetHScreenSizeY() + m_scale * 15;
                setDescript(5, selected, x, y, m_scale * 215, 100 * m_scale,
                            m_scale * 15, 1, 9, 0, &MenuState.records[1].selection);
            } else {
                int selected = GetMenuStateVal(1);
                int x = GetHScreenSizeX() - m_scale * 110;
                int y = GetHScreenSizeY() + m_scale * 15;
                setDescript(5, selected, x, y, m_scale * 215, 140 * m_scale,
                            m_scale * 15, 1, 9, 0, &MenuState.records[1].selection);
            }
        }
        break;
    case -3:
        SetMenuStateVal((GetMenuStateVal(1) + 3) % 4, 1);
        {
            int width = GetScreenSizeX();
            int height = GetScreenSizeY();
            /* Each arrow case owns its own landscape/portrait description copy. */
            if (width > height) {
                int selected = GetMenuStateVal(1);
                int x = GetHScreenSizeX() - m_scale * 110;
                int y = GetHScreenSizeY() + m_scale * 15;
                setDescript(5, selected, x, y, m_scale * 215, 100 * m_scale,
                            m_scale * 15, 1, 9, 0, &MenuState.records[1].selection);
            } else {
                int selected = GetMenuStateVal(1);
                int x = GetHScreenSizeX() - m_scale * 110;
                int y = GetHScreenSizeY() + m_scale * 15;
                setDescript(5, selected, x, y, m_scale * 215, 140 * m_scale,
                            m_scale * 15, 1, 9, 0, &MenuState.records[1].selection);
            }
        }
        break;
    case -1:
        SetMenuStateVal2(GetMenuStateVal2(1) - 1, 1);
        break;
    case -2:
        SetMenuStateVal2(GetMenuStateVal2(1) + 1, 1);
        break;
    case -16:
        SetNextState(6, 0, 5, 1);
        nViewVal = 1;
        nViewFlag = 1;
        break;
    }
}
