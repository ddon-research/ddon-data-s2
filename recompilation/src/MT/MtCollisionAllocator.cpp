// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "MtCollisionAllocator.h"
#include "MtSynchronize.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void* MtCollisionUtil::MtLocalBlockAllocator::memAlloc(u32 size) {
    DDON_STUB("MtCollisionUtil::MtLocalBlockAllocator::memAlloc")
    return nullptr;
}

__attribute__((weak)) bool MtCollisionUtil::MtLocalBlockAllocator::extendAlloc(void* * ppAddr, u32 NowSize, u32 AddSize) {
    DDON_STUB("MtCollisionUtil::MtLocalBlockAllocator::extendAlloc")
    return {};
}

__attribute__((weak)) void MtCollisionUtil::MtLocalBlockAllocator::memFree(void* padr) {
    if (padr == nullptr) {
        return;
    }
    mCS.lock();
    const size_t AddressOffset = static_cast<u8*>(padr) - mpBuffer;
    const size_t BlockIndex = AddressOffset / mBlockSize;
    MtCollisionUtil::MtLocalBlockAllocator::BlockInfo& NowBlockInfo = mpBlockInfo[BlockIndex];
    NowBlockInfo.Used = 0;
    const size_t NextBlockIndex = BlockIndex + NowBlockInfo.BlockNum;
    if (NextBlockIndex >= mBlockNum) {
        mCS.unlock();
        return;
    }
    MtCollisionUtil::MtLocalBlockAllocator::BlockInfo& NextBlockInfo = mpBlockInfo[NextBlockIndex];
    if (NextBlockInfo.Used == 1) {
        mCS.unlock();
        return;
    }
    NowBlockInfo.BlockNum += NextBlockInfo.BlockNum;
    NowBlockInfo.AvailSize = NowBlockInfo.BlockNum * mBlockSize;
    mCS.unlock();
}

