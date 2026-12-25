static const mu_Color TEXT = {246, 243, 243, 255}, DIM = {178, 168, 170, 255}, ACCENT = {214, 44, 62, 255},
                      GOOD = {236, 214, 216, 255}, BAD = {255, 153, 148, 255}, BORDER = {54, 44, 48, 255},
                      SURFACE = {26, 21, 24, 255}, HOVER = {46, 36, 40, 255}, ACTIVE = {78, 24, 33, 255},
                      LIGHT = {255, 128, 140, 255};
static mu_Rect header;
static int panelLeft;
static Uint64 now;
static mu_Container *page;
static int margin, contentW;
typedef struct {
    char label[192], key[192];
    mu_Rect rect;
    mu_Id id;
    int slider, fixed;
} Control;
static Control buttons[512], lastButtons[512];
static int nbuttons, nlastButtons, adjusting;
static mu_Id keyboard, activate;

static mu_Rect inset(mu_Rect r, int d) { return mu_rect(r.x + d, r.y + d, r.w - 2 * d, r.h - 2 * d); }

static mu_Rect row(int height) {
    mu_layout_row(ctx, 1, (int[]){-1}, height);
    mu_Rect r = mu_layout_next(ctx);
    return mu_rect(margin, r.y, contentW, r.h);
}

static void icon(int id, int x, int cy, int size, mu_Color color) {
    mu_draw_icon(ctx, id, mu_rect(x, cy - size / 2, size, size), color);
}

static void cut_box(mu_Rect r, mu_Color color) {
    if (r.w > 0 && r.h > 0) mu_draw_icon(ctx, IC_CUT, r, color);
}

static void divider(mu_Rect r) { mu_draw_rect(ctx, mu_rect(r.x, r.y + r.h, r.w, 1), BORDER); }

static void label_at(Font *font, const char *text, int x, int center, mu_Color color) {
    mu_draw_text(ctx, font, text, -1, mu_vec2(x, center - font->height / 2), color);
}

static void centered(Font *f, const char *s, mu_Rect r, mu_Color color) {
    mu_push_clip_rect(ctx, r);
    label_at(f, s, r.x + (r.w - text_width_n(f, s, -1)) / 2, r.y + r.h / 2, color);
    mu_pop_clip_rect(ctx);
}

/* Wrap long filenames too. Pass draw=0 to measure first. */
static int wrap(Font *font, const char *text, mu_Rect area, mu_Color color, int draw) {
    const char *end = text + strlen(text);
    int y = area.y;
    while (text < end) {
        const char *p = text, *space = NULL;
        int width = 0;
        while (p < end && *p != '\n') {
            const char *prev = p;
            Glyph *g = glyph(font, utf8_next(&p, end));
            if (g) width += g->advance;
            if (*prev == ' ') space = prev;
            if (width > area.w * density && prev > text) {
                p = space && space > text ? space : prev;
                break;
            }
        }
        if (draw) mu_draw_text(ctx, font, text, (int)(p - text), mu_vec2(area.x, y), color);
        y += font->height + 2;
        text = p + (p < end && (*p == ' ' || *p == '\n'));
    }
    return y - area.y;
}

static void paragraph(const char *text, mu_Color color) {
    if (!text[0]) return;
    int h = wrap(&fontBody, text, mu_rect(0, 0, contentW, 0), color, 0);
    wrap(&fontBody, text, row(h), color, 1);
}

static void section(const char *name) {
    mu_Rect r = row(44);
    label_at(&fontSection, name, r.x, r.y + 26, LIGHT);
    divider(r);
}

static int bring_into_view(Control *c) {
    if (!page || c->fixed) return 0;
    int top = page->body.y, bottom = top + page->body.h;
    int delta = c->rect.y < top ? c->rect.y - top : mu_max(c->rect.y + c->rect.h - bottom, 0);
    page->scroll.y = mu_max(0, page->scroll.y + delta);
    return delta != 0;
}

enum { IDLE, HOT, PRESSED, FOCUSED };
static int named_control(const char *key, const char *label, mu_Rect r, int slider, int *state) {
    mu_Id id = mu_get_id(ctx, key, (int)strlen(key));
    mu_update_control(ctx, id, r, 0);
    if (nbuttons < (int)SDL_arraysize(buttons)) {
        Control *c = &buttons[nbuttons++];
        snprintf(c->label, sizeof c->label, "%s", label);
        snprintf(c->key, sizeof c->key, "%s", key);
        c->rect = r;
        c->id = id;
        c->slider = slider;
        c->fixed = mu_get_current_container(ctx) != page;
    }
    *state = keyboard == id ? FOCUSED : ctx->focus == id ? PRESSED : ctx->hover == id ? HOT : IDLE;
    if (*state == FOCUSED && (screen != SCREEN_PLAY || mu_get_current_container(ctx) == page)) {
        cut_box(inset(r, -3), LIGHT);
        cut_box(inset(r, -1), SURFACE);
    }
    return activate == id || (ctx->focus == id && ctx->mouse_pressed == MU_MOUSE_LEFT);
}

static int control(const char *label, mu_Rect r, int slider, int *state) {
    return named_control(label, label, r, slider, state);
}

/* Only one pointer. Keep the previous hover around for the fade out. */
static mu_Color surface(int state, mu_Color base, mu_Color over) {
    static mu_Id hot, last;
    static Uint64 since;
    mu_Id id = ctx->last_id;
    if (state == PRESSED) return BORDER;
    if (state == FOCUSED) return over;
    if ((state == HOT && id != hot) || (state == IDLE && id == hot)) {
        last = hot;
        hot = state == HOT ? id : 0;
        since = now;
    }
    if (id != hot && id != last) return base;
    float f = mu_min(1.f, (now - since) / 120.f);
    if (id == last) f = 1 - f;
    return mu_color(base.r + (over.r - base.r) * f, base.g + (over.g - base.g) * f, base.b + (over.b - base.b) * f,
                    255);
}

static int toggle(mu_Rect r, const char *key, const char *label, int on, int enabled) {
    int state = IDLE;
    int hit = enabled && named_control(key, label, r, 0, &state);
    int y = r.y + r.h / 2;
    const char *caption = state ? label : on ? "ON" : "OFF";
    if (state) cut_box(r, HOVER);
    label_at(&fontSmall, caption, r.x + r.w - 64 - text_width_n(&fontSmall, caption, -1), y, state ? TEXT : DIM);
    cut_box(mu_rect(r.x + r.w - 52, y - 8, 42, 16), on ? ACTIVE : BORDER);
    icon(IC_GEM, r.x + r.w - (on ? 33 : 55), y, 26, on ? TEXT : DIM);
    return hit;
}

static int action(mu_Rect r, const char *title, int selected, int symbol) {
    int state, hit = control(title, r, 0, &state);
    mu_Color fg = selected ? LIGHT : TEXT;
    mu_draw_icon(ctx, IC_BUTTON, r, state || selected ? TEXT : DIM);
    if (state || selected) cut_box(inset(r, 2), surface(state, selected ? ACTIVE : SURFACE, ACTIVE));
    if (symbol == IC_ARROW) {
        label_at(&fontBody, title, r.x + 28, r.y + r.h / 2, fg);
        icon(symbol, r.x + r.w - 34, r.y + r.h / 2, 18, DIM);
    } else if (symbol) {
        int x = r.x + (r.w - text_width_n(&fontSmall, title, -1) - 26) / 2;
        icon(symbol, x, r.y + r.h / 2, 18, DIM);
        label_at(&fontSmall, title, x + 26, r.y + r.h / 2, fg);
    } else centered(&fontSmall, title, r, fg);
    return hit;
}

static int button(const char *title) { return action(mu_layout_next(ctx), title, 0, 0); }

static int primary(mu_Rect r, const char *title, int enabled) {
    int state = IDLE;
    int hit = enabled && control(title, r, 0, &state);
    if (state == PRESSED) r = inset(r, 2);
    mu_Color fill = !enabled ? HOVER : state == PRESSED ? ACTIVE : surface(state, ACCENT, mu_color(236, 70, 88, 255));
    mu_draw_icon(ctx, IC_BUTTON, r, TEXT);
    cut_box(inset(r, 2), fill);
    centered(&fontAction, title, r, enabled ? TEXT : DIM);
    return hit;
}

static int slide(mu_Rect r, const char *name, int value, int lo, int hi, int step, int enabled) {
    int state = IDLE, range = hi - lo, track = r.w - 72;
    char number[32];
    if (enabled && range > 0) {
        control(name, r, 1, &state);
        if (state == PRESSED) {
            int dx = mu_clamp(ctx->mouse_pos.x - r.x - 12, 0, track);
            value = lo + (int)SDL_roundf((float)dx * range / track / step) * step;
        } else if (state == FOCUSED) value += adjusting * step;
        value = mu_clamp(value, lo, hi);
    }
    if (state == FOCUSED) cut_box(r, SURFACE);
    int x = r.x + 12, y = r.y + r.h / 2, fill = range ? track * (value - lo) / range : 0;
    mu_draw_rect(ctx, mu_rect(x, y - 2, track, 4), BORDER);
    mu_draw_rect(ctx, mu_rect(x, y - 2, fill, 4), ACCENT);
    icon(IC_GEM, x + fill - 12, y, 24, state ? TEXT : GOOD);
    snprintf(number, sizeof number, "%d", value);
    label_at(&fontStrong, number, x + track + 20, y, TEXT);
    return value;
}

static void actions(int count, int width) {
    int widths[8];
    for (int i = 0; i < count; ++i) widths[i] = width;
    mu_layout_row(ctx, count, widths, 40);
    mu_Layout *layout = &ctx->layout_stack.items[ctx->layout_stack.idx - 1];
    layout->position.x = margin - page->body.x;
}

static int choices(mu_Rect r, const char *title, const char *const *labels, int count, int value, int enabled) {
    int span = mu_min(496, r.w - 232), width = span / mu_max(1, count);
    label_at(&fontBody, title, r.x + 16, r.y + r.h / 2, TEXT);
    mu_push_id(ctx, title, (int)strlen(title));
    cut_box(mu_rect(r.x + r.w - span, r.y + 4, span, r.h - 8), SURFACE);
    for (int i = 0; i < count; i++) {
        mu_Rect box = mu_rect(r.x + r.w - span + i * width + 3, r.y + 7, width - 6, r.h - 14);
        int state = IDLE;
        if (enabled && control(labels[i], box, 0, &state)) value = i;
        int selected = i == value;
        mu_Color fill = selected ? ACTIVE : SURFACE;
        if (enabled) fill = surface(state, fill, selected ? ACTIVE : HOVER);
        if (selected) mu_draw_icon(ctx, IC_BUTTON, box, LIGHT);
        cut_box(selected ? inset(box, 2) : box, fill);
        centered(&fontSmall, labels[i], box, selected || state ? TEXT : DIM);
    }
    mu_pop_id(ctx);
    return value;
}
