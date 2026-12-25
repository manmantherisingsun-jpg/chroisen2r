#include "../include/menu-state.h"
#include "../include/audio-state.h"
#include "../include/options.h"
#include "../include/primitive.h"
#include "../include/player.h"
#include "../include/audio-globals.h"




typedef long long longlong;






extern int AttSoundPlay();
extern int GetMenuStateVal();
extern long long MC_knlCurrentTime();
extern void SetSound(unsigned char value);
extern int SoundPlay();
extern int SoundStop();

/* SoundCall 0x19878, 256 bytes */
void SoundCall(void)

{
  Byte stopedCount;
  UInt currentSoundId;
  int menuState;
  Byte *currentSoundPtr;

  if ((MC_knlCurrentTime() - SPTimer > 0x9c4) && (SPTimer != 0) &&
      ((menuState = GetMenuStateVal(0), menuState != 9) &&
       (menuState = GetMenuStateVal(0), menuState != 0xc) && (MyOption.bytes[0x58] != 0))) {
    SetSound(Xion.bytes[0x8806]);
  }
  stopedCount = *(Byte *)&StopedSound;
  if (stopedCount < 10) {
    *(Byte *)&StopedSound = stopedCount + 1;
    if (LastSound != 0xff) {
      if (*(Byte *)&StopedSound == 10) {
        menuState = GetMenuStateVal(0);
        if (menuState != 9) {
          menuState = GetMenuStateVal(0);
          if (menuState != 0xc) {
            SoundPlay(LastSound,1);
          }
        }
      }
    }
  }
  currentSoundPtr = (Byte *)&CurrentSound;
  currentSoundId = (UInt)*currentSoundPtr;
  if (currentSoundId != 0xff) {
    if (currentSoundId == 0xfe) {
      SoundStop();
    }
    else if (currentSoundId >= 100) {
      AttSoundPlay(currentSoundId - 100);
    }
    else {
      menuState = GetMenuStateVal(0);
      if ((menuState != 9) && (menuState = GetMenuStateVal(0), menuState != 0xc)) {
        SoundPlay(*currentSoundPtr,1);
      }
    }
    SetSound(0xff);
  }
  return;
}
