// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cStateEnemy.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cContextInterface.h"
#include "cParentRegionStatus.h"
#include "cState.h"
#include "cpHpDamageCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cStateEnemyBase::MyDTI::newInstance() const {
    return new (16u) cStateEnemyBase;
}

MtObject* cStateEnemyActGround::MyDTI::newInstance() const {
    return new (16u) cStateEnemyActGround;
}

MtObject* cStateEnemyActAir::MyDTI::newInstance() const {
    return new (16u) cStateEnemyActAir;
}

MtObject* cStateEnemyActDead::MyDTI::newInstance() const {
    return new (16u) cStateEnemyActDead;
}

MtObject* cStateEnemyActHover::MyDTI::newInstance() const {
    return new (16u) cStateEnemyActHover;
}

MtObject* cStateEnemyActFlight::MyDTI::newInstance() const {
    return new (16u) cStateEnemyActFlight;
}

cStateEnemyActGround::cStateEnemyActGround() {
    mDefaultEndAction = 17;
    mDefaultBlowAction = 0xFFFFFFFF;
    mDefaultShrinkAction = 0xFFFFFFFF;
    mDefaultLandAction = 0xFFFFFFFF;
    mDefaultFallAction = 0xFFFFFFFF;
}

cStateEnemyActAir::cStateEnemyActAir() {
    mDefaultShrinkAction = 0xFFFFFFFF;
    mDefaultFallAction = 0xFFFFFFFF;
    mDefaultBlowAction = 0xFFFFFFFF;
    mDefaultEndAction = 0xFFFFFFFF;
    mDefaultLandAction = 0xFFFFFFFF;
}

cStateEnemyActDead::cStateEnemyActDead() {
    mDefaultShrinkAction = 0xFFFFFFFF;
    mDefaultFallAction = 0xFFFFFFFF;
    mDefaultBlowAction = 0xFFFFFFFF;
    mDefaultEndAction = 0xFFFFFFFF;
    mDefaultLandAction = 0xFFFFFFFF;
}

void cStateEnemyActDead::init() {
    this->cState::init();
    mActDeadRno = 0;
    if (mpModel->isMaster()) {
        return;
    }
    if (mpModel->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    if (mpModel->getHpDamageCtrlPtr() == nullptr) {
        return;
    }
    cParentRegionStatus* pRegion = mpModel->getHpDamageCtrlPtr()->findParentRegionFromNo(0u);
    if (pRegion == nullptr) {
        return;
    }
    pRegion->setHp(0ul);
    pRegion->setIsDead(true);
    uDDOModel* t1 = mpModel;
    MtVector3 frame56(cContextInterface::getNetPos(t1->mContextInterface.mpContextInstance, t1->mContextInterface.mpContextCharacter));
    t1->mPos.x = frame56.x;
    t1->mPos.y = frame56.y;
    t1->mPos.z = frame56.z;
    t1->mPos.pad_ = 0.0f;
}

void cStateEnemyActDead::move() {
    this->cState::move();
    if (mActDeadRno != 0) {
        return;
    }
    if (!mpModel->isMaster()) {
        return;
    }
    if (mStateNo != 261) {
        return;
    }
    mActDeadRno = mActDeadRno + 1u;
    mpModel->callbackInjured(false);
}

void cStateEnemyActDead::final() {
    this->cState::final();
}

const MtDTI& cStateEnemyActDead::getDTI() const {
    return cStateEnemyActDead::DTI;
}

const MtDTI& cStateEnemyBase::getDTI() const {
    return cStateEnemyBase::DTI;
}

const MtDTI& cStateEnemyActGround::getDTI() const {
    return cStateEnemyActGround::DTI;
}

const MtDTI& cStateEnemyActAir::getDTI() const {
    return cStateEnemyActAir::DTI;
}

const MtDTI& cStateEnemyActHover::getDTI() const {
    return cStateEnemyActHover::DTI;
}

const MtDTI& cStateEnemyActFlight::getDTI() const {
    return cStateEnemyActFlight::DTI;
}

inline cStateEnemyBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemyBase::MyDTI cStateEnemyBase::DTI("cStateEnemyBase", &::cStateAction::DTI, 48ul, 0u, 0u);

inline cStateEnemyActGround::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemyActGround::MyDTI cStateEnemyActGround::DTI("cStateEnemyActGround", &::cStateEnemyBase::DTI, 48ul, 0u, 0u);

inline cStateEnemyActAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemyActAir::MyDTI cStateEnemyActAir::DTI("cStateEnemyActAir", &::cStateEnemyBase::DTI, 48ul, 0u, 0u);

inline cStateEnemyActDead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemyActDead::MyDTI cStateEnemyActDead::DTI("cStateEnemyActDead", &::cStateEnemyBase::DTI, 48ul, 0u, 0u);

inline cStateEnemyActHover::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemyActHover::MyDTI cStateEnemyActHover::DTI("cStateEnemyActHover", &::cStateEnemyBase::DTI, 48ul, 0u, 0u);

inline cStateEnemyActFlight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemyActFlight::MyDTI cStateEnemyActFlight::DTI("cStateEnemyActFlight", &::cStateEnemyBase::DTI, 48ul, 0u, 0u);

