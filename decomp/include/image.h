#ifndef MATCHING_IMAGE_H
#define MATCHING_IMAGE_H

typedef struct Image24 {
    unsigned short *pixels;
    union {
        unsigned short *palette;
        void *allocation;
        int size;
        unsigned unk_4;
    };
    union {
        short width;
        unsigned short unsignedWidth;
    };
    union {
        short height;
        unsigned short unsignedHeight;
    };
    union {
        unsigned unk_c;
        int flags;
    };
} Image24;

#ifndef C2R_PORT
_Static_assert(sizeof(Image24) == 16, "image record stride");
_Static_assert(__builtin_offsetof(Image24, width) == 8, "image width");
_Static_assert(__builtin_offsetof(Image24, height) == 10, "image height");
_Static_assert(__builtin_offsetof(Image24, unk_c) == 12, "image trailing word");
#endif

typedef struct PartImage {
    unsigned char *palette;
    void *frames;
    short *widths;
    short *heights;
    unsigned partCount;
    unsigned unk_14;
} PartImage;

#ifndef C2R_PORT
_Static_assert(sizeof(PartImage) == 24, "part image stride");
_Static_assert(__builtin_offsetof(PartImage, widths) == 8, "part width table");
_Static_assert(__builtin_offsetof(PartImage, heights) == 12, "part height table");
#endif

/* Animation strip of palettised frames: one palette, a pixel pointer and a row width per frame. Layout from retail
   (palette at 0, frame table at 4, width table at 8); further members unknown. Drawn by the WINE_*_indexed blitters. */
typedef struct IndexedImage {
    unsigned short *palette;
    unsigned char **frames;
    short *widths;
} IndexedImage;

/* A palettised image with an alpha plane: width * height palette indices, followed by width * height alpha bytes.
   The size fields are signed, as in Image24. Drawn by WINE_DrawImage24Fastest and its _interp sibling. */
typedef struct AlphaImage {
    unsigned char *pixels;
    unsigned short *palette;
    short width;
    short height;
} AlphaImage;

#ifndef C2R_PORT
_Static_assert(__builtin_offsetof(IndexedImage, widths) == 8, "indexed image width table");
_Static_assert(sizeof(AlphaImage) == 12, "alpha image descriptor");
#endif

extern PartImage I_Parts[120];
extern Image24 I_Default24[100];
extern Image24 I_MainUI24[];
extern Image24 I_MapUI24[];
extern Image24 I_Chroshop24[];
extern Image24 I_SelectedIcon[9];
extern Image24 I_Option24[];

extern Image24 I_Default[54];
extern Image24 I_BUFF[6];

/* Contiguous indexed pixels used by WINE_DrawImageFaster_Indexed_interp. */
typedef struct {
    unsigned short *palette;
    unsigned char unk_4;
    unsigned char unk_5;
    unsigned char unk_6;
    unsigned char unk_7;
    unsigned char *pixels;
    short width;
    short height;
}
 IndexedPixelsImage;

#endif
