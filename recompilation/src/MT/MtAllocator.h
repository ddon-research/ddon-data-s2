#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "MtDTI.h"
#include "MtObject.h"
#include "MtSynchronize.h"

// Forward declarations
class MtCriticalSection;
class MtDTI;
class MtExHeapAllocator;
class MtMemory;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtScalableAllocator;
class MtUI;
class cSystem;
class sMain;

// Declarations
class MtAllocator;
class MtBlockAllocator;
class MtDefaultAllocator;
class MtHeapAllocator;
class MtVirtualAllocator;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using __uintptr_t = __uint64_t;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = __uint64_t;
using u8 = unsigned char;
using uintptr = __uintptr_t;

class MtAllocator : public MtObject
{
    friend class MtBlockAllocator;
    friend class MtDefaultAllocator;
    friend class MtExHeapAllocator;
    friend class MtHeapAllocator;
    friend class MtMemory;
    friend class MtScalableAllocator;
    friend class MtVirtualAllocator;
    friend class cSystem;
    friend class sMain;
public:
    enum TYPE
    {
        TYPE_VIRTUAL = 0,
        TYPE_VIRTUAL64KB = 1,
        TYPE_PHYSICAL = 2,
        TYPE_PHYSICAL64KB = 3,
        TYPE_PHYSICAL16MB = 4,
        TYPE_DEVELOP = 5,
        TYPE_CACHE = 6,
        TYPE_SHARED = 7,
        TYPE_ONION = 8,
        TYPE_GARLIC = 9,
        TYPE_ADDR32BIT = 10,
        TYPE_UNKNOWN = 65535,
    };
    enum ATTR
    {
        ATTR_READONLY = 1,
        ATTR_THREADSAFE = 2,
        ATTR_JOBSAFE = 4,
        ATTR_FAST_STACKWALK = 8,
        ATTR_TRACE = 16,
        ATTR_DEBUG = 32,
        ATTR_MEMORYFILL = 64,
        ATTR_ZEROCLEAR = 128,
        ATTR_ERR = 65535,
    };
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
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
    virtual ~MtAllocator();
    virtual void initializeAllocator(MT_CTSTR name, TYPE type, size_t size, u16 attr);  // vtable slot 6
    void acquireThreadOwnership();
    void releaseThreadOwnership();
    MT_CTSTR getName() const;
    TYPE getType() const;
    void setAttribute(u32 attr);
    u32 getAttribute() const;
    static void setJobSafe(bool f);
    static u32 getAllocatorType(MT_CTSTR type);
    static u32 getAllocatorPageSize(MT_CTSTR type);
    static u32 getAllocatorAttr(MT_CTSTR attr);
    bool isThreadSafe() const;
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    size_t getTotalSize() const;
    size_t getUsedSize() const;
    size_t getAvailSize() const;
    virtual size_t getMaxAvailSize();  // vtable slot 7
    size_t getMaxUsedSize() const;
    virtual void* memAlloc(size_t, u32) = 0;  // vtable slot 8
    virtual void* memAlloc(size_t, u32, u32) = 0;  // vtable slot 9
    virtual void* memAlloc(size_t, u32, u32, u32) = 0;  // vtable slot 10
    virtual void* memAllocTail(size_t size, u32 align);  // vtable slot 11
    virtual void* memAllocTail(size_t size, u32 align, u32 user_tag);  // vtable slot 12
    virtual void* memAllocTail(size_t size, u32 align, u32 user_tag, u32 user_data);  // vtable slot 13
    virtual void memFree(void*) = 0;  // vtable slot 14
    virtual size_t memSize(void*) = 0;  // vtable slot 15
protected:
    static void setMemoryLeakFlag(u32 alloc_idx);
    MtAllocator();
    bool isOwnerThread();
    void lock();
    void unlock();
    void setDmy(u32);
    void createInformationProperty(MtPropertyList& s);
    void createAttributeProperty(MtPropertyList& s);
    void createStatisticProperty(MtPropertyList& s);
    void createMapProperty(MtPropertyList& s);
    u32 getAllocatorIndex() const;
    void setAllocatorIndex(u32 alloc_idx);
protected:
    size_t mUsedSize;  // offset: 0x8
    size_t mMaxUsedSize;  // offset: 0x10
    size_t mTotalSize;  // offset: 0x18
private:
    MT_CHAR mNameStr[32];  // offset: 0x20
    MT_CTSTR mName;  // offset: 0x40
    u16 mType;  // offset: 0x48
    u16 mAttr;  // offset: 0x4a
    uintptr mOwner;  // offset: 0x50
    MtCriticalSection mCS;  // offset: 0x58
    u32 mAllocatorIndex;  // offset: 0x60
public:
    static MyDTI DTI;
protected:
    static bool mJobSafe;
};

class MtBlockAllocator : public MtAllocator
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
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
    virtual ~MtBlockAllocator();
    virtual void initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u16 attr);  // vtable slot 6
    virtual void initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u32 block_size, u16 attr);  // vtable slot 16
    static MtBlockAllocator* createAllocator(MT_CTSTR, MtAllocator::TYPE, size_t, u16);
    static MtBlockAllocator* createAllocator(MT_CTSTR, MtAllocator::TYPE, size_t, u32, u16);
    virtual void* memAlloc(size_t size, u32 align);  // vtable slot 8
    virtual void* memAlloc(size_t size, u32 align, u32 user_tag);  // vtable slot 9
    virtual void* memAlloc(size_t size, u32 align, u32 user_tag, u32 user_data);  // vtable slot 10
    virtual void memFree(void* padr);  // vtable slot 14
    virtual size_t memSize(void* padr);  // vtable slot 15
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    MtBlockAllocator();
private:
    u8* mpBuffer;  // offset: 0x68
    size_t mBlockSize;  // offset: 0x70
    size_t mBlockNum;  // offset: 0x78
    size_t mEmptyPt;  // offset: 0x80
    u8* * mpEmptyBlock;  // offset: 0x88
public:
    static MyDTI DTI;
};

class MtDefaultAllocator : public MtAllocator
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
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
    MtDefaultAllocator();
    virtual ~MtDefaultAllocator();
    virtual void initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u16 attr);  // vtable slot 6
    virtual void* memAlloc(size_t size, u32 align);  // vtable slot 8
    virtual void* memAlloc(size_t size, u32 align, u32 user_tag);  // vtable slot 9
    virtual void* memAlloc(size_t size, u32 align, u32 user_tag, u32 user_data);  // vtable slot 10
    virtual void memFree(void* padr);  // vtable slot 14
    virtual size_t memSize(void* padr);  // vtable slot 15
public:
    static MyDTI DTI;
};

class MtHeapAllocator : public MtAllocator
{
public:
    class MyDTI;
    struct HEAP_INFO;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct HEAP_INFO
    {
    public:
        MtHeapAllocator::HEAP_INFO* pBack_work;  // offset: 0x0
        MtHeapAllocator::HEAP_INFO* pNext_work;  // offset: 0x8
        MtHeapAllocator::HEAP_INFO* pBack_spare;  // offset: 0x10
        MtHeapAllocator::HEAP_INFO* pNext_spare;  // offset: 0x18
        size_t Use_block;  // offset: 0x20
        size_t Spare_block;  // offset: 0x28
        u32 Align_size : 16;  // offset: 0x30
        u32 Size_diff : 16;  // offset: 0x30
        u32 Called_no;  // offset: 0x34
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
    virtual ~MtHeapAllocator();
    virtual void initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u16 attr);  // vtable slot 6
    static MtHeapAllocator* createAllocator(MT_CTSTR, MtAllocator::TYPE, size_t, u16);
    static MtHeapAllocator* createAllocator(MT_CTSTR, MtAllocator::TYPE, u32);
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void* memAlloc(size_t size, u32 align_mask);  // vtable slot 8
    virtual void* memAlloc(size_t size, u32 align, u32 user_tag);  // vtable slot 9
    virtual void* memAlloc(size_t size, u32 align, u32 user_tag, u32 user_data);  // vtable slot 10
    virtual void memFree(void* pWork);  // vtable slot 14
    virtual size_t memSize(void* pMem);  // vtable slot 15
    virtual size_t getMaxAvailSize();  // vtable slot 7
    const HEAP_INFO* getHeapInfo();
    void setBreakNo(u32);
    static void traceInitialize();
    static void traceTerminate();
protected:
    MtHeapAllocator();
private:
    void addSpareLink(HEAP_INFO* pWork);
    s32 getExponent(u64 n);
private:
    HEAP_INFO* mpHead;  // offset: 0x68
    HEAP_INFO mSpare_head[18];  // offset: 0x70
    size_t mRealSize;  // offset: 0x460
    u32 mBreakNo;  // offset: 0x468
public:
    static const s32 HEAP_SHIFT = 4;
    static const s32 HEAP_BLOCK = 16;
    static const s32 EXP_LIMIT = 16;
    static const s32 SPARE_HEAD_MAX = 17;
    static const s32 SPARE_HEAD_NUM = 18;
    static const s32 EXP_LIMIT_VALUE = 65536;
    static MyDTI DTI;
};

class MtVirtualAllocator : public MtAllocator
{
public:
    class MyDTI;
    struct HEAP_INFO;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct HEAP_INFO
    {
    public:
        MtVirtualAllocator::HEAP_INFO* mpPreviousHeap;  // offset: 0x0
        MtVirtualAllocator::HEAP_INFO* mpNextHeap;  // offset: 0x8
        MtVirtualAllocator::HEAP_INFO* mpPreviousSpare;  // offset: 0x10
        MtVirtualAllocator::HEAP_INFO* mpNextSpare;  // offset: 0x18
        size_t mUsedBlock;  // offset: 0x20
        size_t mSpareBlock;  // offset: 0x28
        u32 mCalledNo;  // offset: 0x30
        MtVirtualAllocator::HEAP_INFO* mpHeader;  // offset: 0x38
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
    virtual ~MtVirtualAllocator();
    virtual void initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u16 attr);  // vtable slot 6
    virtual void initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t p_size, size_t v_size);  // vtable slot 16
    static MtVirtualAllocator* createAllocator(MT_CTSTR, MtAllocator::TYPE, size_t, u16);
    static MtVirtualAllocator* createAllocator(MT_CTSTR, MtAllocator::TYPE, size_t, size_t);
    virtual void* memAlloc(size_t size, u32 align);  // vtable slot 8
    virtual void* memAlloc(size_t size, u32 align, u32 user_tag);  // vtable slot 9
    virtual void* memAlloc(size_t size, u32 align, u32 user_tag, u32 user_data);  // vtable slot 10
    virtual void memFree(void* padrs);  // vtable slot 14
    virtual size_t memSize(void* padrs);  // vtable slot 15
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    const HEAP_INFO* getHeapInfo() const;
    u32 getVirtualSize() const;
protected:
    MtVirtualAllocator();
private:
    HEAP_INFO* findSpare(size_t block, u32 align);
    void addSpareLink(HEAP_INFO* sp);
    void removeSpareLink(HEAP_INFO* sp);
    bool commitPhysical(const void* p, size_t size);
    void decommitPhysical(const void* p, size_t size);
private:
    void* mpVirtualAddress;  // offset: 0x68
    HEAP_INFO* mpHead;  // offset: 0x70
    HEAP_INFO mSpareHead[18];  // offset: 0x78
    u32 mCalledNo;  // offset: 0x4f8
    u32* mpCommitFlag;  // offset: 0x500
    u32 mPhysicalSize;  // offset: 0x508
    u32 mVirtualSize;  // offset: 0x50c
    u32 mMaxPhysicalPageNum;  // offset: 0x510
    u32 mUsedPhysicalPageNum;  // offset: 0x514
public:
    static const u32 MT_PAGE_SHIFT = 16;
    static const u32 MT_PAGE_SIZE = 65536;
    static const u32 HEAP_SHIFT = 4;
    static const u32 HEAP_BLOCK = 16;
    static const u32 EXP_LIMIT = 16;
    static const u32 SPARE_HEAD_MAX = 17;
    static const u32 SPARE_HEAD_NUM = 18;
    static MyDTI DTI;
};

inline void* MtAllocator::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline size_t MtAllocator::getTotalSize() const {
    return this->mTotalSize;
}

inline size_t MtAllocator::getUsedSize() const {
    return this->mUsedSize;
}

inline size_t MtAllocator::getAvailSize() const {
    return this->mTotalSize - this->mUsedSize;
}

inline void* MtBlockAllocator::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* MtDefaultAllocator::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtDefaultAllocator::~MtDefaultAllocator() {
}

inline void* MtHeapAllocator::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* MtVirtualAllocator::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtAllocator::MtAllocator() {
    // unproven
}

inline MT_CTSTR MtAllocator::getName() const {
    return mName;
}

inline MtAllocator::TYPE MtAllocator::getType() const {
    return static_cast<TYPE>(mType);
}

inline void MtAllocator::lock() {
    if ((mAttr & ATTR_THREADSAFE) != 0 || (mJobSafe && (mAttr & ATTR_JOBSAFE) != 0)) {
        mCS.lock();
    }
}

inline void MtAllocator::setAllocatorIndex(u32 alloc_idx) {
    mAllocatorIndex = alloc_idx;
}

inline void MtAllocator::unlock() {
    if ((mAttr & ATTR_THREADSAFE) != 0 || (mJobSafe && (mAttr & ATTR_JOBSAFE) != 0)) {
        mCS.unlock();
    }
}

inline MtBlockAllocator::MtBlockAllocator() {
    // unproven
}

inline MtHeapAllocator::MtHeapAllocator() {
    // unproven
}

inline s32 MtHeapAllocator::getExponent(u64 n) {
    // unproven
    union {
        float f;
        u32 i;
    } exchange;
    exchange.f = static_cast<float>(n);
    return static_cast<s32>(exchange.i >> 23) - 127;
}

inline MtVirtualAllocator::MtVirtualAllocator() {
    // unproven
}
