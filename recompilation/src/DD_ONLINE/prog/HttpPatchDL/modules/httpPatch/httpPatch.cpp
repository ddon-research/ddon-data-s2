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

void* httpdl_appAlloc(u32 size, MtMemoryAllocator::AllocatorType aType) {
    void* adrs = MtMemory::getAllocator(aType)->memAlloc(size, 16);
    return adrs;
}

void httpdl_appFree(void* adrs, MtMemoryAllocator::AllocatorType aType) {
    if (adrs != nullptr) {
        MtMemory::getAllocator(aType)->memFree(adrs);
    }
}

