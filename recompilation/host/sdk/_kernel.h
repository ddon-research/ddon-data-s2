// The host stand-in for the PS4 SDK's `<_kernel.h>`: only
// what the units call, spelled as the SDK does (C linkage). The
// definitions are the runtime's (`runtime.cpp`). `SceKernelUseconds` is the
// SDK's `_types.h` alias: the imports name it from the SDK's header, and the
// bundle does not. `SceKernelTimespec` and `SceKernelClockid` are its
// `_types.h` aliases too, of `<time.h>`'s types, as the SDK's are
// (MtNetTime::updateTime).
#pragma once

#include <cstdint>
#include <time.h>

typedef unsigned int SceKernelUseconds;
typedef struct timespec SceKernelTimespec;
typedef clockid_t SceKernelClockid;

extern "C" {
uint64_t sceKernelGetTscFrequency(void);
uint64_t sceKernelReadTsc(void);
int sceKernelUsleep(SceKernelUseconds microseconds);
int sceKernelClockGettime(SceKernelClockid clockId, SceKernelTimespec* tp);
}
