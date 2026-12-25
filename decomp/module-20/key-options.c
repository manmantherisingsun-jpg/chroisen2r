#include "../include/options.h"
#include "../include/player.h"
#include "../include/language.h"

extern int GetMenuStateVal(int), GetMenuStateVal2(int);
extern void SaveOption(void), FreeOptionImage(void), SetMenuStateVal(int, int);
extern void SetMenuStateVal2(int, int), SoundStop(void), SoundPlay(int, int);
extern void vibration(int, int), WINEselectLanguage(int), ChangeScope(unsigned char);

/* keyOptions 0x84c0c, 648 bytes */
/* Toggle and step the option rows, then leave the options screen. */
void keyOptions(int key)
{
    unsigned char value;
    switch (key) {
    case -5:
        switch (GetMenuStateVal(1)) {
        case 0:
            if (GetMenuStateVal2(1) == 0) {
                if (MyOption.record.musicVolume == 0) {
                    MyOption.record.musicVolume = 6;
                    SoundPlay(Xion.record.unk_8806[0], 1);
                } else {
                    MyOption.record.musicVolume = 0;
                    SoundStop();
                }
            } else {
                if (MyOption.record.effectVolume == 0) {
                    MyOption.record.effectVolume = 6;
                    SoundPlay(122, 0);
                } else {
                    MyOption.record.effectVolume = 0;
                    SoundStop();
                }
            }
            break;
        case 2:
            MyOption.record.vibration ^= 1;
            if (MyOption.record.vibration == 1) vibration(100, 100);
            break;
        case 3:
            if (MyOption.record.shakeScale == 0) MyOption.record.shakeScale = 3;
            else MyOption.record.shakeScale = 0;
            break;
        case 4:
            MyOption.record.adViewEnabled ^= 1;
            break;
        case 7:
            if (GetMenuStateVal(0) == 10) SetMenuStateVal(18, 0);
            else SetMenuStateVal(19, 0);
            break;
        case 8:
            if (GetMenuStateVal(0) == 10) WINEselectLanguage(nLanguage);
            break;
        }
        break;
    case -3:
        switch (GetMenuStateVal(1)) {
        case 0:
            SetMenuStateVal2(GetMenuStateVal2(1) ^ 1, 1);
            break;
        case 1:
            if (MyOption.record.gameSpeed - 1 < 0) value = 6;
            else value = MyOption.record.gameSpeed - 1;
            MyOption.record.gameSpeed = value;
            break;
        case 5:
            MyOption.record.padMode ^= 1;
            break;
        case 6:
            if (MyOption.record.zoomLevel - 1 < 0) value = 2;
            else value = MyOption.record.zoomLevel - 1;
            MyOption.record.zoomLevel = value;
            ChangeScope(value);
            break;
        }
        break;
    case -4:
        switch (GetMenuStateVal(1)) {
        case 0:
            SetMenuStateVal2(GetMenuStateVal2(1) ^ 1, 1);
            break;
        case 1:
            if (MyOption.record.gameSpeed + 1 > 6) value = 0;
            else value = MyOption.record.gameSpeed + 1;
            MyOption.record.gameSpeed = value;
            break;
        case 5:
            MyOption.record.padMode ^= 1;
            break;
        case 6:
            if (MyOption.record.zoomLevel + 1 > 2) value = 0;
            else value = MyOption.record.zoomLevel + 1;
            MyOption.record.zoomLevel = value;
            ChangeScope(value);
            break;
        }
        break;
    case -1:
        if (GetMenuStateVal(1) == 5) {
            SetMenuStateVal(GetMenuStateVal(1) > 1 ? GetMenuStateVal(1) - 2 : 8, 1);
        } else {
            SetMenuStateVal(GetMenuStateVal(1) > 0 ? GetMenuStateVal(1) - 1 : 8, 1);
        }
        break;
    case -2:
        if (GetMenuStateVal(1) == 3) {
            SetMenuStateVal(GetMenuStateVal(1) > 6 ? 0 : GetMenuStateVal(1) + 2, 1);
        } else {
            SetMenuStateVal(GetMenuStateVal(1) > 7 ? 0 : GetMenuStateVal(1) + 1, 1);
        }
        break;
    case -16:
        SaveOption();
        if (GetMenuStateVal(0) == 10) {
            SetMenuStateVal(6, 0);
            SetMenuStateVal(2, 1);
        } else {
            FreeOptionImage();
            SetMenuStateVal(9, 0);
            SetMenuStateVal(5, 1);
            SetMenuStateVal(5, 2);
        }
        break;
    }
}
