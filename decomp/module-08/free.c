#include "../include/file-state.h"
extern void MC_knlFree(void *block);

struct Mem {
    void *user;
    void *block;
    int size;
};
/* Free 0x44e98, 44 bytes */
void Free(struct Mem *block) {
    if (block->block) {
        MC_knlFree(block->block);
        UsedMemory -= block->size;
        block->block = 0;
        block->size = 0;
        block->user = 0;
    }
}
