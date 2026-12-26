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
#include "cpObjCollision.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uShlAlchemyObj.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cShlParamAlchemyTrap::getDTI() const {
    return cShlParamAlchemyTrap::DTI;
}

MtDTI& cShlParamAlchemyTrap::getShlDTI() const {
    return uShlAlchemyTrap::DTI;
}

cShlParamAlchemyTrap::~cShlParamAlchemyTrap() {
    for (u32 i = 0; i < mCreateShlInfoArray.mLength; i++) {
        delete mCreateShlInfoArray.mpArray[i];
    }
    if (mCreateShlInfoArray.mpArray != nullptr) {
        ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(mCreateShlInfoArray.mpArray));
    }
    mCreateShlInfoArray.mpArray = nullptr;
    mCreateShlInfoArray.mBufsiz = 0;
    mCreateShlInfoArray.mLength = 0;
}

void cShlParamAlchemyTrap::createProperty(MtPropertyList& s) {
    this->cShlParamAlchemyObj::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mCheckShlIntervalTime", &mCheckShlIntervalTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCustomSkillNo", &mCustomSkillNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCheckCount", &mCheckCount[0], 32u, 10u);
    s << MtProperty(static_cast<MtObject*>(this), "mTurnTarget", &mTurnTarget, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCreateShlInfoArray", static_cast<MtObject*>(&mCreateShlInfoArray), 0u, 0u);
}

void cShlParamAlchemyTrap::copy(const cShlParamBase* pParamBase) {
    // Approximate from the ELF
    this->cShlParamBase::copy(pParamBase);
    mHp = *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(pParamBase) + 356);
    mPushCollisionNo = *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(pParamBase) + 360);
    mPushGroup = *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(pParamBase) + 364);
    mActiveEffect = *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(pParamBase) + 368);
    const cShlParamAlchemyTrap* pParam = static_cast<const cShlParamAlchemyTrap*>(pParamBase);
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
    mCheckCount[0] = pParam->mCheckCount[0];
    mCheckCount[1] = pParam->mCheckCount[1];
    mCheckCount[2] = pParam->mCheckCount[2];
    mCheckCount[3] = pParam->mCheckCount[3];
    mCheckCount[4] = pParam->mCheckCount[4];
    mCheckCount[5] = pParam->mCheckCount[5];
    mCheckCount[6] = pParam->mCheckCount[6];
    mCheckCount[7] = pParam->mCheckCount[7];
    mCheckCount[8] = pParam->mCheckCount[8];
    mCheckCount[9] = pParam->mCheckCount[9];
    mTurnTarget = pParam->mTurnTarget;
    copyList(pParam);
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

MtObject* cShlParamAlchemyTrap::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cShlParamAlchemyTrap::DTI)->memAlloc(sizeof(cShlParamAlchemyTrap), 16u, cShlParamAlchemyTrap::DTI.getID())) cShlParamAlchemyTrap;
}

const MtDTI& cShlParamAlchemyTrap::cTrapAttackShlInfo::getDTI() const {
    return cShlParamAlchemyTrap::cTrapAttackShlInfo::DTI;
}

void cShlParamAlchemyTrap::cTrapAttackShlInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mCheckDisMin", &mCheckDisMin, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCheckDisMax", &mCheckDisMax, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCreateShlNo", &mCreateShlNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUseKnockBack", &mUseKnockBack, 0u, 0u);
}

MtObject* cShlParamAlchemyTrap::cTrapAttackShlInfo::MyDTI::newInstance() const {
    return new (16u) cShlParamAlchemyTrap::cTrapAttackShlInfo;
}

const MtDTI& cShlParamAlchemyTrapAttack::getDTI() const {
    return cShlParamAlchemyTrapAttack::DTI;
}

MtDTI& cShlParamAlchemyTrapAttack::getShlDTI() const {
    return uShlAlchemyTrapAttack::DTI;
}

cShlParamAlchemyTrapAttack::cShlParamAlchemyTrapAttack() {
}

cShlParamAlchemyTrapAttack::~cShlParamAlchemyTrapAttack() {
}

void cShlParamAlchemyTrapAttack::createProperty(MtPropertyList& s) {
    this->cShlParamBase::createProperty(s);
}

void cShlParamAlchemyTrapAttack::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
}

MtObject* cShlParamAlchemyTrapAttack::MyDTI::newInstance() const {
    return new (16u) cShlParamAlchemyTrapAttack;
}

const MtDTI& uShlAlchemyTrap::getDTI() const {
    return uShlAlchemyTrap::DTI;
}

uShlAlchemyTrap::~uShlAlchemyTrap() {
}

void uShlAlchemyTrap::setup() {
    // Approximate from the ELF
    this->uShlAlchemyObj::setup();
    const cShlParamAlchemyTrap* t0 = static_cast<const cShlParamAlchemyTrap*>(mpShlParam2);
    if (t0 == nullptr) {
        return;
    }
    s32 t1 = t0->getCustomSkillId();
    if (static_cast<unsigned int>(t1) <= 20) {
        if (mpOwner->mIsHuman) {
            if (mpOwner != nullptr) {
                unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpOwner) + 13376);
                if (t2 != 0) {
                    if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)) + 255) <= 9) {
                        u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)));
                        u32 t4 = nHuman::getCustomSkillIdArrayIndex(static_cast<nHuman::CUSTOM_SKILL_ENUM>(t1));
                        if (((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t2 + (static_cast<unsigned long>(t3) * 80)) + (static_cast<unsigned long>(t4) * 4)) + 2376)) - 1u) <= 9u) {
                            mMaxCount = t0->mCheckCount[(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t2 + (static_cast<unsigned long>(t3) * 80)) + (static_cast<unsigned long>(t4) * 4)) + 2376)) - 1u];
                        } else {
                            mMaxCount = 0;
                        }
                    } else {
                        mMaxCount = 0;
                    }
                } else {
                    mMaxCount = 0;
                }
            }
        }
    }
}

void uShlAlchemyTrap::updateSub() {
    this->uShlAlchemyObj::updateSub();
    if (mCheckShlIntervalTime > 0.0f) {
        mCheckShlIntervalTime = mCheckShlIntervalTime - mDeltaTime;
    }
}

void uShlAlchemyTrap::updatePtr() {
    this->uShlAlchemyObj::updatePtr();
}

void uShlAlchemyTrap::callbackAttackTest(cHitInfo* pHitInfo) {
    this->uShlBase::callbackAttackTest(pHitInfo);
    if (mCheckShlIntervalTime > 0.0f) {
    } else {
        createAttackShl(pHitInfo);
    }
}

__attribute__((weak)) void uShlAlchemyTrap::createAttackShl(cHitInfo* pHitInfo) {
    DDON_STUB("uShlAlchemyTrap::createAttackShl")
    /* stub */
}

MtObject* uShlAlchemyTrap::MyDTI::newInstance() const {
    return new (16u) uShlAlchemyTrap;
}

const MtDTI& uShlAlchemyTrapAttack::getDTI() const {
    return uShlAlchemyTrapAttack::DTI;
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

MtObject* uShlAlchemyTrapAttack::MyDTI::newInstance() const {
    return new (16u) uShlAlchemyTrapAttack;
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

