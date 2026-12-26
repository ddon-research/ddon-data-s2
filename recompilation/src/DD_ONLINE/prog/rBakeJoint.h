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

// Declarations
class cBakeJoint;
class rBakeJoint;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cBakeJoint : public MtObject
{
public:
    enum
    {
        DATA_VERSION = 3,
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
    cBakeJoint();
    virtual ~cBakeJoint() {}
public:
    bool mBake;  // offset: 0x8
    u8 mRefJnt;  // offset: 0x9
    static MyDTI DTI;
};

class rBakeJoint : public rTbl2<cBakeJoint>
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
    rBakeJoint();
    virtual ~rBakeJoint();
    virtual bool loadData(MtDataReader& r, cBakeJoint* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
    virtual bool loadCore(MtDataReader& r);  // vtable slot 21
public:
    static MyDTI DTI;
};

inline void* cBakeJoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cBakeJoint::cBakeJoint() {
    this->mBake = false;
    this->mRefJnt = 0xFF;
}

inline void* rBakeJoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rBakeJoint::rBakeJoint() {
}

inline rBakeJoint::~rBakeJoint() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cBakeJoint::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cBakeJoint::DTI)->memFree(p_addr);
}

inline void* cBakeJoint::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cBakeJoint::DTI)->memAlloc(sz, align, ::cBakeJoint::DTI.::MtDTI::getID());
}

inline void* cBakeJoint::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cBakeJoint::DTI)->memAlloc(sz, align, ::cBakeJoint::DTI.::MtDTI::getID());
}

inline void cBakeJoint::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cBakeJoint::DTI)->memFree(p_addr);
}

inline void* rBakeJoint::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rBakeJoint::DTI)->memAlloc(sz, align, ::rBakeJoint::DTI.::MtDTI::getID());
}

inline void rBakeJoint::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rBakeJoint::DTI)->memFree(p_addr);
}
