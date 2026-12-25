/* Project art and OFL type, embedded into the program. C2R_LAUNCHER_DIR is their folder relative to the
   compiler's working directory; a build that compiles from another folder overrides it. */
#ifndef C2R_LAUNCHER_DIR
#define C2R_LAUNCHER_DIR "port/launcher/"
#endif
#if defined(__APPLE__)
#define ART_SECTION ".const\n"
#define ART_PREFIX "_"
#elif defined(_WIN32)
#define ART_SECTION ".section .rdata,\"dr\"\n"
#define ART_PREFIX ""
#else
#define ART_SECTION ".section .rodata\n"
#define ART_PREFIX ""
#endif
#define EMBED(name, file)                                                                                              \
    __asm__(ART_SECTION ".balign 16\n.globl " ART_PREFIX #name "\n" ART_PREFIX #name ":\n"                             \
                        ".incbin \"" C2R_LAUNCHER_DIR file "\"\n.globl " ART_PREFIX #name "End\n" ART_PREFIX #name     \
                        "End:\n.byte 0\n.text\n");                                                                     \
    extern const unsigned char name[], name##End[]
EMBED(c2rBold, "fonts/NotoSans-Bold.ttf");
EMBED(c2rDisplay, "fonts/CinzelDecorative-Regular.ttf");
EMBED(c2rPortrait, "chroisen2r.png");
EMBED(c2rVeil, "veil.png");
EMBED(c2rRegalia, "regalia.png");
EMBED(c2rIcons, "icons.png");

/* Same order as third_party/phosphor/icons.svg. */
enum {
    IC_PLAY = MU_ICON_MAX,
    IC_SAVE,
    IC_MOD,
    IC_NEWS,
    IC_SETTINGS,
    IC_LOG,
    IC_FOLDER,
    IC_ARROW,
    IC_CHECK,
    IC_DISPLAY,
    IC_FULL,
    IC_RESTORE,
    IC_START,
    IC_SOUND,
    IC_PLATE,
    IC_CRIMSON,
    IC_LIGHT,
    IC_CREST,
    IC_POINT,
    IC_FRAME,
    IC_BUTTON,
    IC_CUT,
    IC_GEM
};
static SDL_Texture *sheet, *art, *veil, *regalia;
static int viewW, viewH;
static float density;

/* Snap shared edges once. Fractional 9-grid tiles leave seams on the software renderer. */
static SDL_FRect pixels(mu_Rect r) {
    float x = SDL_roundf(r.x * density), y = SDL_roundf(r.y * density);
    return (SDL_FRect){x, y, SDL_roundf((r.x + r.w) * density) - x, SDL_roundf((r.y + r.h) * density) - y};
}

static SDL_Rect clip_pixels(mu_Rect r) {
    SDL_FRect p = pixels(r);
    return (SDL_Rect){(int)p.x, (int)p.y, (int)p.w, (int)p.h};
}

static SDL_Texture *finish_texture(SDL_Renderer *ren, SDL_Surface *s) {
    if (!s) return NULL;
    SDL_Texture *t = SDL_CreateTextureFromSurface(ren, s);
    SDL_DestroySurface(s);
    if (t) {
        SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
        SDL_SetTextureScaleMode(t, SDL_SCALEMODE_LINEAR);
    }
    return t;
}

static SDL_Texture *png_texture(SDL_Renderer *ren, const unsigned char *data, const unsigned char *end) {
    SDL_IOStream *io = SDL_IOFromConstMem(data, (size_t)(end - data));
    return finish_texture(ren, SDL_LoadPNG_IO(io, true));
}

/* Feather the illustration into the night sky once at load time. At the height
   of the wordmark leave the trailing R bright all the way to the right edge. */
static SDL_Texture *portrait_texture(SDL_Renderer *ren) {
    SDL_IOStream *io = SDL_IOFromConstMem(c2rPortrait, (size_t)(c2rPortraitEnd - c2rPortrait));
    SDL_Surface *raw = SDL_LoadPNG_IO(io, true);
    if (!raw) return NULL;
    SDL_Surface *s = SDL_ConvertSurface(raw, SDL_PIXELFORMAT_RGBA32);
    SDL_DestroySurface(raw);
    if (!s) return NULL;
    for (int y = 0; y < s->h; ++y) {
        float v = (float)y / s->h;
        float edge = .26f - .24f * mu_clamp((v - .69f) * 10, 0, 1);
        float vertical = mu_min(v * 18, (1 - v) * 13);
        edge += .19f * mu_clamp((v - .89f) * 15, 0, 1);
        for (int x = 0; x < s->w; ++x) {
            float u = (float)x / s->w;
            float a = mu_min(vertical, mu_min(u * 55, (1 - u) / edge));
            /* The source icon has rounded black corners. Feather inside the arc. */
            float dx = mu_max(0, SDL_fabsf(u - .5f) - .35f);
            float dy = mu_max(0, SDL_fabsf(v - .5f) - .35f);
            if (dx && dy) a = mu_min(a, (.15f - SDL_sqrtf(dx * dx + dy * dy)) * 23);
            a = mu_clamp(a, 0, 1);
            ((Uint8 *)s->pixels)[y * s->pitch + x * 4 + 3] = (Uint8)(255 * a * a * (3 - 2 * a));
        }
    }
    return finish_texture(ren, s);
}

static void backdrop(SDL_Renderer *ren, int panelLeft) {
    int side = mu_min(viewH * 104 / 100, viewW * 74 / 100);
    int left = mu_max(-side / 80, (viewW - viewH * 18 / 10) / 2);
    /* On narrower windows keep the face clear of the open panel. */
    if (panelLeft) left = mu_min(left, panelLeft - side * 40 / 100);
    int right = mu_min(viewW, (viewW + viewH * 18 / 10) / 2);
    SDL_FRect field = pixels(mu_rect(right - viewH, 0, viewH, viewH));
    SDL_FRect portrait = pixels(mu_rect(left, (viewH - side) / 2, side, side));
    if (left > 0) {
        SDL_FRect extension = pixels(mu_rect(0, 0, viewH, viewH));
        SDL_RenderTextureRotated(ren, veil, NULL, &extension, 0, NULL, SDL_FLIP_HORIZONTAL);
    }
    SDL_RenderTexture(ren, veil, NULL, &field);
    SDL_RenderTexture(ren, art, NULL, &portrait);
}

static int load_art(SDL_Renderer *ren) {
    art = portrait_texture(ren);
    veil = png_texture(ren, c2rVeil, c2rVeilEnd);
    regalia = png_texture(ren, c2rRegalia, c2rRegaliaEnd);
    sheet = png_texture(ren, c2rIcons, c2rIconsEnd);
    return art && veil && regalia && sheet;
}

static void paint_icon(SDL_Renderer *ren, const mu_IconCommand *cmd) {
    int id = cmd->id;
    SDL_FRect dst = pixels(cmd->rect);
    mu_Color c = cmd->color;
    SDL_Texture *t = id >= IC_PLATE ? regalia : sheet;
    SDL_FRect src = {64 * (id - IC_PLAY), 0, 64, 64};
    SDL_SetTextureColorMod(t, c.r, c.g, c.b);
    SDL_SetTextureAlphaMod(t, c.a);
    if (id >= IC_FRAME) {
        src = (SDL_FRect){(id - IC_FRAME) * 300, 1200, 240, 240};
        if (id != IC_GEM) {
            float border = id == IC_FRAME ? 108 : 48;
            float scale = id == IC_FRAME ? density / 3 : mu_min(density / 6, mu_min(dst.h, dst.w) / 96);
            SDL_RenderTexture9Grid(ren, t, &src, border, border, border, border, scale, &dst);
            return;
        }
    } else if (id >= IC_PLATE) src = (SDL_FRect){0, (id - IC_PLATE) * 240, 1200, 240};
    SDL_RenderTexture(ren, t, &src, &dst);
}
