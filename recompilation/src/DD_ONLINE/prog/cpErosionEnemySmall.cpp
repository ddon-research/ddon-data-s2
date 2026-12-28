// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpErosionEnemySmall.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cContextInterface.h"
#include "cEmRandomCtrl.h"
#include "cHitNode.h"
#include "../../XFramework/cResource.h"
#include "cpErosionEnemyBase.h"
#include "cpObjCollision.h"
#include "cpShakeCtrl.h"
#include "../../generated/shared/nErosionEnemyBase.h"
#include "../../generated/shared/nErosionEnemySmall.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rCollNode.h"
#include "rErosionRegion.h"
#include "sEnemyManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sWorkRate.h"
#include "uCharacter.h"
#include "uControl.h"
#include "uControlEnemy.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpErosionEnemySmall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpErosionEnemySmall::MyDTI cpErosionEnemySmall::DTI("cpErosionEnemySmall", &::cpErosionEnemyBase::DTI, 232ul, 0u, 0u);

inline cpErosionSuperEnemySmall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpErosionSuperEnemySmall::MyDTI cpErosionSuperEnemySmall::DTI("cpErosionSuperEnemySmall", &::cpErosionEnemySmall::DTI, 232ul, 0u, 0u);

MtObject* cpErosionEnemySmall::MyDTI::newInstance() const {
    return new (16u) cpErosionEnemySmall;
}

void* cpErosionEnemySmall::operator new(size_t sz, u32 align) {
    return cpErosionEnemySmall::getAllocator()->memAlloc(sz, align, cpErosionEnemySmall::DTI.getID());
}

cpErosionEnemySmall::cpErosionEnemySmall() {
    mErosionSmallMode = nErosionEnemySmall::EROSION_SMALL_MODE_NORMAL;
    mErosionCancelStatus = nErosionEnemySmall::EROSION_SMALL_STATUS_NORMAL;
    mpErosionSmallInfoRes = nullptr;
    mErosionScaleRate = 1.0f;
    mErosionCancelWaitTimerMax = 60.0f;
    mErosionCancelWaitTimer = 60.0f;
    mIsErosionEnemySmall = true;
    mErosionActiveTimerMax = 90.0f;
    mErosionActiveTimer = 0.0f;
    mErosionCancelTimerMax = 90.0f;
    mErosionCancelTimer = 0.0f;
    mErosionSmallType = nErosionEnemySmall::EROSION_TYPE_SMALL_NORMAL;
    mpErosionCheckNode = nullptr;
    mpErosionCheckedNode = nullptr;
}

cpErosionEnemySmall::~cpErosionEnemySmall() {
}

void cpErosionEnemySmall::setup() {
    this->cpErosionEnemyBase::setup();
    mErosionActiveTimerMax = sEnemyManager::getInstance()->getEmAdjustParam(nEnemy::EM_ADJUST_EROSION_FRAME);
}

void cpErosionEnemySmall::setupBeforeContext(bool initSet) {
    cpErosionEnemyBase::setupBeforeContext(initSet);
    u32 initErosionLevel = 0;
    if (mpEnemy->getCtrl() != nullptr && mpEnemy->getCtrl()->mCtrlType == 32) {
        uControlEnemy* pEmCtrl = static_cast<uControlEnemy*>(mpEnemy->getCtrl());
        initErosionLevel = pEmCtrl->getErosionMode();
        if (initErosionLevel > 1) {
            initErosionLevel = 1;
        }
    }
    setErosionSmallMode(static_cast<nErosionEnemySmall::EROSION_SMALL_MODE>(initErosionLevel));
    if (mpErosionSmallInfoRes != nullptr && mpErosionSmallInfoRes->getDataNum() != 0) {
        const cErosionSmallInfoRes* pData = mpErosionSmallInfoRes->getData(0);
        if (pData != nullptr) {
            if (mErosionSmallMode == nErosionEnemySmall::EROSION_SMALL_MODE_SOURCE) {
                mErosionScaleRate = pData->getScaleActiveRate();
            } else {
                cEmRandomCtrl randomCtrl;
                mErosionScaleRate = randomCtrl.makeRandomErosionScale(pData->getScaleInActiveMax(), pData->getScaleInActiveMin(), mpEnemy);
            }
        }
    }
}

void cpErosionEnemySmall::setupContextErosion(bool recvFlag, bool initSet) {
    if (recvFlag) {
        return;
    }
    switch (getErosionSmallMode()) {
    case nErosionEnemySmall::EROSION_SMALL_MODE_SOURCE:
        reqChangeErosionCurrentLevel(nErosionEnemyBase::EROSION_LEVEL_1, nErosionEnemyBase::EROSION_LEVEL_NONE, true, false);
        break;
    case nErosionEnemySmall::EROSION_SMALL_MODE_NORMAL:
        reqChangeErosionCurrentLevel(nErosionEnemyBase::EROSION_LEVEL_NONE, nErosionEnemyBase::EROSION_LEVEL_NONE, true, false);
        break;
    default:
        return;
    }
    mpErosionCheckedNode = mpEnemy->getObjCollisionPtr()->createNodeFromIndex(nErosionEnemyBase::getErosionColBank(mpEnemy), 2, false, cHitNode::INVALID_OWNER_ID);
}

void cpErosionEnemySmall::kill() {
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(getErosionSoundRes(), 505u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), 1);
    this->cpErosionEnemyBase::kill();
    if (mpErosionCheckedNode != nullptr) {
        mpEnemy->getObjCollisionPtr()->killNode(mpErosionCheckedNode);
    }
    mpErosionCheckedNode = nullptr;
    if (mpErosionCheckNode != nullptr) {
        mpEnemy->getObjCollisionPtr()->killNode(mpErosionCheckNode);
    }
    mpErosionCheckNode = nullptr;
    if (mpErosionSmallInfoRes == nullptr) {
        return;
    }
    mpErosionSmallInfoRes->release();
    mpErosionSmallInfoRes = nullptr;
}

void cpErosionEnemySmall::updatePtr() {
    this->cpErosionEnemyBase::updatePtr();
}

void cpErosionEnemySmall::update() {
    this->cpErosionEnemyBase::update();
    checkReciveMsg();
    if (mpEnemy->getThinkMode() == 1) {
        if (!mpEnemy->isReturnTerritoryFlag()) {
            if (getErosionCancelStatus() == nErosionEnemySmall::EROSION_SMALL_STATUS_CANCEL_WAIT) {
                f32 t0 = sWorkRate::getInstance()->calc(3u);
                mErosionCancelWaitTimer = mErosionCancelWaitTimer - t0;
                if (0.0f >= mErosionCancelWaitTimer) {
                    mErosionCancelWaitTimer = mErosionCancelWaitTimerMax;
                    mErosionCancelStatus = nErosionEnemySmall::EROSION_SMALL_STATUS_CANCEL;
                }
                if (getErosionCurrentLevel() == nErosionEnemyBase::EROSION_LEVEL_1) {
                    reqOnSyncFlag(0x200000ul);
                }
                updateErosionMode();
            } else {
                if (getErosionCancelStatus() == nErosionEnemySmall::EROSION_SMALL_STATUS_CANCEL) {
                    f32 t1 = sWorkRate::getInstance()->calc(3u);
                    mErosionCancelTimer = mErosionCancelTimer - t1;
                    if (0.0f >= mErosionCancelTimer) {
                        mErosionCancelTimer = mErosionCancelTimerMax;
                        mErosionCancelStatus = nErosionEnemySmall::EROSION_SMALL_STATUS_NORMAL;
                    }
                    if (getErosionCurrentLevel() == nErosionEnemyBase::EROSION_LEVEL_1) {
                        reqOnSyncFlag(0x200000ul);
                    }
                    updateErosionMode();
                } else {
                    if (getErosionCurrentLevel() == nErosionEnemyBase::EROSION_LEVEL_1) {
                        reqOnSyncFlag(0x200000ul);
                    }
                    updateErosionMode();
                }
            }
        } else {
            if (getErosionCurrentLevel() == nErosionEnemyBase::EROSION_LEVEL_1) {
                reqOnSyncFlag(0x200000ul);
            }
            updateErosionMode();
        }
    } else {
        if (getErosionCurrentLevel() == nErosionEnemyBase::EROSION_LEVEL_1) {
            reqOnSyncFlag(0x200000ul);
        }
        updateErosionMode();
    }
}

void cpErosionEnemySmall::checkReciveMsg() {
    if (mpEnemy->isMaster()) {
        return;
    }
    nErosionEnemyBase::EROSION_LEVEL level = getErosionCurrentLevel();
    bool t0 = cContextInterface::isCustomWork(mpEnemy->mContextInterface.mpContextInstance, mpEnemy->mContextInterface.mpContextCharacter, static_cast<u16>(2048));
    if (level != nErosionEnemyBase::EROSION_LEVEL_NONE) {
        if (!t0) {
            reqChangeErosionCurrentLevel(nErosionEnemyBase::EROSION_LEVEL_NONE, getErosionCurrentLevel(), false, true);
        }
    } else {
        if (t0) {
            reqChangeErosionCurrentLevel(nErosionEnemyBase::EROSION_LEVEL_1, getErosionCurrentLevel(), false, true);
        }
    }
}

void cpErosionEnemySmall::updateErosionMode() {
    if (getErosionSmallMode() == nErosionEnemySmall::EROSION_SMALL_MODE_SOURCE) {
        if (getErosionCurrentLevel() == nErosionEnemyBase::EROSION_LEVEL_NONE) {
            if (mpEnemy->isMaster()) {
                if (!isErosionCancelStatus(true)) {
                    reqChangeErosionCurrentLevel(nErosionEnemyBase::EROSION_LEVEL_1, getErosionCurrentLevel(), false, false);
                }
            }
        }
    } else {
        if (getErosionSmallMode() == nErosionEnemySmall::EROSION_SMALL_MODE_NORMAL) {
            if (mpEnemy->getThinkMode() == 1) {
                if (!mpEnemy->isReturnTerritoryFlag()) {
                    if (getErosionCurrentLevel() != nErosionEnemyBase::EROSION_LEVEL_NONE) {
                        if (0.0f >= mErosionActiveTimer) {
                            if (mpEnemy->isMaster()) {
                                reqChangeErosionCurrentLevel(nErosionEnemyBase::EROSION_LEVEL_NONE, getErosionCurrentLevel(), false, false);
                            } else {
                                mErosionActiveTimer = 0.1f;
                            }
                        }
                    }
                }
            }
        }
    }
}

void cpErosionEnemySmall::updateEfcHandle() {
    this->cpErosionEnemyBase::updateEfcHandle();
}

void cpErosionEnemySmall::setErosionSmallInfoRes(rErosionSmallInfoRes* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpErosionSmallInfoRes != nullptr) {
        mpErosionSmallInfoRes->release();
        mpErosionSmallInfoRes = nullptr;
    }
    mpErosionSmallInfoRes = pRes;
    pRes->addRef();
    if (mpErosionSmallInfoRes->getDataNum() == 0) {
        return;
    }
    const cErosionSmallInfoRes* pData = pRes->getData(0u);
    if (pData == nullptr) {
        return;
    }
    f32 t0 = pData->getCancelWaitTimer();
    mErosionCancelWaitTimerMax = t0;
    mErosionCancelWaitTimer = mErosionCancelWaitTimerMax;
    mErosionCancelTimerMax = pData->getCancelTimer() - t0;
    if (1.1920929e-7f >= mErosionCancelTimerMax) {
        mErosionCancelTimerMax = 300.0f;
    }
}

f32 cpErosionEnemySmall::getEnemyErosionScaleRate() const {
    return mErosionScaleRate;
}

bool cpErosionEnemySmall::callbackErosionCancel(cHitInfoAfter* pHitInfo) {
    if (this->cpErosionEnemyBase::callbackErosionCancel(pHitInfo)) {
        if (mErosionCancelStatus == nErosionEnemySmall::EROSION_SMALL_STATUS_NORMAL) {
            mErosionCancelStatus = nErosionEnemySmall::EROSION_SMALL_STATUS_CANCEL_WAIT;
            mErosionCancelTimer = mErosionCancelTimerMax;
            mErosionCancelWaitTimer = mErosionCancelWaitTimerMax;
        }
        return true;
    } else {
        return false;
    }
}

bool cpErosionEnemySmall::isErosionCancelStatus(bool isCheckOcdCnacel) const {
    if (!this->cpErosionEnemyBase::isErosionCancelStatus(isCheckOcdCnacel)) {
        return mErosionCancelStatus != nErosionEnemySmall::EROSION_SMALL_STATUS_NORMAL;
    } else {
        return true;
    }
}

void cpErosionEnemySmall::callbackChangeErosionCurrentLevel(nErosionEnemyBase::EROSION_LEVEL level, nErosionEnemyBase::EROSION_LEVEL oldLevel, bool initSet) {
    cpErosionEnemyBase::callbackChangeErosionCurrentLevel(level, oldLevel, initSet);
    changeErosionLevelEffect(level, oldLevel, initSet);
    changeErosionLevelCollision(level, oldLevel, false);
    changeErosionLevelSound(level, oldLevel, initSet);
    reqChangeErosionRealLevel(level, oldLevel, initSet, false);
    if (mpEnemy->isMaster()) {
        if (level == nErosionEnemyBase::EROSION_LEVEL_NONE) {
            mpEnemy->mContextInterface.subCustomWork(0x800);
        } else {
            mpEnemy->mContextInterface.addCustomWork(0x800);
        }
    }
    if (level != nErosionEnemyBase::EROSION_LEVEL_NONE) {
        if (getErosionCancelStatus() != nErosionEnemySmall::EROSION_SMALL_STATUS_NORMAL) {
            setErosionCancelStatus(nErosionEnemySmall::EROSION_SMALL_STATUS_NORMAL);
            mErosionCancelTimer = mErosionCancelTimerMax;
            mErosionCancelWaitTimer = mErosionCancelWaitTimerMax;
        }
        cpShakeCtrl* pCpShakeCtrl = mpEnemy->mpShakeCtrl;
        if (pCpShakeCtrl != nullptr) {
            pCpShakeCtrl->shake(1, mpEnemy->getWorldMatrix(-1).m[2], 0);
        }
    }
    mpEnemy->callbackChangeErosionCurrentLevel(level, oldLevel);
    mErosionActiveTimer = mErosionActiveTimerMax;
}

void cpErosionEnemySmall::changeErosionLevelCollision(nErosionEnemyBase::EROSION_LEVEL level, nErosionEnemyBase::EROSION_LEVEL oldLevel, bool initSet) {
    killErosionLinpunNode();
    if (mpErosionCheckNode != nullptr) {
        mpEnemy->getObjCollisionPtr()->killNode(mpErosionCheckNode);
    }
    mpErosionCheckNode = nullptr;
    if (level == nErosionEnemyBase::EROSION_LEVEL_1) {
        cpObjCollisionBase* t0 = mpEnemy->getObjCollisionPtr();
        mpErosionLinpunNode = t0->createNodeFromIndex(nErosionEnemyBase::getErosionColBank(static_cast<uDDOModel*>(mpEnemy)), 1, false, 0xFFFFFFFFu);
        cpObjCollisionBase* t1 = mpEnemy->getObjCollisionPtr();
        mpErosionCheckNode = t1->createNodeFromIndex(nErosionEnemyBase::getErosionColBank(static_cast<uDDOModel*>(mpEnemy)), 3, false, 0xFFFFFFFFu);
        if (!mpEnemy->uDDOModel::mIsHumanEnemy) {
            mpEnemy->getObjCollisionPtr()->setAttackParam(mpErosionAttackParamRes[level], 1u);
        }
    } else {
        if (!mpEnemy->uDDOModel::mIsHumanEnemy) {
            mpEnemy->getObjCollisionPtr()->setAttackParam(mpErosionAttackParamRes[level], 1u);
        }
    }
}

void cpErosionEnemySmall::changeErosionLevelSound(nErosionEnemyBase::EROSION_LEVEL level, nErosionEnemyBase::EROSION_LEVEL oldLevel, bool initSet) {
    if (oldLevel == nErosionEnemyBase::EROSION_LEVEL_NONE) {
        if (level != nErosionEnemyBase::EROSION_LEVEL_NONE) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(getErosionSoundRes(), 360u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), 1);
            if (!initSet) {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(getErosionSoundRes(), 361u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), 1);
            }
        }
    } else {
        if (level == nErosionEnemyBase::EROSION_LEVEL_NONE) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(getErosionSoundRes(), 505u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), 1);
            if (mpEnemy->isDead()) {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(getErosionSoundRes(), 508u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), 1);
            } else {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(getErosionSoundRes(), 507u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), 1);
            }
            if (!initSet) {
                if (!mpEnemy->isDead()) {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(getErosionSoundRes(), 506u, static_cast<MtObject*>(mpEnemy), static_cast<const uCoord*>(mpEnemy), 1);
                }
            }
        }
    }
}

void cpErosionEnemySmall::callbackChangeErosionRealLevel(nErosionEnemyBase::EROSION_LEVEL level, nErosionEnemyBase::EROSION_LEVEL oldLevel, bool initSet) {
    this->cpErosionEnemyBase::callbackChangeErosionRealLevel(level, oldLevel, initSet);
    mpEnemy->callbackChangeErosionRealLevel(level, oldLevel);
}

bool cpErosionEnemySmall::isErosionRegionActiveAll() const {
    return getErosionRealLevel() != nErosionEnemyBase::EROSION_LEVEL_NONE;
}

void cpErosionEnemySmall::callbackChecked(cHitInfo* pHitInfo) {
    if (!mpEnemy->isMaster()) {
        return;
    }
    if (mpEnemy->getThinkMode() != 1) {
        return;
    }
    if (mpEnemy->isReturnTerritoryFlag()) {
        return;
    }
    if (pHitInfo->mpAtkNode == nullptr) {
        return;
    }
    if (pHitInfo->mpAtkNode->getCollNode() == nullptr) {
        return;
    }
    switch (static_cast<unsigned int>(pHitInfo->mpAtkNode->getCollNode()->mNodeID - 17)) {
        case 0:
        {
            activeteErosion();
            break;
        }
        case 1:
        {
            activeteErosion();
            break;
        }
        case 2:
        {
            activeteErosion();
            break;
        }
        case 3:
        {
            activeteErosion();
            break;
        }
        case 4:
        {
            activeteErosion();
            break;
        }
        case 6:
        {
            activeteErosion();
            break;
        }
        case 7:
        {
            activeteErosion();
            break;
        }
        case 8:
        {
            activeteErosion();
            break;
        }
        case 9:
        {
            activeteErosion();
            break;
        }
        case 10:
        {
            activeteErosion();
            break;
        }
        default:
        {
            break;
        }
    }
}

void cpErosionEnemySmall::activeteErosion() {
    nErosionEnemySmall::EROSION_SMALL_MODE t0 = mErosionSmallMode;
    nErosionEnemyBase::EROSION_LEVEL t1 = getErosionCurrentLevel();
    if (t0 != nErosionEnemySmall::EROSION_SMALL_MODE_NORMAL) {
        if (t1 == nErosionEnemyBase::EROSION_LEVEL_NONE) {
            if (mErosionCancelStatus != nErosionEnemySmall::EROSION_SMALL_STATUS_CANCEL_WAIT) {
                reqChangeErosionCurrentLevel(nErosionEnemyBase::EROSION_LEVEL_1, getErosionCurrentLevel(), false, false);
                if (mErosionCancelStatus == nErosionEnemySmall::EROSION_SMALL_STATUS_CANCEL) {
                    if (mErosionCancelTimer >= 30.0f) {
                        mErosionCancelTimer = 30.0f;
                    }
                }
            }
        }
    } else {
        if (t1 != nErosionEnemyBase::EROSION_LEVEL_NONE) {
            if (getErosionCancelStatus() == nErosionEnemySmall::EROSION_SMALL_STATUS_NORMAL) {
                mErosionActiveTimer = mErosionActiveTimerMax;
            }
        } else {
            if (getErosionCancelStatus() != nErosionEnemySmall::EROSION_SMALL_STATUS_CANCEL_WAIT) {
                reqChangeErosionCurrentLevel(nErosionEnemyBase::EROSION_LEVEL_1, getErosionCurrentLevel(), false, false);
                if (mErosionCancelStatus == nErosionEnemySmall::EROSION_SMALL_STATUS_CANCEL) {
                    if (mErosionCancelTimer >= 30.0f) {
                        mErosionCancelTimer = 30.0f;
                    }
                }
            }
        }
    }
}

MtObject* cpErosionSuperEnemySmall::MyDTI::newInstance() const {
    return new (16u) cpErosionSuperEnemySmall;
}

void* cpErosionSuperEnemySmall::operator new(size_t sz, u32 align) {
    return cpErosionSuperEnemySmall::getAllocator()->memAlloc(sz, align, cpErosionSuperEnemySmall::DTI.getID());
}

cpErosionSuperEnemySmall::cpErosionSuperEnemySmall() {
    mErosionSmallType = nErosionEnemySmall::EROSION_TYPE_SMALL_SUPER;
}

const MtDTI& cpErosionEnemySmall::getDTI() const {
    return cpErosionEnemySmall::DTI;
}

const MtDTI& cpErosionSuperEnemySmall::getDTI() const {
    return cpErosionSuperEnemySmall::DTI;
}

