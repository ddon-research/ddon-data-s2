// The host stand-in for the PS4 SDK's `<_kernel.h>`: only
// what the units call, spelled as the SDK does (C linkage). The
// definitions are the host's. `SceKernelUseconds` is the
// SDK's `_types.h` alias: the imports name it from the SDK's header, and the
// reconstruction does not. `SceKernelTimespec` and `SceKernelClockid` are its
// `_types.h` aliases too, of `<time.h>`'s types, as the SDK's are
// (MtNetTime::updateTime). `sceKernelGetProcessTime` has no definition, so a
// program's link traps it by name. The calls of `<sys/dmem.h>`, which the SDK's
// header includes, and `sceKernelMunmap` (MtMemory::memAlloc and memFree) have
// none either.
#pragma once

#include <sys/types.h>
#include <time.h>

#include <cstddef>
#include <cstdint>

typedef unsigned int SceKernelUseconds;
typedef struct timespec SceKernelTimespec;
typedef clockid_t SceKernelClockid;
typedef struct {
    void* start;
    void* end;
    off_t offset;
    int protection;
    int memoryType;
    unsigned isFlexibleMemory : 1;
    unsigned isDirectMemory : 1;
    unsigned isStack : 1;
    char name[32];
} SceKernelVirtualQueryInfo;

// What the units name of `<sys/dmem.h>`: the memory types, the protections and
// the mapping flag, with the SDK's values.
typedef enum {
    SCE_KERNEL_WB_ONION = 0,
    SCE_KERNEL_WC_GARLIC = 3,
} SceKernelMemoryType;
#define SCE_KERNEL_PROT_CPU_READ 0x01
#define SCE_KERNEL_PROT_CPU_WRITE 0x02
#define SCE_KERNEL_PROT_GPU_READ 0x10
#define SCE_KERNEL_PROT_GPU_WRITE 0x20
#define SCE_KERNEL_MAP_FIXED 0x0010

extern "C" {
uint64_t sceKernelGetTscFrequency(void);
uint64_t sceKernelReadTsc(void);
uint64_t sceKernelGetProcessTime(void);
int sceKernelUsleep(SceKernelUseconds microseconds);
int sceKernelClockGettime(SceKernelClockid clockId, SceKernelTimespec* tp);
int32_t sceKernelVirtualQuery(const void* addr, int flags, SceKernelVirtualQueryInfo* info,
                              size_t infoSize);
size_t sceKernelGetDirectMemorySize();
int32_t sceKernelAllocateDirectMemory(off_t searchStart, off_t searchEnd, size_t len,
                                      size_t alignment, int memoryType, off_t* physAddrOut);
int32_t sceKernelReleaseDirectMemory(off_t start, size_t len);
int32_t sceKernelMapDirectMemory(void** addr, size_t len, int prot, int flags,
                                 off_t directMemoryStart, size_t maxPageSize);
int sceKernelReserveVirtualRange(void** addr, size_t len, int flags, size_t alignment);
int sceKernelMunmap(void* addr, size_t len);
}
