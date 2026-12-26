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

void* MtCollisionUtil::MtLocalBlockAllocator::memAlloc(u32 size) {
    u32 UseBlockNum = size / mBlockSize;
    const u32 AvailSize = (UseBlockNum + 1) * mBlockSize - size;
    if (AvailSize != 0) {
        UseBlockNum++;
    }
    u32 BlockIndex = 0;
    u32 BeforeBlockIndex = 0;
    mCS.lock();
    while (BlockIndex < mBlockNum) {
        if (mpBlockInfo[BlockIndex].Used == 1) {
            BlockIndex += mpBlockInfo[BlockIndex].BlockNum;
            BeforeBlockIndex = BlockIndex;
            continue;
        }
        if (mpBlockInfo[BlockIndex].BlockNum < UseBlockNum) {
            if (BlockIndex == BeforeBlockIndex) {
                BlockIndex += mpBlockInfo[BlockIndex].BlockNum;
                continue;
            }
            mpBlockInfo[BeforeBlockIndex].BlockNum += mpBlockInfo[BlockIndex].BlockNum;
            if (mpBlockInfo[BeforeBlockIndex].BlockNum < UseBlockNum) {
                BlockIndex = BeforeBlockIndex + mpBlockInfo[BeforeBlockIndex].BlockNum;
                continue;
            }
            BlockIndex = BeforeBlockIndex;
        }
        if (mpBlockInfo[BlockIndex].BlockNum < UseBlockNum) {
            mCS.unlock();
            return nullptr;
        }
        const u32 AvailBlockNum = mpBlockInfo[BlockIndex].BlockNum - UseBlockNum;
        if (AvailBlockNum != 0) {
            const u32 NextIndex = BlockIndex + UseBlockNum;
            mpBlockInfo[NextIndex].BlockNum = AvailBlockNum;
            mpBlockInfo[NextIndex].Used = 0;
        }
        mpBlockInfo[BlockIndex].BlockNum = UseBlockNum;
        mpBlockInfo[BlockIndex].Used = 1;
        mpBlockInfo[BlockIndex].AvailSize = AvailSize;
        mAllocIndex = BlockIndex;
        void* pReturn = &mpBuffer[BlockIndex * mBlockSize];
        mCS.unlock();
        return pReturn;
    }
    mCS.unlock();
    return nullptr;
}

bool MtCollisionUtil::MtLocalBlockAllocator::extendAlloc(void* * ppAddr, u32 NowSize, u32 AddSize) {
    if (ppAddr == nullptr) {
        return false;
    }
    void*& pAddr = *ppAddr;
    if (pAddr == nullptr) {
        pAddr = memAlloc(NowSize + AddSize);
        return pAddr != nullptr;
    }
    if (static_cast<u8*>(pAddr) < mpBuffer || static_cast<u8*>(pAddr) > &mpBuffer[mBufferSize]) {
        return false;
    }
    const size_t AddressOffset = static_cast<u8*>(pAddr) - mpBuffer;
    const size_t BlockIndex = AddressOffset / mBlockSize;
    MtCollisionUtil::MtLocalBlockAllocator::BlockInfo& NowBlockInfo = mpBlockInfo[BlockIndex];
    if (BlockIndex >= mBlockNum) {
        return false;
    }
    mCS.lock();
    if (NowBlockInfo.AvailSize >= AddSize) {
        NowBlockInfo.AvailSize -= AddSize;
        mCS.unlock();
        return true;
    }
    void* pNewArea = memAlloc(NowSize + AddSize);
    if (pNewArea == nullptr) {
        mCS.unlock();
        return false;
    }
    if (mAllocIndex == BlockIndex + NowBlockInfo.BlockNum) {
        const u32 size = NowSize + AddSize;
        u32 UseBlockNum = size / mBlockSize;
        const u32 AvailSize = (UseBlockNum + 1) * mBlockSize - size;
        if (AvailSize != 0) {
            UseBlockNum++;
        }
        const u32 AvailBlockNum = UseBlockNum - NowBlockInfo.BlockNum;
        NowBlockInfo.BlockNum = UseBlockNum;
        NowBlockInfo.AvailSize = UseBlockNum * mBlockSize - size;
        NowBlockInfo.Used = 1;
        MtCollisionUtil::MtLocalBlockAllocator::BlockInfo& NextBlockInfo = mpBlockInfo[BlockIndex + UseBlockNum];
        NextBlockInfo.BlockNum = mpBlockInfo[mAllocIndex].BlockNum - AvailBlockNum;
        NextBlockInfo.Used = 0;
        MtCollisionUtil::MtLocalBlockAllocator::BlockInfo& Next2BlockInfo = mpBlockInfo[BlockIndex + NowBlockInfo.BlockNum + NextBlockInfo.BlockNum];
        if (Next2BlockInfo.Used == 0) {
            NextBlockInfo.BlockNum += Next2BlockInfo.BlockNum;
        }
        mCS.unlock();
        return true;
    }
    memcpy(pNewArea, pAddr, NowSize);
    memFree(pAddr);
    pAddr = pNewArea;
    mCS.unlock();
    return true;
}

void MtCollisionUtil::MtLocalBlockAllocator::memFree(void* padr) {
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

