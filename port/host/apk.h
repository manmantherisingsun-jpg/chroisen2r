/* read entries straight from the user's APK (zip, stored or deflated). Host code. */
#ifndef C2R_PORT_APK_H
#define C2R_PORT_APK_H
#include <stddef.h>
#include <stdint.h>
int apk_open(const char *path);
/* Uncompressed size of an entry, or -1 when absent. */
long apk_size(const char *name);
/* Entry bytes (malloc'd, NUL-terminated past size); NULL when absent or unreadable. */
unsigned char *apk_read(const char *name, long *size);
/* apk_close forgets the open zip or folder (apk_open calls it first). For a zip,
   apk_count is the number of central-directory entries and apk_entry(i) returns entry i in name order with its
   uncompressed size, CRC-32 and general-purpose flags (bit 0: encrypted); a folder lists nothing. */
void apk_close(void);
size_t apk_count(void);
const char *apk_entry(size_t index, uint32_t *size, uint32_t *crc, unsigned *flags);
#endif
