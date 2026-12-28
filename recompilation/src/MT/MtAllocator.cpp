// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MtAllocator.h"
#include "MtDTI.h"
#include "MtMemory.h"
#include "MtMemoryAllocator.h"
#include "MtObject.h"
#include "MtProperty.h"
#include "MtPropertyList.h"
#include "MtSynchronize.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

bool MtAllocator::mJobSafe;

MtObject* MtAllocator::MyDTI::newInstance() const {
    return nullptr;
}

MtAllocator::~MtAllocator() {
    MtMemory::detach(this);
}

void MtAllocator::initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u16 attr) {
    MtMemory::attach(this);
    snprintf(mNameStr, sizeof(mNameStr), "%s", name);
    mNameStr[sizeof(mNameStr) - 1] = '\0';
    mName = mNameStr;
    mType = type;
    mAttr = attr;
    mTotalSize = 0;
    mMaxUsedSize = 0;
    mUsedSize = 0;
    mOwner = reinterpret_cast<uintptr>(scePthreadSelf());
}

void MtAllocator::createProperty(MtPropertyList& s) {
    createInformationProperty(s);
    createAttributeProperty(s);
    createStatisticProperty(s);
    createMapProperty(s);
}

void MtAllocator::createStatisticProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mTotalSize", &mTotalSize, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUsedSize", &mUsedSize, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxUsedSize", &mMaxUsedSize, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U64, "Total", reinterpret_cast<MT_MFUNC>(&::MtAllocator::getTotalSize), reinterpret_cast<MT_MFUNC>(&::MtAllocator::setDmy), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U64, "Used", reinterpret_cast<MT_MFUNC>(&::MtAllocator::getUsedSize), reinterpret_cast<MT_MFUNC>(&::MtAllocator::setDmy), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U64, "Avail", reinterpret_cast<MT_MFUNC>(&::MtAllocator::getAvailSize), reinterpret_cast<MT_MFUNC>(&::MtAllocator::setDmy), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b26a60 __attribute__((used)) = &MtAllocator::getTotalSize;

void MtAllocator::setDmy(u32) {
}

static auto ddon_emit_0x01b26a80 __attribute__((used)) = &MtAllocator::getUsedSize;

static auto ddon_emit_0x01b26a90 __attribute__((used)) = &MtAllocator::getAvailSize;

MtUI* MtAllocator::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* MtDefaultAllocator::MyDTI::newInstance() const {
    // workaround
    return new (MtMemoryAllocator::getAllocator(MtDefaultAllocator::DTI)->memAlloc(sizeof(MtDefaultAllocator), 16u, MtDefaultAllocator::DTI.getID())) MtDefaultAllocator;
}

MtDefaultAllocator::MtDefaultAllocator() {
    initializeAllocator("Default", MtAllocator::TYPE_VIRTUAL, 0, 70);
}

void MtDefaultAllocator::initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u16 attr) {
    MtAllocator::initializeAllocator(name, type, size, attr);
}

void* MtDefaultAllocator::memAlloc(size_t size, u32 align, u32 user_tag, u32 user_data) {
    lock();
    size_t tsize = size + align + 0x14;
    uintptr* padr = static_cast<uintptr*>(malloc(tsize));
    if (padr == nullptr) {
        unlock();
        return nullptr;
    }
    uintptr org = reinterpret_cast<uintptr>(padr);
    padr = reinterpret_cast<uintptr*>((org + align + 0x10) & ~(static_cast<uintptr>(align) - 1));
    padr[-1] = size;
    padr[-2] = org;
    mUsedSize += size;
    mTotalSize += size;
    unlock();
    return padr;
}

void MtDefaultAllocator::memFree(void* padr) {
    if (padr != nullptr) {
        uintptr* padr32 = static_cast<uintptr*>(padr);
        size_t size = padr32[-1];
        void* porg = reinterpret_cast<void*>(padr32[-2]);
        if ((mAttr & 2) != 0 || (mJobSafe && (mAttr & 4) != 0)) {
            mCS.lock();
        }
        mUsedSize -= size;
        mTotalSize -= size;
        free(porg);
        if ((mAttr & 2) != 0 || (mJobSafe && (mAttr & 4) != 0)) {
            mCS.unlock();
        }
    }
}

size_t MtDefaultAllocator::memSize(void* padr) {
    if (padr != nullptr) {
        return static_cast<size_t>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(padr) + -8));
    } else {
        return 0;
    }
}

MtObject* MtHeapAllocator::MyDTI::newInstance() const {
    return new (16u) MtHeapAllocator;
}

void MtHeapAllocator::initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u16 attr) {
    MtAllocator::initializeAllocator(name, type, size, attr);
    
    mTotalSize = size;
    mUsedSize = 0;
    mBreakNo = 0;
    mRealSize = 0;
    
    mpHead = static_cast<HEAP_INFO*>(MtMemory::memAlloc(getType(), size));
    
    mpHead->pBack_work = mpHead->pNext_work = mpHead->pBack_spare = mpHead->pNext_spare = nullptr;
    mpHead->Align_size = 0;
    mpHead->Called_no = 0;
    mpHead->Size_diff = 0;
    mpHead->Use_block = sizeof(HEAP_INFO) / HEAP_BLOCK;
    mpHead->Spare_block = (size - sizeof(HEAP_INFO)) / HEAP_BLOCK;
    
    memset(mSpare_head, 0, sizeof(mSpare_head));
    for (u32 i = 0; i < EXP_LIMIT; i++) {
        mSpare_head[i + 1].pBack_spare = &mSpare_head[i];
        mSpare_head[i].pNext_spare = &mSpare_head[i + 1];
    }
    
    mpHead->pBack_spare = &mSpare_head[EXP_LIMIT];
    mSpare_head[SPARE_HEAD_MAX].pBack_spare = mpHead;
    mSpare_head[EXP_LIMIT].pNext_spare = mpHead;
    mpHead->pNext_spare = &mSpare_head[SPARE_HEAD_MAX];
}

MtHeapAllocator::~MtHeapAllocator() {
    MtMemory::memFree(getType(), mpHead, nullptr);
}

void MtHeapAllocator::createProperty(MtPropertyList& s) {
    this->MtAllocator::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mRealSize", &mRealSize, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBreakNo", &mBreakNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "CalledNo", &mpHead->Called_no, 1u, 0u);
}

void* MtHeapAllocator::memAlloc(size_t size, u32 align_mask) {
    lock();
    size_t use_size = size + sizeof(HEAP_INFO) + align_mask + HEAP_BLOCK - 1;
    size_t use_block = use_size >> HEAP_SHIFT;
    s32 exppt = (use_block < EXP_LIMIT_VALUE) ? getExponent(use_block) : EXP_LIMIT;
    HEAP_INFO* pHi_back = &mSpare_head[exppt];
    HEAP_INFO* pHi;
    while ((pHi = pHi_back->pNext_spare) != nullptr) {
        if (pHi->Spare_block >= use_block) {
            size_t use_addr = pHi->Use_block << HEAP_SHIFT;
            size_t old_align = pHi->Align_size;
            u32 mask = 0u - align_mask;
            HEAP_INFO* pHi_next = reinterpret_cast<HEAP_INFO*>(
                ((reinterpret_cast<uintptr>(pHi) + (align_mask - 1u) + use_addr + sizeof(HEAP_INFO) - old_align) & mask) - sizeof(HEAP_INFO)
            );
            size_t align_size = (reinterpret_cast<uintptr>(pHi_next) + old_align) - (reinterpret_cast<uintptr>(pHi) + use_addr);
            HEAP_INFO* pHi_next_next = pHi->pNext_work;
            pHi_next->pNext_work = pHi_next_next;
            if (pHi_next_next != nullptr) {
                pHi_next_next->pBack_work = pHi_next;
            }
            pHi_next->pBack_work = pHi;
            pHi_next->Use_block = use_block;
            pHi_next->Align_size = align_size;
            pHi_next->Spare_block = pHi->Spare_block - use_block;
            pHi_next->Size_diff = (use_block << HEAP_SHIFT) - size;
            pHi->pNext_work = pHi_next;
            pHi->Spare_block = 0;
            pHi->pBack_spare = nullptr;
            pHi_back->pNext_spare = pHi->pNext_spare;
            pHi->pNext_spare->pBack_spare = pHi_back;
            if (pHi_next->Spare_block != 0) {
                addSpareLink(pHi_next);
            } else {
                pHi_next->pBack_spare = nullptr;
            }
            void* padr = pHi_next + 1;
            mUsedSize += use_block << HEAP_SHIFT;
            unlock();
            if ((mAttr & ATTR_ZEROCLEAR) != 0) {
                memset(padr, 0, size);
            }
            return padr;
        }
        pHi_back = pHi;
    }
    unlock();
    return nullptr;
}

size_t MtHeapAllocator::memSize(void* pMem) {
    if (pMem == nullptr) {
        return 0;
    }
    lock();
    HEAP_INFO* pHi = static_cast<HEAP_INFO*>(pMem) - 1;
    size_t size = (pHi->Use_block << HEAP_SHIFT) - pHi->Size_diff;
    unlock();
    return size;
}

void MtHeapAllocator::memFree(void* pWork) {
    if (pWork == nullptr) {
        return;
    }
    lock();
    HEAP_INFO* pHi = static_cast<HEAP_INFO*>(pWork) - 1;
    HEAP_INFO* pHi_back = pHi->pBack_work;
    HEAP_INFO* pHi_next = pHi->pNext_work;
    mUsedSize -= pHi->Use_block << HEAP_SHIFT;
    if (pHi_back == nullptr) {
        unlock();
        return;
    }
    pHi_back->Spare_block += pHi->Use_block + pHi->Spare_block;
    pHi->pBack_work = nullptr;
    if (pHi_next == nullptr) {
        pHi_back->pNext_work = nullptr;
    } else {
        pHi_back->pNext_work = pHi_next;
        pHi_next->pBack_work = pHi_back;
    }
    HEAP_INFO* pHi_back_s = pHi->pBack_spare;
    HEAP_INFO* pHi_next_s = pHi->pNext_spare;
    if (pHi_back_s != nullptr) {
        pHi_back_s->pNext_spare = pHi_next_s;
        pHi_next_s->pBack_spare = pHi_back_s;
    }
    if (pHi_back->pBack_spare != nullptr) {
        pHi_back->pBack_spare->pNext_spare = pHi_back->pNext_spare;
        pHi_back->pNext_spare->pBack_spare = pHi_back->pBack_spare;
    }
    addSpareLink(pHi_back);
    unlock();
}

size_t MtHeapAllocator::getMaxAvailSize() {
    lock();
    HEAP_INFO* pHi = mpHead;
    size_t max = 0;
    do {
        max = pHi->Spare_block > max ? pHi->Spare_block : max;
        pHi = pHi->pNext_work;
    } while (pHi != nullptr);
    size_t size = max << HEAP_SHIFT;
    unlock();
    return size;
}

MtObject* MtBlockAllocator::MyDTI::newInstance() const {
    return new (16u) MtBlockAllocator;
}

MtBlockAllocator::~MtBlockAllocator() {
    MtMemory::memFree(getType(), mpBuffer, nullptr);
}

void MtBlockAllocator::initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u16 attr) {
    MtMemory::attach(this);
    snprintf(mNameStr, sizeof(mNameStr), "%s", name);
    mNameStr[sizeof(mNameStr) - 1] = '\0';
    mName = mNameStr;
    mType = type;
    mAttr = attr;
    mTotalSize = 0;
    mMaxUsedSize = 0;
    mUsedSize = 0;
    mOwner = reinterpret_cast<uintptr>(scePthreadSelf());
    const u32 block_size = 1024;
    mpBuffer = static_cast<u8*>(MtMemory::memAlloc(static_cast<MtAllocator::TYPE>(mType), size));
    size_t block_num = size / block_size;
    size -= block_num * sizeof(u8*);
    mUsedSize = 0;
    mTotalSize = size;
    mBlockNum = size / block_size;
    mpEmptyBlock = reinterpret_cast<u8**>(mpBuffer + size);
    mBlockSize = block_size;
    mEmptyPt = mBlockNum;
    for (u32 i = 0; i < mBlockNum; i++) {
        mpEmptyBlock[i] = mpBuffer + i * block_size;
    }
}

void MtBlockAllocator::initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u32 block_size, u16 attr) {
    MtAllocator::initializeAllocator(name, type, size, attr | ATTR_JOBSAFE);
    mpBuffer = static_cast<u8*>(MtMemory::memAlloc(static_cast<MtAllocator::TYPE>(mType), size));
    u32 block_num = size / block_size;
    size -= block_num * sizeof(u8*);
    mUsedSize = 0;
    mTotalSize = size;
    mBlockNum = size / block_size;
    mpEmptyBlock = static_cast<u8**>(static_cast<void*>(mpBuffer + size));
    mBlockSize = block_size;
    mEmptyPt = mBlockNum;
    for (u32 i = 0; i < mBlockNum; i++) {
        mpEmptyBlock[i] = mpBuffer + i * block_size;
    }
}

void MtBlockAllocator::createProperty(MtPropertyList& s) {
    this->MtAllocator::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBlockNum", &mBlockNum, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlockSize", &mBlockSize, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEmptyPt", &mEmptyPt, 1u, 0u);
}

void* MtBlockAllocator::memAlloc(size_t size, u32 align) {
    lock();
    void* pblock = nullptr;
    if (size <= mBlockSize && mEmptyPt != 0) {
        pblock = mpEmptyBlock[--mEmptyPt];
        mUsedSize += mBlockSize;
    }
    unlock();
    if ((mAttr & ATTR_ZEROCLEAR) != 0 && pblock != nullptr) {
        memset(pblock, 0, size);
    }
    return pblock;
}

void MtBlockAllocator::memFree(void* padr) {
    if (padr != nullptr) {
        if ((mAttr & ATTR_THREADSAFE) != 0 || (mJobSafe && (mAttr & ATTR_JOBSAFE) != 0)) {
            mCS.lock();
        }
        mpEmptyBlock[mEmptyPt++] = static_cast<u8*>(padr);
        mUsedSize -= mBlockSize;
        if ((mAttr & ATTR_THREADSAFE) != 0 || (mJobSafe && (mAttr & ATTR_JOBSAFE) != 0)) {
            mCS.unlock();
        }
    }
}

MtObject* MtVirtualAllocator::MyDTI::newInstance() const {
    return new (16u) MtVirtualAllocator;
}

MtVirtualAllocator::~MtVirtualAllocator() {
    MtMemory::memFree(TYPE_VIRTUAL, mpCommitFlag, nullptr);
}

void MtVirtualAllocator::initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u16 attr) {
    MtMemory::attach(this);
    snprintf(mNameStr, sizeof(mNameStr), "%s", name);
    mNameStr[sizeof(mNameStr) - 1] = '\0';
    mName = mNameStr;
    mType = type;
    mAttr = attr;
    mTotalSize = 0;
    mMaxUsedSize = 0;
    mUsedSize = 0;
    mOwner = reinterpret_cast<uintptr>(scePthreadSelf());
    
    const u32 v_size = 0x20000000u;
    const size_t p_size = (size + MT_PAGE_SIZE - 1) & ~(static_cast<size_t>(MT_PAGE_SIZE) - 1);
    mPhysicalSize = p_size;
    mVirtualSize = v_size;
    mpCommitFlag = static_cast<u32*>(MtMemory::memAlloc(TYPE_VIRTUAL, v_size / MT_PAGE_SIZE / 8));
    mpHead = nullptr;
    mCalledNo = 0;
    mTotalSize = mPhysicalSize;
    
    for (u32 i = 0; i < SPARE_HEAD_NUM; i++) {
        if (i != 0) {
            mSpareHead[i].mpPreviousSpare = &mSpareHead[i - 1];
        } else {
            mSpareHead[i].mpPreviousSpare = nullptr;
        }
        if (i < SPARE_HEAD_MAX) {
            mSpareHead[i].mpNextSpare = &mSpareHead[i + 1];
        } else {
            mSpareHead[i].mpNextSpare = nullptr;
        }
        mSpareHead[i].mpHeader = nullptr;
        mSpareHead[i].mpPreviousHeap = nullptr;
        mSpareHead[i].mpNextHeap = nullptr;
        mSpareHead[i].mUsedBlock = 0;
        mSpareHead[i].mSpareBlock = 0;
    }
    memset(mpCommitFlag, 0, mVirtualSize / MT_PAGE_SIZE / 8);
    HEAP_INFO* sp = static_cast<HEAP_INFO*>(mpVirtualAddress);
    u32 add = mpCommitFlag[0] & 1;
    u32 total = mUsedPhysicalPageNum + (add ^ 1);
    if (add == 0 && total <= mMaxPhysicalPageNum) {
        mUsedPhysicalPageNum = total;
    }
    sp->mpPreviousHeap = nullptr;
    sp->mpNextHeap = nullptr;
    sp->mUsedBlock = mVirtualSize / HEAP_BLOCK;
    sp->mSpareBlock = (mVirtualSize - sizeof(HEAP_INFO)) / HEAP_BLOCK;
    u32 idx = 0;
    while (idx < EXP_LIMIT - 1 && sp->mSpareBlock > (1u << idx)) {
        idx++;
    }
    sp->mpPreviousSpare = &mSpareHead[idx];
    sp->mpNextSpare = mSpareHead[idx].mpNextSpare;
    mSpareHead[idx].mpNextSpare->mpPreviousSpare = sp;
    mSpareHead[idx].mpNextSpare = sp;
    mUsedSize = sizeof(HEAP_INFO);
    mMaxUsedSize = sizeof(HEAP_INFO);
}

void MtVirtualAllocator::initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t p_size, size_t v_size) {
    MtMemory::attach(this);
    snprintf(mNameStr, sizeof(mNameStr), "%s", name);
    mNameStr[sizeof(mNameStr) - 1] = '\0';
    mName = mNameStr;
    mType = type;
    mAttr = MtAllocator::ATTR_JOBSAFE;
    mTotalSize = 0;
    mMaxUsedSize = 0;
    mUsedSize = 0;
    mOwner = reinterpret_cast<uintptr>(scePthreadSelf());
    mPhysicalSize = static_cast<u32>((p_size + (MT_PAGE_SIZE - 1)) & ~(MT_PAGE_SIZE - 1));
    mVirtualSize = static_cast<u32>((v_size + 0x0fffffffu) & 0xf0000000u);
    mpCommitFlag = static_cast<u32*>(MtMemory::memAlloc(MtAllocator::TYPE_VIRTUAL, mVirtualSize >> (MT_PAGE_SHIFT + 3)));
    mpHead = nullptr;
    mCalledNo = 0;
    mTotalSize = mPhysicalSize;
    for (u32 i = 0; i < SPARE_HEAD_NUM; i++) {
        if (i != 0) {
            mSpareHead[i].mpPreviousSpare = &mSpareHead[i - 1];
        } else {
            mSpareHead[i].mpPreviousSpare = nullptr;
        }
        if (i < SPARE_HEAD_MAX) {
            mSpareHead[i].mpNextSpare = &mSpareHead[i + 1];
        } else {
            mSpareHead[i].mpNextSpare = nullptr;
        }
        mSpareHead[i].mpPreviousHeap = nullptr;
        mSpareHead[i].mpNextHeap = nullptr;
        mSpareHead[i].mUsedBlock = 0;
        mSpareHead[i].mSpareBlock = 0;
        mSpareHead[i].mpHeader = nullptr;
    }
    memset(mpCommitFlag, 0, mVirtualSize >> (MT_PAGE_SHIFT + 3));
    HEAP_INFO* sp = static_cast<HEAP_INFO*>(mpVirtualAddress);
    u32 page_cnt = 0;
    for (u32 j = 0; j < 1; ++j) {
        page_cnt += (mpCommitFlag[j / 32] & (1u << (j % 32))) == 0;
    }
    if (page_cnt != 0) {
        u32 next_page_num = mUsedPhysicalPageNum + page_cnt;
        if (next_page_num <= mMaxPhysicalPageNum) {
            mUsedPhysicalPageNum = next_page_num;
        }
    }
    sp->mpPreviousHeap = nullptr;
    sp->mpNextHeap = nullptr;
    sp->mUsedBlock = mVirtualSize >> HEAP_SHIFT;
    sp->mSpareBlock = (mVirtualSize - sizeof(HEAP_INFO)) >> HEAP_SHIFT;
    u32 exp = 0;
    for (; exp < EXP_LIMIT - 1; exp++) {
        if (sp->mSpareBlock <= (1u << exp)) {
            break;
        }
    }
    sp->mpPreviousSpare = &mSpareHead[exp];
    sp->mpNextSpare = mSpareHead[exp].mpNextSpare;
    mSpareHead[exp].mpNextSpare->mpPreviousSpare = sp;
    mSpareHead[exp].mpNextSpare = sp;
    mUsedSize = sizeof(HEAP_INFO);
    mMaxUsedSize = sizeof(HEAP_INFO);
}

void MtVirtualAllocator::createProperty(MtPropertyList& s) {
    this->MtAllocator::createProperty(s);
}

__attribute__((weak)) void* MtVirtualAllocator::memAlloc(size_t size, u32 align) {
    DDON_STUB("MtVirtualAllocator::memAlloc")
    return nullptr;
}

__attribute__((weak)) void MtVirtualAllocator::memFree(void* padrs) {
    DDON_STUB("MtVirtualAllocator::memFree")
    /* stub */
}

size_t MtVirtualAllocator::memSize(void* padrs) {
    if (padrs == nullptr) {
        return 0;
    }
    lock();
    HEAP_INFO* phi = static_cast<HEAP_INFO*>(padrs) - 1;
    size_t size = (phi->mUsedBlock << HEAP_SHIFT) - sizeof(HEAP_INFO);
    unlock();
    return size;
}

const MtDTI& MtAllocator::getDTI() const {
    return MtAllocator::DTI;
}

size_t MtAllocator::getMaxAvailSize() {
    return 0;
}

void* MtAllocator::memAllocTail(size_t size, u32 align) {
    return nullptr;
}

void* MtAllocator::memAllocTail(size_t size, u32 align, u32 user_tag) {
    return nullptr;
}

void* MtAllocator::memAllocTail(size_t size, u32 align, u32 user_tag, u32 user_data) {
    return nullptr;
}

const MtDTI& MtDefaultAllocator::getDTI() const {
    return MtDefaultAllocator::DTI;
}

void* MtDefaultAllocator::memAlloc(size_t size, u32 align) {
    return memAlloc(size, align, 0u, 0u);
}

void* MtDefaultAllocator::memAlloc(size_t size, u32 align, u32 user_tag) {
    return memAlloc(size, align, user_tag, 0u);
}

const MtDTI& MtHeapAllocator::getDTI() const {
    return MtHeapAllocator::DTI;
}

void* MtHeapAllocator::memAlloc(size_t size, u32 align, u32 user_tag) {
    return memAlloc(size, align);
}

void* MtHeapAllocator::memAlloc(size_t size, u32 align, u32 user_tag, u32 user_data) {
    return memAlloc(size, align);
}

const MtDTI& MtBlockAllocator::getDTI() const {
    return MtBlockAllocator::DTI;
}

void* MtBlockAllocator::memAlloc(size_t size, u32 align, u32 user_tag) {
    return memAlloc(size, align);
}

void* MtBlockAllocator::memAlloc(size_t size, u32 align, u32 user_tag, u32 user_data) {
    return memAlloc(size, align);
}

size_t MtBlockAllocator::memSize(void* padr) {
    return mBlockSize;
}

const MtDTI& MtVirtualAllocator::getDTI() const {
    return MtVirtualAllocator::DTI;
}

void* MtVirtualAllocator::memAlloc(size_t size, u32 align, u32 user_tag) {
    return memAlloc(size, align);
}

void* MtVirtualAllocator::memAlloc(size_t size, u32 align, u32 user_tag, u32 user_data) {
    return memAlloc(size, align);
}

inline MtAllocator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtAllocator::MyDTI MtAllocator::DTI("MtAllocator", &::MtObject::DTI, 104ul, 0u, 1u);

inline MtDefaultAllocator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtDefaultAllocator::MyDTI MtDefaultAllocator::DTI("MtDefaultAllocator", &::MtAllocator::DTI, 104ul, 0u, 0u);

inline MtHeapAllocator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtHeapAllocator::MyDTI MtHeapAllocator::DTI("MtHeapAllocator", &::MtAllocator::DTI, 1136ul, 0u, 0u);

inline MtBlockAllocator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtBlockAllocator::MyDTI MtBlockAllocator::DTI("MtBlockAllocator", &::MtAllocator::DTI, 144ul, 0u, 0u);

inline MtVirtualAllocator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtVirtualAllocator::MyDTI MtVirtualAllocator::DTI("MtVirtualAllocator", &::MtAllocator::DTI, 1304ul, 0u, 0u);

inline void MtAllocator::createAttributeProperty(MtPropertyList& s) {
    s << MtProperty(this, "mAttr", &mAttr, 0, 0);
}

inline void MtAllocator::createInformationProperty(MtPropertyList& s) {
    s << MtProperty(this, "mName", &mName, MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE, 0);
    s << MtProperty(this, "mType", &mType, MtProperty::ATTR_READONLY, 0);
}

inline void MtAllocator::createMapProperty(MtPropertyList& s) {
    s << MtProperty(this, MtProperty::TYPE_U32, "Map", reinterpret_cast<MT_MFUNC>(&MtAllocator::getUsedSize), reinterpret_cast<MT_MFUNC>(&MtAllocator::setDmy), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
}

inline void MtAllocator::operator delete(void* p_addr) {
    // unproven
    MtMemoryAllocator::getAllocator(DTI)->memFree(p_addr);
}

inline void MtBlockAllocator::operator delete(void* p_addr) {
    // unproven
    MtMemoryAllocator::getAllocator(DTI)->memFree(p_addr);
}

inline void* MtBlockAllocator::operator new(size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI)->memAlloc(sz, align, ::MtBlockAllocator::DTI.::MtDTI::getID());
}

inline void MtDefaultAllocator::operator delete(void* p_addr) {
    // unproven
    MtMemoryAllocator::getAllocator(DTI)->memFree(p_addr);
}

inline void MtHeapAllocator::addSpareLink(MtHeapAllocator::HEAP_INFO* pWork) {
    u32 exp = pWork->Spare_block >= EXP_LIMIT_VALUE ? EXP_LIMIT : getExponent(pWork->Spare_block);
    HEAP_INFO* pHi = &mSpare_head[exp + 1];
    HEAP_INFO* pHi_head = &mSpare_head[exp];
    if (exp >= 5) {
        for (HEAP_INFO* pHi_back = pHi->pBack_spare; pHi_back != pHi_head && pHi_back >= pWork; pHi_back = pHi->pBack_spare) {
            pHi = pHi_back;
        }
    }
    pWork->pNext_spare = pHi;
    pWork->pBack_spare = pHi->pBack_spare;
    pHi->pBack_spare->pNext_spare = pWork;
    pHi->pBack_spare = pWork;
}

inline void MtHeapAllocator::operator delete(void* p_addr) {
    // unproven
    MtMemoryAllocator::getAllocator(DTI)->memFree(p_addr);
}

inline void* MtHeapAllocator::operator new(size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI)->memAlloc(sz, align, ::MtHeapAllocator::DTI.::MtDTI::getID());
}

inline void MtVirtualAllocator::operator delete(void* p_addr) {
    // unproven
    MtMemoryAllocator::getAllocator(DTI)->memFree(p_addr);
}

inline void* MtVirtualAllocator::operator new(size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI)->memAlloc(sz, align, ::MtVirtualAllocator::DTI.::MtDTI::getID());
}

