// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nPhysicsStackMemory.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "nPhysicsSystem.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nPhysics::StackMemory::StackMemory() {
    mStackSize = 0;
    mCurrentMemoryBlock = nullptr;
    mMemoryBlock = nullptr;
    mMemorySize = 0;
    mUsedMemorySize = 0;
    mMemoryAddress = nullptr;
}

nPhysics::StackMemory::~StackMemory() {
    u8* t0 = mMemoryAddress;
    if (t0 == nullptr) {
        return;
    }
    ::MtMemoryAllocator::getAllocator(::nPhysics::System::DTI)->memFree(static_cast<void*>(t0));
    mMemoryAddress = nullptr;
}

void nPhysics::StackMemory::create(const u32 memory_size, const u32 stack_size) {
    if (mMemoryAddress != nullptr) {
        nPhysics::System::memFree(mMemoryAddress);
    }
    mMemorySize = memory_size;
    mStackSize = stack_size;
    const u32 buffer_size = ((static_cast<size_t>(mMemorySize) + 127) & ~static_cast<size_t>(127)) + ((sizeof(MEMORY_BLOCK) * mStackSize + 127) & ~static_cast<size_t>(127));
    mMemoryAddress = static_cast<u8*>(nPhysics::System::memAlloc(buffer_size, 128));
    mMemoryBlock = reinterpret_cast<MEMORY_BLOCK*>(mMemoryAddress + ((static_cast<size_t>(mMemorySize) + 127) & ~static_cast<size_t>(127)));
    clear();
}

void* nPhysics::StackMemory::push(const u32 size, const u32 alignment) {
    const u32 result_size = (size + alignment - 1) & -alignment;
    MEMORY_BLOCK* t0 = mCurrentMemoryBlock;
    const uintptr address = reinterpret_cast<uintptr>(t0->StartAddress);
    const uintptr result_address = (address + alignment - 1) & -static_cast<uintptr>(alignment);
    const u32 offset_size = static_cast<u32>(result_address) - static_cast<u32>(address) + result_size;
    t0->UsedSize = offset_size;
    t0->ResultSize = result_size;
    t0->ResultAddress = reinterpret_cast<void*>(result_address);
    mCurrentMemoryBlock = t0 + 1;
    t0[1].UsedSize = 0;
    t0[1].StartAddress = reinterpret_cast<void*>(result_address + result_size);
    t0[1].ResultSize = 0;
    t0[1].ResultAddress = nullptr;
    mUsedMemorySize += offset_size;
    return reinterpret_cast<void*>(result_address);
}

void nPhysics::StackMemory::pop(void* address) {
    --mCurrentMemoryBlock;
    mUsedMemorySize -= mCurrentMemoryBlock->UsedSize;
    mCurrentMemoryBlock->UsedSize = 0;
    mCurrentMemoryBlock->ResultSize = 0;
    mCurrentMemoryBlock->ResultAddress = nullptr;
}

inline void nPhysics::StackMemory::clear() {
    mCurrentMemoryBlock = mMemoryBlock;
    mUsedMemorySize = 0;
    mCurrentMemoryBlock->UsedSize = 0;
    mCurrentMemoryBlock->StartAddress = mMemoryAddress;
    mCurrentMemoryBlock->ResultSize = 0;
    mCurrentMemoryBlock->ResultAddress = nullptr;
}

