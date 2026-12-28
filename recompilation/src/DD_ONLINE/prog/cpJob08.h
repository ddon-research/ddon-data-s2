#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cpJobBase.h"
#include "nDDOUtility.h"
#include "nHumanBow.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cEfcHandle;
class cHitInfo;
class cHitInfoAfter;
class cPlActWpnMagicBow;
class rSoundRequest;

// Declarations
class cpJob08;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cpJob08 : public cpJobBase
{
    friend class cPlActWpnMagicBow;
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
    cpJob08();
    virtual ~cpJob08();
    virtual void setup();  // vtable slot 6
    virtual void reset();  // vtable slot 20
    virtual void update();  // vtable slot 16
    virtual void updateEfcHandle();  // vtable slot 10
    virtual void setupJobData();  // vtable slot 21
    virtual void setupCustomData(u32 csId, u32 index);  // vtable slot 23
    void lockOnDamageAdjust(u8 bowNetBit);
    virtual void makeShlDamageAttackInfo(cHitInfoAfter* pHitInfo);  // vtable slot 44
    virtual void makeHealedAttackInfo(cHitInfoAfter* pHitInfo);  // vtable slot 47
    virtual void callbackAttack(cHitInfo* pHitInfo);  // vtable slot 30
    rSoundRequest* getShlCstmSe(u32 index);
    rSoundRequest* getShlCommonSe();
    bool isLockChargeMax() const;
    void setIsLockChargeMax(bool flg);
    nHumanBow::MGC_BOW_CHARGE_LV getSlaveLockOnStep() const;
    void setLockOnStep(nHumanBow::MGC_BOW_CHARGE_LV lv);
    nHumanBow::MGC_BOW_CHARGE_LV getLockOnStep() const;
    void setLockOnCharge1Max(f32 time);
    void setLockOnCharge2Max(f32 time);
    f32 getLockOnCharge1Max() const;
    f32 getLockOnCharge2Max() const;
    void setLockOnChrgeTime(f32 time);
    f32 getLockOnChrgeTime() const;
    void setLockOnRange(u32 timer);
    u32 getLockOnRange() const;
    bool isLcokOnJust() const;
    void setIsLockOnJust(bool flg);
    void setIsCs12End(bool);
    bool isCs12End() const;
    void setCs12Stamina(f32 stamina);
    void addAirHealCnt();
    u32 getAirHealCnt() const;
private:
    nDDOUtility::cArray<rSoundRequest*, 4> mpCstmSkillShlSeList;  // offset: 0x58
    rSoundRequest* mpShlCommonSe;  // offset: 0x78
    cEfcHandle* mpEfcElement;  // offset: 0x80
    nHumanBow::MGC_BOW_CHARGE_LV mSlaveLockOnStep;  // offset: 0x88
    bool mIsLockChargeFinish;  // offset: 0x8c
    nHumanBow::MGC_BOW_CHARGE_LV mLockOnStep;  // offset: 0x90
    f32 mLockOnCharge1Max;  // offset: 0x94
    f32 mLockOnCharge2Max;  // offset: 0x98
    f32 mLockOnChargeTime;  // offset: 0x9c
    u32 mLockOnRange;  // offset: 0xa0
    bool mIsJustLockOn;  // offset: 0xa4
    u32 mAirHealCnt;  // offset: 0xa8
    bool mIsCs12End;  // offset: 0xac
    f32 mCs12Stamina;  // offset: 0xb0
public:
    static MyDTI DTI;
};

inline void* cpJob08::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rSoundRequest* cpJob08::getShlCommonSe() {
    return this->mpShlCommonSe;
}

inline nHumanBow::MGC_BOW_CHARGE_LV cpJob08::getSlaveLockOnStep() const {
    return this->mSlaveLockOnStep;
}

inline void cpJob08::setLockOnStep(nHumanBow::MGC_BOW_CHARGE_LV lv) {
    this->mLockOnStep = lv;
}

inline void cpJob08::setLockOnCharge2Max(f32 time) {
    this->mLockOnCharge2Max = time;
}

inline void cpJob08::setLockOnChrgeTime(f32 time) {
    this->mLockOnChargeTime = time;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cpJob08::addAirHealCnt() {
    this->mAirHealCnt++;
}

inline u32 cpJob08::getAirHealCnt() const {
    return this->mAirHealCnt;
}

inline u32 cpJob08::getLockOnRange() const {
    return mLockOnRange;
}

inline void cpJob08::setCs12Stamina(f32 stamina) {
    mCs12Stamina = stamina;
}

inline void cpJob08::setIsLockChargeMax(bool flg) {
    mIsLockChargeFinish = flg;
}

inline void cpJob08::setIsLockOnJust(bool flg) {
    mIsJustLockOn = flg;
}

inline void cpJob08::setLockOnCharge1Max(f32 time) {
    mLockOnCharge1Max = time;
}

inline void cpJob08::setLockOnRange(u32 timer) {
    mLockOnRange = timer;
}

inline MtAllocator* cpJob08::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpJob08::DTI);
}

inline void cpJob08::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpJob08::DTI)->memFree(p_addr);
}
