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
class cJointOrder;
class rJointOrder;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cJointOrder : public MtObject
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
    cJointOrder();
    virtual ~cJointOrder();
public:
    u32 mNum;  // offset: 0x8
    u8* mpJointTable;  // offset: 0x10
    static MyDTI DTI;
};

class rJointOrder : public rTbl2<cJointOrder>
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
    rJointOrder();
    virtual ~rJointOrder();
    virtual bool loadData(MtDataReader& r, cJointOrder* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
    virtual bool loadCore(MtDataReader& r);  // vtable slot 21
public:
    static MyDTI DTI;
};

inline void* cJointOrder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJointOrder::cJointOrder() {
    this->mNum = 0;
    this->mpJointTable = nullptr;
}

inline void* rJointOrder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rJointOrder::rJointOrder() {
}

inline rJointOrder::~rJointOrder() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cJointOrder::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJointOrder::DTI)->memFree(p_addr);
}

inline void* cJointOrder::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJointOrder::DTI)->memAlloc(sz, align, ::cJointOrder::DTI.::MtDTI::getID());
}

inline void* cJointOrder::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJointOrder::DTI)->memAlloc(sz, align, ::cJointOrder::DTI.::MtDTI::getID());
}

inline void cJointOrder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJointOrder::DTI)->memFree(p_addr);
}

inline void* rJointOrder::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rJointOrder::DTI)->memAlloc(sz, align, ::rJointOrder::DTI.::MtDTI::getID());
}

inline void rJointOrder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rJointOrder::DTI)->memFree(p_addr);
}
