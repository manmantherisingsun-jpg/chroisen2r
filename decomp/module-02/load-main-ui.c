/* LoadMainUI 0x29ca8. LoadStrenthenImage is the original. */

extern void PackedImageLoad(unsigned char *image, char *path, int limit);
extern void LoadStrenthenImage(void);
extern unsigned char I_MainUI[];
extern unsigned char I_MainUI24[];

/* LoadMainUI 0x29ca8, 56 bytes */
void LoadMainUI(void) {
    PackedImageLoad(I_MainUI, "image/mainui.dat", 10);
    PackedImageLoad(I_MainUI24, "image/mainui24.dat", 0x8b);
    LoadStrenthenImage();
}
