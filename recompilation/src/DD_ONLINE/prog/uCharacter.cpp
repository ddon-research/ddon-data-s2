// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "uCharacter.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtCollision.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cAIPathTrace.h"
#include "../../XFramework/cAISvPathFinding.h"
#include "cActList.h"
#include "../../XFramework/cArea.h"
#include "cBlowShrinkDmInfo.h"
#include "cChildRegionStatus.h"
#include "cComponentManager.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cDelegate.h"
#include "cEvaluation.h"
#include "cGUIUtility.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "cGuardInfo.h"
#include "cHitInfoAfter.h"
#include "cHitInfoAfterLocal.h"
#include "cHitNode.h"
#include "cObjHitCache.h"
#include "cOcdDamageInfo.h"
#include "cOcdInfo.h"
#include "../../XFramework/cResource.h"
#include "cStaminaCtrl.h"
#include "cState.h"
#include "cThinkMgr.h"
#include "../../XFramework/cUnit.h"
#include "cpAIPawnEmChecker.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpActionSelect.h"
#include "cpAltitudeFallCtrl.h"
#include "cpCatchCtrl.h"
#include "cpChargeCtrl.h"
#include "cpCheckWallCliff.h"
#include "cpComponent.h"
#include "cpEfcFootSmoke.h"
#include "cpEfcSequenceGeneral.h"
#include "cpEfcTouchDownSmoke.h"
#include "cpEfcWeaponAfterimage.h"
#include "cpEnemyThink.h"
#include "cpFsmItem.h"
#include "cpHeadCtrl.h"
#include "cpHpDamageCtrl.h"
#include "cpHugeble.h"
#include "cpIKCtrl.h"
#include "cpInvincibleCtrl.h"
#include "cpJointEx2.h"
#include "cpJointOrder.h"
#include "cpLayout.h"
#include "cpLegCtrl.h"
#include "cpLockOn.h"
#include "cpLockOnTargetManager.h"
#include "cpMotionCamera.h"
#include "cpMotionHistory.h"
#include "cpMotionRate.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpPartsCtrl.h"
#include "cpPathFinding.h"
#include "cpPivotCtrl.h"
#include "cpRegionStatusCtrl.h"
#include "cpReturnTerritory.h"
#include "cpRootComponent.h"
#include "cpRotateCtrl.h"
#include "cpScrCollision.h"
#include "cpSequenceCtrl.h"
#include "cpShakeCtrl.h"
#include "cpSlave.h"
#include "cpSoftBody.h"
#include "cpStateManager.h"
#include "cpTinyChain.h"
#include "cpVibration.h"
#include "cpWallMaria.h"
#include "cpWorkRate.h"
#include "nActionManager.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nDDOModel.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nErosionEnemyBase.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nJobParam.h"
#include "../../XFramework/nMotion.h"
#include "nObjCollision.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "rCalcDamage.h"
#include "rCollNode.h"
#include "../../XFramework/rGUIMessage.h"
#include "rMotionParam.h"
#include "rNamedParam.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sChat.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGeneralPoint.h"
#include "../../XFramework/sMain.h"
#include "sObjCollision.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sSetManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sWorkRate.h"
#include "../../XFramework/uBaseModel.h"
#include "uCameraGame.h"
#include "uControl.h"
#include "uControlEnemy.h"
#include "uControlNpc.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uGUIGaugeEnemy.h"
#include "uGUIGaugeNpc.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uCharacter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCharacter::MyDTI uCharacter::DTI("uCharacter", &::uDDOModel::DTI, 9824ul, 0u, 0u);

MtObject* uCharacter::MyDTI::newInstance() const {
    return new (16u) uCharacter;
}

uCharacter::uCharacter() {
    mWpnType = 65535u;
    mBattleBgmReqNo = 0xffffffffu;
    mIsAdvantageBgm = false;
    mIsCharacter = true;
    mpEfcWeaponAfterimage = nullptr;
    mpEfcFootSmoke = nullptr;
    mpTinyChain = nullptr;
    mpAIPawnEmChecker = nullptr;
    mpMotionRate = nullptr;
    mpVibration = nullptr;
    mpShakeCtrl = nullptr;
    mpLegCtrl = nullptr;
    mpHeadCtrl = nullptr;
    mpIKCtrl = nullptr;
    mpJointOrder = nullptr;
    mpEfcSequenceGeneral = nullptr;
    mpJointEx2 = nullptr;
    mpReturnTerritory = nullptr;
    mIsHitStopSlow = false;
    mIsHitStopAttacker = false;
    mHitStopRno = 0u;
    mHitStopSlowTimer = 0.0f;
    mIsFallSpeedLimitEnable = true;
    mDamageQuat = MtQuaternion::Zero;
    mLifeAreaGroup = 0;
    for (u32 i = 0; i < 16; i++) {
        mpMotionParam[i] = nullptr;
    }
    mTargetType = 1u;
    mIsBigUI = false;
    mIsBloodEnemy = false;
    mIsAreaBoss = false;
    mNamedNo = 0u;
    mNamedScaleRate = 1.0f;
    mFlgMotionStop = false;
    mFlgMotionStopOld = false;
    mpGUIGaugeEnemy = nullptr;
    mpGUIGaugeNpc = nullptr;
    mpNamedParam = nullptr;
    mAdvantageFlag = false;
    mOcdFromScrAttr = 0u;
    mpEfcTouchDownSmoke = nullptr;
    mpAltitudeFallCtrl = nullptr;
    mForceDmgActTimer = 0.0f;
    setMoveVelAverage(0.0f);
    mMoveVelAveInter = 0.0f;
    setCheatCheckOldPos(MtVector3::Zero);
}

uCharacter::~uCharacter() {
    for (u32 i = 0; i < 16; i++) {
        if (mpMotionParam[i] != nullptr) {
            mpMotionParam[i]->release();
            mpMotionParam[i] = nullptr;
        }
    }
    if (mpGUIGaugeNpc != nullptr) {
        mpGUIGaugeNpc->kill();
        mpGUIGaugeNpc = nullptr;
    }
    if (mpGUIGaugeEnemy != nullptr) {
        mpGUIGaugeEnemy->kill();
        mpGUIGaugeEnemy = nullptr;
    }
}

__attribute__((weak)) void uCharacter::createComponent() {
    DDON_STUB("uCharacter::createComponent")
    /* stub */
}

void uCharacter::setupComponentPtr() {
    this->uDDOModel::setupComponentPtr();
    mpAltitudeFallCtrl = static_cast<cpAltitudeFallCtrl*>(mComponentMgr.getRootComponent()->find(cpAltitudeFallCtrl::DTI, true, true));
    mpEfcFootSmoke = static_cast<cpEfcFootSmoke*>(mComponentMgr.getRootComponent()->find(cpEfcFootSmoke::DTI, true, true));
    mpEfcWeaponAfterimage = static_cast<cpEfcWeaponAfterimage*>(mComponentMgr.getRootComponent()->find(cpEfcWeaponAfterimage::DTI, true, true));
    mpEfcTouchDownSmoke = static_cast<cpEfcTouchDownSmoke*>(mComponentMgr.getRootComponent()->find(cpEfcTouchDownSmoke::DTI, true, true));
    mpEfcSequenceGeneral = static_cast<cpEfcSequenceGeneral*>(mComponentMgr.getRootComponent()->find(cpEfcSequenceGeneral::DTI, true, true));
    mpIKCtrl = static_cast<cpIKCtrl*>(mComponentMgr.getRootComponent()->find(cpIKCtrl::DTI, true, true));
    mpHeadCtrl = static_cast<cpHeadCtrl*>(mComponentMgr.getRootComponent()->find(cpHeadCtrl::DTI, true, true));
    mpLegCtrl = static_cast<cpLegCtrl*>(mComponentMgr.getRootComponent()->find(cpLegCtrl::DTI, true, true));
    mpShakeCtrl = static_cast<cpShakeCtrl*>(mComponentMgr.getRootComponent()->find(cpShakeCtrl::DTI, true, true));
    mpJointOrder = static_cast<cpJointOrder*>(mComponentMgr.getRootComponent()->find(cpJointOrder::DTI, true, true));
    mpReturnTerritory = static_cast<cpReturnTerritory*>(mComponentMgr.getRootComponent()->find(cpReturnTerritory::DTI, true, true));
    mpVibration = static_cast<cpVibration*>(mComponentMgr.getRootComponent()->find(cpVibration::DTI, true, true));
    mpAIPawnEmChecker = static_cast<cpAIPawnEmChecker*>(mComponentMgr.getRootComponent()->find(cpAIPawnEmChecker::DTI, true, true));
    mpTinyChain = static_cast<cpTinyChain*>(mComponentMgr.getRootComponent()->find(cpTinyChain::DTI, true, true));
    mpJointEx2 = static_cast<cpJointEx2*>(mComponentMgr.getRootComponent()->find(cpJointEx2::DTI, true, true));
    if (mpShakeCtrl != nullptr) {
        if (mpIKCtrl != nullptr) {
            mpShakeCtrl->mpIKCtrl = mpIKCtrl;
        }
    }
    if (mpLegCtrl == nullptr) {
        return;
    }
    if (mpIKCtrl == nullptr) {
        return;
    }
    mpLegCtrl->mpIKCtrl = mpIKCtrl;
}

void uCharacter::setup() {
    if (mGuardComponent.mpStateAction != nullptr) {
        getStateLivePtr()->addState(cState::STATE_ALIVE, &cStateLiveAlive::DTI);
        getStateLivePtr()->addState(cState::STATE_INJURED, &cStateLiveInjured::DTI);
        getStateLivePtr()->addState(cState::STATE_LOST, &cStateLiveLost::DTI);
        getStateLivePtr()->addState(cState::STATE_LOST_END, &cStateLiveLostEnd::DTI);
        getStateLivePtr()->addState(cState::STATE_RETURN_TERRITORY, &cStateLiveReturnTerritory::DTI);
    }
    uDDOModel::setup();
    initObjCollision();
    initScrCollision();
    cpSequenceCtrl* pSeqCtrl = static_cast<cpSequenceCtrl*>(mComponentMgr.find(cpSequenceCtrl::DTI, true));
    if (pSeqCtrl != nullptr) {
        initEfcSequence(pSeqCtrl);
    }
    uDDOModel::callbackMoveBegin.add(this, &uCharacter::callbackMoveBegin, "");
    uDDOModel::before.add(this, &uCharacter::before, "");
    uDDOModel::update.add(this, &uCharacter::update, "");
    uDDOModel::checkAction.add(this, &uCharacter::checkAction, "");
    uDDOModel::updateMotion.add(this, &uCharacter::updateMotion, "");
    uDDOModel::updatePosition.add(this, &uCharacter::updatePosition, "");
    uDDOModel::after.add(this, &uCharacter::after, "");
    if (getActMgrPtr() != nullptr) {
        getActMgrPtr()->setState.add(getStateActionPtr(), &cpStateManager::setState, "");
        getActMgrPtr()->callbackEndAction.add(this, &uCharacter::callbackEndAction, "");
    }
    if (getStateActionPtr() != nullptr) {
        getStateActionPtr()->addState(cState::STATE_CLUTCH, &cStateActClutch::DTI);
        getStateActionPtr()->addState(cState::STATE_CATCH, &cStateActCatch::DTI);
        getStateActionPtr()->addState(cState::STATE_CLUTCHED, &cStateActClutched::DTI);
        getStateActionPtr()->addState(cState::STATE_CAUGHT, &cStateActCaught::DTI);
    }
    if (mpAltitudeFallCtrl != nullptr) {
        mpAltitudeFallCtrl->callbackAltitudeFall.add(this, &uCharacter::callbackAltitudeFall, "");
        mpAltitudeFallCtrl->callbackAltitudeFallLand.add(this, &uCharacter::callbackAltitudeFallLand, "");
    }
    if (getCatchCtrlPtr() != nullptr) {
        getCatchCtrlPtr()->callbackSetCaught.add(this, &uCharacter::callbackSetCaught, "");
    }
    if (mpReturnTerritory != nullptr) {
        mpReturnTerritory->setHomePoint();
    }
    setCheatCheckOldPos(mPos);
}

void uCharacter::initObjCollision() {
    if (getObjCollisionPtr() == nullptr) {
        return;
    }
    if (getSequenceCtrlPtr() == nullptr) {
        return;
    }
    getSequenceCtrlPtr()->callbackSequenceTrigger.cDelegateCore<void, void (MtObject::*)(cpSequenceCtrl *, unsigned int, unsigned int, unsigned short)>::add(static_cast<MtObject*>(getObjCollisionPtr()), &::cpObjCollisionBase::callbackSequenceTrigger, "");
    getSequenceCtrlPtr()->callbackSequenceRelease.cDelegateCore<void, void (MtObject::*)(cpSequenceCtrl *, unsigned int, unsigned int, unsigned short)>::add(static_cast<MtObject*>(getObjCollisionPtr()), &::cpObjCollisionBase::callbackSequenceRelease, "");
    getSequenceCtrlPtr()->setupSequenceCallback(nSequence::SEQ_CALLBACK_COL_TRG, cpSequenceCtrl::CHECK_TRIGGER, MOT_BASE, 0u, 0u, 29u);
    getSequenceCtrlPtr()->setupSequenceCallback(nSequence::SEQ_CALLBACK_COL_REL, cpSequenceCtrl::CHECK_RELEASE, MOT_BASE, 0u, 0u, 29u);
    callbackSetMotion.cDelegateCore<void, void (MtObject::*)(unsigned int, unsigned int, float, float, float, unsigned int)>::add(static_cast<MtObject*>(getObjCollisionPtr()), &::cpObjCollisionBase::callbackSetMotion, "");
}

void uCharacter::initScrCollision() {
    if (getScrCollisionPtr() == nullptr) {
        return;
    }
    getScrCollisionPtr()->callbackHitLand.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::uCharacter::callbackHitLand, "");
    getScrCollisionPtr()->callbackFall.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::uCharacter::callbackFall, "");
}

void uCharacter::initEfcSequence(cpSequenceCtrl* pSeqCtrl) {
    pSeqCtrl->callbackSequenceTrigger.add(mpEfcFootSmoke, &cpEfcFootSmoke::callbackSequenceTrigger, "");
    pSeqCtrl->callbackSequenceTrigger.add(mpEfcWeaponAfterimage, &cpEfcWeaponAfterimage::callbackSequenceTrigger, "");
    pSeqCtrl->callbackSequenceRelease.add(mpEfcWeaponAfterimage, &cpEfcWeaponAfterimage::callbackSequenceRelease, "");
    pSeqCtrl->callbackSequenceTrigger.add(mpEfcTouchDownSmoke, &cpEfcTouchDownSmoke::callbackSequenceTrigger, "");
    pSeqCtrl->callbackSequenceTrigger.add(mpEfcSequenceGeneral, &cpEfcSequenceGeneral::callbackSequenceTrigger, "");
    pSeqCtrl->callbackSequenceRelease.add(mpEfcSequenceGeneral, &cpEfcSequenceGeneral::callbackSequenceRelease, "");
    pSeqCtrl->setupSequenceCallback(nSequence::SEQ_CALLBACK_EFF_MOT_BASE_TRG, cpSequenceCtrl::CHECK_TRIGGER, MOT_BASE, 2, 0, 15);
    pSeqCtrl->setupSequenceCallback(nSequence::SEQ_CALLBACK_EFF_MOT_BASE_REL, cpSequenceCtrl::CHECK_RELEASE, MOT_BASE, 2, 0, 15);
    pSeqCtrl->setupSequenceCallback(nSequence::SEQ_CALLBACK_EFF_MOT_BLEND_1_TRG, cpSequenceCtrl::CHECK_TRIGGER, MOT_BLEND1, 2, 0, 15);
    callbackSetMotion.add(mpEfcWeaponAfterimage, &cpEfcWeaponAfterimage::callbackSetMotion, "");
    callbackSetMotion.add(mpEfcSequenceGeneral, &cpEfcSequenceGeneral::callbackSetMotion, "");
}

void uCharacter::callbackMoveBegin() {
    if (mpShakeCtrl == nullptr) {
        return;
    }
    mpShakeCtrl->setActive(true);
}

void uCharacter::before() {
    if (mpPivotCtrl != nullptr) {
        mpPivotCtrl->before();
    }
    mIsFallSpeedLimitEnable = true;
    if (isMaster()) {
        MtVector3 pos(mWmat.m[3]);
        mContextInterface.setNetPos(pos);
        mContextInterface.setNetDir(getAngle().y);
    }
}

void uCharacter::update() {
    if (mpShakeCtrl == nullptr) {
        return;
    }
    if (!isDamageAttrActive(0x1000000u)) {
        return;
    }
    mpShakeCtrl->setActive(false);
}

__attribute__((weak)) void uCharacter::checkAction() {
    DDON_STUB("uCharacter::checkAction")
    /* stub */
}

void uCharacter::updateMotion() {
    if (this->uDDOModel::mIsHuman) {
        if (getMotionNo(0u) == 0xFFFF) {
            setMotion(0u, 10.0f, 0.0f, 1.0f, 0u);
        }
    }
    if (mpMotionRate != nullptr) {
        mpMotionRate->saveMotionSpeed(static_cast<uDDOModel*>(this));
        mpMotionRate->setMotionSpeed(static_cast<uDDOModel*>(this));
    }
    moveMotionEx();
    if (mpMotionRate == nullptr) {
        return;
    }
    mpMotionRate->loadMotionSpeed(static_cast<uDDOModel*>(this));
}

void uCharacter::updatePosition() {
    MtVector3 MoveNewPos = mPos;
    bool isFall = true;
    if (sArea::getInstance()->getArea(2) != nullptr) {
        MtVector3 pos;
        if (mpParent == nullptr) {
            pos = mPos;
        } else {
            pos = getWorldPos();
        }
        isFall = static_cast<aStage*>(sArea::getInstance()->getArea(2))->isSplitSbc(pos);
        uControlNpc* pCtrlNpc = static_cast<uControlNpc*>(getCtrl());
        if (getCtrl()->mCtrlType == 0x10 && pCtrlNpc->isAdjScrOff()) {
            isFall = false;
        }
    }
    if (getScrCollisionPtr() != nullptr) {
        if (!getScrCollisionPtr()->mIsEnableFall) {
            mVelocity.y = 0.0f;
            isFall = false;
        }
    }
    if (mpRotateCtrl != nullptr) {
        mpRotateCtrl->update();
    }
    if (isFall) {
        MoveNewPos.y = mPos.y + (mVelocity * mDeltaTime).y;
    } else {
        if (mVelocity.y > 0.0f) {
            MoveNewPos.y = mPos.y + mVelocity.y * mDeltaTime;
        }
    }
    MtVector3 addPos;
    MtVector3 wallMove = MtVector3::Zero;
    if (isEnemy()) {
        uEnemy* pEm = static_cast<uEnemy*>(this);
        if (pEm->getWallMaria() != nullptr) {
            wallMove = pEm->getWallMaria()->mPushVel;
        }
    }
    addPos = (wallMove + mVelocity + mAcceleration * getDeltaTime() * 0.5f - mAcceleration * 0.5f) * getDeltaTime();
    if (isFall) {
        MoveNewPos = mPos + addPos;
    } else {
        MoveNewPos.x = mPos.x + addPos.x;
        MoveNewPos.z = mPos.z + addPos.z;
        if (mVelocity.y > 0.0f) {
            MoveNewPos.y = mPos.y + addPos.y;
        }
    }
    setPos(MoveNewPos);
    mVelocity += mAcceleration * getDeltaTime();
    f32 velMax = -50.0f;
    if (!mIsFallSpeedLimitEnable) {
        velMax = sPlayerManager::getInstance()->getHumanAdjustParam(0x9f);
        if (velMax >= -50.0f) {
            velMax = -50.0f;
        }
    }
    if (mVelocity.y < velMax) {
        mVelocity.y = velMax;
    }
}

void uCharacter::after() {
    if (mpPivotCtrl != nullptr) {
        mpPivotCtrl->after();
    }
    mOcdFromScrAttr = 0;
    if (mpHugeble != nullptr && mpHugeble->isWaterCheck()) {
        effectCondistionFromScr();
    }
    if ((mObjStatus & 0x200000000ull) != 0) {
        mForceDmgActTimer -= mDeltaTime;
        if (mForceDmgActTimer < 0.0f) {
            mForceDmgActTimer = 0.0f;
        }
    } else {
        mForceDmgActTimer = 0.0f;
    }
}

void uCharacter::setupActPreInit() {
    if (mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    if (cContextInterface::getActNo(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 0u) == 0xFFFFFFFFu) {
        return;
    }
    cpActionManager* t0 = getActMgrPtr();
    t0->callPreInit(cContextInterface::getActNo(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 0u));
}

void uCharacter::setupContextAction(bool recvFlag) {
    if (recvFlag) {
        return;
    }
    if (cContextInterface::getActNo(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 0u) == 0xFFFFFFFFu) {
        return;
    }
    cpActionRequest* t0 = getActionRequestPtr();
    if (t0 == nullptr) {
        return;
    }
    t0->mRequestActionReq = cContextInterface::getActNo(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 0u);
}

void uCharacter::setupContextCondition(bool recvFlag) {
    if (getOcdCtrlPtr() == nullptr) {
        return;
    }
    getOcdCtrlPtr()->notifyReceiveMsg(recvFlag);
}

void uCharacter::setupContextTarget(bool recvFlag) {
    this->uDDOModel::setupContextTarget(recvFlag);
}

void uCharacter::move() {
    this->uDDOModel::move();
}

void uCharacter::sync() {
    this->uDDOModel::sync();
}

void uCharacter::moveAfter() {
    if (mpHugeble != nullptr) {
        mpHugeble->moveHugeble();
    }
    this->uDDOModel::moveAfter();
    if (mpJointEx2 != nullptr) {
        mpJointEx2->update();
    }
    checkWarpCheat();
}

void uCharacter::checkWarpCheat() {
    if (!isMaster()) {
        return;
    }
    if (mpParent != nullptr) {
        return;
    }
    if (sArea::getInstance()->getArea(2) != nullptr && static_cast<aStage*>(sArea::getInstance()->getArea(2))->isEventBusy()) {
        return;
    }
    
    f32 inter = mMoveVelAveInter + sMain::getInstance()->getDeltaTime();
    setMoveVelAveInter(inter);
    
    if (inter > 0.0f) {
        MtVector3 addVel = MtVector3::Zero;
        MtVector3 old = mCheatCheckOldPos;
        MtVector3 movVel = mPos - old;
        if (sMain::getInstance()->getDeltaTime() < 0.01f) {
            return;
        }
    
        addVel = movVel * (1.0f / sMain::getInstance()->getDeltaTime());
    
        f32 aveTotal = mMoveVelAverage + addVel.length();
        setMoveVelAverage(aveTotal);
    
        if (inter >= 30.0f) {
            f32 ave = aveTotal / (sMain::getInstance()->getFps() * (sMain::getInstance()->getMaxFps() / sMain::getInstance()->getFps()));
            if (isPlayer() || isPawn()) {
                if (ave >= static_cast<f32>(sPlayerManager::getInstance()->mPlWarpLength)) {
                    u32 num = sPlayerManager::getInstance()->mWarpCheatCntHm;
                    sPlayerManager::getInstance()->setWarpCheatCntHm(num + 1);
                    setMoveVelAverage(0.0f);
                    setMoveVelAveInter(0.0f);
                }
            } else {
                if (ave >= static_cast<f32>(sPlayerManager::getInstance()->mPlWarpLength)) {
                    bool isPass = false;
                    if (isEnemy()) {
                        uEnemy* pEm = static_cast<uEnemy*>(this);
                        switch (pEm->getEnemyID()) {
                        case 0x20402:
                        case 0x20500:
                        case 0x21002:
                        case 0x22000:
                        case 0x71300:
                        case 0x80100:
                        case 0x80300:
                        case 0x80400:
                            isPass = true;
                            break;
                        default:
                            break;
                        }
                    }
                    if (!isPass) {
                        u32 num = sPlayerManager::getInstance()->mWarpCheatCntEm;
                        sPlayerManager::getInstance()->setWarpCheatCntEm(num + 1);
                        setMoveVelAverage(0.0f);
                        setMoveVelAveInter(0.0f);
                    }
                }
            }
            setMoveVelAverage(0.0f);
            setMoveVelAveInter(0.0f);
        }
    
        setCheatCheckOldPos(mPos);
    }
}

void uCharacter::kill() {
    this->uDDOModel::kill();
    cpLockOn* p_lockon = static_cast<cpLockOn*>(mComponentMgr.getRootComponent()->find(cpLockOn::DTI, true, true));
    if (p_lockon == nullptr) {
        return;
    }
    p_lockon->unregister();
}

void uCharacter::updatePtr() {
    this->uDDOModel::updatePtr();
    if (mpGUIGaugeNpc != nullptr) {
        if (!mpGUIGaugeNpc->isEnable()) {
            mpGUIGaugeNpc = nullptr;
        }
    }
    if (mpGUIGaugeEnemy == nullptr) {
        return;
    }
    if (mpGUIGaugeEnemy->isEnable()) {
        return;
    }
    mpGUIGaugeEnemy = nullptr;
}

void uCharacter::setParent(uCoord* pparent, s32 parent_no) {
    mpParent = pparent;
    mParentNo = parent_no;
    setMoveVelAverage(0.0f);
    setMoveVelAveInter(0.0f);
    setCheatCheckOldPos(getWorldPos());
}

void uCharacter::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uDDOModel::applyWorldOffset(offset, absolute_offset);
    const f32 t0 = offset.y;
    const f32 t1 = offset.z;
    mCheatCheckOldPos.x = mCheatCheckOldPos.x + offset.x;
    mCheatCheckOldPos.y = mCheatCheckOldPos.y + t0;
    mCheatCheckOldPos.z = mCheatCheckOldPos.z + t1;
    mCheatCheckOldPos.pad_ = 0.0f;
}

void uCharacter::updateObjStatus() {
    u32 seq = mMotion[MOT_BASE].getSequence(1);
    if (seq & (1 << nDDOModel::SEQ_OST_NO_LAND)) {
        mObjStatus |= 1;
    }
    if (seq & (1 << nDDOModel::SEQ_OST_NO_AIR)) {
        mObjStatus |= 2;
    }
    updateOSTFree(seq, nDDOModel::SEQ_OST_NO_FREE00);
    updateOSTFree(seq, nDDOModel::SEQ_OST_NO_FREE01);
    updateOSTFree(seq, nDDOModel::SEQ_OST_NO_FREE02);
    updateOSTFree(seq, nDDOModel::SEQ_OST_NO_FREE03);
    updateOSTFree(seq, nDDOModel::SEQ_OST_NO_FREE04);
    u64 errOst = 3;
    if ((mObjStatus & errOst) == errOst) {
        mObjStatus &= ~u64(2);
    }
}

f32 uCharacter::getActRotateSpeed(u32 actNo) {
    if (getActMgrPtr() == nullptr) {
        return -1.0f;
    }
    const cActParam* pActParam = getActMgrPtr()->getActParam(actNo);
    if (pActParam == nullptr) {
        return -1.0f;
    }
    if (pActParam->getRotSpeed() > 0.0f) {
        return pActParam->getRotSpeed() * 0.0174532942f;
    }
    return pActParam->getRotSpeed();
}

void uCharacter::callbackUpdateAfter() {
    if (mpVibration == nullptr) {
        return;
    }
    mpVibration->updateSequence();
}

void uCharacter::moveMotionEx() {
    if (mpModel == nullptr || mBlendNum == 0) {
        return;
    }
    const u32 blendNum = mBlendNum;
    for (u32 i = 0; i != blendNum; i++) {
        if (mMotion[i].mState & Motion::S_SETUP) {
            setupMotion();
            break;
        }
    }
    u32 attr = 0;
    for (u32 i = 0; i != blendNum; i++) {
        attr |= mMotion[i].getAttr();
    }
    mMotionCalcFlag = (mMotionCalcFlag & 0xff000000) | (attr & 0x00ffffff);
    mMotionCalcFlag |= mMotionInterpolateAttr & 0x00ffffff;
    mFlgMotionStopOld = mFlgMotionStop;
    if (mIsHitStopSlow && mIsHitStopAttacker && mHitStopRno == 1 && getDeltaTime() == 0.0f) {
        mFlgMotionStop = true;
    } else if (isObjStatus(nDDOModel::SEQ_OST_FREE01)) {
        mFlgMotionStop = true;
    } else {
        mFlgMotionStop = false;
    }
    updateMotionParamEx();
    updateFrame();
}

void uCharacter::updateMotionParamEx() {
    if ((mMotionCalcFlag & 0x20000000u) != 0) {
        if (!mFlgMotionStopOld) {
            updateMotionFrame();
        }
        updateMotionNullParam();
        if (mJointNum != 0) {
            if ((mMotion[0].mAttr & 512u) == 0) {
                if ((mMotionCalcFlag & 0x82004140u) != 0) {
                    updateMotionJointParamEx();
                } else {
                    updateMotionJointParam();
                }
            }
        }
    } else {
        if (isInterpolating()) {
            initJointLocalMatrix();
        }
    }
}

void uCharacter::calcWorldMatrix(u32 mode, bool debug_disp, MtColor col) {
    this->uCoord::updateLocalMatrix();
    this->uBaseModel::updateWorldMatrix();
    updateJointWorldMatrix(mJointDepthTable, mJointNum, 0u);
}

void uCharacter::updateWorldMatrix() {
    calcWorldMatrix(0, false, MtColor::Green);
    if (!isDraw()) {
        mMotionBlurSetup = 2;
    }
    if (mpModel != nullptr) {
        mModelStatus |= S_JOINT_READY;
    }
    uModel::updateBoundary();
}

void uCharacter::updateJointWorldMatrixEx(const u8* jointTable, const u32 jointNum, const u32 updateWorldMode) {
    if (!jointTable || !jointNum) {
        return;
    }
    bool adjust_ok = true;
    if (mDDOModelFlag & 0x100) {
        uCameraGame* pCam = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
        MtSphere sp;
        if (pCam && mBoundingSphere.r < 500.0f) {
            MtVector3 dir(getWorldPos().x, getWorldPos().y, getWorldPos().z);
            f32 dist;
            MtVector3 pos = dir.transformCoord(pCam->getViewMat());
            f32 far_dist = 10000.0f;
            f32 behind_dist = 100.0f;
            if ((pos.z < -far_dist) | (pos.z > behind_dist)) {
                adjust_ok = false;
            }
        }
        if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
            if (static_cast<sAreaExt*>(sArea::getInstance())->getArea(2)) {
                if (static_cast<aStage*>(static_cast<sAreaExt*>(sArea::getInstance())->getArea(2))->isFsmEventPlay()) {
                    adjust_ok = true;
                }
            }
        }
    }
    const bool ConstraintEnable = !(updateWorldMode & UPDWM_DISABLE_CONSTRAINT) && (mMotionCalcFlag & Motion::A_MODE_CONSTRAINT);
    const bool PreUpdate = (updateWorldMode & UPDWM_PRE_UPDATE) != 0;
    if (mUpdateJointDependencyReq) {
        calcJointDependency();
        mUpdateJointDependencyReq = false;
    }
    const u32 attr = mMotionCalcFlag;
    CalcWMatFunctionEx calcwmat = nullptr;
    if (!(attr & Motion::A_MODE_DISABLE_CALCJWM)) {
        if (attr & Motion::A_MODE_NOSCALE) {
            calcwmat = &uCharacter::calcWMatNoScale;
        } else if (attr & Motion::A_ENABLE_SCALE) {
            if (attr & Motion::A_SCALE_INHERIT_WDIR) {
                calcwmat = &uCharacter::calcWMat;
            } else if (attr & Motion::A_SCALE_INHERIT_OFF) {
                calcwmat = &uCharacter::calcWMatScaleGlobal;
            } else {
                calcwmat = &uCharacter::calcWMatScaleInherit;
            }
            mVFCullScale = true;
        } else {
            calcwmat = &uCharacter::calcWMat;
        }
    }
    for (u32 i = 0; i < jointNum; i++) {
        u32 jointIndex = getJointIndexFromNo(jointTable[i]);
        uModel::Joint* pwk = &mJoint[jointIndex];
        if (pwk && !pwk->isAttr(Joint::A_DISABLE_CALC_WMAT) && (!PreUpdate || pwk->isPreUpdate())) {
            if (calcwmat) {
                (this->*calcwmat)(pwk);
            }
            if (ConstraintEnable && pwk->getConstraint() && adjust_ok) {
                pwk->getConstraint()->adjust(pwk, this);
            }
        }
    }
}

void uCharacter::calcWMatNoScale(uModel::Joint* pwk) {
    this->uModel::calcWMatNoScale(pwk);
}

void uCharacter::calcWMat(uModel::Joint* pwk) {
    this->uModel::calcWMat(pwk);
}

void uCharacter::calcWMatScaleGlobal(uModel::Joint* pwk) {
    this->uModel::calcWMatScaleGlobal(pwk);
}

void uCharacter::calcWMatScaleInherit(uModel::Joint* pwk) {
    this->uModel::calcWMatScaleInherit(pwk);
}

void uCharacter::updateMatrix() {
    if (mpIKCtrl != nullptr) {
        mpIKCtrl->updateIKHandle();
    }
    updateLocalMatrix();
    updateWorldMatrix();
}

void uCharacter::callbackInjured(bool setupFlag) {
    getStateLivePtr()->setState(0x201);
    if (setupFlag) {
        return;
    }
    if (isMaster()) {
        mContextInterface.setStateLive(0x201);
        MtVector3 pos = getWorldPos();
        mContextInterface.setNetPos(pos);
    }
}

void uCharacter::callbackLost(bool setupFlag) {
    getStateLivePtr()->setState(514);
    if (setupFlag) {
        if (cContextInterface::isReqSetLostAction(mContextInterface.mpContextInstance)) {
            cContextInterface::reqSetLostAction(mContextInterface.mpContextInstance, false);
            if (isMaster()) {
                cContextInterface::setStateLive(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 514u);
                if (this->uDDOModel::mIsHuman) {
                    if (!this->uDDOModel::mIsHumanEnemy) {
                        if (!getOcdCtrlPtr()->isOcdActive(4106u)) {
                            if (cContextInterface::isOcdActive(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 4106u)) {
                                getActionRequestPtr()->mRequestActionReq = 112;
                            } else {
                                if (!getOcdCtrlPtr()->isOcdActive(4107u)) {
                                    if (cContextInterface::isOcdActive(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 4107u)) {
                                        getActionRequestPtr()->mRequestActionReq = 113;
                                    } else {
                                        if (!getOcdCtrlPtr()->isOcdActive(4126u)) {
                                            if (cContextInterface::isOcdActive(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 4126u)) {
                                                getActionRequestPtr()->mRequestActionReq = 388;
                                            } else {
                                                getActionRequestPtr()->mRequestActionReq = 111;
                                            }
                                        } else {
                                            getActionRequestPtr()->mRequestActionReq = 388;
                                        }
                                    }
                                } else {
                                    getActionRequestPtr()->mRequestActionReq = 113;
                                }
                            }
                        } else {
                            getActionRequestPtr()->mRequestActionReq = 112;
                        }
                    } else {
                        getActionRequestPtr()->mRequestActionReq = 111;
                    }
                }
            }
        }
    } else {
        cContextInterface::reqSetLostAction(mContextInterface.mpContextInstance, false);
        if (isMaster()) {
            cContextInterface::setStateLive(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 514u);
            if (this->uDDOModel::mIsHuman) {
                if (!this->uDDOModel::mIsHumanEnemy) {
                    if (!getOcdCtrlPtr()->isOcdActive(4106u)) {
                        if (cContextInterface::isOcdActive(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 4106u)) {
                            getActionRequestPtr()->mRequestActionReq = 112;
                        } else {
                            if (!getOcdCtrlPtr()->isOcdActive(4107u)) {
                                if (cContextInterface::isOcdActive(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 4107u)) {
                                    getActionRequestPtr()->mRequestActionReq = 113;
                                } else {
                                    if (!getOcdCtrlPtr()->isOcdActive(4126u)) {
                                        if (cContextInterface::isOcdActive(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 4126u)) {
                                            getActionRequestPtr()->mRequestActionReq = 388;
                                        } else {
                                            getActionRequestPtr()->mRequestActionReq = 111;
                                        }
                                    } else {
                                        getActionRequestPtr()->mRequestActionReq = 388;
                                    }
                                }
                            } else {
                                getActionRequestPtr()->mRequestActionReq = 113;
                            }
                        }
                    } else {
                        getActionRequestPtr()->mRequestActionReq = 112;
                    }
                } else {
                    getActionRequestPtr()->mRequestActionReq = 111;
                }
            }
        }
    }
}

void uCharacter::callbackRescue(u32 unitParam, u32 touchtype) {
}

void uCharacter::callbackOcdRescue(u32 ocdType) {
    if (!isMaster() || !isHuman()) {
        return;
    }
    
    switch (ocdType) {
    case 0u: {
        uHuman* pHu = static_cast<uHuman*>(this);
        f32 stamina = pHu->getComAdjustParam(0x32u);
        // workaround
        reinterpret_cast<cStaminaCtrl*>(reinterpret_cast<u8*>(pHu) + 0x3218)
            ->requestExternalUpdate(stamina,
            static_cast<nStamina::VALUE_TYPE>(0), static_cast<nStamina::UPDATE_TYPE>(1),
            static_cast<nStamina::CONTINUATION_TYPE>(1), 0xcu, cStaminaCtrl::PRIO_MIN);
    
        if (getActMgrPtr() != nullptr &&
            (getActMgrPtr()->getActionNo() == 0x1eu || getActMgrPtr()->getActionNo() == 0x1du)) {
            getActionRequestPtr()->mEndAction = 0x1fu;
            getActionRequestPtr()->mEndActionReq = 0x1fu;
        }
        break;
    }
    case 1u:
        if (getOcdCtrlPtr()->isOcdActive(0x1004u)) {
            getOcdCtrlPtr()->reqOcdCure(0x1004u);
        }
        if (getOcdCtrlPtr()->isOcdActive(0x1003u)) {
            getOcdCtrlPtr()->reqOcdCure(0x1003u);
        }
        if (getOcdCtrlPtr()->isOcdActive(0x100cu)) {
            getOcdCtrlPtr()->reqOcdCure(0x100cu);
        }
        if (getOcdCtrlPtr()->isOcdActive(0x100du)) {
            getOcdCtrlPtr()->reqOcdCure(0x100du);
        }
        break;
    }
}

__attribute__((weak)) void uCharacter::callbackRespawn(bool setupFlag) {
    DDON_STUB("uCharacter::callbackRespawn")
    /* stub */
}

void uCharacter::callbackReturnTerritory(bool setupFlag) {
    if ((this->uDDOModel::mUnitId & 1026u) == 0) {
        return;
    }
    if (getStateLivePtr()->getStateNo() == 516) {
        return;
    }
    getStateLivePtr()->setState(516);
    if (setupFlag) {
        return;
    }
    if (!isMaster()) {
        return;
    }
    cContextInterface::setStateLive(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 516u);
    if (!this->uDDOModel::mIsEnemy) {
        return;
    }
    if (this == nullptr) {
        return;
    }
    uEnemy* pEnemy = static_cast<uEnemy*>(this);
    if (pEnemy->mpEnemyThink == nullptr) {
        return;
    }
    if (!pEnemy->mIsStartWait) {
        pEnemy->mpEnemyThink->mcThink.startMainThinkTbl();
    }
}

void uCharacter::checkReturnTerritory(bool forceReturnTeritory) {
    if (mGuardComponent.mpLayout != nullptr) {
        if (getStateLivePtr() != nullptr && getStateLivePtr()->getStateNo() != cState::STATE_RETURN_TERRITORY) {
            if (getLayoutPtr()->isInsideLifeArea() != true || forceReturnTeritory) {
                callbackReturnTerritory(false);
            }
        }
    }
}

bool uCharacter::isReturnTerritoryFlag() {
    if (getStateLivePtr() != nullptr) {
        return getStateLivePtr()->getStateNo() == 516;
    } else {
        return false;
    }
}

void uCharacter::resetPos(const MtVector3& pos) {
    this->uDDOModel::resetPos(pos);
    mMoveVelAverage = 0.0f;
    mMoveVelAveInter = 0.0f;
    mCheatCheckOldPos.x = pos.x;
    mCheatCheckOldPos.y = pos.y;
    mCheatCheckOldPos.z = pos.z;
    mCheatCheckOldPos.pad_ = 0.0f;
}

void uCharacter::callbackEndAction(cpActionManager* pActMgr) {
    if (getActionRequestPtr() == nullptr) {
        return;
    }
    getActionRequestPtr()->mEndActionReq = getActionRequestPtr()->mEndAction;
}

void uCharacter::callbackHitLand() {
    if (mpAltitudeFallCtrl != nullptr) {
        mpAltitudeFallCtrl->callbackHitLand();
    }
    if (getActionRequestPtr() == nullptr) {
        return;
    }
    getActionRequestPtr()->mLandActionReq = getActionRequestPtr()->mLandAction;
}

void uCharacter::callbackFall() {
    if (mpAltitudeFallCtrl != nullptr) {
        mpAltitudeFallCtrl->callbackFall();
    }
    if (getActionRequestPtr() == nullptr) {
        return;
    }
    getActionRequestPtr()->mFallActionReq = getActionRequestPtr()->mFallAction;
}

void uCharacter::callbackAltitudeFall() {
    if (getOcdCtrlPtr() == nullptr) {
        return;
    }
    getOcdCtrlPtr()->callbackAltitudeFall();
}

void uCharacter::callbackAltitudeFallLand() {
    if (getOcdCtrlPtr() == nullptr) {
        return;
    }
    getOcdCtrlPtr()->callbackAltitudeFall();
}

void uCharacter::callbackSetCaught() {
    if (getOcdCtrlPtr() == nullptr) {
        return;
    }
    getOcdCtrlPtr()->callbackSetCaught();
}

u32 uCharacter::replaceCollisionAttr(u32 attr, const cCollNode* pCollNode) {
    if (isDead()) {
        if (attr & 0x8) {
            attr &= ~0x8;
        }
        if (attr & 0x4) {
            attr &= ~0x4;
        }
    } else if (sArea::getInstance()->getArea(2) != nullptr && static_cast<aStage*>(sArea::getInstance()->getArea(2))->isFsmEvent()) {
        if (attr & 0x8) {
            attr &= ~0x8;
        }
    }
    if (isMoveFreeze() || isMoveFreezeOld()) {
        if (attr & 0x3) {
            attr &= ~0x3;
        }
        if (attr & 0x200) {
            attr &= ~0x200;
        }
        if (attr & 0x8) {
            attr |= 0x4;
        }
    }
    return attr;
}

bool uCharacter::isMoveFreeze() const {
    if (!getOcdCtrlPtr()->isOcdActive(4109u)) {
        if (!getOcdCtrlPtr()->isOcdActive(4107u)) {
            if (!getOcdCtrlPtr()->isOcdActive(4106u)) {
                return getOcdCtrlPtr()->isOcdActive(4126u);
            }
        }
    }
    return true;
}

void uCharacter::callbackDamageAfter_make(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    this->uDDOModel::callbackDamageAfter_make(pHitInfo);
    if (getOcdCtrlPtr() == nullptr) {
        return;
    }
    getOcdCtrlPtr()->callbackDamageAfter_make(pHitInfo);
}

__attribute__((weak)) void uCharacter::callbackDamageAfter_makeEnd(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uCharacter::callbackDamageAfter_makeEnd")
    /* stub */
}

void uCharacter::applyOcdDamageAdj(cHitInfoAfter* pHitInfo) {
    if (!pHitInfo) {
        return;
    }
    uDDOModel* pAttacker = pHitInfo->mCommonInfo.getAttckerPtr();
    uDDOModel* pDefender = pHitInfo->mCommonInfo.mpDfdModel;
    if (!pDefender || !pDefender->isCharacter()) {
        return;
    }
    uCharacter* pDfdChar = static_cast<uCharacter*>(pDefender);
    cpOcdCtrl* pOcdCtrl = pDfdChar->getOcdCtrl();
    if (!pOcdCtrl) {
        return;
    }
    
    if (pOcdCtrl->isOcdActive(0x100du)) {
        f32 adj0 = pOcdCtrl->getOcdFreeParam(0x100du, 0);
        pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_STATUS, adj0);
    }
    
    if (!pOcdCtrl->isUseSleepChangeTime() && pOcdCtrl->isOcdActive(0x1003u) && isObjStatus(nDDOModel::SEQ_OST_FREE04)) {
        f32 adj0 = pOcdCtrl->getOcdFreeParam(0x1003u, 0);
        f32 adj1 = pOcdCtrl->getOcdFreeParam(0x1003u, 1);
        pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_STATUS, adj0);
        pHitInfo->mBlowShrinkDmInfo.addShrinkDefenceAdj(nObjCollision::SHRINK_DEFENCE_ADJ_STATUS, adj1);
        pHitInfo->mBlowShrinkDmInfo.addBlowDefenceAdj(nObjCollision::BLOW_DEFENCE_ADJ_STATUS, adj1);
    } else if (pOcdCtrl->isUseSleepChangeTime() && pOcdCtrl->isOcdActive(0x1003u) &&
               isObjStatus(nDDOModel::SEQ_OST_FREE04) && !pOcdCtrl->isOcdActive(0x101au)) {
        f32 adj = sObjCollision::getInstance()->getSystemParam(sObjCollision::SLEEP_CHANCE_HP_DAMAGE);
        pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_STATUS, adj);
    }
    
    nDDOGame::ELEMENT_TYPE type = pHitInfo->mOcdDamageInfo.mElementResultType;
    switch (type) {
    case nDDOGame::ELEMENT_TYPE_FIRE:
        if (pOcdCtrl->isOcdActive(8u)) {
            f32 adj0 = pOcdCtrl->getOcdFreeParam(8u, 0);
            f32 adj1 = pOcdCtrl->getOcdFreeParam(8u, 1);
            pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_STATUS, adj0);
            pHitInfo->mBlowShrinkDmInfo.addShrinkDefenceAdj(nObjCollision::SHRINK_DEFENCE_ADJ_STATUS, adj1);
            pHitInfo->mBlowShrinkDmInfo.addBlowDefenceAdj(nObjCollision::BLOW_DEFENCE_ADJ_STATUS, adj1);
        }
        if (pOcdCtrl->isOcdActive(0x1011u)) {
            f32 adj0 = pOcdCtrl->getOcdFreeParam(0x1011u, 0);
            f32 adj1 = pOcdCtrl->getOcdFreeParam(0x1011u, 1);
            pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_STATUS, adj0);
            pHitInfo->mBlowShrinkDmInfo.addShrinkDefenceAdj(nObjCollision::SHRINK_DEFENCE_ADJ_STATUS, adj1);
            pHitInfo->mBlowShrinkDmInfo.addBlowDefenceAdj(nObjCollision::BLOW_DEFENCE_ADJ_STATUS, adj1);
        }
        if (pOcdCtrl->isOcdActive(0x1006u)) {
            bool isStartOnce = false;
            if (pDfdChar->isPlayer() || pDfdChar->isPawn()) {
                isStartOnce = true;
            }
            if (!isStartOnce) {
                cOcdDamageInfo::stDamageData* pData = pHitInfo->mOcdDamageInfo.getOcdDataEnchantTarget(type);
                if (pData) {
                    f32 rate = pOcdCtrl->getOcdFreeParam(0x1006u, 0);
                    pData->addOcdAttackAdj(nObjCollision::OCD_ATTACK_ADJ_STATUS, rate);
                }
            }
        }
        break;
    case nDDOGame::ELEMENT_TYPE_ICE:
        if (pOcdCtrl->isOcdActive(9u)) {
            f32 adj0 = pOcdCtrl->getOcdFreeParam(9u, 0);
            f32 adj1 = pOcdCtrl->getOcdFreeParam(9u, 1);
            pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_STATUS, adj0);
            pHitInfo->mBlowShrinkDmInfo.addShrinkDefenceAdj(nObjCollision::SHRINK_DEFENCE_ADJ_STATUS, adj1);
            pHitInfo->mBlowShrinkDmInfo.addBlowDefenceAdj(nObjCollision::BLOW_DEFENCE_ADJ_STATUS, adj1);
        }
        if (pOcdCtrl->isOcdActive(0x1012u)) {
            f32 adj0 = pOcdCtrl->getOcdFreeParam(0x1012u, 0);
            f32 adj1 = pOcdCtrl->getOcdFreeParam(0x1012u, 1);
            pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_STATUS, adj0);
            pHitInfo->mBlowShrinkDmInfo.addShrinkDefenceAdj(nObjCollision::SHRINK_DEFENCE_ADJ_STATUS, adj1);
            pHitInfo->mBlowShrinkDmInfo.addBlowDefenceAdj(nObjCollision::BLOW_DEFENCE_ADJ_STATUS, adj1);
        }
        if (pOcdCtrl->isOcdActive(0x1005u)) {
            bool isStartOnce = false;
            if (pDfdChar->isPlayer() || pDfdChar->isPawn()) {
                isStartOnce = true;
            }
            if (!isStartOnce) {
                cOcdDamageInfo::stDamageData* pData = pHitInfo->mOcdDamageInfo.getOcdDataEnchantTarget(type);
                if (pData) {
                    pData->addOcdAttackAdj(nObjCollision::OCD_ATTACK_ADJ_STATUS, pOcdCtrl->getOcdFreeParam(0x1005u, 0));
                }
            }
        }
        break;
    case nDDOGame::ELEMENT_TYPE_THUNDER:
        if (pOcdCtrl->isOcdActive(10u)) {
            f32 adj0 = pOcdCtrl->getOcdFreeParam(10u, 0);
            f32 adj1 = pOcdCtrl->getOcdFreeParam(10u, 1);
            pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_STATUS, adj0);
            pHitInfo->mBlowShrinkDmInfo.addShrinkDefenceAdj(nObjCollision::SHRINK_DEFENCE_ADJ_STATUS, adj1);
            pHitInfo->mBlowShrinkDmInfo.addBlowDefenceAdj(nObjCollision::BLOW_DEFENCE_ADJ_STATUS, adj1);
        }
        if (pOcdCtrl->isOcdActive(0x1013u)) {
            f32 adj0 = pOcdCtrl->getOcdFreeParam(0x1013u, 0);
            f32 adj1 = pOcdCtrl->getOcdFreeParam(0x1013u, 1);
            pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_STATUS, adj0);
            pHitInfo->mBlowShrinkDmInfo.addShrinkDefenceAdj(nObjCollision::SHRINK_DEFENCE_ADJ_STATUS, adj1);
            pHitInfo->mBlowShrinkDmInfo.addBlowDefenceAdj(nObjCollision::BLOW_DEFENCE_ADJ_STATUS, adj1);
        }
        if (pOcdCtrl->isOcdActive(0x1005u)) {
            bool isStartOnce = false;
            if (pDfdChar->isPlayer() || pDfdChar->isPawn()) {
                isStartOnce = true;
            }
            if (!isStartOnce) {
                cOcdDamageInfo::stDamageData* pData = pHitInfo->mOcdDamageInfo.getOcdDataEnchantTarget(type);
                if (pData) {
                    pData->addOcdAttackAdj(nObjCollision::OCD_ATTACK_ADJ_STATUS, pOcdCtrl->getOcdFreeParam(0x1005u, 1));
                }
            }
        }
        break;
    case nDDOGame::ELEMENT_TYPE_HOLY:
        if (pOcdCtrl->isOcdActive(11u)) {
            f32 adj0 = pOcdCtrl->getOcdFreeParam(11u, 0);
            f32 adj1 = pOcdCtrl->getOcdFreeParam(11u, 1);
            pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_STATUS, adj0);
            pHitInfo->mBlowShrinkDmInfo.addShrinkDefenceAdj(nObjCollision::SHRINK_DEFENCE_ADJ_STATUS, adj1);
            pHitInfo->mBlowShrinkDmInfo.addBlowDefenceAdj(nObjCollision::BLOW_DEFENCE_ADJ_STATUS, adj1);
        }
        if (pOcdCtrl->isOcdActive(0x1014u)) {
            f32 adj0 = pOcdCtrl->getOcdFreeParam(0x1014u, 0);
            f32 adj1 = pOcdCtrl->getOcdFreeParam(0x1014u, 1);
            pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_STATUS, adj0);
            pHitInfo->mBlowShrinkDmInfo.addShrinkDefenceAdj(nObjCollision::SHRINK_DEFENCE_ADJ_STATUS, adj1);
            pHitInfo->mBlowShrinkDmInfo.addBlowDefenceAdj(nObjCollision::BLOW_DEFENCE_ADJ_STATUS, adj1);
        }
        break;
    case nDDOGame::ELEMENT_TYPE_DARK:
        if (pOcdCtrl->isOcdActive(12u)) {
            f32 adj0 = pOcdCtrl->getOcdFreeParam(12u, 0);
            f32 adj1 = pOcdCtrl->getOcdFreeParam(12u, 1);
            pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_STATUS, adj0);
            pHitInfo->mBlowShrinkDmInfo.addShrinkDefenceAdj(nObjCollision::SHRINK_DEFENCE_ADJ_STATUS, adj1);
            pHitInfo->mBlowShrinkDmInfo.addBlowDefenceAdj(nObjCollision::BLOW_DEFENCE_ADJ_STATUS, adj1);
        }
        if (pOcdCtrl->isOcdActive(0x1015u)) {
            f32 adj0 = pOcdCtrl->getOcdFreeParam(0x1015u, 0);
            f32 adj1 = pOcdCtrl->getOcdFreeParam(0x1015u, 1);
            pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_STATUS, adj0);
            pHitInfo->mBlowShrinkDmInfo.addShrinkDefenceAdj(nObjCollision::SHRINK_DEFENCE_ADJ_STATUS, adj1);
            pHitInfo->mBlowShrinkDmInfo.addBlowDefenceAdj(nObjCollision::BLOW_DEFENCE_ADJ_STATUS, adj1);
        }
        break;
    default:
        break;
    }
}

void uCharacter::callbackDamageAfter_calc(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    this->uDDOModel::callbackDamageAfter_calc(pHitInfo);
    if (getOcdCtrlPtr() == nullptr) {
        return;
    }
    getOcdCtrlPtr()->callbackDamageAfter_calc(pHitInfo);
}

void uCharacter::callbackDamageAfter_calcEnd(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (getInvincibleCtrlPtr() == nullptr) {
        return;
    }
    getInvincibleCtrlPtr()->callbackDamageAfter_calcEnd(pHitInfo);
}

void uCharacter::callbackDamageAfter_apply(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (isMaster()) {
        mDmActParam.mDamageDir.x = pHitInfo->mCommonInfo.mDamageDir.x;
        mDmActParam.mDamageDir.y = pHitInfo->mCommonInfo.mDamageDir.y;
        mDmActParam.mDamageDir.z = pHitInfo->mCommonInfo.mDamageDir.z;
        mDmActParam.mDamageDir.pad_ = 0.0f;
    }
    this->uDDOModel::callbackDamageAfter_apply(pHitInfo);
    if (isDead()) {
        return;
    }
    if (getOcdCtrlPtr() == nullptr) {
        return;
    }
    getOcdCtrlPtr()->callbackDamageAfter_apply(pHitInfo);
}

void uCharacter::makeDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    this->uDDOModel::makeDamageAttackInfo(pHitInfo);
    makeDamageAttackInfoCom(pHitInfo);
}

void uCharacter::makeDamageAttackInfoCom(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (getOcdCtrlPtr() == nullptr) {
        return;
    }
    if (getOcdCtrlPtr()->isOcdActive(1u)) {
        pHitInfo->mHpDamageInfo.addDamageAttackAdj(nObjCollision::HP_DAMAGE_ATTACK_ADJ_COMMON_NUM, getOcdCtrlPtr()->getOcdFreeParam(1u, 0u));
    }
    if (getOcdCtrlPtr()->isOcdActive(4118u)) {
        pHitInfo->mHpDamageInfo.addDamageAttackAdj(nObjCollision::HP_DAMAGE_ATTACK_ADJ_COMMON_NUM, getOcdCtrlPtr()->getOcdFreeParam(4118u, 0u));
    }
    if (getOcdCtrlPtr()->isOcdActive(3u)) {
        pHitInfo->mHpDamageInfo.addDamageAttackAdj(nObjCollision::HP_DAMAGE_ATTACK_ADJ_MAGIC, getOcdCtrlPtr()->getOcdFreeParam(3u, 0u));
    }
    if (!getOcdCtrlPtr()->isOcdActive(4120u)) {
        return;
    }
    pHitInfo->mHpDamageInfo.addDamageAttackAdj(nObjCollision::HP_DAMAGE_ATTACK_ADJ_MAGIC, getOcdCtrlPtr()->getOcdFreeParam(4120u, 0u));
}

void uCharacter::makeShlDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    this->uDDOModel::makeShlDamageAttackInfo(pHitInfo);
    makeDamageAttackInfoCom(pHitInfo);
}

void uCharacter::makeDamageDefenceInfo(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    uDDOModel::makeDamageDefenceInfo(pHitInfo);
    if (getOcdCtrlPtr() == nullptr) {
        return;
    }
    cHpDamageInfo& damageInfo = pHitInfo->mHpDamageInfo;
    if (getOcdCtrlPtr()->isOcdActive(2)) {
        damageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_PHYS, getOcdCtrlPtr()->getOcdFreeParam(2, 0));
    }
    if (getOcdCtrlPtr()->isOcdActive(0x1017)) {
        damageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_PHYS, getOcdCtrlPtr()->getOcdFreeParam(0x1017, 0));
    }
    if (getOcdCtrlPtr()->isOcdActive(4)) {
        damageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_MAGIC, getOcdCtrlPtr()->getOcdFreeParam(4, 0));
    }
    if (getOcdCtrlPtr()->isOcdActive(0x1019)) {
        damageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_MAGIC, getOcdCtrlPtr()->getOcdFreeParam(0x1019, 0));
    }
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    if (getOcdCtrlPtr()->isOcdActive(0x100a)) {
        f32 adj = getOcdCtrlPtr()->getOcdFreeParam(0x100a, 0);
        if (pAttackParam != nullptr && pAttackParam->mAttackType2 == 1) {
            adj = getOcdCtrlPtr()->getOcdFreeParam(0x100a, 1);
        }
        damageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_STATUS, adj);
    }
    if (getOcdCtrlPtr()->isOcdActive(0x100b)) {
        f32 adj = getOcdCtrlPtr()->getOcdFreeParam(0x100b, 0);
        if (pAttackParam != nullptr && pAttackParam->mAttackType2 == 1) {
            adj = getOcdCtrlPtr()->getOcdFreeParam(0x100b, 1);
        }
        damageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_STATUS, adj);
    }
    if (getOcdCtrlPtr()->isOcdActive(0x101a)) {
        damageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_STATUS, sObjCollision::getInstance()->getSystemParam(sObjCollision::SLEEP_CHANCE_HP_DAMAGE));
    }
}

void uCharacter::makeBlowShrinkAttackInfo(cBlowShrinkDmInfo* pInfo, uDDOModel* pAttacker, uDDOModel* pDefender, u32 atkAdjustUniqueId) {
    this->uDDOModel::makeBlowShrinkAttackInfo(pInfo, pAttacker, pDefender, atkAdjustUniqueId);
    makeBlowShrinkAttackInfoCom(pInfo, pAttacker, pDefender, atkAdjustUniqueId);
}

void uCharacter::makeBlowShrinkAttackInfoShl(cBlowShrinkDmInfo* pInfo, uDDOModel* pAttacker, uDDOModel* pDefender, u32 atkAdjustUniqueId) {
    this->uDDOModel::makeBlowShrinkAttackInfo(pInfo, pAttacker, pDefender, atkAdjustUniqueId);
    makeBlowShrinkAttackInfoCom(pInfo, pAttacker, pDefender, atkAdjustUniqueId);
}

void uCharacter::makeOcdDefenceInfo(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    makeOcdAttackInfoCom(pHitInfo);
}

void uCharacter::makeOcdAttackInfoCom(cHitInfoAfter* pHitInfo) {
    uDDOModel* pModel = pHitInfo->mCommonInfo.getAttckerPtr();
    if (pModel != nullptr) {
        if (!pModel->isEnemy() && !pModel->isHumanEnemy()) {
            return;
        }
        uCharacter* pChar = static_cast<uCharacter*>(pModel);
        f32 namedAdj = 0.0f;
        const cNamedParam* pNamedParam = pChar->getNamedParam();
        if (pNamedParam != nullptr) {
            namedAdj = pNamedParam->getAilmentDamage() / 100.0f;
            namedAdj -= 1.0f;
        }
        for (u32 i = 0; i < 31; i++) {
            cOcdDamageInfo::stDamageData* pData = pHitInfo->mOcdDamageInfo.getOcdDataFromIndex(i);
            if (pData != nullptr) {
                pData->addOcdAttackAdj(nObjCollision::OCD_ATTACK_ADJ_STATUS, namedAdj);
            }
        }
    }
}

void uCharacter::makeOcdAttackInfoShl(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    this->uDDOModel::makeOcdAttackInfoShl(pHitInfo);
    makeOcdAttackInfoCom(pHitInfo);
}

cNamedParam* uCharacter::getNamedParam() const {
    uControl* v0_3 = getCtrl();
    if (v0_3 != nullptr) {
        const MtDTI& t0 = v0_3->getDTI();
        MT_CTSTR v0_1 = uControlEnemy::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                if (static_cast<uControlEnemy*>(v0_3)->mRaidBossID != 0) {
                    if (getCtrl() != nullptr) {
                        if (getCtrl()->mCtrlType == 32) {
                            return sQuestManagerExt::getInstance()->getRaidBossEnemyParam(static_cast<uControlEnemy*>(getCtrl())->getRaidBossID());
                        }
                    }
                }
                return mpNamedParam;
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return mpNamedParam;
}

void uCharacter::callbackHitStopSlowRecv(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->mCommonInfo.mpChildRegion == nullptr) {
        return;
    }
    uDDOModel::callbackHitStopSlowRecv(pHitInfo);
    u32 resultTemp = pHitInfo->mCommonInfo.mHitStopSlowResultType;
    u32 hitDefenceAttr = pHitInfo->mCommonInfo.mpChildRegion->mHitStopDefenceAttr;
    switch (resultTemp) {
    case 1:
        if (hitDefenceAttr == nRegionStatus::HIT_STOP_DEFFECE_ATTR_HIT_STOP_NONE || hitDefenceAttr == nRegionStatus::HIT_STOP_DEFFECE_ATTR_HIT_STOP_SLOW_NONE) {
            resultTemp = 0;
        }
        break;
    case 2:
        if (hitDefenceAttr == nRegionStatus::HIT_STOP_DEFFECE_ATTR_HIT_SLOW_NONE || hitDefenceAttr == nRegionStatus::HIT_STOP_DEFFECE_ATTR_HIT_STOP_SLOW_NONE) {
            resultTemp = 0;
        }
        break;
    }
    pHitInfo->mCommonInfo.mHitStopSlowResultType = resultTemp;
}

__attribute__((weak)) void uCharacter::playHitStopSlow(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uCharacter::playHitStopSlow")
    /* stub */
}

void uCharacter::callbackGuard_apply(cHitInfo* pHitInfo) {
    this->uDDOModel::callbackGuard_apply(pHitInfo);
    playGuardHitStop(pHitInfo);
}

void uCharacter::playGuardHitStop(cHitInfo* pHitInfo) {
    f32 rate = 0.0f;
    f32 time = sObjCollision::getInstance()->getSystemParam(sObjCollision::GUARD_STOP_TIME);
    bool IsAttacker = false;
    if (pHitInfo->mpAtkModel != nullptr && pHitInfo->mpAtkModel == this) {
        IsAttacker = true;
    }
    startStopSloTimer(rate, time, IsAttacker, nObjCollision::INV_THROUGH_TYPE_NONE);
}

void uCharacter::callbackGuard(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->mpAtkModel == nullptr) {
        return;
    }
    if (pHitInfo->mpDfdModel == nullptr) {
        return;
    }
    this->uDDOModel::callbackGuard(pHitInfo);
    if (pHitInfo->mpGuardInfo->mGuardDefenceResultType != 2) {
        return;
    }
    if (!pHitInfo->mpDfdModel->mIsEnemy) {
        return;
    }
    if (pHitInfo->mpAtkModel == nullptr) {
        return;
    }
    if (!pHitInfo->mpAtkModel->mIsPlayer) {
        return;
    }
    if ((pHitInfo->mpAtkModel->getActMgrPtr()->getActionNo() - 8195u) <= 1u) {
        nDDOUtility::requestOnTutorialFlg(1);
    }
}

void uCharacter::callbackGuarded(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    this->uDDOModel::callbackGuarded(pHitInfo);
    playGuardHitStop(pHitInfo);
}

void uCharacter::updateHitStop() {
    if (!mIsHitStopSlow) {
        return;
    }
    if (mHitStopRno != 0) {
        f32 t0 = sWorkRate::getInstance()->calc(3u);
        f32 t1 = mHitStopSlowTimer;
        mHitStopSlowTimer = t1 - t0;
        if (mHitStopSlowTimer > 0.0f) {
            if (0.0f >= (static_cast<float>(static_cast<int>(0.5f + (1000.0f * (t1 - t0)))) / 1000.0f)) {
                mIsHitStopSlow = false;
                mIsHitStopAttacker = false;
                mHitStopRno = 0;
                mHitStopSlowTimer = 0.0f;
                if (getWorkRatePtr() != nullptr) {
                    getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_HIT_STOP);
                    getWorkRatePtr()->reUpdateRate();
                }
            }
        } else {
            if (0.0f > mHitStopSlowTimer) {
                if (0.0f >= (static_cast<float>(static_cast<int>(-0.5f + (1000.0f * (t1 - t0)))) / 1000.0f)) {
                    mIsHitStopSlow = false;
                    mIsHitStopAttacker = false;
                    mHitStopRno = 0;
                    mHitStopSlowTimer = 0.0f;
                    if (getWorkRatePtr() != nullptr) {
                        getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_HIT_STOP);
                        getWorkRatePtr()->reUpdateRate();
                    }
                }
            } else {
                mIsHitStopSlow = false;
                mIsHitStopAttacker = false;
                mHitStopRno = 0;
                mHitStopSlowTimer = 0.0f;
                if (getWorkRatePtr() != nullptr) {
                    getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_HIT_STOP);
                    getWorkRatePtr()->reUpdateRate();
                }
            }
        }
    } else {
        mHitStopRno = 1;
    }
}

void uCharacter::hitInstantDeath(bool isFall, bool isWall) {
    setInstantDeath();
}

bool uCharacter::linkCallBackNavigationMesh(cAISvPathFinding::Node& next, cAISvPathFinding::Node& current) {
    u32 en_attr = *current.mpNodeAttr;
    u32 st_attr = *next.mpNodeAttr;
    if ((st_attr | en_attr) & 0x40000000u) {
        return false;
    }
    cRouteInfoIDFlag use_info;
    u32 chk_exist = checkExistRouteAction(st_attr, en_attr, use_info);
    if (chk_exist == 1) {
        return false;
    }
    if (chk_exist == 2) {
        if (!isExecRouteAction(next, current, use_info)) {
            return false;
        }
    }
    return true;
}

u32 uCharacter::checkExistRouteAction(u32 stAttr, u32 enAttr, cRouteInfoIDFlag& dst) {
    u32 ret = ROUTEACT_RET_OK;
    if ((stAttr & 0x4) != 0 && (enAttr & 0x803) != 0) {
        ret = ROUTEACT_RET_NG;
    }
    if ((stAttr & 0x3) != 0 && (enAttr & 0x4) != 0) {
        dst.set(3);
        ret = ROUTEACT_RET_CHK_ACT;
    }
    if (((stAttr & 0x8) != 0 && (enAttr & 0x10) != 0) || ((stAttr & 0x10) != 0 && (enAttr & 0x8) != 0)) {
        dst.set(1);
        ret = ROUTEACT_RET_CHK_ACT;
    }
    if ((stAttr & 0x20) != 0 && (enAttr & 0x40) != 0) {
        dst.set(2);
        ret = ROUTEACT_RET_CHK_ACT;
    }
    if ((stAttr & 0x40) != 0 && (enAttr & 0x20) != 0) {
        dst.set(3);
        ret = ROUTEACT_RET_CHK_ACT;
    }
    if ((stAttr & 0x80) != 0 && (enAttr & 0x100) != 0) {
        dst.set(4);
        ret = ROUTEACT_RET_CHK_ACT;
    }
    if ((stAttr & 0x100) != 0 && (stAttr & 0x80) != 0) {
        dst.set(5);
        ret = ROUTEACT_RET_CHK_ACT;
    }
    if ((stAttr & 0x200) != 0 && (enAttr & 0x400) != 0) {
        dst.set(6);
        ret = ROUTEACT_RET_CHK_ACT;
    }
    if ((stAttr & 0x800) != 0 && (enAttr & 0x4) != 0) {
        dst.set(6);
        ret = ROUTEACT_RET_CHK_ACT;
    }
    return ret;
}

bool uCharacter::isExecRouteAction(cAISvPathFinding::Node& stNode, cAISvPathFinding::Node& edNode, cRouteInfoIDFlag& act) {
    cpPathFinding* p_path_finding = getPathFindingPtr();
    if (p_path_finding == nullptr) {
        return false;
    }
    
    for (u32 i = 0; i < 7; i++) {
        if (act.check(i)) {
            if (!p_path_finding->mCheckRouteInfoID.check(i)) {
                return false;
            }
        }
    }
    
    cAINavPathTrace* p_trace = p_path_finding->getNavigationMesh();
    if (p_trace == nullptr) {
        return false;
    }
    
    cAISvNavPathFinding* p_nav_sv = static_cast<cAISvNavPathFinding*>(p_trace->getPathFinding());
    f32 chk_dis = 0.0f;
    MtLineSegment line_fm;
    MtLineSegment line_to;
    f32 dis_trace = 0.0f;
    f32 dis_enabl = 0.0f;
    f32 dis_tmp = 0.0f;
    
    if (p_nav_sv != nullptr) {
        if (!p_nav_sv->getJointEdge(stNode.mNodeIndex, edNode.mNodeIndex, line_fm)) {
            return false;
        }
    
        if (!p_nav_sv->getJointEdge(edNode.mNodeIndex, stNode.mNodeIndex, line_to)) {
            return false;
        }
    
        dis_trace = MtCollision::sqrDistance(line_fm, line_to, nullptr, nullptr, 0.001f);
        chk_dis = cpPathFinding::ROUTE_ENABLE_DISTANCE;
        if (dis_trace >= chk_dis * chk_dis) {
            if (act.check(1)) {
                line_fm.p0.y = 0.0f;
                line_fm.p1.y = 0.0f;
                line_to.p0.y = 0.0f;
                line_to.p1.y = 0.0f;
                dis_trace = MtCollision::sqrDistance(line_fm, line_to, nullptr, nullptr, 0.00001f);
                dis_enabl = p_path_finding->getJumpDistance();
                dis_enabl *= dis_enabl;
                if (dis_trace > dis_enabl) {
                    return false;
                }
            }
    
            if (act.check(2)) {
                if (isObjStatus(0x4000000ull)) {
                    return false;
                }
                dis_tmp = line_to.p0.y - line_fm.p0.y;
                dis_trace = line_to.p1.y - line_fm.p1.y;
                if (dis_tmp > 0.0f && dis_trace > 0.0f) {
                    dis_tmp = dis_tmp < dis_trace ? dis_trace : dis_tmp;
                    if (dis_tmp > p_path_finding->getClimbHeight()) {
                        return false;
                    }
                }
            }
    
            if (act.check(3)) {
                dis_tmp = line_to.p0.y - line_fm.p0.y;
                dis_trace = line_to.p1.y - line_fm.p1.y;
                if (dis_tmp < 0.0f && dis_trace < 0.0f) {
                    dis_tmp = dis_tmp > dis_trace ? dis_trace : dis_tmp;
                    dis_tmp = -dis_tmp;
                    if (dis_tmp > p_path_finding->getDismountHeight()) {
                        return false;
                    }
                }
            }
        }
    }
    
    return true;
}

__attribute__((weak)) bool uCharacter::getLifeAreaPointForEnemy(cGeneralPoint* * ppDst, u32 filterObjID, f32 maxRadius, f32 minRadius) {
    DDON_STUB("uCharacter::getLifeAreaPointForEnemy")
    return {};
}

void uCharacter::callbackShrink(cHitInfoAfter* pHitInfo) {
    this->uDDOModel::callbackShrink(pHitInfo);
    if (getActMgrPtr() == nullptr) {
        return;
    }
    if (mGuardComponent.mpActionRequest == nullptr) {
        return;
    }
    if (!getActMgrPtr()->checkPriority(nAction::PRIO_DMG_SHRINK, pHitInfo, false)) {
        return;
    }
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    if (pAttackParam == nullptr) {
        return;
    }
    if (pHitInfo == nullptr) {
        return;
    }
    if (mDmActParam.mpAttackParam != nullptr) {
        mDmActParam.mpAttackParam->copy(*pAttackParam);
        rAttackParam* t0 = pHitInfo->mCommonInfo.mpAttackParamTable;
        if (t0 != mDmActParam.mpAttackParamTable) {
            if (mDmActParam.mpAttackParamTable != nullptr) {
                mDmActParam.mpAttackParamTable->release();
                mDmActParam.mpAttackParamTable = nullptr;
            }
            mDmActParam.mpAttackParamTable = t0;
            if (mDmActParam.mpAttackParamTable != nullptr) {
                t0->addRef();
            }
        }
        mDmActParam.mWeight = pHitInfo->mBlowShrinkDmInfo.mWeight;
    } else {
        rAttackParam* t0 = pHitInfo->mCommonInfo.mpAttackParamTable;
        if (t0 != mDmActParam.mpAttackParamTable) {
            if (mDmActParam.mpAttackParamTable != nullptr) {
                mDmActParam.mpAttackParamTable->release();
                mDmActParam.mpAttackParamTable = nullptr;
            }
            mDmActParam.mpAttackParamTable = t0;
            if (mDmActParam.mpAttackParamTable != nullptr) {
                t0->addRef();
            }
        }
        mDmActParam.mWeight = pHitInfo->mBlowShrinkDmInfo.mWeight;
    }
}

void uCharacter::callbackShrinkSub(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    if (pAttackParam == nullptr) {
        return;
    }
    if (mDmActParam.mpAttackParam != nullptr) {
        mDmActParam.mpAttackParam->copy(*pAttackParam);
        rAttackParam* t0 = pHitInfo->mCommonInfo.mpAttackParamTable;
        if (t0 != mDmActParam.mpAttackParamTable) {
            if (mDmActParam.mpAttackParamTable != nullptr) {
                mDmActParam.mpAttackParamTable->release();
                mDmActParam.mpAttackParamTable = nullptr;
            }
            mDmActParam.mpAttackParamTable = t0;
            if (mDmActParam.mpAttackParamTable != nullptr) {
                t0->addRef();
            }
        }
        mDmActParam.mWeight = pHitInfo->mBlowShrinkDmInfo.mWeight;
    } else {
        rAttackParam* t0 = pHitInfo->mCommonInfo.mpAttackParamTable;
        if (t0 != mDmActParam.mpAttackParamTable) {
            if (mDmActParam.mpAttackParamTable != nullptr) {
                mDmActParam.mpAttackParamTable->release();
                mDmActParam.mpAttackParamTable = nullptr;
            }
            mDmActParam.mpAttackParamTable = t0;
            if (mDmActParam.mpAttackParamTable != nullptr) {
                t0->addRef();
            }
        }
        mDmActParam.mWeight = pHitInfo->mBlowShrinkDmInfo.mWeight;
    }
}

void uCharacter::stDmActColParam::setAttackParam(const cAttackParam* pParam) {
    if (mpAttackParam == nullptr) {
        return;
    }
    mpAttackParam->copy(*pParam);
}

void uCharacter::stDmActColParam::setAttackParamTable(rAttackParam* pParam) {
    if (pParam == mpAttackParamTable) {
        return;
    }
    if (mpAttackParamTable != nullptr) {
        mpAttackParamTable->release();
        mpAttackParamTable = nullptr;
    }
    mpAttackParamTable = pParam;
    if (pParam == nullptr) {
        return;
    }
    pParam->addRef();
}

void uCharacter::callbackBlow(cHitInfoAfter* pHitInfo) {
    this->uDDOModel::callbackBlow(pHitInfo);
    if (getActMgrPtr() == nullptr) {
        return;
    }
    if (mGuardComponent.mpActionRequest == nullptr) {
        return;
    }
    if (!getActMgrPtr()->checkPriority(nAction::PRIO_DMG_BLOW, pHitInfo, false)) {
        return;
    }
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    if (pAttackParam == nullptr) {
        return;
    }
    if (mDmActParam.mpAttackParam != nullptr) {
        mDmActParam.mpAttackParam->copy(*pAttackParam);
        rAttackParam* t0 = pHitInfo->mCommonInfo.mpAttackParamTable;
        if (t0 != mDmActParam.mpAttackParamTable) {
            if (mDmActParam.mpAttackParamTable != nullptr) {
                mDmActParam.mpAttackParamTable->release();
                mDmActParam.mpAttackParamTable = nullptr;
            }
            mDmActParam.mpAttackParamTable = t0;
            if (mDmActParam.mpAttackParamTable != nullptr) {
                t0->addRef();
            }
        }
        mDmActParam.mWeight = pHitInfo->mBlowShrinkDmInfo.mWeight;
    } else {
        rAttackParam* t0 = pHitInfo->mCommonInfo.mpAttackParamTable;
        if (t0 != mDmActParam.mpAttackParamTable) {
            if (mDmActParam.mpAttackParamTable != nullptr) {
                mDmActParam.mpAttackParamTable->release();
                mDmActParam.mpAttackParamTable = nullptr;
            }
            mDmActParam.mpAttackParamTable = t0;
            if (mDmActParam.mpAttackParamTable != nullptr) {
                t0->addRef();
            }
        }
        mDmActParam.mWeight = pHitInfo->mBlowShrinkDmInfo.mWeight;
    }
}

bool uCharacter::callbackShake(cHitInfoAfter* pHitInfo) {
    return this->uDDOModel::callbackShake(pHitInfo);
}

bool uCharacter::callbackDown(cHitInfoAfter* pHitInfo) {
    return this->uDDOModel::callbackDown(pHitInfo);
}

void uCharacter::callbackStorm(cHitInfoAfter* pHitInfo) {
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    if (pAttackParam == nullptr) {
        return;
    }
    if (mDmActParam.mpAttackParam != nullptr) {
        mDmActParam.mpAttackParam->copy(*pAttackParam);
        rAttackParam* t0 = pHitInfo->mCommonInfo.mpAttackParamTable;
        if (t0 != mDmActParam.mpAttackParamTable) {
            if (mDmActParam.mpAttackParamTable != nullptr) {
                mDmActParam.mpAttackParamTable->release();
                mDmActParam.mpAttackParamTable = nullptr;
            }
            mDmActParam.mpAttackParamTable = t0;
            if (mDmActParam.mpAttackParamTable != nullptr) {
                t0->addRef();
            }
        }
    } else {
        rAttackParam* t0 = pHitInfo->mCommonInfo.mpAttackParamTable;
        if (t0 != mDmActParam.mpAttackParamTable) {
            if (mDmActParam.mpAttackParamTable != nullptr) {
                mDmActParam.mpAttackParamTable->release();
                mDmActParam.mpAttackParamTable = nullptr;
            }
            mDmActParam.mpAttackParamTable = t0;
            if (mDmActParam.mpAttackParamTable != nullptr) {
                t0->addRef();
            }
        }
    }
}

bool uCharacter::isEnableQuake(cHitInfoAfter* pHitInfo) {
    if (getActMgrPtr() != nullptr) {
        if (mGuardComponent.mpActionRequest != nullptr) {
            return getActMgrPtr()->checkPriority(nAction::PRIO_DMG_QUAKE, pHitInfo, false);
        }
    }
    return false;
}

bool uCharacter::isEnableStorm(cHitInfoAfter* pHitInfo) {
    if (getActMgrPtr() != nullptr) {
        if (mGuardComponent.mpActionRequest != nullptr) {
            if (getActMgrPtr()->checkPriority(nAction::PRIO_DMG_STORM, pHitInfo, false)) {
                return pHitInfo->mCommonInfo.mpAttackParam != nullptr;
            }
        }
    }
    return false;
}

void uCharacter::callbackReqOcdAction(cOcdInfo& OcdInfo, bool initFlag) {
    if (getActMgrPtr() == nullptr || getActionRequestPtr() == nullptr) {
        return;
    }
    if (isDead()) {
        return;
    }
    u32 actNo;
    nAction::ACT_PRIO priority;
    if (isObjStatusOld(0x200)) {
        actNo = OcdInfo.getOcdActParam().getInitDownActNo();
        priority = OcdInfo.getOcdActParam().getInitDownActPrio();
        if (actNo == -1) {
            return;
        }
        if (!getActMgrPtr()->checkPriority(priority, nullptr, false)) {
            return;
        }
    } else if (!isObjStatusOld(0x1)) {
        actNo = OcdInfo.getOcdActParam().getInitActionNo();
        priority = OcdInfo.getOcdActParam().getInitActPriority();
        if (actNo == -1) {
            return;
        }
        if (!getActMgrPtr()->checkPriority(priority, nullptr, false)) {
            return;
        }
        MtVector3 dir = nDDOMath::normalizeOwnerXZ(mDmActParam.getDamageDir(), *this);
        MtMatrix mat;
        nDDOMath::calcRotateVectorYZPos(mat, MtVector3::AxisY, dir, MtVector3::Zero);
        mDamageQuat.setRotationMatrix(mat);
    } else {
        actNo = OcdInfo.getOcdActParam().getInitLandActNo();
        priority = OcdInfo.getOcdActParam().getInitLandActPrio();
        if (actNo == -1) {
            return;
        }
        if (!getActMgrPtr()->checkPriority(priority, nullptr, false)) {
            return;
        }
    }
    getActionRequestPtr()->setDamageAction(actNo);
}

void uCharacter::callbackChecked(cHitInfo* pHitInfo) {
    this->uDDOModel::callbackChecked(pHitInfo);
    if (getOcdCtrlPtr() == nullptr) {
        return;
    }
    getOcdCtrlPtr()->callbackChecked(pHitInfo);
}

bool uCharacter::makeDamageVec(nObjCollision::stDmageVecInfo* pInfo, nObjCollision::REACTION_TYPE reactionTyep, bool isAir, u32 type) {
    if (mDmActParam.getAttackParam() != nullptr) {
        if (reactionTyep != nObjCollision::REACTION_BLOW) {
            if (reactionTyep == nObjCollision::REACTION_STORM) {
                return makeDamageVec(pInfo, reactionTyep, isAir, type, mDmActParam.getAttackParam()->mWindReactionLv2);
            } else {
                if (reactionTyep == nObjCollision::REACTION_SHRINK) {
                    if (isAir) {
                        return makeDamageVec(pInfo, reactionTyep, isAir, type, (mDmActParam.getAttackParam()->mAirShrinkLv2 == 0) ? static_cast<u8>(1) : mDmActParam.getAttackParam()->mAirShrinkLv2);
                    } else {
                        return makeDamageVec(pInfo, reactionTyep, isAir, type, mDmActParam.getAttackParam()->mGroundShrinkLv2);
                    }
                } else {
                    return false;
                }
            }
        } else {
            return makeDamageVec(pInfo, reactionTyep, isAir, type, ((*(!isAir ? (&mDmActParam.getAttackParam()->mGroundBlowLv2) : (&mDmActParam.getAttackParam()->mAirBlowLv2))) == 0) ? static_cast<u8>(1) : (*(!isAir ? (&mDmActParam.getAttackParam()->mGroundBlowLv2) : (&mDmActParam.getAttackParam()->mAirBlowLv2))));
        }
    } else {
        return false;
    }
}

bool uCharacter::makeDamageVec(nObjCollision::stDmageVecInfo* pInfo, nObjCollision::REACTION_TYPE reactionTyep, bool isAir, u32 type, u32 Lv) {
    const cAttackParam* pAttackParam = mDmActParam.getAttackParam();
    if (pAttackParam != nullptr) {
        if (Lv == 0) {
            return false;
        } else {
            if (Lv == 5) {
                if (reactionTyep != nObjCollision::REACTION_BLOW) {
                    if (reactionTyep == nObjCollision::REACTION_STORM) {
                        pInfo->mSpeedXZ = pAttackParam->mWindReactionSpeedZ;
                        pInfo->mAccelerateXZ = pAttackParam->mWindReactionAccelerateZ;
                        pInfo->mSpeedY = pAttackParam->mWindReactionSpeedY;
                        pInfo->mGravityY = pAttackParam->mWindReactionGravityY;
                        return true;
                    } else {
                        if (reactionTyep == nObjCollision::REACTION_SHRINK) {
                            if (isAir) {
                                pInfo->mSpeedXZ = pAttackParam->mAirShrinkSpeedZ;
                                pInfo->mAccelerateXZ = pAttackParam->mAirShrinkAccelerateZ;
                                pInfo->mSpeedY = pAttackParam->mAirShrinkSpeedY;
                                pInfo->mGravityY = pAttackParam->mAirShrinkGravityY;
                            } else {
                                pInfo->mSpeedXZ = pAttackParam->mGroundShrinkSpeedZ;
                                pInfo->mAccelerateXZ = pAttackParam->mGroundShrinkAccelerateZ;
                                pInfo->mSpeedY = pAttackParam->mGroundShrinkSpeedY;
                                pInfo->mGravityY = pAttackParam->mGroundShrinkGravityY;
                            }
                            return true;
                        } else {
                            return false;
                        }
                    }
                } else {
                    if (isAir) {
                        pInfo->mSpeedXZ = pAttackParam->mAirBlowSpeedZ;
                        pInfo->mAccelerateXZ = pAttackParam->mAirBlowAccelerateZ;
                        pInfo->mSpeedY = pAttackParam->mAirBlowSpeedY;
                        pInfo->mGravityY = pAttackParam->mAirBlowGravityY;
                    } else {
                        pInfo->mSpeedXZ = pAttackParam->mGroundBlowSpeedZ;
                        pInfo->mAccelerateXZ = pAttackParam->mGroundBlowAccelerateZ;
                        pInfo->mSpeedY = pAttackParam->mGroundBlowSpeedY;
                        pInfo->mGravityY = pAttackParam->mGroundBlowGravityY;
                    }
                    return true;
                }
            } else {
                if (reactionTyep != nObjCollision::REACTION_BLOW) {
                    if (reactionTyep == nObjCollision::REACTION_STORM) {
                        nObjCollision::SHRINK_BLOW_TYPE t0 = sObjCollision::getInstance()->getShrinkBlowTypeWind(isAir);
                        if (t0 == nObjCollision::SHRINK_BLOW_TYPE_NON) {
                            return false;
                        } else {
                            const cShrinkBlowValue* pData = sObjCollision::getInstance()->getShBlValue(t0, Lv);
                            if (pData != nullptr) {
                                pInfo->mSpeedXZ = pData->mSpeedXZ;
                                pInfo->mAccelerateXZ = pData->mAccelerateXZ;
                                pInfo->mSpeedY = pData->mSpeedY;
                                pInfo->mGravityY = pData->mGravityY;
                                return true;
                            } else {
                                return false;
                            }
                        }
                    } else {
                        if (reactionTyep == nObjCollision::REACTION_SHRINK) {
                            nObjCollision::SHRINK_BLOW_TYPE t2 = sObjCollision::getInstance()->getShrinkBlowTypeShrink(type, isAir);
                            if (t2 == nObjCollision::SHRINK_BLOW_TYPE_NON) {
                                return false;
                            } else {
                                const cShrinkBlowValue* pData = sObjCollision::getInstance()->getShBlValue(t2, Lv);
                                if (pData != nullptr) {
                                    pInfo->mSpeedXZ = pData->mSpeedXZ;
                                    pInfo->mAccelerateXZ = pData->mAccelerateXZ;
                                    pInfo->mSpeedY = pData->mSpeedY;
                                    pInfo->mGravityY = pData->mGravityY;
                                    return true;
                                } else {
                                    return false;
                                }
                            }
                        } else {
                            return false;
                        }
                    }
                } else {
                    nObjCollision::SHRINK_BLOW_TYPE t1 = sObjCollision::getInstance()->getShrinkBlowTypeBlow(type, isAir);
                    if (t1 == nObjCollision::SHRINK_BLOW_TYPE_NON) {
                        return false;
                    } else {
                        const cShrinkBlowValue* pData = sObjCollision::getInstance()->getShBlValue(t1, Lv);
                        if (pData != nullptr) {
                            pInfo->mSpeedXZ = pData->mSpeedXZ;
                            pInfo->mAccelerateXZ = pData->mAccelerateXZ;
                            pInfo->mSpeedY = pData->mSpeedY;
                            pInfo->mGravityY = pData->mGravityY;
                            return true;
                        } else {
                            return false;
                        }
                    }
                }
            }
        }
    } else {
        return false;
    }
}

void uCharacter::stDmActColParam::setAttackParam(u64 uID) {
    u32 t0 = sObjCollision::getInstance()->extractTableUID(uID);
    u32 attackParamIndex = sObjCollision::getInstance()->extractParamIndex(uID);
    rAttackParam* pTable = sObjCollision::getInstance()->findAttackParamTable(t0);
    if (pTable != nullptr) {
        rAttackParam* v1_3;
        if (mpAttackParamTable == pTable) {
            v1_3 = pTable;
        } else {
            if (mpAttackParamTable != nullptr) {
                mpAttackParamTable->release();
                mpAttackParamTable = nullptr;
            }
            mpAttackParamTable = pTable;
            pTable->addRef();
            v1_3 = mpAttackParamTable;
        }
        cAttackParam* t1 = v1_3->getData(attackParamIndex);
        if (t1 != nullptr) {
            if (mpAttackParam != nullptr) {
                mpAttackParam->copy(*t1);
                return;
            }
        }
    }
}

void uCharacter::clearOcdAll() {
    cpOcdCtrl* pOcdCtrl = getOcdCtrlPtr();
    unsigned int i0_3;
    if (pOcdCtrl == nullptr) {
        return;
    } else {
        i0_3 = 1;
    }
    for (;;) {
        pOcdCtrl->reqOcdCure(i0_3);
        if ((i0_3 + 1u) != 28) {
            i0_3 += 1u;
        } else {
            break;
        }
    }
    for (unsigned int i2_3 = 4097; i2_3 != 4128; i2_3 += 1u) {
        pOcdCtrl->reqOcdCure(i2_3);
    }
    pOcdCtrl->reqOcdCure(8193u);
    pOcdCtrl->reqOcdCure(8194u);
    pOcdCtrl->reqOcdCure(8195u);
    pOcdCtrl->reqOcdCure(8196u);
    pOcdCtrl->reqOcdCure(8197u);
}

f32 uCharacter::getMotionInterFrame(u32 mot_no) {
    u32 bank = (mot_no >> 8) & 0xf;
    u32 index = mot_no & 0xff;
    if (mpMotionParam[bank] != nullptr) {
        cMotionParam* pMotParam = mpMotionParam[bank]->getData(index);
        if (pMotParam != nullptr) {
            return pMotParam->mInterFrame;
        }
    }
    return -1.0f;
}

void uCharacter::setMotionParam(rMotionParam* pRes, u32 bank) {
    if (bank <= 15u) {
        if (mpMotionParam[bank] != nullptr) {
            mpMotionParam[bank]->cResource::release();
            mpMotionParam[bank] = nullptr;
        }
        if (pRes != nullptr) {
            pRes->addRef();
        }
        mpMotionParam[bank] = pRes;
    }
}

u32 uCharacter::getEnemyID() const {
    return 0;
}

u32 uCharacter::getThinkMode() {
    return 0;
}

void uCharacter::setThinkMode(u32) {
}

void uCharacter::callbackAttackEva(cHitInfo* pHitInfo) {
    cEvaluationName::cEvaluation* p_eva = getEvaluation();
    if (p_eva == nullptr) {
        return;
    }
    if (pHitInfo == nullptr) {
        return;
    }
    uDDOModel* t1 = pHitInfo->mpDfdModel;
    if (t1 == nullptr) {
        return;
    }
    cEvaluationName::cEvaluation::EVALUATION_RESULT frame64(p_eva->getCategoryData(13u));
    u32 t3 = frame64.mEvalutionCategory;
    if (t3 != 13) {
        return;
    }
    f32 t4 = frame64.mEvalutionCategoryHosei;
    uDDOModel* t5 = pHitInfo->mpDfdModel;
    p_eva->perNeverEvaValue(static_cast<MtObject*>(t5), t4);
}

void uCharacter::callbackCreateNodeEva(cHitNode* pHitNode) {
    if (pHitNode == nullptr) {
        return;
    }
    const cCollNode* pNolCode = pHitNode->getCollNode();
    if (pNolCode != nullptr && (pNolCode->mColNodeFlag & 1u) != 0) {
        cEvaluationName::cEvaluation* p_eva = getEvaluation();
        if (p_eva != nullptr) {
            uDDOModel* pEvaTop = p_eva->getEvaHighUnit();
            if (pEvaTop != nullptr) {
                cEvaluationName::cEvaluation::EVALUATION_RESULT data = p_eva->getCategoryData(13);
                if (data.mEvalutionCategory == 13) {
                    p_eva->perNeverEvaValue(pEvaTop, data.mEvalutionCategoryEizokuHosei);
                }
            }
        }
    }
}

void uCharacter::callbackDamageAfterEva(cHitInfoAfter* pHitInfo) {
    cEvaluationName::cEvaluation* p_eva = getEvaluation();
    if (p_eva == nullptr || pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->mCommonInfo.getAttckerPtr() == nullptr) {
        return;
    }
    if (pHitInfo->mCommonInfo.mpAttackParam == nullptr) {
        return;
    }
    HP_DATATYPE hp = getHp(0);
    HP_DATATYPE hpMax = getHpMax(0);
    if (hp == 0 || hpMax == 0) {
        return;
    }
    HP_DATATYPE oldHp = hp + pHitInfo->mHpDamageInfo.mDamage;
    if (oldHp < hpMax / 3) {
        oldHp = hpMax / 3;
    }
    if (static_cast<f64>(oldHp) > 0.0) {
        f64 hpPer = pHitInfo->mHpDamageInfo.mDamage / static_cast<f64>(oldHp);
        f32 calcEnd = hpPer * 100.0;
        cEvaluationName::cEvaluation::EVALUATION_RESULT data;
        if (pHitInfo->mCommonInfo.mpAttackParam->mRangeType2 == 2) {
            data = p_eva->getCategoryData(12);
        } else {
            data = p_eva->getCategoryData(1);
        }
        if (data.mEvalutionCategory != 0) {
            f32 calc1 = fabs(calcEnd) * data.mEvalutionCategoryHosei;
            if (calc1 <= 1.0f) {
                calc1 = 1.0f;
            }
            f32 calc2 = fabs(calcEnd) * data.mEvalutionCategoryEizokuHosei;
            if (calc2 <= 1.0f) {
                calc2 = 1.0f;
            }
            if (pHitInfo->mCommonInfo.getAttckerPtr() != nullptr && pHitInfo->mCommonInfo.getAttckerPtr()->isHuman()) {
                uHuman* pHuman = static_cast<uHuman*>(pHitInfo->mCommonInfo.getAttckerPtr());
                if (pHuman != nullptr && pHuman->getContextPlayerInfo() != nullptr) {
                    s32 level;
                    s32 param;
                    f32 abilityrate;
                    if (pHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0206, level, param, 0)) {
                        abilityrate = param / 100.0f;
                        calc1 *= abilityrate;
                        calc2 *= abilityrate;
                    }
                    if (pHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0208, level, param, 0)) {
                        abilityrate = param / 100.0f;
                        calc1 *= abilityrate;
                        calc2 *= abilityrate;
                    }
                    if (pHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0337, level, param, 0)) {
                        abilityrate = param / 100.0f;
                        calc1 *= abilityrate;
                        calc2 *= abilityrate;
                    }
                }
            }
            p_eva->addEvaluation(pHitInfo->mCommonInfo.getAttckerPtr(), data.mEvalutionCategory, calc1, data.mEvalutionCategoryDecPer, false, true, calc2, false);
        }
    }
}

void uCharacter::setMyDirByDamageVec(nObjCollision::DM_REACTION_DIR dir, const MtVector3& dmVec) {
    MtVector3 finalMyDir(dmVec);
    switch (dir) {
    case nObjCollision::DIR_FRONT:
        setFinalDirByFrame(finalMyDir, 0.0f);
        break;
    case nObjCollision::DIR_BACK:
        setFinalDirByFrame(finalMyDir * -1.0f, 0.0f);
        break;
    case nObjCollision::DIR_LEFT: {
        f32 rot = -1.57079649f;
        MtMatrix mat;
        mat.setRotateY(rot);
        finalMyDir = finalMyDir.transform(mat);
        setFinalDirByFrame(finalMyDir, 0.0f);
        break;
    }
    case nObjCollision::DIR_RIGHT: {
        f32 rot = 1.57079649f;
        MtMatrix mat;
        mat.setRotateY(rot);
        finalMyDir = finalMyDir.transform(mat);
        setFinalDirByFrame(finalMyDir, 0.0f);
        break;
    }
    }
    setQuat(getFinalQuat());
}

u32 uCharacter::decideDamageReaction4Dir(cHitInfoAfter* pHitInfo, u32 ActNoF, u32 ActNoB, u32 ActNoL, u32 ActNoR, bool isAdjustDir) {
    if (pHitInfo == nullptr) {
        return ActNoF;
    }
    MtVector3 dmDir(pHitInfo->mCommonInfo.mDamageDir);
    return decideDamageReaction4Dir(dmDir, ActNoF, ActNoB, ActNoL, ActNoR, isAdjustDir);
}

u32 uCharacter::decideDamageReaction2DirFB(cHitInfoAfter* pHitInfo, u32 ActNoF, u32 ActNoB, bool isAdjustDir) {
    if (pHitInfo == nullptr) {
        return ActNoF;
    }
    MtVector3 dmDir(pHitInfo->mCommonInfo.mDamageDir);
    return decideDamageReaction2DirFB(dmDir, ActNoF, ActNoB, isAdjustDir);
}

u32 uCharacter::decideDamageReaction2DirLR(cHitInfoAfter* pHitInfo, u32 ActNoL, u32 ActNoR, bool isAdjustDir) {
    if (pHitInfo == nullptr) {
        return ActNoL;
    }
    MtVector3 dmDir(pHitInfo->mCommonInfo.mDamageDir);
    return decideDamageReaction2DirFB(dmDir, ActNoL, ActNoR, isAdjustDir);
}

u32 uCharacter::decideDamageReactionOnlyFront(const MtVector3& dmVector, u32 ActNoF, bool isAdjustDir) {
    MtVector3 curDir = getFinalQuat().getDirection();
    MtVector3 curDir2D = nDDOMath::normalizeOwnerXZ(curDir, *this);
    MtVector3 dmDir2D = nDDOMath::normalizeOwnerXZ(dmVector, *this);
    nObjCollision::DM_REACTION_DIR dir = nObjCollision::DIR_FRONT;
    if (isAdjustDir) {
        setMyDirByDamageVec(dir, dmDir2D);
    }
    return ActNoF;
}

u32 uCharacter::decideDamageReactionOnlyFront(cHitInfoAfter* pHitInfo, u32 ActNoF, bool isAdjustDir) {
    if (pHitInfo == nullptr) {
        return ActNoF;
    }
    MtVector3 dmDir(pHitInfo->mCommonInfo.mDamageDir);
    return decideDamageReactionOnlyFront(dmDir, ActNoF, isAdjustDir);
}

bool uCharacter::callbackMotRateCheck(uModel::Motion* pMotion) {
    return false;
}

void uCharacter::effectCondistionFromScr() {
}

bool uCharacter::createEnemyNpcHeadUI() {
    bool is_created = false;
    uControl* const ctrl = getCtrl();
    if (ctrl != nullptr) {
        if (ctrl->isNpc()) {
            uControlNpc* const ctrl_npc = static_cast<uControlNpc*>(ctrl);
            if (mpGUIGaugeNpc != nullptr) {
                mpGUIGaugeNpc->kill();
                mpGUIGaugeNpc = nullptr;
            }
            uGUIGaugeNpc* const gauge_npc = new (16u) uGUIGaugeNpc;
            is_created = true;
            if (gauge_npc != nullptr) {
                gauge_npc->setUnit(this);
                gauge_npc->setObjectName(
                    // workaround
                    reinterpret_cast<const MtString*>(reinterpret_cast<const u8*>(ctrl_npc) + 0x288)->ptr()
                );
                gauge_npc->setTitleName(ctrl_npc->getClassName());
                gauge_npc->setMode(ctrl_npc->isAttend() ? uGUIGaugeNpcBase::MODE_DEFENCE : uGUIGaugeNpcBase::MODE_NPC);
                sUnit::getInstance()->addBottom(LINE_18, gauge_npc, sUnitExt::GPT_UI_SUB);
                mpGUIGaugeNpc = gauge_npc;
            }
        }
    }
    return is_created;
}

void uCharacter::createEnemyHeadUI() {
    if (!mIsEnemy && !mIsHumanEnemy) {
        return;
    }
    if (createEnemyNpcHeadUI()) {
        return;
    }
    if (mpGUIGaugeEnemy != nullptr) {
        mpGUIGaugeEnemy->kill();
        mpGUIGaugeEnemy = nullptr;
    }
    uGUIGaugeEnemy* gauge_enemy = new (16) uGUIGaugeEnemy();
    if (gauge_enemy != nullptr) {
        gauge_enemy->setCharacter(this);
        // workaround
        constexpr size_t t1 = 0xd6c;
        *reinterpret_cast<bool*>(reinterpret_cast<u8*>(gauge_enemy) + t1) = true;
        sUnit::getInstance()->addBottom(LINE_18, gauge_enemy, sUnitExt::GPT_UI_SUB);
        mpGUIGaugeEnemy = gauge_enemy;
    }
}

void uCharacter::startForceDispGaugeEnemy() {
    if (mpGUIGaugeEnemy == nullptr) {
        return;
    }
    mpGUIGaugeEnemy->startForceDisp();
}

bool uCharacter::isRaidBoss() const {
    uControl* pCtrl = getCtrl();
    if ((pCtrl != nullptr) && pCtrl->isKindOf(uControlEnemy::DTI)) {
        return reinterpret_cast<uControlEnemy*>(pCtrl)->mRaidBossID != 0;
    }
    return false;
}

void uCharacter::callbackMoveFreeze_On() {
}

void uCharacter::callbackMoveFreeze_Update() {
}

void uCharacter::callbackMoveFreeze_Off() {
}

void uCharacter::setNamedId(u32 namedId) {
    if ((mpNamedParam = sSetManager::getInstance()->getNamedData(namedId)) == nullptr) {
        return;
    }
    mNamedNo = namedId;
}

const MtDTI& uCharacter::getDTI() const {
    return uCharacter::DTI;
}

u32 uCharacter::actionConvert(u32 actNo) {
    return actNo;
}

cEvaluationName::cEvaluation* uCharacter::getEvaluation() {
    return nullptr;
}

bool uCharacter::isUseAdvBgmEnemy() const {
    return false;
}

