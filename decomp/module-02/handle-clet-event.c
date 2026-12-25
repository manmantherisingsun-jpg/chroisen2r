#include "../include/port-integer.h"
#include "../include/input-state.h"
#include "../include/audio-state.h"
#include "../include/menu-state.h"
#include "../include/primitive.h"
#include "../include/runtime-globals.h"




typedef long long longlong;





extern int KeyProc();
extern int SoundStop();
extern int TouchProc();

/* handleCletEvent 0x28f98, 256 bytes */
void handleCletEvent(UInt eventCode, char *key, UInt eventParam)

{
  UInt *keyProcFields;

  if ((eventCode & 0xfffffff7) == 0x4001) {
    SoundStop();
    SPTimer = 0;
    if (Pause == 0) {
      Pause = 1;
    }
  }
  else if ((((eventCode == 2) || (eventCode == 0x4008)) || (eventCode == 0x4006)) &&
           (Pause == 1)) {
    Pause = 0;
    StopedSound = 0;
    goto LAB_0003906c;
  }
  else if ((eventCode == 0x4002) && (Pause == 2)) {
    Pause = 0;
    StopedSound = 0;
    goto LAB_0003906c;
  }
  keyProcFields = (UInt *)&KeyProcControl;
  *keyProcFields = 1;
  keyProcFields[1] = eventCode;
  keyProcFields[2] = (intptr_t)key;
  if (eventCode - 0x17 < 3) {
    TouchProc(eventCode,key,eventParam);
    goto LAB_0003906c;
  }
  if (eventCode == 2) {
    if (((key + 4 < (char *)0x4) || (key == (char *)0x38)) ||
       ((key == (char *)0x34 || (((uintptr_t)key & 0xfffffffb) == 0x32)))) {
      TouchState = 0;
    }
  }
  else if (eventCode == 3) {
    TouchState = 2;
  }
  KeyProc(eventCode,key,eventParam);
LAB_0003906c:
  return;
}
