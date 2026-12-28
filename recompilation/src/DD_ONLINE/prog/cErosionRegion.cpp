// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cErosionRegion.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cUnit.h"
#include "cpErosionEnemy.h"
#include "cpErosionEnemyBase.h"
#include "cpShlShotCtrl.h"
#include "cpStatusChange.h"
#include "../../generated/shared/nErosionEnemy.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nRegionStatus.h"
#include "../../generated/shared/nSound.constants.h"
#include "rErosionRegion.h"
#include "rErosionRegionScaleChange.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uCharacter.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cErosionRegion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cErosionRegion::MyDTI cErosionRegion::DTI("cErosionRegion", &::MtObject::DTI, 112ul, 0u, 0u);

MtObject* cErosionRegion::MyDTI::newInstance() const {
    return new (16u) cErosionRegion;
}

cErosionRegion::cErosionRegion() {
    mRegionNo = nRegionStatus::P_REGION_INVALID;
    mIsSeted = false;
    mErosionMode = nErosionEnemy::EROSION_MODE_NONE;
    mChangeStateReq = CHANGE_STATE_REQ_NONE;
    mInitState = nErosionEnemy::EROSION_REGION_INIT_STATE_NONE;
    mpEnemy = nullptr;
    mpErosionEnemy = nullptr;
}

void cErosionRegion::updatePtr() {
    if (mpEnemy == nullptr) {
        return;
    }
    if (mpEnemy->isEnable()) {
        return;
    }
    mpEnemy = nullptr;
}

void cErosionRegion::setErosionRes(const cErosionRegionRes& data) {
    mErosionRegionRes.copyParam(data);
    mErosionMode = nErosionEnemy::EROSION_MODE_WAIT;
    mIsSeted = true;
}

void cErosionRegion::setParentRegionNo(nRegionStatus::P_REGION_TYPE regionNo) {
    mRegionNo = regionNo;
}

void cErosionRegion::setErosionOwner(uCharacter* pEnemy, cpErosionEnemy* pCpErosionEnemy) {
    mpEnemy = static_cast<uEnemy*>(pEnemy);
    mpErosionEnemy = pCpErosionEnemy;
}

bool cErosionRegion::isInvalid() const {
    return !mIsSeted;
}

nRegionStatus::P_REGION_CATEGORY cErosionRegion::getRegionCategory() const {
    return static_cast<nRegionStatus::P_REGION_CATEGORY>(mErosionRegionRes.getRegionCategory());
}

nRegionStatus::P_REGION_TYPE cErosionRegion::getRegionNo() const {
    return mRegionNo;
}

void cErosionRegion::setupContextErosion(bool recvFlag, bool initSet) {
    if (initSet) {
        if (mInitState != nErosionEnemy::EROSION_REGION_INIT_STATE_INACTIVE) {
            if (mpErosionEnemy->mErosionInitType == nErosionEnemy::EROSION_INIT_ZERO) {
                changeStateBreak(!recvFlag);
            } else {
                changeStateGenerate(!recvFlag);
            }
        } else {
            changeStateBreak(!recvFlag);
        }
    } else {
        if (mpEnemy->isDead(static_cast<u32>(mRegionNo))) {
            changeStateBreak(!recvFlag);
        } else {
            changeStateGenerate(!recvFlag);
        }
    }
}

void cErosionRegion::changeStateBreak(bool isSetup) {
    mErosionMode = nErosionEnemy::EROSION_MODE_WAIT;
    cpStatusChange* pCpStatusChange = mpEnemy->getStatusChangePtr();
    if (pCpStatusChange == nullptr) {
        return;
    }
    if (!mpEnemy->isMaster()) {
        return;
    }
    switch (static_cast<unsigned int>(mErosionRegionRes.getRegionCategory() - 1)) {
        case 0:
        {
            pCpStatusChange->changeCollisionBitProg(33u, false, !isSetup);
            pCpStatusChange->changeCollisionBitProg(32u, true, !isSetup);
            pCpStatusChange->changeMontageBitProg(40u, false, !isSetup);
            break;
        }
        case 1:
        {
            pCpStatusChange->changeCollisionBitProg(35u, false, !isSetup);
            pCpStatusChange->changeCollisionBitProg(34u, true, !isSetup);
            pCpStatusChange->changeMontageBitProg(41u, false, !isSetup);
            break;
        }
        case 2:
        {
            pCpStatusChange->changeCollisionBitProg(37u, false, !isSetup);
            pCpStatusChange->changeCollisionBitProg(36u, true, !isSetup);
            pCpStatusChange->changeMontageBitProg(42u, false, !isSetup);
            break;
        }
        case 3:
        {
            pCpStatusChange->changeCollisionBitProg(39u, false, !isSetup);
            pCpStatusChange->changeCollisionBitProg(38u, true, !isSetup);
            pCpStatusChange->changeMontageBitProg(43u, false, !isSetup);
            break;
        }
        default:
        {
            break;
        }
    }
}

void cErosionRegion::changeStateGenerate(bool isSetup) {
    mErosionMode = nErosionEnemy::EROSION_MODE_ACTIVE;
    cpStatusChange* pCpStatusChange = mpEnemy->getStatusChangePtr();
    if (pCpStatusChange == nullptr) {
        return;
    }
    if (!mpEnemy->isMaster()) {
        return;
    }
    switch (static_cast<unsigned int>(mErosionRegionRes.getRegionCategory() - 1)) {
        case 0:
        {
            pCpStatusChange->changeCollisionBitProg(33u, true, !isSetup);
            pCpStatusChange->changeCollisionBitProg(32u, false, !isSetup);
            pCpStatusChange->changeMontageBitProg(40u, true, !isSetup);
            break;
        }
        case 1:
        {
            pCpStatusChange->changeCollisionBitProg(35u, true, !isSetup);
            pCpStatusChange->changeCollisionBitProg(34u, false, !isSetup);
            pCpStatusChange->changeMontageBitProg(41u, true, !isSetup);
            break;
        }
        case 2:
        {
            pCpStatusChange->changeCollisionBitProg(37u, true, !isSetup);
            pCpStatusChange->changeCollisionBitProg(36u, false, !isSetup);
            pCpStatusChange->changeMontageBitProg(42u, true, !isSetup);
            break;
        }
        case 3:
        {
            pCpStatusChange->changeCollisionBitProg(39u, true, !isSetup);
            pCpStatusChange->changeCollisionBitProg(38u, false, !isSetup);
            pCpStatusChange->changeMontageBitProg(43u, true, !isSetup);
            break;
        }
        default:
        {
            break;
        }
    }
}

bool cErosionRegion::isActiveErosion() const {
    return mErosionMode == nErosionEnemy::EROSION_MODE_ACTIVE;
}

bool cErosionRegion::isRegenerate() const {
    return mErosionMode != nErosionEnemy::EROSION_MODE_ACTIVE;
}

bool cErosionRegion::isEnableBreak() const {
    return mErosionMode == nErosionEnemy::EROSION_MODE_ACTIVE;
}

void cErosionRegion::regenerateErosion() {
    setChangeStateReq(CHANGE_STATE_REQ_GENERATE);
    s32 shlMinIndexJoint = 1;
    if (mErosionRegionRes.getBreakShlIndex() != 0) {
        cpShlShotCtrl::cShlShotReqInfo info;
        info.mShotGroup = 2;
        info.mShotIndex = mErosionRegionRes.getGenerateShlIndex();
        info.mIsConst = true;
        info.mConstJoint = mErosionRegionRes.getJointNo();
        info.mConstUId = mpEnemy->getUnitParam();
        mpEnemy->getShlShotCtrlPtr()->requestShotShell(info, false);
        shlMinIndexJoint = mErosionRegionRes.getJointNo();
    }
    if (mErosionRegionRes.getBreakShlIndex2() != 0) {
        cpShlShotCtrl::cShlShotReqInfo info;
        info.mShotGroup = 2;
        info.mShotIndex = mErosionRegionRes.getGenerateShlIndex2();
        info.mIsConst = true;
        info.mConstJoint = mErosionRegionRes.getJointNo2();
        info.mConstUId = mpEnemy->getUnitParam();
        mpEnemy->getShlShotCtrlPtr()->requestShotShell(info, false);
        shlMinIndexJoint = mErosionRegionRes.getJointNo2();
    }
    if (mErosionRegionRes.getBreakShlIndex3() != 0) {
        cpShlShotCtrl::cShlShotReqInfo info;
        info.mShotGroup = 2;
        info.mShotIndex = mErosionRegionRes.getGenerateShlIndex3();
        info.mIsConst = true;
        info.mConstJoint = mErosionRegionRes.getJointNo3();
        info.mConstUId = mpEnemy->getUnitParam();
        mpEnemy->getShlShotCtrlPtr()->requestShotShell(info, false);
        shlMinIndexJoint = mErosionRegionRes.getJointNo3();
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpErosionEnemy->getErosionSoundRes(), 361u, mpEnemy, mpEnemy, shlMinIndexJoint);
    u32 effectTypeOffset = 0;
    switch (getRegionCategory()) {
    case nRegionStatus::P_REGION_CATEGORY_EROSION_1:
        effectTypeOffset = 0;
        break;
    case nRegionStatus::P_REGION_CATEGORY_EROSION_2:
        effectTypeOffset = 1;
        break;
    case nRegionStatus::P_REGION_CATEGORY_EROSION_3:
        effectTypeOffset = 2;
        break;
    case nRegionStatus::P_REGION_CATEGORY_EROSION_4:
        effectTypeOffset = 3;
        break;
    default:
        break;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->setErosionPartsRegenerateEffect(mpEnemy, effectTypeOffset, nullptr);
    rErosionRegionScaleChange* pScaleRes = mpErosionEnemy->getErosionScaleChangeRes();
    if (pScaleRes != nullptr && mErosionRegionRes.getScaleChangeType() != 0) {
        const cErosionRegionScaleChange* pData = pScaleRes->getData(mErosionRegionRes.getScaleChangeType());
        if (pData != nullptr) {
            if (mErosionRegionRes.getScaleJointNo() != -1) {
                const MtVector3& initScale = pData->getInitScale();
                MtVector3 endScale(1.0f, 1.0f, 1.0f);
                mpEnemy->setStatusChangeCnsBoneScale(0, mErosionRegionRes.getScaleJointNo(), initScale, endScale, pData->getChangeFrame());
            }
            if (mErosionRegionRes.getScaleJointNo2() != -1) {
                const MtVector3& initScale = pData->getInitScale();
                MtVector3 endScale(1.0f, 1.0f, 1.0f);
                mpEnemy->setStatusChangeCnsBoneScale(0, mErosionRegionRes.getScaleJointNo2(), initScale, endScale, pData->getChangeFrame());
            }
        }
    }
}

void cErosionRegion::breakErosion() {
    setChangeStateReq(CHANGE_STATE_REQ_BREAK);
    s32 shlMinIndexJoint = 1;
    if (mErosionRegionRes.getBreakShlIndex() != 0) {
        cpShlShotCtrl::cShlShotReqInfo info;
        info.mShotGroup = 2;
        info.mShotIndex = mErosionRegionRes.getBreakShlIndex();
        info.mIsConst = true;
        info.mConstJoint = mErosionRegionRes.getJointNo();
        info.mConstUId = mpEnemy->getUnitParam();
        mpEnemy->getShlShotCtrlPtr()->requestShotShell(info, false);
        shlMinIndexJoint = mErosionRegionRes.getJointNo();
    }
    if (mErosionRegionRes.getBreakShlIndex2() != 0) {
        cpShlShotCtrl::cShlShotReqInfo info;
        info.mShotGroup = 2;
        info.mShotIndex = mErosionRegionRes.getBreakShlIndex2();
        info.mIsConst = true;
        info.mConstJoint = mErosionRegionRes.getJointNo2();
        info.mConstUId = mpEnemy->getUnitParam();
        mpEnemy->getShlShotCtrlPtr()->requestShotShell(info, false);
        shlMinIndexJoint = mErosionRegionRes.getJointNo();
    }
    if (mErosionRegionRes.getBreakShlIndex3() != 0) {
        cpShlShotCtrl::cShlShotReqInfo info;
        info.mShotGroup = 2;
        info.mShotIndex = mErosionRegionRes.getBreakShlIndex3();
        info.mIsConst = true;
        info.mConstJoint = mErosionRegionRes.getJointNo3();
        info.mConstUId = mpEnemy->getUnitParam();
        mpEnemy->getShlShotCtrlPtr()->requestShotShell(info, false);
        shlMinIndexJoint = mErosionRegionRes.getJointNo();
    }
    u32 effectTypeOffset = 0;
    switch (getRegionCategory()) {
    case nRegionStatus::P_REGION_CATEGORY_EROSION_1:
        effectTypeOffset = 0;
        break;
    case nRegionStatus::P_REGION_CATEGORY_EROSION_2:
        effectTypeOffset = 1;
        break;
    case nRegionStatus::P_REGION_CATEGORY_EROSION_3:
        effectTypeOffset = 2;
        break;
    case nRegionStatus::P_REGION_CATEGORY_EROSION_4:
        effectTypeOffset = 3;
        break;
    default:
        break;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->setErosionPartsBreakEffect(mpEnemy, effectTypeOffset, nullptr);
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpErosionEnemy->getErosionSoundRes(), 506u, mpEnemy, mpEnemy, shlMinIndexJoint);
}

void cErosionRegion::beforeErosionRegion() {
    if (mChangeStateReq == CHANGE_STATE_REQ_GENERATE) {
        changeStateGenerate(false);
    } else {
        if (mChangeStateReq == CHANGE_STATE_REQ_BREAK) {
            changeStateBreak(false);
        }
    }
    mChangeStateReq = CHANGE_STATE_REQ_NONE;
}

void cErosionRegion::updateErosionRegion() {
}

const MtDTI& cErosionRegion::getDTI() const {
    return cErosionRegion::DTI;
}

