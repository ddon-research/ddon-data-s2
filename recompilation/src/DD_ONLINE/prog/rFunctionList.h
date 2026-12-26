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
class cFunctionList;
class rFunctionList;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cFunctionList : public MtObject
{
public:
    enum ResStatus
    {
        DATA_VERSION = 2,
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
    cFunctionList();
    virtual ~cFunctionList() {}
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    u32 getFunctionType();
    u32 getSelectName();
    u32 getClassName();
public:
    u32 mFunctionType;  // offset: 0x8
    u32 mSelectName;  // offset: 0xc
    u32 mClassName;  // offset: 0x10
    static MyDTI DTI;
};

class rFunctionList : public rTbl2<cFunctionList>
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
    virtual bool loadData(MtDataReader& in, cFunctionList* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

inline void* cFunctionList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cFunctionList::cFunctionList() {
    this->mFunctionType = 0;
    this->mSelectName = 0;
    this->mClassName = 0;
}

inline void* rFunctionList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cFunctionList::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFunctionList::DTI)->memFree(p_addr);
}

inline void* cFunctionList::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFunctionList::DTI)->memAlloc(sz, align, ::cFunctionList::DTI.::MtDTI::getID());
}

inline void* cFunctionList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFunctionList::DTI)->memAlloc(sz, align, ::cFunctionList::DTI.::MtDTI::getID());
}

inline void cFunctionList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFunctionList::DTI)->memFree(p_addr);
}

inline void* rFunctionList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rFunctionList::DTI)->memAlloc(sz, align, ::rFunctionList::DTI.::MtDTI::getID());
}

inline void rFunctionList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rFunctionList::DTI)->memFree(p_addr);
}
