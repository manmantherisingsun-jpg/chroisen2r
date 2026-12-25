/* SHA-256 for the launcher's APK check and the save archives. Host code. */
#ifndef C2R_LAUNCHER_SHA256_H
#define C2R_LAUNCHER_SHA256_H
#include <stddef.h>
#include <stdint.h>
typedef struct { uint32_t state[8]; uint64_t length; uint8_t block[64]; size_t used; } Sha256;
void sha256_init(Sha256 *sha);
void sha256_update(Sha256 *sha, const void *data, size_t size);
/* Writes 64 lowercase hex digits and a NUL. */
void sha256_hex_final(Sha256 *sha, char out[65]);
void sha256_hex(const void *data, size_t size, char out[65]);
#endif
