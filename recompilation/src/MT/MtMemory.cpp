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

void MtMemory::memFree(MtAllocator::TYPE type, void* ptr, void* misc) {
    mCS.lock();
    switch (type) {
    case MtAllocator::TYPE_VIRTUAL:
    case MtAllocator::TYPE_VIRTUAL64KB:
    case MtAllocator::TYPE_PHYSICAL:
    case MtAllocator::TYPE_PHYSICAL64KB:
    case MtAllocator::TYPE_PHYSICAL16MB:
    case MtAllocator::TYPE_DEVELOP:
    case MtAllocator::TYPE_CACHE:
    case MtAllocator::TYPE_ONION:
    case MtAllocator::TYPE_GARLIC:
    case MtAllocator::TYPE_ADDR32BIT: {
        SceKernelVirtualQueryInfo info;
        s32 ret = sceKernelVirtualQuery(ptr, 0, &info, sizeof(info));
        if (ret == 0) {
            size_t len = reinterpret_cast<uintptr>(info.end) - reinterpret_cast<uintptr>(info.start);
            sceKernelMunmap(info.start, len);
            sceKernelReleaseDirectMemory(info.offset, len);
        }
        break;
    }
    default:
        break;
    }
    mCS.unlock();
}

void MtMemory::attach(MtAllocator* pa) {
    mCS.lock();
    bool attached = false;
    for (u32 i = 1; i < mAllocatorNum; ++i) {
        if (mpAllocator[i] == nullptr) {
            pa->setAllocatorIndex(i);
            mpAllocator[i] = pa;
            attached = true;
            break;
        }
    }
    if (!attached) {
        pa->setAllocatorIndex(mAllocatorNum);
        mpAllocator[mAllocatorNum++] = pa;
    }
    mCS.unlock();
}

void MtMemory::detach(MtAllocator* pa) {
    mCS.lock();
    for (u32 i = 1; i < mAllocatorNum; i++) {
        if (mpAllocator[i] == pa) {
            mpAllocator[i] = nullptr;
            break;
        }
    }
    mCS.unlock();
}

MtMemory::~MtMemory() {
}

u32 MtMemory::mAllocatorNum;

MtAllocator* MtMemory::mpAllocator[64];

