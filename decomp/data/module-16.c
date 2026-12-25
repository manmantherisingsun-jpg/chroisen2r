/* TouchNpcMenu). */
#include "../include/runtime-globals.h"
#include "../include/sub-quest.h"
#include "../include/world-globals.h"
#include "../include/world-state.h"


long long NODialTime;
struct SubQuest NPCSubQuest[8];
int NPCSubQuestcount;
unsigned char rouletteForce[4];  /* header byte view, alignment from the header */
unsigned char rouletteVel[4];  /* header byte view, alignment from the header */
unsigned char roulettedist[4];  /* header byte view, alignment from the header */
unsigned char strenthentag[4];  /* header byte view, alignment from the header */
