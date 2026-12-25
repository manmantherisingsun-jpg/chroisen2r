/* Packed-image loaders..0x4f96c. */
extern void PackedImageLoad(void *, const char *, int);
extern unsigned char I_Logo[];
/* LoadLogo (0x29514). */
/* LoadLogo 0x29514, 28 bytes */
void LoadLogo(void) {
    PackedImageLoad(I_Logo, "image/logo.dat", 6);
}
extern unsigned char I_EMO[];
/* LoadEmoticon (0x2986c). */
/* LoadEmoticon 0x2986c, 28 bytes */
void LoadEmoticon(void) {
    PackedImageLoad(I_EMO, "image/emo.dat", 7);
}
extern unsigned char I_TouchUI[];
/* LoadTouchUI (0x29918). */
/* LoadTouchUI 0x29918, 28 bytes */
void LoadTouchUI(void) {
    PackedImageLoad(I_TouchUI, "image/touch.dat", 51);
}
extern unsigned char I_Option24[];
/* LoadOptionImage (0x29dd0). */
/* LoadOptionImage 0x29dd0, 28 bytes */
void LoadOptionImage(void) {
    PackedImageLoad(I_Option24, "image/option24.dat", 15);
}
extern unsigned char I_Map24[];
/* LoadWorldMapImage (0x2a68c). */
/* LoadWorldMapImage 0x2a68c, 28 bytes */
void LoadWorldMapImage(void) {
    PackedImageLoad(I_Map24, "image/map24.dat", 8);
}
extern unsigned char I_EnemyTown24[];
extern unsigned char I_Chroshop24[];
/* LoadImageChroShop (0x4f96c). */
/* LoadImageChroShop 0x4f96c, 28 bytes */
void LoadImageChroShop(void) {
    PackedImageLoad(I_Chroshop24, "image/chroshop.dat", 8);
}
