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
class cCraftQualityData;
class rCraftQuality;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class cCraftQualityData : public MtObject
{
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
    cCraftQualityData();
    virtual ~cCraftQualityData() {}
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    u32 getItemNo();
    u32 getBonus();
    u16 getRankLimit();
    u8 getLv();
public:
    u32 mItemNo;  // offset: 0x8
    u32 mBonus;  // offset: 0xc
    u16 mRankLimit;  // offset: 0x10
    u8 mLv;  // offset: 0x12
    static MyDTI DTI;
};

class rCraftQuality : public rTbl2<cCraftQualityData>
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
    virtual bool loadData(MtDataReader& in, cCraftQualityData* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

inline void* cCraftQualityData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cCraftQualityData::cCraftQualityData() {
    this->mItemNo = 0;
    this->mBonus = 0;
    this->mRankLimit = 0;
    this->mLv = 1;
}

inline void* rCraftQuality::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline u16 cCraftQualityData::getRankLimit() {
    return this->mRankLimit;
}

inline void cCraftQualityData::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCraftQualityData::DTI)->memFree(p_addr);
}

inline void* cCraftQualityData::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCraftQualityData::DTI)->memAlloc(sz, align, ::cCraftQualityData::DTI.::MtDTI::getID());
}

inline void* cCraftQualityData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCraftQualityData::DTI)->memAlloc(sz, align, ::cCraftQualityData::DTI.::MtDTI::getID());
}

inline void cCraftQualityData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCraftQualityData::DTI)->memFree(p_addr);
}

inline void* rCraftQuality::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rCraftQuality::DTI)->memAlloc(sz, align, ::rCraftQuality::DTI.::MtDTI::getID());
}

inline void rCraftQuality::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rCraftQuality::DTI)->memFree(p_addr);
}
