// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpHmHeadCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtEaseCurve.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "cContextInterface.h"
#include "cDelegate.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpComponent.h"
#include "cpHeadCtrl.h"
#include "cpLockOn.h"
#include "cpRootComponent.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sLockOnManager.h"
#include "sSetManager.h"
#include "sSoundManager.h"
#include "sTalkManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uHumanEnemy.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cpHmHeadCtrl::cActParam::MyDTI::newInstance() const {
    return new (16u) cpHmHeadCtrl::cActParam;
}

MtObject* cpHmHeadCtrl::MyDTI::newInstance() const {
    return new (16u) cpHmHeadCtrl;
}

void* cpHmHeadCtrl::operator new(size_t sz, u32 align) {
    return cpHmHeadCtrl::getAllocator()->memAlloc(sz, align, cpHmHeadCtrl::DTI.getID());
}

cpHmHeadCtrl::cpHmHeadCtrl() : mpHuman(nullptr), mDefaultCurve(0.0f, 0.0f, 0.245f, 0.3f, 0.446f, 0.123f, 0.71f, 0.04f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f), mCtrlMode(C_MODE_NORMAL), mOldActNo(0xffffffff), mWaitTime(90.0f), mWaitTimer(90.0f), mActPattern(0), mOldActPattern(0), mActIndex(0), mActTimer(0.0f), mActTimer2(0.0f), mActState(0), mThroughRequest(false) {
    mActTbl[0][0].init(mDefaultCurve, 1, 1, 30.0f, 30.0f);
    mActTbl[0][1].init(mDefaultCurve, 2, 2, 60.0f, 30.0f);
    mActTbl[0][2].init(mDefaultCurve, 0, 3, 30.0f, 30.0f);
    mActTbl[0][3] = cActParam();
    mActTbl[0][4] = cActParam();
    mActTbl[1][0].init(mDefaultCurve, 5, 1, 40.0f, 30.0f);
    mActTbl[1][1].init(mDefaultCurve, 0, 2, 40.0f, 30.0f);
    mActTbl[1][2] = cActParam();
    mActTbl[1][3] = cActParam();
    mActTbl[1][4] = cActParam();
    mActTbl[2][0].init(mDefaultCurve, 6, 1, 30.0f, 30.0f);
    mActTbl[2][1].init(mDefaultCurve, 0, 2, 30.0f, 30.0f);
    mActTbl[2][2] = cActParam();
    mActTbl[2][3] = cActParam();
    mActTbl[2][4] = cActParam();
    mTargetOfsTbl[0] = MtVector3(0.0f, 0.0f, 50.0f);
    mTargetOfsTbl[1] = MtVector3(-50.0f, 0.0f, 25.0f);
    mTargetOfsTbl[2] = MtVector3(50.0f, 0.0f, 25.0f);
    mTargetOfsTbl[3] = MtVector3(-50.0f, 0.0f, -25.0f);
    mTargetOfsTbl[4] = MtVector3(50.0f, 0.0f, -25.0f);
    mTargetOfsTbl[5] = MtVector3(-50.0f, 20.0f, 25.0f);
    mTargetOfsTbl[6] = MtVector3(50.0f, 20.0f, 25.0f);
}

void cpHmHeadCtrl::setOwner(MtObject* pOwner) {
    cpComponent::setOwner(pOwner);
    mpHuman = static_cast<uHuman*>(pOwner->cast(uHuman::DTI));
}

void cpHmHeadCtrl::setup() {
    cpComponent::setup();
    if (mpHuman != nullptr && mpHuman->mpHeadCtrl != nullptr) {
        mpHuman->mpHeadCtrl->setActive(false);
    }
    cpRootComponent* pRootComponent = static_cast<cpRootComponent*>(getRootComponent());
    if (pRootComponent != nullptr) {
        pRootComponent->compMoveAfter.add(this, &cpHmHeadCtrl::compMoveAfter, "");
    }
}

void cpHmHeadCtrl::compMoveAfter() {
    if (!isActive()) {
        return;
    }
    if (mpHuman == nullptr) {
        return;
    }
    bool t0 = mThroughRequest;
    mThroughRequest = false;
    if (t0) {
        mWaitTimer = mWaitTime;
        mActTimer2 = 0.0f;
        mActState = 0;
        mActIndex = 0;
        mActTimer = 0.0f;
        mActPattern = 0;
        mOldActPattern = 0;
        mpHuman->mpHeadCtrl->mFlag = mpHuman->mpHeadCtrl->mFlag & 0xFFFFFFFEu;
        mpHuman->mpHeadCtrl->mAngleSpeedRate = 1.0f;
        mpHuman->mpHeadCtrl->mPitchSpeedRate = 1.0f;
        mpHuman->mpHeadCtrl->setActive(false);
    } else {
        if (sSoundManager::getInstance()->getBattleState() != sBattleState::SYS_STATE_NORMAL) {
            if (mCtrlMode != C_MODE_BATTLE) {
                mWaitTimer = mWaitTime;
                mActTimer2 = 0.0f;
                mActState = 0;
                mActIndex = 0;
                mActTimer = 0.0f;
                mActPattern = 0;
                mOldActPattern = 0;
                mpHuman->mpHeadCtrl->mFlag = mpHuman->mpHeadCtrl->mFlag & 0xFFFFFFFEu;
                mpHuman->mpHeadCtrl->mAngleSpeedRate = 1.0f;
                mpHuman->mpHeadCtrl->mPitchSpeedRate = 1.0f;
                mpHuman->mpHeadCtrl->setActive(false);
            }
            mCtrlMode = C_MODE_BATTLE;
            updateBattleMode();
        } else {
            uDDOModel* pTouchTarget = mpHuman->getTouchSelectTarget();
            if (pTouchTarget != nullptr) {
                if (pTouchTarget->mIsCharacter) {
                    if (mCtrlMode != C_MODE_TOUCH_TARGET) {
                        mWaitTimer = mWaitTime;
                        mActTimer2 = 0.0f;
                        mActState = 0;
                        mActIndex = 0;
                        mActTimer = 0.0f;
                        mActPattern = 0;
                        mOldActPattern = 0;
                        mpHuman->mpHeadCtrl->mFlag = mpHuman->mpHeadCtrl->mFlag & 0xFFFFFFFEu;
                        mpHuman->mpHeadCtrl->mAngleSpeedRate = 1.0f;
                        mpHuman->mpHeadCtrl->mPitchSpeedRate = 1.0f;
                        mpHuman->mpHeadCtrl->setActive(false);
                    }
                    mCtrlMode = C_MODE_TOUCH_TARGET;
                    updateLookAtTouchTargetMode();
                } else {
                    if (mCtrlMode != C_MODE_NORMAL) {
                        mWaitTimer = mWaitTime;
                        mActTimer2 = 0.0f;
                        mActState = 0;
                        mActIndex = 0;
                        mActTimer = 0.0f;
                        mActPattern = 0;
                        mOldActPattern = 0;
                        mpHuman->mpHeadCtrl->mFlag = mpHuman->mpHeadCtrl->mFlag & 0xFFFFFFFEu;
                        mpHuman->mpHeadCtrl->mAngleSpeedRate = 1.0f;
                        mpHuman->mpHeadCtrl->mPitchSpeedRate = 1.0f;
                        mpHuman->mpHeadCtrl->setActive(false);
                    }
                    mCtrlMode = C_MODE_NORMAL;
                    updateNormalMode();
                }
            } else {
                if (mCtrlMode != C_MODE_NORMAL) {
                    mWaitTimer = mWaitTime;
                    mActTimer2 = 0.0f;
                    mActState = 0;
                    mActIndex = 0;
                    mActTimer = 0.0f;
                    mActPattern = 0;
                    mOldActPattern = 0;
                    mpHuman->mpHeadCtrl->mFlag = mpHuman->mpHeadCtrl->mFlag & 0xFFFFFFFEu;
                    mpHuman->mpHeadCtrl->mAngleSpeedRate = 1.0f;
                    mpHuman->mpHeadCtrl->mPitchSpeedRate = 1.0f;
                    mpHuman->mpHeadCtrl->setActive(false);
                }
                mCtrlMode = C_MODE_NORMAL;
                updateNormalMode();
            }
        }
    }
}

void cpHmHeadCtrl::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->isEnable()) {
        return;
    }
    mpHuman = nullptr;
}

void cpHmHeadCtrl::move() {
}

__attribute__((weak)) void cpHmHeadCtrl::updateNormalMode() {
    DDON_STUB("cpHmHeadCtrl::updateNormalMode")
    /* stub */
}

void cpHmHeadCtrl::updateBattleMode() {
    if (!mpHuman->mIsHumanEnemy) {
        MtVector3 target;
        bool isFind = false;
        cpLockOn::cLockOnTarget* pLock = sLockOnManager::getInstance()->searchLockOnTarget(mpHuman, cpLockOn::MODE_NEAREST, 500.0f, -1.0f, 0, 300.0f, nullptr);
        if (pLock != nullptr) {
            target = pLock->mPos;
            isFind = true;
        }
        if (isFind) {
            mpHuman->mpHeadCtrl->setActive(true);
            mpHuman->mpHeadCtrl->setTargetPos(target);
        } else {
            mpHuman->mpHeadCtrl->setActive(false);
        }
    } else {
        uHumanEnemy* pEm = static_cast<uHumanEnemy*>(mpHuman);
        if (pEm->getContextInterface().getTargetUid() != 0) {
            uBaseModel* pMod = sSetManager::getInstance()->getLayoutUnit(pEm->getContextInterface().getTargetUid());
            if (pMod != nullptr) {
                uDDOModel* pTag = static_cast<uDDOModel*>(pMod->cast(uDDOModel::DTI));
                if (pTag != nullptr) {
                    MtVector3 tagetPos;
                    uModel::Joint* pJnt4 = pTag->getJointFromNo(4);
                    if (pJnt4 != nullptr) {
                        tagetPos = pJnt4->getWorldPos();
                        mpHuman->mpHeadCtrl->setActive(true);
                        mpHuman->mpHeadCtrl->setTargetPos(tagetPos);
                        return;
                    }
                }
                mpHuman->mpHeadCtrl->setActive(false);
            }
        } else {
            mpHuman->mpHeadCtrl->setActive(false);
        }
    }
}

void cpHmHeadCtrl::updateLookAtTouchTargetMode() {
    if (!mpHuman->isMaster()) {
        reset();
        return;
    }
    if (!sTalkManager::getInstance()->isTalkNow()) {
        reset();
        return;
    }
    u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
    switch (actNo) {
        case nHuman::ACT_WALK:
        case nHuman::ACT_RUN:
            break;
        default:
            if (!mpHuman->isFootWork()) {
                reset();
                return;
            }
            break;
    }
    uDDOModel* pTouchTarget = mpHuman->getTouchSelectTarget();
    bool isValid = false;
    if (pTouchTarget != nullptr && pTouchTarget->isCharacter()) {
        f32 lengthSq = (mpHuman->mPos - pTouchTarget->mPos).lengthSq();
        if (lengthSq > 900.0f) {
            isValid = true;
        }
    }
    if (isValid) {
        MtVector3 pos = pTouchTarget->getWorldMatrix(4).pos();
        clearHeadCtrl();
        mpHuman->mpHeadCtrl->onFlag(cpHeadCtrl::FLAG_DISABLE_SEQUENCE);
        mpHuman->mpHeadCtrl->setActive(true);
        mpHuman->mpHeadCtrl->setTargetPos(pos);
    } else {
        mpHuman->mpHeadCtrl->offFlag(cpHeadCtrl::FLAG_DISABLE_SEQUENCE);
        mpHuman->mpHeadCtrl->setActive(false);
    }
}

const MtDTI& cpHmHeadCtrl::getDTI() const {
    return cpHmHeadCtrl::DTI;
}

void cpHmHeadCtrl::setActive(bool active) {
    mActive = active;
    if (!active) {
        mWaitTimer = mWaitTime;
        mActTimer2 = 0.0f;
        mActState = 0;
        mActIndex = 0;
        mActTimer = 0.0f;
        mActPattern = 0;
        mOldActPattern = 0;
        mpHuman->mpHeadCtrl->mFlag = mpHuman->mpHeadCtrl->mFlag & 0xFFFFFFFEu;
        mpHuman->mpHeadCtrl->mAngleSpeedRate = 1.0f;
        mpHuman->mpHeadCtrl->mPitchSpeedRate = 1.0f;
        mpHuman->mpHeadCtrl->setActive(false);
    }
}

const MtDTI& cpHmHeadCtrl::cActParam::getDTI() const {
    return cpHmHeadCtrl::cActParam::DTI;
}

inline cpHmHeadCtrl::cActParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpHmHeadCtrl::cActParam::MyDTI cpHmHeadCtrl::cActParam::DTI("cpHmHeadCtrl::cActParam", &::MtObject::DTI, 88ul, 0u, 0u);

inline cpHmHeadCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpHmHeadCtrl::MyDTI cpHmHeadCtrl::DTI("cpHmHeadCtrl", &::cpComponent::DTI, 1648ul, 0u, 0u);

