#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "rTbl2.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtMatrix;
class MtObject;
class MtPropertyList;

// Declarations
class cMagicChantParam;
class rMagicChantParam;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;

class cMagicChantParam : public MtObject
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
    cMagicChantParam();
    cMagicChantParam(const cMagicChantParam&);
    virtual ~cMagicChantParam() {}
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    f32 getChantTime() const;
    void setChantTime(f32 NewValue);
    f32 getChant2Time() const;
    void setChant2Time(f32 NewValue);
    f32 getCustomChantTime(u32 index) const;
    void setCustomChantTime(f32 NewValue, u32 index);
public:
    u32 mChantMot;  // offset: 0x8
    f32 mChantTime_Gi;  // offset: 0xc
    u32 mEndType;  // offset: 0x10
    bool mIsChant2;  // offset: 0x14
    u32 mChant2Mot;  // offset: 0x18
    f32 mChant2Time_Gi;  // offset: 0x1c
    bool mIsSetCustomChantTime;  // offset: 0x20
    f32 mCustomChantTime_Gi[10];  // offset: 0x24
    u32 mSetType;  // offset: 0x4c
    bool mIsConst;  // offset: 0x50
    s32 mJointNo;  // offset: 0x54
    MtMatrix mShotPosOffset;  // offset: 0x60
    MtMatrix mNoneLockOnPos;  // offset: 0xa0
    MtMatrix mNoneLockOnPosNext;  // offset: 0xe0
    u32 mShotOption;  // offset: 0x120
    u32 mShotMot;  // offset: 0x124
    bool mIsMotLoop;  // offset: 0x128
    f32 mShotLoopingTime;  // offset: 0x12c
    bool mIsUseShotLimitXAngle;  // offset: 0x130
    f32 mShotLimitXAngle;  // offset: 0x134
    u32 mEndMotion;  // offset: 0x138
    u32 mChantCameraNumber;  // offset: 0x13c
    u32 mShotCameraNumber;  // offset: 0x140
    u32 mEndCameraNumber;  // offset: 0x144
    f32 mShlBornFrame;  // offset: 0x148
    u32 mShlGroupNumber;  // offset: 0x14c
    u32 mShlIndexNumber;  // offset: 0x150
    u32 mShlGroupNumberNext;  // offset: 0x154
    u32 mShlIndexNumberNext;  // offset: 0x158
    bool mIsCanMove;  // offset: 0x15c
    u32 mChantAttribute;  // offset: 0x160
    bool mIsUseChantCommand;  // offset: 0x164
    s32 mChantCommandLevel;  // offset: 0x168
    s32 mMagocCommandNo;  // offset: 0x16c
    bool mIsUseAutoRock;  // offset: 0x170
    f32 mAutoRockRange;  // offset: 0x174
    f32 mAutoRockAngle;  // offset: 0x178
    s32 mChant2EffectIndex;  // offset: 0x17c
    s32 mChant2EffectNumber;  // offset: 0x180
    f32 mChant2EffectFrame;  // offset: 0x184
    f32 mChant2SeFrame;  // offset: 0x188
    bool mIsAimTargetSpot;  // offset: 0x18c
    f32 mAimTargetSpotMaxRange;  // offset: 0x190
    f32 mAimTargetSpotMinRange;  // offset: 0x194
    bool mIsNoChantSe;  // offset: 0x198
    f32 mAddHealHate;  // offset: 0x19c
    static MyDTI DTI;
    static const u16 DATA_VERSION = 17;
};

class rMagicChantParam : public rTbl2<cMagicChantParam>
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
    virtual bool loadData(MtDataReader& in, cMagicChantParam* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    static MyDTI DTI;
};

inline void* cMagicChantParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline f32 cMagicChantParam::getChantTime() const {
    return this->mChantTime_Gi;
}

inline void cMagicChantParam::setChantTime(f32 NewValue) {
    this->mChantTime_Gi = NewValue;
}

inline f32 cMagicChantParam::getChant2Time() const {
    return this->mChant2Time_Gi;
}

inline void cMagicChantParam::setChant2Time(f32 NewValue) {
    this->mChant2Time_Gi = NewValue;
}

inline void* rMagicChantParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cMagicChantParam::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cMagicChantParam::DTI)->memFree(p_addr);
}

inline void* cMagicChantParam::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cMagicChantParam::DTI)->memAlloc(sz, align, ::cMagicChantParam::DTI.::MtDTI::getID());
}

inline MtAllocator* cMagicChantParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cMagicChantParam::DTI);
}

inline void* cMagicChantParam::operator new(size_t sz, u32 align) {
    return ::cMagicChantParam::getAllocator()->memAlloc(sz, align, ::cMagicChantParam::DTI.::MtDTI::getID());
}

inline void cMagicChantParam::setCustomChantTime(f32 NewValue, u32 index) {
    if (index < 10) {
        this->mCustomChantTime_Gi[index] = NewValue;
    }
}

inline cMagicChantParam::cMagicChantParam() {
    this->mChantMot = 0;
    this->setChantTime(0.0f);
    this->mEndType = 0;
    this->mIsChant2 = false;
    this->mChant2Mot = 0;
    this->setChant2Time(0.0f);
    this->mIsSetCustomChantTime = false;
    for (u32 i = 0; i < 10; ++i) {
        this->setCustomChantTime(0.0f, i);
    }
    this->mSetType = 0;
    this->mIsConst = false;
    this->mJointNo = 0xff;
    this->mShotPosOffset = MtMatrix::Identity;
    this->mNoneLockOnPos = MtMatrix::Identity;
    this->mNoneLockOnPosNext = MtMatrix::Identity;
    this->mShotOption = 0;
    this->mShotMot = 0;
    this->mIsMotLoop = false;
    this->mShotLoopingTime = 0.0f;
    this->mIsUseShotLimitXAngle = false;
    this->mShotLimitXAngle = 0.0f;
    this->mEndMotion = 0;
    this->mChantCameraNumber = 0;
    this->mShotCameraNumber = 0;
    this->mEndCameraNumber = 0;
    this->mShlBornFrame = 0.0f;
    this->mShlGroupNumber = 0;
    this->mShlIndexNumber = 0;
    this->mShlGroupNumberNext = 0;
    this->mShlIndexNumberNext = 0;
    this->mIsCanMove = false;
    this->mChantAttribute = 0;
    this->mIsUseChantCommand = false;
    this->mChantCommandLevel = 0;
    this->mMagocCommandNo = -1;
    this->mIsUseAutoRock = false;
    this->mAutoRockRange = 0.0f;
    this->mAutoRockAngle = 0.0f;
    this->mChant2EffectIndex = -1;
    this->mChant2EffectNumber = -1;
    this->mChant2EffectFrame = 0.0f;
    this->mChant2SeFrame = 0.0f;
    this->mIsAimTargetSpot = false;
    this->mAimTargetSpotMaxRange = 0.0f;
    this->mAimTargetSpotMinRange = 0.0f;
    this->mIsNoChantSe = false;
    this->mAddHealHate = 0.0f;
}

inline void cMagicChantParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cMagicChantParam::DTI)->memFree(p_addr);
}

inline void* rMagicChantParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rMagicChantParam::DTI)->memAlloc(sz, align, ::rMagicChantParam::DTI.::MtDTI::getID());
}

inline void rMagicChantParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rMagicChantParam::DTI)->memFree(p_addr);
}
