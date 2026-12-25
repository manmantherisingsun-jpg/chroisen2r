#include "../include/world-map.h"
#include "../include/port-integer.h"
/* LoadMapUI (0x66160), called when entering a map. */
#include <stddef.h>
typedef struct {
    unsigned pixels;
    void *extra;
    short width;
    short height;
    void *allocation;
} Image;
typedef struct {
    unsigned char unknown_0000[32];
    Image buffer;
} MapUI;

extern unsigned I_MapUI24[];
extern unsigned I_MapUI[];

extern void PackedImageLoad(void *, const char *, int);
extern int GetScreenSizeX(void), GetScreenSizeY(void), __aeabi_idiv(int, int);
extern void *MC_knlAlloc(unsigned);
extern unsigned getDPtr();
extern int WINE_FillRect(int, int, int, int, int, int, void *);
_Static_assert(offsetof(MapUI, buffer) == 32, "map UI buffer offset");
#ifndef C2R_PORT
_Static_assert(offsetof(WorldMapRecord, scale) == 56, "map UI scale offset");
#endif
#ifdef C2R_PORT
/* Image24's layout (include/image.h is not included: this unit declares the image banks as words). */
typedef struct {
    void *pixels;
    void *palette;
    short width;
    short height;
    unsigned unk_c;
} MapImage;
/* LP64 port: the same steps on the render buffer I_MapUI[2] as an Image24 (ScreenImage has the same layout).
   Retail parks the buffer's allocation handle in the image's last word (unk_c), which cannot hold a 64-bit
   pointer; getDPtr is the identity, so the pixel pointer is also the handle ImageFree releases. */
void LoadMapUI(void) {
    MapImage *buffer = (MapImage *)I_MapUI + 2;
    WorldMapRecord *view = &WMap;
    int width;
    int height;
    unsigned scale;
    PackedImageLoad(I_MapUI24, "image/map24.dat", 8);
    PackedImageLoad(I_MapUI, "image/map.dat", 3);
    view->scale = 2;
    width = (GetScreenSizeX() * 2) / view->cellWidth + 3;
    scale = view->scale;
    height = (int)(scale * GetScreenSizeY()) / view->cellHeight;
    buffer->pixels = MC_knlAlloc(width * (height + 1) * 2);
    buffer->unk_c = (uintptr_t)buffer->pixels; /* the retail handle word (truncated on LP64; not read back) */
    scale = view->scale;
    buffer->width = (int)(scale * GetScreenSizeX()) / view->cellWidth + 3;
    scale = view->scale;
    buffer->height = (int)(scale * GetScreenSizeY()) / view->cellHeight + 1;
    WINE_FillRect(0, 0, buffer->width, buffer->height, 0xfbd7, 255, buffer);
}
#else
/* LoadMapUI 0x66160, 200 bytes */
void LoadMapUI(void) {
    MapUI *ui = (MapUI *)(unsigned)I_MapUI;
    WorldMapRecord *view = &WMap;
    int width;
    int height;
    unsigned scale;
    PackedImageLoad(I_MapUI24, "image/map24.dat", 8);
    PackedImageLoad(ui, "image/map.dat", 3);
    view->scale = 2;
    width = (GetScreenSizeX() * 2) / view->cellWidth + 3;
    scale = view->scale;
    height = (int)(scale * GetScreenSizeY()) / view->cellHeight;
    ui->buffer.allocation = MC_knlAlloc(width * (height + 1) * 2);
    *(unsigned *)((unsigned)ui + 32) = getDPtr(ui->buffer.allocation);
    scale = view->scale;
    ui->buffer.width = (int)(scale * GetScreenSizeX()) / view->cellWidth + 3;
    scale = view->scale;
    ui->buffer.height = (int)(scale * GetScreenSizeY()) / view->cellHeight + 1;
    WINE_FillRect(0, 0, ui->buffer.width, ui->buffer.height, 0xfbd7, 255, &ui->buffer);
}
#endif
