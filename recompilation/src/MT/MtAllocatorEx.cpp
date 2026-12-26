// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "MtAllocatorEx.h"
#include "MtAllocator.h"
#include "MtDTI.h"
#include "MtMemory.h"
#include "MtMemoryAllocator.h"
#include "MtObject.h"
#include "MtSynchronize.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& MtExHeapAllocator::getDTI() const {
    return MtExHeapAllocator::DTI;
}

void* MtExHeapAllocator::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtExHeapAllocator::DTI)->memAlloc(sz, align, MtExHeapAllocator::DTI.mID);
}

MtExHeapAllocator::MtExHeapAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u32 header_num, u16 attr) {
    initializeAllocator(name, type, size, attr);
    mpBuffer = MtMemory::memAlloc(static_cast<MtAllocator::TYPE>(mType), size);
    mpHeapHeader = static_cast<HEAP_HEADER*>(mpBuffer);
    u32 header_size = sizeof(HEAP_HEADER) * header_num;
    memset(mpHeapHeader, 0, header_size);
    HEAP_INFO* pInfo = reinterpret_cast<HEAP_INFO*>(static_cast<u8*>(mpBuffer) + header_size);
    pInfo->mpWorkBack = nullptr;
    pInfo->mpWorkNext = nullptr;
    pInfo->mpMemBack = nullptr;
    pInfo->mpMemNext = nullptr;
    pInfo->mpAdr = pInfo + 1;
    pInfo->mSize = size - header_size - sizeof(HEAP_INFO);
    pInfo->mSizeDiff = 0;
    pInfo->mbEmpty = 1;
    pInfo->mbFront = 1;
    pInfo->mHeapIndex = DEFAULT_INDEX;
    pInfo->mBlockIndex = DEFAULT_INDEX;
    pInfo->mUserData = 0;
    pInfo->mUserTag = 0;
    pInfo->mSystemTag = 0;
    pInfo->mCalledNo = 0;
    pInfo->mCreateTime = 0;
    mDefaultHeap.mpUsedTop = nullptr;
    mDefaultHeap.mpEmptyTop = pInfo;
    mDefaultHeap.mpEmptyEnd = pInfo;
    mDefaultHeap.mpMemTop = pInfo;
    mDefaultHeap.mpMemEnd = pInfo;
    mDefaultHeap.mTotalSize = pInfo->mSize;
    mDefaultHeap.mUsedSize = mDefaultHeap.mMaxUsedSize = 0;
    mTotalSize = size;
    mUsedSize = size - pInfo->mSize;
    mMaxUsedSize = mUsedSize;
    mHeapNum = header_num;
    mHeapIndex = DEFAULT_INDEX;
    mBlockIndex = DEFAULT_INDEX;
    mSystemTag = 0;
    mCalledNo = 1;
}

MtExHeapAllocator::~MtExHeapAllocator() {
    if (mpBuffer == nullptr) {
        return;
    }
    releaseHeapAll();
    MtMemory::memFree(static_cast<TYPE>(mType), mpBuffer, static_cast<void*>(nullptr));
}

void* MtExHeapAllocator::memAlloc(size_t size, u32 align) {
    return memAlloc(size, align, 0u, 0u);
}

void* MtExHeapAllocator::memAlloc(size_t size, u32 align, u32 user_tag) {
    return memAlloc(size, align, user_tag, 0u);
}

void* MtExHeapAllocator::memAlloc(size_t size, u32 align, u32 user_tag, u32 user_data) {
    void* padr = nullptr;
    size = (size + 3) & ~static_cast<size_t>(3);
    if ((mAttr & 2) != 0 || (mJobSafe && (mAttr & 4) != 0)) {
        mCS.lock();
    }
    HEAP_BLOCK_HEADER* pHeapBlockHeader = mHeapIndex == 0xFFFF ? &mDefaultHeap : &mpHeapHeader[mHeapIndex].mpHeapBlockHeader[mBlockIndex];
    for (HEAP_INFO* pEmptyInfo = pHeapBlockHeader->mpEmptyTop; pEmptyInfo != nullptr; pEmptyInfo = pEmptyInfo->mpWorkNext) {
        uintptr emptyDif = ((reinterpret_cast<uintptr>(pEmptyInfo->mpAdr) + align - 1) & ~(static_cast<uintptr>(align) - 1)) - reinterpret_cast<uintptr>(pEmptyInfo->mpAdr);
        size_t emptySize = pEmptyInfo->mSize > emptyDif ? pEmptyInfo->mSize - emptyDif : 0;
        if (emptySize >= size) {
            HEAP_INFO* pNewUsedInfo = reinterpret_cast<HEAP_INFO*>(static_cast<u8*>(pEmptyInfo->mpAdr) + emptyDif) - 1;
            HEAP_INFO usedInfo;
            usedInfo.mpAdr = pNewUsedInfo + 1;
            usedInfo.mSize = size;
            usedInfo.mSizeDiff = emptyDif;
            usedInfo.mUserTag = user_tag;
            usedInfo.mUserData = user_data;
            usedInfo.mSystemTag = mSystemTag;
            usedInfo.mHeapIndex = pEmptyInfo->mHeapIndex;
            usedInfo.mBlockIndex = pEmptyInfo->mBlockIndex;
            usedInfo.mbEmpty = false;
            usedInfo.mbFront = true;
            usedInfo.mCalledNo = mCalledNo++;
            usedInfo.mCreateTime = 0;
            usedInfo.mpWorkBack = nullptr;
            usedInfo.mpWorkNext = pHeapBlockHeader->mpUsedTop;
            if (pHeapBlockHeader->mpUsedTop != nullptr) {
                pHeapBlockHeader->mpUsedTop->mpWorkBack = pNewUsedInfo;
            }
            pHeapBlockHeader->mpUsedTop = pNewUsedInfo;
            HEAP_INFO* pNewEmptyInfo = reinterpret_cast<HEAP_INFO*>(static_cast<u8*>(usedInfo.mpAdr) + usedInfo.mSize);
            size_t newEmptySize = emptySize - size >= sizeof(HEAP_INFO) * 2 ? emptySize - size - sizeof(HEAP_INFO) : 0;
            if (newEmptySize != 0) {
                pNewEmptyInfo->mpAdr = pNewEmptyInfo + 1;
                pNewEmptyInfo->mSize = newEmptySize;
                pNewEmptyInfo->mSizeDiff = 0;
                pNewEmptyInfo->mbEmpty = true;
                pNewEmptyInfo->mbFront = true;
                pNewEmptyInfo->mSystemTag = 0;
                pNewEmptyInfo->mHeapIndex = pEmptyInfo->mHeapIndex;
                pNewEmptyInfo->mBlockIndex = pEmptyInfo->mBlockIndex;
                pNewEmptyInfo->mUserTag = 0;
                pNewEmptyInfo->mUserData = 0;
                pNewEmptyInfo->mCalledNo = 0;
                pNewEmptyInfo->mCreateTime = 0;
                usedInfo.mpMemBack = pEmptyInfo->mpMemBack;
                usedInfo.mpMemNext = pNewEmptyInfo;
                pNewEmptyInfo->mpMemBack = pNewUsedInfo;
                pNewEmptyInfo->mpMemNext = pEmptyInfo->mpMemNext;
                if (pEmptyInfo->mpMemBack != nullptr) {
                    pEmptyInfo->mpMemBack->mpMemNext = pNewUsedInfo;
                } else {
                    pHeapBlockHeader->mpMemTop = pNewUsedInfo;
                }
                if (pEmptyInfo->mpMemNext != nullptr) {
                    pEmptyInfo->mpMemNext->mpMemBack = pNewEmptyInfo;
                } else {
                    pHeapBlockHeader->mpMemEnd = pNewEmptyInfo;
                }
                pNewEmptyInfo->mpWorkBack = pEmptyInfo->mpWorkBack;
                pNewEmptyInfo->mpWorkNext = pEmptyInfo->mpWorkNext;
                if (pEmptyInfo->mpWorkBack != nullptr) {
                    pEmptyInfo->mpWorkBack->mpWorkNext = pNewEmptyInfo;
                } else {
                    pHeapBlockHeader->mpEmptyTop = pNewEmptyInfo;
                }
                if (pEmptyInfo->mpWorkNext != nullptr) {
                    pEmptyInfo->mpWorkNext->mpWorkBack = pNewEmptyInfo;
                } else {
                    pHeapBlockHeader->mpEmptyEnd = pNewEmptyInfo;
                }
                if (mHeapIndex == 0xFFFF) {
                    mUsedSize += usedInfo.mSize + usedInfo.mSizeDiff + sizeof(HEAP_INFO);
                    mMaxUsedSize = mUsedSize >= mMaxUsedSize ? mUsedSize : mMaxUsedSize;
                }
                pHeapBlockHeader->mUsedSize += usedInfo.mSize + usedInfo.mSizeDiff + sizeof(HEAP_INFO);
                pHeapBlockHeader->mMaxUsedSize = pHeapBlockHeader->mUsedSize >= pHeapBlockHeader->mMaxUsedSize ? pHeapBlockHeader->mUsedSize : pHeapBlockHeader->mMaxUsedSize;
            } else {
                usedInfo.mSize += emptySize - size;
                usedInfo.mpMemBack = pEmptyInfo->mpMemBack;
                usedInfo.mpMemNext = pEmptyInfo->mpMemNext;
                if (pEmptyInfo->mpMemBack != nullptr) {
                    pEmptyInfo->mpMemBack->mpMemNext = pNewUsedInfo;
                } else {
                    pHeapBlockHeader->mpMemTop = pNewUsedInfo;
                }
                if (pEmptyInfo->mpMemNext != nullptr) {
                    pEmptyInfo->mpMemNext->mpMemBack = pNewUsedInfo;
                } else {
                    pHeapBlockHeader->mpMemEnd = pNewUsedInfo;
                }
                if (pEmptyInfo->mpWorkBack != nullptr) {
                    pEmptyInfo->mpWorkBack->mpWorkNext = pEmptyInfo->mpWorkNext;
                } else {
                    pHeapBlockHeader->mpEmptyTop = pEmptyInfo->mpWorkNext;
                }
                if (pEmptyInfo->mpWorkNext != nullptr) {
                    pEmptyInfo->mpWorkNext->mpWorkBack = pEmptyInfo->mpWorkBack;
                } else {
                    pHeapBlockHeader->mpEmptyEnd = pEmptyInfo->mpWorkBack;
                }
                if (mHeapIndex == 0xFFFF) {
                    mUsedSize += usedInfo.mSize + usedInfo.mSizeDiff;
                    mMaxUsedSize = mUsedSize >= mMaxUsedSize ? mUsedSize : mMaxUsedSize;
                }
                pHeapBlockHeader->mUsedSize += usedInfo.mSize + usedInfo.mSizeDiff;
                pHeapBlockHeader->mMaxUsedSize = pHeapBlockHeader->mUsedSize >= pHeapBlockHeader->mMaxUsedSize ? pHeapBlockHeader->mUsedSize : pHeapBlockHeader->mMaxUsedSize;
            }
            *pNewUsedInfo = usedInfo;
            padr = usedInfo.mpAdr;
            break;
        }
    }
    if ((mAttr & 2) != 0 || (mJobSafe && (mAttr & 4) != 0)) {
        mCS.unlock();
    }
    return padr;
}

void* MtExHeapAllocator::memAllocTail(size_t size, u32 align) {
    return memAllocTail(size, align, 0u, 0u);
}

void* MtExHeapAllocator::memAllocTail(size_t size, u32 align, u32 user_tag) {
    return memAllocTail(size, align, user_tag, 0u);
}

__attribute__((weak)) void* MtExHeapAllocator::memAllocTail(size_t size, u32 align, u32 user_tag, u32 user_data) {
    DDON_STUB("MtExHeapAllocator::memAllocTail")
    return nullptr;
}

void MtExHeapAllocator::memFree(void* padr) {
    if (padr != nullptr) {
        if ((mAttr & 2) != 0 || (mJobSafe && (mAttr & 4) != 0)) {
            mCS.lock();
        }
        HEAP_INFO* pUsedInfo = static_cast<HEAP_INFO*>(padr) - 1;
        HEAP_BLOCK_HEADER* pHeapBlockHeader = pUsedInfo->mHeapIndex == 0xFFFF ? &mDefaultHeap : &mpHeapHeader[pUsedInfo->mHeapIndex].mpHeapBlockHeader[pUsedInfo->mBlockIndex];
        if (pUsedInfo->mpWorkBack != nullptr) {
            pUsedInfo->mpWorkBack->mpWorkNext = pUsedInfo->mpWorkNext;
        } else {
            pHeapBlockHeader->mpUsedTop = pUsedInfo->mpWorkNext;
        }
        if (pUsedInfo->mpWorkNext != nullptr) {
            pUsedInfo->mpWorkNext->mpWorkBack = pUsedInfo->mpWorkBack;
        }
        if (pUsedInfo->mpMemBack != nullptr && pUsedInfo->mpMemBack->mbEmpty) {
            HEAP_INFO* pNewEmptyInfo = pUsedInfo->mpMemBack;
            pNewEmptyInfo->mSize += pUsedInfo->mSize + pUsedInfo->mSizeDiff + sizeof(HEAP_INFO);
            if (pUsedInfo->mpMemNext != nullptr && pUsedInfo->mpMemNext->mbEmpty) {
                HEAP_INFO* pNextEmptyInfo = pUsedInfo->mpMemNext;
                pNewEmptyInfo->mSize += pNextEmptyInfo->mSize + sizeof(HEAP_INFO);
                pNewEmptyInfo->mpMemNext = pNextEmptyInfo->mpMemNext;
                if (pNextEmptyInfo->mpMemNext != nullptr) {
                    pNextEmptyInfo->mpMemNext->mpMemBack = pNewEmptyInfo;
                } else {
                    pHeapBlockHeader->mpMemEnd = pNewEmptyInfo;
                }
                pNewEmptyInfo->mpWorkNext = pNextEmptyInfo->mpWorkNext;
                if (pNextEmptyInfo->mpWorkNext != nullptr) {
                    pNextEmptyInfo->mpWorkNext->mpWorkBack = pNewEmptyInfo;
                } else {
                    pHeapBlockHeader->mpEmptyEnd = pNewEmptyInfo;
                }
                if (mHeapIndex == 0xFFFF) {
                    mUsedSize -= pUsedInfo->mSize + pUsedInfo->mSizeDiff + sizeof(HEAP_INFO) * 2;
                }
                pHeapBlockHeader->mUsedSize -= pUsedInfo->mSize + pUsedInfo->mSizeDiff + sizeof(HEAP_INFO) * 2;
            } else {
                pNewEmptyInfo->mpMemNext = pUsedInfo->mpMemNext;
                if (pUsedInfo->mpMemNext != nullptr) {
                    pUsedInfo->mpMemNext->mpMemBack = pNewEmptyInfo;
                } else {
                    pHeapBlockHeader->mpMemEnd = pNewEmptyInfo;
                }
                if (mHeapIndex == 0xFFFF) {
                    mUsedSize -= pUsedInfo->mSize + pUsedInfo->mSizeDiff + sizeof(HEAP_INFO);
                }
                pHeapBlockHeader->mUsedSize -= pUsedInfo->mSize + pUsedInfo->mSizeDiff + sizeof(HEAP_INFO);
            }
        } else if (pUsedInfo->mpMemNext != nullptr && pUsedInfo->mpMemNext->mbEmpty) {
            HEAP_INFO* pNextEmptyInfo = pUsedInfo->mpMemNext;
            HEAP_INFO* pNewEmptyInfo = reinterpret_cast<HEAP_INFO*>(reinterpret_cast<u8*>(pUsedInfo) - pUsedInfo->mSizeDiff);
            HEAP_INFO emptyInfo;
            emptyInfo.mpAdr = pNewEmptyInfo + 1;
            emptyInfo.mSize = pUsedInfo->mSize + pUsedInfo->mSizeDiff + pNextEmptyInfo->mSize + sizeof(HEAP_INFO);
            emptyInfo.mSizeDiff = 0;
            emptyInfo.mbEmpty = true;
            emptyInfo.mbFront = true;
            emptyInfo.mSystemTag = 0;
            emptyInfo.mHeapIndex = pUsedInfo->mHeapIndex;
            emptyInfo.mBlockIndex = pUsedInfo->mBlockIndex;
            emptyInfo.mUserTag = 0;
            emptyInfo.mUserData = 0;
            emptyInfo.mCalledNo = 0;
            emptyInfo.mCreateTime = 0;
            emptyInfo.mpMemBack = pUsedInfo->mpMemBack;
            emptyInfo.mpMemNext = pNextEmptyInfo->mpMemNext;
            if (pUsedInfo->mpMemBack != nullptr) {
                pUsedInfo->mpMemBack->mpMemNext = pNewEmptyInfo;
            } else {
                pHeapBlockHeader->mpMemTop = pNewEmptyInfo;
            }
            if (pNextEmptyInfo->mpMemNext != nullptr) {
                pNextEmptyInfo->mpMemNext->mpMemBack = pNewEmptyInfo;
            } else {
                pHeapBlockHeader->mpMemEnd = pNewEmptyInfo;
            }
            emptyInfo.mpWorkBack = pNextEmptyInfo->mpWorkBack;
            emptyInfo.mpWorkNext = pNextEmptyInfo->mpWorkNext;
            if (pNextEmptyInfo->mpWorkBack != nullptr) {
                pNextEmptyInfo->mpWorkBack->mpWorkNext = pNewEmptyInfo;
            } else {
                pHeapBlockHeader->mpEmptyTop = pNewEmptyInfo;
            }
            if (pNextEmptyInfo->mpWorkNext != nullptr) {
                pNextEmptyInfo->mpWorkNext->mpWorkBack = pNewEmptyInfo;
            } else {
                pHeapBlockHeader->mpEmptyEnd = pNewEmptyInfo;
            }
            if (mHeapIndex == 0xFFFF) {
                mUsedSize -= pUsedInfo->mSize + pUsedInfo->mSizeDiff + sizeof(HEAP_INFO);
            }
            pHeapBlockHeader->mUsedSize -= pUsedInfo->mSize + pUsedInfo->mSizeDiff + sizeof(HEAP_INFO);
            *pNewEmptyInfo = emptyInfo;
        } else {
            HEAP_INFO* pNewEmptyInfo = reinterpret_cast<HEAP_INFO*>(reinterpret_cast<u8*>(pUsedInfo) - pUsedInfo->mSizeDiff);
            HEAP_INFO emptyInfo;
            emptyInfo.mpAdr = pNewEmptyInfo + 1;
            emptyInfo.mSize = pUsedInfo->mSize + pUsedInfo->mSizeDiff;
            emptyInfo.mSizeDiff = 0;
            emptyInfo.mbEmpty = true;
            emptyInfo.mbFront = true;
            emptyInfo.mSystemTag = 0;
            emptyInfo.mHeapIndex = pUsedInfo->mHeapIndex;
            emptyInfo.mBlockIndex = pUsedInfo->mBlockIndex;
            emptyInfo.mUserTag = 0;
            emptyInfo.mUserData = 0;
            emptyInfo.mCalledNo = 0;
            emptyInfo.mCreateTime = 0;
            emptyInfo.mpMemBack = pUsedInfo->mpMemBack;
            emptyInfo.mpMemNext = pUsedInfo->mpMemNext;
            if (pUsedInfo->mpMemBack != nullptr) {
                pUsedInfo->mpMemBack->mpMemNext = pNewEmptyInfo;
            } else {
                pHeapBlockHeader->mpMemTop = pNewEmptyInfo;
            }
            if (pUsedInfo->mpMemNext != nullptr) {
                pUsedInfo->mpMemNext->mpMemBack = pNewEmptyInfo;
            } else {
                pHeapBlockHeader->mpMemEnd = pNewEmptyInfo;
            }
            HEAP_INFO* pBackEmptyInfo = nullptr;
            HEAP_INFO* pNextEmptyInfo = nullptr;
            HEAP_INFO* pBack = pHeapBlockHeader->mpEmptyTop;
            HEAP_INFO* pNext = pHeapBlockHeader->mpEmptyEnd;
            while (pBack != nullptr && pNext != nullptr) {
                if (pUsedInfo->mpAdr < pBack->mpAdr) {
                    pNextEmptyInfo = pBack;
                    break;
                }
                if (pUsedInfo->mpAdr > pNext->mpAdr) {
                    pBackEmptyInfo = pNext;
                    break;
                }
                pBackEmptyInfo = pBack;
                pNextEmptyInfo = pNext;
                pBack = pBack->mpWorkNext;
                pNext = pNext->mpWorkBack;
            }
            emptyInfo.mpWorkBack = pBackEmptyInfo;
            emptyInfo.mpWorkNext = pNextEmptyInfo;
            if (pBackEmptyInfo != nullptr) {
                pBackEmptyInfo->mpWorkNext = pNewEmptyInfo;
            } else {
                pHeapBlockHeader->mpEmptyTop = pNewEmptyInfo;
            }
            if (pNextEmptyInfo != nullptr) {
                pNextEmptyInfo->mpWorkBack = pNewEmptyInfo;
            } else {
                pHeapBlockHeader->mpEmptyEnd = pNewEmptyInfo;
            }
            if (mHeapIndex == 0xFFFF) {
                mUsedSize -= pUsedInfo->mSize + pUsedInfo->mSizeDiff;
            }
            pHeapBlockHeader->mUsedSize -= pUsedInfo->mSize + pUsedInfo->mSizeDiff;
            *pNewEmptyInfo = emptyInfo;
        }
        if ((mAttr & 2) != 0 || (mJobSafe && (mAttr & 4) != 0)) {
            mCS.unlock();
        }
    }
}

size_t MtExHeapAllocator::memSize(void* padr) {
    size_t size = 0;
    if (padr != nullptr) {
        if ((mAttr & 2) != 0 || (mJobSafe && (mAttr & 4) != 0)) {
            mCS.lock();
        }
        HEAP_INFO* pUsedInfo = static_cast<HEAP_INFO*>(padr) - 1;
        size = pUsedInfo->mSize;
        if ((mAttr & 2) != 0 || (mJobSafe && (mAttr & 4) != 0)) {
            mCS.unlock();
        }
    }
    return size;
}

size_t MtExHeapAllocator::getMaxAvailSize() {
    size_t size = 0;
    lock();
    HEAP_BLOCK_HEADER* pHeapBlockHeader = getHeapBlockHeader(mHeapIndex, mBlockIndex);
    for (HEAP_INFO* pwk = pHeapBlockHeader->mpEmptyTop; pwk != nullptr; pwk = pwk->mpWorkNext) {
        if (size < pwk->mSize) {
            size = pwk->mSize;
        }
    }
    unlock();
    return size;
}

bool MtExHeapAllocator::releaseHeap(u32 heap_index) {
    if (heap_index >= mHeapNum) {
        return false;
    }
    lock();
    bool result = false;
    if (mHeapIndex == DEFAULT_INDEX) {
        if (mpHeapHeader[heap_index].mpHeapBlockHeader == nullptr) {
            result = true;
        } else if (isEmptyFromHeap(heap_index)) {
            HEAP_HEADER* pHeapHeader = &mpHeapHeader[heap_index];
            memFree(pHeapHeader->mpHeapBlockHeader);
            memset(pHeapHeader, 0, sizeof(HEAP_HEADER));
            result = true;
        }
    }
    unlock();
    return result;
}

bool MtExHeapAllocator::releaseHeapAll() {
    if ((mAttr & 2) != 0 || (mJobSafe && (mAttr & 4) != 0)) {
        mCS.lock();
    }
    bool result = true;
    for (u32 i = 0; i < mHeapNum; i++) {
        if (!releaseHeap(i)) {
            result = false;
            break;
        }
    }
    if ((mAttr & 2) != 0 || (mJobSafe && (mAttr & 4) != 0)) {
        mCS.unlock();
    }
    return result;
}

bool MtExHeapAllocator::isEmptyFromHeap(u32 heap_index) {
    if (heap_index >= mHeapNum) {
        return false;
    }
    bool v = true;
    if ((mAttr & 2) != 0 || (mJobSafe && (mAttr & 4) != 0)) {
        mCS.lock();
    }
    HEAP_HEADER* pHeapHeader = &mpHeapHeader[heap_index];
    if (pHeapHeader->mpHeapBlockHeader != nullptr) {
        for (u32 i = 0; i < pHeapHeader->mHeapBlockNum; i++) {
            HEAP_BLOCK_HEADER* pHeapBlockHeader = &pHeapHeader->mpHeapBlockHeader[i];
            if (pHeapBlockHeader->mpUsedTop != nullptr) {
                v = false;
                break;
            }
        }
    } else {
        v = false;
    }
    if ((mAttr & 2) != 0 || (mJobSafe && (mAttr & 4) != 0)) {
        mCS.unlock();
    }
    return v;
}

inline MtExHeapAllocator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtExHeapAllocator::MyDTI MtExHeapAllocator::DTI("MtExHeapAllocator", &::MtAllocator::DTI, 208ul, 0u, 0u);

MtObject* MtExHeapAllocator::MyDTI::newInstance() const {
    return new (16) MtExHeapAllocator;
}

inline MtExHeapAllocator::MtExHeapAllocator() {
    // unproven
}

inline MtExHeapAllocator::HEAP_BLOCK_HEADER* MtExHeapAllocator::getHeapBlockHeader(u32 heap_index, u32 block_index) {
    if (heap_index == DEFAULT_INDEX) {
        return &mDefaultHeap;
    }
    return &mpHeapHeader[heap_index].mpHeapBlockHeader[block_index];
}

