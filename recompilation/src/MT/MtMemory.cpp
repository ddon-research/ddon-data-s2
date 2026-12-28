// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_fs.h>
#include <_kernel.h>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "MtMemory.h"
#include "MtAllocator.h"
#include "MtMemoryAllocator.h"

void* operator new(size_t s) {
    return MtMemory::getAllocator(MtMemoryAllocator::GLOBAL)->memAlloc(s, 16);
}

void* operator new[](size_t s) {
    return MtMemory::getAllocator(MtMemoryAllocator::GLOBAL)->memAlloc(s, 16);
}

void* operator new(size_t s, const std::nothrow_t&) throw() {
    return MtMemory::getAllocator(MtMemoryAllocator::GLOBAL)->memAlloc(s, 16);
}

void* operator new[](size_t s, const std::nothrow_t&) throw() {
    return MtMemory::getAllocator(MtMemoryAllocator::GLOBAL)->memAlloc(s, 16);
}

void operator delete(void* padr) throw() {
    MtMemory::getAllocator(MtMemoryAllocator::GLOBAL)->memFree(padr);
}

void operator delete[](void* padr) throw() {
    MtMemory::getAllocator(MtMemoryAllocator::GLOBAL)->memFree(padr);
}
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

u32 MtMemory::mAllocatorNum;

MtAllocator* MtMemory::mpAllocator[64];

MtMemory::~MtMemory() {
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

void* MtMemory::memAlloc(MtAllocator::TYPE type, size_t size) {
    mCS.lock();
    
    void* padr = nullptr;
    
    switch (type) {
    case MtAllocator::TYPE_VIRTUAL:
    case MtAllocator::TYPE_VIRTUAL64KB:
    case MtAllocator::TYPE_PHYSICAL:
    case MtAllocator::TYPE_PHYSICAL64KB:
    case MtAllocator::TYPE_PHYSICAL16MB:
    case MtAllocator::TYPE_DEVELOP:
    case MtAllocator::TYPE_CACHE: {
        size = (size + 0x3fff) & ~static_cast<size_t>(0x3fff);
        size_t align = 0x4000;
        if (type == MtAllocator::TYPE_PHYSICAL64KB) {
            align = 0x10000;
        } else if (type == MtAllocator::TYPE_PHYSICAL16MB) {
            align = 0x1000000;
        }
        int memoryType = SCE_KERNEL_WB_ONION;
        off_t offset;
        s32 ret = sceKernelAllocateDirectMemory(0, sceKernelGetDirectMemorySize(), size, align, memoryType, &offset);
        if (ret != 0) {
            break;
        }
        void* adr = nullptr;
        ret = sceKernelMapDirectMemory(&adr, size, SCE_KERNEL_PROT_CPU_READ | SCE_KERNEL_PROT_CPU_WRITE | SCE_KERNEL_PROT_GPU_READ, 0, offset, align);
        if (ret != 0) {
            sceKernelReleaseDirectMemory(offset, size);
            break;
        }
        padr = adr;
        break;
    }
    case MtAllocator::TYPE_ONION:
    case MtAllocator::TYPE_GARLIC: {
        size = (size + 0x3fff) & ~static_cast<size_t>(0x3fff);
        size_t align = 0x200000;
        int memoryType = (type == MtAllocator::TYPE_ONION) ? SCE_KERNEL_WB_ONION : SCE_KERNEL_WC_GARLIC;
        off_t offset;
        s32 ret = sceKernelAllocateDirectMemory(0, sceKernelGetDirectMemorySize(), size, align, memoryType, &offset);
        if (ret != 0) {
            break;
        }
        void* adr = nullptr;
        ret = sceKernelMapDirectMemory(&adr, size, SCE_KERNEL_PROT_CPU_READ | SCE_KERNEL_PROT_CPU_WRITE | SCE_KERNEL_PROT_GPU_READ | SCE_KERNEL_PROT_GPU_WRITE, 0, offset, align);
        if (ret != 0) {
            sceKernelReleaseDirectMemory(offset, size);
            break;
        }
        padr = adr;
        break;
    }
    case MtAllocator::TYPE_ADDR32BIT: {
        size = (size + 0x3fff) & ~static_cast<size_t>(0x3fff);
        size_t align = 0x4000;
        int memoryType = SCE_KERNEL_WB_ONION;
        off_t offset;
        s32 ret = sceKernelAllocateDirectMemory(0, sceKernelGetDirectMemorySize(), size, align, memoryType, &offset);
        if (ret != 0) {
            break;
        }
        void* adr = reinterpret_cast<void*>(0x400000);
        {
            s32 flags = 0;
            ret = sceKernelReserveVirtualRange(&adr, size, flags, align);
            if (ret != 0) {
                sceKernelReleaseDirectMemory(offset, size);
                break;
            }
        }
        if (reinterpret_cast<uintptr_t>(adr) + size >= 0x80000000UL) {
            sceKernelMunmap(adr, size);
            sceKernelReleaseDirectMemory(offset, size);
            break;
        }
        {
            s32 flags = SCE_KERNEL_MAP_FIXED;
            ret = sceKernelMapDirectMemory(&adr, size, SCE_KERNEL_PROT_CPU_READ | SCE_KERNEL_PROT_CPU_WRITE | SCE_KERNEL_PROT_GPU_READ, flags, offset, align);
            if (ret != 0) {
                sceKernelReleaseDirectMemory(offset, size);
                break;
            }
        }
        padr = adr;
        break;
    }
    default:
        break;
    }
    
    mCS.unlock();
    return padr;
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

