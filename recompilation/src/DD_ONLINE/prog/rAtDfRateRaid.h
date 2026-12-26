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
class cAtDfRateRaid;
class rAtDfRateRaid;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cAtDfRateRaid : public MtObject
{
public:
    enum ResStatus
    {
        DATA_VERSION = 17,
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
    cAtDfRateRaid();
    virtual ~cAtDfRateRaid() {}
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    f32 mAttack;  // offset: 0x8
    f32 mAtDfRate;  // offset: 0xc
    static MyDTI DTI;
};

class rAtDfRateRaid : public rTbl2<cAtDfRateRaid>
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
    virtual bool loadData(MtDataReader& in, cAtDfRateRaid* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

inline void* cAtDfRateRaid::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cAtDfRateRaid::cAtDfRateRaid() {
    this->mAttack = 0.0f;
    this->mAtDfRate = 0.0f;
}

inline void* rAtDfRateRaid::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cAtDfRateRaid::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAtDfRateRaid::DTI)->memFree(p_addr);
}

inline void* cAtDfRateRaid::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cAtDfRateRaid::DTI)->memAlloc(sz, align, ::cAtDfRateRaid::DTI.::MtDTI::getID());
}

inline void* cAtDfRateRaid::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cAtDfRateRaid::DTI)->memAlloc(sz, align, ::cAtDfRateRaid::DTI.::MtDTI::getID());
}

inline void cAtDfRateRaid::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAtDfRateRaid::DTI)->memFree(p_addr);
}

inline void* rAtDfRateRaid::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAtDfRateRaid::DTI)->memAlloc(sz, align, ::rAtDfRateRaid::DTI.::MtDTI::getID());
}

inline void rAtDfRateRaid::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAtDfRateRaid::DTI)->memFree(p_addr);
}
