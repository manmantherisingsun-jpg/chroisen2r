#include "../include/wine-drawing.h"
#include "../include/image.h"
#include "../include/skill.h"
#include "../include/geometry.h"
#include "../include/menu-state.h"
#include "../include/frame-buffer.h"
extern Image24 I_Icon[30];
extern int m_scale;

extern void DrawItemIcon(),TextDrawBold();
extern int TextDrawSentence();
/* DrawSimpleSkillDescrib -- return the line count for the extreme-skill descriptions. */
int DrawSimpleSkillDescrib(int x,int y,int firstLine,int lineLimit,int lineHeight,int textOnly)
{
    int i;
    int lines = 0;
    for (i = 0; i < gSkillCount[4]; i++) {
        if (!textOnly) {
            if (lineLimit == lines + firstLine + 1) {
                if (m_scale > 1) {
                    WINE_DrawImageFasterScale2x(&I_Icon[i],x - RelPos.values[0],y + lines * lineHeight + 2 - RelPos.values[1],20,11,0,0,ClearVal,getOffScreen());
                } else {
                    WINE_DrawImageFaster(&I_Icon[i],x - RelPos.values[0],y + lines * lineHeight + 2 - RelPos.values[1],20,11,0,0,0,ClearVal,getOffScreen());
                }
                WINE_DrawRectRaised(x - 1 - RelPos.values[0],y + lines * lineHeight + 1 - RelPos.values[1],m_scale * 21 + 1,m_scale * 11 + 1,33808,30,255,getOffScreen());
            } else if (lineLimit > lines + firstLine && lines + firstLine >= 0) {
                WINE_DrawRectRaised(x - 1 - RelPos.values[0],y + lines * lineHeight + 1 - RelPos.values[1],m_scale * 21 + 1,m_scale * 21 + 1,33808,30,255,getOffScreen());
                DrawItemIcon(&I_Icon[i],x - RelPos.values[0],y + lines * lineHeight + 2 - RelPos.values[1],0);
            }
            if (lineLimit > lines + firstLine && lines + firstLine >= 0) {
                TextDrawBold(pSkill.groups[4][i].name,x + m_scale * 22,y + lines * lineHeight,65408,m_scale,0);
            }
        }
        lines++;
        lines += TextDrawSentence(pSkill.groups[4][i].description,x + m_scale * 22,y + lines * lineHeight,m_scale * 155,lineHeight,44373,63519,0,lineLimit - lines - firstLine - 1,firstLine + lines,m_scale,0);
    }
    return lines;
}
