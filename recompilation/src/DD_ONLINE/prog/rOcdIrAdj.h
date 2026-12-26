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
class sObjCondition;

// Declarations
class cOcdIrAdj;
class cOcdIrAdjPL;
class rOcdIrAdj;
class rOcdIrAdjPL;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cOcdIrAdj : public MtObject
{
    friend class rOcdIrAdj;
public:
    enum RES_STATUS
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
    cOcdIrAdj();
    virtual ~cOcdIrAdj() {}
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    f32 getLv() const;
    f32 getOcdRank() const;
private:
    u32 mLv;  // offset: 0x8
    f32 mOcdRank;  // offset: 0xc
public:
    static MyDTI DTI;
};

class cOcdIrAdjPL : public MtObject
{
    friend class rOcdIrAdjPL;
    friend class sObjCondition;
public:
    enum RES_STATUS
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
    cOcdIrAdjPL();
    virtual ~cOcdIrAdjPL() {}
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    u32 getItemLank() const;
    f32 getOcdRank() const;
private:
    u32 mItemLank;  // offset: 0x8
    f32 mOcdRank;  // offset: 0xc
public:
    static MyDTI DTI;
};

class rOcdIrAdj : public rTbl2<cOcdIrAdj>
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
    virtual bool loadData(MtDataReader& in, cOcdIrAdj* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

class rOcdIrAdjPL : public rTbl2<cOcdIrAdjPL>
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
    virtual bool loadData(MtDataReader& in, cOcdIrAdjPL* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

inline void* cOcdIrAdj::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdIrAdj::cOcdIrAdj() {
    this->mLv = 1;
    this->mOcdRank = 1.0f;
}

inline f32 cOcdIrAdj::getOcdRank() const {
    return this->mOcdRank;
}

inline void* cOcdIrAdjPL::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdIrAdjPL::cOcdIrAdjPL() {
    this->mItemLank = 1;
    this->mOcdRank = 1.0f;
}

inline f32 cOcdIrAdjPL::getOcdRank() const {
    return this->mOcdRank;
}

inline void* rOcdIrAdj::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rOcdIrAdjPL::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline f32 cOcdIrAdj::getLv() const {
    return static_cast<f32>(mLv);
}

inline void cOcdIrAdj::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdIrAdj::DTI)->memFree(p_addr);
}

inline void* cOcdIrAdj::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdIrAdj::DTI)->memAlloc(sz, align, ::cOcdIrAdj::DTI.::MtDTI::getID());
}

inline void cOcdIrAdjPL::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdIrAdjPL::DTI)->memFree(p_addr);
}

inline void* cOcdIrAdjPL::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdIrAdjPL::DTI)->memAlloc(sz, align, ::cOcdIrAdjPL::DTI.::MtDTI::getID());
}

inline void* cOcdIrAdj::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdIrAdj::DTI)->memAlloc(sz, align, ::cOcdIrAdj::DTI.::MtDTI::getID());
}

inline void cOcdIrAdj::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdIrAdj::DTI)->memFree(p_addr);
}

inline void* cOcdIrAdjPL::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdIrAdjPL::DTI)->memAlloc(sz, align, ::cOcdIrAdjPL::DTI.::MtDTI::getID());
}

inline void cOcdIrAdjPL::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdIrAdjPL::DTI)->memFree(p_addr);
}

inline void* rOcdIrAdj::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rOcdIrAdj::DTI)->memAlloc(sz, align, ::rOcdIrAdj::DTI.::MtDTI::getID());
}

inline void rOcdIrAdj::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rOcdIrAdj::DTI)->memFree(p_addr);
}

inline void* rOcdIrAdjPL::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rOcdIrAdjPL::DTI)->memAlloc(sz, align, ::rOcdIrAdjPL::DTI.::MtDTI::getID());
}

inline void rOcdIrAdjPL::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rOcdIrAdjPL::DTI)->memFree(p_addr);
}
