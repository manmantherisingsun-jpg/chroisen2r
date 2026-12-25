/* getBottomletter). */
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


unsigned char ByteperFont;  /* placeholder type */
unsigned char ByteperFontASCII;
#ifdef C2R_PORT
FileAllocation EngFont;
#else
unsigned EngFont[3];
#endif
unsigned char Font0HSize;
unsigned char Font0WASCII;
unsigned char Font0WSize;
unsigned char Font1HSize;
unsigned char Font1WASCII;
unsigned char Font1WSize;
int FontColor;  /* placeholder type */
unsigned char FontHSize;
unsigned char FontWASCII;
unsigned char FontWSize;
#ifdef C2R_PORT
FileAllocation HanFont;
#else
unsigned HanFont[3];
#endif
#ifdef C2R_PORT
FileAllocation KStbl;
#else
unsigned KStbl[3];
#endif
int nAdColonyFlag;
int nAdColonyRtVal;
int nSliceFlag;
int nSliceStPos;
int nSliceTimer;
#ifdef C2R_PORT
FileAllocation textBmp;
#else
unsigned textBmp[3];
#endif
