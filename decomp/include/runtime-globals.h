#ifndef MATCHING_RUNTIME_GLOBALS_H
#define MATCHING_RUNTIME_GLOBALS_H

#include "file.h"

extern char HairStylePath[];
extern char SaveName[];
extern int HShift;
extern int InverseState[];
extern int KeyProcControl[3];
extern int NextStateVal[5];
extern int SaveSlot;
extern int g_pClip;
extern int globalbold;
extern int touchSx;
extern int touchSy;
extern int touchTx;
extern int touchTy;
extern long long NODialTime;
extern long long Next_Seed;
extern short I_EffectHit[30];
extern unsigned char *SaveBlocks;
extern FileAllocation ffdata; /* 12 B in retail; MakeSaveData passes it to Alloc */
extern unsigned char EnemyKindData[];
extern unsigned char InGmaeBlackOut;
extern unsigned char InGmaeWhiteOut;
extern unsigned char g_pClip_state;
extern unsigned char idata[];
extern unsigned char imgtype[];
extern unsigned char rawcount[];
extern unsigned long long LoadTime[];

extern unsigned char EffectPerfor;
extern unsigned char FM_getItem[];
extern unsigned char GXGtag;
extern unsigned char GameTipFrame[] __attribute__((aligned(4)));
extern unsigned char NonVibe;
extern long long RunCheckTime2;
extern unsigned char ScreenSizeType;
extern unsigned char ShortCutState[10];
extern unsigned char TEMPint[] __attribute__((aligned(4)));
extern unsigned char VolumeOnOff;
extern unsigned char WCDMA;
extern unsigned char debugmode;
extern unsigned char freememory[] __attribute__((aligned(4)));
extern unsigned char iFileDebug[] __attribute__((aligned(4)));
extern unsigned char strenthentag[] __attribute__((aligned(4)));
extern unsigned char totalmemory[] __attribute__((aligned(4)));
extern long long ttm[5];

#endif
