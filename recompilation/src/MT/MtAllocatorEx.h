#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "MtAllocator.h"
#include "MtDTI.h"

// Forward declarations
class MtDTI;
class MtObject;

// Declarations
class MtExHeapAllocator;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = __uint64_t;

class MtExHeapAllocator : public MtAllocator
{
public:
    class MyDTI;
    struct HEAP_BLOCK_HEADER;
    struct HEAP_INFO;
    struct HEAP_HEADER;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct HEAP_BLOCK_HEADER
    {
    public:
        MtExHeapAllocator::HEAP_INFO* mpUsedTop;  // offset: 0x0
        MtExHeapAllocator::HEAP_INFO* mpEmptyTop;  // offset: 0x8
        MtExHeapAllocator::HEAP_INFO* mpEmptyEnd;  // offset: 0x10
        MtExHeapAllocator::HEAP_INFO* mpMemTop;  // offset: 0x18
        MtExHeapAllocator::HEAP_INFO* mpMemEnd;  // offset: 0x20
        size_t mTotalSize;  // offset: 0x28
        size_t mUsedSize;  // offset: 0x30
        size_t mMaxUsedSize;  // offset: 0x38
    };
public:
    struct HEAP_INFO
    {
    public:
        MtExHeapAllocator::HEAP_INFO* mpWorkBack;  // offset: 0x0
        MtExHeapAllocator::HEAP_INFO* mpWorkNext;  // offset: 0x8
        MtExHeapAllocator::HEAP_INFO* mpMemBack;  // offset: 0x10
        MtExHeapAllocator::HEAP_INFO* mpMemNext;  // offset: 0x18
        void* mpAdr;  // offset: 0x20
        u64 mSize : 40;  // offset: 0x28
        u64 mSizeDiff : 24;  // offset: 0x28
        u32 mUserData : 14;  // offset: 0x30
        u32 mbEmpty : 1;  // offset: 0x30
        u32 mbFront : 1;  // offset: 0x30
        u32 mSystemTag : 16;  // offset: 0x30
        u32 mHeapIndex : 16;  // offset: 0x34
        u32 mBlockIndex : 16;  // offset: 0x34
        u32 mUserTag;  // offset: 0x38
        u32 mCalledNo;  // offset: 0x3c
        u32 mCreateTime;  // offset: 0x40
    };
public:
    struct HEAP_HEADER
    {
    public:
        MtExHeapAllocator::HEAP_BLOCK_HEADER* mpHeapBlockHeader;  // offset: 0x0
        u32 mHeapBlockNum;  // offset: 0x8
        char mName[16];  // offset: 0xc
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    MtExHeapAllocator();
    MtExHeapAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u32 header_num, u16 attr);
    virtual ~MtExHeapAllocator();
    virtual void* memAlloc(size_t size, u32 align);  // vtable slot 8
    virtual void* memAlloc(size_t size, u32 align, u32 user_tag);  // vtable slot 9
    virtual void* memAlloc(size_t size, u32 align, u32 user_tag, u32 user_data);  // vtable slot 10
    virtual void* memAllocTail(size_t size, u32 align);  // vtable slot 11
    virtual void* memAllocTail(size_t size, u32 align, u32 user_tag);  // vtable slot 12
    virtual void* memAllocTail(size_t size, u32 align, u32 user_tag, u32 user_data);  // vtable slot 13
    virtual void memFree(void* padr);  // vtable slot 14
    virtual size_t memSize(void* padr);  // vtable slot 15
    u32 memHeapIndex(void* padr);
    u32 memHeapBlockIndex(void* padr);
    virtual size_t getMaxAvailSize();  // vtable slot 7
    bool createHeap(MT_CTSTR name, u32 size, u32 num);
    bool releaseHeap(u32 heap_index);
    bool releaseHeapAll();
    u32 getHeapIndex(MT_CTSTR name);
    u32 getEmptyHeapBlockIndex(u32 heap_index);
    u32 getNowHeapIndex();
    u32 getNowHeapBlockIndex();
    bool setAllocTargetFromHeapBlock(u32 heap_index, u32 block_index);
    void removeAllocTargetFromHeap();
    bool isEmptyFromHeap(u32 heap_index);
    bool isEmptyFromHeapBlock(u32 heap_index, u32 block_index);
    bool isUsedDefaultHeap();
    size_t getMemorySize(const MtDTI& dti);
    size_t getMemorySize(u32 user_tag);
protected:
    HEAP_BLOCK_HEADER* getHeapBlockHeader(u32 heap_index, u32 block_index);
protected:
    void* mpBuffer;  // offset: 0x68
    HEAP_BLOCK_HEADER mDefaultHeap;  // offset: 0x70
    HEAP_HEADER* mpHeapHeader;  // offset: 0xb0
    u32 mHeapNum;  // offset: 0xb8
    u32 mHeapIndex;  // offset: 0xbc
    u32 mBlockIndex;  // offset: 0xc0
    u32 mSystemTag;  // offset: 0xc4
    u32 mCalledNo;  // offset: 0xc8
public:
    static const u32 DEFAULT_INDEX = 65535;
    static MyDTI DTI;
};

inline void* MtExHeapAllocator::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "MtMemoryAllocator.h"

inline void MtExHeapAllocator::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::MtExHeapAllocator::DTI)->memFree(p_addr);
}
