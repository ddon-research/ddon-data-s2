// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cJob07Action.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "cAction.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cGeneralPoint.h"
#include "cHumanActId.h"
#include "cHumanAction.h"
#include "cHumanActionClimb.h"
#include "cJumpParamCtrl.h"
#include "cStaminaCtrl.h"
#include "cState.h"
#include "cStateHuman.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpAltitudeFallCtrl.h"
#include "cpChargeCtrl.h"
#include "cpEffectProvider.h"
#include "cpEffectStatusManager.h"
#include "cpInput.h"
#include "cpJob07.h"
#include "cpKeyCommand.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpSequenceCtrl.h"
#include "cpSlave.h"
#include "cpStateManager.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cJob07AttackAirL00::getDTI() const {
    return cJob07AttackAirL00::DTI;
}

void cJob07AttackAirL00::init() {
    this->cJob07NormalBase::init();
    mIsFall = false;
    mIsOnJumpParam = false;
    mpHuman->setDDOMotion(MOT_BASE, 1050u, false, 0u, 5.0f, 0.0f, 1.0f);
    if (mpHuman->getActionRequestPtr() != nullptr) {
        mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
    }
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob07AttackAirL00::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
    mpModel->mObjStatus = mpModel->mObjStatus | 8192ul;
    bool t0 = mIsOnJumpParam;
    s32 t1 = mpHuman->getSequenceCtrlPtr()->getSequenceCount(0);
    if (t0) {
        if (t1 > 1) {
            if (!mIsFall) {
                mJumpParamCtrl.initializeG(mpHuman, 1u, 3u);
                mpHuman->getActionRequestPtr()->mLandAction = 8201;
                mIsFall = true;
            }
        }
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    } else {
        if (t1 == 1) {
            if (mpParam->mParam1 != 0) {
                mJumpParamCtrl.initialize(mpHuman, 1u, 2u, true);
            } else {
                mJumpParamCtrl.initializeY(mpHuman, 1u, 1u);
            }
            mIsOnJumpParam = true;
        }
    }
}

void cJob07AttackAirL00::final() {
    this->cHumanActBase::final();
}

MtObject* cJob07AttackAirL00::MyDTI::newInstance() const {
    return new (16u) cJob07AttackAirL00;
}

const MtDTI& cJob07AttackAirL01::getDTI() const {
    return cJob07AttackAirL01::DTI;
}

void cJob07AttackAirL01::init() {
    this->cJob07NormalBase::init();
    uHuman* t0 = mpHuman;
    float t1 = 5.0f;
    float t2 = 1.0f;
    t0->setDDOMotion(MOT_BASE, 1051u, true, 0u, t1, 0.0f, t2);
    mIsHitOn = false;
    mHitCount = false;
    mNowHeightPower = 0;
    mSettingCollisionIndex = 0;
    uDDOModel* t3 = mpModel;
    t3->mVelocity = MtVector3::Zero;
    float t7 = -2.0f;
    const f32 t8 = MtVector3::AxisY.x;
    const f32 t9 = MtVector3::AxisY.y;
    const f32 t10 = MtVector3::AxisY.z;
    t3->mAcceleration.x = t7 * t8;
    t3->mAcceleration.y = t7 * t9;
    t3->mAcceleration.z = t7 * t10;
    t3->mAcceleration.pad_ = 0.0f;
}

__attribute__((weak)) void cJob07AttackAirL01::move() {
    DDON_STUB("cJob07AttackAirL01::move")
    /* stub */
}

void cJob07AttackAirL01::final() {
    if (mIsHitOn) {
        mpHuman->getObjCollisionPtr()->killNode(1u, mSettingCollisionIndex);
        mIsHitOn = !mIsHitOn;
    }
    this->cHumanActBase::final();
}

MtObject* cJob07AttackAirL01::MyDTI::newInstance() const {
    return new (16u) cJob07AttackAirL01;
}

const MtDTI& cJob07AttackAirS00::getDTI() const {
    return cJob07AttackAirS00::DTI;
}

void cJob07AttackAirS00::init() {
    this->cJob07NormalBase::init();
    mIsOnJumpParam = false;
    mpHuman->setDDOMotion(MOT_BASE, 1049u, false, 0u, 5.0f, 0.0f, 1.0f);
    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
    mIsCanLand = false;
    mpHuman->getActionRequestPtr()->mEndAction = 25;
}

void cJob07AttackAirS00::move() {
    mpHuman->mObjStatus |= 2;
    mpModel->mObjStatus |= 0x2000;
    cHumanActBase::move();
    if (!mIsOnJumpParam) {
        if (nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_SEQ_CNT0, nHuman::SEQ_PAGE_SEQ_CNT, MOT_BASE)) {
            mJumpParamCtrl.initializeY(mpHuman, nHuman::JPTB_BANK_JOB, 0);
            mIsOnJumpParam = true;
        }
    } else {
        mJumpParamCtrl.updateParam(mpHuman);
    }
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    if (!mIsCanLand) {
        if (nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_SEQ_CNT1, nHuman::SEQ_PAGE_SEQ_CNT, MOT_BASE)) {
            mpHuman->getActionRequestPtr()->setLandAction(nHuman::ACT_LAND);
            mIsCanLand = true;
        }
    }
    if (mIsCanLand) {
        mpHuman->onLandActJudge();
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

void cJob07AttackAirS00::final() {
    this->cHumanActBase::final();
}

MtObject* cJob07AttackAirS00::MyDTI::newInstance() const {
    return new (16u) cJob07AttackAirS00;
}

const MtDTI& cJob07AttackL_Charge::getDTI() const {
    return cJob07AttackL_Charge::DTI;
}

void cJob07AttackL_Charge::init() {
    this->cJob07NormalBase::init();
    mpHuman->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), false, 0u, 5.0f, 0.0f, 1.0f);
    if (mpHuman->getStateActionPtr() == nullptr) {
        return;
    }
    cState* t0 = mpHuman->getStateActionPtr()->mpCurrentState;
    if (t0 == nullptr) {
        return;
    }
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376)) != 0) {
        nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(8202u, static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376)) + 40)));
        unsigned long t1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
        if (t1 != 0) {
            cStateActJob07AttackL* pState = reinterpret_cast<cStateActJob07AttackL*>(t1);
            if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 40)) + 255) <= 9) {
                u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 40)));
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t1 + (static_cast<unsigned long>(t2) * 40)) + (static_cast<unsigned long>(nHuman::getNormalSkillIdArrayIndex(skillID)) * 4)) + 3176)) != 0) {
                    static_cast<cStateActJob07AttackL*>(t0)->chargeInit(mpHuman->getJobAdjustParam(4u), true);
                } else {
                    static_cast<cStateActJob07AttackL*>(t0)->chargeInit(mpHuman->getJobAdjustParam(3u), false);
                }
            } else {
                static_cast<cStateActJob07AttackL*>(t0)->chargeInit(mpHuman->getJobAdjustParam(3u), false);
            }
        } else {
            static_cast<cStateActJob07AttackL*>(t0)->chargeInit(mpHuman->getJobAdjustParam(3u), false);
        }
    } else {
        nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(8202u, nHuman::JOB_ID_NONE);
        unsigned long t1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
        if (t1 != 0) {
            cStateActJob07AttackL* pState = reinterpret_cast<cStateActJob07AttackL*>(t1);
            if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 40)) + 255) <= 9) {
                u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 40)));
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t1 + (static_cast<unsigned long>(t2) * 40)) + (static_cast<unsigned long>(nHuman::getNormalSkillIdArrayIndex(skillID)) * 4)) + 3176)) != 0) {
                    static_cast<cStateActJob07AttackL*>(t0)->chargeInit(mpHuman->getJobAdjustParam(4u), true);
                } else {
                    static_cast<cStateActJob07AttackL*>(t0)->chargeInit(mpHuman->getJobAdjustParam(3u), false);
                }
            } else {
                static_cast<cStateActJob07AttackL*>(t0)->chargeInit(mpHuman->getJobAdjustParam(3u), false);
            }
        } else {
            static_cast<cStateActJob07AttackL*>(t0)->chargeInit(mpHuman->getJobAdjustParam(3u), false);
        }
    }
}

void cJob07AttackL_Charge::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
}

void cJob07AttackL_Charge::final() {
    this->cHumanActBase::final();
}

MtObject* cJob07AttackL_Charge::MyDTI::newInstance() const {
    return new (16u) cJob07AttackL_Charge;
}

const MtDTI& cJob07AttackL_Release::getDTI() const {
    return cJob07AttackL_Release::DTI;
}

__attribute__((weak)) void cJob07AttackL_Release::init() {
    DDON_STUB("cJob07AttackL_Release::init")
    /* stub */
}

void cJob07AttackL_Release::move() {
    // Approximate from the ELF
    this->cHumanActBase::move();
    uHuman* t0 = mpHuman;
    t0->mpEffectStatusManager->mSyncFlag = t0->mpEffectStatusManager->mSyncFlag | 0x20000000000000ul;
    t0->mObjStatus = t0->mObjStatus | 1ul;
    mpModel->mObjStatus = mpModel->mObjStatus | 8192ul;
    if (mHitCountBraid) {
        if (mHitCountBraidFollow) {
            if (mHitCountWind) {
                if (isActionMotionEnd(MOT_BASE)) {
                    endAction();
                }
            } else {
                bool t5 = mIsHitWind;
                s32 t6 = mpHuman->getSequenceCtrlPtr()->getSequenceCount(1);
                if (t5) {
                    if (t6 > 1) {
                        mpHuman->getObjCollisionPtr()->killNode(1u, mpParam->getUParam3());
                        mpHuman->getObjCollisionPtr()->killNode(1u, mpParam->getUParam3() + 1u);
                        mIsHitWind = !mIsHitWind;
                        mHitCountWind = true;
                    }
                } else {
                    if (t6 > 0) {
                        mpHuman->getObjCollisionPtr()->createNodeFromIndex(1u, static_cast<s32>(mpParam->getUParam3()), false, 0xFFFFFFFFu);
                        mpHuman->getObjCollisionPtr()->createNodeFromIndex(1u, static_cast<s32>(mpParam->getUParam3() + 1u), false, 0xFFFFFFFFu);
                        mIsHitWind = true;
                    }
                }
                if (isActionMotionEnd(MOT_BASE)) {
                    endAction();
                }
            }
        } else {
            bool t3 = mIsHitBraidFollow;
            s32 t4 = mpHuman->getSequenceCtrlPtr()->getSequenceCount(0);
            if (t3) {
                if (t4 > 2) {
                    mpHuman->getObjCollisionPtr()->killNode(1u, mpParam->getUParam1() + 1u);
                    mIsHitBraidFollow = !mIsHitBraidFollow;
                    mHitCountBraidFollow = true;
                }
            } else {
                if (t4 > 1) {
                    mpHuman->getObjCollisionPtr()->createNodeFromIndex(1u, static_cast<s32>(mpParam->getUParam1() + 1u), false, 0xFFFFFFFFu);
                    mIsHitBraidFollow = true;
                }
            }
            if (mHitCountWind) {
                if (isActionMotionEnd(MOT_BASE)) {
                    endAction();
                }
            } else {
                bool t5 = mIsHitWind;
                s32 t6 = mpHuman->getSequenceCtrlPtr()->getSequenceCount(1);
                if (t5) {
                    if (t6 > 1) {
                        mpHuman->getObjCollisionPtr()->killNode(1u, mpParam->getUParam3());
                        mpHuman->getObjCollisionPtr()->killNode(1u, mpParam->getUParam3() + 1u);
                        mIsHitWind = !mIsHitWind;
                        mHitCountWind = true;
                    }
                } else {
                    if (t6 > 0) {
                        mpHuman->getObjCollisionPtr()->createNodeFromIndex(1u, static_cast<s32>(mpParam->getUParam3()), false, 0xFFFFFFFFu);
                        mpHuman->getObjCollisionPtr()->createNodeFromIndex(1u, static_cast<s32>(mpParam->getUParam3() + 1u), false, 0xFFFFFFFFu);
                        mIsHitWind = true;
                    }
                }
                if (isActionMotionEnd(MOT_BASE)) {
                    endAction();
                }
            }
        }
    } else {
        bool t1 = mIsHitBraid;
        s32 t2 = t0->getSequenceCtrlPtr()->getSequenceCount(0);
        if (t1) {
            if (t2 > 2) {
                mpHuman->getObjCollisionPtr()->killNode(1u, mpParam->getUParam1());
                mIsHitBraid = !mIsHitBraid;
                mHitCountBraid = true;
            }
        } else {
            if (t2 > 0) {
                mpHuman->getObjCollisionPtr()->createNodeFromIndex(1u, static_cast<s32>(mpParam->getUParam1()), false, 0xFFFFFFFFu);
                mIsHitBraid = true;
            }
        }
        if (mHitCountBraidFollow) {
            if (mHitCountWind) {
                if (isActionMotionEnd(MOT_BASE)) {
                    endAction();
                }
            } else {
                bool t5 = mIsHitWind;
                s32 t6 = mpHuman->getSequenceCtrlPtr()->getSequenceCount(1);
                if (t5) {
                    if (t6 > 1) {
                        mpHuman->getObjCollisionPtr()->killNode(1u, mpParam->getUParam3());
                        mpHuman->getObjCollisionPtr()->killNode(1u, mpParam->getUParam3() + 1u);
                        mIsHitWind = !mIsHitWind;
                        mHitCountWind = true;
                    }
                } else {
                    if (t6 > 0) {
                        mpHuman->getObjCollisionPtr()->createNodeFromIndex(1u, static_cast<s32>(mpParam->getUParam3()), false, 0xFFFFFFFFu);
                        mpHuman->getObjCollisionPtr()->createNodeFromIndex(1u, static_cast<s32>(mpParam->getUParam3() + 1u), false, 0xFFFFFFFFu);
                        mIsHitWind = true;
                    }
                }
                if (isActionMotionEnd(MOT_BASE)) {
                    endAction();
                }
            }
        } else {
            bool t3 = mIsHitBraidFollow;
            s32 t4 = mpHuman->getSequenceCtrlPtr()->getSequenceCount(0);
            if (t3) {
                if (t4 > 2) {
                    mpHuman->getObjCollisionPtr()->killNode(1u, mpParam->getUParam1() + 1u);
                    mIsHitBraidFollow = !mIsHitBraidFollow;
                    mHitCountBraidFollow = true;
                }
            } else {
                if (t4 > 1) {
                    mpHuman->getObjCollisionPtr()->createNodeFromIndex(1u, static_cast<s32>(mpParam->getUParam1() + 1u), false, 0xFFFFFFFFu);
                    mIsHitBraidFollow = true;
                }
            }
            if (mHitCountWind) {
                if (isActionMotionEnd(MOT_BASE)) {
                    endAction();
                }
            } else {
                bool t5 = mIsHitWind;
                s32 t6 = mpHuman->getSequenceCtrlPtr()->getSequenceCount(1);
                if (t5) {
                    if (t6 > 1) {
                        mpHuman->getObjCollisionPtr()->killNode(1u, mpParam->getUParam3());
                        mpHuman->getObjCollisionPtr()->killNode(1u, mpParam->getUParam3() + 1u);
                        mIsHitWind = !mIsHitWind;
                        mHitCountWind = true;
                    }
                } else {
                    if (t6 > 0) {
                        mpHuman->getObjCollisionPtr()->createNodeFromIndex(1u, static_cast<s32>(mpParam->getUParam3()), false, 0xFFFFFFFFu);
                        mpHuman->getObjCollisionPtr()->createNodeFromIndex(1u, static_cast<s32>(mpParam->getUParam3() + 1u), false, 0xFFFFFFFFu);
                        mIsHitWind = true;
                    }
                }
                if (isActionMotionEnd(MOT_BASE)) {
                    endAction();
                }
            }
        }
    }
}

void cJob07AttackL_Release::final() {
    if (mIsHitBraid) {
        mpHuman->getObjCollisionPtr()->killNode(1u, mpParam->getUParam1());
        mIsHitBraid = !mIsHitBraid;
    }
    if (mIsHitBraidFollow) {
        mpHuman->getObjCollisionPtr()->killNode(1u, mpParam->getUParam1() + 1u);
        mIsHitBraidFollow = !mIsHitBraidFollow;
    }
    if (mIsHitWind) {
        mpHuman->getObjCollisionPtr()->killNode(1u, mpParam->getUParam3());
        mpHuman->getObjCollisionPtr()->killNode(1u, mpParam->getUParam3() + 1u);
        mIsHitWind = !mIsHitWind;
    }
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
            mpHuman->mpJob07->mIsCanAttackL = false;
            mpHuman->mpJob07->mIsChargeJust = false;
            mpHuman->mpJob07->mMemoryChargeLv = 0;
        }
    }
    this->cHumanActBase::final();
}

MtObject* cJob07AttackL_Release::MyDTI::newInstance() const {
    return new (16u) cJob07AttackL_Release;
}

const MtDTI& cJob07AttackS::getDTI() const {
    return cJob07AttackS::DTI;
}

void cJob07AttackS::init() {
    this->cJob07NormalBase::init();
    mpModel->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), false, 0u, 9.0f, 0.0f, 1.0f);
    if (mpHuman->getInputPtr()->mMoveInfo.type != 0) {
        if (mpHuman->getActMgrPtr() != nullptr) {
            if (mpHuman->getActMgrPtr()->getActionNo() == 8192) {
                mpModel->setDDOMotion(MOT_BASE, 1033u, false, 0u, 9.0f, 0.0f, 1.0f);
                this->cAction::mRno0 = 1;
            } else {
                this->cAction::mRno0 = 0;
            }
        } else {
            this->cAction::mRno0 = 0;
        }
    } else {
        this->cAction::mRno0 = 0;
    }
}

void cJob07AttackS::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    this->cHumanActBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob07AttackS::final() {
    this->cHumanActBase::final();
}

MtObject* cJob07AttackS::MyDTI::newInstance() const {
    return new (16u) cJob07AttackS;
}

const MtDTI& cJob07ClimbEnemyAttack::getDTI() const {
    return cJob07ClimbEnemyAttack::DTI;
}

void cJob07ClimbEnemyAttack::preInit() {
    cAction::preInit();
    const uHuman* pHu = static_cast<const uHuman*>(mpModel);
    if (pHu->getJob() == nHuman::JOB_ID_07) {
        cpJob07* pCpJob = static_cast<cpJob07*>(pHu->getJobComponent());
        f32 AtkMagnification = 0.0f;
        f32 BlowShrinkMagnification = 0.0f;
        switch (pCpJob->getFuryLevel()) {
        case cpJob07::FURY_LEVEL_1:
            AtkMagnification += pHu->getJobAdjustParam(15);
            BlowShrinkMagnification += pHu->getJobAdjustParam(17);
            break;
        case cpJob07::FURY_LEVEL_2:
            AtkMagnification += pHu->getJobAdjustParam(16);
            BlowShrinkMagnification += pHu->getJobAdjustParam(18);
            break;
        }
        mpModel->setAtkAdjust(AtkMagnification, BlowShrinkMagnification, BlowShrinkMagnification);
    }
}

void cJob07ClimbEnemyAttack::init() {
    this->cHumanActEnemyClimbBase::init();
    uDDOModel* t1 = mpModel;
    cpActionManager* t2 = t1->getActMgrPtr();
    float t3 = 1.0f;
    if (t2 != nullptr) {
        u32 actNo = t2->getActionNo();
        if (actNo != 8219) {
            float t5 = 1.0f;
            if (actNo == 8218) {
                uHuman* t6 = mpHuman;
                f32 t11 = t6->getJobAdjustParam(1u);
                uHuman* t12 = mpHuman;
                float t13 = 9.0f;
                t12->setDDOMotion(MOT_BASE, 1065u, false, 0u, t13, 0.0f, t11);
            } else {
                if (actNo == 8216) {
                    uHuman* t10 = mpHuman;
                    f32 t11 = t10->getJobAdjustParam(0u);
                    uHuman* t12 = mpHuman;
                    float t13 = 9.0f;
                    t12->setDDOMotion(MOT_BASE, 1065u, false, 0u, t13, 0.0f, t11);
                } else {
                    uHuman* t12 = mpHuman;
                    float t13 = 9.0f;
                    t12->setDDOMotion(MOT_BASE, 1065u, false, 0u, t13, 0.0f, t5);
                }
            }
        } else {
            uHuman* t7 = mpHuman;
            t7->requestJustEffect();
            uHuman* t9 = mpHuman;
            f32 t11 = t9->getJobAdjustParam(41u);
            uHuman* t12 = mpHuman;
            float t13 = 9.0f;
            t12->setDDOMotion(MOT_BASE, 1065u, false, 0u, t13, 0.0f, t11);
        }
    } else {
        uHuman* t12 = mpHuman;
        float t13 = 9.0f;
        t12->setDDOMotion(MOT_BASE, 1065u, false, 0u, t13, 0.0f, t3);
    }
    this->cAction::mRno = 0;
    mSeqCount = 0;
    mIsNext = false;
    uHuman* t14 = mpHuman;
    float t15 = 20.0f;
    setInterpolatePos4AtkAct(*t14, t15);
    mIsHitBraid = false;
    mIsHitFollow = false;
    mIsHitBraidEnd = false;
    mIsHitFollowEnd = false;
    uHuman* t17 = mpHuman;
    cpSequenceCtrl* t18 = t17->getSequenceCtrlPtr();
    t18->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    uHuman* t20 = mpHuman;
    cpSequenceCtrl* t21 = t20->getSequenceCtrlPtr();
    t21->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
    uHuman* t23 = mpHuman;
    cpActionManager* t24 = t23->getActMgrPtr();
    if (t24 == nullptr) {
        return;
    }
    u32 act_no = t24->getActionNo();
    if (act_no != 8219) {
        return;
    }
    uHuman* t26 = mpHuman;
    cContextPlayerInfo* t27 = t26->getContextPlayerInfo();
    if (t27 == nullptr) {
        return;
    }
    s32 ab_lv;
    s32 ab_param;
    if (!t27->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0u)) {
        return;
    }
    uHuman* t29 = mpHuman;
    s32 t30 = ab_lv;
    t29->requestStaminaUpdate(nHuman::STMN_BANK_CMN, 23u, static_cast<u32>(t30), false);
}

void cJob07ClimbEnemyAttack::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8224ul;
    if (mpHuman->isMaster()) {
        if (!mIsNext) {
            if ((mpHuman->getInputPtr()->mBtnInfo.trg.attack1 & 1ul) != 0) {
                nHumanActUtility::cheakSequence(*mpHuman, 9u, 1u, MOT_BASE);
            }
        }
    }
    if (!checkEscape()) {
        if (!mIsHitBraidEnd) {
            bool t0 = mIsHitBraid;
            s32 t1 = mpHuman->getSequenceCtrlPtr()->getSequenceCount(0);
            if (t0) {
                if (t1 > 1) {
                    if (mpParam->getUParam2() != 0) {
                        mpHuman->getObjCollisionPtr()->killNode(1u, mpParam->getUParam2());
                        mIsHitBraid = false;
                        mIsHitBraidEnd = true;
                    }
                }
            } else {
                if (t1 > 0) {
                    if (mpParam->getUParam2() != 0) {
                        mpHuman->getObjCollisionPtr()->createNodeFromIndex(1u, static_cast<s32>(mpParam->getUParam2()), false, 0xFFFFFFFFu);
                        mIsHitBraid = true;
                    }
                }
            }
        }
        if (!mIsHitFollowEnd) {
            bool t2 = mIsHitFollow;
            s32 t3 = mpHuman->getSequenceCtrlPtr()->getSequenceCount(1);
            if (t2) {
                if (t3 > 1) {
                    if (mpParam->getUParam3() != 0) {
                        mpHuman->getObjCollisionPtr()->killNode(1u, mpParam->getUParam3());
                        mIsHitFollow = false;
                        mIsHitFollowEnd = true;
                    }
                }
            } else {
                if (t3 > 0) {
                    if (mpParam->getUParam3() != 0) {
                        mpHuman->getObjCollisionPtr()->createNodeFromIndex(1u, static_cast<s32>(mpParam->getUParam3()), false, 0xFFFFFFFFu);
                        mIsHitFollow = true;
                    }
                }
            }
        }
        debugDispTargetPos(*mpHuman);
        updateClimbInterpolatePos(*mpHuman);
        followCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
        if (findClimbCapsuleError()) {
            if (this->cAction::mRno == 1) {
                if (isActionMotionEnd(MOT_BASE)) {
                    endAction();
                    return;
                }
            } else {
                if (this->cAction::mRno == 0) {
                    if (isActionMotionEnd(MOT_BASE)) {
                        if (mIsNext) {
                            mpHuman->getActionRequestPtr()->mEndAction = 8215;
                            mpHuman->getActionRequestPtr()->mEndActionReq = 8215;
                        } else {
                            mpHuman->setDDOMotion(MOT_BASE, 1066u, false, 0u, 9.0f, 0.0f, 1.0f);
                            this->cAction::mRno = this->cAction::mRno + 1u;
                        }
                    }
                }
            }
        } else {
            if (mpHuman->getActionRequestPtr() != nullptr) {
                mpHuman->getActionRequestPtr()->mRequestActionReq = 25;
            }
        }
    }
}

void cJob07ClimbEnemyAttack::final() {
    this->cHumanActEnemyClimbBase::final();
    if (mIsHitBraid) {
        mpHuman->getObjCollisionPtr()->killNode(1u, mpParam->getUParam2());
    }
    if (mIsHitFollow) {
        mpHuman->getObjCollisionPtr()->killNode(1u, mpParam->getUParam3());
    }
    mpHuman->setPivotActive(false);
}

MtObject* cJob07ClimbEnemyAttack::MyDTI::newInstance() const {
    return new (16u) cJob07ClimbEnemyAttack;
}

const MtDTI& cJob07ClimbEnemyAttackEnd::getDTI() const {
    return cJob07ClimbEnemyAttackEnd::DTI;
}

void cJob07ClimbEnemyAttackEnd::init() {
    this->cHumanActEnemyClimbBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 1066u, false, 0u, 9.0f, 0.0f, 1.0f);
    this->cAction::mRno = 0;
}

void cJob07ClimbEnemyAttackEnd::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 32ul;
    this->cHumanActBase::move();
    followCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
    if (findClimbCapsuleError()) {
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
    } else {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->mRequestActionReq = 25;
        }
    }
}

void cJob07ClimbEnemyAttackEnd::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cJob07ClimbEnemyAttackEnd::MyDTI::newInstance() const {
    return new (16u) cJob07ClimbEnemyAttackEnd;
}

const MtDTI& cJob07ClimbEnemyAttackStart::getDTI() const {
    return cJob07ClimbEnemyAttackStart::DTI;
}

void cJob07ClimbEnemyAttackStart::init() {
    this->cHumanActEnemyClimbBase::init();
    u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
    if (actNo == 8214) {
        mpHuman->setDDOMotion(MOT_BASE, 1064u, false, 0u, 9.0f, 0.0f, 1.0f);
        if (mpHuman->getChargeCtrlPtr() != nullptr) {
            mpHuman->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(0));
            f32 ChargeFrame = mpHuman->getJobAdjustParam(2u);
            mpHuman->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), ChargeFrame, 1.0f, 7.0f);
            mpHuman->getChargeCtrlPtr()->requestChargeStart();
            setInterpolatePos4AtkAct(*mpHuman, 20.0f);
        } else {
            setInterpolatePos4AtkAct(*mpHuman, 20.0f);
        }
    } else {
        f32 stframe = mpHuman->getJobAdjustParam(40u);
        mpHuman->setDDOMotion(MOT_BASE, 1064u, false, 0u, 9.0f, stframe, 1.0f);
        if (mpHuman->getChargeCtrlPtr() != nullptr) {
            mpHuman->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(0));
            f32 ChargeFrame = mpHuman->getJobAdjustParam(2u);
            mpHuman->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), ChargeFrame, 1.0f, 7.0f);
            mpHuman->getChargeCtrlPtr()->requestChargeStart();
            setInterpolatePos4AtkAct(*mpHuman, 20.0f);
        } else {
            setInterpolatePos4AtkAct(*mpHuman, 20.0f);
        }
    }
    mIsCharged = false;
    mIsOnce = false;
}

__attribute__((weak)) void cJob07ClimbEnemyAttackStart::move() {
    DDON_STUB("cJob07ClimbEnemyAttackStart::move")
    /* stub */
}

void cJob07ClimbEnemyAttackStart::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
    if (mpModel->getChargeCtrlPtr() == nullptr) {
        return;
    }
    mpModel->getChargeCtrlPtr()->endCharge();
}

MtObject* cJob07ClimbEnemyAttackStart::MyDTI::newInstance() const {
    return new (16u) cJob07ClimbEnemyAttackStart;
}

const MtDTI& cJob07Custom01UpthrustChop::getDTI() const {
    return cJob07Custom01UpthrustChop::DTI;
}

void cJob07Custom01UpthrustChop::init() {
    this->cHumanCustomBase::init();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
            mpHuman->mpJob07->mActiveEndure = true;
        }
    }
    mJustAction = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        u32 t0 = mpHuman->getActMgrPtr()->getActionNo();
        if ((t0 - 4109u) <= 26u) {
            if (((0x5008003u >> ((t0 - 4109u) & 31u)) & 1u) != 0) {
                mJustAction = true;
            }
        }
        getCustomSkillIDAndLevelFromActNo(4096u);
        setCstmResource(mCustomSkillID);
        if (static_cast<int>(mSkillLv) <= 5) {
            mpModel->setDDOMotion(MOT_BASE, 1124u, true, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1125u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    } else {
        getCustomSkillIDAndLevelFromActNo(4096u);
        setCstmResource(mCustomSkillID);
        if (static_cast<int>(mSkillLv) <= 5) {
            mpModel->setDDOMotion(MOT_BASE, 1124u, true, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1125u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    }
}

void cJob07Custom01UpthrustChop::move() {
    this->cHumanCustomBase::move();
    if (mJustAction) {
        if (mpHuman->getContextPlayerInfo() != nullptr) {
            s32 ab_lv;
            s32 ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0u)) {
                mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate * (static_cast<float>(ab_param) / 100.0f);
            }
        }
    }
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob07Custom01UpthrustChop::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

MtObject* cJob07Custom01UpthrustChop::MyDTI::newInstance() const {
    return new (16u) cJob07Custom01UpthrustChop;
}

const MtDTI& cJob07Custom02ShaftImpetus::getDTI() const {
    return cJob07Custom02ShaftImpetus::DTI;
}

void cJob07Custom02ShaftImpetus::init() {
    // Approximate from the ELF
    this->cHumanCustomBase::init();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
            mpHuman->mpJob07->mActiveEndure = true;
        }
    }
    mJustAction = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        u32 t0 = mpHuman->getActMgrPtr()->getActionNo();
        if ((t0 - 4109u) <= 26u) {
            if (((0x5008003u >> ((t0 - 4109u) & 31u)) & 1u) != 0) {
                mJustAction = true;
            }
        }
        mIsMoving = false;
        mpHuman->setCstmMotionList(mCustomSkillID);
        getCustomSkillIDAndLevelFromActNo(4097u);
        setCstmResource(mCustomSkillID);
        if (static_cast<int>(mSkillLv) <= 5) {
            mpModel->setDDOMotion(MOT_BASE, 1129u, true, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1130u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
        if (mpParam->mParam0 != 0) {
            mIsMoving = true;
        }
    } else {
        mIsMoving = false;
        mpHuman->setCstmMotionList(mCustomSkillID);
        getCustomSkillIDAndLevelFromActNo(4097u);
        setCstmResource(mCustomSkillID);
        if (static_cast<int>(mSkillLv) <= 5) {
            mpModel->setDDOMotion(MOT_BASE, 1129u, true, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1130u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
        if (mpParam->mParam0 != 0) {
            mIsMoving = true;
        }
    }
}

__attribute__((weak)) void cJob07Custom02ShaftImpetus::move() {
    DDON_STUB("cJob07Custom02ShaftImpetus::move")
    /* stub */
}

void cJob07Custom02ShaftImpetus::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

MtObject* cJob07Custom02ShaftImpetus::MyDTI::newInstance() const {
    return new (16u) cJob07Custom02ShaftImpetus;
}

const MtDTI& cJob07Custom03MajinStab::getDTI() const {
    return cJob07Custom03MajinStab::DTI;
}

void cJob07Custom03MajinStab::init() {
    this->cHumanCustomBase::init();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
            mpHuman->mpJob07->mActiveEndure = true;
        }
    }
    mJustAction = false;
    if (mpHuman->getActMgrPtr() == nullptr) {
        mRunDistance = 0.0f;
        getCustomSkillIDAndLevelFromActNo(4099u);
        setCstmResource(mCustomSkillID);
        if (static_cast<int>(mSkillLv) > 5) {
            mpModel->setDDOMotion(MOT_BASE, 1136u, true, 0u, -1.0f, 0.0f, 1.0f);
            f32 motSpeed = mpHuman->getJobAdjustParam(20u);
            if (motSpeed != 0.0f) {
                mpModel->setMotionSpeed(0u, motSpeed);
            }
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1134u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    } else {
        u32 t0 = mpHuman->getActMgrPtr()->getActionNo();
        if ((t0 - 4109u) <= 26u) {
            if (((0x5008003u >> ((t0 - 4109u) & 31u)) & 1u) != 0) {
                mJustAction = true;
            }
        }
        mRunDistance = 0.0f;
        getCustomSkillIDAndLevelFromActNo(4099u);
        setCstmResource(mCustomSkillID);
        if (static_cast<int>(mSkillLv) <= 5) {
            mpModel->setDDOMotion(MOT_BASE, 1134u, true, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1136u, true, 0u, -1.0f, 0.0f, 1.0f);
            f32 motSpeed = mpHuman->getJobAdjustParam(20u);
            if (motSpeed != 0.0f) {
                mpModel->setMotionSpeed(0u, motSpeed);
            }
        }
    }
    MtVector3 frame56(mpHuman->getAngle());
    mNowAngle = frame56.y;
    f32 t3 = mpHuman->getJobAdjustParam(25u);
    maxRad = (3.1415927f * t3) / 180.0f;
}

__attribute__((weak)) void cJob07Custom03MajinStab::move() {
    DDON_STUB("cJob07Custom03MajinStab::move")
    /* stub */
}

void cJob07Custom03MajinStab::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

MtObject* cJob07Custom03MajinStab::MyDTI::newInstance() const {
    return new (16u) cJob07Custom03MajinStab;
}

const MtDTI& cJob07Custom03MajinStabEnd::getDTI() const {
    return cJob07Custom03MajinStabEnd::DTI;
}

void cJob07Custom03MajinStabEnd::init() {
    this->cHumanCustomBase::init();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
            mpHuman->mpJob07->mActiveEndure = true;
        }
    }
    mJustAction = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        u32 t0 = mpHuman->getActMgrPtr()->getActionNo();
        if ((t0 - 4109u) <= 26u) {
            if (((0x5008003u >> ((t0 - 4109u) & 31u)) & 1u) != 0) {
                mJustAction = true;
            }
        }
        getCustomSkillIDAndLevelFromActNo(4099u);
        setCstmResource(mCustomSkillID);
        if (static_cast<int>(mSkillLv) <= 5) {
            mpModel->setDDOMotion(MOT_BASE, 1135u, true, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1137u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    } else {
        getCustomSkillIDAndLevelFromActNo(4099u);
        setCstmResource(mCustomSkillID);
        if (static_cast<int>(mSkillLv) <= 5) {
            mpModel->setDDOMotion(MOT_BASE, 1135u, true, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1137u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    }
}

void cJob07Custom03MajinStabEnd::move() {
    this->cHumanCustomBase::move();
    if (mJustAction) {
        if (mpHuman->getContextPlayerInfo() != nullptr) {
            s32 ab_lv;
            s32 ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0u)) {
                mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate * (static_cast<float>(ab_param) / 100.0f);
            }
        }
    }
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob07Custom03MajinStabEnd::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

MtObject* cJob07Custom03MajinStabEnd::MyDTI::newInstance() const {
    return new (16u) cJob07Custom03MajinStabEnd;
}

const MtDTI& cJob07Custom04::getDTI() const {
    return cJob07Custom04::DTI;
}

void cJob07Custom04::preInit() {
    cHumanCustomDodgeBeforeBase::preInit();
    const uHuman* pHu = static_cast<const uHuman*>(mpModel);
    if (pHu->getJob() == nHuman::JOB_ID_07) {
        cpJob07* pCpJob = static_cast<cpJob07*>(pHu->getJobComponent());
        f32 AtkMagnification = 0.0f;
        f32 BlowShrinkMagnification = 0.0f;
        switch (pCpJob->getFuryLevel()) {
        case cpJob07::FURY_LEVEL_1:
            AtkMagnification += pHu->getJobAdjustParam(15);
            BlowShrinkMagnification += pHu->getJobAdjustParam(17);
            break;
        case cpJob07::FURY_LEVEL_2:
            AtkMagnification += pHu->getJobAdjustParam(16);
            BlowShrinkMagnification += pHu->getJobAdjustParam(18);
            break;
        }
        mpModel->setAtkAdjust(AtkMagnification, BlowShrinkMagnification, BlowShrinkMagnification);
    }
}

void cJob07Custom04::init() {
    this->cHumanCustomDodgeBeforeBase::init();
    setCstmResource(mCustomSkillID);
    f32 t0 = mpHuman->getJobAdjustParam(28u);
    f32 flg = mpHuman->getJobAdjustParam(29u);
    if (static_cast<int>(mSkillLv) <= 5) {
        if (flg != 0.0f) {
            mpModel->setDDOMotion(MOT_BASE, 1141u, true, 0u, 5.0f, 0.0f, t0);
            mpHuman->mCanNextCustmSkillLevel = true;
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1139u, true, 0u, 5.0f, 0.0f, t0);
        }
    } else {
        mpModel->setDDOMotion(MOT_BASE, 1141u, true, 0u, 5.0f, 0.0f, t0);
        mpHuman->mCanNextCustmSkillLevel = true;
    }
    f32 t1 = mpHuman->getJobAdjustParam(58u);
    nHumanActUtility::setInvincibleTime(*mpHuman, t1, true);
}

void cJob07Custom04::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 0x40000000ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob07Custom04::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob07Custom04::MyDTI::newInstance() const {
    return new (16u) cJob07Custom04;
}

const MtDTI& cJob07Custom04Pursuit::getDTI() const {
    return cJob07Custom04Pursuit::DTI;
}

void cJob07Custom04Pursuit::preInit() {
    cHumanCustomDodgeAfterBase::preInit();
    const uHuman* pHu = static_cast<const uHuman*>(mpModel);
    if (pHu->getJob() == nHuman::JOB_ID_07) {
        cpJob07* pCpJob = static_cast<cpJob07*>(pHu->getJobComponent());
        f32 AtkMagnification = 0.0f;
        f32 BlowShrinkMagnification = 0.0f;
        switch (pCpJob->getFuryLevel()) {
        case cpJob07::FURY_LEVEL_1:
            AtkMagnification += pHu->getJobAdjustParam(15);
            BlowShrinkMagnification += pHu->getJobAdjustParam(17);
            break;
        case cpJob07::FURY_LEVEL_2:
            AtkMagnification += pHu->getJobAdjustParam(16);
            BlowShrinkMagnification += pHu->getJobAdjustParam(18);
            break;
        }
        mpModel->setAtkAdjust(AtkMagnification, BlowShrinkMagnification, BlowShrinkMagnification);
    }
}

void cJob07Custom04Pursuit::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4101u);
    setCstmResource(nHuman::CUSTOM_SKILL_ID_04);
    mpModel->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    f32 t0 = mpHuman->getJobAdjustParam(59u);
    nHumanActUtility::setInvincibleTime(*mpHuman, t0, true);
}

void cJob07Custom04Pursuit::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 0x40000000ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob07Custom04Pursuit::final() {
    this->cHumanCustomDodgeAfterBase::final();
    resetCstmResource();
}

MtObject* cJob07Custom04Pursuit::MyDTI::newInstance() const {
    return new (16u) cJob07Custom04Pursuit;
}

const MtDTI& cJob07Custom05ColossalHelix::getDTI() const {
    return cJob07Custom05ColossalHelix::DTI;
}

void cJob07Custom05ColossalHelix::init() {
    this->cHumanCustomBase::init();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
            mpHuman->mpJob07->mActiveEndure = true;
        }
    }
    mJustAction = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        u32 t0 = mpHuman->getActMgrPtr()->getActionNo();
        if ((t0 - 4109u) <= 26u) {
            if (((0x5008003u >> ((t0 - 4109u) & 31u)) & 1u) != 0) {
                mJustAction = true;
            }
        }
        getCustomSkillIDAndLevelFromActNo(4104u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_05);
        if (static_cast<int>(mSkillLv) > 5) {
            mpModel->setDDOMotion(MOT_BASE, 1145u, true, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1144u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    } else {
        getCustomSkillIDAndLevelFromActNo(4104u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_05);
        if (static_cast<int>(mSkillLv) > 5) {
            mpModel->setDDOMotion(MOT_BASE, 1145u, true, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1144u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    }
}

void cJob07Custom05ColossalHelix::move() {
    this->cHumanCustomBase::move();
    if (mJustAction) {
        if (mpHuman->getContextPlayerInfo() != nullptr) {
            s32 ab_lv;
            s32 ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0u)) {
                mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate * (static_cast<float>(ab_param) / 100.0f);
            }
        }
    }
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob07Custom05ColossalHelix::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

MtObject* cJob07Custom05ColossalHelix::MyDTI::newInstance() const {
    return new (16u) cJob07Custom05ColossalHelix;
}

const MtDTI& cJob07Custom06MajinBreakCharge::getDTI() const {
    return cJob07Custom06MajinBreakCharge::DTI;
}

void cJob07Custom06MajinBreakCharge::init() {
    this->cHumanCustomBase::init();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
            mpHuman->mpJob07->mActiveEndure = true;
        }
    }
    mJustAction = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        u32 t0 = mpHuman->getActMgrPtr()->getActionNo();
        if ((t0 - 4109u) <= 26u) {
            if (((0x5008003u >> ((t0 - 4109u) & 31u)) & 1u) != 0) {
                mJustAction = true;
            }
        }
        getCustomSkillIDAndLevelFromActNo(4105u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_06);
        mpModel->setDDOMotion(MOT_BASE, 1184u, true, 0u, 5.0f, 0.0f, 1.0f);
        if (mpHuman->isMaster()) {
            cpChargeCtrl* pCharge = mpModel->getChargeCtrlPtr();
            f32 t1 = mpHuman->getJobAdjustParam(34u);
            f32 chargeTimeLv2 = mpHuman->getJobAdjustParam(35u);
            if (static_cast<int>(mSkillLv) > 5) {
                pCharge->setupChargeStart(static_cast<u8>(2), true, static_cast<u8>(0));
                pCharge->setChargeParm(static_cast<u8>(0), t1, 1.0f, 10.0f);
                pCharge->setChargeParm(static_cast<u8>(1), chargeTimeLv2, 1.0f, 10.0f);
            } else {
                pCharge->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(0));
                pCharge->setChargeParm(static_cast<u8>(0), t1, 1.0f, 10.0f);
            }
            pCharge->requestChargeStart();
            mChargeEfCount = 0;
        } else {
            mChargeEfCount = 0;
        }
    } else {
        getCustomSkillIDAndLevelFromActNo(4105u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_06);
        mpModel->setDDOMotion(MOT_BASE, 1184u, true, 0u, 5.0f, 0.0f, 1.0f);
        if (mpHuman->isMaster()) {
            cpChargeCtrl* pCharge = mpModel->getChargeCtrlPtr();
            f32 t1 = mpHuman->getJobAdjustParam(34u);
            f32 chargeTimeLv2 = mpHuman->getJobAdjustParam(35u);
            if (static_cast<int>(mSkillLv) > 5) {
                pCharge->setupChargeStart(static_cast<u8>(2), true, static_cast<u8>(0));
                pCharge->setChargeParm(static_cast<u8>(0), t1, 1.0f, 10.0f);
                pCharge->setChargeParm(static_cast<u8>(1), chargeTimeLv2, 1.0f, 10.0f);
            } else {
                pCharge->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(0));
                pCharge->setChargeParm(static_cast<u8>(0), t1, 1.0f, 10.0f);
            }
            pCharge->requestChargeStart();
            mChargeEfCount = 0;
        } else {
            mChargeEfCount = 0;
        }
    }
}

void cJob07Custom06MajinBreakCharge::move() {
    this->cHumanCustomBase::move();
    if (mJustAction) {
        if (mpHuman->getContextPlayerInfo() != nullptr) {
            s32 ab_lv;
            s32 ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0u)) {
                mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate * (static_cast<float>(ab_param) / 100.0f);
            }
        }
    }
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (mpModel->getChargeCtrlPtr()->getIsGoingNextLevel()) {
        if (mChargeEfCount == 0) {
            mChargeEfCount = 1;
        }
        sSound* t0 = sSound::getInstance();
        rSoundRequest* t1 = mpHuman->mpMotionSe->getRequest(2u);
        static_cast<sSoundExt*>(t0)->requestSeEx(t1, 100u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
    }
    isActionMotionEnd(MOT_BASE);
}

void cJob07Custom06MajinBreakCharge::final() {
    this->cHumanActBase::final();
    uHuman* t1 = mpHuman;
    cpChargeCtrl* t2 = t1->getChargeCtrlPtr();
    t2->requestChargeStop();
    t1->resetCstmMotionList();
}

MtObject* cJob07Custom06MajinBreakCharge::MyDTI::newInstance() const {
    return new (16u) cJob07Custom06MajinBreakCharge;
}

const MtDTI& cJob07Custom06MajinBreakRelease::getDTI() const {
    return cJob07Custom06MajinBreakRelease::DTI;
}

void cJob07Custom06MajinBreakRelease::init() {
    // Approximate from the ELF
    this->cHumanCustomBase::init();
    uHuman* t1 = mpHuman;
    cContextPlayerInfo* t2 = t1->mpContextPlayerInfo;
    if (t2 == nullptr) {
        mJustAction = false;
        cpActionManager* t5 = t1->getActMgrPtr();
        if (t5 == nullptr) {
            getCustomSkillIDAndLevelFromActNo(4105u);
            setCstmResource(nHuman::CUSTOM_SKILL_ID_06);
            uDDOModel* t9 = mpModel;
            const cActParam* t10 = mpParam;
            u32 t11 = t10->getMotNo0();
            float t12 = 5.0f;
            float t13 = 1.0f;
            t9->setDDOMotion(MOT_BASE, t11, true, 0u, t12, 0.0f, t13);
            uHuman* t15 = mpHuman;
            cpActionManager* t16 = t15->getActMgrPtr();
            if (t16 == nullptr) {
                mIsHitBraid = false;
                mIsHitFollow = false;
                mIsHitBraidEnd = false;
                mIsHitFollowEnd = false;
                uHuman* t36 = mpHuman;
                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                uHuman* t39 = mpHuman;
                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
            } else {
                u32 nowAct = t16->getActionNo();
                float t17 = 1.0f;
                switch (nowAct - 4107u) {
                    case 0:
                    {
                        uHuman* t18 = mpHuman;
                        f32 t26 = t18->getJobAdjustParam(36u);
                        uHuman* t27 = mpHuman;
                        t27->setMotionSpeed(0u, t26);
                        if ((nowAct - 4109u) > 1u) {
                            mIsHitBraid = false;
                            mIsHitFollow = false;
                            mIsHitBraidEnd = false;
                            mIsHitFollowEnd = false;
                            uHuman* t36 = mpHuman;
                            cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                            t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                            uHuman* t39 = mpHuman;
                            cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                            t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                        } else {
                            sSound* t29 = sSound::getInstance();
                            uHuman* t30 = mpHuman;
                            cpMotionSe* t31 = t30->mpMotionSe;
                            rSoundRequest* t32 = t31->getRequest(2u);
                            uHuman* t34 = mpHuman;
                            static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                            mIsHitBraid = false;
                            mIsHitFollow = false;
                            mIsHitBraidEnd = false;
                            mIsHitFollowEnd = false;
                            uHuman* t36 = mpHuman;
                            cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                            t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                            uHuman* t39 = mpHuman;
                            cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                            t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                        }
                        break;
                    }
                    case 1:
                    {
                        uHuman* t19 = mpHuman;
                        f32 t26 = t19->getJobAdjustParam(38u);
                        uHuman* t27 = mpHuman;
                        t27->setMotionSpeed(0u, t26);
                        if ((nowAct - 4109u) > 1u) {
                            mIsHitBraid = false;
                            mIsHitFollow = false;
                            mIsHitBraidEnd = false;
                            mIsHitFollowEnd = false;
                            uHuman* t36 = mpHuman;
                            cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                            t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                            uHuman* t39 = mpHuman;
                            cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                            t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                        } else {
                            sSound* t29 = sSound::getInstance();
                            uHuman* t30 = mpHuman;
                            cpMotionSe* t31 = t30->mpMotionSe;
                            rSoundRequest* t32 = t31->getRequest(2u);
                            uHuman* t34 = mpHuman;
                            static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                            mIsHitBraid = false;
                            mIsHitFollow = false;
                            mIsHitBraidEnd = false;
                            mIsHitFollowEnd = false;
                            uHuman* t36 = mpHuman;
                            cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                            t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                            uHuman* t39 = mpHuman;
                            cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                            t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                        }
                        break;
                    }
                    case 2:
                    {
                        uHuman* t20 = mpHuman;
                        t20->requestJustEffect();
                        uHuman* t22 = mpHuman;
                        f32 t26 = t22->getJobAdjustParam(37u);
                        uHuman* t27 = mpHuman;
                        t27->setMotionSpeed(0u, t26);
                        if ((nowAct - 4109u) > 1u) {
                            mIsHitBraid = false;
                            mIsHitFollow = false;
                            mIsHitBraidEnd = false;
                            mIsHitFollowEnd = false;
                            uHuman* t36 = mpHuman;
                            cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                            t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                            uHuman* t39 = mpHuman;
                            cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                            t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                        } else {
                            sSound* t29 = sSound::getInstance();
                            uHuman* t30 = mpHuman;
                            cpMotionSe* t31 = t30->mpMotionSe;
                            rSoundRequest* t32 = t31->getRequest(2u);
                            uHuman* t34 = mpHuman;
                            static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                            mIsHitBraid = false;
                            mIsHitFollow = false;
                            mIsHitBraidEnd = false;
                            mIsHitFollowEnd = false;
                            uHuman* t36 = mpHuman;
                            cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                            t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                            uHuman* t39 = mpHuman;
                            cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                            t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                        }
                        break;
                    }
                    case 3:
                    {
                        uHuman* t23 = mpHuman;
                        t23->requestJustEffect();
                        uHuman* t25 = mpHuman;
                        f32 t26 = t25->getJobAdjustParam(39u);
                        uHuman* t27 = mpHuman;
                        t27->setMotionSpeed(0u, t26);
                        if ((nowAct - 4109u) > 1u) {
                            mIsHitBraid = false;
                            mIsHitFollow = false;
                            mIsHitBraidEnd = false;
                            mIsHitFollowEnd = false;
                            uHuman* t36 = mpHuman;
                            cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                            t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                            uHuman* t39 = mpHuman;
                            cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                            t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                        } else {
                            sSound* t29 = sSound::getInstance();
                            uHuman* t30 = mpHuman;
                            cpMotionSe* t31 = t30->mpMotionSe;
                            rSoundRequest* t32 = t31->getRequest(2u);
                            uHuman* t34 = mpHuman;
                            static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                            mIsHitBraid = false;
                            mIsHitFollow = false;
                            mIsHitBraidEnd = false;
                            mIsHitFollowEnd = false;
                            uHuman* t36 = mpHuman;
                            cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                            t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                            uHuman* t39 = mpHuman;
                            cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                            t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                        }
                        break;
                    }
                    default:
                    {
                        uHuman* t27 = mpHuman;
                        t27->setMotionSpeed(0u, t17);
                        if ((nowAct - 4109u) > 1u) {
                            mIsHitBraid = false;
                            mIsHitFollow = false;
                            mIsHitBraidEnd = false;
                            mIsHitFollowEnd = false;
                            uHuman* t36 = mpHuman;
                            cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                            t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                            uHuman* t39 = mpHuman;
                            cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                            t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                        } else {
                            sSound* t29 = sSound::getInstance();
                            uHuman* t30 = mpHuman;
                            cpMotionSe* t31 = t30->mpMotionSe;
                            rSoundRequest* t32 = t31->getRequest(2u);
                            uHuman* t34 = mpHuman;
                            static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                            mIsHitBraid = false;
                            mIsHitFollow = false;
                            mIsHitBraidEnd = false;
                            mIsHitFollowEnd = false;
                            uHuman* t36 = mpHuman;
                            cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                            t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                            uHuman* t39 = mpHuman;
                            cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                            t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                        }
                        break;
                    }
                }
            }
        } else {
            u32 t6 = t5->getActionNo();
            if ((t6 - 4109u) > 26u) {
                getCustomSkillIDAndLevelFromActNo(4105u);
                setCstmResource(nHuman::CUSTOM_SKILL_ID_06);
                uDDOModel* t9 = mpModel;
                const cActParam* t10 = mpParam;
                u32 t11 = t10->getMotNo0();
                float t12 = 5.0f;
                float t13 = 1.0f;
                t9->setDDOMotion(MOT_BASE, t11, true, 0u, t12, 0.0f, t13);
                uHuman* t15 = mpHuman;
                cpActionManager* t16 = t15->getActMgrPtr();
                if (t16 == nullptr) {
                    mIsHitBraid = false;
                    mIsHitFollow = false;
                    mIsHitBraidEnd = false;
                    mIsHitFollowEnd = false;
                    uHuman* t36 = mpHuman;
                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                    uHuman* t39 = mpHuman;
                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                } else {
                    u32 nowAct = t16->getActionNo();
                    float t17 = 1.0f;
                    switch (nowAct - 4107u) {
                        case 0:
                        {
                            uHuman* t18 = mpHuman;
                            f32 t26 = t18->getJobAdjustParam(36u);
                            uHuman* t27 = mpHuman;
                            t27->setMotionSpeed(0u, t26);
                            if ((nowAct - 4109u) > 1u) {
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            } else {
                                sSound* t29 = sSound::getInstance();
                                uHuman* t30 = mpHuman;
                                cpMotionSe* t31 = t30->mpMotionSe;
                                rSoundRequest* t32 = t31->getRequest(2u);
                                uHuman* t34 = mpHuman;
                                static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            }
                            break;
                        }
                        case 1:
                        {
                            uHuman* t19 = mpHuman;
                            f32 t26 = t19->getJobAdjustParam(38u);
                            uHuman* t27 = mpHuman;
                            t27->setMotionSpeed(0u, t26);
                            if ((nowAct - 4109u) > 1u) {
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            } else {
                                sSound* t29 = sSound::getInstance();
                                uHuman* t30 = mpHuman;
                                cpMotionSe* t31 = t30->mpMotionSe;
                                rSoundRequest* t32 = t31->getRequest(2u);
                                uHuman* t34 = mpHuman;
                                static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            }
                            break;
                        }
                        case 2:
                        {
                            uHuman* t20 = mpHuman;
                            t20->requestJustEffect();
                            uHuman* t22 = mpHuman;
                            f32 t26 = t22->getJobAdjustParam(37u);
                            uHuman* t27 = mpHuman;
                            t27->setMotionSpeed(0u, t26);
                            if ((nowAct - 4109u) > 1u) {
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            } else {
                                sSound* t29 = sSound::getInstance();
                                uHuman* t30 = mpHuman;
                                cpMotionSe* t31 = t30->mpMotionSe;
                                rSoundRequest* t32 = t31->getRequest(2u);
                                uHuman* t34 = mpHuman;
                                static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            }
                            break;
                        }
                        case 3:
                        {
                            uHuman* t23 = mpHuman;
                            t23->requestJustEffect();
                            uHuman* t25 = mpHuman;
                            f32 t26 = t25->getJobAdjustParam(39u);
                            uHuman* t27 = mpHuman;
                            t27->setMotionSpeed(0u, t26);
                            if ((nowAct - 4109u) > 1u) {
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            } else {
                                sSound* t29 = sSound::getInstance();
                                uHuman* t30 = mpHuman;
                                cpMotionSe* t31 = t30->mpMotionSe;
                                rSoundRequest* t32 = t31->getRequest(2u);
                                uHuman* t34 = mpHuman;
                                static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            }
                            break;
                        }
                        default:
                        {
                            uHuman* t27 = mpHuman;
                            t27->setMotionSpeed(0u, t17);
                            if ((nowAct - 4109u) > 1u) {
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            } else {
                                sSound* t29 = sSound::getInstance();
                                uHuman* t30 = mpHuman;
                                cpMotionSe* t31 = t30->mpMotionSe;
                                rSoundRequest* t32 = t31->getRequest(2u);
                                uHuman* t34 = mpHuman;
                                static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            }
                            break;
                        }
                    }
                }
            } else {
                if (((0x5008003u >> ((t6 - 4109u) & 31u)) & 1u) == 0) {
                    getCustomSkillIDAndLevelFromActNo(4105u);
                    setCstmResource(nHuman::CUSTOM_SKILL_ID_06);
                    uDDOModel* t9 = mpModel;
                    const cActParam* t10 = mpParam;
                    u32 t11 = t10->getMotNo0();
                    float t12 = 5.0f;
                    float t13 = 1.0f;
                    t9->setDDOMotion(MOT_BASE, t11, true, 0u, t12, 0.0f, t13);
                    uHuman* t15 = mpHuman;
                    cpActionManager* t16 = t15->getActMgrPtr();
                    if (t16 == nullptr) {
                        mIsHitBraid = false;
                        mIsHitFollow = false;
                        mIsHitBraidEnd = false;
                        mIsHitFollowEnd = false;
                        uHuman* t36 = mpHuman;
                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                        uHuman* t39 = mpHuman;
                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                    } else {
                        u32 nowAct = t16->getActionNo();
                        float t17 = 1.0f;
                        switch (nowAct - 4107u) {
                            case 0:
                            {
                                uHuman* t18 = mpHuman;
                                f32 t26 = t18->getJobAdjustParam(36u);
                                uHuman* t27 = mpHuman;
                                t27->setMotionSpeed(0u, t26);
                                if ((nowAct - 4109u) > 1u) {
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                } else {
                                    sSound* t29 = sSound::getInstance();
                                    uHuman* t30 = mpHuman;
                                    cpMotionSe* t31 = t30->mpMotionSe;
                                    rSoundRequest* t32 = t31->getRequest(2u);
                                    uHuman* t34 = mpHuman;
                                    static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                }
                                break;
                            }
                            case 1:
                            {
                                uHuman* t19 = mpHuman;
                                f32 t26 = t19->getJobAdjustParam(38u);
                                uHuman* t27 = mpHuman;
                                t27->setMotionSpeed(0u, t26);
                                if ((nowAct - 4109u) > 1u) {
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                } else {
                                    sSound* t29 = sSound::getInstance();
                                    uHuman* t30 = mpHuman;
                                    cpMotionSe* t31 = t30->mpMotionSe;
                                    rSoundRequest* t32 = t31->getRequest(2u);
                                    uHuman* t34 = mpHuman;
                                    static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                }
                                break;
                            }
                            case 2:
                            {
                                uHuman* t20 = mpHuman;
                                t20->requestJustEffect();
                                uHuman* t22 = mpHuman;
                                f32 t26 = t22->getJobAdjustParam(37u);
                                uHuman* t27 = mpHuman;
                                t27->setMotionSpeed(0u, t26);
                                if ((nowAct - 4109u) > 1u) {
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                } else {
                                    sSound* t29 = sSound::getInstance();
                                    uHuman* t30 = mpHuman;
                                    cpMotionSe* t31 = t30->mpMotionSe;
                                    rSoundRequest* t32 = t31->getRequest(2u);
                                    uHuman* t34 = mpHuman;
                                    static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                }
                                break;
                            }
                            case 3:
                            {
                                uHuman* t23 = mpHuman;
                                t23->requestJustEffect();
                                uHuman* t25 = mpHuman;
                                f32 t26 = t25->getJobAdjustParam(39u);
                                uHuman* t27 = mpHuman;
                                t27->setMotionSpeed(0u, t26);
                                if ((nowAct - 4109u) > 1u) {
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                } else {
                                    sSound* t29 = sSound::getInstance();
                                    uHuman* t30 = mpHuman;
                                    cpMotionSe* t31 = t30->mpMotionSe;
                                    rSoundRequest* t32 = t31->getRequest(2u);
                                    uHuman* t34 = mpHuman;
                                    static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                }
                                break;
                            }
                            default:
                            {
                                uHuman* t27 = mpHuman;
                                t27->setMotionSpeed(0u, t17);
                                if ((nowAct - 4109u) > 1u) {
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                } else {
                                    sSound* t29 = sSound::getInstance();
                                    uHuman* t30 = mpHuman;
                                    cpMotionSe* t31 = t30->mpMotionSe;
                                    rSoundRequest* t32 = t31->getRequest(2u);
                                    uHuman* t34 = mpHuman;
                                    static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                }
                                break;
                            }
                        }
                    }
                } else {
                    mJustAction = true;
                    getCustomSkillIDAndLevelFromActNo(4105u);
                    setCstmResource(nHuman::CUSTOM_SKILL_ID_06);
                    uDDOModel* t9 = mpModel;
                    const cActParam* t10 = mpParam;
                    u32 t11 = t10->getMotNo0();
                    float t12 = 5.0f;
                    float t13 = 1.0f;
                    t9->setDDOMotion(MOT_BASE, t11, true, 0u, t12, 0.0f, t13);
                    uHuman* t15 = mpHuman;
                    cpActionManager* t16 = t15->getActMgrPtr();
                    if (t16 == nullptr) {
                        mIsHitBraid = false;
                        mIsHitFollow = false;
                        mIsHitBraidEnd = false;
                        mIsHitFollowEnd = false;
                        uHuman* t36 = mpHuman;
                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                        uHuman* t39 = mpHuman;
                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                    } else {
                        u32 nowAct = t16->getActionNo();
                        float t17 = 1.0f;
                        switch (nowAct - 4107u) {
                            case 0:
                            {
                                uHuman* t18 = mpHuman;
                                f32 t26 = t18->getJobAdjustParam(36u);
                                uHuman* t27 = mpHuman;
                                t27->setMotionSpeed(0u, t26);
                                if ((nowAct - 4109u) > 1u) {
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                } else {
                                    sSound* t29 = sSound::getInstance();
                                    uHuman* t30 = mpHuman;
                                    cpMotionSe* t31 = t30->mpMotionSe;
                                    rSoundRequest* t32 = t31->getRequest(2u);
                                    uHuman* t34 = mpHuman;
                                    static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                }
                                break;
                            }
                            case 1:
                            {
                                uHuman* t19 = mpHuman;
                                f32 t26 = t19->getJobAdjustParam(38u);
                                uHuman* t27 = mpHuman;
                                t27->setMotionSpeed(0u, t26);
                                if ((nowAct - 4109u) > 1u) {
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                } else {
                                    sSound* t29 = sSound::getInstance();
                                    uHuman* t30 = mpHuman;
                                    cpMotionSe* t31 = t30->mpMotionSe;
                                    rSoundRequest* t32 = t31->getRequest(2u);
                                    uHuman* t34 = mpHuman;
                                    static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                }
                                break;
                            }
                            case 2:
                            {
                                uHuman* t20 = mpHuman;
                                t20->requestJustEffect();
                                uHuman* t22 = mpHuman;
                                f32 t26 = t22->getJobAdjustParam(37u);
                                uHuman* t27 = mpHuman;
                                t27->setMotionSpeed(0u, t26);
                                if ((nowAct - 4109u) > 1u) {
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                } else {
                                    sSound* t29 = sSound::getInstance();
                                    uHuman* t30 = mpHuman;
                                    cpMotionSe* t31 = t30->mpMotionSe;
                                    rSoundRequest* t32 = t31->getRequest(2u);
                                    uHuman* t34 = mpHuman;
                                    static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                }
                                break;
                            }
                            case 3:
                            {
                                uHuman* t23 = mpHuman;
                                t23->requestJustEffect();
                                uHuman* t25 = mpHuman;
                                f32 t26 = t25->getJobAdjustParam(39u);
                                uHuman* t27 = mpHuman;
                                t27->setMotionSpeed(0u, t26);
                                if ((nowAct - 4109u) > 1u) {
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                } else {
                                    sSound* t29 = sSound::getInstance();
                                    uHuman* t30 = mpHuman;
                                    cpMotionSe* t31 = t30->mpMotionSe;
                                    rSoundRequest* t32 = t31->getRequest(2u);
                                    uHuman* t34 = mpHuman;
                                    static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                }
                                break;
                            }
                            default:
                            {
                                uHuman* t27 = mpHuman;
                                t27->setMotionSpeed(0u, t17);
                                if ((nowAct - 4109u) > 1u) {
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                } else {
                                    sSound* t29 = sSound::getInstance();
                                    uHuman* t30 = mpHuman;
                                    cpMotionSe* t31 = t30->mpMotionSe;
                                    rSoundRequest* t32 = t31->getRequest(2u);
                                    uHuman* t34 = mpHuman;
                                    static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                }
                                break;
                            }
                        }
                    }
                }
            }
        }
    } else {
        u8 t3 = t2->mCurrentJob_pri;
        if (t3 != 7) {
            mJustAction = false;
            cpActionManager* t5 = t1->getActMgrPtr();
            if (t5 == nullptr) {
                getCustomSkillIDAndLevelFromActNo(4105u);
                setCstmResource(nHuman::CUSTOM_SKILL_ID_06);
                uDDOModel* t9 = mpModel;
                const cActParam* t10 = mpParam;
                u32 t11 = t10->getMotNo0();
                float t12 = 5.0f;
                float t13 = 1.0f;
                t9->setDDOMotion(MOT_BASE, t11, true, 0u, t12, 0.0f, t13);
                uHuman* t15 = mpHuman;
                cpActionManager* t16 = t15->getActMgrPtr();
                if (t16 == nullptr) {
                    mIsHitBraid = false;
                    mIsHitFollow = false;
                    mIsHitBraidEnd = false;
                    mIsHitFollowEnd = false;
                    uHuman* t36 = mpHuman;
                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                    uHuman* t39 = mpHuman;
                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                } else {
                    u32 nowAct = t16->getActionNo();
                    float t17 = 1.0f;
                    switch (nowAct - 4107u) {
                        case 0:
                        {
                            uHuman* t18 = mpHuman;
                            f32 t26 = t18->getJobAdjustParam(36u);
                            uHuman* t27 = mpHuman;
                            t27->setMotionSpeed(0u, t26);
                            if ((nowAct - 4109u) > 1u) {
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            } else {
                                sSound* t29 = sSound::getInstance();
                                uHuman* t30 = mpHuman;
                                cpMotionSe* t31 = t30->mpMotionSe;
                                rSoundRequest* t32 = t31->getRequest(2u);
                                uHuman* t34 = mpHuman;
                                static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            }
                            break;
                        }
                        case 1:
                        {
                            uHuman* t19 = mpHuman;
                            f32 t26 = t19->getJobAdjustParam(38u);
                            uHuman* t27 = mpHuman;
                            t27->setMotionSpeed(0u, t26);
                            if ((nowAct - 4109u) > 1u) {
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            } else {
                                sSound* t29 = sSound::getInstance();
                                uHuman* t30 = mpHuman;
                                cpMotionSe* t31 = t30->mpMotionSe;
                                rSoundRequest* t32 = t31->getRequest(2u);
                                uHuman* t34 = mpHuman;
                                static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            }
                            break;
                        }
                        case 2:
                        {
                            uHuman* t20 = mpHuman;
                            t20->requestJustEffect();
                            uHuman* t22 = mpHuman;
                            f32 t26 = t22->getJobAdjustParam(37u);
                            uHuman* t27 = mpHuman;
                            t27->setMotionSpeed(0u, t26);
                            if ((nowAct - 4109u) > 1u) {
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            } else {
                                sSound* t29 = sSound::getInstance();
                                uHuman* t30 = mpHuman;
                                cpMotionSe* t31 = t30->mpMotionSe;
                                rSoundRequest* t32 = t31->getRequest(2u);
                                uHuman* t34 = mpHuman;
                                static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            }
                            break;
                        }
                        case 3:
                        {
                            uHuman* t23 = mpHuman;
                            t23->requestJustEffect();
                            uHuman* t25 = mpHuman;
                            f32 t26 = t25->getJobAdjustParam(39u);
                            uHuman* t27 = mpHuman;
                            t27->setMotionSpeed(0u, t26);
                            if ((nowAct - 4109u) > 1u) {
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            } else {
                                sSound* t29 = sSound::getInstance();
                                uHuman* t30 = mpHuman;
                                cpMotionSe* t31 = t30->mpMotionSe;
                                rSoundRequest* t32 = t31->getRequest(2u);
                                uHuman* t34 = mpHuman;
                                static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            }
                            break;
                        }
                        default:
                        {
                            uHuman* t27 = mpHuman;
                            t27->setMotionSpeed(0u, t17);
                            if ((nowAct - 4109u) > 1u) {
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            } else {
                                sSound* t29 = sSound::getInstance();
                                uHuman* t30 = mpHuman;
                                cpMotionSe* t31 = t30->mpMotionSe;
                                rSoundRequest* t32 = t31->getRequest(2u);
                                uHuman* t34 = mpHuman;
                                static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            }
                            break;
                        }
                    }
                }
            } else {
                u32 t6 = t5->getActionNo();
                if ((t6 - 4109u) > 26u) {
                    getCustomSkillIDAndLevelFromActNo(4105u);
                    setCstmResource(nHuman::CUSTOM_SKILL_ID_06);
                    uDDOModel* t9 = mpModel;
                    const cActParam* t10 = mpParam;
                    u32 t11 = t10->getMotNo0();
                    float t12 = 5.0f;
                    float t13 = 1.0f;
                    t9->setDDOMotion(MOT_BASE, t11, true, 0u, t12, 0.0f, t13);
                    uHuman* t15 = mpHuman;
                    cpActionManager* t16 = t15->getActMgrPtr();
                    if (t16 == nullptr) {
                        mIsHitBraid = false;
                        mIsHitFollow = false;
                        mIsHitBraidEnd = false;
                        mIsHitFollowEnd = false;
                        uHuman* t36 = mpHuman;
                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                        uHuman* t39 = mpHuman;
                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                    } else {
                        u32 nowAct = t16->getActionNo();
                        float t17 = 1.0f;
                        switch (nowAct - 4107u) {
                            case 0:
                            {
                                uHuman* t18 = mpHuman;
                                f32 t26 = t18->getJobAdjustParam(36u);
                                uHuman* t27 = mpHuman;
                                t27->setMotionSpeed(0u, t26);
                                if ((nowAct - 4109u) > 1u) {
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                } else {
                                    sSound* t29 = sSound::getInstance();
                                    uHuman* t30 = mpHuman;
                                    cpMotionSe* t31 = t30->mpMotionSe;
                                    rSoundRequest* t32 = t31->getRequest(2u);
                                    uHuman* t34 = mpHuman;
                                    static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                }
                                break;
                            }
                            case 1:
                            {
                                uHuman* t19 = mpHuman;
                                f32 t26 = t19->getJobAdjustParam(38u);
                                uHuman* t27 = mpHuman;
                                t27->setMotionSpeed(0u, t26);
                                if ((nowAct - 4109u) > 1u) {
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                } else {
                                    sSound* t29 = sSound::getInstance();
                                    uHuman* t30 = mpHuman;
                                    cpMotionSe* t31 = t30->mpMotionSe;
                                    rSoundRequest* t32 = t31->getRequest(2u);
                                    uHuman* t34 = mpHuman;
                                    static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                }
                                break;
                            }
                            case 2:
                            {
                                uHuman* t20 = mpHuman;
                                t20->requestJustEffect();
                                uHuman* t22 = mpHuman;
                                f32 t26 = t22->getJobAdjustParam(37u);
                                uHuman* t27 = mpHuman;
                                t27->setMotionSpeed(0u, t26);
                                if ((nowAct - 4109u) > 1u) {
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                } else {
                                    sSound* t29 = sSound::getInstance();
                                    uHuman* t30 = mpHuman;
                                    cpMotionSe* t31 = t30->mpMotionSe;
                                    rSoundRequest* t32 = t31->getRequest(2u);
                                    uHuman* t34 = mpHuman;
                                    static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                }
                                break;
                            }
                            case 3:
                            {
                                uHuman* t23 = mpHuman;
                                t23->requestJustEffect();
                                uHuman* t25 = mpHuman;
                                f32 t26 = t25->getJobAdjustParam(39u);
                                uHuman* t27 = mpHuman;
                                t27->setMotionSpeed(0u, t26);
                                if ((nowAct - 4109u) > 1u) {
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                } else {
                                    sSound* t29 = sSound::getInstance();
                                    uHuman* t30 = mpHuman;
                                    cpMotionSe* t31 = t30->mpMotionSe;
                                    rSoundRequest* t32 = t31->getRequest(2u);
                                    uHuman* t34 = mpHuman;
                                    static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                }
                                break;
                            }
                            default:
                            {
                                uHuman* t27 = mpHuman;
                                t27->setMotionSpeed(0u, t17);
                                if ((nowAct - 4109u) > 1u) {
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                } else {
                                    sSound* t29 = sSound::getInstance();
                                    uHuman* t30 = mpHuman;
                                    cpMotionSe* t31 = t30->mpMotionSe;
                                    rSoundRequest* t32 = t31->getRequest(2u);
                                    uHuman* t34 = mpHuman;
                                    static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                }
                                break;
                            }
                        }
                    }
                } else {
                    if (((0x5008003u >> ((t6 - 4109u) & 31u)) & 1u) == 0) {
                        getCustomSkillIDAndLevelFromActNo(4105u);
                        setCstmResource(nHuman::CUSTOM_SKILL_ID_06);
                        uDDOModel* t9 = mpModel;
                        const cActParam* t10 = mpParam;
                        u32 t11 = t10->getMotNo0();
                        float t12 = 5.0f;
                        float t13 = 1.0f;
                        t9->setDDOMotion(MOT_BASE, t11, true, 0u, t12, 0.0f, t13);
                        uHuman* t15 = mpHuman;
                        cpActionManager* t16 = t15->getActMgrPtr();
                        if (t16 == nullptr) {
                            mIsHitBraid = false;
                            mIsHitFollow = false;
                            mIsHitBraidEnd = false;
                            mIsHitFollowEnd = false;
                            uHuman* t36 = mpHuman;
                            cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                            t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                            uHuman* t39 = mpHuman;
                            cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                            t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                        } else {
                            u32 nowAct = t16->getActionNo();
                            float t17 = 1.0f;
                            switch (nowAct - 4107u) {
                                case 0:
                                {
                                    uHuman* t18 = mpHuman;
                                    f32 t26 = t18->getJobAdjustParam(36u);
                                    uHuman* t27 = mpHuman;
                                    t27->setMotionSpeed(0u, t26);
                                    if ((nowAct - 4109u) > 1u) {
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    } else {
                                        sSound* t29 = sSound::getInstance();
                                        uHuman* t30 = mpHuman;
                                        cpMotionSe* t31 = t30->mpMotionSe;
                                        rSoundRequest* t32 = t31->getRequest(2u);
                                        uHuman* t34 = mpHuman;
                                        static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    }
                                    break;
                                }
                                case 1:
                                {
                                    uHuman* t19 = mpHuman;
                                    f32 t26 = t19->getJobAdjustParam(38u);
                                    uHuman* t27 = mpHuman;
                                    t27->setMotionSpeed(0u, t26);
                                    if ((nowAct - 4109u) > 1u) {
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    } else {
                                        sSound* t29 = sSound::getInstance();
                                        uHuman* t30 = mpHuman;
                                        cpMotionSe* t31 = t30->mpMotionSe;
                                        rSoundRequest* t32 = t31->getRequest(2u);
                                        uHuman* t34 = mpHuman;
                                        static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    }
                                    break;
                                }
                                case 2:
                                {
                                    uHuman* t20 = mpHuman;
                                    t20->requestJustEffect();
                                    uHuman* t22 = mpHuman;
                                    f32 t26 = t22->getJobAdjustParam(37u);
                                    uHuman* t27 = mpHuman;
                                    t27->setMotionSpeed(0u, t26);
                                    if ((nowAct - 4109u) > 1u) {
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    } else {
                                        sSound* t29 = sSound::getInstance();
                                        uHuman* t30 = mpHuman;
                                        cpMotionSe* t31 = t30->mpMotionSe;
                                        rSoundRequest* t32 = t31->getRequest(2u);
                                        uHuman* t34 = mpHuman;
                                        static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    }
                                    break;
                                }
                                case 3:
                                {
                                    uHuman* t23 = mpHuman;
                                    t23->requestJustEffect();
                                    uHuman* t25 = mpHuman;
                                    f32 t26 = t25->getJobAdjustParam(39u);
                                    uHuman* t27 = mpHuman;
                                    t27->setMotionSpeed(0u, t26);
                                    if ((nowAct - 4109u) > 1u) {
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    } else {
                                        sSound* t29 = sSound::getInstance();
                                        uHuman* t30 = mpHuman;
                                        cpMotionSe* t31 = t30->mpMotionSe;
                                        rSoundRequest* t32 = t31->getRequest(2u);
                                        uHuman* t34 = mpHuman;
                                        static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    }
                                    break;
                                }
                                default:
                                {
                                    uHuman* t27 = mpHuman;
                                    t27->setMotionSpeed(0u, t17);
                                    if ((nowAct - 4109u) > 1u) {
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    } else {
                                        sSound* t29 = sSound::getInstance();
                                        uHuman* t30 = mpHuman;
                                        cpMotionSe* t31 = t30->mpMotionSe;
                                        rSoundRequest* t32 = t31->getRequest(2u);
                                        uHuman* t34 = mpHuman;
                                        static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    }
                                    break;
                                }
                            }
                        }
                    } else {
                        mJustAction = true;
                        getCustomSkillIDAndLevelFromActNo(4105u);
                        setCstmResource(nHuman::CUSTOM_SKILL_ID_06);
                        uDDOModel* t9 = mpModel;
                        const cActParam* t10 = mpParam;
                        u32 t11 = t10->getMotNo0();
                        float t12 = 5.0f;
                        float t13 = 1.0f;
                        t9->setDDOMotion(MOT_BASE, t11, true, 0u, t12, 0.0f, t13);
                        uHuman* t15 = mpHuman;
                        cpActionManager* t16 = t15->getActMgrPtr();
                        if (t16 == nullptr) {
                            mIsHitBraid = false;
                            mIsHitFollow = false;
                            mIsHitBraidEnd = false;
                            mIsHitFollowEnd = false;
                            uHuman* t36 = mpHuman;
                            cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                            t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                            uHuman* t39 = mpHuman;
                            cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                            t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                        } else {
                            u32 nowAct = t16->getActionNo();
                            float t17 = 1.0f;
                            switch (nowAct - 4107u) {
                                case 0:
                                {
                                    uHuman* t18 = mpHuman;
                                    f32 t26 = t18->getJobAdjustParam(36u);
                                    uHuman* t27 = mpHuman;
                                    t27->setMotionSpeed(0u, t26);
                                    if ((nowAct - 4109u) > 1u) {
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    } else {
                                        sSound* t29 = sSound::getInstance();
                                        uHuman* t30 = mpHuman;
                                        cpMotionSe* t31 = t30->mpMotionSe;
                                        rSoundRequest* t32 = t31->getRequest(2u);
                                        uHuman* t34 = mpHuman;
                                        static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    }
                                    break;
                                }
                                case 1:
                                {
                                    uHuman* t19 = mpHuman;
                                    f32 t26 = t19->getJobAdjustParam(38u);
                                    uHuman* t27 = mpHuman;
                                    t27->setMotionSpeed(0u, t26);
                                    if ((nowAct - 4109u) > 1u) {
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    } else {
                                        sSound* t29 = sSound::getInstance();
                                        uHuman* t30 = mpHuman;
                                        cpMotionSe* t31 = t30->mpMotionSe;
                                        rSoundRequest* t32 = t31->getRequest(2u);
                                        uHuman* t34 = mpHuman;
                                        static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    }
                                    break;
                                }
                                case 2:
                                {
                                    uHuman* t20 = mpHuman;
                                    t20->requestJustEffect();
                                    uHuman* t22 = mpHuman;
                                    f32 t26 = t22->getJobAdjustParam(37u);
                                    uHuman* t27 = mpHuman;
                                    t27->setMotionSpeed(0u, t26);
                                    if ((nowAct - 4109u) > 1u) {
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    } else {
                                        sSound* t29 = sSound::getInstance();
                                        uHuman* t30 = mpHuman;
                                        cpMotionSe* t31 = t30->mpMotionSe;
                                        rSoundRequest* t32 = t31->getRequest(2u);
                                        uHuman* t34 = mpHuman;
                                        static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    }
                                    break;
                                }
                                case 3:
                                {
                                    uHuman* t23 = mpHuman;
                                    t23->requestJustEffect();
                                    uHuman* t25 = mpHuman;
                                    f32 t26 = t25->getJobAdjustParam(39u);
                                    uHuman* t27 = mpHuman;
                                    t27->setMotionSpeed(0u, t26);
                                    if ((nowAct - 4109u) > 1u) {
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    } else {
                                        sSound* t29 = sSound::getInstance();
                                        uHuman* t30 = mpHuman;
                                        cpMotionSe* t31 = t30->mpMotionSe;
                                        rSoundRequest* t32 = t31->getRequest(2u);
                                        uHuman* t34 = mpHuman;
                                        static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    }
                                    break;
                                }
                                default:
                                {
                                    uHuman* t27 = mpHuman;
                                    t27->setMotionSpeed(0u, t17);
                                    if ((nowAct - 4109u) > 1u) {
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    } else {
                                        sSound* t29 = sSound::getInstance();
                                        uHuman* t30 = mpHuman;
                                        cpMotionSe* t31 = t30->mpMotionSe;
                                        rSoundRequest* t32 = t31->getRequest(2u);
                                        uHuman* t34 = mpHuman;
                                        static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        } else {
            cpJob07* t4 = t1->mpJob07;
            t4->mActiveEndure = true;
            mJustAction = false;
            cpActionManager* t5 = t1->getActMgrPtr();
            if (t5 == nullptr) {
                getCustomSkillIDAndLevelFromActNo(4105u);
                setCstmResource(nHuman::CUSTOM_SKILL_ID_06);
                uDDOModel* t9 = mpModel;
                const cActParam* t10 = mpParam;
                u32 t11 = t10->getMotNo0();
                float t12 = 5.0f;
                float t13 = 1.0f;
                t9->setDDOMotion(MOT_BASE, t11, true, 0u, t12, 0.0f, t13);
                uHuman* t15 = mpHuman;
                cpActionManager* t16 = t15->getActMgrPtr();
                if (t16 == nullptr) {
                    mIsHitBraid = false;
                    mIsHitFollow = false;
                    mIsHitBraidEnd = false;
                    mIsHitFollowEnd = false;
                    uHuman* t36 = mpHuman;
                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                    uHuman* t39 = mpHuman;
                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                } else {
                    u32 nowAct = t16->getActionNo();
                    float t17 = 1.0f;
                    switch (nowAct - 4107u) {
                        case 0:
                        {
                            uHuman* t18 = mpHuman;
                            f32 t26 = t18->getJobAdjustParam(36u);
                            uHuman* t27 = mpHuman;
                            t27->setMotionSpeed(0u, t26);
                            if ((nowAct - 4109u) > 1u) {
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            } else {
                                sSound* t29 = sSound::getInstance();
                                uHuman* t30 = mpHuman;
                                cpMotionSe* t31 = t30->mpMotionSe;
                                rSoundRequest* t32 = t31->getRequest(2u);
                                uHuman* t34 = mpHuman;
                                static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            }
                            break;
                        }
                        case 1:
                        {
                            uHuman* t19 = mpHuman;
                            f32 t26 = t19->getJobAdjustParam(38u);
                            uHuman* t27 = mpHuman;
                            t27->setMotionSpeed(0u, t26);
                            if ((nowAct - 4109u) > 1u) {
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            } else {
                                sSound* t29 = sSound::getInstance();
                                uHuman* t30 = mpHuman;
                                cpMotionSe* t31 = t30->mpMotionSe;
                                rSoundRequest* t32 = t31->getRequest(2u);
                                uHuman* t34 = mpHuman;
                                static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            }
                            break;
                        }
                        case 2:
                        {
                            uHuman* t20 = mpHuman;
                            t20->requestJustEffect();
                            uHuman* t22 = mpHuman;
                            f32 t26 = t22->getJobAdjustParam(37u);
                            uHuman* t27 = mpHuman;
                            t27->setMotionSpeed(0u, t26);
                            if ((nowAct - 4109u) > 1u) {
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            } else {
                                sSound* t29 = sSound::getInstance();
                                uHuman* t30 = mpHuman;
                                cpMotionSe* t31 = t30->mpMotionSe;
                                rSoundRequest* t32 = t31->getRequest(2u);
                                uHuman* t34 = mpHuman;
                                static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            }
                            break;
                        }
                        case 3:
                        {
                            uHuman* t23 = mpHuman;
                            t23->requestJustEffect();
                            uHuman* t25 = mpHuman;
                            f32 t26 = t25->getJobAdjustParam(39u);
                            uHuman* t27 = mpHuman;
                            t27->setMotionSpeed(0u, t26);
                            if ((nowAct - 4109u) > 1u) {
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            } else {
                                sSound* t29 = sSound::getInstance();
                                uHuman* t30 = mpHuman;
                                cpMotionSe* t31 = t30->mpMotionSe;
                                rSoundRequest* t32 = t31->getRequest(2u);
                                uHuman* t34 = mpHuman;
                                static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            }
                            break;
                        }
                        default:
                        {
                            uHuman* t27 = mpHuman;
                            t27->setMotionSpeed(0u, t17);
                            if ((nowAct - 4109u) > 1u) {
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            } else {
                                sSound* t29 = sSound::getInstance();
                                uHuman* t30 = mpHuman;
                                cpMotionSe* t31 = t30->mpMotionSe;
                                rSoundRequest* t32 = t31->getRequest(2u);
                                uHuman* t34 = mpHuman;
                                static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                mIsHitBraid = false;
                                mIsHitFollow = false;
                                mIsHitBraidEnd = false;
                                mIsHitFollowEnd = false;
                                uHuman* t36 = mpHuman;
                                cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                uHuman* t39 = mpHuman;
                                cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                            }
                            break;
                        }
                    }
                }
            } else {
                u32 t6 = t5->getActionNo();
                if ((t6 - 4109u) > 26u) {
                    getCustomSkillIDAndLevelFromActNo(4105u);
                    setCstmResource(nHuman::CUSTOM_SKILL_ID_06);
                    uDDOModel* t9 = mpModel;
                    const cActParam* t10 = mpParam;
                    u32 t11 = t10->getMotNo0();
                    float t12 = 5.0f;
                    float t13 = 1.0f;
                    t9->setDDOMotion(MOT_BASE, t11, true, 0u, t12, 0.0f, t13);
                    uHuman* t15 = mpHuman;
                    cpActionManager* t16 = t15->getActMgrPtr();
                    if (t16 == nullptr) {
                        mIsHitBraid = false;
                        mIsHitFollow = false;
                        mIsHitBraidEnd = false;
                        mIsHitFollowEnd = false;
                        uHuman* t36 = mpHuman;
                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                        uHuman* t39 = mpHuman;
                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                    } else {
                        u32 nowAct = t16->getActionNo();
                        float t17 = 1.0f;
                        switch (nowAct - 4107u) {
                            case 0:
                            {
                                uHuman* t18 = mpHuman;
                                f32 t26 = t18->getJobAdjustParam(36u);
                                uHuman* t27 = mpHuman;
                                t27->setMotionSpeed(0u, t26);
                                if ((nowAct - 4109u) > 1u) {
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                } else {
                                    sSound* t29 = sSound::getInstance();
                                    uHuman* t30 = mpHuman;
                                    cpMotionSe* t31 = t30->mpMotionSe;
                                    rSoundRequest* t32 = t31->getRequest(2u);
                                    uHuman* t34 = mpHuman;
                                    static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                }
                                break;
                            }
                            case 1:
                            {
                                uHuman* t19 = mpHuman;
                                f32 t26 = t19->getJobAdjustParam(38u);
                                uHuman* t27 = mpHuman;
                                t27->setMotionSpeed(0u, t26);
                                if ((nowAct - 4109u) > 1u) {
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                } else {
                                    sSound* t29 = sSound::getInstance();
                                    uHuman* t30 = mpHuman;
                                    cpMotionSe* t31 = t30->mpMotionSe;
                                    rSoundRequest* t32 = t31->getRequest(2u);
                                    uHuman* t34 = mpHuman;
                                    static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                }
                                break;
                            }
                            case 2:
                            {
                                uHuman* t20 = mpHuman;
                                t20->requestJustEffect();
                                uHuman* t22 = mpHuman;
                                f32 t26 = t22->getJobAdjustParam(37u);
                                uHuman* t27 = mpHuman;
                                t27->setMotionSpeed(0u, t26);
                                if ((nowAct - 4109u) > 1u) {
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                } else {
                                    sSound* t29 = sSound::getInstance();
                                    uHuman* t30 = mpHuman;
                                    cpMotionSe* t31 = t30->mpMotionSe;
                                    rSoundRequest* t32 = t31->getRequest(2u);
                                    uHuman* t34 = mpHuman;
                                    static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                }
                                break;
                            }
                            case 3:
                            {
                                uHuman* t23 = mpHuman;
                                t23->requestJustEffect();
                                uHuman* t25 = mpHuman;
                                f32 t26 = t25->getJobAdjustParam(39u);
                                uHuman* t27 = mpHuman;
                                t27->setMotionSpeed(0u, t26);
                                if ((nowAct - 4109u) > 1u) {
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                } else {
                                    sSound* t29 = sSound::getInstance();
                                    uHuman* t30 = mpHuman;
                                    cpMotionSe* t31 = t30->mpMotionSe;
                                    rSoundRequest* t32 = t31->getRequest(2u);
                                    uHuman* t34 = mpHuman;
                                    static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                }
                                break;
                            }
                            default:
                            {
                                uHuman* t27 = mpHuman;
                                t27->setMotionSpeed(0u, t17);
                                if ((nowAct - 4109u) > 1u) {
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                } else {
                                    sSound* t29 = sSound::getInstance();
                                    uHuman* t30 = mpHuman;
                                    cpMotionSe* t31 = t30->mpMotionSe;
                                    rSoundRequest* t32 = t31->getRequest(2u);
                                    uHuman* t34 = mpHuman;
                                    static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                    mIsHitBraid = false;
                                    mIsHitFollow = false;
                                    mIsHitBraidEnd = false;
                                    mIsHitFollowEnd = false;
                                    uHuman* t36 = mpHuman;
                                    cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                    t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                    uHuman* t39 = mpHuman;
                                    cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                    t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                }
                                break;
                            }
                        }
                    }
                } else {
                    if (((0x5008003u >> ((t6 - 4109u) & 31u)) & 1u) == 0) {
                        getCustomSkillIDAndLevelFromActNo(4105u);
                        setCstmResource(nHuman::CUSTOM_SKILL_ID_06);
                        uDDOModel* t9 = mpModel;
                        const cActParam* t10 = mpParam;
                        u32 t11 = t10->getMotNo0();
                        float t12 = 5.0f;
                        float t13 = 1.0f;
                        t9->setDDOMotion(MOT_BASE, t11, true, 0u, t12, 0.0f, t13);
                        uHuman* t15 = mpHuman;
                        cpActionManager* t16 = t15->getActMgrPtr();
                        if (t16 == nullptr) {
                            mIsHitBraid = false;
                            mIsHitFollow = false;
                            mIsHitBraidEnd = false;
                            mIsHitFollowEnd = false;
                            uHuman* t36 = mpHuman;
                            cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                            t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                            uHuman* t39 = mpHuman;
                            cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                            t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                        } else {
                            u32 nowAct = t16->getActionNo();
                            float t17 = 1.0f;
                            switch (nowAct - 4107u) {
                                case 0:
                                {
                                    uHuman* t18 = mpHuman;
                                    f32 t26 = t18->getJobAdjustParam(36u);
                                    uHuman* t27 = mpHuman;
                                    t27->setMotionSpeed(0u, t26);
                                    if ((nowAct - 4109u) > 1u) {
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    } else {
                                        sSound* t29 = sSound::getInstance();
                                        uHuman* t30 = mpHuman;
                                        cpMotionSe* t31 = t30->mpMotionSe;
                                        rSoundRequest* t32 = t31->getRequest(2u);
                                        uHuman* t34 = mpHuman;
                                        static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    }
                                    break;
                                }
                                case 1:
                                {
                                    uHuman* t19 = mpHuman;
                                    f32 t26 = t19->getJobAdjustParam(38u);
                                    uHuman* t27 = mpHuman;
                                    t27->setMotionSpeed(0u, t26);
                                    if ((nowAct - 4109u) > 1u) {
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    } else {
                                        sSound* t29 = sSound::getInstance();
                                        uHuman* t30 = mpHuman;
                                        cpMotionSe* t31 = t30->mpMotionSe;
                                        rSoundRequest* t32 = t31->getRequest(2u);
                                        uHuman* t34 = mpHuman;
                                        static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    }
                                    break;
                                }
                                case 2:
                                {
                                    uHuman* t20 = mpHuman;
                                    t20->requestJustEffect();
                                    uHuman* t22 = mpHuman;
                                    f32 t26 = t22->getJobAdjustParam(37u);
                                    uHuman* t27 = mpHuman;
                                    t27->setMotionSpeed(0u, t26);
                                    if ((nowAct - 4109u) > 1u) {
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    } else {
                                        sSound* t29 = sSound::getInstance();
                                        uHuman* t30 = mpHuman;
                                        cpMotionSe* t31 = t30->mpMotionSe;
                                        rSoundRequest* t32 = t31->getRequest(2u);
                                        uHuman* t34 = mpHuman;
                                        static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    }
                                    break;
                                }
                                case 3:
                                {
                                    uHuman* t23 = mpHuman;
                                    t23->requestJustEffect();
                                    uHuman* t25 = mpHuman;
                                    f32 t26 = t25->getJobAdjustParam(39u);
                                    uHuman* t27 = mpHuman;
                                    t27->setMotionSpeed(0u, t26);
                                    if ((nowAct - 4109u) > 1u) {
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    } else {
                                        sSound* t29 = sSound::getInstance();
                                        uHuman* t30 = mpHuman;
                                        cpMotionSe* t31 = t30->mpMotionSe;
                                        rSoundRequest* t32 = t31->getRequest(2u);
                                        uHuman* t34 = mpHuman;
                                        static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    }
                                    break;
                                }
                                default:
                                {
                                    uHuman* t27 = mpHuman;
                                    t27->setMotionSpeed(0u, t17);
                                    if ((nowAct - 4109u) > 1u) {
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    } else {
                                        sSound* t29 = sSound::getInstance();
                                        uHuman* t30 = mpHuman;
                                        cpMotionSe* t31 = t30->mpMotionSe;
                                        rSoundRequest* t32 = t31->getRequest(2u);
                                        uHuman* t34 = mpHuman;
                                        static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    }
                                    break;
                                }
                            }
                        }
                    } else {
                        mJustAction = true;
                        getCustomSkillIDAndLevelFromActNo(4105u);
                        setCstmResource(nHuman::CUSTOM_SKILL_ID_06);
                        uDDOModel* t9 = mpModel;
                        const cActParam* t10 = mpParam;
                        u32 t11 = t10->getMotNo0();
                        float t12 = 5.0f;
                        float t13 = 1.0f;
                        t9->setDDOMotion(MOT_BASE, t11, true, 0u, t12, 0.0f, t13);
                        uHuman* t15 = mpHuman;
                        cpActionManager* t16 = t15->getActMgrPtr();
                        if (t16 == nullptr) {
                            mIsHitBraid = false;
                            mIsHitFollow = false;
                            mIsHitBraidEnd = false;
                            mIsHitFollowEnd = false;
                            uHuman* t36 = mpHuman;
                            cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                            t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                            uHuman* t39 = mpHuman;
                            cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                            t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                        } else {
                            u32 nowAct = t16->getActionNo();
                            float t17 = 1.0f;
                            switch (nowAct - 4107u) {
                                case 0:
                                {
                                    uHuman* t18 = mpHuman;
                                    f32 t26 = t18->getJobAdjustParam(36u);
                                    uHuman* t27 = mpHuman;
                                    t27->setMotionSpeed(0u, t26);
                                    if ((nowAct - 4109u) > 1u) {
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    } else {
                                        sSound* t29 = sSound::getInstance();
                                        uHuman* t30 = mpHuman;
                                        cpMotionSe* t31 = t30->mpMotionSe;
                                        rSoundRequest* t32 = t31->getRequest(2u);
                                        uHuman* t34 = mpHuman;
                                        static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    }
                                    break;
                                }
                                case 1:
                                {
                                    uHuman* t19 = mpHuman;
                                    f32 t26 = t19->getJobAdjustParam(38u);
                                    uHuman* t27 = mpHuman;
                                    t27->setMotionSpeed(0u, t26);
                                    if ((nowAct - 4109u) > 1u) {
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    } else {
                                        sSound* t29 = sSound::getInstance();
                                        uHuman* t30 = mpHuman;
                                        cpMotionSe* t31 = t30->mpMotionSe;
                                        rSoundRequest* t32 = t31->getRequest(2u);
                                        uHuman* t34 = mpHuman;
                                        static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    }
                                    break;
                                }
                                case 2:
                                {
                                    uHuman* t20 = mpHuman;
                                    t20->requestJustEffect();
                                    uHuman* t22 = mpHuman;
                                    f32 t26 = t22->getJobAdjustParam(37u);
                                    uHuman* t27 = mpHuman;
                                    t27->setMotionSpeed(0u, t26);
                                    if ((nowAct - 4109u) > 1u) {
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    } else {
                                        sSound* t29 = sSound::getInstance();
                                        uHuman* t30 = mpHuman;
                                        cpMotionSe* t31 = t30->mpMotionSe;
                                        rSoundRequest* t32 = t31->getRequest(2u);
                                        uHuman* t34 = mpHuman;
                                        static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    }
                                    break;
                                }
                                case 3:
                                {
                                    uHuman* t23 = mpHuman;
                                    t23->requestJustEffect();
                                    uHuman* t25 = mpHuman;
                                    f32 t26 = t25->getJobAdjustParam(39u);
                                    uHuman* t27 = mpHuman;
                                    t27->setMotionSpeed(0u, t26);
                                    if ((nowAct - 4109u) > 1u) {
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    } else {
                                        sSound* t29 = sSound::getInstance();
                                        uHuman* t30 = mpHuman;
                                        cpMotionSe* t31 = t30->mpMotionSe;
                                        rSoundRequest* t32 = t31->getRequest(2u);
                                        uHuman* t34 = mpHuman;
                                        static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    }
                                    break;
                                }
                                default:
                                {
                                    uHuman* t27 = mpHuman;
                                    t27->setMotionSpeed(0u, t17);
                                    if ((nowAct - 4109u) > 1u) {
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    } else {
                                        sSound* t29 = sSound::getInstance();
                                        uHuman* t30 = mpHuman;
                                        cpMotionSe* t31 = t30->mpMotionSe;
                                        rSoundRequest* t32 = t31->getRequest(2u);
                                        uHuman* t34 = mpHuman;
                                        static_cast<sSoundExt*>(t29)->requestSeEx(t32, 101u, static_cast<MtObject*>(t34), static_cast<const uCoord*>(t34), -1);
                                        mIsHitBraid = false;
                                        mIsHitFollow = false;
                                        mIsHitBraidEnd = false;
                                        mIsHitFollowEnd = false;
                                        uHuman* t36 = mpHuman;
                                        cpSequenceCtrl* t37 = t36->getSequenceCtrlPtr();
                                        t37->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                                        uHuman* t39 = mpHuman;
                                        cpSequenceCtrl* t40 = t39->getSequenceCtrlPtr();
                                        t40->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void cJob07Custom06MajinBreakRelease::move() {
    this->cHumanCustomBase::move();
    if (mJustAction) {
        if (mpHuman->getContextPlayerInfo() != nullptr) {
            s32 ab_lv;
            s32 ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0u)) {
                mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate * (static_cast<float>(ab_param) / 100.0f);
            }
        }
    }
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
    if (!mIsHitBraidEnd) {
        bool t0 = mIsHitBraid;
        s32 t1 = mpHuman->getSequenceCtrlPtr()->getSequenceCount(0);
        if (t0) {
            if (t1 > 1) {
                if (mpParam->getUParam1() != 0) {
                    mpHuman->getObjCollisionPtr()->killNode(2u, mpParam->getUParam1());
                    mIsHitBraid = false;
                    mIsHitBraidEnd = true;
                }
            }
        } else {
            if (t1 > 0) {
                if (mpParam->getUParam1() != 0) {
                    mpHuman->getObjCollisionPtr()->createNodeFromIndex(2u, static_cast<s32>(mpParam->getUParam1()), false, 0xFFFFFFFFu);
                    mIsHitBraid = true;
                }
            }
        }
    }
    if (!mIsHitFollowEnd) {
        bool t2 = mIsHitFollow;
        s32 t3 = mpHuman->getSequenceCtrlPtr()->getSequenceCount(1);
        if (t2) {
            if (t3 > 1) {
                if (mpParam->getUParam2() != 0) {
                    mpHuman->getObjCollisionPtr()->killNode(2u, mpParam->getUParam2());
                    mIsHitFollow = false;
                    mIsHitFollowEnd = true;
                }
            }
        } else {
            if (t3 > 0) {
                if (mpParam->getUParam2() != 0) {
                    mpHuman->getObjCollisionPtr()->createNodeFromIndex(2u, static_cast<s32>(mpParam->getUParam2()), false, 0xFFFFFFFFu);
                    mIsHitFollow = true;
                }
            }
        }
    }
}

void cJob07Custom06MajinBreakRelease::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
    if (mIsHitBraid) {
        mpHuman->getObjCollisionPtr()->killNode(2u, mpParam->getUParam1());
    }
    if (!mIsHitFollow) {
        return;
    }
    mpHuman->getObjCollisionPtr()->killNode(2u, mpParam->getUParam2());
}

MtObject* cJob07Custom06MajinBreakRelease::MyDTI::newInstance() const {
    return new (16u) cJob07Custom06MajinBreakRelease;
}

const MtDTI& cJob07Custom07DivineCounter00::getDTI() const {
    return cJob07Custom07DivineCounter00::DTI;
}

void cJob07Custom07DivineCounter00::init() {
    this->cHumanCustomBase::init();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
            mpHuman->mpJob07->mActiveEndure = true;
        }
    }
    mJustAction = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        u32 t0 = mpHuman->getActMgrPtr()->getActionNo();
        if ((t0 - 4109u) <= 26u) {
            if (((0x5008003u >> ((t0 - 4109u) & 31u)) & 1u) != 0) {
                mJustAction = true;
            }
        }
        mWaitTime = 0.0f;
        mNowTime = 0.0f;
        getCustomSkillIDAndLevelFromActNo(4111u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_07);
        mpModel->setDDOMotion(MOT_BASE, 1164u, true, 0u, 5.0f, 0.0f, 1.0f);
        if (static_cast<int>(mSkillLv) > 5) {
            mWaitTime = mpHuman->getJobAdjustParam(33u);
        } else {
            mWaitTime = mpHuman->getJobAdjustParam(32u);
        }
        if (mpHuman->mpJob07 != nullptr) {
            mpHuman->mpJob07->mIsCanDivineCounter = false;
        }
    } else {
        mWaitTime = 0.0f;
        mNowTime = 0.0f;
        getCustomSkillIDAndLevelFromActNo(4111u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_07);
        mpModel->setDDOMotion(MOT_BASE, 1164u, true, 0u, 5.0f, 0.0f, 1.0f);
        if (static_cast<int>(mSkillLv) > 5) {
            mWaitTime = mpHuman->getJobAdjustParam(33u);
        } else {
            mWaitTime = mpHuman->getJobAdjustParam(32u);
        }
        if (mpHuman->mpJob07 != nullptr) {
            mpHuman->mpJob07->mIsCanDivineCounter = false;
        }
    }
    nHumanActUtility::setInvincibleTime(*mpHuman, 0.0f, false);
}

void cJob07Custom07DivineCounter00::move() {
    // Approximate from the ELF
    this->cHumanCustomBase::move();
    if (!mJustAction) {
        mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
        uHuman* t0 = mpHuman;
        if (t0->mpJob07 == nullptr) {
            if (this->cAction::mRno0 != 2) {
                if (this->cAction::mRno0 == 1) {
                    mpModel->setDDOMotion(MOT_BASE, 1166u, true, 0u, 5.0f, 0.0f, 1.0f);
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                } else {
                    if (this->cAction::mRno0 == 0) {
                        mNowTime = mpHuman->getDeltaTime() + mNowTime;
                        if (mNowTime >= mWaitTime) {
                            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                        }
                    }
                }
            } else {
                if (isActionMotionEnd(MOT_BASE)) {
                    endAction();
                }
            }
        } else {
            if (!t0->mpJob07->checkCanDivineCounter()) {
                if (this->cAction::mRno0 != 2) {
                    if (this->cAction::mRno0 == 1) {
                        mpModel->setDDOMotion(MOT_BASE, 1166u, true, 0u, 5.0f, 0.0f, 1.0f);
                        this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                    } else {
                        if (this->cAction::mRno0 == 0) {
                            mNowTime = mpHuman->getDeltaTime() + mNowTime;
                            if (mNowTime >= mWaitTime) {
                                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                            }
                        }
                    }
                } else {
                    if (isActionMotionEnd(MOT_BASE)) {
                        endAction();
                    }
                }
            } else {
                if (t0->isMaster()) {
                    if (t0->uDDOModel::mIsPlayer) {
                        mpHuman->requestOutline(29u);
                    }
                }
                mpHuman->getActionRequestPtr()->mEndAction = 4112;
                endAction();
                if (this->cAction::mRno0 != 2) {
                    if (this->cAction::mRno0 == 1) {
                        mpModel->setDDOMotion(MOT_BASE, 1166u, true, 0u, 5.0f, 0.0f, 1.0f);
                        this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                    } else {
                        if (this->cAction::mRno0 == 0) {
                            mNowTime = mpHuman->getDeltaTime() + mNowTime;
                            if (mNowTime >= mWaitTime) {
                                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                            }
                        }
                    }
                } else {
                    if (isActionMotionEnd(MOT_BASE)) {
                        endAction();
                    }
                }
            }
        }
    } else {
        if (mpHuman->getContextPlayerInfo() == nullptr) {
            mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
            uHuman* t0 = mpHuman;
            if (t0->mpJob07 == nullptr) {
                if (this->cAction::mRno0 != 2) {
                    if (this->cAction::mRno0 == 1) {
                        mpModel->setDDOMotion(MOT_BASE, 1166u, true, 0u, 5.0f, 0.0f, 1.0f);
                        this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                    } else {
                        if (this->cAction::mRno0 == 0) {
                            mNowTime = mpHuman->getDeltaTime() + mNowTime;
                            if (mNowTime >= mWaitTime) {
                                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                            }
                        }
                    }
                } else {
                    if (isActionMotionEnd(MOT_BASE)) {
                        endAction();
                    }
                }
            } else {
                if (!t0->mpJob07->checkCanDivineCounter()) {
                    if (this->cAction::mRno0 != 2) {
                        if (this->cAction::mRno0 == 1) {
                            mpModel->setDDOMotion(MOT_BASE, 1166u, true, 0u, 5.0f, 0.0f, 1.0f);
                            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                        } else {
                            if (this->cAction::mRno0 == 0) {
                                mNowTime = mpHuman->getDeltaTime() + mNowTime;
                                if (mNowTime >= mWaitTime) {
                                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                                }
                            }
                        }
                    } else {
                        if (isActionMotionEnd(MOT_BASE)) {
                            endAction();
                        }
                    }
                } else {
                    if (t0->isMaster()) {
                        if (t0->uDDOModel::mIsPlayer) {
                            mpHuman->requestOutline(29u);
                        }
                    }
                    mpHuman->getActionRequestPtr()->mEndAction = 4112;
                    endAction();
                    if (this->cAction::mRno0 != 2) {
                        if (this->cAction::mRno0 == 1) {
                            mpModel->setDDOMotion(MOT_BASE, 1166u, true, 0u, 5.0f, 0.0f, 1.0f);
                            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                        } else {
                            if (this->cAction::mRno0 == 0) {
                                mNowTime = mpHuman->getDeltaTime() + mNowTime;
                                if (mNowTime >= mWaitTime) {
                                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                                }
                            }
                        }
                    } else {
                        if (isActionMotionEnd(MOT_BASE)) {
                            endAction();
                        }
                    }
                }
            }
        } else {
            s32 ab_lv;
            s32 ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0u)) {
                mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate * (static_cast<float>(ab_param) / 100.0f);
            }
            mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
            uHuman* t0 = mpHuman;
            if (t0->mpJob07 != nullptr) {
                if (t0->mpJob07->checkCanDivineCounter()) {
                    if (t0->isMaster()) {
                        if (t0->uDDOModel::mIsPlayer) {
                            mpHuman->requestOutline(29u);
                        }
                    }
                    mpHuman->getActionRequestPtr()->mEndAction = 4112;
                    endAction();
                }
            }
            if (this->cAction::mRno0 != 2) {
                if (this->cAction::mRno0 == 1) {
                    mpModel->setDDOMotion(MOT_BASE, 1166u, true, 0u, 5.0f, 0.0f, 1.0f);
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                } else {
                    if (this->cAction::mRno0 == 0) {
                        mNowTime = mpHuman->getDeltaTime() + mNowTime;
                        if (mNowTime >= mWaitTime) {
                            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                        }
                    }
                }
            } else {
                if (isActionMotionEnd(MOT_BASE)) {
                    endAction();
                }
            }
        }
    }
}

void cJob07Custom07DivineCounter00::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

MtObject* cJob07Custom07DivineCounter00::MyDTI::newInstance() const {
    return new (16u) cJob07Custom07DivineCounter00;
}

const MtDTI& cJob07Custom07DivineCounter01::getDTI() const {
    return cJob07Custom07DivineCounter01::DTI;
}

void cJob07Custom07DivineCounter01::init() {
    this->cHumanCustomBase::init();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
            mpHuman->mpJob07->mActiveEndure = true;
        }
    }
    mJustAction = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        u32 t0 = mpHuman->getActMgrPtr()->getActionNo();
        if ((t0 - 4109u) <= 26u) {
            if (((0x5008003u >> ((t0 - 4109u) & 31u)) & 1u) != 0) {
                mJustAction = true;
            }
        }
        getCustomSkillIDAndLevelFromActNo(4111u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_07);
        if (static_cast<int>(mSkillLv) > 5) {
            mpModel->setDDOMotion(MOT_BASE, 1167u, true, 0u, 5.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1165u, true, 0u, 5.0f, 0.0f, 1.0f);
        }
    } else {
        getCustomSkillIDAndLevelFromActNo(4111u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_07);
        if (static_cast<int>(mSkillLv) > 5) {
            mpModel->setDDOMotion(MOT_BASE, 1167u, true, 0u, 5.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1165u, true, 0u, 5.0f, 0.0f, 1.0f);
        }
    }
}

void cJob07Custom07DivineCounter01::move() {
    this->cHumanCustomBase::move();
    if (mJustAction) {
        if (mpHuman->getContextPlayerInfo() != nullptr) {
            s32 ab_lv;
            s32 ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0u)) {
                mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate * (static_cast<float>(ab_param) / 100.0f);
            }
        }
    }
    if (nHumanActUtility::cheakSequence(*mpHuman, 17u, 1u, MOT_BASE)) {
        if (mpHuman->mpKeyCommand->mAttackLockOnTarget.mpPtr != nullptr) {
            mpHuman->setFinalAimPos(mpHuman->mPos, mpHuman->mpKeyCommand->mAttackLockOnTarget.mpPtr->mPos, -1.0f);
        }
    }
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob07Custom07DivineCounter01::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

MtObject* cJob07Custom07DivineCounter01::MyDTI::newInstance() const {
    return new (16u) cJob07Custom07DivineCounter01;
}

const MtDTI& cJob07Custom08AirStrike::getDTI() const {
    return cJob07Custom08AirStrike::DTI;
}

void cJob07Custom08AirStrike::init() {
    this->cHumanCustomBase::init();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
            mpHuman->mpJob07->mActiveEndure = true;
        }
    }
    mJustAction = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        u32 t0 = mpHuman->getActMgrPtr()->getActionNo();
        if ((t0 - 4109u) <= 26u) {
            if (((0x5008003u >> ((t0 - 4109u) & 31u)) & 1u) != 0) {
                mJustAction = true;
            }
        }
        getCustomSkillIDAndLevelFromActNo(4113u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_08);
        if (static_cast<int>(mSkillLv) > 5) {
            mpModel->setDDOMotion(MOT_BASE, 1170u, true, 0u, 5.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1169u, true, 0u, 5.0f, 0.0f, 1.0f);
        }
    } else {
        getCustomSkillIDAndLevelFromActNo(4113u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_08);
        if (static_cast<int>(mSkillLv) > 5) {
            mpModel->setDDOMotion(MOT_BASE, 1170u, true, 0u, 5.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1169u, true, 0u, 5.0f, 0.0f, 1.0f);
        }
    }
}

void cJob07Custom08AirStrike::move() {
    this->cHumanCustomBase::move();
    if (mJustAction) {
        if (mpHuman->getContextPlayerInfo() != nullptr) {
            s32 ab_lv;
            s32 ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0u)) {
                mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate * (static_cast<float>(ab_param) / 100.0f);
            }
        }
    }
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob07Custom08AirStrike::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

MtObject* cJob07Custom08AirStrike::MyDTI::newInstance() const {
    return new (16u) cJob07Custom08AirStrike;
}

const MtDTI& cJob07Custom09AttitudeOfFury::getDTI() const {
    return cJob07Custom09AttitudeOfFury::DTI;
}

__attribute__((weak)) void cJob07Custom09AttitudeOfFury::init() {
    DDON_STUB("cJob07Custom09AttitudeOfFury::init")
    /* stub */
}

void cJob07Custom09AttitudeOfFury::move() {
    this->cHumanCustomBase::move();
    if (mJustAction) {
        if (mpHuman->getContextPlayerInfo() != nullptr) {
            s32 ab_lv;
            s32 ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0u)) {
                mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate * (static_cast<float>(ab_param) / 100.0f);
            }
        }
    }
    if (mpHuman->getActMgrPtr()->getActionNo() == 4114) {
        mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    } else {
        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
        if (mIsJumpInit) {
            mJumpParamCtrl.updateParam(mpHuman);
        } else {
            if (nHumanActUtility::cheakSequence(*mpHuman, 16u, 1u, MOT_BASE)) {
                mIsJumpInit = true;
                mJumpParamCtrl.initializeY(mpHuman, 1u, 6u);
                mpHuman->getActionRequestPtr()->mLandAction = 15;
            }
        }
    }
    mpModel->mObjStatus = mpModel->mObjStatus | 8192ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob07Custom09AttitudeOfFury::final() {
    this->cHumanActBase::final();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
            if (mpHuman->mpJob07 != nullptr) {
                mpHuman->mpJob07->mIsEndureSuccess = false;
            }
        }
    }
    mpHuman->resetCstmMotionList();
}

MtObject* cJob07Custom09AttitudeOfFury::MyDTI::newInstance() const {
    return new (16u) cJob07Custom09AttitudeOfFury;
}

const MtDTI& cJob07Custom10WindmillSword::getDTI() const {
    return cJob07Custom10WindmillSword::DTI;
}

void cJob07Custom10WindmillSword::init() {
    cJob07CustomBase::init();
    mMotSpeed = 1.0f;
    mLoopCnt = 0;
    u32 ActNo = nHuman::ACT_JOB07_CUSTOM10;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(nHuman::CUSTOM_SKILL_ID_10);
    if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
        mMotSpeed = mpHuman->getJobAdjustParam(54);
        mLoopMax = static_cast<f32>(static_cast<u32>(mpHuman->getJobAdjustParam(56)));
    } else {
        mMotSpeed = 1.0f;
        mLoopMax = static_cast<f32>(static_cast<u32>(mpHuman->getJobAdjustParam(55)));
    }
    mpModel->setDDOMotion(1199, true, 0, -1.0f, 0.0f, mMotSpeed);
    mBtnInfo = getSpecifiedCustomBtnInfo(mCustomSkillID);
    mStartFrame = nHumanActUtility::getSequenceCountFrame(*mpHuman, 1, 16, MOT_BASE, 1);
    mSecondFrame = nHumanActUtility::getSequenceCountFrame(*mpHuman, 2, 16, MOT_BASE, 1);
    mCheckFrame = mSecondFrame - mStartFrame;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1, 16);
}

void cJob07Custom10WindmillSword::move() {
    cJob07CustomBase::move();
    mpModel->mObjStatus |= 0x2001;
    if (mpHuman->isMaster()) {
        if (mpHuman->getInputPtr()->mMoveInfo.type != 0 && nHumanActUtility::cheakSequence(*mpHuman, 17, 1, MOT_BASE)) {
            const f32 MAX_RAD = mpHuman->getJobAdjustParam(57) * 3.14159274f / 180.0f;
            MtVector3 p1 = mpHuman->getInputPtr()->mMoveInfo.dir;
            MtVector3 p2 = mpModel->getWorldMatrix(-1).m[2].normalize();
            MtVector3 p3 = p2 * -1.0f;
            f32 rad = nDDOMath::calcAngle(p1, p3);
            f32 Dir = p1.x * (p2.z - p3.z) + p2.x * (p3.z - p1.z) + p3.x * (p1.z - p2.z);
            if (rad > 3.1f) {
                rad = 0.0f;
            } else if (rad > MAX_RAD) {
                rad = MAX_RAD;
            } else if (rad < MAX_RAD) {
                rad = 0.0f;
            }
            if (Dir < 0.0f) {
                mpHuman->setFinalAngleY(mpHuman->getAngle().y - rad, -1.0f);
            } else if (Dir > 0.0f) {
                mpHuman->setFinalAngleY(mpHuman->getAngle().y + rad, -1.0f);
            }
        }
    }
    switch (mRno0) {
    case 0:
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            if (mpModel->isMaster()) {
                mpHuman->getInputPtr()->startRendaCheck(mCheckFrame, 1, mBtnInfo, mMotSpeed);
                mIsRendaSuccess = false;
            }
            mRno0++;
        }
        break;
    case 1:
        if (mpHuman->isMaster() && !mIsRendaSuccess) {
            mIsRendaSuccess = mpHuman->getInputPtr()->isRendaSuccess();
        }
        if (nHumanActUtility::cheakSequence(*mpHuman, 16, 1, MOT_BASE)) {
            if (mLoopCnt < mLoopMax) {
                if (mpHuman->isMaster()) {
                    if (mIsRendaSuccess) {
                        mRno0 = 0;
                        mLoopCnt++;
                        mpHuman->setDDOMotion(nHuman::MOT_JOB07_WINDMILL_SWORD_LOOP, true, 0, -1.0f, 0.0f, mMotSpeed);
                        break;
                    }
                } else {
                    if (mpHuman->getMotion(MOT_BASE)->isMotionNextEnd() || mpHuman->getMotion(MOT_BASE)->isMotionEnd()) {
                        mRno0 = 0;
                        mLoopCnt++;
                        mpHuman->setDDOMotion(nHuman::MOT_JOB07_WINDMILL_SWORD_LOOP, true, 0, -1.0f, 0.0f, mMotSpeed);
                    }
                    break;
                }
            } else {
                mRno0++;
            }
        }
        if (isActionMotionEnd(MOT_BASE)) {
            mRno0 = 3;
            if (mpHuman->isMaster()) {
                mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_JOB07_CUSTOM10_FINISH);
                endAction();
            }
        }
        break;
    case 2:
        if (isActionMotionEnd(MOT_BASE)) {
            mRno0++;
            if (mpHuman->isMaster()) {
                mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_JOB07_CUSTOM10_FINISH);
                endAction();
            }
        }
        break;
    }
}

void cJob07Custom10WindmillSword::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

MtObject* cJob07Custom10WindmillSword::MyDTI::newInstance() const {
    return new (16u) cJob07Custom10WindmillSword;
}

const MtDTI& cJob07Custom10WindmillSwordFinish::getDTI() const {
    return cJob07Custom10WindmillSwordFinish::DTI;
}

void cJob07Custom10WindmillSwordFinish::init() {
    this->cHumanCustomBase::init();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
            mpHuman->mpJob07->mActiveEndure = true;
        }
    }
    mJustAction = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        u32 t0 = mpHuman->getActMgrPtr()->getActionNo();
        if ((t0 - 4109u) <= 26u) {
            if (((0x5008003u >> ((t0 - 4109u) & 31u)) & 1u) != 0) {
                mJustAction = true;
            }
        }
        getCustomSkillIDAndLevelFromActNo(4116u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_10);
        if (static_cast<int>(mSkillLv) > 5) {
            mpModel->setDDOMotion(MOT_BASE, 1202u, true, 0u, 5.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1201u, true, 0u, 5.0f, 0.0f, 1.0f);
        }
    } else {
        getCustomSkillIDAndLevelFromActNo(4116u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_10);
        if (static_cast<int>(mSkillLv) > 5) {
            mpModel->setDDOMotion(MOT_BASE, 1202u, true, 0u, 5.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1201u, true, 0u, 5.0f, 0.0f, 1.0f);
        }
    }
}

void cJob07Custom10WindmillSwordFinish::move() {
    this->cHumanCustomBase::move();
    if (mJustAction) {
        if (mpHuman->getContextPlayerInfo() != nullptr) {
            s32 ab_lv;
            s32 ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0u)) {
                mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate * (static_cast<float>(ab_param) / 100.0f);
            }
        }
    }
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob07Custom10WindmillSwordFinish::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

MtObject* cJob07Custom10WindmillSwordFinish::MyDTI::newInstance() const {
    return new (16u) cJob07Custom10WindmillSwordFinish;
}

const MtDTI& cJob07Custom11PurificationBringerBegin::getDTI() const {
    return cJob07Custom11PurificationBringerBegin::DTI;
}

__attribute__((weak)) void cJob07Custom11PurificationBringerBegin::init() {
    DDON_STUB("cJob07Custom11PurificationBringerBegin::init")
    /* stub */
}

void cJob07Custom11PurificationBringerBegin::move() {
    this->cHumanCustomBase::move();
    if (mJustAction) {
        if (mpHuman->getContextPlayerInfo() != nullptr) {
            s32 ab_lv;
            s32 ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0u)) {
                mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate * (static_cast<float>(ab_param) / 100.0f);
            }
        }
    }
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (mpParam->mParam0 != 0) {
        nHumanActUtility::reqOnSyncFlag(mpHuman, 0x40000000000000ul);
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        if (nHumanActUtility::cheakSequence(*mpHuman, 9u, 1u, MOT_BASE)) {
            if (mpParam->mParam0 == 0) {
                mpHuman->getActionRequestPtr()->mEndAction = 4119;
            } else {
                mpHuman->getActionRequestPtr()->mEndAction = 4122;
            }
            endAction();
        }
    } else {
        if (mpParam->mParam0 == 0) {
            mpHuman->getActionRequestPtr()->mEndAction = 4119;
        } else {
            mpHuman->getActionRequestPtr()->mEndAction = 4122;
        }
        endAction();
    }
}

void cJob07Custom11PurificationBringerBegin::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

MtObject* cJob07Custom11PurificationBringerBegin::MyDTI::newInstance() const {
    return new (16u) cJob07Custom11PurificationBringerBegin;
}

const MtDTI& cJob07Custom11PurificationBringerFinish::getDTI() const {
    return cJob07Custom11PurificationBringerFinish::DTI;
}

void cJob07Custom11PurificationBringerFinish::init() {
    this->cHumanCustomBase::init();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
            mpHuman->mpJob07->mActiveEndure = true;
        }
    }
    mJustAction = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        u32 t0 = mpHuman->getActMgrPtr()->getActionNo();
        if ((t0 - 4109u) <= 26u) {
            if (((0x5008003u >> ((t0 - 4109u) & 31u)) & 1u) != 0) {
                mJustAction = true;
            }
        }
        getCustomSkillIDAndLevelFromActNo(4118u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_11);
        if (mpParam->mParam0 != 0) {
            if (static_cast<int>(mSkillLv) > 5) {
                mpModel->setDDOMotion(MOT_BASE, 1180u, true, 0u, -1.0f, 0.0f, 1.0f);
            } else {
                mpModel->setDDOMotion(MOT_BASE, 1177u, true, 0u, -1.0f, 0.0f, 1.0f);
            }
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1176u, false, 0u, -1.0f, 0.0f, 1.0f);
        }
    } else {
        getCustomSkillIDAndLevelFromActNo(4118u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_11);
        if (mpParam->mParam0 != 0) {
            if (static_cast<int>(mSkillLv) > 5) {
                mpModel->setDDOMotion(MOT_BASE, 1180u, true, 0u, -1.0f, 0.0f, 1.0f);
            } else {
                mpModel->setDDOMotion(MOT_BASE, 1177u, true, 0u, -1.0f, 0.0f, 1.0f);
            }
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1176u, false, 0u, -1.0f, 0.0f, 1.0f);
        }
    }
}

void cJob07Custom11PurificationBringerFinish::move() {
    this->cHumanCustomBase::move();
    if (mJustAction) {
        if (mpHuman->getContextPlayerInfo() != nullptr) {
            s32 ab_lv;
            s32 ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0u)) {
                mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate * (static_cast<float>(ab_param) / 100.0f);
            }
        }
    }
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob07Custom11PurificationBringerFinish::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

MtObject* cJob07Custom11PurificationBringerFinish::MyDTI::newInstance() const {
    return new (16u) cJob07Custom11PurificationBringerFinish;
}

const MtDTI& cJob07Custom11PurificationBringerLoop::getDTI() const {
    return cJob07Custom11PurificationBringerLoop::DTI;
}

void cJob07Custom11PurificationBringerLoop::init() {
    this->cHumanCustomBase::init();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
            mpHuman->mpJob07->mActiveEndure = true;
        }
    }
    mJustAction = false;
    if (mpHuman->getActMgrPtr() == nullptr) {
        getCustomSkillIDAndLevelFromActNo(4118u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_11);
        if (mpParam->mParam0 != 0) {
            mpModel->setDDOMotion(MOT_BASE, 1175u, false, 0u, -1.0f, 30.0f, 1.0f);
            nHumanActUtility::reqOnSyncFlag(mpHuman, 0x40000000000000ul);
            bool t1 = mpHuman->isMaster();
            uHuman* t2 = mpHuman;
            if (t1) {
                t2->setDefaultRotateSpeed(t2->getJobAdjustParam(60u));
            } else {
                if (t2->mGuardComponent.mpSlave == nullptr) {
                    t2->setDefaultRotateSpeed(t2->getJobAdjustParam(60u));
                } else {
                    if (mpParam->mParam0 != 0) {
                        f32 t3 = t2->getJobAdjustParam(62u);
                        uHuman* t4 = mpHuman;
                        t4->getSlavePtr()->mMoveMaxSpeed = 1.5f * t3;
                        t4->getSlavePtr()->mMoveMinSpeed = 0.5f * t3;
                        t4->setDefaultRotateSpeed(t4->getJobAdjustParam(60u));
                    } else {
                        f32 t3 = t2->getJobAdjustParam(61u);
                        uHuman* t4 = mpHuman;
                        t4->getSlavePtr()->mMoveMaxSpeed = 1.5f * t3;
                        t4->getSlavePtr()->mMoveMinSpeed = 0.5f * t3;
                        t4->setDefaultRotateSpeed(t4->getJobAdjustParam(60u));
                    }
                }
            }
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1174u, false, 0u, -1.0f, 30.0f, 1.0f);
            bool t1 = mpHuman->isMaster();
            uHuman* t2 = mpHuman;
            if (t1) {
                t2->setDefaultRotateSpeed(t2->getJobAdjustParam(60u));
            } else {
                if (t2->mGuardComponent.mpSlave == nullptr) {
                    t2->setDefaultRotateSpeed(t2->getJobAdjustParam(60u));
                } else {
                    if (mpParam->mParam0 != 0) {
                        f32 t3 = t2->getJobAdjustParam(62u);
                        uHuman* t4 = mpHuman;
                        t4->getSlavePtr()->mMoveMaxSpeed = 1.5f * t3;
                        t4->getSlavePtr()->mMoveMinSpeed = 0.5f * t3;
                        t4->setDefaultRotateSpeed(t4->getJobAdjustParam(60u));
                    } else {
                        f32 t3 = t2->getJobAdjustParam(61u);
                        uHuman* t4 = mpHuman;
                        t4->getSlavePtr()->mMoveMaxSpeed = 1.5f * t3;
                        t4->getSlavePtr()->mMoveMinSpeed = 0.5f * t3;
                        t4->setDefaultRotateSpeed(t4->getJobAdjustParam(60u));
                    }
                }
            }
        }
    } else {
        u32 t0 = mpHuman->getActMgrPtr()->getActionNo();
        if ((t0 - 4109u) <= 26u) {
            if (((0x5008003u >> ((t0 - 4109u) & 31u)) & 1u) != 0) {
                mJustAction = true;
            }
        }
        getCustomSkillIDAndLevelFromActNo(4118u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_11);
        if (mpParam->mParam0 != 0) {
            mpModel->setDDOMotion(MOT_BASE, 1175u, false, 0u, -1.0f, 30.0f, 1.0f);
            nHumanActUtility::reqOnSyncFlag(mpHuman, 0x40000000000000ul);
            bool t1 = mpHuman->isMaster();
            uHuman* t2 = mpHuman;
            if (t1) {
                t2->setDefaultRotateSpeed(t2->getJobAdjustParam(60u));
            } else {
                if (t2->mGuardComponent.mpSlave == nullptr) {
                    t2->setDefaultRotateSpeed(t2->getJobAdjustParam(60u));
                } else {
                    if (mpParam->mParam0 != 0) {
                        f32 t3 = t2->getJobAdjustParam(62u);
                        uHuman* t4 = mpHuman;
                        t4->getSlavePtr()->mMoveMaxSpeed = 1.5f * t3;
                        t4->getSlavePtr()->mMoveMinSpeed = 0.5f * t3;
                        t4->setDefaultRotateSpeed(t4->getJobAdjustParam(60u));
                    } else {
                        f32 t3 = t2->getJobAdjustParam(61u);
                        uHuman* t4 = mpHuman;
                        t4->getSlavePtr()->mMoveMaxSpeed = 1.5f * t3;
                        t4->getSlavePtr()->mMoveMinSpeed = 0.5f * t3;
                        t4->setDefaultRotateSpeed(t4->getJobAdjustParam(60u));
                    }
                }
            }
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1174u, false, 0u, -1.0f, 30.0f, 1.0f);
            bool t1 = mpHuman->isMaster();
            uHuman* t2 = mpHuman;
            if (t1) {
                t2->setDefaultRotateSpeed(t2->getJobAdjustParam(60u));
            } else {
                if (t2->mGuardComponent.mpSlave == nullptr) {
                    t2->setDefaultRotateSpeed(t2->getJobAdjustParam(60u));
                } else {
                    if (mpParam->mParam0 != 0) {
                        f32 t3 = t2->getJobAdjustParam(62u);
                        uHuman* t4 = mpHuman;
                        t4->getSlavePtr()->mMoveMaxSpeed = 1.5f * t3;
                        t4->getSlavePtr()->mMoveMinSpeed = 0.5f * t3;
                        t4->setDefaultRotateSpeed(t4->getJobAdjustParam(60u));
                    } else {
                        f32 t3 = t2->getJobAdjustParam(61u);
                        uHuman* t4 = mpHuman;
                        t4->getSlavePtr()->mMoveMaxSpeed = 1.5f * t3;
                        t4->getSlavePtr()->mMoveMinSpeed = 0.5f * t3;
                        t4->setDefaultRotateSpeed(t4->getJobAdjustParam(60u));
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void cJob07Custom11PurificationBringerLoop::move() {
    DDON_STUB("cJob07Custom11PurificationBringerLoop::move")
    /* stub */
}

void cJob07Custom11PurificationBringerLoop::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

__attribute__((weak)) MtObject* cJob07Custom11PurificationBringerLoop::MyDTI::newInstance() const {
    DDON_STUB("cJob07Custom11PurificationBringerLoop::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cJob07Custom12CaelumMitte::getDTI() const {
    return cJob07Custom12CaelumMitte::DTI;
}

void cJob07Custom12CaelumMitte::init() {
    this->cHumanCustomBase::init();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
            mpHuman->mpJob07->mActiveEndure = true;
        }
    }
    mJustAction = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        u32 t0 = mpHuman->getActMgrPtr()->getActionNo();
        if ((t0 - 4109u) <= 26u) {
            if (((0x5008003u >> ((t0 - 4109u) & 31u)) & 1u) != 0) {
                mJustAction = true;
            }
        }
        getCustomSkillIDAndLevelFromActNo(4125u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_12);
        if (static_cast<int>(mSkillLv) > 5) {
            mpModel->setDDOMotion(MOT_BASE, 1198u, true, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1194u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    } else {
        getCustomSkillIDAndLevelFromActNo(4125u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_12);
        if (static_cast<int>(mSkillLv) > 5) {
            mpModel->setDDOMotion(MOT_BASE, 1198u, true, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1194u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    }
    mpHuman->getActionRequestPtr()->mLandAction = 4127;
}

void cJob07Custom12CaelumMitte::move() {
    // Approximate from the ELF
    this->cHumanCustomBase::move();
    if (!mJustAction) {
        mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->getActionRequestPtr()->mEndAction = 4126;
            endAction();
        }
        if (mpHuman->isMaster()) {
            if (nHumanActUtility::cheakSequence(*mpHuman, 16u, 1u, MOT_BASE)) {
                if (mpHuman->mpKeyCommand->mAttackLockOnTarget.mpPtr == nullptr) {
                    if (mpHuman->getInputPtr()->mMoveInfo.type != 0) {
                        mpHuman->setFinalAngleYByFrame(mpHuman->getInputPtr()->mMoveInfo.angle, 3.0f);
                    }
                } else {
                    mpHuman->setFinalAimPosByFrame(mpHuman->mPos, mpHuman->mpKeyCommand->mAttackLockOnTarget.mpPtr->mPos, 3.0f);
                }
            }
        }
    } else {
        if (mpHuman->getContextPlayerInfo() == nullptr) {
            mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
            if (isActionMotionEnd(MOT_BASE)) {
                mpHuman->getActionRequestPtr()->mEndAction = 4126;
                endAction();
            }
            if (mpHuman->isMaster()) {
                if (nHumanActUtility::cheakSequence(*mpHuman, 16u, 1u, MOT_BASE)) {
                    if (mpHuman->mpKeyCommand->mAttackLockOnTarget.mpPtr == nullptr) {
                        if (mpHuman->getInputPtr()->mMoveInfo.type != 0) {
                            mpHuman->setFinalAngleYByFrame(mpHuman->getInputPtr()->mMoveInfo.angle, 3.0f);
                        }
                    } else {
                        mpHuman->setFinalAimPosByFrame(mpHuman->mPos, mpHuman->mpKeyCommand->mAttackLockOnTarget.mpPtr->mPos, 3.0f);
                    }
                }
            }
        } else {
            s32 ab_lv;
            s32 ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0u)) {
                mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate * (static_cast<float>(ab_param) / 100.0f);
            }
            mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
            if (isActionMotionEnd(MOT_BASE)) {
                mpHuman->getActionRequestPtr()->mEndAction = 4126;
                endAction();
            }
            if (mpHuman->isMaster()) {
                if (nHumanActUtility::cheakSequence(*mpHuman, 16u, 1u, MOT_BASE)) {
                    if (mpHuman->mpKeyCommand->mAttackLockOnTarget.mpPtr != nullptr) {
                        mpHuman->setFinalAimPosByFrame(mpHuman->mPos, mpHuman->mpKeyCommand->mAttackLockOnTarget.mpPtr->mPos, 3.0f);
                    } else {
                        if (mpHuman->getInputPtr()->mMoveInfo.type != 0) {
                            mpHuman->setFinalAngleYByFrame(mpHuman->getInputPtr()->mMoveInfo.angle, 3.0f);
                        }
                    }
                }
            }
        }
    }
}

void cJob07Custom12CaelumMitte::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

__attribute__((weak)) MtObject* cJob07Custom12CaelumMitte::MyDTI::newInstance() const {
    DDON_STUB("cJob07Custom12CaelumMitte::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cJob07Custom12CaelumMitteJump::getDTI() const {
    return cJob07Custom12CaelumMitteJump::DTI;
}

void cJob07Custom12CaelumMitteJump::init() {
    this->cHumanCustomBase::init();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
            mpHuman->mpJob07->mActiveEndure = true;
        }
    }
    mJustAction = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        u32 t0 = mpHuman->getActMgrPtr()->getActionNo();
        if ((t0 - 4109u) <= 26u) {
            if (((0x5008003u >> ((t0 - 4109u) & 31u)) & 1u) != 0) {
                mJustAction = true;
            }
        }
        getCustomSkillIDAndLevelFromActNo(4125u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_12);
        mpModel->setDDOMotion(MOT_BASE, 1195u, true, 1u, -1.0f, 0.0f, 1.0f);
        if (static_cast<int>(mSkillLv) > 5) {
            mJumpParamCtrl.initializeMoveRad(mpHuman, 1u, 8u);
        } else {
            mJumpParamCtrl.initializeMoveRad(mpHuman, 1u, 7u);
        }
    } else {
        getCustomSkillIDAndLevelFromActNo(4125u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_12);
        mpModel->setDDOMotion(MOT_BASE, 1195u, true, 1u, -1.0f, 0.0f, 1.0f);
        if (static_cast<int>(mSkillLv) > 5) {
            mJumpParamCtrl.initializeMoveRad(mpHuman, 1u, 8u);
        } else {
            mJumpParamCtrl.initializeMoveRad(mpHuman, 1u, 7u);
        }
    }
    mpHuman->getActionRequestPtr()->mLandAction = 4127;
}

void cJob07Custom12CaelumMitteJump::move() {
    this->cHumanCustomBase::move();
    if (mJustAction) {
        if (mpHuman->getContextPlayerInfo() != nullptr) {
            s32 ab_lv;
            s32 ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0u)) {
                mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate * (static_cast<float>(ab_param) / 100.0f);
            }
        }
    }
    mpModel->mObjStatus = mpModel->mObjStatus | 8194ul;
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cJob07Custom12CaelumMitteJump::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

__attribute__((weak)) MtObject* cJob07Custom12CaelumMitteJump::MyDTI::newInstance() const {
    DDON_STUB("cJob07Custom12CaelumMitteJump::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cJob07Custom12CaelumMitteLand::getDTI() const {
    return cJob07Custom12CaelumMitteLand::DTI;
}

void cJob07Custom12CaelumMitteLand::init() {
    this->cHumanCustomBase::init();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
            mpHuman->mpJob07->mActiveEndure = true;
        }
    }
    mJustAction = false;
    if (mpHuman->getActMgrPtr() == nullptr) {
        getCustomSkillIDAndLevelFromActNo(4125u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_12);
        const f32 t1 = MtVector3::AxisY.y;
        const f32 t2 = MtVector3::AxisY.z;
        mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
        mpModel->mVelocity.y = -10.0f * t1;
        mpModel->mVelocity.z = -10.0f * t2;
        mpModel->mVelocity.pad_ = 0.0f;
        mpModel->mAcceleration.x = MtVector3::Zero.x;
        mpModel->mAcceleration.y = MtVector3::Zero.y;
        mpModel->mAcceleration.z = MtVector3::Zero.z;
        mpModel->mAcceleration.pad_ = 0.0f;
        f32 t3 = mpHuman->getJobAdjustParam(26u);
        f32 level2_height = mpHuman->getJobAdjustParam(27u);
        if (mpHuman->mpAltitudeFallCtrl->mLastFallDistance > (-t3)) {
            mMainIndex = 3;
        } else {
            mMainIndex = 4;
            if (mpHuman->mpAltitudeFallCtrl->mLastFallDistance > (-level2_height)) {
                mMainIndex = 5;
            } else {
                mMainIndex = 7;
            }
        }
        if (static_cast<int>(mSkillLv) > 5) {
            mpModel->setDDOMotion(MOT_BASE, 1197u, true, 0u, -1.0f, 0.0f, 1.0f);
            mMainIndex = mMainIndex + 8;
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1196u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    } else {
        u32 t0 = mpHuman->getActMgrPtr()->getActionNo();
        if ((t0 - 4109u) > 26u) {
            getCustomSkillIDAndLevelFromActNo(4125u);
            setCstmResource(nHuman::CUSTOM_SKILL_ID_12);
            const f32 t1 = MtVector3::AxisY.y;
            const f32 t2 = MtVector3::AxisY.z;
            mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
            mpModel->mVelocity.y = -10.0f * t1;
            mpModel->mVelocity.z = -10.0f * t2;
            mpModel->mVelocity.pad_ = 0.0f;
            mpModel->mAcceleration.x = MtVector3::Zero.x;
            mpModel->mAcceleration.y = MtVector3::Zero.y;
            mpModel->mAcceleration.z = MtVector3::Zero.z;
            mpModel->mAcceleration.pad_ = 0.0f;
            f32 t3 = mpHuman->getJobAdjustParam(26u);
            f32 level2_height = mpHuman->getJobAdjustParam(27u);
            if (mpHuman->mpAltitudeFallCtrl->mLastFallDistance > (-t3)) {
                mMainIndex = 3;
            } else {
                mMainIndex = 4;
                if (mpHuman->mpAltitudeFallCtrl->mLastFallDistance > (-level2_height)) {
                    mMainIndex = 5;
                } else {
                    mMainIndex = 7;
                }
            }
            if (static_cast<int>(mSkillLv) > 5) {
                mpModel->setDDOMotion(MOT_BASE, 1197u, true, 0u, -1.0f, 0.0f, 1.0f);
                mMainIndex = mMainIndex + 8;
            } else {
                mpModel->setDDOMotion(MOT_BASE, 1196u, true, 0u, -1.0f, 0.0f, 1.0f);
            }
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
        } else {
            if (((0x5008003u >> ((t0 - 4109u) & 31u)) & 1u) == 0) {
                getCustomSkillIDAndLevelFromActNo(4125u);
                setCstmResource(nHuman::CUSTOM_SKILL_ID_12);
                const f32 t1 = MtVector3::AxisY.y;
                const f32 t2 = MtVector3::AxisY.z;
                mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                mpModel->mVelocity.y = -10.0f * t1;
                mpModel->mVelocity.z = -10.0f * t2;
                mpModel->mVelocity.pad_ = 0.0f;
                mpModel->mAcceleration.x = MtVector3::Zero.x;
                mpModel->mAcceleration.y = MtVector3::Zero.y;
                mpModel->mAcceleration.z = MtVector3::Zero.z;
                mpModel->mAcceleration.pad_ = 0.0f;
                f32 t3 = mpHuman->getJobAdjustParam(26u);
                f32 level2_height = mpHuman->getJobAdjustParam(27u);
                if (mpHuman->mpAltitudeFallCtrl->mLastFallDistance > (-t3)) {
                    mMainIndex = 3;
                } else {
                    mMainIndex = 4;
                    if (mpHuman->mpAltitudeFallCtrl->mLastFallDistance > (-level2_height)) {
                        mMainIndex = 5;
                    } else {
                        mMainIndex = 7;
                    }
                }
                if (static_cast<int>(mSkillLv) > 5) {
                    mpModel->setDDOMotion(MOT_BASE, 1197u, true, 0u, -1.0f, 0.0f, 1.0f);
                    mMainIndex = mMainIndex + 8;
                } else {
                    mpModel->setDDOMotion(MOT_BASE, 1196u, true, 0u, -1.0f, 0.0f, 1.0f);
                }
                mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
            } else {
                mJustAction = true;
                getCustomSkillIDAndLevelFromActNo(4125u);
                setCstmResource(nHuman::CUSTOM_SKILL_ID_12);
                const f32 t1 = MtVector3::AxisY.y;
                const f32 t2 = MtVector3::AxisY.z;
                mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                mpModel->mVelocity.y = -10.0f * t1;
                mpModel->mVelocity.z = -10.0f * t2;
                mpModel->mVelocity.pad_ = 0.0f;
                mpModel->mAcceleration.x = MtVector3::Zero.x;
                mpModel->mAcceleration.y = MtVector3::Zero.y;
                mpModel->mAcceleration.z = MtVector3::Zero.z;
                mpModel->mAcceleration.pad_ = 0.0f;
                f32 t3 = mpHuman->getJobAdjustParam(26u);
                f32 level2_height = mpHuman->getJobAdjustParam(27u);
                if (mpHuman->mpAltitudeFallCtrl->mLastFallDistance > (-t3)) {
                    mMainIndex = 3;
                } else {
                    mMainIndex = 4;
                    if (mpHuman->mpAltitudeFallCtrl->mLastFallDistance > (-level2_height)) {
                        mMainIndex = 5;
                    } else {
                        mMainIndex = 7;
                    }
                }
                if (static_cast<int>(mSkillLv) > 5) {
                    mpModel->setDDOMotion(MOT_BASE, 1197u, true, 0u, -1.0f, 0.0f, 1.0f);
                    mMainIndex = mMainIndex + 8;
                } else {
                    mpModel->setDDOMotion(MOT_BASE, 1196u, true, 0u, -1.0f, 0.0f, 1.0f);
                }
                mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
            }
        }
    }
}

void cJob07Custom12CaelumMitteLand::move() {
    this->cHumanCustomBase::move();
    if (mJustAction) {
        if (mpHuman->getContextPlayerInfo() != nullptr) {
            s32 ab_lv;
            s32 ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0u)) {
                mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate * (static_cast<float>(ab_param) / 100.0f);
            }
        }
    }
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (!mIsHitMainEnd) {
        bool t0 = mIsHitMain;
        s32 t1 = mpHuman->getSequenceCtrlPtr()->getSequenceCount(0);
        if (t0) {
            if (t1 > 1) {
                mpHuman->getObjCollisionPtr()->killNode(2u, static_cast<u32>(mMainIndex));
                mIsHitMain = false;
                mIsHitMainEnd = true;
            }
        } else {
            if (t1 > 0) {
                mpHuman->getObjCollisionPtr()->createNodeFromIndex(2u, mMainIndex, false, 0xFFFFFFFFu);
                mIsHitMain = true;
            }
        }
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

void cJob07Custom12CaelumMitteLand::final() {
    this->cHumanActBase::final();
    if (mIsHitMain) {
        mpHuman->getObjCollisionPtr()->killNode(2u, static_cast<u32>(mMainIndex));
    }
    mpHuman->resetCstmMotionList();
}

__attribute__((weak)) MtObject* cJob07Custom12CaelumMitteLand::MyDTI::newInstance() const {
    DDON_STUB("cJob07Custom12CaelumMitteLand::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cJob07Custom13::getDTI() const {
    return cJob07Custom13::DTI;
}

void cJob07Custom13::init() {
    cHumanActEnemyClimbBase::init();
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    u32 ActNo = nHuman::ACT_JOB07_CUSTOM13;
    mCustomSkillID = cHumanActId::getCustomSkillId(ActNo, mpHuman->getJob());
    mSkillLv = mpHuman->getCustomSkillLv(mCustomSkillID);
    nHuman::HM_SKILL_LV maxLv = cHumanActId::getCustomSkillLvMax(mCustomSkillID, mpHuman->getJob());
    if (mSkillLv > maxLv) {
        mSkillLv = maxLv;
    }
    if (isCustomSKillBuildUp()) {
        mpHuman->setIsCanNextCustmSkillLevel(true);
    }
    getCustomSkillIDAndLevelFromActNo(ActNo);
    mpHuman->setCstmMotionList(mCustomSkillID);
    mpHuman->setCstmCollision(mCustomSkillID);
    mpHuman->setCstmMotionSe(mCustomSkillID);
    mCount = 0.0f;
    mMotSpeed = 1.0f;
    mBtnInfo = nHumanActUtility::getSpecifiedCustomBtnInfo(mCustomSkillID, mpHuman);
    u32 MotNo = nHuman::MOT_JOB07_CUSTOM_13_START;
    mpHuman->setDDOMotion(MotNo, true, 0, -1.0f, 0.0f, 1.0f);
    mIsRight = true;
    mIsPlayEffect = false;
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
}

__attribute__((weak)) void cJob07Custom13::move() {
    DDON_STUB("cJob07Custom13::move")
    /* stub */
}

void cJob07Custom13::final() {
    this->cHumanActEnemyClimbBase::final();
    if (mpHuman->isMaster()) {
        mpHuman->getInputPtr()->endRendaCheck();
        mpHuman->setPivotActive(false);
        sSound* t0 = sSound::getInstance();
        rSoundRequest* t1 = mpHuman->mpMotionSe->getRequest(2u);
        static_cast<sSoundExt*>(t0)->requestSeEx(t1, 102u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
        mpHuman->resetCstmMotionList();
        mpHuman->resetCstmCollision();
        mpHuman->resetCstmMotionSe();
    } else {
        mpHuman->setPivotActive(false);
        sSound* t0 = sSound::getInstance();
        rSoundRequest* t1 = mpHuman->mpMotionSe->getRequest(2u);
        static_cast<sSoundExt*>(t0)->requestSeEx(t1, 102u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
        mpHuman->resetCstmMotionList();
        mpHuman->resetCstmCollision();
        mpHuman->resetCstmMotionSe();
    }
}

MtObject* cJob07Custom13::MyDTI::newInstance() const {
    return new (16u) cJob07Custom13;
}

const MtDTI& cJob07Custom13End::getDTI() const {
    return cJob07Custom13End::DTI;
}

void cJob07Custom13End::init() {
    cHumanActEnemyClimbBase::init();
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    u32 ActNo = nHuman::ACT_JOB07_CUSTOM13;
    mCustomSkillID = cHumanActId::getCustomSkillId(ActNo, mpHuman->getJob());
    mSkillLv = mpHuman->getCustomSkillLv(mCustomSkillID);
    nHuman::HM_SKILL_LV maxLv = cHumanActId::getCustomSkillLvMax(mCustomSkillID, mpHuman->getJob());
    if (mSkillLv > maxLv) {
        mSkillLv = maxLv;
    }
    if (isCustomSKillBuildUp()) {
        mpHuman->setIsCanNextCustmSkillLevel(true);
    }
    getCustomSkillIDAndLevelFromActNo(ActNo);
    mpHuman->setCstmMotionList(mCustomSkillID);
    mpHuman->setCstmCollision(mCustomSkillID);
    mpHuman->setCstmMotionSe(mCustomSkillID);
    if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
        mpModel->setDDOMotion(nHuman::MOT_JOB07_CUSTOM_13_END_LV2, true, 0, 5.0f, 0.0f, 1.0f);
    } else {
        mpModel->setDDOMotion(nHuman::MOT_JOB07_CUSTOM_13_END, true, 0, 5.0f, 0.0f, 1.0f);
    }
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
}

void cJob07Custom13End::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 32ul;
    if (checkEscape()) {
        return;
    }
    followCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
    if (findClimbCapsuleError()) {
        if (isActionMotionEnd(MOT_BASE)) {
            endActionNoSend();
        }
    } else {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->mRequestActionReq = 25;
        }
    }
}

void cJob07Custom13End::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
    mpHuman->resetCstmMotionList();
    mpHuman->resetCstmCollision();
    mpHuman->resetCstmMotionSe();
}

MtObject* cJob07Custom13End::MyDTI::newInstance() const {
    return new (16u) cJob07Custom13End;
}

const MtDTI& cJob07Custom14::getDTI() const {
    return cJob07Custom14::DTI;
}

void cJob07Custom14::init() {
    this->cHumanCustomBase::init();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
            mpHuman->mpJob07->mActiveEndure = true;
        }
    }
    mJustAction = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        u32 t0 = mpHuman->getActMgrPtr()->getActionNo();
        if ((t0 - 4109u) <= 26u) {
            if (((0x5008003u >> ((t0 - 4109u) & 31u)) & 1u) != 0) {
                mJustAction = true;
            }
        }
        getCustomSkillIDAndLevelFromActNo(4130u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_14);
        mpModel->setDDOMotion(MOT_BASE, 1149u, true, 0u, 5.0f, 0.0f, 1.0f);
        if (mpHuman->isMaster()) {
            cpChargeCtrl* pCharge = mpModel->getChargeCtrlPtr();
            f32 t1 = mpHuman->getJobAdjustParam(82u);
            f32 t2 = mpHuman->getJobAdjustParam(84u);
            f32 t3 = mpHuman->getJobAdjustParam(83u);
            f32 justTimeLv2 = mpHuman->getJobAdjustParam(85u);
            if (static_cast<int>(mSkillLv) > 5) {
                pCharge->setupChargeStart(static_cast<u8>(2), true, static_cast<u8>(0));
                pCharge->setChargeParm(static_cast<u8>(0), t1, 1.0f, t3);
                pCharge->setChargeParm(static_cast<u8>(1), t2, 1.0f, justTimeLv2);
            } else {
                pCharge->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(0));
                pCharge->setChargeParm(static_cast<u8>(0), t1, 1.0f, t3);
            }
            pCharge->requestChargeStart();
            mChargeEfCount = 0;
        } else {
            mChargeEfCount = 0;
        }
    } else {
        getCustomSkillIDAndLevelFromActNo(4130u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_14);
        mpModel->setDDOMotion(MOT_BASE, 1149u, true, 0u, 5.0f, 0.0f, 1.0f);
        if (mpHuman->isMaster()) {
            cpChargeCtrl* pCharge = mpModel->getChargeCtrlPtr();
            f32 t1 = mpHuman->getJobAdjustParam(82u);
            f32 t2 = mpHuman->getJobAdjustParam(84u);
            f32 t3 = mpHuman->getJobAdjustParam(83u);
            f32 justTimeLv2 = mpHuman->getJobAdjustParam(85u);
            if (static_cast<int>(mSkillLv) > 5) {
                pCharge->setupChargeStart(static_cast<u8>(2), true, static_cast<u8>(0));
                pCharge->setChargeParm(static_cast<u8>(0), t1, 1.0f, t3);
                pCharge->setChargeParm(static_cast<u8>(1), t2, 1.0f, justTimeLv2);
            } else {
                pCharge->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(0));
                pCharge->setChargeParm(static_cast<u8>(0), t1, 1.0f, t3);
            }
            pCharge->requestChargeStart();
            mChargeEfCount = 0;
        } else {
            mChargeEfCount = 0;
        }
    }
}

void cJob07Custom14::move() {
    this->cHumanCustomBase::move();
    if (mJustAction) {
        if (mpHuman->getContextPlayerInfo() != nullptr) {
            s32 ab_lv;
            s32 ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0u)) {
                mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate * (static_cast<float>(ab_param) / 100.0f);
            }
        }
    }
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (mpModel->getChargeCtrlPtr()->getIsGoingNextLevel()) {
        if (mChargeEfCount == 0) {
            mChargeEfCount = 1;
        }
        sSound* t0 = sSound::getInstance();
        rSoundRequest* t1 = mpHuman->mpMotionSe->getRequest(2u);
        static_cast<sSoundExt*>(t0)->requestSeEx(t1, 101u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
    }
    isActionMotionEnd(MOT_BASE);
}

void cJob07Custom14::final() {
    this->cHumanActBase::final();
    uHuman* t1 = mpHuman;
    cpChargeCtrl* t2 = t1->getChargeCtrlPtr();
    t2->requestChargeStop();
    t1->resetCstmMotionList();
}

MtObject* cJob07Custom14::MyDTI::newInstance() const {
    return new (16u) cJob07Custom14;
}

const MtDTI& cJob07Custom14Air::getDTI() const {
    return cJob07Custom14Air::DTI;
}

void cJob07Custom14Air::init() {
    this->cHumanCustomBase::init();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
            mpHuman->mpJob07->mActiveEndure = true;
        }
    }
    mJustAction = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        u32 t0 = mpHuman->getActMgrPtr()->getActionNo();
        if ((t0 - 4109u) <= 26u) {
            if (((0x5008003u >> ((t0 - 4109u) & 31u)) & 1u) != 0) {
                mJustAction = true;
            }
        }
        getCustomSkillIDAndLevelFromActNo(4130u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_14);
        mpModel->setDDOMotion(MOT_BASE, 1153u, true, 0u, 5.0f, 0.0f, 1.0f);
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
        mJumpParamCtrl.initializeY(mpHuman, 1u, 9u);
        setLandAction(4138u);
    } else {
        getCustomSkillIDAndLevelFromActNo(4130u);
        setCstmResource(nHuman::CUSTOM_SKILL_ID_14);
        mpModel->setDDOMotion(MOT_BASE, 1153u, true, 0u, 5.0f, 0.0f, 1.0f);
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
        mJumpParamCtrl.initializeY(mpHuman, 1u, 9u);
        setLandAction(4138u);
    }
}

void cJob07Custom14Air::move() {
    this->cHumanCustomBase::move();
    if (mJustAction) {
        if (mpHuman->getContextPlayerInfo() != nullptr) {
            s32 ab_lv;
            s32 ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0u)) {
                mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate * (static_cast<float>(ab_param) / 100.0f);
            }
        }
    }
    mpModel->mObjStatus = mpModel->mObjStatus | 8194ul;
    mpHuman->mIsFallSpeedLimitEnable = false;
    if (this->cAction::mRno == 0) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            mJumpParamCtrl.initializeG(mpHuman, 1u, 10u);
            this->cAction::mRno = this->cAction::mRno + 1u;
        }
    }
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cJob07Custom14Air::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

MtObject* cJob07Custom14Air::MyDTI::newInstance() const {
    return new (16u) cJob07Custom14Air;
}

const MtDTI& cJob07Custom14End::getDTI() const {
    return cJob07Custom14End::DTI;
}

void cJob07Custom14End::init() {
    this->cHumanCustomBase::init();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
            mpHuman->mpJob07->mActiveEndure = true;
        }
    }
    mJustAction = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        u32 t0 = mpHuman->getActMgrPtr()->getActionNo();
        if ((t0 - 4109u) <= 26u) {
            if (((0x5008003u >> ((t0 - 4109u) & 31u)) & 1u) != 0) {
                mJustAction = true;
            }
        }
        getCustomSkillIDAndLevelFromActNo(4130u);
        setCstmResource(mCustomSkillID);
        if (mpHuman->getActMgrPtr() != nullptr) {
            u32 nowAct = mpHuman->getActMgrPtr()->getActionNo();
            u32 beforeAct = mpHuman->getActMgrPtr()->getActionNoOld();
            if (nowAct == 4136) {
                if ((beforeAct & 0xFFFFFFFEu) != 4134) {
                    if (static_cast<unsigned int>(mpHuman->mMotion[0].mMotionNo - 1161) <= 1) {
                        mpHuman->setDDOMotion(MOT_BASE, 1163u, true, 0u, -1.0f, 0.0f, 1.0f);
                    } else {
                        mpHuman->setDDOMotion(MOT_BASE, 1151u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                } else {
                    mpHuman->setDDOMotion(MOT_BASE, 1163u, true, 0u, -1.0f, 0.0f, 1.0f);
                }
            } else {
                mpHuman->setDDOMotion(MOT_BASE, 1152u, true, 0u, -1.0f, 0.0f, 1.0f);
            }
        }
    } else {
        getCustomSkillIDAndLevelFromActNo(4130u);
        setCstmResource(mCustomSkillID);
        if (mpHuman->getActMgrPtr() != nullptr) {
            u32 nowAct = mpHuman->getActMgrPtr()->getActionNo();
            u32 beforeAct = mpHuman->getActMgrPtr()->getActionNoOld();
            if (nowAct == 4136) {
                if ((beforeAct & 0xFFFFFFFEu) != 4134) {
                    if (static_cast<unsigned int>(mpHuman->mMotion[0].mMotionNo - 1161) <= 1) {
                        mpHuman->setDDOMotion(MOT_BASE, 1163u, true, 0u, -1.0f, 0.0f, 1.0f);
                    } else {
                        mpHuman->setDDOMotion(MOT_BASE, 1151u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                } else {
                    mpHuman->setDDOMotion(MOT_BASE, 1163u, true, 0u, -1.0f, 0.0f, 1.0f);
                }
            } else {
                mpHuman->setDDOMotion(MOT_BASE, 1152u, true, 0u, -1.0f, 0.0f, 1.0f);
            }
        }
    }
}

void cJob07Custom14End::move() {
    this->cHumanCustomBase::move();
    if (mJustAction) {
        if (mpHuman->getContextPlayerInfo() != nullptr) {
            s32 ab_lv;
            s32 ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0u)) {
                mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate * (static_cast<float>(ab_param) / 100.0f);
            }
        }
    }
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob07Custom14End::final() {
    this->cHumanActBase::final();
    if (mpHuman->getObjCollisionPtr() != nullptr) {
        mpHuman->getObjCollisionPtr()->mGripAttackOnly.clear();
    }
    resetCstmResource();
}

MtObject* cJob07Custom14End::MyDTI::newInstance() const {
    return new (16u) cJob07Custom14End;
}

const MtDTI& cJob07Custom14Land::getDTI() const {
    return cJob07Custom14Land::DTI;
}

__attribute__((weak)) void cJob07Custom14Land::init() {
    DDON_STUB("cJob07Custom14Land::init")
    /* stub */
}

void cJob07Custom14Land::move() {
    this->cHumanCustomBase::move();
    if (mJustAction) {
        if (mpHuman->getContextPlayerInfo() != nullptr) {
            s32 ab_lv;
            s32 ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0u)) {
                mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate * (static_cast<float>(ab_param) / 100.0f);
            }
        }
    }
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    cpJob07* v2_0;
    if (!isActionMotionEnd(MOT_BASE)) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) <= 0) {
            return;
        } else {
            if (!mpHuman->mpJob07->isAttackHitDownEnemy()) {
                return;
            } else {
                v2_0 = mpHuman->mpJob07;
            }
        }
    } else {
        v2_0 = mpHuman->mpJob07;
    }
    if (v2_0 != nullptr) {
        if (v2_0->isAttackHitDownEnemy()) {
            setEndAction(4136u);
            endAction();
            return;
        }
    }
    setEndAction(4139u);
    endAction();
}

void cJob07Custom14Land::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob07Custom14Land::MyDTI::newInstance() const {
    return new (16u) cJob07Custom14Land;
}

const MtDTI& cJob07Custom14Release::getDTI() const {
    return cJob07Custom14Release::DTI;
}

__attribute__((weak)) void cJob07Custom14Release::init() {
    DDON_STUB("cJob07Custom14Release::init")
    /* stub */
}

void cJob07Custom14Release::move() {
    this->cHumanCustomBase::move();
    if (mJustAction) {
        if (mpHuman->getContextPlayerInfo() != nullptr) {
            s32 ab_lv;
            s32 ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0u)) {
                mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate * (static_cast<float>(ab_param) / 100.0f);
            }
        }
    }
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    cpJob07* v2_0;
    if (!isActionMotionEnd(MOT_BASE)) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) <= 0) {
            return;
        } else {
            if (!mpHuman->mpJob07->isAttackHitDownEnemy()) {
                return;
            } else {
                v2_0 = mpHuman->mpJob07;
            }
        }
    } else {
        v2_0 = mpHuman->mpJob07;
    }
    if (v2_0 != nullptr) {
        if (v2_0->isAttackHitDownEnemy()) {
            setEndAction(4136u);
            endAction();
            return;
        }
    }
    setEndAction(4139u);
    endAction();
}

void cJob07Custom14Release::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

MtObject* cJob07Custom14Release::MyDTI::newInstance() const {
    return new (16u) cJob07Custom14Release;
}

const MtDTI& cJob07CustomBase::getDTI() const {
    return cJob07CustomBase::DTI;
}

void cJob07CustomBase::preInit() {
    cAction::preInit();
    const uHuman* pHu = static_cast<const uHuman*>(mpModel);
    if (pHu->getJob() == nHuman::JOB_ID_07) {
        cpJob07* pCpJob = static_cast<cpJob07*>(pHu->getJobComponent());
        f32 AtkMagnification = 0.0f;
        f32 BlowShrinkMagnification = 0.0f;
        switch (pCpJob->getFuryLevel()) {
        case 1:
            AtkMagnification += pHu->getJobAdjustParam(15);
            BlowShrinkMagnification += pHu->getJobAdjustParam(17);
            break;
        case 2:
            AtkMagnification += pHu->getJobAdjustParam(16);
            BlowShrinkMagnification += pHu->getJobAdjustParam(18);
            break;
        default:
            break;
        }
        mpModel->setAtkAdjust(AtkMagnification, BlowShrinkMagnification, BlowShrinkMagnification);
    }
}

void cJob07CustomBase::init() {
    this->cHumanCustomBase::init();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
            mpHuman->mpJob07->mActiveEndure = true;
        }
    }
    mJustAction = false;
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    u32 act_no = mpHuman->getActMgrPtr()->getActionNo();
    if ((act_no - 4109u) <= 26u) {
        if (((0x5008003u >> ((act_no - 4109u) & 31u)) & 1u) != 0) {
            mJustAction = true;
        }
    }
}

void cJob07CustomBase::move() {
    this->cHumanCustomBase::move();
    if (!mJustAction) {
        return;
    }
    if (mpHuman->getContextPlayerInfo() == nullptr) {
        return;
    }
    s32 ab_lv;
    s32 ab_param;
    if (!mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0u)) {
        return;
    }
    mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate * (static_cast<float>(ab_param) / 100.0f);
}

MtObject* cJob07CustomBase::MyDTI::newInstance() const {
    return new (16u) cJob07CustomBase;
}

const MtDTI& cJob07Endure::getDTI() const {
    return cJob07Endure::DTI;
}

void cJob07Endure::init() {
    this->cHumanActBase::init();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
            mpHuman->mpJob07->mIsEndureSuccess = false;
            mpHuman->mpJob07->mActiveEndure = true;
        }
    }
    mpHuman->setDDOMotion(MOT_BASE, 1074u, true, 0u, 5.0f, 0.0f, 1.0f);
}

void cJob07Endure::move() {
    mpHuman->mObjStatus = 1;
    this->cHumanActBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob07Endure::final() {
    this->cHumanActBase::final();
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 7) {
        return;
    }
    mpHuman->mpJob07->mIsEndureSuccess = false;
}

MtObject* cJob07Endure::MyDTI::newInstance() const {
    return new (16u) cJob07Endure;
}

const MtDTI& cJob07NormalBase::getDTI() const {
    return cJob07NormalBase::DTI;
}

void cJob07NormalBase::preInit() {
    cAction::preInit();
    const uHuman* pHu = static_cast<const uHuman*>(mpModel);
    if (pHu->getJob() == nHuman::JOB_ID_07) {
        cpJob07* pCpJob = static_cast<cpJob07*>(pHu->getJobComponent());
        f32 AtkMagnification = 0.0f;
        f32 BlowShrinkMagnification = 0.0f;
        switch (pCpJob->getFuryLevel()) {
        case cpJob07::FURY_LEVEL_1:
            AtkMagnification += pHu->getJobAdjustParam(15);
            BlowShrinkMagnification += pHu->getJobAdjustParam(17);
            break;
        case cpJob07::FURY_LEVEL_2:
            AtkMagnification += pHu->getJobAdjustParam(16);
            BlowShrinkMagnification += pHu->getJobAdjustParam(18);
            break;
        }
        mpModel->setAtkAdjust(AtkMagnification, BlowShrinkMagnification, BlowShrinkMagnification);
    }
}

void cJob07NormalBase::init() {
    this->cHumanActBase::init();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
            mpHuman->mpJob07->mActiveEndure = true;
        }
    }
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    if ((mpHuman->getActMgrPtr()->getActionNo() - 8210u) <= 2u) {
        if (mpHuman->getContextPlayerInfo() != nullptr) {
            s32 ab_lv;
            s32 ab_param;
            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0u)) {
                mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_CMN, 23u, static_cast<u32>(ab_lv), false);
            }
        }
    }
}

MtObject* cJob07NormalBase::MyDTI::newInstance() const {
    return new (16u) cJob07NormalBase;
}

inline cJob07NormalBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07NormalBase::MyDTI cJob07NormalBase::DTI("cJob07NormalBase", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob07CustomBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07CustomBase::MyDTI cJob07CustomBase::DTI("cJob07CustomBase", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob07AttackS::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07AttackS::MyDTI cJob07AttackS::DTI("cJob07AttackS", &::cJob07NormalBase::DTI, 72ul, 0u, 0u);

inline cJob07AttackAirS00::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07AttackAirS00::MyDTI cJob07AttackAirS00::DTI("cJob07AttackAirS00", &::cJob07NormalBase::DTI, 88ul, 0u, 0u);

inline cJob07AttackAirL00::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07AttackAirL00::MyDTI cJob07AttackAirL00::DTI("cJob07AttackAirL00", &::cJob07NormalBase::DTI, 88ul, 0u, 0u);

inline cJob07AttackAirL01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07AttackAirL01::MyDTI cJob07AttackAirL01::DTI("cJob07AttackAirL01", &::cJob07NormalBase::DTI, 80ul, 0u, 0u);

inline cJob07AttackL_Charge::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07AttackL_Charge::MyDTI cJob07AttackL_Charge::DTI("cJob07AttackL_Charge", &::cJob07NormalBase::DTI, 72ul, 0u, 0u);

inline cJob07AttackL_Release::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07AttackL_Release::MyDTI cJob07AttackL_Release::DTI("cJob07AttackL_Release", &::cJob07NormalBase::DTI, 72ul, 0u, 0u);

inline cJob07Endure::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Endure::MyDTI cJob07Endure::DTI("cJob07Endure", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob07ClimbEnemyAttackStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07ClimbEnemyAttackStart::MyDTI cJob07ClimbEnemyAttackStart::DTI("cJob07ClimbEnemyAttackStart", &::cHumanActEnemyClimbBase::DTI, 208ul, 0u, 0u);

inline cJob07ClimbEnemyAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07ClimbEnemyAttack::MyDTI cJob07ClimbEnemyAttack::DTI("cJob07ClimbEnemyAttack", &::cHumanActEnemyClimbBase::DTI, 208ul, 0u, 0u);

inline cJob07ClimbEnemyAttackEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07ClimbEnemyAttackEnd::MyDTI cJob07ClimbEnemyAttackEnd::DTI("cJob07ClimbEnemyAttackEnd", &::cHumanActEnemyClimbBase::DTI, 192ul, 0u, 0u);

inline cJob07Custom01UpthrustChop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom01UpthrustChop::MyDTI cJob07Custom01UpthrustChop::DTI("cJob07Custom01UpthrustChop", &::cJob07CustomBase::DTI, 72ul, 0u, 0u);

inline cJob07Custom02ShaftImpetus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom02ShaftImpetus::MyDTI cJob07Custom02ShaftImpetus::DTI("cJob07Custom02ShaftImpetus", &::cJob07CustomBase::DTI, 72ul, 0u, 0u);

inline cJob07Custom03MajinStab::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom03MajinStab::MyDTI cJob07Custom03MajinStab::DTI("cJob07Custom03MajinStab", &::cJob07CustomBase::DTI, 80ul, 0u, 0u);

inline cJob07Custom03MajinStabEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom03MajinStabEnd::MyDTI cJob07Custom03MajinStabEnd::DTI("cJob07Custom03MajinStabEnd", &::cJob07CustomBase::DTI, 72ul, 0u, 0u);

inline cJob07Custom04::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom04::MyDTI cJob07Custom04::DTI("cJob07Custom04", &::cHumanCustomDodgeBeforeBase::DTI, 72ul, 0u, 0u);

inline cJob07Custom04Pursuit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom04Pursuit::MyDTI cJob07Custom04Pursuit::DTI("cJob07Custom04Pursuit", &::cHumanCustomDodgeAfterBase::DTI, 72ul, 0u, 0u);

inline cJob07Custom05ColossalHelix::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom05ColossalHelix::MyDTI cJob07Custom05ColossalHelix::DTI("cJob07Custom05ColossalHelix", &::cJob07CustomBase::DTI, 72ul, 0u, 0u);

inline cJob07Custom06MajinBreakCharge::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom06MajinBreakCharge::MyDTI cJob07Custom06MajinBreakCharge::DTI("cJob07Custom06MajinBreakCharge", &::cJob07CustomBase::DTI, 72ul, 0u, 0u);

inline cJob07Custom06MajinBreakRelease::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom06MajinBreakRelease::MyDTI cJob07Custom06MajinBreakRelease::DTI("cJob07Custom06MajinBreakRelease", &::cJob07CustomBase::DTI, 72ul, 0u, 0u);

inline cJob07Custom07DivineCounter00::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom07DivineCounter00::MyDTI cJob07Custom07DivineCounter00::DTI("cJob07Custom07DivineCounter00", &::cJob07CustomBase::DTI, 80ul, 0u, 0u);

inline cJob07Custom07DivineCounter01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom07DivineCounter01::MyDTI cJob07Custom07DivineCounter01::DTI("cJob07Custom07DivineCounter01", &::cJob07CustomBase::DTI, 72ul, 0u, 0u);

inline cJob07Custom08AirStrike::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom08AirStrike::MyDTI cJob07Custom08AirStrike::DTI("cJob07Custom08AirStrike", &::cJob07CustomBase::DTI, 72ul, 0u, 0u);

inline cJob07Custom09AttitudeOfFury::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom09AttitudeOfFury::MyDTI cJob07Custom09AttitudeOfFury::DTI("cJob07Custom09AttitudeOfFury", &::cJob07CustomBase::DTI, 88ul, 0u, 0u);

inline cJob07Custom10WindmillSword::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom10WindmillSword::MyDTI cJob07Custom10WindmillSword::DTI("cJob07Custom10WindmillSword", &::cJob07CustomBase::DTI, 104ul, 0u, 0u);

inline cJob07Custom10WindmillSwordFinish::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom10WindmillSwordFinish::MyDTI cJob07Custom10WindmillSwordFinish::DTI("cJob07Custom10WindmillSwordFinish", &::cJob07CustomBase::DTI, 72ul, 0u, 0u);

inline cJob07Custom11PurificationBringerBegin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom11PurificationBringerBegin::MyDTI cJob07Custom11PurificationBringerBegin::DTI("cJob07Custom11PurificationBringerBegin", &::cJob07CustomBase::DTI, 72ul, 0u, 0u);

inline cJob07Custom11PurificationBringerLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom11PurificationBringerLoop::MyDTI cJob07Custom11PurificationBringerLoop::DTI("cJob07Custom11PurificationBringerLoop", &::cJob07CustomBase::DTI, 72ul, 0u, 0u);

inline cJob07Custom11PurificationBringerFinish::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom11PurificationBringerFinish::MyDTI cJob07Custom11PurificationBringerFinish::DTI("cJob07Custom11PurificationBringerFinish", &::cJob07CustomBase::DTI, 72ul, 0u, 0u);

inline cJob07Custom12CaelumMitte::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom12CaelumMitte::MyDTI cJob07Custom12CaelumMitte::DTI("cJob07Custom12CaelumMitte", &::cJob07CustomBase::DTI, 72ul, 0u, 0u);

inline cJob07Custom12CaelumMitteJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom12CaelumMitteJump::MyDTI cJob07Custom12CaelumMitteJump::DTI("cJob07Custom12CaelumMitteJump", &::cJob07CustomBase::DTI, 80ul, 0u, 0u);

inline cJob07Custom12CaelumMitteLand::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom12CaelumMitteLand::MyDTI cJob07Custom12CaelumMitteLand::DTI("cJob07Custom12CaelumMitteLand", &::cJob07CustomBase::DTI, 80ul, 0u, 0u);

inline cJob07Custom13::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom13::MyDTI cJob07Custom13::DTI("cJob07Custom13", &::cHumanActEnemyClimbBase::DTI, 224ul, 0u, 0u);

inline cJob07Custom13End::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom13End::MyDTI cJob07Custom13End::DTI("cJob07Custom13End", &::cHumanActEnemyClimbBase::DTI, 192ul, 0u, 0u);

inline cJob07Custom14::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom14::MyDTI cJob07Custom14::DTI("cJob07Custom14", &::cJob07CustomBase::DTI, 72ul, 0u, 0u);

inline cJob07Custom14Release::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom14Release::MyDTI cJob07Custom14Release::DTI("cJob07Custom14Release", &::cJob07CustomBase::DTI, 72ul, 0u, 0u);

inline cJob07Custom14Air::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom14Air::MyDTI cJob07Custom14Air::DTI("cJob07Custom14Air", &::cJob07CustomBase::DTI, 80ul, 0u, 0u);

inline cJob07Custom14Land::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom14Land::MyDTI cJob07Custom14Land::DTI("cJob07Custom14Land", &::cJob07CustomBase::DTI, 72ul, 0u, 0u);

inline cJob07Custom14End::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07Custom14End::MyDTI cJob07Custom14End::DTI("cJob07Custom14End", &::cJob07CustomBase::DTI, 72ul, 0u, 0u);

