// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uShlAlchemyTrap.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cContextPlayerInfo.h"
#include "cpObjCollision.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uShlAlchemyObj.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uShlAlchemyTrap::MyDTI::newInstance() const {
    return new (16u) uShlAlchemyTrap;
}

MtObject* cShlParamAlchemyTrap::MyDTI::newInstance() const {
    return new (16u) cShlParamAlchemyTrap;
}

MtObject* cShlParamAlchemyTrap::cTrapAttackShlInfo::MyDTI::newInstance() const {
    return new (16u) cShlParamAlchemyTrap::cTrapAttackShlInfo;
}

MtObject* uShlAlchemyTrapAttack::MyDTI::newInstance() const {
    return new (16u) uShlAlchemyTrapAttack;
}

MtObject* cShlParamAlchemyTrapAttack::MyDTI::newInstance() const {
    return new (16u) cShlParamAlchemyTrapAttack;
}

uShlAlchemyTrap::~uShlAlchemyTrap() {
}

void uShlAlchemyTrap::setup() {
    uShlAlchemyObj::setup();
    setupSubMaxCount();
}

void uShlAlchemyTrap::updatePtr() {
    this->uShlAlchemyObj::updatePtr();
}

void uShlAlchemyTrap::updateSub() {
    this->uShlAlchemyObj::updateSub();
    if (mCheckShlIntervalTime > 0.0f) {
        mCheckShlIntervalTime = mCheckShlIntervalTime - mDeltaTime;
    }
}

void uShlAlchemyTrap::callbackAttackTest(cHitInfo* pHitInfo) {
    this->uShlBase::callbackAttackTest(pHitInfo);
    if (mCheckShlIntervalTime > 0.0f) {
    } else {
        createAttackShl(pHitInfo);
    }
}

void uShlAlchemyTrap::createAttackShl(cHitInfo* pHitInfo) {
    if (mKillWaitFrame > 0.0f) {
        return;
    }
    if (pHitInfo->mpAtkModel == nullptr || pHitInfo->mpDfdModel == nullptr) {
        return;
    }
    bool IsFriend = cpObjCollisionBase::isFriendHitAttr(pHitInfo->mpAtkModel->getObjCollisionPtr()->getHitGroup(), pHitInfo->mpDfdModel->getObjCollisionPtr()->getHitGroup());
    if (IsFriend) {
        return;
    }
    const cShlParamAlchemyTrap* pParam = getShlParam();
    if (pParam == nullptr) {
        return;
    }
    bool use_knock_back = false;
    f32 dis_sq = (mpOwner->getPos() - pHitInfo->mpDfdModel->getWorldPos()).lengthSq();
    s32 shl_no = getAttackShlNo(dis_sq, use_knock_back);
    if (shl_no < 0) {
        return;
    }
    uShlBase* pShl = createNextShl(shl_no, 0, true);
    if (pShl == nullptr) {
        return;
    }
    MtVector3 vec = (pHitInfo->mHitPos - getPos()).normalizeFast();
    MtQuaternion quat;
    quat.setRotationArc(MtVector3::AxisZ, vec);
    MtQuaternion savedQuat = quat;
    pShl->setQuat(quat.normalize());
    mCheckShlIntervalTime = pParam->mCheckShlIntervalTime;
    if (mMaxCount != 0) {
        --mMaxCount;
    }
    if (mMaxCount == 0) {
        progKillRequest();
    }
    if (use_knock_back && pShl->isKindOf(uShlAlchemyTrapAttack::DTI)) {
        uShlAlchemyTrapAttack* pShlAttack = static_cast<uShlAlchemyTrapAttack*>(pShl);
        pShlAttack->setKnockBackPos(mpOwner->getWorldPos());
    }
    if (pParam->mTurnTarget) {
        setQuat(savedQuat);
    }
    requestActiveEffect();
    requestActiveSe(pHitInfo->mpDfdModel);
}

cShlParamAlchemyTrap::~cShlParamAlchemyTrap() {
    mCreateShlInfoArray.deleteAll(true);
}

void cShlParamAlchemyTrap::createProperty(MtPropertyList& s) {
    this->cShlParamAlchemyObj::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mCheckShlIntervalTime", &mCheckShlIntervalTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCustomSkillNo", &mCustomSkillNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCheckCount", &mCheckCount[0], 32u, 10u);
    s << MtProperty(static_cast<MtObject*>(this), "mTurnTarget", &mTurnTarget, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCreateShlInfoArray", static_cast<MtObject*>(&mCreateShlInfoArray), 0u, 0u);
}

uShlAlchemyTrapAttack::uShlAlchemyTrapAttack() {
    mKnockBackPos = MtVector3::Zero;
    mFlgNextTrap = false;
}

uShlAlchemyTrapAttack::~uShlAlchemyTrapAttack() {
}

void uShlAlchemyTrapAttack::callbackReplaceHitInfo_Atk(cHitInfo* pHitInfo) {
    if (pHitInfo->mpAtkModel == nullptr) {
        return;
    }
    if (pHitInfo->mpDfdModel == nullptr) {
        return;
    }
    if (pHitInfo->mpAtkModel->getObjCollisionPtr() == nullptr) {
        return;
    }
    if (pHitInfo->mpDfdModel->getObjCollisionPtr() == nullptr) {
        return;
    }
    if (cpObjCollisionBase::isFriendHitAttr(pHitInfo->mpAtkModel->getObjCollisionPtr()->getHitGroup(), pHitInfo->mpDfdModel->getObjCollisionPtr()->getHitGroup())) {
        return;
    }
    if (!mFlgNextTrap) {
        return;
    }
    f32 t0 = pHitInfo->mpDfdModel->mPos.x;
    f32 t1 = pHitInfo->mpDfdModel->mPos.z;
    f32 t2 = mKnockBackPos.x;
    f32 t3 = mKnockBackPos.z;
    if (__builtin_sqrtf((0.0f + ((t0 - t2) * (t0 - t2))) + ((t1 - t3) * (t1 - t3))) > 0.001f) {
        pHitInfo->mHitNormal.x = (t0 - t2) * (1.0f / __builtin_sqrtf((0.0f + ((t0 - t2) * (t0 - t2))) + ((t1 - t3) * (t1 - t3))));
        pHitInfo->mHitNormal.y = 0.0f * (1.0f / __builtin_sqrtf((0.0f + ((t0 - t2) * (t0 - t2))) + ((t1 - t3) * (t1 - t3))));
        pHitInfo->mHitNormal.z = (t1 - t3) * (1.0f / __builtin_sqrtf((0.0f + ((t0 - t2) * (t0 - t2))) + ((t1 - t3) * (t1 - t3))));
        pHitInfo->mHitNormal.pad_ = 0.0f;
    }
}

void uShlAlchemyTrapAttack::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uShlBase::applyWorldOffset(offset, absolute_offset);
    mKnockBackPos.x = offset.x + mKnockBackPos.x;
    mKnockBackPos.y = offset.y + mKnockBackPos.y;
    mKnockBackPos.z = offset.z + mKnockBackPos.z;
}

cShlParamAlchemyTrapAttack::cShlParamAlchemyTrapAttack() {
}

cShlParamAlchemyTrapAttack::~cShlParamAlchemyTrapAttack() {
}

void cShlParamAlchemyTrapAttack::createProperty(MtPropertyList& s) {
    this->cShlParamBase::createProperty(s);
}

const MtDTI& cShlParamAlchemyTrap::getDTI() const {
    return cShlParamAlchemyTrap::DTI;
}

MtDTI& cShlParamAlchemyTrap::getShlDTI() const {
    return uShlAlchemyTrap::DTI;
}

void cShlParamAlchemyTrap::copy(const cShlParamBase* pParamBase) {
    cShlParamBase::copy(pParamBase);
    const cShlParamAlchemyTrap* pParam = static_cast<const cShlParamAlchemyTrap*>(pParamBase);
    mHp = pParam->mHp;
    mPushCollisionNo = pParam->mPushCollisionNo;
    mPushGroup = pParam->mPushGroup;
    mActiveEffect = pParam->mActiveEffect;
    mActiveSe = pParam->mActiveSe;
    mDamageActive = pParam->mDamageActive;
    isFuwaMove = pParam->isFuwaMove;
    fuwaPeriod = pParam->fuwaPeriod;
    fuwaScale = pParam->fuwaScale;
    fuwaRandom = pParam->fuwaRandom;
    mIsWaitForKill = pParam->mIsWaitForKill;
    mWaitForKillFrame = pParam->mWaitForKillFrame;
    mKillDistance = pParam->mKillDistance;
    mFlgUseAreaEffect = pParam->mFlgUseAreaEffect;
    mAreaEffectTime = pParam->mAreaEffectTime;
    mDamageCameraShake = pParam->mDamageCameraShake;
    mDamageCameraShake2 = pParam->mDamageCameraShake2;
    mLimitHeight = pParam->mLimitHeight;
    mLimitHeightSpeed = pParam->mLimitHeightSpeed;
    mCheckShlIntervalTime = pParam->mCheckShlIntervalTime;
    mCustomSkillNo = pParam->mCustomSkillNo;
    for (u32 i = 0; i < 10; i++) {
        mCheckCount[i] = pParam->mCheckCount[i];
    }
    mTurnTarget = pParam->mTurnTarget;
    copyList(pParam);
}

const MtDTI& cShlParamAlchemyTrapAttack::getDTI() const {
    return cShlParamAlchemyTrapAttack::DTI;
}

MtDTI& cShlParamAlchemyTrapAttack::getShlDTI() const {
    return uShlAlchemyTrapAttack::DTI;
}

void cShlParamAlchemyTrapAttack::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
}

const MtDTI& uShlAlchemyTrap::getDTI() const {
    return uShlAlchemyTrap::DTI;
}

const MtDTI& uShlAlchemyTrapAttack::getDTI() const {
    return uShlAlchemyTrapAttack::DTI;
}

void cShlParamAlchemyTrap::copyList(const cShlParamAlchemyTrap* pParam) {
    mCreateShlInfoArray.deleteAll(true);
    for (u32 i = 0; i < pParam->mCreateShlInfoArray.length(); i++) {
        cTrapAttackShlInfo* pDest = new (16) cTrapAttackShlInfo;
        cTrapAttackShlInfo* pBase = pParam->mCreateShlInfoArray.at(i);
        if (pDest != nullptr && pBase != nullptr) {
            pDest->copyData(*pBase);
            mCreateShlInfoArray.add(pDest);
        }
    }
}

void cShlParamAlchemyTrap::cTrapAttackShlInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mCheckDisMin", &mCheckDisMin, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCheckDisMax", &mCheckDisMax, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCreateShlNo", &mCreateShlNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUseKnockBack", &mUseKnockBack, 0u, 0u);
}

const MtDTI& cShlParamAlchemyTrap::cTrapAttackShlInfo::getDTI() const {
    return cShlParamAlchemyTrap::cTrapAttackShlInfo::DTI;
}

inline uShlAlchemyTrap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlAlchemyTrap::MyDTI uShlAlchemyTrap::DTI("uShlAlchemyTrap", &::uShlAlchemyObj::DTI, 11136ul, 0u, 0u);

inline cShlParamAlchemyTrap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamAlchemyTrap::MyDTI cShlParamAlchemyTrap::DTI("cShlParamAlchemyTrap", &::cShlParamAlchemyObj::DTI, 512ul, 0u, 0u);

inline cShlParamAlchemyTrap::cTrapAttackShlInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamAlchemyTrap::cTrapAttackShlInfo::MyDTI cShlParamAlchemyTrap::cTrapAttackShlInfo::DTI("cShlParamAlchemyTrap::cTrapAttackShlInfo", &::MtObject::DTI, 24ul, 0u, 0u);

inline uShlAlchemyTrapAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlAlchemyTrapAttack::MyDTI uShlAlchemyTrapAttack::DTI("uShlAlchemyTrapAttack", &::uShlBase::DTI, 10960ul, 0u, 0u);

inline cShlParamAlchemyTrapAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamAlchemyTrapAttack::MyDTI cShlParamAlchemyTrapAttack::DTI("cShlParamAlchemyTrapAttack", &::cShlParamBase::DTI, 352ul, 0u, 0u);

template MtTypedArray<cShlParamAlchemyTrap::cTrapAttackShlInfo>::~MtTypedArray();

