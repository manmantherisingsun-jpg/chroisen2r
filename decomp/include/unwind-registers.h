#ifndef MATCHING_UNWIND_REGISTERS_H
#define MATCHING_UNWIND_REGISTERS_H

#include <unwind.h>

/* Core-register prefix used by the ARM EABI unwinder's private register set. */
struct UnwindRegisterSet {
    _uw unk_0;
    _uw core[16];
};

_Static_assert(__builtin_offsetof(struct UnwindRegisterSet, core) == 4,
               "unwind core-register prefix");

#endif
