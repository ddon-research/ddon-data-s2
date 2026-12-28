// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cEmActCatch.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "cAction.h"
#include "cContextInterface.h"
#include "cEnemyAction.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpCatchCtrl.h"
#include "cpOcdCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cEmActCatchStart::MyDTI::newInstance() const {
    return new (16u) cEmActCatchStart;
}

void cEmActCatchStart::init() {
    this->cEmActCatchBase::init();
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActCatchStart::move() {
    this->cEmActCatchBase::move();
    if (mpModel == nullptr) {
        return;
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    if (mpModel->isMaster()) {
        uDDOModel* pTgt = mpModel->getTarget();
        if (pTgt != nullptr) {
            if (pTgt->isEnable()) {
                if (pTgt->isMaster()) {
                    setEndAction(static_cast<unsigned int>(static_cast<long>(mpParam->mParam4)));
                } else {
                    setEndAction(mpParam->getNextAction());
                }
            } else {
                setEndAction(static_cast<unsigned int>(static_cast<long>(mpParam->mParam4)));
            }
        } else {
            setEndAction(static_cast<unsigned int>(static_cast<long>(mpParam->mParam4)));
        }
        endAction();
    } else {
        setEndAction(mpParam->getNextAction());
    }
}

void cEmActCatchStart::final() {
    this->cEmActCatchBase::final();
}

MtObject* cEmActCatchWait::MyDTI::newInstance() const {
    return new (16u) cEmActCatchWait;
}

void cEmActCatchWait::init() {
    this->cEmActCatchBase::init();
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() != 0xFFFFFFFFu) {
        setEndAction(mpParam->getNextAction());
    }
    mSyncTimer = 60.0f;
}

void cEmActCatchWait::move() {
    this->cEmActCatchBase::move();
    mSyncTimer = mSyncTimer - sMain::getInstance()->mDeltaTime;
    if (0.0f >= mSyncTimer) {
        mSyncTimer = 0.0f;
        if (mpModel->isMaster()) {
            endAction();
        }
    }
}

void cEmActCatchWait::final() {
    this->cEmActCatchBase::final();
}

MtObject* cEmActCatchSuccess::MyDTI::newInstance() const {
    return new (16u) cEmActCatchSuccess;
}

void cEmActCatchSuccess::init() {
    this->cEmActCatchBase::init();
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActCatchSuccess::move() {
    this->cEmActCatchBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActCatchSuccess::final() {
    this->cEmActCatchBase::final();
}

MtObject* cEmActCatchLoop::MyDTI::newInstance() const {
    return new (16u) cEmActCatchLoop;
}

void cEmActCatchLoop::init() {
    this->cEmActCatchBase::init();
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setEndAction(mpParam->getNextAction());
        }
    }
    mLoopTimer = 150.0f;
    if (mpModel->getCatchCtrlPtr() == nullptr) {
        return;
    }
    mLoopTimer = mpModel->getCatchCtrlPtr()->getCatchLoopTimer();
}

void cEmActCatchLoop::move() {
    this->cEmActCatchBase::move();
    mLoopTimer = mLoopTimer - sMain::getInstance()->mDeltaTime;
    if (0.0f >= mLoopTimer) {
        mLoopTimer = 0.0f;
        if (mpModel->isMaster()) {
            endAction();
        }
    }
}

void cEmActCatchLoop::final() {
    this->cEmActCatchBase::final();
}

MtObject* cEmActCatchAttack::MyDTI::newInstance() const {
    return new (16u) cEmActCatchAttack;
}

void cEmActCatchAttack::init() {
    this->cEmActCatchBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpModel->getCatchCtrlPtr() != nullptr) {
        setEndAction(mpModel->getCatchCtrlPtr()->getActNoRelease());
    } else {
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setEndAction(mpParam->getNextAction());
        }
    }
}

void cEmActCatchAttack::move() {
    this->cEmActCatchBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActCatchAttack::final() {
    this->cEmActCatchBase::final();
}

MtObject* cEmActCatchFailed::MyDTI::newInstance() const {
    return new (16u) cEmActCatchFailed;
}

void cEmActCatchFailed::preInit() {
}

void cEmActCatchFailed::init() {
    this->cEmActCatchBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActCatchFailed::move() {
    this->cEmActCatchBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActCatchFailed::final() {
    this->cEmActCatchBase::final();
}

MtObject* cEmActCatchRelease::MyDTI::newInstance() const {
    return new (16u) cEmActCatchRelease;
}

void cEmActCatchRelease::init() {
    this->cEmActCatchBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActCatchRelease::move() {
    this->cEmActCatchBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActCatchRelease::final() {
    this->cEmActCatchBase::final();
}

MtObject* cEmActCatchCancel::MyDTI::newInstance() const {
    return new (16u) cEmActCatchCancel;
}

void cEmActCatchCancel::init() {
    this->cEmActCatchBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActCatchCancel::move() {
    this->cEmActCatchBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActCatchCancel::final() {
    this->cEmActCatchBase::final();
}

MtObject* cEmActCatchStartStretch::MyDTI::newInstance() const {
    return new (16u) cEmActCatchStartStretch;
}

void cEmActCatchStartStretch::init() {
    this->cEmActCatchBase::init();
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() != 0xFFFFFFFFu) {
        setEndAction(mpParam->getNextAction());
        uDDOModel* t0 = mpModel->getTarget();
        if (t0 != nullptr) {
            if (t0->isEnable()) {
                if (0.0f >= (-900.0f + __builtin_sqrtf((((t0->getWorldPos().x - mpModel->getWorldPos().x) * (t0->getWorldPos().x - mpModel->getWorldPos().x)) + ((t0->getWorldPos().y - mpModel->getWorldPos().y) * (t0->getWorldPos().y - mpModel->getWorldPos().y))) + ((t0->getWorldPos().z - mpModel->getWorldPos().z) * (t0->getWorldPos().z - mpModel->getWorldPos().z))))) {
                    mBlendRate = 1.0f;
                } else {
                    if ((0.0009090909f * (-900.0f + __builtin_sqrtf((((t0->getWorldPos().x - mpModel->getWorldPos().x) * (t0->getWorldPos().x - mpModel->getWorldPos().x)) + ((t0->getWorldPos().y - mpModel->getWorldPos().y) * (t0->getWorldPos().y - mpModel->getWorldPos().y))) + ((t0->getWorldPos().z - mpModel->getWorldPos().z) * (t0->getWorldPos().z - mpModel->getWorldPos().z))))) >= 1.0f) {
                        mBlendRate = 0.0f;
                    } else {
                        mBlendRate = 1.0f - (0.0009090909f * (-900.0f + __builtin_sqrtf((((t0->getWorldPos().x - mpModel->getWorldPos().x) * (t0->getWorldPos().x - mpModel->getWorldPos().x)) + ((t0->getWorldPos().y - mpModel->getWorldPos().y) * (t0->getWorldPos().y - mpModel->getWorldPos().y))) + ((t0->getWorldPos().z - mpModel->getWorldPos().z) * (t0->getWorldPos().z - mpModel->getWorldPos().z)))));
                    }
                }
                mpModel->setDDOMotion(MOT_BLEND1, 416u, true, 0u, -1.0f, 0.0f, 1.0f);
                mpModel->setMotionBlendRate(1u, mBlendRate);
            }
        }
        cContextInterface::setActFreeWork(mpEnemy->mContextInterface.mpContextInstance, mpEnemy->mContextInterface.mpContextCharacter, static_cast<unsigned int>(static_cast<long>(mBlendRate * 100.0f)));
    } else {
        uDDOModel* t0 = mpModel->getTarget();
        if (t0 != nullptr) {
            if (t0->isEnable()) {
                if (0.0f >= (-900.0f + __builtin_sqrtf((((t0->getWorldPos().x - mpModel->getWorldPos().x) * (t0->getWorldPos().x - mpModel->getWorldPos().x)) + ((t0->getWorldPos().y - mpModel->getWorldPos().y) * (t0->getWorldPos().y - mpModel->getWorldPos().y))) + ((t0->getWorldPos().z - mpModel->getWorldPos().z) * (t0->getWorldPos().z - mpModel->getWorldPos().z))))) {
                    mBlendRate = 1.0f;
                } else {
                    if ((0.0009090909f * (-900.0f + __builtin_sqrtf((((t0->getWorldPos().x - mpModel->getWorldPos().x) * (t0->getWorldPos().x - mpModel->getWorldPos().x)) + ((t0->getWorldPos().y - mpModel->getWorldPos().y) * (t0->getWorldPos().y - mpModel->getWorldPos().y))) + ((t0->getWorldPos().z - mpModel->getWorldPos().z) * (t0->getWorldPos().z - mpModel->getWorldPos().z))))) >= 1.0f) {
                        mBlendRate = 0.0f;
                    } else {
                        mBlendRate = 1.0f - (0.0009090909f * (-900.0f + __builtin_sqrtf((((t0->getWorldPos().x - mpModel->getWorldPos().x) * (t0->getWorldPos().x - mpModel->getWorldPos().x)) + ((t0->getWorldPos().y - mpModel->getWorldPos().y) * (t0->getWorldPos().y - mpModel->getWorldPos().y))) + ((t0->getWorldPos().z - mpModel->getWorldPos().z) * (t0->getWorldPos().z - mpModel->getWorldPos().z)))));
                    }
                }
                mpModel->setDDOMotion(MOT_BLEND1, 416u, true, 0u, -1.0f, 0.0f, 1.0f);
                mpModel->setMotionBlendRate(1u, mBlendRate);
            }
        }
        cContextInterface::setActFreeWork(mpEnemy->mContextInterface.mpContextInstance, mpEnemy->mContextInterface.mpContextCharacter, static_cast<unsigned int>(static_cast<long>(mBlendRate * 100.0f)));
    }
}

void cEmActCatchStartStretch::move() {
    cEmActCatchBase::move();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->getMotionFrame(MOT_BASE) < 20.0f) {
        setCatchMotionBlend(false);
    }
    if (mpModel != nullptr && isActionMotionEnd(MOT_BASE)) {
        if (!mpModel->isMaster()) {
            if (0.5f > mBlendRate) {
                setEndAction(0x109d);
            } else {
                setEndAction(0x109c);
            }
            return;
        }
        uDDOModel* pTgt = mpModel->getTarget();
        if (pTgt != nullptr && pTgt->isEnable()) {
            if (pTgt->isMaster()) {
                if (0.5f > mBlendRate) {
                    setEndAction(0x10a0);
                } else {
                    setEndAction(0x109f);
                }
            } else {
                if (0.5f > mBlendRate) {
                    setEndAction(0x109d);
                } else {
                    setEndAction(0x109c);
                }
            }
        } else {
            if (0.5f > mBlendRate) {
                setEndAction(0x10a0);
            } else {
                setEndAction(0x109f);
            }
        }
        endAction();
    }
}

void cEmActCatchStartStretch::final() {
    this->cEmActCatchBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->setMotionBlendRate(1u, 0.0f);
}

MtObject* cEmActCatchWaitStretch::MyDTI::newInstance() const {
    return new (16u) cEmActCatchWaitStretch;
}

void cEmActCatchWaitStretch::init() {
    this->cEmActCatchBase::init();
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() != 0xFFFFFFFFu) {
        setEndAction(mpParam->getNextAction());
        this->cEmActCatchWait::mSyncTimer = 60.0f;
        mpModel->setDDOMotion(MOT_BLEND1, 417u, true, 0u, -1.0f, 0.0f, 1.0f);
        u32 t0 = cContextInterface::getActFreeWork(mpEnemy->mContextInterface.mpContextInstance, mpEnemy->mContextInterface.mpContextCharacter);
        mpModel->setMotionBlendRate(1u, static_cast<float>(t0) / 100.0f);
    } else {
        this->cEmActCatchWait::mSyncTimer = 60.0f;
        mpModel->setDDOMotion(MOT_BLEND1, 417u, true, 0u, -1.0f, 0.0f, 1.0f);
        u32 t0 = cContextInterface::getActFreeWork(mpEnemy->mContextInterface.mpContextInstance, mpEnemy->mContextInterface.mpContextCharacter);
        mpModel->setMotionBlendRate(1u, static_cast<float>(t0) / 100.0f);
    }
}

void cEmActCatchWaitStretch::move() {
    this->cEmActCatchBase::move();
    this->cEmActCatchWait::mSyncTimer = this->cEmActCatchWait::mSyncTimer - sMain::getInstance()->mDeltaTime;
    if (0.0f >= this->cEmActCatchWait::mSyncTimer) {
        this->cEmActCatchWait::mSyncTimer = 0.0f;
        if (mpModel->isMaster()) {
            endAction();
        }
    }
}

void cEmActCatchWaitStretch::final() {
    this->cEmActCatchBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->setMotionBlendRate(1u, 0.0f);
}

MtObject* cEmActCatchSuccessStretch::MyDTI::newInstance() const {
    return new (16u) cEmActCatchSuccessStretch;
}

void cEmActCatchSuccessStretch::init() {
    cEmActCatchSuccess::init();
    uDDOModel* pTgt = mpModel->getTarget();
    if (pTgt != nullptr && pTgt->isEnable()) {
        f32 blendRate = 1.0f;
        f32 length = (pTgt->getWorldPos() - mpModel->getWorldPos()).length();
        f32 delta_lenth = length - 900.0f;
        if (delta_lenth <= 0.0f) {
            blendRate = 1.0f;
        } else {
            f32 rate = delta_lenth * (1.0f / 1100.0f);
            if (rate >= 1.0f) {
                blendRate = 0.0f;
            } else {
                blendRate = 1.0f - rate;
            }
        }
        mpModel->setDDOMotion(MOT_BLEND1, 419u, true, 0u, -1.0f, 0.0f, 1.0f);
        mpModel->setMotionBlendRate(MOT_BLEND1, blendRate);
    }
}

void cEmActCatchSuccessStretch::move() {
    this->cEmActCatchBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActCatchSuccessStretch::final() {
    this->cEmActCatchBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->setMotionBlendRate(1u, 0.0f);
    cContextInterface::setActFreeWork(mpEnemy->mContextInterface.mpContextInstance, mpEnemy->mContextInterface.mpContextCharacter, 0u);
}

MtObject* cEmActCatchFailedStretch::MyDTI::newInstance() const {
    return new (16u) cEmActCatchFailedStretch;
}

void cEmActCatchFailedStretch::preInit() {
}

void cEmActCatchFailedStretch::init() {
    this->cEmActCatchBase::init();
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
        mpModel->setDDOMotion(MOT_BLEND1, 418u, true, 0u, -1.0f, 0.0f, 1.0f);
        u32 t0 = cContextInterface::getActFreeWork(mpEnemy->mContextInterface.mpContextInstance, mpEnemy->mContextInterface.mpContextCharacter);
        mpModel->setMotionBlendRate(1u, static_cast<float>(t0) / 100.0f);
    } else {
        mpModel->setDDOMotion(MOT_BLEND1, 418u, true, 0u, -1.0f, 0.0f, 1.0f);
        u32 t0 = cContextInterface::getActFreeWork(mpEnemy->mContextInterface.mpContextInstance, mpEnemy->mContextInterface.mpContextCharacter);
        mpModel->setMotionBlendRate(1u, static_cast<float>(t0) / 100.0f);
    }
}

void cEmActCatchFailedStretch::move() {
    this->cEmActCatchBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActCatchFailedStretch::final() {
    this->cEmActCatchBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->setMotionBlendRate(1u, 0.0f);
    cContextInterface::setActFreeWork(mpEnemy->mContextInterface.mpContextInstance, mpEnemy->mContextInterface.mpContextCharacter, 0u);
}

MtObject* cEmActCaughtStart::MyDTI::newInstance() const {
    return nullptr;
}

void cEmActCaughtStart::init() {
    this->cEmActCaughtBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActCaughtStart::move() {
    this->cEmActCaughtBase::move();
}

void cEmActCaughtStart::final() {
    this->cEmActCaughtBase::final();
}

MtObject* cEmActCaughtSuccess::MyDTI::newInstance() const {
    return nullptr;
}

void cEmActCaughtSuccess::init() {
    this->cEmActCaughtBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), false, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActCaughtSuccess::move() {
    this->cEmActCaughtBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActCaughtSuccess::final() {
    this->cEmActCaughtBase::final();
}

MtObject* cEmActCaughtLoop::MyDTI::newInstance() const {
    return nullptr;
}

void cEmActCaughtLoop::preInit() {
    this->cAction::preInit();
    if (mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_DMG_CONST, static_cast<cHitInfoAfter*>(nullptr), false);
}

void cEmActCaughtLoop::init() {
    this->cEmActCaughtBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo1(), false, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActCaughtLoop::move() {
    this->cEmActCaughtBase::move();
}

void cEmActCaughtLoop::final() {
    this->cEmActCaughtBase::final();
}

MtObject* cEmActCaughtFailed::MyDTI::newInstance() const {
    return nullptr;
}

void cEmActCaughtFailed::init() {
    this->cEmActCaughtBase::init();
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), false, 0u, -1.0f, 0.0f, 1.0f);
    }
    setFallAction(41u);
}

void cEmActCaughtFailed::move() {
    this->cEmActCaughtBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActCaughtFailed::final() {
    this->cEmActCaughtBase::final();
}

MtObject* cEmActCaughtEscape::MyDTI::newInstance() const {
    return nullptr;
}

void cEmActCaughtEscape::preInit() {
    this->cAction::preInit();
    if (mpActMgr == nullptr) {
        return;
    }
    mpActMgr->mReqPrio = nAction::PRIO_DMG_LOWEST;
}

void cEmActCaughtEscape::init() {
    this->cEmActCaughtBase::init();
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), false, 0u, -1.0f, 0.0f, 1.0f);
    }
    setFallAction(41u);
}

void cEmActCaughtEscape::move() {
    this->cEmActCaughtBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActCaughtEscape::final() {
    this->cEmActCaughtBase::final();
}

MtObject* cEmActCaughtCancel::MyDTI::newInstance() const {
    return nullptr;
}

void cEmActCaughtCancel::init() {
    this->cEmActCaughtBase::init();
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), false, 0u, -1.0f, 0.0f, 1.0f);
    }
    setFallAction(41u);
}

void cEmActCaughtCancel::move() {
    this->cEmActCaughtBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActCaughtCancel::final() {
    this->cEmActCaughtBase::final();
}

MtObject* cEmActCaughtBeardownStart::MyDTI::newInstance() const {
    return new (16u) cEmActCaughtBeardownStart;
}

MtObject* cEmActCaughtBeardownSuccess::MyDTI::newInstance() const {
    return new (16u) cEmActCaughtBeardownSuccess;
}

MtObject* cEmActCaughtBeardownLoop::MyDTI::newInstance() const {
    return new (16u) cEmActCaughtBeardownLoop;
}

MtObject* cEmActCaughtBeardownFailed::MyDTI::newInstance() const {
    return new (16u) cEmActCaughtBeardownFailed;
}

MtObject* cEmActCaughtBeardownEscape::MyDTI::newInstance() const {
    return new (16u) cEmActCaughtBeardownEscape;
}

MtObject* cEmActCaughtBeardownCancel::MyDTI::newInstance() const {
    return new (16u) cEmActCaughtBeardownCancel;
}

void cEmActCaughtBeardownLoop::init() {
    cEmActCaughtLoop::init();
    mIsConscious = true;
    if (mpModel->getOcdCtrlPtr() != nullptr) {
        bool isSleep = mpModel->isAbnormalConditionActive(nObjCondition::OCD_BAD_SLEEP);
        bool isFaint = mpModel->isAbnormalConditionActive(nObjCondition::OCD_BAD_FAINT);
        if (isSleep || isFaint) {
            mIsConscious = false;
        }
    }
    if (mpParam != nullptr) {
        setMotion(mIsConscious ? mpParam->getMotNo1() : mpParam->getMotNo0(), false, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void cEmActCaughtBeardownLoop::move() {
    this->cEmActCaughtBase::move();
    if (mpModel->mGuardComponent.mpOcdCtrl == nullptr) {
        return;
    }
    bool t0 = mpModel->isAbnormalConditionActive(4099u);
    bool t1 = mpModel->isAbnormalConditionActive(4100u);
    if (mIsConscious) {
        if (t0 || t1) {
            mIsConscious = false;
            setMotion(mpParam->getMotNo0(), false, 0u, 10.0f, 0.0f, 1.0f);
        }
    } else {
        if (!(t0 || t1)) {
            mIsConscious = true;
            setMotion(mpParam->getMotNo1(), false, 0u, 10.0f, 0.0f, 1.0f);
        }
    }
}

MtObject* cEmActCaughtBindStart::MyDTI::newInstance() const {
    return new (16u) cEmActCaughtBindStart;
}

MtObject* cEmActCaughtBindSuccess::MyDTI::newInstance() const {
    return new (16u) cEmActCaughtBindSuccess;
}

MtObject* cEmActCaughtBindLoop::MyDTI::newInstance() const {
    return new (16u) cEmActCaughtBindLoop;
}

MtObject* cEmActCaughtBindFailed::MyDTI::newInstance() const {
    return new (16u) cEmActCaughtBindFailed;
}

MtObject* cEmActCaughtBindEscape::MyDTI::newInstance() const {
    return new (16u) cEmActCaughtBindEscape;
}

MtObject* cEmActCaughtBindCancel::MyDTI::newInstance() const {
    return new (16u) cEmActCaughtBindCancel;
}

void cEmActCaughtBindSuccess::move() {
    this->cEmActCaughtBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
    if (this->cAction::mRno != 0) {
        return;
    }
    if (!mpModel->isHitLand()) {
        if (mpModel->isMaster()) {
            ajustDirToCatchUnit(0.0f);
            setEndAction(8217u);
            endAction();
        }
    }
    this->cAction::mRno = this->cAction::mRno + 1u;
}

const MtDTI& cEmActCatchStart::getDTI() const {
    return cEmActCatchStart::DTI;
}

const MtDTI& cEmActCatchWait::getDTI() const {
    return cEmActCatchWait::DTI;
}

const MtDTI& cEmActCatchSuccess::getDTI() const {
    return cEmActCatchSuccess::DTI;
}

const MtDTI& cEmActCatchLoop::getDTI() const {
    return cEmActCatchLoop::DTI;
}

const MtDTI& cEmActCatchAttack::getDTI() const {
    return cEmActCatchAttack::DTI;
}

const MtDTI& cEmActCatchFailed::getDTI() const {
    return cEmActCatchFailed::DTI;
}

const MtDTI& cEmActCatchRelease::getDTI() const {
    return cEmActCatchRelease::DTI;
}

const MtDTI& cEmActCatchCancel::getDTI() const {
    return cEmActCatchCancel::DTI;
}

const MtDTI& cEmActCatchStartStretch::getDTI() const {
    return cEmActCatchStartStretch::DTI;
}

const MtDTI& cEmActCatchWaitStretch::getDTI() const {
    return cEmActCatchWaitStretch::DTI;
}

const MtDTI& cEmActCatchSuccessStretch::getDTI() const {
    return cEmActCatchSuccessStretch::DTI;
}

const MtDTI& cEmActCatchFailedStretch::getDTI() const {
    return cEmActCatchFailedStretch::DTI;
}

const MtDTI& cEmActCaughtBeardownLoop::getDTI() const {
    return cEmActCaughtBeardownLoop::DTI;
}

const MtDTI& cEmActCaughtBindSuccess::getDTI() const {
    return cEmActCaughtBindSuccess::DTI;
}

const MtDTI& cEmActCaughtBindCancel::getDTI() const {
    return cEmActCaughtBindCancel::DTI;
}

const MtDTI& cEmActCaughtBindEscape::getDTI() const {
    return cEmActCaughtBindEscape::DTI;
}

const MtDTI& cEmActCaughtBindFailed::getDTI() const {
    return cEmActCaughtBindFailed::DTI;
}

const MtDTI& cEmActCaughtBindLoop::getDTI() const {
    return cEmActCaughtBindLoop::DTI;
}

const MtDTI& cEmActCaughtBindStart::getDTI() const {
    return cEmActCaughtBindStart::DTI;
}

const MtDTI& cEmActCaughtBeardownCancel::getDTI() const {
    return cEmActCaughtBeardownCancel::DTI;
}

const MtDTI& cEmActCaughtBeardownEscape::getDTI() const {
    return cEmActCaughtBeardownEscape::DTI;
}

const MtDTI& cEmActCaughtBeardownFailed::getDTI() const {
    return cEmActCaughtBeardownFailed::DTI;
}

const MtDTI& cEmActCaughtBeardownSuccess::getDTI() const {
    return cEmActCaughtBeardownSuccess::DTI;
}

const MtDTI& cEmActCaughtBeardownStart::getDTI() const {
    return cEmActCaughtBeardownStart::DTI;
}

inline cEmActCatchStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCatchStart::MyDTI cEmActCatchStart::DTI("cEmActCatchStart", &::cEmActCatchBase::DTI, 80ul, 0u, 0u);

inline cEmActCatchWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCatchWait::MyDTI cEmActCatchWait::DTI("cEmActCatchWait", &::cEmActCatchBase::DTI, 96ul, 0u, 0u);

inline cEmActCatchSuccess::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCatchSuccess::MyDTI cEmActCatchSuccess::DTI("cEmActCatchSuccess", &::cEmActCatchBase::DTI, 80ul, 0u, 0u);

inline cEmActCatchLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCatchLoop::MyDTI cEmActCatchLoop::DTI("cEmActCatchLoop", &::cEmActCatchBase::DTI, 96ul, 0u, 0u);

inline cEmActCatchAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCatchAttack::MyDTI cEmActCatchAttack::DTI("cEmActCatchAttack", &::cEmActCatchBase::DTI, 80ul, 0u, 0u);

inline cEmActCatchFailed::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCatchFailed::MyDTI cEmActCatchFailed::DTI("cEmActCatchFailed", &::cEmActCatchBase::DTI, 80ul, 0u, 0u);

inline cEmActCatchRelease::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCatchRelease::MyDTI cEmActCatchRelease::DTI("cEmActCatchRelease", &::cEmActCatchBase::DTI, 80ul, 0u, 0u);

inline cEmActCatchCancel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCatchCancel::MyDTI cEmActCatchCancel::DTI("cEmActCatchCancel", &::cEmActCatchBase::DTI, 80ul, 0u, 0u);

inline cEmActCatchStartStretch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCatchStartStretch::MyDTI cEmActCatchStartStretch::DTI("cEmActCatchStartStretch", &::cEmActCatchStart::DTI, 96ul, 0u, 0u);

inline cEmActCatchWaitStretch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCatchWaitStretch::MyDTI cEmActCatchWaitStretch::DTI("cEmActCatchWaitStretch", &::cEmActCatchWait::DTI, 96ul, 0u, 0u);

inline cEmActCatchSuccessStretch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCatchSuccessStretch::MyDTI cEmActCatchSuccessStretch::DTI("cEmActCatchSuccessStretch", &::cEmActCatchSuccess::DTI, 80ul, 0u, 0u);

inline cEmActCatchFailedStretch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCatchFailedStretch::MyDTI cEmActCatchFailedStretch::DTI("cEmActCatchFailedStretch", &::cEmActCatchFailed::DTI, 80ul, 0u, 0u);

inline cEmActCaughtStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCaughtStart::MyDTI cEmActCaughtStart::DTI("cEmActCaughtStart", &::cEmActCaughtBase::DTI, 80ul, 0u, 1u);

inline cEmActCaughtSuccess::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCaughtSuccess::MyDTI cEmActCaughtSuccess::DTI("cEmActCaughtSuccess", &::cEmActCaughtBase::DTI, 80ul, 0u, 1u);

inline cEmActCaughtLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCaughtLoop::MyDTI cEmActCaughtLoop::DTI("cEmActCaughtLoop", &::cEmActCaughtBase::DTI, 80ul, 0u, 1u);

inline cEmActCaughtFailed::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCaughtFailed::MyDTI cEmActCaughtFailed::DTI("cEmActCaughtFailed", &::cEmActCaughtBase::DTI, 80ul, 0u, 1u);

inline cEmActCaughtEscape::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCaughtEscape::MyDTI cEmActCaughtEscape::DTI("cEmActCaughtEscape", &::cEmActCaughtBase::DTI, 80ul, 0u, 1u);

inline cEmActCaughtCancel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCaughtCancel::MyDTI cEmActCaughtCancel::DTI("cEmActCaughtCancel", &::cEmActCaughtBase::DTI, 80ul, 0u, 1u);

inline cEmActCaughtBeardownStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCaughtBeardownStart::MyDTI cEmActCaughtBeardownStart::DTI("cEmActCaughtBeardownStart", &::cEmActCaughtStart::DTI, 80ul, 0u, 0u);

inline cEmActCaughtBeardownSuccess::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCaughtBeardownSuccess::MyDTI cEmActCaughtBeardownSuccess::DTI("cEmActCaughtBeardownSuccess", &::cEmActCaughtSuccess::DTI, 80ul, 0u, 0u);

inline cEmActCaughtBeardownLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCaughtBeardownLoop::MyDTI cEmActCaughtBeardownLoop::DTI("cEmActCaughtBeardownLoop", &::cEmActCaughtLoop::DTI, 96ul, 0u, 0u);

inline cEmActCaughtBeardownFailed::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCaughtBeardownFailed::MyDTI cEmActCaughtBeardownFailed::DTI("cEmActCaughtBeardownFailed", &::cEmActCaughtFailed::DTI, 80ul, 0u, 0u);

inline cEmActCaughtBeardownEscape::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCaughtBeardownEscape::MyDTI cEmActCaughtBeardownEscape::DTI("cEmActCaughtBeardownEscape", &::cEmActCaughtEscape::DTI, 80ul, 0u, 0u);

inline cEmActCaughtBeardownCancel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCaughtBeardownCancel::MyDTI cEmActCaughtBeardownCancel::DTI("cEmActCaughtBeardownCancel", &::cEmActCaughtCancel::DTI, 80ul, 0u, 0u);

inline cEmActCaughtBindStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCaughtBindStart::MyDTI cEmActCaughtBindStart::DTI("cEmActCaughtBindStart", &::cEmActCaughtStart::DTI, 80ul, 0u, 0u);

inline cEmActCaughtBindSuccess::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCaughtBindSuccess::MyDTI cEmActCaughtBindSuccess::DTI("cEmActCaughtBindSuccess", &::cEmActCaughtSuccess::DTI, 80ul, 0u, 0u);

inline cEmActCaughtBindLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCaughtBindLoop::MyDTI cEmActCaughtBindLoop::DTI("cEmActCaughtBindLoop", &::cEmActCaughtLoop::DTI, 80ul, 0u, 0u);

inline cEmActCaughtBindFailed::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCaughtBindFailed::MyDTI cEmActCaughtBindFailed::DTI("cEmActCaughtBindFailed", &::cEmActCaughtFailed::DTI, 80ul, 0u, 0u);

inline cEmActCaughtBindEscape::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCaughtBindEscape::MyDTI cEmActCaughtBindEscape::DTI("cEmActCaughtBindEscape", &::cEmActCaughtEscape::DTI, 80ul, 0u, 0u);

inline cEmActCaughtBindCancel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCaughtBindCancel::MyDTI cEmActCaughtBindCancel::DTI("cEmActCaughtBindCancel", &::cEmActCaughtCancel::DTI, 80ul, 0u, 0u);

