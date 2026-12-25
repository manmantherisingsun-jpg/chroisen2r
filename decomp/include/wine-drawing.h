#ifndef MATCHING_WINE_DRAWING_H
#define MATCHING_WINE_DRAWING_H

#include "frame-buffer.h"
#include "image.h"

/* Line drawing clamps the full signed alpha argument before blending. */
extern void WINE_DrawLine(int x, int y, int endX, int endY,
                          int color, int alpha, ScreenImage *screen);

/* Blitter declarations follow the registered definitions. */
typedef unsigned char BlendTable[32][32];

extern void WINE_DrawImageFastest(Image24 *image, int x, int y, int flip, ScreenImage *screen);

extern void WINE_DrawImageOuter(Image24 *image, int x, int y, int width, int height, int srcX, int srcY,
                         char flip, unsigned key, unsigned color, ScreenImage *screen);

extern void WINE_DrawImageFaster(Image24 *image, int x, int y, int width, int height, int srcX, int srcY,
                          int flip, unsigned key, ScreenImage *screen);

extern void WINE_DrawImageFaster_Buf4(unsigned *source, int x, int y, int width, int height, int srcX, int srcY,
                               int flip, int imageWidth, int alpha, ScreenImage *screen);

extern void WINE_DrawImageTest(unsigned short *source, int x, int y, int width, int height,
                        int srcX, int srcY, int imageWidth, unsigned imageHeight,
                        int flip, unsigned alpha, int level, unsigned key,
                        ScreenImage *screen);

extern void WINE_DrawAlphaOBJ(Image24 *image, int x, int y, int flip, ScreenImage *screen);

extern void WINE_DrawImageEffect(Image24 *image, int x, int y, int width, int height, int srcX, int srcY,
                          int flip, void *tableData, int level, int effect, unsigned key,
                          ScreenImage *screen);

extern void WINE_DrawImageEffect_refrection(Image24 *image, int x, int y, int width, int height, int srcX,
                                     int srcY, int flip, unsigned char *table, int level, int unk_11,
                                     unsigned key, int unk_13, int unk_14, ScreenImage *screen);

extern void WINE_DrawImageEffect_indexed(IndexedImage *image, int frame, int x, int y, int width, int height,
                                  int srcX, int srcY, int flip, void *tableData, int level,
                                  int effect, unsigned key, ScreenImage *screen);

extern void WINE_DrawImageEffectScale(Image24 *image, int x, int y, int flip, int skipZero,
                               unsigned char *table, int level, int effect, unsigned key,
                               ScreenImage *screen);

extern void WINE_DrawImageColor(Image24 *image, int x, int y, int width, int height, int srcX, int srcY,
                         int flip, unsigned alpha, int redLevel, int greenLevel, int blueLevel,
                         int effect, unsigned key, ScreenImage *screen);

extern void WINE_DrawImageColor_indexed(IndexedImage *image, int frame, int x, int y, int width, int height, int srcX, int srcY,
                         int flip, unsigned alpha, int redLevel, int greenLevel, int blueLevel,
                         int effect, unsigned key, ScreenImage *screen);

extern void WINE_DrawImage(Image24 *image, int x, int y, int width, int height, int srcX, int srcY,
                         int flip, unsigned alpha, int level, unsigned key, ScreenImage *screen);

extern void WINE_DrawImageGray(unsigned short *source, int imageWidth, int unk_3, int x, int y, int width,
                        int height, unsigned short srcX, unsigned short srcY, Byte transform,
                        Byte level, unsigned key, int screenWidth, int screenHeight,
                        unsigned short *dest);

extern void WINE_DrawImageFade(unsigned short *source, int imageWidth, int unk_3, int x, int y, int width,
                        int height, unsigned short srcX, unsigned short srcY, Byte transform,
                        Byte *table, Byte red, Byte green, Byte blue, int fadeStart, int fadeEnd,
                        Byte color, unsigned key, int screenWidth, int screenHeight,
                        unsigned short *dest);

extern void WINE_DrawImagePTC(unsigned short *source, int width, int height, int x, int y, Byte *table,
                       Byte red, Byte green, Byte blue, Byte color, unsigned key, int stride,
                       int screenHeight, unsigned short *destination);

extern void WINE_DrawImageFastestScale(Image24 *image, int x, int y, int unused, int scale, ScreenImage *screen);

extern void WINE_DrawImageFasterScale2x(Image24 *image, int x, int y, int width, int height, int unk_6, int unk_7,
                                 unsigned key, ScreenImage *screen);

extern void WINE_DrawImageColor_indexedScale2x(IndexedImage *image, int frame, int x, int y, int width, int height, int srcX, int srcY,
                         int flip, unsigned alpha, int redLevel, int greenLevel, int blueLevel,
                         int effect, unsigned key, ScreenImage *screen);

extern void WINE_DrawImageEffect_indexedScale2x(IndexedImage *image, int frame, int x, int y, int width, int height,
                                         int srcX, int srcY, int flip, unsigned char *table, int level,
                                         int effect, unsigned key, ScreenImage *screen);

extern void WINE_DrawImage24Effect(Image24 *image, int x, int y, int width, int height, int srcX, int srcY,
                            int flip, int level, unsigned char *table, ScreenImage *screen);

extern void WINE_DrawImage24Fastest(Image24 *image, int x, int y, ScreenImage *screen);

extern void WINE_DrawImage24(Image24 *image, int x, int y, int width, int height, int srcX, int srcY, int flip,
                      unsigned key, ScreenImage *screen);

extern void WINE_DrawImage8Mask24(Image24 *image, Image24 *mask, int x, int y,
                         int width, int height, int srcX, int srcY,
                         unsigned char flip, unsigned key, ScreenImage *screen);

extern void WINE_DrawImage24test(Image24 *image, int x, int y, int width, int height, int srcX, int srcY, unsigned char flip,
                      unsigned key, ScreenImage *screen);

extern void WINE_DrawImage24alpha(Image24 *image, int x, int y, int width, int height, int srcX, int srcY,
                           int flip, int level, int alpha, ScreenImage *screen);

extern void WINE_DrawImage24coloralpha(Image24 *image, int x, int y, int width, int height, int srcX, int srcY,
                                int flip, int effect, int level, int alpha, ScreenImage *screen);

extern void WINE_DrawImage24Fastest_interp(Image24 *image, int x, int y, int width, int height,
                                    ScreenImage *screen);

extern void WINE_DrawImageFaster_interp(unsigned short *source,int iw,int ih,int x,int y,int width,int height,int unused,int unused2,ScreenImage *screen);

extern void WINE_DrawImageFaster_Indexed_interp(IndexedPixelsImage *image, int x, int y, int width, int height, int unused,
                                         unsigned transparent, int sw, int sh, unsigned short *dest);

extern void WINE_DrawAlphaMap(Image24 *map, int x, int y, int width, int height, int srcX, int srcY, int flip,
                       ScreenImage *screen);

extern void WINE_DrawAlphaMapR(Image24 *map, int x, int y, int width, int height, int srcX, int srcY, int flip,
                       ScreenImage *screen);

extern void WINE_DrawAlphaMap_interp(const Image24 *image,int x,int y,int width,int height,ScreenImage *screen);

extern void WINE_DrawImageVector(Image24 *image, int x, int y, int angle, int rotation,
                         int unused, int distance, int pitch, int unused2,
                         unsigned short *dest);

/* Screen primitives defined in original object 25. */
extern void WINE_DrawHorLine(int x, int y, int width, unsigned color, int alpha, ScreenImage *screen);

extern void WINE_DrawRect(int x, int y, int w, int h, unsigned short color, unsigned char mode, void *dst);

extern void WINE_DrawRectFix(int x, int y, int w, int h, int color, int mode, void *dst);

extern void WINE_DrawRectRaised(int x, int y, int width, int height, unsigned short color,
                         unsigned char shift, unsigned char alpha, ScreenImage *screen);

extern void WINE_DrawRectDowned(int x, int y, int width, int height,
                         unsigned short color, unsigned char shift,
                         unsigned char alpha, void *screen);

extern void WINE_FillRect(int x, int y, int width, int height, unsigned color,
                   int alpha, ScreenImage *screen);

extern void WINE_FillRectRaised(int x, int y, int width, int height, unsigned short fill, unsigned char edge,
                         unsigned char ink, ScreenImage *screen);

extern void WINE_FillRectDowned(int x, int y, int width, int height, unsigned short fill, unsigned char edge,
                         unsigned char ink, ScreenImage *screen);

extern void WINE_DrawBlurRect(short x,short y,short w,short h,ScreenImage *screen);

extern void WINE_FillRectWaterUI(int x, int y, int width, int height, unsigned char red, unsigned char green,
                          unsigned char blue, unsigned char alpha, int screenWidth, int screenHeight,
                          unsigned short *pixels);

extern void WINE_DrawRound(int x, int y, int radius, int color, ScreenImage *screen);

extern void WINE_FillRound(int x, int y, int radius, unsigned short color, int alpha, ScreenImage *screen);

#endif
