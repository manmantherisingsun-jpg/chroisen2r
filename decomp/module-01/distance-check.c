/* HasControl; DistanceCheck;
   GetCrossDirect. */
extern int GetAIState(int slot), SQR(int value), ROOT(long long value);
/* DistanceCheck 0x16906, 30 bytes */
int DistanceCheck(int x1, int y1, int x2, int y2) { return ROOT(SQR(x1 - x2) + SQR(y1 - y2)); }
