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

MtObject* cHmMagicChant<cHumanActBase>::MyDTI::newInstance() const {
    return new (16u) ::cHmMagicChant<cHumanActBase>;
}

MtObject* cHmMagicChant<cHumanCustomBase>::MyDTI::newInstance() const {
    return new (16u) ::cHmMagicChant<cHumanCustomBase>;
}

MtObject* cHmMagicChantCustomBegin::MyDTI::newInstance() const {
    return new (16u) cHmMagicChantCustomBegin;
}

void cHmMagicChantCustomBegin::init() {
    cHmMagicChant<cHumanCustomBase>::init();
    mBtnInfo = getAllocatedBtnInfo(mCustomSkillID);
    mpHuman->setCstmMotionList(mCustomSkillID);
    mpHuman->setCstmCollision(mCustomSkillID);
    mpHuman->setCstmMotionSe(mCustomSkillID);
    mCameraTimer = 0.0f;
    mprEpvSkill = mpHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(mpHuman->getCustomEffectEpvIndex(mCustomSkillID)));
    if (mprEpvSkill == nullptr) {
        mprEpvSkill = mprEpvCmn;
    }
    if (mpMagChanPar != nullptr) {
        setMagicMotion(mpMagChanPar->mChantMot, true);
        mActionTimer = mpMagChanPar->getChantTime();
    }
    if (mpHuman->isMyPlayer()) {
        turnPlayerToCamera();
    }
    mpHuman->setIsLockOnTarget(false);
    if (mpHuman->isMyPlayer()) {
        u32 beforeAct = mpHuman->getActMgrPtr()->getActionNoOld();
        if (beforeAct == nHuman::ACT_JOB_06_BACKSTEP_NEXT) {
            mpHuman->getLockOnTargetMgrPtr()->setActive(true);
            mpHuman->getLockOnTargetMgrPtr()->init(1, false, nGUIAim::TARGET_MARKER_TYPE_MAGIC, nDDOModel::TYPE_ATTACK);
            mIsUseLockon = mpHuman->isUseLockOn();
        }
    }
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

__attribute__((weak)) void cHmMagicChant<cHumanCustomBase>::move() {
    DDON_STUB("cHmMagicChant<cHumanCustomBase>::move")
    /* stub */
}

__attribute__((weak)) void cHmMagicChant<cHumanCustomBase>::updateCamera() {
    DDON_STUB("cHmMagicChant<cHumanCustomBase>::updateCamera")
    /* stub */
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

void cHmMagicChant<cHumanCustomBase>::final() {
    this->::cHumanActBase::final();
    if (this->mpEfcHandleSkill != nullptr) {
        static_cast<sEffectExt*>(::sEffect::getInstance())->::sEffectExt::endEffect(this->mpEfcHandleSkill, 2u);
        this->mpEfcHandleSkill = nullptr;
    }
    this->mprEpvSkill = this->mprEpvCmn;
}

MtObject* cHmMagicChantCustomNextChant::MyDTI::newInstance() const {
    return new (16u) cHmMagicChantCustomNextChant;
}

void cHmMagicChantCustomNextChant::init() {
    cHmMagicChant<cHumanCustomBase>::init();
    mActEndTimer = false;
    mActionTimer = 0.0f;
    mIsChant2Effect = false;
    LoadCustomSkillResouce(static_cast<u32>(mpParam->getParam4()));
    mIsUseLockon = mpHuman->isUseLockOn();
    if (mpMagChanPar != nullptr) {
        setMagicMotion(mpMagChanPar->mChant2Mot, false);
        mActEndTimer = mpMagChanPar->getChant2Time() != 0.0f;
        mActionTimer = mpMagChanPar->getChant2Time();
    }
    if (mpHuman->isLockOnTarget()) {
        mpLockTarget = mpHuman->getMagicTarget();
        if (mpLockTarget) {
            cGeneralPoint setLockPoint = *mpLockTarget;
            cpLockOn::cLockOnTarget* pLock = sLockOnManager::getInstance()->getLockOnTarget(setLockPoint.getDDOModelOwner());
            if (pLock != nullptr) {
                mIsLockonTargetNow = true;
                mIsLockonTargetOld = true;
            }
        }
    }
    if (mpHuman->isMyPlayer()) {
        u32 beforeAct = mpHuman->getActMgrPtr()->getActionNoOld();
        if (beforeAct == nHuman::ACT_JOB_06_BACKSTEP_NEXT) {
            mpHuman->getLockOnTargetMgrPtr()->setActive(true);
            mpHuman->getLockOnTargetMgrPtr()->init(1, false, nGUIAim::TARGET_MARKER_TYPE_MAGIC, nDDOModel::TYPE_ATTACK);
            mIsUseLockon = mpHuman->isUseLockOn();
        }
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

MtObject* cHmMagicChantCustomPreShot::MyDTI::newInstance() const {
    return new (16u) cHmMagicChantCustomPreShot;
}

void cHmMagicChantCustomPreShot::init() {
    cHmMagicChant<cHumanCustomBase>::init();
    LoadCustomSkillResouce(static_cast<u32>(mpParam->getParam4()));
    mIsUseLastLockpos = false;
    if (mpMagChanPar == nullptr) {
        return;
    }
    setMagicMotion(mpMagChanPar->mShotMot, true);
    if (!mpModel->isMaster()) {
        return;
    }
    mIsUseLockon = mpHuman->isUseLockOn();
    if (mpMagChanPar->mIsUseAutoRock && !mIsUseLockon) {
        if (mpHuman->isMyPlayer() && mpHuman->getJob() == nHuman::JOB_ID_06) {
            nDDOUtility::requestOnTutorialFlg(86);
        }
    }
    mSetEffPos = MtVector3(0.0f, 0.0f, 0.0f);
    if (!mIsUseLockon && mpMagChanPar->mIsAimTargetSpot) {
        if (mpModel->isMyPlayer()) {
            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(101, mpModel, false);
        }
        if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
            mSetEffPos = aimShotCamera() + MtVector3(0.0f, mpMagChanPar->mNoneLockOnPosNext.m[3].y, 0.0f);
        } else {
            mSetEffPos = aimShotCamera() + MtVector3(0.0f, mpMagChanPar->mNoneLockOnPos.m[3].y, 0.0f);
        }
        mpModel->setTargetPos(mSetEffPos);
    } else if (mpHuman->isPlayer()) {
        mpModel->setTargetPos(MtVector3(0.0f, 0.0f, 0.0f));
        if (mpMagChanPar->mIsUseAutoRock && mIsUseLockon) {
            cGeneralPoint* pLock = nullptr;
            if (mpHuman->isLockOnTarget()) {
                pLock = mpHuman->getMagicTarget();
            } else {
                pLock = getLockonTarget(mpMagChanPar->mAutoRockRange, 72.0f);
            }
            if (pLock != nullptr) {
                mpModel->setTargetPos(pLock->mPos);
                mIsLockonPos = pLock->mPos;
                mSetEffPos = getLockOnGroundPos();
                mpHuman->setCameraExPos(pLock->mPos);
                if (mpModel->getShlShotCtrlPtr() != nullptr && pLock->getDDOModelOwner() != nullptr) {
                    mpModel->getShlShotCtrlPtr()->setTargetUId(pLock->getDDOModelOwner()->getUnitParam());
                    mpModel->getShlShotCtrlPtr()->setLockOnIndex(pLock->mObjectID);
                }
                mIsUseLastLockpos = true;
            } else if (mpMagChanPar->mIsAimTargetSpot) {
                mSetEffPos = getDefaultGroundPos();
            }
        }
        mIsUseLockon = false;
        if (mpHuman->getJob() == nHuman::JOB_ID_06) {
            if (mIsUseLastLockpos) {
                mIsUseLockon = true;
                mpLockTarget = mpHuman->getMagicTarget();
                mIsLockonTargetNow = true;
                mIsLockonTargetOld = true;
            }
        } else {
            mIsUseLockon = false;
        }
    } else {
        mpModel->getShlShotCtrlPtr()->updateTargetFromPawnTarget();
    }
    mShotTimer = 0.0f;
    mpHuman->setMagicShotting(true);
}

cpLockOn::cLockOnTarget* cHmMagicChant<cHumanCustomBase>::getLockonTarget(f32 range, f32 angle) {
    cpLockOn::cLockOnTarget* plock = nullptr;
    cContextCharacter* pConChar = mpHuman->getContext();
    if (pConChar != nullptr) {
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
        MtVector3 cameraVec = (pCamera->getTargetPos() - pCamera->getCameraPos()).normalize();
        MtTypedStorageArray<cpLockOn::cLockOnTarget, 32> anyTarget;
        plock = sLockOnManager::getInstance()->getMagicTarget(mpHuman, cameraVec, mpHuman->getWorldPos() + MtVector3(0.0f, 150.0f, 0.0f), range, cos(angle * 0.0174532942f), nullptr, &anyTarget, 0);
        if (plock != nullptr) {
            if (mpHuman->isPlayer() && mpHuman->getLockOnTargetMgrPtr() != nullptr) {
                if (mpHuman->getLockOnTargetMgrPtr()->isActive()) {
                    mpHuman->getLockOnTargetMgrPtr()->add(plock, true);
                }
            }
            mIsLockonPos = plock->mPos;
            mpHuman->setCameraExPos(mIsLockonPos);
        }
    }
    return plock;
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

__attribute__((weak)) MtVector3 cHmMagicChant<cHumanCustomBase>::getDefaultGroundPos() {
    DDON_STUB("cHmMagicChant<cHumanCustomBase>::getDefaultGroundPos")
    __builtin_unreachable();
}

void cHmMagicChantCustomPreShot::move() {
    mpModel->mObjStatus |= 0x2001;
    cHmMagicChantCustomBase::move();
    if (mpMagChanPar == nullptr) {
        return;
    }
    mShotTimer += mpModel->getDeltaTime();
    if (mpMagChanPar->mChant2EffectIndex >= 0 && mpMagChanPar->mChant2EffectNumber >= 0) {
        nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ULL);
    }
    if (!mpModel->isMaster()) {
        return;
    }
    if (mpModel->isPlayer() && mpMagChanPar->mShotCameraNumber != 0xffffffff) {
        static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(mpMagChanPar->mShotCameraNumber, mpHuman, false);
    }
    if (mpMagChanPar->mIsAimTargetSpot && mpHuman->getJob() == nHuman::JOB_ID_06 && mSetEffPos != MtVector3(0.0f, 0.0f, 0.0f)) {
        mpHuman->mpJob06->updateAimEffect(mpMagChanPar->mChantAttribute, mSetEffPos);
    }
    if (nHumanActUtility::cheakSequence(*mpHuman, 9, 1, MOT_BASE) || mShotTimer >= mpMagChanPar->mShlBornFrame) {
    mpHuman->getActionRequestPtr()->requestAction(mpHuman->getActMgrPtr()->getActionNo() + 1);
    if (mpHuman->isPlayer()) {
        if (mpMagChanPar->mIsUseAutoRock && mIsUseLockon) {
            mpModel->setTargetPos(MtVector3(0.0f, 0.0f, 0.0f));
            cGeneralPoint* pLock;
            if (mpHuman->isLockOnTarget()) {
                pLock = mpHuman->getMagicTarget();
            } else {
                pLock = getLockonTarget(mpMagChanPar->mAutoRockRange, 72.0f);
            }
            if (pLock != nullptr) {
                mpModel->setTargetPos(pLock->mPos);
                mIsLockonPos = pLock->mPos;
                mSetEffPos = getLockOnGroundPos();
                mpHuman->setCameraExPos(pLock->mPos);
                if (mpModel->getShlShotCtrlPtr() != nullptr && pLock->getDDOModelOwner() != nullptr) {
                    mpModel->getShlShotCtrlPtr()->setTargetUId(pLock->getDDOModelOwner()->getUnitParam());
                    mpModel->getShlShotCtrlPtr()->setLockOnIndex(pLock->mObjectID);
                }
            } else if (mpMagChanPar->mIsAimTargetSpot) {
                mSetEffPos = getDefaultGroundPos();
            }
        }
        mIsUseLockon = false;
    } else {
        mpModel->getShlShotCtrlPtr()->updateTargetFromPawnTarget();
    }
    }
}

void cHmMagicChantCustomPreShot::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    if (mpModel->getTargetPos() == MtVector3::Zero) {
        mpModel->setTargetPos(mpModel->getTargetPos() - offset);
    }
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

MtObject* cHmMagicChantCustomShot::MyDTI::newInstance() const {
    return new (16u) cHmMagicChantCustomShot;
}

void cHmMagicChantCustomShot::preInit() {
    if (mpModel->isHuman()) {
        uHuman* pHu = static_cast<uHuman*>(mpModel);
        if (pHu->getJob() == nHuman::JOB_ID_06) {
            pHu->setMgcAdjust(pHu->mpChantCommand->getBounusAtkRate());
            pHu->mpChantCommand->cleanBounusAtkRate();
        }
        const cActParam* pActParam = mpActMgr->getActParam_PreInit();
        if (pActParam != nullptr && pHu->getMagicChantParam() != nullptr) {
            cMagicChantParam* pParam = pHu->getMagicChantParam()->getData(pActParam->getUParam0());
            if (pParam != nullptr) {
                pHu->addHealHate(pParam->mAddHealHate);
            }
        }
    }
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

void cHmMagicChantCustomShot::move() {
    mpModel->mObjStatus |= 1;
    mpModel->mObjStatus |= 0x2000;
    cHmMagicChant<cHumanCustomBase>::move();
    if (mpMagChanPar == nullptr) {
        return;
    }
    mIsUseLockon = false;
    if (mpHuman->isMyPlayer()) {
        mpHuman->setCameraExPos(mpModel->getContextInterface().getTargetPos());
    }
    switch (mRno0) {
    case 0:
        if (!mpMagChanPar->mIsMotLoop) {
            magicEnd();
        } else {
            mTimer -= mpModel->getDeltaTime();
            if (mTimer <= 0.0f) {
                if (!(mpMagChanPar->mEndType & 2) || mpHuman->isShotDead()) {
                    mRno0++;
                }
            }
        }
        if (mpHuman->isMyPlayer()) {
            if (mpMagChanPar->mShotCameraNumber != -1) {
                static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(mpMagChanPar->mShotCameraNumber, mpHuman, false);
            }
        }
        break;
    case 1:
        if (mpHuman->isMyPlayer()) {
            if (mpMagChanPar->mEndCameraNumber != -1) {
                static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(mpMagChanPar->mEndCameraNumber, mpHuman, false);
            }
        }
        mpModel->getChargeCtrlPtr()->endCharge();
        setMagicMotion(mpMagChanPar->mEndMotion, false);
        mRno0++;
        break;
    case 2:
        if (mpHuman->isMyPlayer()) {
            if (mpMagChanPar->mEndCameraNumber != -1) {
                static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(mpMagChanPar->mEndCameraNumber, mpHuman, false);
            }
        }
        magicEnd();
        break;
    }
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

MtObject* cHmMagicChantNormalBegin::MyDTI::newInstance() const {
    return new (16u) cHmMagicChantNormalBegin;
}

void cHmMagicChantNormalBegin::init() {
    cHmMagicChantBase::init();
    mCameraTimer = 0.0f;
    if (mpMagChanPar != nullptr) {
        mIsLand = mpModel->getScrCollisionPtr()->isHitLand();
        if (mIsLand) {
            f32 frame = 0.0f;
            mpModel->setVelocity(MtVector3::AxisY * -10.0f);
            mpModel->setAcceleration(MtVector3::Zero);
            if (mpModel->isObjStatusOld(2)) {
                frame = mpModel->getMotionFrame(0);
            }
            if (mpHuman->getJob() == nHuman::JOB_ID_06) {
                u32 actNo = mpHuman->getActMgrPtr()->getActionNoOld();
                if (actNo == 0x2011) {
                    frame = 25.0f;
                }
            }
            mpModel->setDDOMotion(mpMagChanPar->mChantMot + 0x400, false, 0, 5.0f, frame, 1.0f);
        } else {
            f32 frame = 0.0f;
            u32 landAct = mpHuman->getActMgrPtr()->getActionNo();
            if (mpHuman->getJob() == nHuman::JOB_ID_06) {
                s32 count = mpHuman->mpJob06->getAirChantCount();
                mpHuman->mpJob06->addgeAirChantCount();
                mJumpParamCtrl.initializeY(mpHuman, 1, 3);
                if (count >= 2) {
                    for (s32 i = 0; i < count; i++) {
                        mJumpParamCtrl.addInitialize(mpHuman, 1, 7, true);
                    }
                }
                landAct++;
                frame = 34.0f;
            } else if (mpHuman->getJob() == nHuman::JOB_ID_04) {
                s32 count = mpHuman->mpJob04->getAirChantCount();
                mpHuman->mpJob04->addgeAirChantCount();
                mJumpParamCtrl.initializeY(mpHuman, 1, 1);
                if (count >= 2) {
                    for (s32 i = 0; i < count; i++) {
                        mJumpParamCtrl.addInitialize(mpHuman, 1, 8, true);
                    }
                }
            }
            mpModel->setDDOMotion(mpParam->getUParam1(), false, 0, 5.0f, frame, 1.0f);
            mJumpParamCtrl.updateParam(mpHuman);
            mpModel->getActionRequestPtr()->setLandAction(landAct);
        }
    }
    if (mpHuman->isMyPlayer()) {
        turnPlayerToCamera();
    }
    mpHuman->setIsLockOnTarget(false);
    if (mpHuman->isMyPlayer()) {
        u32 beforeAct = mpHuman->getActMgrPtr()->getActionNoOld();
        if (beforeAct == 0x2011) {
            mpHuman->getLockOnTargetMgrPtr()->setActive(true);
            mpHuman->getLockOnTargetMgrPtr()->init(1, false, nGUIAim::TARGET_MARKER_TYPE_MAGIC, nDDOModel::TYPE_ATTACK);
            mIsUseLockon = mpHuman->isUseLockOn();
        }
    }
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

void cHmMagicChantNormalBegin::move() {
    mpModel->mObjStatus |= 0x100;
    if (mIsLand) {
        mpModel->mObjStatus |= 1;
    } else {
        mpModel->mObjStatus |= 2;
        mJumpParamCtrl.updateParam(mpHuman);
    }
    cHmMagicChant<cHumanActBase>::move();
    if (mpMagChanPar == nullptr) {
        return;
    }
    if (mpModel->isMaster()) {
        updateCamera();
        if (!mIsLand) {
            cContextPlayerInfo* pPlInfo = mpHuman->getContextPlayerInfo();
            if (pPlInfo != nullptr && pPlInfo->isStaminaEmpty()) {
                mpHuman->setStopStaminaRecoverFlg(true);
                mpModel->getActionRequestPtr()->setLandAction(nHuman::ACT_STAMINA_OUT_LAND);
                mpModel->getActionRequestPtr()->setFallAction(nHuman::ACT_FALL);
                mpModel->getActionRequestPtr()->reqFallAction();
                return;
            }
        }
    }
    if (mpHuman->getJob() == nHuman::JOB_ID_06) {
        if (mpHuman->getChargeCtrlPtr()->getNowChargeLevel() == mpHuman->getChargeCtrlPtr()->getMaxChargeLevel() && mpMagChanPar->mIsCanMove && mIsLand) {
            mpHuman->getActionRequestPtr()->setEndAction(static_cast<u32>(mpParam->getFParam0()));
            mpHuman->getActionRequestPtr()->reqEndAction();
        }
    }
}

__attribute__((weak)) void cHmMagicChant<cHumanActBase>::move() {
    DDON_STUB("cHmMagicChant<cHumanActBase>::move")
    /* stub */
}

__attribute__((weak)) void cHmMagicChant<cHumanActBase>::updateCamera() {
    DDON_STUB("cHmMagicChant<cHumanActBase>::updateCamera")
    /* stub */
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

void cHmMagicChant<cHumanActBase>::final() {
    this->::cHumanActBase::final();
    if (this->mpEfcHandleSkill != nullptr) {
        static_cast<sEffectExt*>(::sEffect::getInstance())->::sEffectExt::endEffect(this->mpEfcHandleSkill, 2u);
        this->mpEfcHandleSkill = nullptr;
    }
    this->mprEpvSkill = this->mprEpvCmn;
}

MtObject* cHmMagicChantNormalPreShot::MyDTI::newInstance() const {
    return new (16u) cHmMagicChantNormalPreShot;
}

__attribute__((weak)) void cHmMagicChantNormalPreShot::init() {
    DDON_STUB("cHmMagicChantNormalPreShot::init")
    /* stub */
}

cpLockOn::cLockOnTarget* cHmMagicChant<cHumanActBase>::getLockonTarget(f32 range, f32 angle) {
    cpLockOn::cLockOnTarget* plock = nullptr;
    cContextCharacter* pConChar = mpHuman->getContext();
    if (pConChar != nullptr) {
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
        MtVector3 cameraVec = (pCamera->getTargetPos() - pCamera->getCameraPos()).normalize();
        MtTypedStorageArray<cpLockOn::cLockOnTarget, 32> anyTarget;
        plock = sLockOnManager::getInstance()->getMagicTarget(mpHuman, cameraVec, mpHuman->getWorldPos() + MtVector3(0.0f, 150.0f, 0.0f), range, cos(angle * 0.0174532942f), nullptr, &anyTarget, 0);
        if (plock != nullptr) {
            if (mpHuman->isPlayer() && mpHuman->getLockOnTargetMgrPtr() != nullptr) {
                if (mpHuman->getLockOnTargetMgrPtr()->isActive()) {
                    mpHuman->getLockOnTargetMgrPtr()->add(plock, true);
                }
            }
            mIsLockonPos = plock->mPos;
            mpHuman->setCameraExPos(mIsLockonPos);
        }
    }
    return plock;
}

void cHmMagicChantNormalPreShot::move() {
    if (mIsLand) {
        mpModel->mObjStatus |= 1;
    } else {
        mpModel->mObjStatus |= 2;
        mJumpParamCtrl.updateParam(mpHuman);
    }
    mpModel->mObjStatus |= 0x2000;
    cHmMagicChant<cHumanActBase>::move();
    if (!mpMagChanPar) {
        return;
    }
    if (!mpModel->isMaster()) {
        return;
    }
    if (mpModel->isPlayer() && mpMagChanPar->mShotCameraNumber != 0xffffffff) {
        static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(mpMagChanPar->mShotCameraNumber, mpHuman, false);
    }
    if (nHumanActUtility::cheakSequence(*mpHuman, 9, 1, MOT_BASE) || mpHuman->getMotionFrame(MOT_BASE) >= mpMagChanPar->mShlBornFrame) {
        mpHuman->getActionRequestPtr()->requestAction(mpHuman->getActMgrPtr()->getActionNo() + 1);
        if (mpHuman->isPlayer()) {
            if (mpMagChanPar->mIsUseAutoRock && mIsUseLockon) {
                if (!mpHuman->isLockOnTarget()) {
                    cpLockOn::cLockOnTarget* pLock = getLockonTarget(mpMagChanPar->mAutoRockRange, mpMagChanPar->mAutoRockAngle);
                    if (pLock) {
                        mpModel->setTargetPos(pLock->mPos);
                        mpHuman->setCameraExPos(pLock->mPos);
                    }
                } else {
                    cGeneralPoint* pLock = mpHuman->getMagicTarget();
                    if (pLock) {
                        mpModel->setTargetPos(pLock->mPos);
                        mpHuman->setCameraExPos(pLock->mPos);
                    }
                }
            }
        } else {
            mpModel->getShlShotCtrlPtr()->updateTargetFromPawnTarget();
        }
    }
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

MtObject* cHmMagicChantNormalShot::MyDTI::newInstance() const {
    return new (16u) cHmMagicChantNormalShot;
}

void cHmMagicChantNormalShot::preInit() {
    if (mpModel->isHuman()) {
        uHuman* pHu = static_cast<uHuman*>(mpModel);
        if (pHu->getJob() == nHuman::JOB_ID_06) {
            pHu->setMgcAdjust(pHu->mpChantCommand->getBounusAtkRate());
            pHu->mpChantCommand->cleanBounusAtkRate();
            const cActParam* pActParam = mpActMgr->getActParam_PreInit();
            if (pActParam != nullptr && pHu->getMagicChantParam() != nullptr) {
                cMagicChantParam* pParam = pHu->getMagicChantParam()->getData(pActParam->getUParam0());
                if (pParam != nullptr) {
                    pHu->addHealHate(pParam->mAddHealHate);
                }
            }
        }
    }
}

__attribute__((weak)) void cHmMagicChantNormalShot::ShlInit() {
    DDON_STUB("cHmMagicChantNormalShot::ShlInit")
    /* stub */
}

MtVector3 cHmMagicChant<cHumanActBase>::getDefaultGroundPos() {
    sCollision::Param Param(0x7fffffff, 0x3fffffff, nullptr, 0, 10, nullptr, true, 1, 0, true);
    Param.setCollisionTarget(1, 0x20070101, 1, true);
    sCollision::TriangleInfo HitInfo;
    MtLineSegment sg;
    MtVector3 base = mpHuman->getWorldPos();
    MtVector3 tpos;
    if (mpMagChanPar != nullptr) {
        MtMatrix offsetMat = mpMagChanPar->mNoneLockOnPos;
        if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
            offsetMat = mpMagChanPar->mNoneLockOnPosNext;
        }
        offsetMat.mulMatrix(mpModel->getWorldMatrix(-1));
        tpos = offsetMat.m[3];
    } else {
        MtMatrix offsetMat = MtMatrix::Identity;
        offsetMat.mulMatrix(mpModel->getWorldMatrix(-1));
        tpos = offsetMat.m[3];
    }
    sg.p0 = base + MtVector3(0.0f, 300.0f, 0.0f);
    sg.p1 = tpos + MtVector3(0.0f, 300.0f, 0.0f);
    if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &HitInfo, Param)) {
        MtVector3 vec = (tpos - base).normalizeFast();
        f32 aimheight = mpHuman->getComAdjustParam(107);
        HitInfo.hit_pos.y = 0.0f;
        tpos = HitInfo.hit_pos - vec * aimheight;
    }
    MtVector3 shotUpBasePos;
    MtVector3 shotUpTopPos;
    MtVector3 shotUpUnderPos;
    sg.p1 = tpos + MtVector3(0.0f, 300.0f, 0.0f);
    sg.p0 = sg.p1;
    sg.p1.y += -1000.0f;
    tpos = sg.p1;
    if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &HitInfo, Param)) {
        tpos = HitInfo.hit_pos;
        if (mpHuman->getJob() == nHuman::JOB_ID_06) {
            mpHuman->mpJob06->setDir(MtVector3(HitInfo.hit_plane.normal));
        }
    }
    return tpos;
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

void cHmMagicChantNormalShot::move() {
    if (!mIsLand) {
        if (!nHumanActUtility::cheakSequence(*mpHuman, 10, 1, MOT_BASE)) {
            if (mpHuman->getJob() == nHuman::JOB_ID_06) {
                u32 nowActNo = mpHuman->getActMgrPtr()->getActionNo();
                if (nowActNo == 0x2003 || nowActNo == 0x2005) {
                    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) == 1) {
                        mJumpParamCtrl.initialize(mpHuman, nHuman::JPTB_BANK_JOB, 2, true);
                    }
                    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(1) > 0) {
                        setLandAction(nHuman::ACT_VERTICAL_LAND);
                    }
                }
            }
            mJumpParamCtrl.updateParam(mpHuman);
        } else if (!mChangeGravityFlg) {
            mpModel->setAcceleration(MtVector3::AxisY * -1.0f);
            mChangeGravityFlg = true;
        }
        mpModel->mObjStatus |= 2;
    } else {
        mpModel->mObjStatus |= 1;
    }
    mpModel->mObjStatus |= 0x2000;
    cHmMagicChant<cHumanActBase>::move();
    if (mpMagChanPar == nullptr) {
        return;
    }
    if (mpHuman->isMyPlayer()) {
        if (mpHuman->getJob() == nHuman::JOB_ID_04) {
            if (mMotionNext) {
                static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(13, mpHuman, false);
            } else {
                static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(12, mpHuman, false);
            }
        } else if (mpMagChanPar->mShotCameraNumber != 0xffffffff) {
            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(mpMagChanPar->mShotCameraNumber, mpHuman, false);
        }
        mpHuman->setCameraExPos(mpModel->getContextInterface().getTargetPos());
    }
    switch (mRno0) {
    case 0:
        if (!mpMagChanPar->mIsMotLoop) {
            magicEnd();
            break;
        }
        timer -= mpModel->getDeltaTime();
        if (timer <= 0.0f) {
            if ((mpMagChanPar->mEndType & 2) && !mpHuman->isShotDead()) {
                break;
            }
            ++mRno0;
        }
        break;
    case 1:
        mpModel->getChargeCtrlPtr()->endCharge();
        if (mIsLand) {
            if (!mMotionNext && mpParam->getFParam0() > 0.0f && mpParam->getFParam1() > 0.0f) {
                mpModel->setDDOMotion(static_cast<u32>(mpParam->getFParam0()), true, 0, -1.0f, 0.0f, 1.0f);
            } else {
                setMagicMotion(0x400, false);
            }
        } else {
            if (!mMotionNext && mpParam->getFParam0() > 0.0f && mpParam->getFParam1() > 0.0f) {
                mpHuman->setDDOMotion(static_cast<u32>(mpParam->getFParam1()), false, 0, -1.0f, 0.0f, 1.0f);
            } else {
                mpHuman->setDDOMotion(mpParam->getUParam1(), false, 0, -1.0f, 0.0f, 1.0f);
            }
        }
        ++mRno0;
        break;
    case 2:
        magicEnd();
        break;
    }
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

MtObject* cHmMagicChantWalk::MyDTI::newInstance() const {
    return new (16u) cHmMagicChantWalk;
}

void cHmMagicChantWalk::init() {
    cHmMagicChant<cHumanCustomBase>::init();
    mpModel->setVelocity(MtVector3::AxisY * -10.0f);
    mpModel->setAcceleration(MtVector3::Zero);
    if (mpParam->getFParam0() > 0.0f) {
        LoadCustomSkillResouce(static_cast<u32>(mpParam->getFParam0()));
    } else {
        mSkillLv = nHuman::HM_SKILL_LV_01;
    }
    mIsUseLockon = mpHuman->isUseLockOn();
    if (mpMagChanPar) {
        u32 MotNo = mpMagChanPar->mChantMot + 0x400;
        uModel::Motion* pMot = mpHuman->getMotion(MOT_BASE);
        u32 attr = 0;
        f32 frame = 0.0f;
        f32 motspeed = 0.0f;
        if (pMot->getMotionNo() != 0xffff) {
            attr = pMot->getAttr();
            frame = pMot->getFrame();
            motspeed = pMot->getSpeed();
        }
        mpModel->setDDOMotion(MotNo, false, attr, 16.0f, frame, motspeed);
    }
    mTopAct = 0;
    mBotAct = 0;
    uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
    if (pCamera) {
        mOldAngle = pCamera->getAngleY();
    } else {
        mOldAngle = mpModel->getAngle().y;
    }
    mBeforeAct = 0.0f;
    mIsMove = false;
    if (mpHuman->isLockOnTarget()) {
        mpLockTarget = mpHuman->getMagicTarget();
        if (mpLockTarget) {
            cGeneralPoint setLockPoint = *mpLockTarget.get();
            cpLockOn::cLockOnTarget* pLock = sLockOnManager::getInstance()->getLockOnTarget(setLockPoint.getDDOModelOwner());
            if (pLock) {
                mIsLockonTargetNow = true;
                mIsLockonTargetOld = true;
            }
        }
    }
    if (mpHuman->isMyPlayer()) {
        u32 beforeAct = mpHuman->getActMgrPtr()->getActionNoOld();
        if (beforeAct == 0x2011) {
            mpHuman->getLockOnTargetMgrPtr()->setActive(true);
            mpHuman->getLockOnTargetMgrPtr()->init(1, false, nGUIAim::TARGET_MARKER_TYPE_MAGIC, nDDOModel::TYPE_ATTACK);
            mIsUseLockon = mpHuman->isUseLockOn();
        }
    }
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

MtObject* cHmFreeMagic::MyDTI::newInstance() const {
    return new (16u) cHmFreeMagic;
}

void cHmFreeMagic::init() {
    mAimPos = MtVector3::Zero;
    mOldCameraVec = MtVector3::Zero;
    mIsMove = false;
    mIsFirstRecv = false;
    mIsTopUpdate = false;
    mIsTopActReq = false;
    mIsTopActEnd = false;
    mIsCustomBegin = false;
    mIsShotRsv = false;
    mCustomBeginTime = 0.0f;
    mMoveRadian = 0.0f;
    mBotMot = 0;
    mBotAct = 0;
    mTopActReqNo = TOP_MAGIC_ACT_WAIT;
    mTurnType = MGC_TURN_LEFT;
    mOldAngle = 0.0f;
    mTopRoutine = 0;
    mTopRoutine2 = 0;
    mTurnNow = 0.0f;
    mTurnResult = MtVector3::Zero;
    mShlSetFrame = 0.0f;
    mShlSetLv = 0;
    mShlSetRoutine = SHL_SET_END;
    mShlSetNum = 0;
    mShotNum = 0;
    mTopActNo = TOP_MAGIC_ACT_WAIT;
    mTopActNoOld = TOP_MAGIC_ACT_WAIT;
    mShotTimer = 0.0f;
    mLockCameraNo = 0;
    mNonLockCameraNo = 0;
    mLockFollowCameraNo = 0;
    mWaitTopMot = 0;
    mShotTopMot = 0;
    mWaitBotMot = 0;
    mWalkF_BotMot = 0;
    mWalkB_BotMot = 0;
    mWalkL_BotMot = 0;
    mWalkR_BotMot = 0;
    mTurnL_BotMot = 0;
    mTurnR_BotMot = 0;
    mShotBotMot = 0;
    mMoveSpd = 0.0f;
    mShotInterval = 0.0f;
    mShotShlGroup = 0;
    mShotShlIndex = 0;
    mStartTopRotFrame = 0.0f;
    mIsStartTopRot = false;
    mIsLockShot = false;
    cHmMagicChant<cHumanCustomBase>::init();
    paramInit();
    if (mpParam->getFParam0() > 0.0f) {
        LoadCustomSkillResouce(static_cast<u32>(mpParam->getFParam0()));
    } else {
        mSkillLv = nHuman::HM_SKILL_LV_01;
    }
    mpHuman->getLockOnTargetMgrPtr()->setActive(true);
    mpHuman->getLockOnTargetMgrPtr()->init(1, false, nGUIAim::TARGET_MARKER_TYPE_MAGIC, nDDOModel::TYPE_ATTACK);
    mAimPos = MtVector3::Zero;
    if (!mpHuman->isMaster()) {
        MtVector3 vecZ = mpHuman->getWorldMatrix(-1).m[2].normalizeFast();
        mAimPos = mpHuman->getWorldPos() + vecZ * 3000.0f;
        mAimPos.y += 100.0f;
    }
    if (!mpHuman->isMaster()) {
        mpHuman->getSlavePtr()->setMoveMaxSpeed(30.0f);
        mpHuman->getSlavePtr()->setMoveMinSpeed(5.0f);
    }
    mpHuman->setBowUpperEnable(true);
    mBotAct = 0;
    mShlSetRoutine = SHL_SET_END;
    mShlSetFrame = 0.0f;
    mShlSetNum = 0;
    mShlSetLv = 0;
    mTopActNo = TOP_MAGIC_ACT_WAIT;
    mpHuman->setDDOMotion(MOT_BLEND1, mWaitTopMot, false, 0, 15.0f, 0.0f, 1.0f);
    mpHuman->setDDOMotion(MOT_BASE, mWaitBotMot, false, 0, 15.0f, 0.0f, 1.0f);
    mTurnNow = mpHuman->getAngle().y;
    uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
    if (pCamera) {
        MtVector3 dir = nDDOMath::normalizeOwnerXZ(pCamera->getWorldTargetPos() - pCamera->getWorldPos(), *mpModel);
        f32 an = nDDOMath::calcAngle(dir, MtVector3(mpModel->getWorldMatrix(-1).m[2].normalizeFast()));
        mpModel->mpRotateCtrl->setFinalDir(dir, -1.0f);
    }
}

__attribute__((weak)) void cHmFreeMagic::move() {
    DDON_STUB("cHmFreeMagic::move")
    /* stub */
}

void cHmFreeMagic::checkTopAct() {
    mIsTopUpdate = false;
    if (mIsTopActReq) {
        setTopAction(mTopActReqNo);
        mIsTopActReq = false;
    }
    if (!mpHuman->isMaster() && mpHuman->isBowUpActUpdate()) {
        mIsFirstRecv = true;
        nHumanBow::stNetData data = mpHuman->popBowUpNetData();
        if (mTopActNoOld != data.mActNo) {
            setTopAction(static_cast<TOP_ACT_NO>(data.mActNo));
        }
    }
    for (u32 i = 0; i < TOP_CHECK_NUM; i++) {
        if (!mpHuman->isMaster() && !mTopCheckTbl[i].isCheckSlave) {
            continue;
        }
        bool isCheck = false;
        if (mTopActTbl[mTopActNo].checkActBit & (1 << i)) {
            isCheck = true;
        } else if (mTopActTbl[mTopActNo].cancelActBit & (1 << i)) {
            uModel::Motion* pMot = mpHuman->getMotion(MOT_BASE);
            u32 seq = pMot->getSequence(1);
            if (mTopCheckTbl[i].cancelSeq == 0xffff || (seq & (1 << mTopCheckTbl[i].cancelSeq))) {
                isCheck = true;
            }
        }
        if (isCheck && (this->*mTopCheckTbl[i].pCheckFunc)()) {
            setTopAction(mTopCheckTbl[i].actNo);
            break;
        }
    }
}

void cHmFreeMagic::moveTopAct() {
    if (mIsTopUpdate) {
        if (mTopActTbl[mTopActNo].pInitFunc != nullptr) {
            (this->*mTopActTbl[mTopActNo].pInitFunc)();
        }
        if (mpHuman->isMaster()) {
            mpHuman->pushBowUpNetData(getNetDataUp());
        }
    }
    (this->*mTopActTbl[mTopActNo].pMoveFunc)();
    shlSetMove();
}

void cHmFreeMagic::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mAimPos.x = offset.x + mAimPos.x;
    mAimPos.y = offset.y + mAimPos.y;
    mAimPos.z = offset.z + mAimPos.z;
    mIsLockonPos.x = offset.x + mIsLockonPos.x;
    mIsLockonPos.y = offset.y + mIsLockonPos.y;
    mIsLockonPos.z = offset.z + mIsLockonPos.z;
}

void cHmFreeMagic::final() {
    mpHuman->setBowUpperEnable(false);
    mpHuman->setDDOMotion(MOT_BLEND1, 0xffff, true, 0, -1.0f, 0.0f, 1.0f);
    mpHuman->setMotionBlendRate(MOT_BLEND1, 0.0f);
    mpHuman->getLockOnTargetMgrPtr()->setActive(true);
    mpHuman->setUseLockOn(mIsUseLockon);
    if (mpLockTarget.mpPtr != nullptr) {
        mpHuman->setIsLockOnTarget(true);
        mpHuman->setMagicTarget(mpLockTarget);
    } else {
        mpHuman->setIsLockOnTarget(false);
    }
    cHmMagicChant<cHumanCustomBase>::final();
    mpHuman->resetCstmMotionList();
    clearLockGUI();
    if (mpHuman->getJob() == nHuman::JOB_ID_06) {
        mpHuman->mpJob06->setIceShotBeforeLockMode(mIsUseLockon);
        mpHuman->mpJob06->setBeforeMagicTarget(mpLockTarget);
        mpHuman->mpJob06->killAimEffect();
    }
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

void cHmFreeMagic::selectTarget() {
    if (mpHuman->isMyPlayer()) {
        if (!mIsLockonTargetNow) {
            uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
            if (pCamera) {
                MtVector3 shotdir = pCamera->getWorldTargetPos() - pCamera->getWorldPos();
                if (shotdir.lengthSq() > 0.001f) {
                    mAimPos = pCamera->getCameraPos() + shotdir * 2000.0f;
                }
                if (mpHuman->getObjCollisionPtr()) {
                    MtLineSegment sg;
                    sg.p0 = pCamera->getCameraPos();
                    sg.p1 = sg.p0 + (pCamera->getWorldTargetPos() - pCamera->getWorldPos()).normalize() * 1500.0f;
                    MtVector3 retpos = MtVector3::Zero;
                    MtVector3 retnormalpos = MtVector3::Zero;
                    MtTypedStorageArray<cpLockOn::cLockOnTarget, 32> around;
                    getLockonAroundTarget(1500.0f, &around);
                    for (u32 i = 0; i < around.length(); i++) {
                        if (around[i] && around[i]->getDDOModelOwner() && around[i]->getDDOModelOwner()->getObjCollisionPtr()) {
                            if (around[i]->getDDOModelOwner()->getObjCollisionPtr()->findIntersect(sg, 4, retpos, retnormalpos)) {
                                mAimPos = retpos;
                                break;
                            }
                        }
                    }
                }
            }
        } else {
            mAimPos = mIsLockonPos;
        }
        mpHuman->setBowNetAimPos(mAimPos);
    } else if (mpHuman->isPlayer() && mIsFirstRecv) {
        mAimPos = mpHuman->getBowNetAimPos();
    } else if (mpHuman->isPawn() || mpHuman->isNpc() || mpHuman->isHumanEnemy()) {
        if (mpHuman->isMaster() || mIsFirstRecv) {
            mAimPos = mpHuman->getBowNetAimPos();
        }
    }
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

void cHmFreeMagic::magicCameraSelect() {
    if (mpModel->isMyPlayer()) {
        if (mpHuman->getInputPtr()->mBtnInfo.trg.lockMode) {
            if (mIsUseLockon) {
                mIsUseLockon = false;
                mpLockTarget = nullptr;
                mIsDeletePoint = true;
                mIsLockonTargetNow = false;
                mIsLockonTargetOld = false;
            } else {
                mIsUseLockon = true;
                mpHuman->getLockOnTargetMgrPtr()->init(1, false, nGUIAim::TARGET_MARKER_TYPE_MAGIC, nDDOModel::TYPE_ATTACK);
                mpHuman->getLockOnTargetMgrPtr()->setActive(true);
                mIsDeletePoint = false;
            }
        }
        if (!mIsUseLockon) {
            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(mNonLockCameraNo, mpModel, false);
        } else if (mIsLockonTargetNow) {
            mpHuman->mpJob06->killAimEffect();
            if (mIsLockonTargetNow) {
                if (mIsUseTrackingCamera) {
                    static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(mLockCameraNo, mpModel, false);
                    mIsUseTrackingCamera = false;
                } else {
                    static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(mLockFollowCameraNo, mpModel, false);
                }
            } else {
                static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(mNonLockCameraNo, mpModel, false);
            }
        } else {
            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(mNonLockCameraNo, mpModel, false);
        }
    } else if (mpModel->isPawn() && mpModel->isMaster()) {
        MtVector3 dir = mpModel->getTargetPos() - mpModel->mPos;
        if (dir.length() > 0.001f) {
            mpModel->mpRotateCtrl->setFinalDir(dir, 0.087266475f);
        }
    } else if (mpModel->isNpc() && mpModel->isMaster()) {
        MtVector3 dir = mpModel->getTargetPos() - mpModel->mPos;
        if (dir.length() > 0.001f) {
            mpModel->mpRotateCtrl->setFinalDir(dir, 0.087266475f);
        }
    }
}

void cHmFreeMagic::setShl() {
    mprEpvSkill = mpHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(mpHuman->getCustomEffectEpvIndex(mCustomSkillID)));
    if (!mprEpvSkill) {
        mprEpvSkill = mprEpvCmn;
    }
    if (!mpMagChanPar) {
        return;
    }
    
    cpShlShotCtrl::cShlShotReqInfo info;
    u32 group = 0;
    u32 index = 0;
    if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
        group = mpMagChanPar->mShlGroupNumberNext;
        index = mpMagChanPar->mShlIndexNumberNext;
    } else {
        group = mpMagChanPar->mShlGroupNumber;
        index = mpMagChanPar->mShlIndexNumber;
    }
    
    MtVector3 setPos;
    MtVector3 setDir;
    MtVector3 targetPos = mpModel->getTargetPos();
    {
        MtMatrix mat;
        MtMatrix offsetMat;
        mat = mpModel->getWorldMatrix(-1);
        offsetMat = mpMagChanPar->mShotPosOffset;
        offsetMat.mulMatrix(mat);
        setPos = offsetMat.m[3];
        setDir = offsetMat.m[2].normalizeFast();
    }
    
    if (mpHuman->isMaster()) {
        if (mIsLockShot) {
            info.mPos = setPos;
            info.mDirection = setDir;
            info.mShotGroup = group;
            info.mShotIndex = index;
            info.addShotSts(cpShlShotCtrl::SHL_NET_FILTER_LOCKON);
            if (mpMagChanPar->mShotOption & 1) {
                info.mTargetPos = targetPos;
                MtVector3 dir = targetPos - setPos;
                f32 length = dir.length();
                if (length < 0.001f) {
                    dir = setDir;
                }
                info.mDirection = dir.normalize();
                info.addShotSts(cpShlShotCtrl::SHL_NET_STS_TARGET_POS);
            }
            if (mpMagChanPar->mShotOption & 2) {
                info.mIsCalcDirTargetPos = true;
            }
            info.mTargetUId = mpModel->getShlShotCtrlPtr()->getTargetUId();
            info.mLockOnIndex = mpModel->getShlShotCtrlPtr()->getLockOnIndex();
        } else {
            MtLineSegment ls;
            ls.p0 = setPos;
            ls.p1 = setPos;
            sCollision::TriangleInfo triInfo;
            sCollision::Param param(0x7fffffff, 0x3fffffff, nullptr, 0, 10, nullptr, true, 1, 0, true);
            param.setCollisionTarget(1, 0x20070101, 1, true);
            if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(ls, false, &triInfo, param)) {
                ls.p1 = triInfo.hit_pos;
            }
            info.mPos = ls.p1;
            info.mDirection = setDir;
            info.addShotSts(cpShlShotCtrl::SHL_NET_FILTER_DIR);
            info.mShotGroup = group;
            info.mShotIndex = index;
        }
    } else {
        if (targetPos.x != MtVector3::Zero.x || targetPos.y != MtVector3::Zero.y || targetPos.z != MtVector3::Zero.z) {
            info.mPos = setPos;
            info.mDirection = mAimPos;
            info.mShotGroup = group;
            info.mShotIndex = index;
            if (mpMagChanPar->mShotOption & 1) {
                info.mTargetPos = mAimPos;
                MtVector3 dir = mAimPos - setPos;
                f32 length = dir.length();
                if (length < 0.001f) {
                    dir = setDir;
                }
                info.mDirection = dir.normalize();
            }
            if (mpMagChanPar->mShotOption & 2) {
                info.mIsCalcDirTargetPos = true;
            }
            info.mLockOnIndex = mpHuman->getContextInterface().getShlLockOnId(0);
        } else {
            info.mPos = setPos;
            info.mDirection = mAimPos;
            info.mShotGroup = group;
            info.mShotIndex = index;
            if (mpMagChanPar->mShotOption & 1) {
                info.mTargetPos = mAimPos;
                MtVector3 dir = mAimPos - setPos;
                f32 length = dir.length();
                if (length < 0.001f) {
                    dir = setDir;
                }
                info.mDirection = dir.normalize();
            }
        }
    }
    
    if (mpHuman->isMyPlayer() && !mIsLockShot) {
        if (mpHuman->isMyPlayer() && mpHuman->getJob() == nHuman::JOB_ID_06) {
            nDDOUtility::requestOnTutorialFlg(86);
        }
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
        if (pCamera) {
            bool isEndDir = false;
            MtVector3 shotdir = pCamera->getWorldTargetPos() - pCamera->getWorldPos();
            if (mpHuman->getObjCollisionPtr()) {
                MtLineSegment sg;
                sg.p0 = pCamera->getWorldPos();
                sg.p1 = sg.p0 + shotdir.normalize() * 1500.0f;
                MtVector3 retpos = MtVector3::Zero;
                MtVector3 retnormalpos = MtVector3::Zero;
                MtTypedStorageArray<cpLockOn::cLockOnTarget, 32> around;
                getLockonAroundTarget(1500.0f, &around);
                if (around.length()) {
                    for (u32 i = 0; i < around.length(); ++i) {
                        if (around[i] && around[i]->getDDOModelOwner() && around[i]->getDDOModelOwner()->getObjCollisionPtr()) {
                            if (around[i]->getDDOModelOwner()->getObjCollisionPtr()->findIntersect(sg, 4, retpos, retnormalpos)) {
                                shotdir = retpos - info.mPos;
                                if (shotdir.length() > 200.0f) {
                                    shotdir = shotdir.normalize();
                                    info.mDirection = shotdir;
                                    isEndDir = true;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            if (static_cast<u32>(isEndDir) == 0) {
                shotdir = pCamera->getWorldTargetPos() + shotdir.normalize() * 1500.0f - info.mPos;
                if (shotdir.lengthSq() > 0.001f) {
                    shotdir = shotdir.normalize();
                    info.mDirection = shotdir;
                }
            }
        }
    }
    if ((mpMagChanPar->mEndType & 2) || mpHuman->getJob() == nHuman::JOB_ID_04) {
        info.setNotifyDelete(true, mpHuman->getActMgrPtr()->getActionNo());
    }
    if (mpHuman->getJob() == nHuman::JOB_ID_06 && mpModel->isMaster()) {
        MtVector3 dir = nDDOMath::normalizeOwnerXZ(info.mPos - setPos, *mpModel);
        mpHuman->mpRotateCtrl->setFinalDir(dir, 0.3490659f);
    }
    info.copySharedUID(mpHuman->getObjCollisionPtr());
    mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
}

void cHmFreeMagic::initTop_Wait() {
    mpHuman->setDDOMotion(MOT_BLEND1, mWaitTopMot, false, 1u, 15.0f, 15.0f, 1.0f);
}

void cHmFreeMagic::initTop_PreShot() {
    mShotTimer = 0.0f;
    mpHuman->setDDOMotion(MOT_BLEND1, mShotTopMot, false, 1, 15.0f, 0.0f, 1.0f);
    mIsLockShot = false;
    if (mpHuman->isPlayer()) {
        if (mpModel->isMaster()) {
            mpModel->setTargetPos(MtVector3(0.0f, 0.0f, 0.0f));
            if (mpMagChanPar->mIsUseAutoRock && mIsUseLockon) {
                cGeneralPoint* pLock;
                if (mpHuman->isLockOnTarget()) {
                    pLock = mpHuman->getMagicTarget();
                } else {
                    pLock = getLockonTarget(mpMagChanPar->mAutoRockRange, 72.0f);
                }
                if (pLock != nullptr) {
                    mpModel->setTargetPos(pLock->mPos);
                    mIsLockonPos = pLock->mPos;
                    mpHuman->setCameraExPos(pLock->mPos);
                    if (mpModel->getShlShotCtrlPtr() != nullptr && pLock->getDDOModelOwner() != nullptr) {
                        mpModel->getShlShotCtrlPtr()->setTargetUId(pLock->getDDOModelOwner()->getUnitParam());
                        mpModel->getShlShotCtrlPtr()->setLockOnIndex(pLock->mObjectID);
                    }
                    mIsLockShot = true;
                }
            }
        }
    } else {
        mIsLockShot = true;
        mpModel->getShlShotCtrlPtr()->updateTargetFromPawnTarget();
        uBaseModel* pUnit = sSetManager::getInstance()->getLayoutUnit(mpModel->getShlShotCtrlPtr()->getTargetUId());
        if (pUnit != nullptr && pUnit->isEnable()) {
            uDDOModel* pTgt = static_cast<uDDOModel*>(pUnit);
            mpModel->setTargetPos(pTgt->getWorldPos());
            if (pTgt->getLockOnPtr() != nullptr) {
                cpLockOn::cLockOnTarget* t_lock = pTgt->getLockOnPtr()->getLockOnTarget(mpModel->getShlShotCtrlPtr()->getLockOnIndex());
                if (t_lock != nullptr) {
                    mpModel->setTargetPos(t_lock->mPos);
                }
            }
        }
    }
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

void cHmFreeMagic::finalTop_Wait() {
    mpHuman->getLockOnTargetMgrPtr()->setActive(true);
    mpHuman->setUseLockOn(mIsUseLockon);
    if (mpLockTarget.mpPtr != nullptr) {
        mpHuman->setIsLockOnTarget(true);
        mpHuman->setMagicTarget(mpLockTarget);
    } else {
        mpHuman->setIsLockOnTarget(false);
    }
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

const MtDTI& cHmMagicChantCustomBegin::getDTI() const {
    return cHmMagicChantCustomBegin::DTI;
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

__attribute__((weak)) MtVector3 cHmMagicChant<cHumanCustomBase>::aimShotCamera() {
    DDON_STUB("cHmMagicChant<cHumanCustomBase>::aimShotCamera")
    __builtin_unreachable();
}

const MtDTI& cHmMagicChantCustomNextChant::getDTI() const {
    return cHmMagicChantCustomNextChant::DTI;
}

const MtDTI& cHmMagicChantCustomPreShot::getDTI() const {
    return cHmMagicChantCustomPreShot::DTI;
}

const MtDTI& cHmMagicChantCustomShot::getDTI() const {
    return cHmMagicChantCustomShot::DTI;
}

const MtDTI& cHmMagicChantNormalBegin::getDTI() const {
    return cHmMagicChantNormalBegin::DTI;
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

MtVector3 cHmMagicChant<cHumanActBase>::aimShotCamera() {
    if (!mpHuman->isMyPlayer()) {
        return MtVector3::Zero;
    }
    f32 minRange = 0.0f;
    f32 maxRange = 0.0f;
    f32 now = 0.0f;
    if (mpMagChanPar != nullptr) {
        minRange = mpMagChanPar->mAimTargetSpotMinRange;
        maxRange = mpMagChanPar->mAimTargetSpotMaxRange;
    }
    uCameraGame* pCam = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
    if (pCam != nullptr) {
        const cCamExParam* pEx = pCam->getCamExParam();
        if (pEx != nullptr) {
            const cCamExParamTps* pParam = static_cast<const cCamExParamTps*>(pEx->cast(cCamExParamTps::DTI));
            if (pParam != nullptr) {
                f32 degree = pCam->getAngX() * -57.2957764f;
                f32 rate = 1.0f - (pParam->mAngLimitXMax + degree) / (pParam->mAngLimitXMax - pParam->mAngLimitXMin);
                now = minRange + (maxRange - minRange) * rate;
            }
        }
    }
    MtVector3 rangeVec = MtVector3::AxisZ;
    MtMatrix mat;
    uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
    rangeVec = pCamera->getTargetPos() - pCamera->getCameraPos();
    if (!nDDOMath::calcRotateVectorZY(mat, rangeVec, MtVector3::AxisY, MtVector3::AxisX, MtVector3::Zero)) {
        mat.identity();
    }
    rangeVec = mat.m[2];
    rangeVec = nDDOMath::normalizeOwnerXZ(rangeVec, *mpHuman);
    MtVector3 base = mpHuman->getWorldPos();
    MtVector3 tpos = base + rangeVec * now;
    sCollision::Param Param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
    Param.setCollisionTarget(1, 0x20070101, 1, true);
    sCollision::TriangleInfo HitInfo;
    MtLineSegment sg;
    sg.p0 = base + MtVector3(0.0f, 300.0f, 0.0f);
    sg.p1 = tpos + MtVector3(0.0f, 300.0f, 0.0f);
    if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &HitInfo, Param)) {
        MtVector3 vec = (tpos - base).normalizeFast();
        f32 aimheight = mpHuman->getComAdjustParam(107);
        tpos = HitInfo.hit_pos - vec * aimheight;
    }
    MtVector3 shotUpBasePos = tpos + MtVector3(0.0f, 300.0f, 0.0f);
    MtVector3 shotUpTopPos = shotUpBasePos;
    MtVector3 shotUpUnderPos = shotUpBasePos;
    sg.p1 = shotUpUnderPos;
    sg.p0 = shotUpTopPos;
    shotUpUnderPos.y -= 1000.0f;
    sg.p1.y = shotUpUnderPos.y;
    if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &HitInfo, Param)) {
        shotUpUnderPos = HitInfo.hit_pos;
        if (mpHuman->getJob() == nHuman::JOB_ID_06) {
            mpHuman->mpJob06->setDir(MtVector3(HitInfo.hit_plane.normal));
        }
    }
    return shotUpUnderPos;
}

const MtDTI& cHmMagicChantNormalPreShot::getDTI() const {
    return cHmMagicChantNormalPreShot::DTI;
}

const MtDTI& cHmMagicChantNormalShot::getDTI() const {
    return cHmMagicChantNormalShot::DTI;
}

const MtDTI& cHmMagicChantWalk::getDTI() const {
    return cHmMagicChantWalk::DTI;
}

const MtDTI& cHmFreeMagic::getDTI() const {
    return cHmFreeMagic::DTI;
}

__attribute__((weak)) MtVector3 cHmMagicChant<cHumanActBase>::getDirectionGroundPos() {
    DDON_STUB("cHmMagicChant<cHumanActBase>::getDirectionGroundPos")
    __builtin_unreachable();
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

__attribute__((weak)) void cHmMagicChant<cHumanActBase>::changeLockOnTarget() {
    DDON_STUB("cHmMagicChant<cHumanActBase>::changeLockOnTarget")
    /* stub */
}

void cHmMagicChant<cHumanActBase>::sortLockOnTargetLeft(MtTypedStorageArray<cpLockOn::cLockOnTarget, 32>* pAdr) {
    if (pAdr != nullptr) {
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
        if (pCamera != nullptr) {
            u32 num = pAdr->size();
            if (num != 0) {
                for (u32 i = num - 1; i != 0; i--) {
                    for (u32 j = i; j != 0; j--) {
                        cpLockOn::cLockOnTarget* pLock1 = (*pAdr)[j];
                        cpLockOn::cLockOnTarget* pLock2 = (*pAdr)[j - 1];
                        if (pLock1 == nullptr || pLock2 == nullptr) {
                            break;
                        }
                        MtVector3 lengthSq1 = pLock1->mPos.transform(pCamera->getViewMat()).transform(pCamera->getProjMat());
                        MtVector3 lengthSq2 = pLock2->mPos.transform(pCamera->getViewMat()).transform(pCamera->getProjMat());
                        if (!(lengthSq1.x < lengthSq2.x)) {
                            break;
                        }
                        cpLockOn::cLockOnTarget* pInsertLock = pLock1;
                        pAdr->erase(j);
                        pAdr->insert(pInsertLock, j - 1);
                        i = num;
                    }
                }
            }
        }
    }
}

MtVector3 cHmMagicChant<cHumanCustomBase>::getDirectionGroundPos() {
    sCollision::Param Param(0x7fffffff, 0x3fffffff, nullptr, 0, 10, nullptr, true, 1, 0, true);
    Param.setCollisionTarget(1, 0x20070101, 1, true);
    sCollision::TriangleInfo HitInfo;
    MtLineSegment sg;
    MtVector3 base = mpHuman->getWorldPos();
    MtVector3 tpos;
    MtMatrix offsetMat(MtMatrix::Identity);
    offsetMat.mulTranslate(MtVector3(0.0f, 0.0f, 500.0f));
    offsetMat.mulMatrix(mpModel->getWorldMatrix(-1));
    tpos = MtVector3(offsetMat.m[3]);
    sg.p0 = base + MtVector3(0.0f, 300.0f, 0.0f);
    sg.p1 = tpos + MtVector3(0.0f, 300.0f, 0.0f);
    if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &HitInfo, Param)) {
        MtVector3 vec = (tpos - base).normalizeFast();
        f32 aimheight = mpHuman->getComAdjustParam(107);
        tpos = HitInfo.hit_pos - vec * aimheight;
    }
    sg.p0 = sg.p1 = tpos + MtVector3(0.0f, 300.0f, 0.0f);
    sg.p1.y -= 1000.0f;
    tpos = sg.p1;
    if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &HitInfo, Param)) {
        tpos = HitInfo.hit_pos;
        if (mpHuman->getJob() == nHuman::JOB_ID_06) {
            mpHuman->mpJob06->setDir(HitInfo.hit_plane.normal);
        }
    }
    return tpos;
}

__attribute__((weak)) void cHmMagicChant<cHumanCustomBase>::changeLockOnTarget() {
    DDON_STUB("cHmMagicChant<cHumanCustomBase>::changeLockOnTarget")
    /* stub */
}

void cHmMagicChant<cHumanCustomBase>::sortLockOnTargetLeft(MtTypedStorageArray<cpLockOn::cLockOnTarget, 32>* pAdr) {
    if (pAdr != nullptr) {
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
        if (pCamera != nullptr) {
            u32 num = pAdr->size();
            if (num != 0) {
                for (u32 i = num - 1; i != 0; i--) {
                    for (u32 j = i; j != 0; j--) {
                        cpLockOn::cLockOnTarget* pLock1 = (*pAdr)[j];
                        cpLockOn::cLockOnTarget* pLock2 = (*pAdr)[j - 1];
                        if (pLock1 == nullptr || pLock2 == nullptr) {
                            break;
                        }
                        MtVector3 lengthSq1 = pLock1->mPos.transform(pCamera->getViewMat()).transform(pCamera->getProjMat());
                        MtVector3 lengthSq2 = pLock2->mPos.transform(pCamera->getViewMat()).transform(pCamera->getProjMat());
                        if (!(lengthSq1.x < lengthSq2.x)) {
                            break;
                        }
                        cpLockOn::cLockOnTarget* pInsertLock = pLock1;
                        pAdr->erase(j);
                        pAdr->insert(pInsertLock, j - 1);
                        i = num;
                    }
                }
            }
        }
    }
}

const MtDTI& cHmMagicChant<cHumanCustomBase>::getDTI() const {
    return cHmMagicChant<cHumanCustomBase>::DTI;
}

const MtDTI& cHmMagicChant<cHumanActBase>::getDTI() const {
    return cHmMagicChant<cHumanActBase>::DTI;
}

