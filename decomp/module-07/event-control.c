#include "../include/event.h"

extern void EndEvent(void);
extern int GetPopup(void);
extern int LoadEvent(int event);
extern void SetMenuStateVal(int, int);

/* EventControl 0x449f4: dialogue navigation, choice selection and fast-forward. */
void EventControl(int key, int unused)
{
    switch (key) {
    case -1:
        if (DESet.record.choiceCount != 0)
            DESet.record.choiceCursor ^= 1;
        break;
    case -2:
        if (DESet.record.choiceCount != 0)
            DESet.record.choiceCursor ^= 1;
        break;
    case -5:
        if (DESet.record.choiceCount != 0) {
            unsigned char selected = DESet.record.choiceCursor;
            EndEvent();
            LoadEvent(DESet.record.choiceTargets[selected]);
            SetMenuStateVal(7, 0);
        } else {
            DESet.record.scrollSlow = 1;
            if (DESet.record.method == 2)
                DESet.record.textBudget = 8;
            else if (DESet.record.dialogueContinue == 0)
                DESet.record.textFastForward = 1;
            DESet.record.dialogueContinue = 0;
        }
        break;
    case 35:
        if (DESet.record.skipStop == 0 && DESet.record.nonSkip == 0 && GetPopup() == 0) {
            DESet.record.skipStop = 10;
            DESet.record.dialogueContinue = 0;
        }
        break;
    }
}
