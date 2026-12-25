/* Original WINE_DIV_I (0x195e4), WINE_MOD (0x195f6),
   getChiper (0x1e9b8), WINE_COS (0x8fe3c), WINE_TAN (0x8fe48),
   WINE_DIV_I_ (0x8ff34), WINE_POWER (0x8ff46). */
extern int WINE_SIN(int angle);
/* WINE_DIV_I 0x195e4, 18 bytes */
int WINE_DIV_I(int a, int b) { return b ? a / b : 1; }
/* WINE_MOD 0x195f6, 18 bytes */
int WINE_MOD(int a, int b) { return b ? a % b : 0; }
/* getChiper 0x1e9b8, 22 bytes */
int getChiper(int value) {
    int count = 0;
    while (value != 0) { value /= 10; count++; }
    return count;
}
