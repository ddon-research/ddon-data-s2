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

MtObject* cBowAttackKick::MyDTI::newInstance() const {
    return new (16u) cBowAttackKick;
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

MtObject* cBowAttackKickBack::MyDTI::newInstance() const {
    return new (16u) cBowAttackKickBack;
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

MtObject* cBowAttackKickAir::MyDTI::newInstance() const {
    return new (16u) cBowAttackKickAir;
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

MtObject* cBowAttackKickAirSecond::MyDTI::newInstance() const {
    return new (16u) cBowAttackKickAirSecond;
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

MtObject* cJob03ArrowReload::MyDTI::newInstance() const {
    return new (16u) cJob03ArrowReload;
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

MtObject* cJob03ArrowReloadEnd::MyDTI::newInstance() const {
    return new (16u) cJob03ArrowReloadEnd;
}

void cJob03ArrowReloadEnd::preInit() {
    if (mpModel != nullptr && mpModel->isEnable() && mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (!pHm->isMaster()) {
            pHm->mpJob03->reloadEnd();
        }
    }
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

MtObject* cJob03Custom07::MyDTI::newInstance() const {
    return new (16u) cJob03Custom07;
}

void cJob03Custom07::init() {
    this->cHumanActBase::init();
    getCustomSkillIDAndLevelFromActNo(4102u);
    mpHuman->setCstmMotionSe(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1146u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getInputPtr()->clearBowTggle();
}

void cJob03Custom07::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    uModel::Motion* pMot = &mpHuman->mMotion[MOT_BASE];
    u32 seq = pMot->mSequence[nHuman::SEQ_PAGE_CANCEL_SEQ];
    if (seq & (1 << nHuman::SEQ_C_SPECIAL_0)) {
        mpHuman->getOcdCtrlPtr()->reqOcdApply(nObjCondition::OCD_HUMAN_EXPLOSIVE_ARROW, nObjCondition::OCD_REASON_NONE, -1.0f, 0, nObjCollision::INV_THROUGH_TYPE_NONE);
        if (mpHuman->isMyPlayer()) {
            mpHuman->requestOutline(sEffectExt::OUTLINE_CS_JUSTRELOAD);
        }
    }
    if (mpHuman->mpJob03->getArrowNum() != 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
    } else if (mpHuman->mMotion[MOT_BASE].getFrame() >= 78.0f) {
        endAction();
        mpHuman->requestOutline(sEffectExt::OUTLINE_CS_JUSTRELOAD);
    }
}

void cJob03Custom07::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionSe();
}

MtObject* cJob03ArrowChange::MyDTI::newInstance() const {
    return new (16u) cJob03ArrowChange;
}

void cJob03ArrowChange::init() {
    cHumanActBase::init();
    mPhase = 0;
    u32 motNo = mpHuman->getMotionNo(MOT_BASE);
    motNo &= ~0x300;
    if (mpHuman->getActMgrPtr() == nullptr) {
        endAction();
        return;
    }
    const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
    if (pActParam == nullptr) {
        endAction();
        return;
    }
    s32 WaitMot = nHuman::MOT_JOB03_ARROW_CHANGE;
    s32 BlendMot = nHuman::MOT_JOB03_ARROW_CHANGE_TOP;
    switch (motNo) {
    case nHuman::MOT_WAIT:
    case nHuman::MOT_WOMAN_WAIT:
    case nHuman::MOT_JOB_CMN_DRAWN_SWORD:
    case nHuman::MOT_JOB_CMN_PAY_SWORD:
        mpHuman->setDDOMotion(WaitMot, false, 0, 5.0f, 0.0f, 1.0f);
        break;
    default: {
        u32 motNo = 0xffff;
        f32 frame = 0.0f;
        f32 speed = 1.0f;
        uModel::Motion* pMot = &mpHuman->mMotion[MOT_BASE];
        if (pMot->getMotionNo() != 0xffff) {
            motNo = pMot->getMotionNo();
            frame = pMot->getFrame();
            speed = pMot->getSpeed();
        }
        if (motNo == nHuman::MOT_WALK || motNo == nHuman::MOT_WALK_CAUTION || motNo == nHuman::MOT_WOMAN_WALK) {
            mpHuman->setDDOMotion(nHuman::MBANK_HUMAN_JOB_CM + nHuman::MOT_WALK_CAUTION, false, 1, 5.0f, frame, speed);
        } else if (motNo == nHuman::MOT_RUN || motNo == nHuman::MOT_RUN_CAUTION || motNo == nHuman::MOT_WOMAN_RUN) {
            mpHuman->setDDOMotion(nHuman::MBANK_HUMAN_JOB_CM + nHuman::MOT_RUN_CAUTION, false, 1, 5.0f, frame, speed);
        } else {
            mpHuman->setDDOMotion(nHuman::MBANK_HUMAN_JOB_CM + nHuman::MOT_WALK_CAUTION, false, 1, -1.0f, 0.0f, 1.0f);
        }
        mpHuman->setBlendMotion(BlendMot, false, 0, 5.0f, 0.0f, 1.0f, -1.0f);
        break;
    }
    }
    mIsFirst = true;
    if (mpHuman->isMaster()) {
        mpHuman->mpJob03->changeArrowType();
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

MtObject* cJob03ArrowChangeAir::MyDTI::newInstance() const {
    return new (16u) cJob03ArrowChangeAir;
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

MtObject* cJob03ClimbBase::MyDTI::newInstance() const {
    return new (16u) cJob03ClimbBase;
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

MtObject* cJob03ClimbAttack::MyDTI::newInstance() const {
    return new (16u) cJob03ClimbAttack;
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

void cJob03ClimbAttack::move() {
    this->cJob03ClimbBase::move();
    mpHuman->mObjStatus |= 0x2020ul;
    if (this->cAction::mRno3 == 1) {
        return;
    }
    switch (this->cAction::mRno0) {
        case 0: {
            if (isActionMotionEnd(MOT_BASE)) {
                mpHuman->setDDOMotion(nHuman::MOT_JOB03_CRIMB_ATK_UP + MtRandom::getInstance().randomU32() % 3u, true, 0u, -1.0f, 0.0f, mMotionSpeed);
                this->cAction::mRno0++;
            }
            break;
        }
        case 1: {
            if (mpHuman->isMaster()) {
                bool isCancel = false;
                if (mpHuman->checkEnableMenuUIAct()) {
                    if (mpHuman->getInputPtr()->mBtnInfo.trg.attack1) {
                        if (mpHuman->getSequenceCtrlPtr()->checkSequence(2u, 1u, MOT_BASE)) {
                            mIsReserve = true;
                        }
                        if (mpHuman->getSequenceCtrlPtr()->checkSequence(1u, 1u, MOT_BASE)) {
                            isCancel = true;
                        }
                    }
                }
                if (mIsReserve || isCancel) {
                    mIsReserve = false;
                    mpHuman->setDDOMotion(nHuman::MOT_JOB03_CRIMB_ATK_UP + MtRandom::getInstance().randomU32() % 3u, true, 0u, -1.0f, 0.0f, mMotionSpeed);
                }
                if (isActionMotionEnd(MOT_BASE)) {
                    endAction();
                }
            } else {
                if (isActionMotionEnd(MOT_BASE)) {
                    mpHuman->setDDOMotion(nHuman::MOT_JOB03_CRIMB_ATK_UP + MtRandom::getInstance().randomU32() % 3u, true, 0u, -1.0f, 0.0f, 1.0f);
                }
            }
            break;
        }
        default: {
            break;
        }
    }
}

void cJob03ClimbAttack::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cJob03ClimbAttackEnd::MyDTI::newInstance() const {
    return new (16u) cJob03ClimbAttackEnd;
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

MtObject* cJob03Custom09::MyDTI::newInstance() const {
    return new (16u) cJob03Custom09;
}

void cJob03Custom09::init() {
    cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB03_CUSTOM09;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    mpHuman->setCstmMotionSe(mCustomSkillID);
    if (mpParam->getParam0() == 1) {
        MtVector3 vec = mpHuman->getFinalQuat().getDirection();
        vec = vec.normalizeFast();
        mpHuman->setFinalDir(vec, 3.14159274f);
    }
    f32 invincibleTime;
    if (mSkillLv < nHuman::HM_SKILL_LV_06) {
        mpHuman->setDDOMotion(nHuman::MOT_JOB03_CUSTOM09_LV1, true, 0, -1.0f, 0.0f, 1.0f);
        invincibleTime = mpHuman->getJobAdjustParam(39);
    } else {
        mpHuman->setDDOMotion(nHuman::MOT_JOB03_CUSTOM09_LV2, true, 0, -1.0f, 0.0f, 1.0f);
        invincibleTime = mpHuman->getJobAdjustParam(40);
    }
    nHumanActUtility::setInvincibleTime(*mpHuman, invincibleTime, true);
    mpHuman->getInputPtr()->clearBowTggle();
    mpHuman->setPawnEscapeInvincible();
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

MtObject* cJob03Custom13::MyDTI::newInstance() const {
    return new (16u) cJob03Custom13;
}

void cJob03Custom13::preInit() {
    cAction::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (!mpModel->isHuman() || !mpModel->isPlayer()) {
        return;
    }
    uHuman* pHuman = static_cast<uHuman*>(mpModel);
    if (pHuman->isMaster()) {
        MtVector3 base_vec = nDDOMath::getVectorFromAngle(pHuman->getAngle().y);
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
        if (pCamera != nullptr) {
            base_vec = pCamera->getTargetPos() - pCamera->getCameraPos();
        }
        f32 ang_y = nDDOMath::getAngleFromVector(base_vec);
        pHuman->mpRotateCtrl->setFinalAngleY(ang_y, -1.0f);
    }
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

MtObject* cJob03Custom13Atk::MyDTI::newInstance() const {
    return new (16u) cJob03Custom13Atk;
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

void cJob03Custom13Atk::shlShot() {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->mpJob03 == nullptr) {
        return;
    }
    if (mpHuman->getShlShotCtrlPtr() == nullptr) {
        return;
    }
    if (mpHuman->getOcdCtrlPtr() == nullptr) {
        return;
    }
    
    nHuman::HM_SKILL_LV cs07_skillLv = mpHuman->getCustomSkillLv(nHuman::CUSTOM_SKILL_ID_07);
    bool isExplode = (cs07_skillLv > nHuman::HM_SKILL_LV_NONE) & mpHuman->getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_HUMAN_EXPLOSIVE_ARROW);
    
    u32 use_num = 1;
    mpHuman->mpJob03->useSpecialArrow(use_num);
    mpHuman->mpJob03->shotArrow(use_num);
    
    uWeapon* pWpn = nullptr;
    if (mpHuman->mpEquip != nullptr) {
        pWpn = mpHuman->mpEquip->getWeapon(cpEquip::WEAPON_MAIN);
    }
    
    MtVector3 pos;
    MtVector3 vec = MtVector3::Zero;
    if (pWpn != nullptr) {
        uModel::Joint* pWpJnt = pWpn->getJointFromNo(0u);
        if (pWpJnt != nullptr) {
            vec = pWpJnt->mWmat.m[0].normalizeFast() * -1.0f;
            pos = pWpJnt->mWmat.m[3];
        } else {
            pos = pWpn->getWorldMatrix(-1).m[3];
        }
    } else {
        uModel::Joint* pjnt = mpHuman->getJointFromNo(8u);
        if (pjnt != nullptr) {
            vec = pjnt->mWmat.m[0].normalizeFast() * -1.0f;
        }
        pjnt = mpHuman->getJointFromNo(12u);
        if (pjnt != nullptr) {
            pos = pjnt->mWmat.m[3];
        } else {
            pos = mpHuman->getWorldMatrix(-1).m[3];
        }
    }
    
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mPos = pos;
    info.mDirection = vec;
    info.mShotGroup = 14;
    info.mShotIndex = 0;
    if (mIsBtnOn) {
        if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
            info.mShotIndex = 3;
        } else {
            info.mShotIndex = 1;
        }
    } else {
        if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
            info.mShotIndex = 2;
        } else {
            info.mShotIndex = 0;
        }
    }
    if (isExplode) {
        info.mShotIndex += 4;
    }
    mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
}

void cJob03Custom13Atk::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob03Custom14LoopBase<cHumanCustomBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob03Custom14LoopBase<cHumanCustomBase>;
}

MtObject* cJob03Custom14LoopBase<cJob03ClimbBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob03Custom14LoopBase<cJob03ClimbBase>;
}

MtObject* cJob03Custom14AttackBase<cHumanCustomBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob03Custom14AttackBase<cHumanCustomBase>;
}

MtObject* cJob03Custom14AttackBase<cJob03ClimbBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob03Custom14AttackBase<cJob03ClimbBase>;
}

const MtDTI& cJob03Custom13::getDTI() const {
    return cJob03Custom13::DTI;
}

const MtDTI& cJob03Custom13Atk::getDTI() const {
    return cJob03Custom13Atk::DTI;
}

const MtDTI& cBowAttackKick::getDTI() const {
    return cBowAttackKick::DTI;
}

const MtDTI& cBowAttackKickBack::getDTI() const {
    return cBowAttackKickBack::DTI;
}

const MtDTI& cBowAttackKickAir::getDTI() const {
    return cBowAttackKickAir::DTI;
}

const MtDTI& cBowAttackKickAirSecond::getDTI() const {
    return cBowAttackKickAirSecond::DTI;
}

const MtDTI& cJob03ArrowReload::getDTI() const {
    return cJob03ArrowReload::DTI;
}

const MtDTI& cJob03ArrowReloadEnd::getDTI() const {
    return cJob03ArrowReloadEnd::DTI;
}

const MtDTI& cJob03Custom07::getDTI() const {
    return cJob03Custom07::DTI;
}

const MtDTI& cJob03ArrowChange::getDTI() const {
    return cJob03ArrowChange::DTI;
}

const MtDTI& cJob03ArrowChangeAir::getDTI() const {
    return cJob03ArrowChangeAir::DTI;
}

const MtDTI& cJob03ClimbBase::getDTI() const {
    return cJob03ClimbBase::DTI;
}

const MtDTI& cJob03ClimbAttack::getDTI() const {
    return cJob03ClimbAttack::DTI;
}

const MtDTI& cJob03ClimbAttackEnd::getDTI() const {
    return cJob03ClimbAttackEnd::DTI;
}

const MtDTI& cJob03Custom09::getDTI() const {
    return cJob03Custom09::DTI;
}

const MtDTI& cJob03Custom14AttackBase<cJob03ClimbBase>::getDTI() const {
    return cJob03Custom14AttackBase<cJob03ClimbBase>::DTI;
}

void cJob03Custom14AttackBase<cJob03ClimbBase>::init() {
    cJob03ClimbBase::init();
    u32 ActNo = nHuman::ACT_JOB03_CUSTOM14;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    nHumanActUtility::setCstmResource(mCustomSkillID, mpHuman);
    mChargeLv = 1;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            mFlgClimb = pActParam->getParam0() == 1;
            mChargeLv = pActParam->getParam1();
        }
    }
    u32 mot_no_up = nHuman::MOT_JOB03_CUSTOM14_CLIMB_SHOOT_UP;
    u32 mot_no_dn = nHuman::MOT_JOB03_CUSTOM14_CLIMB_SHOOT_DN;
    if (!mFlgClimb) {
        mot_no_up = nHuman::MOT_JOB03_CUSTOM14_LAND_SHOOT_UP;
        mot_no_dn = nHuman::MOT_JOB03_CUSTOM14_LAND_SHOOT_DN;
    }
    mpHuman->setDDOMotion(MOT_BASE, mot_no_dn, true, 0, -1.0f, 0.0f, 1.0f);
    mpHuman->setDDOMotion(MOT_BLEND1, mot_no_up, true, 0, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BLEND1, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    mRno0 = 0;
    mpHuman->mpJob03->setCS14BeforeChargeLv(mChargeLv);
}

void cJob03Custom14AttackBase<cJob03ClimbBase>::move() {
    cJob03ClimbBase::move();
    if (mFlgClimb) {
        mpModel->mObjStatus |= 0x20;
        mpModel->mObjStatus |= 0x2000;
    } else {
        mpModel->mObjStatus |= 1;
        mpModel->mObjStatus |= 0x2000;
    }
    if (mRno3 != 1) {
        switch (mRno0) {
        case 0:
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 0) {
                shlShot();
                mRno0++;
            }
            break;
        }
        if (isActionMotionEnd(MOT_BASE)) {
            endActionNoSend();
        }
    }
}

void cJob03Custom14AttackBase<cJob03ClimbBase>::final() {
    this->::cHumanActEnemyClimbBase::final();
    this->::cHumanActBase::mpHuman->::uDDOModel::setPivotActive(false);
    ::nHumanActUtility::resetCstmResource(this->::cHumanActBase::mpHuman);
    this->::cHumanActBase::mpHuman->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(1), 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    this->::cHumanActBase::mpHuman->::uDDOModel::setMotionBlendRate(1u, 0.0f);
}

void cJob03Custom14AttackBase<cJob03ClimbBase>::shlShot() {
    if (!mpHuman) {
        return;
    }
    if (!mpHuman->mpJob03) {
        return;
    }
    if (!mpHuman->getShlShotCtrlPtr()) {
        return;
    }
    if (!mpHuman->getOcdCtrlPtr()) {
        return;
    }
    u32 use_num_sp = 1;
    u32 use_num_eq = mpHuman->mpJob03->getArrowNum();
    mpHuman->mpJob03->useSpecialArrow(use_num_sp);
    mpHuman->mpJob03->shotArrow(use_num_eq);
    uWeapon* pWpn = mpHuman->mpEquip ? mpHuman->mpEquip->getWeapon(0) : nullptr;
    MtVector3 pos(MtVector3::Zero);
    MtVector3 vec(MtVector3::Zero);
    if (pWpn) {
        uModel::Joint* pWpJnt = pWpn->getJointFromNo(0);
        if (pWpJnt) {
            vec = pWpJnt->mWmat.m[0].normalizeFast() * -1.0f;
            pos = pWpJnt->mWmat.m[3];
        } else {
            pos = pWpn->getWorldMatrix(-1).m[3];
        }
    } else {
        uModel::Joint* pjnt = mpHuman->getJointFromNo(8);
        if (pjnt) {
            vec = pjnt->mWmat.m[0].normalizeFast() * -1.0f;
        }
        pjnt = mpHuman->getJointFromNo(12);
        if (pjnt) {
            pos = pjnt->mWmat.m[3];
        } else {
            pos = mpHuman->getWorldMatrix(-1).m[3];
        }
    }
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mPos = pos;
    info.mDirection = vec;
    info.mShotGroup = 15;
    info.mShotIndex = 0;
    u32 index_arrow;
    if (use_num_eq >= 31) {
        info.mShotIndex = mFlgClimb ? 13 : 6;
        index_arrow = 6;
    } else if (use_num_eq >= 26) {
        info.mShotIndex = mFlgClimb ? 12 : 5;
        index_arrow = 6;
    } else if (use_num_eq >= 21) {
        info.mShotIndex = mFlgClimb ? 11 : 4;
        index_arrow = 5;
    } else if (use_num_eq >= 16) {
        info.mShotIndex = mFlgClimb ? 10 : 3;
        index_arrow = 5;
    } else if (use_num_eq >= 11) {
        info.mShotIndex = mFlgClimb ? 9 : 2;
        index_arrow = 5;
    } else if (use_num_eq >= 6) {
        info.mShotIndex = mFlgClimb ? 8 : 1;
        index_arrow = 4;
    } else {
        info.mShotIndex = mFlgClimb ? 7 : 0;
        index_arrow = 4;
    }
    mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
    sEffectExt::EfcParam param;
    param.setParent(mpHuman, -1);
    u32 index = 0;
    u32 se_index = 101;
    switch (mChargeLv) {
    case 1: index = 0; se_index = 101; break;
    case 2: index = 1; se_index = 102; break;
    case 3: index = 2; se_index = 103; break;
    case 4: index = 3; se_index = 104; break;
    }
    rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(mpHuman->getCustomEffectEpvIndex(mCustomSkillID)));
    if (pEpv) {
        static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 0, index, param, mpHuman);
        static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 0, index_arrow, param, mpHuman);
    }
    if (mpHuman->mpMotionSe) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(2), se_index, mpHuman, pos);
    }
}

const MtDTI& cJob03Custom14AttackBase<cHumanCustomBase>::getDTI() const {
    return cJob03Custom14AttackBase<cHumanCustomBase>::DTI;
}

void cJob03Custom14AttackBase<cHumanCustomBase>::init() {
    cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB03_CUSTOM14;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    nHumanActUtility::setCstmResource(mCustomSkillID, mpHuman);
    mChargeLv = 1;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            mFlgClimb = pActParam->getParam0() == 1;
            mChargeLv = pActParam->getParam1();
        }
    }
    u32 mot_no_up = nHuman::MOT_JOB03_CUSTOM14_CLIMB_SHOOT_UP;
    u32 mot_no_dn = nHuman::MOT_JOB03_CUSTOM14_CLIMB_SHOOT_DN;
    if (!mFlgClimb) {
        mot_no_up = nHuman::MOT_JOB03_CUSTOM14_LAND_SHOOT_UP;
        mot_no_dn = nHuman::MOT_JOB03_CUSTOM14_LAND_SHOOT_DN;
    }
    mpHuman->setDDOMotion(MOT_BASE, mot_no_dn, true, 0, -1.0f, 0.0f, 1.0f);
    mpHuman->setDDOMotion(MOT_BLEND1, mot_no_up, true, 0, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BLEND1, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    mRno0 = 0;
    mpHuman->mpJob03->setCS14BeforeChargeLv(mChargeLv);
}

void cJob03Custom14AttackBase<cHumanCustomBase>::move() {
    cHumanCustomBase::move();
    if (mFlgClimb) {
        mpModel->mObjStatus |= 0x20;
        mpModel->mObjStatus |= 0x2000;
    } else {
        mpModel->mObjStatus |= 1;
        mpModel->mObjStatus |= 0x2000;
    }
    if (mRno3 != 1) {
        switch (mRno0) {
        case 0:
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 0) {
                shlShot();
                mRno0++;
            }
            break;
        }
        if (isActionMotionEnd(MOT_BASE)) {
            endActionNoSend();
        }
    }
}

void cJob03Custom14AttackBase<cHumanCustomBase>::final() {
    this->::cHumanActBase::final();
    ::nHumanActUtility::resetCstmResource(this->::cHumanActBase::mpHuman);
    this->::cHumanActBase::mpHuman->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(1), 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    this->::cHumanActBase::mpHuman->::uDDOModel::setMotionBlendRate(1u, 0.0f);
}

__attribute__((weak)) void cJob03Custom14AttackBase<cHumanCustomBase>::shlShot() {
    DDON_STUB("cJob03Custom14AttackBase<cHumanCustomBase>::shlShot")
    /* stub */
}

const MtDTI& cJob03Custom14LoopBase<cJob03ClimbBase>::getDTI() const {
    return cJob03Custom14LoopBase<cJob03ClimbBase>::DTI;
}

void cJob03Custom14LoopBase<cJob03ClimbBase>::init() {
    cJob03ClimbBase::init();
    u32 ActNo = nHuman::ACT_JOB03_CUSTOM14;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    nHumanActUtility::setCstmResource(mCustomSkillID, mpHuman);
    bool clear_renda_info = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            mFlgClimb = pActParam->getParam0() == 1;
            mCatchAction = pActParam->getParam1() == 1;
            clear_renda_info = pActParam->getParam2() == 1;
        }
    }
    u32 action_no = mpActMgr->getActionNo();
    switch (action_no) {
    case nHuman::ACT_JOB03_CUSTOM14:
        setEndAction(nHuman::ACT_JOB03_CUSTOM14_CATCH_FAILD);
        break;
    case nHuman::ACT_JOB03_CUSTOM14_CATCH_WAIT:
        setEndAction(nHuman::ACT_JOB03_CUSTOM14_CATCH_FAILD);
        mSyncTimer = 60.0f;
        break;
    }
    if (clear_renda_info) {
        mpHuman->mpJob03->clearCS14RendaInfo();
    }
    mWazaTimeMax = mpHuman->getJobAdjustParam(73);
    mWazaTime = 0.0f;
    if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
        mMaxLevel = 3;
        mNeedCount = static_cast<u32>(mpHuman->getJobAdjustParam(72));
    } else {
        mMaxLevel = 2;
        mNeedCount = static_cast<u32>(mpHuman->getJobAdjustParam(71));
    }
    mRno0 = 0;
    mRno1 = 0;
    mRestartRenda = -1;
    mBtnInfo = nHumanActUtility::getRendaCustomBtnInfo(mCustomSkillID, mpHuman);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    mRendaStart = false;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT1);
    mTurnStart = false;
    if (!mFlgClimb) {
        mpHuman->setTurnUpperEnable(true);
        mpHuman->setTurnUpperSpeed(mpHuman->getJobAdjustParam(76) * 0.0174532942f);
    }
    mTurnResult = mpHuman->getWorldMatrix(-1).m[2].normalizeFast();
    mpHuman->mpJob03->setCS14BowStance(true);
    if (!clear_renda_info) {
        mRendaStart = mpHuman->mpJob03->getCS14StartRenda();
        mTurnStart = mpHuman->mpJob03->getCS14StartTurn();
        mRno0 = mpHuman->mpJob03->getCS14RendaLv();
        mWazaTime = mpHuman->mpJob03->getCS14RendaRemainTime();
        mRestartRenda = mpHuman->mpJob03->getCS14RendaCount();
    }
    setLoopMotion(mRno0);
    mpHuman->mpJob03->setCS14BeforeChargeLv(-1);
}

__attribute__((weak)) void cJob03Custom14LoopBase<cJob03ClimbBase>::move() {
    DDON_STUB("cJob03Custom14LoopBase<cJob03ClimbBase>::move")
    /* stub */
}

void cJob03Custom14LoopBase<cJob03ClimbBase>::final() {
    cJob03ClimbBase::final();
    mpHuman->mpJob03->updateCS14RendaInfo(mRendaStart, mTurnStart, mRno0, mpHuman->getInputPtr()->mRendaInfo.getNowRendaCount(), mWazaTime);
    if (mpHuman->isMaster()) {
        mpHuman->getInputPtr()->endRendaCheck();
    }
    if (!mFlgClimb) {
        mpHuman->setTurnUpperEnable(false);
        mpHuman->clearTurnUpperInfo();
        mpHuman->setFinalDir(mTurnResult, -1.0f);
    }
    mpHuman->mpJob03->setCS14BowStance(false);
    u32 act_no = mpHuman->getActMgrPtr()->getRequestActionNo();
    bool reset_upper = true;
    switch (act_no) {
    case nHuman::ACT_JOB03_CUSTOM14_CATCH_WAIT:
    case nHuman::ACT_JOB03_CUSTOM14_CATCH_SUCCESS:
    case nHuman::ACT_JOB03_CUSTOM14_CATCH_LOOP:
    case nHuman::ACT_JOB03_CUSTOM14_CATCH_FAILD:
    case nHuman::ACT_JOB03_CUSTOM14_CATCH_END_LOOP:
        reset_upper = false;
        break;
    }
    if (reset_upper) {
        mpHuman->setDDOMotion(MOT_BLEND1, 0xFFFF, true, 0, -1.0f, 0.0f, 1.0f);
        mpHuman->setMotionBlendRate(MOT_BLEND1, 0.0f);
        if (mpHuman->mpMotionSe != nullptr) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(2), 111, mpHuman, mpHuman, -1);
        }
        if (mpHuman->isMyPlayer()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->gaugeSkillRendaEnd();
        }
    }
    nHumanActUtility::resetCstmResource(mpHuman);
}

const MtDTI& cJob03Custom14LoopBase<cHumanCustomBase>::getDTI() const {
    return cJob03Custom14LoopBase<cHumanCustomBase>::DTI;
}

void cJob03Custom14LoopBase<cHumanCustomBase>::init() {
    cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB03_CUSTOM14;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    nHumanActUtility::setCstmResource(mCustomSkillID, mpHuman);
    bool clear_renda_info = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            mFlgClimb = pActParam->getParam0() == 1;
            mCatchAction = pActParam->getParam1() == 1;
            clear_renda_info = pActParam->getParam2() == 1;
        }
    }
    u32 action_no = mpActMgr->getActionNo();
    switch (action_no) {
    case nHuman::ACT_JOB03_CUSTOM14:
        setEndAction(nHuman::ACT_JOB03_CUSTOM14_CATCH_FAILD);
        break;
    case nHuman::ACT_JOB03_CUSTOM14_CATCH_WAIT:
        setEndAction(nHuman::ACT_JOB03_CUSTOM14_CATCH_FAILD);
        mSyncTimer = 60.0f;
        break;
    }
    if (clear_renda_info) {
        mpHuman->mpJob03->clearCS14RendaInfo();
    }
    mWazaTimeMax = mpHuman->getJobAdjustParam(73);
    mWazaTime = 0.0f;
    if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
        mMaxLevel = 3;
        mNeedCount = static_cast<u32>(mpHuman->getJobAdjustParam(72));
    } else {
        mMaxLevel = 2;
        mNeedCount = static_cast<u32>(mpHuman->getJobAdjustParam(71));
    }
    mRno0 = 0;
    mRno1 = 0;
    mRestartRenda = -1;
    mBtnInfo = nHumanActUtility::getRendaCustomBtnInfo(mCustomSkillID, mpHuman);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    mRendaStart = false;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT1);
    mTurnStart = false;
    if (!mFlgClimb) {
        mpHuman->setTurnUpperEnable(true);
        mpHuman->setTurnUpperSpeed(mpHuman->getJobAdjustParam(76) * 0.0174532942f);
    }
    mTurnResult = mpHuman->getWorldMatrix(-1).m[2].normalizeFast();
    mpHuman->mpJob03->setCS14BowStance(true);
    if (!clear_renda_info) {
        mRendaStart = mpHuman->mpJob03->getCS14StartRenda();
        mTurnStart = mpHuman->mpJob03->getCS14StartTurn();
        mRno0 = mpHuman->mpJob03->getCS14RendaLv();
        mWazaTime = mpHuman->mpJob03->getCS14RendaRemainTime();
        mRestartRenda = mpHuman->mpJob03->getCS14RendaCount();
    }
    setLoopMotion(mRno0);
    mpHuman->mpJob03->setCS14BeforeChargeLv(-1);
}

__attribute__((weak)) void cJob03Custom14LoopBase<cHumanCustomBase>::move() {
    DDON_STUB("cJob03Custom14LoopBase<cHumanCustomBase>::move")
    /* stub */
}

void cJob03Custom14LoopBase<cHumanCustomBase>::final() {
    cHumanActBase::final();
    mpHuman->mpJob03->updateCS14RendaInfo(mRendaStart, mTurnStart, mRno0, mpHuman->getInputPtr()->mRendaInfo.getNowRendaCount(), mWazaTime);
    if (mpHuman->isMaster()) {
        mpHuman->getInputPtr()->endRendaCheck();
    }
    if (!mFlgClimb) {
        mpHuman->setTurnUpperEnable(false);
        mpHuman->clearTurnUpperInfo();
        mpHuman->setFinalDir(mTurnResult, -1.0f);
    }
    mpHuman->mpJob03->setCS14BowStance(false);
    u32 act_no = mpHuman->getActMgrPtr()->getRequestActionNo();
    bool reset_upper = true;
    switch (act_no) {
    case nHuman::ACT_JOB03_CUSTOM14_CATCH_WAIT:
    case nHuman::ACT_JOB03_CUSTOM14_CATCH_SUCCESS:
    case nHuman::ACT_JOB03_CUSTOM14_CATCH_LOOP:
    case nHuman::ACT_JOB03_CUSTOM14_CATCH_FAILD:
    case nHuman::ACT_JOB03_CUSTOM14_CATCH_END_LOOP:
        reset_upper = false;
        break;
    }
    if (reset_upper) {
        mpHuman->setDDOMotion(MOT_BLEND1, 0xFFFF, true, 0, -1.0f, 0.0f, 1.0f);
        mpHuman->setMotionBlendRate(MOT_BLEND1, 0.0f);
        if (mpHuman->mpMotionSe != nullptr) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(2), 111, mpHuman, mpHuman, -1);
        }
        if (mpHuman->isMyPlayer()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->gaugeSkillRendaEnd();
        }
    }
    nHumanActUtility::resetCstmResource(mpHuman);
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

