// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cJob08Action.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "cAction.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cGeneralPoint.h"
#include "cHumanAction.h"
#include "cHumanActionClimb.h"
#include "cJumpParamCtrl.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpEquip.h"
#include "cpInput.h"
#include "cpJob08.h"
#include "cpPawnThink.h"
#include "cpSequenceCtrl.h"
#include "cpShlShotCtrl.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sShlManager.h"
#include "uControl.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uShlHoming.h"
#include "uShlPadCtrl.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cJob08ClimbAttack::getDTI() const {
    return cJob08ClimbAttack::DTI;
}

void cJob08ClimbAttack::init() {
    this->cHumanActEnemyClimbBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1064u, true, 0u, -1.0f, 0.0f, 1.0f);
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
    mpHuman->getActionRequestPtr()->mEndAction = 38;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
    uHuman* t0 = mpHuman;
    if (t0->isMaster()) {
        if (t0->uDDOModel::mIsPlayer) {
            nDDOUtility::requestOnTutorialFlg(49);
        }
    }
    mIsOnce = false;
}

__attribute__((weak)) void cJob08ClimbAttack::move() {
    DDON_STUB("cJob08ClimbAttack::move")
    /* stub */
}

void cJob08ClimbAttack::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cJob08ClimbAttack::MyDTI::newInstance() const {
    return new (16u) cJob08ClimbAttack;
}

const MtDTI& cJob08Custom12::getDTI() const {
    return cJob08Custom12::DTI;
}

__attribute__((weak)) void cJob08Custom12::preInit() {
    DDON_STUB("cJob08Custom12::preInit")
    /* stub */
}

__attribute__((weak)) void cJob08Custom12::init() {
    DDON_STUB("cJob08Custom12::init")
    /* stub */
}

__attribute__((weak)) void cJob08Custom12::move() {
    DDON_STUB("cJob08Custom12::move")
    /* stub */
}

void cJob08Custom12::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionSe();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->mCnsBowUpper.mEnable = false;
}

void cJob08Custom12::updatePtr() {
    if (mpShl == nullptr) {
        return;
    }
    if (mpShl->isEnable()) {
        return;
    }
    mpShl = nullptr;
}

MtObject* cJob08Custom12::MyDTI::newInstance() const {
    return new (16u) cJob08Custom12;
}

const MtDTI& cJob08Custom12End::getDTI() const {
    return cJob08Custom12End::DTI;
}

void cJob08Custom12End::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4107u);
    mpHuman->setCstmMotionSe(mCustomSkillID);
    mpModel->setDDOMotion(MOT_BASE, 1149u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->setDDOMotion(MOT_BLEND1, 1148u, true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpActMgr->getActionNo() != 4108) {
        return;
    }
    mpHuman->getActionRequestPtr()->mEndAction = 29;
}

void cJob08Custom12End::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (!mpHuman->isMaster()) {
        return;
    }
    if (mpHuman->getContextPlayerInfo() != nullptr) {
        if (0.0f >= mpHuman->getContextPlayerInfo()->mBaseInfo.mStamina_pri) {
        } else {
            mpHuman->getActionRequestPtr()->mEndAction = 0;
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob08Custom12End::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionSe();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
}

MtObject* cJob08Custom12End::MyDTI::newInstance() const {
    return new (16u) cJob08Custom12End;
}

const MtDTI& cJob08MyHeal::getDTI() const {
    return cJob08MyHeal::DTI;
}

void cJob08MyHeal::init() {
    this->cHumanActBase::init();
    if (mpParam->mParam0 != 0) {
        mpModel->setDDOMotion(MOT_BASE, 1041u, true, 1u, -1.0f, 0.0f, 1.0f);
        mJumpParamCtrl.initializeY(mpHuman, 1u, 0u);
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
        uHuman* t0 = mpHuman;
        t0->addHealHate(t0->getJobAdjustParam(38u));
    } else {
        mpModel->setDDOMotion(MOT_BASE, 1040u, true, 0u, -1.0f, 0.0f, 1.0f);
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
        uHuman* t0 = mpHuman;
        t0->addHealHate(t0->getJobAdjustParam(38u));
    }
    mIsOnce = false;
}

__attribute__((weak)) void cJob08MyHeal::move() {
    DDON_STUB("cJob08MyHeal::move")
    /* stub */
}

MtObject* cJob08MyHeal::MyDTI::newInstance() const {
    return new (16u) cJob08MyHeal;
}

inline cJob08MyHeal::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob08MyHeal::MyDTI cJob08MyHeal::DTI("cJob08MyHeal", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob08ClimbAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob08ClimbAttack::MyDTI cJob08ClimbAttack::DTI("cJob08ClimbAttack", &::cHumanActEnemyClimbBase::DTI, 208ul, 0u, 0u);

inline cJob08Custom12::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob08Custom12::MyDTI cJob08Custom12::DTI("cJob08Custom12", &::cHumanCustomBase::DTI, 144ul, 0u, 0u);

inline cJob08Custom12End::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob08Custom12End::MyDTI cJob08Custom12End::DTI("cJob08Custom12End", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

