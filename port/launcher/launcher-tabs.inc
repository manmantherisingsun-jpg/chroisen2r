/* Saves, Mods and News. The file operations live in port/app. */
#include "app.h"

extern const char *const appNews; /* app-cli.c: the News text (changelog.inc) */
int port_mods_is_supported(const char *id) __attribute__((weak));

static int appDeleteAsk = -1; /* slot whose Delete waits for confirmation */
static char appZip[4096];     /* a save ZIP picked for import (checked, waiting for confirmation) */
static AppArchiveSummary appZipSummary;
static int appZipDialog; /* the file dialog was opened for a save ZIP, not an APK */
static AppMod appMods[APP_MAX_MODS];
static int appNMods = -1;
static char appImports[4][4096]; /* save ZIPs in <data>/imports */
static int appNImports;

static int app_ui_running(void) { return game != NULL || profileLock < 0; }

static void load_mods(void) {
    if (appNMods < 0)
        appNMods = app_mods_load(app_mods_dir(self), dataDir, port_mods_is_supported, appMods, APP_MAX_MODS);
}

static void app_scan_imports(void) {
    char dir[4200];
    DIR *d;
    struct dirent *e;
    appNImports = 0;
    snprintf(dir, sizeof dir, "%s/imports", dataDir);
    if (!(d = opendir(dir))) return;
    while ((e = readdir(d)) && appNImports < 4) {
        size_t len = strlen(e->d_name);
        if (len > 4 && !strcasecmp(e->d_name + len - 4, ".zip"))
            snprintf(appImports[appNImports++], sizeof appImports[0], "%s/%s", dir, e->d_name);
    }
    closedir(d);
}

/* LoadData reads these fields before the variable-length sections. Use the
   game's class names and leave unfamiliar slots alone. */
static const char *character(int slot, long bytes, long long when) {
    static const char *const classes[][12] = {
        {"Slasher", "Templer", "Fighter", "Magician"},
        {"Warrior", "Berserker", "Crasher", "Silver Knight", "Shadow Knight", "Soul Slayer", "Rogue", "Grappler",
         "Shooter", "Wizard", "Summoner", "Heretic"},
        {"Demolition", "Blood Emperor", "Apocalypse", "Silver Wing", "Undertaker", "Necro Slayer", "Assassin", "Quaker",
         "Shooting Star", "Sage", "Overlord", "Hell Bringer"}};
    static struct {
        long long when;
        long bytes;
        Uint64 refresh;
        char name[48];
    } cache[6];
    Uint64 now = SDL_GetTicks();
    if (cache[slot].when == when && cache[slot].bytes == bytes && now < cache[slot].refresh) return cache[slot].name;
    cache[slot].when = when;
    cache[slot].bytes = bytes;
    cache[slot].refresh = now + 1000;
    cache[slot].name[0] = 0;
    char path[4096];
    unsigned char header[17];
    snprintf(path, sizeof path, "%s/saves/save%d.dat", dataDir, slot);
    FILE *f = fopen(path, "rb");
    if (!f) return "";
    size_t n = fread(header, 1, sizeof header, f);
    fclose(f);
    if (n != sizeof header || bytes < 244) return "";
    Uint32 length;
    memcpy(&length, header, 4);
    int job = header[12], rank = header[14], level = header[15] + header[16] * 256;
    if (SDL_Swap32LE(length) != (Uint32)bytes || job >= 12 || rank > 2 || !level || level > 32767) return "";
    snprintf(cache[slot].name, sizeof cache[slot].name, "Lv %d %s", level, classes[rank][rank ? job : job / 3]);
    return cache[slot].name;
}

static void mod_summary(char *summary, size_t size) {
    int enabled = 0, total = 0;
    load_mods();
    for (int i = 0; i < appNMods; ++i) {
        if (appMods[i].network || !appMods[i].supported) continue;
        ++total;
        enabled += !!appMods[i].enabled;
    }
    snprintf(summary, size, "%d of %d available mods enabled", enabled, total);
}

/* The file dialog / script `choose` answer, when it was asked for a save ZIP. 1 when taken. */
static int app_ui_take_path(const char *path) {
    char msg[1200];
    if (!appZipDialog) return 0;
    appZipDialog = 0;
    if (!path[0]) return 1;
    if (app_inspect_saves(path, &appZipSummary, msg, sizeof msg)) snprintf(appZip, sizeof appZip, "%s", path);
    else appZip[0] = 0;
    snprintf(notice, sizeof notice, "%s", msg);
    printf("launcher: save zip %s: %s\n", path, msg);
    fflush(stdout);
    return 1;
}

static void app_note(int ok, const char *msg) {
    snprintf(notice, sizeof notice, "%s", msg);
    printf("launcher: %s: %s\n", ok ? "ok" : "error", msg);
    fflush(stdout);
}

static void app_screen_saves(void) {
    char text[4600], label[64], msg[1600], path[4300];
    int s, i, running = app_ui_running();

    notice_line();
    if (running) paragraph("Close the game or the other launcher to edit saves.", DIM);
    if (nOldSaves > 0) {
        section("Saves from an earlier Chroisen2R (0.1.x)");
        paragraph(
            "Copy them into this game's saves folder once: saves, game settings, mods.dat and mod files. Each copy is "
            "verified by SHA-256 and the old folder is not changed. Your current saves here are backed up first.",
            DIM);
        for (i = 0; i < nOldSaves; i++) {
            mu_Rect pathBox = mu_rect(0, 0, contentW, 0);
            int lines = wrap(&fontSmall, oldSaves[i], pathBox, TEXT, 0);
            wrap(&fontSmall, oldSaves[i], row(lines), TEXT, 1);
            snprintf(label, sizeof label, i ? "Copy these saves (%d)" : "Copy these saves", i + 1);
            actions(1, 300);
            if (!running && profileLock >= 0 && button(label)) {
                int ok = app_migrate(dataDir, oldSaves[i], msg, sizeof msg);
                app_note(ok, msg);
                if (ok) nOldSaves = 0, appNMods = -1, launcher_load(dataDir, &settings);
            }
        }
        actions(1, 300);
        if (!running && button("Don't copy, don't ask again")) {
            int ok = app_migrate_skip(dataDir, msg, sizeof msg);
            app_note(ok, msg);
            if (ok) nOldSaves = 0;
        }
    }
    mu_Rect slots = row(50);
    label_at(&fontSection, "Character slots", slots.x, slots.y + 25, LIGHT);
    mu_Rect folder = mu_rect(slots.x + slots.w - 196, slots.y + 4, 196, 42);
    snprintf(path, sizeof path, "%s/saves", dataDir);
    if (action(folder, "Open saves folder", 0, IC_FOLDER)) open_folder(path);
    int showPath = mu_mouse_over(ctx, folder) || keyboard == ctx->last_id;
    long long latest = 0;
    int last = -1, used = 0;
    long bytes[6];
    long long mtime[6];
    int present[6];
    for (s = 0; s < 6; ++s) {
        present[s] = app_slot_info(dataDir, s, &bytes[s], &mtime[s]);
        if (!present[s]) continue;
        if (last < 0 || latest < mtime[s]) last = s, latest = mtime[s];
        ++used;
    }
    if (used) snprintf(text, sizeof text, "%d of 6 used   ·   Latest: slot %d", used, last + 1);
    else snprintf(text, sizeof text, "0 of 6 used");
    label_at(&fontSmall, text, slots.x + 228, slots.y + 25, DIM);
    divider(slots);
    if (showPath) paragraph(path, GOOD);
    for (s = 0; s < 6; ++s) {
        mu_Rect r = row(36);
        int mid = r.y + 18, end = r.x + r.w;
        divider(r);
        icon(s == last ? IC_GEM : IC_SAVE, r.x + 8, mid, 20, present[s] ? TEXT : DIM);
        snprintf(text, sizeof text, "Slot %d: %s", s + 1, present[s] ? "saved" : "empty");
        label_at(&fontBody, text, r.x + 40, mid, present[s] ? TEXT : DIM);
        if (!present[s]) continue;
        const char *name = character(s, bytes[s], mtime[s]);
        if (*name) label_at(&fontStrong, name, r.x + 155, mid, TEXT);

        if (appDeleteAsk == s && !running) {
            snprintf(label, sizeof label, "Yes, delete slot %d", s + 1);
            if (action(mu_rect(end - 256, r.y, 152, 36), label, 1, 0)) {
                int ok = app_delete_slot(dataDir, s, msg, sizeof msg);
                app_note(ok, msg);
                appDeleteAsk = -1;
            }
            if (action(mu_rect(end - 96, r.y, 96, 36), "Keep it", 0, 0)) appDeleteAsk = -1;
        } else {
            time_t t = (time_t)mtime[s];
            struct tm tm;
            char when[48] = "";
            if (localtime_r(&t, &tm)) strftime(when, sizeof when, "%b %d, %Y  %H:%M", &tm);
            label_at(&fontSmall, when, end - 312, mid, DIM);
            snprintf(label, sizeof label, "Delete slot %d", s + 1);
            if (!running && action(mu_rect(end - 128, r.y, 128, 36), label, 0, 0)) appDeleteAsk = s;
        }
    }
    if (appDeleteAsk >= 0)
        paragraph("Deleting a slot backs up all saves first. You can restore the backup in Settings.", GOOD);
    mu_Rect transfer = row(44);
    label_at(&fontSection, "Transfer saves", transfer.x, transfer.y + 24, LIGHT);
    label_at(&fontSmall, "ZIPs work with Android and earlier PC releases.", transfer.x + 196, transfer.y + 24, DIM);
    actions(3, 216);
    if (button("Export saves")) {
        int ok = app_export_saves(dataDir, app_version(), path, sizeof path, msg, sizeof msg);
        app_note(ok, msg);
    }
    if (!running && button("Import save ZIP...")) {
        static const SDL_DialogFileFilter filter[] = {{"Save archive (*.zip)", "zip"}};
        appZipDialog = 1;
        if (!script) SDL_ShowOpenFileDialog(dialog_done, NULL, window, filter, 1, NULL, false);
    } else if (running) mu_label(ctx, "");
    if (button("Open exports folder")) {
        snprintf(path, sizeof path, "%s/exports", dataDir);
        open_folder(path);
    }
    for (i = 0; i < appNImports && !running; i++) {
        snprintf(text, sizeof text, "In imports/: %s", strrchr(appImports[i], '/') + 1);
        paragraph(text, DIM);
        actions(1, 216);
        snprintf(label, sizeof label, "Check import %d", i + 1);
        if (button(label)) appZipDialog = 1, app_ui_take_path(appImports[i]);
    }
    if (appZip[0] && !running) {
        snprintf(text, sizeof text,
                 "Import %s? Matching files in saves/ are replaced; files the archive lacks are kept. "
                 "The current saves are backed up first.",
                 appZip);
        paragraph(text, TEXT);
        actions(2, 176);
        if (button("Yes, import")) {
            int ok = app_import_saves(dataDir, appZip, appZipSummary.sha256, msg, sizeof msg);
            app_note(ok, msg), appZip[0] = 0, appNMods = -1;
        }
        if (button("Cancel import")) appZip[0] = 0, notice[0] = 0;
    }
    section("Support");
    paragraph("A crash report collects the newest game logs, launcher settings and your save files into one ZIP in "
              "exports/. Send it with your report.",
              DIM);
    actions(1, 216);
    if (button("Export crash report")) {
        int ok = app_crash_report(dataDir, app_version(), path, sizeof path, msg, sizeof msg);
        app_note(ok, msg);
    }
}

static int mod_setting(AppModSetting *st, int enabled) {
    char label[128];
    const char *name = st->label[0] ? st->label : st->name;
    int value = st->value;
    mu_Rect r = row(48);
    r.x += 24;
    r.w -= 24;
    mu_draw_rect(ctx, r, SURFACE);
    mu_push_id(ctx, st->name, (int)strlen(st->name));
    if (st->type == 0) {
        snprintf(label, sizeof label, "%s: %s", name, value ? "on" : "off");
        label_at(&fontBody, name, r.x + 16, r.y + 24, TEXT);
        if (toggle(mu_rect(r.x + r.w - 328, r.y + 4, 320, 40), name, label, value, enabled)) value = !value;
    } else if (st->type == 1) {
        label_at(&fontBody, name, r.x + 16, r.y + 24, TEXT);
        value = slide(mu_rect(r.x + 224, r.y + 6, r.w - 248, 36), name, value, st->min, st->max, st->step, enabled);
    } else {
        const char *options[8];
        for (int i = 0; i < st->nchoices; ++i) options[i] = st->choices[i];
        value = choices(r, name, options, st->nchoices, value, enabled);
    }
    if (st->description[0]) {
        mu_Rect desc = mu_rect(r.x + 16, 0, r.w - 32, 0);
        desc.y = row(wrap(&fontSmall, st->description, desc, DIM, 0) + 4).y;
        wrap(&fontSmall, st->description, desc, DIM, 1);
    }
    mu_pop_id(ctx);
    if (st->value == value) return 0;
    st->value = value;
    st->stored = 1;
    return 1;
}

static void app_screen_mods(void) {
    char msg[1200], label[128];
    int changed = 0, running = app_ui_running();
    notice_line();
    mu_Rect title = row(64);
    mod_summary(label, sizeof label);
    label_at(&fontStrong, label, title.x, title.y + 40, GOOD);
    if (action(mu_rect(title.x + title.w - 104, title.y + 20, 104, 40), "Reload", 0, 0)) {
        appNMods = -1;
        load_mods();
    }
    if (appNMods <= 0) {
        paragraph("No mods found (mods/builtin).", DIM);
        return;
    }
    if (!running && action(mu_rect(title.x + title.w - 256, title.y + 20, 144, 40), "All mods off", 0, 0)) {
        app_mods_all_off(appMods, appNMods);
        changed = 1;
    }
    paragraph(running ? "Close the game or the other launcher to edit mods."
                      : "Changes save automatically and take effect the next time you play.",
              DIM);
    for (int i = 0; i < appNMods; i++) {
        AppMod *m = &appMods[i];
        if (m->network) continue;
        mu_push_id(ctx, m->id, (int)strlen(m->id));
        snprintf(label, sizeof label, "Turn %s %s", m->enabled ? "off" : "on", m->name);
        int width = mu_max(160, text_width_n(&fontSmall, label, -1) + 88);
        mu_Rect desc = mu_rect(margin, 0, contentW - width - 24, 0);
        int h = wrap(&fontSmall, m->description, desc, DIM, 0);
        mu_Rect r = row(mu_max(h + 48, 68) + (m->supported ? 0 : 24));
        desc.y = r.y + 38;
        divider(r);
        label_at(&fontStrong, m->name, r.x, r.y + 24, TEXT);
        wrap(&fontSmall, m->description, desc, DIM, 1);
        if (!m->supported) label_at(&fontSmall, "Not available in this version yet", r.x, r.y + r.h - 20, BAD);
        mu_Rect box = mu_rect(r.x + r.w - width, r.y + r.h / 2 - 20, width, 40);
        if (toggle(box, m->id, label, m->enabled, !running)) {
            m->enabled = !m->enabled;
            m->stored = changed = 1;
        }
        for (int s = 0; s < m->nsettings && m->enabled; ++s) changed |= mod_setting(&m->settings[s], !running);
        mu_pop_id(ctx);
    }
    if (changed) {
        int ok = app_mods_save(dataDir, appMods, appNMods, msg, sizeof msg);
        if (!ok) app_note(ok, msg);
        else printf("launcher: %s\n", msg), fflush(stdout);
    }
}

static void app_screen_news(void) {
    for (const char *p = appNews; *p;) {
        char item[2048];
        size_t len = strcspn(p, "\n");
        snprintf(item, sizeof item, "%.*s", (int)len, p);
        p += len;
        if (*p) p++;
        if (!strncmp(item, "## ", 3)) {
            mu_Rect r = row(54);
            label_at(&fontAction, item + 3, r.x, r.y + 24, TEXT);
            divider(r);
        } else if (*item) {
            const char *text = !strncmp(item, "- ", 2) ? item + 2 : item;
            mu_Rect body = mu_rect(margin + 24, 0, contentW - 32, 0);
            mu_Rect r = row(wrap(&fontSmall, text, body, GOOD, 0) + 4);
            body.y = r.y + 2;
            icon(IC_GEM, r.x + 1, r.y + 14, 12, TEXT);
            wrap(&fontSmall, text, body, GOOD, 1);
        } else row(8);
    }
}

static void app_ui_screen(void) {
    if (screen == SCREEN_SAVES) app_screen_saves();
    else if (screen == SCREEN_MODS) app_screen_mods();
    else app_screen_news();
}

/* Logs: after a run that stopped with an error, the crash-report export sits next to the log (0.1.33 Saves &
   Support had it on the title; the launcher shows it where a stopped run lands). */
static void app_ui_logs(mu_Rect title) {
    char msg[1600], path[4300];

    if (action(mu_rect(title.x + title.w - 192, title.y + 20, 192, 40), "Export crash report", 0, 0)) {
        int ok = app_crash_report(dataDir, app_version(), path, sizeof path, msg, sizeof msg);
        app_note(ok, msg);
    }
    if (lastExit > 0) paragraph("Export a crash report to include recent logs, settings and saves.", DIM);
}
