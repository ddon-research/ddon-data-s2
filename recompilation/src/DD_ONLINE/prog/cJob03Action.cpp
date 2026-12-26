// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include <ymath.h>
#include "cJob03Action.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "cActList.h"
#include "cAction.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cHumanAction.h"
#include "cHumanActionClimb.h"
#include "cJumpParamCtrl.h"
#include "cKeyCustom.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpEffectProvider.h"
#include "cpEffectStatusManager.h"
#include "cpEquip.h"
#include "cpInput.h"
#include "cpJob03.h"
#include "cpKeepAtkAdjust.h"
#include "cpKeyCommand.h"
#include "cpMotionSe.h"
#include "cpOcdCtrl.h"
#include "cpRotateCtrl.h"
#include "cpSequenceCtrl.h"
#include "cpShlShotCtrl.h"
#include "cpSlave.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sInputManager.h"
#include "sItemManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uCameraGame.h"
#include "uCnsTurnUpper.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cBowAttackKick::getDTI() const {
    return cBowAttackKick::DTI;
}

void cBowAttackKick::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, mpParam->getParam0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cBowAttackKick::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    this->cHumanActBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cBowAttackKick::moveAfter() {
    this->cAction::moveAfter();
    if (!mpHuman->mIsBeforeAttackHit) {
        if (mpHuman->isBeforeGuarded()) {
            mpHuman->getActionRequestPtr()->mRequestActionReq = mpParam->getParam1();
            endAction();
        }
    } else {
        mpHuman->getActionRequestPtr()->mRequestActionReq = mpParam->getParam1();
        endAction();
    }
}

MtObject* cBowAttackKick::MyDTI::newInstance() const {
    return new (16u) cBowAttackKick;
}

const MtDTI& cBowAttackKickAir::getDTI() const {
    return cBowAttackKickAir::DTI;
}

void cBowAttackKickAir::init() {
    this->cHumanActBase::init();
    mJumpParamCtrl.initializeG(mpHuman, 1u, mpParam->getParam2());
    mpModel->setDDOMotion(MOT_BASE, mpParam->getParam0(), true, 1u, -1.0f, 0.0f, 1.0f);
    mpHuman->getActionRequestPtr()->mEndAction = 25;
}

void cBowAttackKickAir::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8194ul;
    mpHuman->mIsLandActJudge = true;
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cBowAttackKickAir::moveAfter() {
    this->cAction::moveAfter();
    if (!mpHuman->mIsBeforeAttackHit) {
        if (mpHuman->isBeforeGuarded()) {
            mpHuman->getActionRequestPtr()->mRequestActionReq = mpParam->getParam1();
            f32 invTime = mpHuman->getComAdjustParam(136u);
            mpHuman->mInvincibleTime = invTime;
            endAction();
        }
    } else {
        mpHuman->getActionRequestPtr()->mRequestActionReq = mpParam->getParam1();
        f32 invTime = mpHuman->getComAdjustParam(136u);
        mpHuman->mInvincibleTime = invTime;
        endAction();
    }
}

MtObject* cBowAttackKickAir::MyDTI::newInstance() const {
    return new (16u) cBowAttackKickAir;
}

const MtDTI& cBowAttackKickAirSecond::getDTI() const {
    return cBowAttackKickAirSecond::DTI;
}

void cBowAttackKickAirSecond::init() {
    this->cHumanActBase::init();
    mJumpParamCtrl.initialize(mpHuman, 1u, mpParam->getParam1(), true);
    mpModel->setDDOMotion(MOT_BASE, mpParam->getParam0(), false, 1u, -1.0f, 0.0f, 1.0f);
    mpHuman->getActionRequestPtr()->mEndAction = 25;
}

void cBowAttackKickAirSecond::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8194ul;
    mpHuman->mIsLandActJudge = true;
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

MtObject* cBowAttackKickAirSecond::MyDTI::newInstance() const {
    return new (16u) cBowAttackKickAirSecond;
}

const MtDTI& cBowAttackKickBack::getDTI() const {
    return cBowAttackKickBack::DTI;
}

void cBowAttackKickBack::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, mpParam->getParam0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cBowAttackKickBack::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanActBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

MtObject* cBowAttackKickBack::MyDTI::newInstance() const {
    return new (16u) cBowAttackKickBack;
}

const MtDTI& cJob03ArrowChange::getDTI() const {
    return cJob03ArrowChange::DTI;
}

void cJob03ArrowChange::init() {
    // Approximate from the ELF
    this->cHumanActBase::init();
    mPhase = 0;
    u32 motNo = mpHuman->getMotionNo(0u);
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            if (((motNo & 0xFFFFFCFFu) - 1024u) > 1u) {
                if ((motNo & 0xFFFFFCFFu) != 0) {
                    if ((motNo & 0xFFFFFCFFu) == 250) {
                        mpHuman->setDDOMotion(MOT_BASE, 1071u, false, 0u, 5.0f, 0.0f, 1.0f);
                        mIsFirst = true;
                        if (mpHuman->isMaster()) {
                            mpHuman->mpJob03->changeArrowType();
                        }
                    } else {
                        if (mpHuman->mMotion[0].mMotionNo != 0xFFFF) {
                            f32 frame = mpHuman->mMotion[0].getFrame();
                            f32 speed = mpHuman->mMotion[0].mSpeed;
                            if (mpHuman->mMotion[0].mMotionNo != 3) {
                                if (mpHuman->mMotion[0].mMotionNo != 6) {
                                    if (mpHuman->mMotion[0].mMotionNo == 253) {
                                        mpHuman->setDDOMotion(MOT_BASE, 774u, false, 1u, 5.0f, frame, speed);
                                    } else {
                                        if (mpHuman->mMotion[0].mMotionNo != 4) {
                                            if (mpHuman->mMotion[0].mMotionNo != 7) {
                                                if (mpHuman->mMotion[0].mMotionNo == 254) {
                                                    mpHuman->setDDOMotion(MOT_BASE, 775u, false, 1u, 5.0f, frame, speed);
                                                } else {
                                                    mpHuman->setDDOMotion(MOT_BASE, 774u, false, 1u, -1.0f, 0.0f, 1.0f);
                                                }
                                            } else {
                                                mpHuman->setDDOMotion(MOT_BASE, 775u, false, 1u, 5.0f, frame, speed);
                                            }
                                        } else {
                                            mpHuman->setDDOMotion(MOT_BASE, 775u, false, 1u, 5.0f, frame, speed);
                                        }
                                    }
                                } else {
                                    mpHuman->setDDOMotion(MOT_BASE, 774u, false, 1u, 5.0f, frame, speed);
                                }
                            } else {
                                mpHuman->setDDOMotion(MOT_BASE, 774u, false, 1u, 5.0f, frame, speed);
                            }
                            mpHuman->mBlendMotionCtrl.setBlendMotion(*mpHuman, 1070u, false, 0u, 5.0f, 0.0f, 1.0f, -1.0f);
                            mIsFirst = true;
                            if (mpHuman->isMaster()) {
                                mpHuman->mpJob03->changeArrowType();
                            }
                        } else {
                            mpHuman->setDDOMotion(MOT_BASE, 774u, false, 1u, -1.0f, 0.0f, 1.0f);
                            mpHuman->mBlendMotionCtrl.setBlendMotion(*mpHuman, 1070u, false, 0u, 5.0f, 0.0f, 1.0f, -1.0f);
                            mIsFirst = true;
                            if (mpHuman->isMaster()) {
                                mpHuman->mpJob03->changeArrowType();
                            }
                        }
                    }
                } else {
                    mpHuman->setDDOMotion(MOT_BASE, 1071u, false, 0u, 5.0f, 0.0f, 1.0f);
                    mIsFirst = true;
                    if (mpHuman->isMaster()) {
                        mpHuman->mpJob03->changeArrowType();
                    }
                }
            } else {
                mpHuman->setDDOMotion(MOT_BASE, 1071u, false, 0u, 5.0f, 0.0f, 1.0f);
                mIsFirst = true;
                if (mpHuman->isMaster()) {
                    mpHuman->mpJob03->changeArrowType();
                }
            }
        } else {
            endAction();
        }
    } else {
        endAction();
    }
}

__attribute__((weak)) void cJob03ArrowChange::move() {
    DDON_STUB("cJob03ArrowChange::move")
    /* stub */
}

void cJob03ArrowChange::final() {
    this->cHumanActBase::final();
    mpHuman->mpKeyCommand->mMotType = 0;
    mpHuman->cancelBlendMotion();
}

MtObject* cJob03ArrowChange::MyDTI::newInstance() const {
    return new (16u) cJob03ArrowChange;
}

const MtDTI& cJob03ArrowChangeAir::getDTI() const {
    return cJob03ArrowChangeAir::DTI;
}

void cJob03ArrowChangeAir::init() {
    this->cHumanActBase::init();
    mpHuman->mBlendMotionCtrl.setBlendMotion(*mpHuman, 1070u, false, 0u, 5.0f, 0.0f, 1.0f, -1.0f);
    mIsFirst = true;
    mpHuman->mpKeyCommand->mMotType = 1;
    if (!mpHuman->isMaster()) {
        return;
    }
    mpHuman->mpJob03->changeArrowType();
}

void cJob03ArrowChangeAir::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    mpHuman->mIsLandActJudge = true;
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    if (mpHuman->isMaster()) {
        if (!mIsFirst) {
            if ((mpHuman->getInputPtr()->mBtnInfo.trg.attack2 & 1ul) != 0) {
                if (mpHuman->isMaster()) {
                    mpHuman->mpJob03->changeArrowType();
                }
                mpHuman->setDDOMotion(MOT_BLEND1, 1070u, true, 0u, 5.0f, 17.0f, 1.0f);
            }
        }
    }
    mIsFirst = false;
}

void cJob03ArrowChangeAir::final() {
    this->cHumanActBase::final();
    mpHuman->mBlendMotionCtrl.cancelBlendMotion(*mpHuman);
    mpHuman->mpKeyCommand->mMotType = 0;
}

MtObject* cJob03ArrowChangeAir::MyDTI::newInstance() const {
    return new (16u) cJob03ArrowChangeAir;
}

const MtDTI& cJob03ArrowReload::getDTI() const {
    return cJob03ArrowReload::DTI;
}

void cJob03ArrowReload::init() {
    this->cHumanActBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 1050u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getActionRequestPtr()->mEndAction = 8201;
    mpHuman->mpJob03->reloadBegin();
    mpHuman->getOcdCtrlPtr()->reqOcdCure(12292u);
}

void cJob03ArrowReload::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    if (this->cAction::mRno0 == 0) {
        if (mpHuman->mMotion[0].isMotionNextEnd()) {
            mpHuman->setDDOMotion(MOT_BASE, 1051u, false, 0u, 10.0f, 0.0f, 1.0f);
            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
        }
    }
    if (!mpHuman->mpJob03->isReloadEnd()) {
        return;
    }
    endAction();
}

MtObject* cJob03ArrowReload::MyDTI::newInstance() const {
    return new (16u) cJob03ArrowReload;
}

const MtDTI& cJob03ArrowReloadEnd::getDTI() const {
    return cJob03ArrowReloadEnd::DTI;
}

__attribute__((weak)) void cJob03ArrowReloadEnd::preInit() {
    DDON_STUB("cJob03ArrowReloadEnd::preInit")
    /* stub */
}

void cJob03ArrowReloadEnd::init() {
    this->cHumanActBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 1052u, true, 0u, -1.0f, 0.0f, 1.0f);
    uHuman* t0 = mpHuman;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->uDDOModel::mIsPlayer) {
        return;
    }
    nDDOUtility::requestOnTutorialFlg(59);
}

void cJob03ArrowReloadEnd::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

MtObject* cJob03ArrowReloadEnd::MyDTI::newInstance() const {
    return new (16u) cJob03ArrowReloadEnd;
}

const MtDTI& cJob03ClimbAttack::getDTI() const {
    return cJob03ClimbAttack::DTI;
}

void cJob03ClimbAttack::preInit() {
    this->cAction::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (!mpModel->isMaster()) {
        calcArrowAdjust(cContextInterface::getActFreeWork(mpModel->mContextInterface.mpContextInstance, mpModel->mContextInterface.mpContextCharacter));
    }
}

void cJob03ClimbAttack::init() {
    this->cHumanActEnemyClimbBase::init();
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
    mpModel->setDDOMotion(MOT_BASE, 1064u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getActionRequestPtr()->mEndAction = 8205;
    mIsReserve = false;
    mMotionSpeed = mpHuman->getJobAdjustParam(26u);
    if (mpHuman->isMaster()) {
        u32 type = mpHuman->mpJob03->getArrowType(0u);
        sItemManager* t0 = sItemManager::getInstance();
        sItemManager::cItemBag* t1 = mpHuman->mpItemBag;
        u32 shortNum;
        s32 ticket = t0->createUseItemList(t1, cpJob03::getArrowId(type), 1u, &shortNum, true);
        if (ticket > -1) {
            cContextInterface::setActFreeWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter, type);
            calcArrowAdjust(type);
        } else {
            cContextInterface::setActFreeWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter, 0u);
        }
    }
    uHuman* t2 = mpHuman;
    if (!t2->isMaster()) {
        return;
    }
    if (!t2->uDDOModel::mIsPlayer) {
        return;
    }
    nDDOUtility::requestOnTutorialFlg(65);
}

__attribute__((weak)) void cJob03ClimbAttack::move() {
    DDON_STUB("cJob03ClimbAttack::move")
    /* stub */
}

void cJob03ClimbAttack::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
}

void cJob03ClimbAttack::calcArrowAdjust(u32 arrowId) {
    if (mpModel == nullptr) {
        return;
    }
    switch (arrowId - 1u) {
        case 0:
        {
            mpModel->getKeepAtkAdjustPtr()->setOcdAdjust(50.0f, 2u);
            break;
        }
        case 1:
        {
            mpModel->getKeepAtkAdjustPtr()->setOcdAdjust(50.0f, 3u);
            break;
        }
        case 2:
        {
            mpModel->getKeepAtkAdjustPtr()->setOcdAdjust(50.0f, 4u);
            break;
        }
        case 3:
        {
            mpModel->getKeepAtkAdjustPtr()->setOcdAdjust(50.0f, 5u);
            break;
        }
        case 4:
        {
            mpModel->getKeepAtkAdjustPtr()->setOcdAdjust(50.0f, 6u);
            break;
        }
        default:
        {
            break;
        }
    }
}

MtObject* cJob03ClimbAttack::MyDTI::newInstance() const {
    return new (16u) cJob03ClimbAttack;
}

const MtDTI& cJob03ClimbAttackEnd::getDTI() const {
    return cJob03ClimbAttackEnd::DTI;
}

void cJob03ClimbAttackEnd::init() {
    this->cHumanActEnemyClimbBase::init();
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
    mpModel->setDDOMotion(MOT_BASE, 1068u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob03ClimbAttackEnd::move() {
    this->cJob03ClimbBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8224ul;
    if (this->cAction::mRno3 == 1) {
        return;
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob03ClimbAttackEnd::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cJob03ClimbAttackEnd::MyDTI::newInstance() const {
    return new (16u) cJob03ClimbAttackEnd;
}

const MtDTI& cJob03ClimbBase::getDTI() const {
    return cJob03ClimbBase::DTI;
}

void cJob03ClimbBase::init() {
    this->cHumanActEnemyClimbBase::init();
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
}

void cJob03ClimbBase::move() {
    this->cHumanActBase::move();
    this->cAction::mRno3 = 0;
    if (!checkEscape()) {
        debugDispTargetPos(*mpHuman);
        updateClimbInterpolatePos(*mpHuman);
        followCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
        if (!findClimbCapsuleError()) {
            if (mpHuman->getActionRequestPtr() != nullptr) {
                mpHuman->getActionRequestPtr()->mRequestActionReq = 25;
            }
            this->cAction::mRno3 = 1;
        }
    } else {
        this->cAction::mRno3 = 1;
    }
}

void cJob03ClimbBase::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cJob03ClimbBase::MyDTI::newInstance() const {
    return new (16u) cJob03ClimbBase;
}

const MtDTI& cJob03Custom07::getDTI() const {
    return cJob03Custom07::DTI;
}

void cJob03Custom07::init() {
    this->cHumanActBase::init();
    getCustomSkillIDAndLevelFromActNo(4102u);
    mpHuman->setCstmMotionSe(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1146u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getInputPtr()->clearBowTggle();
}

void cJob03Custom07::move() {
    // Approximate from the ELF
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    if ((mpHuman->mMotion[0].mSequence[1] & 512u) != 0) {
        mpHuman->getOcdCtrlPtr()->reqOcdApply(12292u, nObjCondition::OCD_REASON_NONE, -1.0f, 0u, nObjCollision::INV_THROUGH_TYPE_NONE);
        uHuman* t0 = mpHuman;
        if (t0->isMaster()) {
            if (t0->uDDOModel::mIsPlayer) {
                mpHuman->requestOutline(20u);
            }
        }
        if (mpHuman->mpJob03->mArrowNum_Gi != 0) {
            if (isActionMotionEnd(MOT_BASE)) {
                endAction();
            }
        } else {
            if (mpHuman->mMotion[0].getFrame() >= 78.0f) {
                endAction();
                mpHuman->requestOutline(20u);
            }
        }
    } else {
        if (mpHuman->mpJob03->mArrowNum_Gi != 0) {
            if (isActionMotionEnd(MOT_BASE)) {
                endAction();
            }
        } else {
            if (mpHuman->mMotion[0].getFrame() >= 78.0f) {
                endAction();
                mpHuman->requestOutline(20u);
            }
        }
    }
}

void cJob03Custom07::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionSe();
}

MtObject* cJob03Custom07::MyDTI::newInstance() const {
    return new (16u) cJob03Custom07;
}

const MtDTI& cJob03Custom09::getDTI() const {
    return cJob03Custom09::DTI;
}

__attribute__((weak)) void cJob03Custom09::init() {
    DDON_STUB("cJob03Custom09::init")
    /* stub */
}

void cJob03Custom09::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 0x40000001ul;
    if (!mpHuman->mMotion[0].isMotionNextEnd()) {
        return;
    }
    endActionNoSend();
}

void cJob03Custom09::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionSe();
}

MtObject* cJob03Custom09::MyDTI::newInstance() const {
    return new (16u) cJob03Custom09;
}

const MtDTI& cJob03Custom13::getDTI() const {
    return cJob03Custom13::DTI;
}

__attribute__((weak)) void cJob03Custom13::preInit() {
    DDON_STUB("cJob03Custom13::preInit")
    /* stub */
}

void cJob03Custom13::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4109u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1199u, true, 0u, -1.0f, 0.0f, 1.0f);
    mIsBtnOn = true;
}

void cJob03Custom13::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (mpHuman->isMaster()) {
        cpSequenceCtrl* pSeqCtrl = mpHuman->getSequenceCtrlPtr();
        if (pSeqCtrl != nullptr) {
            u32 t0 = pSeqCtrl->getSequenceTrg(1u, MOT_BASE);
            u32 t1 = pSeqCtrl->getSequence(1u, MOT_BASE);
            if (mIsBtnOn) {
                if ((((t0 | t1) >> 8) & 2u) != 0) {
                    mIsBtnOn = !mpHuman->mpKeyCommand->checkCustomHoldOFF(13, false);
                }
            }
            if (isActionMotionEnd(MOT_BASE)) {
                if (mpHuman->isMaster()) {
                    if (mIsBtnOn) {
                        setEndAction(4111u);
                    } else {
                        setEndAction(4110u);
                    }
                    endAction();
                }
            }
        } else {
            if (isActionMotionEnd(MOT_BASE)) {
                if (mpHuman->isMaster()) {
                    if (mIsBtnOn) {
                        setEndAction(4111u);
                    } else {
                        setEndAction(4110u);
                    }
                    endAction();
                }
            }
        }
    } else {
        if (isActionMotionEnd(MOT_BASE)) {
            if (mpHuman->isMaster()) {
                if (mIsBtnOn) {
                    setEndAction(4111u);
                } else {
                    setEndAction(4110u);
                }
                endAction();
            }
        }
    }
}

void cJob03Custom13::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

__attribute__((weak)) MtObject* cJob03Custom13::MyDTI::newInstance() const {
    DDON_STUB("cJob03Custom13::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cJob03Custom13Atk::getDTI() const {
    return cJob03Custom13Atk::DTI;
}

void cJob03Custom13Atk::init() {
    cHumanCustomBase::init();
    u32 act_no = nHuman::ACT_JOB03_CUSTOM13;
    getCustomSkillIDAndLevelFromActNo(act_no);
    setCstmResource(mCustomSkillID);
    mIsBtnOn = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            mIsBtnOn = pActParam->getParam0() == 1;
        }
    }
    mpHuman->setDDOMotion(nHuman::MOT_JOB03_CUSTOM13_ATTACK, true, 0, -1.0f, 0.0f, 1.0f);
}

void cJob03Custom13Atk::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (mpHuman->getSequenceCtrlPtr() != nullptr) {
        if (((mpHuman->getSequenceCtrlPtr()->getSequenceTrg(1u, MOT_BASE) >> 8) & 4u) != 0) {
            shlShot();
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cJob03Custom13Atk::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

__attribute__((weak)) void cJob03Custom13Atk::shlShot() {
    DDON_STUB("cJob03Custom13Atk::shlShot")
    /* stub */
}

__attribute__((weak)) MtObject* cJob03Custom13Atk::MyDTI::newInstance() const {
    DDON_STUB("cJob03Custom13Atk::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cJob03Custom14AttackBase<cHumanCustomBase>::getDTI() const {
    return cJob03Custom14AttackBase<cHumanCustomBase>::DTI;
}

void cJob03Custom14AttackBase<cHumanCustomBase>::init() {
    // Approximate from the ELF
    this->::cHumanCustomBase::init();
    this->::cHumanActBase::getCustomSkillIDAndLevelFromActNo(4112u);
    ::nHumanActUtility::setCstmResource(this->::cHumanActBase::mCustomSkillID, this->::cHumanActBase::mpHuman);
    this->mChargeLv = 1;
    if (this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr() != nullptr) {
        const cActParam* pActParam = this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr()->::cpActionManager::getActParam();
        if (pActParam != nullptr) {
            const unsigned int t0 = *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(pActParam) + 0);
            this->mFlgClimb = t0 == 1;
            this->mChargeLv = pActParam->::cActParam::getParam1();
            this->::cHumanActBase::mpHuman->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), static_cast<u32>(!(t0 == 1) ? 1211 : 1219), true, 0u, -1.0f, 0.0f, 1.0f);
            this->::cHumanActBase::mpHuman->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(1), static_cast<u32>(!(t0 == 1) ? 1210 : 1218), true, 0u, -1.0f, 0.0f, 1.0f);
            this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(0, true, static_cast<MOT_TYPE>(1), 1u, 16u);
            this->::cAction::mRno0 = 0;
        } else {
            bool t1 = this->mFlgClimb;
            this->::cHumanActBase::mpHuman->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), static_cast<u32>(!t1 ? 1211 : 1219), true, 0u, -1.0f, 0.0f, 1.0f);
            this->::cHumanActBase::mpHuman->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(1), static_cast<u32>(!t1 ? 1210 : 1218), true, 0u, -1.0f, 0.0f, 1.0f);
            this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(0, true, static_cast<MOT_TYPE>(1), 1u, 16u);
            this->::cAction::mRno0 = 0;
        }
    } else {
        bool t1 = this->mFlgClimb;
        this->::cHumanActBase::mpHuman->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), static_cast<u32>(!t1 ? 1211 : 1219), true, 0u, -1.0f, 0.0f, 1.0f);
        this->::cHumanActBase::mpHuman->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(1), static_cast<u32>(!t1 ? 1210 : 1218), true, 0u, -1.0f, 0.0f, 1.0f);
        this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(0, true, static_cast<MOT_TYPE>(1), 1u, 16u);
        this->::cAction::mRno0 = 0;
    }
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob03) + 828) = this->mChargeLv;
}

void cJob03Custom14AttackBase<cHumanCustomBase>::final() {
    this->::cHumanActBase::final();
    ::nHumanActUtility::resetCstmResource(this->::cHumanActBase::mpHuman);
    this->::cHumanActBase::mpHuman->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(1), 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    this->::cHumanActBase::mpHuman->::uDDOModel::setMotionBlendRate(1u, 0.0f);
}

const MtDTI& cJob03Custom14AttackBase<cJob03ClimbBase>::getDTI() const {
    return cJob03Custom14AttackBase<cJob03ClimbBase>::DTI;
}

void cJob03Custom14AttackBase<cJob03ClimbBase>::init() {
    // Approximate from the ELF
    this->::cHumanActEnemyClimbBase::init();
    this->::cHumanActEnemyClimbBase::setInterpolatePos4AtkAct(*this->::cHumanActBase::mpHuman, 20.0f);
    this->::cHumanActBase::getCustomSkillIDAndLevelFromActNo(4112u);
    ::nHumanActUtility::setCstmResource(this->::cHumanActBase::mCustomSkillID, this->::cHumanActBase::mpHuman);
    this->mChargeLv = 1;
    if (this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr() != nullptr) {
        const cActParam* pActParam = this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr()->::cpActionManager::getActParam();
        if (pActParam != nullptr) {
            const unsigned int t0 = *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(pActParam) + 0);
            this->mFlgClimb = t0 == 1;
            this->mChargeLv = pActParam->::cActParam::getParam1();
            this->::cHumanActBase::mpHuman->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), static_cast<u32>(!(t0 == 1) ? 1211 : 1219), true, 0u, -1.0f, 0.0f, 1.0f);
            this->::cHumanActBase::mpHuman->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(1), static_cast<u32>(!(t0 == 1) ? 1210 : 1218), true, 0u, -1.0f, 0.0f, 1.0f);
            this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(0, true, static_cast<MOT_TYPE>(1), 1u, 16u);
            this->::cAction::mRno0 = 0;
        } else {
            bool t1 = this->mFlgClimb;
            this->::cHumanActBase::mpHuman->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), static_cast<u32>(!t1 ? 1211 : 1219), true, 0u, -1.0f, 0.0f, 1.0f);
            this->::cHumanActBase::mpHuman->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(1), static_cast<u32>(!t1 ? 1210 : 1218), true, 0u, -1.0f, 0.0f, 1.0f);
            this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(0, true, static_cast<MOT_TYPE>(1), 1u, 16u);
            this->::cAction::mRno0 = 0;
        }
    } else {
        bool t1 = this->mFlgClimb;
        this->::cHumanActBase::mpHuman->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), static_cast<u32>(!t1 ? 1211 : 1219), true, 0u, -1.0f, 0.0f, 1.0f);
        this->::cHumanActBase::mpHuman->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(1), static_cast<u32>(!t1 ? 1210 : 1218), true, 0u, -1.0f, 0.0f, 1.0f);
        this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(0, true, static_cast<MOT_TYPE>(1), 1u, 16u);
        this->::cAction::mRno0 = 0;
    }
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob03) + 828) = this->mChargeLv;
}

void cJob03Custom14AttackBase<cJob03ClimbBase>::final() {
    this->::cHumanActEnemyClimbBase::final();
    this->::cHumanActBase::mpHuman->::uDDOModel::setPivotActive(false);
    ::nHumanActUtility::resetCstmResource(this->::cHumanActBase::mpHuman);
    this->::cHumanActBase::mpHuman->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(1), 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    this->::cHumanActBase::mpHuman->::uDDOModel::setMotionBlendRate(1u, 0.0f);
}

MtObject* cJob03Custom14AttackBase<cJob03ClimbBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob03Custom14AttackBase<cJob03ClimbBase>;
}

const MtDTI& cJob03Custom14LoopBase<cHumanCustomBase>::getDTI() const {
    return cJob03Custom14LoopBase<cHumanCustomBase>::DTI;
}

const MtDTI& cJob03Custom14LoopBase<cJob03ClimbBase>::getDTI() const {
    return cJob03Custom14LoopBase<cJob03ClimbBase>::DTI;
}

MtObject* cJob03Custom14LoopBase<cJob03ClimbBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob03Custom14LoopBase<cJob03ClimbBase>;
}

inline cBowAttackKick::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cBowAttackKick::MyDTI cBowAttackKick::DTI("cBowAttackKick", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cBowAttackKickBack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cBowAttackKickBack::MyDTI cBowAttackKickBack::DTI("cBowAttackKickBack", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cBowAttackKickAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cBowAttackKickAir::MyDTI cBowAttackKickAir::DTI("cBowAttackKickAir", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cBowAttackKickAirSecond::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cBowAttackKickAirSecond::MyDTI cBowAttackKickAirSecond::DTI("cBowAttackKickAirSecond", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob03ArrowReload::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob03ArrowReload::MyDTI cJob03ArrowReload::DTI("cJob03ArrowReload", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob03ArrowReloadEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob03ArrowReloadEnd::MyDTI cJob03ArrowReloadEnd::DTI("cJob03ArrowReloadEnd", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob03Custom07::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob03Custom07::MyDTI cJob03Custom07::DTI("cJob03Custom07", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob03ArrowChange::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob03ArrowChange::MyDTI cJob03ArrowChange::DTI("cJob03ArrowChange", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob03ArrowChangeAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob03ArrowChangeAir::MyDTI cJob03ArrowChangeAir::DTI("cJob03ArrowChangeAir", &::cHumanActBase::DTI, 88ul, 0u, 0u);

inline cJob03ClimbBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob03ClimbBase::MyDTI cJob03ClimbBase::DTI("cJob03ClimbBase", &::cHumanActEnemyClimbBase::DTI, 192ul, 0u, 0u);

inline cJob03ClimbAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob03ClimbAttack::MyDTI cJob03ClimbAttack::DTI("cJob03ClimbAttack", &::cJob03ClimbBase::DTI, 208ul, 0u, 0u);

inline cJob03ClimbAttackEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob03ClimbAttackEnd::MyDTI cJob03ClimbAttackEnd::DTI("cJob03ClimbAttackEnd", &::cJob03ClimbBase::DTI, 192ul, 0u, 0u);

inline cJob03Custom09::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob03Custom09::MyDTI cJob03Custom09::DTI("cJob03Custom09", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob03Custom13::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob03Custom13::MyDTI cJob03Custom13::DTI("cJob03Custom13", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob03Custom13Atk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob03Custom13Atk::MyDTI cJob03Custom13Atk::DTI("cJob03Custom13Atk", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

