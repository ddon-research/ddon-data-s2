// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include <ymath.h>
#include "cJob09Action.h"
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
#include "cHumanAction.h"
#include "cHumanActionClimb.h"
#include "cJumpParamCtrl.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpAltitudeFallCtrl.h"
#include "cpEffectProvider.h"
#include "cpInput.h"
#include "cpJob09.h"
#include "cpLockOn.h"
#include "cpObjCollision.h"
#include "cpRotateCtrl.h"
#include "cpSequenceCtrl.h"
#include "cpShlShotCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "rJumpParamTbl.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sLockOnManager.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uShlAlchemyObj.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cJob09AirAttackS::getDTI() const {
    return cJob09AirAttackS::DTI;
}

void cJob09AirAttackS::init() {
    cHumanActBase::init();
    u32 mot_no = 0;
    mIsForward = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            mot_no = pActParam->getParam0();
            mIsForward = pActParam->getParam1() == 1;
        }
    }
    mpHuman->setDDOMotion(mot_no, true, 0, 10.0f, 0.0f, 1.0f);
    if (!mIsForward) {
        setLandAction(0xffffffffu);
    }
    mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_FALL);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT1);
}

__attribute__((weak)) void cJob09AirAttackS::move() {
    DDON_STUB("cJob09AirAttackS::move")
    /* stub */
}

void cJob09AirAttackS::final() {
    this->cHumanActBase::final();
}

MtObject* cJob09AirAttackS::MyDTI::newInstance() const {
    return new (16u) cJob09AirAttackS;
}

const MtDTI& cJob09AttackLClimbBase::getDTI() const {
    return cJob09AttackLClimbBase::DTI;
}

void cJob09AttackLClimbBase::init() {
    this->cHumanActEnemyClimbBase::init();
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
}

void cJob09AttackLClimbBase::move() {
    this->cHumanActBase::move();
    if (checkEscape()) {
        this->cAction::mRno3 = 1;
    } else {
        debugDispTargetPos(*mpHuman);
        updateClimbInterpolatePos(*mpHuman);
        followCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
        if (!findClimbCapsuleError()) {
            if (mpHuman->getActionRequestPtr() != nullptr) {
                mpHuman->getActionRequestPtr()->mRequestActionReq = 25;
            }
        }
    }
}

void cJob09AttackLClimbBase::final() {
    this->cHumanActEnemyClimbBase::final();
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->setPivotActive(false);
}

MtObject* cJob09AttackLClimbBase::MyDTI::newInstance() const {
    return new (16u) cJob09AttackLClimbBase;
}

const MtDTI& cJob09AttackLFinishBase<cHumanActBase>::getDTI() const {
    return cJob09AttackLFinishBase<cHumanActBase>::DTI;
}

void cJob09AttackLFinishBase<cHumanActBase>::final() {
    this->::cHumanActBase::final();
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 452) = 0;
    this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetSpAlchemyLevel();
}

MtObject* cJob09AttackLFinishBase<cHumanActBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09AttackLFinishBase<cHumanActBase>;
}

const MtDTI& cJob09AttackLFinishBase<cJob09AttackLClimbBase>::getDTI() const {
    return cJob09AttackLFinishBase<cJob09AttackLClimbBase>::DTI;
}

void cJob09AttackLFinishBase<cJob09AttackLClimbBase>::final() {
    this->::cHumanActEnemyClimbBase::final();
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    this->::cHumanActBase::mpHuman->::uDDOModel::setPivotActive(false);
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 452) = 0;
    this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetSpAlchemyLevel();
}

MtObject* cJob09AttackLFinishBase<cJob09AttackLClimbBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09AttackLFinishBase<cJob09AttackLClimbBase>;
}

const MtDTI& cJob09AttackLLoopBase<cHumanActBase>::getDTI() const {
    return cJob09AttackLLoopBase<cHumanActBase>::DTI;
}

void cJob09AttackLLoopBase<cHumanActBase>::final() {
    this->::cHumanActBase::final();
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 456) = 0;
}

MtObject* cJob09AttackLLoopBase<cHumanActBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09AttackLLoopBase<cHumanActBase>;
}

const MtDTI& cJob09AttackLLoopBase<cJob09AttackLClimbBase>::getDTI() const {
    return cJob09AttackLLoopBase<cJob09AttackLClimbBase>::DTI;
}

void cJob09AttackLLoopBase<cJob09AttackLClimbBase>::final() {
    this->::cHumanActEnemyClimbBase::final();
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    this->::cHumanActBase::mpHuman->::uDDOModel::setPivotActive(false);
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 456) = 0;
}

MtObject* cJob09AttackLLoopBase<cJob09AttackLClimbBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09AttackLLoopBase<cJob09AttackLClimbBase>;
}

const MtDTI& cJob09AttackLStartBase<cHumanActBase>::getDTI() const {
    return cJob09AttackLStartBase<cHumanActBase>::DTI;
}

void cJob09AttackLStartBase<cHumanActBase>::init() {
    this->::cHumanActBase::init();
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetSpAlchemyLevel();
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 452) = 0;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 444) = 1;
    if (this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr() != nullptr) {
        const cActParam* pActParam = this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr()->::cpActionManager::getActParam();
        if (pActParam != nullptr) {
            u32 param = pActParam->::cActParam::getParam0();
            if (pActParam->::cActParam::getParam2() != 2) {
                if (pActParam->::cActParam::getParam2() == 1) {
                    this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(1);
                } else {
                    this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(0);
                }
            } else {
                this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(2);
            }
            this->::cAction::mpModel->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), param, true, 0u, -1.0f, 0.0f, 1.0f);
            if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(1)) {
                this->mJumpParamCtrl.::cJumpParamCtrl::initializeY(this->::cHumanActBase::mpHuman, 1u, 3u);
                this->::cAction::setLandAction(0xFFFFFFFFu);
            }
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::getSpAlchemyCorePos(this->mShlConstJoint, this->mShlOffset, this->mSpAlchemyStat);
            this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(0, true, static_cast<MOT_TYPE>(0), 1u, 16u);
            this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(1, true, static_cast<MOT_TYPE>(0), 1u, 17u);
            this->::cAction::mRno0 = 0;
            this->::cAction::mRno1 = 0;
            this->::cAction::mRno3 = 0;
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetEffectCtrlData();
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectData(6, 0, 10u);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectFinishData(6, 1, 11u, false);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectPosCtrlParam(this->mShlConstJoint, this->mShlOffset, false);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreSe(102, -1, 101, false);
        } else {
            this->::cAction::mpModel->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), 0u, true, 0u, -1.0f, 0.0f, 1.0f);
            if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(1)) {
                this->mJumpParamCtrl.::cJumpParamCtrl::initializeY(this->::cHumanActBase::mpHuman, 1u, 3u);
                this->::cAction::setLandAction(0xFFFFFFFFu);
            }
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::getSpAlchemyCorePos(this->mShlConstJoint, this->mShlOffset, this->mSpAlchemyStat);
            this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(0, true, static_cast<MOT_TYPE>(0), 1u, 16u);
            this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(1, true, static_cast<MOT_TYPE>(0), 1u, 17u);
            this->::cAction::mRno0 = 0;
            this->::cAction::mRno1 = 0;
            this->::cAction::mRno3 = 0;
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetEffectCtrlData();
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectData(6, 0, 10u);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectFinishData(6, 1, 11u, false);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectPosCtrlParam(this->mShlConstJoint, this->mShlOffset, false);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreSe(102, -1, 101, false);
        }
    } else {
        this->::cAction::mpModel->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), 0u, true, 0u, -1.0f, 0.0f, 1.0f);
        if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(1)) {
            this->mJumpParamCtrl.::cJumpParamCtrl::initializeY(this->::cHumanActBase::mpHuman, 1u, 3u);
            this->::cAction::setLandAction(0xFFFFFFFFu);
        }
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::getSpAlchemyCorePos(this->mShlConstJoint, this->mShlOffset, this->mSpAlchemyStat);
        this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(0, true, static_cast<MOT_TYPE>(0), 1u, 16u);
        this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(1, true, static_cast<MOT_TYPE>(0), 1u, 17u);
        this->::cAction::mRno0 = 0;
        this->::cAction::mRno1 = 0;
        this->::cAction::mRno3 = 0;
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetEffectCtrlData();
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectData(6, 0, 10u);
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectFinishData(6, 1, 11u, false);
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectPosCtrlParam(this->mShlConstJoint, this->mShlOffset, false);
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreSe(102, -1, 101, false);
    }
}

void cJob09AttackLStartBase<cHumanActBase>::final() {
    this->::cHumanActBase::final();
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 456) = 0;
}

MtObject* cJob09AttackLStartBase<cHumanActBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09AttackLStartBase<cHumanActBase>;
}

const MtDTI& cJob09AttackLStartBase<cJob09AttackLClimbBase>::getDTI() const {
    return cJob09AttackLStartBase<cJob09AttackLClimbBase>::DTI;
}

void cJob09AttackLStartBase<cJob09AttackLClimbBase>::init() {
    this->::cHumanActEnemyClimbBase::init();
    this->::cHumanActEnemyClimbBase::setInterpolatePos4AtkAct(*this->::cHumanActBase::mpHuman, 20.0f);
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetSpAlchemyLevel();
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 452) = 0;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 444) = 1;
    if (this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr() != nullptr) {
        const cActParam* pActParam = this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr()->::cpActionManager::getActParam();
        if (pActParam != nullptr) {
            u32 param = pActParam->::cActParam::getParam0();
            if (pActParam->::cActParam::getParam2() != 2) {
                if (pActParam->::cActParam::getParam2() == 1) {
                    this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(1);
                } else {
                    this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(0);
                }
            } else {
                this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(2);
            }
            this->::cAction::mpModel->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), param, true, 0u, -1.0f, 0.0f, 1.0f);
            if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(1)) {
                this->mJumpParamCtrl.::cJumpParamCtrl::initializeY(this->::cHumanActBase::mpHuman, 1u, 3u);
                this->::cAction::setLandAction(0xFFFFFFFFu);
            }
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::getSpAlchemyCorePos(this->mShlConstJoint, this->mShlOffset, this->mSpAlchemyStat);
            this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(0, true, static_cast<MOT_TYPE>(0), 1u, 16u);
            this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(1, true, static_cast<MOT_TYPE>(0), 1u, 17u);
            this->::cAction::mRno0 = 0;
            this->::cAction::mRno1 = 0;
            this->::cAction::mRno3 = 0;
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetEffectCtrlData();
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectData(6, 0, 10u);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectFinishData(6, 1, 11u, false);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectPosCtrlParam(this->mShlConstJoint, this->mShlOffset, false);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreSe(102, -1, 101, false);
        } else {
            this->::cAction::mpModel->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), 0u, true, 0u, -1.0f, 0.0f, 1.0f);
            if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(1)) {
                this->mJumpParamCtrl.::cJumpParamCtrl::initializeY(this->::cHumanActBase::mpHuman, 1u, 3u);
                this->::cAction::setLandAction(0xFFFFFFFFu);
            }
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::getSpAlchemyCorePos(this->mShlConstJoint, this->mShlOffset, this->mSpAlchemyStat);
            this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(0, true, static_cast<MOT_TYPE>(0), 1u, 16u);
            this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(1, true, static_cast<MOT_TYPE>(0), 1u, 17u);
            this->::cAction::mRno0 = 0;
            this->::cAction::mRno1 = 0;
            this->::cAction::mRno3 = 0;
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetEffectCtrlData();
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectData(6, 0, 10u);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectFinishData(6, 1, 11u, false);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectPosCtrlParam(this->mShlConstJoint, this->mShlOffset, false);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreSe(102, -1, 101, false);
        }
    } else {
        this->::cAction::mpModel->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), 0u, true, 0u, -1.0f, 0.0f, 1.0f);
        if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(1)) {
            this->mJumpParamCtrl.::cJumpParamCtrl::initializeY(this->::cHumanActBase::mpHuman, 1u, 3u);
            this->::cAction::setLandAction(0xFFFFFFFFu);
        }
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::getSpAlchemyCorePos(this->mShlConstJoint, this->mShlOffset, this->mSpAlchemyStat);
        this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(0, true, static_cast<MOT_TYPE>(0), 1u, 16u);
        this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(1, true, static_cast<MOT_TYPE>(0), 1u, 17u);
        this->::cAction::mRno0 = 0;
        this->::cAction::mRno1 = 0;
        this->::cAction::mRno3 = 0;
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetEffectCtrlData();
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectData(6, 0, 10u);
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectFinishData(6, 1, 11u, false);
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectPosCtrlParam(this->mShlConstJoint, this->mShlOffset, false);
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreSe(102, -1, 101, false);
    }
}

void cJob09AttackLStartBase<cJob09AttackLClimbBase>::final() {
    this->::cHumanActEnemyClimbBase::final();
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    this->::cHumanActBase::mpHuman->::uDDOModel::setPivotActive(false);
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 456) = 0;
}

MtObject* cJob09AttackLStartBase<cJob09AttackLClimbBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09AttackLStartBase<cJob09AttackLClimbBase>;
}

const MtDTI& cJob09AttackLStopBase<cHumanActBase>::getDTI() const {
    return cJob09AttackLStopBase<cHumanActBase>::DTI;
}

void cJob09AttackLStopBase<cHumanActBase>::init() {
    // Approximate from the ELF
    this->::cHumanActBase::init();
    if (this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr() != nullptr) {
        const cActParam* pActParam = this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr()->::cpActionManager::getActParam();
        if (pActParam != nullptr) {
            u32 param = pActParam->::cActParam::getParam0();
            if (pActParam->::cActParam::getParam2() != 2) {
                if (pActParam->::cActParam::getParam2() == 1) {
                    this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(1);
                } else {
                    this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(0);
                }
            } else {
                this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(2);
            }
            if (this->::cHumanActBase::mpHuman->mpJob09 != nullptr) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 456) = 0;
            }
            this->::cAction::mRno3 = 0;
            this->::cAction::mpModel->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), param, true, 0u, -1.0f, 0.0f, 1.0f);
            if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(1)) {
                this->::cAction::setEndAction(25u);
                this->::cAction::setLandAction(15u);
            }
        } else {
            if (this->::cHumanActBase::mpHuman->mpJob09 != nullptr) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 456) = 0;
            }
            this->::cAction::mRno3 = 0;
            this->::cAction::mpModel->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), 0u, true, 0u, -1.0f, 0.0f, 1.0f);
            if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(1)) {
                this->::cAction::setEndAction(25u);
                this->::cAction::setLandAction(15u);
            }
        }
    } else {
        if (this->::cHumanActBase::mpHuman->mpJob09 != nullptr) {
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 456) = 0;
        }
        this->::cAction::mRno3 = 0;
        this->::cAction::mpModel->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), 0u, true, 0u, -1.0f, 0.0f, 1.0f);
        if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(1)) {
            this->::cAction::setEndAction(25u);
            this->::cAction::setLandAction(15u);
        }
    }
}

void cJob09AttackLStopBase<cHumanActBase>::move() {
    if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(2)) {
        this->::cAction::mpModel->mObjStatus = this->::cAction::mpModel->mObjStatus | 32ul;
    } else {
        if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(1)) {
            this->::cAction::mpModel->mObjStatus = this->::cAction::mpModel->mObjStatus | 2ul;
        } else {
            this->::cAction::mpModel->mObjStatus = this->::cAction::mpModel->mObjStatus | 1ul;
        }
    }
    this->::cHumanActBase::move();
    if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(1)) {
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman) + 13681) = 1;
        if (this->::cAction::isActionMotionEnd(static_cast<MOT_TYPE>(0))) {
            this->::cAction::endActionNoSend();
        }
    } else {
        if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(2)) {
            if (this->::cAction::mRno3 == 0) {
                if (this->::cAction::isActionMotionEnd(static_cast<MOT_TYPE>(0))) {
                    this->::cAction::endActionNoSend();
                }
            }
        } else {
            if (this->::cAction::isActionMotionEnd(static_cast<MOT_TYPE>(0))) {
                this->::cAction::endActionNoSend();
            }
        }
    }
}

void cJob09AttackLStopBase<cHumanActBase>::final() {
    this->::cHumanActBase::final();
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 452) = 0;
    this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetSpAlchemyLevel();
}

MtObject* cJob09AttackLStopBase<cHumanActBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09AttackLStopBase<cHumanActBase>;
}

const MtDTI& cJob09AttackLStopBase<cJob09AttackLClimbBase>::getDTI() const {
    return cJob09AttackLStopBase<cJob09AttackLClimbBase>::DTI;
}

void cJob09AttackLStopBase<cJob09AttackLClimbBase>::init() {
    // Approximate from the ELF
    this->::cHumanActEnemyClimbBase::init();
    this->::cHumanActEnemyClimbBase::setInterpolatePos4AtkAct(*this->::cHumanActBase::mpHuman, 20.0f);
    if (this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr() != nullptr) {
        const cActParam* pActParam = this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr()->::cpActionManager::getActParam();
        if (pActParam != nullptr) {
            u32 param = pActParam->::cActParam::getParam0();
            if (pActParam->::cActParam::getParam2() != 2) {
                if (pActParam->::cActParam::getParam2() == 1) {
                    this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(1);
                } else {
                    this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(0);
                }
            } else {
                this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(2);
            }
            if (this->::cHumanActBase::mpHuman->mpJob09 != nullptr) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 456) = 0;
            }
            this->::cAction::mRno3 = 0;
            this->::cAction::mpModel->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), param, true, 0u, -1.0f, 0.0f, 1.0f);
            if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(1)) {
                this->::cAction::setEndAction(25u);
                this->::cAction::setLandAction(15u);
            }
        } else {
            if (this->::cHumanActBase::mpHuman->mpJob09 != nullptr) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 456) = 0;
            }
            this->::cAction::mRno3 = 0;
            this->::cAction::mpModel->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), 0u, true, 0u, -1.0f, 0.0f, 1.0f);
            if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(1)) {
                this->::cAction::setEndAction(25u);
                this->::cAction::setLandAction(15u);
            }
        }
    } else {
        if (this->::cHumanActBase::mpHuman->mpJob09 != nullptr) {
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 456) = 0;
        }
        this->::cAction::mRno3 = 0;
        this->::cAction::mpModel->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), 0u, true, 0u, -1.0f, 0.0f, 1.0f);
        if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(1)) {
            this->::cAction::setEndAction(25u);
            this->::cAction::setLandAction(15u);
        }
    }
}

void cJob09AttackLStopBase<cJob09AttackLClimbBase>::final() {
    this->::cHumanActEnemyClimbBase::final();
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    this->::cHumanActBase::mpHuman->::uDDOModel::setPivotActive(false);
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 452) = 0;
    this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetSpAlchemyLevel();
}

MtObject* cJob09AttackLStopBase<cJob09AttackLClimbBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09AttackLStopBase<cJob09AttackLClimbBase>;
}

const MtDTI& cJob09AttackS::getDTI() const {
    return cJob09AttackS::DTI;
}

void cJob09AttackS::init() {
    this->cHumanActBase::init();
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            u32 param = pActParam->getParam0();
            mIndex = pActParam->getParam1();
            mpModel->setDDOMotion(MOT_BASE, param, true, 0u, -1.0f, 0.0f, 1.0f);
            mpHuman->mpJob09->resetEffectCtrlData();
            mpHuman->mpJob09->setAlchemyCoreEffectData(5, 0, 10u);
            mpHuman->mpJob09->setAlchemyCoreEffectFinishData(5, 1, 11u, false);
            mpHuman->mpJob09->setAlchemyCoreSe(102, -1, 101, false);
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 0u, true, 0u, -1.0f, 0.0f, 1.0f);
            mpHuman->mpJob09->resetEffectCtrlData();
            mpHuman->mpJob09->setAlchemyCoreEffectData(5, 0, 10u);
            mpHuman->mpJob09->setAlchemyCoreEffectFinishData(5, 1, 11u, false);
            mpHuman->mpJob09->setAlchemyCoreSe(102, -1, 101, false);
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
        }
    } else {
        mpModel->setDDOMotion(MOT_BASE, 0u, true, 0u, -1.0f, 0.0f, 1.0f);
        mpHuman->mpJob09->resetEffectCtrlData();
        mpHuman->mpJob09->setAlchemyCoreEffectData(5, 0, 10u);
        mpHuman->mpJob09->setAlchemyCoreEffectFinishData(5, 1, 11u, false);
        mpHuman->mpJob09->setAlchemyCoreSe(102, -1, 101, false);
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
    }
    mAttackIndex = 0;
}

void cJob09AttackS::move() {
    // Approximate from the ELF
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    this->cHumanActBase::move();
    if (mpHuman->getActMgrPtr() != nullptr) {
        if (mpHuman->getActMgrPtr()->getActionNo() == 8192) {
            uHuman* t0 = mpHuman;
            f32 t1 = t0->mMotion[0].mFrame;
            if (t1 >= t0->getJobAdjustParam(40u)) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 4624) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 4624)) & 254;
                s32 t8 = mAttackIndex;
                if (t8 != mpHuman->getSequenceCtrlPtr()->getSequenceCount(1)) {
                    createShl();
                }
                if (isActionMotionEnd(MOT_BASE)) {
                    endActionNoSend();
                }
            } else {
                f32 t2 = mpHuman->getComAdjustParam(3u);
                f32 dist = mpHuman->getComAdjustParam(4u);
                cpLockOn::cLockOnTarget* pLock = sLockOnManager::getInstance()->searchLockOnTarget(static_cast<uDDOModel*>(mpHuman), cpLockOn::MODE_NEAREST, dist, 0.017453294f * t2, 0, 0.0f, static_cast<uDDOModel*>(nullptr));
                if (pLock != nullptr) {
                    f32 t3 = pLock->mPos.x;
                    f32 t4 = pLock->mPos.z;
                    f32 t5 = mpHuman->mPos.x;
                    f32 t6 = mpHuman->mPos.z;
                    f32 t7 = mpHuman->getJobAdjustParam(39u);
                    if ((t7 * t7) > ((0.0f + ((t3 - t5) * (t3 - t5))) + ((t4 - t6) * (t4 - t6)))) {
                        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 4624) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 4624)) | 1;
                        s32 t8 = mAttackIndex;
                        if (t8 != mpHuman->getSequenceCtrlPtr()->getSequenceCount(1)) {
                            createShl();
                        }
                        if (isActionMotionEnd(MOT_BASE)) {
                            endActionNoSend();
                        }
                    } else {
                        s32 t8 = mAttackIndex;
                        if (t8 != mpHuman->getSequenceCtrlPtr()->getSequenceCount(1)) {
                            createShl();
                        }
                        if (isActionMotionEnd(MOT_BASE)) {
                            endActionNoSend();
                        }
                    }
                } else {
                    s32 t8 = mAttackIndex;
                    if (t8 != mpHuman->getSequenceCtrlPtr()->getSequenceCount(1)) {
                        createShl();
                    }
                    if (isActionMotionEnd(MOT_BASE)) {
                        endActionNoSend();
                    }
                }
            }
        } else {
            s32 t8 = mAttackIndex;
            if (t8 != mpHuman->getSequenceCtrlPtr()->getSequenceCount(1)) {
                createShl();
            }
            if (isActionMotionEnd(MOT_BASE)) {
                endActionNoSend();
            }
        }
    } else {
        s32 t8 = mAttackIndex;
        if (t8 != mpHuman->getSequenceCtrlPtr()->getSequenceCount(1)) {
            createShl();
        }
        if (isActionMotionEnd(MOT_BASE)) {
            endActionNoSend();
        }
    }
}

__attribute__((weak)) void cJob09AttackS::createShl() {
    DDON_STUB("cJob09AttackS::createShl")
    /* stub */
}

MtObject* cJob09AttackS::MyDTI::newInstance() const {
    return new (16u) cJob09AttackS;
}

const MtDTI& cJob09AvoidAlchemy::getDTI() const {
    return cJob09AvoidAlchemy::DTI;
}

__attribute__((weak)) void cJob09AvoidAlchemy::init() {
    DDON_STUB("cJob09AvoidAlchemy::init")
    /* stub */
}

__attribute__((weak)) void cJob09AvoidAlchemy::move() {
    DDON_STUB("cJob09AvoidAlchemy::move")
    /* stub */
}

MtObject* cJob09AvoidAlchemy::MyDTI::newInstance() const {
    return new (16u) cJob09AvoidAlchemy;
}

const MtDTI& cJob09Custom01::getDTI() const {
    return cJob09Custom01::DTI;
}

void cJob09Custom01::init() {
    this->cHumanCustomBase::init();
    setCstmResource(mCustomSkillID);
    mpModel->setDDOMotion(MOT_BASE, 1124u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
    this->cAction::mRno0 = 0;
}

void cJob09Custom01::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (this->cAction::mRno0 != 0) {
        return;
    }
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(1) == 0) {
        return;
    }
    setEndAction(4097u);
    endAction();
}

void cJob09Custom01::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom01::MyDTI::newInstance() const {
    return new (16u) cJob09Custom01;
}

const MtDTI& cJob09Custom01Attack::getDTI() const {
    return cJob09Custom01Attack::DTI;
}

void cJob09Custom01Attack::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4096u);
    setCstmResource(mCustomSkillID);
    if (mpModel->getMotionNo(0u) != 1124) {
        mpModel->setDDOMotion(MOT_BASE, 1124u, true, 0u, 5.0f, 25.0f, 1.0f);
    }
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    this->cAction::mRno0 = 0;
    this->cAction::mRno1 = 0;
    mCameraTime = 0.0f;
}

void cJob09Custom01Attack::move() {
    // Approximate from the ELF
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    uHuman* t0 = mpHuman;
    t0->mObjStatus = t0->mObjStatus | 8192ul;
    if (this->cAction::mRno1 == 1) {
        if (25.0f > mCameraTime) {
            mCameraTime = mCameraTime + mpHuman->mDeltaTime;
            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(31u, static_cast<const uDDOModel*>(mpHuman), false);
        } else {
            this->cAction::mRno1 = static_cast<unsigned char>(this->cAction::mRno1 + 1);
        }
        switch (this->cAction::mRno0) {
            case 0:
            {
                if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) == 0) {
                    if (isActionMotionEnd(MOT_BASE)) {
                        this->cAction::mRno0 = 5;
                    }
                } else {
                    createShell();
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                    if (isActionMotionEnd(MOT_BASE)) {
                        this->cAction::mRno0 = 5;
                    }
                }
                break;
            }
            case 1:
            {
                if (isActionMotionEnd(MOT_BASE)) {
                    this->cAction::mRno0 = 5;
                }
                break;
            }
            case 5:
            {
                mpModel->setDDOMotion(MOT_BASE, 1125u, true, 0u, -1.0f, 0.0f, 1.0f);
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                break;
            }
            case 6:
            {
                if (isActionMotionEnd(MOT_BASE)) {
                    endActionNoSend();
                }
                break;
            }
            default:
            {
                break;
            }
        }
    } else {
        if (this->cAction::mRno1 != 0) {
            switch (this->cAction::mRno0) {
                case 0:
                {
                    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) == 0) {
                        if (isActionMotionEnd(MOT_BASE)) {
                            this->cAction::mRno0 = 5;
                        }
                    } else {
                        createShell();
                        this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                        if (isActionMotionEnd(MOT_BASE)) {
                            this->cAction::mRno0 = 5;
                        }
                    }
                    break;
                }
                case 1:
                {
                    if (isActionMotionEnd(MOT_BASE)) {
                        this->cAction::mRno0 = 5;
                    }
                    break;
                }
                case 5:
                {
                    mpModel->setDDOMotion(MOT_BASE, 1125u, true, 0u, -1.0f, 0.0f, 1.0f);
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                    break;
                }
                case 6:
                {
                    if (isActionMotionEnd(MOT_BASE)) {
                        endActionNoSend();
                    }
                    break;
                }
                default:
                {
                    break;
                }
            }
        } else {
            if (!t0->isMaster()) {
                switch (this->cAction::mRno0) {
                    case 0:
                    {
                        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) == 0) {
                            if (isActionMotionEnd(MOT_BASE)) {
                                this->cAction::mRno0 = 5;
                            }
                        } else {
                            createShell();
                            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                            if (isActionMotionEnd(MOT_BASE)) {
                                this->cAction::mRno0 = 5;
                            }
                        }
                        break;
                    }
                    case 1:
                    {
                        if (isActionMotionEnd(MOT_BASE)) {
                            this->cAction::mRno0 = 5;
                        }
                        break;
                    }
                    case 5:
                    {
                        mpModel->setDDOMotion(MOT_BASE, 1125u, true, 0u, -1.0f, 0.0f, 1.0f);
                        this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                        break;
                    }
                    case 6:
                    {
                        if (isActionMotionEnd(MOT_BASE)) {
                            endActionNoSend();
                        }
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
            } else {
                if (!t0->uDDOModel::mIsPlayer) {
                    switch (this->cAction::mRno0) {
                        case 0:
                        {
                            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) == 0) {
                                if (isActionMotionEnd(MOT_BASE)) {
                                    this->cAction::mRno0 = 5;
                                }
                            } else {
                                createShell();
                                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                                if (isActionMotionEnd(MOT_BASE)) {
                                    this->cAction::mRno0 = 5;
                                }
                            }
                            break;
                        }
                        case 1:
                        {
                            if (isActionMotionEnd(MOT_BASE)) {
                                this->cAction::mRno0 = 5;
                            }
                            break;
                        }
                        case 5:
                        {
                            mpModel->setDDOMotion(MOT_BASE, 1125u, true, 0u, -1.0f, 0.0f, 1.0f);
                            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                            break;
                        }
                        case 6:
                        {
                            if (isActionMotionEnd(MOT_BASE)) {
                                endActionNoSend();
                            }
                            break;
                        }
                        default:
                        {
                            break;
                        }
                    }
                } else {
                    f32 frame = mpHuman->getMotionFrame(0u);
                    if (34.0f > frame) {
                    } else {
                        mCameraTime = 0.0f;
                        this->cAction::mRno1 = static_cast<unsigned char>(this->cAction::mRno1 + 1);
                        mCameraTime = 0.0f + mpHuman->mDeltaTime;
                        static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(31u, static_cast<const uDDOModel*>(mpHuman), false);
                    }
                    switch (this->cAction::mRno0) {
                        case 0:
                        {
                            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) == 0) {
                                if (isActionMotionEnd(MOT_BASE)) {
                                    this->cAction::mRno0 = 5;
                                }
                            } else {
                                createShell();
                                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                                if (isActionMotionEnd(MOT_BASE)) {
                                    this->cAction::mRno0 = 5;
                                }
                            }
                            break;
                        }
                        case 1:
                        {
                            if (isActionMotionEnd(MOT_BASE)) {
                                this->cAction::mRno0 = 5;
                            }
                            break;
                        }
                        case 5:
                        {
                            mpModel->setDDOMotion(MOT_BASE, 1125u, true, 0u, -1.0f, 0.0f, 1.0f);
                            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                            break;
                        }
                        case 6:
                        {
                            if (isActionMotionEnd(MOT_BASE)) {
                                endActionNoSend();
                            }
                            break;
                        }
                        default:
                        {
                            break;
                        }
                    }
                }
            }
        }
    }
}

void cJob09Custom01Attack::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

__attribute__((weak)) void cJob09Custom01Attack::createShell() {
    DDON_STUB("cJob09Custom01Attack::createShell")
    /* stub */
}

__attribute__((weak)) MtObject* cJob09Custom01Attack::MyDTI::newInstance() const {
    DDON_STUB("cJob09Custom01Attack::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cJob09Custom02::getDTI() const {
    return cJob09Custom02::DTI;
}

void cJob09Custom02::init() {
    this->cHumanCustomBase::init();
    setCstmResource(mCustomSkillID);
    mpModel->setDDOMotion(MOT_BASE, 1128u, true, 0u, 5.0f, 0.0f, 1.0f);
}

void cJob09Custom02::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    setEndAction(4100u);
    endActionNoSend();
}

void cJob09Custom02::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom02::MyDTI::newInstance() const {
    return new (16u) cJob09Custom02;
}

const MtDTI& cJob09Custom02AirStart::getDTI() const {
    return cJob09Custom02AirStart::DTI;
}

void cJob09Custom02AirStart::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4098u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1129u, true, 0u, 5.0f, 0.0f, 1.0f);
    mJumpParamCtrl.initializeY(mpHuman, 1u, 0u);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    setLandAction(4101u);
    this->cAction::mRno0 = 0;
}

void cJob09Custom02AirStart::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8194ul;
    mpHuman->mIsFallSpeedLimitEnable = false;
    if (this->cAction::mRno0 == 0) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 0) {
            mJumpParamCtrl.initializeG(mpHuman, 1u, 1u);
            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
        }
    }
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cJob09Custom02AirStart::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom02AirStart::MyDTI::newInstance() const {
    return new (16u) cJob09Custom02AirStart;
}

const MtDTI& cJob09Custom02Finish::getDTI() const {
    return cJob09Custom02Finish::DTI;
}

void cJob09Custom02Finish::init() {
    this->cHumanCustomBase::init();
    mPillarShiNo = 0;
    mFlgStep2 = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            mFlgStep2 = pActParam->mParam2 == 1;
        }
        getCustomSkillIDAndLevelFromActNo(4098u);
        setCstmResource(mCustomSkillID);
        if (mFlgStep2) {
            if (mpHuman->getMotionNo(0u) != 1132) {
                uHuman* t0 = mpHuman;
                f32 t1 = t0->getJobAdjustParam(29u);
                t0->setDDOMotion(MOT_BASE, 1132u, true, 0u, 0.0f, t1, 1.0f);
                setPillarShlNo();
                mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                mpModel->mVelocity.x = 0.0f;
                mpModel->mVelocity.z = 0.0f;
                mpModel->mAcceleration.x = MtVector3::Zero.x;
                mpModel->mAcceleration.y = MtVector3::Zero.y;
            } else {
                setPillarShlNo();
                mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                mpModel->mVelocity.x = 0.0f;
                mpModel->mVelocity.z = 0.0f;
                mpModel->mAcceleration.x = MtVector3::Zero.x;
                mpModel->mAcceleration.y = MtVector3::Zero.y;
            }
        } else {
            if (static_cast<int>(mSkillLv) > 5) {
                mpHuman->setDDOMotion(MOT_BASE, 1132u, true, 0u, 5.0f, 0.0f, 1.0f);
            } else {
                mpHuman->setDDOMotion(MOT_BASE, 1130u, true, 0u, 5.0f, 0.0f, 1.0f);
            }
            setPillarShlNo();
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
            mpModel->mVelocity.x = 0.0f;
            mpModel->mVelocity.z = 0.0f;
            mpModel->mAcceleration.x = MtVector3::Zero.x;
            mpModel->mAcceleration.y = MtVector3::Zero.y;
        }
    } else {
        getCustomSkillIDAndLevelFromActNo(4098u);
        setCstmResource(mCustomSkillID);
        if (mFlgStep2) {
            if (mpHuman->getMotionNo(0u) != 1132) {
                uHuman* t0 = mpHuman;
                f32 t1 = t0->getJobAdjustParam(29u);
                t0->setDDOMotion(MOT_BASE, 1132u, true, 0u, 0.0f, t1, 1.0f);
                setPillarShlNo();
                mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                mpModel->mVelocity.x = 0.0f;
                mpModel->mVelocity.z = 0.0f;
                mpModel->mAcceleration.x = MtVector3::Zero.x;
                mpModel->mAcceleration.y = MtVector3::Zero.y;
            } else {
                setPillarShlNo();
                mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                mpModel->mVelocity.x = 0.0f;
                mpModel->mVelocity.z = 0.0f;
                mpModel->mAcceleration.x = MtVector3::Zero.x;
                mpModel->mAcceleration.y = MtVector3::Zero.y;
            }
        } else {
            if (static_cast<int>(mSkillLv) > 5) {
                mpHuman->setDDOMotion(MOT_BASE, 1132u, true, 0u, 5.0f, 0.0f, 1.0f);
            } else {
                mpHuman->setDDOMotion(MOT_BASE, 1130u, true, 0u, 5.0f, 0.0f, 1.0f);
            }
            setPillarShlNo();
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
            mpModel->mVelocity.x = 0.0f;
            mpModel->mVelocity.z = 0.0f;
            mpModel->mAcceleration.x = MtVector3::Zero.x;
            mpModel->mAcceleration.y = MtVector3::Zero.y;
        }
    }
    mpModel->mAcceleration.z = MtVector3::Zero.z;
    mpModel->mAcceleration.pad_ = 0.0f;
    this->cAction::mRno0 = 0;
}

__attribute__((weak)) void cJob09Custom02Finish::move() {
    DDON_STUB("cJob09Custom02Finish::move")
    /* stub */
}

void cJob09Custom02Finish::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

void cJob09Custom02Finish::setPillarShlNo() {
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
    if (pActParam == nullptr) {
        return;
    }
    nHuman::HM_SKILL_LV t0 = mSkillLv;
    if (pActParam->mParam1 == 1) {
        f32 t1 = mpHuman->getJobAdjustParam(26u);
        f32 middle = mpHuman->getJobAdjustParam(27u);
        if (mpHuman->mpAltitudeFallCtrl->mLastFallDistance > (-t1)) {
            if (mFlgStep2) {
                mPillarShiNo = 5;
            } else {
                mPillarShiNo = static_cast<u32>((static_cast<int>(t0) <= 5) ? 3 : 4);
            }
        } else {
            if (mpHuman->mpAltitudeFallCtrl->mLastFallDistance > (-middle)) {
                if (mFlgStep2) {
                    mPillarShiNo = 8;
                } else {
                    mPillarShiNo = static_cast<u32>(static_cast<unsigned long>(static_cast<int>(t0) > 5) | 6);
                }
            } else {
                if (mFlgStep2) {
                    mPillarShiNo = 11;
                } else {
                    mPillarShiNo = static_cast<u32>((static_cast<int>(t0) <= 5) ? 9 : 10);
                }
            }
        }
    } else {
        if (mFlgStep2) {
            mPillarShiNo = 2;
        } else {
            mPillarShiNo = static_cast<u32>(static_cast<int>(t0) > 5);
        }
    }
}

__attribute__((weak)) void cJob09Custom02Finish::createShell() {
    DDON_STUB("cJob09Custom02Finish::createShell")
    /* stub */
}

__attribute__((weak)) MtObject* cJob09Custom02Finish::MyDTI::newInstance() const {
    DDON_STUB("cJob09Custom02Finish::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cJob09Custom03::getDTI() const {
    return cJob09Custom03::DTI;
}

__attribute__((weak)) void cJob09Custom03::init() {
    DDON_STUB("cJob09Custom03::init")
    /* stub */
}

__attribute__((weak)) void cJob09Custom03::move() {
    DDON_STUB("cJob09Custom03::move")
    /* stub */
}

void cJob09Custom03::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom03::MyDTI::newInstance() const {
    return new (16u) cJob09Custom03;
}

const MtDTI& cJob09Custom03Attack::getDTI() const {
    return cJob09Custom03Attack::DTI;
}

__attribute__((weak)) void cJob09Custom03Attack::init() {
    DDON_STUB("cJob09Custom03Attack::init")
    /* stub */
}

__attribute__((weak)) void cJob09Custom03Attack::move() {
    DDON_STUB("cJob09Custom03Attack::move")
    /* stub */
}

void cJob09Custom03Attack::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

__attribute__((weak)) void cJob09Custom03Attack::createShl(bool flg_sp) {
    DDON_STUB("cJob09Custom03Attack::createShl")
    /* stub */
}

MtObject* cJob09Custom03Attack::MyDTI::newInstance() const {
    return new (16u) cJob09Custom03Attack;
}

const MtDTI& cJob09Custom03Stop::getDTI() const {
    return cJob09Custom03Stop::DTI;
}

void cJob09Custom03Stop::init() {
    cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB09_CUSTOM03;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    u32 param = 0;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            param = pActParam->getParam0();
        }
    }
    mpHuman->setDDOMotion(param, true, 0, 3.0f, 0.0f, 1.0f);
}

void cJob09Custom03Stop::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    this->cHumanCustomBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cJob09Custom03Stop::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom03Stop::MyDTI::newInstance() const {
    return new (16u) cJob09Custom03Stop;
}

const MtDTI& cJob09Custom04::getDTI() const {
    return cJob09Custom04::DTI;
}

void cJob09Custom04::init() {
    this->cHumanCustomBase::init();
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1139u, true, 0u, 10.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    this->cAction::mRno0 = 0;
}

void cJob09Custom04::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    this->cHumanCustomBase::move();
    if (this->cAction::mRno0 == 0) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 0) {
            createShl();
            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cJob09Custom04::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

void cJob09Custom04::createShl() {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->mpJob09 == nullptr) {
        return;
    }
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mShotGroup = 10;
    info.mShotIndex = mSkillLv - 1;
    MtVector3 pos(0.0f, 100.0f, 150.0f);
    MtMatrix mat;
    mat.setRotateY(mpHuman->getAngle().y);
    pos = pos.transformCoord(mat);
    info.mPos = pos + mpHuman->getWorldPos();
    info.mDirection = mpHuman->mQuat.getDirection();
    info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(cpShlShotCtrl::SHL_NET_STS_POS | cpShlShotCtrl::SHL_NET_STS_DIR));
    uShlBase* pShl = mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
    if (mpHuman->mpJob09 != nullptr) {
        mpHuman->mpJob09->flgOnCurrentCreateCSShl();
        mpHuman->mpJob09->addShl(pShl, cpJob09::J09ST_CS_04);
    }
}

MtObject* cJob09Custom04::MyDTI::newInstance() const {
    return new (16u) cJob09Custom04;
}

const MtDTI& cJob09Custom05::getDTI() const {
    return cJob09Custom05::DTI;
}

void cJob09Custom05::init() {
    this->cHumanCustomBase::init();
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1144u, true, 0u, 10.0f, 0.0f, 1.0f);
    this->cAction::mRno0 = 0;
}

void cJob09Custom05::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanCustomBase::move();
}

void cJob09Custom05::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom05::MyDTI::newInstance() const {
    return new (16u) cJob09Custom05;
}

const MtDTI& cJob09Custom05Finish::getDTI() const {
    return cJob09Custom05Finish::DTI;
}

void cJob09Custom05Finish::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4109u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1145u, true, 0u, 10.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    this->cAction::mRno0 = 0;
}

void cJob09Custom05Finish::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanCustomBase::move();
    if (this->cAction::mRno0 == 0) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 0) {
            createShl();
            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cJob09Custom05Finish::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

void cJob09Custom05Finish::createShl() {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->mpJob09 == nullptr) {
        return;
    }
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mShotGroup = 11;
    nDDOGame::ELEMENT_TYPE type = mpHuman->mpJob09->getElementType();
    switch (type) {
    case nDDOGame::ELEMENT_TYPE_FIRE:
        info.mShotIndex = 0;
        break;
    case nDDOGame::ELEMENT_TYPE_ICE:
        info.mShotIndex = 1;
        break;
    case nDDOGame::ELEMENT_TYPE_THUNDER:
        info.mShotIndex = 2;
        break;
    case nDDOGame::ELEMENT_TYPE_HOLY:
        info.mShotIndex = 3;
        break;
    case nDDOGame::ELEMENT_TYPE_DARK:
        info.mShotIndex = 4;
        break;
    default:
        info.mShotIndex = 0;
        break;
    }
    MtVector3 pos(0.0f, 100.0f, 100.0f);
    MtMatrix mat;
    mat.setRotateY(mpHuman->getAngle().y);
    pos = pos.transformCoord(mat);
    info.mPos = pos + mpHuman->getWorldPos();
    info.mDirection = mpHuman->mQuat.getDirection();
    info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(cpShlShotCtrl::SHL_NET_STS_POS | cpShlShotCtrl::SHL_NET_STS_DIR));
    uShlBase* pShl = mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
    if (pShl != nullptr) {
        f32 extend_time = mpHuman->getJobAdjustParam(18);
        u32 add_lv = 0;
        if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
            add_lv = mSkillLv - 2;
        } else if (mSkillLv > nHuman::HM_SKILL_LV_NONE) {
            add_lv = mSkillLv - 1;
        }
        pShl->addExtendDieTime(extend_time * add_lv);
        mpHuman->mpJob09->addShl(pShl, cpJob09::J09ST_CS_05);
    }
    mpHuman->mpJob09->flgOnCurrentCreateCSShl();
}

MtObject* cJob09Custom05Finish::MyDTI::newInstance() const {
    return new (16u) cJob09Custom05Finish;
}

const MtDTI& cJob09Custom06::getDTI() const {
    return cJob09Custom06::DTI;
}

void cJob09Custom06::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4111u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1119u, true, 0u, 5.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    mShlUniqId = 0;
    mSlaveCreatedShl = false;
}

void cJob09Custom06::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanCustomBase::move();
    if (this->cAction::mRno0 != 2) {
        if (this->cAction::mRno0 == 1) {
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 0) {
                createShl();
                mSlaveCreatedShl = true;
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            } else {
                if (isActionMotionEnd(MOT_BASE)) {
                    requestShlSe();
                    if (mpHuman->isMaster()) {
                        if (mpModel->getInputPtr()->mMoveInfo.type != 0) {
                            setEndAction(4113u);
                        } else {
                            setEndAction(4112u);
                        }
                        endAction();
                    }
                }
            }
        } else {
            if (this->cAction::mRno0 == 0) {
                if (isActionMotionEnd(MOT_BASE)) {
                    mpHuman->setDDOMotion(MOT_BASE, 1149u, true, 0u, 5.0f, 0.0f, 1.0f);
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                }
            }
        }
    } else {
        if (isActionMotionEnd(MOT_BASE)) {
            requestShlSe();
            if (mpHuman->isMaster()) {
                if (mpModel->getInputPtr()->mMoveInfo.type != 0) {
                    setEndAction(4113u);
                } else {
                    setEndAction(4112u);
                }
                endAction();
            }
        }
    }
}

void cJob09Custom06::final() {
    this->cHumanActBase::final();
    resetCstmResource();
    if (mpHuman->isMaster()) {
        return;
    }
    if (mSlaveCreatedShl) {
        return;
    }
    if ((mpActMgr->mRequestActNo & 0xFFFFFFFEu) != 4112) {
        return;
    }
    createShl();
}

void cJob09Custom06::createShl() {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->mpJob09 == nullptr) {
        return;
    }
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mShotGroup = 12;
    info.mShotIndex = 0;
    info.mPos = mpHuman->getWorldPos();
    info.mDirection = mpHuman->mQuat.getDirection();
    info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(cpShlShotCtrl::SHL_NET_STS_POS | cpShlShotCtrl::SHL_NET_STS_DIR));
    uShlBase* pShl = mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
    if (pShl != nullptr) {
        f32 extend_time = mpHuman->getJobAdjustParam(30);
        u32 add_lv = 0;
        if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
            add_lv = mSkillLv - 2;
        } else if (mSkillLv > nHuman::HM_SKILL_LV_NONE) {
            add_lv = mSkillLv - 1;
        }
        pShl->addExtendDieTime(extend_time * add_lv);
        mpHuman->mpJob09->addShl(pShl, cpJob09::J09ST_CS_06_LAND);
        mShlUniqId = pShl->getUnitParam();
        mpHuman->mpJob09->flgOnCurrentCreateCSShl();
    }
}

__attribute__((weak)) void cJob09Custom06::requestShlSe() {
    DDON_STUB("cJob09Custom06::requestShlSe")
    /* stub */
}

__attribute__((weak)) MtObject* cJob09Custom06::MyDTI::newInstance() const {
    DDON_STUB("cJob09Custom06::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cJob09Custom06Air::getDTI() const {
    return cJob09Custom06Air::DTI;
}

void cJob09Custom06Air::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4111u);
    setCstmResource(mCustomSkillID);
    if (mpHuman->getMotionNo(0u) != 1151) {
        f32 start_frame = mpHuman->getJobAdjustParam(28u);
        mpHuman->setDDOMotion(MOT_BASE, 1151u, true, 1u, 0.0f, start_frame, 1.0f);
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
        setLandAction(0xFFFFFFFFu);
        setEndAction(25u);
    } else {
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
        setLandAction(0xFFFFFFFFu);
        setEndAction(25u);
    }
    mShlUniqId = 0;
}

void cJob09Custom06Air::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    this->cHumanCustomBase::move();
    if (this->cAction::mRno0 == 1) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 1) {
            mJumpParamCtrl.initialize(mpHuman, 1u, 19u, false);
            requestShlSe();
            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
        }
        if (isActionMotionEnd(MOT_BASE)) {
            endActionNoSend();
        }
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    } else {
        if (this->cAction::mRno0 == 0) {
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 0) {
                createShl();
                const f32 t0 = MtVector3::Zero.x;
                mpHuman->mAcceleration.x = t0;
                const f32 t1 = MtVector3::Zero.y;
                mpHuman->mAcceleration.y = t1;
                const f32 t2 = MtVector3::Zero.z;
                mpHuman->mAcceleration.z = t2;
                mpHuman->mAcceleration.pad_ = 0.0f;
                mpHuman->mVelocity.x = t0;
                mpHuman->mVelocity.y = t1;
                mpHuman->mVelocity.z = t2;
                mpHuman->mVelocity.pad_ = 0.0f;
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                if (isActionMotionEnd(MOT_BASE)) {
                    endActionNoSend();
                }
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            } else {
                if (isActionMotionEnd(MOT_BASE)) {
                    endActionNoSend();
                }
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            }
        } else {
            setLandAction(14u);
            if (isActionMotionEnd(MOT_BASE)) {
                endActionNoSend();
            }
            mJumpParamCtrl.updateParam(mpHuman);
            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        }
    }
}

void cJob09Custom06Air::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

void cJob09Custom06Air::createShl() {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->mpJob09 == nullptr) {
        return;
    }
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mShotGroup = 12;
    info.mShotIndex = 1;
    info.mPos = mpHuman->getWorldPos();
    info.mDirection = mpHuman->getFinalQuat().getDirection();
    info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(cpShlShotCtrl::SHL_NET_STS_POS | cpShlShotCtrl::SHL_NET_STS_DIR));
    uShlBase* pShl = mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
    if (pShl != nullptr) {
        f32 extend_time = mpHuman->getJobAdjustParam(30);
        u32 add_lv = 0;
        if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
            add_lv = mSkillLv - 2;
        } else if (mSkillLv > nHuman::HM_SKILL_LV_NONE) {
            add_lv = mSkillLv - 1;
        }
        pShl->addExtendDieTime(extend_time * add_lv);
        mpHuman->mpJob09->addShl(pShl, cpJob09::J09ST_CS_06_AIR);
        mShlUniqId = pShl->getUnitParam();
        mpHuman->mpJob09->flgOnCurrentCreateCSShl();
    }
}

__attribute__((weak)) void cJob09Custom06Air::requestShlSe() {
    DDON_STUB("cJob09Custom06Air::requestShlSe")
    /* stub */
}

MtObject* cJob09Custom06Air::MyDTI::newInstance() const {
    return new (16u) cJob09Custom06Air;
}

const MtDTI& cJob09Custom06AirPre::getDTI() const {
    return cJob09Custom06AirPre::DTI;
}

void cJob09Custom06AirPre::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4111u);
    nHuman::CUSTOM_SKILL_ENUM t2 = mCustomSkillID;
    setCstmResource(t2);
    uHuman* t3 = mpHuman;
    float t4 = 10.0f;
    float t5 = 1.0f;
    t3->setDDOMotion(MOT_BASE, 1151u, true, 1u, t4, 0.0f, t5);
    uHuman* t7 = mpHuman;
    mJumpParamCtrl.initializeY(t7, 1u, 17u);
    uHuman* t9 = mpHuman;
    cpSequenceCtrl* t10 = t9->getSequenceCtrlPtr();
    t10->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
    uHuman* t12 = mpHuman;
    cpJob09* t13 = t12->mpJob09;
    t13->addAirCS06();
    t12->countupJob09FrightBoardAir();
    setLandAction(0xFFFFFFFFu);
}

void cJob09Custom06AirPre::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    this->cHumanCustomBase::move();
    if (this->cAction::mRno1 == 0) {
        u32 count = mpHuman->getSequenceCtrlPtr()->getSequenceCount(1);
        if (count != 0) {
            mJumpParamCtrl.initializeY(mpHuman, 1u, 18u);
            this->cAction::mRno1 = static_cast<unsigned char>(this->cAction::mRno1 + 1);
            f32 t0 = mpHuman->getMotionFrame(0u);
            if (t0 >= mpHuman->getJobAdjustParam(28u)) {
                mpHuman->getActionRequestPtr()->mEndAction = 4115;
                endActionNoSend();
            }
            mJumpParamCtrl.updateParam(mpHuman);
            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        } else {
            f32 t0 = mpHuman->getMotionFrame(0u);
            if (t0 >= mpHuman->getJobAdjustParam(28u)) {
                mpHuman->getActionRequestPtr()->mEndAction = 4115;
                endActionNoSend();
            }
            mJumpParamCtrl.updateParam(mpHuman);
            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        }
    } else {
        f32 t0 = mpHuman->getMotionFrame(0u);
        if (t0 >= mpHuman->getJobAdjustParam(28u)) {
            mpHuman->getActionRequestPtr()->mEndAction = 4115;
            endActionNoSend();
        }
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    }
}

void cJob09Custom06AirPre::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom06AirPre::MyDTI::newInstance() const {
    return new (16u) cJob09Custom06AirPre;
}

const MtDTI& cJob09Custom06Jump::getDTI() const {
    return cJob09Custom06Jump::DTI;
}

__attribute__((weak)) void cJob09Custom06Jump::init() {
    DDON_STUB("cJob09Custom06Jump::init")
    /* stub */
}

__attribute__((weak)) void cJob09Custom06Jump::move() {
    DDON_STUB("cJob09Custom06Jump::move")
    /* stub */
}

void cJob09Custom06Jump::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom06Jump::MyDTI::newInstance() const {
    return new (16u) cJob09Custom06Jump;
}

const MtDTI& cJob09Custom07::getDTI() const {
    return cJob09Custom07::DTI;
}

void cJob09Custom07::init() {
    this->cHumanCustomBase::init();
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1120u, true, 0u, 5.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    this->cAction::mRno0 = 0;
}

void cJob09Custom07::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanCustomBase::move();
    if (this->cAction::mRno0 != 2) {
        if (this->cAction::mRno0 == 1) {
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 0) {
                createShl();
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
            if (isActionMotionEnd(MOT_BASE)) {
                endActionNoSend();
            }
        } else {
            if (this->cAction::mRno0 == 0) {
                if (isActionMotionEnd(MOT_BASE)) {
                    mpHuman->setDDOMotion(MOT_BASE, 1154u, true, 0u, 5.0f, 0.0f, 1.0f);
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                }
            }
        }
    } else {
        if (isActionMotionEnd(MOT_BASE)) {
            endActionNoSend();
        }
    }
}

void cJob09Custom07::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

void cJob09Custom07::createShl() {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->mpJob09 == nullptr) {
        return;
    }
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mShotGroup = 13;
    nHuman::HM_SKILL_LV lv = mpHuman->getCustomSkillLv(nHuman::CUSTOM_SKILL_ID_07);
    info.mShotIndex = 0;
    if (lv >= nHuman::HM_SKILL_LV_06) {
        info.mShotIndex = 1;
    }
    MtVector3 pos(0.0f, 100.0f, 200.0f);
    MtMatrix mat;
    mat.setRotateY(mpHuman->getAngle().y);
    pos = pos.transformCoord(mat);
    info.mPos = pos + mpHuman->getWorldPos();
    info.mDirection = mpHuman->mQuat.getDirection();
    info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(cpShlShotCtrl::SHL_NET_STS_POS | cpShlShotCtrl::SHL_NET_STS_DIR));
    uShlBase* pShl = mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
    if (pShl != nullptr && mpHuman->mpJob09 != nullptr) {
        mpHuman->mpJob09->addShl(pShl, cpJob09::J09ST_CS_07);
        mpHuman->mpJob09->flgOnCurrentCreateCSShl();
    }
}

MtObject* cJob09Custom07::MyDTI::newInstance() const {
    return new (16u) cJob09Custom07;
}

const MtDTI& cJob09Custom08::getDTI() const {
    return cJob09Custom08::DTI;
}

__attribute__((weak)) void cJob09Custom08::init() {
    DDON_STUB("cJob09Custom08::init")
    /* stub */
}

void cJob09Custom08::move() {
    if (mFlgAir) {
        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    } else {
        mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    }
    this->cHumanCustomBase::move();
    if (!mFlgAir) {
        return;
    }
    mpHuman->mIsFallSpeedLimitEnable = false;
    if (this->cAction::mRno0 == 0) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 0) {
            mJumpParamCtrl.initializeG(mpHuman, 1u, 22u);
            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
        }
    }
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cJob09Custom08::final() {
    if ((mpHuman->getActMgrPtr()->mRequestActNo - 4117u) > 2u) {
        mpHuman->mpJob09->endGoldBody();
    }
    this->cHumanActBase::final();
    resetCstmResource();
}

__attribute__((weak)) MtObject* cJob09Custom08::MyDTI::newInstance() const {
    DDON_STUB("cJob09Custom08::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cJob09Custom08Finish::getDTI() const {
    return cJob09Custom08Finish::DTI;
}

void cJob09Custom08Finish::init() {
    // Approximate from the ELF
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4117u);
    setCstmResource(mCustomSkillID);
    mFlgAir = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            const u32 t0 = pActParam->mParam0;
            mFlgAir = t0 == 1;
            if (t0 == 1) {
                mpHuman->setDDOMotion(MOT_BASE, 1162u, true, 0u, 10.0f, 0.0f, 1.0f);
                mJumpParamCtrl.initializeY(mpHuman, 1u, 23u);
            } else {
                mpHuman->setDDOMotion(MOT_BASE, 1160u, true, 0u, 10.0f, 0.0f, 1.0f);
            }
        } else {
            if (mFlgAir) {
                mpHuman->setDDOMotion(MOT_BASE, 1162u, true, 0u, 10.0f, 0.0f, 1.0f);
                mJumpParamCtrl.initializeY(mpHuman, 1u, 23u);
            } else {
                mpHuman->setDDOMotion(MOT_BASE, 1160u, true, 0u, 10.0f, 0.0f, 1.0f);
            }
        }
    } else {
        mpHuman->setDDOMotion(MOT_BASE, 1160u, true, 0u, 10.0f, 0.0f, 1.0f);
    }
}

void cJob09Custom08Finish::move() {
    if (mFlgAir) {
        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    } else {
        mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    }
    this->cHumanCustomBase::move();
    if (mFlgAir) {
        mpHuman->mIsLandActJudge = true;
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cJob09Custom08Finish::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

__attribute__((weak)) MtObject* cJob09Custom08Finish::MyDTI::newInstance() const {
    DDON_STUB("cJob09Custom08Finish::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cJob09Custom09Base<cHumanCustomBase>::getDTI() const {
    return cJob09Custom09Base<cHumanCustomBase>::DTI;
}

void cJob09Custom09Base<cHumanCustomBase>::final() {
    // Approximate from the ELF
    this->::cHumanActBase::final();
    ::nHumanActUtility::resetCstmResource(this->::cHumanActBase::mpHuman);
    if ((this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr()->::cpActionManager::getRequestActionNo() - 4123u) <= 6u) {
        if (((69u >> ((this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr()->::cpActionManager::getRequestActionNo() - 4123u) & 31u)) & 1u) == 0) {
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::finishStickInEffect(true, this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(2));
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::clearBurstShl();
        }
    } else {
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::finishStickInEffect(true, this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(2));
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::clearBurstShl();
    }
}

void cJob09Custom09Base<cHumanCustomBase>::progEnd() {
    if (!this->::cHumanActBase::mpHuman->::uDDOModel::isMaster()) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    if (!this->::cAction::isActionMotionEnd(static_cast<MOT_TYPE>(0))) {
        if (this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::getSequenceCount(0) != 0) {
            bool t0 = this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::isExistShlBurst();
            if (this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(2)) {
                this->::cAction::setEndAction(static_cast<u32>(static_cast<unsigned long>(t0) | 4128));
            } else {
                if (this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(0)) {
                    this->::cAction::setEndAction(static_cast<u32>(static_cast<unsigned long>(t0) | 4124));
                } else {
                    this->::cAction::setEndAction(4125u);
                }
            }
            this->::cAction::endAction();
        }
    } else {
        bool t0 = this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::isExistShlBurst();
        if (this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(2)) {
            this->::cAction::setEndAction(static_cast<u32>(static_cast<unsigned long>(t0) | 4128));
        } else {
            if (this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(0)) {
                this->::cAction::setEndAction(static_cast<u32>(static_cast<unsigned long>(t0) | 4124));
            } else {
                this->::cAction::setEndAction(4125u);
            }
        }
        this->::cAction::endAction();
    }
}

const MtDTI& cJob09Custom09Base<cJob09AttackLClimbBase>::getDTI() const {
    return cJob09Custom09Base<cJob09AttackLClimbBase>::DTI;
}

void cJob09Custom09Base<cJob09AttackLClimbBase>::final() {
    // Approximate from the ELF
    this->::cHumanActEnemyClimbBase::final();
    if (this->::cHumanActBase::mpHuman != nullptr) {
        this->::cHumanActBase::mpHuman->::uDDOModel::setPivotActive(false);
        ::nHumanActUtility::resetCstmResource(this->::cHumanActBase::mpHuman);
    } else {
        ::nHumanActUtility::resetCstmResource(static_cast<uHuman*>(nullptr));
    }
    if ((this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr()->::cpActionManager::getRequestActionNo() - 4123u) <= 6u) {
        if (((69u >> ((this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr()->::cpActionManager::getRequestActionNo() - 4123u) & 31u)) & 1u) == 0) {
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::finishStickInEffect(true, this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(2));
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::clearBurstShl();
        }
    } else {
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::finishStickInEffect(true, this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(2));
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::clearBurstShl();
    }
}

void cJob09Custom09Base<cJob09AttackLClimbBase>::progEnd() {
    if (!this->::cHumanActBase::mpHuman->::uDDOModel::isMaster()) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    if (!this->::cAction::isActionMotionEnd(static_cast<MOT_TYPE>(0))) {
        if (this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::getSequenceCount(0) != 0) {
            bool t0 = this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::isExistShlBurst();
            if (this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(2)) {
                this->::cAction::setEndAction(static_cast<u32>(static_cast<unsigned long>(t0) | 4128));
            } else {
                if (this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(0)) {
                    this->::cAction::setEndAction(static_cast<u32>(static_cast<unsigned long>(t0) | 4124));
                } else {
                    this->::cAction::setEndAction(4125u);
                }
            }
            this->::cAction::endAction();
        }
    } else {
        bool t0 = this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::isExistShlBurst();
        if (this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(2)) {
            this->::cAction::setEndAction(static_cast<u32>(static_cast<unsigned long>(t0) | 4128));
        } else {
            if (this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(0)) {
                this->::cAction::setEndAction(static_cast<u32>(static_cast<unsigned long>(t0) | 4124));
            } else {
                this->::cAction::setEndAction(4125u);
            }
        }
        this->::cAction::endAction();
    }
}

MtObject* cJob09Custom09Base<cJob09AttackLClimbBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09Custom09Base<cJob09AttackLClimbBase>;
}

const MtDTI& cJob09Custom09FinishBase<cHumanCustomBase>::getDTI() const {
    return cJob09Custom09FinishBase<cHumanCustomBase>::DTI;
}

void cJob09Custom09FinishBase<cHumanCustomBase>::final() {
    this->::cHumanActBase::final();
    ::nHumanActUtility::resetCstmResource(this->::cHumanActBase::mpHuman);
    if (!this->mFlgAlchemyRelease) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr()->::cpActionManager::getRequestActionNo() == 4126) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr()->::cpActionManager::getRequestActionNo() != 4130) {
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::finishStickInEffect(true, this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(2));
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::clearBurstShl();
    }
}

const MtDTI& cJob09Custom09FinishBase<cJob09AttackLClimbBase>::getDTI() const {
    return cJob09Custom09FinishBase<cJob09AttackLClimbBase>::DTI;
}

void cJob09Custom09FinishBase<cJob09AttackLClimbBase>::final() {
    this->::cHumanActEnemyClimbBase::final();
    if (this->::cHumanActBase::mpHuman != nullptr) {
        this->::cHumanActBase::mpHuman->::uDDOModel::setPivotActive(false);
        ::nHumanActUtility::resetCstmResource(this->::cHumanActBase::mpHuman);
    } else {
        ::nHumanActUtility::resetCstmResource(static_cast<uHuman*>(nullptr));
    }
    if (!this->mFlgAlchemyRelease) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr()->::cpActionManager::getRequestActionNo() == 4126) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr()->::cpActionManager::getRequestActionNo() != 4130) {
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::finishStickInEffect(true, this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(2));
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::clearBurstShl();
    }
}

MtObject* cJob09Custom09FinishBase<cJob09AttackLClimbBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09Custom09FinishBase<cJob09AttackLClimbBase>;
}

const MtDTI& cJob09Custom09ReleaseBase<cHumanCustomBase>::getDTI() const {
    return cJob09Custom09ReleaseBase<cHumanCustomBase>::DTI;
}

void cJob09Custom09ReleaseBase<cHumanCustomBase>::init() {
    // Approximate from the ELF
    this->::cHumanCustomBase::init();
    this->::cHumanActBase::getCustomSkillIDAndLevelFromActNo(4122u);
    ::nHumanActUtility::setCstmResource(this->::cHumanActBase::mCustomSkillID, this->::cHumanActBase::mpHuman);
    if (this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr() != nullptr) {
        const cActParam* pActParam = this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr()->::cpActionManager::getActParam();
        if (pActParam != nullptr) {
            u32 motNo = pActParam->::cActParam::getParam0();
            u32 state_param = pActParam->::cActParam::getParam2();
            f32 t0 = pActParam->::cActParam::getFParam0();
            if (state_param == 1) {
                this->mActionState = static_cast<cpJob09::SP_ALCHEMY_STAT>(2);
            } else {
                if (state_param == 0) {
                    this->mActionState = static_cast<cpJob09::SP_ALCHEMY_STAT>(0);
                }
            }
            if (motNo != this->::cHumanActBase::mpHuman->::uDDOModel::getMotionNo(0u)) {
                this->::cHumanActBase::mpHuman->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), motNo, true, 0u, -1.0f, t0, 1.0f);
                uHuman* t1 = this->::cHumanActBase::mpHuman;
                if (t1->mpJob09 != nullptr) {
                    if (!t1->::uDDOModel::isMaster()) {
                        u32 medal_id = ::cContextInterface::getActFreeWork(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8104)), reinterpret_cast<const cContextCharacter*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8112)));
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 468) = medal_id;
                    }
                }
            } else {
                uHuman* t1 = this->::cHumanActBase::mpHuman;
                if (t1->mpJob09 != nullptr) {
                    if (!t1->::uDDOModel::isMaster()) {
                        u32 medal_id = ::cContextInterface::getActFreeWork(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8104)), reinterpret_cast<const cContextCharacter*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8112)));
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 468) = medal_id;
                    }
                }
            }
        } else {
            this->mActionState = static_cast<cpJob09::SP_ALCHEMY_STAT>(0);
            if (this->::cHumanActBase::mpHuman->::uDDOModel::getMotionNo(0u) != 1181) {
                this->::cHumanActBase::mpHuman->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), 1181u, true, 0u, -1.0f, 0.0f, 1.0f);
                uHuman* t1 = this->::cHumanActBase::mpHuman;
                if (t1->mpJob09 != nullptr) {
                    if (!t1->::uDDOModel::isMaster()) {
                        u32 medal_id = ::cContextInterface::getActFreeWork(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8104)), reinterpret_cast<const cContextCharacter*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8112)));
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 468) = medal_id;
                    }
                }
            } else {
                uHuman* t1 = this->::cHumanActBase::mpHuman;
                if (t1->mpJob09 != nullptr) {
                    if (!t1->::uDDOModel::isMaster()) {
                        u32 medal_id = ::cContextInterface::getActFreeWork(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8104)), reinterpret_cast<const cContextCharacter*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8112)));
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 468) = medal_id;
                    }
                }
            }
        }
    } else {
        this->mActionState = static_cast<cpJob09::SP_ALCHEMY_STAT>(0);
        if (this->::cHumanActBase::mpHuman->::uDDOModel::getMotionNo(0u) != 1181) {
            this->::cHumanActBase::mpHuman->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), 1181u, true, 0u, -1.0f, 0.0f, 1.0f);
            uHuman* t1 = this->::cHumanActBase::mpHuman;
            if (t1->mpJob09 != nullptr) {
                if (!t1->::uDDOModel::isMaster()) {
                    u32 medal_id = ::cContextInterface::getActFreeWork(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8104)), reinterpret_cast<const cContextCharacter*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8112)));
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 468) = medal_id;
                }
            }
        } else {
            uHuman* t1 = this->::cHumanActBase::mpHuman;
            if (t1->mpJob09 != nullptr) {
                if (!t1->::uDDOModel::isMaster()) {
                    u32 medal_id = ::cContextInterface::getActFreeWork(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8104)), reinterpret_cast<const cContextCharacter*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8112)));
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 468) = medal_id;
                }
            }
        }
    }
}

void cJob09Custom09ReleaseBase<cHumanCustomBase>::final() {
    this->::cHumanActBase::final();
    ::nHumanActUtility::resetCstmResource(this->::cHumanActBase::mpHuman);
    this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::finishStickInEffect(false, this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(2));
    this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::clearBurstShl();
}

const MtDTI& cJob09Custom09ReleaseBase<cJob09AttackLClimbBase>::getDTI() const {
    return cJob09Custom09ReleaseBase<cJob09AttackLClimbBase>::DTI;
}

void cJob09Custom09ReleaseBase<cJob09AttackLClimbBase>::init() {
    // Approximate from the ELF
    this->::cHumanActEnemyClimbBase::init();
    this->::cHumanActEnemyClimbBase::setInterpolatePos4AtkAct(*this->::cHumanActBase::mpHuman, 20.0f);
    this->::cHumanActBase::getCustomSkillIDAndLevelFromActNo(4122u);
    ::nHumanActUtility::setCstmResource(this->::cHumanActBase::mCustomSkillID, this->::cHumanActBase::mpHuman);
    if (this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr() != nullptr) {
        const cActParam* pActParam = this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr()->::cpActionManager::getActParam();
        if (pActParam != nullptr) {
            u32 motNo = pActParam->::cActParam::getParam0();
            u32 state_param = pActParam->::cActParam::getParam2();
            f32 t0 = pActParam->::cActParam::getFParam0();
            if (state_param == 1) {
                this->mActionState = static_cast<cpJob09::SP_ALCHEMY_STAT>(2);
            } else {
                if (state_param == 0) {
                    this->mActionState = static_cast<cpJob09::SP_ALCHEMY_STAT>(0);
                }
            }
            if (motNo != this->::cHumanActBase::mpHuman->::uDDOModel::getMotionNo(0u)) {
                this->::cHumanActBase::mpHuman->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), motNo, true, 0u, -1.0f, t0, 1.0f);
                uHuman* t1 = this->::cHumanActBase::mpHuman;
                if (t1->mpJob09 != nullptr) {
                    if (!t1->::uDDOModel::isMaster()) {
                        u32 medal_id = ::cContextInterface::getActFreeWork(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8104)), reinterpret_cast<const cContextCharacter*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8112)));
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 468) = medal_id;
                    }
                }
            } else {
                uHuman* t1 = this->::cHumanActBase::mpHuman;
                if (t1->mpJob09 != nullptr) {
                    if (!t1->::uDDOModel::isMaster()) {
                        u32 medal_id = ::cContextInterface::getActFreeWork(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8104)), reinterpret_cast<const cContextCharacter*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8112)));
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 468) = medal_id;
                    }
                }
            }
        } else {
            this->mActionState = static_cast<cpJob09::SP_ALCHEMY_STAT>(0);
            if (this->::cHumanActBase::mpHuman->::uDDOModel::getMotionNo(0u) != 1181) {
                this->::cHumanActBase::mpHuman->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), 1181u, true, 0u, -1.0f, 0.0f, 1.0f);
                uHuman* t1 = this->::cHumanActBase::mpHuman;
                if (t1->mpJob09 != nullptr) {
                    if (!t1->::uDDOModel::isMaster()) {
                        u32 medal_id = ::cContextInterface::getActFreeWork(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8104)), reinterpret_cast<const cContextCharacter*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8112)));
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 468) = medal_id;
                    }
                }
            } else {
                uHuman* t1 = this->::cHumanActBase::mpHuman;
                if (t1->mpJob09 != nullptr) {
                    if (!t1->::uDDOModel::isMaster()) {
                        u32 medal_id = ::cContextInterface::getActFreeWork(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8104)), reinterpret_cast<const cContextCharacter*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8112)));
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 468) = medal_id;
                    }
                }
            }
        }
    } else {
        this->mActionState = static_cast<cpJob09::SP_ALCHEMY_STAT>(0);
        if (this->::cHumanActBase::mpHuman->::uDDOModel::getMotionNo(0u) != 1181) {
            this->::cHumanActBase::mpHuman->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), 1181u, true, 0u, -1.0f, 0.0f, 1.0f);
            uHuman* t1 = this->::cHumanActBase::mpHuman;
            if (t1->mpJob09 != nullptr) {
                if (!t1->::uDDOModel::isMaster()) {
                    u32 medal_id = ::cContextInterface::getActFreeWork(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8104)), reinterpret_cast<const cContextCharacter*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8112)));
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 468) = medal_id;
                }
            }
        } else {
            uHuman* t1 = this->::cHumanActBase::mpHuman;
            if (t1->mpJob09 != nullptr) {
                if (!t1->::uDDOModel::isMaster()) {
                    u32 medal_id = ::cContextInterface::getActFreeWork(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8104)), reinterpret_cast<const cContextCharacter*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8112)));
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 468) = medal_id;
                }
            }
        }
    }
}

void cJob09Custom09ReleaseBase<cJob09AttackLClimbBase>::final() {
    this->::cHumanActEnemyClimbBase::final();
    if (this->::cHumanActBase::mpHuman != nullptr) {
        this->::cHumanActBase::mpHuman->::uDDOModel::setPivotActive(false);
        ::nHumanActUtility::resetCstmResource(this->::cHumanActBase::mpHuman);
    } else {
        ::nHumanActUtility::resetCstmResource(static_cast<uHuman*>(nullptr));
    }
    this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::finishStickInEffect(false, this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(2));
    this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::clearBurstShl();
}

MtObject* cJob09Custom09ReleaseBase<cJob09AttackLClimbBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09Custom09ReleaseBase<cJob09AttackLClimbBase>;
}

const MtDTI& cJob09Custom10AirStart::getDTI() const {
    return cJob09Custom10AirStart::DTI;
}

void cJob09Custom10AirStart::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4131u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1171u, true, 1u, -1.0f, 0.0f, 1.0f);
    mJumpParamCtrl.initializeY(mpHuman, 1u, 25u);
    setLandAction(0xFFFFFFFFu);
    f32 t0 = mpHuman->getJobAdjustParam(62u);
    nHumanActUtility::setInvincibleTime(*mpHuman, t0, true);
    this->cAction::mRno = 0;
}

void cJob09Custom10AirStart::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    uHuman* t0 = mpHuman;
    t0->mObjStatus = t0->mObjStatus | 0x40000000ul;
    if (this->cAction::mRno == 0) {
        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
        if ((t0->getSequenceCtrlPtr()->getSequenceTrg(1u, MOT_BASE) & 0x10000u) == 0) {
            if (isActionMotionEnd(MOT_BASE)) {
                setEndAction(4134u);
                endActionNoSend();
            }
        } else {
            setEndAction(4134u);
            endActionNoSend();
        }
    }
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cJob09Custom10AirStart::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom10AirStart::MyDTI::newInstance() const {
    return new (16u) cJob09Custom10AirStart;
}

const MtDTI& cJob09Custom10ComAction::getDTI() const {
    return cJob09Custom10ComAction::DTI;
}

void cJob09Custom10ComAction::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4131u);
    setCstmResource(mCustomSkillID);
    if (mpHuman->getMotionNo(0u) != 1171) {
        mpHuman->setDDOMotion(MOT_BASE, 1171u, true, 1u, -1.0f, 0.0f, 1.0f);
    }
    mIsAirAction = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            mIsAirAction = pActParam->mParam0 == 1;
        }
        setLandAction(0xFFFFFFFFu);
    } else {
        setLandAction(0xFFFFFFFFu);
    }
    mpHuman->mpJob09->mCountCS10 = mpHuman->mpJob09->mCountCS10 + 1u;
    this->cAction::mRno = 0;
}

void cJob09Custom10ComAction::move() {
    cHumanCustomBase::move();
    mpModel->mObjStatus |= 2;
    mpHuman->mObjStatus |= 0x40000000;
    bool update_jump_param = false;
    switch (mRno) {
    case 0:
        if (mpHuman->getSequenceCtrlPtr()->getSequenceTrg(nHuman::SEQ_PAGE_SEQ_CNT, MOT_BASE) & (1 << nHuman::SEQ_SEQ_CNT1)) {
            createShl();
            mJumpParamCtrl.initialize(mpHuman, nHuman::JPTB_BANK_JOB, nHuman::JPRM_JOB09_FRIGHT_BOARD_LAND3, false);
            setLandAction(nHuman::ACT_JOB09_CUSTOM10_COM_LAND);
            mRno = 2;
        }
        update_jump_param = true;
        break;
    case 2:
        update_jump_param = true;
        break;
    }
    if (update_jump_param) {
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    }
}

void cJob09Custom10ComAction::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

void cJob09Custom10ComAction::createShl() {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->mpJob09 == nullptr) {
        return;
    }
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mShotGroup = 16;
    nHuman::HM_SKILL_LV lv = mpHuman->getCustomSkillLv(nHuman::CUSTOM_SKILL_ID_10);
    info.mShotIndex = 0;
    if (lv >= nHuman::HM_SKILL_LV_06) {
        info.mShotIndex = 1;
    }
    MtVector3 pos(0.0f, 80.0f, 80.0f);
    MtMatrix mat;
    mat.setRotateY(mpHuman->getAngle().y);
    pos = pos.transformCoord(mat);
    info.mPos = pos + mpHuman->getWorldPos();
    info.mDirection = mpHuman->mQuat.getDirection();
    info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(cpShlShotCtrl::SHL_NET_STS_POS | cpShlShotCtrl::SHL_NET_STS_DIR));
    uShlBase* pShl = mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
    if (pShl != nullptr && mpHuman->mpJob09 != nullptr) {
        mpHuman->mpJob09->addShl(pShl, cpJob09::J09ST_CS_10);
        mpHuman->mpJob09->flgOnCurrentCreateCSShl();
    }
}

MtObject* cJob09Custom10ComAction::MyDTI::newInstance() const {
    return new (16u) cJob09Custom10ComAction;
}

const MtDTI& cJob09Custom10ComLand::getDTI() const {
    return cJob09Custom10ComLand::DTI;
}

void cJob09Custom10ComLand::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4131u);
    nHuman::CUSTOM_SKILL_ENUM t2 = mCustomSkillID;
    setCstmResource(t2);
    uHuman* t3 = mpHuman;
    t3->mVelocity = MtVector3::Zero;
    const f32 t7 = MtVector3::Zero.x;
    t3->mAcceleration.x = t7;
    const f32 t8 = MtVector3::Zero.y;
    t3->mAcceleration.y = t8;
    const f32 t9 = MtVector3::Zero.z;
    t3->mAcceleration.z = t9;
    t3->mAcceleration.pad_ = 0.0f;
    float t10 = -1.0f;
    float t11 = 1.0f;
    t3->setDDOMotion(MOT_BASE, 1173u, true, 0u, t10, 0.0f, t11);
}

void cJob09Custom10ComLand::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cJob09Custom10ComLand::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom10ComLand::MyDTI::newInstance() const {
    return new (16u) cJob09Custom10ComLand;
}

const MtDTI& cJob09Custom10LandStart::getDTI() const {
    return cJob09Custom10LandStart::DTI;
}

void cJob09Custom10LandStart::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4131u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1169u, true, 0u, -1.0f, 0.0f, 1.0f);
    this->cAction::mRno = 0;
}

void cJob09Custom10LandStart::move() {
    this->cHumanCustomBase::move();
    if (this->cAction::mRno != 0) {
        if (this->cAction::mRno != 1) {
            if (this->cAction::mRno == 2) {
                mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                mpHuman->mObjStatus = mpHuman->mObjStatus | 0x40000000ul;
                if ((mpHuman->getSequenceCtrlPtr()->getSequenceTrg(1u, MOT_BASE) & 0x10000u) == 0) {
                    if (isActionMotionEnd(MOT_BASE)) {
                        setEndAction(4133u);
                        endActionNoSend();
                    }
                } else {
                    setEndAction(4133u);
                    endActionNoSend();
                }
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            }
        } else {
            mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
            if (isActionMotionEnd(MOT_BASE)) {
                mpHuman->setDDOMotion(MOT_BASE, 1171u, true, 1u, 0.0f, 0.0f, 1.0f);
                f32 invincibleTime = mpHuman->getJobAdjustParam(62u);
                nHumanActUtility::setInvincibleTime(*mpHuman, invincibleTime, true);
                this->cAction::mRno = 2;
                mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                mpHuman->mObjStatus = mpHuman->mObjStatus | 0x40000000ul;
                if ((mpHuman->getSequenceCtrlPtr()->getSequenceTrg(1u, MOT_BASE) & 0x10000u) == 0) {
                    if (isActionMotionEnd(MOT_BASE)) {
                        setEndAction(4133u);
                        endActionNoSend();
                    }
                } else {
                    setEndAction(4133u);
                    endActionNoSend();
                }
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            } else {
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            }
        }
    } else {
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->setDDOMotion(MOT_BASE, 1170u, true, 1u, 0.0f, 0.0f, 1.0f);
            mJumpParamCtrl.initialize(mpHuman, 1u, 24u, true);
            setLandAction(0xFFFFFFFFu);
            this->cAction::mRno = 1;
            mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
            if (isActionMotionEnd(MOT_BASE)) {
                mpHuman->setDDOMotion(MOT_BASE, 1171u, true, 1u, 0.0f, 0.0f, 1.0f);
                f32 invincibleTime = mpHuman->getJobAdjustParam(62u);
                nHumanActUtility::setInvincibleTime(*mpHuman, invincibleTime, true);
                this->cAction::mRno = 2;
                mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                mpHuman->mObjStatus = mpHuman->mObjStatus | 0x40000000ul;
                if ((mpHuman->getSequenceCtrlPtr()->getSequenceTrg(1u, MOT_BASE) & 0x10000u) == 0) {
                    if (isActionMotionEnd(MOT_BASE)) {
                        setEndAction(4133u);
                        endActionNoSend();
                    }
                } else {
                    setEndAction(4133u);
                    endActionNoSend();
                }
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            } else {
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            }
        } else {
            mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
        }
    }
}

void cJob09Custom10LandStart::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom10LandStart::MyDTI::newInstance() const {
    return new (16u) cJob09Custom10LandStart;
}

const MtDTI& cJob09DelayAttack::getDTI() const {
    return cJob09DelayAttack::DTI;
}

void cJob09DelayAttack::init() {
    this->cHumanActBase::init();
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            u32 param = pActParam->getParam0();
            mIndex = pActParam->getParam1();
            mpModel->setDDOMotion(MOT_BASE, param, true, 0u, -1.0f, 0.0f, 1.0f);
            mIsHoming = false;
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 0u, true, 0u, -1.0f, 0.0f, 1.0f);
            mIsHoming = false;
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
        }
    } else {
        mpModel->setDDOMotion(MOT_BASE, 0u, true, 0u, -1.0f, 0.0f, 1.0f);
        mIsHoming = false;
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
    }
    mAttackIndex = 0;
}

void cJob09DelayAttack::move() {
    // Approximate from the ELF
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    this->cHumanActBase::move();
    s32 t0 = mAttackIndex;
    if (t0 != mpHuman->getSequenceCtrlPtr()->getSequenceCount(1)) {
        createShl();
    }
    if (mpHuman->isMaster()) {
        if (mIndex == 2) {
            if (this->cAction::mRno0 == 0) {
                if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 0) {
                    cpRotateCtrl* t2 = mpHuman->mpRotateCtrl;
                    MtVector3 frame56(mpHuman->getAngle());
                    t2->setFinalAngleY(frame56.y, -1.0f);
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                    if (isActionMotionEnd(MOT_BASE)) {
                        endActionNoSend();
                    }
                } else {
                    if (mIsHoming) {
                        f32 t3 = mpHuman->getJobAdjustParam(19u);
                        f32 angle = nHumanActUtility::getAttackAngleY(*mpHuman, -1.0f);
                        mpHuman->mpRotateCtrl->setFinalAngleY(angle, 0.017453294f * t3);
                        if (isActionMotionEnd(MOT_BASE)) {
                            endActionNoSend();
                        }
                    } else {
                        if (!mpHuman->mpRotateCtrl->mIsBusy) {
                            mIsHoming = true;
                        }
                        if (isActionMotionEnd(MOT_BASE)) {
                            endActionNoSend();
                        }
                    }
                }
            } else {
                if (isActionMotionEnd(MOT_BASE)) {
                    endActionNoSend();
                }
            }
        } else {
            if (isActionMotionEnd(MOT_BASE)) {
                endActionNoSend();
            }
        }
    } else {
        if (isActionMotionEnd(MOT_BASE)) {
            endActionNoSend();
        }
    }
}

void cJob09DelayAttack::final() {
    this->cHumanActBase::final();
}

__attribute__((weak)) void cJob09DelayAttack::createShl() {
    DDON_STUB("cJob09DelayAttack::createShl")
    /* stub */
}

MtObject* cJob09DelayAttack::MyDTI::newInstance() const {
    return new (16u) cJob09DelayAttack;
}

const MtDTI& cJob09ReleaseAlchemy::getDTI() const {
    return cJob09ReleaseAlchemy::DTI;
}

__attribute__((weak)) void cJob09ReleaseAlchemy::preInit() {
    DDON_STUB("cJob09ReleaseAlchemy::preInit")
    /* stub */
}

void cJob09ReleaseAlchemy::init() {
    // Approximate from the ELF
    this->cHumanActBase::init();
    mFlgAir = false;
    if (mpHuman->getActMgrPtr() == nullptr) {
        u32 motNo = mpHuman->getMotionNo(0u);
        mpHuman->setMotionSpeed(0u, 1.0f);
        if (mFlgAir) {
            if (motNo == 1116) {
                uHuman* t0 = mpHuman;
                if (t0->mpJob09 == nullptr) {
                    if (mFlgAir) {
                        setLandAction(0xFFFFFFFFu);
                    }
                    mpHuman->mpJob09->setContextCS03ValueMax(false);
                } else {
                    if (t0->isMaster()) {
                        if (mFlgAir) {
                            setLandAction(0xFFFFFFFFu);
                        }
                        mpHuman->mpJob09->setContextCS03ValueMax(false);
                    } else {
                        u32 medal_id = cContextInterface::getActFreeWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
                        mpHuman->mpJob09->mAlchemyReleaseMedalId = medal_id;
                        if (mFlgAir) {
                            setLandAction(0xFFFFFFFFu);
                        }
                        mpHuman->mpJob09->setContextCS03ValueMax(false);
                    }
                }
            } else {
                mpHuman->setDDOMotion(MOT_BASE, 1116u, true, 0u, -1.0f, 15.0f, 1.0f);
                uHuman* t0 = mpHuman;
                if (t0->mpJob09 == nullptr) {
                    if (mFlgAir) {
                        setLandAction(0xFFFFFFFFu);
                    }
                    mpHuman->mpJob09->setContextCS03ValueMax(false);
                } else {
                    if (t0->isMaster()) {
                        if (mFlgAir) {
                            setLandAction(0xFFFFFFFFu);
                        }
                        mpHuman->mpJob09->setContextCS03ValueMax(false);
                    } else {
                        u32 medal_id = cContextInterface::getActFreeWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
                        mpHuman->mpJob09->mAlchemyReleaseMedalId = medal_id;
                        if (mFlgAir) {
                            setLandAction(0xFFFFFFFFu);
                        }
                        mpHuman->mpJob09->setContextCS03ValueMax(false);
                    }
                }
            }
        } else {
            if (motNo == 1115) {
                uHuman* t0 = mpHuman;
                if (t0->mpJob09 == nullptr) {
                    if (mFlgAir) {
                        setLandAction(0xFFFFFFFFu);
                    }
                    mpHuman->mpJob09->setContextCS03ValueMax(false);
                } else {
                    if (t0->isMaster()) {
                        if (mFlgAir) {
                            setLandAction(0xFFFFFFFFu);
                        }
                        mpHuman->mpJob09->setContextCS03ValueMax(false);
                    } else {
                        u32 medal_id = cContextInterface::getActFreeWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
                        mpHuman->mpJob09->mAlchemyReleaseMedalId = medal_id;
                        if (mFlgAir) {
                            setLandAction(0xFFFFFFFFu);
                        }
                        mpHuman->mpJob09->setContextCS03ValueMax(false);
                    }
                }
            } else {
                mpHuman->setDDOMotion(MOT_BASE, 1115u, true, 0u, -1.0f, 15.0f, 1.0f);
                uHuman* t0 = mpHuman;
                if (t0->mpJob09 == nullptr) {
                    if (mFlgAir) {
                        setLandAction(0xFFFFFFFFu);
                    }
                    mpHuman->mpJob09->setContextCS03ValueMax(false);
                } else {
                    if (t0->isMaster()) {
                        if (mFlgAir) {
                            setLandAction(0xFFFFFFFFu);
                        }
                        mpHuman->mpJob09->setContextCS03ValueMax(false);
                    } else {
                        u32 medal_id = cContextInterface::getActFreeWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
                        mpHuman->mpJob09->mAlchemyReleaseMedalId = medal_id;
                        if (mFlgAir) {
                            setLandAction(0xFFFFFFFFu);
                        }
                        mpHuman->mpJob09->setContextCS03ValueMax(false);
                    }
                }
            }
        }
    } else {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam == nullptr) {
            u32 motNo = mpHuman->getMotionNo(0u);
            mpHuman->setMotionSpeed(0u, 1.0f);
            if (mFlgAir) {
                if (motNo == 1116) {
                    uHuman* t0 = mpHuman;
                    if (t0->mpJob09 == nullptr) {
                        if (mFlgAir) {
                            setLandAction(0xFFFFFFFFu);
                        }
                        mpHuman->mpJob09->setContextCS03ValueMax(false);
                    } else {
                        if (t0->isMaster()) {
                            if (mFlgAir) {
                                setLandAction(0xFFFFFFFFu);
                            }
                            mpHuman->mpJob09->setContextCS03ValueMax(false);
                        } else {
                            u32 medal_id = cContextInterface::getActFreeWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
                            mpHuman->mpJob09->mAlchemyReleaseMedalId = medal_id;
                            if (mFlgAir) {
                                setLandAction(0xFFFFFFFFu);
                            }
                            mpHuman->mpJob09->setContextCS03ValueMax(false);
                        }
                    }
                } else {
                    mpHuman->setDDOMotion(MOT_BASE, 1116u, true, 0u, -1.0f, 15.0f, 1.0f);
                    uHuman* t0 = mpHuman;
                    if (t0->mpJob09 == nullptr) {
                        if (mFlgAir) {
                            setLandAction(0xFFFFFFFFu);
                        }
                        mpHuman->mpJob09->setContextCS03ValueMax(false);
                    } else {
                        if (t0->isMaster()) {
                            if (mFlgAir) {
                                setLandAction(0xFFFFFFFFu);
                            }
                            mpHuman->mpJob09->setContextCS03ValueMax(false);
                        } else {
                            u32 medal_id = cContextInterface::getActFreeWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
                            mpHuman->mpJob09->mAlchemyReleaseMedalId = medal_id;
                            if (mFlgAir) {
                                setLandAction(0xFFFFFFFFu);
                            }
                            mpHuman->mpJob09->setContextCS03ValueMax(false);
                        }
                    }
                }
            } else {
                if (motNo == 1115) {
                    uHuman* t0 = mpHuman;
                    if (t0->mpJob09 == nullptr) {
                        if (mFlgAir) {
                            setLandAction(0xFFFFFFFFu);
                        }
                        mpHuman->mpJob09->setContextCS03ValueMax(false);
                    } else {
                        if (t0->isMaster()) {
                            if (mFlgAir) {
                                setLandAction(0xFFFFFFFFu);
                            }
                            mpHuman->mpJob09->setContextCS03ValueMax(false);
                        } else {
                            u32 medal_id = cContextInterface::getActFreeWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
                            mpHuman->mpJob09->mAlchemyReleaseMedalId = medal_id;
                            if (mFlgAir) {
                                setLandAction(0xFFFFFFFFu);
                            }
                            mpHuman->mpJob09->setContextCS03ValueMax(false);
                        }
                    }
                } else {
                    mpHuman->setDDOMotion(MOT_BASE, 1115u, true, 0u, -1.0f, 15.0f, 1.0f);
                    uHuman* t0 = mpHuman;
                    if (t0->mpJob09 == nullptr) {
                        if (mFlgAir) {
                            setLandAction(0xFFFFFFFFu);
                        }
                        mpHuman->mpJob09->setContextCS03ValueMax(false);
                    } else {
                        if (t0->isMaster()) {
                            if (mFlgAir) {
                                setLandAction(0xFFFFFFFFu);
                            }
                            mpHuman->mpJob09->setContextCS03ValueMax(false);
                        } else {
                            u32 medal_id = cContextInterface::getActFreeWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
                            mpHuman->mpJob09->mAlchemyReleaseMedalId = medal_id;
                            if (mFlgAir) {
                                setLandAction(0xFFFFFFFFu);
                            }
                            mpHuman->mpJob09->setContextCS03ValueMax(false);
                        }
                    }
                }
            }
        } else {
            mFlgAir = pActParam->mParam1 == 1;
            u32 motNo = mpHuman->getMotionNo(0u);
            mpHuman->setMotionSpeed(0u, 1.0f);
            if (mFlgAir) {
                if (motNo == 1116) {
                    uHuman* t0 = mpHuman;
                    if (t0->mpJob09 == nullptr) {
                        if (mFlgAir) {
                            setLandAction(0xFFFFFFFFu);
                        }
                        mpHuman->mpJob09->setContextCS03ValueMax(false);
                    } else {
                        if (t0->isMaster()) {
                            if (mFlgAir) {
                                setLandAction(0xFFFFFFFFu);
                            }
                            mpHuman->mpJob09->setContextCS03ValueMax(false);
                        } else {
                            u32 medal_id = cContextInterface::getActFreeWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
                            mpHuman->mpJob09->mAlchemyReleaseMedalId = medal_id;
                            if (mFlgAir) {
                                setLandAction(0xFFFFFFFFu);
                            }
                            mpHuman->mpJob09->setContextCS03ValueMax(false);
                        }
                    }
                } else {
                    mpHuman->setDDOMotion(MOT_BASE, 1116u, true, 0u, -1.0f, 15.0f, 1.0f);
                    uHuman* t0 = mpHuman;
                    if (t0->mpJob09 == nullptr) {
                        if (mFlgAir) {
                            setLandAction(0xFFFFFFFFu);
                        }
                        mpHuman->mpJob09->setContextCS03ValueMax(false);
                    } else {
                        if (t0->isMaster()) {
                            if (mFlgAir) {
                                setLandAction(0xFFFFFFFFu);
                            }
                            mpHuman->mpJob09->setContextCS03ValueMax(false);
                        } else {
                            u32 medal_id = cContextInterface::getActFreeWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
                            mpHuman->mpJob09->mAlchemyReleaseMedalId = medal_id;
                            if (mFlgAir) {
                                setLandAction(0xFFFFFFFFu);
                            }
                            mpHuman->mpJob09->setContextCS03ValueMax(false);
                        }
                    }
                }
            } else {
                if (motNo == 1115) {
                    uHuman* t0 = mpHuman;
                    if (t0->mpJob09 == nullptr) {
                        if (mFlgAir) {
                            setLandAction(0xFFFFFFFFu);
                        }
                        mpHuman->mpJob09->setContextCS03ValueMax(false);
                    } else {
                        if (t0->isMaster()) {
                            if (mFlgAir) {
                                setLandAction(0xFFFFFFFFu);
                            }
                            mpHuman->mpJob09->setContextCS03ValueMax(false);
                        } else {
                            u32 medal_id = cContextInterface::getActFreeWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
                            mpHuman->mpJob09->mAlchemyReleaseMedalId = medal_id;
                            if (mFlgAir) {
                                setLandAction(0xFFFFFFFFu);
                            }
                            mpHuman->mpJob09->setContextCS03ValueMax(false);
                        }
                    }
                } else {
                    mpHuman->setDDOMotion(MOT_BASE, 1115u, true, 0u, -1.0f, 15.0f, 1.0f);
                    uHuman* t0 = mpHuman;
                    if (t0->mpJob09 == nullptr) {
                        if (mFlgAir) {
                            setLandAction(0xFFFFFFFFu);
                        }
                        mpHuman->mpJob09->setContextCS03ValueMax(false);
                    } else {
                        if (t0->isMaster()) {
                            if (mFlgAir) {
                                setLandAction(0xFFFFFFFFu);
                            }
                            mpHuman->mpJob09->setContextCS03ValueMax(false);
                        } else {
                            u32 medal_id = cContextInterface::getActFreeWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
                            mpHuman->mpJob09->mAlchemyReleaseMedalId = medal_id;
                            if (mFlgAir) {
                                setLandAction(0xFFFFFFFFu);
                            }
                            mpHuman->mpJob09->setContextCS03ValueMax(false);
                        }
                    }
                }
            }
        }
    }
}

void cJob09ReleaseAlchemy::move() {
    if (mFlgAir) {
        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    } else {
        mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    }
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    this->cHumanActBase::move();
    if (mFlgAir) {
        if (this->cAction::mRno1 == 0) {
            if (nHumanActUtility::cheakSequence(*mpHuman, 18u, 1u, MOT_BASE)) {
                mJumpParamCtrl.initializeY(mpHuman, 1u, 15u);
                this->cAction::mRno1 = static_cast<unsigned char>(this->cAction::mRno1 + 1);
            }
        }
        if (0.0f > mpHuman->mVelocity.y) {
            mpHuman->mIsLandActJudge = true;
        }
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

MtObject* cJob09ReleaseAlchemy::MyDTI::newInstance() const {
    return new (16u) cJob09ReleaseAlchemy;
}

const MtDTI& cJob09ReleaseAlchemyPre::getDTI() const {
    return cJob09ReleaseAlchemyPre::DTI;
}

__attribute__((weak)) void cJob09ReleaseAlchemyPre::init() {
    DDON_STUB("cJob09ReleaseAlchemyPre::init")
    /* stub */
}

void cJob09ReleaseAlchemyPre::move() {
    if (mFlgAir) {
        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    } else {
        mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    }
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    this->cHumanActBase::move();
    if (mFlgAir) {
        if (this->cAction::mRno1 == 0) {
            if (nHumanActUtility::cheakSequence(*mpHuman, 18u, 1u, MOT_BASE)) {
                mJumpParamCtrl.initializeY(mpHuman, 1u, 15u);
                this->cAction::mRno1 = static_cast<unsigned char>(this->cAction::mRno1 + 1);
            }
        }
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    }
    if (!mpHuman->isMaster()) {
        return;
    }
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
        if (mFlgAir) {
            mpHuman->getActionRequestPtr()->mRequestActionReq = 8198;
        } else {
            mpHuman->getActionRequestPtr()->mRequestActionReq = 8196;
        }
        endAction();
    }
}

MtObject* cJob09ReleaseAlchemyPre::MyDTI::newInstance() const {
    return new (16u) cJob09ReleaseAlchemyPre;
}

const MtDTI& cJob09SecondJump::getDTI() const {
    return cJob09SecondJump::DTI;
}

void cJob09SecondJump::init() {
    this->cHumanActBase::init();
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->setDDOMotion(MOT_BASE, 788u, true, 0u, 5.0f, 0.0f, 1.0f);
    mpHuman->getActionRequestPtr()->mEndAction = 25;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    setLandAction(0xFFFFFFFFu);
    mpHuman->mVelocity.x = MtVector3::Zero.x;
    mpHuman->mVelocity.y = MtVector3::Zero.y;
    mpHuman->mVelocity.z = MtVector3::Zero.z;
    mpHuman->mVelocity.pad_ = 0.0f;
    mpHuman->mAcceleration.x = MtVector3::Zero.x;
    mpHuman->mAcceleration.y = MtVector3::Zero.y;
    mpHuman->mAcceleration.z = MtVector3::Zero.z;
    mpHuman->mAcceleration.pad_ = 0.0f;
    if (mpHuman->mpJob09 == nullptr) {
        return;
    }
    mpHuman->mpJob09->mCountSecondJump = mpHuman->mpJob09->mCountSecondJump + 1u;
}

__attribute__((weak)) void cJob09SecondJump::move() {
    DDON_STUB("cJob09SecondJump::move")
    /* stub */
}

void cJob09SecondJump::final() {
    this->cHumanActBase::final();
}

MtObject* cJob09SecondJump::MyDTI::newInstance() const {
    return new (16u) cJob09SecondJump;
}

inline cJob09AttackS::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09AttackS::MyDTI cJob09AttackS::DTI("cJob09AttackS", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob09DelayAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09DelayAttack::MyDTI cJob09DelayAttack::DTI("cJob09DelayAttack", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob09ReleaseAlchemyPre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09ReleaseAlchemyPre::MyDTI cJob09ReleaseAlchemyPre::DTI("cJob09ReleaseAlchemyPre", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob09ReleaseAlchemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09ReleaseAlchemy::MyDTI cJob09ReleaseAlchemy::DTI("cJob09ReleaseAlchemy", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob09AvoidAlchemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09AvoidAlchemy::MyDTI cJob09AvoidAlchemy::DTI("cJob09AvoidAlchemy", &::cHumanActBase::DTI, 112ul, 0u, 0u);

inline cJob09AttackLClimbBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09AttackLClimbBase::MyDTI cJob09AttackLClimbBase::DTI("cJob09AttackLClimbBase", &::cHumanActEnemyClimbBase::DTI, 192ul, 0u, 0u);

inline cJob09AirAttackS::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09AirAttackS::MyDTI cJob09AirAttackS::DTI("cJob09AirAttackS", &::cHumanActBase::DTI, 88ul, 0u, 0u);

inline cJob09SecondJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09SecondJump::MyDTI cJob09SecondJump::DTI("cJob09SecondJump", &::cHumanActBase::DTI, 88ul, 0u, 0u);

inline cJob09Custom01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom01::MyDTI cJob09Custom01::DTI("cJob09Custom01", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob09Custom01Attack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom01Attack::MyDTI cJob09Custom01Attack::DTI("cJob09Custom01Attack", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob09Custom02::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom02::MyDTI cJob09Custom02::DTI("cJob09Custom02", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob09Custom02AirStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom02AirStart::MyDTI cJob09Custom02AirStart::DTI("cJob09Custom02AirStart", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob09Custom02Finish::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom02Finish::MyDTI cJob09Custom02Finish::DTI("cJob09Custom02Finish", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob09Custom03::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom03::MyDTI cJob09Custom03::DTI("cJob09Custom03", &::cHumanCustomBase::DTI, 112ul, 0u, 0u);

inline cJob09Custom03Attack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom03Attack::MyDTI cJob09Custom03Attack::DTI("cJob09Custom03Attack", &::cHumanCustomBase::DTI, 112ul, 0u, 0u);

inline cJob09Custom03Stop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom03Stop::MyDTI cJob09Custom03Stop::DTI("cJob09Custom03Stop", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob09Custom04::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom04::MyDTI cJob09Custom04::DTI("cJob09Custom04", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob09Custom05::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom05::MyDTI cJob09Custom05::DTI("cJob09Custom05", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob09Custom05Finish::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom05Finish::MyDTI cJob09Custom05Finish::DTI("cJob09Custom05Finish", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob09Custom06::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom06::MyDTI cJob09Custom06::DTI("cJob09Custom06", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob09Custom06Jump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom06Jump::MyDTI cJob09Custom06Jump::DTI("cJob09Custom06Jump", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob09Custom06AirPre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom06AirPre::MyDTI cJob09Custom06AirPre::DTI("cJob09Custom06AirPre", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob09Custom06Air::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom06Air::MyDTI cJob09Custom06Air::DTI("cJob09Custom06Air", &::cHumanCustomBase::DTI, 88ul, 0u, 0u);

inline cJob09Custom07::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom07::MyDTI cJob09Custom07::DTI("cJob09Custom07", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob09Custom08::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom08::MyDTI cJob09Custom08::DTI("cJob09Custom08", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob09Custom08Finish::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom08Finish::MyDTI cJob09Custom08Finish::DTI("cJob09Custom08Finish", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob09Custom10LandStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom10LandStart::MyDTI cJob09Custom10LandStart::DTI("cJob09Custom10LandStart", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob09Custom10AirStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom10AirStart::MyDTI cJob09Custom10AirStart::DTI("cJob09Custom10AirStart", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob09Custom10ComAction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom10ComAction::MyDTI cJob09Custom10ComAction::DTI("cJob09Custom10ComAction", &::cHumanCustomBase::DTI, 88ul, 0u, 0u);

inline cJob09Custom10ComLand::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom10ComLand::MyDTI cJob09Custom10ComLand::DTI("cJob09Custom10ComLand", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

