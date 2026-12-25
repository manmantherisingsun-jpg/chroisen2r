#include "../include/skill.h"
#include "../include/menu.h"
#include "../include/primitive.h"
#include "../include/player.h"
#include "../include/graphics-globals.h"
#include "../include/description-state.h"

#define SKILL_ROW 12

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetMenuStateDepth(void), GetMenuStateVal(int), GetMenuStateVal2(int);
extern void SetMenuStateVal(int value, int depth), SetMenuStateVal2(int value, int depth);
extern int GetSkillLevel(int group, int index);
extern int getSkillIndexInAll(int id, int unused);
extern void LoadSkillIcon(int group);
extern void CallPopup(int kind, int first, int second);
extern void UpdateCharacterData(void);
extern void setDescript(int kind, unsigned char index, int x, int y, int width, int height,
                        int lineHeight, int a8, int a9, int a10, int *position);

/* KeyMainMenuSkill -- : key handling of the main-menu skill page. */
void KeyMainMenuSkill(int key)

{
  int groups;
  int next;
  int skill;
  int index;
  int level;
  unsigned char base;
  int group;
  int entry;
  int x;
  int y;

  groups = 3;
  if (Xion.record.extreme == 1) {
    groups = 4;
  }
  switch (GetMenuStateDepth()) {
  case 2:
    switch (key) {
    case -0x10:
      LoadSkillIcon(0);
      SetMenuStateVal(-1,1);
      return;
    case -2:
      next = 0;
      if (GetMenuStateVal(2) < groups - 1) {
        next = GetMenuStateVal(2) + 1;
      }
      SetMenuStateVal(next,2);
      if (gSkillCount[GetMenuStateVal(2)] == 0) {
        base = Xion.record.job / 3 * 3;
        group = GetMenuStateVal(2);
        x = GetHScreenSizeX() + m_scale * -0x49;
        y = GetHScreenSizeY() + m_scale * -0x2d;
        setDescript(2,base + group,x,y,
                    m_scale * 0xb4,m_scale * 0xa0,m_scale * 0xf,0,10,0,&MenuState.records[3].selection);
      }
      else {
        LoadSkillIcon(GetMenuStateVal(2));
      }
      return;
    case -1:
      if (GetMenuStateVal(2) <= 0) {
        next = groups - 1;
      }
      else {
        next = GetMenuStateVal(2) - 1;
      }
      SetMenuStateVal(next,2);
      if (gSkillCount[GetMenuStateVal(2)] == 0) {
        base = Xion.record.job / 3 * 3;
        group = GetMenuStateVal(2);
        x = GetHScreenSizeX() + m_scale * -0x49;
        y = GetHScreenSizeY() + m_scale * -0x2d;
        setDescript(2,base + group,x,y,
                    m_scale * 0xb4,m_scale * 0xa0,m_scale * 0xf,0,10,0,&MenuState.records[3].selection);
      }
      else {
        LoadSkillIcon(GetMenuStateVal(2));
      }
      return;
    case -5:
    case -4:
      if (gSkillCount[3] == 0 && GetMenuStateVal(2) == 3) {
        return;
      }
      SetMenuStateVal(0,3);
      if (GetMenuStateVal(2) == 1) {
        if (gSkillCount[GetMenuStateVal(2)] != 0) {
          return;
        }
        base = Xion.record.job / 3 * 3;
        group = GetMenuStateVal(2);
        x = GetHScreenSizeX() + m_scale * -0x49;
        y = GetHScreenSizeY() + m_scale * -0x2d;
        setDescript(4,base + (group - 1) * SKILL_ROW,x,y,
                    m_scale * 0xb4,m_scale * 0xa0,m_scale * 0xf,1,10,0,&MenuState.records[3].selection);
        SetMenuStateVal2(0,3);
      }
      else {
        if (gSkillCount[GetMenuStateVal(2)] != 0) {
          return;
        }
        base = Xion.record.job;
        group = GetMenuStateVal(2);
        x = GetHScreenSizeX() + m_scale * -0x49;
        y = GetHScreenSizeY() + m_scale * -0x2d;
        setDescript(4,base + (group - 1) * SKILL_ROW,x,y,
                    m_scale * 0xb4,m_scale * 0xa0,m_scale * 0xf,1,10,0,&MenuState.records[3].selection);
        SetMenuStateVal2(0,3);
      }
      return;
    }
    return;
  case 3:
    if (gSkillCount[GetMenuStateVal(2)] == 0) {
      switch (key) {
      case -0x10:
        SetMenuStateVal(-1,2);
        base = Xion.record.job / 3 * 3;
        group = GetMenuStateVal(2);
        x = GetHScreenSizeX() + m_scale * -0x49;
        y = GetHScreenSizeY() + m_scale * -0x2d;
        setDescript(2,base + group,x,y,
                    m_scale * 0xb4,m_scale * 0xa0,m_scale * 0xf,0,10,0,&MenuState.records[3].selection);
        return;
      case -4:
        if (GetMenuStateVal(2) != 1) {
          return;
        }
        next = 0;
        if (GetMenuStateVal(3) < 2) {
          next = GetMenuStateVal(3) + 1;
        }
        goto showSkill;
      case -3:
        if (GetMenuStateVal(2) != 1) {
          return;
        }
        if (GetMenuStateVal(3) > 0) {
          next = GetMenuStateVal(3) - 1;
        }
        else {
          next = 2;
        }
      showSkill:
        SetMenuStateVal(next,3);
        base = Xion.record.job / 3 * 3;
        group = GetMenuStateVal(2);
        entry = GetMenuStateVal(3);
        x = GetHScreenSizeX() + m_scale * -0x49;
        y = GetHScreenSizeY() + m_scale * -0x2d;
        setDescript(4,base + (group - 1) * SKILL_ROW + entry,x,y,
                    m_scale * 0xb4,m_scale * 0xa0,m_scale * 0xf,1,10,0,&MenuState.records[3].selection);
        return;
      case -1:
        if (GetMenuStateVal2(3) > 0) {
          next = GetMenuStateVal2(3) - 1;
        }
        else {
          next = 0;
        }
        SetMenuStateVal2(next,3);
        return;
      case -2:
        if (GetMenuStateVal2(3) < Descript.lines - 1) {
          next = GetMenuStateVal2(3) + 1;
        }
        else {
          next = Descript.lines - 1;
        }
        SetMenuStateVal2(next,3);
        return;
      }
      return;
    }
    switch (key) {
    case -0x10:
      SetMenuStateVal(-1,2);
      return;
    case -4:
      next = 0;
      if (GetMenuStateVal(3) + 1 < gSkillCount[GetMenuStateVal(2)]) {
        next = GetMenuStateVal(3) + 1;
      }
      SetMenuStateVal(next,3);
      SetMenuStateVal2(0,3);
      return;
    case -3:
      if (GetMenuStateVal(3) <= 0) {
        next = gSkillCount[GetMenuStateVal(2)] - 1;
      }
      else {
        next = GetMenuStateVal(3) - 1;
      }
      SetMenuStateVal(next,3);
      SetMenuStateVal2(0,3);
      return;
    case -2:
      next = GetMenuStateVal(3) + 5;
      if (next >= gSkillCount[GetMenuStateVal(2)]) {
        next = next % 5;
      }
      SetMenuStateVal(next,3);
      return;
    case -1:
      next = GetMenuStateVal(3) - 5;
      if (next < 0) {
        next = next + 10;
        if (next >= gSkillCount[GetMenuStateVal(2)]) {
          next = next % 5;
        }
      }
      SetMenuStateVal(next,3);
      return;
    case -5:
      index = getSkillIndexInAll(pSkill.groups[GetMenuStateVal(2)][GetMenuStateVal(3)].unk_1a[1],
                                 0);
      level = GetSkillLevel(index >> 16,index & 0xffff);
      if (level >= pSkill.groups[GetMenuStateVal(2)][GetMenuStateVal(3)].unk_1a[2] ||
          GetMenuStateVal(2) == 3) {
        SetMenuStateVal(0,4);
        return;
      }
      CallPopup(0x26,0,0);
      return;
    }
    return;
  case 4:
    switch (key) {
    case -0x10:
      SetMenuStateVal(-1,3);
      return;
    case -4:
    case -3:
      SetMenuStateVal(GetMenuStateVal(4) ^ 1,4);
      return;
    case -5:
      skill = GetMenuStateVal(3);
      if (GetMenuStateVal(4) == 1 &&
          (pSkill.groups[GetMenuStateVal(2)][skill].unk_1a[0] == 2 ||
           pSkill.groups[GetMenuStateVal(2)][skill].unk_1a[0] == 4)) {
        if (GetSkillLevel(GetMenuStateVal(2),skill) == 0) {
          CallPopup(0x25,0,0);
        }
        else {
          CallPopup(0x7b,0,skill + GetMenuStateVal(2) * 0x32);
        }
        SetMenuStateVal(-1,3);
        return;
      }
      if ((GetSkillLevel(GetMenuStateVal(2),skill) == 0 &&
           pSkill.groups[GetMenuStateVal(2)][skill].unk_1a[4] > Xion.record.skillPoints) ||
          (GetSkillLevel(GetMenuStateVal(2),skill) != 0 && Xion.record.skillPoints == 0)) {
        CallPopup(0x19,0,0);
      }
      else {
        if (GetSkillLevel(GetMenuStateVal(2),skill) <
            pSkill.groups[GetMenuStateVal(2)][skill].unk_1a[3] + Xion.record.learnedLevelBonus) {
          pSkill.groups[GetMenuStateVal(2)][skill].level++;
          if (GetSkillLevel(GetMenuStateVal(2),skill) == 0) {
            Xion.record.skillPoints =
                 Xion.record.skillPoints - pSkill.groups[GetMenuStateVal(2)][skill].unk_1a[4];
          }
          else {
            Xion.record.skillPoints = Xion.record.skillPoints - 1;
          }
          SetMenuStateVal(-1,3);
          UpdateCharacterData();
          CallPopup(0x1b,0,0);
        }
        else {
          CallPopup(0x1a,0,0);
        }
      }
      return;
    }
    return;
  }
}
