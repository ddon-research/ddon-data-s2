// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cpErosionEnemy.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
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
#include "nRegionStatus.h"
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

const MtDTI& cTentacleInfo::getDTI() const {
    return cTentacleInfo::DTI;
}

__attribute__((weak)) void cTentacleInfo::update() {
    DDON_STUB("cTentacleInfo::update")
    /* stub */
}

__attribute__((weak)) void cTentacleInfo::updateTentacleMove() {
    DDON_STUB("cTentacleInfo::updateTentacleMove")
    /* stub */
}

__attribute__((weak)) void cTentacleInfo::updateTentacleStop() {
    DDON_STUB("cTentacleInfo::updateTentacleStop")
    /* stub */
}

__attribute__((weak)) void cTentacleInfo::callbackStop() {
    DDON_STUB("cTentacleInfo::callbackStop")
    /* stub */
}

__attribute__((weak)) void cTentacleInfo::callbackPause() {
    DDON_STUB("cTentacleInfo::callbackPause")
    /* stub */
}

inline cTentacleInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTentacleInfo::MyDTI cTentacleInfo::DTI("cTentacleInfo", &::MtObject::DTI, 80ul, 0u, 0u);

MtObject* cTentacleInfo::MyDTI::newInstance() const {
    return new (16u) cTentacleInfo;
}

const MtDTI& cpErosionEnemy::getDTI() const {
    return cpErosionEnemy::DTI;
}

void* cpErosionEnemy::operator new(size_t sz, u32 align) {
    return cpErosionEnemy::getAllocator()->memAlloc(sz, align, cpErosionEnemy::DTI.getID());
}

cpErosionEnemy::cpErosionEnemy() {
    DDON_STUB("cpErosionEnemy::cpErosionEnemy")
    /* stub */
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

__attribute__((weak)) void cpErosionEnemy::kill() {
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
    // Approximate from the ELF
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

void cpErosionEnemy::updatePtr() {
    this->cpErosionEnemyBase::updatePtr();
    mErosionRegionArray.elems[0].updatePtr();
    mErosionRegionArray.elems[1].updatePtr();
    mErosionRegionArray.elems[2].updatePtr();
    mErosionRegionArray.elems[3].updatePtr();
}

void cpErosionEnemy::updateEfcHandle() {
    this->cpErosionEnemyBase::updateEfcHandle();
}

__attribute__((weak)) void cpErosionEnemy::setupBeforeContext(bool initSet) {
    DDON_STUB("cpErosionEnemy::setupBeforeContext")
    /* stub */
}

__attribute__((weak)) void cpErosionEnemy::setupContextErosion(bool recvFlag, bool initSet) {
    DDON_STUB("cpErosionEnemy::setupContextErosion")
    /* stub */
}

__attribute__((weak)) void cpErosionEnemy::callbackRegenerateErosionRegion(nRegionStatus::P_REGION_CATEGORY category) {
    DDON_STUB("cpErosionEnemy::callbackRegenerateErosionRegion")
    /* stub */
}

__attribute__((weak)) void cpErosionEnemy::callbackBreakErosionRegion(nRegionStatus::P_REGION_CATEGORY category) {
    DDON_STUB("cpErosionEnemy::callbackBreakErosionRegion")
    /* stub */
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

__attribute__((weak)) void cpErosionEnemy::callbackDamageAfter_apply(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpErosionEnemy::callbackDamageAfter_apply")
    /* stub */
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

__attribute__((weak)) bool cpErosionEnemy::isErosionRegionActive(nRegionStatus::P_REGION_CATEGORY category) const {
    DDON_STUB("cpErosionEnemy::isErosionRegionActive")
    return {};
}

__attribute__((weak)) bool cpErosionEnemy::isErosionRegionActiveInit(nRegionStatus::P_REGION_CATEGORY category) const {
    DDON_STUB("cpErosionEnemy::isErosionRegionActiveInit")
    return {};
}

__attribute__((weak)) bool cpErosionEnemy::isErosionRegionActiveAll() const {
    DDON_STUB("cpErosionEnemy::isErosionRegionActiveAll")
    return {};
}

bool cpErosionEnemy::isErosionRegionActiveNone() const {
    return getErosionRealLevel() == nErosionEnemyBase::EROSION_LEVEL_NONE;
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

__attribute__((weak)) void cpErosionEnemy::setErosionRegionRes(rErosionRegion* pRes) {
    DDON_STUB("cpErosionEnemy::setErosionRegionRes")
    /* stub */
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

__attribute__((weak)) nRegionStatus::P_REGION_TYPE cpErosionEnemy::getInactiveRegionNo_PriorityHigh() const {
    DDON_STUB("cpErosionEnemy::getInactiveRegionNo_PriorityHigh")
    return {};
}

f32 cpErosionEnemy::getErosionCancelTime() const {
    return mErosionCancelTime;
}

__attribute__((weak)) void cpErosionEnemy::updateErosionRegenerateTimer() {
    // Approximate from the ELF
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

__attribute__((weak)) void cpErosionEnemy::callbackChangeErosionCurrentLevel(nErosionEnemyBase::EROSION_LEVEL level, nErosionEnemyBase::EROSION_LEVEL oldLevel, bool initSet) {
    DDON_STUB("cpErosionEnemy::callbackChangeErosionCurrentLevel")
    /* stub */
}

__attribute__((weak)) void cpErosionEnemy::callbackChangeErosionRealLevel(nErosionEnemyBase::EROSION_LEVEL level, nErosionEnemyBase::EROSION_LEVEL oldLevel, bool initSet) {
    DDON_STUB("cpErosionEnemy::callbackChangeErosionRealLevel")
    /* stub */
}

__attribute__((weak)) void cpErosionEnemy::changeErosionLevelCollision(nErosionEnemyBase::EROSION_LEVEL level, nErosionEnemyBase::EROSION_LEVEL oldLevel, bool initSet) {
    DDON_STUB("cpErosionEnemy::changeErosionLevelCollision")
    /* stub */
}

__attribute__((weak)) f32 cpErosionEnemy::calcErosionTimerRate() const {
    DDON_STUB("cpErosionEnemy::calcErosionTimerRate")
    return {};
}

__attribute__((weak)) void cpErosionEnemy::makeRegenerateOrder() {
    DDON_STUB("cpErosionEnemy::makeRegenerateOrder")
    /* stub */
}

inline cpErosionEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpErosionEnemy::MyDTI cpErosionEnemy::DTI("cpErosionEnemy", &::cpErosionEnemyBase::DTI, 752ul, 0u, 0u);

__attribute__((weak)) MtObject* cpErosionEnemy::MyDTI::newInstance() const {
    DDON_STUB("cpErosionEnemy::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cpErosionSuperEnemy::getDTI() const {
    return cpErosionSuperEnemy::DTI;
}

void* cpErosionSuperEnemy::operator new(size_t sz, u32 align) {
    return cpErosionSuperEnemy::getAllocator()->memAlloc(sz, align, cpErosionSuperEnemy::DTI.getID());
}

__attribute__((weak)) void cpErosionSuperEnemy::setup() {
    DDON_STUB("cpErosionSuperEnemy::setup")
    /* stub */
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

__attribute__((weak)) void cpErosionSuperEnemy::updateEfcHandle() {
    DDON_STUB("cpErosionSuperEnemy::updateEfcHandle")
    /* stub */
}

__attribute__((weak)) void cpErosionSuperEnemy::update() {
    DDON_STUB("cpErosionSuperEnemy::update")
    /* stub */
}

void cpErosionSuperEnemy::kill() {
    this->cpErosionEnemy::kill();
    if (mprErosionSuperInfoRes != nullptr) {
        mprErosionSuperInfoRes->release();
        mprErosionSuperInfoRes = nullptr;
    }
    if ((mpEnemy->uDDOModel::mUnitId & 2u) != 0) {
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

__attribute__((weak)) bool cpErosionSuperEnemy::isTentacleActive(s32 coretype) {
    DDON_STUB("cpErosionSuperEnemy::isTentacleActive")
    return {};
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
    // Approximate from the ELF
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

void cpErosionSuperEnemy::updateTentacle() {
    // Approximate from the ELF
    switch (mTentacleState - 1u) {
        case 0:
        {
            if ((mpEnemy->uDDOModel::mUnitId & 2u) != 0) {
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
            if ((mpEnemy->uDDOModel::mUnitId & 2u) != 0) {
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
                if ((mpEnemy->uDDOModel::mUnitId & 2u) != 0) {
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

__attribute__((weak)) void cpErosionSuperEnemy::setupCameraEffect() {
    DDON_STUB("cpErosionSuperEnemy::setupCameraEffect")
    /* stub */
}

void cpErosionSuperEnemy::updateCameraEffect() {
    // Approximate from the ELF
    if (static_cast<int>(getErosionCurrentLevel()) > 3) {
        if (!mEfcCameraSeted) {
            setupCameraEffect();
        }
        if (!mEfcCameraAdded) {
            if (mpEnemy != nullptr) {
                if ((mpEnemy->uDDOModel::mUnitId & 2u) != 0) {
                    static_cast<sEffectExt*>(sEffect::getInstance())->addOnceRequestEffectTypeSuperErosionCamData(&mEfcCameraHandleArray, static_cast<uEnemy*>(mpEnemy));
                    mEfcCameraAdded = true;
                }
            }
        }
    } else {
        if (mEfcCameraAdded) {
            if (mpEnemy != nullptr) {
                if ((mpEnemy->uDDOModel::mUnitId & 2u) != 0) {
                    static_cast<sEffectExt*>(sEffect::getInstance())->relOnceRequestEffectTypeSuperErosionCamData(&mEfcCameraHandleArray, static_cast<uEnemy*>(mpEnemy));
                    mEfcCameraAdded = false;
                }
            }
        }
    }
}

inline cpErosionSuperEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpErosionSuperEnemy::MyDTI cpErosionSuperEnemy::DTI("cpErosionSuperEnemy", &::cpErosionEnemy::DTI, 1144ul, 0u, 0u);

MtObject* cpErosionSuperEnemy::MyDTI::newInstance() const {
    return new (16u) cpErosionSuperEnemy;
}

