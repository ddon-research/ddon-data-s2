#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "nEnemyID.h"
#include "rTbl2.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtObject;

// Declarations
class cEmCategory;
class rEmCategory;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cEmCategory : public MtObject
{
public:
    enum
    {
        DATA_VERSION = 10,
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
    bool isActive(nEnemy::ENEMY_ID enemyID) const;
    cEmCategory();
    virtual ~cEmCategory() {}
public:
    u32 mCategory;  // offset: 0x8
private:
    bool mIsActive[386];  // offset: 0xc
public:
    static MyDTI DTI;
};

class rEmCategory : public rTbl2<cEmCategory>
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
    virtual bool loadData(MtDataReader& r, cEmCategory* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

inline void* cEmCategory::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rEmCategory::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cEmCategory::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmCategory::DTI)->memFree(p_addr);
}

inline void* cEmCategory::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmCategory::DTI)->memAlloc(sz, align, ::cEmCategory::DTI.::MtDTI::getID());
}

inline void* cEmCategory::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmCategory::DTI)->memAlloc(sz, align, ::cEmCategory::DTI.::MtDTI::getID());
}

inline void cEmCategory::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmCategory::DTI)->memFree(p_addr);
}

inline void* rEmCategory::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rEmCategory::DTI)->memAlloc(sz, align, ::rEmCategory::DTI.::MtDTI::getID());
}

inline void rEmCategory::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rEmCategory::DTI)->memFree(p_addr);
}
