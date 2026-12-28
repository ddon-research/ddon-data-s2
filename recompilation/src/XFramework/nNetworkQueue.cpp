// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <sce_atomic.h>
#include <stdlib.h>
#include <string.h>
#include "nNetworkQueue.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtStream.h"
#include "../MT/MtSynchronize.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* nNetwork::BlockPool::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::BlockPool;
}

nNetwork::BlockPool::BlockPool() {
    mpPoolAllocator = nullptr;
    mAutoFree = false;
    mHead = 0;
    mTail = 0;
    mPoolSize = 0;
    mPoolCount = 0;
    mpBlock = nullptr;
    mpPool = nullptr;
}

nNetwork::BlockPool::~BlockPool() {
    if (mpPool != nullptr) {
        final();
    }
}

void nNetwork::BlockPool::final() {
    if (mAutoFree) {
        mpPoolAllocator->memFree(mpPool);
    }
    mpPool = nullptr;
    mAutoFree = false;
    mHead = 0;
    mTail = 0;
    mPoolSize = 0;
    mPoolCount = 0;
    mpBlock = nullptr;
    mpPoolAllocator = nullptr;
}

void nNetwork::BlockPool::createProperty(MtPropertyList& s) {
}

void nNetwork::BlockPool::init(MtAllocator* alloc, u32 pool_size) {
    if (mpPool != nullptr || alloc == nullptr) {
        return;
    }
    void* pool_ptr = alloc->memAlloc(pool_size, 16);
    init(pool_ptr, pool_size);
    if (mpPool != nullptr) {
        mpPoolAllocator = alloc;
        mAutoFree = true;
    }
}

void* nNetwork::BlockPool::allocate() {
    MtAutoCriticalSection acs(&mCSAlloc);
    if (mHead == mTail) {
        return nullptr;
    }
    u32* list = static_cast<u32*>(mpPool);
    u32 block = list[mHead];
    mHead = (mHead + 1) % mPoolCount;
    return static_cast<char*>(mpBlock) + block * BLOCK_SIZE;
}

void nNetwork::BlockPool::free(void* pblock) {
    MtAutoCriticalSection acs(&mCSFree);
    u32* list = static_cast<u32*>(mpPool);
    u32 block = static_cast<u32>(reinterpret_cast<uintptr_t>(pblock) - reinterpret_cast<uintptr_t>(mpBlock)) / BLOCK_SIZE;
    list[mTail] = block;
    mTail = (mTail + 1) % mPoolCount;
}

MtObject* nNetwork::BlockBuffer::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::BlockBuffer;
}

nNetwork::BlockBuffer::~BlockBuffer() {
    mHead = mTail;
    adjust(0u);
}

void nNetwork::BlockBuffer::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mBlockMax", &mBlockMax, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, "Length", reinterpret_cast<MT_MFUNC>(&::nNetwork::BlockBuffer::length), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

u32 nNetwork::BlockBuffer::length() const {
    return (((mBlockMax * 1024u) + mTail) - mHead) % (mBlockMax * 1024u);
}

void nNetwork::BlockBuffer::init(nNetwork::BlockPool* pool, u32 block_max, void* * block_list) {
    mpPool = pool;
    mBlockMax = block_max;
    mBlockList = block_list;
    if (mBlockList == nullptr) {
        mBlockList = static_cast<void**>(mpPool->allocate());
        mBlockMax = BlockPool::BLOCK_SIZE / sizeof(void*);
    }
    for (u32 i = 0; i < mBlockMax; i++) {
        mBlockList[i] = nullptr;
    }
}

bool nNetwork::BlockBuffer::adjust(u32 data_size) {
    if (mBlockMax == 0) {
        return false;
    }
    u32 newhead = (mHead / BlockPool::BLOCK_SIZE) % mBlockMax;
    u32 newtail = mBlockTail;
    if (data_size != 0) {
        u32 blocknum = (length() + data_size) / BlockPool::BLOCK_SIZE + 2;
        if (mBlockMax <= blocknum) {
            return false;
        }
        if (mBlockList[((mTail + data_size) / BlockPool::BLOCK_SIZE) % mBlockMax] == nullptr) {
            newtail = ((mTail + data_size) / BlockPool::BLOCK_SIZE + 1) % mBlockMax;
        }
    }
    for (; newtail != mBlockTail; mBlockTail = (mBlockTail + 1) % mBlockMax) {
            if (mBlockHead == newhead) {
                void* block = mpPool->allocate();
                if (block == nullptr) {
                    return false;
                }
                mBlockList[mBlockTail] = block;
            } else {
                void* temp = mBlockList[mBlockHead];
                mBlockList[mBlockHead] = nullptr;
                mBlockList[mBlockTail] = temp;
                mBlockHead = (mBlockHead + 1) % mBlockMax;
            }
    }
    while (mBlockHead != newhead) {
        mpPool->free(mBlockList[mBlockHead]);
        mBlockList[mBlockHead] = nullptr;
        mBlockHead = (mBlockHead + 1) % mBlockMax;
    }
    if (data_size == 0 && mHead == mTail) {
        while (mBlockList[mBlockHead] != nullptr) {
            mpPool->free(mBlockList[mBlockHead]);
            mBlockList[mBlockHead] = nullptr;
            mBlockHead = (mBlockHead + 1) % mBlockMax;
        }
        mBlockHead = 0;
        mBlockTail = 0;
        mHead = 0;
        mTail = 0;
    }
    return true;
}

bool nNetwork::BlockBuffer::empty() const {
    return mHead == mTail;
}

MtObject* nNetwork::BlockQueue::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::BlockQueue;
}

void nNetwork::BlockQueue::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetwork::BlockQueue::DTI)->memFree(p_addr);
}

nNetwork::BlockQueue::BlockQueue() {
    mTail = 0;
    mBlockTail = 0;
    mHead = 0;
    mBlockMax = 0;
    mBlockHead = 0;
    mBlockList = nullptr;
    mpPool = nullptr;
    mCount = 0;
    mIndex = -1;
    mSeek = 0;
}

void nNetwork::BlockQueue::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mBlockMax", &mBlockMax, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, "Length", reinterpret_cast<MT_MFUNC>(&::nNetwork::BlockBuffer::length), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), "mCount", &mCount, 1u, 0u);
}

bool nNetwork::BlockQueue::push(const void* data_ptr, u32 data_size) {
    if (!BlockBuffer::adjust(data_size + sizeof(data_size))) {
        return false;
    }
    BlockBuffer::push(&data_size, sizeof(data_size));
    BlockBuffer::push(data_ptr, data_size);
    ::sceAtomicIncrement32(&mCount);
    return true;
}

bool nNetwork::BlockQueue::adjust(u32 total, u32 num) {
    return this->::nNetwork::BlockBuffer::adjust(total + (num * 4u));
}

bool nNetwork::BlockQueue::shift(void* data_ptr, u32& data_size) {
    if (mCount == 0) {
        return false;
    }
    seek(0);
    if (mIndex < 0) {
        return false;
    }
    if (static_cast<u32>(mSeekLength) < data_size) {
        data_size = mSeekLength;
    }
    if (data_ptr != nullptr) {
        read(data_ptr, data_size, mSeek + 4);
    }
    BlockBuffer::shift(nullptr, 4);
    BlockBuffer::shift(nullptr, data_size);
    sceAtomicDecrement32(&mCount);
    mIndex = -1;
    return true;
}

s32 nNetwork::BlockQueue::seek(u32 index) {
    if (index >= static_cast<u32>(mCount)) {
        mIndex = -1;
        return -1;
    }
    if (static_cast<u32>(mIndex) > index) {
        mIndex = -1;
    }
    if (mIndex == -1) {
        mIndex = 0;
        mSeek = mHead;
        read(&mSeekLength, sizeof(mSeekLength), mSeek);
    }
    while (static_cast<u32>(mIndex) != index) {
        mSeek = mSeek + mSeekLength + 4;
        read(&mSeekLength, sizeof(mSeekLength), mSeek);
        mIndex++;
    }
    return mSeekLength;
}

bool nNetwork::BlockQueue::peek(void* data_ptr, u32& data_size) const {
    if (mIndex < 0) {
        return false;
    }
    if (static_cast<u32>(mSeekLength) < data_size) {
        data_size = mSeekLength;
    }
    if (data_ptr != nullptr) {
        read(data_ptr, data_size, mSeek + 4);
    }
    return true;
}

bool nNetwork::BlockQueue::shift() {
    u32 data_size;
    if (mCount == 0) {
        return false;
    }
    seek(0);
    BlockBuffer::shift(&data_size, sizeof(data_size));
    BlockBuffer::shift(nullptr, data_size);
    sceAtomicDecrement32(&mCount);
    mIndex = -1;
    return true;
}

bool nNetwork::BlockQueue::peek(MtStream& stream) const {
    if (mIndex < 0) {
        return false;
    }
    read(stream, mSeekLength, mSeek + 4);
    return true;
}

bool nNetwork::BlockQueue::overwrite(const void* data_ptr, u32& data_size) {
    if (mIndex < 0) {
        return false;
    }
    u32 length = 0;
    read(&length, sizeof(length), mSeek);
    if (length < data_size) {
        return false;
    }
    write(data_ptr, data_size, mSeek + sizeof(length));
    return true;
}

void nNetwork::BlockQueue::clear() {
    mCount = 0;
    mIndex = -1;
    mSeek = 0;
    mHead = mTail;
    this->::nNetwork::BlockBuffer::adjust(0u);
}

const MtDTI& nNetwork::BlockBuffer::getDTI() const {
    return nNetwork::BlockBuffer::DTI;
}

const MtDTI& nNetwork::BlockPool::getDTI() const {
    return nNetwork::BlockPool::DTI;
}

const MtDTI& nNetwork::BlockQueue::getDTI() const {
    return nNetwork::BlockQueue::DTI;
}

inline nNetwork::BlockPool::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::BlockPool::MyDTI nNetwork::BlockPool::DTI("nNetwork::BlockPool", &::MtObject::DTI, 72ul, 0u, 0u);

inline nNetwork::BlockBuffer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::BlockBuffer::MyDTI nNetwork::BlockBuffer::DTI("nNetwork::BlockBuffer", &::MtObject::DTI, 48ul, 0u, 0u);

inline nNetwork::BlockQueue::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::BlockQueue::MyDTI nNetwork::BlockQueue::DTI("nNetwork::BlockQueue", &::nNetwork::BlockBuffer::DTI, 64ul, 0u, 0u);

inline bool nNetwork::BlockBuffer::push(const void* data_ptr, u32 data_size) {
    if (data_ptr == nullptr) {
        return false;
    }
    if (!adjust(data_size)) {
        return false;
    }
    write(data_ptr, data_size, mTail);
    mTail = (mTail + data_size) % (mBlockMax * 1024);
    return true;
}

inline void nNetwork::BlockBuffer::read(void* data_ptr, u32 data_size, u32 seek) const {
    // unproven
    while (data_size != 0) {
        u32 block = seek / 1024;
        u32 offset = seek % 1024;
        const unsigned char* src = static_cast<const unsigned char*>(mBlockList[block % mBlockMax]);
        u32 size = 1024 - offset;
        if (size >= data_size) {
            size = data_size;
        }
        memcpy(data_ptr, src + offset, size);
        data_ptr = static_cast<unsigned char*>(data_ptr) + size;
        data_size -= size;
        seek += size;
    }
}

inline void nNetwork::BlockBuffer::read(MtStream& stream, u32 data_size, u32 seek) const {
    while (data_size != 0) {
        u32 block = seek / 1024;
        u32 offset = seek % 1024;
        const unsigned char* src = static_cast<const unsigned char*>(mBlockList[block % mBlockMax]);
        u32 size = 1024 - offset;
        if (size >= data_size) {
            size = data_size;
        }
        stream.write(src + offset, size);
        seek += size;
        data_size -= size;
    }
}

inline bool nNetwork::BlockBuffer::shift(void* data_ptr, u32 data_size) {
    // unproven
    u32 max_length = mBlockMax * 1024;
    if ((mTail + max_length - mHead) % max_length < data_size) {
        return false;
    }
    if (data_ptr != nullptr) {
        read(data_ptr, data_size, mHead);
    }
    mHead = (mHead + data_size) % (mBlockMax * 1024);
    return true;
}

inline void nNetwork::BlockBuffer::write(const void* data_ptr, u32 data_size, u32 seek) {
    while (data_size != 0) {
        u32 block = seek / 1024;
        u32 offset = seek % 1024;
        unsigned char* dst = static_cast<unsigned char*>(mBlockList[block % mBlockMax]);
        u32 size = 1024 - offset;
        if (size >= data_size) {
            size = data_size;
        }
        memcpy(dst + offset, data_ptr, size);
        data_ptr = static_cast<const unsigned char*>(data_ptr) + size;
        seek = (seek + size) % (mBlockMax * 1024);
        data_size -= size;
    }
}

inline void nNetwork::BlockPool::init(void* pool_ptr, u32 pool_size) {
    if (mpPool != nullptr) {
        return;
    }
    mpPool = pool_ptr;
    mPoolSize = pool_size;
    mPoolCount = pool_size / 1024;
    mHead = 0;
    mTail = 0;
    u32* list = static_cast<u32*>(pool_ptr);
    mpBlock = reinterpret_cast<void*>((reinterpret_cast<size_t>(list + mPoolCount) + 15) & ~static_cast<size_t>(15));
    u32 num = (static_cast<char*>(pool_ptr) + pool_size - static_cast<char*>(mpBlock)) / 1024;
    for (u32 i = 0; i < num; i++) {
        list[mTail++] = i;
    }
}

