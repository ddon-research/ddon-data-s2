#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "rTbl2.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtObject;
class MtPropertyList;

// Declarations
class cCraftElementExpData;
class rCraftElementExp;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

class cCraftElementExpData : public MtObject
{
    friend class rCraftElementExp;
public:
    enum ResStatus
    {
        DATA_VERSION = 1,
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
    cCraftElementExpData();
    virtual ~cCraftElementExpData() {}
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    u64 getExp();
    u32 getPrice();
private:
    u64 mExp;  // offset: 0x8
    u32 mPrice;  // offset: 0x10
public:
    static MyDTI DTI;
};

class rCraftElementExp : public rTbl2<cCraftElementExpData>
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
    virtual bool loadData(MtDataReader& in, cCraftElementExpData* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

inline void* cCraftElementExpData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cCraftElementExpData::cCraftElementExpData() {
    this->mExp = 0;
    this->mPrice = 0;
}

inline u32 cCraftElementExpData::getPrice() {
    return this->mPrice;
}

inline void* rCraftElementExp::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline u64 cCraftElementExpData::getExp() {
    return this->mExp;
}

inline void cCraftElementExpData::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCraftElementExpData::DTI)->memFree(p_addr);
}

inline void* cCraftElementExpData::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCraftElementExpData::DTI)->memAlloc(sz, align, ::cCraftElementExpData::DTI.::MtDTI::getID());
}

inline void* cCraftElementExpData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCraftElementExpData::DTI)->memAlloc(sz, align, ::cCraftElementExpData::DTI.::MtDTI::getID());
}

inline void cCraftElementExpData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCraftElementExpData::DTI)->memFree(p_addr);
}

inline void* rCraftElementExp::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rCraftElementExp::DTI)->memAlloc(sz, align, ::rCraftElementExp::DTI.::MtDTI::getID());
}

inline void rCraftElementExp::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rCraftElementExp::DTI)->memFree(p_addr);
}
