// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include "MtScalableAllocator.h"
#include "MtAllocator.h"
#include "MtDTI.h"
#include "MtMemory.h"
#include "MtMemoryAllocator.h"
#include "MtObject.h"
#include "MtSynchronize.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline MtScalableAllocator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtScalableAllocator::MyDTI MtScalableAllocator::DTI("MtScalableAllocator", &::MtAllocator::DTI, 1304ul, 0u, 0u);

inline MtVirtualExtendAllocator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtVirtualExtendAllocator::MyDTI MtVirtualExtendAllocator::DTI("MtVirtualExtendAllocator", &::MtScalableAllocator::DTI, 1304ul, 0u, 0u);

MtObject* MtScalableAllocator::MyDTI::newInstance() const {
    return new (16u) MtScalableAllocator;
}

void* MtScalableAllocator::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtScalableAllocator::DTI)->memAlloc(sz, align, MtScalableAllocator::DTI.mID);
}

MtScalableAllocator::~MtScalableAllocator() {
    if (mpMemoryHead != nullptr && mReleaseMem) {
        MtMemory::memFree(static_cast<TYPE>(mType), mpMemoryHead, nullptr);
        mpMemoryHead = nullptr;
    }
}

void MtScalableAllocator::initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u16 attr) {
    this->MtAllocator::initializeAllocator(name, type, size, attr);
    mReleaseMem = false;
    mpMemoryTail = nullptr;
    mpMemoryHead = nullptr;
    mSize = size;
    mIndexCounter = 0;
    mAvailableBlockNum = 0;
    mBlockNum = 0;
    mNumOfMgr = 8;
    mDebugDataSize = 0;
    mPoolType = 6;
    mPoolSize = 4096;
    if (size == 0) {
        return;
    }
    void* p_mem = MtMemory::memAlloc(static_cast<TYPE>(mType), (size + 15ul) & 0xFFFFFFFFFFFFFFF0ul);
    mReleaseMem = true;
    initialize(p_mem, (size + 15ul) & 0xFFFFFFFFFFFFFFF0ul);
}

void MtScalableAllocator::initialize(void* p_mem, size_t aligned_size) {
    mpMemoryHead = p_mem;
    if (p_mem != nullptr) {
        CTRL* p_ctrl = static_cast<CTRL*>(p_mem);
        mTotalSize = aligned_size;
        mpMemoryTail = static_cast<u8*>(p_mem) + aligned_size;
        mBlockNum = aligned_size >> 4;
        mAvailableBlockNum = mBlockNum;
        p_ctrl->p_sblock = nullptr;
        p_ctrl->sblock_ctr = 0;
        p_ctrl->size = 0;
        p_ctrl->tag = 0;
        p_ctrl->p_bprev = nullptr;
        p_ctrl->p_bnext = nullptr;
        p_ctrl->p_wnext = nullptr;
        p_ctrl->p_wprev = nullptr;
        p_ctrl->flag = NODE;
        p_ctrl->used_block = static_cast<u32>(mAvailableBlockNum);
        p_ctrl->alloc_id = mAllocatorIndex;
        CTRL* p_tail = mGlobalPool.p_tail;
        if (p_tail != nullptr) {
            mGlobalPool.p_tail = p_ctrl;
            p_ctrl->p_wprev = p_tail;
            p_ctrl->p_wnext = nullptr;
            p_tail->p_wnext = p_ctrl;
        } else {
            mGlobalPool.p_head = p_ctrl;
            mGlobalPool.p_tail = p_ctrl;
            p_ctrl->p_wnext = nullptr;
            p_ctrl->p_wprev = nullptr;
        }
        mGlobalPool.block_available += p_ctrl->used_block;
        mGlobalPool.el_num++;
    }
    mDebugDataSize = ((mAttr >> 8) & (ATTR_DEV_ENABLE_TERM >> 8)) + 4;
    for (u32 ui = 0; ui < MANAGER_MAX; ++ui) {
        mManager[ui].id = ui + 1;
        sprintf(mManager[ui].name, "Manager-%d", ui + 1);
    }
}

void MtScalableAllocator::initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u16 attr, u32 sa_type, u32 n_mgr) {
    this->MtAllocator::initializeAllocator(name, type, size, attr);
    mReleaseMem = false;
    mpMemoryTail = nullptr;
    mpMemoryHead = nullptr;
    mSize = size;
    mIndexCounter = 0;
    mAvailableBlockNum = 0;
    mBlockNum = 0;
    mNumOfMgr = n_mgr;
    mDebugDataSize = 0;
    setPoolType(sa_type);
    if (size == 0) {
        return;
    }
    void* p_mem = MtMemory::memAlloc(static_cast<TYPE>(mType), (size + 15ul) & 0xFFFFFFFFFFFFFFF0ul);
    mReleaseMem = true;
    initialize(p_mem, (size + 15ul) & 0xFFFFFFFFFFFFFFF0ul);
}

void MtScalableAllocator::initializeAllocator(MT_CTSTR name, void* p_mem, size_t size, u16 attr, u32 sa_type, u32 n_mgr) {
    this->MtAllocator::initializeAllocator(name, TYPE_VIRTUAL, size, attr);
    mReleaseMem = false;
    mpMemoryTail = nullptr;
    mpMemoryHead = nullptr;
    mSize = size;
    mIndexCounter = 0;
    mAvailableBlockNum = 0;
    mBlockNum = 0;
    mNumOfMgr = n_mgr;
    mDebugDataSize = 0;
    setPoolType(sa_type);
    if (size != 0) {
        size_t aligned_size = (size + 15) & ~static_cast<size_t>(15);
        initialize(p_mem, aligned_size);
    }
}

MtUI* MtScalableAllocator::createUI(MtProperty& prop) {
    return this->MtAllocator::createUI(prop);
}

void MtScalableAllocator::createProperty(MtPropertyList& s) {
    this->MtAllocator::createProperty(s);
}

void* MtScalableAllocator::memAlloc(size_t size, u32 align) {
    return memAlloc(size, align, 0u, 0u);
}

__attribute__((weak)) void* MtScalableAllocator::memAlloc(size_t size, u32 align, u32 user_tag, u32 user_data) {
    DDON_STUB("MtScalableAllocator::memAlloc")
    return nullptr;
}

void* MtScalableAllocator::memAlloc(size_t size, MtScalableAllocator::ManagerIndex mgr_idx, u32 align, u32 user_tag, u32 user_data) {
    if (mpMemoryHead == nullptr) {
        return nullptr;
    }
    MGR* p_mgr = &mManager[mgr_idx];
    u32 err_code = 0;
    void* ret = memAllocMgr(p_mgr, size, align, user_tag, user_data, &err_code, false);
    if (ret != nullptr) {
        return ret;
    }
    for (u32 ui = 0; ui < mNumOfMgr; ++ui) {
        p_mgr = &mManager[ui];
        ret = memAllocMgr(p_mgr, size, align, user_tag, user_data, &err_code, false);
        if (ret != nullptr) {
            break;
        }
    }
    return ret;
}

void MtScalableAllocator::memFree(void* addr) {
    if (mpMemoryHead == nullptr || addr == nullptr) {
        return;
    }
    CTRL* p_ctrl = getCtrl(addr);
    MGR* p_mgr = &mManager[p_ctrl->mgr_id - 1];
    bool thread_job_safe = true;
    u32 err_code = 0;
    if (thread_job_safe) {
        p_mgr->cs.lock();
    }
    detachUsedNode(p_mgr, p_ctrl);
    p_ctrl->used = 0;
    --p_ctrl->p_sblock->sblock_ctr;
    size_t sz = p_ctrl->used_block * 16u;
    p_mgr->used_size -= sz;
    updateMemoryUsage(-static_cast<s64>(sz));
    mergeBlankNode(p_mgr, p_ctrl, &err_code);
    if (thread_job_safe) {
        p_mgr->cs.unlock();
    }
}

MtScalableAllocator::CTRL* MtScalableAllocator::mergeBlankNode(MtScalableAllocator::MGR* p_mgr, MtScalableAllocator::CTRL* p_ctrl, u32* err_code) {
    CTRL* p_next = p_ctrl->p_bnext;
    CTRL* p_sblock = p_ctrl->p_sblock;
    bool is_pool = false;
    CTRL* p_next_next = nullptr;
    if (p_next != nullptr && p_next->used == 0 && p_next->mgr_id == p_mgr->id && p_next->p_sblock == p_sblock) {
        p_next_next = p_next->p_bnext;
        p_mgr->blank.remove(p_next);
        if (p_next->flag == NODE) {
            p_ctrl->p_bnext = p_next_next;
            if (p_next_next != nullptr) {
                p_next_next->p_bprev = p_ctrl;
            }
            p_ctrl->used_block += p_next->used_block;
        } else if (p_next->flag == POOL) {
            p_ctrl->p_bnext = p_next_next;
            p_ctrl->used_block += p_next->used_block;
            p_ctrl->used = 0;
            p_ctrl->flag = POOL;
            is_pool = true;
            p_next_next = nullptr;
        } else {
            p_next_next = p_next;
        }
    } else {
        p_next_next = p_next;
    }
    CTRL* p_prev = p_ctrl->p_bprev;
    if (p_prev != nullptr && p_prev->used == 0 && p_prev->flag == NODE && p_prev->mgr_id == p_mgr->id && p_prev->p_sblock == p_sblock) {
        p_mgr->blank.remove(p_prev);
        if (p_sblock->sblock_ctr == 0) {
            addGlobalPool(p_sblock, err_code);
            return nullptr;
        }
        if (is_pool) {
            p_prev->p_bnext = nullptr;
            p_prev->used = 0;
            p_prev->flag = POOL;
            p_prev->used_block += p_ctrl->used_block;
            p_mgr->blank.addTail(p_prev);
        } else {
            p_prev->p_bnext = p_next_next;
            if (p_next_next != nullptr) {
                p_next_next->p_bprev = p_prev;
            }
            p_prev->used_block += p_ctrl->used_block;
            p_mgr->blank.addHead(p_prev);
        }
        return nullptr;
    }
    if (p_sblock->sblock_ctr == 0) {
        addGlobalPool(p_sblock, err_code);
        return nullptr;
    }
    p_ctrl->used = 0;
    p_ctrl->flag = NODE;
    if (is_pool) {
        p_mgr->blank.addTail(p_ctrl);
    } else {
        p_mgr->blank.addHead(p_ctrl);
    }
    return p_ctrl;
}

__attribute__((weak)) MtScalableAllocator::CTRL* MtScalableAllocator::allocPool(MtScalableAllocator::MGR* p_mgr, size_t sz, u32* err_code, bool global_search) {
    DDON_STUB("MtScalableAllocator::allocPool")
    return nullptr;
}

MtScalableAllocator::CTRL* MtScalableAllocator::allocGlobalPool(MtScalableAllocator::MGR* p_mgr, size_t min_sz, size_t block_sz, u32* err_code) {
    MtAutoCriticalSection acs(&mGlobalCS);
    const size_t min_size = (mPoolSize == 1) ? 5 : mPoolSize;
    for (CTRL* p_next = mGlobalPool.p_head; p_next != nullptr; p_next = p_next->p_wnext) {
        if (p_next->used_block >= block_sz) {
            size_t remain_block = p_next->used_block - block_sz;
            if (remain_block < min_size) {
                mGlobalPool.remove(p_next);
                p_next->flag = SYS;
                p_next->alloc_id = mAllocatorIndex;
                return p_next;
            } else {
                CTRL* p_next_next = p_next->p_bnext;
                mGlobalPool.remove(p_next);
                u8* p_cnext = reinterpret_cast<u8*>(p_next) + block_sz * 16;
                CTRL* ret = reinterpret_cast<CTRL*>(p_cnext);
                *ret = *p_next;
                p_next->p_bnext = ret;
                ret->p_bprev = p_next;
                ret->p_bnext = p_next_next;
                if (p_next_next != nullptr) {
                    p_next_next->p_bprev = ret;
                }
                ret->used_block = p_next->used_block - block_sz;
                mGlobalPool.addSort(ret);
                p_next->used_block = block_sz;
                p_next->flag = SYS;
                p_next->alloc_id = mAllocatorIndex;
                return p_next;
            }
        }
    }
    CTRL* p_next = mGlobalPool.p_tail;
    if (p_next != nullptr && p_next->used_block >= min_sz) {
        mGlobalPool.remove(p_next);
        p_next->flag = SYS;
        p_next->alloc_id = mAllocatorIndex;
        return p_next;
    }
    return nullptr;
}

void MtScalableAllocator::addGlobalPool(MtScalableAllocator::CTRL* p_sblock, u32* err_code) {
    MtAutoCriticalSection acs(&mGlobalCS);
    CTRL* p_next = p_sblock->p_bnext;
    p_sblock->used = 0;
    p_sblock->flag = 1;
    p_sblock->mgr_id = 0;
    if (p_next != nullptr && p_next->used == 0 && p_next->flag == 1 && p_next->mgr_id == 0) {
        CTRL* p_next_next = p_next->p_bnext;
        mGlobalPool.remove(p_next);
        p_sblock->p_bnext = p_next_next;
        if (p_next_next != nullptr) {
            p_next_next->p_bprev = p_sblock;
        }
        p_sblock->used_block += p_next->used_block;
        p_next = p_next_next;
    }
    CTRL* p_prev = p_sblock->p_bprev;
    if (p_prev != nullptr && p_prev->used == 0 && p_prev->flag == 1 && p_prev->mgr_id == 0) {
        mGlobalPool.remove(p_prev);
        p_prev->p_bnext = p_next;
        if (p_next != nullptr) {
            p_next->p_bprev = p_prev;
        }
        p_prev->used_block += p_sblock->used_block;
        p_sblock = p_prev;
    }
    mGlobalPool.addSort(p_sblock);
}

void MtScalableAllocator::CTRLLIST::addSort(MtScalableAllocator::CTRL* p_ctrl) {
    if (p_head == nullptr) {
        addHead(p_ctrl);
        return;
    }
    if (p_ctrl->used_block >= p_tail->used_block) {
        addTail(p_ctrl);
        return;
    }
    if (p_ctrl->used_block <= p_head->used_block) {
        addHead(p_ctrl);
        return;
    }
    MtScalableAllocator::CTRL* p_next = p_head;
    do {
        p_next = p_next->getWNext();
        if (p_next == nullptr) {
            return;
        }
    } while (p_next->used_block < p_ctrl->used_block);
    MtScalableAllocator::CTRL* p_prev = p_next->getWPrev();
    p_ctrl->setWPrev(p_prev);
    p_ctrl->setWNext(p_next);
    p_prev->setWNext(p_ctrl);
    p_next->setWPrev(p_ctrl);
    block_available += p_ctrl->used_block;
    el_num++;
}

MtObject* MtVirtualExtendAllocator::MyDTI::newInstance() const {
    return new (16u) MtVirtualExtendAllocator;
}

void* MtVirtualExtendAllocator::memAlloc(size_t size, u32 align) {
    return memAlloc((size + 0xFFFFul) & 0xFFFFFFFFFFFF0000ul, 0x10000u, 0u, 0u);
}

void* MtVirtualExtendAllocator::memAllocLocked(size_t size, u32 align, size_t lock_size) {
    return memAlloc(size, align);
}

void* MtVirtualExtendAllocator::memAlloc(size_t size, u32 align, u32 user_tag) {
    return memAlloc((size + 0xFFFFul) & 0xFFFFFFFFFFFF0000ul, 0x10000u, user_tag, 0u);
}

void* MtScalableAllocator::memAlloc(size_t size, u32 align, u32 user_tag) {
    return memAlloc(size, align, user_tag, 0u);
}

void* MtVirtualExtendAllocator::memAlloc(size_t size, u32 align, u32 user_tag, u32 user_data) {
    return this->MtScalableAllocator::memAlloc((size + 0xFFFFul) & 0xFFFFFFFFFFFF0000ul, 0x10000u, user_tag, user_data);
}

void* MtVirtualExtendAllocator::memAlloc(size_t size, MtScalableAllocator::ManagerIndex mgr_idx, u32 align, u32 user_tag, u32 user_data) {
    return this->MtScalableAllocator::memAlloc((size + 0xFFFFul) & 0xFFFFFFFFFFFF0000ul, mgr_idx, 0x10000u, user_tag, user_data);
}

void MtVirtualExtendAllocator::memFree(void* addr) {
    if (addr == nullptr) {
        return;
    }
    memSize(addr);
    this->MtScalableAllocator::memFree(addr);
}

const MtDTI& MtScalableAllocator::getDTI() const {
    return MtScalableAllocator::DTI;
}

size_t MtScalableAllocator::memSize(void* addr) {
    return getCtrl(addr)->size;
}

const MtDTI& MtVirtualExtendAllocator::getDTI() const {
    return MtVirtualExtendAllocator::DTI;
}

MtScalableAllocator::MtScalableAllocator() {
}

inline void* MtScalableAllocator::memAllocMgr(MtScalableAllocator::MGR* p_mgr, size_t size, u32 align, u32 user_tag, u32 user_data, u32* err_code, bool global_search) {
    // unproven
    if (align < 16) {
        align = 16;
    }
    const u8 t1 = mDebugDataSize;
    const size_t t2 = align;
    const size_t t5 = (size + t2 + t1 + (t2 - 1)) & ~(t2 - 1);
    void* t3 = nullptr;
    p_mgr->cs.lock();
    CTRL* t4 = allocPool(p_mgr, t5, err_code, global_search);
    if (t4 != nullptr) {
        t4->size = size;
        t3 = reinterpret_cast<void*>((reinterpret_cast<uintptr>(t4 + 1) + (t2 - 1)) & ~(t2 - 1));
        static_cast<size_t*>(t3)[-1] = static_cast<u8*>(t3) - reinterpret_cast<u8*>(t4);
    }
    p_mgr->cs.unlock();
    return t3;
}

