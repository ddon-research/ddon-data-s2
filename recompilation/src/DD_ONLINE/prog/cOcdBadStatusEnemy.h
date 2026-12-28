#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cBlowShrinkInfo.h"
#include "cOcdBadStatus.h"
#include "cOcdBase.h"
#include "cOcdCommonEnemy.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cBlowShrinkInfo;

// Declarations
class cOcdBlindEnemy;
class cOcdElectricEnemy;
class cOcdFreezeEnemy;
class cOcdGoldEnemy;
class cOcdParamChangeSoftEnemy;
class cOcdRageShrinkAfterChance;
class cOcdSleepEnemy;
class cOcdStoneEnemy;
class cOcdStunEnemy;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cOcdBlindEnemy : public cOcdBlind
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
    cOcdBlindEnemy();
    virtual ~cOcdBlindEnemy() {}
    virtual void init(bool initFlag);  // vtable slot 9
public:
    static MyDTI DTI;
};

class cOcdElectricEnemy : public cOcdElectric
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
    cOcdElectricEnemy();
    virtual ~cOcdElectricEnemy() {}
    virtual void init(bool initFlag);  // vtable slot 9
protected:
    virtual void shotElectricShl();  // vtable slot 30
    void copyBlowShrinkInfo();
    void damageToCopyShrinkEndurance();
protected:
    cBlowShrinkInfo mBlowShrinkInfo;  // offset: 0x200
    bool mIsUseShrinkShl;  // offset: 0x238
public:
    static MyDTI DTI;
protected:
    static const u32 SHL_JOINT_NO = 0;
    static const u32 SHL_INDEX_VISUAL_NO = 0;
    static const u32 SHL_INDEX_SHRINK_NO = 1;
};

class cOcdFreezeEnemy : public cOcdFreeze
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
    cOcdFreezeEnemy();
    virtual ~cOcdFreezeEnemy() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdGoldEnemy : public cOcdGold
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
    cOcdGoldEnemy();
    virtual ~cOcdGoldEnemy() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
private:
    f32 mGoldHalfTime;  // offset: 0x1e0
    f32 mGoldFullTime;  // offset: 0x1e4
    u32 mRno;  // offset: 0x1e8
public:
    static MyDTI DTI;
};

class cOcdParamChangeSoftEnemy : public cOcdParamChangeEnemy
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
    cOcdParamChangeSoftEnemy();
    virtual ~cOcdParamChangeSoftEnemy() {}
    virtual void init(bool initFlag);  // vtable slot 9
public:
    static MyDTI DTI;
};

class cOcdRageShrinkAfterChance : public cOcdBase
{
public:
    enum ROUTINE_NO
    {
        ROUTINE_NONE = 0,
        ROUTINE_OUTLINE_INIT = 1,
        ROUTINE_OUTLINE_LOOP = 2,
        ROUTINE_OUTLINE_END = 3,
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
    cOcdRageShrinkAfterChance();
    virtual ~cOcdRageShrinkAfterChance() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void multiInit(bool initFlag);  // vtable slot 12
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
private:
    void initCommon(bool initFlag);
    bool isUseCameraQuake() const;
private:
    ROUTINE_NO mRno;  // offset: 0x1e0
    f32 mOutlineFlame;  // offset: 0x1e4
    f32 mInterFrame;  // offset: 0x1e8
    f32 mInterSpeed;  // offset: 0x1ec
    f32 mSlowRate;  // offset: 0x1f0
    f32 mSlowRateMin;  // offset: 0x1f4
public:
    static MyDTI DTI;
private:
    static const u32 CAMERA_RES_NO = 77;
};

class cOcdSleepEnemy : public cOcdSleep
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
    cOcdSleepEnemy();
    virtual ~cOcdSleepEnemy() {}
    virtual void setup();  // vtable slot 6
public:
    static MyDTI DTI;
};

class cOcdStoneEnemy : public cOcdStone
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
    cOcdStoneEnemy();
    virtual ~cOcdStoneEnemy() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdStunEnemy : public cOcdStun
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
    cOcdStunEnemy();
    virtual ~cOcdStunEnemy() {}
    virtual void setup();  // vtable slot 6
    virtual void init(bool initFlag);  // vtable slot 9
public:
    static MyDTI DTI;
};

inline void* cOcdBlindEnemy::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBlindEnemy::cOcdBlindEnemy() {
}

inline void* cOcdElectricEnemy::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdElectricEnemy::cOcdElectricEnemy() {
}

inline void* cOcdFreezeEnemy::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdFreezeEnemy::cOcdFreezeEnemy() {
}

inline void* cOcdGoldEnemy::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoldEnemy::cOcdGoldEnemy() {
    this->mGoldHalfTime = 0.0f;
    this->mGoldFullTime = 0.0f;
    this->mRno = 0;
}

inline void* cOcdParamChangeSoftEnemy::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdParamChangeSoftEnemy::cOcdParamChangeSoftEnemy() {
}

inline void* cOcdRageShrinkAfterChance::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cOcdSleepEnemy::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdSleepEnemy::cOcdSleepEnemy() {
}

inline void* cOcdStoneEnemy::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdStoneEnemy::cOcdStoneEnemy() {
}

inline void* cOcdStunEnemy::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdStunEnemy::cOcdStunEnemy() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "sEnemyManager.h"
#include "uDDOModel.h"

inline bool cOcdRageShrinkAfterChance::isUseCameraQuake() const {
    const MtSphere& boundSphere = mpModel->getBoundingSphere();
    return sCamera::getInstance()->isDispSphere(sCamera::VIEWPORT_0, boundSphere);
}

inline void* cOcdBlindEnemy::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBlindEnemy::DTI)->memAlloc(sz, align, ::cOcdBlindEnemy::DTI.::MtDTI::getID());
}

inline void cOcdBlindEnemy::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBlindEnemy::DTI)->memFree(p_addr);
}

inline void* cOcdElectricEnemy::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdElectricEnemy::DTI)->memAlloc(sz, align, ::cOcdElectricEnemy::DTI.::MtDTI::getID());
}

inline void cOcdElectricEnemy::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdElectricEnemy::DTI)->memFree(p_addr);
}

inline void cOcdElectricEnemy::copyBlowShrinkInfo() {
    if (this->::cOcdBase::mpModel->mGuardComponent.mpHpDamageCtrl == nullptr) {
        return;
    }
    this->mIsUseShrinkShl = true;
    this->mBlowShrinkInfo.mIsActive = false;
    this->mBlowShrinkInfo.mEndurance = 1000.0f;
    this->mBlowShrinkInfo.mEnduranceBaseMax = 1000.0f;
    this->mBlowShrinkInfo.mEnduranceMax = 1000.0f;
    this->mBlowShrinkInfo.mIsTimerActive = false;
    this->mBlowShrinkInfo.mResetTimer = 0.0f;
    this->mBlowShrinkInfo.mResetTimerMax = 0.0f;
    this->mBlowShrinkInfo.mCureSpeed = 0.0f;
    this->mBlowShrinkInfo.mCureSpeedRateResult = 0.0f;
}

inline void* cOcdFreezeEnemy::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdFreezeEnemy::DTI)->memAlloc(sz, align, ::cOcdFreezeEnemy::DTI.::MtDTI::getID());
}

inline void cOcdFreezeEnemy::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdFreezeEnemy::DTI)->memFree(p_addr);
}

inline void* cOcdGoldEnemy::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoldEnemy::DTI)->memAlloc(sz, align, ::cOcdGoldEnemy::DTI.::MtDTI::getID());
}

inline void cOcdGoldEnemy::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoldEnemy::DTI)->memFree(p_addr);
}

inline void* cOcdParamChangeSoftEnemy::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdParamChangeSoftEnemy::DTI)->memAlloc(sz, align, ::cOcdParamChangeSoftEnemy::DTI.::MtDTI::getID());
}

inline void cOcdParamChangeSoftEnemy::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdParamChangeSoftEnemy::DTI)->memFree(p_addr);
}

inline void* cOcdRageShrinkAfterChance::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdRageShrinkAfterChance::DTI)->memAlloc(sz, align, ::cOcdRageShrinkAfterChance::DTI.::MtDTI::getID());
}

inline void cOcdRageShrinkAfterChance::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdRageShrinkAfterChance::DTI)->memFree(p_addr);
}

inline cOcdRageShrinkAfterChance::cOcdRageShrinkAfterChance() {
    this->mRno = static_cast<cOcdRageShrinkAfterChance::ROUTINE_NO>(0);
    this->mOutlineFlame = 45.0f;
    this->mInterFrame = 10.0f;
    this->mInterSpeed = 1.0f;
    this->mSlowRate = 1.0f;
    this->mSlowRateMin = ::sEnemyManager::getInstance()->::sEnemyManager::getEmAdjustParam(static_cast<nEnemy::EM_ADJUST_PARAM>(9));
}

inline void* cOcdSleepEnemy::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdSleepEnemy::DTI)->memAlloc(sz, align, ::cOcdSleepEnemy::DTI.::MtDTI::getID());
}

inline void cOcdSleepEnemy::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdSleepEnemy::DTI)->memFree(p_addr);
}

inline void* cOcdStoneEnemy::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdStoneEnemy::DTI)->memAlloc(sz, align, ::cOcdStoneEnemy::DTI.::MtDTI::getID());
}

inline void cOcdStoneEnemy::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdStoneEnemy::DTI)->memFree(p_addr);
}

inline void* cOcdStunEnemy::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdStunEnemy::DTI)->memAlloc(sz, align, ::cOcdStunEnemy::DTI.::MtDTI::getID());
}

inline void cOcdStunEnemy::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdStunEnemy::DTI)->memFree(p_addr);
}
