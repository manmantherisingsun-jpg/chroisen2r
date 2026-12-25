/* ZIP reader/writer for the app shell (see app-zip.h). Host code. */
#include "app-zip.h"
#include "sha256.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <zlib.h>

static uint16_t rd16(const uint8_t *p) { return (uint16_t)(p[0] | p[1] << 8); }
static uint32_t rd32(const uint8_t *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }
static void wr16(uint8_t *p, unsigned v) { p[0] = (uint8_t)v, p[1] = (uint8_t)(v >> 8); }
static void wr32(uint8_t *p, uint32_t v) { p[0] = (uint8_t)v, p[1] = (uint8_t)(v >> 8), p[2] = (uint8_t)(v >> 16), p[3] = (uint8_t)(v >> 24); }

uint8_t *app_read_file(const char *path, size_t limit, size_t *size) {
    FILE *f = fopen(path, "rb");
    uint8_t *data;
    long n;
    if (!f) return NULL;
    if (fseek(f, 0, SEEK_END) || (n = ftell(f)) < 0 || (size_t)n > limit || fseek(f, 0, SEEK_SET)) return fclose(f), NULL;
    data = malloc((size_t)n + 1);
    if (data && fread(data, 1, (size_t)n, f) != (size_t)n) free(data), data = NULL;
    fclose(f);
    if (data) data[n] = 0, *size = (size_t)n;
    return data;
}

int app_write_file(const char *path, const void *data, size_t size) {
    char tmp[4200];
    FILE *f;
    int ok;
    snprintf(tmp, sizeof tmp, "%s.app-tmp", path);
    if (!(f = fopen(tmp, "wb"))) return 0;
    ok = fwrite(data, 1, size, f) == size;
    ok = !fflush(f) && ok;
#ifndef _WIN32
    ok = !fsync(fileno(f)) && ok;
#endif
    ok = !fclose(f) && ok;
    if (!ok || rename(tmp, path)) return unlink(tmp), 0;
    return 1;
}

static int fail(char *msg, size_t size, const char *text) {
    if (msg && size) snprintf(msg, size, "%s", text);
    return -1;
}

int app_zip_read(const char *path, AppZipEntry *entries, int maxEntries, size_t entryLimit, size_t totalLimit,
                 char sha256[65], char *msg, size_t size) {
    size_t fileSize, total = 0, eocd, at;
    uint8_t *zip = app_read_file(path, totalLimit + 1024 * 1024, &fileSize);
    int count = 0, n, i;
    if (!zip) return fail(msg, size, "Cannot read the file (missing or too large).");
    sha256_hex(zip, fileSize, sha256); /* hash the very bytes we inspect and restore */
    for (eocd = fileSize >= 22 ? fileSize - 22 : 0;; eocd--) {
        if (fileSize >= 22 && rd32(zip + eocd) == 0x06054b50) break;
        if (!eocd || fileSize - eocd > 22 + 65535) return free(zip), fail(msg, size, "Not a ZIP file.");
    }
    n = rd16(zip + eocd + 10);
    at = rd32(zip + eocd + 16);
    if (rd16(zip + eocd + 4) || rd16(zip + eocd + 8) != n || at > eocd) return free(zip), fail(msg, size, "Unsupported ZIP (split or damaged).");
    if (n > maxEntries) return free(zip), fail(msg, size, "The ZIP has too many entries.");
    for (i = 0; i < n; i++) {
        const uint8_t *c, *local;
        uint16_t flags, method, nameLen, extraLen, commentLen;
        uint32_t crc, csize, usize, offset, attrs;
        size_t dataAt;
        AppZipEntry *e = &entries[count];
        if (at + 46 > eocd) goto damaged;
        c = zip + at;
        if (rd32(c) != 0x02014b50) goto damaged;
        flags = rd16(c + 8), method = rd16(c + 10), crc = rd32(c + 16), csize = rd32(c + 20), usize = rd32(c + 24);
        nameLen = rd16(c + 28), extraLen = rd16(c + 30), commentLen = rd16(c + 32), attrs = rd32(c + 38), offset = rd32(c + 42);
        if (at + 46 + nameLen > eocd || !nameLen || nameLen >= sizeof e->name) goto damaged;
        memcpy(e->name, c + 46, nameLen), e->name[nameLen] = 0;
        at += 46u + nameLen + extraLen + commentLen;
        if (flags & 1) { app_zip_free(entries, count), free(zip); return fail(msg, size, "Encrypted ZIP entries are not accepted."); }
        if (strchr(e->name, '/') || strchr(e->name, '\\') || memchr(c + 46, 0, nameLen) || (rd16(c + 4) >> 8 == 3 && ((attrs >> 16) & 0170000) == 0120000)) {
            snprintf(msg, size, "Unexpected entry \"%s\" (folders and links are not accepted).", e->name);
            app_zip_free(entries, count), free(zip);
            return -1;
        }
        for (int j = 0; j < count; j++)
            if (!strcmp(entries[j].name, e->name)) { app_zip_free(entries, count), free(zip); return fail(msg, size, "Duplicate ZIP entry."); }
        if (usize > entryLimit || (total += usize) > totalLimit) { app_zip_free(entries, count), free(zip); return fail(msg, size, "A file in the ZIP is too large."); }
        if (offset > fileSize || fileSize - offset < 30 || rd32(zip + offset) != 0x04034b50) goto damaged;
        local = zip + offset;
        dataAt = (size_t)offset + 30 + rd16(local + 26) + rd16(local + 28);
        if (dataAt > fileSize || csize > fileSize - dataAt) goto damaged;
        e->data = malloc(usize + 1u), e->size = usize;
        if (!e->data) goto damaged;
        if (method == 0 && csize == usize) memcpy(e->data, zip + dataAt, usize);
        else if (method == 8) {
            z_stream z;
            int r;
            memset(&z, 0, sizeof z);
            if (inflateInit2(&z, -15) != Z_OK) { free(e->data); goto damaged; }
            z.next_in = zip + dataAt, z.avail_in = csize, z.next_out = e->data, z.avail_out = usize;
            r = inflate(&z, Z_FINISH);
            inflateEnd(&z);
            if (r != Z_STREAM_END || z.total_out != usize) { free(e->data); goto damaged; }
        } else { free(e->data); app_zip_free(entries, count), free(zip); return fail(msg, size, "Unsupported ZIP compression."); }
        e->data[usize] = 0;
        if ((uint32_t)crc32(0, e->data, usize) != crc) { free(e->data); goto damaged; }
        count++;
    }
    free(zip);
    return count;
damaged:
    app_zip_free(entries, count), free(zip);
    return fail(msg, size, "The ZIP is damaged.");
}

void app_zip_free(AppZipEntry *entries, int count) {
    for (int i = 0; i < count; i++) free(entries[i].data), entries[i].data = NULL;
}

int app_zip_begin(AppZipWriter *zip, const char *path) {
    time_t now = time(NULL);
    struct tm *t = gmtime(&now);
    memset(zip, 0, sizeof *zip);
    if (!(zip->file = fopen(path, "wbx"))) return 0;
    if (t) {
        zip->time = (uint16_t)(t->tm_hour << 11 | t->tm_min << 5 | t->tm_sec / 2);
        zip->date = (uint16_t)((t->tm_year - 80) << 9 | (t->tm_mon + 1) << 5 | t->tm_mday);
    } else zip->date = 1 << 5 | 1;
    return 1;
}

void app_zip_add(AppZipWriter *zip, const char *name, const void *data, size_t size) {
    uint8_t head[30], *packed;
    size_t nameLen = strlen(name), bound;
    z_stream z;
    if (zip->failed || zip->count >= (int)(sizeof zip->entries / sizeof *zip->entries) || nameLen >= sizeof zip->entries[0].name) {
        zip->failed = 1;
        return;
    }
    bound = deflateBound(NULL, (uLong)size) + 64;
    if (!(packed = malloc(bound))) { zip->failed = 1; return; }
    memset(&z, 0, sizeof z);
    if (deflateInit2(&z, 9, Z_DEFLATED, -15, 8, Z_DEFAULT_STRATEGY) != Z_OK) { free(packed), zip->failed = 1; return; }
    z.next_in = (Bytef *)(uintptr_t)data, z.avail_in = (uInt)size, z.next_out = packed, z.avail_out = (uInt)bound;
    if (deflate(&z, Z_FINISH) != Z_STREAM_END) zip->failed = 1;
    deflateEnd(&z);
    {
        typeof(zip->entries[0]) *e = &zip->entries[zip->count];
        snprintf(e->name, sizeof e->name, "%s", name);
        e->crc = (uint32_t)crc32(0, data, (uInt)size), e->csize = (uint32_t)z.total_out, e->usize = (uint32_t)size;
        e->offset = zip->offset;
        memset(head, 0, sizeof head);
        wr32(head, 0x04034b50), wr16(head + 4, 20), wr16(head + 8, 8), wr16(head + 10, zip->time), wr16(head + 12, zip->date);
        wr32(head + 14, e->crc), wr32(head + 18, e->csize), wr32(head + 22, e->usize), wr16(head + 26, (unsigned)nameLen);
        if (!zip->failed && (fwrite(head, 1, 30, zip->file) != 30 || fwrite(name, 1, nameLen, zip->file) != nameLen ||
                             fwrite(packed, 1, e->csize, zip->file) != e->csize))
            zip->failed = 1;
        zip->offset += 30u + (uint32_t)nameLen + e->csize;
        zip->count++;
    }
    free(packed);
}

int app_zip_end(AppZipWriter *zip) {
    uint8_t c[46], end[22];
    uint32_t start = zip->offset, length = 0;
    int i, ok;
    for (i = 0; i < zip->count && !zip->failed; i++) {
        size_t nameLen = strlen(zip->entries[i].name);
        memset(c, 0, sizeof c);
        wr32(c, 0x02014b50), wr16(c + 4, 20), wr16(c + 6, 20), wr16(c + 10, 8), wr16(c + 12, zip->time), wr16(c + 14, zip->date);
        wr32(c + 16, zip->entries[i].crc), wr32(c + 20, zip->entries[i].csize), wr32(c + 24, zip->entries[i].usize);
        wr16(c + 28, (unsigned)nameLen), wr32(c + 42, zip->entries[i].offset);
        if (fwrite(c, 1, 46, zip->file) != 46 || fwrite(zip->entries[i].name, 1, nameLen, zip->file) != nameLen) zip->failed = 1;
        length += 46u + (uint32_t)nameLen;
    }
    memset(end, 0, sizeof end);
    wr32(end, 0x06054b50), wr16(end + 8, (unsigned)zip->count), wr16(end + 10, (unsigned)zip->count);
    wr32(end + 12, length), wr32(end + 16, start);
    if (!zip->failed && fwrite(end, 1, 22, zip->file) != 22) zip->failed = 1;
    ok = !zip->failed && !fflush(zip->file);
    ok = !fclose(zip->file) && ok;
    zip->file = NULL;
    return ok;
}
