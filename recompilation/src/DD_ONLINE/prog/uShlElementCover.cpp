// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlElementCover.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cEfcHandle.h"
#include "../../generated/shared/nDDOGame.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uDDOModel.h"
#include "uShlBase.h"
#include "uShlCondition.h"
#include "uShlCustomCondition.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cShlParamElemntCover::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamElemntCover::DTI)->memFree(p_addr);
}

MtObject* uShlElementCover::MyDTI::newInstance() const {
    return new (16u) uShlElementCover;
}

void uShlElementCover::setup() {
    this->uShlCondition<uShlBase>::setup();
}

void uShlElementCover::initSub() {
    uShlCustomConditionBase::initSub();
    setCoverEffect();
    setCoverSe();
}

void uShlElementCover::setCoverEffect() {
    if (mprEpv == nullptr) {
        return;
    }
    if (mpOwner != nullptr && !mpOwner->mIsPlayer &&
        (getShlParamBase()->efOption & cShlParamBase::EO_PL_ONLY) != 0) {
        return;
    }
    
    sEffectExt::EfcParam param;
    if ((getShlParamBase()->efOption & cShlParamBase::EO_SHL_CONST) != 0) {
        param.setParent(getEfctParent(), -1);
    } else {
        param.setPos(mPos);
    }
    uDDOModel* pOrigin = this;
    if ((getShlParamBase()->efOption & cShlParamBase::EO_ORIGIN_ONER) != 0) {
        pOrigin = mpOwner;
    }
    const cShlParamElemntCover* pParam = static_cast<const cShlParamElemntCover*>(getShlParamBase());
    mpCoverEffHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(
        mprEpv, pParam->mEffectInfo[mElementTypeCover].mEpvIndex, pParam->mEffectInfo[mElementTypeCover].mEpvElement, param, pOrigin);
}

void uShlElementCover::kill() {
    this->uShlBase::kill();
    if (mpCoverEffHandle == nullptr) {
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpCoverEffHandle, 4u);
    mpCoverEffHandle = nullptr;
}

void uShlElementCover::updateEfcHandle() {
    this->uShlBase::updateEfcHandle();
    if (mpCoverEffHandle == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpCoverEffHandle)) {
        return;
    }
    mpCoverEffHandle->mpOwner = nullptr;
    mpCoverEffHandle = nullptr;
}

void uShlElementCover::reCreateInfo() {
    uShlCondition<uShlBase>::reCreateInfo();
    mInfo.mElementType = mElementTypeCover;
    s32 lv = mOwnerSkillLv - 1;
    mInfo.mAdjustParam0 = getShlParam()->mAdjustRateCover[lv];
    mInfo.mAdjustParam1 = getShlParam()->adjustRateDamage[lv];
}

void uShlElementCover::setElementTypeCover(nDDOGame::ELEMENT_TYPE type) {
    mElementTypeCover = type;
}

MtObject* cShlParamElemntCover::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cShlParamElemntCover::DTI)->memAlloc(sizeof(cShlParamElemntCover), 16u, cShlParamElemntCover::DTI.getID())) cShlParamElemntCover;
}

void cShlParamElemntCover::createPropertyEffect(MtPropertyList& s) {
    this->cShlParamBase::createPropertyEffect(s);
    s << MtProperty(static_cast<MtObject*>(this), "mEffectInfo[nDDOGame::ELEMENT_TYPE_FIRE].mEpvIndex", &mEffectInfo.elems[2].mEpvIndex, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffectInfo[nDDOGame::ELEMENT_TYPE_FIRE].mEpvElement", &mEffectInfo.elems[2].mEpvElement, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffectInfo[nDDOGame::ELEMENT_TYPE_ICE].mEpvIndex", &mEffectInfo.elems[3].mEpvIndex, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffectInfo[nDDOGame::ELEMENT_TYPE_ICE].mEpvElement", &mEffectInfo.elems[3].mEpvElement, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffectInfo[nDDOGame::ELEMENT_TYPE_THUNDER].mEpvIndex", &mEffectInfo.elems[4].mEpvIndex, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffectInfo[nDDOGame::ELEMENT_TYPE_THUNDER].mEpvElement", &mEffectInfo.elems[4].mEpvElement, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffectInfo[nDDOGame::ELEMENT_TYPE_HOLY].mEpvIndex", &mEffectInfo.elems[5].mEpvIndex, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffectInfo[nDDOGame::ELEMENT_TYPE_HOLY].mEpvElement", &mEffectInfo.elems[5].mEpvElement, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffectInfo[nDDOGame::ELEMENT_TYPE_DARK].mEpvIndex", &mEffectInfo.elems[6].mEpvIndex, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffectInfo[nDDOGame::ELEMENT_TYPE_DARK].mEpvElement", &mEffectInfo.elems[6].mEpvElement, 0u, 0u);
}

void cShlParamElemntCover::createPropertySE(MtPropertyList& s) {
    this->cShlParamBase::createPropertySE(s);
    s << MtProperty(static_cast<MtObject*>(this), "mEffectInfo[nDDOGame::ELEMENT_TYPE_FIRE].mSeReqNo", &mEffectInfo.elems[2].mSeReqNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffectInfo[nDDOGame::ELEMENT_TYPE_ICE].mSeReqNo", &mEffectInfo.elems[3].mSeReqNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffectInfo[nDDOGame::ELEMENT_TYPE_THUNDER].mSeReqNo", &mEffectInfo.elems[4].mSeReqNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffectInfo[nDDOGame::ELEMENT_TYPE_HOLY].mSeReqNo", &mEffectInfo.elems[5].mSeReqNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffectInfo[nDDOGame::ELEMENT_TYPE_DARK].mSeReqNo", &mEffectInfo.elems[6].mSeReqNo, 0u, 0u);
}

const MtDTI& uShlElementCover::getDTI() const {
    return uShlElementCover::DTI;
}

void cShlParamElemntCover::createProperty(MtPropertyList& proplist) {
    cShlParamCustomConditionBase::createProperty(proplist);
    for (u8 i = 0; i < 10; i++) {
        proplist << MtProperty(static_cast<MtObject*>(this), "mAdjustRateCover", mAdjustRateCover, MtProperty::ATTR_ARRAY, 10);
        proplist << MtProperty(static_cast<MtObject*>(this), "adjustRateDamage", adjustRateDamage, MtProperty::ATTR_ARRAY, 10);
    }
}

const MtDTI& cShlParamElemntCover::getDTI() const {
    return cShlParamElemntCover::DTI;
}

MtDTI& cShlParamElemntCover::getShlDTI() const {
    return uShlElementCover::DTI;
}

void cShlParamElemntCover::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    const cShlParamElemntCover* pParam = static_cast<const cShlParamElemntCover*>(pParamBase);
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
    mEffectInfo.elems[0].mEpvIndex = pParam->mEffectInfo.elems[0].mEpvIndex;
    mEffectInfo.elems[0].mEpvElement = pParam->mEffectInfo.elems[0].mEpvElement;
    mEffectInfo.elems[0].mSeReqNo = pParam->mEffectInfo.elems[0].mSeReqNo;
    mEffectInfo.elems[1].mEpvIndex = pParam->mEffectInfo.elems[1].mEpvIndex;
    mEffectInfo.elems[1].mEpvElement = pParam->mEffectInfo.elems[1].mEpvElement;
    mEffectInfo.elems[1].mSeReqNo = pParam->mEffectInfo.elems[1].mSeReqNo;
    mEffectInfo.elems[2].mEpvIndex = pParam->mEffectInfo.elems[2].mEpvIndex;
    mEffectInfo.elems[2].mEpvElement = pParam->mEffectInfo.elems[2].mEpvElement;
    mEffectInfo.elems[2].mSeReqNo = pParam->mEffectInfo.elems[2].mSeReqNo;
    mEffectInfo.elems[3].mEpvIndex = pParam->mEffectInfo.elems[3].mEpvIndex;
    mEffectInfo.elems[3].mEpvElement = pParam->mEffectInfo.elems[3].mEpvElement;
    mEffectInfo.elems[3].mSeReqNo = pParam->mEffectInfo.elems[3].mSeReqNo;
    mEffectInfo.elems[4].mEpvIndex = pParam->mEffectInfo.elems[4].mEpvIndex;
    mEffectInfo.elems[4].mEpvElement = pParam->mEffectInfo.elems[4].mEpvElement;
    mEffectInfo.elems[4].mSeReqNo = pParam->mEffectInfo.elems[4].mSeReqNo;
    mEffectInfo.elems[5].mEpvIndex = pParam->mEffectInfo.elems[5].mEpvIndex;
    mEffectInfo.elems[5].mEpvElement = pParam->mEffectInfo.elems[5].mEpvElement;
    mEffectInfo.elems[5].mSeReqNo = pParam->mEffectInfo.elems[5].mSeReqNo;
    mEffectInfo.elems[6].mEpvIndex = pParam->mEffectInfo.elems[6].mEpvIndex;
    mEffectInfo.elems[6].mEpvElement = pParam->mEffectInfo.elems[6].mEpvElement;
    mEffectInfo.elems[6].mSeReqNo = pParam->mEffectInfo.elems[6].mSeReqNo;
    mAdjustRateCover[0] = pParam->mAdjustRateCover[0];
    adjustRateDamage[0] = pParam->adjustRateDamage[0];
    mAdjustRateCover[1] = pParam->mAdjustRateCover[1];
    adjustRateDamage[1] = pParam->adjustRateDamage[1];
    mAdjustRateCover[2] = pParam->mAdjustRateCover[2];
    adjustRateDamage[2] = pParam->adjustRateDamage[2];
    mAdjustRateCover[3] = pParam->mAdjustRateCover[3];
    adjustRateDamage[3] = pParam->adjustRateDamage[3];
    mAdjustRateCover[4] = pParam->mAdjustRateCover[4];
    adjustRateDamage[4] = pParam->adjustRateDamage[4];
    mAdjustRateCover[5] = pParam->mAdjustRateCover[5];
    adjustRateDamage[5] = pParam->adjustRateDamage[5];
    mAdjustRateCover[6] = pParam->mAdjustRateCover[6];
    adjustRateDamage[6] = pParam->adjustRateDamage[6];
    mAdjustRateCover[7] = pParam->mAdjustRateCover[7];
    adjustRateDamage[7] = pParam->adjustRateDamage[7];
    mAdjustRateCover[8] = pParam->mAdjustRateCover[8];
    adjustRateDamage[8] = pParam->adjustRateDamage[8];
    mAdjustRateCover[9] = pParam->mAdjustRateCover[9];
    adjustRateDamage[9] = pParam->adjustRateDamage[9];
}

inline uShlElementCover::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlElementCover::MyDTI uShlElementCover::DTI("uShlElementCover", &::uShlCustomConditionBase::DTI, 10976ul, 0u, 0u);

inline cShlParamElemntCover::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamElemntCover::MyDTI cShlParamElemntCover::DTI("cShlParamElemntCover", &::cShlParamCustomConditionBase::DTI, 608ul, 0u, 0u);

