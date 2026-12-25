/* LoadTitle 0x29ce0. LoadMainUI is the original. */

extern void PackedImageLoad(unsigned char *image, char *path, int limit);
extern void LoadMainUI(void);
extern unsigned char I_Title[];
extern unsigned char I_Title24[];

/* LoadTitle 0x29ce0, 56 bytes */
void LoadTitle(void) {
    PackedImageLoad(I_Title, "image/title.dat", 0x12);
    PackedImageLoad(I_Title24, "image/title24.dat", 6);
    LoadMainUI();
}
