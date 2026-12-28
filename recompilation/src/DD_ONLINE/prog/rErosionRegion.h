#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../generated/shared/nErosionEnemyBase.h"
#include "rTbl2.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtObject;
class cTentacleInfo;

// Declarations
class cErosionInfoRes;
class cErosionRegionRes;
class cErosionSmallInfoRes;
class cErosionSuperInfoRes;
class rErosionInfoRes;
class rErosionRegion;
class rErosionSmallInfoRes;
class rErosionSuperInfoRes;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cErosionInfoRes : public MtObject
{
    friend class rErosionInfoRes;
public:
    enum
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
    f32 getRegenerateTimer(nErosionEnemyBase::EROSION_LEVEL level) const;
    f32 getCancelTimer(nErosionEnemyBase::EROSION_LEVEL level) const;
    cErosionInfoRes();
    virtual ~cErosionInfoRes() {}
private:
    f32 mRegenerateTimer[4];  // offset: 0x8
    f32 mCancelTimer[5];  // offset: 0x18
public:
    static MyDTI DTI;
};

class cErosionRegionRes : public MtObject
{
    friend class rErosionRegion;
public:
    enum
    {
        DATA_VERSION = 6,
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
    s32 getRegionCategory() const;
    s32 getRegeneratePriority() const;
    s32 getJointNo() const;
    s32 getBreakShlIndex() const;
    s32 getGenerateShlIndex() const;
    s32 getJointNo2() const;
    s32 getBreakShlIndex2() const;
    s32 getGenerateShlIndex2() const;
    s32 getJointNo3() const;
    s32 getBreakShlIndex3() const;
    s32 getGenerateShlIndex3() const;
    s32 getScaleJointNo() const;
    s32 getScaleJointNo2() const;
    s32 getScaleChangeType() const;
    void copyParam(const cErosionRegionRes& data);
    cErosionRegionRes();
    virtual ~cErosionRegionRes() {}
private:
    s32 mRegionCategory;  // offset: 0x8
    s32 mRegeneratePriority;  // offset: 0xc
    s32 mJointNo;  // offset: 0x10
    s32 mBreakShlIndex;  // offset: 0x14
    s32 mGenerateShlIndex;  // offset: 0x18
    s32 mJointNo2;  // offset: 0x1c
    s32 mBreakShlIndex2;  // offset: 0x20
    s32 mGenerateShlIndex2;  // offset: 0x24
    s32 mJointNo3;  // offset: 0x28
    s32 mBreakShlIndex3;  // offset: 0x2c
    s32 mGenerateShlIndex3;  // offset: 0x30
    s32 mScaleJointNo;  // offset: 0x34
    s32 mScaleJointNo2;  // offset: 0x38
    s32 mScaleChangeType;  // offset: 0x3c
public:
    static MyDTI DTI;
};

class cErosionSmallInfoRes : public MtObject
{
    friend class rErosionSmallInfoRes;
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
    f32 getCancelTimer() const;
    f32 getCancelWaitTimer() const;
    f32 getScaleActiveRate() const;
    f32 getScaleInActiveMax() const;
    f32 getScaleInActiveMin() const;
    cErosionSmallInfoRes();
    virtual ~cErosionSmallInfoRes() {}
private:
    f32 mCancelTimer;  // offset: 0x8
    f32 mCancelWaitTimer;  // offset: 0xc
    f32 mScaleActiveRate;  // offset: 0x10
    f32 mScaleInActiveMax;  // offset: 0x14
    f32 mScaleInActiveMin;  // offset: 0x18
public:
    static MyDTI DTI;
};

class cErosionSuperInfoRes : public MtObject
{
    friend class cTentacleInfo;
    friend class rErosionSuperInfoRes;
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
    s32 getCorePointType() const;
    f32 getAdjustDamageRate() const;
    f32 getApearTime() const;
    s32 getResgonCategory() const;
    void copyParam(const cErosionSuperInfoRes& data);
    cErosionSuperInfoRes();
    virtual ~cErosionSuperInfoRes() {}
private:
    s32 mCorepointType;  // offset: 0x8
    f32 mAdjustDamageRate;  // offset: 0xc
    f32 mApearTime;  // offset: 0x10
    s32 mRegionCategory;  // offset: 0x14
public:
    static MyDTI DTI;
};

class rErosionInfoRes : public rTbl2<cErosionInfoRes>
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
    virtual bool loadData(MtDataReader& r, cErosionInfoRes* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

class rErosionRegion : public rTbl2<cErosionRegionRes>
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
    virtual bool loadData(MtDataReader& r, cErosionRegionRes* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

class rErosionSmallInfoRes : public rTbl2<cErosionSmallInfoRes>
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
    virtual bool loadData(MtDataReader& r, cErosionSmallInfoRes* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

class rErosionSuperInfoRes : public rTbl2<cErosionSuperInfoRes>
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
    virtual bool loadData(MtDataReader& r, cErosionSuperInfoRes* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

inline void* cErosionInfoRes::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cErosionInfoRes::cErosionInfoRes() {
    this->mRegenerateTimer[0] = 1000.0f;
    this->mRegenerateTimer[1] = 1000.0f;
    this->mRegenerateTimer[2] = 1000.0f;
    this->mRegenerateTimer[3] = 1000.0f;
    this->mCancelTimer[1] = 600.0f;
    this->mCancelTimer[2] = 600.0f;
    this->mCancelTimer[3] = 600.0f;
    this->mCancelTimer[4] = 600.0f;
    this->mCancelTimer[0] = 0.0f;
}

inline void* cErosionRegionRes::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline s32 cErosionRegionRes::getRegionCategory() const {
    return this->mRegionCategory;
}

inline void* cErosionSmallInfoRes::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline f32 cErosionSmallInfoRes::getCancelTimer() const {
    return this->mCancelTimer;
}

inline f32 cErosionSmallInfoRes::getCancelWaitTimer() const {
    return this->mCancelWaitTimer;
}

inline f32 cErosionSmallInfoRes::getScaleActiveRate() const {
    return this->mScaleActiveRate;
}

inline f32 cErosionSmallInfoRes::getScaleInActiveMax() const {
    return this->mScaleInActiveMax;
}

inline f32 cErosionSmallInfoRes::getScaleInActiveMin() const {
    return this->mScaleInActiveMin;
}

inline cErosionSmallInfoRes::cErosionSmallInfoRes() {
    this->mCancelTimer = 360.0f;
    this->mCancelWaitTimer = 60.0f;
    this->mScaleActiveRate = 1.0f;
    this->mScaleInActiveMax = 1.0f;
    this->mScaleInActiveMin = 1.0f;
}

inline void* cErosionSuperInfoRes::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline s32 cErosionSuperInfoRes::getCorePointType() const {
    return this->mCorepointType;
}

inline f32 cErosionSuperInfoRes::getAdjustDamageRate() const {
    return this->mAdjustDamageRate;
}

inline f32 cErosionSuperInfoRes::getApearTime() const {
    return this->mApearTime;
}

inline void* rErosionInfoRes::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rErosionRegion::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rErosionSmallInfoRes::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rErosionSuperInfoRes::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline f32 cErosionInfoRes::getCancelTimer(nErosionEnemyBase::EROSION_LEVEL level) const {
    return mCancelTimer[level];
}

inline f32 cErosionInfoRes::getRegenerateTimer(nErosionEnemyBase::EROSION_LEVEL level) const {
    return mRegenerateTimer[level];
}

inline void cErosionInfoRes::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cErosionInfoRes::DTI)->memFree(p_addr);
}

inline void* cErosionInfoRes::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cErosionInfoRes::DTI)->memAlloc(sz, align, ::cErosionInfoRes::DTI.::MtDTI::getID());
}

inline s32 cErosionRegionRes::getBreakShlIndex() const {
    return mBreakShlIndex;
}

inline s32 cErosionRegionRes::getBreakShlIndex2() const {
    return mBreakShlIndex2;
}

inline s32 cErosionRegionRes::getBreakShlIndex3() const {
    return mBreakShlIndex3;
}

inline s32 cErosionRegionRes::getGenerateShlIndex() const {
    return mGenerateShlIndex;
}

inline s32 cErosionRegionRes::getGenerateShlIndex2() const {
    return mGenerateShlIndex2;
}

inline s32 cErosionRegionRes::getGenerateShlIndex3() const {
    return mGenerateShlIndex3;
}

inline s32 cErosionRegionRes::getJointNo() const {
    return mJointNo;
}

inline s32 cErosionRegionRes::getJointNo2() const {
    return mJointNo2;
}

inline s32 cErosionRegionRes::getJointNo3() const {
    return mJointNo3;
}

inline s32 cErosionRegionRes::getScaleChangeType() const {
    return mScaleChangeType;
}

inline s32 cErosionRegionRes::getScaleJointNo() const {
    return mScaleJointNo;
}

inline s32 cErosionRegionRes::getScaleJointNo2() const {
    return mScaleJointNo2;
}

inline void cErosionRegionRes::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cErosionRegionRes::DTI)->memFree(p_addr);
}

inline void* cErosionRegionRes::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cErosionRegionRes::DTI)->memAlloc(sz, align, ::cErosionRegionRes::DTI.::MtDTI::getID());
}

inline void cErosionSmallInfoRes::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cErosionSmallInfoRes::DTI)->memFree(p_addr);
}

inline void* cErosionSmallInfoRes::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cErosionSmallInfoRes::DTI)->memAlloc(sz, align, ::cErosionSmallInfoRes::DTI.::MtDTI::getID());
}

inline void cErosionSuperInfoRes::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cErosionSuperInfoRes::DTI)->memFree(p_addr);
}

inline void* cErosionSuperInfoRes::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cErosionSuperInfoRes::DTI)->memAlloc(sz, align, ::cErosionSuperInfoRes::DTI.::MtDTI::getID());
}

inline void* cErosionInfoRes::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cErosionInfoRes::DTI)->memAlloc(sz, align, ::cErosionInfoRes::DTI.::MtDTI::getID());
}

inline void cErosionInfoRes::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cErosionInfoRes::DTI)->memFree(p_addr);
}

inline void* cErosionRegionRes::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cErosionRegionRes::DTI)->memAlloc(sz, align, ::cErosionRegionRes::DTI.::MtDTI::getID());
}

inline void cErosionRegionRes::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cErosionRegionRes::DTI)->memFree(p_addr);
}

inline void* cErosionSmallInfoRes::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cErosionSmallInfoRes::DTI)->memAlloc(sz, align, ::cErosionSmallInfoRes::DTI.::MtDTI::getID());
}

inline void cErosionSmallInfoRes::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cErosionSmallInfoRes::DTI)->memFree(p_addr);
}

inline void* cErosionSuperInfoRes::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cErosionSuperInfoRes::DTI)->memAlloc(sz, align, ::cErosionSuperInfoRes::DTI.::MtDTI::getID());
}

inline void cErosionSuperInfoRes::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cErosionSuperInfoRes::DTI)->memFree(p_addr);
}

inline void* rErosionInfoRes::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rErosionInfoRes::DTI)->memAlloc(sz, align, ::rErosionInfoRes::DTI.::MtDTI::getID());
}

inline void rErosionInfoRes::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rErosionInfoRes::DTI)->memFree(p_addr);
}

inline void* rErosionRegion::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rErosionRegion::DTI)->memAlloc(sz, align, ::rErosionRegion::DTI.::MtDTI::getID());
}

inline void rErosionRegion::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rErosionRegion::DTI)->memFree(p_addr);
}

inline void* rErosionSmallInfoRes::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rErosionSmallInfoRes::DTI)->memAlloc(sz, align, ::rErosionSmallInfoRes::DTI.::MtDTI::getID());
}

inline void rErosionSmallInfoRes::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rErosionSmallInfoRes::DTI)->memFree(p_addr);
}

inline void* rErosionSuperInfoRes::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rErosionSuperInfoRes::DTI)->memAlloc(sz, align, ::rErosionSuperInfoRes::DTI.::MtDTI::getID());
}

inline void rErosionSuperInfoRes::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rErosionSuperInfoRes::DTI)->memFree(p_addr);
}
