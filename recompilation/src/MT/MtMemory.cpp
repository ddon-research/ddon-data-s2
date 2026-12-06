// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_fs.h>
#include <_kernel.h>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "MtMemory.h"
#include "MtAllocator.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void MtMemory::terminateAllocator() {
    // Approximate from the ELF
    memset(static_cast<void*>(&MtMemory::mpAllocatorType[1]), 0, 504ul);
    if ((MtMemory::mAllocatorNum) > 1u) {
        u32 v0_0 = MtMemory::mAllocatorNum;
        unsigned int i0_3 = 1;
        u32 v1_0;
        for (;;) {
            if (MtMemory::mpAllocator[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete MtMemory::mpAllocator[i0_3];
                v1_0 = MtMemory::mAllocatorNum;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    MtMemory::mAllocatorNum = 0;
}

__attribute__((weak)) void* MtMemory::memAlloc(MtAllocator::TYPE type, size_t size) {
    DDON_STUB("MtMemory::memAlloc")
    return nullptr;
}

__attribute__((weak)) void MtMemory::memFree(MtAllocator::TYPE type, void* ptr, void* misc) {
    DDON_STUB("MtMemory::memFree")
    /* stub */
}

__attribute__((weak)) void MtMemory::attach(MtAllocator* pa) {
    DDON_STUB("MtMemory::attach")
    /* stub */
}

__attribute__((weak)) void MtMemory::detach(MtAllocator* pa) {
    DDON_STUB("MtMemory::detach")
    /* stub */
}

MtMemory::~MtMemory() {
    DDON_STUB("MtMemory::~MtMemory")
    /* stub */
}

u32 MtMemory::mAllocatorNum;

MtAllocator* MtMemory::mpAllocator[64];

