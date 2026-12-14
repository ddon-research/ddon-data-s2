// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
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
#include "nJobParam.h"
#include "nObjCollision.h"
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

const MtDTI& uCharacter::getDTI() const {
    return uCharacter::DTI;
}

__attribute__((noinline)) uCharacter::~uCharacter() {
    DDON_STUB("uCharacter::~uCharacter")
    /* stub */
}

__attribute__((weak)) void uCharacter::setup() {
    DDON_STUB("uCharacter::setup")
    /* stub */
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

__attribute__((weak)) void uCharacter::setParent(uCoord* pparent, s32 parent_no) {
    DDON_STUB("uCharacter::setParent")
    /* stub */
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

void uCharacter::callbackMoveBegin() {
    if (mpShakeCtrl == nullptr) {
        return;
    }
    mpShakeCtrl->setActive(true);
}

__attribute__((weak)) void uCharacter::before() {
    DDON_STUB("uCharacter::before")
    /* stub */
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

u32 uCharacter::actionConvert(u32 actNo) {
    return actNo;
}

void uCharacter::updateMotion() {
    if ((this->uDDOModel::mUnitId & 16u) != 0) {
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

void uCharacter::updateMatrix() {
    if (mpIKCtrl != nullptr) {
        mpIKCtrl->updateIKHandle();
    }
    updateLocalMatrix();
    updateWorldMatrix();
}

void uCharacter::callbackUpdateAfter() {
    if (mpVibration == nullptr) {
        return;
    }
    mpVibration->updateSequence();
}

__attribute__((weak)) void uCharacter::updatePosition() {
    DDON_STUB("uCharacter::updatePosition")
    /* stub */
}

__attribute__((weak)) void uCharacter::after() {
    DDON_STUB("uCharacter::after")
    /* stub */
}

__attribute__((weak)) void uCharacter::moveMotionEx() {
    DDON_STUB("uCharacter::moveMotionEx")
    /* stub */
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
    // Approximate from the ELF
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

__attribute__((weak)) void uCharacter::callbackInjured(bool setupFlag) {
    DDON_STUB("uCharacter::callbackInjured")
    /* stub */
}

__attribute__((weak)) void uCharacter::callbackLost(bool setupFlag) {
    DDON_STUB("uCharacter::callbackLost")
    /* stub */
}

__attribute__((weak)) void uCharacter::callbackRescue(u32 unitParam, u32 touchtype) {
}

__attribute__((weak)) void uCharacter::callbackOcdRescue(u32 ocdType) {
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
    if ((this->uDDOModel::mUnitId & 2u) == 0) {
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
    // Approximate from the ELF
    if (mGuardComponent.mpLayout == nullptr) {
        return;
    }
    if (getStateLivePtr() == nullptr) {
        return;
    }
    if (getStateLivePtr()->getStateNo() == 516) {
        return;
    }
    if (getLayoutPtr()->isInsideLifeArea() == true) {
        if (forceReturnTeritory) {
            callbackReturnTerritory(false);
        }
    } else {
        callbackReturnTerritory(false);
    }
}

bool uCharacter::isReturnTerritoryFlag() {
    if (getStateLivePtr() != nullptr) {
        return getStateLivePtr()->getStateNo() == 516;
    } else {
        return false;
    }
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

__attribute__((weak)) void uCharacter::callbackMoveFreeze_On() {
}

__attribute__((weak)) void uCharacter::callbackMoveFreeze_Update() {
}

__attribute__((weak)) void uCharacter::callbackMoveFreeze_Off() {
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

__attribute__((weak)) u32 uCharacter::replaceCollisionAttr(u32 attr, const cCollNode* pCollNode) {
    DDON_STUB("uCharacter::replaceCollisionAttr")
    return {};
}

__attribute__((weak)) void uCharacter::updateHitStop() {
    DDON_STUB("uCharacter::updateHitStop")
    /* stub */
}

void uCharacter::hitInstantDeath(bool isFall, bool isWall) {
    setInstantDeath();
}

__attribute__((weak)) void uCharacter::initObjCollision() {
    DDON_STUB("uCharacter::initObjCollision")
    /* stub */
}

__attribute__((weak)) void uCharacter::initScrCollision() {
    DDON_STUB("uCharacter::initScrCollision")
    /* stub */
}

__attribute__((weak)) void uCharacter::initEfcSequence(cpSequenceCtrl* pSeqCtrl) {
    DDON_STUB("uCharacter::initEfcSequence")
    /* stub */
}

__attribute__((weak)) void uCharacter::effectCondistionFromScr() {
}

void uCharacter::clearOcdAll() {
    // Approximate from the ELF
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

__attribute__((weak)) void uCharacter::updateObjStatus() {
    DDON_STUB("uCharacter::updateObjStatus")
    /* stub */
}

__attribute__((weak)) void uCharacter::updateMotionParamEx() {
    DDON_STUB("uCharacter::updateMotionParamEx")
    /* stub */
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

__attribute__((weak)) f32 uCharacter::getActRotateSpeed(u32 actNo) {
    DDON_STUB("uCharacter::getActRotateSpeed")
    return {};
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

void uCharacter::callbackGuard_apply(cHitInfo* pHitInfo) {
    this->uDDOModel::callbackGuard_apply(pHitInfo);
    playGuardHitStop(pHitInfo);
}

void uCharacter::callbackShrink(cHitInfoAfter* pHitInfo) {
    // Approximate from the ELF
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

void uCharacter::callbackBlow(cHitInfoAfter* pHitInfo) {
    // Approximate from the ELF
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

void uCharacter::callbackStorm(cHitInfoAfter* pHitInfo) {
    // Approximate from the ELF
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

bool uCharacter::isEnableQuake(cHitInfoAfter* pHitInfo) {
    if (getActMgrPtr() != nullptr) {
        if (mGuardComponent.mpActionRequest != nullptr) {
            return getActMgrPtr()->checkPriority(nAction::PRIO_DMG_QUAKE, pHitInfo, false);
        }
    }
    return false;
}

void uCharacter::callbackShrinkSub(cHitInfoAfter* pHitInfo) {
    // Approximate from the ELF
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

void uCharacter::makeDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    this->uDDOModel::makeDamageAttackInfo(pHitInfo);
    makeDamageAttackInfoCom(pHitInfo);
}

void uCharacter::makeShlDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    this->uDDOModel::makeShlDamageAttackInfo(pHitInfo);
    makeDamageAttackInfoCom(pHitInfo);
}

__attribute__((weak)) void uCharacter::makeDamageDefenceInfo(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uCharacter::makeDamageDefenceInfo")
    /* stub */
}

__attribute__((weak)) void uCharacter::makeDamageAttackInfoCom(cHitInfoAfter* pHitInfo) {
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

__attribute__((weak)) void uCharacter::applyOcdDamageAdj(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uCharacter::applyOcdDamageAdj")
    /* stub */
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

__attribute__((weak)) void uCharacter::makeOcdAttackInfoShl(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uCharacter::makeOcdAttackInfoShl")
    /* stub */
}

__attribute__((weak)) void uCharacter::makeOcdAttackInfoCom(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uCharacter::makeOcdAttackInfoCom")
    /* stub */
}

__attribute__((weak)) void uCharacter::callbackHitStopSlowRecv(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uCharacter::callbackHitStopSlowRecv")
    /* stub */
}

__attribute__((weak)) void uCharacter::playHitStopSlow(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uCharacter::playHitStopSlow")
    /* stub */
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
    if ((pHitInfo->mpDfdModel->mUnitId & 2u) == 0) {
        return;
    }
    if (pHitInfo->mpAtkModel == nullptr) {
        return;
    }
    if ((pHitInfo->mpAtkModel->mUnitId & 8u) == 0) {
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

bool uCharacter::callbackShake(cHitInfoAfter* pHitInfo) {
    return this->uDDOModel::callbackShake(pHitInfo);
}

bool uCharacter::callbackDown(cHitInfoAfter* pHitInfo) {
    return this->uDDOModel::callbackDown(pHitInfo);
}

__attribute__((weak)) void uCharacter::callbackReqOcdAction(cOcdInfo& OcdInfo, bool initFlag) {
    DDON_STUB("uCharacter::callbackReqOcdAction")
    /* stub */
}

void uCharacter::callbackChecked(cHitInfo* pHitInfo) {
    this->uDDOModel::callbackChecked(pHitInfo);
    if (getOcdCtrlPtr() == nullptr) {
        return;
    }
    getOcdCtrlPtr()->callbackChecked(pHitInfo);
}

__attribute__((weak)) bool uCharacter::linkCallBackNavigationMesh(cAISvPathFinding::Node& next, cAISvPathFinding::Node& current) {
    DDON_STUB("uCharacter::linkCallBackNavigationMesh")
    return {};
}

__attribute__((weak)) u32 uCharacter::checkExistRouteAction(u32 stAttr, u32 enAttr, cRouteInfoIDFlag& dst) {
    DDON_STUB("uCharacter::checkExistRouteAction")
    return {};
}

__attribute__((weak)) bool uCharacter::isExecRouteAction(cAISvPathFinding::Node& stNode, cAISvPathFinding::Node& edNode, cRouteInfoIDFlag& act) {
    DDON_STUB("uCharacter::isExecRouteAction")
    return {};
}

void uCharacter::startStopSloTimer(f32 rate, f32 time, bool is_attacker, nObjCollision::UNIT_INV_THROUGH_TYPE invThroughType) {
    if (mGuardComponent.mpWorkRate == nullptr) {
        return;
    }
    if (1.1920929e-7f > time) {
    } else {
        if (!isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_HIT_STOP, invThroughType)) {
            if (mIsHitStopSlow) {
                f32 currentSpeed = getWorkRatePtr()->getSpeed(cpWorkRate::RATE_HIT_STOP);
                if (1.1920929e-7f > currentSpeed) {
                    if (mHitStopSlowTimer > time) {
                    } else {
                        mIsHitStopSlow = true;
                        mIsHitStopAttacker = is_attacker;
                        mHitStopRno = 0;
                        mHitStopSlowTimer = time;
                        getWorkRatePtr()->setSpeed(rate, cpWorkRate::RATE_HIT_STOP);
                    }
                } else {
                    mIsHitStopSlow = true;
                    mIsHitStopAttacker = is_attacker;
                    mHitStopRno = 0;
                    mHitStopSlowTimer = time;
                    getWorkRatePtr()->setSpeed(rate, cpWorkRate::RATE_HIT_STOP);
                }
            } else {
                mIsHitStopSlow = true;
                mIsHitStopAttacker = is_attacker;
                mHitStopRno = 0;
                mHitStopSlowTimer = time;
                getWorkRatePtr()->setSpeed(rate, cpWorkRate::RATE_HIT_STOP);
            }
        }
    }
}

__attribute__((weak)) void uCharacter::playGuardHitStop(cHitInfo* pHitInfo) {
    // Approximate from the ELF
    f32 time = sObjCollision::getInstance()->getSystemParam(sObjCollision::GUARD_STOP_TIME);
    uDDOModel* t0 = pHitInfo->mpAtkModel;
    if (mGuardComponent.mpWorkRate == nullptr) {
        return;
    }
    if (1.1920929e-7f > time) {
    } else {
        if (!isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_HIT_STOP, nObjCollision::INV_THROUGH_TYPE_NONE)) {
            if (mIsHitStopSlow) {
                f32 t1 = getWorkRatePtr()->getSpeed(cpWorkRate::RATE_HIT_STOP);
                if (1.1920929e-7f > t1) {
                    if (mHitStopSlowTimer > time) {
                    } else {
                        mIsHitStopSlow = true;
                        mIsHitStopAttacker = (this == t0) && (t0 != nullptr);
                        mHitStopRno = 0;
                        mHitStopSlowTimer = time;
                        getWorkRatePtr()->setSpeed(0.0f, cpWorkRate::RATE_HIT_STOP);
                    }
                } else {
                    mIsHitStopSlow = true;
                    mIsHitStopAttacker = (this == t0) && (t0 != nullptr);
                    mHitStopRno = 0;
                    mHitStopSlowTimer = time;
                    getWorkRatePtr()->setSpeed(0.0f, cpWorkRate::RATE_HIT_STOP);
                }
            } else {
                mIsHitStopSlow = true;
                mIsHitStopAttacker = (this == t0) && (t0 != nullptr);
                mHitStopRno = 0;
                mHitStopSlowTimer = time;
                getWorkRatePtr()->setSpeed(0.0f, cpWorkRate::RATE_HIT_STOP);
            }
        }
    }
}

__attribute__((weak)) void uCharacter::checkWarpCheat() {
    DDON_STUB("uCharacter::checkWarpCheat")
    /* stub */
}

__attribute__((weak)) bool uCharacter::getLifeAreaPointForEnemy(cGeneralPoint* * ppDst, u32 filterObjID, f32 maxRadius, f32 minRadius) {
    DDON_STUB("uCharacter::getLifeAreaPointForEnemy")
    return {};
}

bool uCharacter::makeDamageVec(nObjCollision::stDmageVecInfo* pInfo, nObjCollision::REACTION_TYPE reactionTyep, bool isAir, u32 type) {
    // Approximate from the ELF
    if (mDmActParam.getAttackParam() != nullptr) {
        if (reactionTyep != nObjCollision::REACTION_BLOW) {
            if (reactionTyep == nObjCollision::REACTION_STORM) {
                return makeDamageVec(pInfo, reactionTyep, isAir, type, mDmActParam.getAttackParam()->mWindReactionLv2);
            } else {
                if (reactionTyep == nObjCollision::REACTION_SHRINK) {
                    if (isAir) {
                        return makeDamageVec(pInfo, reactionTyep, isAir, type, static_cast<u32>((mDmActParam.getAttackParam()->mAirShrinkLv2 == 0) ? static_cast<u8>(1) : mDmActParam.getAttackParam()->mAirShrinkLv2));
                    } else {
                        return makeDamageVec(pInfo, reactionTyep, isAir, type, mDmActParam.getAttackParam()->mGroundShrinkLv2);
                    }
                } else {
                    return false;
                }
            }
        } else {
            return makeDamageVec(pInfo, reactionTyep, isAir, type, static_cast<u32>(((*(!isAir ? (&mDmActParam.getAttackParam()->mGroundBlowLv2) : (&mDmActParam.getAttackParam()->mAirBlowLv2))) == 0) ? static_cast<u8>(1) : (*(!isAir ? (&mDmActParam.getAttackParam()->mGroundBlowLv2) : (&mDmActParam.getAttackParam()->mAirBlowLv2)))));
        }
    } else {
        return false;
    }
}

__attribute__((weak)) bool uCharacter::makeDamageVec(nObjCollision::stDmageVecInfo* pInfo, nObjCollision::REACTION_TYPE reactionTyep, bool isAir, u32 type, u32 Lv) {
    // Approximate from the ELF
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

__attribute__((weak)) u32 uCharacter::decideDamageReactionOnlyFront(const MtVector3& dmVector, u32 ActNoF, bool isAdjustDir) {
    DDON_STUB("uCharacter::decideDamageReactionOnlyFront")
    return {};
}

__attribute__((weak)) u32 uCharacter::decideDamageReaction4Dir(cHitInfoAfter* pHitInfo, u32 ActNoF, u32 ActNoB, u32 ActNoL, u32 ActNoR, bool isAdjustDir) {
    DDON_STUB("uCharacter::decideDamageReaction4Dir")
    return {};
}

__attribute__((weak)) u32 uCharacter::decideDamageReaction2DirFB(cHitInfoAfter* pHitInfo, u32 ActNoF, u32 ActNoB, bool isAdjustDir) {
    DDON_STUB("uCharacter::decideDamageReaction2DirFB")
    return {};
}

__attribute__((weak)) u32 uCharacter::decideDamageReaction2DirLR(cHitInfoAfter* pHitInfo, u32 ActNoL, u32 ActNoR, bool isAdjustDir) {
    DDON_STUB("uCharacter::decideDamageReaction2DirLR")
    return {};
}

__attribute__((weak)) u32 uCharacter::decideDamageReactionOnlyFront(cHitInfoAfter* pHitInfo, u32 ActNoF, bool isAdjustDir) {
    DDON_STUB("uCharacter::decideDamageReactionOnlyFront")
    return {};
}

__attribute__((weak)) void uCharacter::setMyDirByDamageVec(nObjCollision::DM_REACTION_DIR dir, const MtVector3& dmVec) {
    DDON_STUB("uCharacter::setMyDirByDamageVec")
    /* stub */
}

void uCharacter::calcWorldMatrix(u32 mode, bool debug_disp, MtColor col) {
    this->uCoord::updateLocalMatrix();
    this->uBaseModel::updateWorldMatrix();
    updateJointWorldMatrix(mJointDepthTable, mJointNum, 0u);
}

__attribute__((weak)) void uCharacter::updateWorldMatrix() {
    DDON_STUB("uCharacter::updateWorldMatrix")
    /* stub */
}

void uCharacter::calcWMat(uModel::Joint* pwk) {
    this->uModel::calcWMat(pwk);
}

void uCharacter::calcWMatScaleInherit(uModel::Joint* pwk) {
    this->uModel::calcWMatScaleInherit(pwk);
}

void uCharacter::calcWMatScaleGlobal(uModel::Joint* pwk) {
    this->uModel::calcWMatScaleGlobal(pwk);
}

void uCharacter::calcWMatNoScale(uModel::Joint* pwk) {
    this->uModel::calcWMatNoScale(pwk);
}

__attribute__((weak)) void uCharacter::updateJointWorldMatrixEx(const u8* jointTable, const u32 jointNum, const u32 updateWorldMode) {
    DDON_STUB("uCharacter::updateJointWorldMatrixEx")
    /* stub */
}

__attribute__((weak)) f32 uCharacter::getMotionInterFrame(u32 mot_no) {
    DDON_STUB("uCharacter::getMotionInterFrame")
    return {};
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

__attribute__((weak)) void uCharacter::setThinkMode(u32) {
}

cEvaluationName::cEvaluation* uCharacter::getEvaluation() {
    return nullptr;
}

__attribute__((weak)) void uCharacter::callbackAttackEva(cHitInfo* pHitInfo) {
    DDON_STUB("uCharacter::callbackAttackEva")
    /* stub */
}

__attribute__((weak)) void uCharacter::callbackDamageAfterEva(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uCharacter::callbackDamageAfterEva")
    /* stub */
}

__attribute__((weak)) void uCharacter::callbackCreateNodeEva(cHitNode* pHitNode) {
    DDON_STUB("uCharacter::callbackCreateNodeEva")
    /* stub */
}

bool uCharacter::callbackMotRateCheck(uModel::Motion* pMotion) {
    return false;
}

void uCharacter::setNamedId(u32 namedId) {
    if ((mpNamedParam = sSetManager::getInstance()->getNamedData(namedId)) == nullptr) {
        return;
    }
    mNamedNo = namedId;
}

cNamedParam* uCharacter::getNamedParam() const {
    // Approximate from the ELF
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

__attribute__((weak)) bool uCharacter::createEnemyNpcHeadUI() {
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

__attribute__((weak)) void uCharacter::createEnemyHeadUI() {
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
    // Approximate from the ELF
    uControl* pCtrl = getCtrl();
    if ((pCtrl != nullptr) && pCtrl->isKindOf(uControlEnemy::DTI)) {
        return reinterpret_cast<uControlEnemy*>(pCtrl)->mRaidBossID != 0;
    }
    return false;
}

bool uCharacter::isUseAdvBgmEnemy() const {
    return false;
}

inline uCharacter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCharacter::MyDTI uCharacter::DTI("uCharacter", &::uDDOModel::DTI, 9824ul, 0u, 0u);

MtObject* uCharacter::MyDTI::newInstance() const {
    return new (16u) uCharacter;
}

__attribute__((weak)) void uCharacter::stDmActColParam::setAttackParam(u64 uID) {
    DDON_STUB("uCharacter::stDmActColParam::setAttackParam")
    /* stub */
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

