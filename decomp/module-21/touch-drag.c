#include "../include/network-state.h"
#include "../include/input-state.h"
#include "../include/graphics-globals.h"
#include "../include/input-globals.h"
/* Drag routing from the v5 export. */
extern int   DpadPos[];
extern signed char CurrentDirect;
extern short TouchAreaNewEx[],TouchAreaEx[];
extern signed char GetTouchAreaEx(int x, int y);
extern signed char GetTouchAreaNewEx(int x, int y);
extern int GetMenuStateVal(int), GetAIState(int);
extern unsigned char getCrossArea(int x, int y, int x1, int y1, int x2, int y2);
extern void EditTouchAreaEx(int,int,int,int),InputDirect(int,int),SetReadyDirect(int);
/* Touch_Drag 0x864a0, 428 bytes */
void Touch_Drag(int x,int y) {
    if((GetMenuStateVal(0)==18 || GetMenuStateVal(0)==19) && EditingUI!=-1) {
        EditTouchAreaEx(EditingUI,EditingUIPos[0]-x,EditingUIPos[1]-y,1);
        EditingUIPos[0]=x;
        EditingUIPos[1]=y;
    } else {
        if(GetTouchAreaEx(x,y)==0 || GetTouchAreaNewEx(x,y)==1) {
            int area=GetTouchAreaNewEx(x,y);
            signed char *direction=&CurrentDirect;
            if(area==1 && *direction==-1) return;
            DpadPos[0]=x;
            DpadPos[1]=y;
            int ai=GetAIState(0);
            short *touch=TouchAreaNewEx;
            if(ai==1 || GetAIState(0)==0) {
                InputDirect(0,getCrossArea(x,y,touch[4],touch[5],touch[6],touch[7]));
            } else {
                int ready=getCrossArea(x,y,touch[4],touch[5],touch[6],touch[7]);
                SetReadyDirect(ready);
            }
            MultyTouchVal=*direction;
        } else {
            if(GetTouchAreaEx(x,y)==14) {
                DpadPos[0]=x;
                DpadPos[1]=y;
                short *touch=TouchAreaEx;
                InputDirect(0,getCrossArea(x,y,touch[56],touch[57],touch[58],touch[59]));
                MultyTouchVal=CurrentDirect;
            } else {
                if(nAgreeState.signedValue<1) return;
                int *positions=nAgreeTouchPos;
                if(positions[0]==0) return;
                positions[1]=y;
                positions[2]=(positions[0]-y)/(m_scale*10);
                return;
            }
        }
    }
}
