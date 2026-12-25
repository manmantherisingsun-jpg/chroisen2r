/* TouchPopup).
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
#include "../include/drop-tables.h"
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
#include "../include/network-globals.h"
#include "../include/network-packet.h"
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
#include "../include/sms-info.h"
#include "../include/stored-items.h"
#include "../include/text.h"
#include "../include/touch-release.h"
#include "../include/unwind-registers.h"
#include "../include/wine-drawing.h"
#include "../include/world-globals.h"
#include "../include/world-map.h"
#include "../include/world-state.h"
#include "../include/world-tags.h"

unsigned short ExColor;
signed char PopupScroll;
unsigned char ShortCutState[10];
int lastbgm = 0xff;
Item AliceItem[4];
unsigned char Ani12[12];
unsigned char Ani20[20];
unsigned char Ani3[3];
unsigned char Ani30[30];
unsigned char Ani4[4];
unsigned char Ani5[5];
unsigned char Ani6[6];
unsigned char Ani8[8];
unsigned short Blend[10][512];
BuffBank Buff;
int BuffUItempPos;
int CHECKcount;
unsigned char CantDoubleKey;
int ClearVal;
int ClearVal2;
unsigned char Cu_BGM;
unsigned char CurrentSound;
short Cursor[3];
short CursorTarget[3];
EventStorage DESet;
DescriptionState Descript;
unsigned int DisplayInfo[9];
int DpadPos[2];
signed char DpadReaction[4];
Byte DungeonTelePortTag[2];
int nBGMVolume;  /* placeholder type */
int nEffVolume;  /* placeholder type */
int EditingUI;
EffectSlotBank EffSet;
Byte EnemyTownTelePortTag[3];
unsigned char FM_getItem[520];
FileAllocation FilePoint;
int FileSize;
int FrameDelay;
IntPair FullScreenSize;
long long GameData[12];  /* placeholder type */
FileAllocation GameTip;
unsigned long long GlobalTimer;
unsigned char IOProcessing;
Image24 I_AliceBuffItem[4];
Image24 I_BUFF[6];
Image24 I_Default[54];
Image24 I_Default24[DEFAULT_IMAGE_COUNT];
Image24 I_Dungeon24[10];
Image24 I_Effect[30];
short I_EffectHit[30];
short I_EffectNum[30];
Image24 I_Icon[30];
Image24 I_MainUI24[139];
Image24 I_Option24[15];
Image24 I_SHORTCUT[10];
Image24 I_SelectedIcon[9];
Image24 I_Title[18];
Image24 I_Title24[6];
Image24 I_TouchUI[51];
unsigned char InGmaeBlackOut;
unsigned char InGmaeWhiteOut;
ItemCooldownBank ItemCoolTime;
unsigned char LastSound;
unsigned char LcdMode;
int LoadItemCount;
MaterialDropBank MDrop;
int nGameFPS;  /* placeholder type */
MartItemBank MartItem;
MenuStorage MenuState;
Dungeon MyDungeon;
unsigned char MyFM[1040];  /* placeholder type */
int MyGoldKey;
char MyHeader[52];  /* placeholder type */
OptionsStorage MyOption;  /* header byte view, alignment from the header */
unsigned char My_Alpha;
EquipmentDropRow NDrop1[DROP_GROUPS];
ItemDropRow NDrop2[DROP_GROUPS];
NpcKind *NPCkind;
int NPCkindCount;
long long NetData[8];  /* placeholder type */
unsigned char NetProcessing;
FileAllocation NewSubQuestPopupStr;
long long Next_Seed;
PopupFrameStorage PopupFrame;
unsigned char PopupReadyFrame[5];
PopupData PopupState;
char PopupStr[32];
int PrevStateTag;
QuestStorage Quest;
IntPair RelPos;
long long SPTimer;
IntPair ScreenSize;
IntPair ScreenSize_Scoped;
ItemSelectionBank SelectItem;
unsigned char SelectedSaveSlot;
ScreenPointer SelectedSceenberffer;
unsigned char SelectedShortCut;
unsigned short ShortCutIconNum[10];
Byte ShortCutInfoKind[10];
Byte ShortCutInfoNumber[10];
unsigned char StopedSound;
TempTextStorage TEMPchar;
Byte TargetItemNumber[25];
unsigned char TelePortTag;
Item TempSavedItem[TEMP_SAVED_ITEM_CAPACITY];
short TouchArea[50][4];
signed char TouchAreaCount;
short TouchAreaEx[19][4];
unsigned char TouchAreaReaction[19];
WorldMapRecord WMap;
PlayerStorage Xion;
unsigned char alicebuffToolTip;
int alicebufftime;
int arenatag;
unsigned char chSendGold[15];
unsigned char chTargetUserID[15];
Map cumap;
unsigned int debugint[20];
int effsetframe;
int frame;
EnemyTown gEnemyTown;
EntityBank gEntity;
int gEntityCount;
NetPacketStorage gNetData;
unsigned char gPopup[5];
unsigned char gSkillCount[5];
int g_pClip;
unsigned char g_pClip_state;
int globalbold;
int globalfontcolor;
GraphicContext graphicContext;
int tSKpurchase;  /* placeholder type */
unsigned char macAddressString[40];  /* placeholder type */
int tCallMCenter;  /* placeholder type */
int soundnum;  /* placeholder type */
int m_ScopeRate;
int m_scale;
int nAdColony2Flag;
int nAdColony2RtVal;
signed char nAdViewKind;
int nAdViewVal_Common;
int nAdViewVal_Dungeon;
int nAdViewVal_Menu;
int nAdViewVal_Quest;
int nAdViewVal_Save;
int nAdViewVal_pv;
int nAdViewVal_vp;
int nAgreeScrollLine[400];
unsigned char chUserID[15];  /* placeholder type */
int tNetWork;  /* placeholder type */
int nEventFlag;
int nEventVal;
int nEventVal_D;
int nInputKind;
int nLanguage;
int nMapFontFlag;
int nNetRequestDelay[4];
int nSViewFlag;
int nSecialPopupKind;
int nTipTimer;
int nViewFlag;
int nViewVal;
int netframe;
FrameBufferPointer offScreenBuffer;
FrameBufferPointer offScreenBuffer2;
FrameBufferPointer offScreenBuffer3;
FrameBufferPointer offScreenBuffer_Scoped;
ScreenImage pOffScreenBuffer;
ScreenImage pOffScreenBuffer_Scoped;
SelectedItemBank pSelectedItem;
SkillBank pSkill;
TextTable ppStr;
TextTable ppStr1;
TextTable ppStr2;
TextTable ppStr3;
unsigned char prevMapKind;
FrameBufferPointer screenBuffer;
struct SmsInfo smsinfo;
int tNetWorkStep;  /* placeholder type */
unsigned short subframe;
int tBanedDI;
int tCheckID;
int tIncorrectDI;
int tIncorrectGold;
int tOverrapedID;
int tPresentGoldInput;
int tPresentItemInputID;
int tempsaveditemcount;
unsigned char chNetData[1500];  /* placeholder type */
int iNetDataLen;  /* placeholder type */
int TouchScreen_scaleY;  /* placeholder type */
int TouchScreen_scaleX;  /* placeholder type */
int itemp1;  /* placeholder type */
int itemp2;  /* placeholder type */
int itemp3;  /* placeholder type */
int nOrientFlag;  /* placeholder type */
unsigned char itemp10[10];  /* placeholder type */
unsigned char M_Clip[56];  /* placeholder type */
unsigned char E_Clip1[140];  /* placeholder type */
int E_Clip2[15];  /* placeholder type */
