// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "cHmMagicChantAction.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "cActList.h"
#include "cAction.h"
#include "cCameraGameTps.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cEfcHandle.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "cHumanActId.h"
#include "cHumanAction.h"
#include "cJumpParamCtrl.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpChantCommand.h"
#include "cpChargeCtrl.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpInput.h"
#include "cpJob04.h"
#include "cpJob06.h"
#include "cpLockOn.h"
#include "cpLockOnTargetManager.h"
#include "cpObjCollision.h"
#include "cpRotateCtrl.h"
#include "cpScrCollision.h"
#include "cpSequenceCtrl.h"
#include "cpShlShotCtrl.h"
#include "cpSlave.h"
#include "ctl_storageArray.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanBow.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "rMagicChantParam.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "sLockOnManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sMouse.h"
#include "sMouseExt.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "sSetManager.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCamera.h"
#include "uCameraBase.h"
#include "uCameraGame.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cHmFreeMagic::getDTI() const {
    return cHmFreeMagic::DTI;
}

__attribute__((weak)) void cHmFreeMagic::init() {
    DDON_STUB("cHmFreeMagic::init")
    /* stub */
}

__attribute__((weak)) void cHmFreeMagic::move() {
    DDON_STUB("cHmFreeMagic::move")
    /* stub */
}

__attribute__((weak)) void cHmFreeMagic::final() {
    DDON_STUB("cHmFreeMagic::final")
    /* stub */
}

__attribute__((weak)) void cHmFreeMagic::magicCameraSelect() {
    DDON_STUB("cHmFreeMagic::magicCameraSelect")
    /* stub */
}

bool cHmFreeMagic::magicMoveCheck() {
    if (mpModel->isMaster()) {
        if (mpHuman->getInputPtr()->mMoveInfo.type == 0) {
            return false;
        }
        MtVector3 cameraDir;
        MtVector3 moveDir;
        MtVector3 curDir;
        if (mpModel->isPlayer()) {
            uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
            if (pCamera == nullptr) {
                return false;
            }
            cameraDir = pCamera->getWorldTargetPos() - pCamera->getWorldPos();
            if (cameraDir.length() <= 0.001f) {
                cameraDir = mpModel->getWorldMatrix(-1).m[2];
            }
        } else if (mpModel->isPawn()) {
            cameraDir = mpModel->getTargetPos() - mpModel->mPos;
            if (cameraDir.length() <= 0.001f) {
                cameraDir = mpModel->getWorldMatrix(-1).m[2];
            }
        }
        moveDir = mpHuman->getInputPtr()->mMoveInfo.dir;
        curDir = mpModel->getFinalQuat().getDirection();
        f32 moveAngle = nDDOMath::calcAngLimit(nDDOMath::calcAngleSign(curDir, moveDir, MtVector3::AxisY));
        if (moveAngle > -0.785398185f && moveAngle < 0.785398185f) {
            mBotMot = mWalkF_BotMot;
        } else if (moveAngle < -2.3561945f || moveAngle > 2.3561945f) {
            mBotMot = mWalkB_BotMot;
        } else if (moveAngle > 0.785398185f && moveAngle < 2.3561945f) {
            mBotMot = mWalkL_BotMot;
        } else {
            mBotMot = mWalkR_BotMot;
        }
        MtVector3 vel = nDDOMath::calcVelocityXZ(mMoveSpd, mpHuman->getInputPtr()->mMoveInfo.angle);
        mpHuman->setVelocity(vel);
    } else {
        MtVector3 targetPos = mpHuman->getContextInterface().getNetPos();
        f32 lengthSq = (targetPos - mpModel->mPos).lengthSq();
        if (mIsMove) {
            if (lengthSq < 400.0f) {
                mIsMove = false;
            }
        } else {
            if (lengthSq >= 10000.0f) {
                mIsMove = true;
            }
        }
        if (mIsMove) {
            MtVector3 moveDir = (targetPos - mpModel->mPos).normalize();
            MtVector3 curDir = mpModel->getFinalQuat().getDirection();
            f32 moveAngle = nDDOMath::calcAngLimit(nDDOMath::calcAngleSign(curDir, moveDir, MtVector3::AxisY));
            if (moveAngle > -0.785398185f && moveAngle < 0.785398185f) {
                mBotMot = mWalkF_BotMot;
            } else if (moveAngle < -2.3561945f || moveAngle > 2.3561945f) {
                mBotMot = mWalkB_BotMot;
            } else if (moveAngle > 0.785398185f && moveAngle < 2.3561945f) {
                mBotMot = mWalkL_BotMot;
            } else {
                mBotMot = mWalkR_BotMot;
            }
            MtVector3 vel = moveDir * mMoveSpd;
            mpModel->mVelocity = vel;
        } else {
            mpModel->mVelocity = MtVector3::Zero;
            return false;
        }
    }
    return true;
}

bool cHmFreeMagic::magicTurnCheck() {
    uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
    f32 angle;
    if (mpHuman->isMyPlayer()) {
        if (mpHuman->getInputPtr()->mMoveInfo.lvRX <= 0.3f && mpHuman->getInputPtr()->mMoveInfo.lvRX >= -0.3f) {
            angle = mOldAngle;
        } else {
            angle = pCamera->getAngleY();
        }
    } else {
        angle = mpHuman->getContextInterface().getNetDir();
    }
    f32 dif = nDDOMath::getRadianDifference(mOldAngle, angle);
    if (mOldAngle != angle) {
        mTurnType = MGC_TURN_RIGHT;
        if (dif < 0.0f) {
            mTurnType = MGC_TURN_LEFT;
        }
        mOldAngle = angle;
        return true;
    }
    return false;
}

__attribute__((weak)) void cHmFreeMagic::checkTopAct() {
    DDON_STUB("cHmFreeMagic::checkTopAct")
    /* stub */
}

__attribute__((weak)) void cHmFreeMagic::moveTopAct() {
    DDON_STUB("cHmFreeMagic::moveTopAct")
    /* stub */
}

__attribute__((weak)) void cHmFreeMagic::selectTarget() {
    DDON_STUB("cHmFreeMagic::selectTarget")
    /* stub */
}

__attribute__((weak)) void cHmFreeMagic::setShl() {
    DDON_STUB("cHmFreeMagic::setShl")
    /* stub */
}

void cHmFreeMagic::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mAimPos.x = offset.x + mAimPos.x;
    mAimPos.y = offset.y + mAimPos.y;
    mAimPos.z = offset.z + mAimPos.z;
    mIsLockonPos.x = offset.x + mIsLockonPos.x;
    mIsLockonPos.y = offset.y + mIsLockonPos.y;
    mIsLockonPos.z = offset.z + mIsLockonPos.z;
}

void cHmFreeMagic::initTop_Wait() {
    mpHuman->setDDOMotion(MOT_BLEND1, mWaitTopMot, false, 1u, 15.0f, 15.0f, 1.0f);
}

__attribute__((weak)) void cHmFreeMagic::initTop_PreShot() {
    DDON_STUB("cHmFreeMagic::initTop_PreShot")
    /* stub */
}

void cHmFreeMagic::initTop_Shot() {
    mpHuman->setDDOMotion(MOT_BLEND1, mShotTopMot, false, 1u, 15.0f, 0.0f, 1.0f);
    mShlSetRoutine = SHL_SET_NOW;
    mShlSetFrame = 100.0f;
    mShlSetNum = 0;
}

void cHmFreeMagic::moveTop_Wait() {
}

void cHmFreeMagic::moveTop_PreShot() {
    uDDOModel* t0 = mpModel;
    mShotTimer = t0->getDeltaTime() + mShotTimer;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->mIsPlayer) {
        return;
    }
    static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
}

void cHmFreeMagic::moveTop_Shot() {
    uDDOModel* t0 = mpModel;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->mIsPlayer) {
        return;
    }
    static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
}

__attribute__((weak)) void cHmFreeMagic::finalTop_Wait() {
    DDON_STUB("cHmFreeMagic::finalTop_Wait")
    /* stub */
}

void cHmFreeMagic::finalTop_PreShot() {
}

bool cHmFreeMagic::checkTop_Wait() {
    return (mTopActNo == TOP_MAGIC_ACT_SHOT) && ((mpHuman->mMotion[1].mSequence[1] & 512u) != 0);
}

bool cHmFreeMagic::checkTop_Shot() {
    return (mpMagChanPar != nullptr) && ((mTopActNo == TOP_MAGIC_ACT_PRE_SHOT) && (nHumanActUtility::cheakSequence(*mpHuman, 9u, 1u, MOT_BASE) || (mShotTimer >= mpMagChanPar->mShlBornFrame)));
}

bool cHmFreeMagic::checkTop_PreShot() {
    return false;
}

MtObject* cHmFreeMagic::MyDTI::newInstance() const {
    return new (16u) cHmFreeMagic;
}

const MtDTI& cHmMagicChant<cHumanActBase>::getDTI() const {
    return cHmMagicChant<cHumanActBase>::DTI;
}

void cHmMagicChant<cHumanActBase>::init() {
    this->::cHumanActBase::init();
    this->mpMagChanPar = nullptr;
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman) + 13376)) == 0) {
        return;
    }
    if (static_cast<unsigned int>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman) + 13376)) + 40)) - 4) <= 2) {
        if (this->::cHumanActBase::mpHuman->::uHuman::getMagicChantParam() != nullptr) {
            if ((this->mpMagChanPar = this->::cHumanActBase::mpHuman->::uHuman::getMagicChantParam()->getData(this->::cHumanActBase::mpParam->::cActParam::getUParam0())) != nullptr) {
                this->mIsUseLockon = true;
                this->mIsRightLastDownStickR = false;
                this->mIsUseTrackingCamera = false;
                this->mIsLockonTargetNow = false;
                this->mIsLockonTargetOld = false;
                this->mIsChangeLockMode = false;
                this->mIsChangedLockOn = false;
                if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 160)) > -1) {
                    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 152) = 0;
                }
                this->mIsLockonPos.x = ::MtVector3::Zero.x;
                this->mIsLockonPos.y = ::MtVector3::Zero.y;
                this->mIsLockonPos.z = ::MtVector3::Zero.z;
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 140) = 0;
                this->mLastLockDistance = 0.0f;
                this->mIsDeletePoint = false;
                this->mprEpvCmn = this->::cHumanActBase::mpHuman->::uDDOModel::mpEffectProvider->::cpEffectProvider::getResource(static_cast<cpEffectProvider::EPV_TYPE>(1));
                this->mprEpvSkill = this->mprEpvCmn;
                if (this->mpEfcHandleSkill != nullptr) {
                    static_cast<sEffectExt*>(::sEffect::getInstance())->::sEffectExt::endEffect(this->mpEfcHandleSkill, 2u);
                    this->mpEfcHandleSkill = nullptr;
                }
            }
        }
    }
}

void cHmMagicChant<cHumanActBase>::final() {
    this->::cHumanActBase::final();
    if (this->mpEfcHandleSkill != nullptr) {
        static_cast<sEffectExt*>(::sEffect::getInstance())->::sEffectExt::endEffect(this->mpEfcHandleSkill, 2u);
        this->mpEfcHandleSkill = nullptr;
    }
    this->mprEpvSkill = this->mprEpvCmn;
}

void cHmMagicChant<cHumanActBase>::updateEfcHandle() {
    if (this->mpEfcHandleSkill == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(::sEffect::getInstance())->::sEffectExt::isInvalidHandle(this->mpEfcHandleSkill)) {
        return;
    }
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this->mpEfcHandleSkill) + 96) = 0;
    this->mpEfcHandleSkill = nullptr;
}

void cHmMagicChant<cHumanActBase>::turnPlayerToCamera() {
    if (!this->mpHuman->isMyPlayer()) {
        return;
    }
    if (mpMagChanPar == nullptr) {
        return;
    }
    uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
    if (pCamera != nullptr) {
        MtVector3 dir = nDDOMath::normalizeOwnerXZ(pCamera->getTargetPos() - pCamera->getCameraPos(), *this->mpModel);
        f32 an = nDDOMath::calcAngle(dir, this->mpModel->getWorldMatrix(-1).m[2].normalizeFast());
        this->mpModel->mpRotateCtrl->setFinalDir(dir, 0.6981318f);
    }
}

MtVector3 cHmMagicChant<cHumanActBase>::getLockOnGroundPos() {
    sCollision::Param Param(0x7FFFFFFF, 0x3FFFFFFF, nullptr, 0, 10, nullptr, true, 1, 0, true);
    Param.setCollisionTarget(1, 0x20070101, 1, true);
    sCollision::TriangleInfo HitInfo;
    MtLineSegment sg;
    sg.p0 = sg.p1 = mIsLockonPos + MtVector3(0.0f, 250.0f, 0.0f);
    sg.p1.y -= 1000.0f;
    MtVector3 tpos(sg.p1);
    if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &HitInfo, Param)) {
        tpos = HitInfo.hit_pos;
        if (this->mpHuman->getJob() == nHuman::JOB_ID_06) {
            this->mpHuman->mpJob06->setDir(HitInfo.hit_plane.normal);
        }
    }
    return tpos;
}

void cHmMagicChant<cHumanActBase>::magicEnd() {
    if ((this->mpMagChanPar->mEndType & 1u) != 0) {
        if (!this->::cAction::isActionMotionEnd(static_cast<MOT_TYPE>(0))) {
            return;
        }
    }
    u32 v0_0 = this->mpMagChanPar->mEndType;
    if ((v0_0 & 2u) != 0) {
        if (!this->::cHumanActBase::mpHuman->::uHuman::isShotDead()) {
            return;
        }
    }
    this->::cAction::endAction();
}

MtObject* cHmMagicChant<cHumanActBase>::MyDTI::newInstance() const {
    return new (16u) ::cHmMagicChant<cHumanActBase>;
}

const MtDTI& cHmMagicChant<cHumanCustomBase>::getDTI() const {
    return cHmMagicChant<cHumanCustomBase>::DTI;
}

void cHmMagicChant<cHumanCustomBase>::init() {
    this->::cHumanCustomBase::init();
    this->mpMagChanPar = nullptr;
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman) + 13376)) == 0) {
        return;
    }
    if (static_cast<unsigned int>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman) + 13376)) + 40)) - 4) <= 2) {
        if (this->::cHumanActBase::mpHuman->::uHuman::getMagicChantParam() != nullptr) {
            if ((this->mpMagChanPar = this->::cHumanActBase::mpHuman->::uHuman::getMagicChantParam()->getData(this->::cHumanActBase::mpParam->::cActParam::getUParam0())) != nullptr) {
                this->mIsUseLockon = true;
                this->mIsRightLastDownStickR = false;
                this->mIsUseTrackingCamera = false;
                this->mIsLockonTargetNow = false;
                this->mIsLockonTargetOld = false;
                this->mIsChangeLockMode = false;
                this->mIsChangedLockOn = false;
                if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 160)) > -1) {
                    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 152) = 0;
                }
                this->mIsLockonPos.x = ::MtVector3::Zero.x;
                this->mIsLockonPos.y = ::MtVector3::Zero.y;
                this->mIsLockonPos.z = ::MtVector3::Zero.z;
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 140) = 0;
                this->mLastLockDistance = 0.0f;
                this->mIsDeletePoint = false;
                this->mprEpvCmn = this->::cHumanActBase::mpHuman->::uDDOModel::mpEffectProvider->::cpEffectProvider::getResource(static_cast<cpEffectProvider::EPV_TYPE>(1));
                this->mprEpvSkill = this->mprEpvCmn;
                if (this->mpEfcHandleSkill != nullptr) {
                    static_cast<sEffectExt*>(::sEffect::getInstance())->::sEffectExt::endEffect(this->mpEfcHandleSkill, 2u);
                    this->mpEfcHandleSkill = nullptr;
                }
            }
        }
    }
}

void cHmMagicChant<cHumanCustomBase>::final() {
    this->::cHumanActBase::final();
    if (this->mpEfcHandleSkill != nullptr) {
        static_cast<sEffectExt*>(::sEffect::getInstance())->::sEffectExt::endEffect(this->mpEfcHandleSkill, 2u);
        this->mpEfcHandleSkill = nullptr;
    }
    this->mprEpvSkill = this->mprEpvCmn;
}

void cHmMagicChant<cHumanCustomBase>::updateEfcHandle() {
    if (this->mpEfcHandleSkill == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(::sEffect::getInstance())->::sEffectExt::isInvalidHandle(this->mpEfcHandleSkill)) {
        return;
    }
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this->mpEfcHandleSkill) + 96) = 0;
    this->mpEfcHandleSkill = nullptr;
}

void cHmMagicChant<cHumanCustomBase>::turnPlayerToCamera() {
    if (!this->mpHuman->isMyPlayer()) {
        return;
    }
    if (mpMagChanPar == nullptr) {
        return;
    }
    uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
    if (pCamera != nullptr) {
        MtVector3 dir = nDDOMath::normalizeOwnerXZ(pCamera->getTargetPos() - pCamera->getCameraPos(), *this->mpModel);
        f32 an = nDDOMath::calcAngle(dir, this->mpModel->getWorldMatrix(-1).m[2].normalizeFast());
        this->mpModel->mpRotateCtrl->setFinalDir(dir, 0.6981318f);
    }
}

void cHmMagicChant<cHumanCustomBase>::LoadCustomSkillResouce(u32 actNo) {
    this->::cHumanActBase::getCustomSkillIDAndLevelFromActNo(actNo);
    this->::cHumanActBase::mpHuman->::uHuman::setCstmMotionList(this->::cHumanActBase::mCustomSkillID);
    this->::cHumanActBase::mpHuman->::uHuman::setCstmCollision(this->::cHumanActBase::mCustomSkillID);
    this->::cHumanActBase::mpHuman->::uHuman::setCstmMotionSe(this->::cHumanActBase::mCustomSkillID);
    cpEffectProvider* t0 = this->::cHumanActBase::mpHuman->::uDDOModel::mpEffectProvider;
    if ((this->mprEpvSkill = t0->::cpEffectProvider::getResource(static_cast<cpEffectProvider::EPV_TYPE>(this->::cHumanActBase::mpHuman->::uHuman::getCustomEffectEpvIndex(this->::cHumanActBase::mCustomSkillID)))) != nullptr) {
        return;
    }
    this->mprEpvSkill = this->mprEpvCmn;
}

MtVector3 cHmMagicChant<cHumanCustomBase>::getLockOnGroundPos() {
    sCollision::Param Param(0x7FFFFFFF, 0x3FFFFFFF, nullptr, 0, 10, nullptr, true, 1, 0, true);
    Param.setCollisionTarget(1, 0x20070101, 1, true);
    sCollision::TriangleInfo HitInfo;
    MtLineSegment sg;
    sg.p0 = sg.p1 = mIsLockonPos + MtVector3(0.0f, 250.0f, 0.0f);
    sg.p1.y -= 1000.0f;
    MtVector3 tpos(sg.p1);
    if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &HitInfo, Param)) {
        tpos = HitInfo.hit_pos;
        if (this->mpHuman->getJob() == nHuman::JOB_ID_06) {
            this->mpHuman->mpJob06->setDir(HitInfo.hit_plane.normal);
        }
    }
    return tpos;
}

void cHmMagicChant<cHumanCustomBase>::magicEnd() {
    if ((this->mpMagChanPar->mEndType & 1u) != 0) {
        if (!this->::cAction::isActionMotionEnd(static_cast<MOT_TYPE>(0))) {
            return;
        }
    }
    u32 v0_0 = this->mpMagChanPar->mEndType;
    if ((v0_0 & 2u) != 0) {
        if (!this->::cHumanActBase::mpHuman->::uHuman::isShotDead()) {
            return;
        }
    }
    this->::cAction::endAction();
}

MtObject* cHmMagicChant<cHumanCustomBase>::MyDTI::newInstance() const {
    return new (16u) ::cHmMagicChant<cHumanCustomBase>;
}

const MtDTI& cHmMagicChantCustomBegin::getDTI() const {
    return cHmMagicChantCustomBegin::DTI;
}

__attribute__((weak)) void cHmMagicChantCustomBegin::init() {
    DDON_STUB("cHmMagicChantCustomBegin::init")
    /* stub */
}

void cHmMagicChantCustomBegin::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 257ul;
    this->cHmMagicChant<cHumanCustomBase>::move();
    if (mpMagChanPar == nullptr) {
        return;
    }
    f32 t0 = mpModel->getDeltaTime();
    mActionTimer = mActionTimer - t0;
    mCameraTimer = t0 + mCameraTimer;
    if (0.0f > mActionTimer) {
        mActionTimer = 0.0f;
    }
    if (mpModel->isMaster()) {
        updateCamera();
    }
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
        return;
    }
    if (mpHuman->getChargeCtrlPtr()->mMaxChargeLevel == mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
        if (mpMagChanPar->mIsCanMove) {
            mpHuman->getActionRequestPtr()->mEndAction = static_cast<unsigned int>(static_cast<long>(mpParam->mParam4));
            mpHuman->getActionRequestPtr()->mEndActionReq = static_cast<unsigned int>(static_cast<long>(mpParam->mParam4));
        }
    }
    if (!mpMagChanPar->mIsChant2) {
        return;
    }
    if (0.0f >= mActionTimer) {
        mpHuman->getActionRequestPtr()->mEndAction = static_cast<unsigned int>(static_cast<long>(mpParam->mParam4));
        mpHuman->getActionRequestPtr()->mEndActionReq = static_cast<unsigned int>(static_cast<long>(mpParam->mParam4));
    }
}

void cHmMagicChantCustomBegin::final() {
    mpHuman->getLockOnTargetMgrPtr()->setActive(true);
    mpHuman->setUseLockOn(mIsUseLockon);
    if (mpLockTarget != nullptr) {
        mpHuman->setIsLockOnTarget(true);
        mpHuman->setMagicTarget(mpLockTarget);
    } else {
        mpHuman->setIsLockOnTarget(false);
    }
    cHmMagicChantCustomBase::final();
    mpHuman->resetCstmMotionList();
}

MtObject* cHmMagicChantCustomBegin::MyDTI::newInstance() const {
    return new (16u) cHmMagicChantCustomBegin;
}

const MtDTI& cHmMagicChantCustomNextChant::getDTI() const {
    return cHmMagicChantCustomNextChant::DTI;
}

__attribute__((weak)) void cHmMagicChantCustomNextChant::init() {
    DDON_STUB("cHmMagicChantCustomNextChant::init")
    /* stub */
}

void cHmMagicChantCustomNextChant::move() {
    uDDOModel* t0 = mpModel;
    u64 t1 = t0->mObjStatus;
    t0->mObjStatus = t1 | 257ul;
    this->cHmMagicChant<cHumanCustomBase>::move();
    cMagicChantParam* t3 = mpMagChanPar;
    if (t3 == nullptr) {
        return;
    }
    uDDOModel* t4 = mpModel;
    f32 t5 = mActionTimer;
    f32 t6 = t4->mDeltaTime;
    mActionTimer = !(0.0f > (t5 - t6)) ? (t5 - t6) : 0.0f;
    bool t7 = mIsChant2Effect;
    if (!t7) {
        s32 t8 = t3->mChant2EffectIndex;
        if (t8 > -1) {
            s32 t9 = t3->mChant2EffectNumber;
            if (t9 > -1) {
                f32 t10 = t3->getChant2Time();
                f32 t11 = t3->mChant2EffectFrame;
                if ((t10 - (!(0.0f > (t5 - t6)) ? (t5 - t6) : 0.0f)) > t11) {
                    uHuman* t12 = mpHuman;
                    cpEffectProvider* t13 = t12->mpEffectProvider;
                    rEffectProvider* pEpv = t13->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
                    cMagicChantParam* t15 = mpMagChanPar;
                    s32 t16 = t15->mChant2EffectIndex;
                    s32 t17 = t15->mChant2EffectNumber;
                    rEffectProvider::EffectParam* pProParam = pEpv->mInfo.mEffectInfo.getEffectParam(t16, t17);
                    if (pProParam != nullptr) {
                        s32 t19 = pProParam->getJointNo();
                        uHuman* t20 = mpHuman;
                        nHuman::CUSTOM_SKILL_ENUM t21 = mCustomSkillID;
                        u32 t22 = t20->getCustomEffectEpvIndex(t21);
                        cMagicChantParam* t24 = mpMagChanPar;
                        s32 t25 = t24->mChant2EffectIndex;
                        s32 t26 = t24->mChant2EffectNumber;
                        nHumanActUtility::reqSetSynchronizeEffect(t20, t22, 0x10000000000000ul, 1u, t25, t26, t19, MtVector3::Zero);
                        mIsChant2Effect = true;
                        uHuman* t28 = mpHuman;
                        nHumanActUtility::reqOnSyncFlag(t28, 0x10000000000000ul);
                        uDDOModel* t30 = mpModel;
                        bool t31 = t30->isMaster();
                        if (t31) {
                            updateCamera();
                        }
                    } else {
                        uHuman* t20 = mpHuman;
                        nHuman::CUSTOM_SKILL_ENUM t21 = mCustomSkillID;
                        u32 t22 = t20->getCustomEffectEpvIndex(t21);
                        cMagicChantParam* t24 = mpMagChanPar;
                        s32 t25 = t24->mChant2EffectIndex;
                        s32 t26 = t24->mChant2EffectNumber;
                        nHumanActUtility::reqSetSynchronizeEffect(t20, t22, 0x10000000000000ul, 1u, t25, t26, -1, MtVector3::Zero);
                        mIsChant2Effect = true;
                        uHuman* t28 = mpHuman;
                        nHumanActUtility::reqOnSyncFlag(t28, 0x10000000000000ul);
                        uDDOModel* t30 = mpModel;
                        bool t31 = t30->isMaster();
                        if (t31) {
                            updateCamera();
                        }
                    }
                } else {
                    bool t31 = t4->isMaster();
                    if (t31) {
                        updateCamera();
                    }
                }
            } else {
                bool t31 = t4->isMaster();
                if (t31) {
                    updateCamera();
                }
            }
        } else {
            bool t31 = t4->isMaster();
            if (t31) {
                updateCamera();
            }
        }
    } else {
        uHuman* t28 = mpHuman;
        nHumanActUtility::reqOnSyncFlag(t28, 0x10000000000000ul);
        uDDOModel* t30 = mpModel;
        bool t31 = t30->isMaster();
        if (t31) {
            updateCamera();
        }
    }
}

void cHmMagicChantCustomNextChant::final() {
    mpHuman->getLockOnTargetMgrPtr()->setActive(true);
    mpHuman->setUseLockOn(mIsUseLockon);
    if (mpLockTarget != nullptr) {
        mpHuman->setIsLockOnTarget(true);
        mpHuman->setMagicTarget(mpLockTarget);
    } else {
        mpHuman->setIsLockOnTarget(false);
    }
    cHmMagicChantCustomBase::final();
    mpHuman->resetCstmMotionList();
}

MtObject* cHmMagicChantCustomNextChant::MyDTI::newInstance() const {
    return new (16u) cHmMagicChantCustomNextChant;
}

const MtDTI& cHmMagicChantCustomPreShot::getDTI() const {
    return cHmMagicChantCustomPreShot::DTI;
}

__attribute__((weak)) void cHmMagicChantCustomPreShot::init() {
    DDON_STUB("cHmMagicChantCustomPreShot::init")
    /* stub */
}

__attribute__((weak)) void cHmMagicChantCustomPreShot::move() {
    DDON_STUB("cHmMagicChantCustomPreShot::move")
    /* stub */
}

void cHmMagicChantCustomPreShot::final() {
    this->cHumanActBase::final();
    if (mpEfcHandleSkill != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleSkill, 2u);
        mpEfcHandleSkill = nullptr;
    }
    mprEpvSkill = mprEpvCmn;
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
            mpHuman->mpJob06->killAimEffect();
        }
    }
    mpHuman->resetCstmMotionList();
    mpHuman->mIsMagicShotting = false;
}

__attribute__((weak)) void cHmMagicChantCustomPreShot::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    DDON_STUB("cHmMagicChantCustomPreShot::applyWorldOffset")
    /* stub */
}

MtObject* cHmMagicChantCustomPreShot::MyDTI::newInstance() const {
    return new (16u) cHmMagicChantCustomPreShot;
}

const MtDTI& cHmMagicChantCustomShot::getDTI() const {
    return cHmMagicChantCustomShot::DTI;
}

__attribute__((weak)) void cHmMagicChantCustomShot::preInit() {
    DDON_STUB("cHmMagicChantCustomShot::preInit")
    /* stub */
}

void cHmMagicChantCustomShot::init() {
    this->cHmMagicChant<cHumanCustomBase>::init();
    mpHuman->mIsShotDead = false;
    LoadCustomSkillResouce(static_cast<unsigned int>(static_cast<long>(mpParam->mParam4)));
    mpHuman->getObjCollisionPtr()->makeSharedUID();
    ShlInit();
    if (mpMagChanPar != nullptr) {
        if (mpMagChanPar->mIsMotLoop) {
            mTimer = mpMagChanPar->mShotLoopingTime;
        }
    }
    mIsUseLockon = false;
}

__attribute__((weak)) void cHmMagicChantCustomShot::move() {
    DDON_STUB("cHmMagicChantCustomShot::move")
    /* stub */
}

void cHmMagicChantCustomShot::final() {
    this->cHumanActBase::final();
    if (mpEfcHandleSkill != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleSkill, 2u);
        mpEfcHandleSkill = nullptr;
    }
    mprEpvSkill = mprEpvCmn;
    mIsUseLockon = false;
    mpHuman->resetCstmMotionList();
    mpHuman->mIsShotDead = false;
}

void cHmMagicChantCustomShot::MotInit() {
    if (mpMagChanPar == nullptr) {
        return;
    }
    mShotMot = mpMagChanPar->mShotMot;
}

__attribute__((weak)) void cHmMagicChantCustomShot::ShlInit() {
    DDON_STUB("cHmMagicChantCustomShot::ShlInit")
    /* stub */
}

MtObject* cHmMagicChantCustomShot::MyDTI::newInstance() const {
    return new (16u) cHmMagicChantCustomShot;
}

const MtDTI& cHmMagicChantNormalBegin::getDTI() const {
    return cHmMagicChantNormalBegin::DTI;
}

__attribute__((weak)) void cHmMagicChantNormalBegin::init() {
    DDON_STUB("cHmMagicChantNormalBegin::init")
    /* stub */
}

void cHmMagicChantNormalBegin::move() {
    // Approximate from the ELF
    u64 t0 = mpModel->mObjStatus;
    mpModel->mObjStatus = t0 | 256ul;
    if (mIsLand) {
        mpModel->mObjStatus = t0 | 257ul;
    } else {
        mpModel->mObjStatus = t0 | 258ul;
        mJumpParamCtrl.updateParam(mpHuman);
    }
    this->cHmMagicChant<cHumanActBase>::move();
    if (mpMagChanPar == nullptr) {
        return;
    }
    if (mpModel->isMaster()) {
        updateCamera();
        if (!mIsLand) {
            cContextPlayerInfo* pPlInfo = mpHuman->getContextPlayerInfo();
            if (pPlInfo != nullptr) {
                if (0.0f >= pPlInfo->mBaseInfo.mStamina_pri) {
                    mpHuman->mStopStaminaRecoverFlg = true;
                    mpModel->getActionRequestPtr()->mLandAction = 28;
                    mpModel->getActionRequestPtr()->mFallAction = 25;
                    mpModel->getActionRequestPtr()->mFallActionReq = 25;
                } else {
                    if (mpHuman->mpContextPlayerInfo != nullptr) {
                        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                            if (mpHuman->getChargeCtrlPtr()->mMaxChargeLevel == mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                                if (mpMagChanPar->mIsCanMove) {
                                    if (mIsLand) {
                                        mpHuman->getActionRequestPtr()->mEndAction = static_cast<unsigned int>(static_cast<long>(mpParam->mParam4));
                                        mpHuman->getActionRequestPtr()->mEndActionReq = static_cast<unsigned int>(static_cast<long>(mpParam->mParam4));
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                if (mpHuman->mpContextPlayerInfo != nullptr) {
                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                        if (mpHuman->getChargeCtrlPtr()->mMaxChargeLevel == mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                            if (mpMagChanPar->mIsCanMove) {
                                if (mIsLand) {
                                    mpHuman->getActionRequestPtr()->mEndAction = static_cast<unsigned int>(static_cast<long>(mpParam->mParam4));
                                    mpHuman->getActionRequestPtr()->mEndActionReq = static_cast<unsigned int>(static_cast<long>(mpParam->mParam4));
                                }
                            }
                        }
                    }
                }
            }
        } else {
            if (mpHuman->mpContextPlayerInfo != nullptr) {
                if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                    if (mpHuman->getChargeCtrlPtr()->mMaxChargeLevel == mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                        if (mpMagChanPar->mIsCanMove) {
                            if (mIsLand) {
                                mpHuman->getActionRequestPtr()->mEndAction = static_cast<unsigned int>(static_cast<long>(mpParam->mParam4));
                                mpHuman->getActionRequestPtr()->mEndActionReq = static_cast<unsigned int>(static_cast<long>(mpParam->mParam4));
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (mpHuman->mpContextPlayerInfo != nullptr) {
            if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                if (mpHuman->getChargeCtrlPtr()->mMaxChargeLevel == mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                    if (mpMagChanPar->mIsCanMove) {
                        if (mIsLand) {
                            mpHuman->getActionRequestPtr()->mEndAction = static_cast<unsigned int>(static_cast<long>(mpParam->mParam4));
                            mpHuman->getActionRequestPtr()->mEndActionReq = static_cast<unsigned int>(static_cast<long>(mpParam->mParam4));
                        }
                    }
                }
            }
        }
    }
}

void cHmMagicChantNormalBegin::final() {
    mpHuman->getLockOnTargetMgrPtr()->setActive(true);
    mpHuman->setUseLockOn(mIsUseLockon);
    if (mpLockTarget != nullptr) {
        mpHuman->setIsLockOnTarget(true);
        mpHuman->setMagicTarget(mpLockTarget);
    } else {
        mpHuman->setIsLockOnTarget(false);
    }
    cHmMagicChantBase::final();
    mpHuman->resetCstmMotionList();
}

MtObject* cHmMagicChantNormalBegin::MyDTI::newInstance() const {
    return new (16u) cHmMagicChantNormalBegin;
}

const MtDTI& cHmMagicChantNormalPreShot::getDTI() const {
    return cHmMagicChantNormalPreShot::DTI;
}

__attribute__((weak)) void cHmMagicChantNormalPreShot::init() {
    DDON_STUB("cHmMagicChantNormalPreShot::init")
    /* stub */
}

__attribute__((weak)) void cHmMagicChantNormalPreShot::move() {
    DDON_STUB("cHmMagicChantNormalPreShot::move")
    /* stub */
}

void cHmMagicChantNormalPreShot::final() {
    this->cHumanActBase::final();
    if (mpEfcHandleSkill != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleSkill, 2u);
        mpEfcHandleSkill = nullptr;
    }
    mprEpvSkill = mprEpvCmn;
    mpHuman->resetCstmMotionList();
    mpHuman->mIsMagicShotting = false;
}

MtObject* cHmMagicChantNormalPreShot::MyDTI::newInstance() const {
    return new (16u) cHmMagicChantNormalPreShot;
}

const MtDTI& cHmMagicChantNormalShot::getDTI() const {
    return cHmMagicChantNormalShot::DTI;
}

__attribute__((weak)) void cHmMagicChantNormalShot::preInit() {
    DDON_STUB("cHmMagicChantNormalShot::preInit")
    /* stub */
}

void cHmMagicChantNormalShot::init() {
    this->cHmMagicChant<cHumanActBase>::init();
    mpHuman->mIsShotDead = false;
    ShlInit();
    if (mpMagChanPar != nullptr) {
        if (mpMagChanPar->mIsMotLoop) {
            timer = mpMagChanPar->mShotLoopingTime;
        }
    }
    mIsUseLockon = false;
    mChangeGravityFlg = false;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
}

__attribute__((weak)) void cHmMagicChantNormalShot::move() {
    DDON_STUB("cHmMagicChantNormalShot::move")
    /* stub */
}

void cHmMagicChantNormalShot::final() {
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
            mpModel->mVelocity.z = 0.0f;
            mpModel->mVelocity.x = 0.0f;
        }
    }
    this->cHumanActBase::final();
    if (mpEfcHandleSkill != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleSkill, 2u);
        mpEfcHandleSkill = nullptr;
    }
    mprEpvSkill = mprEpvCmn;
    mpHuman->resetCstmMotionList();
    mpHuman->mIsShotDead = false;
}

__attribute__((weak)) void cHmMagicChantNormalShot::ShlInit() {
    DDON_STUB("cHmMagicChantNormalShot::ShlInit")
    /* stub */
}

MtObject* cHmMagicChantNormalShot::MyDTI::newInstance() const {
    return new (16u) cHmMagicChantNormalShot;
}

const MtDTI& cHmMagicChantWalk::getDTI() const {
    return cHmMagicChantWalk::DTI;
}

__attribute__((weak)) void cHmMagicChantWalk::init() {
    DDON_STUB("cHmMagicChantWalk::init")
    /* stub */
}

void cHmMagicChantWalk::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 257ul;
    this->cHmMagicChant<cHumanCustomBase>::move();
    if (mpMagChanPar != nullptr) {
        u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
        if (actNo <= 8191u) {
            mpHuman->mStaminaCtrl.mSleepRecover = true;
        }
        if (mpModel->isMaster()) {
            updateCamera();
            if (!((mpHuman->getChargeCtrlPtr() != nullptr) && (mpHuman->getChargeCtrlPtr()->mMaxChargeLevel != mpHuman->getChargeCtrlPtr()->mNowChargeLevel))) {
                if (checkChantAction()) {
                    mpHuman->setDDOMotion(MOT_BLEND1, mTopAct, false, 0u, 15.0f, 0.0f, 1.0f);
                    mpHuman->setDDOMotion(MOT_BASE, mBotAct, false, 1u, 15.0f, 0.0f, 1.0f);
                    mBeforeAct = 1.0f;
                } else {
                    if (checkChantTurn()) {
                        bool t0 = isActionMotionEnd(MOT_BASE);
                        mpHuman->setDDOMotion(MOT_BLEND1, 823u, false, 0u, 15.0f, 0.0f, 1.0f);
                        if (mTurnType != 0) {
                            mpHuman->setDDOMotion(MOT_BASE, 828u, t0, 1u, 15.0f, 0.0f, 0.7f);
                        } else {
                            mpHuman->setDDOMotion(MOT_BASE, 829u, t0, 1u, 15.0f, 0.0f, 0.7f);
                        }
                        mpModel->mVelocity.x = MtVector3::Zero.x;
                        mpModel->mVelocity.y = MtVector3::Zero.y;
                        mpModel->mVelocity.z = MtVector3::Zero.z;
                        mpModel->mVelocity.pad_ = 0.0f;
                        mBeforeAct = 2.0f;
                    } else {
                        if (!((mBeforeAct != 1.0f) && (mBeforeAct != 2.0f))) {
                            mpHuman->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
                            mpModel->mVelocity.x = MtVector3::Zero.x;
                            mpModel->mVelocity.y = MtVector3::Zero.y;
                            mpModel->mVelocity.z = MtVector3::Zero.z;
                            mpModel->mVelocity.pad_ = 0.0f;
                        }
                        if (mBeforeAct == 0.0f) {
                            mBeforeAct = 0.0f;
                        } else {
                            mpModel->setDDOMotion(MOT_BASE, 830u, false, 0u, 16.0f, 84.0f, 1.0f);
                            mBeforeAct = 3.0f;
                        }
                    }
                }
            }
        } else {
            if (checkChantAction()) {
                mpHuman->setDDOMotion(MOT_BLEND1, mTopAct, false, 0u, 15.0f, 0.0f, 1.0f);
                mpHuman->setDDOMotion(MOT_BASE, mBotAct, false, 1u, 15.0f, 0.0f, 1.0f);
                mBeforeAct = 1.0f;
            } else {
                if (checkChantTurn()) {
                    bool t0 = isActionMotionEnd(MOT_BASE);
                    mpHuman->setDDOMotion(MOT_BLEND1, 823u, false, 0u, 15.0f, 0.0f, 1.0f);
                    if (mTurnType != 0) {
                        mpHuman->setDDOMotion(MOT_BASE, 828u, t0, 1u, 15.0f, 0.0f, 0.7f);
                    } else {
                        mpHuman->setDDOMotion(MOT_BASE, 829u, t0, 1u, 15.0f, 0.0f, 0.7f);
                    }
                    mpModel->mVelocity.x = MtVector3::Zero.x;
                    mpModel->mVelocity.y = MtVector3::Zero.y;
                    mpModel->mVelocity.z = MtVector3::Zero.z;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mBeforeAct = 2.0f;
                } else {
                    if (!((mBeforeAct != 1.0f) && (mBeforeAct != 2.0f))) {
                        mpHuman->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
                        mpModel->mVelocity.x = MtVector3::Zero.x;
                        mpModel->mVelocity.y = MtVector3::Zero.y;
                        mpModel->mVelocity.z = MtVector3::Zero.z;
                        mpModel->mVelocity.pad_ = 0.0f;
                    }
                    if (mBeforeAct == 0.0f) {
                        mBeforeAct = 0.0f;
                    } else {
                        mpModel->setDDOMotion(MOT_BASE, 830u, false, 0u, 16.0f, 84.0f, 1.0f);
                        mBeforeAct = 3.0f;
                    }
                }
            }
        }
    }
}

void cHmMagicChantWalk::final() {
    mpHuman->getLockOnTargetMgrPtr()->setActive(true);
    mpHuman->setUseLockOn(mIsUseLockon);
    if (mpLockTarget != nullptr) {
        mpHuman->setIsLockOnTarget(true);
        mpHuman->setMagicTarget(mpLockTarget);
    } else {
        mpHuman->setIsLockOnTarget(false);
    }
    mpHuman->setDDOMotion(MOT_BLEND1, 0xffff, true, 0, -1.0f, 0.0f, 1.0f);
    mpHuman->setMotionBlendRate(MOT_BLEND1, 0.0f);
    cHmMagicChantCustomBase::final();
    mpHuman->resetCstmMotionList();
}

bool cHmMagicChantWalk::checkChantAction() {
    if (mpModel->isMaster()) {
        if (mpHuman->getInputPtr()->mMoveInfo.type == 0) {
            return false;
        }
        if (mpHuman->isMyPlayer() && mpHuman->getJob() == nHuman::JOB_ID_06) {
            nDDOUtility::requestOnTutorialFlg(85);
        }
        MtVector3 moveDir;
        MtVector3 curDir;
        moveDir = mpHuman->getInputPtr()->mMoveInfo.dir;
        curDir = mpModel->getFinalQuat().getDirection();
        f32 moveAngle = nDDOMath::calcAngLimit(nDDOMath::calcAngleSign(curDir, moveDir, MtVector3::AxisY));
        if (moveAngle >= -0.785398185f && moveAngle <= 0.785398185f) {
            mTopAct = nHuman::MOT_JOB06_CHANT_MOVE_F_TOP;
            mBotAct = nHuman::MOT_JOB06_CHANT_MOVE_F_BOT;
        } else if (moveAngle <= -2.3561945f || moveAngle >= 2.3561945f) {
            mTopAct = nHuman::MOT_JOB06_CHANT_MOVE_B_TOP;
            mBotAct = nHuman::MOT_JOB06_CHANT_MOVE_B_BOT;
        } else {
            if (moveAngle >= 0.785398185f && moveAngle <= 2.3561945f) {
                mTopAct = nHuman::MOT_JOB06_CHANT_MOVE_L_TOP;
            } else {
                mTopAct = nHuman::MOT_JOB06_CHANT_MOVE_R_TOP;
            }
            if (moveAngle >= 0.785398185f) {
                if (moveAngle <= 2.3561945f) {
                    mBotAct = nHuman::MOT_JOB06_CHANT_MOVE_L_BOT;
                } else {
                    mBotAct = nHuman::MOT_JOB06_CHANT_MOVE_R_BOT;
                }
            } else {
                mBotAct = nHuman::MOT_JOB06_CHANT_MOVE_R_BOT;
            }
        }
        f32 moveSpd = 5.15f;
        MtVector3 vel = nDDOMath::calcVelocityXZ(moveSpd, mpHuman->getInputPtr()->mMoveInfo.angle);
        mpHuman->setVelocity(vel);
    } else {
        MtVector3 targetPos = mpHuman->getContextInterface().getNetPos();
        f32 lengthSq = (targetPos - mpModel->mPos).lengthSq();
        if (mIsMove) {
            if (lengthSq < 400.0f) {
                mIsMove = false;
            }
        } else {
            if (lengthSq >= 10000.0f) {
                mIsMove = true;
            }
        }
        if (mIsMove) {
            MtVector3 moveDir = (targetPos - mpModel->mPos).normalize();
            MtVector3 curDir = mpModel->getFinalQuat().getDirection();
            f32 moveAngle = nDDOMath::calcAngLimit(nDDOMath::calcAngleSign(curDir, moveDir, MtVector3::AxisY));
            if (moveAngle >= -0.785398185f && moveAngle <= 0.785398185f) {
                mTopAct = nHuman::MOT_JOB06_CHANT_MOVE_F_TOP;
                mBotAct = nHuman::MOT_JOB06_CHANT_MOVE_F_BOT;
            } else if (moveAngle <= -2.3561945f || moveAngle >= 2.3561945f) {
                mTopAct = nHuman::MOT_JOB06_CHANT_MOVE_B_TOP;
                mBotAct = nHuman::MOT_JOB06_CHANT_MOVE_B_BOT;
            } else if (moveAngle >= 0.785398185f && moveAngle <= 2.3561945f) {
                mTopAct = nHuman::MOT_JOB06_CHANT_MOVE_L_TOP;
                mBotAct = nHuman::MOT_JOB06_CHANT_MOVE_L_BOT;
            } else {
                mTopAct = nHuman::MOT_JOB06_CHANT_MOVE_R_TOP;
                mBotAct = nHuman::MOT_JOB06_CHANT_MOVE_R_BOT;
            }
            f32 moveSpd = 6.0f;
            MtVector3 vel = moveDir * moveSpd;
            mpModel->mVelocity = vel;
        } else {
            mpModel->mVelocity = MtVector3::Zero;
            return false;
        }
    }
    return true;
}

bool cHmMagicChantWalk::checkChantTurn() {
    uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
    f32 angle;
    if (mpHuman->isMyPlayer()) {
        if (mpHuman->getInputPtr()->mMoveInfo.lvRX <= 0.3f && mpHuman->getInputPtr()->mMoveInfo.lvRX >= -0.3f) {
            angle = mOldAngle;
        } else {
            angle = pCamera->getAngleY();
        }
    } else {
        angle = mpHuman->getContextInterface().getNetDir();
    }
    f32 dif = nDDOMath::getRadianDifference(mOldAngle, angle);
    if (mOldAngle != angle) {
        mTurnType = TURN_RIGHT;
        if (dif < 0.0f) {
            mTurnType = TURN_LEFT;
        }
        mOldAngle = angle;
        return true;
    }
    return false;
}

MtObject* cHmMagicChantWalk::MyDTI::newInstance() const {
    return new (16u) cHmMagicChantWalk;
}

