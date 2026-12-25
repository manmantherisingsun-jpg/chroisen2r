/* a small ZIP reader and writer for save archives and crash reports (zlib raw deflate). Host code.
   The reader takes sizes and offsets from the central directory (Java's ZipOutputStream writes data descriptors),
   refuses encrypted, folder, symlink, duplicate and oversized entries, and checks every CRC-32. */
#ifndef C2R_PORT_APP_ZIP_H
#define C2R_PORT_APP_ZIP_H
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

typedef struct {
    char name[128];
    uint8_t *data;
    size_t size;
} AppZipEntry;

/* Reads every entry of a ZIP into memory. At most maxEntries entries, each at most entryLimit bytes, all together
   at most totalLimit. Returns the entry count (>= 0) or -1 with msg. Free with app_zip_free. */
int app_zip_read(const char *path, AppZipEntry *entries, int maxEntries, size_t entryLimit, size_t totalLimit,
                 char sha256[65], char *msg, size_t size);
void app_zip_free(AppZipEntry *entries, int count);

typedef struct {
    FILE *file;
    uint32_t offset;
    int count, failed;
    uint16_t time, date;
    struct {
        char name[160];
        uint32_t crc, csize, usize, offset;
    } entries[160];
} AppZipWriter;
/* Opens path for writing (it must not exist yet). 1 on success. */
int app_zip_begin(AppZipWriter *zip, const char *path);
/* Adds one deflated entry. */
void app_zip_add(AppZipWriter *zip, const char *name, const void *data, size_t size);
/* Writes the central directory and closes the file. 1 when every step succeeded. */
int app_zip_end(AppZipWriter *zip);

/* Whole-file helpers. */
uint8_t *app_read_file(const char *path, size_t limit, size_t *size);
/* Writes through <path>.app-tmp and a rename. 1 on success. */
int app_write_file(const char *path, const void *data, size_t size);
#endif
