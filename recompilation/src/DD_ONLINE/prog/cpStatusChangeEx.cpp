// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cpStatusChangeEx.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cEfcHandle.h"
#include "cEmWorkRateCtrl.h"
#include "cParentRegionStatus.h"
#include "cpDDMrlMgr.h"
#include "cpHpDamageCtrl.h"
#include "cpMotionSe.h"
#include "cpRegionStatusCtrl.h"
#include "cpStatusChange.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nRegionStatus.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../generated/shared/nStatusEnemy.h"
#include "rRegionBreakInfo.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpStatusChangeEx::getDTI() const {
    return cpStatusChangeEx::DTI;
}

void* cpStatusChangeEx::operator new(size_t sz, u32 align) {
    return cpStatusChangeEx::getAllocator()->memAlloc(sz, align, cpStatusChangeEx::DTI.getID());
}

cpStatusChangeEx::cpStatusChangeEx() {
    memset(static_cast<void*>(&mIsLoopSeCalled[0]), 0, 362ul);
}

void cpStatusChangeEx::setup() {
    this->cpStatusChange::setup();
    setMontageBitProgMask(0xFFFFFFFF00000000ul);
    setCollisionBitProgMask(0xFFFFFFFF00000001ul);
}

void cpStatusChangeEx::kill() {
    callbackChangeStatusEx(nStatusEnemy::TYPE_EX_UNIT_KILL, nStatusEnemy::STATUS_CHANGE_REASON_MOVE, 0u, 0u, 0.0f, 0.0f);
}

void cpStatusChangeEx::updateEfcHandle() {
    static_cast<sEffectExt*>(sEffect::getInstance())->updateEffectHandlePtrArray(&mEfcHandleAlwaysArray);
}

void cpStatusChangeEx::callbackChangeStatusEx(nStatusEnemy::CHECK_STATUS_TYPE_EX checkType, nStatusEnemy::STATUS_CHANGE_REASON reason, u32 param0, u32 param1, f32 param2, f32 param3) {
    switch (static_cast<unsigned int>(checkType - 2)) {
        case 0:
        {
            callbackSetup();
            break;
        }
        case 1:
        {
            callbackRegionBreak(static_cast<nRegionStatus::P_REGION_TYPE>(param0), reason);
            break;
        }
        case 2:
        {
            callbackRegionRegenerate(static_cast<nRegionStatus::P_REGION_TYPE>(param0), reason);
            break;
        }
        case 3:
        {
            callbackDead();
            break;
        }
        case 4:
        {
            callbackMoveFreezeOn();
            break;
        }
        case 5:
        {
            callbackMoveFreezeOff();
            break;
        }
        case 6:
        {
            callbackUnitKill();
            break;
        }
        default:
        {
            break;
        }
    }
}

void cpStatusChangeEx::updateChangeStatus() {
    this->cpStatusChange::updateChangeStatus();
    if (mpEnemy->getRegionStatusCtrlPtr() != nullptr) {
        mpEnemy->getRegionStatusCtrlPtr()->updateRegionStatus();
    }
    mEmWorkRateCtrl.updateEmWorkRate();
    if (!mpEnemy->isMaster()) {
        return;
    }
    setToContextAllBit();
}

void cpStatusChangeEx::callbackSetup() {
    cpHpDamageCtrl* pHpDamageCtrl = mpEnemy->getHpDamageCtrlPtr();
    if (pHpDamageCtrl != nullptr) {
        u32 regionNum = pHpDamageCtrl->getParentRegionNum();
        for (u32 i = 0; i < regionNum; i++) {
            const cParentRegionStatus* pRegion = pHpDamageCtrl->getParentRegion(i);
            if (pRegion != nullptr && !pRegion->isMainRegion()) {
                if (pRegion->isDead()) {
                    callbackChangeStatusEx(nStatusEnemy::TYPE_EX_REGION_BREAK, nStatusEnemy::STATUS_CHANGE_REASON_SETUP, pRegion->getNo(), 0, 0.0f, 0.0f);
                } else {
                    callbackChangeStatusEx(nStatusEnemy::TYPE_EX_REGION_REGENERATE, nStatusEnemy::STATUS_CHANGE_REASON_SETUP, pRegion->getNo(), 0, 0.0f, 0.0f);
                }
            }
        }
    }
    changeCollisionBitProg(0, true, true);
    sEffectExt::EfcParam param;
    param.mpParent = mpEnemy;
    static_cast<sEffectExt*>(sEffect::getInstance())->setAlwaysEffect(mpEnemy, param, &mEfcHandleAlwaysArray);
    if (!mIsLoopSeCalled[360]) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(
            mpEnemy->mpMotionSe != nullptr ? mpEnemy->mpMotionSe->getRequest(0u) : nullptr, 720u, mpEnemy, mpEnemy, -1);
        mIsLoopSeCalled[360] = true;
    }
    if (!mIsLoopSeCalled[361]) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(
            mpEnemy->mpMotionSe != nullptr ? mpEnemy->mpMotionSe->getRequest(0u) : nullptr, 721u, mpEnemy, mpEnemy, -1);
        mIsLoopSeCalled[361] = true;
    }
}

void cpStatusChangeEx::callbackRegionBreak(nRegionStatus::P_REGION_TYPE regionNo, nStatusEnemy::STATUS_CHANGE_REASON reason) {
    changeMontageBitProg(regionNo + 53, true, true);
    changeMontageBitProg(regionNo + 43, false, true);
    changeCollisionBitProg(regionNo + 49, true, true);
    changeCollisionBitProg(regionNo + 39, false, true);
    if (mpEnemy->mpDDMrlMgr != nullptr) {
        mpEnemy->mpDDMrlMgr->requestMaterialAnimationPartsbreak(regionNo);
    }
    if (reason != 0) {
        sEffectExt::EfcParam effectParam;
        effectParam.mpParent = mpEnemy;
        static_cast<sEffectExt*>(sEffect::getInstance())->setPartsbreakEffect(mpEnemy, regionNo, effectParam, nullptr);
        rSoundRequest* pSoundRes = mpEnemy->mpMotionSe != nullptr ? mpEnemy->mpMotionSe->getRequest(0u) : nullptr;
        if (pSoundRes != nullptr) {
            u32 reqNo = regionNo + 500;
            sSoundExt* pSound = static_cast<sSoundExt*>(sSound::getInstance());
            uEnemy* pEnemy = mpEnemy;
            s32 joint = -1;
            if (pEnemy->getHpDamageCtrlPtr() != nullptr) {
                const cRegionBreakInfo* pInfo = pEnemy->getHpDamageCtrlPtr()->getRegionBreakInfo(regionNo);
                if (pInfo != nullptr) {
                    joint = pInfo->getRegionJointNo();
                }
            }
            pSound->requestSeEx(pSoundRes, reqNo, pEnemy, pEnemy, joint);
        }
    }
}

void cpStatusChangeEx::callbackRegionRegenerate(nRegionStatus::P_REGION_TYPE regionNo, nStatusEnemy::STATUS_CHANGE_REASON reason) {
    changeMontageBitProg(regionNo + 53, false, true);
    changeMontageBitProg(regionNo + 43, true, true);
    changeCollisionBitProg(regionNo + 49, false, true);
    changeCollisionBitProg(regionNo + 39, true, true);
    if (reason != 0) {
        sEffectExt::EfcParam effectParam;
        effectParam.mpParent = mpEnemy;
        static_cast<sEffectExt*>(sEffect::getInstance())->setPartsrevivalEffect(mpEnemy, regionNo, effectParam, nullptr);
        rSoundRequest* pSoundRes = mpEnemy->mpMotionSe != nullptr ? mpEnemy->mpMotionSe->getRequest(0u) : nullptr;
        if (pSoundRes != nullptr) {
            u32 reqNo = regionNo + 2500;
            sSoundExt* pSound = static_cast<sSoundExt*>(sSound::getInstance());
            uEnemy* pEnemy = mpEnemy;
            s32 joint = -1;
            if (pEnemy->getHpDamageCtrlPtr() != nullptr) {
                const cRegionBreakInfo* pInfo = pEnemy->getHpDamageCtrlPtr()->getRegionBreakInfo(regionNo);
                if (pInfo != nullptr) {
                    joint = pInfo->getRegionJointNo();
                }
            }
            pSound->requestSeEx(pSoundRes, reqNo, pEnemy, pEnemy, joint);
        }
    }
}

void cpStatusChangeEx::callbackDead() {
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(&mEfcHandleAlwaysArray, 1u);
    if (!mIsLoopSeCalled[360]) {
        sSound* t0 = sSound::getInstance();
        if (mpEnemy->mpMotionSe != nullptr) {
            rSoundRequest* t1 = mpEnemy->mpMotionSe->getRequest(0u);
            static_cast<sSoundExt*>(t0)->requestSeEx(t1, 720u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
            mIsLoopSeCalled[360] = true;
            if (!mIsLoopSeCalled[361]) {
                sSound* t2 = sSound::getInstance();
                if (mpEnemy->mpMotionSe != nullptr) {
                    rSoundRequest* t3 = mpEnemy->mpMotionSe->getRequest(0u);
                    static_cast<sSoundExt*>(t2)->requestSeEx(t3, 721u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
                } else {
                    static_cast<sSoundExt*>(t2)->requestSeEx(static_cast<rSoundRequest*>(nullptr), 721u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
                }
                mIsLoopSeCalled[361] = true;
            }
        } else {
            static_cast<sSoundExt*>(t0)->requestSeEx(static_cast<rSoundRequest*>(nullptr), 720u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
            mIsLoopSeCalled[360] = true;
            if (!mIsLoopSeCalled[361]) {
                sSound* t2 = sSound::getInstance();
                if (mpEnemy->mpMotionSe != nullptr) {
                    rSoundRequest* t3 = mpEnemy->mpMotionSe->getRequest(0u);
                    static_cast<sSoundExt*>(t2)->requestSeEx(t3, 721u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
                } else {
                    static_cast<sSoundExt*>(t2)->requestSeEx(static_cast<rSoundRequest*>(nullptr), 721u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
                }
                mIsLoopSeCalled[361] = true;
            }
        }
    } else {
        if (!mIsLoopSeCalled[361]) {
            sSound* t2 = sSound::getInstance();
            if (mpEnemy->mpMotionSe != nullptr) {
                rSoundRequest* t3 = mpEnemy->mpMotionSe->getRequest(0u);
                static_cast<sSoundExt*>(t2)->requestSeEx(t3, 721u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
            } else {
                static_cast<sSoundExt*>(t2)->requestSeEx(static_cast<rSoundRequest*>(nullptr), 721u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
            }
            mIsLoopSeCalled[361] = true;
        }
    }
}

void cpStatusChangeEx::callbackMoveFreezeOn() {
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(&mEfcHandleAlwaysArray, 1u);
    if (!mIsLoopSeCalled[360]) {
        sSound* t0 = sSound::getInstance();
        if (mpEnemy->mpMotionSe != nullptr) {
            rSoundRequest* t1 = mpEnemy->mpMotionSe->getRequest(0u);
            static_cast<sSoundExt*>(t0)->requestSeEx(t1, 720u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
            mIsLoopSeCalled[360] = true;
            if (!mIsLoopSeCalled[361]) {
                sSound* t2 = sSound::getInstance();
                if (mpEnemy->mpMotionSe != nullptr) {
                    rSoundRequest* t3 = mpEnemy->mpMotionSe->getRequest(0u);
                    static_cast<sSoundExt*>(t2)->requestSeEx(t3, 721u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
                } else {
                    static_cast<sSoundExt*>(t2)->requestSeEx(static_cast<rSoundRequest*>(nullptr), 721u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
                }
                mIsLoopSeCalled[361] = true;
            }
        } else {
            static_cast<sSoundExt*>(t0)->requestSeEx(static_cast<rSoundRequest*>(nullptr), 720u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
            mIsLoopSeCalled[360] = true;
            if (!mIsLoopSeCalled[361]) {
                sSound* t2 = sSound::getInstance();
                if (mpEnemy->mpMotionSe != nullptr) {
                    rSoundRequest* t3 = mpEnemy->mpMotionSe->getRequest(0u);
                    static_cast<sSoundExt*>(t2)->requestSeEx(t3, 721u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
                } else {
                    static_cast<sSoundExt*>(t2)->requestSeEx(static_cast<rSoundRequest*>(nullptr), 721u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
                }
                mIsLoopSeCalled[361] = true;
            }
        }
    } else {
        if (!mIsLoopSeCalled[361]) {
            sSound* t2 = sSound::getInstance();
            if (mpEnemy->mpMotionSe != nullptr) {
                rSoundRequest* t3 = mpEnemy->mpMotionSe->getRequest(0u);
                static_cast<sSoundExt*>(t2)->requestSeEx(t3, 721u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
            } else {
                static_cast<sSoundExt*>(t2)->requestSeEx(static_cast<rSoundRequest*>(nullptr), 721u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
            }
            mIsLoopSeCalled[361] = true;
        }
    }
}

void cpStatusChangeEx::callbackMoveFreezeOff() {
    sEffectExt::EfcParam param;
    param.mpParent = mpEnemy;
    static_cast<sEffectExt*>(sEffect::getInstance())->setAlwaysEffect(mpEnemy, param, &mEfcHandleAlwaysArray);
    if (!mIsLoopSeCalled[360]) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(
            mpEnemy->mpMotionSe != nullptr ? mpEnemy->mpMotionSe->getRequest(0u) : nullptr, 720u, mpEnemy, mpEnemy, -1);
        mIsLoopSeCalled[360] = true;
    }
    if (!mIsLoopSeCalled[361]) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(
            mpEnemy->mpMotionSe != nullptr ? mpEnemy->mpMotionSe->getRequest(0u) : nullptr, 721u, mpEnemy, mpEnemy, -1);
        mIsLoopSeCalled[361] = true;
    }
}

void cpStatusChangeEx::callbackUnitKill() {
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(&mEfcHandleAlwaysArray, 1u);
    if (!mIsLoopSeCalled[360]) {
        sSound* t0 = sSound::getInstance();
        if (mpEnemy->mpMotionSe != nullptr) {
            rSoundRequest* t1 = mpEnemy->mpMotionSe->getRequest(0u);
            static_cast<sSoundExt*>(t0)->requestSeEx(t1, 720u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
            mIsLoopSeCalled[360] = true;
            if (!mIsLoopSeCalled[361]) {
                sSound* t2 = sSound::getInstance();
                if (mpEnemy->mpMotionSe != nullptr) {
                    rSoundRequest* t3 = mpEnemy->mpMotionSe->getRequest(0u);
                    static_cast<sSoundExt*>(t2)->requestSeEx(t3, 721u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
                } else {
                    static_cast<sSoundExt*>(t2)->requestSeEx(static_cast<rSoundRequest*>(nullptr), 721u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
                }
                mIsLoopSeCalled[361] = true;
            }
        } else {
            static_cast<sSoundExt*>(t0)->requestSeEx(static_cast<rSoundRequest*>(nullptr), 720u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
            mIsLoopSeCalled[360] = true;
            if (!mIsLoopSeCalled[361]) {
                sSound* t2 = sSound::getInstance();
                if (mpEnemy->mpMotionSe != nullptr) {
                    rSoundRequest* t3 = mpEnemy->mpMotionSe->getRequest(0u);
                    static_cast<sSoundExt*>(t2)->requestSeEx(t3, 721u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
                } else {
                    static_cast<sSoundExt*>(t2)->requestSeEx(static_cast<rSoundRequest*>(nullptr), 721u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
                }
                mIsLoopSeCalled[361] = true;
            }
        }
    } else {
        if (!mIsLoopSeCalled[361]) {
            sSound* t2 = sSound::getInstance();
            if (mpEnemy->mpMotionSe != nullptr) {
                rSoundRequest* t3 = mpEnemy->mpMotionSe->getRequest(0u);
                static_cast<sSoundExt*>(t2)->requestSeEx(t3, 721u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
            } else {
                static_cast<sSoundExt*>(t2)->requestSeEx(static_cast<rSoundRequest*>(nullptr), 721u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), -1);
            }
            mIsLoopSeCalled[361] = true;
        }
    }
}

inline cpStatusChangeEx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpStatusChangeEx::MyDTI cpStatusChangeEx::DTI("cpStatusChangeEx", &::cpStatusChange::DTI, 5936ul, 0u, 0u);

MtObject* cpStatusChangeEx::MyDTI::newInstance() const {
    return new (16u) cpStatusChangeEx;
}

template MtTypedArray<cEfcHandle>::~MtTypedArray();

