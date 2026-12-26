// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlCustomCondition.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cContextPlayerInfo.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uShlBase.h"
#include "uShlCondition.h"
#include "uShlFollowMove.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cShlParamCustomConditionBase::getDTI() const {
    return cShlParamCustomConditionBase::DTI;
}

inline void cShlParamCustomConditionBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamCustomConditionBase::DTI)->memFree(p_addr);
}

MtDTI& cShlParamCustomConditionBase::getShlDTI() const {
    return uShlCustomConditionBase::DTI;
}

void cShlParamCustomConditionBase::createProperty(MtPropertyList& proplist) {
    this->cShlParamCondition<uShlConditionBase, cShlParamBase>::createProperty(proplist);
    proplist << MtProperty(static_cast<MtObject*>(this), "mMyCustomSkillId", &mMyCustomSkillId, 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[0]", &mHosei[0], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[1]", &mHosei[1], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[2]", &mHosei[2], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[3]", &mHosei[3], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[4]", &mHosei[4], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[5]", &mHosei[5], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[6]", &mHosei[6], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[7]", &mHosei[7], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[8]", &mHosei[8], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[9]", &mHosei[9], 0u, 0u);
}

void cShlParamCustomConditionBase::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    const cShlParamCustomConditionBase* pParam = static_cast<const cShlParamCustomConditionBase*>(pParamBase);
    isCondition = pParam->isCondition;
    isAdd = pParam->isAdd;
    goodStatus = pParam->goodStatus;
    badStatus = pParam->badStatus;
    HumanOriginalStatus = pParam->HumanOriginalStatus;
    mInfo.mIsSetActiveTime = pParam->mInfo.mIsSetActiveTime;
    mInfo.mActiveTime = pParam->mInfo.mActiveTime;
    mInfo.mBoostLv = pParam->mInfo.mBoostLv;
    mHosei[0] = pParam->mHosei[0];
    mHosei[1] = pParam->mHosei[1];
    mHosei[2] = pParam->mHosei[2];
    mHosei[3] = pParam->mHosei[3];
    mHosei[4] = pParam->mHosei[4];
    mHosei[5] = pParam->mHosei[5];
    mHosei[6] = pParam->mHosei[6];
    mHosei[7] = pParam->mHosei[7];
    mHosei[8] = pParam->mHosei[8];
    mHosei[9] = pParam->mHosei[9];
    mMyCustomSkillId = pParam->mMyCustomSkillId;
}

inline cShlParamCustomConditionBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamCustomConditionBase::MyDTI cShlParamCustomConditionBase::DTI("cShlParamCustomConditionBase", &::cShlParamCondition<uShlCondition<uShlBase>, cShlParamBase>::DTI, 448ul, 0u, 0u);

MtObject* cShlParamCustomConditionBase::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cShlParamCustomConditionBase::DTI)->memAlloc(sizeof(cShlParamCustomConditionBase), 16u, cShlParamCustomConditionBase::DTI.getID())) cShlParamCustomConditionBase;
}

const MtDTI& cShlParamCustomConditionFollowMove::getDTI() const {
    return cShlParamCustomConditionFollowMove::DTI;
}

inline void cShlParamCustomConditionFollowMove::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamCustomConditionFollowMove::DTI)->memFree(p_addr);
}

MtDTI& cShlParamCustomConditionFollowMove::getShlDTI() const {
    return uShlCustomConditionFollowMove::DTI;
}

void cShlParamCustomConditionFollowMove::createProperty(MtPropertyList& proplist) {
    this->cShlParamCondition<uShlConditionFollowMove, cShlParamFollowMove>::createProperty(proplist);
    proplist << MtProperty(static_cast<MtObject*>(this), "mMyCustomSkillId", &mMyCustomSkillId, 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[0]", &mHosei[0], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[1]", &mHosei[1], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[2]", &mHosei[2], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[3]", &mHosei[3], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[4]", &mHosei[4], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[5]", &mHosei[5], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[6]", &mHosei[6], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[7]", &mHosei[7], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[8]", &mHosei[8], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[9]", &mHosei[9], 0u, 0u);
}

void cShlParamCustomConditionFollowMove::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    const cShlParamCustomConditionFollowMove* pParam = static_cast<const cShlParamCustomConditionFollowMove*>(pParamBase);
    jointNo = pParam->jointNo;
    offset.x = pParam->offset.x;
    offset.y = pParam->offset.y;
    offset.z = pParam->offset.z;
    offset.pad_ = 0.0f;
    isNoConstOwner = pParam->isNoConstOwner;
    followLimitId = pParam->followLimitId;
    mConstOwnerType = pParam->mConstOwnerType;
    isCondition = pParam->isCondition;
    isAdd = pParam->isAdd;
    goodStatus = pParam->goodStatus;
    badStatus = pParam->badStatus;
    HumanOriginalStatus = pParam->HumanOriginalStatus;
    mInfo.mIsSetActiveTime = pParam->mInfo.mIsSetActiveTime;
    mInfo.mActiveTime = pParam->mInfo.mActiveTime;
    mInfo.mBoostLv = pParam->mInfo.mBoostLv;
    mHosei[0] = pParam->mHosei[0];
    mHosei[1] = pParam->mHosei[1];
    mHosei[2] = pParam->mHosei[2];
    mHosei[3] = pParam->mHosei[3];
    mHosei[4] = pParam->mHosei[4];
    mHosei[5] = pParam->mHosei[5];
    mHosei[6] = pParam->mHosei[6];
    mHosei[7] = pParam->mHosei[7];
    mHosei[8] = pParam->mHosei[8];
    mHosei[9] = pParam->mHosei[9];
    mMyCustomSkillId = pParam->mMyCustomSkillId;
}

inline cShlParamCustomConditionFollowMove::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamCustomConditionFollowMove::MyDTI cShlParamCustomConditionFollowMove::DTI("cShlParamCustomConditionFollowMove", &::cShlParamCondition<uShlCondition<uShlFollowMove>, cShlParamFollowMove>::DTI, 496ul, 0u, 0u);

MtObject* cShlParamCustomConditionFollowMove::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cShlParamCustomConditionFollowMove::DTI)->memAlloc(sizeof(cShlParamCustomConditionFollowMove), 16u, cShlParamCustomConditionFollowMove::DTI.getID())) cShlParamCustomConditionFollowMove;
}

const MtDTI& uShlCustomConditionBase::getDTI() const {
    return uShlCustomConditionBase::DTI;
}

void uShlCustomConditionBase::initSub() {
    uShlBase::initSub();
    mOwnerSkillLv = 1;
    if (getOwner()->isHuman()) {
        const cShlParamCustomConditionBase* param = static_cast<const cShlParamCustomConditionBase*>(getShlParamBase()->cast(cShlParamCustomConditionBase::DTI));
        uHuman* pHu = static_cast<uHuman*>(getOwner());
        mOwnerSkillLv = pHu->getCustomSkillLv(static_cast<nHuman::CUSTOM_SKILL_ENUM>(param->mMyCustomSkillId));
        if (mOwnerSkillLv == 0) {
            mOwnerSkillLv = 1;
        }
    }
}

MtObject* uShlCustomConditionBase::MyDTI::newInstance() const {
    return new (16u) uShlCustomConditionBase;
}

const MtDTI& uShlCustomConditionFollowMove::getDTI() const {
    return uShlCustomConditionFollowMove::DTI;
}

void uShlCustomConditionFollowMove::initSub() {
    mOwnerSkillLv = 1;
    if (getOwner()->isHuman()) {
        const cShlParamCustomConditionFollowMove* param = static_cast<const cShlParamCustomConditionFollowMove*>(getShlParamBase());
        uHuman* pHu = static_cast<uHuman*>(getOwner());
        mOwnerSkillLv = pHu->getCustomSkillLv(static_cast<nHuman::CUSTOM_SKILL_ENUM>(param->mMyCustomSkillId));
        if (mOwnerSkillLv == 0) {
            mOwnerSkillLv = 1;
        }
    }
}

MtObject* uShlCustomConditionFollowMove::MyDTI::newInstance() const {
    return new (16u) uShlCustomConditionFollowMove;
}

