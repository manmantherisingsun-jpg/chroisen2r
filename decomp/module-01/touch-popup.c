#include "../include/popup.h"



extern int GetTouchArea(int x, int y),GetPopup(void);
extern void KeyPopup(int);
extern void TouchMainQuestPop(int);
extern void TouchSubQuestPop(int);
extern void TouchSubQuestCoplete(int);
extern void TouchShortCut(int);
extern void TouchFusion(int);
extern void TouchFusion2(int);
extern void TouchPopupSelectCount(int);
extern void TouchNewSubQuestPopup(int);
extern void TouchGraperSet(int);
extern void TouchBossAlert(int);
extern void TouchMoveDungeon(int);
extern void TouchUpgradeItem(int);
extern void TouchUpgradeItem2(int);
extern void TouchPreFixReset(int);
extern void TouchCellAuctionSetGold(int);
extern void TouchUseBag(int);
extern void TouchQuestPrizeItem(int);
extern void TouchQuestPrizeSelectItem(int);
extern void TouchQuestPrizeAllItem(int);
extern void TouchQuestPrizeStatPotint(int);
extern void TouchQuestPrizeSkillPotint(int);
extern void TouchSelectChangeJob(int);
extern void TouchREBIRTH(int);
extern void TouchSelectChangeJobTemp(int);
extern void TouchSMSRequestion(int);
extern void TouchSendItem(int);
extern void TouchSendGold(int);
extern void TouchTitleNameDetail();
extern void TouchDungeonInPopup(int);
extern void TouchDungeonRecord(int);
extern void TouchDungeonInfo(int);
extern void TouchEnemyTownClear(int);
extern void TouchChroItemBuy(int);
extern void TouchChroItemGet(int);
extern void TouchExtreamModeCall1(int);
extern void TouchExtreamModeCall2(int);
extern void TouchExtreamSkillSelect1(int);
extern void TouchExtreamSkillSelect2(int);
extern void TouchAlzzaPopup(int);
/* TouchPopup 0x28d74, 548 bytes */
void TouchPopup(int x, int y) {
int touchArea=GetTouchArea(x, y);
unsigned char *readyFrame=&PopupReadyFrame[0]; unsigned short *popupFrame=&PopupFrame.value;
if(*readyFrame<=*popupFrame) { int popup=GetPopup();
    switch(popup) {
    case 0x78:
      TouchMainQuestPop(touchArea);
      break;
    case 0x79:
      TouchSubQuestPop(touchArea);
      break;
    case 0x7a:
      TouchSubQuestCoplete(touchArea);
      break;
    case 0x82:
    case 0x83:
    case 0x84:
      TouchPopupSelectCount(touchArea);
      break;
    case 0x85:
      TouchNewSubQuestPopup(touchArea);
      break;
    case 0x7c:
      TouchFusion(touchArea);
      break;
    case 0x7d:
      TouchFusion2(touchArea);
      break;
    case 0x86:
      TouchGraperSet(touchArea);
      break;
    case 0x7b:
      TouchShortCut(touchArea);
      break;
    case 0x9b:
      TouchUseBag(touchArea);
      break;
    case 0x9f:
      TouchQuestPrizeItem(touchArea);
      break;
    case 0xa0:
    case 0xa1:
      TouchQuestPrizeSelectItem(touchArea);
      break;
    case 0xa2:
    case 0xa3:
      TouchQuestPrizeAllItem(touchArea);
      break;
    case 0xa4:
      TouchQuestPrizeStatPotint(touchArea);
      break;
    case 0xa5:
      TouchQuestPrizeSkillPotint(touchArea);
      break;
    case 0xa8:
      TouchREBIRTH(touchArea);
      break;
    case 0xb4:
      TouchTitleNameDetail();
      break;
    case 0xc9:
      TouchDungeonInPopup(touchArea);
      break;
    case 0xd2:
      TouchEnemyTownClear(touchArea);
      break;
    case 0xab:
      TouchSMSRequestion(touchArea);
      break;
    case 0xac:
      TouchSendItem(touchArea);
      break;
    case 0xad:
      TouchSendGold(touchArea);
      break;
    case 0xa6:
      TouchSelectChangeJob(touchArea);
      break;
    case 0xa9:
      TouchSelectChangeJobTemp(touchArea);
      break;
    case 0xdc:
      TouchChroItemBuy(touchArea);
      break;
    case 0xdd:
      TouchChroItemGet(touchArea);
      break;
    case 0xcb:
      TouchDungeonRecord(touchArea);
      break;
    case 0xcc:
      TouchDungeonInfo(touchArea);
      break;
    case 0x8c:
      TouchBossAlert(touchArea);
      break;
    case 0x8d:
      TouchMoveDungeon(touchArea);
      break;
    case 0x8e:
      TouchUpgradeItem(touchArea);
      break;
    case 0x8f:
      TouchUpgradeItem2(touchArea);
      break;
    case 0x90:
      TouchPreFixReset(touchArea);
      break;
    case 0x91:
      TouchCellAuctionSetGold(touchArea);
      break;
    case 0xe6:
      TouchExtreamModeCall1(touchArea);
      break;
    case 0xe7:
      TouchExtreamModeCall2(touchArea);
      break;
    case 0xe8:
      TouchExtreamSkillSelect1(touchArea);
      break;
    case 0xe9:
      TouchExtreamSkillSelect2(touchArea);
      break;
    case 0xf1:
      TouchAlzzaPopup(touchArea);
      break;
    case 0xaa:
    case 0xde:
      break;
    case 0xfa:
      if (touchArea == 1) {
        PopupState.values[1] =
             PopupState.values[1] ^ 1;
        break;
      }
    default:
      PopupState.values[0] = touchArea;
      KeyPopup(0xfffffffb);
    }
}
}
