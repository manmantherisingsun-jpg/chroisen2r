/* IscorrectGold).
   Placeholder types (no shared-header type yet) are marked. Retail's .dynsym order proves object 23 owns all 28.
   */
#include "../include/allocation-pointer-api.h"
#include "../include/audio-globals.h"
#include "../include/audio-state.h"
#include "../include/balance.h"
#include "../include/buff.h"
#include "../include/chro-item.h"
#include "../include/combat-feedback.h"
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


int nTabJoyViewFlag;  /* placeholder type */
unsigned char nAgree;  /* placeholder type */
int tempframe;  /* placeholder type */
unsigned char swframe;  /* placeholder type */
int ImData;  /* placeholder type */
long long currenttime;  /* placeholder type */
unsigned char KeySound;  /* placeholder type */
unsigned char TEMPchar2[255];  /* placeholder type */
unsigned char UntilNextState;  /* placeholder type */
unsigned char PopupScrollSel;  /* placeholder type */
unsigned char GameTipTemp[50];  /* placeholder type */
unsigned char TouchAreaDragNum;  /* placeholder type */
unsigned char TouchAreaExCount;  /* placeholder type */
unsigned char ppStr4[800000];  /* placeholder type */
unsigned char DSPtag;  /* placeholder type */
unsigned char GXGDelay;  /* placeholder type */
unsigned char NetSaveCheck;  /* placeholder type */
int NetItemCount;  /* placeholder type */
int NetResvVal[2];  /* placeholder type */
unsigned char NewSubQuestPopup[80];  /* placeholder type */
int LoadItemCount2;  /* placeholder type */
int pEnemyFrame[3];  /* placeholder type */
HitEffect atteff[10];
#ifdef C2R_PORT
Image24 I_ALPHAOBJ[256];
#else
int I_ALPHAOBJ[1024];  /* placeholder type */
#endif
short I_StrnethenParts[12];  /* placeholder type */
PartImage I_HairCut[6];
unsigned char roomClrea;  /* placeholder type */
short roomMonDie;  /* placeholder type */
