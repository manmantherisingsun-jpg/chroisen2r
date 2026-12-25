/* LoadStrenthenImage 0x29c74. Own unit so the caller in
   LoadMainUI stays an external branch to the original. */

extern void PackedImageLoad(unsigned char *image, char *path, int limit);
extern unsigned char I_Strenthen24[];
extern unsigned char I_Strenthen[];

/* LoadStrenthenImage 0x29c74, 52 bytes */
void LoadStrenthenImage(void) {
    PackedImageLoad(I_Strenthen24, "image/itemup24.dat", 5);
    PackedImageLoad(I_Strenthen, "image/itemup.dat", 5);
}
