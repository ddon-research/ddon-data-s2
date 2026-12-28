// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cEmAct015010.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "cAction.h"
#include "cBlowShrinkInfo.h"
#include "cEnemyAction.h"
#include "cpActionManager.h"
#include "cpEmDmgTimer.h"
#include "cpHpDamageCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uCharacter.h"
#include "uDDOModel.h"
#include "uEm015010.h"
#include "uEnemy.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cEmAct01501YoroyoroDamage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmAct01501YoroyoroDamage::MyDTI cEmAct01501YoroyoroDamage::DTI("cEmAct01501YoroyoroDamage", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

MtObject* cEmAct01501YoroyoroDamage::MyDTI::newInstance() const {
    return new (16u) cEmAct01501YoroyoroDamage;
}

void cEmAct01501YoroyoroDamage::preInit() {
    cEmActDamageBase::preInit();
    if (mpModel == nullptr || mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    if (mpActMgr != nullptr) {
        mpActMgr->checkPriority(nAction::PRIO_DMG_SHAKE, nullptr, false);
    }
    if (mpModel->isKindOf(uEm015010::DTI)) {
        uEm015010* pEm = static_cast<uEm015010*>(mpModel);
        if (pEm != nullptr) {
            pEm->resetYoroyoro();
            pEm->setIsCalcYoroyoro(false);
        }
    }
}

void cEmAct01501YoroyoroDamage::init() {
    this->cEmActDamageBase::init();
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0u, 10.0f, 0.0f, 1.0f);
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setEndAction(mpParam->getNextAction());
        }
    }
    setSwayTimer(nEnemy::DTT_FROM_YOROYORO);
    const MtDTI& t0 = mpEnemy->getDTI();
    MT_CTSTR v0_1 = uEm015010::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            if (mpEnemy != nullptr) {
                static_cast<uEm015010*>(mpEnemy)->resetYoroyoro();
            }
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

void cEmAct01501YoroyoroDamage::move() {
    cEmActDamageBase::move();
    mpModel->mObjStatus |= 0x4ul;
    mpModel->mObjStatus |= 0x400000000ul;
    mpEnemy->mpEmDmgTimer->updateSwayTimer();
    if (isActionMotionEnd(MOT_BASE)) {
        mRno0 = 1;
    }
    bool isFreeze = mpEnemy->isMoveFreeze();
    if (mRno0 != 0) {
        if (isFreeze) {
            u32 num = mpModel->getBlendNum();
            for (u32 i = 0; i < num; i++) {
                mpModel->setMotionSpeed(i, 0.0f);
            }
        } else {
            u32 num = mpModel->getBlendNum();
            for (u32 i = 0; i < num; i++) {
                mpModel->setMotionSpeed(i, 1.0f);
            }
        }
    }
    if (mpEnemy->mpEmDmgTimer->isEndActiveSwayTimer()) {
        if (mpEnemy->isMaster() && !isFreeze) {
            endDamageAction();
        }
    }
}

void cEmAct01501YoroyoroDamage::final() {
    cEmActDamageBase::final();
    if (mpEnemy->getHpDamageCtrlPtr() != nullptr) {
        mpEnemy->getHpDamageCtrlPtr()->resetDownInfo();
    }
    if (mpEnemy->isKindOf(uEm015010::DTI)) {
        uEm015010* pEm = static_cast<uEm015010*>(mpEnemy);
        if (pEm != nullptr) {
            pEm->resetYoroyoro();
            pEm->setIsCalcYoroyoro(true);
        }
    }
}

const MtDTI& cEmAct01501YoroyoroDamage::getDTI() const {
    return cEmAct01501YoroyoroDamage::DTI;
}

