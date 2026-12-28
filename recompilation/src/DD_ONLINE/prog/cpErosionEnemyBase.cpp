// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpErosionEnemyBase.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cDelegate.h"
#include "cHitInfoAfter.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpEffectStatusManager.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "../../generated/shared/nErosionEnemyBase.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nRegionStatus.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "rEffectProvider.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sObjCollision.h"
#include "uCharacter.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpErosionEnemyBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpErosionEnemyBase::MyDTI cpErosionEnemyBase::DTI("cpErosionEnemyBase", &::cpComponent::DTI, 168ul, 0u, 1u);

MtObject* cpErosionEnemyBase::MyDTI::newInstance() const {
    return nullptr;
}

cpErosionEnemyBase::cpErosionEnemyBase() {
    mpErosionLinpunNode = nullptr;
    mpEnemy = nullptr;
    mErosionCurrentLevel = nErosionEnemyBase::EROSION_LEVEL_NONE;
    mErosionStatus = nErosionEnemyBase::EROSION_STATUS_NORMAL;
    mErosionRealLevel = nErosionEnemyBase::EROSION_LEVEL_NONE;
    mpErosionSoundRes = nullptr;
    mLinpunEpvIndexNo = -1;
    mpErosionAttackParamRes[4] = nullptr;
    mpErosionAttackParamRes[3] = nullptr;
    mpErosionAttackParamRes[2] = nullptr;
    mpErosionAttackParamRes[1] = nullptr;
    mpErosionAttackParamRes[0] = nullptr;
    mIsErosionEnemy = false;
    mIsErosionEnemySmall = false;
    mIsErosionEnemySuper = false;
}

cpErosionEnemyBase::~cpErosionEnemyBase() {
}

void cpErosionEnemyBase::setup() {
    this->cpComponent::setup();
    uCharacter* t1 = mpEnemy;
    if (t1 == nullptr) {
        return;
    }
    t1->uDDOModel::before.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpErosionEnemyBase::before, "");
    t1->uDDOModel::update.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpErosionEnemyBase::update, "");
}

void cpErosionEnemyBase::kill() {
    if (mpErosionLinpunNode != nullptr) {
        mpEnemy->getObjCollisionPtr()->killNode(mpErosionLinpunNode);
    }
    mpErosionLinpunNode = nullptr;
    if (mpErosionAttackParamRes[0] != nullptr) {
        sObjCollision::getInstance()->releaseAttackParamTable(mpErosionAttackParamRes[0]);
        if (mpErosionAttackParamRes[0] != nullptr) {
            mpErosionAttackParamRes[0]->cResource::release();
            mpErosionAttackParamRes[0] = nullptr;
        }
    }
    if (mpErosionAttackParamRes[1] != nullptr) {
        sObjCollision::getInstance()->releaseAttackParamTable(mpErosionAttackParamRes[1]);
        if (mpErosionAttackParamRes[1] != nullptr) {
            mpErosionAttackParamRes[1]->cResource::release();
            mpErosionAttackParamRes[1] = nullptr;
        }
    }
    if (mpErosionAttackParamRes[2] != nullptr) {
        sObjCollision::getInstance()->releaseAttackParamTable(mpErosionAttackParamRes[2]);
        if (mpErosionAttackParamRes[2] != nullptr) {
            mpErosionAttackParamRes[2]->cResource::release();
            mpErosionAttackParamRes[2] = nullptr;
        }
    }
    if (mpErosionAttackParamRes[3] != nullptr) {
        sObjCollision::getInstance()->releaseAttackParamTable(mpErosionAttackParamRes[3]);
        if (mpErosionAttackParamRes[3] != nullptr) {
            mpErosionAttackParamRes[3]->cResource::release();
            mpErosionAttackParamRes[3] = nullptr;
        }
    }
    if (mpErosionAttackParamRes[4] != nullptr) {
        sObjCollision::getInstance()->releaseAttackParamTable(mpErosionAttackParamRes[4]);
        if (mpErosionAttackParamRes[4] != nullptr) {
            mpErosionAttackParamRes[4]->cResource::release();
            mpErosionAttackParamRes[4] = nullptr;
        }
    }
    if (mpErosionSoundRes != nullptr) {
        mpErosionSoundRes->release();
        mpErosionSoundRes = nullptr;
    }
}

void cpErosionEnemyBase::killErosionLinpunNode() {
    if (mpErosionLinpunNode != nullptr) {
        mpEnemy->getObjCollisionPtr()->killNode(mpErosionLinpunNode);
    }
    mpErosionLinpunNode = nullptr;
}

void cpErosionEnemyBase::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpEnemy = static_cast<uCharacter*>(pOwner);
}

void cpErosionEnemyBase::setupBeforeContext(bool initSet) {
    sEffect* t0 = sEffect::getInstance();
    if (mpEnemy->mpEffectProvider != nullptr) {
        mLinpunEpvIndexNo = static_cast<sEffectExt*>(t0)->getErosionScalesEpvIndex(mpEnemy->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_ORIGINAL));
    } else {
        mLinpunEpvIndexNo = static_cast<sEffectExt*>(t0)->getErosionScalesEpvIndex(static_cast<rEffectProvider*>(nullptr));
    }
}

void cpErosionEnemyBase::update() {
    if (getErosionStatus() == nErosionEnemyBase::EROSION_STATUS_CANCEL) {
        if (!isErosionCancelStatus(true)) {
            callbackChangeErosionCurrentLevel(mErosionRealLevel, mErosionCurrentLevel, false);
            mErosionStatus = nErosionEnemyBase::EROSION_STATUS_NORMAL;
        }
    } else {
        if (getErosionStatus() == nErosionEnemyBase::EROSION_STATUS_NORMAL) {
            if (isErosionCancelStatus(true)) {
                callbackChangeErosionCurrentLevel(nErosionEnemyBase::EROSION_LEVEL_NONE, mErosionCurrentLevel, false);
                mErosionStatus = nErosionEnemyBase::EROSION_STATUS_CANCEL;
            }
        }
    }
}

bool cpErosionEnemyBase::reqChangeErosionCurrentLevel(nErosionEnemyBase::EROSION_LEVEL level, nErosionEnemyBase::EROSION_LEVEL oldLevel, bool initSet, bool isForce) {
    if (!isForce) {
        if (mErosionStatus == nErosionEnemyBase::EROSION_STATUS_CANCEL) {
            return false;
        }
    }
    callbackChangeErosionCurrentLevel(level, oldLevel, initSet);
    return true;
}

nErosionEnemyBase::EROSION_LEVEL cpErosionEnemyBase::getErosionCurrentLevel() const {
    return mErosionCurrentLevel;
}

nErosionEnemyBase::EROSION_LEVEL cpErosionEnemyBase::getErosionRealLevel() const {
    return mErosionRealLevel;
}

void cpErosionEnemyBase::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpEnemy == nullptr) {
        return;
    }
    if (mpEnemy->isEnable()) {
        return;
    }
    mpEnemy = nullptr;
}

void cpErosionEnemyBase::updateEfcHandle() {
}

bool cpErosionEnemyBase::callbackErosionCancel(cHitInfoAfter* pHitInfo) {
    if (pHitInfo != nullptr) {
        if (pHitInfo->mCommonInfo.mpAttackParam != nullptr) {
            return pHitInfo->mCommonInfo.mpAttackParam->mAttackID != 19;
        } else {
            return true;
        }
    } else {
        return false;
    }
}

void cpErosionEnemyBase::setErosionSoundRes(rSoundRequest* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpErosionSoundRes != nullptr) {
        mpErosionSoundRes->release();
        mpErosionSoundRes = nullptr;
    }
    mpErosionSoundRes = pRes;
    pRes->addRef();
}

void cpErosionEnemyBase::setErosionAttackParam(rAttackParam* pRes, nErosionEnemyBase::EROSION_LEVEL level) {
    if (mpEnemy->uDDOModel::mIsHumanEnemy) {
        return;
    }
    if (pRes == nullptr) {
        return;
    }
    if (level <= 4) {
        if (mpErosionAttackParamRes[level] != nullptr) {
            sObjCollision::getInstance()->releaseAttackParamTable(mpErosionAttackParamRes[level]);
            if (mpErosionAttackParamRes[level] != nullptr) {
                mpErosionAttackParamRes[level]->cResource::release();
                mpErosionAttackParamRes[level] = nullptr;
            }
        }
        mpErosionAttackParamRes[level] = pRes;
        pRes->addRef();
        if (mpErosionAttackParamRes[level] != nullptr) {
            sObjCollision::getInstance()->registAttackParamTable(mpErosionAttackParamRes[level], true);
        }
    }
}

bool cpErosionEnemyBase::reqChangeErosionRealLevel(nErosionEnemyBase::EROSION_LEVEL level, nErosionEnemyBase::EROSION_LEVEL oldLevel, bool initSet, bool isForce) {
    callbackChangeErosionRealLevel(level, oldLevel, initSet);
    return true;
}

void cpErosionEnemyBase::callbackChangeErosionCurrentLevel(nErosionEnemyBase::EROSION_LEVEL level, nErosionEnemyBase::EROSION_LEVEL oldLevel, bool initSet) {
    mErosionCurrentLevel = level;
}

void cpErosionEnemyBase::callbackChangeErosionRealLevel(nErosionEnemyBase::EROSION_LEVEL level, nErosionEnemyBase::EROSION_LEVEL oldLevel, bool initSet) {
    mErosionRealLevel = level;
}

void cpErosionEnemyBase::reqSetSynchronizeEffect(u64 syncFlag, u32 endType, s32 indexNo, s32 elementNo, s32 JointNo, const MtVector3& offset) {
    if (mpEnemy->mpEffectStatusManager == nullptr || mpEnemy->mpEffectProvider == nullptr) {
        return;
    }
    rEffectProvider* pEPV = getErosionEpv();
    if (pEPV == nullptr) {
        return;
    }
    sEffectExt::EfcParam param;
    param.setParent(mpEnemy, -1);
    mpEnemy->mpEffectStatusManager->setSynchronizeEffect(syncFlag, static_cast<sEffectExt::EFC_END_TYPE>(endType), pEPV, indexNo, elementNo, param, mpEnemy);
    mpEnemy->mpEffectStatusManager->onSyncFlag(syncFlag);
}

void cpErosionEnemyBase::reqOnSyncFlag(u64 syncFlag) {
    if (mpEnemy->mpEffectStatusManager == nullptr) {
        return;
    }
    mpEnemy->mpEffectStatusManager->mSyncFlag = syncFlag | mpEnemy->mpEffectStatusManager->mSyncFlag;
}

void cpErosionEnemyBase::reqEndSynchronizeEffect(s32 indexNo, s32 elementNo) {
    if (mpEnemy->mpEffectStatusManager == nullptr) {
        return;
    }
    mpEnemy->mpEffectStatusManager->endEffect(indexNo, elementNo);
}

bool cpErosionEnemyBase::isErosionCancelStatus(bool isCheckOcdCnacel) const {
    if (!mpEnemy->isMoveFreeze()) {
        if (isCheckOcdCnacel) {
            if ((mpEnemy->getOcdCtrlPtr() != nullptr) && mpEnemy->getOcdCtrlPtr()->isOcdActive(16386u)) {
                return true;
            }
        }
        if (mpEnemy->uDDOModel::mIsEnemy && ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpEnemy) + 10088)) != 0)) {
            return true;
        }
        return mpEnemy->isDead();
    } else {
        return true;
    }
}

const MtDTI& cpErosionEnemyBase::getDTI() const {
    return cpErosionEnemyBase::DTI;
}

bool cpErosionEnemyBase::isEnableErosionRegenerate() const {
    return false;
}

bool cpErosionEnemyBase::isErosionRegionActive(nRegionStatus::P_REGION_CATEGORY category) const {
    return false;
}

bool cpErosionEnemyBase::isErosionRegionActiveAll() const {
    return false;
}

