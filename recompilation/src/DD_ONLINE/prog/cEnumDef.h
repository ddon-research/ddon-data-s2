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
class cEnumDef;
class rEnumDef;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cEnumDef : public MtObject
{
public:
    enum
    {
        DATA_VERSION = 4,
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
    cEnumDef();
    virtual ~cEnumDef() {}
    static u32 convNameID(MT_CTSTR name);
    static cEnumDef* find(rEnumDef* pRes, MT_CTSTR name);
    static cEnumDef* find(rEnumDef* pRes, s32 val);
    static cEnumDef* findID(rEnumDef* pRes, u32 id);
public:
    s32 mValue;  // offset: 0x8
    u32 mNameID;  // offset: 0xc
    static MyDTI DTI;
};

class rEnumDef : public rTbl2<cEnumDef>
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
    virtual bool loadData(MtDataReader& in, cEnumDef* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

inline void* cEnumDef::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEnumDef::cEnumDef() {
    this->mValue = 0;
    this->mNameID = 0;
}

inline void* rEnumDef::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cEnumDef::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEnumDef::DTI)->memFree(p_addr);
}

inline void* cEnumDef::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEnumDef::DTI)->memAlloc(sz, align, ::cEnumDef::DTI.::MtDTI::getID());
}

inline void* cEnumDef::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEnumDef::DTI)->memAlloc(sz, align, ::cEnumDef::DTI.::MtDTI::getID());
}

inline void cEnumDef::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEnumDef::DTI)->memFree(p_addr);
}

inline void* rEnumDef::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rEnumDef::DTI)->memAlloc(sz, align, ::rEnumDef::DTI.::MtDTI::getID());
}

inline void rEnumDef::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rEnumDef::DTI)->memFree(p_addr);
}
