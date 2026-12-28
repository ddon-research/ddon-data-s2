// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cOcdBadStatusHuman.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "cAction.h"
#include "cBlowShrinkInfo.h"
#include "cChildRegionStatus.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cDelegate.h"
#include "cHumanAction.h"
#include "cNetGameServer.h"
#include "cOcdBadStatus.h"
#include "cOcdBase.h"
#include "cOcdInfo.h"
#include "cParentRegionStatus.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
#include "cpDDMrlMgr.h"
#include "cpEffectStatusManager.h"
#include "cpHmHeadCtrl.h"
#include "cpHpDamageCtrl.h"
#include "cpHugeble.h"
#include "cpInput.h"
#include "cpJob04.h"
#include "cpKeyCommand.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpShakeCtrl.h"
#include "cpVibration.h"
#include "cpWorkRate.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uControl.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void nOcdHumanUtil::cLeverGachaChecker::startupLeverGacha(s32 count, uDDOModel& Owner) {
    if (!Owner.isMaster()) {
        return;
    }
    Owner.getInputPtr()->initLeverGacha(count);
}

bool nOcdHumanUtil::cLeverGachaChecker::checkSuccess(uDDOModel& Owner) {
    if (Owner.isMaster()) {
        if (Owner.getInputPtr()->checkLeverGacha()) {
            if (mpCallbackOwner != nullptr) {
                if (mpCallback != static_cast<nOcdHumanUtil::cLeverGachaChecker::LEVER_GACHA_NOTICE>(0)) {
                    (mpCallbackOwner->*mpCallback)();
                }
            }
        }
        return Owner.getInputPtr()->isLeverGachaSuccess();
    } else {
        return false;
    }
}

MtObject* cOcdStunHuman::MyDTI::newInstance() const {
    return new (16u) cOcdStunHuman;
}

void cOcdStunHuman::init(bool initFlag) {
    cOcdStun::init(initFlag);
    if (!mpModel->isHumanEnemy()) {
        mpModel->setTouchType(nDDOModel::TOUCH_OCD_RESCUE_STUN);
    }
    if (mpModel->isMaster()) {
        s32 gachaNum = 1;
        if (mpModel->isHuman()) {
            uHuman* pHm = static_cast<uHuman*>(mpModel);
            pHm->cancelAutoRun();
            gachaNum = static_cast<s32>(pHm->getComAdjustParam(69));
            if (pHm->mpKeyCommand != nullptr && pHm->mpKeyCommand->isActive()) {
                pHm->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_OCD);
            }
        }
        mLeverGachaChecker.startupLeverGacha(gachaNum, *mpModel);
        mLeverGachaChecker.setLeverGachaNoticeCallback(this, &cOcdStunHuman::callLeverGacha);
    }
    mRno = 0;
    mMotSpeedCtrl.reset(*mpModel);
    mIsFirstEnd = false;
}

void cOcdStunHuman::callLeverGacha() {
    uDDOModel* t0 = mpModel;
    if (!t0->mIsHuman) {
        return;
    }
    cpActionManager* t2 = t0->getActMgrPtr();
    u32 actNo = t2->getActionNo();
    if (actNo != 155) {
        return;
    }
    uDDOModel* t4 = mpModel;
    s32 t5 = mMotSpeedCtrl.mGachaCount;
    mMotSpeedCtrl.mGachaCount = t5 + 1;
    if (t5 > 1) {
        mMotSpeedCtrl.mIsSpeedUp = true;
        mMotSpeedCtrl.mSpeedUpTimer = 30.0f;
        f32 t6 = mMotSpeedCtrl.mMotSpeed;
        float t7 = 0.1f;
        mMotSpeedCtrl.mMotSpeed = t6 + t7;
        if (t4->mIsHuman) {
            f32 t10 = static_cast<uHuman*>(t4)->getComAdjustParam(94u);
            f32 t11 = mMotSpeedCtrl.mMotSpeed;
            if (t11 >= t10) {
                mMotSpeedCtrl.mMotSpeed = t10;
            }
        } else {
            float t12 = 5.0f;
            if (mMotSpeedCtrl.mMotSpeed >= t12) {
                mMotSpeedCtrl.mMotSpeed = t12;
            }
        }
    }
}

void cOcdStunHuman::move() {
    cOcdStun::move();
    if (mpModel != nullptr && mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm->mpKeyCommand != nullptr && pHm->mpKeyCommand->isActive()) {
            pHm->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_OCD);
        }
    }
    switch (mRno) {
    case 0:
        if (mpModel == nullptr || !mLeverGachaChecker.checkSuccess(*mpModel)) {
            break;
        }
        mRno++;
    case 1:
        if (mpModel != nullptr) {
            cpOcdCtrl* pOcdCtrl = mpModel->getOcdCtrl();
            if (pOcdCtrl != nullptr) {
                pOcdCtrl->reqOcdCure(nObjCondition::OCD_BAD_FAINT);
            }
        }
        break;
    }
    if (mIsFirstEnd) {
        if (mpModel != nullptr && mpModel->isHuman()) {
            uHuman* pHm = static_cast<uHuman*>(mpModel);
            pHm->checkOcdActConsistency(nObjCondition::OCD_BAD_FAINT);
        }
    }
    mIsFirstEnd = true;
    if (mpModel != nullptr) {
        if (mpModel->getActMgrPtr()->getActionNo() == nHuman::ACT_STUN) {
            mMotSpeedCtrl.update(*mpModel);
        } else {
            mMotSpeedCtrl.reset(*mpModel);
        }
    }
}

void cOcdStunHuman::final() {
    cOcdStun::final();
    mMotSpeedCtrl.reset(*mpModel);
    if (mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm->mpKeyCommand != nullptr && pHm->mpKeyCommand->isActive()) {
            pHm->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_OCD);
        }
    }
    mpModel->clearTouchType(nDDOModel::TOUCH_OCD_RESCUE_STUN);
}

MtObject* cOcdSlowHuman::MyDTI::newInstance() const {
    return new (16u) cOcdSlowHuman;
}

void cOcdSlowHuman::init(bool initFlag) {
    this->cOcdSlow::init(initFlag);
}

void cOcdSlowHuman::move() {
    this->cOcdSlow::move();
}

void cOcdSlowHuman::final() {
    this->cOcdSlow::final();
}

MtObject* cOcdSleepHuman::MyDTI::newInstance() const {
    return new (16u) cOcdSleepHuman;
}

void cOcdSleepHuman::init(bool initFlag) {
    this->cOcdSleep::init(initFlag);
    mpNode = nullptr;
    if (((static_cast<unsigned long>(*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(mpModel) + 8040)) >> 8) & 4ul) == 0) {
        mpNode = mpModel->getObjCollisionPtr()->createNodeFromIndex(15u, 9, false, 0xFFFFFFFFu);
    }
    unsigned short v0_0 = *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(mpModel) + 8040);
    uDDOModel* v0_3 = mpModel;
    if ((v0_0 & 16) != 0) {
        static_cast<uHuman*>(v0_3)->cancelAutoRun();
        uHuman* pHm = static_cast<uHuman*>(v0_3);
        if (pHm->mpKeyCommand != nullptr) {
            if (pHm->mpKeyCommand->isActive()) {
                pHm->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_OCD);
            }
        }
    }
    if (!mpModel->mIsHumanEnemy) {
        mpModel->mTouchType = nDDOModel::TOUCH_OCD_RESCUE_SLEEP;
    }
    mIsFirstEnd = false;
}

void cOcdSleepHuman::move() {
    mpModel->mObjStatus |= nDDOModel::SEQ_OST_FREE04;
    cOcdSleep::move();
    if (mpModel != nullptr && mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm->mpKeyCommand != nullptr && pHm->mpKeyCommand->isActive()) {
            pHm->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_OCD);
        }
    }
    if (mIsFirstEnd) {
        if (mpModel->isHuman()) {
            uHuman* pHm = static_cast<uHuman*>(mpModel);
            pHm->checkOcdActConsistency(nObjCondition::OCD_BAD_SLEEP);
        }
    }
    mIsFirstEnd = true;
}

void cOcdSleepHuman::final() {
    cOcdSleep::final();
    mpModel->clearTouchType(nDDOModel::TOUCH_OCD_RESCUE_SLEEP);
    if (mpNode != nullptr) {
        mpModel->getObjCollisionPtr()->killNode(mpNode);
    }
    if (mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm->mpKeyCommand != nullptr && pHm->mpKeyCommand->isActive()) {
            pHm->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_OCD);
        }
    }
}

MtObject* cOcdWetHuman::MyDTI::newInstance() const {
    return new (16u) cOcdWetHuman;
}

void cOcdWetHuman::multiInit(bool initFlag) {
    this->cOcdBase::multiInit(initFlag);
    if (!initFlag) {
        return;
    }
    uDDOModel* t0 = mpModel;
    if (t0->isMaster()) {
        if (t0->mIsPlayer) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->sendBadStatusNotice(4101u);
            mpModel->getOcdCtrlPtr()->reqOcdCure(12291u);
        } else {
            if (mpModel->isMaster()) {
                mpModel->getOcdCtrlPtr()->reqOcdCure(12291u);
            }
        }
    } else {
        if (mpModel->isMaster()) {
            mpModel->getOcdCtrlPtr()->reqOcdCure(12291u);
        }
    }
}

void cOcdWetHuman::init(bool initFlag) {
    this->cOcdWet::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 != nullptr) {
        t0->calcStatus(255u);
    }
    if (!initFlag) {
        return;
    }
    uDDOModel* t1 = mpModel;
    if (t1->isMaster()) {
        if (t1->mIsPlayer) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->sendBadStatusNotice(4101u);
            mpModel->getOcdCtrlPtr()->reqOcdCure(12291u);
        } else {
            if (mpModel->isMaster()) {
                mpModel->getOcdCtrlPtr()->reqOcdCure(12291u);
            }
        }
    } else {
        if (mpModel->isMaster()) {
            mpModel->getOcdCtrlPtr()->reqOcdCure(12291u);
        }
    }
}

void cOcdWetHuman::final() {
    this->cOcdWet::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdBadOilHuman::MyDTI::newInstance() const {
    return new (16u) cOcdBadOilHuman;
}

void cOcdBadOilHuman::multiInit(bool initFlag) {
    this->cOcdBase::multiInit(initFlag);
    if (!initFlag) {
        return;
    }
    if (mpOcdCtrl == nullptr) {
        return;
    }
    if (!mpOcdCtrl->isOcdActive(12291u)) {
        return;
    }
    mpOcdCtrl->reqOcdApply(4108u, nObjCondition::OCD_REASON_NONE, -1.0f, 0u, nObjCollision::INV_THROUGH_TYPE_NONE);
    mpOcdCtrl->reqOcdCure(12291u);
    uDDOModel* t0 = mpModel;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->mIsPlayer) {
        return;
    }
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->sendBadStatusNotice(4102u);
}

void cOcdBadOilHuman::init(bool initFlag) {
    this->cOcdBadOil::init(initFlag);
    if (initFlag) {
        if (mpOcdCtrl != nullptr) {
            if (mpOcdCtrl->isOcdActive(12291u)) {
                mpOcdCtrl->reqOcdApply(4108u, nObjCondition::OCD_REASON_NONE, -1.0f, 0u, nObjCollision::INV_THROUGH_TYPE_NONE);
                mpOcdCtrl->reqOcdCure(12291u);
                uDDOModel* t0 = mpModel;
                if (t0->isMaster()) {
                    if (t0->mIsPlayer) {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->sendBadStatusNotice(4102u);
                        cContextPlayerInfo* t1 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
                        if (t1 != nullptr) {
                            t1->calcStatus(255u);
                        }
                    } else {
                        cContextPlayerInfo* t1 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
                        if (t1 != nullptr) {
                            t1->calcStatus(255u);
                        }
                    }
                } else {
                    cContextPlayerInfo* t1 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
                    if (t1 != nullptr) {
                        t1->calcStatus(255u);
                    }
                }
            } else {
                cContextPlayerInfo* t1 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
                if (t1 != nullptr) {
                    t1->calcStatus(255u);
                }
            }
        } else {
            cContextPlayerInfo* t1 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
            if (t1 != nullptr) {
                t1->calcStatus(255u);
            }
        }
    } else {
        cContextPlayerInfo* t1 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
        if (t1 != nullptr) {
            t1->calcStatus(255u);
        }
    }
}

void cOcdBadOilHuman::final() {
    this->cOcdBadOil::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdSealHuman::MyDTI::newInstance() const {
    return new (16u) cOcdSealHuman;
}

void cOcdSealHuman::init(bool initFlag) {
    this->cOcdSeal::init(initFlag);
    if (!mpModel->mIsHuman) {
        return;
    }
    static_cast<uHuman*>(mpModel)->callbackOcdSeal();
}

void cOcdSealHuman::move() {
    this->cOcdSeal::move();
}

void cOcdSealHuman::final() {
    this->cOcdSeal::final();
}

MtObject* cOcdCurseHuman::MyDTI::newInstance() const {
    return new (16u) cOcdCurseHuman;
}

void cOcdCurseHuman::init(bool initFlag) {
    this->cOcdCurse::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdCurseHuman::final() {
    this->cOcdCurse::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdSoftBodyHuman::MyDTI::newInstance() const {
    return new (16u) cOcdSoftBodyHuman;
}

void cOcdSoftBodyHuman::init(bool initFlag) {
    this->cOcdSoftBody::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdSoftBodyHuman::final() {
    this->cOcdSoftBody::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdPoisonHuman::MyDTI::newInstance() const {
    return new (16u) cOcdPoisonHuman;
}

void cOcdPoisonHuman::init(bool initFlag) {
    this->cOcdPoison::init(initFlag);
    uDDOModel* t0 = mpModel;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->mIsPlayer) {
        return;
    }
    rEffectProvider* pEpv = reinterpret_cast<rEffectProvider*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sEffect::getInstance()) + 1032));
    sEffectExt::EfcParam param;
    mpModel->mpEffectStatusManager->setSynchronizeEffect(4ul, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 1, 13, param, mpModel);
}

void cOcdPoisonHuman::move() {
    this->cOcdPoison::move();
    uDDOModel* t0 = mpModel;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->mIsPlayer) {
        return;
    }
    mpModel->mpEffectStatusManager->mSyncFlag = mpModel->mpEffectStatusManager->mSyncFlag | 4ul;
}

void cOcdPoisonHuman::callSlipDamageEffect() {
    cOcdPoison::callSlipDamageEffect();
    if (mpModel->isMyPlayer() && mpModel->isHuman()) {
        uHuman* pHuman = static_cast<uHuman*>(mpModel);
        if (pHuman != nullptr) {
            if (pHuman->mpVibration != nullptr) {
                pHuman->mpVibration->reqVibration(0, 1, 255);
            }
            if (pHuman->mpShakeCtrl != nullptr) {
                MtVector3 dir = pHuman->getWorldMatrix(-1).m[2];
                dir.setLength(1.0f);
                pHuman->mpShakeCtrl->shake(2, dir, 1);
            }
        }
    }
}

MtObject* cOcdSpreadHuman::MyDTI::newInstance() const {
    return new (16u) cOcdSpreadHuman;
}

void cOcdSpreadHuman::init(bool initFlag) {
    cOcdSpread::init(initFlag);
    if (mpModel->isMaster()) {
        s32 gachaNum = 1;
        if (mpModel->isHuman()) {
            uHuman* pHm = static_cast<uHuman*>(mpModel);
            pHm->cancelAutoRun();
            gachaNum = static_cast<s32>(pHm->getComAdjustParam(70));
            if (pHm->mpKeyCommand != nullptr && pHm->mpKeyCommand->isActive()) {
                pHm->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_OCD);
            }
        }
        mLeverGachaChecker.startupLeverGacha(gachaNum, *mpModel);
        mLeverGachaChecker.setLeverGachaNoticeCallback(this, &cOcdSpreadHuman::callLeverGacha);
    }
    mRno = 0;
    if (!mpModel->isHumanEnemy()) {
        mpModel->setTouchType(nDDOModel::TOUCH_OCD_RESCUE_SPREAD);
    }
    mIsFirstEnd = false;
    mMotSpeedCtrl.reset(*mpModel);
}

void cOcdSpreadHuman::callLeverGacha() {
    uDDOModel* t0 = mpModel;
    if (!t0->mIsHuman) {
        return;
    }
    cpActionManager* t2 = t0->getActMgrPtr();
    u32 actNo = t2->getActionNo();
    if (actNo != 159) {
        return;
    }
    uDDOModel* t4 = mpModel;
    s32 t5 = mMotSpeedCtrl.mGachaCount;
    mMotSpeedCtrl.mGachaCount = t5 + 1;
    if (t5 > 1) {
        mMotSpeedCtrl.mIsSpeedUp = true;
        mMotSpeedCtrl.mSpeedUpTimer = 30.0f;
        f32 t6 = mMotSpeedCtrl.mMotSpeed;
        float t7 = 0.1f;
        mMotSpeedCtrl.mMotSpeed = t6 + t7;
        if (t4->mIsHuman) {
            f32 t10 = static_cast<uHuman*>(t4)->getComAdjustParam(94u);
            f32 t11 = mMotSpeedCtrl.mMotSpeed;
            if (t11 >= t10) {
                mMotSpeedCtrl.mMotSpeed = t10;
            }
        } else {
            float t12 = 5.0f;
            if (mMotSpeedCtrl.mMotSpeed >= t12) {
                mMotSpeedCtrl.mMotSpeed = t12;
            }
        }
    }
}

void cOcdSpreadHuman::move() {
    cOcdSpread::move();
    if (mpModel != nullptr && mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm->mpKeyCommand != nullptr && pHm->mpKeyCommand->isActive()) {
            pHm->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_OCD);
        }
    }
    switch (mRno) {
    case 0:
        if (mpModel == nullptr || !mLeverGachaChecker.checkSuccess(*mpModel)) {
            break;
        }
        mRno++;
    case 1:
        if (mpModel != nullptr) {
            cpOcdCtrl* pOcdCtrl = mpModel->getOcdCtrl();
            if (pOcdCtrl != nullptr) {
                pOcdCtrl->reqOcdCure(nObjCondition::OCD_BAD_SPREAD);
            }
        }
        break;
    }
    if (mIsFirstEnd) {
        if (mpModel != nullptr && mpModel->isHuman()) {
            uHuman* pHm = static_cast<uHuman*>(mpModel);
            pHm->checkOcdActConsistency(nObjCondition::OCD_BAD_SPREAD);
        }
    }
    mIsFirstEnd = true;
    if (mpModel != nullptr) {
        if (mpModel->getActMgrPtr()->getActionNo() == nHuman::ACT_SPREAD) {
            mMotSpeedCtrl.update(*mpModel);
        } else {
            mMotSpeedCtrl.reset(*mpModel);
        }
    }
}

void cOcdSpreadHuman::final() {
    cOcdSpread::final();
    mMotSpeedCtrl.reset(*mpModel);
    if (mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm->mpKeyCommand != nullptr && pHm->mpKeyCommand->isActive()) {
            pHm->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_OCD);
        }
    }
    mpModel->clearTouchType(nDDOModel::TOUCH_OCD_RESCUE_SPREAD);
}

MtObject* cOcdStoneHuman::MyDTI::newInstance() const {
    return new (16u) cOcdStoneHuman;
}

void cOcdStoneHuman::init(bool initFlag) {
    cOcdStone::init(initFlag);
    if (mpModel->isMyPlayer()) {
        rEffectProvider* pEpv = static_cast<sEffectExt*>(sEffect::getInstance())->getCommonEPV(0);
        sEffectExt::EfcParam param;
        mpModel->mpEffectStatusManager->setSynchronizeEffect(0x200, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 1, 12, param, mpModel);
    }
    mStoneTime = 0.0f;
    mTimer = 0.0f;
    mRno = 0;
    if (mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        pHm->cancelAutoRun();
        f32 extendFrame = 0.0f;
        s32 level, param;
        if (pHm->getContextPlayerInfo() && pHm->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0271, level, param, 0)) {
            extendFrame = static_cast<f32>(param);
        }
        mStoneTime = extendFrame + pHm->getComAdjustParam(105) * 30.0f;
        if (mpModel->isHumanEnemy()) {
            mStoneTime = static_cast<f32>(MtRandom::getInstance().randomU32() % 60) + 45.0f;
        }
        mTimer = mStoneTime;
        if (pHm->mpKeyCommand && pHm->mpKeyCommand->isActive()) {
            pHm->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_OCD);
        }
    }
    mDeadStoneTimer = 0.0f;
    mIsFirstFrame = true;
}

__attribute__((weak)) void cOcdStoneHuman::move() {
    DDON_STUB("cOcdStoneHuman::move")
    /* stub */
}

void cOcdStoneHuman::final() {
    cOcdStone::final();
    mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
    mpModel->getWorkRatePtr()->reUpdateRate();
    if (mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm->mpKeyCommand != nullptr && pHm->mpKeyCommand->isActive()) {
            pHm->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_OCD);
        }
    }
}

MtObject* cOcdGoldHuman::MyDTI::newInstance() const {
    return new (16u) cOcdGoldHuman;
}

void cOcdGoldHuman::init(bool initFlag) {
    cOcdGold::init(initFlag);
    mGoldTime = 0.0f;
    mTimer = 0.0f;
    mRno = 0;
    if (mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        pHm->cancelAutoRun();
        f32 extendFrame = 0.0f;
        s32 level;
        s32 param;
        if (pHm->getContextPlayerInfo() != nullptr && pHm->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0272, level, param, 0)) {
            extendFrame = static_cast<f32>(param);
        }
        extendFrame += pHm->getComAdjustParam(106) * 30.0f;
        mGoldTime = extendFrame;
        if (mpModel->isHumanEnemy()) {
            mGoldTime = static_cast<f32>(MtRandom::instance.randomU32() % 60) + 45.0f;
        }
        mTimer = mGoldTime;
        if (pHm->mpKeyCommand != nullptr && pHm->mpKeyCommand->isActive()) {
            pHm->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_OCD);
        }
    }
    if (mpModel->isMyPlayer()) {
        rEffectProvider* pEpv = static_cast<sEffectExt*>(sEffect::getInstance())->getCommonEPV(0);
        sEffectExt::EfcParam param;
        mpModel->mpEffectStatusManager->setSynchronizeEffect(8192, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 1, 28, param, mpModel);
    }
    mDeadGoldTimer = 0.0f;
    mIsFirstFrame = true;
}

__attribute__((weak)) void cOcdGoldHuman::move() {
    DDON_STUB("cOcdGoldHuman::move")
    /* stub */
}

void cOcdGoldHuman::final() {
    cOcdGold::final();
    if (mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm->mpKeyCommand != nullptr && pHm->mpKeyCommand->isActive()) {
            pHm->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_OCD);
        }
    }
    mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
    mpModel->getWorkRatePtr()->reUpdateRate();
}

MtObject* cOcdFreezeHuman::MyDTI::newInstance() const {
    return new (16u) cOcdFreezeHuman;
}

void cOcdFreezeHuman::init(bool initFlag) {
    cOcdFreeze::init(initFlag);
    if (mpModel->isHuman()) {
        s32 gachaNum;
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        gachaNum = static_cast<s32>(pHm->getComAdjustParam(71));
        if (pHm->mpKeyCommand != nullptr && pHm->mpKeyCommand->isActive()) {
            pHm->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_OCD);
        }
        pHm->cancelAutoRun();
        if (pHm->getJob() == nHuman::JOB_ID_04) {
            pHm->mpJob04->clearAllCircle();
        }
        mLeverGachaChecker.startupLeverGacha(gachaNum, *mpModel);
        mLeverGachaChecker.setLeverGachaNoticeCallback(this, &cOcdFreezeHuman::callReleaseEffect);
    }
    mRno = 0;
    mReleaseEffectInterval = 30.0f;
    mEffectTimer = 0.0f;
    mBeforeUpMot = mpModel->getMotion(MOT_BLEND1)->getMotionNo();
    mBeforeUpMotFrame = mpModel->getMotion(MOT_BLEND1)->getFrame();
    if (mpModel->getActMgrPtr() != nullptr && mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        cAction* pTAct = pHm->getActMgrPtr()->getAction();
        if (pTAct != nullptr) {
            mBeforeActCustomId = static_cast<cHumanActBase*>(pTAct)->getActCustomSkillId();
        }
    }
    if (!mpModel->isHumanEnemy()) {
        mpModel->setTouchType(nDDOModel::TOUCH_OCD_RESCUE_FREEZE);
    }
}

void cOcdFreezeHuman::callReleaseEffect() {
    rEffectProvider * pEpv = static_cast<sEffectExt*>(sEffect::getInstance())->getCommonEPV(0);
    sEffectExt::EfcParam param;
    param.setParent(mpModel, -1);
    static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 1, 19, param, mpModel);
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 293, mpModel, mpModel, 2);
    if (mpModel->isHuman()) {
        uHuman * pHm = static_cast<uHuman *>(mpModel);
        MtVector3 dir(mpModel->getWorldMatrix(-1).m[2]);
        dir.setLength(1.0f);
        pHm->mpShakeCtrl->shake(2, dir, 1);
    }
}

void cOcdFreezeHuman::move() {
    cOcdFreeze::move();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm->mpKeyCommand != nullptr && pHm->mpKeyCommand->isActive()) {
            pHm->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_OCD);
        }
    }
    if (mpModel->isMyPlayer()) {
        static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraCmnActResource(75, mpModel, false);
    }
    if (mpModel->mpHugeble == nullptr || mpModel->mpHugeble->isHugeble()) {
        mpModel->setMotionSpeed(0, 1.0f);
    } else {
        mpModel->setMotionSpeed(0, 0.0f);
    }
    mpModel->mObjStatus |= nDDOModel::SEQ_OST_FREE01;
    if (mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        pHm->mpHmHeadCtrl->requestThrough();
    }
    if (mpModel != nullptr && mpModel->isDamageAttrActive(0x20000)) {
        return;
    }
    if (mpModel->isMaster()) {
        switch (mRno) {
        case 0:
            if (mpModel->mpHugeble != nullptr && !mpModel->mpHugeble->isHugeble() && mLeverGachaChecker.checkSuccess(*mpModel)) {
                ++mRno;
                uHuman* pHm = static_cast<uHuman*>(mpModel);
                if (pHm != nullptr) {
                    cpOcdCtrl* pOcdCtrl = pHm->getOcdCtrl();
                    if (pOcdCtrl != nullptr) {
                        pOcdCtrl->reqOcdCure(0x100d);
                    }
                }
            }
            break;
        case 1: {
            cpOcdCtrl* pOcdCtrl = mpModel->getOcdCtrl();
            if (pOcdCtrl != nullptr) {
                pOcdCtrl->reqOcdCure(0x100d);
            }
            break;
        }
        }
    } else {
        if (mEffectTimer >= mReleaseEffectInterval) {
            callReleaseEffect();
            mEffectTimer = 0.0f;
            mReleaseEffectInterval = nDDOMath::random(10.0f, 60.0f);
        }
        mEffectTimer += mpModel->getDeltaTime();
    }
}

void cOcdFreezeHuman::final() {
    cOcdFreeze::final();
    if (mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm->mpKeyCommand != nullptr && pHm->mpKeyCommand->isActive()) {
            pHm->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_OCD);
        }
    }
    mpModel->clearTouchType(nDDOModel::TOUCH_OCD_RESCUE_FREEZE);
    mpModel->mObjStatus &= ~u64(nDDOModel::SEQ_OST_FREE01);
}

u32 cOcdFreezeHuman::getBeforeUpMot() {
    return mBeforeUpMot;
}

f32 cOcdFreezeHuman::getBeforeUpMotFrame() {
    return mBeforeUpMotFrame;
}

nHuman::CUSTOM_SKILL_ENUM cOcdFreezeHuman::getBeforeActCustomId() {
    return mBeforeActCustomId;
}

MtObject* cOcdElectricHuman::MyDTI::newInstance() const {
    return new (16u) cOcdElectricHuman;
}

void cOcdElectricHuman::init(bool initFlag) {
    this->cOcdElectric::init(initFlag);
    mShlJointNo = 0;
    mShlGroupNo = 1;
    mShlIndexNo = 0;
    if (mpModel->mIsHumanEnemy) {
        mShlGroupNo = 14;
        mShlIndexNo = 0;
    }
    static_cast<uHuman*>(mpModel)->cancelAutoRun();
    mDamageRate = mStatusParam.getFreeParam0();
}

void cOcdElectricHuman::final() {
    this->cOcdElectric::final();
    if (!mpModel->mIsHumanEnemy) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 297u, static_cast<MtObject*>(mpModel), static_cast<const uCoord*>(mpModel), -1);
    }
}

void cOcdElectricHuman::shotElectricShl() {
    if (mpModel->mIsHumanEnemy) {
        damageToShrinkEndurance();
    }
    this->cOcdElectric::shotElectricShl();
}

void cOcdElectricHuman::damageToShrinkEndurance() {
    if (mpModel->getHpDamageCtrlPtr() == nullptr) {
        return;
    }
    u32 shlIndex = 0;
    cpHpDamageCtrl* pHpDamageCtrl = mpModel->getHpDamageCtrlPtr();
    u32 regionNum = pHpDamageCtrl->getChildRegionNum();
    for (u32 i = 0; i < regionNum; i++) {
        cChildRegionStatus* pRegionC = pHpDamageCtrl->getChildRegion(i);
        if (pRegionC == nullptr) {
            continue;
        }
        if (pRegionC->mShrinkAdj < FLT_EPSILON) {
            continue;
        }
        u32 regionNo = pRegionC->mParentNo[nRegionStatus::PARENT_SHRINK_BLOW];
        if (regionNo != 0) {
            continue;
        }
        cParentRegionStatus* pRegionP = pHpDamageCtrl->findParentRegionFromNo(regionNo);
        if (pRegionP == nullptr) {
            continue;
        }
        cBlowShrinkInfo* pShrinkInfo = pRegionP->getShrinkInfo();
        pShrinkInfo->addRateDamage(mDamageRate, true);
        if (pShrinkInfo->mIsActive) {
            pShrinkInfo->holdOneEndurance();
            shlIndex = 1;
        }
        break;
    }
    mShlIndexNo = shlIndex;
}

MtObject* cOcdBlindHuman::MyDTI::newInstance() const {
    return new (16u) cOcdBlindHuman;
}

void cOcdBlindHuman::init(bool initFlag) {
    this->cOcdBlind::init(initFlag);
    uDDOModel* t0 = mpModel;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->mIsPlayer) {
        return;
    }
    rEffectProvider* pEpv = reinterpret_cast<rEffectProvider*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sEffect::getInstance()) + 1032));
    sEffectExt::EfcParam param;
    mpModel->mpEffectStatusManager->setSynchronizeEffect(1024ul, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 1, 14, param, mpModel);
}

void cOcdBlindHuman::move() {
    this->cOcdBlind::move();
    uDDOModel* t0 = mpModel;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->mIsPlayer) {
        return;
    }
    mpModel->mpEffectStatusManager->mSyncFlag = mpModel->mpEffectStatusManager->mSyncFlag | 1024ul;
}

void cOcdBlindHuman::final() {
    this->cOcdBlind::final();
}

MtObject* cOcdBadFireDefHuman::MyDTI::newInstance() const {
    return new (16u) cOcdBadFireDefHuman;
}

void cOcdBadFireDefHuman::init(bool initFlag) {
    this->cOcdBadFireDef::init(initFlag);
}

void cOcdBadFireDefHuman::final() {
    this->cOcdBase::final();
}

MtObject* cOcdBadIceDefHuman::MyDTI::newInstance() const {
    return new (16u) cOcdBadIceDefHuman;
}

void cOcdBadIceDefHuman::init(bool initFlag) {
    this->cOcdBadIceDef::init(initFlag);
}

void cOcdBadIceDefHuman::final() {
    this->cOcdBase::final();
}

MtObject* cOcdBadElectricDefHuman::MyDTI::newInstance() const {
    return new (16u) cOcdBadElectricDefHuman;
}

void cOcdBadElectricDefHuman::init(bool initFlag) {
    this->cOcdBadElectricDef::init(initFlag);
}

void cOcdBadElectricDefHuman::final() {
    this->cOcdBase::final();
}

MtObject* cOcdBadHolyDefHuman::MyDTI::newInstance() const {
    return new (16u) cOcdBadHolyDefHuman;
}

void cOcdBadHolyDefHuman::init(bool initFlag) {
    this->cOcdBadHolyDef::init(initFlag);
}

void cOcdBadHolyDefHuman::final() {
    this->cOcdBase::final();
}

MtObject* cOcdBadDarkDefHuman::MyDTI::newInstance() const {
    return new (16u) cOcdBadDarkDefHuman;
}

void cOcdBadDarkDefHuman::init(bool initFlag) {
    this->cOcdBadDarkDef::init(initFlag);
}

void cOcdBadDarkDefHuman::final() {
    this->cOcdBase::final();
}

MtObject* cOcdBadPhysAtkHuman::MyDTI::newInstance() const {
    return new (16u) cOcdBadPhysAtkHuman;
}

void cOcdBadPhysAtkHuman::init(bool initFlag) {
    this->cOcdBadPhysAtk::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdBadPhysAtkHuman::final() {
    this->cOcdBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdBadPhysDefHuman::MyDTI::newInstance() const {
    return new (16u) cOcdBadPhysDefHuman;
}

void cOcdBadPhysDefHuman::init(bool initFlag) {
    this->cOcdBadPhysDef::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdBadPhysDefHuman::final() {
    this->cOcdBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdBadMgcAtkHuman::MyDTI::newInstance() const {
    return new (16u) cOcdBadMgcAtkHuman;
}

void cOcdBadMgcAtkHuman::init(bool initFlag) {
    this->cOcdBadMgcAtk::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdBadMgcAtkHuman::final() {
    this->cOcdBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdBadMgcDefHuman::MyDTI::newInstance() const {
    return new (16u) cOcdBadMgcDefHuman;
}

void cOcdBadMgcDefHuman::init(bool initFlag) {
    this->cOcdBadMgcDef::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdBadMgcDefHuman::final() {
    this->cOcdBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdBadWeakening::MyDTI::newInstance() const {
    return new (16u) cOcdBadWeakening;
}

void cOcdBadWeakening::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdBadWeakening::move() {
    mpModel->requestOutline(32u);
}

void cOcdBadWeakening::final() {
    this->cOcdBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdBadErosionBase::MyDTI::newInstance() const {
    return new (16u) cOcdBadErosionBase;
}

void cOcdBadErosionBase::init(bool initFlag) {
    cOcdSlipDamage::init(initFlag);
    if (mpModel == nullptr || mpModel->getWorkRatePtr() == nullptr) {
        return;
    }
    mSlowRate = getSlowRate();
    mpModel->getWorkRatePtr()->setSpeed(mSlowRate, cpWorkRate::RATE_OCD_EROSION);
    mpModel->getWorkRatePtr()->reUpdateRate();
    if (mpModel->isMaster()) {
        mpModel->getCtrl()->setForcePeriodic(nNetMsgData::nCtrl::NET_MSG_ID_PERIODIC_CONDITION);
    }
    if (mErosionEffectNo >= 0) {
        rEffectProvider* pEpv = static_cast<sEffectExt*>(sEffect::getInstance())->getCommonEPV(0);
        sEffectExt::EfcParam param;
        param.setParent(mpModel, -1);
        mpModel->mpEffectStatusManager->setSynchronizeEffect(0x4000ul, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 1, mErosionEffectNo, param, mpModel);
    }
    if (mpModel->isMyPlayer()) {
        rEffectProvider* pEpv = static_cast<sEffectExt*>(sEffect::getInstance())->getCommonEPV(0);
        sEffectExt::EfcParam param;
        mpModel->mpEffectStatusManager->setSynchronizeEffect(0x4000ul, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 1, 39, param, mpModel);
    }
    if (!mpModel->isHumanEnemy() && mpModel->getObjCollisionPtr() != nullptr) {
        mpModel->getObjCollisionPtr()->createNodeFromIndex(15u, 15, false, 0xffffffffu);
    }
}

void cOcdBadErosionBase::move() {
    this->cOcdSlipDamage::move();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mGuardComponent.mpWorkRate == nullptr) {
        return;
    }
    mStatusParam.getFreeParam0();
    mpModel->isDamageAttrActive(0x10000u);
    mpModel->getWorkRatePtr()->setSpeed(mSlowRate, cpWorkRate::RATE_OCD_EROSION);
    mpModel->getWorkRatePtr()->reUpdateRate();
    uDDOModel* t0 = mpModel;
    t0->mpEffectStatusManager->mSyncFlag = t0->mpEffectStatusManager->mSyncFlag | 16384ul;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->mIsPlayer) {
        return;
    }
    mpModel->mpEffectStatusManager->mSyncFlag = mpModel->mpEffectStatusManager->mSyncFlag | 32768ul;
}

void cOcdBadErosionBase::final() {
    cOcdSlipDamage::final();
    if (mpModel == nullptr || mpModel->getWorkRatePtr() == nullptr || mpOwner == nullptr) {
        return;
    }
    mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_EROSION);
    mpModel->getWorkRatePtr()->reUpdateRate();
    if (mpModel->isMaster()) {
        mpModel->getCtrl()->setForcePeriodic(nNetMsgData::nCtrl::NET_MSG_ID_PERIODIC_CONDITION);
    }
    bool requestEffSe = false;
    if (mpModel->isMaster()) {
        if (mpOwner->getOcdReqResult() == nObjCondition::OCD_RESULT_END || mpOwner->getOcdReqResult() == nObjCondition::OCD_RESULT_END_AND_ACTION) {
            requestEffSe = true;
        }
    } else {
        cpOcdCtrl* pOcdCtrl = mpModel->getOcdCtrl();
        if (pOcdCtrl != nullptr) {
            if (mOcdUID == 0x101b) {
                requestEffSe = !pOcdCtrl->isOcdActive(0x101c);
            } else if (mOcdUID == 0x101c) {
                requestEffSe = !pOcdCtrl->isOcdActive(0x101d);
            } else if (mOcdUID == 0x101d) {
                requestEffSe = !pOcdCtrl->isOcdActive(0x101e);
            }
        }
    }
    if (requestEffSe) {
        if (mErosionCureEffectNo > 0) {
            rEffectProvider* pEpv = static_cast<sEffectExt*>(sEffect::getInstance())->getCommonEPV(0);
            sEffectExt::EfcParam param;
            param.setParent(mpModel, -1);
            if (pEpv != nullptr) {
                static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 1, mErosionCureEffectNo, param, mpModel);
            }
        }
        if (mErosionCureSeNo > 0) {
            s32 reqNo = mErosionCureSeNo;
            s32 offset = getOcdSeOffset();
            s32 jointNo = getCenterJointNo();
            reqNo += offset;
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), reqNo, mpModel, mpModel, jointNo);
        }
    }
    if (!mpModel->isHumanEnemy()) {
        if (mpModel->getObjCollisionPtr() != nullptr) {
            mpModel->getObjCollisionPtr()->killNode(15, 15);
        }
    }
}

void cOcdBadErosionBase::callSlipDamageEffect() {
    s32 reqNo = 355;
    s32 offset = getOcdSeOffset();
    s32 jointNo = getCenterJointNo();
    reqNo += offset;
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(
        static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), reqNo, mpModel, mpModel, jointNo);
    if (mpModel->isHuman()) {
        uHuman* pHuman = static_cast<uHuman*>(mpModel);
        if (pHuman != nullptr) {
            if (pHuman->isMyPlayer()) {
                if (pHuman->mpVibration != nullptr) {
                    pHuman->mpVibration->reqVibration(0, 1, 255);
                }
            }
            if (pHuman->mpShakeCtrl != nullptr) {
                MtVector3 dir = pHuman->getWorldMatrix(-1).m[2];
                dir.setLength(1.0f);
                pHuman->mpShakeCtrl->shake(2, dir, 1);
            }
        }
    }
}

MtObject* cOcdBadErosionLv1::MyDTI::newInstance() const {
    return new (16u) cOcdBadErosionLv1;
}

void cOcdBadErosionLv1::init(bool initFlag) {
    this->cOcdBadErosionBase::init(initFlag);
    if (!mpModel->mIsHuman) {
        return;
    }
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpModel) + 14144) = 0;
}

f32 cOcdBadErosionLv1::getSlowRate() {
    if (mpModel != nullptr) {
        if (mpModel->mIsHuman) {
            return static_cast<uHuman*>(mpModel)->getComAdjustParam(146u);
        }
    }
    return 1.0f;
}

f32 cOcdBadErosionBase::getSlowRate() {
    return 1.0f;
}

MtObject* cOcdBadErosionLv2::MyDTI::newInstance() const {
    return new (16u) cOcdBadErosionLv2;
}

f32 cOcdBadErosionLv2::getSlowRate() {
    if (mpModel != nullptr) {
        if (mpModel->mIsHuman) {
            return static_cast<uHuman*>(mpModel)->getComAdjustParam(147u);
        }
    }
    return 1.0f;
}

MtObject* cOcdBadErosionLv3::MyDTI::newInstance() const {
    return new (16u) cOcdBadErosionLv3;
}

f32 cOcdBadErosionLv3::getSlowRate() {
    if (mpModel != nullptr) {
        if (mpModel->mIsHuman) {
            return static_cast<uHuman*>(mpModel)->getComAdjustParam(148u);
        }
    }
    return 1.0f;
}

void cOcdBadErosionLv3::move() {
    this->cOcdBadErosionBase::move();
    if (!mpModel->isMaster()) {
        return;
    }
    if (mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    if (mpModel->getActMgrPtr()->getActionNo() == 392) {
        mActiveTimerRate = 0.0f;
        IsTimerStoped = true;
    } else {
        if (IsTimerStoped) {
            IsTimerStoped = false;
            mActiveTimerRate = 1.0f;
        }
    }
}

MtObject* cOcdBadErosionLvMAX::MyDTI::newInstance() const {
    return new (16u) cOcdBadErosionLvMAX;
}

void cOcdBadErosionLvMAX::init(bool initFlag) {
    cOcdBase::init(initFlag);
    mRno = 0;
    if (mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm->mpKeyCommand && pHm->mpKeyCommand->isActive()) {
            pHm->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_OCD);
        }
    }
    {
        rEffectProvider* pEpv = static_cast<sEffectExt*>(sEffect::getInstance())->getCommonEPV(0);
        sEffectExt::EfcParam param;
        param.setParent(mpModel, -1);
        mpModel->mpEffectStatusManager->setSynchronizeEffect  (0x4000, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 1, 35, param, mpModel);
    }
    if (mpModel->isMyPlayer()) {
        rEffectProvider* pEpv = static_cast<sEffectExt*>(sEffect::getInstance())->getCommonEPV(0);
        sEffectExt::EfcParam param;
        mpModel->mpEffectStatusManager->setSynchronizeEffect(0x4000, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 1, 39, param, mpModel);
    }
    mSlowRate = getInitSlowRate();
    mMaxTimer = mStatusParam.getFreeParam0();
    if (mMaxTimer < 1.1920929e-07f) {
        mMaxTimer = 90.0f;
    }
    mTimer = mMaxTimer;
    mFlgAir = !mpModel->isObjStatus(1);
    mBeforeUpMot = mpModel->getMotion(MOT_BLEND1)->getMotionNo();
    mBeforeUpMotFrame = mpModel->getMotion(MOT_BLEND1)->getFrame();
    if (mpModel->getActMgrPtr() && mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        cAction* pTAct = pHm->getActMgrPtr()->getAction();
        if (pTAct) {
            mBeforeActCustomId = static_cast<cHumanActBase*>(pTAct)->getActCustomSkillId();
        }
    }
}

__attribute__((weak)) void cOcdBadErosionLvMAX::move() {
    DDON_STUB("cOcdBadErosionLvMAX::move")
    /* stub */
}

void cOcdBadErosionLvMAX::final() {
    cOcdBase::final();
    if (mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm->mpKeyCommand && pHm->mpKeyCommand->isActive()) {
            pHm->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_OCD);
        }
    }
    if (mpOwner) {
        rEffectProvider* pEpv = static_cast<sEffectExt*>(sEffect::getInstance())->getCommonEPV(0);
        sEffectExt::EfcParam param;
        param.setParent(mpModel, -1);
        if (pEpv) {
            static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 1, 38, param, mpModel);
        }
    }
    s32 offset = getOcdSeOffset();
    s32 jointNo = getCenterJointNo();
    s32 reqNo = 361 + offset;
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), reqNo, mpModel, mpModel, jointNo);
    mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_EROSION);
    mpModel->getWorkRatePtr()->reUpdateRate();
}

u32 cOcdBadErosionLvMAX::getBeforeUpMot() {
    return mBeforeUpMot;
}

f32 cOcdBadErosionLvMAX::getBeforeUpMotFrame() {
    return mBeforeUpMotFrame;
}

nHuman::CUSTOM_SKILL_ENUM cOcdBadErosionLvMAX::getBeforeActCustomId() {
    return mBeforeActCustomId;
}

const MtDTI& cOcdStunHuman::getDTI() const {
    return cOcdStunHuman::DTI;
}

const MtDTI& cOcdSlowHuman::getDTI() const {
    return cOcdSlowHuman::DTI;
}

const MtDTI& cOcdSleepHuman::getDTI() const {
    return cOcdSleepHuman::DTI;
}

const MtDTI& cOcdWetHuman::getDTI() const {
    return cOcdWetHuman::DTI;
}

const MtDTI& cOcdBadOilHuman::getDTI() const {
    return cOcdBadOilHuman::DTI;
}

const MtDTI& cOcdSealHuman::getDTI() const {
    return cOcdSealHuman::DTI;
}

const MtDTI& cOcdCurseHuman::getDTI() const {
    return cOcdCurseHuman::DTI;
}

const MtDTI& cOcdSoftBodyHuman::getDTI() const {
    return cOcdSoftBodyHuman::DTI;
}

const MtDTI& cOcdPoisonHuman::getDTI() const {
    return cOcdPoisonHuman::DTI;
}

const MtDTI& cOcdSpreadHuman::getDTI() const {
    return cOcdSpreadHuman::DTI;
}

const MtDTI& cOcdGoldHuman::getDTI() const {
    return cOcdGoldHuman::DTI;
}

const MtDTI& cOcdFreezeHuman::getDTI() const {
    return cOcdFreezeHuman::DTI;
}

const MtDTI& cOcdElectricHuman::getDTI() const {
    return cOcdElectricHuman::DTI;
}

const MtDTI& cOcdBlindHuman::getDTI() const {
    return cOcdBlindHuman::DTI;
}

const MtDTI& cOcdBadFireDefHuman::getDTI() const {
    return cOcdBadFireDefHuman::DTI;
}

const MtDTI& cOcdBadIceDefHuman::getDTI() const {
    return cOcdBadIceDefHuman::DTI;
}

const MtDTI& cOcdBadElectricDefHuman::getDTI() const {
    return cOcdBadElectricDefHuman::DTI;
}

const MtDTI& cOcdBadHolyDefHuman::getDTI() const {
    return cOcdBadHolyDefHuman::DTI;
}

const MtDTI& cOcdBadDarkDefHuman::getDTI() const {
    return cOcdBadDarkDefHuman::DTI;
}

const MtDTI& cOcdBadPhysAtkHuman::getDTI() const {
    return cOcdBadPhysAtkHuman::DTI;
}

const MtDTI& cOcdBadPhysDefHuman::getDTI() const {
    return cOcdBadPhysDefHuman::DTI;
}

const MtDTI& cOcdBadMgcAtkHuman::getDTI() const {
    return cOcdBadMgcAtkHuman::DTI;
}

const MtDTI& cOcdBadMgcDefHuman::getDTI() const {
    return cOcdBadMgcDefHuman::DTI;
}

const MtDTI& cOcdBadWeakening::getDTI() const {
    return cOcdBadWeakening::DTI;
}

const MtDTI& cOcdBadErosionBase::getDTI() const {
    return cOcdBadErosionBase::DTI;
}

const MtDTI& cOcdStoneHuman::getDTI() const {
    return cOcdStoneHuman::DTI;
}

const MtDTI& cOcdBadErosionLv1::getDTI() const {
    return cOcdBadErosionLv1::DTI;
}

const MtDTI& cOcdBadErosionLv2::getDTI() const {
    return cOcdBadErosionLv2::DTI;
}

const MtDTI& cOcdBadErosionLv3::getDTI() const {
    return cOcdBadErosionLv3::DTI;
}

const MtDTI& cOcdBadErosionLvMAX::getDTI() const {
    return cOcdBadErosionLvMAX::DTI;
}

inline cOcdStunHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdStunHuman::MyDTI cOcdStunHuman::DTI("cOcdStunHuman", &::cOcdStun::DTI, 536ul, 0u, 0u);

inline cOcdSlowHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdSlowHuman::MyDTI cOcdSlowHuman::DTI("cOcdSlowHuman", &::cOcdSlow::DTI, 480ul, 0u, 0u);

inline cOcdSleepHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdSleepHuman::MyDTI cOcdSleepHuman::DTI("cOcdSleepHuman", &::cOcdSleep::DTI, 504ul, 0u, 0u);

inline cOcdWetHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdWetHuman::MyDTI cOcdWetHuman::DTI("cOcdWetHuman", &::cOcdWet::DTI, 480ul, 0u, 0u);

inline cOcdBadOilHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadOilHuman::MyDTI cOcdBadOilHuman::DTI("cOcdBadOilHuman", &::cOcdBadOil::DTI, 480ul, 0u, 0u);

inline cOcdSealHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdSealHuman::MyDTI cOcdSealHuman::DTI("cOcdSealHuman", &::cOcdSeal::DTI, 480ul, 0u, 0u);

inline cOcdCurseHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdCurseHuman::MyDTI cOcdCurseHuman::DTI("cOcdCurseHuman", &::cOcdCurse::DTI, 480ul, 0u, 0u);

inline cOcdSoftBodyHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdSoftBodyHuman::MyDTI cOcdSoftBodyHuman::DTI("cOcdSoftBodyHuman", &::cOcdSoftBody::DTI, 480ul, 0u, 0u);

inline cOcdPoisonHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdPoisonHuman::MyDTI cOcdPoisonHuman::DTI("cOcdPoisonHuman", &::cOcdPoison::DTI, 488ul, 0u, 0u);

inline cOcdSpreadHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdSpreadHuman::MyDTI cOcdSpreadHuman::DTI("cOcdSpreadHuman", &::cOcdSpread::DTI, 544ul, 0u, 0u);

inline cOcdStoneHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdStoneHuman::MyDTI cOcdStoneHuman::DTI("cOcdStoneHuman", &::cOcdStone::DTI, 504ul, 0u, 0u);

inline cOcdGoldHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoldHuman::MyDTI cOcdGoldHuman::DTI("cOcdGoldHuman", &::cOcdGold::DTI, 504ul, 0u, 0u);

inline cOcdFreezeHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdFreezeHuman::MyDTI cOcdFreezeHuman::DTI("cOcdFreezeHuman", &::cOcdFreeze::DTI, 536ul, 0u, 0u);

inline cOcdElectricHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdElectricHuman::MyDTI cOcdElectricHuman::DTI("cOcdElectricHuman", &::cOcdElectric::DTI, 512ul, 0u, 0u);

inline cOcdBlindHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBlindHuman::MyDTI cOcdBlindHuman::DTI("cOcdBlindHuman", &::cOcdBlind::DTI, 480ul, 0u, 0u);

inline cOcdBadFireDefHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadFireDefHuman::MyDTI cOcdBadFireDefHuman::DTI("cOcdBadFireDefHuman", &::cOcdBadFireDef::DTI, 480ul, 0u, 0u);

inline cOcdBadIceDefHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadIceDefHuman::MyDTI cOcdBadIceDefHuman::DTI("cOcdBadIceDefHuman", &::cOcdBadIceDef::DTI, 480ul, 0u, 0u);

inline cOcdBadElectricDefHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadElectricDefHuman::MyDTI cOcdBadElectricDefHuman::DTI("cOcdBadElectricDefHuman", &::cOcdBadElectricDef::DTI, 480ul, 0u, 0u);

inline cOcdBadHolyDefHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadHolyDefHuman::MyDTI cOcdBadHolyDefHuman::DTI("cOcdBadHolyDefHuman", &::cOcdBadHolyDef::DTI, 480ul, 0u, 0u);

inline cOcdBadDarkDefHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadDarkDefHuman::MyDTI cOcdBadDarkDefHuman::DTI("cOcdBadDarkDefHuman", &::cOcdBadDarkDef::DTI, 480ul, 0u, 0u);

inline cOcdBadPhysAtkHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadPhysAtkHuman::MyDTI cOcdBadPhysAtkHuman::DTI("cOcdBadPhysAtkHuman", &::cOcdBadPhysAtk::DTI, 480ul, 0u, 0u);

inline cOcdBadPhysDefHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadPhysDefHuman::MyDTI cOcdBadPhysDefHuman::DTI("cOcdBadPhysDefHuman", &::cOcdBadPhysDef::DTI, 480ul, 0u, 0u);

inline cOcdBadMgcAtkHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadMgcAtkHuman::MyDTI cOcdBadMgcAtkHuman::DTI("cOcdBadMgcAtkHuman", &::cOcdBadMgcAtk::DTI, 480ul, 0u, 0u);

inline cOcdBadMgcDefHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadMgcDefHuman::MyDTI cOcdBadMgcDefHuman::DTI("cOcdBadMgcDefHuman", &::cOcdBadMgcDef::DTI, 480ul, 0u, 0u);

inline cOcdBadWeakening::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadWeakening::MyDTI cOcdBadWeakening::DTI("cOcdBadWeakening", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdBadErosionBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadErosionBase::MyDTI cOcdBadErosionBase::DTI("cOcdBadErosionBase", &::cOcdSlipDamage::DTI, 504ul, 0u, 0u);

inline cOcdBadErosionLv1::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadErosionLv1::MyDTI cOcdBadErosionLv1::DTI("cOcdBadErosionLv1", &::cOcdBadErosionBase::DTI, 504ul, 0u, 0u);

inline cOcdBadErosionLv2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadErosionLv2::MyDTI cOcdBadErosionLv2::DTI("cOcdBadErosionLv2", &::cOcdBadErosionBase::DTI, 504ul, 0u, 0u);

inline cOcdBadErosionLv3::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadErosionLv3::MyDTI cOcdBadErosionLv3::DTI("cOcdBadErosionLv3", &::cOcdBadErosionBase::DTI, 512ul, 0u, 0u);

inline cOcdBadErosionLvMAX::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadErosionLvMAX::MyDTI cOcdBadErosionLvMAX::DTI("cOcdBadErosionLvMAX", &::cOcdBase::DTI, 512ul, 0u, 0u);

