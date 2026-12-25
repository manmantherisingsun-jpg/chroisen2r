/* FreeIcon).
   Placeholder types (no shared-header type yet) are marked; COMMON owners are a convention,
   except where retail's .dynsym order proves them. */
#include "../include/allocation-pointer-api.h"
#include "../include/audio-globals.h"
#include "../include/audio-state.h"
#include "../include/balance.h"
#include "../include/buff.h"
#include "../include/chro-item.h"
#include "../include/comparison.h"
#include "../include/default-images.h"
#include "../include/derivative.h"
#include "../include/description-state.h"
#include "../include/drop-spawn.h"
#include "../include/dungeon.h"
#include "../include/effects.h"
#include "../include/enemy-town.h"
#include "../include/entity-motion.h"
#include "../include/entity.h"
#include "../include/event-globals.h"
#include "../include/event-state.h"
#include "../include/event.h"
#include "../include/file-state.h"
#include "../include/file.h"
#include "../include/font-globals.h"
#include "../include/frame-buffer.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/graphics-state.h"
#include "../include/image.h"
#include "../include/input-globals.h"
#include "../include/input-state.h"
#include "../include/item-banks.h"
#include "../include/item-file.h"
#include "../include/item-globals.h"
#include "../include/item-icon-state.h"
#include "../include/item-state.h"
#include "../include/item-tables.h"
#include "../include/item.h"
#include "../include/language.h"
#include "../include/map-move.h"
#include "../include/map.h"
#include "../include/menu-globals.h"
#include "../include/menu-state.h"
#include "../include/menu.h"
#include "../include/network-data.h"
#include "../include/network-globals.h"
#include "../include/network-state.h"
#include "../include/npc-kind.h"
#include "../include/options.h"
#include "../include/particle.h"
#include "../include/player.h"
#include "../include/png-globals.h"
#include "../include/png.h"
#include "../include/popup.h"
#include "../include/primitive.h"
#include "../include/quest.h"
#include "../include/resource.h"
#include "../include/runtime-globals.h"
#include "../include/saved-menu-state.h"
#include "../include/selected-items.h"
#include "../include/skill-counts.h"
#include "../include/skill.h"
#include "../include/stored-items.h"
#include "../include/text.h"
#include "../include/touch-release.h"
#include "../include/unwind-registers.h"
#include "../include/wine-drawing.h"
#include "../include/world-globals.h"
#include "../include/world-map.h"
#include "../include/world-state.h"
#include "../include/world-tags.h"


int DecideRelPosDelay;
unsigned char EffectPerfor;
EffectSetRecord EffectSet;
unsigned char GXGtag;
unsigned char GameTipFrame[4];  /* header byte view, alignment from the header */
#ifdef C2R_PORT
Image24 I_Alice;
#else
unsigned char I_Alice[16];  /* header byte view, alignment from the header */
#endif
Image24 I_EMO[7];
#ifdef C2R_PORT
Image24 I_IconTemp;
#else
unsigned char I_IconTemp[16];  /* header byte view, alignment from the header */
#endif
Image24 I_Logo[6];
Image24 I_MainUI[10];
#ifdef C2R_PORT
Image24 I_Map24[8];
#else
int I_Map24[32];  /* placeholder type */
#endif
Image24 I_Strenthen[5];
Image24 I_Strenthen24[5];
#ifdef C2R_PORT
Image24 I_XionScale;
#else
unsigned char I_XionScale[16];  /* header byte view, alignment from the header */
#endif
int InverseState[3];
int InverseStateDepth;
int KeyProcControl[3];
unsigned char LastRunSkill[3];
int MenuStateDepth;
StateTransition NextState;
int NextStateDepth;
int NextStateFadeEffect;
int NextStateVal[5];
unsigned char NonVibe;
unsigned char PAUSEPOP;
unsigned char Pause;
SavedMenuStateStorage PrevStateVal;
unsigned char ScreenSizeType;
long long SpeedDec[2];
int TouchState;
int UsedMemory;
unsigned char VolumeOnOff;
unsigned char WCDMA;
long long cutimer;
unsigned char debugmode;
unsigned char freememory[4];  /* header byte view, alignment from the header */
int gLoadingPartsNumber[120];
unsigned char iFileDebug[4];  /* header byte view, alignment from the header */
unsigned char totalmemory[4];  /* header byte view, alignment from the header */
long long ttm[5];  /* placeholder type: 40 B, alignment 8 */
