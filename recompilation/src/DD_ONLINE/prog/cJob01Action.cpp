// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cJob01Action.h"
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
#include "cHumanActId.h"
#include "cHumanAction.h"
#include "cHumanActionClimb.h"
#include "cJumpParamCtrl.h"
#include "cKeyCustom.h"
#include "cStaminaCtrl.h"
#include "cState.h"
#include "cStateHuman.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpAltitudeFallCtrl.h"
#include "cpEffectProvider.h"
#include "cpEffectStatusManager.h"
#include "cpInput.h"
#include "cpJob01.h"
#include "cpKeyCommand.h"
#include "cpLockOn.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpRotateCtrl.h"
#include "cpScrCollision.h"
#include "cpSequenceCtrl.h"
#include "cpSlave.h"
#include "cpStateManager.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sInputManager.h"
#include "sLockOnManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cJob01AttackS::MyDTI::newInstance() const {
    return new (16u) cJob01AttackS;
}

void cJob01AttackS::init() {
    this->cHumanActBase::init();
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            mpModel->setDDOMotion(MOT_BASE, pActParam->getParam0(), true, 0u, 5.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 0u, true, 0u, 5.0f, 0.0f, 1.0f);
        }
    } else {
        mpModel->setDDOMotion(MOT_BASE, 0u, true, 0u, 5.0f, 0.0f, 1.0f);
    }
}

void cJob01AttackS::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    this->cHumanActBase::move();
    if (!mpHuman->isMaster()) {
        if (mpActMgr->getActionNo() == 8192) {
            f32 t0 = mpHuman->getMotionFrame(0u);
            if (t0 >= 15.0f) {
                mpActReq->mRequestActionReq = 8193;
            }
            if (isActionMotionEnd(MOT_BASE)) {
                endActionNoSend();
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

void cJob01AttackS::final() {
    this->cHumanActBase::final();
}

MtObject* cJob01AttackAirS::MyDTI::newInstance() const {
    return new (16u) cJob01AttackAirS;
}

void cJob01AttackAirS::init() {
    this->cHumanActBase::init();
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            u32 t0 = pActParam->getParam0();
            mIsOnJumpParam = false;
            mpModel->setDDOMotion(MOT_BASE, t0, true, 0u, 5.0f, 0.0f, 1.0f);
        } else {
            mIsOnJumpParam = false;
            mpModel->setDDOMotion(MOT_BASE, 0u, true, 0u, 5.0f, 0.0f, 1.0f);
        }
    } else {
        mIsOnJumpParam = false;
        mpModel->setDDOMotion(MOT_BASE, 0u, true, 0u, 5.0f, 0.0f, 1.0f);
    }
    mpHuman->getActionRequestPtr()->mEndAction = 25;
}

void cJob01AttackAirS::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    this->cHumanActBase::move();
    mpHuman->mIsLandActJudge = true;
    if (mIsOnJumpParam) {
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    } else {
        if (nHumanActUtility::cheakSequence(*mpHuman, 16u, 1u, MOT_BASE)) {
            mJumpParamCtrl.initializeG(mpHuman, 1u, 7u);
            mIsOnJumpParam = true;
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob01AttackAirS::final() {
    this->cHumanActBase::final();
}

MtObject* cJob01AttackAirL00::MyDTI::newInstance() const {
    return new (16u) cJob01AttackAirL00;
}

void cJob01AttackAirL00::init() {
    this->cHumanActBase::init();
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            u32 t0 = pActParam->getParam0();
            mIsFall = false;
            mpModel->setDDOMotion(MOT_BASE, t0, true, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            mIsFall = false;
            mpModel->setDDOMotion(MOT_BASE, 0u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    } else {
        mIsFall = false;
        mpModel->setDDOMotion(MOT_BASE, 0u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
    mpHuman->getActionRequestPtr()->mLandAction = 15;
}

void cJob01AttackAirL00::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (nHumanActUtility::cheakSequence(*mpHuman, 16u, 1u, MOT_BASE)) {
        if (!mIsFall) {
            mJumpParamCtrl.initializeY(mpHuman, 1u, 0u);
            mIsFall = true;
        }
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    }
    if (!nHumanActUtility::cheakSequence(*mpHuman, 17u, 1u, MOT_BASE)) {
        return;
    }
    mpHuman->getActionRequestPtr()->mLandAction = 8201;
}

void cJob01AttackAirL00::final() {
    this->cHumanActBase::final();
}

MtObject* cJob01AttackAirL01::MyDTI::newInstance() const {
    return new (16u) cJob01AttackAirL01;
}

void cJob01AttackAirL01::init() {
    cHumanActBase::init();
    u32 param = 0;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            param = pActParam->getParam0();
        }
    }
    mpModel->setDDOMotion(param, true, 0, -1.0f, 0.0f, 1.0f);
    mpModel->mVelocity = MtVector3::Zero;
    mpModel->mAcceleration = MtVector3::AxisY * -10.0f;
    mIsHitMode = false;
    mIsHit = false;
    mSettingCollisionIndex = 0;
}

void cJob01AttackAirL01::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    mpHuman->mObjStatus |= 0x2000;
    u8 nowHeight = mpHuman->mpAltitudeFallCtrl->getLastHeigthLevel(-200.0f, -500.0f);
    if (nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_SEQ_CNT0, nHuman::SEQ_PAGE_SEQ_CNT, MOT_BASE)) {
        if (mIsHitMode) {
            mpHuman->getObjCollisionPtr()->killNode(nHuman::COL_BANK_JOB_ATTACK, mSettingCollisionIndex);
            mIsHitMode ^= true;
            mIsHit = true;
        } else if (!mIsHit) {
            mSettingCollisionIndex = getCollisionIndex(nowHeight);
            mpHuman->getObjCollisionPtr()->createNodeFromIndex(nHuman::COL_BANK_JOB_ATTACK, mSettingCollisionIndex, false, 0xffffffff);
            mIsHitMode ^= true;
        }
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

void cJob01AttackAirL01::final() {
    if (mIsHitMode) {
        mpHuman->getObjCollisionPtr()->killNode(1u, mSettingCollisionIndex);
        mIsHitMode = !mIsHitMode;
    }
    this->cHumanActBase::final();
}

MtObject* cJob01AttackL_Charge_Begin::MyDTI::newInstance() const {
    return new (16u) cJob01AttackL_Charge_Begin;
}

void cJob01AttackL_Charge_Begin::init() {
    cHumanActBase::init();
    
    f32 motSpeed = 1.0f;
    s32 level;
    s32 param;
    if (mpHuman->getContextPlayerInfo() != nullptr &&
        mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0001, level, param, 0)) {
        motSpeed = static_cast<f32>(param) / 100.0f;
    }
    
    f32 hokan = -1.0f;
    uModel::Joint* pJnt = mpHuman->getJointFromNo(3);
    if (pJnt != nullptr) {
        MtVector3 dir = mpHuman->getWorldMatrix(-1).m[2].normalizeFast();
        MtVector3 dirX = mpHuman->getWorldMatrix(-1).m[0].normalizeFast();
        MtVector3 upDir = pJnt->mWmat.m[2].normalizeFast();
        upDir.y = 0.0f;
        if (upDir.length() > 0.001f) {
            upDir.setLength(1.0f);
            if (upDir.innerProduct(dirX) > 0.0f && upDir.innerProduct(dir) < 0.2f) {
                hokan = 0.0f;
            }
        }
    }
    
    mpModel->setDDOMotion(1038, true, 0, hokan, 0.0f, motSpeed);
    
    cStateActJob01AttackL* pState = nullptr;
    if (mpHuman->getStateActionPtr() != nullptr) {
        pState = static_cast<cStateActJob01AttackL*>(mpHuman->getStateActionPtr()->mpCurrentState);
        if (pState != nullptr && !pState->mIsChangeCommand) {
            pState->setKeyCommand();
        }
    }
}

void cJob01AttackL_Charge_Begin::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanActBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    setEndAction(8198u);
    endAction();
}

void cJob01AttackL_Charge_Begin::final() {
    this->cHumanActBase::final();
}

MtObject* cJob01AttackL_Charge_Loop::MyDTI::newInstance() const {
    return new (16u) cJob01AttackL_Charge_Loop;
}

void cJob01AttackL_Charge_Loop::init() {
    cHumanActBase::init();
    mpModel->setDDOMotion(nHuman::MOT_JOB01_ATTACK_L_CHARGE_WAIT, false, 0, 5.0f, 0.0f, 1.0f);
    mIsMove = false;
    u32 ActNo = nHuman::ACT_JOB_01_BASE_L_CHARGE_01;
    nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(ActNo, mpHuman->getJob());
    nHuman::HM_SKILL_LV SkillLv = mpHuman->getNormalSkillLv(skillID);
    if (SkillLv == nHuman::HM_SKILL_LV_NONE) {
        mIsGrowth = false;
    } else {
        mIsGrowth = true;
    }
}

void cJob01AttackL_Charge_Loop::move() {
    mpModel->mObjStatus |= 1;
    cHumanActBase::move();
    u32 MotNo;
    cpInput::stMoveInfo& moveInfo = mpHuman->getInputPtr()->mMoveInfo;
    if (mpHuman->isMaster()) {
        if (moveInfo.speed > 0.3f) {
            mIsMove = true;
        } else {
            mIsMove = false;
        }
    } else {
        MtVector3 targetPos = mpHuman->getContextInterface().getNetPos();
        f32 lengthSq = (targetPos - mpModel->getPos()).lengthSq();
        if (mIsMove) {
            if (lengthSq < 400.0f) {
                mIsMove = false;
            }
        } else {
            if (lengthSq >= 8100.0f) {
                mIsMove = true;
            }
        }
    }
    if (mIsMove) {
        MotNo = nHuman::MOT_JOB01_ATTACK_L_CHARGE_WALK;
        f32 moveSpeed;
        f32 targetAngle;
        if (mIsGrowth) {
            moveSpeed = mpHuman->getJobAdjustParam(14);
        } else {
            moveSpeed = mpHuman->getJobAdjustParam(4);
        }
        if (mpHuman->isMaster()) {
            targetAngle = moveInfo.angle;
        } else {
            MtVector3 targetPos = mpHuman->getContextInterface().getNetPos();
            targetAngle = nDDOMath::getTargetRadianY(targetPos, mpModel->getWorldPos());
        }
        mpHuman->setFinalAngleY(targetAngle, 0.2f);
        mpModel->mVelocity = nDDOMath::calcVelocityXZ(moveSpeed, targetAngle);
    } else {
        MotNo = nHuman::MOT_JOB01_ATTACK_L_CHARGE_WAIT;
        mpModel->mVelocity = MtVector3::Zero;
    }
    if (MotNo != mpModel->getMotionNo(MOT_BASE)) {
        mpModel->setDDOMotion(MotNo, false, 1, 15.0f, 0.0f, 1.0f);
    }
}

void cJob01AttackL_Charge_Loop::final() {
    this->cHumanActBase::final();
}

MtObject* cJob01AttackL::MyDTI::newInstance() const {
    return new (16u) cJob01AttackL;
}

void cJob01AttackL::init() {
    this->cHumanActBase::init();
    uDDOModel* t0 = mpModel;
    const cActParam* t1 = mpParam;
    u32 t2 = t1->getUParam0();
    float t3 = 5.0f;
    float t4 = 1.0f;
    t0->setDDOMotion(MOT_BASE, t2, false, 0u, t3, 0.0f, t4);
    const cActParam* t6 = mpParam;
    u32 t7 = t6->getUParam2();
    if (t7 == 0) {
        uHuman* t8 = mpHuman;
        unsigned long t9 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t8) + 13376);
        if (t9 != 0) {
            unsigned char t10 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t9) + 40);
            nHuman::GROW_NORMAL_SKILL_ENUM t11 = cHumanActId::getNormalSkillId(8196u, static_cast<nHuman::JOB_ENUM>(t10));
            uHuman* t13 = mpHuman;
            unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t13) + 13376);
            if (t14 != 0) {
                unsigned char t15 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t14) + 40);
                if (static_cast<unsigned char>(t15 + 255) <= 9) {
                    u32 t16 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(t15));
                    u32 t18 = nHuman::getNormalSkillIdArrayIndex(t11);
                    unsigned int t20 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t14 + (static_cast<unsigned long>(t16) * 40)) + (static_cast<unsigned long>(t18) * 4)) + 3176);
                    if (t20 != 0) {
                        uDDOModel* t21 = mpModel;
                        float t22 = 5.0f;
                        float t23 = 1.0f;
                        t21->setDDOMotion(MOT_BASE, 1042u, false, 0u, t22, 0.0f, t23);
                        uHuman* t25 = mpHuman;
                        f32 t47 = t25->getJobAdjustParam(15u);
                        uHuman* t48 = mpHuman;
                        t48->setMotionSpeed(0u, t47);
                    } else {
                        uHuman* t45 = mpHuman;
                        f32 t47 = t45->getJobAdjustParam(5u);
                        uHuman* t48 = mpHuman;
                        t48->setMotionSpeed(0u, t47);
                    }
                } else {
                    f32 t47 = t13->getJobAdjustParam(5u);
                    uHuman* t48 = mpHuman;
                    t48->setMotionSpeed(0u, t47);
                }
            } else {
                f32 t47 = t13->getJobAdjustParam(5u);
                uHuman* t48 = mpHuman;
                t48->setMotionSpeed(0u, t47);
            }
        } else {
            nHuman::GROW_NORMAL_SKILL_ENUM t11 = cHumanActId::getNormalSkillId(8196u, nHuman::JOB_ID_NONE);
            uHuman* t13 = mpHuman;
            unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t13) + 13376);
            if (t14 != 0) {
                unsigned char t15 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t14) + 40);
                if (static_cast<unsigned char>(t15 + 255) <= 9) {
                    u32 t16 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(t15));
                    u32 t18 = nHuman::getNormalSkillIdArrayIndex(t11);
                    unsigned int t20 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t14 + (static_cast<unsigned long>(t16) * 40)) + (static_cast<unsigned long>(t18) * 4)) + 3176);
                    if (t20 != 0) {
                        uDDOModel* t21 = mpModel;
                        float t22 = 5.0f;
                        float t23 = 1.0f;
                        t21->setDDOMotion(MOT_BASE, 1042u, false, 0u, t22, 0.0f, t23);
                        uHuman* t25 = mpHuman;
                        f32 t47 = t25->getJobAdjustParam(15u);
                        uHuman* t48 = mpHuman;
                        t48->setMotionSpeed(0u, t47);
                    } else {
                        uHuman* t45 = mpHuman;
                        f32 t47 = t45->getJobAdjustParam(5u);
                        uHuman* t48 = mpHuman;
                        t48->setMotionSpeed(0u, t47);
                    }
                } else {
                    f32 t47 = t13->getJobAdjustParam(5u);
                    uHuman* t48 = mpHuman;
                    t48->setMotionSpeed(0u, t47);
                }
            } else {
                f32 t47 = t13->getJobAdjustParam(5u);
                uHuman* t48 = mpHuman;
                t48->setMotionSpeed(0u, t47);
            }
        }
    } else {
        float t26 = 1.0f;
        if (t7 == 1) {
            uHuman* t27 = mpHuman;
            unsigned long t28 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t27) + 13376);
            if (t28 != 0) {
                unsigned char t29 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t28) + 40);
                nHuman::GROW_NORMAL_SKILL_ENUM t30 = cHumanActId::getNormalSkillId(8196u, static_cast<nHuman::JOB_ENUM>(t29));
                uHuman* t32 = mpHuman;
                unsigned long t33 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t32) + 13376);
                if (t33 != 0) {
                    unsigned char t34 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t33) + 40);
                    if (static_cast<unsigned char>(t34 + 255) <= 9) {
                        u32 t35 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(t34));
                        u32 t37 = nHuman::getNormalSkillIdArrayIndex(t30);
                        unsigned int t39 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t33 + (static_cast<unsigned long>(t35) * 40)) + (static_cast<unsigned long>(t37) * 4)) + 3176);
                        if (t39 != 0) {
                            uDDOModel* t40 = mpModel;
                            float t41 = 5.0f;
                            float t42 = 1.0f;
                            t40->setDDOMotion(MOT_BASE, 1043u, false, 0u, t41, 0.0f, t42);
                            uHuman* t44 = mpHuman;
                            f32 t47 = t44->getJobAdjustParam(16u);
                            uHuman* t48 = mpHuman;
                            t48->setMotionSpeed(0u, t47);
                        } else {
                            uHuman* t46 = mpHuman;
                            f32 t47 = t46->getJobAdjustParam(15u);
                            uHuman* t48 = mpHuman;
                            t48->setMotionSpeed(0u, t47);
                        }
                    } else {
                        f32 t47 = t32->getJobAdjustParam(15u);
                        uHuman* t48 = mpHuman;
                        t48->setMotionSpeed(0u, t47);
                    }
                } else {
                    f32 t47 = t32->getJobAdjustParam(15u);
                    uHuman* t48 = mpHuman;
                    t48->setMotionSpeed(0u, t47);
                }
            } else {
                nHuman::GROW_NORMAL_SKILL_ENUM t30 = cHumanActId::getNormalSkillId(8196u, nHuman::JOB_ID_NONE);
                uHuman* t32 = mpHuman;
                unsigned long t33 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t32) + 13376);
                if (t33 != 0) {
                    unsigned char t34 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t33) + 40);
                    if (static_cast<unsigned char>(t34 + 255) <= 9) {
                        u32 t35 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(t34));
                        u32 t37 = nHuman::getNormalSkillIdArrayIndex(t30);
                        unsigned int t39 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t33 + (static_cast<unsigned long>(t35) * 40)) + (static_cast<unsigned long>(t37) * 4)) + 3176);
                        if (t39 != 0) {
                            uDDOModel* t40 = mpModel;
                            float t41 = 5.0f;
                            float t42 = 1.0f;
                            t40->setDDOMotion(MOT_BASE, 1043u, false, 0u, t41, 0.0f, t42);
                            uHuman* t44 = mpHuman;
                            f32 t47 = t44->getJobAdjustParam(16u);
                            uHuman* t48 = mpHuman;
                            t48->setMotionSpeed(0u, t47);
                        } else {
                            uHuman* t46 = mpHuman;
                            f32 t47 = t46->getJobAdjustParam(15u);
                            uHuman* t48 = mpHuman;
                            t48->setMotionSpeed(0u, t47);
                        }
                    } else {
                        f32 t47 = t32->getJobAdjustParam(15u);
                        uHuman* t48 = mpHuman;
                        t48->setMotionSpeed(0u, t47);
                    }
                } else {
                    f32 t47 = t32->getJobAdjustParam(15u);
                    uHuman* t48 = mpHuman;
                    t48->setMotionSpeed(0u, t47);
                }
            }
        } else {
            uHuman* t48 = mpHuman;
            t48->setMotionSpeed(0u, t26);
        }
    }
}

void cJob01AttackL::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    this->cHumanActBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cJob01AttackL::final() {
    this->cHumanActBase::final();
}

MtObject* cJob01AttackDelayCombo::MyDTI::newInstance() const {
    return new (16u) cJob01AttackDelayCombo;
}

void cJob01AttackDelayCombo::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, mpParam->getUParam0(), false, 0u, 5.0f, 1.0f, 1.0f);
}

void cJob01AttackDelayCombo::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    this->cHumanActBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cJob01AttackDelayCombo::final() {
    this->cHumanActBase::final();
}

MtObject* cJob01ClimeEnemyAttackLoop::MyDTI::newInstance() const {
    return new (16u) cJob01ClimeEnemyAttackLoop;
}

void cJob01ClimeEnemyAttackLoop::init() {
    cHumanActEnemyClimbBase::init();
    mMotSpeed = 1.0f;
    s32 level;
    s32 param;
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0002, level, param, 0)) {
        mMotSpeed = static_cast<f32>(param) / 100.0f;
    }
    mpHuman->setDDOMotion(nHuman::MOT_JOB01_CLIMB_ENEMY_ATTACK_START, true, 0, -1.0f, 0.0f, mMotSpeed);
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
    mRno = 0;
    mIsLoop = false;
    nDDOUtility::requestOnTutorialFlg(45);
    if (mpHuman->isMyPlayer()) {
        nDDOUtility::requestOnTutorialFlg(57);
    }
    mCount = 0;
}

void cJob01ClimeEnemyAttackLoop::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus |= 0x2020ul;
    if (checkEscape()) {
        return;
    }
    debugDispTargetPos(*mpHuman);
    updateClimbInterpolatePos(*mpHuman);
    uHuman::cEnemyClimbInfo* climbInfo = mpHuman->getEnemyClimbInfo();
    followCapsule(climbInfo, mpHuman);
    if (!findClimbCapsuleError()) {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->requestAction(nHuman::ACT_FALL);
        }
        return;
    }
    s32 ab_lv;
    s32 ab_param;
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0307, ab_lv, ab_param, 0u)) {
        f32 ab_value = static_cast<f32>(ab_param) / 100.0f;
        mpHuman->getStaminaCtrl().setExtDecreaseRate(ab_value * mpHuman->getStaminaCtrl().getExtDecreaseRate());
    }
    switch (mRno) {
        case 0:
            if (isActionMotionEnd(MOT_BASE)) {
                mpHuman->setDDOMotion(nHuman::MOT_JOB01_CLIMB_ENEMY_ATTACK_LOOP, true, 0u, -1.0f, 0.0f, mMotSpeed);
                mRno++;
            }
            break;
        case 1:
            {
                f32 frame = mpHuman->getMotion(MOT_BASE)->getFrameMax();
                if (mIsLoop) {
                    frame -= mpHuman->getMotion(MOT_BASE)->getLoopFrame();
                }
                f32 lastFrame = frame - 1.0f;
                f32 checkframe = 0.0f < lastFrame ? lastFrame : 0.0f;
                s32 level;
                s32 param;
                if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0002, level, param, 0u)) {
                    checkframe *= 2.0f - (static_cast<f32>(param) / 100.0f);
                }
                cpInput::unBtnInfo btnInfo;
                btnInfo.raw = 0;
                btnInfo.attack1 = 1;
                if (mpModel->isMaster()) {
                    mpHuman->getInputPtr()->startRendaCheck(checkframe, 1u, btnInfo, mMotSpeed);
                }
                mRno++;
            }
        case 2:
            if (isActionMotionEnd(MOT_BASE)) {
                mIsLoop = true;
                s32 maxCount = static_cast<s32>(mpHuman->getJobAdjustParam(45u) * 2.0f);
                if (mCount > maxCount) {
                    mRno++;
                } else {
                    mRno--;
                }
                mCount++;
            }
            break;
        case 3:
            if (isActionMotionEnd(MOT_BASE)) {
                mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_JOB_01_CLIMB_ENEMY_ATTACK_END);
                endAction();
            }
            break;
    }
}

void cJob01ClimeEnemyAttackLoop::final() {
    this->cHumanActEnemyClimbBase::final();
    if (mpModel->isMaster()) {
        mpHuman->getInputPtr()->endRendaCheck();
    }
    mpHuman->setPivotActive(false);
}

MtObject* cJob01ClimeEnemyAttackEnd::MyDTI::newInstance() const {
    return new (16u) cJob01ClimeEnemyAttackEnd;
}

void cJob01ClimeEnemyAttackEnd::init() {
    this->cHumanActEnemyClimbBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1069u, true, 0u, 5.0f, 0.0f, 1.0f);
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
}

void cJob01ClimeEnemyAttackEnd::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 32ul;
    if (checkEscape()) {
        return;
    }
    debugDispTargetPos(*mpHuman);
    updateClimbInterpolatePos(*mpHuman);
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

void cJob01ClimeEnemyAttackEnd::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cJob01GuardBase::MyDTI::newInstance() const {
    return new (16u) cJob01GuardBase;
}

void cJob01GuardBase::init() {
    this->cHumanActBase::init();
    mCCNo = CCN_00;
    mIsCreateColNode = false;
}

MtObject* cJob01GuardStart::MyDTI::newInstance() const {
    return new (16u) cJob01GuardStart;
}

void cJob01GuardStart::init() {
    this->cHumanActBase::init();
    mCCNo = CCN_00;
    mIsCreateColNode = false;
    mpModel->setDDOMotion(MOT_BASE, 1074u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob01GuardStart::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 129ul;
    this->cHumanActBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob01GuardStart::final() {
    this->cHumanActBase::final();
}

MtObject* cJob01GuardEnd::MyDTI::newInstance() const {
    return new (16u) cJob01GuardEnd;
}

void cJob01GuardEnd::init() {
    this->cHumanActBase::init();
    mCCNo = CCN_00;
    mIsCreateColNode = false;
    mpModel->setDDOMotion(MOT_BASE, 1076u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob01GuardEnd::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanActBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cJob01GuardEnd::final() {
    this->cHumanActBase::final();
}

MtObject* cJob01GuardJump::MyDTI::newInstance() const {
    return new (16u) cJob01GuardJump;
}

void cJob01GuardJump::init() {
    this->cHumanActBase::init();
    mCCNo = CCN_00;
    mIsCreateColNode = false;
    mpHuman->setDDOMotion(MOT_BASE, 1089u, false, 1u, -1.0f, 0.0f, 1.0f);
}

void cJob01GuardJump::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 128ul;
    if (this->cAction::mRno0 == 1) {
        mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    } else {
        if (this->cAction::mRno0 == 0) {
            if (isActionMotionEnd(MOT_BASE)) {
                mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
                mpHuman->setDDOMotion(MOT_BASE, 1080u, false, 1u, -1.0f, 0.0f, 1.0f);
                mJumpParamCtrl.initializeY(mpHuman, 0u, 0u);
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            } else {
                mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
            }
        }
    }
}

void cJob01GuardJump::final() {
    this->cHumanActBase::final();
}

MtObject* cJob01GuardLand::MyDTI::newInstance() const {
    return new (16u) cJob01GuardLand;
}

void cJob01GuardLand::init() {
    this->cHumanActBase::init();
    mCCNo = CCN_00;
    mIsCreateColNode = false;
    uDDOModel* t0 = mpModel;
    float t1 = -1.0f;
    float t2 = 1.0f;
    t0->setDDOMotion(MOT_BASE, 1090u, true, 0u, t1, 0.0f, t2);
    uDDOModel* t3 = mpModel;
    t3->mVelocity = MtVector3::Zero;
    t3->mAcceleration = MtVector3::Zero;
}

void cJob01GuardLand::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 129ul;
    this->cHumanActBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob01GuardLand::final() {
    this->cHumanActBase::final();
}

MtObject* cJob01Guard::MyDTI::newInstance() const {
    return new (16u) cJob01Guard;
}

void cJob01Guard::init() {
    this->cHumanActBase::init();
    mCCNo = CCN_00;
    mIsCreateColNode = false;
    mIsMove = false;
    if (mpHuman->isMaster()) {
        return;
    }
    if (mpHuman->mGuardComponent.mpSlave == nullptr) {
        return;
    }
    f32 setSpeed = mpHuman->getJobAdjustParam(25u);
    mpHuman->getSlavePtr()->mMoveMaxSpeed = 1.5f * setSpeed;
    mpHuman->getSlavePtr()->mMoveMinSpeed = 0.5f * setSpeed;
}

void cJob01Guard::move() {
    mpModel->mObjStatus |= 1;
    mpModel->mObjStatus |= 0x80;
    cHumanActBase::move();
    u32 MotNo = nHuman::MOT_JOB01_GUARD_LOOP;
    cpInput::stMoveInfo& moveInfo = mpHuman->getInputPtr()->mMoveInfo;
    if (mpHuman->isMaster()) {
        if (moveInfo.speed > 0.3f) {
            mIsMove = true;
        } else {
            mIsMove = false;
        }
    } else {
        mIsMove = mpHuman->getSlavePtr()->isMove();
    }
    if (mIsMove) {
        f32 targetAngle;
        if (mpHuman->isMaster()) {
            targetAngle = moveInfo.angle;
        } else {
            MtVector3 targetPos = mpHuman->getContextInterface().getNetPos();
            targetAngle = nDDOMath::getTargetRadianY(targetPos, mpModel->getWorldPos());
        }
        f32 diffAngle = nDDOMath::getRadianDifference(mpModel->getFinalAngleY(), targetAngle);
        f32 front = 0.78539825f;
        f32 back = 2.3561947f;
        if (fabs(diffAngle) <= front) {
            MotNo = nHuman::MOT_JOB01_GUARD_WALK_FRONT;
        } else if (fabs(diffAngle) >= back) {
            MotNo = nHuman::MOT_JOB01_GUARD_WALK_BACK;
        } else if (diffAngle > 0.0f) {
            MotNo = nHuman::MOT_JOB01_GUARD_WALK_RIGHT;
        } else {
            MotNo = nHuman::MOT_JOB01_GUARD_WALK_LEFT;
        }
        if (mpHuman->isMaster()) {
            f32 speed = mpHuman->getJobAdjustParam(25);
            mpModel->mVelocity = nDDOMath::calcVelocityXZ(speed, targetAngle);
        }
    } else {
        if (mpHuman->isMaster()) {
            mpModel->mVelocity = MtVector3::Zero;
        }
    }
    if (MotNo != mpModel->getMotionNo(MOT_BASE)) {
        mpModel->setDDOMotion(MotNo, false, 1, -1.0f, 0.0f, 1.0f);
    }
}

void cJob01Guard::final() {
    this->cHumanActBase::final();
}

MtObject* cJob01GuardAirStart::MyDTI::newInstance() const {
    return new (16u) cJob01GuardAirStart;
}

void cJob01GuardAirStart::init() {
    this->cHumanActBase::init();
    mCCNo = CCN_00;
    mIsCreateColNode = false;
    mJumpParamCtrl.initializeG(mpHuman, 0u, 0u);
}

void cJob01GuardAirStart::move() {
    mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
    mpModel->mObjStatus = mpModel->mObjStatus | 128ul;
    this->cHumanActBase::move();
    if (this->cAction::mRno0 != 1) {
        if (this->cAction::mRno0 == 0) {
            mpHuman->setDDOMotion(MOT_BASE, 1079u, false, 1u, -1.0f, 0.0f, 1.0f);
            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            if (isActionMotionEnd(MOT_BASE)) {
                mpHuman->setDDOMotion(MOT_BASE, 1080u, false, 1u, -1.0f, 0.0f, 1.0f);
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
        }
    } else {
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->setDDOMotion(MOT_BASE, 1080u, false, 1u, -1.0f, 0.0f, 1.0f);
            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
        }
    }
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cJob01GuardAirStart::final() {
    this->cHumanActBase::final();
}

MtObject* cJob01GuardAirEnd::MyDTI::newInstance() const {
    return new (16u) cJob01GuardAirEnd;
}

void cJob01GuardAirEnd::init() {
    this->cHumanActBase::init();
    mCCNo = CCN_00;
    mIsCreateColNode = false;
}

void cJob01GuardAirEnd::move() {
    mpHuman->mObjStatus |= 2;
    cHumanActBase::move();
    mpHuman->onLandActJudge();
    switch (mRno0) {
    case 0:
        mpHuman->setDDOMotion(nHuman::MOT_JOB01_GUARD_AIR_END, false, 1, -1.0f, 0.0f, 1.0f);
        mRno0++;
    case 1:
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->getActionRequestPtr()->reqFallAction();
        }
        break;
    }
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cJob01GuardAirEnd::final() {
    this->cHumanActBase::final();
}

MtObject* cJob01GuardReaction::MyDTI::newInstance() const {
    return new (16u) cJob01GuardReaction;
}

void cJob01GuardReaction::init() {
    this->cHumanActBase::init();
    mCCNo = CCN_00;
    mIsCreateColNode = false;
    mpModel->setDDOMotion(MOT_BASE, 1077u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob01GuardReaction::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 129ul;
    this->cHumanActBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob01GuardReaction::final() {
    this->cHumanActBase::final();
}

MtObject* cJob01GuardAirReaction::MyDTI::newInstance() const {
    return new (16u) cJob01GuardAirReaction;
}

void cJob01GuardAirReaction::init() {
    this->cHumanActBase::init();
    mCCNo = CCN_00;
    mIsCreateColNode = false;
    mpHuman->setDDOMotion(MOT_BASE, 1082u, false, 1u, -1.0f, 0.0f, 1.0f);
    mJumpParamCtrl.initialize(mpHuman, 1u, 1u, true);
}

void cJob01GuardAirReaction::move() {
    mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
    mpModel->mObjStatus = mpModel->mObjStatus | 128ul;
    this->cHumanActBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        mpHuman->setDDOMotion(MOT_BASE, 1080u, false, 1u, -1.0f, 0.0f, 1.0f);
    }
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cJob01GuardAirReaction::final() {
    this->cHumanActBase::final();
}

MtObject* cJob01GuardCounter::MyDTI::newInstance() const {
    return new (16u) cJob01GuardCounter;
}

void cJob01GuardCounter::init() {
    this->cHumanActBase::init();
    mCCNo = CCN_00;
    mIsCreateColNode = false;
    mpModel->setDDOMotion(MOT_BASE, 1094u, true, 0u, -1.0f, 0.0f, 1.0f);
    sSound* t0 = sSound::getInstance();
    rSoundRequest* t1 = mpHuman->mpMotionSe->getRequest(3u);
    static_cast<sSoundExt*>(t0)->requestSeEx(t1, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
    if (mpHuman->getContextPlayerInfo() != nullptr) {
        s32 level;
        s32 param;
        if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0005, level, param, 0u)) {
            switch (static_cast<unsigned int>(level - 1)) {
                case 0:
                {
                    mCCNo = CCN_01;
                    break;
                }
                case 1:
                {
                    mCCNo = CCN_02;
                    break;
                }
                case 2:
                {
                    mCCNo = CCN_03;
                    break;
                }
                case 3:
                {
                    mCCNo = CCN_04;
                    break;
                }
                case 4:
                {
                    mCCNo = CCN_05;
                    break;
                }
                case 5:
                {
                    mCCNo = CCN_06;
                    break;
                }
                default:
                {
                    break;
                }
            }
        } else {
            mCCNo = CCN_00;
        }
    } else {
        mCCNo = CCN_00;
    }
}

void cJob01GuardCounter::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    this->cHumanActBase::move();
    if (nHumanActUtility::cheakSequence(*mpHuman, 18u, 1u, MOT_BASE)) {
        if (!mIsCreateColNode) {
            mpHuman->getObjCollisionPtr()->createNodeFromIndex(1u, static_cast<s32>(mCCNo), false, 0xFFFFFFFFu);
            mIsCreateColNode = true;
            uHuman* t0 = mpHuman;
            f32 t1 = t0->mMotion[0].mFrame;
            if (t1 >= t0->getJobAdjustParam(51u)) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 4624) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 4624)) & 254;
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
                    f32 t7 = mpHuman->getJobAdjustParam(50u);
                    if ((t7 * t7) > ((0.0f + ((t3 - t5) * (t3 - t5))) + ((t4 - t6) * (t4 - t6)))) {
                        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 4624) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 4624)) | 1;
                    }
                    if (isActionMotionEnd(MOT_BASE)) {
                        endActionNoSend();
                    }
                } else {
                    if (isActionMotionEnd(MOT_BASE)) {
                        endActionNoSend();
                    }
                }
            }
        } else {
            uHuman* t0 = mpHuman;
            f32 t1 = t0->mMotion[0].mFrame;
            if (t1 >= t0->getJobAdjustParam(51u)) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 4624) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 4624)) & 254;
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
                    f32 t7 = mpHuman->getJobAdjustParam(50u);
                    if ((t7 * t7) > ((0.0f + ((t3 - t5) * (t3 - t5))) + ((t4 - t6) * (t4 - t6)))) {
                        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 4624) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 4624)) | 1;
                    }
                    if (isActionMotionEnd(MOT_BASE)) {
                        endActionNoSend();
                    }
                } else {
                    if (isActionMotionEnd(MOT_BASE)) {
                        endActionNoSend();
                    }
                }
            }
        }
    } else {
        mpHuman->getObjCollisionPtr()->killNode(1u, static_cast<u32>(mCCNo));
        mIsCreateColNode = false;
        uHuman* t0 = mpHuman;
        f32 t1 = t0->mMotion[0].mFrame;
        if (t1 >= t0->getJobAdjustParam(51u)) {
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 4624) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 4624)) & 254;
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
                f32 t7 = mpHuman->getJobAdjustParam(50u);
                if ((t7 * t7) > ((0.0f + ((t3 - t5) * (t3 - t5))) + ((t4 - t6) * (t4 - t6)))) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 4624) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 4624)) | 1;
                }
                if (isActionMotionEnd(MOT_BASE)) {
                    endActionNoSend();
                }
            } else {
                if (isActionMotionEnd(MOT_BASE)) {
                    endActionNoSend();
                }
            }
        }
    }
}

void cJob01GuardCounter::final() {
    mpHuman->getObjCollisionPtr()->killNode(1u, static_cast<u32>(mCCNo));
    this->cHumanActBase::final();
}

MtObject* cJob01GuardCounterAir::MyDTI::newInstance() const {
    return new (16u) cJob01GuardCounterAir;
}

void cJob01GuardCounterAir::init() {
    this->cHumanActBase::init();
    mCCNo = CCN_00;
    mIsCreateColNode = false;
    sSound* t0 = sSound::getInstance();
    rSoundRequest* t1 = mpHuman->mpMotionSe->getRequest(3u);
    static_cast<sSoundExt*>(t0)->requestSeEx(t1, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
    mpHuman->setDDOMotion(MOT_BASE, 1095u, false, 1u, 3.0f, 0.0f, 1.0f);
    mJumpParamCtrl.initialize(mpHuman, 1u, 2u, true);
    if (mpHuman->getContextPlayerInfo() != nullptr) {
        s32 level;
        s32 param;
        if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0005, level, param, 0u)) {
            switch (static_cast<unsigned int>(level - 1)) {
                case 0:
                {
                    mCCNo = CCN_01;
                    break;
                }
                case 1:
                {
                    mCCNo = CCN_02;
                    break;
                }
                case 2:
                {
                    mCCNo = CCN_03;
                    break;
                }
                case 3:
                {
                    mCCNo = CCN_04;
                    break;
                }
                case 4:
                {
                    mCCNo = CCN_05;
                    break;
                }
                case 5:
                {
                    mCCNo = CCN_06;
                    break;
                }
                default:
                {
                    break;
                }
            }
        } else {
            mCCNo = CCN_00;
        }
    } else {
        mCCNo = CCN_00;
    }
}

void cJob01GuardCounterAir::move() {
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8194ul;
    this->cHumanActBase::move();
    if (nHumanActUtility::cheakSequence(*mpHuman, 18u, 1u, MOT_BASE)) {
        if (!mIsCreateColNode) {
            mpHuman->getObjCollisionPtr()->createNodeFromIndex(1u, static_cast<s32>(mCCNo), false, 0xFFFFFFFFu);
            mIsCreateColNode = true;
        }
    } else {
        mpHuman->getObjCollisionPtr()->killNode(1u, static_cast<u32>(mCCNo));
        mIsCreateColNode = false;
    }
    mpHuman->mIsLandActJudge = true;
    if (isActionMotionEnd(MOT_BASE)) {
        mpHuman->setDDOMotion(MOT_BASE, 1080u, false, 1u, -1.0f, 0.0f, 1.0f);
    }
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cJob01GuardCounterAir::final() {
    mpHuman->getObjCollisionPtr()->killNode(1u, static_cast<u32>(mCCNo));
    this->cHumanActBase::final();
}

MtObject* cJob01Custom01::MyDTI::newInstance() const {
    return new (16u) cJob01Custom01;
}

void cJob01Custom01::init() {
    this->cHumanCustomBase::init();
    setCstmResource(mCustomSkillID);
    if (mSkillLv > 5) {
        f32 motSpeed = mpHuman->getJobAdjustParam(1u);
        mLoopMotion = nHuman::MOT_JOB01_ISSEN_TSUKI_01;
        mEndMotion = nHuman::MOT_JOB01_ISSEN_TSUKI_END_01;
        mpModel->setDDOMotion(MOT_BASE, 1126u, false, 0u, -1.0f, 0.0f, motSpeed);
    } else {
        mLoopMotion = nHuman::MOT_JOB01_ISSEN_TSUKI_00;
        mEndMotion = nHuman::MOT_JOB01_ISSEN_TSUKI_END_00;
        mpModel->setDDOMotion(MOT_BASE, 1124u, false, 0u, -1.0f, 0.0f, 1.0f);
    }
    mLength = 0.0f;
    mIsHoming = false;
    mAtkPhase = ATK_PHASE_NEAR;
}

void cJob01Custom01::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (static_cast<int>(mSkillLv) > 5) {
        f32 MaxLength = mpHuman->getJobAdjustParam(3u);
        if (this->cAction::mRno0 == 0) {
            if (mLength >= MaxLength) {
                if (mAtkPhase != ATK_PHASE_FAR) {
                    if (mAtkPhase == ATK_PHASE_MIDDLE) {
                        requestAction(4098u);
                    } else {
                        if (mAtkPhase == ATK_PHASE_NEAR) {
                            requestAction(4097u);
                        }
                    }
                } else {
                    requestAction(4099u);
                }
                if (mpHuman->isMaster()) {
                    mpHuman->mpRotateCtrl->setFinalQuat(mpHuman->mQuat, -1.0f);
                }
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            } else {
                if (mpHuman->isAttackTestHit(0x1FFFF8Fu)) {
                    if (mAtkPhase != ATK_PHASE_FAR) {
                        if (mAtkPhase == ATK_PHASE_MIDDLE) {
                            requestAction(4098u);
                        } else {
                            if (mAtkPhase == ATK_PHASE_NEAR) {
                                requestAction(4097u);
                            }
                        }
                    } else {
                        requestAction(4099u);
                    }
                    if (mpHuman->isMaster()) {
                        mpHuman->mpRotateCtrl->setFinalQuat(mpHuman->mQuat, -1.0f);
                    }
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                } else {
                    f32 t0 = mLength;
                    if (t0 >= mpHuman->getJobAdjustParam(13u)) {
                        mAtkPhase = ATK_PHASE_FAR;
                        mLength = mLength + (mpModel->mDeltaTime * __builtin_sqrtf(((mpHuman->mMoveVelocity.x * mpHuman->mMoveVelocity.x) + (mpHuman->mMoveVelocity.y * mpHuman->mMoveVelocity.y)) + (mpHuman->mMoveVelocity.z * mpHuman->mMoveVelocity.z)));
                        if (mpHuman->isMaster()) {
                            if (mIsHoming) {
                                f32 t2 = mpHuman->getJobAdjustParam(0u);
                                f32 angle = nHumanActUtility::getAttackAngleY(*mpHuman, -1.0f);
                                mpHuman->mpRotateCtrl->setFinalAngleY(angle, 0.017453294f * t2);
                            } else {
                                if (!mpHuman->mpRotateCtrl->mIsBusy) {
                                    mIsHoming = true;
                                }
                            }
                        }
                    } else {
                        f32 t1 = mLength;
                        if (t1 >= mpHuman->getJobAdjustParam(12u)) {
                            mAtkPhase = ATK_PHASE_MIDDLE;
                        }
                        mLength = mLength + (mpModel->mDeltaTime * __builtin_sqrtf(((mpHuman->mMoveVelocity.x * mpHuman->mMoveVelocity.x) + (mpHuman->mMoveVelocity.y * mpHuman->mMoveVelocity.y)) + (mpHuman->mMoveVelocity.z * mpHuman->mMoveVelocity.z)));
                        if (mpHuman->isMaster()) {
                            if (mIsHoming) {
                                f32 t2 = mpHuman->getJobAdjustParam(0u);
                                f32 angle = nHumanActUtility::getAttackAngleY(*mpHuman, -1.0f);
                                mpHuman->mpRotateCtrl->setFinalAngleY(angle, 0.017453294f * t2);
                            } else {
                                if (!mpHuman->mpRotateCtrl->mIsBusy) {
                                    mIsHoming = true;
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        f32 MaxLength = mpHuman->getJobAdjustParam(2u);
        if (this->cAction::mRno0 == 0) {
            if (mLength >= MaxLength) {
                if (mAtkPhase != ATK_PHASE_FAR) {
                    if (mAtkPhase == ATK_PHASE_MIDDLE) {
                        requestAction(4098u);
                    } else {
                        if (mAtkPhase == ATK_PHASE_NEAR) {
                            requestAction(4097u);
                        }
                    }
                } else {
                    requestAction(4099u);
                }
                if (mpHuman->isMaster()) {
                    mpHuman->mpRotateCtrl->setFinalQuat(mpHuman->mQuat, -1.0f);
                }
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            } else {
                if (mpHuman->isAttackTestHit(0x1FFFF8Fu)) {
                    if (mAtkPhase != ATK_PHASE_FAR) {
                        if (mAtkPhase == ATK_PHASE_MIDDLE) {
                            requestAction(4098u);
                        } else {
                            if (mAtkPhase == ATK_PHASE_NEAR) {
                                requestAction(4097u);
                            }
                        }
                    } else {
                        requestAction(4099u);
                    }
                    if (mpHuman->isMaster()) {
                        mpHuman->mpRotateCtrl->setFinalQuat(mpHuman->mQuat, -1.0f);
                    }
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                } else {
                    f32 t0 = mLength;
                    if (t0 >= mpHuman->getJobAdjustParam(13u)) {
                        mAtkPhase = ATK_PHASE_FAR;
                        mLength = mLength + (mpModel->mDeltaTime * __builtin_sqrtf(((mpHuman->mMoveVelocity.x * mpHuman->mMoveVelocity.x) + (mpHuman->mMoveVelocity.y * mpHuman->mMoveVelocity.y)) + (mpHuman->mMoveVelocity.z * mpHuman->mMoveVelocity.z)));
                        if (mpHuman->isMaster()) {
                            if (mIsHoming) {
                                f32 t2 = mpHuman->getJobAdjustParam(0u);
                                f32 angle = nHumanActUtility::getAttackAngleY(*mpHuman, -1.0f);
                                mpHuman->mpRotateCtrl->setFinalAngleY(angle, 0.017453294f * t2);
                            } else {
                                if (!mpHuman->mpRotateCtrl->mIsBusy) {
                                    mIsHoming = true;
                                }
                            }
                        }
                    } else {
                        f32 t1 = mLength;
                        if (t1 >= mpHuman->getJobAdjustParam(12u)) {
                            mAtkPhase = ATK_PHASE_MIDDLE;
                        }
                        mLength = mLength + (mpModel->mDeltaTime * __builtin_sqrtf(((mpHuman->mMoveVelocity.x * mpHuman->mMoveVelocity.x) + (mpHuman->mMoveVelocity.y * mpHuman->mMoveVelocity.y)) + (mpHuman->mMoveVelocity.z * mpHuman->mMoveVelocity.z)));
                        if (mpHuman->isMaster()) {
                            if (mIsHoming) {
                                f32 t2 = mpHuman->getJobAdjustParam(0u);
                                f32 angle = nHumanActUtility::getAttackAngleY(*mpHuman, -1.0f);
                                mpHuman->mpRotateCtrl->setFinalAngleY(angle, 0.017453294f * t2);
                            } else {
                                if (!mpHuman->mpRotateCtrl->mIsBusy) {
                                    mIsHoming = true;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void cJob01Custom01::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob01Custom01Finish::MyDTI::newInstance() const {
    return new (16u) cJob01Custom01Finish;
}

void cJob01Custom01Finish::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4096u);
    setCstmResource(mCustomSkillID);
    if (mSkillLv <= 5) {
        mpModel->setDDOMotion(MOT_BASE, 1125u, true, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        mpModel->setDDOMotion(MOT_BASE, 1127u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    mIsColActive = false;
    this->cAction::mRno = 0;
}

void cJob01Custom01Finish::move() {
    cHumanCustomBase::move();
    mpModel->mObjStatus |= 1;
    mpHuman->mObjStatus |= 0x2000;
    switch (mRno) {
    case 0:
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) <= 0) {
            break;
        }
        if (!mIsColActive) {
            mpHuman->getObjCollisionPtr()->createNodeFromIndex(nHuman::COL_BANK_CUSTOM, mpParam->getUParam0(), false, 0xffffffffu);
            mpHuman->getObjCollisionPtr()->createNodeFromIndex(nHuman::COL_BANK_CUSTOM, mpParam->getUParam0() + 1, false, 0xffffffffu);
            mIsColActive = true;
            mRno++;
        }
    case 1:
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) >= 2 && mIsColActive) {
            mpHuman->getObjCollisionPtr()->killNode(nHuman::COL_BANK_CUSTOM, mpParam->getUParam0());
            mpHuman->getObjCollisionPtr()->killNode(nHuman::COL_BANK_CUSTOM, mpParam->getUParam0() + 1);
            mIsColActive = false;
        }
        break;
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

void cJob01Custom01Finish::final() {
    this->cHumanActBase::final();
    if (mIsColActive) {
        mpHuman->getObjCollisionPtr()->killNode(2u, mpParam->getUParam0());
        mpHuman->getObjCollisionPtr()->killNode(2u, mpParam->getUParam0() + 1u);
        mIsColActive = false;
    }
    resetCstmResource();
}

MtObject* cJob01Custom02::MyDTI::newInstance() const {
    return new (16u) cJob01Custom02;
}

void cJob01Custom02::init() {
    this->cHumanCustomBase::init();
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    mMotSpeed = 1.0f;
    mpHuman->setDDOMotion(MOT_BASE, 1194u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_JOB, 4u, static_cast<u32>(mSkillLv), false);
}

void cJob01Custom02::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob01Custom02::final() {
    this->cHumanActBase::final();
    if (mpModel->isMaster()) {
        mpHuman->getInputPtr()->endRendaCheck();
    }
    resetCstmResource();
}

MtObject* cJob01Custom02_01::MyDTI::newInstance() const {
    return new (16u) cJob01Custom02_01;
}

void cJob01Custom02_01::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4100u);
    setCstmResource(mCustomSkillID);
    mMotSpeed = 1.0f;
    mpHuman->setDDOMotion(MOT_BASE, 1194u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob01Custom02_01::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob01Custom02_01::final() {
    this->cHumanActBase::final();
    if (mpModel->isMaster()) {
        mpHuman->getInputPtr()->endRendaCheck();
    }
    resetCstmResource();
    this->cAction::mRno0 = 0;
}

MtObject* cJob01Custom02_02::MyDTI::newInstance() const {
    return new (16u) cJob01Custom02_02;
}

void cJob01Custom02_02::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4100u);
    setCstmResource(mCustomSkillID);
    mMotSpeed = 1.0f;
    if (mSkillLv <= 5) {
        mpHuman->setDDOMotion(MOT_BASE, 1196u, true, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        mpHuman->setDDOMotion(MOT_BASE, 1197u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void cJob01Custom02_02::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob01Custom02_02::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob01Custom02_03::MyDTI::newInstance() const {
    return new (16u) cJob01Custom02_03;
}

void cJob01Custom02_03::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4100u);
    setCstmResource(mCustomSkillID);
    mMotSpeed = 1.0f;
    mpHuman->setDDOMotion(MOT_BASE, 1195u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob01Custom02_03::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob01Custom02_03::final() {
    this->cHumanActBase::final();
    if (mpModel->isMaster()) {
        mpHuman->getInputPtr()->endRendaCheck();
    }
    resetCstmResource();
}

MtObject* cJob01Custom02_04::MyDTI::newInstance() const {
    return new (16u) cJob01Custom02_04;
}

void cJob01Custom02_04::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4100u);
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    mMotSpeed = 1.0f;
    mpHuman->setDDOMotion(MOT_BASE, 1196u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob01Custom02_04::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob01Custom02_04::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob01Custom03::MyDTI::newInstance() const {
    return new (16u) cJob01Custom03;
}

void cJob01Custom03::init() {
    this->cHumanCustomBase::init();
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    if (static_cast<int>(mSkillLv) > 5) {
        f32 motSpeed = mpHuman->getJobAdjustParam(22u);
        f32 t0 = mpHuman->getJobAdjustParam(24u);
        mpHuman->setDDOMotion(MOT_BASE, 1138u, true, 0u, -1.0f, 0.0f, motSpeed);
        mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_JOB, 8u, static_cast<u32>(mSkillLv), false);
        mpHuman->mActionLoopNum = (static_cast<unsigned int>(static_cast<long>(0.1f + t0)) == 0) ? static_cast<unsigned int>(static_cast<long>(0.1f + t0)) : static_cast<unsigned int>(static_cast<long>(0.1f + t0) + 0xFFFFFFFFl);
    } else {
        f32 t1 = mpHuman->getJobAdjustParam(23u);
        mpHuman->setDDOMotion(MOT_BASE, 1137u, true, 0u, -1.0f, 0.0f, 1.0f);
        mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_JOB, 8u, static_cast<u32>(mSkillLv), false);
        mpHuman->mActionLoopNum = (static_cast<unsigned int>(static_cast<long>(0.1f + t1)) == 0) ? static_cast<unsigned int>(static_cast<long>(0.1f + t1)) : static_cast<unsigned int>(static_cast<long>(0.1f + t1) + 0xFFFFFFFFl);
    }
}

void cJob01Custom03::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob01Custom03::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob01Custom03_Loop::MyDTI::newInstance() const {
    return new (16u) cJob01Custom03_Loop;
}

void cJob01Custom03_Loop::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4105u);
    setCstmResource(mCustomSkillID);
    mpHuman->mActionLoopNum = mpHuman->mActionLoopNum - 1u;
    if (mSkillLv > 5) {
        f32 motSpeed = mpHuman->getJobAdjustParam(22u);
        mpHuman->setDDOMotion(MOT_BASE, 1138u, true, 0u, -1.0f, 0.0f, motSpeed);
    } else {
        mpHuman->setDDOMotion(MOT_BASE, 1137u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void cJob01Custom03_Loop::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob01Custom03_Loop::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob01Custom04::MyDTI::newInstance() const {
    return new (16u) cJob01Custom04;
}

void cJob01Custom04::init() {
    this->cHumanCustomBase::init();
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    if (mSkillLv > 5) {
        f32 motSpeed = mpHuman->getJobAdjustParam(17u);
        mpHuman->setDDOMotion(MOT_BASE, 1135u, true, 0u, -1.0f, 0.0f, motSpeed);
    } else {
        mpHuman->setDDOMotion(MOT_BASE, 1134u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void cJob01Custom04::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob01Custom04::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob01Custom05::MyDTI::newInstance() const {
    return new (16u) cJob01Custom05;
}

void cJob01Custom05::init() {
    cHumanCustomBase::init();
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    mLoopMax = 3;
    mLoopCnt = 0;
    mMotSpeed = 1.0f;
    mMotionNo = 1199;
    if (mSkillLv > 5) {
        mMotSpeed = mpHuman->getJobAdjustParam(19);
        mLoopMax = static_cast<u32>(mpHuman->getJobAdjustParam(21) + 0.01);
    } else {
        mMotSpeed = mpHuman->getJobAdjustParam(18);
        mLoopMax = static_cast<u32>(mpHuman->getJobAdjustParam(20) + 0.01f);
    }
    mpHuman->setDDOMotion(MOT_BASE, mMotionNo, true, 0, -1.0f, 0.0f, mMotSpeed);
    mBtnInfo = getSpecifiedCustomBtnInfo(mCustomSkillID);
    mStartFrame = nHumanActUtility::getSequenceCountFrame(*mpHuman, 1, 16, MOT_BASE, 1);
    mSecondFrame = nHumanActUtility::getSequenceCountFrame(*mpHuman, 2, 16, MOT_BASE, 1);
    mCheckFrame = mSecondFrame - mStartFrame;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1, 16);
    setEndAction(8207);
    mIsRendaSuccess = false;
    mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_JOB, 10, mSkillLv, false);
}

void cJob01Custom05::move() {
    cHumanCustomBase::move();
    mpModel->mObjStatus |= 1;
    mpHuman->mObjStatus |= 0x2000;
    switch (mRno0) {
    case 0:
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            if (mpModel->isMaster()) {
                mpHuman->getInputPtr()->startRendaCheck(mCheckFrame, 1, mBtnInfo, mMotSpeed);
                mIsRendaSuccess = false;
            }
            ++mRno0;
        }
        break;
    case 1:
        if (mpHuman->isMaster() && !mIsRendaSuccess) {
            mIsRendaSuccess = mpHuman->getInputPtr()->isRendaSuccess();
        }
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) >= 2) {
            ++mLoopCnt;
            if (mLoopCnt < mLoopMax) {
                if (!mpHuman->isMaster() || mIsRendaSuccess) {
                    mRno0 = 0;
                    mpHuman->setDDOMotion(mMotionNo, true, 0, -1.0f, mStartFrame, mMotSpeed);
                }
            } else {
                ++mRno0;
            }
        }
        if (isActionMotionEnd(MOT_BASE)) {
            ++mRno0;
        }
        break;
    case 2:
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
        break;
    }
}

void cJob01Custom05::final() {
    this->cHumanActBase::final();
    if (mpModel->isMaster()) {
        mpHuman->getInputPtr()->endRendaCheck();
    }
    resetCstmResource();
}

MtObject* cJob01Custom05_End::MyDTI::newInstance() const {
    return new (16u) cJob01Custom05_End;
}

void cJob01Custom05_End::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4108u);
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
}

void cJob01Custom05_End::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob01Custom05_End::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob01Custom06::MyDTI::newInstance() const {
    return new (16u) cJob01Custom06;
}

void cJob01Custom06::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4110u);
    setCstmResource(mCustomSkillID);
    nHuman::HM_SKILL_LV t0 = mSkillLv;
    if (static_cast<int>(t0) > 5) {
        mpHuman->setDDOMotion(MOT_BASE, 1141u, true, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        mpHuman->setDDOMotion(MOT_BASE, 1140u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
    mIsShrink = false;
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
    if (pActParam != nullptr) {
        const u32 t1 = pActParam->mParam0;
        mIsShrink = t1 != 0;
        if (t1 != 0) {
            f32 invincibleTime = mpHuman->getJobAdjustParam(static_cast<u32>(static_cast<unsigned long>(static_cast<int>(t0) > 5) | 46));
            nHumanActUtility::setInvincibleTime(*mpHuman, invincibleTime, true);
            uHuman* t2 = mpHuman;
            if (t2->isMaster()) {
                if (t2->uDDOModel::mIsPlayer) {
                    mpHuman->requestOutline(12u);
                }
            }
        }
    } else {
        if (mIsShrink) {
            f32 invincibleTime = mpHuman->getJobAdjustParam(static_cast<u32>(static_cast<unsigned long>(static_cast<int>(t0) > 5) | 46));
            nHumanActUtility::setInvincibleTime(*mpHuman, invincibleTime, true);
            uHuman* t2 = mpHuman;
            if (t2->isMaster()) {
                if (t2->uDDOModel::mIsPlayer) {
                    mpHuman->requestOutline(12u);
                }
            }
        }
    }
}

void cJob01Custom06::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (mIsShrink) {
        if (mSkillLv <= 5) {
            f32 stamina_rate = mpHuman->getJobAdjustParam(48u);
            mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate + stamina_rate;
            if (isActionMotionEnd(MOT_BASE)) {
                endActionNoSend();
            }
        } else {
            f32 stamina_rate = mpHuman->getJobAdjustParam(49u);
            mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate + stamina_rate;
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

void cJob01Custom06::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob01Custom07::MyDTI::newInstance() const {
    return new (16u) cJob01Custom07;
}

void cJob01Custom07::init() {
    this->cHumanCustomDodgeBeforeBase::init();
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    bool t0 = isCustomSKillBuildUp();
    mIsAVoid = false;
    mpHuman->setDDOMotion(MOT_BASE, !t0 ? 1144u : 1159u, false, 0u, -1.0f, 0.0f, 1.0f);
    f32 t1 = mpHuman->getJobAdjustParam(35u);
    nHumanActUtility::setInvincibleTime(*mpHuman, t1, true);
}

void cJob01Custom07::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 0x40002000ul;
    if (mpHuman->getStateActionPtr()->mpCurrentState != nullptr) {
        const MtDTI& t0 = mpHuman->getStateActionPtr()->mpCurrentState->getDTI();
        MT_CTSTR v0_1 = cStateActDodgeAction::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                if (static_cast<cStateActDodgeAction*>(mpHuman->getStateActionPtr()->mpCurrentState)->isDodgeSuccess()) {
                    actionWorkFlag_On();
                    if (!mIsAVoid) {
                        rSoundRequest* t1 = mpHuman->getCstmMotionSe(mCustomSkillID);
                        if (t1 != nullptr) {
                            if (isCustomSKillBuildUp()) {
                                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t1, 111u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
                            } else {
                                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t1, 101u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
                            }
                        }
                        mIsAVoid = true;
                    }
                }
                break;
            }
        }
    }
    if (mpHuman->isMaster()) {
        if (isActionMotionEnd(MOT_BASE)) {
            if (!mIsAVoid) {
                mpHuman->getActionRequestPtr()->mEndAction = 4113;
            } else {
                mpHuman->getActionRequestPtr()->mEndAction = 4114;
            }
            endAction();
        }
    }
}

void cJob01Custom07::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob01Custom07_Attack::MyDTI::newInstance() const {
    return new (16u) cJob01Custom07_Attack;
}

void cJob01Custom07_Attack::init() {
    cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB01_CUSTOM07;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    bool isBuildUp = isCustomSKillBuildUp();
    mIsAvoid = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            mIsAvoid = pActParam->getParam0() != 0;
        }
    }
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    s32 motionNo;
    if (isBuildUp) {
        if (mIsAvoid) {
            f32 invincibleTime = mpHuman->getJobAdjustParam(39);
            nHumanActUtility::setInvincibleTime(*mpHuman, invincibleTime, true);
            motionNo = nHuman::MOT_JOB01_SORASHI_KIRI_02_LV2;
        } else {
            f32 invincibleTime = mpHuman->getJobAdjustParam(37);
            nHumanActUtility::setInvincibleTime(*mpHuman, invincibleTime, true);
            motionNo = nHuman::MOT_JOB01_SORASHI_KIRI_01_LV2;
        }
    } else {
        if (mIsAvoid) {
            f32 invincibleTime = mpHuman->getJobAdjustParam(38);
            nHumanActUtility::setInvincibleTime(*mpHuman, invincibleTime, true);
            motionNo = nHuman::MOT_JOB01_SORASHI_KIRI_02;
        } else {
            f32 invincibleTime = mpHuman->getJobAdjustParam(36);
            nHumanActUtility::setInvincibleTime(*mpHuman, invincibleTime, true);
            motionNo = nHuman::MOT_JOB01_SORASHI_KIRI_01;
        }
    }
    mpHuman->setDDOMotion(motionNo, false, 0, -1.0f, 0.0f, 1.0f);
}

void cJob01Custom07_Attack::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 0x40002000ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    if (mIsAvoid) {
        if (mpHuman->isMaster()) {
            setEndAction(4115u);
        }
    }
    endAction();
}

void cJob01Custom07_Attack::final() {
    this->cHumanCustomDodgeAfterBase::final();
    resetCstmResource();
}

MtObject* cJob01Custom07_Attack_2::MyDTI::newInstance() const {
    return new (16u) cJob01Custom07_Attack_2;
}

void cJob01Custom07_Attack_2::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4112u);
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    bool t0 = isCustomSKillBuildUp();
    mpHuman->setDDOMotion(MOT_BASE, !t0 ? 1147u : 1162u, false, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob01Custom07_Attack_2::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 0x40002000ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob01Custom07_Attack_2::final() {
    this->cHumanCustomDodgeAfterBase::final();
    resetCstmResource();
}

MtObject* cJob01Custom08::MyDTI::newInstance() const {
    return new (16u) cJob01Custom08;
}

void cJob01Custom08::init() {
    this->cHumanCustomBase::init();
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    mpHuman->setDDOMotion(MOT_BASE, 1129u, true, 0u, -1.0f, 0.0f, 1.2f);
    setEndAction(4117u);
}

void cJob01Custom08::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob01Custom08::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob01Custom08_AirBase::MyDTI::newInstance() const {
    return nullptr;
}

void cJob01Custom08_AirBase::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob01Custom08_AirStartLand::MyDTI::newInstance() const {
    return new (16u) cJob01Custom08_AirStartLand;
}

void cJob01Custom08_AirStartLand::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4116u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1130u, true, 0u, -1.0f, 0.0f, 1.2f);
    setLandAction(4119u);
    mJpBank = 1;
    mJpIndexXZ = 3;
    mJpIndexY = 4;
    mJumpParamCtrl.initialize(mpHuman, 1u, 3u, false);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob01Custom08_AirStartLand::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    if (this->cAction::mRno != 0) {
        return;
    }
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
        mJumpParamCtrl.initializeY(mpHuman, mJpBank, mJpIndexY);
        this->cAction::mRno = this->cAction::mRno + 1u;
    }
}

MtObject* cJob01Custom08_AirStartAir::MyDTI::newInstance() const {
    return new (16u) cJob01Custom08_AirStartAir;
}

void cJob01Custom08_AirStartAir::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4116u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1130u, true, 0u, -1.0f, 0.0f, 1.2f);
    setLandAction(4119u);
    mJpBank = 1;
    mJpIndexXZ = 5;
    mJpIndexY = 6;
    mJumpParamCtrl.addInitialize(mpHuman, 1u, 5u, false);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob01Custom08_AirStartAir::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    if (this->cAction::mRno != 0) {
        return;
    }
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
        mJumpParamCtrl.initializeY(mpHuman, mJpBank, mJpIndexY);
        this->cAction::mRno = this->cAction::mRno + 1u;
    }
}

MtObject* cJob01Custom08_End::MyDTI::newInstance() const {
    return new (16u) cJob01Custom08_End;
}

void cJob01Custom08_End::init() {
    this->cHumanCustomBase::init();
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    getCustomSkillIDAndLevelFromActNo(4116u);
    setCstmResource(mCustomSkillID);
    if (mSkillLv <= 5) {
        mpHuman->setDDOMotion(MOT_BASE, 1131u, true, 0u, -1.0f, 0.0f, 1.2f);
    } else {
        mpHuman->setDDOMotion(MOT_BASE, 1132u, true, 0u, -1.0f, 0.0f, 1.2f);
    }
}

void cJob01Custom08_End::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob01Custom08_End::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob01Custom09::MyDTI::newInstance() const {
    return new (16u) cJob01Custom09;
}

void cJob01Custom09::init() {
    cHumanCustomBase::init();
    
    u32 ActNo = 4120;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    
    mRno = 0;
    mSpeed = 0.0f;
    
    f32 motSpeed;
    u32 motionNo = 0x4b4;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            motionNo = pActParam->getParam0();
        }
    }
    
    if (static_cast<s32>(mSkillLv) >= static_cast<s32>(nHuman::HM_SKILL_LV_06)) {
        motSpeed = mpHuman->getJobAdjustParam(0x21);
        switch (motionNo) {
        case 0x4b4:
            mSpeed = mpHuman->getJobAdjustParam(0x1e);
            motionNo = 0x4be;
            break;
        case 0x4b5:
            mSpeed = mpHuman->getJobAdjustParam(0x1e);
            motionNo = 0x4bf;
            break;
        case 0x4b6:
            mSpeed = mpHuman->getJobAdjustParam(0x1f);
            motionNo = 0x4b6;
            break;
        case 0x4b7:
            mSpeed = mpHuman->getJobAdjustParam(0x1f);
            motionNo = 0x4b7;
            break;
        }
    } else {
        motSpeed = mpHuman->getJobAdjustParam(0x20);
        switch (motionNo) {
        case 0x4b4:
            mSpeed = mpHuman->getJobAdjustParam(0x1c);
            motionNo = 0x4b4;
            break;
        case 0x4b5:
            mSpeed = mpHuman->getJobAdjustParam(0x1c);
            motionNo = 0x4b5;
            break;
        case 0x4b6:
            mSpeed = mpHuman->getJobAdjustParam(0x1d);
            motionNo = 0x4b6;
            break;
        case 0x4b7:
            mSpeed = mpHuman->getJobAdjustParam(0x1d);
            motionNo = 0x4b7;
            break;
        }
    }
    
    mpHuman->setDDOMotion(motionNo, true, 0, -1.0f, 0.0f, motSpeed);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1, 0x10);
}

void cJob01Custom09::move() {
    cHumanCustomBase::move();
    mpHuman->mObjStatus |= 1;
    mpHuman->mObjStatus |= 0x2000;
    switch (mRno) {
    case 0:
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) <= 0) {
            break;
        }
        {
            uModel::Motion* pMot = mpHuman->getMotion(MOT_BASE);
            u32 attr = pMot->getAttr();
            attr |= 1;
            pMot->setAttr(attr);
        }
        setupMoveVector(*mpHuman, mpHuman->getMotionNo(MOT_BASE));
        mpHuman->mVelocity = mMoveVector * mSpeed;
        mRno++;
    case 1:
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) >= 2) {
            uModel::Motion* pMot = mpHuman->getMotion(MOT_BASE);
            u32 attr = pMot->getAttr();
            attr &= ~1;
            pMot->setAttr(attr);
            mpHuman->mVelocity = MtVector3::Zero;
            mRno++;
        }
        break;
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

void cJob01Custom09::setupMoveVector(uHuman& human, u32 motNo) {
    f32 degree = human.getJobAdjustParam(0x22);
    MtQuaternion Quat = human.getFinalQuat();
    MtMatrix mat;
    mat.setRotateQuaternion(Quat);
    
    switch (motNo) {
    case 1204:
    case 1214:
        mMoveVector = MtVector3::AxisZ;
        mMoveVector = mMoveVector.transformNormal(mat);
        break;
    case 1205:
    case 1215:
        mMoveVector = -MtVector3::AxisZ;
        mMoveVector = mMoveVector.transformNormal(mat);
        break;
    case 1206:
        mMoveVector = nDDOMath::getVectorFromAngle(-degree * 0.0174532942f);
        mMoveVector = mMoveVector.transformNormal(mat);
        break;
    case 1207:
        mMoveVector = nDDOMath::getVectorFromAngle(degree * 0.0174532942f);
        mMoveVector = mMoveVector.transformNormal(mat);
        break;
    default:
        break;
    }
}

void cJob01Custom09::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob01Custom10::MyDTI::newInstance() const {
    return new (16u) cJob01Custom10;
}

void cJob01Custom10::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4125u);
    setCstmResource(mCustomSkillID);
    this->cAction::mRno = 0;
    if (mSkillLv <= 5) {
        mpHuman->setDDOMotion(MOT_BASE, 1149u, true, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        mpHuman->setDDOMotion(MOT_BASE, 1151u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob01Custom10::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (this->cAction::mRno == 0) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            if (!mpHuman->mIsBeforeAttackHit) {
                requestAction(4126u);
            }
            this->cAction::mRno = this->cAction::mRno + 1u;
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob01Custom10::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob01Custom10Fail::MyDTI::newInstance() const {
    return new (16u) cJob01Custom10Fail;
}

void cJob01Custom10Fail::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4125u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1150u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob01Custom10Fail::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob01Custom10Fail::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob01Custom11::MyDTI::newInstance() const {
    return new (16u) cJob01Custom11;
}

void cJob01Custom11::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4127u);
    nHuman::CUSTOM_SKILL_ENUM t2 = mCustomSkillID;
    setCstmResource(t2);
    uHuman* t3 = mpHuman;
    cpJob01* t4 = t3->mpJob01;
    t4->mIsCaounterWait = true;
    t4->mIsSuccessCounter = false;
    float t5 = -1.0f;
    float t6 = 1.0f;
    t3->setDDOMotion(MOT_BASE, 1209u, true, 0u, t5, 0.0f, t6);
    uHuman* t8 = mpHuman;
    cpSequenceCtrl* t9 = t8->getSequenceCtrlPtr();
    t9->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    uHuman* t11 = mpHuman;
    nHuman::HM_SKILL_LV t12 = mSkillLv;
    if (static_cast<int>(t12) > 5) {
        f32 t13 = t11->getJobAdjustParam(42u);
        mTimer = t13;
        uHuman* t14 = mpHuman;
        f32 t15 = t14->getJobAdjustParam(43u);
        mJustTimer = t15;
        this->cAction::mRno0 = 0;
        uHuman* t16 = mpHuman;
    } else {
        f32 t13 = t11->getJobAdjustParam(41u);
        mTimer = t13;
        uHuman* t14 = mpHuman;
        f32 t15 = t14->getJobAdjustParam(43u);
        mJustTimer = t15;
        this->cAction::mRno0 = 0;
        uHuman* t16 = mpHuman;
    }
    nHumanActUtility::setInvincibleTime(*mpHuman, 0.0f, false);
}

void cJob01Custom11::move() {
    cHumanCustomBase::move();
    mpHuman->mObjStatus |= 1;
    mpHuman->mObjStatus |= 0x2000;
    switch (mRno0) {
    case 0:
        if (mpHuman->mpJob01->isSuccessCounter()) {
            if (mJustTimer > 0.0f) {
                if (mpHuman->isMyPlayer()) {
                    mpHuman->requestOutline(sEffectExt::OUTLINE_CHARGE_CMP);
                }
                requestAction(nHuman::ACT_JOB01_CUSTOM11_JUST_SUCCESS_START);
            } else {
                if (mpHuman->isMyPlayer()) {
                    mpHuman->requestOutline(sEffectExt::OUTLINE_FT_CHARGE_CMP);
                }
                requestAction(nHuman::ACT_JOB01_CUSTOM11_SUCCESS_START);
            }
        } else {
            if (mTimer <= 0.0f) {
                mpHuman->setDDOMotion(nHuman::MOT_JOB01_CUSTOM11_END, true, 0, -1.0f, 0.0f, 1.0f);
                mpHuman->mpJob01->setCounterWait(false);
                mRno0++;
            }
            mTimer -= mpHuman->getDeltaTime();
            mJustTimer -= mpHuman->getDeltaTime();
        }
        break;
    case 1:
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
        break;
    }
    if (!mIsEffEnable) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            nHumanActUtility::reqSetSynchronizeEffect(mpHuman, mpHuman->getCustomEffectEpvIndex(nHuman::CUSTOM_SKILL_ID_11), 1ull << 50, 1, 2, 0, -1, MtVector3::Zero);
            mIsEffEnable = true;
        }
    } else {
        nHumanActUtility::reqOnSyncFlag(mpHuman, 1ull << 50);
    }
}

void cJob01Custom11::final() {
    this->cHumanActBase::final();
    mpHuman->mpJob01->mIsCaounterWait = true;
    mIsEffEnable = false;
    resetCstmResource();
}

MtObject* cJob01Custom11SuccessStart::MyDTI::newInstance() const {
    return new (16u) cJob01Custom11SuccessStart;
}

void cJob01Custom11SuccessStart::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4127u);
    setCstmResource(mCustomSkillID);
    u32 t0 = mpParam->getParam0();
    mIsJust = t0;
    if (mSkillLv > 5) {
        mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>((t0 == 0) ? 1222 : 1225), true, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        mpHuman->setDDOMotion(MOT_BASE, (t0 == 0) ? 1213u : 1219u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void cJob01Custom11SuccessStart::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    u32 t0 = mIsJust;
    s32 t1 = mpHuman->mpKeyCommand->getLeftStickRelativeAngleFB();
    if (t0 != 0) {
        if (t1 == 2) {
            requestAction(4133u);
        } else {
            requestAction(4132u);
        }
    } else {
        if (t1 == 2) {
            requestAction(4131u);
        } else {
            requestAction(4130u);
        }
    }
}

void cJob01Custom11SuccessStart::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob01Custom11Success::MyDTI::newInstance() const {
    return new (16u) cJob01Custom11Success;
}

void cJob01Custom11Success::init() {
    cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB01_CUSTOM11;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    u32 motNo = mpParam->getParam0();
    if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
        switch (motNo) {
        case nHuman::MOT_JOB01_CUSTOM11_SUCCESS_F:
            motNo = nHuman::MOT_JOB01_CUSTOM11_SUCCESS_F_LV2;
            break;
        case nHuman::MOT_JOB01_CUSTOM11_SUCCESS_B:
            motNo = nHuman::MOT_JOB01_CUSTOM11_SUCCESS_B_LV2;
            break;
        case nHuman::MOT_JOB01_CUSTOM11_JUST_SUCCESS_F:
            motNo = nHuman::MOT_JOB01_CUSTOM11_JUST_SUCCESS_F_LV2;
            break;
        case nHuman::MOT_JOB01_CUSTOM11_JUST_SUCCESS_B:
            motNo = nHuman::MOT_JOB01_CUSTOM11_JUST_SUCCESS_B_LV2;
            break;
        }
    }
    mpHuman->setDDOMotion(motNo, true, 0, -1.0f, 0.0f, 1.0f);
}

void cJob01Custom11Success::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob01Custom11Success::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob01Custom12::MyDTI::newInstance() const {
    return new (16u) cJob01Custom12;
}

void cJob01Custom12::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4134u);
    setCstmResource(mCustomSkillID);
    this->cAction::mRno = 0;
    mpHuman->setDDOMotion(MOT_BASE, 1154u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob01Custom12::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (this->cAction::mRno == 0) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            if (!mpHuman->mIsBeforeAttackHit) {
                if (mpHuman->isBeforeGuarded()) {
                    requestAction(4135u);
                }
            } else {
                requestAction(4135u);
            }
            this->cAction::mRno = this->cAction::mRno + 1u;
        }
    }
    if (mpHuman->isMaster()) {
        if (nHumanActUtility::cheakSequence(*mpHuman, 17u, 1u, MOT_BASE)) {
            f32 t0 = nHumanActUtility::getAttackAngleY3(*mpHuman, -1.0f);
            f32 rotspeed = mpHuman->getJobAdjustParam(40u);
            mpHuman->mpRotateCtrl->setFinalAngleY(t0, 0.017453294f * rotspeed);
            if (isActionMotionEnd(MOT_BASE)) {
                endAction();
            }
        } else {
            if (isActionMotionEnd(MOT_BASE)) {
                endAction();
            }
        }
    } else {
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
    }
}

void cJob01Custom12::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob01Custom12Additional::MyDTI::newInstance() const {
    return new (16u) cJob01Custom12Additional;
}

void cJob01Custom12Additional::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4134u);
    setCstmResource(mCustomSkillID);
    if (static_cast<int>(mSkillLv) <= 5) {
        mIsHoming = false;
        mpHuman->setDDOMotion(MOT_BASE, 1155u, true, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        mIsHoming = false;
        mpHuman->setDDOMotion(MOT_BASE, 1156u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void cJob01Custom12Additional::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (mpHuman->isMaster()) {
        if (nHumanActUtility::cheakSequence(*mpHuman, 16u, 1u, MOT_BASE)) {
            f32 t0 = nHumanActUtility::getAttackAngleY3(*mpHuman, -1.0f);
            f32 rotspeed = mpHuman->getJobAdjustParam(40u);
            mpHuman->mpRotateCtrl->setFinalAngleY(t0, 0.017453294f * rotspeed);
            if (isActionMotionEnd(MOT_BASE)) {
                endAction();
            }
        } else {
            if (isActionMotionEnd(MOT_BASE)) {
                endAction();
            }
        }
    } else {
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
    }
}

void cJob01Custom12Additional::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob01Custom13::MyDTI::newInstance() const {
    return new (16u) cJob01Custom13;
}

void cJob01Custom13::init() {
    cHumanActEnemyClimbBase::init();
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    u32 ActNo = nHuman::ACT_JOB01_CUSTOM13;
    mCustomSkillID = cHumanActId::getCustomSkillId(ActNo, mpHuman->getJob());
    mSkillLv = mpHuman->getCustomSkillLv(mCustomSkillID);
    nHuman::HM_SKILL_LV maxLv = cHumanActId::getCustomSkillLvMax(mCustomSkillID, mpHuman->getJob());
    if (mSkillLv > maxLv) {
        mSkillLv = maxLv;
    }
    if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
        mRendaCountLv1 = static_cast<u32>(mpHuman->getJobAdjustParam(54));
        mRendaCountLv2 = static_cast<u32>(mpHuman->getJobAdjustParam(55));
    } else {
        mRendaCountLv1 = static_cast<u32>(mpHuman->getJobAdjustParam(52));
        mRendaCountLv2 = static_cast<u32>(mpHuman->getJobAdjustParam(53));
    }
    if (isCustomSKillBuildUp()) {
        mpHuman->setIsCanNextCustmSkillLevel(true);
    }
    getCustomSkillIDAndLevelFromActNo(ActNo);
    mpHuman->setCstmMotionList(mCustomSkillID);
    mpHuman->setCstmCollision(mCustomSkillID);
    mpHuman->setCstmMotionSe(mCustomSkillID);
    mChargeTime = mpHuman->getJobAdjustParam(56);
    u32 BeforeAct = mpHuman->getActMgrPtr()->getActionNoOld();
    u32 MotNo;
    if (BeforeAct == nHuman::ACT_JOB_01_CLIMB_ENEMY_ATTACK_LOOP) {
        mRno = 1;
        if (mpModel->isMaster()) {
            cpInput::unBtnInfo btnInfo = nHumanActUtility::getRendaCustomBtnInfo(mCustomSkillID, mpHuman);
            mpHuman->getInputPtr()->startRendaCheck(mChargeTime, mRendaCountLv2, btnInfo, 1.0f);
            if (mpModel->isMyPlayer()) {
                nKeyCustom::KB_CUSTOM key_custom = nKeyCustom::KEY_CUSTOM_ATTACK1;
                bool isIgnoreModifierKey = true;
                if (sInputManager::getInstance()->getInputMode() && mpModel->isMyPlayer()) {
                    if (!sInputManager::getInstance()->isKeySettingEmpty(nKeyCustom::KEY_CUSTOM_CS_DERIVE)) {
                        key_custom = nKeyCustom::KEY_CUSTOM_CS_DERIVE;
                        isIgnoreModifierKey = false;
                    } else {
                        if (btnInfo.csDerive0) { key_custom = static_cast<nKeyCustom::KB_CUSTOM>(nKeyCustom::KEY_CUSTOM_ATTACK1 + 2); }
                        if (btnInfo.csDerive1) { key_custom = nKeyCustom::KEY_CUSTOM_CS_SKILL2; }
                        if (btnInfo.csDerive2) { key_custom = nKeyCustom::KEY_CUSTOM_CS_SKILL3; }
                        if (btnInfo.csDerive3) { key_custom = nKeyCustom::KEY_CUSTOM_CS_SKILL4; }
                    }
                } else if (btnInfo.attack2) {
                    key_custom = nKeyCustom::KEY_CUSTOM_ATTACK1;
                    key_custom = static_cast<nKeyCustom::KB_CUSTOM>(key_custom + 1);
                }
                static_cast<sGUIExt*>(sGUI::getInstance())->gaugeSkillRendaStart(key_custom, isIgnoreModifierKey);
            }
        }
        rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(mpHuman->getCustomEffectEpvIndex(mCustomSkillID)));
        MotNo = nHuman::MOT_JOB01_CUSTOM13_START_CHARGE;
        if (pEpv != nullptr) {
            rEffectProvider::EffectParam* pPara = pEpv->getEffectInfo()->getEffectParam(0, 0);
            if (pPara != nullptr) {
                sEffectExt::EfcParam param;
                u32 jointno = pPara->getJointNo();
                param.setParent(mpHuman, jointno);
                mpHuman->mpEffectStatusManager->setSynchronizeEffect(0x1000000000000ULL, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 0, 0, param, mpHuman);
            }
        }
    } else {
        mRno = 0;
        MotNo = nHuman::MOT_JOB01_CUSTOM13_START;
    }
    mpHuman->setDDOMotion(MotNo, true, 0, -1.0f, 0.0f, 1.0f);
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
    mIsLoop = false;
    mCount = 0.0f;
    mNextAct = nHuman::ACT_JOB01_CUSTOM13_END_00;
    mBtnInfo = nHumanActUtility::getRendaCustomBtnInfo(mCustomSkillID, mpHuman);
    mIsNeedReqSeStop = true;
    mIsDecreaseStamina = false;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1, 17);
}

void cJob01Custom13::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 0x2020ul;
    if (checkEscape()) {
        return;
    }
    if (mpHuman->isMaster() && mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0 && !mIsDecreaseStamina) {
        mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_JOB, 19, mSkillLv, false);
        mIsDecreaseStamina = true;
    }
    updateClimbInterpolatePos(*mpHuman);
    uHuman::cEnemyClimbInfo* climbInfo = mpHuman->getEnemyClimbInfo();
    followCapsule(climbInfo, mpHuman);
    if (!findClimbCapsuleError()) {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->requestAction(nHuman::ACT_FALL);
        }
        return;
    }
    switch (mRno) {
    case 0:
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->setDDOMotion(nHuman::MOT_JOB01_CUSTOM13_START_CHARGE, true, 0, -1.0f, 0.0f, 1.0f);
            if (mpModel->isMaster()) {
                if (mpModel->isMyPlayer()) {
                    nKeyCustom::KB_CUSTOM key_custom = nKeyCustom::KEY_CUSTOM_ATTACK1;
                    bool isIgnoreModifierKey = true;
                    if (sInputManager::getInstance()->getInputMode() && mpModel->isMyPlayer()) {
                        if (!sInputManager::getInstance()->isKeySettingEmpty(nKeyCustom::KEY_CUSTOM_CS_DERIVE)) {
                            key_custom = nKeyCustom::KEY_CUSTOM_CS_DERIVE;
                            isIgnoreModifierKey = false;
                        } else {
                            if (mBtnInfo.csDerive0) { key_custom = nKeyCustom::KEY_CUSTOM_CS_SKILL1; }
                            if (mBtnInfo.csDerive1) { key_custom = nKeyCustom::KEY_CUSTOM_CS_SKILL2; }
                            if (mBtnInfo.csDerive2) { key_custom = nKeyCustom::KEY_CUSTOM_CS_SKILL3; }
                            if (mBtnInfo.csDerive3) { key_custom = nKeyCustom::KEY_CUSTOM_CS_SKILL4; }
                        }
                    } else if (mBtnInfo.attack2) {
                        key_custom = nKeyCustom::KEY_CUSTOM_ATTACK2;
                    }
                    static_cast<sGUIExt*>(sGUI::getInstance())->gaugeSkillRendaStart(key_custom, isIgnoreModifierKey);
                }
                mpHuman->getInputPtr()->startRendaCheck(mChargeTime, mRendaCountLv2, mBtnInfo, 1.0f);
            }
            rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(mpHuman->getCustomEffectEpvIndex(mCustomSkillID)));
            if (pEpv != nullptr) {
                rEffectProvider::EffectParam* pPara = pEpv->getEffectInfo()->getEffectParam(0, 0);
                if (pPara != nullptr) {
                    sEffectExt::EfcParam param;
                    u32 jointno = pPara->getJointNo();
                    param.setParent(mpHuman, jointno);
                    mpHuman->mpEffectStatusManager->setSynchronizeEffect(0x1000000000000ULL, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 0, 0, param, mpHuman);
                }
            }
            mRno++;
        }
        break;
    case 1:
        if (mpHuman->isMyPlayer()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->gaugeSkillRendaUpdate(mpHuman->getInputPtr()->mRendaInfo.getNowRendaCount(), mRendaCountLv1, 0, 2);
        }
        nHumanActUtility::reqOnSyncFlag(mpHuman, 0x1000000000000ULL);
        mCount += sMain::getInstance()->getDeltaTime();
        if (mpHuman->getInputPtr()->mRendaInfo.getNowRendaCount() >= mRendaCountLv1) {
            mpHuman->setDDOMotion(nHuman::MOT_JOB01_CUSTOM13_CHARGE_LOOP_01, true, 0, -1.0f, 0.0f, 1.0f);
            mNextAct = nHuman::ACT_JOB01_CUSTOM13_END_01;
            mRno++;
            mpHuman->requestOutline(12);
        }
        break;
    case 2:
        if (mpHuman->isMyPlayer()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->gaugeSkillRendaUpdate(mpHuman->getInputPtr()->mRendaInfo.getNowRendaCount() - mRendaCountLv1, mRendaCountLv2 - mRendaCountLv1, 1, 2);
        }
        nHumanActUtility::reqOnSyncFlag(mpHuman, 0x1000000000000ULL);
        mCount += sMain::getInstance()->getDeltaTime();
        if (mpHuman->getInputPtr()->mRendaInfo.getNowRendaCount() >= mRendaCountLv2) {
            mpHuman->setDDOMotion(nHuman::MOT_JOB01_CUSTOM13_CHARGE_LOOP_02, true, 0, -1.0f, 0.0f, 1.0f);
            mNextAct = nHuman::ACT_JOB01_CUSTOM13_END_02;
            mRno++;
            mpHuman->requestOutline(12);
        }
        break;
    case 3:
        nHumanActUtility::reqOnSyncFlag(mpHuman, 0x1000000000000ULL);
        mCount += sMain::getInstance()->getDeltaTime();
        break;
    }
    if (mCount > mChargeTime || mRno == 3) {
        if (mpHuman->isMaster()) {
            mpHuman->requestOutline(29);
            if (!nHumanActUtility::cheakSequence(*mpHuman, 16, 1, MOT_BASE)) {
                mIsNeedReqSeStop = false;
                mpHuman->getActionRequestPtr()->setEndAction(mNextAct);
                mpHuman->getActionRequestPtr()->reqEndAction();
            }
        }
    }
    if (mRno != 0 && !mIsLoop && isActionMotionEnd(MOT_BASE)) {
        switch (mRno) {
        case 1:
            mpHuman->setDDOMotion(nHuman::MOT_JOB01_CUSTOM13_CHARGE_LOOP_00, true, 0, -1.0f, 0.0f, 1.0f);
            break;
        case 2:
            mpHuman->setDDOMotion(nHuman::MOT_JOB01_CUSTOM13_CHARGE_LOOP_00_LEVEL_2, true, 0, -1.0f, 0.0f, 1.0f);
            break;
        case 3:
            mpHuman->setDDOMotion(nHuman::MOT_JOB01_CUSTOM13_CHARGE_LOOP_00_LEVEL_3, true, 0, -1.0f, 0.0f, 1.0f);
            break;
        }
    }
}

void cJob01Custom13::final() {
    if (mIsNeedReqSeStop) {
        sSound* t0 = sSound::getInstance();
        rSoundRequest* t1 = mpHuman->mpMotionSe->getRequest(2u);
        static_cast<sSoundExt*>(t0)->requestSeEx(t1, 101u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
        if (!mIsDecreaseStamina) {
            if ((mpModel->getActMgrPtr()->mRequestActNo - 4137u) <= 3u) {
                mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_JOB, 19u, static_cast<u32>(mSkillLv), false);
                mIsDecreaseStamina = true;
            }
        }
        this->cHumanActEnemyClimbBase::final();
        if (mpHuman->isMaster()) {
            mpHuman->getInputPtr()->endRendaCheck();
            mpHuman->setPivotActive(false);
            mpHuman->resetCstmMotionList();
            mpHuman->resetCstmCollision();
            mpHuman->resetCstmMotionSe();
            uHuman* t2 = mpHuman;
            if (t2->isMaster()) {
                if (t2->uDDOModel::mIsPlayer) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->gaugeSkillRendaEnd();
                }
            }
        } else {
            mpHuman->setPivotActive(false);
            mpHuman->resetCstmMotionList();
            mpHuman->resetCstmCollision();
            mpHuman->resetCstmMotionSe();
            uHuman* t2 = mpHuman;
            if (t2->isMaster()) {
                if (t2->uDDOModel::mIsPlayer) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->gaugeSkillRendaEnd();
                }
            }
        }
    } else {
        if (!mIsDecreaseStamina) {
            if ((mpModel->getActMgrPtr()->mRequestActNo - 4137u) <= 3u) {
                mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_JOB, 19u, static_cast<u32>(mSkillLv), false);
                mIsDecreaseStamina = true;
            }
        }
        this->cHumanActEnemyClimbBase::final();
        if (mpHuman->isMaster()) {
            mpHuman->getInputPtr()->endRendaCheck();
            mpHuman->setPivotActive(false);
            mpHuman->resetCstmMotionList();
            mpHuman->resetCstmCollision();
            mpHuman->resetCstmMotionSe();
            uHuman* t2 = mpHuman;
            if (t2->isMaster()) {
                if (t2->uDDOModel::mIsPlayer) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->gaugeSkillRendaEnd();
                }
            }
        } else {
            mpHuman->setPivotActive(false);
            mpHuman->resetCstmMotionList();
            mpHuman->resetCstmCollision();
            mpHuman->resetCstmMotionSe();
            uHuman* t2 = mpHuman;
            if (t2->isMaster()) {
                if (t2->uDDOModel::mIsPlayer) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->gaugeSkillRendaEnd();
                }
            }
        }
    }
}

MtObject* cJob01Custom13End::MyDTI::newInstance() const {
    return new (16u) cJob01Custom13End;
}

void cJob01Custom13End::init() {
    cHumanActEnemyClimbBase::init();
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    u32 ActNo = nHuman::ACT_JOB01_CUSTOM13;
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
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
    mIsGrow = false;
    if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
        mIsGrow = true;
    }
    mGrowFinishMotNo = nHuman::MOT_JOB01_CUSTOM13_SUCCESS_FINISH_00;
    u32 motNo = nHuman::MOT_JOB01_CUSTOM13_SUCCESS_FINISH_00;
    if (mpParam != nullptr) {
        switch (mpParam->getUParam0()) {
            case 0:
                if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
                    motNo = nHuman::MOT_JOB01_CUSTOM13_SUCCESS_FINISH_PUSH_00;
                    mGrowFinishMotNo = nHuman::MOT_JOB01_CUSTOM13_SUCCESS_FINISH_00_GROWTH;
                }
                break;
            case 1:
                motNo = nHuman::MOT_JOB01_CUSTOM13_SUCCESS_FINISH_01;
                if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
                    motNo = nHuman::MOT_JOB01_CUSTOM13_SUCCESS_FINISH_PUSH_01;
                    mGrowFinishMotNo = nHuman::MOT_JOB01_CUSTOM13_SUCCESS_FINISH_01_GROWTH;
                }
                break;
            case 2:
                motNo = nHuman::MOT_JOB01_CUSTOM13_SUCCESS_FINISH_02;
                if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
                    motNo = nHuman::MOT_JOB01_CUSTOM13_SUCCESS_FINISH_PUSH_02;
                    mGrowFinishMotNo = nHuman::MOT_JOB01_CUSTOM13_SUCCESS_FINISH_02_GROWTH;
                }
                break;
        }
    }
    mpModel->setDDOMotion(motNo, true, 0, 5.0f, 0.0f, 1.0f);
    mRno = 0;
}

void cJob01Custom13End::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 32ul;
    if (checkEscape()) {
        return;
    }
    updateClimbInterpolatePos(*mpHuman);
    followCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
    if (findClimbCapsuleError()) {
        if (this->cAction::mRno == 1) {
            if (isActionMotionEnd(MOT_BASE)) {
                endActionNoSend();
            }
        } else {
            if (this->cAction::mRno == 0) {
                if (isActionMotionEnd(MOT_BASE)) {
                    if (mIsGrow) {
                        mpModel->setDDOMotion(MOT_BASE, mGrowFinishMotNo, true, 0u, 5.0f, 0.0f, 1.0f);
                        this->cAction::mRno = this->cAction::mRno + 1u;
                    } else {
                        endActionNoSend();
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

void cJob01Custom13End::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
    sSound* t0 = sSound::getInstance();
    rSoundRequest* t1 = mpHuman->mpMotionSe->getRequest(2u);
    static_cast<sSoundExt*>(t0)->requestSeEx(t1, 101u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
    mpHuman->resetCstmMotionList();
    mpHuman->resetCstmCollision();
    mpHuman->resetCstmMotionSe();
}

MtObject* cJob01Custom13CancelAttack::MyDTI::newInstance() const {
    return new (16u) cJob01Custom13CancelAttack;
}

void cJob01Custom13CancelAttack::init() {
    cHumanActEnemyClimbBase::init();
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    u32 ActNo = nHuman::ACT_JOB01_CUSTOM13;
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
    s32 motNo = nHuman::MOT_JOB01_CUSTOM13_CANCEL_FINISH_00;
    mJumpParamIndex = nHuman::JPRM_ENEMY_CLIMB_JUMP;
    if (mpHuman->getActionRequestPtr() != nullptr) {
        mpHuman->getActionRequestPtr()->setLandAction(nHuman::ACT_VERTICAL_LAND);
    }
    mpHuman->setDDOMotion(motNo, false, 1, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    mRno0 = 0;
    mpHuman->setEnemyClimbPivot(mClimbPivotOffset);
    mpModel->getScrCollisionPtr()->onNoAngleCapsule();
}

void cJob01Custom13CancelAttack::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 0x20;
    uHuman::cEnemyClimbInfo* climbInfo = mpHuman->getEnemyClimbInfo();
    switch (mRno0) {
    case 0:
        mRno0++;
    case 1:
        mpModel->mObjStatus |= 0x20;
        if (!climbInfo->mpModel || !climbInfo->mpModel->isEnable()) {
            uDDOModel* pModel = mpHuman->getClimbEnemy();
            if (!pModel || !pModel->isEnable()) {
                if (mpHuman->isMaster()) {
                    mpHuman->getActionRequestPtr()->setEndAction(25);
                    endAction();
                    mpHuman->initEnemyClimbInfo();
                }
                return;
            }
            climbInfo->mpModel = pModel;
        }
        followCapsule(climbInfo, mpHuman);
        if (isActionMotionEnd(MOT_BASE)) {
            mpModel->mObjStatus &= ~0x20;
            mpModel->mObjStatus |= 0x2;
            mpHuman->initEnemyClimbInfo();
            mpHuman->setPivotActive(false);
            mJumpParamCtrl.initialize(mpHuman, 1, mJumpParamIndex, false);
            mRno0++;
            mpHuman->setDDOMotion(1170, false, 1, 0.0f, 1.0f, 1.0f);
            MtMatrix mat;
            MtQuaternion q;
            nDDOMath::calcRotateVectorYZPos(mat, MtVector3::AxisY, -mpModel->getWorldMatrix(-1).m[2].normalize(), MtVector3::Zero);
            q.setRotationMatrix(mat);
            mpModel->setQuat(q);
        }
        break;
    case 2:
        mpModel->mObjStatus |= 0x2;
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->setDDOMotion(17, false, 1, -1.0f, 0.0f, 1.0f);
            mRno0++;
        }
        break;
    case 3:
        mpModel->mObjStatus |= 0x2;
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        break;
    }
}

void cJob01Custom13CancelAttack::final() {
    cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
    u32 actNo = mpActMgr->getRequestActionNo();
    u32 bank = (actNo >> 12) & 0xf;
    u32 index = actNo & 0xffff0fff;
    const cActList* pactList = mpActMgr->getActList(bank);
    if (pactList != nullptr && pactList[index].getState() != 0x104) {
        mpHuman->initEnemyClimbInfo();
        mpModel->getScrCollisionPtr()->offNoAngleCapsule();
        f32 angleY = mpHuman->getAngle().y;
        MtQuaternion q = nDDOMath::getQuatAngleY(angleY);
        mpModel->setQuat(q);
        mpModel->updateLocalMatrix();
        mpModel->updateWorldMatrix();
    }
    mpHuman->resetCstmMotionList();
    mpHuman->resetCstmCollision();
    mpHuman->resetCstmMotionSe();
}

MtObject* cJob01Custom14::MyDTI::newInstance() const {
    return new (16u) cJob01Custom14;
}

void cJob01Custom14::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4141u);
    nHuman::CUSTOM_SKILL_ENUM t2 = mCustomSkillID;
    setCstmResource(t2);
    uHuman* t3 = mpHuman;
    cpJob01* t4 = t3->mpJob01;
    t4->mIsCaounterWait = true;
    t4->mIsSuccessCounter = false;
    float t5 = -1.0f;
    float t6 = 1.0f;
    t3->setDDOMotion(MOT_BASE, 1229u, true, 0u, t5, 0.0f, t6);
    uHuman* t8 = mpHuman;
    cpSequenceCtrl* t9 = t8->getSequenceCtrlPtr();
    t9->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    uHuman* t11 = mpHuman;
    nHuman::HM_SKILL_LV t12 = mSkillLv;
    if (static_cast<int>(t12) > 5) {
        f32 t13 = t11->getJobAdjustParam(58u);
        mTimer = t13;
        this->cAction::mRno0 = 0;
        uHuman* t14 = mpHuman;
        f32 t15 = t14->getJobAdjustParam(63u);
        mJustTimer = t15;
        uHuman* t16 = mpHuman;
    } else {
        f32 t13 = t11->getJobAdjustParam(57u);
        mTimer = t13;
        this->cAction::mRno0 = 0;
        uHuman* t14 = mpHuman;
        f32 t15 = t14->getJobAdjustParam(63u);
        mJustTimer = t15;
        uHuman* t16 = mpHuman;
    }
    nHumanActUtility::setInvincibleTime(*mpHuman, 0.0f, false);
}

void cJob01Custom14::move() {
    cHumanCustomBase::move();
    mpHuman->mObjStatus |= 1;
    mpHuman->mObjStatus |= 0x2000;
    switch (mRno0) {
    case 0:
        if (mpHuman->mpJob01->isSuccessCounter()) {
            if (mJustTimer > 0.0f) {
                requestAction(nHuman::ACT_JOB01_CUSTOM14_SUCCESS_JUST);
                if (mpHuman->isMyPlayer()) {
                    mpHuman->requestOutline(sEffectExt::OUTLINE_CHARGE_CMP);
                }
            } else {
                requestAction(nHuman::ACT_JOB01_CUSTOM14_SUCCESS);
                if (mpHuman->isMyPlayer()) {
                    mpHuman->requestOutline(sEffectExt::OUTLINE_FT_CHARGE_CMP);
                }
            }
        } else {
            if (mTimer <= 0.0f) {
                mpHuman->setDDOMotion(nHuman::MOT_JOB01_CUSTOM14_GUARD_FAILED, true, 0, -1.0f, 0.0f, 1.0f);
                mpHuman->mpJob01->setCounterWait(false);
                mRno0++;
            }
            mTimer -= mpHuman->getDeltaTime();
            mJustTimer -= mpHuman->getDeltaTime();
        }
        break;
    case 1:
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
        break;
    }
}

void cJob01Custom14::final() {
    this->cHumanActBase::final();
    mpHuman->mpJob01->mIsCaounterWait = true;
    resetCstmResource();
}

MtObject* cJob01Custom14Success::MyDTI::newInstance() const {
    return new (16u) cJob01Custom14Success;
}

void cJob01Custom14Success::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4141u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1231u, true, 0u, -1.0f, 0.0f, 1.0f);
    this->cAction::mRno0 = 0;
    u32 t0 = mpParam->getParam0();
    mIsJust = t0;
    if (t0 != 0) {
        mpHuman->setDDOMotion(MOT_BASE, 1238u, true, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        mpHuman->setDDOMotion(MOT_BASE, 1231u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void cJob01Custom14Success::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8194ul;
    mpHuman->mIsLandActJudge = true;
    if (this->cAction::mRno0 == 1) {
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    } else {
        if (this->cAction::mRno0 == 0) {
            if (isActionMotionEnd(MOT_BASE)) {
                if (mIsJust != 0) {
                    mpHuman->setDDOMotion(MOT_BASE, 1239u, true, 0u, -1.0f, 0.0f, 1.0f);
                } else {
                    mpHuman->setDDOMotion(MOT_BASE, 1232u, true, 0u, -1.0f, 0.0f, 1.0f);
                }
                if (mSkillLv > 5) {
                    mJumpParamCtrl.initialize(mpHuman, 1u, 12u, true);
                } else {
                    mJumpParamCtrl.initialize(mpHuman, 1u, 9u, true);
                }
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
        }
    }
}

void cJob01Custom14Success::final() {
    this->cHumanActBase::final();
    if (mpHuman->getObjCollisionPtr() != nullptr) {
        mpHuman->getObjCollisionPtr()->mGripAttackOnly.clear();
    }
    resetCstmResource();
}

MtObject* cJob01Custom14AirStrike::MyDTI::newInstance() const {
    return new (16u) cJob01Custom14AirStrike;
}

void cJob01Custom14AirStrike::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4141u);
    setCstmResource(mCustomSkillID);
    if (mpHuman->getActionRequestPtr() != nullptr) {
        mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
    }
    if (mSkillLv > 5) {
        mpHuman->setDDOMotion(MOT_BASE, 1234u, true, 0u, -1.0f, 0.0f, 1.0f);
        mJumpParamCtrl.initializeY(mpHuman, 1u, 13u);
    } else {
        mpHuman->setDDOMotion(MOT_BASE, 1233u, true, 0u, -1.0f, 0.0f, 1.0f);
        mJumpParamCtrl.initializeY(mpHuman, 1u, 10u);
    }
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    this->cAction::mRno0 = 0;
}

void cJob01Custom14AirStrike::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8194ul;
    if (this->cAction::mRno0 == 0) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            mpHuman->getActionRequestPtr()->mLandAction = 4145;
            if (mSkillLv > 5) {
                mJumpParamCtrl.initializeG(mpHuman, 1u, 14u);
            } else {
                mJumpParamCtrl.initializeG(mpHuman, 1u, 11u);
            }
            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
        }
    }
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cJob01Custom14AirStrike::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob01Custom14Finish::MyDTI::newInstance() const {
    return new (16u) cJob01Custom14Finish;
}

void cJob01Custom14Finish::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4141u);
    setCstmResource(mCustomSkillID);
    if (mpHuman->mpAltitudeFallCtrl == nullptr) {
        return;
    }
    f32 t0 = mpHuman->mpAltitudeFallCtrl->getLastFallDistance();
    f32 t1 = mpHuman->getJobAdjustParam(60u);
    if (t0 > (-t1)) {
        mpHuman->setDDOMotion(MOT_BASE, 1235u, true, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        f32 t2 = mpHuman->getJobAdjustParam(61u);
        if (t0 > (-t2)) {
            mpHuman->setDDOMotion(MOT_BASE, 1236u, true, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            mpHuman->setDDOMotion(MOT_BASE, 1237u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    }
}

void cJob01Custom14Finish::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob01Custom14Finish::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

const MtDTI& cJob01Custom13End::getDTI() const {
    return cJob01Custom13End::DTI;
}

const MtDTI& cJob01Custom13CancelAttack::getDTI() const {
    return cJob01Custom13CancelAttack::DTI;
}

const MtDTI& cJob01AttackS::getDTI() const {
    return cJob01AttackS::DTI;
}

const MtDTI& cJob01AttackAirS::getDTI() const {
    return cJob01AttackAirS::DTI;
}

const MtDTI& cJob01AttackAirL00::getDTI() const {
    return cJob01AttackAirL00::DTI;
}

const MtDTI& cJob01AttackAirL01::getDTI() const {
    return cJob01AttackAirL01::DTI;
}

const MtDTI& cJob01AttackL_Charge_Begin::getDTI() const {
    return cJob01AttackL_Charge_Begin::DTI;
}

const MtDTI& cJob01AttackL_Charge_Loop::getDTI() const {
    return cJob01AttackL_Charge_Loop::DTI;
}

const MtDTI& cJob01AttackL::getDTI() const {
    return cJob01AttackL::DTI;
}

const MtDTI& cJob01AttackDelayCombo::getDTI() const {
    return cJob01AttackDelayCombo::DTI;
}

const MtDTI& cJob01ClimeEnemyAttackLoop::getDTI() const {
    return cJob01ClimeEnemyAttackLoop::DTI;
}

const MtDTI& cJob01ClimeEnemyAttackEnd::getDTI() const {
    return cJob01ClimeEnemyAttackEnd::DTI;
}

const MtDTI& cJob01GuardBase::getDTI() const {
    return cJob01GuardBase::DTI;
}

const MtDTI& cJob01GuardStart::getDTI() const {
    return cJob01GuardStart::DTI;
}

const MtDTI& cJob01GuardEnd::getDTI() const {
    return cJob01GuardEnd::DTI;
}

const MtDTI& cJob01GuardJump::getDTI() const {
    return cJob01GuardJump::DTI;
}

const MtDTI& cJob01GuardLand::getDTI() const {
    return cJob01GuardLand::DTI;
}

const MtDTI& cJob01Guard::getDTI() const {
    return cJob01Guard::DTI;
}

const MtDTI& cJob01GuardAirStart::getDTI() const {
    return cJob01GuardAirStart::DTI;
}

const MtDTI& cJob01GuardAirEnd::getDTI() const {
    return cJob01GuardAirEnd::DTI;
}

const MtDTI& cJob01GuardReaction::getDTI() const {
    return cJob01GuardReaction::DTI;
}

const MtDTI& cJob01GuardAirReaction::getDTI() const {
    return cJob01GuardAirReaction::DTI;
}

const MtDTI& cJob01GuardCounter::getDTI() const {
    return cJob01GuardCounter::DTI;
}

const MtDTI& cJob01GuardCounterAir::getDTI() const {
    return cJob01GuardCounterAir::DTI;
}

const MtDTI& cJob01Custom01::getDTI() const {
    return cJob01Custom01::DTI;
}

const MtDTI& cJob01Custom01Finish::getDTI() const {
    return cJob01Custom01Finish::DTI;
}

const MtDTI& cJob01Custom02::getDTI() const {
    return cJob01Custom02::DTI;
}

const MtDTI& cJob01Custom02_01::getDTI() const {
    return cJob01Custom02_01::DTI;
}

const MtDTI& cJob01Custom02_02::getDTI() const {
    return cJob01Custom02_02::DTI;
}

const MtDTI& cJob01Custom02_03::getDTI() const {
    return cJob01Custom02_03::DTI;
}

const MtDTI& cJob01Custom02_04::getDTI() const {
    return cJob01Custom02_04::DTI;
}

const MtDTI& cJob01Custom03::getDTI() const {
    return cJob01Custom03::DTI;
}

const MtDTI& cJob01Custom03_Loop::getDTI() const {
    return cJob01Custom03_Loop::DTI;
}

const MtDTI& cJob01Custom04::getDTI() const {
    return cJob01Custom04::DTI;
}

const MtDTI& cJob01Custom05::getDTI() const {
    return cJob01Custom05::DTI;
}

const MtDTI& cJob01Custom05_End::getDTI() const {
    return cJob01Custom05_End::DTI;
}

const MtDTI& cJob01Custom06::getDTI() const {
    return cJob01Custom06::DTI;
}

const MtDTI& cJob01Custom07::getDTI() const {
    return cJob01Custom07::DTI;
}

const MtDTI& cJob01Custom07_Attack::getDTI() const {
    return cJob01Custom07_Attack::DTI;
}

const MtDTI& cJob01Custom07_Attack_2::getDTI() const {
    return cJob01Custom07_Attack_2::DTI;
}

const MtDTI& cJob01Custom08::getDTI() const {
    return cJob01Custom08::DTI;
}

const MtDTI& cJob01Custom08_AirStartLand::getDTI() const {
    return cJob01Custom08_AirStartLand::DTI;
}

const MtDTI& cJob01Custom08_AirStartAir::getDTI() const {
    return cJob01Custom08_AirStartAir::DTI;
}

const MtDTI& cJob01Custom08_End::getDTI() const {
    return cJob01Custom08_End::DTI;
}

const MtDTI& cJob01Custom09::getDTI() const {
    return cJob01Custom09::DTI;
}

const MtDTI& cJob01Custom10::getDTI() const {
    return cJob01Custom10::DTI;
}

const MtDTI& cJob01Custom10Fail::getDTI() const {
    return cJob01Custom10Fail::DTI;
}

const MtDTI& cJob01Custom11::getDTI() const {
    return cJob01Custom11::DTI;
}

const MtDTI& cJob01Custom11SuccessStart::getDTI() const {
    return cJob01Custom11SuccessStart::DTI;
}

const MtDTI& cJob01Custom11Success::getDTI() const {
    return cJob01Custom11Success::DTI;
}

const MtDTI& cJob01Custom12::getDTI() const {
    return cJob01Custom12::DTI;
}

const MtDTI& cJob01Custom12Additional::getDTI() const {
    return cJob01Custom12Additional::DTI;
}

const MtDTI& cJob01Custom13::getDTI() const {
    return cJob01Custom13::DTI;
}

const MtDTI& cJob01Custom14::getDTI() const {
    return cJob01Custom14::DTI;
}

const MtDTI& cJob01Custom14Success::getDTI() const {
    return cJob01Custom14Success::DTI;
}

const MtDTI& cJob01Custom14AirStrike::getDTI() const {
    return cJob01Custom14AirStrike::DTI;
}

const MtDTI& cJob01Custom14Finish::getDTI() const {
    return cJob01Custom14Finish::DTI;
}

inline cJob01AttackS::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01AttackS::MyDTI cJob01AttackS::DTI("cJob01AttackS", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob01AttackAirS::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01AttackAirS::MyDTI cJob01AttackAirS::DTI("cJob01AttackAirS", &::cHumanActBase::DTI, 88ul, 0u, 0u);

inline cJob01AttackAirL00::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01AttackAirL00::MyDTI cJob01AttackAirL00::DTI("cJob01AttackAirL00", &::cHumanActBase::DTI, 88ul, 0u, 0u);

inline cJob01AttackAirL01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01AttackAirL01::MyDTI cJob01AttackAirL01::DTI("cJob01AttackAirL01", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob01AttackL_Charge_Begin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01AttackL_Charge_Begin::MyDTI cJob01AttackL_Charge_Begin::DTI("cJob01AttackL_Charge_Begin", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob01AttackL_Charge_Loop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01AttackL_Charge_Loop::MyDTI cJob01AttackL_Charge_Loop::DTI("cJob01AttackL_Charge_Loop", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob01AttackL::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01AttackL::MyDTI cJob01AttackL::DTI("cJob01AttackL", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob01AttackDelayCombo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01AttackDelayCombo::MyDTI cJob01AttackDelayCombo::DTI("cJob01AttackDelayCombo", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob01ClimeEnemyAttackLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01ClimeEnemyAttackLoop::MyDTI cJob01ClimeEnemyAttackLoop::DTI("cJob01ClimeEnemyAttackLoop", &::cHumanActEnemyClimbBase::DTI, 208ul, 0u, 0u);

inline cJob01ClimeEnemyAttackEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01ClimeEnemyAttackEnd::MyDTI cJob01ClimeEnemyAttackEnd::DTI("cJob01ClimeEnemyAttackEnd", &::cHumanActEnemyClimbBase::DTI, 192ul, 0u, 0u);

inline cJob01GuardBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01GuardBase::MyDTI cJob01GuardBase::DTI("cJob01GuardBase", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob01GuardStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01GuardStart::MyDTI cJob01GuardStart::DTI("cJob01GuardStart", &::cJob01GuardBase::DTI, 80ul, 0u, 0u);

inline cJob01GuardEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01GuardEnd::MyDTI cJob01GuardEnd::DTI("cJob01GuardEnd", &::cJob01GuardBase::DTI, 80ul, 0u, 0u);

inline cJob01GuardJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01GuardJump::MyDTI cJob01GuardJump::DTI("cJob01GuardJump", &::cJob01GuardBase::DTI, 88ul, 0u, 0u);

inline cJob01GuardLand::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01GuardLand::MyDTI cJob01GuardLand::DTI("cJob01GuardLand", &::cJob01GuardBase::DTI, 80ul, 0u, 0u);

inline cJob01Guard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Guard::MyDTI cJob01Guard::DTI("cJob01Guard", &::cJob01GuardBase::DTI, 80ul, 0u, 0u);

inline cJob01GuardAirStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01GuardAirStart::MyDTI cJob01GuardAirStart::DTI("cJob01GuardAirStart", &::cJob01GuardBase::DTI, 88ul, 0u, 0u);

inline cJob01GuardAirEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01GuardAirEnd::MyDTI cJob01GuardAirEnd::DTI("cJob01GuardAirEnd", &::cJob01GuardBase::DTI, 88ul, 0u, 0u);

inline cJob01GuardReaction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01GuardReaction::MyDTI cJob01GuardReaction::DTI("cJob01GuardReaction", &::cJob01GuardBase::DTI, 80ul, 0u, 0u);

inline cJob01GuardAirReaction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01GuardAirReaction::MyDTI cJob01GuardAirReaction::DTI("cJob01GuardAirReaction", &::cJob01GuardBase::DTI, 88ul, 0u, 0u);

inline cJob01GuardCounter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01GuardCounter::MyDTI cJob01GuardCounter::DTI("cJob01GuardCounter", &::cJob01GuardBase::DTI, 80ul, 0u, 0u);

inline cJob01GuardCounterAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01GuardCounterAir::MyDTI cJob01GuardCounterAir::DTI("cJob01GuardCounterAir", &::cJob01GuardBase::DTI, 88ul, 0u, 0u);

inline cJob01Custom01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom01::MyDTI cJob01Custom01::DTI("cJob01Custom01", &::cHumanCustomBase::DTI, 88ul, 0u, 0u);

inline cJob01Custom01Finish::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom01Finish::MyDTI cJob01Custom01Finish::DTI("cJob01Custom01Finish", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob01Custom02::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom02::MyDTI cJob01Custom02::DTI("cJob01Custom02", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob01Custom02_01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom02_01::MyDTI cJob01Custom02_01::DTI("cJob01Custom02_01", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob01Custom02_02::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom02_02::MyDTI cJob01Custom02_02::DTI("cJob01Custom02_02", &::cHumanCustomBase::DTI, 88ul, 0u, 0u);

inline cJob01Custom02_03::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom02_03::MyDTI cJob01Custom02_03::DTI("cJob01Custom02_03", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob01Custom02_04::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom02_04::MyDTI cJob01Custom02_04::DTI("cJob01Custom02_04", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob01Custom03::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom03::MyDTI cJob01Custom03::DTI("cJob01Custom03", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob01Custom03_Loop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom03_Loop::MyDTI cJob01Custom03_Loop::DTI("cJob01Custom03_Loop", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob01Custom04::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom04::MyDTI cJob01Custom04::DTI("cJob01Custom04", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob01Custom05::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom05::MyDTI cJob01Custom05::DTI("cJob01Custom05", &::cHumanCustomBase::DTI, 112ul, 0u, 0u);

inline cJob01Custom05_End::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom05_End::MyDTI cJob01Custom05_End::DTI("cJob01Custom05_End", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob01Custom06::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom06::MyDTI cJob01Custom06::DTI("cJob01Custom06", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob01Custom07::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom07::MyDTI cJob01Custom07::DTI("cJob01Custom07", &::cHumanCustomDodgeBeforeBase::DTI, 72ul, 0u, 0u);

inline cJob01Custom07_Attack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom07_Attack::MyDTI cJob01Custom07_Attack::DTI("cJob01Custom07_Attack", &::cHumanCustomDodgeAfterBase::DTI, 72ul, 0u, 0u);

inline cJob01Custom07_Attack_2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom07_Attack_2::MyDTI cJob01Custom07_Attack_2::DTI("cJob01Custom07_Attack_2", &::cHumanCustomDodgeAfterBase::DTI, 72ul, 0u, 0u);

inline cJob01Custom08::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom08::MyDTI cJob01Custom08::DTI("cJob01Custom08", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob01Custom08_AirBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom08_AirBase::MyDTI cJob01Custom08_AirBase::DTI("cJob01Custom08_AirBase", &::cHumanCustomBase::DTI, 80ul, 0u, 1u);

inline cJob01Custom08_AirStartLand::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom08_AirStartLand::MyDTI cJob01Custom08_AirStartLand::DTI("cJob01Custom08_AirStartLand", &::cJob01Custom08_AirBase::DTI, 96ul, 0u, 0u);

inline cJob01Custom08_AirStartAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom08_AirStartAir::MyDTI cJob01Custom08_AirStartAir::DTI("cJob01Custom08_AirStartAir", &::cJob01Custom08_AirBase::DTI, 96ul, 0u, 0u);

inline cJob01Custom08_End::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom08_End::MyDTI cJob01Custom08_End::DTI("cJob01Custom08_End", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob01Custom09::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom09::MyDTI cJob01Custom09::DTI("cJob01Custom09", &::cHumanCustomBase::DTI, 112ul, 0u, 0u);

inline cJob01Custom10::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom10::MyDTI cJob01Custom10::DTI("cJob01Custom10", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob01Custom10Fail::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom10Fail::MyDTI cJob01Custom10Fail::DTI("cJob01Custom10Fail", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob01Custom11::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom11::MyDTI cJob01Custom11::DTI("cJob01Custom11", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob01Custom11SuccessStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom11SuccessStart::MyDTI cJob01Custom11SuccessStart::DTI("cJob01Custom11SuccessStart", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob01Custom11Success::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom11Success::MyDTI cJob01Custom11Success::DTI("cJob01Custom11Success", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob01Custom12::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom12::MyDTI cJob01Custom12::DTI("cJob01Custom12", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob01Custom12Additional::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom12Additional::MyDTI cJob01Custom12Additional::DTI("cJob01Custom12Additional", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob01Custom13::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom13::MyDTI cJob01Custom13::DTI("cJob01Custom13", &::cHumanActEnemyClimbBase::DTI, 224ul, 0u, 0u);

inline cJob01Custom13End::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom13End::MyDTI cJob01Custom13End::DTI("cJob01Custom13End", &::cHumanActEnemyClimbBase::DTI, 208ul, 0u, 0u);

inline cJob01Custom13CancelAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom13CancelAttack::MyDTI cJob01Custom13CancelAttack::DTI("cJob01Custom13CancelAttack", &::cHumanActEnemyClimbBase::DTI, 208ul, 0u, 0u);

inline cJob01Custom14::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom14::MyDTI cJob01Custom14::DTI("cJob01Custom14", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob01Custom14Success::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom14Success::MyDTI cJob01Custom14Success::DTI("cJob01Custom14Success", &::cHumanCustomBase::DTI, 88ul, 0u, 0u);

inline cJob01Custom14AirStrike::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom14AirStrike::MyDTI cJob01Custom14AirStrike::DTI("cJob01Custom14AirStrike", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob01Custom14Finish::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob01Custom14Finish::MyDTI cJob01Custom14Finish::DTI("cJob01Custom14Finish", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

