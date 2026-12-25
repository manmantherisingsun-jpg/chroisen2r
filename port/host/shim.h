/* port shim, force-included into every matched unit and host file (host code, not recovered).
   Keeps the NDK jni.h usable on the host and names the ARM EHABI type the data files mention. */
#ifndef C2R_PORT_SHIM_H
#define C2R_PORT_SHIM_H
#if !defined(__arm__)
/* NDK sys/cdefs.h marks float JNI APIs with pcs("aapcs"); host jni.h users need it empty. */
#define __NDK_FPABI__
/* GCC's ARM EHABI unwind.h type, named by include/unwind-registers.h (data files only). */
typedef unsigned int _uw;
#endif
#endif
