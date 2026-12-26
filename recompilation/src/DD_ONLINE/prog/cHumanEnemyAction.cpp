// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cHumanEnemyAction.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "cAction.h"
#include "cContextInterface.h"
#include "cHumanAction.h"
#include "../../XFramework/cUnit.h"
#include "cpInput.h"
#include "cpRotateCtrl.h"
#include "cpShlShotCtrl.h"
#include "cpStateManager.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rShlParamList.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cHumanActAtkHerald::getDTI() const {
    return cHumanActAtkHerald::DTI;
}

__attribute__((weak)) void cHumanActAtkHerald::init() {
    DDON_STUB("cHumanActAtkHerald::init")
    /* stub */
}

void cHumanActAtkHerald::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = 1;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

MtObject* cHumanActAtkHerald::MyDTI::newInstance() const {
    return new (16u) cHumanActAtkHerald;
}

const MtDTI& cHumanActEm011040Kick::getDTI() const {
    return cHumanActEm011040Kick::DTI;
}

void cHumanActEm011040Kick::init() {
    this->cHumanActBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 1280u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActEm011040Kick::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

MtObject* cHumanActEm011040Kick::MyDTI::newInstance() const {
    return new (16u) cHumanActEm011040Kick;
}

const MtDTI& cHumanActEm011040Summon::getDTI() const {
    return cHumanActEm011040Summon::DTI;
}

void cHumanActEm011040Summon::init() {
    this->cHumanActBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 2457u, true, 0u, -1.0f, 0.0f, 1.0f);
    mTimer = 0.0f;
}

void cHumanActEm011040Summon::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
    mTimer = mpHuman->getDeltaTime() + mTimer;
    if (this->cAction::mRno0 != 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            endActionNoSend();
        }
    } else {
        if (mTimer >= mpParam->mParam4) {
            mpHuman->setDDOMotion(MOT_BASE, 2458u, true, 0u, -1.0f, 0.0f, 1.0f);
            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
        }
    }
}

MtObject* cHumanActEm011040Summon::MyDTI::newInstance() const {
    return new (16u) cHumanActEm011040Summon;
}

const MtDTI& cHumanActEm011041Magic::getDTI() const {
    return cHumanActEm011041Magic::DTI;
}

void cHumanActEm011041Magic::init() {
    cHumanActBase::init();
    mpHuman->setDDOMotion(1095, true, 0, -1.0f, 0.0f, 1.0f);
    u32 index = 0;
    u32 group = 13;
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mShotGroup = group;
    info.mShotIndex = index;
    if (mpHuman->isMaster()) {
        info.mPos = mpHuman->getWorldPos();
        info.addShotSts(cpShlShotCtrl::SHL_NET_STS_POS);
    } else {
        info.mPos = mpHuman->getContextInterface().getShlPos(0);
    }
    mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
    mChantTime = 30.0f;
    rShlParamList* prShl = mpHuman->getShlParamList();
    if (prShl != nullptr) {
        const cShlParamBase* pShlParam = prShl->getParam(group, index);
        if (pShlParam != nullptr) {
            mChantTime = pShlParam->dieFrame;
        }
    }
    mChantTime -= 3.0f;
}

void cHumanActEm011041Magic::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    switch (mRno0) {
    case 0:
        mChantTime -= mpHuman->mDeltaTime;
        if (mChantTime <= 0.0f) {
            mChantTime = 12.0f;
            mRno0++;
        }
        break;
    case 1:
        mChantTime -= mpHuman->mDeltaTime;
        if (mChantTime <= 0.0f) {
            mpHuman->setDDOMotion(nHuman::MOT_EM011041_MAGIC, true, 0, -1.0f, 0.0f, 1.0f);
            mRno0++;
        }
        break;
    case 2:
        if (mpHuman->isMotionNextEnd(MOT_BASE)) {
            endActionNoSend();
        }
        break;
    }
}

MtObject* cHumanActEm011041Magic::MyDTI::newInstance() const {
    return new (16u) cHumanActEm011041Magic;
}

const MtDTI& cHumanActEm011041Summon::getDTI() const {
    return cHumanActEm011041Summon::DTI;
}

void cHumanActEm011041Summon::init() {
    this->cHumanActBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 1094u, false, 0u, -1.0f, 22.0f, 1.0f);
}

void cHumanActEm011041Summon::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

MtObject* cHumanActEm011041Summon::MyDTI::newInstance() const {
    return new (16u) cHumanActEm011041Summon;
}

const MtDTI& cHumanActEm011041SummonPre::getDTI() const {
    return cHumanActEm011041SummonPre::DTI;
}

void cHumanActEm011041SummonPre::init() {
    this->cHumanActBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 1094u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActEm011041SummonPre::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
    if (!mpHuman->isMaster()) {
        return;
    }
    f32 t0 = mpHuman->getMotionFrame(0u);
    if (t0 >= 22.0f) {
        endActionNoSend();
    }
}

MtObject* cHumanActEm011041SummonPre::MyDTI::newInstance() const {
    return new (16u) cHumanActEm011041SummonPre;
}

const MtDTI& cHumanActReturnTerritoryWarp::getDTI() const {
    return cHumanActReturnTerritoryWarp::DTI;
}

__attribute__((weak)) void cHumanActReturnTerritoryWarp::preInit() {
    DDON_STUB("cHumanActReturnTerritoryWarp::preInit")
    /* stub */
}

void cHumanActReturnTerritoryWarp::init() {
    this->cHumanActBase::init();
    if (mpParam == nullptr) {
        return;
    }
    mpHuman->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActReturnTerritoryWarp::move() {
    this->cHumanActBase::move();
    if (mpHuman->getStateLivePtr() == nullptr) {
        return;
    }
    if (mpHuman->getStateLivePtr()->getStateNo() != 516) {
        endAction();
    }
}

void cHumanActReturnTerritoryWarp::final() {
    this->cHumanActBase::final();
}

MtObject* cHumanActReturnTerritoryWarp::MyDTI::newInstance() const {
    return new (16u) cHumanActReturnTerritoryWarp;
}

inline cHumanActAtkHerald::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActAtkHerald::MyDTI cHumanActAtkHerald::DTI("cHumanActAtkHerald", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActReturnTerritoryWarp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActReturnTerritoryWarp::MyDTI cHumanActReturnTerritoryWarp::DTI("cHumanActReturnTerritoryWarp", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActEm011040Kick::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEm011040Kick::MyDTI cHumanActEm011040Kick::DTI("cHumanActEm011040Kick", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActEm011040Summon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEm011040Summon::MyDTI cHumanActEm011040Summon::DTI("cHumanActEm011040Summon", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActEm011041Magic::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEm011041Magic::MyDTI cHumanActEm011041Magic::DTI("cHumanActEm011041Magic", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActEm011041SummonPre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEm011041SummonPre::MyDTI cHumanActEm011041SummonPre::DTI("cHumanActEm011041SummonPre", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActEm011041Summon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEm011041Summon::MyDTI cHumanActEm011041Summon::DTI("cHumanActEm011041Summon", &::cHumanActBase::DTI, 72ul, 0u, 0u);

