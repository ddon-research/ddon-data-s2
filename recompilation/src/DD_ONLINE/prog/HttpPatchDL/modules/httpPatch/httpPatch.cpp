// Reconstructed from the game's DWARF debug information.
#include <new>
#include "httpPatch.h"
#include "../../../../../MT/MtAllocator.h"
#include "../../../../../MT/MtCollisionUtil.h"
#include "../../../../../MT/MtMemory.h"
#include "../../../../../MT/MtMemoryAllocator.h"
#include "../../../../../MT/MtString.h"
#include "httpPatchTypes.h"
#include "../network/networkHttpDownloadManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void httpdl_appFree(void* adrs, MtMemoryAllocator::AllocatorType aType);
using u32 = unsigned int;
void* httpdl_appAlloc(u32 size, MtMemoryAllocator::AllocatorType aType);

__attribute__((weak)) void* httpdl_appAlloc(u32 size, MtMemoryAllocator::AllocatorType aType) {
    DDON_STUB("httpdl_appAlloc")
    return nullptr;
}

__attribute__((weak)) void httpdl_appFree(void* adrs, MtMemoryAllocator::AllocatorType aType) {
    DDON_STUB("httpdl_appFree")
    /* stub */
}

