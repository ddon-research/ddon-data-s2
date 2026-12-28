#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cpComponent.h"
#include "../../generated/shared/nAction.h"
#include "rReaction.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cEmActAttackBase;
class cEmActBase;
class cEmActCatchBase;
class cEmActCaughtBase;
class cEmActDamageBase;
class cEmActDeadBase;
class cEmActFlyBase;
class cEmActHoverBase;
class cEmActMotPlay;
class cEmActNormalBase;
class cEmActTraceBase;
class cHitInfo;
class cHitInfoAfter;
class cReaction;
class rReaction;
class uDDOModel;
class uEnemy;

// Declarations
class cpReaction;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

class cpReaction : public cpComponent
{
    friend class cEmActAttackBase;
    friend class cEmActBase;
    friend class cEmActCatchBase;
    friend class cEmActCaughtBase;
    friend class cEmActDamageBase;
    friend class cEmActDeadBase;
    friend class cEmActFlyBase;
    friend class cEmActHoverBase;
    friend class cEmActMotPlay;
    friend class cEmActNormalBase;
    friend class cEmActTraceBase;
    friend class uEnemy;
public:
    enum
    {
        FLG_TURN_TO_ATTAKER = 1,
        FLG_DEAD_REACTION = 2,
        FLG_TARGET_CHANGE_ATTACKER = 4,
    };
public:
    class MyDTI;
    class cTriggerFree;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cTriggerFree : public MtObject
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
        cTriggerFree();
        virtual ~cTriggerFree() {}
    public:
        f32 mF32Free;  // offset: 0x8
        u32 mU32Free;  // offset: 0xc
        static MyDTI DTI;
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
    cpReaction();
    virtual ~cpReaction();
    virtual void setOwner(MtObject* pOwner);  // vtable slot 14
    void setResource(rReaction* pRes);
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void updatePtr();  // vtable slot 9
    bool isChoiceActNo();
    void clearChoiceActNo();
    bool isChoiceOptionFlgOr(u32 flg);
    bool isChoiceOptionFlgAnd(u32);
    void clearChoiceOptionFlg();
    u32 callbackShrink(cHitInfoAfter* pHitInfo);
    u32 callbackBlow(cHitInfoAfter* pHitInfo);
    u32 callbackDown(cHitInfoAfter* pHitInfo);
    u32 callbackShake(cHitInfoAfter* pHitInfo);
    u32 callbackRegionBreak(cHitInfoAfter* pHitInfo);
    u32 callbackRegionHit(cHitInfoAfter* pHitInfo);
    u32 callbackDamageAfter(cHitInfoAfter* pHitInfo);
    u32 callbackYoroyoro(cHitInfoAfter* pHitInfo);
    u32 callbackGuard(cHitInfo* pHitInfo);
private:
    void setTriggerFlag();
    u32 selectReaction(cHitInfoAfter& hitInfo, nAction::REACT_TRG trg);
    bool checkForceReaction(cHitInfoAfter& hitInfo, cReaction* pReact, nAction::REACT_TRG trg);
    u32 requestReaction(cReaction* pReact, u32 index);
    bool isTriggerCheck(cHitInfoAfter& hitInfo, cReaction* pReact, nAction::REACT_TRG trg, u32 index);
    bool checkCondition(cReaction* pReact, cHitInfoAfter& hitInfo);
    bool checkCondAction(cReaction::cCondition& cond);
    bool checkCondObjStatus(cReaction::cCondition& cond);
    bool checkCondMotSequence(cReaction::cCondition& cond);
    bool checkCondLife(cReaction::cCondition& cond);
    bool checkCondCondition(cReaction::cCondition& cond);
    bool checkCondDamageAng(cReaction::cCondition& cond, cHitInfoAfter& hitInfo);
    bool checkCondRegionBreak(cReaction::cCondition& cond);
    bool checkCondObjStatusExt(cReaction::cCondition& cond);
    bool checkCondRage(cReaction::cCondition& cond);
    bool checkCondDistAttacker(cReaction::cCondition& cond, cHitInfoAfter& hitInfo);
public:
    uDDOModel* mpModel;  // offset: 0x50
private:
    rReaction* mprReaction;  // offset: 0x58
    u32 mChoiceActNo;  // offset: 0x60
    u64 mTriggerFlag;  // offset: 0x68
    u32 mChoiceOptionFlg;  // offset: 0x70
    MtTypedArray<cTriggerFree> mTriggerFreeWorkArray;  // offset: 0x78
public:
    static MyDTI DTI;
private:
    static const u64 BIT_REACT_TRG_SHRINK = 2;
    static const u64 BIT_REACT_TRG_BLOW = 4;
    static const u64 BIT_REACT_TRG_DOWN = 8;
    static const u64 BIT_REACT_TRG_TIRED = 16;
    static const u64 BIT_REACT_TRG_REGION_BREAK = 256;
    static const u64 BIT_REACT_TRG_ALL_REGION_BREAK = 512;
    static const u64 BIT_REACT_TRG_REGION_HIT = 1024;
    static const u64 BIT_REACT_TRG_EROSION_BREAK = 65536;
    static const u64 BIT_REACT_TRG_ALL_EROSION_BREAK = 131072;
    static const u64 BIT_REACT_TRG_BIT_TABLE = 4294967296;
    static const u64 BIT_REACT_TRG_YOROYORO = 8589934592;
    static const u64 BIT_REACT_TRG_CONTINUE_DAMAGE = 17179869184;
    static const u64 BIT_REACT_TRG_GUARD = 34359738368;
};

inline void* cpReaction::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void cpReaction::clearChoiceActNo() {
    this->mChoiceActNo = 0xFFFFFFFF;
}

inline void cpReaction::clearChoiceOptionFlg() {
    this->mChoiceOptionFlg = 0;
}

inline void* cpReaction::cTriggerFree::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpReaction::cTriggerFree::cTriggerFree() {
    this->mF32Free = 0.0f;
    this->mU32Free = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cHitInfoAfter.h"
#include "cpActionManager.h"
#include "cpEnemyThink.h"
#include "cpHpDamageCtrl.h"
#include "cpOcdCtrl.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "../../XFramework/uModel.h"

inline bool cpReaction::checkCondAction(cReaction::cCondition& cond) {
    bool result = false;
    cpActionManager* pActMgr = mpModel->getActMgrPtr();
    if (pActMgr != nullptr) {
        result = pActMgr->getActionNo() == static_cast<u32>(cond.mParam0);
    }
    return result;
}

inline bool cpReaction::checkCondCondition(cReaction::cCondition& cond) {
    bool result = false;
    cpOcdCtrl* pOcd = mpModel->getOcdCtrlPtr();
    if (pOcd != nullptr) {
        result = pOcd->isOcdActive(static_cast<u32>(cond.mParam0));
    }
    return result;
}

inline bool cpReaction::checkCondDistAttacker(cReaction::cCondition& cond, cHitInfoAfter& hitInfo) {
    bool result = false;
    f32 distNearSq = static_cast<f32>(cond.mParam0) * static_cast<f32>(cond.mParam0);
    f32 distFarSq = static_cast<f32>(cond.mParam1) * static_cast<f32>(cond.mParam1);
    uDDOModel* pAtk = hitInfo.mCommonInfo.getAttckerPtr();
    if (pAtk != nullptr && pAtk->isEnable()) {
        f32 distSq = (mpModel->getWorldPos() - pAtk->getWorldPos()).lengthSq();
        if (distNearSq <= distSq && distSq <= distFarSq) {
            result = true;
        }
    }
    return result;
}

inline bool cpReaction::checkCondLife(cReaction::cCondition& cond) {
    bool result = false;
    cpHpDamageCtrl* pHp = mpModel->getHpDamageCtrlPtr();
    if (pHp != nullptr) {
        HP_DATATYPE hpMax = pHp->getHpMax(0);
        if (hpMax != 0) {
            const HP_DATATYPE hpRate = pHp->getHp(0) * 100 / hpMax;
            if (hpRate >= cond.mParam0 && hpRate <= cond.mParam1) {
                result = true;
            }
        }
    }
    return result;
}

inline bool cpReaction::checkCondMotSequence(cReaction::cCondition& cond) {
    bool result = false;
    u32 seq = mpModel->mMotion[MOT_BASE].getSequence(static_cast<u32>(cond.mParam0));
    if (seq & (1 << static_cast<u32>(cond.mParam1))) {
        result = true;
    }
    return result;
}

inline bool cpReaction::checkCondObjStatus(cReaction::cCondition& cond) {
    bool result = (mpModel->mObjStatus & cond.mParam0) != 0;
    return result;
}

inline bool cpReaction::checkCondObjStatusExt(cReaction::cCondition& cond) {
    bool result = mpModel->isObjStatusExt(cond.mParam0);
    return result;
}

inline bool cpReaction::checkCondRage(cReaction::cCondition& cond) {
    bool result = false;
    if (mpModel->isEnemy()) {
        result = static_cast<uEnemy*>(mpModel)->mpEnemyThink != nullptr && static_cast<uEnemy*>(mpModel)->mpEnemyThink->mIsRage;
    }
    return result;
}

inline bool cpReaction::checkCondRegionBreak(cReaction::cCondition& cond) {
    bool result = false;
    cpHpDamageCtrl* pHp = mpModel->getHpDamageCtrlPtr();
    if (pHp != nullptr) {
        result = pHp->isDead(static_cast<u32>(cond.mParam0));
    }
    return result;
}

inline bool cpReaction::checkForceReaction(cHitInfoAfter& hitInfo, cReaction* pReact, nAction::REACT_TRG trg) {
    bool result = false;
    if (trg == nAction::REACT_TRG_REGION_BREAK || trg == nAction::REACT_TRG_ALL_REGION_BREAK || trg == nAction::REACT_TRG_EROSION_BREAK || trg == nAction::REACT_TRG_ALL_EROSION_BREAK) {
        if (pReact->mForceReaction & 1) {
            if (hitInfo.mCommonInfo.mpAttackParam != nullptr) {
                hitInfo.mCommonInfo.mpAttackParam->mShrinkType2 = 1;
            }
            hitInfo.mBlowShrinkDmInfo.setForceShrinkType(nObjCollision::FORCE_REACTION_COMPONENT);
            result = true;
        }
        if (pReact->mForceReaction & 2) {
            if (hitInfo.mCommonInfo.mpAttackParam != nullptr) {
                hitInfo.mCommonInfo.mpAttackParam->mBlowType2 = 1;
            }
            hitInfo.mBlowShrinkDmInfo.setForceBlowType(nObjCollision::FORCE_REACTION_COMPONENT);
            result = true;
        }
        if (pReact->mForceReaction & 4) {
            hitInfo.mBlowShrinkDmInfo.setForceDownType(nObjCollision::FORCE_REACTION_COMPONENT);
            result = true;
        }
        if (pReact->mForceReaction & 8) {
            hitInfo.mBlowShrinkDmInfo.setForceShakeType(nObjCollision::FORCE_REACTION_COMPONENT);
            result = true;
        }
    }
    return result;
}

inline bool cpReaction::isChoiceOptionFlgOr(u32 flg) {
    return (mChoiceOptionFlg & flg) != 0;
}

inline u32 cpReaction::requestReaction(cReaction* pReact, u32 index) {
    u32 reqActNo = 0xffffffff;
    for (u32 i = 0; i < 4; i++) {
        cReaction::cAction& react = pReact->mReactAction[i];
        if (MtRandom::getInstance().randomU32() % 100 < react.mPercent) {
            if (mpModel->isObjStatus(512)) {
                reqActNo = react.mActNoDown;
            } else if (mpModel->isObjStatus(2)) {
                reqActNo = react.mActNoAir;
            } else {
                reqActNo = react.mActNoLand;
            }
            if (reqActNo != 0xffffffff) {
                if (pReact->mReactTrigger.mTrigger == nAction::REACT_TRG_CONTINUE_DAMAGE || pReact->mReactTrigger.mTrigger == nAction::REACT_TRG_GUARD) {
                    cTriggerFree* pFree = mTriggerFreeWorkArray.at(i);
                    if (pFree != nullptr) {
                        pFree->mF32Free = 0;
                        pFree->mU32Free = 0;
                    }
                }
                break;
            }
        }
    }
    return reqActNo;
}

inline MtAllocator* cpReaction::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpReaction::DTI);
}

inline void cpReaction::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpReaction::DTI)->memFree(p_addr);
}

inline void* cpReaction::cTriggerFree::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpReaction::cTriggerFree::DTI)->memAlloc(sz, align, ::cpReaction::cTriggerFree::DTI.::MtDTI::getID());
}

inline void cpReaction::cTriggerFree::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpReaction::cTriggerFree::DTI)->memFree(p_addr);
}
