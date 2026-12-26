#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cResPath.h"
#include "../../XFramework/rCnsIK.h"
#include "../../XFramework/rFullbodyIKHuman2.h"
#include "rTbl2.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtObject;
class rCnsIK;
class rFullbodyIKHuman2;

// Declarations
class cIKCtrl;
class rIKCtrl;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cIKCtrl : public MtObject
{
public:
    enum
    {
        DATA_VERSION = 2,
    };
    enum TYPE
    {
        TYPE_ARM = 0,
        TYPE_LEG = 1,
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
    cIKCtrl();
    virtual ~cIKCtrl() {}
public:
    u32 mDummy;  // offset: 0x8
    static MyDTI DTI;
};

class rIKCtrl : public rTbl2<cIKCtrl>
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
    rIKCtrl();
    virtual ~rIKCtrl();
    virtual bool loadData(MtDataReader& r, cIKCtrl* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
    virtual bool loadCore(MtDataReader& r);  // vtable slot 21
public:
    cResPath<rCnsIK> mCnsIKResPath_RArm;  // offset: 0x80
    cResPath<rCnsIK> mCnsIKResPath_LArm;  // offset: 0x88
    cResPath<rCnsIK> mCnsIKResPath_RLeg;  // offset: 0x90
    cResPath<rCnsIK> mCnsIKResPath_LLeg;  // offset: 0x98
    cResPath<rFullbodyIKHuman2> mFullbodyIKResPath;  // offset: 0xa0
    u32 mRArmType;  // offset: 0xa8
    u32 mLArmType;  // offset: 0xac
    u32 mRLegType;  // offset: 0xb0
    u32 mLLegType;  // offset: 0xb4
    static MyDTI DTI;
};

inline void* cIKCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cIKCtrl::cIKCtrl() {
    this->mDummy = 0;
}

inline void* rIKCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rIKCtrl::rIKCtrl() {
    this->mRArmType = 0;
    this->mLArmType = 0;
    this->mRLegType = 1;
    this->mLLegType = 1;
}

inline rIKCtrl::~rIKCtrl() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cIKCtrl::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cIKCtrl::DTI)->memFree(p_addr);
}

inline void* cIKCtrl::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cIKCtrl::DTI)->memAlloc(sz, align, ::cIKCtrl::DTI.::MtDTI::getID());
}

inline void* cIKCtrl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cIKCtrl::DTI)->memAlloc(sz, align, ::cIKCtrl::DTI.::MtDTI::getID());
}

inline void cIKCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cIKCtrl::DTI)->memFree(p_addr);
}

inline void* rIKCtrl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rIKCtrl::DTI)->memAlloc(sz, align, ::rIKCtrl::DTI.::MtDTI::getID());
}

inline void rIKCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rIKCtrl::DTI)->memFree(p_addr);
}
