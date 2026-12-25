/* port/host/shim.h names GCC's ARM EHABI `_uw` only off ARM (GCC's unwind.h has it on ARM). The
   NDK clang targeting armeabi-v7a has neither, and include/unwind-registers.h (data files only) needs it.
   Host code, force-included after shim.h for armeabi-v7a matched units. */
#if defined(__arm__) && !defined(C2R_ANDROID_ARM_SHIM_H)
#define C2R_ANDROID_ARM_SHIM_H
typedef unsigned int _uw;
#endif
