// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEm015010.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cBlowShrinkInfo.h"
#include "cChildRegionStatus.h"
#include "cHitInfoAfter.h"
#include "cThinkMgr.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpCorePointCtrl.h"
#include "cpEnemyThink.h"
#include "cpHpDamageCtrl.h"
#include "cpOcdCtrl.h"
#include "cpReaction.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "sEnemyManager.h"
#include "uDDOModel.h"
#include "uEm2LegL.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uEm015010::getDTI() const {
    return uEm015010::DTI;
}

void uEm015010::setup() {
    this->uEnemy::setup();
    mYoroyoroInfo.mEnduranceMax = sEnemyManager::getInstance()->getEmAdjustParam(nEnemy::EM_ADJUST_GORE_YOROYORO_VALUE);
    mYoroyoroInfo.mCureSpeed = sEnemyManager::getInstance()->getEmAdjustParam(nEnemy::EM_ADJUST_GORE_YOROYORO_RECOVER_SPEED);
    mCalcYoroyoro = true;
    mYoroyoroInfo.reset();
}

void uEm015010::before() {
    this->uEnemy::before();
    mYoroyoroInfo.update(getDeltaTime());
}

void uEm015010::callbackDamageAfter_apply(cHitInfoAfter* pHitInfo) {
    this->uEnemy::callbackDamageAfter_apply(pHitInfo);
    if (pHitInfo->mCommonInfo.mpAttackParam->mAttackID != 8) {
        return;
    }
    if (!mCalcYoroyoro) {
        return;
    }
    mYoroyoroInfo.updateEndurance(pHitInfo->mBlowShrinkDmInfo.mShakeValue);
    if (!mYoroyoroInfo.mIsActive) {
        return;
    }
    applyYoroyoroDamage(pHitInfo);
}

void uEm015010::applyYoroyoroDamage(cHitInfoAfter* pHitInfo) {
    if (!getOcdCtrlPtr()->isOcdActive(4109u)) {
        if (!getOcdCtrlPtr()->isOcdActive(4107u)) {
            if (!getOcdCtrlPtr()->isOcdActive(4106u)) {
                bool t0 = getOcdCtrlPtr()->isOcdActive(4099u);
                if ((mObjStatus & 2ul) == 0) {
                    if (!t0) {
                        mYoroyoroInfo.mIsActive = false;
                        callbackYoroyoro(pHitInfo);
                        return;
                    }
                }
            }
        }
    }
    mYoroyoroInfo.holdOneEndurance();
}

bool uEm015010::callbackYoroyoro(cHitInfoAfter* pHitInfo) {
    if (getActMgrPtr() != nullptr) {
        if (mGuardComponent.mpActionRequest != nullptr) {
            if (getActMgrPtr()->checkPriority(nAction::PRIO_DMG_YOROYORO, pHitInfo, false)) {
                if (getHpDamageCtrlPtr() != nullptr) {
                    if (getHpDamageCtrlPtr()->mIsRequestDie) {
                        return false;
                    }
                }
                if (mpReaction != nullptr) {
                    u32 ActNo = mpReaction->callbackYoroyoro(pHitInfo);
                    if (ActNo != 0xFFFFFFFFu) {
                        getActionRequestPtr()->mDamageAction = ActNo;
                        getActionRequestPtr()->mDamageActionReq = ActNo;
                        getOcdCtrlPtr()->reqOcdCure(4099u);
                        if (mpEnemyThink != nullptr) {
                            mpEnemyThink->mcThink.startMainThinkTbl();
                        }
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    return false;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

void uEm015010::resetYoroyoro() {
    mYoroyoroInfo.reset();
}

void uEm015010::makeBlowShrinkDefenceInfo(cHitInfoAfter* pHitInfo) {
    this->uEnemy::makeBlowShrinkDefenceInfo(pHitInfo);
    if (pHitInfo == nullptr) {
        return;
    }
    const cChildRegionStatus* pRegion = pHitInfo->mCommonInfo.mpChildRegion;
    if (pRegion == nullptr) {
        return;
    }
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    if (pAttackParam == nullptr) {
        return;
    }
    if (mpCorePointCtrl == nullptr) {
        return;
    }
    if (getActMgrPtr() == nullptr) {
        return;
    }
    if ((getActMgrPtr()->getActionNo() & 0xFFFFFFFDu) != 8308) {
        return;
    }
    if (pAttackParam->mAttackID == 8) {
        return;
    }
    u32 regionNo = pRegion->mNo;
    if (!mpCorePointCtrl->isCorePointActive(regionNo, nRegionStatus::CORE_POINT_TYPE_CORE_POINT)) {
        return;
    }
    f32 adj = sEnemyManager::getInstance()->getEmAdjustParam(nEnemy::EM_ADJUST_GORE_YOROYORO_CORE_POINT_ADJ);
    pHitInfo->mBlowShrinkDmInfo.mShakeDefenceAdj[3] = pHitInfo->mBlowShrinkDmInfo.mShakeDefenceAdj[3] + adj;
}

inline uEm015010::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEm015010::MyDTI uEm015010::DTI("uEm015010", &::uEm2LegL::DTI, 23808ul, 0u, 0u);

MtObject* uEm015010::MyDTI::newInstance() const {
    return new (16u) uEm015010;
}

