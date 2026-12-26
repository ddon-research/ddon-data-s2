#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "rTbl2.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtObject;
class MtPropertyList;
class MtString;

// Declarations
class cTbl2ItemIconId;
class rTbl2ItemIconId;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;

class cTbl2ItemIconId : public MtObject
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
    cTbl2ItemIconId();
    virtual ~cTbl2ItemIconId();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    MtString mName;  // offset: 0x8
    u32 mId;  // offset: 0x10
    static MyDTI DTI;
    static const u16 DATA_VERSION = 256;
};

class rTbl2ItemIconId : public rTbl2<cTbl2ItemIconId>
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
    virtual bool loadData(MtDataReader& in, cTbl2ItemIconId* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

inline void* cTbl2ItemIconId::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cTbl2ItemIconId::cTbl2ItemIconId() {
    this->mId = 0;
}

inline cTbl2ItemIconId::~cTbl2ItemIconId() {
}

inline void* rTbl2ItemIconId::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cTbl2ItemIconId::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTbl2ItemIconId::DTI)->memFree(p_addr);
}

inline void* cTbl2ItemIconId::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cTbl2ItemIconId::DTI)->memAlloc(sz, align, ::cTbl2ItemIconId::DTI.::MtDTI::getID());
}

inline void* cTbl2ItemIconId::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cTbl2ItemIconId::DTI)->memAlloc(sz, align, ::cTbl2ItemIconId::DTI.::MtDTI::getID());
}

inline void cTbl2ItemIconId::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTbl2ItemIconId::DTI)->memFree(p_addr);
}

inline void* rTbl2ItemIconId::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rTbl2ItemIconId::DTI)->memAlloc(sz, align, ::rTbl2ItemIconId::DTI.::MtDTI::getID());
}
