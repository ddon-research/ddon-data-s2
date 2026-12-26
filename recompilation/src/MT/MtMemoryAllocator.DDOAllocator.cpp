// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtMemoryAllocator.h"
#include "MtAllocator.h"
#include "MtAllocatorEx.h"
#include "MtMemory.h"
#include "MtScalableAllocator.h"
#include "MtString.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void MtMemoryAllocator::setDefaultAppAllocator() {
    DDON_STUB("MtMemoryAllocator::setDefaultAppAllocator")
    /* stub */
}

void MtMemoryAllocator::allocateDefaultMemory() {
    struct MEMORYMAP_INFO {
        u32 allocate_type;
        MT_CTSTR name;
        MtAllocator::TYPE memory_type;
        u32 size;
        u16 attribute;
        MtScalableAllocator::AllocPoolType pool_type;
        u32 mgindex;
    };
    struct SHARED_ALLOCATOR {
        u32 allocate_type;
        u32 shared_type;
    };
    const MEMORYMAP_INFO memmap[12] = {
        {7, "Temp", MtAllocator::TYPE_PHYSICAL, 0x4000000, MtScalableAllocator::DefaultAttr, MtScalableAllocator::ALLOC_POOL_64KB, 8},
        {12, "Resource", MtAllocator::TYPE_PHYSICAL, 0x18000000, MtScalableAllocator::DefaultAttr, MtScalableAllocator::ALLOC_POOL_64KB, 8},
        {13, "System", MtAllocator::TYPE_PHYSICAL16MB, 0x8000000, MtScalableAllocator::DefaultAttr, MtScalableAllocator::ALLOC_POOL_64KB, 8},
        {14, "Unit", MtAllocator::TYPE_PHYSICAL, 0x8000000, MtScalableAllocator::DefaultAttr, MtScalableAllocator::ALLOC_POOL_64KB, 8},
        {15, "Area", MtAllocator::TYPE_PHYSICAL64KB, 0x1000000, MtScalableAllocator::DefaultAttr, MtScalableAllocator::ALLOC_POOL_64KB, 8},
        {3, "Array/String", MtAllocator::TYPE_PHYSICAL64KB, 0x1000000, MtScalableAllocator::DefaultAttr, MtScalableAllocator::ALLOC_POOL_64KB, 8},
        {4, "Collision", MtAllocator::TYPE_PHYSICAL64KB, 0x1000000, MtScalableAllocator::DefaultAttr, MtScalableAllocator::ALLOC_POOL_64KB, 8},
        {17, "Physics", MtAllocator::TYPE_PHYSICAL64KB, 0x1000000, MtScalableAllocator::DefaultAttr, MtScalableAllocator::ALLOC_POOL_64KB, 8},
        {22, "Instancing", MtAllocator::TYPE_PHYSICAL64KB, 0x100000, MtScalableAllocator::DefaultAttr, MtScalableAllocator::ALLOC_POOL_64KB, 8},
        {5, "Onion", MtAllocator::TYPE_ONION, 0x20000000, MtScalableAllocator::DefaultAttr, MtScalableAllocator::ALLOC_POOL_64KB, 8},
        {6, "Garlic", MtAllocator::TYPE_GARLIC, 0xC0000000, MtScalableAllocator::DefaultAttr, MtScalableAllocator::ALLOC_POOL_64KB, 8},
        {25, "Browser(32bit)", MtAllocator::TYPE_ADDR32BIT, 0x4000000, MtScalableAllocator::DefaultAttr, MtScalableAllocator::ALLOC_POOL_64KB, 8},
    };
    const SHARED_ALLOCATOR shared[7] = {
        {1, 25}, {2, 25}, {10, 12}, {18, 13}, {20, 14}, {19, 14}, {21, 14},
    };
    for (u32 i = 0; i < 12; i++) {
        if (memmap[i].memory_type == MtAllocator::TYPE_GARLIC) {
            MtMemory::setAllocator(memmap[i].allocate_type, new (16u) MtExHeapAllocator(memmap[i].name, MtAllocator::TYPE_GARLIC, memmap[i].size, 1, memmap[i].attribute));
        } else {
            MtMemory::setAllocator(memmap[i].allocate_type, MtScalableAllocator::createAllocator(memmap[i].name, memmap[i].memory_type, memmap[i].size, memmap[i].attribute, memmap[i].pool_type, memmap[i].mgindex));
        }
    }
    for (u32 i = 0; i < 7; i++) {
        MtMemory::setAllocator(shared[i].allocate_type, MtMemory::getAllocator(shared[i].shared_type));
    }
}

