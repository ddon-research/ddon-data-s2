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
class cCraftCapPassData;
class rCraftCapPass;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class cCraftCapPassData : public MtObject
{
public:
    enum
    {
        TYPE_NONE = 0,
        TYPE_CAP_PASS = 1,
        TYPE_NUM = 2,
    };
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
    cCraftCapPassData();
    virtual ~cCraftCapPassData() {}
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    u32 getRecipeId();
    u16 getStartLv();
    u16 getLvCap();
    u16 getVer();
    u8 getRound();
    u8 getType();
public:
    u32 mRecipeId;  // offset: 0x8
    u16 mStartLv;  // offset: 0xc
    u16 mLvCap;  // offset: 0xe
    u16 mVer;  // offset: 0x10
    u8 mRound;  // offset: 0x12
    u8 mType;  // offset: 0x13
    static MyDTI DTI;
};

class rCraftCapPass : public rTbl2<cCraftCapPassData>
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
    virtual bool loadData(MtDataReader& in, cCraftCapPassData* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

inline void* cCraftCapPassData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cCraftCapPassData::cCraftCapPassData() {
    this->mRecipeId = 0;
    this->mStartLv = 1;
    this->mLvCap = 1;
    this->mVer = 0;
    this->mRound = 1;
    this->mType = 0;
}

inline void* rCraftCapPass::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline u32 cCraftCapPassData::getRecipeId() {
    return mRecipeId;
}

inline void cCraftCapPassData::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCraftCapPassData::DTI)->memFree(p_addr);
}

inline void* cCraftCapPassData::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCraftCapPassData::DTI)->memAlloc(sz, align, ::cCraftCapPassData::DTI.::MtDTI::getID());
}

inline void* cCraftCapPassData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCraftCapPassData::DTI)->memAlloc(sz, align, ::cCraftCapPassData::DTI.::MtDTI::getID());
}

inline void cCraftCapPassData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCraftCapPassData::DTI)->memFree(p_addr);
}

inline void* rCraftCapPass::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rCraftCapPass::DTI)->memAlloc(sz, align, ::rCraftCapPass::DTI.::MtDTI::getID());
}

inline void rCraftCapPass::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rCraftCapPass::DTI)->memFree(p_addr);
}
