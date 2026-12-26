#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "MtDTI.h"
#include "MtObject.h"
#include "MtProperty.h"

#include "MtSynchronize.h"
#include "MtMemoryAllocator.h"
#include "MtAllocator.h"

// Forward declarations
class MtAllocator;
class MtCriticalSection;
class MtDTI;
class MtProperty;
namespace nPrim { class PrimVertex; }

// Declarations
class MtPropertyList;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;

class MtPropertyList : public MtObject
{
    friend class nPrim::PrimVertex;
public:
    class MyDTI;
    struct poolChain;
    class Iterator;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct poolChain
    {
    public:
        MtProperty* pPool;  // offset: 0x0
        u16 poolPt;  // offset: 0x8
        u16 poolSize;  // offset: 0xa
        MtPropertyList::poolChain* pPrev;  // offset: 0x10
        MtPropertyList::poolChain* pNext;  // offset: 0x18
    };
public:
    class Iterator
    {
    public:
        Iterator(MtProperty* pe);
        operator MtProperty *();
        s32 getIndex();
        MtProperty* operator++(int);
        MtProperty* operator++();
    private:
        MtProperty* mpElement;  // offset: 0x0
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
    MtPropertyList();
    MtPropertyList(MtProperty* prop);
    MtPropertyList(const MtPropertyList& s);
    const MtPropertyList& operator=(const MtPropertyList& s);
    virtual ~MtPropertyList();
    MtProperty* find(MtProperty::TYPE type, MT_CTSTR name) const;
    MtProperty* find(MT_CTSTR name) const;
    MtProperty* operator[](int index);
    void clear();
    u32 length();
    MtProperty* begin() const;
    MtProperty* end() const;
    MtProperty* insert(const MtProperty& prop, MtProperty* ptarget);
    MtProperty* insert(MtPropertyList& ss, MtProperty* ptarget);
    void remove(MtProperty* pp);
    void trace();
    static u32 getMaxUsed();
    static void releaseElementPool();
    void operator<<(const MtProperty& prop);
    void operator<<(s32);
    MtProperty* insert(s32);
    void add(const MtProperty& prop);
private:
    poolChain* allocateChain(u16 allocateSize);
    MtProperty* newElement();
private:
    MtProperty* mpElement;  // offset: 0x8
public:
    static MyDTI DTI;
private:
    static const u16 BASE_ELEMENTPOOL = 2048;
    static const u16 INCR_ELEMENTPOOL = 1024;
    static MtProperty* mpEmpty;
    static poolChain* mpPool;
    static MtProperty mBasePool[2048];
    static poolChain mBaseChain;
    static u32 mMaxUsed;
    static MtCriticalSection mCS;
};

inline void* MtPropertyList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtPropertyList::poolChain* MtPropertyList::allocateChain(u16 allocateSize) {
    poolChain* pc = static_cast<poolChain*>(MtMemoryAllocator::getAllocator(MtPropertyList::DTI)->memAlloc(sizeof(poolChain) + sizeof(MtProperty) * allocateSize, 16u));
    pc->pPool = reinterpret_cast<MtProperty*>(pc + 1);
    pc->poolPt = 0;
    pc->poolSize = allocateSize;
    pc->pNext = nullptr;
    pc->pPrev = nullptr;
    return pc;
}

inline void MtPropertyList::add(const MtProperty& prop) {
    MtProperty* p = newElement();
    *p = prop;
    p->mpPrev = nullptr;
    p->mpNext = nullptr;
    if (mpElement != nullptr) {
        mpElement->mpNext = p;
        p->mpPrev = mpElement;
    }
    mpElement = p;
}

inline void MtPropertyList::operator<<(const MtProperty& prop) {
    add(prop);
}

// Included after the classes: the generic bodies below need these complete.
#include "MtAllocator.h"
#include "MtMemoryAllocator.h"

inline MtAllocator* MtPropertyList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::MtPropertyList::DTI);
}

inline MtPropertyList::Iterator::Iterator(MtProperty* pe) : mpElement(pe) {
}

inline MtPropertyList::Iterator::operator MtProperty *() {
    // unproven
    return mpElement;
}

inline MtProperty* MtPropertyList::Iterator::operator++(int) {
    // unproven
    MtProperty* t1 = mpElement;
    mpElement = mpElement->getNext();
    return t1;
}

inline MtProperty* MtPropertyList::Iterator::operator++() {
    // unproven
    return mpElement = mpElement->getNext();
}

inline void* MtPropertyList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::MtPropertyList::DTI)->memAlloc(sz, align, ::MtPropertyList::DTI.::MtDTI::mID);
}

inline void MtPropertyList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::MtPropertyList::DTI)->memFree(p_addr);
}
