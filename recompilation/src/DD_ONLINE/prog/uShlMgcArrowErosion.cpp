// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uShlMgcArrowErosion.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "cChildRegionStatus.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "../../XFramework/cUnit.h"
#include "cpCorePointCtrl.h"
#include "cpHpDamageCtrl.h"
#include "cpLockOn.h"
#include "cpObjCollision.h"
#include "cpShlShotCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sLockOnManager.h"
#include "sSetManager.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uShlBase.h"
#include "uShlHoming.h"
#include "uShlSpeed.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cShlParamConstErosion::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamConstErosion::DTI)->memFree(p_addr);
}

inline void cShlParamMgcArrowErosion::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamMgcArrowErosion::DTI)->memFree(p_addr);
}

inline void cShlParamMgcArrowErosionCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamMgcArrowErosionCtrl::DTI)->memFree(p_addr);
}

MtObject* uShlMgcArrowErosion::MyDTI::newInstance() const {
    return new (16u) uShlMgcArrowErosion;
}

MtObject* cShlParamMgcArrowErosion::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cShlParamMgcArrowErosion::DTI)->memAlloc(sizeof(cShlParamMgcArrowErosion), 16u, cShlParamMgcArrowErosion::DTI.getID())) cShlParamMgcArrowErosion;
}

MtObject* uShlMgcArrowErosionCtrl::MyDTI::newInstance() const {
    return new (16u) uShlMgcArrowErosionCtrl;
}

MtObject* cShlParamMgcArrowErosionCtrl::MyDTI::newInstance() const {
    return new (16u) cShlParamMgcArrowErosionCtrl;
}

MtObject* uShlConstErosion::MyDTI::newInstance() const {
    return new (16u) uShlConstErosion;
}

MtObject* cShlParamConstErosion::MyDTI::newInstance() const {
    return new (16u) cShlParamConstErosion;
}

void uShlMgcArrowErosionCtrl::setup() {
    this->uShlBase::setup();
    mErosionRno = 1;
}

void uShlMgcArrowErosionCtrl::updateSub() {
    // Approximate from the ELF
    this->uShlBase::updateSub();
    if (isMaster()) {
        bool flg_kill = false;
        moveErosionCtrl(flg_kill);
        if (flg_kill) {
            requestKill();
        }
    } else {
        requestKill();
    }
}

__attribute__((weak)) void uShlMgcArrowErosionCtrl::moveErosionCtrl(bool& is_dead) {
    DDON_STUB("uShlMgcArrowErosionCtrl::moveErosionCtrl")
    /* stub */
}

void uShlMgcArrowErosionCtrl::updatePtr() {
    this->uShlBase::updatePtr();
    if (mpShlChild == nullptr) {
        return;
    }
    if (mpShlChild->isEnable()) {
        return;
    }
    mpShlChild = nullptr;
}

void uShlMgcArrowErosionCtrl::moveAfter() {
    this->uShlBase::moveAfter();
    if (!isMaster()) {
        return;
    }
    if (mErosionRno != 2) {
        return;
    }
    if (!mReqErosionInfo.mIsActive) {
        return;
    }
    mNowErosionInfo.mIsActive = true;
    mNowErosionInfo.mLockedOnNum = mReqErosionInfo.mLockedOnNum;
    mNowErosionInfo.mLockOnIndex[0] = mReqErosionInfo.mLockOnIndex[0];
    mNowErosionInfo.mTargetUID = mReqErosionInfo.mTargetUID;
    mNowErosionJnt = mReqErosionJnt;
    mReqErosionInfo.mLockOnIndex[9] = -1;
    mReqErosionInfo.mLockOnIndex[7] = -1;
    mReqErosionInfo.mLockOnIndex[8] = -1;
    mReqErosionInfo.mLockOnIndex[5] = -1;
    mReqErosionInfo.mLockOnIndex[6] = -1;
    mReqErosionInfo.mLockOnIndex[3] = -1;
    mReqErosionInfo.mLockOnIndex[4] = -1;
    mReqErosionInfo.mLockOnIndex[1] = -1;
    mReqErosionInfo.mLockOnIndex[2] = -1;
    mReqErosionInfo.mTargetUID = 0xFFFFFFFF;
    mReqErosionInfo.mLockOnIndex[0] = -1;
    mReqErosionInfo.mLockedOnNum = 0;
    mReqErosionInfo.mIsActive = false;
    mReqErosionJnt = -1;
}

s32 uShlMgcArrowErosionCtrl::getNowTargetNextLockOnID(s32& Jnt) {
    uDDOModel* pModel = static_cast<uDDOModel*>(sSetManager::getInstance()->getLayoutUnit(mNowErosionInfo.mTargetUID));
    if (pModel == nullptr) {
        return -1;
    }
    if (!pModel->isEnemy()) {
        return -1;
    }
    uEnemy* pEnemy = static_cast<uEnemy*>(pModel);
    nEnemy::ENEMY_BODY_SIZE size = pEnemy->getBodySize();
    if (size == nEnemy::SIZE_SMALL) {
        return -1;
    }
    const cShlParamMgcArrowErosionCtrl* pParam = getShlParam();
    if (pParam == nullptr) {
        return -1;
    }
    u32 index = 0;
    u32 count = 0;
    for (u32 i = 0; i < 10; i++) {
        if (!mErosionInfo[i].mIsActive) {
            continue;
        }
        if (mErosionInfo[i].mTargetUID != mNowErosionInfo.mTargetUID) {
            continue;
        }
        count += mErosionInfo[i].mLockedOnNum;
        index = i;
    }
    if (pParam->mErosionMaxCountForSameTarget <= count) {
        return -1;
    }
    MtTypedArray<cpLockOn::cLockOnTarget> arr;
    MtTypedArray<cpLockOn::cLockOnTarget> arrCorePoint;
    if (!sLockOnManager::getInstance()->getAllLockOnTarget(pModel, arr)) {
        return -1;
    }
    for (u32 i = 0; i < mErosionInfo[index].mLockedOnNum; i++) {
        s32 objId = mErosionInfo[index].mLockOnIndex[i];
        for (u32 j = 0; j < arr.length(); j++) {
            cpLockOn::cLockOnTarget* pTmp = arr.at(j);
            if (pTmp == nullptr) {
                continue;
            }
            if (objId == pTmp->mObjectID) {
                arr.erase(j);
                break;
            }
        }
    }
    if (arr.length() == 0) {
        return -1;
    }
    cpHpDamageCtrl* pCpHp = pModel->getHpDamageCtrlPtr();
    cpCorePointCtrl* pCore = pEnemy->mpCorePointCtrl;
    u32 regionNum = pCpHp->getChildRegionNum();
    for (u32 i = 0; i < regionNum; i++) {
        const cChildRegionStatus* pRegion = pCpHp->getChildRegion(i);
        if (pRegion == nullptr) {
            continue;
        }
        if (!pCore->isCorePointActive(pRegion->mNo, nRegionStatus::CORE_POINT_TYPE_CORE_POINT)) {
            continue;
        }
        s32 jnt = pRegion->mCoreJointNo;
        for (u32 j = 0; j < arr.length(); j++) {
            cpLockOn::cLockOnTarget* pTmp = arr.at(j);
            if (pTmp == nullptr) {
                continue;
            }
            if (pTmp->mJntNo != jnt) {
                continue;
            }
            arrCorePoint.add(pTmp);
        }
    }
    u32 lengthCore = arrCorePoint.length();
    if (lengthCore == 0) {
        cpLockOn::cLockOnTarget* pTmp = arr.at(MtRandom::getInstance().randomU32() % arr.length());
        if (pTmp != nullptr) {
            Jnt = pTmp->mJntNo;
            return pTmp->mObjectID;
        }
    } else {
        cpLockOn::cLockOnTarget* pTmp = arrCorePoint.at(MtRandom::getInstance().randomU32() % lengthCore);
        if (pTmp != nullptr) {
            Jnt = pTmp->mJntNo;
            return pTmp->mObjectID;
        }
    }
    return -1;
}

bool uShlMgcArrowErosionCtrl::searchFunc(cpLockOn::cLockOnTarget* pLockOnTarget) {
    if (pLockOnTarget == nullptr) {
        return false;
    }
    uDDOModel* pTargetModel = pLockOnTarget->getDDOModelOwner();
    if (pTargetModel == nullptr) {
        return false;
    }
    u32 uid = pTargetModel->getUnitParam();
    const cShlParamMgcArrowErosionCtrl* pParam = getShlParam();
    if (pParam == nullptr) {
        return false;
    }
    if (mNowErosionInfo.mTargetUID == uid) {
        return false;
    }
    u32 max_count = 1;
    if (pTargetModel->isEnemy()) {
        uEnemy* pEnemy = static_cast<uEnemy*>(pTargetModel);
        nEnemy::ENEMY_BODY_SIZE size = pEnemy->getBodySize();
        if (size != nEnemy::SIZE_SMALL) {
            max_count = pParam->mErosionMaxCountForSameTarget;
        }
    }
    for (u32 i = 0; i < 10; i++) {
        if (!mErosionInfo[i].mIsActive) {
            continue;
        }
        if (mErosionInfo[i].mTargetUID != uid) {
            continue;
        }
        if (mErosionInfo[i].mLockedOnNum >= max_count) {
            return false;
        }
        for (u32 j = 0; j < mErosionInfo[i].mLockedOnNum; j++) {
            if (pLockOnTarget->mObjectID == mErosionInfo[i].mLockOnIndex[j]) {
                return false;
            }
        }
    }
    return true;
}

static auto ddon_emit_0x01b1e570 __attribute__((used)) = &uShlMgcArrowErosionCtrl::searchFuncAttack;

void cShlParamMgcArrowErosionCtrl::createProperty(MtPropertyList& s) {
    this->cShlParamBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mShlNoShoot", &mShlNoShoot, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShlNoErosionNext", &mShlNoErosionNext, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShlNoErosionNextSameTarget", &mShlNoErosionNextSameTarget, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSearchDistance", &mSearchDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mErosionMaxCountForSameTarget", &mErosionMaxCountForSameTarget, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBeforeErosionShlTime", &mBeforeErosionShlTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBeforeErosionShlTimeArrow", &mBeforeErosionShlTimeArrow, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSameTargetErosionWaitTimer", &mSameTargetErosionWaitTimer, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAfterErosionShlTime", &mAfterErosionShlTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mErosionMaxCount", &mErosionMaxCount, 0u, 0u);
}

void uShlMgcArrowErosion::updatePtr() {
    this->uShlBase::updatePtr();
    if (mpShlCtrl == nullptr) {
        return;
    }
    if (mpShlCtrl->isEnable()) {
        return;
    }
    mpShlCtrl = nullptr;
}

void uShlMgcArrowErosion::setup() {
    uShlHoming::setup();
    const cShlParamMgcArrowErosion* pParam = getShlParam();
    if (pParam != nullptr) {
        if (pParam->mOnlyAttackLockOnTarget) {
            cGeneralPoint* pLockOn = mLockOnTarget.get();
            if (pLockOn != nullptr) {
                uDDOModel* pModel = pLockOn->getDDOModelOwner();
                if (pModel != nullptr) {
                    getObjCollisionPtr()->mGripAttackOnly.add(pModel);
                }
            }
        }
        if (pParam->mIsConstLockOnTarget) {
            cGeneralPoint* pLockOn = mLockOnTarget.get();
            if (pLockOn != nullptr) {
                uDDOModel* pModel = pLockOn->getDDOModelOwner();
                if (pModel != nullptr) {
                    setParent(pModel, pLockOn->mJntNo);
                }
            }
        }
    }
    mOldEffectPos = getWorldPos();
}

void uShlMgcArrowErosion::updateSub() {
    this->uShlSpeed::updateSub();
    const cShlParamBase* t0 = getShlParamBase();
    if (t0 != nullptr) {
        if (mpOwner->isMaster()) {
            const cShlParamMgcArrowErosion* pParam = static_cast<const cShlParamMgcArrowErosion*>(t0);
            if (pParam->mUpdateKill) {
                if (mpShlCtrl != nullptr) {
                    if (mFlgHitAttackTest) {
                        if (pParam->mIsConstLockOnTarget) {
                            updateLandEffect();
                        } else {
                            requestKill();
                        }
                    } else {
                        updateLandEffect();
                    }
                } else {
                    requestKill();
                }
            } else {
                if (mFlgHitAttackTest) {
                    if (pParam->mIsConstLockOnTarget) {
                        updateLandEffect();
                    } else {
                        requestKill();
                    }
                } else {
                    updateLandEffect();
                }
            }
        } else {
            if (mFlgHitAttackTest) {
                const cShlParamMgcArrowErosion* pParam = static_cast<const cShlParamMgcArrowErosion*>(t0);
                if (pParam->mIsConstLockOnTarget) {
                    updateLandEffect();
                } else {
                    requestKill();
                }
            } else {
                updateLandEffect();
            }
        }
    } else {
        requestKill();
    }
}

void uShlMgcArrowErosion::updateLandEffect() {
    const cShlParamMgcArrowErosion* pParam = getShlParam();
    if (pParam == nullptr) {
        return;
    }
    if (!pParam->mLandEffect) {
        return;
    }
    mLandEffectTimer -= getDeltaTime();
    if (mLandEffectTimer > 0.0f) {
        return;
    }
    mLandEffectTimer = pParam->mLandEffectTimer;
    if (pParam->mLandEffectNo < 0) {
        return;
    }
    MtLineSegment ls;
    ls.p0 = mPos;
    ls.p1 = mPos;
    ls.p1.y -= 5000.0f;
    sCollision::Param param(0x7FFFFFFFu, 0x3FFFFFFFu, nullptr, 0u, 10u, nullptr, true, 1u, 0u, true);
    sCollision::TriangleInfo info;
    param.setCollisionTarget(1u, 0x20070101u, 1u, true);
    if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(ls, false, &info, param) == 0) {
        return;
    }
    MtVector3 angle = mShlMoveDir;
    MtVector3 normal = info.hit_plane.getNormal();
    if (normal.lengthSq() <= 1.1920929e-07f) {
        return;
    }
    f32 k = -(angle.x * normal.x + angle.y * normal.y + angle.z * normal.z) / normal.lengthSq();
    MtVector3 end_pos(angle.x + normal.x * k, angle.y + normal.y * k, angle.z + normal.z * k);
    sEffectExt::EfcParam efl_param;
    efl_param.setPos(info.hit_pos);
    efl_param.setDir(end_pos, 4u);
    uDDOModel* pOrigin = this;
    if ((getShlParam()->efOption & 0x20u) != 0) {
        pOrigin = mpOwner;
    }
    efl_param.setMaterialFlag(mMaterialFlag);
    ls.p0 = mOldEffectPos;
    ls.p1 = info.hit_pos;
    ls.p0.y += pParam->mScrCheckHeight;
    ls.p1.y += pParam->mScrCheckHeight;
    mOldEffectPos = info.hit_pos;
    sCollision::TriangleInfo info2;
    if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(ls, false, &info2, param) != 0) {
        requestKill();
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(getEpvResource(), getEpvIndex(), pParam->mLandEffectNo, efl_param, pOrigin);
    if (--mLandEffectCount <= 0) {
        mLandEffectCount = pParam->mEffectTimesPerLandSe;
        requestSE(pParam->mLandSeNo, info.hit_pos);
    }
}

void uShlMgcArrowErosion::callbackAttack(cHitInfo* pInfo) {
    this->uShlSpeed::callbackAttack(pInfo);
    if (mFlgHitAttackTest) {
        return;
    }
    if (mpOwner->isMaster()) {
        uShlMgcArrowErosionCtrl* t0 = mpShlCtrl;
        if (t0 != nullptr) {
            if (pInfo != nullptr) {
                cpLockOn::cLockOnTarget* t1 = sLockOnManager::getInstance()->sLockOnManager::getLockOnTargetCustomFunc<uShlMgcArrowErosionCtrl>(static_cast<uDDOModel*>(t0), pInfo->mHitPos, 1000.0f, -1.0f, t0, &::uShlMgcArrowErosionCtrl::searchFuncAttack, static_cast<s32>(t0->getGpCategory()), pInfo->mpDfdModel);
                if (t1 != nullptr) {
                    if (t1->getDDOModelOwner() != nullptr) {
                        t0->mReqErosionInfo.mIsActive = true;
                        t0->mReqErosionInfo.mLockedOnNum = 1;
                        t0->mReqErosionInfo.mTargetUID = t1->getDDOModelOwner()->getUnitParam();
                        t0->mReqErosionInfo.mLockOnIndex[0] = t1->mObjectID;
                        t0->mReqErosionJnt = static_cast<s32>(t1->mJntNo);
                        t0->mPos = getWorldPos();
                        mFlgHitAttackTest = true;
                    }
                }
            } else {
                mFlgHitAttackTest = true;
            }
        } else {
            mFlgHitAttackTest = true;
        }
    } else {
        mFlgHitAttackTest = true;
    }
}

void uShlMgcArrowErosion::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uShlHoming::applyWorldOffset(offset, absolute_offset);
    mOldEffectPos.x = offset.x + mOldEffectPos.x;
    mOldEffectPos.y = offset.y + mOldEffectPos.y;
    mOldEffectPos.z = offset.z + mOldEffectPos.z;
}

void cShlParamMgcArrowErosion::createProperty(MtPropertyList& s) {
    this->cShlParamHoming::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mUpdateKill", &mUpdateKill, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOnlyAttackLockOnTarget", &mOnlyAttackLockOnTarget, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsConstLockOnTarget", &mIsConstLockOnTarget, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScrCheckHeight", &mScrCheckHeight, 0u, 0u);
}

void cShlParamMgcArrowErosion::createPropertyEffect(MtPropertyList& s) {
    this->cShlParamSpeed::createPropertyEffect(s);
    s << MtProperty(static_cast<MtObject*>(this), "mLandEffect", &mLandEffect, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLandEffectNo", &mLandEffectNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLandEffectTimer", &mLandEffectTimer, 0u, 0u);
}

void cShlParamMgcArrowErosion::createPropertySE(MtPropertyList& s) {
    this->cShlParamHoming::createPropertySE(s);
    s << MtProperty(static_cast<MtObject*>(this), "mLandSeNo", &mLandSeNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffectTimesPerLandSe", &mEffectTimesPerLandSe, 0u, 0u);
}

void uShlConstErosion::updatePtr() {
    this->uShlBase::updatePtr();
}

void uShlConstErosion::setup() {
    uShlBase::setup();
    const cShlParamConstErosion* pParam = getShlParam();
    if (pParam != nullptr && pParam->mOnlyAttackLockOnTarget) {
        cGeneralPoint* pLockOn = mLockOnTarget.get();
        if (pLockOn != nullptr) {
            uDDOModel* pModel = pLockOn->getDDOModelOwner();
            if (pModel != nullptr) {
                getObjCollisionPtr()->mGripAttackOnly.add(pModel);
            }
        }
    }
    if (pParam != nullptr && pParam->mIsConstLockOnTarget) {
        cGeneralPoint* pLockOn = mLockOnTarget.get();
        if (pLockOn != nullptr) {
            uDDOModel* pModel = pLockOn->getDDOModelOwner();
            if (pModel != nullptr) {
                setParent(pModel, pLockOn->mJntNo);
            }
        }
    }
}

void uShlConstErosion::updateSub() {
    this->uShlBase::updateSub();
    if (mpShlParam2 == nullptr) {
        requestKill();
    }
}

void cShlParamConstErosion::createProperty(MtPropertyList& s) {
    this->cShlParamBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mOnlyAttackLockOnTarget", &mOnlyAttackLockOnTarget, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsConstLockOnTarget", &mIsConstLockOnTarget, 0u, 0u);
}

void cShlParamConstErosion::createPropertyEffect(MtPropertyList& s) {
    this->cShlParamBase::createPropertyEffect(s);
}

const MtDTI& cShlParamMgcArrowErosionCtrl::getDTI() const {
    return cShlParamMgcArrowErosionCtrl::DTI;
}

MtDTI& cShlParamMgcArrowErosionCtrl::getShlDTI() const {
    return uShlMgcArrowErosionCtrl::DTI;
}

void cShlParamMgcArrowErosionCtrl::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    const cShlParamMgcArrowErosionCtrl* pParam = static_cast<const cShlParamMgcArrowErosionCtrl*>(pParamBase);
    mShlNoShoot = pParam->mShlNoShoot;
    mShlNoErosionNext = pParam->mShlNoErosionNext;
    mShlNoErosionNextSameTarget = pParam->mShlNoErosionNextSameTarget;
    mSearchDistance = pParam->mSearchDistance;
    mErosionMaxCountForSameTarget = pParam->mErosionMaxCountForSameTarget;
    mErosionMaxCount = pParam->mErosionMaxCount;
    mSameTargetErosionWaitTimer = pParam->mSameTargetErosionWaitTimer;
    mBeforeErosionShlTime = pParam->mBeforeErosionShlTime;
    mBeforeErosionShlTimeArrow = pParam->mBeforeErosionShlTimeArrow;
    mAfterErosionShlTime = pParam->mAfterErosionShlTime;
}

const MtDTI& cShlParamMgcArrowErosion::getDTI() const {
    return cShlParamMgcArrowErosion::DTI;
}

MtDTI& cShlParamMgcArrowErosion::getShlDTI() const {
    return uShlMgcArrowErosion::DTI;
}

void cShlParamMgcArrowErosion::copy(const cShlParamBase* pParamBase) {
    // workaround
    this->cShlParamSpeed::copy(pParamBase);
    const cShlParamMgcArrowErosion* pParam = static_cast<const cShlParamMgcArrowErosion*>(pParamBase);
    isSpecifyTargetPos = pParam->isSpecifyTargetPos;
    hmgRad = pParam->hmgRad;
    hmgRadFrame = pParam->hmgRadFrame;
    hmgBgnDist = pParam->hmgBgnDist;
    hmgEndTargetDist = pParam->hmgEndTargetDist;
    hmgEndRad = pParam->hmgEndRad;
    hmgEndFrame = pParam->hmgEndFrame;
    hmgEndWaitHmgRad = pParam->hmgEndWaitHmgRad;
    hmgEndWaitSpdMax = pParam->hmgEndWaitSpdMax;
    hmgEndWaitEndFrame = pParam->hmgEndWaitEndFrame;
    hmgEndHmgRad = pParam->hmgEndHmgRad;
    hmgEndSpdMax = pParam->hmgEndSpdMax;
    hmgType = pParam->hmgType;
    hmInitSpd = pParam->hmInitSpd;
    hmAccel = pParam->hmAccel;
    hmMaxSpped = pParam->hmMaxSpped;
    hmHmgRad = pParam->hmHmgRad;
    hmEndTargetDist = pParam->hmEndTargetDist;
    hmEndRad = pParam->hmEndRad;
    hmRotate = pParam->hmRotate;
    hmIsRotateRndFlip = pParam->hmIsRotateRndFlip;
    seNoHoming = pParam->seNoHoming;
    homingSeDeg = pParam->homingSeDeg;
    if (hmgEndFrame <= 0.0f) {
        hmgEndFrame = -1.0f;
    }
    mUpdateKill = pParam->mUpdateKill;
    mLandEffect = pParam->mLandEffect;
    mLandEffectNo = pParam->mLandEffectNo;
    mLandEffectTimer = pParam->mLandEffectTimer;
    mOnlyAttackLockOnTarget = pParam->mOnlyAttackLockOnTarget;
    mIsConstLockOnTarget = pParam->mIsConstLockOnTarget;
    mScrCheckHeight = pParam->mScrCheckHeight;
    mLandSeNo = pParam->mLandSeNo;
    mEffectTimesPerLandSe = pParam->mEffectTimesPerLandSe;
}

const MtDTI& cShlParamConstErosion::getDTI() const {
    return cShlParamConstErosion::DTI;
}

MtDTI& cShlParamConstErosion::getShlDTI() const {
    return uShlConstErosion::DTI;
}

void cShlParamConstErosion::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    const cShlParamConstErosion* pParam = static_cast<const cShlParamConstErosion*>(pParamBase);
    mOnlyAttackLockOnTarget = pParam->mOnlyAttackLockOnTarget;
    mIsConstLockOnTarget = pParam->mIsConstLockOnTarget;
}

const MtDTI& uShlMgcArrowErosionCtrl::getDTI() const {
    return uShlMgcArrowErosionCtrl::DTI;
}

const MtDTI& uShlMgcArrowErosion::getDTI() const {
    return uShlMgcArrowErosion::DTI;
}

const MtDTI& uShlConstErosion::getDTI() const {
    return uShlConstErosion::DTI;
}

inline uShlMgcArrowErosion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlMgcArrowErosion::MyDTI uShlMgcArrowErosion::DTI("uShlMgcArrowErosion", &::uShlHoming::DTI, 11280ul, 0u, 0u);

inline cShlParamMgcArrowErosion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamMgcArrowErosion::MyDTI cShlParamMgcArrowErosion::DTI("cShlParamMgcArrowErosion", &::cShlParamHoming::DTI, 624ul, 0u, 0u);

inline uShlMgcArrowErosionCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlMgcArrowErosionCtrl::MyDTI uShlMgcArrowErosionCtrl::DTI("uShlMgcArrowErosionCtrl", &::uShlBase::DTI, 11648ul, 0u, 0u);

inline cShlParamMgcArrowErosionCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamMgcArrowErosionCtrl::MyDTI cShlParamMgcArrowErosionCtrl::DTI("cShlParamMgcArrowErosionCtrl", &::cShlParamBase::DTI, 400ul, 0u, 0u);

inline uShlConstErosion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlConstErosion::MyDTI uShlConstErosion::DTI("uShlConstErosion", &::uShlBase::DTI, 10928ul, 0u, 0u);

inline cShlParamConstErosion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamConstErosion::MyDTI cShlParamConstErosion::DTI("cShlParamConstErosion", &::cShlParamBase::DTI, 368ul, 0u, 0u);

