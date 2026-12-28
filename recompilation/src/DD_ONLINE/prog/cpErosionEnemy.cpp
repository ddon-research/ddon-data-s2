// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpErosionEnemy.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cChildRegionStatus.h"
#include "cEfcHandle.h"
#include "cEmRandomCtrl.h"
#include "cErosionRegion.h"
#include "cHitInfoAfter.h"
#include "cParentRegionStatus.h"
#include "../../XFramework/cResource.h"
#include "cpCorePointCtrl.h"
#include "cpEffectProvider.h"
#include "cpEffectStatusManager.h"
#include "cpErosionEnemyBase.h"
#include "cpHpDamageCtrl.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpStatusChange.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nErosionEnemy.h"
#include "../../generated/shared/nErosionEnemyBase.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nRegionStatus.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "rEffectProvider.h"
#include "rErosionRegion.h"
#include "rErosionRegionScaleChange.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sEnemyManager.h"
#include "../../XFramework/sMain.h"
#include "sObjCollision.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sWorkRate.h"
#include "uCharacter.h"
#include "uControl.h"
#include "uControlEnemy.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cpErosionEnemy::MyDTI::newInstance() const {
    return new (16u) cpErosionEnemy;
}

void* cpErosionEnemy::operator new(size_t sz, u32 align) {
    return cpErosionEnemy::getAllocator()->memAlloc(sz, align, cpErosionEnemy::DTI.getID());
}

cpErosionEnemy::cpErosionEnemy() : mErosionRegionNum(0), mpErosionInfoRes(nullptr), mpErosionRegionRes(nullptr), mpErosionScaleChangeRes(nullptr), mpErosionCheckNode(nullptr), mErosionProgression(static_cast<nErosionEnemy::EROSION_PROGRESSION>(0)), mErosionTimerState(static_cast<nErosionEnemy::EROSION_TIMER_STATE>(0)), mErosionRealLevelMax(static_cast<nErosionEnemyBase::EROSION_LEVEL>(0)), mErosionRegenerateTimer(1e+03f), mErosionRegenerateTimerRate(1.0f), mErosionCancelTime(1.5e+02f) {
    mIsErosionEnemy = true;
    mErosionType = static_cast<nErosionEnemy::EROSION_TYPE>(0);
    mErosionInitType = static_cast<nErosionEnemy::EROSION_INIT_TYPE>(0);
}

cpErosionEnemy::~cpErosionEnemy() {
}

void cpErosionEnemy::setup() {
    this->cpErosionEnemyBase::setup();
    mErosionRegionArray.elems[0].setErosionOwner(mpEnemy, this);
    mErosionRegionArray.elems[1].setErosionOwner(mpEnemy, this);
    mErosionRegionArray.elems[2].setErosionOwner(mpEnemy, this);
    mErosionRegionArray.elems[3].setErosionOwner(mpEnemy, this);
    if (mpEnemy == nullptr) {
        return;
    }
    cpStatusChange* pStatusChange = mpEnemy->getStatusChangePtr();
    if (pStatusChange == nullptr) {
        return;
    }
    pStatusChange->setCollisionBitProgMask(0xFFFFFFFF00000000ul);
    pStatusChange->setMontageBitProgMask(0xF0000000000ul);
}

void cpErosionEnemy::setupBeforeContext(bool initSet) {
    cpErosionEnemyBase::setupBeforeContext(initSet);
    
    if (mpEnemy->isEnemy()) {
        uEnemy* pEnmey = static_cast<uEnemy*>(mpEnemy);
        if (pEnmey->isErosionInitZero()) {
            mErosionInitType = nErosionEnemy::EROSION_INIT_ZERO;
        } else {
            mErosionInitType = nErosionEnemy::EROSION_INIT_FROM_STAGE;
        }
    }
    
    u32 initErosionLevel = 0;
    if (mpEnemy->getCtrl() != nullptr && mpEnemy->getCtrl()->getCtrlType() == 0x20) {
        uControlEnemy* pEmCtrl = static_cast<uControlEnemy*>(mpEnemy->getCtrl());
        initErosionLevel = pEmCtrl->getErosionMode();
    }
    
    u32 erosionMaxLv = nErosionEnemy::EROSION_PROGRESSION_MAX;
    if (mErosionType == nErosionEnemy::EROSION_TYPE_SUPER) {
        erosionMaxLv = nErosionEnemy::EROSION_SUPER_PROGRESSION_MAX;
    }
    if (initErosionLevel > erosionMaxLv) {
        initErosionLevel = erosionMaxLv;
    }
    
    mErosionProgression = static_cast<nErosionEnemy::EROSION_PROGRESSION>(initErosionLevel);
    
    makeRegenerateOrder();
    
    u32 enableRegionNum = 0;
    for (u32 i = 0; i < 4; i++) {
        const cpErosionEnemy::stRegenerateOrder& info = mRegenerateOrder[i];
        if (!info.isSeted()) {
            continue;
        }
        s32 index = info.getIndex();
        cErosionRegion& region = mErosionRegionArray[index];
        if (enableRegionNum < initErosionLevel) {
            region.setInitState(nErosionEnemy::EROSION_REGION_INIT_STATE_ACTIVE);
            enableRegionNum++;
            if (mErosionInitType == nErosionEnemy::EROSION_INIT_ZERO && initSet) {
                mpEnemy->getHpDamageCtrlPtr()->setupRegionDie(region.getRegionCategory());
            }
        } else {
            region.setInitState(nErosionEnemy::EROSION_REGION_INIT_STATE_INACTIVE);
            if (initSet) {
                mpEnemy->getHpDamageCtrlPtr()->setupRegionDie(region.getRegionCategory());
            }
        }
    }
}

void cpErosionEnemy::makeRegenerateOrder() {
    cpHpDamageCtrl* pCpHpDamageCtrl = mpEnemy->getHpDamageCtrlPtr();
    if (pCpHpDamageCtrl == nullptr) {
        return;
    }
    for (u32 i = 0; i < 4; i++) {
        cErosionRegion& region = mErosionRegionArray[i];
        if (region.isInvalid()) {
            continue;
        }
        nRegionStatus::REGION_REGENERATE_PRIORITY priority = pCpHpDamageCtrl->getRegenerateProprity(region.getRegionNo());
        for (u32 j = 0; j < 4; j++) {
            stRegenerateOrder& info = mRegenerateOrder[j];
            if (!info.isSeted()) {
                info.setInfo(i, priority);
                break;
            }
            if (info.getPriority() < priority) {
                for (u32 k = 3; k > j; k--) {
                    stRegenerateOrder& repInfo = mRegenerateOrder[k - 1];
                    if (repInfo.isSeted()) {
                        mRegenerateOrder[k].setInfo(repInfo);
                    }
                }
                info.setInfo(i, priority);
                break;
            }
        }
    }
}

void cpErosionEnemy::setupContextErosion(bool recvFlag, bool initSet) {
    if (recvFlag) {
        return;
    }
    for (u32 i = 0; i < 4; i++) {
        cErosionRegion& region = mErosionRegionArray[i];
        if (region.isInvalid()) {
            continue;
        }
        region.setupContextErosion(recvFlag, initSet);
    }
    u32 activeNum = 0;
    for (u32 i = 0; i < 4; i++) {
        cErosionRegion& region = mErosionRegionArray[i];
        if (region.isInvalid()) {
            continue;
        }
        if (region.isActiveErosion()) {
            activeNum++;
        }
    }
    if (initSet && mpEnemy->isMaster()) {
        mpEnemy->getCtrl()->setForcePeriodic(nNetMsgData::nCtrl::NET_MSG_ID_PERIODIC_CONDITION);
    }
    reqChangeErosionRealLevel(static_cast<nErosionEnemyBase::EROSION_LEVEL>(activeNum), static_cast<nErosionEnemyBase::EROSION_LEVEL>(0), true, false);
    reqChangeErosionCurrentLevel(getErosionRealLevel(), static_cast<nErosionEnemyBase::EROSION_LEVEL>(0), true, false);
    setupRandomErosionTimer();
}

void cpErosionEnemy::kill() {
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(getErosionSoundRes(), 505u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), 1);
    this->cpErosionEnemyBase::kill();
    if (mpErosionRegionRes != nullptr) {
        mpErosionRegionRes->release();
        mpErosionRegionRes = nullptr;
    }
    if (mpErosionScaleChangeRes != nullptr) {
        mpErosionScaleChangeRes->release();
        mpErosionScaleChangeRes = nullptr;
    }
    if (mpErosionInfoRes != nullptr) {
        mpErosionInfoRes->release();
        mpErosionInfoRes = nullptr;
    }
    if (mpErosionCheckNode != nullptr) {
        mpEnemy->getObjCollisionPtr()->killNode(mpErosionCheckNode);
    }
    mpErosionCheckNode = nullptr;
}

void cpErosionEnemy::updatePtr() {
    this->cpErosionEnemyBase::updatePtr();
    mErosionRegionArray.elems[0].updatePtr();
    mErosionRegionArray.elems[1].updatePtr();
    mErosionRegionArray.elems[2].updatePtr();
    mErosionRegionArray.elems[3].updatePtr();
}

void cpErosionEnemy::before() {
    if (!mErosionRegionArray.elems[0].isInvalid()) {
        mErosionRegionArray.elems[0].beforeErosionRegion();
    }
    if (!mErosionRegionArray.elems[1].isInvalid()) {
        mErosionRegionArray.elems[1].beforeErosionRegion();
    }
    if (!mErosionRegionArray.elems[2].isInvalid()) {
        mErosionRegionArray.elems[2].beforeErosionRegion();
    }
    if (!mErosionRegionArray.elems[3].isInvalid()) {
        mErosionRegionArray.elems[3].beforeErosionRegion();
    }
}

void cpErosionEnemy::update() {
    this->cpErosionEnemyBase::update();
    if (!mErosionRegionArray.elems[0].isInvalid()) {
        mErosionRegionArray.elems[0].updateErosionRegion();
    }
    if (!mErosionRegionArray.elems[1].isInvalid()) {
        mErosionRegionArray.elems[1].updateErosionRegion();
    }
    if (!mErosionRegionArray.elems[2].isInvalid()) {
        mErosionRegionArray.elems[2].updateErosionRegion();
    }
    if (!mErosionRegionArray.elems[3].isInvalid()) {
        mErosionRegionArray.elems[3].updateErosionRegion();
    }
    switch (static_cast<unsigned int>(getErosionCurrentLevel() - 1)) {
        case 0:
        {
            reqOnSyncFlag(0x200000ul);
            updateErosionRegenerateTimer();
            break;
        }
        case 1:
        {
            reqOnSyncFlag(0x400000ul);
            updateErosionRegenerateTimer();
            break;
        }
        case 2:
        {
            reqOnSyncFlag(0x800000ul);
            updateErosionRegenerateTimer();
            break;
        }
        case 3:
        {
            reqOnSyncFlag(0x1000000ul);
            updateErosionRegenerateTimer();
            break;
        }
        default:
        {
            updateErosionRegenerateTimer();
            break;
        }
    }
}

void cpErosionEnemy::updateErosionRegenerateTimer() {
    if (mpEnemy->getThinkMode() != 1) {
        return;
    }
    if (mpEnemy->isReturnTerritoryFlag()) {
        return;
    }
    if (isErosionCancelStatus(false)) {
        return;
    }
    if (mErosionTimerState != nErosionEnemy::EROSION_TIMER_STATE_WAIT) {
        return;
    }
    if ((mpEnemy->mObjStatus & 0x80000000ul) != 0) {
        return;
    }
    mErosionRegenerateTimerRate = calcErosionTimerRate();
    f32 t0 = sWorkRate::getInstance()->calc(3u);
    mErosionRegenerateTimer = mErosionRegenerateTimer - (mErosionRegenerateTimerRate * t0);
    if (0.0f >= mErosionRegenerateTimer) {
        mErosionRegenerateTimer = 0.0f;
        mErosionTimerState = nErosionEnemy::EROSION_TIMER_STATE_ACTIVE;
    }
}

void cpErosionEnemy::updateEfcHandle() {
    this->cpErosionEnemyBase::updateEfcHandle();
}

void cpErosionEnemy::setErosionInfoRes(rErosionInfoRes* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpErosionInfoRes != nullptr) {
        mpErosionInfoRes->release();
        mpErosionInfoRes = nullptr;
    }
    mpErosionInfoRes = pRes;
    pRes->addRef();
}

void cpErosionEnemy::setErosionRegionRes(rErosionRegion* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpErosionRegionRes != nullptr) {
        mpErosionRegionRes->release();
        mpErosionRegionRes = nullptr;
    }
    mpErosionRegionRes = pRes;
    pRes->addRef();
    u32 dataNum = mpErosionRegionRes->getDataNum();
    for (u32 i = 0; i < dataNum; i++) {
        const cErosionRegionRes* pErosionData = mpErosionRegionRes->getData(i);
        if (pErosionData != nullptr) {
            registErosionRegion(*pErosionData, i);
        }
    }
    mErosionRealLevelMax = static_cast<nErosionEnemyBase::EROSION_LEVEL>(mErosionRegionNum);
}

void cpErosionEnemy::setErosionScaleChangeRes(rErosionRegionScaleChange* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpErosionScaleChangeRes != nullptr) {
        mpErosionScaleChangeRes->release();
        mpErosionScaleChangeRes = nullptr;
    }
    mpErosionScaleChangeRes = pRes;
    pRes->addRef();
}

void cpErosionEnemy::callbackRegenerateErosionRegion(nRegionStatus::P_REGION_CATEGORY category) {
    nErosionEnemyBase::EROSION_LEVEL oldLevel = getErosionRealLevel();
    for (u32 i = 0; i < 4; i++) {
        cErosionRegion& region = mErosionRegionArray.elems[i];
        if (!region.isInvalid() && region.getRegionCategory() == category) {
            if (region.isRegenerate()) {
                region.regenerateErosion();
                s32 level = getErosionRealLevel() + 1;
                reqChangeErosionRealLevel(static_cast<nErosionEnemyBase::EROSION_LEVEL>(level), oldLevel, false, false);
            }
            break;
        }
    }
    reqChangeErosionCurrentLevel(getErosionRealLevel(), oldLevel, false, false);
}

void cpErosionEnemy::callbackBreakErosionRegion(nRegionStatus::P_REGION_CATEGORY category) {
    nErosionEnemyBase::EROSION_LEVEL oldLevel = getErosionRealLevel();
    for (u32 i = 0; i < 4; i++) {
        cErosionRegion& region = mErosionRegionArray.elems[i];
        if (!region.isInvalid() && region.getRegionCategory() == category) {
            if (region.isEnableBreak()) {
                region.breakErosion();
                s32 level = getErosionRealLevel() - 1;
                reqChangeErosionRealLevel(static_cast<nErosionEnemyBase::EROSION_LEVEL>(level), oldLevel, false, false);
            }
            break;
        }
    }
    reqChangeErosionCurrentLevel(getErosionRealLevel(), oldLevel, false, false);
}

bool cpErosionEnemy::callbackErosionCancel(cHitInfoAfter* pHitInfo) {
    if (this->cpErosionEnemyBase::callbackErosionCancel(pHitInfo)) {
        if (mpEnemy->getOcdCtrlPtr() != nullptr) {
            mpEnemy->getOcdCtrlPtr()->reqOcdApply(16386u, nObjCondition::OCD_REASON_NONE, -1.0f, 0u, nObjCollision::INV_THROUGH_TYPE_NONE);
        }
        return true;
    } else {
        return false;
    }
}

void cpErosionEnemy::callbackDamageAfter_apply(cHitInfoAfter* pHitInfo) {
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    uDDOModel* pAttacker = pHitInfo->mCommonInfo.getAttckerPtr();
    if (pAttackParam == nullptr) {
        return;
    }
    uDDOModel* pDfdEnemy = pHitInfo->mCommonInfo.mpDfdModel;
    if (pDfdEnemy == nullptr) {
        return;
    }
    const cChildRegionStatus* pRegion = pHitInfo->mCommonInfo.mpChildRegion;
    if (pRegion == nullptr) {
        return;
    }
    if (pAttacker == nullptr) {
        return;
    }
    if (!pDfdEnemy->isMaster()) {
        return;
    }
    if (!sObjCollision::getInstance()->isDamageApply(pAttacker, pDfdEnemy, pHitInfo)) {
        return;
    }
    if (!pDfdEnemy->mIsEnemy) {
        return;
    }
    uEnemy* pEnemy = static_cast<uEnemy*>(pDfdEnemy);
    cpCorePointCtrl* pCorePointCtrl = pEnemy->mpCorePointCtrl;
    if (pCorePointCtrl == nullptr) {
        return;
    }
    if (!pCorePointCtrl->isCorePointActive(pRegion->mNo, nRegionStatus::CORE_POINT_TYPE_EROSION_ALL)) {
        return;
    }
    f32 shakesRate = pAttackParam->mShakesRate;
    if (1.1920929e-7f > shakesRate) {
    } else {
        f32 t0 = sObjCollision::getInstance()->findErosionCoreAddTime(shakesRate);
        pCorePointCtrl->requestCorePointAddTime(pRegion->mNo, t0);
    }
}

__attribute__((weak)) f32 cpErosionEnemy::calcErosionTimerRate() const {
    DDON_STUB("cpErosionEnemy::calcErosionTimerRate")
    return {};
}

void cpErosionEnemy::callbackChangeErosionCurrentLevel(nErosionEnemyBase::EROSION_LEVEL level, nErosionEnemyBase::EROSION_LEVEL oldLevel, bool initSet) {
    cpErosionEnemyBase::callbackChangeErosionCurrentLevel(level, oldLevel, initSet);
    changeErosionLevelEffect(level, oldLevel, initSet);
    changeErosionLevelCollision(level, oldLevel, false);
    changeErosionLevelSound(level, oldLevel, initSet);
    mpEnemy->callbackChangeErosionCurrentLevel(level, oldLevel);
}

void cpErosionEnemy::changeErosionLevelCollision(nErosionEnemyBase::EROSION_LEVEL level, nErosionEnemyBase::EROSION_LEVEL oldLevel, bool initSet) {
    killErosionLinpunNode();
    if (mpErosionCheckNode != nullptr) {
        mpEnemy->getObjCollisionPtr()->killNode(mpErosionCheckNode);
    }
    mpErosionCheckNode = nullptr;
    if (static_cast<unsigned int>(level - 1) <= 3) {
        unsigned int t0 = [](unsigned int x) -> unsigned int { switch (x) { case 0u: return 9; case 1u: return 10; case 2u: return 11; case 3u: return 15; default: return 9; } }(static_cast<unsigned int>(level - 1));
        cpObjCollisionBase* t1 = mpEnemy->getObjCollisionPtr();
        mpErosionLinpunNode = t1->createNodeFromIndex(nErosionEnemyBase::getErosionColBank(static_cast<uDDOModel*>(mpEnemy)), static_cast<s32>(level), false, 0xFFFFFFFFu);
        cpObjCollisionBase* t2 = mpEnemy->getObjCollisionPtr();
        mpErosionCheckNode = t2->createNodeFromIndex(nErosionEnemyBase::getErosionColBank(static_cast<uDDOModel*>(mpEnemy)), static_cast<s32>(t0), false, 0xFFFFFFFFu);
        mpEnemy->getObjCollisionPtr()->setAttackParam(mpErosionAttackParamRes[level], 1u);
    } else {
        mpEnemy->getObjCollisionPtr()->setAttackParam(mpErosionAttackParamRes[level], 1u);
    }
}

void cpErosionEnemy::callbackChangeErosionRealLevel(nErosionEnemyBase::EROSION_LEVEL level, nErosionEnemyBase::EROSION_LEVEL oldLevel, bool initSet) {
    cpErosionEnemyBase::callbackChangeErosionRealLevel(level, oldLevel, initSet);
    changeErosionLevelTimer(level, oldLevel, initSet);
    mpEnemy->callbackChangeErosionRealLevel(level, oldLevel);
}

bool cpErosionEnemy::isEnableErosionRegenerate() const {
    if (mpEnemy->getThinkMode() == 1) {
        if (!mpEnemy->isReturnTerritoryFlag()) {
            if (!isErosionCancelStatus(false)) {
                return mErosionTimerState == nErosionEnemy::EROSION_TIMER_STATE_ACTIVE;
            }
        }
    }
    return false;
}

bool cpErosionEnemy::isErosionRegionActive(nRegionStatus::P_REGION_CATEGORY category) const {
    if (!nErosionEnemy::isErosionRegion(category)) {
        return false;
    }
    for (u32 i = 0; i < 4; ++i) {
        const cErosionRegion& region = mErosionRegionArray[i];
        if (region.isInvalid()) {
            continue;
        }
        if (region.getRegionCategory() != category) {
            continue;
        }
        return region.isActiveErosion();
    }
    return false;
}

nRegionStatus::P_REGION_TYPE cpErosionEnemy::getInactiveRegionNo_PriorityHigh() const {
    for (u32 i = 0; i <= 3u; i += 1u) {
        if (mRegenerateOrder[i].isSeted()) {
            const s32 t0 = mRegenerateOrder[i].mRegionIndex;
            if (!mErosionRegionArray.elems[static_cast<unsigned int>((static_cast<unsigned int>(t0) <= 3) ? t0 : 0)].isActiveErosion()) {
                return mErosionRegionArray.elems[static_cast<unsigned int>((static_cast<unsigned int>(t0) <= 3) ? t0 : 0)].getRegionNo();
            }
        }
    }
    return nRegionStatus::P_REGION_INVALID;
}

f32 cpErosionEnemy::getErosionCancelTime() const {
    return mErosionCancelTime;
}

bool cpErosionEnemy::isErosionRegionActiveInit(nRegionStatus::P_REGION_CATEGORY category) const {
    if (!nErosionEnemy::isErosionRegion(category)) {
        return false;
    }
    for (u32 i = 0; i < 4; ++i) {
        const cErosionRegion& region = mErosionRegionArray[i];
        if (region.isInvalid()) {
            continue;
        }
        if (region.getRegionCategory() != category) {
            continue;
        }
        if (region.mInitState == nErosionEnemy::EROSION_REGION_INIT_STATE_ACTIVE) {
            return true;
        }
    }
    return false;
}

bool cpErosionEnemy::isErosionRegionActiveAll() const {
    for (u32 i = 0; i < 4; i++) {
        const cErosionRegion& region = mErosionRegionArray.elems[i];
        if (!region.isInvalid() && !region.isActiveErosion()) {
            return false;
        }
    }
    return true;
}

bool cpErosionEnemy::isErosionRegionActiveNone() const {
    return getErosionRealLevel() == nErosionEnemyBase::EROSION_LEVEL_NONE;
}

MtObject* cTentacleInfo::MyDTI::newInstance() const {
    return new (16u) cTentacleInfo;
}

void cTentacleInfo::update() {
    mTentacleStateOld = mTentacleState;
    cpCorePointCtrl* pCorePointCtrl = mpEnemy->mpCorePointCtrl;
    if (pCorePointCtrl == nullptr) {
        return;
    }
    if (mRequestTentacleStop) {
        mTentacleState = SUB_TENTACLE_STATE_STOP;
    }
    if (mRequestTentacle) {
        mTentacleState = SUB_TENTACLE_STATE_MOVE;
    }
    if (mRequestTentacleGetUp) {
        if (mTentacleState != SUB_TENTACLE_STATE_MOVE) {
            mTentacleState = SUB_TENTACLE_STATE_GET_UP;
            mTimeCountGetUp = mErosionSuperInfo.getApearTime();
        }
    }
    mRequestTentacle = false;
    mRequestTentacleStop = false;
    mRequestTentacleGetUp = false;
    switch (mTentacleState) {
    case SUB_TENTACLE_STATE_GET_UP:
        mTimeCountGetUp -= sMain::getInstance()->mDeltaTime;
        if (mTimeCountGetUp <= 0.0f) {
            mTentacleState = SUB_TENTACLE_STATE_MOVE;
            mTimeCountNoCheckCorePoint = sEnemyManager::getInstance()->getEmAdjustParam(nEnemy::EM_ADJUST_SUPER_EROSION_TENTACLE_MIN_TIME);
        }
        break;
    case SUB_TENTACLE_STATE_PAUSE:
    case SUB_TENTACLE_STATE_MOVE:
        if (mTimeCountNoCheckCorePoint > 0.0f) {
            mTimeCountNoCheckCorePoint -= sMain::getInstance()->mDeltaTime;
            if (mTimeCountNoCheckCorePoint < 0.0f) {
                mTimeCountNoCheckCorePoint = 0.0f;
            }
        }
        bool active = pCorePointCtrl->isCorePointActive(static_cast<nRegionStatus::CORE_POINT_TYPE>(getCorePointType()));
        if (active && mTimeCountNoCheckCorePoint <= 0.0f) {
            mTentacleState = SUB_TENTACLE_STATE_PAUSE;
        } else {
            mTentacleState = SUB_TENTACLE_STATE_MOVE;
        }
        break;
    }
    if (mTentacleStateOld == SUB_TENTACLE_STATE_MOVE) {
        if (mTentacleState == SUB_TENTACLE_STATE_STOP) {
            callbackStop();
        }
        if (mTentacleState == SUB_TENTACLE_STATE_PAUSE) {
            callbackPause();
        }
    }
}

void cTentacleInfo::callbackStop() {
    s32 epvIndex = -1;
    s32 epvElement = -1;
    rEffectProvider* pEffectProvider = mpEnemy->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_ORIGINAL);
    if (pEffectProvider != nullptr) {
        const s32 category = mErosionSuperInfo.mRegionCategory;
        if (category >= nRegionStatus::P_REGION_CATEGORY_EROSION_1 && category <= nRegionStatus::P_REGION_CATEGORY_EROSION_4) {
            const u32 effectType = category + 105u;
            bool isFound = false;
            for (u32 i = 0u; i < pEffectProvider->getEffectInfo()->getEffectIndexNum() && !isFound; ++i) {
                rEffectProvider::EffectIndex* pIndex = pEffectProvider->getEffectInfo()->getEffectIndex(i);
                if (pIndex != nullptr) {
                    for (u32 j = 0u; j < pIndex->getEffectElementNum(); ++j) {
                        if (pIndex->getEffectElement(j)->getEffectType() == effectType) {
                            epvIndex = i;
                            epvElement = j;
                            isFound = true;
                            break;
                        }
                    }
                }
            }
        }
    }
    sEffectExt::EfcParam param;
    param.setParent(mpEnemy, -1);
    rEffectProvider* pResource = mpEnemy->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_ORIGINAL);
    if (pResource != nullptr && mpEnemy->mpEffectStatusManager != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pResource, epvIndex, epvElement, param, mpEnemy);
    }
}

void cTentacleInfo::callbackPause() {
    s32 epvIndex = -1;
    s32 epvElement = -1;
    rEffectProvider* pEffectProvider = mpEnemy->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_ORIGINAL);
    if (pEffectProvider != nullptr) {
        const s32 category = mErosionSuperInfo.mRegionCategory;
        if (category >= nRegionStatus::P_REGION_CATEGORY_EROSION_1 && category <= nRegionStatus::P_REGION_CATEGORY_EROSION_4) {
            const u32 effectType = category + 101u;
            bool isFound = false;
            for (u32 i = 0u; i < pEffectProvider->getEffectInfo()->getEffectIndexNum() && !isFound; ++i) {
                rEffectProvider::EffectIndex* pIndex = pEffectProvider->getEffectInfo()->getEffectIndex(i);
                if (pIndex != nullptr) {
                    for (u32 j = 0u; j < pIndex->getEffectElementNum(); ++j) {
                        if (pIndex->getEffectElement(j)->getEffectType() == effectType) {
                            epvIndex = i;
                            epvElement = j;
                            isFound = true;
                            break;
                        }
                    }
                }
            }
        }
    }
    sEffectExt::EfcParam param;
    param.setParent(mpEnemy, -1);
    rEffectProvider* pResource = mpEnemy->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_ORIGINAL);
    if (pResource != nullptr && mpEnemy->mpEffectStatusManager != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pResource, epvIndex, epvElement, param, mpEnemy);
    }
    s32 joint = -1;
    rEffectProvider* pJointResource = mpEnemy->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_ORIGINAL);
    if (pJointResource != nullptr) {
        rEffectProvider::EffectIndex* pIndex = pJointResource->getEffectInfo()->getEffectIndex(epvIndex);
        if (pIndex != nullptr) {
            rEffectProvider::EffectElement* pElement = pIndex->getEffectElement(epvElement);
            if (pElement != nullptr) {
                joint = pElement->getEffectParam()->getJointNo();
            }
        }
    }
    cpErosionSuperEnemy* pErosionEnemy = mpEnemy->getErosionEnemySuper();
    if (pErosionEnemy != nullptr) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pErosionEnemy->getErosionSuperSoundRes(), 100u, mpEnemy, mpEnemy, joint);
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pErosionEnemy->getErosionSuperSoundRes(), 200u, mpEnemy, mpEnemy, joint);
    }
}

void cTentacleInfo::updateTentacleMove() {
    u64 syncBit = mSyncBit;
    if (!mSetEffect) {
        s32 epvIndex = -1;
        s32 epvElement = -1;
        rEffectProvider* pEffectProvider = mpEnemy->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_ORIGINAL);
        if (pEffectProvider != nullptr) {
            const s32 category = mErosionSuperInfo.mRegionCategory;
            if (category >= nRegionStatus::P_REGION_CATEGORY_EROSION_1 && category <= nRegionStatus::P_REGION_CATEGORY_EROSION_4) {
                const u32 effectType = category + 93u;
                bool isFound = false;
                for (u32 i = 0u; i < pEffectProvider->getEffectInfo()->getEffectIndexNum() && !isFound; ++i) {
                    rEffectProvider::EffectIndex* pIndex = pEffectProvider->getEffectInfo()->getEffectIndex(i);
                    if (pIndex != nullptr) {
                        for (u32 j = 0u; j < pIndex->getEffectElementNum(); ++j) {
                            if (pIndex->getEffectElement(j)->getEffectType() == effectType) {
                                epvIndex = i;
                                epvElement = j;
                                isFound = true;
                                break;
                            }
                        }
                    }
                }
            }
        }
        sEffectExt::EfcParam param;
        param.setParent(mpEnemy, -1);
        rEffectProvider* pResource = mpEnemy->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_ORIGINAL);
        if (pResource != nullptr && mpEnemy->mpEffectStatusManager != nullptr) {
            mpEnemy->mpEffectStatusManager->setSynchronizeEffect(
                syncBit, sEffectExt::EFC_END_TYPE_KILL, pResource, epvIndex, epvElement, param, mpEnemy);
        }
        mpEnemy->mpEffectStatusManager->onSyncFlag(syncBit);
        s32 joint = -1;
        rEffectProvider* pJointResource = mpEnemy->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_ORIGINAL);
        if (pJointResource != nullptr) {
            rEffectProvider::EffectIndex* pIndex = pJointResource->getEffectInfo()->getEffectIndex(epvIndex);
            if (pIndex != nullptr) {
                rEffectProvider::EffectElement* pElement = pIndex->getEffectElement(epvElement);
                if (pElement != nullptr) {
                    joint = pElement->getEffectParam()->getJointNo();
                }
            }
        }
        cpErosionSuperEnemy* pErosionEnemy = mpEnemy->getErosionEnemySuper();
        if (pErosionEnemy != nullptr) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pErosionEnemy->getErosionSuperSoundRes(), 120u, mpEnemy, mpEnemy, joint);
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pErosionEnemy->getErosionSuperSoundRes(), 210u, mpEnemy, mpEnemy, joint);
        }
        mSetEffect = true;
    } else {
        mpEnemy->mpEffectStatusManager->onSyncFlag(syncBit);
    }
}

void cTentacleInfo::updateTentacleStop() {
    if (mpEnemy == nullptr) {
        return;
    }
    cpErosionEnemyBase* pErosionEnemy = mpEnemy->getErosionEnemyBase();
    if (pErosionEnemy == nullptr) {
        return;
    }
    if (mpEnemy->isDead() || !pErosionEnemy->isErosionRegionActive(
        static_cast<nRegionStatus::P_REGION_CATEGORY>(mErosionSuperInfo.mRegionCategory))) {
        mSetEffectErosion = false;
        return;
    }
    u64 syncBit = mSyncBitErosion;
    if (!mSetEffectErosion) {
        s32 epvIndex = -1;
        s32 epvElement = -1;
        rEffectProvider* pEffectProvider = mpEnemy->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_ORIGINAL);
        if (pEffectProvider != nullptr) {
            const s32 category = mErosionSuperInfo.mRegionCategory;
            if (category >= nRegionStatus::P_REGION_CATEGORY_EROSION_1 && category <= nRegionStatus::P_REGION_CATEGORY_EROSION_4) {
                const u32 effectType = category + 97u;
                bool isFound = false;
                for (u32 i = 0u; i < pEffectProvider->getEffectInfo()->getEffectIndexNum() && !isFound; ++i) {
                    rEffectProvider::EffectIndex* pIndex = pEffectProvider->getEffectInfo()->getEffectIndex(i);
                    if (pIndex != nullptr) {
                        for (u32 j = 0u; j < pIndex->getEffectElementNum(); ++j) {
                            if (pIndex->getEffectElement(j)->getEffectType() == effectType) {
                                epvIndex = i;
                                epvElement = j;
                                isFound = true;
                                break;
                            }
                        }
                    }
                }
            }
        }
        sEffectExt::EfcParam param;
        param.setParent(mpEnemy, -1);
        rEffectProvider* pResource = mpEnemy->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_ORIGINAL);
        if (pResource != nullptr && mpEnemy->mpEffectStatusManager != nullptr) {
            mpEnemy->mpEffectStatusManager->setSynchronizeEffect(
                syncBit, sEffectExt::EFC_END_TYPE_KILL, pResource, epvIndex, epvElement, param, mpEnemy);
        }
        mpEnemy->mpEffectStatusManager->onSyncFlag(syncBit);
        mSetEffectErosion = true;
    } else {
        mpEnemy->mpEffectStatusManager->onSyncFlag(syncBit);
    }
}

MtObject* cpErosionSuperEnemy::MyDTI::newInstance() const {
    return new (16u) cpErosionSuperEnemy;
}

void* cpErosionSuperEnemy::operator new(size_t sz, u32 align) {
    return cpErosionSuperEnemy::getAllocator()->memAlloc(sz, align, cpErosionSuperEnemy::DTI.getID());
}

cpErosionSuperEnemy::cpErosionSuperEnemy() {
    mErosionType = static_cast<nErosionEnemy::EROSION_TYPE>(1);
    mIsErosionEnemySuper = true;
    mprErosionSuperInfoRes = nullptr;
    mTentacleState = 0;
    mFlgGetUpFromChanceDown = false;
    mEfcCameraAdded = false;
    mEfcCameraSeted = false;
    mpErosionSuperSoundRes = nullptr;
}

void cpErosionSuperEnemy::setup() {
    cpErosionEnemy::setup();
    uEnemy* pEnemy = this->mpEnemy->isEnemy() ? static_cast<uEnemy*>(this->mpEnemy) : nullptr;
    for (u32 i = 0; i < 4; ++i) {
        this->mTentacleInfoArray[i].setOwner(pEnemy);
    }
    this->mTentacleState = TENTACLE_STATE_INIT;
}

void cpErosionSuperEnemy::updatePtr() {
    this->cpErosionEnemyBase::updatePtr();
    mErosionRegionArray.elems[0].updatePtr();
    mErosionRegionArray.elems[1].updatePtr();
    mErosionRegionArray.elems[2].updatePtr();
    mErosionRegionArray.elems[3].updatePtr();
    if (mTentacleInfoArray.elems[0].mpEnemy != nullptr) {
        if ((mTentacleInfoArray.elems[0].mpEnemy->mBeFlag - 1u) > 1u) {
            mTentacleInfoArray.elems[0].mpEnemy = nullptr;
        }
    }
    if (mTentacleInfoArray.elems[1].mpEnemy != nullptr) {
        if ((mTentacleInfoArray.elems[1].mpEnemy->mBeFlag - 1u) > 1u) {
            mTentacleInfoArray.elems[1].mpEnemy = nullptr;
        }
    }
    if (mTentacleInfoArray.elems[2].mpEnemy != nullptr) {
        if ((mTentacleInfoArray.elems[2].mpEnemy->mBeFlag - 1u) > 1u) {
            mTentacleInfoArray.elems[2].mpEnemy = nullptr;
        }
    }
    if (mTentacleInfoArray.elems[3].mpEnemy != nullptr) {
        if ((mTentacleInfoArray.elems[3].mpEnemy->mBeFlag - 1u) > 1u) {
            mTentacleInfoArray.elems[3].mpEnemy = nullptr;
        }
    }
}

void cpErosionSuperEnemy::updateEfcHandle() {
    cpErosionEnemy::updateEfcHandle();
    static_cast<sEffectExt*>(sEffect::getInstance())->updateEffectHandlePtrArray(&mEfcCameraHandleArray);
}

void cpErosionSuperEnemy::update() {
    this->cpErosionEnemy::update();
    updateTentacle();
    mTentacleInfoArray.elems[0].update();
    if (mTentacleInfoArray.elems[0].mpEnemy == nullptr) {
        goto region_186879;
    } else {
        if (mTentacleInfoArray.elems[0].mTentacleState == 3) {
            mTentacleInfoArray.elems[0].updateTentacleMove();
        } else {
            if (mTentacleInfoArray.elems[0].mTentacleState == 4) {
                mTentacleInfoArray.elems[0].updateTentacleStop();
            } else {
                mTentacleInfoArray.elems[0].mSetEffect = false;
                goto region_186872;
            }
        }
    }
    if (mTentacleInfoArray.elems[0].mTentacleState != 3) {
        mTentacleInfoArray.elems[0].mSetEffect = false;
        if (mTentacleInfoArray.elems[0].mTentacleState == 4) {
            goto region_186879;
        }
    }
    region_186872:;
    mTentacleInfoArray.elems[0].mSetEffectErosion = false;
    region_186879:;
    mTentacleInfoArray.elems[1].update();
    if (mTentacleInfoArray.elems[1].mpEnemy == nullptr) {
        goto region_1868db;
    } else {
        if (mTentacleInfoArray.elems[1].mTentacleState == 3) {
            mTentacleInfoArray.elems[1].updateTentacleMove();
        } else {
            if (mTentacleInfoArray.elems[1].mTentacleState == 4) {
                mTentacleInfoArray.elems[1].updateTentacleStop();
            } else {
                mTentacleInfoArray.elems[1].mSetEffect = false;
                goto region_1868d4;
            }
        }
    }
    if (mTentacleInfoArray.elems[1].mTentacleState != 3) {
        mTentacleInfoArray.elems[1].mSetEffect = false;
        if (mTentacleInfoArray.elems[1].mTentacleState == 4) {
            goto region_1868db;
        }
    }
    region_1868d4:;
    mTentacleInfoArray.elems[1].mSetEffectErosion = false;
    region_1868db:;
    mTentacleInfoArray.elems[2].update();
    if (mTentacleInfoArray.elems[2].mpEnemy == nullptr) {
        goto region_18693d;
    } else {
        if (mTentacleInfoArray.elems[2].mTentacleState == 3) {
            mTentacleInfoArray.elems[2].updateTentacleMove();
        } else {
            if (mTentacleInfoArray.elems[2].mTentacleState == 4) {
                mTentacleInfoArray.elems[2].updateTentacleStop();
            } else {
                mTentacleInfoArray.elems[2].mSetEffect = false;
                goto region_186936;
            }
        }
    }
    if (mTentacleInfoArray.elems[2].mTentacleState != 3) {
        mTentacleInfoArray.elems[2].mSetEffect = false;
        if (mTentacleInfoArray.elems[2].mTentacleState == 4) {
            goto region_18693d;
        }
    }
    region_186936:;
    mTentacleInfoArray.elems[2].mSetEffectErosion = false;
    region_18693d:;
    mTentacleInfoArray.elems[3].update();
    if (mTentacleInfoArray.elems[3].mpEnemy == nullptr) {
        goto region_18699f;
    } else {
        if (mTentacleInfoArray.elems[3].mTentacleState == 3) {
            mTentacleInfoArray.elems[3].updateTentacleMove();
        } else {
            if (mTentacleInfoArray.elems[3].mTentacleState == 4) {
                mTentacleInfoArray.elems[3].updateTentacleStop();
            } else {
                mTentacleInfoArray.elems[3].mSetEffect = false;
                goto region_186998;
            }
        }
    }
    if (mTentacleInfoArray.elems[3].mTentacleState != 3) {
        mTentacleInfoArray.elems[3].mSetEffect = false;
        if (mTentacleInfoArray.elems[3].mTentacleState == 4) {
            goto region_18699f;
        }
    }
    region_186998:;
    mTentacleInfoArray.elems[3].mSetEffectErosion = false;
    region_18699f:;
    updateCameraEffect();
}

void cpErosionSuperEnemy::updateTentacle() {
    switch (mTentacleState - 1u) {
        case 0:
        {
            if (mpEnemy->uDDOModel::mIsEnemy) {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpEnemy) + 10088)) == 0) {
                    if (!mpEnemy->isDead()) {
                        if ((mpEnemy->mObjStatus & 0x80000000ul) == 0) {
                            if (getErosionRealLevel() == nErosionEnemyBase::EROSION_LEVEL_NONE) {
                                mTentacleState = 2;
                            } else {
                                mTentacleInfoArray.elems[0].mRequestTentacleStop = true;
                                mTentacleInfoArray.elems[1].mRequestTentacleStop = true;
                                mTentacleInfoArray.elems[2].mRequestTentacleStop = true;
                                mTentacleInfoArray.elems[3].mRequestTentacleStop = true;
                                mTentacleState = 5;
                            }
                            mFlgGetUpFromChanceDown = false;
                        } else {
                            mTentacleInfoArray.elems[0].mRequestTentacleStop = true;
                            mTentacleInfoArray.elems[1].mRequestTentacleStop = true;
                            mTentacleInfoArray.elems[2].mRequestTentacleStop = true;
                            mTentacleInfoArray.elems[3].mRequestTentacleStop = true;
                            mTentacleState = 5;
                            mFlgGetUpFromChanceDown = false;
                        }
                    } else {
                        mTentacleInfoArray.elems[0].mRequestTentacleStop = true;
                        mTentacleInfoArray.elems[1].mRequestTentacleStop = true;
                        mTentacleInfoArray.elems[2].mRequestTentacleStop = true;
                        mTentacleInfoArray.elems[3].mRequestTentacleStop = true;
                        mTentacleState = 5;
                        mFlgGetUpFromChanceDown = false;
                    }
                } else {
                    mTentacleInfoArray.elems[0].mRequestTentacleStop = true;
                    mTentacleInfoArray.elems[1].mRequestTentacleStop = true;
                    mTentacleInfoArray.elems[2].mRequestTentacleStop = true;
                    mTentacleInfoArray.elems[3].mRequestTentacleStop = true;
                    mTentacleState = 5;
                    mFlgGetUpFromChanceDown = false;
                }
            } else {
                if (!mpEnemy->isDead()) {
                    if ((mpEnemy->mObjStatus & 0x80000000ul) == 0) {
                        if (getErosionRealLevel() == nErosionEnemyBase::EROSION_LEVEL_NONE) {
                            mTentacleState = 2;
                        } else {
                            mTentacleInfoArray.elems[0].mRequestTentacleStop = true;
                            mTentacleInfoArray.elems[1].mRequestTentacleStop = true;
                            mTentacleInfoArray.elems[2].mRequestTentacleStop = true;
                            mTentacleInfoArray.elems[3].mRequestTentacleStop = true;
                            mTentacleState = 5;
                        }
                        mFlgGetUpFromChanceDown = false;
                    } else {
                        mTentacleInfoArray.elems[0].mRequestTentacleStop = true;
                        mTentacleInfoArray.elems[1].mRequestTentacleStop = true;
                        mTentacleInfoArray.elems[2].mRequestTentacleStop = true;
                        mTentacleInfoArray.elems[3].mRequestTentacleStop = true;
                        mTentacleState = 5;
                        mFlgGetUpFromChanceDown = false;
                    }
                } else {
                    mTentacleInfoArray.elems[0].mRequestTentacleStop = true;
                    mTentacleInfoArray.elems[1].mRequestTentacleStop = true;
                    mTentacleInfoArray.elems[2].mRequestTentacleStop = true;
                    mTentacleInfoArray.elems[3].mRequestTentacleStop = true;
                    mTentacleState = 5;
                    mFlgGetUpFromChanceDown = false;
                }
            }
            break;
        }
        case 1:
        {
            mTentacleInfoArray.elems[0].mRequestTentacle = true;
            mTentacleInfoArray.elems[1].mRequestTentacle = true;
            mTentacleInfoArray.elems[2].mRequestTentacle = true;
            mTentacleInfoArray.elems[3].mRequestTentacle = true;
            mTentacleState = 4;
            mFlgGetUpFromChanceDown = false;
            break;
        }
        case 2:
        {
            mTentacleInfoArray.elems[0].mRequestTentacleGetUp = true;
            mTentacleInfoArray.elems[1].mRequestTentacleGetUp = true;
            mTentacleInfoArray.elems[2].mRequestTentacleGetUp = true;
            mTentacleInfoArray.elems[3].mRequestTentacleGetUp = true;
            mTentacleState = 4;
            mFlgGetUpFromChanceDown = false;
            break;
        }
        case 3:
        {
            if (mpEnemy->uDDOModel::mIsEnemy) {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpEnemy) + 10088)) == 0) {
                    if (!mpEnemy->isDead()) {
                        if ((mpEnemy->mObjStatus & 0x80000000ul) == 0) {
                            if (getErosionRealLevel() != nErosionEnemyBase::EROSION_LEVEL_NONE) {
                                mTentacleInfoArray.elems[0].mRequestTentacleStop = true;
                                mTentacleInfoArray.elems[1].mRequestTentacleStop = true;
                                mTentacleInfoArray.elems[2].mRequestTentacleStop = true;
                                mTentacleInfoArray.elems[3].mRequestTentacleStop = true;
                                mTentacleState = 5;
                            }
                            mFlgGetUpFromChanceDown = false;
                        } else {
                            mTentacleInfoArray.elems[0].mRequestTentacleStop = true;
                            mTentacleInfoArray.elems[1].mRequestTentacleStop = true;
                            mTentacleInfoArray.elems[2].mRequestTentacleStop = true;
                            mTentacleInfoArray.elems[3].mRequestTentacleStop = true;
                            mTentacleState = 5;
                            mFlgGetUpFromChanceDown = false;
                        }
                    } else {
                        mTentacleInfoArray.elems[0].mRequestTentacleStop = true;
                        mTentacleInfoArray.elems[1].mRequestTentacleStop = true;
                        mTentacleInfoArray.elems[2].mRequestTentacleStop = true;
                        mTentacleInfoArray.elems[3].mRequestTentacleStop = true;
                        mTentacleState = 5;
                        mFlgGetUpFromChanceDown = false;
                    }
                } else {
                    mTentacleInfoArray.elems[0].mRequestTentacleStop = true;
                    mTentacleInfoArray.elems[1].mRequestTentacleStop = true;
                    mTentacleInfoArray.elems[2].mRequestTentacleStop = true;
                    mTentacleInfoArray.elems[3].mRequestTentacleStop = true;
                    mTentacleState = 5;
                    mFlgGetUpFromChanceDown = false;
                }
            } else {
                if (!mpEnemy->isDead()) {
                    if ((mpEnemy->mObjStatus & 0x80000000ul) == 0) {
                        if (getErosionRealLevel() != nErosionEnemyBase::EROSION_LEVEL_NONE) {
                            mTentacleInfoArray.elems[0].mRequestTentacleStop = true;
                            mTentacleInfoArray.elems[1].mRequestTentacleStop = true;
                            mTentacleInfoArray.elems[2].mRequestTentacleStop = true;
                            mTentacleInfoArray.elems[3].mRequestTentacleStop = true;
                            mTentacleState = 5;
                        }
                        mFlgGetUpFromChanceDown = false;
                    } else {
                        mTentacleInfoArray.elems[0].mRequestTentacleStop = true;
                        mTentacleInfoArray.elems[1].mRequestTentacleStop = true;
                        mTentacleInfoArray.elems[2].mRequestTentacleStop = true;
                        mTentacleInfoArray.elems[3].mRequestTentacleStop = true;
                        mTentacleState = 5;
                        mFlgGetUpFromChanceDown = false;
                    }
                } else {
                    mTentacleInfoArray.elems[0].mRequestTentacleStop = true;
                    mTentacleInfoArray.elems[1].mRequestTentacleStop = true;
                    mTentacleInfoArray.elems[2].mRequestTentacleStop = true;
                    mTentacleInfoArray.elems[3].mRequestTentacleStop = true;
                    mTentacleState = 5;
                    mFlgGetUpFromChanceDown = false;
                }
            }
            break;
        }
        case 4:
        {
            if (mFlgGetUpFromChanceDown) {
                mTentacleState = 3;
                mFlgGetUpFromChanceDown = false;
            } else {
                if (mpEnemy->uDDOModel::mIsEnemy) {
                    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpEnemy) + 10088)) == 0) {
                        if (!mpEnemy->isDead()) {
                            if ((mpEnemy->mObjStatus & 0x80000000ul) == 0) {
                                if (getErosionRealLevel() == nErosionEnemyBase::EROSION_LEVEL_NONE) {
                                    mTentacleState = 2;
                                }
                                mFlgGetUpFromChanceDown = false;
                            } else {
                                mFlgGetUpFromChanceDown = false;
                            }
                        } else {
                            mFlgGetUpFromChanceDown = false;
                        }
                    } else {
                        mFlgGetUpFromChanceDown = false;
                    }
                } else {
                    if (!mpEnemy->isDead()) {
                        if ((mpEnemy->mObjStatus & 0x80000000ul) == 0) {
                            if (getErosionRealLevel() == nErosionEnemyBase::EROSION_LEVEL_NONE) {
                                mTentacleState = 2;
                            }
                            mFlgGetUpFromChanceDown = false;
                        } else {
                            mFlgGetUpFromChanceDown = false;
                        }
                    } else {
                        mFlgGetUpFromChanceDown = false;
                    }
                }
            }
            break;
        }
        default:
        {
            mFlgGetUpFromChanceDown = false;
            break;
        }
    }
}

void cpErosionSuperEnemy::updateCameraEffect() {
    if (static_cast<int>(getErosionCurrentLevel()) > 3) {
        if (!mEfcCameraSeted) {
            setupCameraEffect();
        }
        if (!mEfcCameraAdded) {
            if (mpEnemy != nullptr) {
                if (mpEnemy->uDDOModel::mIsEnemy) {
                    static_cast<sEffectExt*>(sEffect::getInstance())->addOnceRequestEffectTypeSuperErosionCamData(&mEfcCameraHandleArray, static_cast<uEnemy*>(mpEnemy));
                    mEfcCameraAdded = true;
                }
            }
        }
    } else {
        if (mEfcCameraAdded) {
            if (mpEnemy != nullptr) {
                if (mpEnemy->uDDOModel::mIsEnemy) {
                    static_cast<sEffectExt*>(sEffect::getInstance())->relOnceRequestEffectTypeSuperErosionCamData(&mEfcCameraHandleArray, static_cast<uEnemy*>(mpEnemy));
                    mEfcCameraAdded = false;
                }
            }
        }
    }
}

void cpErosionSuperEnemy::kill() {
    this->cpErosionEnemy::kill();
    if (mprErosionSuperInfoRes != nullptr) {
        mprErosionSuperInfoRes->release();
        mprErosionSuperInfoRes = nullptr;
    }
    if (mpEnemy->uDDOModel::mIsEnemy) {
        static_cast<sEffectExt*>(sEffect::getInstance())->relOnceRequestEffectTypeSuperErosionCamData(&mEfcCameraHandleArray, static_cast<uEnemy*>(mpEnemy));
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(&mEfcCameraHandleArray, 1u);
    if (mpErosionSuperSoundRes == nullptr) {
        return;
    }
    mpErosionSuperSoundRes->release();
    mpErosionSuperSoundRes = nullptr;
}

__attribute__((weak)) void cpErosionSuperEnemy::setErosionSuperInfoRes(rErosionSuperInfoRes* pRes) {
    DDON_STUB("cpErosionSuperEnemy::setErosionSuperInfoRes")
    /* stub */
}

bool cpErosionSuperEnemy::isTentacleActive(s32 coretype) {
    bool result = false;
    for (u32 i = 0; i < 4; ++i) {
        if (mTentacleInfoArray[i].getCorePointType() == coretype) {
            result |= mTentacleInfoArray[i].isTentacleActive();
        }
    }
    return result;
}

void cpErosionSuperEnemy::makeDamageDefenceInfo(cHitInfoAfter& info) {
    if (mTentacleInfoArray.elems[0].mTentacleState == 1) {
        info.mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_STATUS, mTentacleInfoArray.elems[0].mErosionSuperInfo.getAdjustDamageRate());
    }
    if (mTentacleInfoArray.elems[1].mTentacleState == 1) {
        info.mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_STATUS, mTentacleInfoArray.elems[1].mErosionSuperInfo.getAdjustDamageRate());
    }
    if (mTentacleInfoArray.elems[2].mTentacleState == 1) {
        info.mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_STATUS, mTentacleInfoArray.elems[2].mErosionSuperInfo.getAdjustDamageRate());
    }
    if (mTentacleInfoArray.elems[3].mTentacleState != 1) {
        return;
    }
    info.mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_STATUS, mTentacleInfoArray.elems[3].mErosionSuperInfo.getAdjustDamageRate());
}

void cpErosionSuperEnemy::callbackGetUpFromChanceDown() {
    mFlgGetUpFromChanceDown = true;
}

void cpErosionSuperEnemy::setErosionSuperSoundRes(rSoundRequest* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpErosionSuperSoundRes != nullptr) {
        mpErosionSuperSoundRes->release();
        mpErosionSuperSoundRes = nullptr;
    }
    mpErosionSuperSoundRes = pRes;
    pRes->addRef();
}

void cpErosionSuperEnemy::requestTentacleNoticeSe(s32 joint) {
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(getErosionSuperSoundRes(), 110u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), joint);
}

bool cpErosionSuperEnemy::isAllTentacleOff() {
    unsigned int i0_1 = 0;
    bool b1_0;
    for (;;) {
        if (mTentacleInfoArray.elems[i0_1].mTentacleState == 3) {
            return false;
        } else {
            if ((i0_1 + 1u) <= 3u) {
                i0_1 += 1u;
            } else {
                b1_0 = true;
                break;
            }
        }
    }
    return b1_0;
}

void cpErosionSuperEnemy::setupCameraEffect() {
    if (mpEnemy != nullptr) {
        rEffectProvider* pEffectProvider = mpEnemy->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_ORIGINAL);
        if (pEffectProvider != nullptr) {
            s32 epvIndex = static_cast<sEffectExt*>(sEffect::getInstance())->getErosionSuperCameraEpvIndex(pEffectProvider);
            sEffectExt::EfcParam param;
            param.setParent(mpEnemy, -1);
            param.setDispCtrlFlag(12u);
            static_cast<sEffectExt*>(sEffect::getInstance())->setTypeEffect(pEffectProvider, epvIndex, 93u, param, mpEnemy, &mEfcCameraHandleArray);
            mEfcCameraAdded = false;
            mEfcCameraSeted = true;
        }
    }
}

const MtDTI& cpErosionEnemy::getDTI() const {
    return cpErosionEnemy::DTI;
}

const MtDTI& cpErosionSuperEnemy::getDTI() const {
    return cpErosionSuperEnemy::DTI;
}

const MtDTI& cTentacleInfo::getDTI() const {
    return cTentacleInfo::DTI;
}

inline cpErosionEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpErosionEnemy::MyDTI cpErosionEnemy::DTI("cpErosionEnemy", &::cpErosionEnemyBase::DTI, 752ul, 0u, 0u);

inline cTentacleInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTentacleInfo::MyDTI cTentacleInfo::DTI("cTentacleInfo", &::MtObject::DTI, 80ul, 0u, 0u);

inline cpErosionSuperEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpErosionSuperEnemy::MyDTI cpErosionSuperEnemy::DTI("cpErosionSuperEnemy", &::cpErosionEnemy::DTI, 1144ul, 0u, 0u);

