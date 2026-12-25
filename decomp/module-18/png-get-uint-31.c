/* Callers of leaves defined in decomp/module-16/png-destroy-struct.c. Separate unit so the
   calls relocate against the original symbols. */

extern unsigned png_get_uint_32(unsigned char *);
extern void png_free(void *, void *);
extern void ClosePopup(void);
extern void CheckQuest(void);
extern void png_read_data(void *, void *, int);
extern void png_calculate_crc(void *, void *, unsigned);

/* png_get_uint_31 0x7d0e0, 10 bytes */
unsigned png_get_uint_31(void *png, unsigned char *buffer) {
    (void)png;
    return png_get_uint_32(buffer);
}

/* png_zfree 0x7cfea, 8 bytes */
void png_zfree(void *png, void *ptr) { png_free(png, ptr); }

/* KeySubQuestPop 0x7fa28, 16 bytes */
void KeySubQuestPop(int key) {
    if (key == -5) {
        ClosePopup();
        CheckQuest();
    }
}

/* png_crc_read 0x7d136, 28 bytes */
void png_crc_read(void *png, void *buffer, unsigned length) {
    if (png) {
        png_read_data(png, buffer, (int)length);
        png_calculate_crc(png, buffer, length);
    }
}
