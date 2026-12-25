#ifndef C2R_GAME_FILES_H
#define C2R_GAME_FILES_H
#include <stddef.h>
#include <stdint.h>
#define GAME_PATH 4096
extern const char *getDocumentFolder(void);
int port_game_enabled(const char *id);
int game_file_path(char *path, const char *format, unsigned slot);
int game_mod_directory(const char *id);
int game_publish(const char *path, const void *data, size_t bytes, int create);
int game_checkpoint(void);
int port_game_merchant_input(int event, int x, int y, uint64_t now);
#endif
