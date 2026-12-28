#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../generated/shared/nDDOGame.h"
#include "nDDOUtility.h"
#include "uEm4LegL.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cCollNode;
class cEfcHandle;
class cHitInfoAfter;
class cpActionManager;
class cpEnemySbc;
class cpStateManager;
class uEnemy;

// Declarations
class cEm015720LegCtrl;
class uEm015720;

// Type aliases from DWARF
using __uint64_t = long unsigned int;
using u64 = __uint64_t;
using BitData = u64;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cEm015720LegCtrl : public MtObject
{
public:
    enum LEG_STEP
    {
        LS_HP_MAX = 0,
        LS_HP_LV1 = 1,
        LS_HP_LV2 = 2,
        LS_HP_ZERO = 3,
    };
public:
    class MyDTI;
    struct cEm015720LegInfo;
public:
    using cEm015720LegInfoArray = nDDOUtility::cArray<cEm015720LegCtrl::cEm015720LegInfo, 4>;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct cEm015720LegInfo
    {
    public:
        cEm015720LegInfo();
        void resetData();
    public:
        u32 stepNo;  // offset: 0x0
        s32 mRegionNo;  // offset: 0x4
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
    cEm015720LegCtrl();
    virtual ~cEm015720LegCtrl() {}
    void setup();
    void update();
    void setOwner(uEnemy* pEnemy);
private:
    void updateSubHpStep(cEm015720LegInfo& info);
    void updateHpStepApply(cEm015720LegInfo& info);
    void updateHpStepApplyMontage(cEm015720LegInfo& info);
    void updateHpStepApplyMaterial(cEm015720LegInfo& info);
private:
    uEnemy* mpEnemy;  // offset: 0x8
    cEm015720LegInfoArray mEm015720LegInfoArray;  // offset: 0x10
public:
    static MyDTI DTI;
};

class uEm015720 : public uEm4LegL
{
public:
    enum
    {
        SBC_RNO_DEFAULT = 0,
        SBC_RNO_ON_REQUEST = 1,
        SBC_RNO_OFF_REQUEST = 2,
    };
    enum
    {
        REGION_HRON_RIGHT = 1,
        REGION_HRON_LEFT = 2,
        REGION_LEG_FRONT_RIGHT = 3,
        REGION_LEG_FRONT_LEFT = 4,
        REGION_LEG_BACK_RIGHT = 5,
        REGION_LEG_BACK_LEFT = 6,
        REGION_SCAR = 7,
    };
    enum
    {
        ENCHANT_COL_BIT_MASK_START = 28,
        ENCHANT_COL_BIT_MASK_NONE = 28,
        ENCHANT_COL_BIT_MASK_FIRE = 29,
        ENCHANT_COL_BIT_MASK_ICE = 30,
        ENCHANT_COL_BIT_MASK_THUNDER = 31,
        ENCHANT_COL_BIT_MASK_END = 31,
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
    uEm015720();
    virtual ~uEm015720() {}
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void update();  // vtable slot 197
    virtual void updatePtr();  // vtable slot 17
    virtual void updateEfcHandle();  // vtable slot 58
    virtual u32 subActSelectDmgChanceDown(cHitInfoAfter* pHitInfo);  // vtable slot 206
    virtual void createComponent();  // vtable slot 43
    virtual void setupComponentPtr();  // vtable slot 44
    virtual void setupActionList();  // vtable slot 199
    virtual void callbackChanceDown();  // vtable slot 200
    virtual void callbackRegionBreakMasterSlave(u32 regionNo);  // vtable slot 202
    void setEnemySbc(bool flag);
    void setSbcPosAngle(MtVector3& pos, MtVector3& angle);
    void setTarasukSBCPartsOff();
    bool isSbcActive(u32 parts_no);
private:
    void updateSBC();
public:
    void callbackChangeAction(cpActionManager* pAct);
    virtual u32 replaceCollisionAttr(u32 attr, const cCollNode* pCollNode);  // vtable slot 143
    f32 getSameEnchantTime() const;
    void requestWeakPointEffect();
    void requestChanceDownGroundEffect();
    void killCarapaceSe();
    bool isSbcOn() const;
    virtual bool checkRegionStatusOriginal1() const;  // vtable slot 209
    virtual bool checkRegionStatusOriginal2() const;  // vtable slot 210
private:
    void updateEnchantType();
    void updateCarapace();
    void updateCarapaceCol(bool isSetup);
    void updateChanceDown();
    bool isElementActive() const;
private:
    u32 mSbcRno;  // offset: 0x5cb4
    u32 mSBCCollisionWaitCount;  // offset: 0x5cb8
    cEm015720LegCtrl mLegCtrl;  // offset: 0x5cc0
    nDDOGame::ELEMENT_TYPE mElementType;  // offset: 0x5cf0
    nDDOGame::ELEMENT_TYPE mElementTypeOld;  // offset: 0x5cf4
    cpEnemySbc* mpEnemySbc;  // offset: 0x5cf8
    cpStateManager* mpEm015720StateManager;  // offset: 0x5d00
    cEfcHandle* mpEfcHandleCarapace;  // offset: 0x5d08
    cEfcHandle* mpEfcHandleWeakPoint;  // offset: 0x5d10
    bool mIsWeakPointBreak;  // offset: 0x5d18
    bool mCreatedWeakPointEffect;  // offset: 0x5d19
    bool mCreatedGroundEffect;  // offset: 0x5d1a
    s32 mCarapaceLoopStopSe;  // offset: 0x5d1c
    f32 mSameEnchantTime;  // offset: 0x5d20
    s32 mEnchantType;  // offset: 0x5d24
    s32 mEnchantTypeOld;  // offset: 0x5d28
public:
    static const BitData ENCHANT_COL_BIT_MASK = 18446744073441116160u;
    static MyDTI DTI;
};

inline void* cEm015720LegCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEm015720LegCtrl::cEm015720LegCtrl() {
    this->mpEnemy = nullptr;
}

inline void* uEm015720::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uEm015720::uEm015720() {
    this->mpEnemySbc = nullptr;
    this->mSbcRno = 0;
    this->mSBCCollisionWaitCount = 0;
    this->mElementType = static_cast<nDDOGame::ELEMENT_TYPE>(1);
    this->mElementTypeOld = static_cast<nDDOGame::ELEMENT_TYPE>(1);
    this->mIsWeakPointBreak = false;
    this->mCreatedWeakPointEffect = false;
    this->mCreatedGroundEffect = false;
    this->mCarapaceLoopStopSe = -1;
    this->mSameEnchantTime = 0.0f;
    this->mpEfcHandleWeakPoint = nullptr;
    this->mpEfcHandleCarapace = nullptr;
    this->mpEm015720StateManager = nullptr;
    this->mEnchantType = -1;
    this->mEnchantTypeOld = -1;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cpEffectStatusManager.h"
#include "cpHpDamageCtrl.h"
#include "cpMotionSe.h"

inline MtAllocator* cEm015720LegCtrl::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cEm015720LegCtrl::DTI);
}

inline void cEm015720LegCtrl::setOwner(uEnemy* pEnemy) {
    // unproven
    mpEnemy = pEnemy;
}

inline void cEm015720LegCtrl::setup() {
    // unproven
    for (u32 i = 0; i < 4; i++) {
        mEm015720LegInfoArray.elems[i].resetData();
        mEm015720LegInfoArray.elems[i].mRegionNo = uEm015720::REGION_LEG_FRONT_RIGHT + i;
    }
}

inline cEm015720LegCtrl::cEm015720LegInfo::cEm015720LegInfo() {
    resetData();
}

inline void cEm015720LegCtrl::cEm015720LegInfo::resetData() {
    stepNo = 0;
    mRegionNo = -1;
}

inline MtAllocator* uEm015720::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uEm015720::DTI);
}

inline void uEm015720::killCarapaceSe() {
    if (this->mCarapaceLoopStopSe != -1) {
        if (this->mpMotionSe != nullptr) {
            rSoundRequest* pSeRes = this->mpMotionSe->getRequest(0);
            if (pSeRes != nullptr) {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSe(pSeRes, this->mCarapaceLoopStopSe, reinterpret_cast<uintptr>(this), this, 73, 0, nullptr, nullptr);
            }
        }
        this->mCarapaceLoopStopSe = -1;
    }
}

inline void uEm015720::updateChanceDown() {
    if (isDead() || !isObjStatus(0x80000000)) {
        mCreatedWeakPointEffect = false;
        mIsWeakPointBreak = false;
        mCreatedGroundEffect = false;
        return;
    }
    if (mpEffectStatusManager == nullptr) {
        return;
    }
    if (mCreatedWeakPointEffect) {
        bool isBreak = getHpDamageCtrlPtr()->isDead(REGION_SCAR);
        if (isBreak && !mIsWeakPointBreak) {
            requestWeakPointEffect();
        }
        u64 syncBit = isBreak ? 0x400000 : 0x200000;
        mpEffectStatusManager->onSyncFlag(syncBit);
    }
    if (mCreatedGroundEffect) {
        mpEffectStatusManager->onSyncFlag(0x800000);
    }
}

inline void* cEm015720LegCtrl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEm015720LegCtrl::DTI)->memAlloc(sz, align, ::cEm015720LegCtrl::DTI.::MtDTI::getID());
}

inline void cEm015720LegCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEm015720LegCtrl::DTI)->memFree(p_addr);
}

inline void* uEm015720::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uEm015720::DTI)->memAlloc(sz, align, ::uEm015720::DTI.::MtDTI::getID());
}

inline void uEm015720::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uEm015720::DTI)->memFree(p_addr);
}
