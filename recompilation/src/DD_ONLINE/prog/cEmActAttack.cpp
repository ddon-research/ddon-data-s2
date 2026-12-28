// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cEmActAttack.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "cAction.h"
#include "cCharParamEnemy.h"
#include "cContextInterface.h"
#include "cEnemyAction.h"
#include "../../XFramework/cUnit.h"
#include "cpRotateCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rCharParamEnemy.h"
#include "sEnemyManager.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cEmActAtkNear::MyDTI::newInstance() const {
    return new (16u) cEmActAtkNear;
}

void cEmActAtkNear::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAtkNear::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAtkNear::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAtkTurn::MyDTI::newInstance() const {
    return new (16u) cEmActAtkTurn;
}

void cEmActAtkTurn::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAtkTurn::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAtkTurn::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAtkBehind::MyDTI::newInstance() const {
    return new (16u) cEmActAtkBehind;
}

void cEmActAtkBehind::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAtkBehind::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAtkBehind::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAtkMiddle::MyDTI::newInstance() const {
    return new (16u) cEmActAtkMiddle;
}

void cEmActAtkMiddle::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAtkMiddle::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAtkMiddle::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAtkJump::MyDTI::newInstance() const {
    return new (16u) cEmActAtkJump;
}

void cEmActAtkJump::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    if (mpEnemy->isExistMotionNo(mpParam->getMotNo0())) {
        setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        setMotion(mpParam->getMotNo1(), true, 0u, -1.0f, 0.0f, 1.0f);
        setSpeedParam();
    }
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setLandAction(mpParam->getNextAction());
}

void cEmActAtkJump::setSpeedParam() {
    f32 spdZ = mpParam->getFParam0();
    f32 spdY = mpParam->getFParam1();
    f32 gravity = mpParam->getFParam2();
    u32 aryIdx = mpParam->getUParam2();
    rCharParamEnemy* pCharParam = mpEnemy->getCharaParamEnemy();
    if (pCharParam != nullptr) {
        cCharParamEnemy* pEnemyParam = pCharParam->getCharParamEnemy();
        if (pEnemyParam != nullptr && pEnemyParam->mJumpAttackSpeed[aryIdx].mIsValid) {
            spdZ = pEnemyParam->mJumpAttackSpeed[aryIdx].mSpeedZ;
            spdY = pEnemyParam->mJumpAttackSpeed[aryIdx].mSpeedY;
            gravity = pEnemyParam->mJumpAttackSpeed[aryIdx].mGravity;
        }
    }
    mpEnemy->mVelocity = nDDOMath::calcVelocityXZ(spdZ, mpEnemy->getAngle().y);
    mpEnemy->mVelocity.y = spdY;
    mpEnemy->mAcceleration = MtVector3(0.0f, gravity, 0.0f);
}

void cEmActAtkJump::move() {
    this->cEmActAttackBase::move();
    if (this->cAction::mRno != 0) {
        return;
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    this->cAction::mRno = 1;
    setMotion(mpParam->getMotNo1(), true, 0u, -1.0f, 0.0f, 1.0f);
    setSpeedParam();
}

void cEmActAtkJump::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAtkJumpLanding::MyDTI::newInstance() const {
    return new (16u) cEmActAtkJumpLanding;
}

void cEmActAtkJumpLanding::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAtkJumpLanding::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAtkJumpLanding::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAtkDashMove::MyDTI::newInstance() const {
    return new (16u) cEmActAtkDashMove;
}

void cEmActAtkDashMove::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    if (mpEnemy->isExistMotionNo(mpParam->getMotNo0())) {
        setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        setMotion(mpParam->getMotNo1(), true, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void cEmActAtkDashMove::move() {
    this->cEmActAttackBase::move();
    if (this->cAction::mRno != 1) {
        if (this->cAction::mRno == 0) {
            if (!isActionMotionEnd(MOT_BASE)) {
                if (!mpEnemy->isExistMotionNo(mpParam->getMotNo0())) {
                    this->cAction::mRno = 1;
                    if (mpEnemy->isExistMotionNo(mpParam->getMotNo1())) {
                        setMotion(mpParam->getMotNo1(), false, 0u, -1.0f, 0.0f, 1.0f);
                    }
                }
            } else {
                this->cAction::mRno = 1;
                if (mpEnemy->isExistMotionNo(mpParam->getMotNo1())) {
                    setMotion(mpParam->getMotNo1(), false, 0u, -1.0f, 0.0f, 1.0f);
                }
            }
            endAction();
        }
    } else {
        endAction();
    }
}

void cEmActAtkDashMove::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAtkDashEnd::MyDTI::newInstance() const {
    return new (16u) cEmActAtkDashEnd;
}

void cEmActAtkDashEnd::init() {
    this->cEmActAttackBase::init();
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0u, 30.0f, 0.0f, 1.0f);
    }
    if (mpEnemy->mpRotateCtrl == nullptr) {
        return;
    }
    mpEnemy->mpRotateCtrl->mIsBusy = false;
}

void cEmActAtkDashEnd::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAtkDashEnd::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAtkDashFinish::MyDTI::newInstance() const {
    return new (16u) cEmActAtkDashFinish;
}

void cEmActAtkDashFinish::init() {
    this->cEmActAttackBase::init();
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0u, 30.0f, 0.0f, 1.0f);
    }
    if (mpEnemy->mpRotateCtrl == nullptr) {
        return;
    }
    mpEnemy->mpRotateCtrl->mIsBusy = false;
}

void cEmActAtkDashFinish::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAtkDashFinish::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAtkSpellStart::MyDTI::newInstance() const {
    return new (16u) cEmActAtkSpellStart;
}

void cEmActAtkSpellStart::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAtkSpellStart::move() {
    this->cEmActAttackBase::move();
    endAction();
}

void cEmActAtkSpellStart::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAtkSpellShoot::MyDTI::newInstance() const {
    return new (16u) cEmActAtkSpellShoot;
}

void cEmActAtkSpellShoot::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActAtkSpellShoot::move() {
    this->cEmActAttackBase::move();
    if (!mpEnemy->isMaster()) {
        return;
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAtkSpellShoot::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAtkSpellSet::MyDTI::newInstance() const {
    return new (16u) cEmActAtkSpellSet;
}

void cEmActAtkSpellSet::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAtkSpellSet::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAtkSpellSet::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAtkSummonSet::MyDTI::newInstance() const {
    return new (16u) cEmActAtkSummonSet;
}

void cEmActAtkSummonSet::preInit() {
    cAction::preInit();
    for (u32 i = 0; i < sEnemyManager::getInstance()->getUnitNum(); i++) {
        uDDOModel* pEm = sEnemyManager::getInstance()->getUnit<uDDOModel>(i);
        if (pEm != nullptr && pEm->isEnable() && pEm->isEnemy() && pEm->isMaster()) {
            static_cast<uEnemy*>(pEm)->setEnemyWaitting(false, true);
        }
    }
}

void cEmActAtkSummonSet::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAtkSummonSet::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAtkSummonSet::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAtkShell::MyDTI::newInstance() const {
    return new (16u) cEmActAtkShell;
}

void cEmActAtkShell::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAtkShell::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAtkShell::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAtkBreathWait::MyDTI::newInstance() const {
    return new (16u) cEmActAtkBreathWait;
}

void cEmActAtkBreathWait::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAtkBreathWait::move() {
    this->cEmActAttackBase::move();
    if (this->cAction::mRno == 0) {
        if (mpEnemy->mMotion[0].getFrame() >= 30.0f) {
            this->cAction::mRno = 1;
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAtkBreathWait::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAtkBreath::MyDTI::newInstance() const {
    return new (16u) cEmActAtkBreath;
}

void cEmActAtkBreath::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAtkBreath::move() {
    this->cEmActAttackBase::move();
    if (this->cAction::mRno == 0) {
        if (mpEnemy->mMotion[0].getFrame() >= 30.0f) {
            this->cAction::mRno = 1;
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAtkBreath::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAtkShakeoff::MyDTI::newInstance() const {
    return new (16u) cEmActAtkShakeoff;
}

void cEmActAtkShakeoff::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAtkShakeoff::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAtkShakeoff::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAtkReset::MyDTI::newInstance() const {
    return new (16u) cEmActAtkReset;
}

void cEmActAtkReset::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAtkReset::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAtkReset::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActGuardCounter::MyDTI::newInstance() const {
    return new (16u) cEmActGuardCounter;
}

void cEmActGuardCounter::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActGuardCounter::move() {
    this->cEmActAttackBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 128ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActGuardCounter::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAirAtkNear::MyDTI::newInstance() const {
    return new (16u) cEmActAirAtkNear;
}

void cEmActAirAtkNear::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAirAtkNear::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAirAtkNear::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAirAtkMiddleStart::MyDTI::newInstance() const {
    return new (16u) cEmActAirAtkMiddleStart;
}

void cEmActAirAtkMiddleStart::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAirAtkMiddleStart::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAirAtkMiddleStart::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAirAtkMiddle::MyDTI::newInstance() const {
    return new (16u) cEmActAirAtkMiddle;
}

void cEmActAirAtkMiddle::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAirAtkMiddle::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAirAtkMiddle::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAirAtkJumpStart::MyDTI::newInstance() const {
    return new (16u) cEmActAirAtkJumpStart;
}

void cEmActAirAtkJumpStart::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    if (mpEnemy->isExistMotionNo(mpParam->getMotNo0())) {
        setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        this->cAction::mRno = 1;
        setMotion(mpParam->getMotNo1(), true, 0u, -1.0f, 0.0f, 1.0f);
    }
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setLandAction(mpParam->getNextAction());
}

void cEmActAirAtkJumpStart::move() {
    cEmActAttackBase::move();
    if (mRno == 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            mRno = 1;
            setMotion(mpParam->getMotNo1(), true, 0, -1.0f, 0.0f, 1.0f);
            mpEnemy->mVelocity = nDDOMath::calcVelocityXZ(mpParam->getFParam0(), mpEnemy->getAngle().y);
            mpEnemy->mVelocity.y = mpParam->getFParam1();
            mpEnemy->mAcceleration = MtVector3(0.0f, mpParam->getFParam2(), 0.0f);
        }
    }
}

void cEmActAirAtkJumpStart::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAirAtkJumpEnd::MyDTI::newInstance() const {
    return new (16u) cEmActAirAtkJumpEnd;
}

void cEmActAirAtkJumpEnd::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActAirAtkJumpEnd::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAirAtkJumpEnd::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAirAtkSpellStart::MyDTI::newInstance() const {
    return new (16u) cEmActAirAtkSpellStart;
}

void cEmActAirAtkSpellStart::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAirAtkSpellStart::move() {
    this->cEmActAttackBase::move();
    endAction();
}

void cEmActAirAtkSpellStart::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAirAtkSpellShoot::MyDTI::newInstance() const {
    return new (16u) cEmActAirAtkSpellShoot;
}

void cEmActAirAtkSpellShoot::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActAirAtkSpellShoot::move() {
    this->cEmActAttackBase::move();
    if (!mpEnemy->isMaster()) {
        return;
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAirAtkSpellShoot::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAirAtkSpellSet::MyDTI::newInstance() const {
    return new (16u) cEmActAirAtkSpellSet;
}

void cEmActAirAtkSpellSet::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAirAtkSpellSet::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAirAtkSpellSet::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAirAtkSummonSet::MyDTI::newInstance() const {
    return new (16u) cEmActAirAtkSummonSet;
}

void cEmActAirAtkSummonSet::init() {
    cEmActAttackBase::init();
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0, -1.0f, 0.0f, 1.0f);
    }
    for (u32 i = 0; i < sEnemyManager::getInstance()->getUnitNum(); i++) {
        uDDOModel* pEm = sEnemyManager::getInstance()->getUnit<uDDOModel>(i);
        if (pEm != nullptr && pEm->isEnable() && pEm->isEnemy() && pEm->isMaster()) {
            static_cast<uEnemy*>(pEm)->setEnemyWaitting(false, true);
        }
    }
}

void cEmActAirAtkSummonSet::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAirAtkSummonSet::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAirAtkShakeoff::MyDTI::newInstance() const {
    return new (16u) cEmActAirAtkShakeoff;
}

void cEmActAirAtkShakeoff::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAirAtkShakeoff::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAirAtkShakeoff::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAirAtkReset::MyDTI::newInstance() const {
    return new (16u) cEmActAirAtkReset;
}

void cEmActAirAtkReset::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAirAtkReset::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAirAtkReset::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAirAtkShell::MyDTI::newInstance() const {
    return new (16u) cEmActAirAtkShell;
}

void cEmActAirAtkShell::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAirAtkShell::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAirAtkShell::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAirAtkBreath::MyDTI::newInstance() const {
    return new (16u) cEmActAirAtkBreath;
}

void cEmActAirAtkBreath::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAirAtkBreath::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAirAtkBreath::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAtkHerald::MyDTI::newInstance() const {
    return new (16u) cEmActAtkHerald;
}

void cEmActAtkHerald::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAtkHerald::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAtkHerald::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAirAtkExtra::MyDTI::newInstance() const {
    return new (16u) cEmActAirAtkExtra;
}

void cEmActAirAtkExtra::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAirAtkExtra::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAirAtkExtra::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAtkChargeStart::MyDTI::newInstance() const {
    return new (16u) cEmActAtkChargeStart;
}

void cEmActAtkChargeStart::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAtkChargeStart::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAtkChargeStart::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAtkChargeLoop::MyDTI::newInstance() const {
    return new (16u) cEmActAtkChargeLoop;
}

void cEmActAtkChargeLoop::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAtkChargeLoop::move() {
    this->cEmActAttackBase::move();
    endAction();
}

void cEmActAtkChargeLoop::final() {
    this->cEmActAttackBase::final();
}

MtObject* cEmActAtkChargeEnd::MyDTI::newInstance() const {
    return new (16u) cEmActAtkChargeEnd;
}

void cEmActAtkChargeEnd::init() {
    this->cEmActAttackBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActAtkChargeEnd::move() {
    this->cEmActAttackBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cEmActAtkChargeEnd::final() {
    this->cEmActAttackBase::final();
}

const MtDTI& cEmActAtkNear::getDTI() const {
    return cEmActAtkNear::DTI;
}

const MtDTI& cEmActAtkTurn::getDTI() const {
    return cEmActAtkTurn::DTI;
}

const MtDTI& cEmActAtkBehind::getDTI() const {
    return cEmActAtkBehind::DTI;
}

const MtDTI& cEmActAtkMiddle::getDTI() const {
    return cEmActAtkMiddle::DTI;
}

const MtDTI& cEmActAtkJump::getDTI() const {
    return cEmActAtkJump::DTI;
}

const MtDTI& cEmActAtkJumpLanding::getDTI() const {
    return cEmActAtkJumpLanding::DTI;
}

const MtDTI& cEmActAtkDashMove::getDTI() const {
    return cEmActAtkDashMove::DTI;
}

const MtDTI& cEmActAtkDashEnd::getDTI() const {
    return cEmActAtkDashEnd::DTI;
}

const MtDTI& cEmActAtkDashFinish::getDTI() const {
    return cEmActAtkDashFinish::DTI;
}

const MtDTI& cEmActAtkSpellStart::getDTI() const {
    return cEmActAtkSpellStart::DTI;
}

const MtDTI& cEmActAtkSpellShoot::getDTI() const {
    return cEmActAtkSpellShoot::DTI;
}

const MtDTI& cEmActAtkSpellSet::getDTI() const {
    return cEmActAtkSpellSet::DTI;
}

const MtDTI& cEmActAtkSummonSet::getDTI() const {
    return cEmActAtkSummonSet::DTI;
}

const MtDTI& cEmActAtkShell::getDTI() const {
    return cEmActAtkShell::DTI;
}

const MtDTI& cEmActAtkBreathWait::getDTI() const {
    return cEmActAtkBreathWait::DTI;
}

const MtDTI& cEmActAtkBreath::getDTI() const {
    return cEmActAtkBreath::DTI;
}

const MtDTI& cEmActAtkShakeoff::getDTI() const {
    return cEmActAtkShakeoff::DTI;
}

const MtDTI& cEmActAtkReset::getDTI() const {
    return cEmActAtkReset::DTI;
}

const MtDTI& cEmActGuardCounter::getDTI() const {
    return cEmActGuardCounter::DTI;
}

const MtDTI& cEmActAirAtkNear::getDTI() const {
    return cEmActAirAtkNear::DTI;
}

const MtDTI& cEmActAirAtkMiddleStart::getDTI() const {
    return cEmActAirAtkMiddleStart::DTI;
}

const MtDTI& cEmActAirAtkMiddle::getDTI() const {
    return cEmActAirAtkMiddle::DTI;
}

const MtDTI& cEmActAirAtkJumpStart::getDTI() const {
    return cEmActAirAtkJumpStart::DTI;
}

const MtDTI& cEmActAirAtkJumpEnd::getDTI() const {
    return cEmActAirAtkJumpEnd::DTI;
}

const MtDTI& cEmActAirAtkSpellStart::getDTI() const {
    return cEmActAirAtkSpellStart::DTI;
}

const MtDTI& cEmActAirAtkSpellShoot::getDTI() const {
    return cEmActAirAtkSpellShoot::DTI;
}

const MtDTI& cEmActAirAtkSpellSet::getDTI() const {
    return cEmActAirAtkSpellSet::DTI;
}

const MtDTI& cEmActAirAtkSummonSet::getDTI() const {
    return cEmActAirAtkSummonSet::DTI;
}

const MtDTI& cEmActAirAtkShakeoff::getDTI() const {
    return cEmActAirAtkShakeoff::DTI;
}

const MtDTI& cEmActAirAtkReset::getDTI() const {
    return cEmActAirAtkReset::DTI;
}

const MtDTI& cEmActAirAtkShell::getDTI() const {
    return cEmActAirAtkShell::DTI;
}

const MtDTI& cEmActAirAtkBreath::getDTI() const {
    return cEmActAirAtkBreath::DTI;
}

const MtDTI& cEmActAtkHerald::getDTI() const {
    return cEmActAtkHerald::DTI;
}

const MtDTI& cEmActAirAtkExtra::getDTI() const {
    return cEmActAirAtkExtra::DTI;
}

const MtDTI& cEmActAtkChargeStart::getDTI() const {
    return cEmActAtkChargeStart::DTI;
}

const MtDTI& cEmActAtkChargeLoop::getDTI() const {
    return cEmActAtkChargeLoop::DTI;
}

const MtDTI& cEmActAtkChargeEnd::getDTI() const {
    return cEmActAtkChargeEnd::DTI;
}

inline cEmActAtkNear::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAtkNear::MyDTI cEmActAtkNear::DTI("cEmActAtkNear", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAtkTurn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAtkTurn::MyDTI cEmActAtkTurn::DTI("cEmActAtkTurn", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAtkBehind::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAtkBehind::MyDTI cEmActAtkBehind::DTI("cEmActAtkBehind", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAtkMiddle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAtkMiddle::MyDTI cEmActAtkMiddle::DTI("cEmActAtkMiddle", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAtkJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAtkJump::MyDTI cEmActAtkJump::DTI("cEmActAtkJump", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAtkJumpLanding::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAtkJumpLanding::MyDTI cEmActAtkJumpLanding::DTI("cEmActAtkJumpLanding", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAtkDashMove::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAtkDashMove::MyDTI cEmActAtkDashMove::DTI("cEmActAtkDashMove", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAtkDashEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAtkDashEnd::MyDTI cEmActAtkDashEnd::DTI("cEmActAtkDashEnd", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAtkDashFinish::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAtkDashFinish::MyDTI cEmActAtkDashFinish::DTI("cEmActAtkDashFinish", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAtkSpellStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAtkSpellStart::MyDTI cEmActAtkSpellStart::DTI("cEmActAtkSpellStart", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAtkSpellShoot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAtkSpellShoot::MyDTI cEmActAtkSpellShoot::DTI("cEmActAtkSpellShoot", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAtkSpellSet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAtkSpellSet::MyDTI cEmActAtkSpellSet::DTI("cEmActAtkSpellSet", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAtkSummonSet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAtkSummonSet::MyDTI cEmActAtkSummonSet::DTI("cEmActAtkSummonSet", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAtkShell::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAtkShell::MyDTI cEmActAtkShell::DTI("cEmActAtkShell", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAtkBreathWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAtkBreathWait::MyDTI cEmActAtkBreathWait::DTI("cEmActAtkBreathWait", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAtkBreath::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAtkBreath::MyDTI cEmActAtkBreath::DTI("cEmActAtkBreath", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAtkShakeoff::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAtkShakeoff::MyDTI cEmActAtkShakeoff::DTI("cEmActAtkShakeoff", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAtkReset::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAtkReset::MyDTI cEmActAtkReset::DTI("cEmActAtkReset", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActGuardCounter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActGuardCounter::MyDTI cEmActGuardCounter::DTI("cEmActGuardCounter", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAirAtkNear::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAirAtkNear::MyDTI cEmActAirAtkNear::DTI("cEmActAirAtkNear", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAirAtkMiddleStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAirAtkMiddleStart::MyDTI cEmActAirAtkMiddleStart::DTI("cEmActAirAtkMiddleStart", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAirAtkMiddle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAirAtkMiddle::MyDTI cEmActAirAtkMiddle::DTI("cEmActAirAtkMiddle", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAirAtkJumpStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAirAtkJumpStart::MyDTI cEmActAirAtkJumpStart::DTI("cEmActAirAtkJumpStart", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAirAtkJumpEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAirAtkJumpEnd::MyDTI cEmActAirAtkJumpEnd::DTI("cEmActAirAtkJumpEnd", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAirAtkSpellStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAirAtkSpellStart::MyDTI cEmActAirAtkSpellStart::DTI("cEmActAirAtkSpellStart", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAirAtkSpellShoot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAirAtkSpellShoot::MyDTI cEmActAirAtkSpellShoot::DTI("cEmActAirAtkSpellShoot", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAirAtkSpellSet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAirAtkSpellSet::MyDTI cEmActAirAtkSpellSet::DTI("cEmActAirAtkSpellSet", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAirAtkSummonSet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAirAtkSummonSet::MyDTI cEmActAirAtkSummonSet::DTI("cEmActAirAtkSummonSet", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAirAtkShakeoff::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAirAtkShakeoff::MyDTI cEmActAirAtkShakeoff::DTI("cEmActAirAtkShakeoff", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAirAtkReset::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAirAtkReset::MyDTI cEmActAirAtkReset::DTI("cEmActAirAtkReset", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAirAtkShell::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAirAtkShell::MyDTI cEmActAirAtkShell::DTI("cEmActAirAtkShell", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAirAtkBreath::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAirAtkBreath::MyDTI cEmActAirAtkBreath::DTI("cEmActAirAtkBreath", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAtkHerald::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAtkHerald::MyDTI cEmActAtkHerald::DTI("cEmActAtkHerald", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAirAtkExtra::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAirAtkExtra::MyDTI cEmActAirAtkExtra::DTI("cEmActAirAtkExtra", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAtkChargeStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAtkChargeStart::MyDTI cEmActAtkChargeStart::DTI("cEmActAtkChargeStart", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAtkChargeLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAtkChargeLoop::MyDTI cEmActAtkChargeLoop::DTI("cEmActAtkChargeLoop", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

inline cEmActAtkChargeEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAtkChargeEnd::MyDTI cEmActAtkChargeEnd::DTI("cEmActAtkChargeEnd", &::cEmActAttackBase::DTI, 80ul, 0u, 0u);

