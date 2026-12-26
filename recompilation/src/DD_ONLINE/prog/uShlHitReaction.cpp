// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlHitReaction.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cUnit.h"
#include "cpObjCollision.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sMain.h"
#include "uDDOModel.h"
#include "uShlBase.h"
#include "uShlCondition.h"
#include "uShlSpline.h"
#include "uShlStick.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void cHitReaction::update(f32 deltaTime) {
    for (u32 i = 0; i < 8; i++) {
        if (mCheckHitEfcCtrl[i].uId != 0xFFFF) {
            mCheckHitEfcCtrl[i].clearTimer -= deltaTime;
            if (mCheckHitEfcCtrl[i].clearTimer <= 0.0f) {
                mCheckHitEfcCtrl[i].uId = 0xFFFF;
                mCheckHitEfcCtrl[i].clearTimer = 0.0f;
            }
        }
    }
    if (mReactionCooldown > 0.0f) {
        mReactionCooldown -= sMain::getInstance()->getDeltaTime();
    }
}

const MtDTI& cShlParamHitReactionConditionStick::getDTI() const {
    return cShlParamHitReactionConditionStick::DTI;
}

inline void cShlParamHitReactionConditionStick::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamHitReactionConditionStick::DTI)->memFree(p_addr);
}

MtDTI& cShlParamHitReactionConditionStick::getShlDTI() const {
    return uShlHitReactionConditionStick::DTI;
}

void cShlParamHitReactionConditionStick::createProperty(MtPropertyList& s) {
    this->cShlParamCondition<uShlConditionStick, cShlParamStick>::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mCanChangeFrame", &mCanChangeFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mChangeEffectNo", &mChangeEffectNo, 0u, 0u);
}

void cShlParamHitReactionConditionStick::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    const cShlParamHitReactionConditionStick* pParam = static_cast<const cShlParamHitReactionConditionStick*>(pParamBase);
    stickOption = pParam->stickOption;
    isCondition = pParam->isCondition;
    isAdd = pParam->isAdd;
    goodStatus = pParam->goodStatus;
    badStatus = pParam->badStatus;
    HumanOriginalStatus = pParam->HumanOriginalStatus;
    mInfo.mIsSetActiveTime = pParam->mInfo.mIsSetActiveTime;
    mInfo.mActiveTime = pParam->mInfo.mActiveTime;
    mInfo.mBoostLv = pParam->mInfo.mBoostLv;
    mCanChangeFrame = pParam->mCanChangeFrame;
    mChangeEffectNo = pParam->mChangeEffectNo;
}

MtObject* cShlParamHitReactionConditionStick::MyDTI::newInstance() const {
    return new (16u) cShlParamHitReactionConditionStick;
}

const MtDTI& cShlParamHitReactionSpline::getDTI() const {
    return cShlParamHitReactionSpline::DTI;
}

MtDTI& cShlParamHitReactionSpline::getShlDTI() const {
    return uShlHitReactionSpline::DTI;
}

void cShlParamHitReactionSpline::createProperty(MtPropertyList& s) {
    this->cShlParamSpline::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mCanChangeFrame", &mCanChangeFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mChangeEffectNo", &mChangeEffectNo, 0u, 0u);
}

void cShlParamHitReactionSpline::copy(const cShlParamBase* pParamBase) {
    this->cShlParamSpline::copy(pParamBase);
    const cShlParamHitReactionSpline* pParam = static_cast<const cShlParamHitReactionSpline*>(pParamBase);
    mCanChangeFrame = pParam->mCanChangeFrame;
    mChangeEffectNo = pParam->mChangeEffectNo;
}

MtObject* cShlParamHitReactionSpline::MyDTI::newInstance() const {
    return new (16u) cShlParamHitReactionSpline;
}

const MtDTI& cShlParamHitReactionStick::getDTI() const {
    return cShlParamHitReactionStick::DTI;
}

inline void cShlParamHitReactionStick::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamHitReactionStick::DTI)->memFree(p_addr);
}

MtDTI& cShlParamHitReactionStick::getShlDTI() const {
    return uShlHitReactionStick::DTI;
}

void cShlParamHitReactionStick::createProperty(MtPropertyList& s) {
    this->cShlParamStick::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mCanChangeFrame", &mCanChangeFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mChangeEffectNo", &mChangeEffectNo, 0u, 0u);
}

void cShlParamHitReactionStick::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    const cShlParamHitReactionStick* pParam = static_cast<const cShlParamHitReactionStick*>(pParamBase);
    stickOption = pParam->stickOption;
    mCanChangeFrame = pParam->mCanChangeFrame;
    mChangeEffectNo = pParam->mChangeEffectNo;
}

MtObject* cShlParamHitReactionStick::MyDTI::newInstance() const {
    return new (16u) cShlParamHitReactionStick;
}

const MtDTI& uShlHitReactionConditionStick::getDTI() const {
    return uShlHitReactionConditionStick::DTI;
}

uShlHitReactionConditionStick::~uShlHitReactionConditionStick() {
    // Approximate from the ELF
}

void uShlHitReactionConditionStick::initSub() {
    this->uShlStick::initSub();
    if (getOwner() == nullptr) {
        return;
    }
    mHitReaction.mCheckHitEfcCtrl[0].uId = getOwner()->getUnitParam();
    mHitReaction.mCheckHitEfcCtrl[0].clearTimer = 2.0f;
}

void uShlHitReactionConditionStick::updateSub() {
    this->uShlStick::updateSub();
    mHitReaction.update(getDeltaTime());
}

void uShlHitReactionConditionStick::callbackCheck(cHitInfo* pHitInfo) {
    uShlBase::callbackCheck(pHitInfo);
    if (getShlParam()->mChangeEffectNo < 0) {
        return;
    }
    if (!mHitReaction.isCallEffect(pHitInfo, getShlParam()->mCanChangeFrame)) {
        return;
    }
    if (mpEfcHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandle, 4);
        mpEfcHandle = nullptr;
    }
    mpEfcHandle = nullptr;
    if (mprEpv == nullptr || getShlParam()->epvNoShl < 0) {
        return;
    }
    if (mpOwner != nullptr && !mpOwner->mIsPlayer && (getShlParam()->efOption & cShlParamBase::EO_PL_ONLY) != 0) {
        return;
    }
    sEffectExt::EfcParam param;
    if ((getShlParam()->efOption & cShlParamBase::EO_SHL_CONST) != 0) {
        param.setParent(getEfctParent(), -1);
    } else {
        param.setPos(mPos);
    }
    uDDOModel* pOrigin = this;
    if ((getShlParam()->efOption & cShlParamBase::EO_ORIGIN_ONER) != 0) {
        pOrigin = mpOwner;
    }
    param.setMaterialFlag(mMaterialFlag);
    mpEfcHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(getEpvResource(), getEpvIndex(), getShlParam()->mChangeEffectNo, param, pOrigin);
}

MtObject* uShlHitReactionConditionStick::MyDTI::newInstance() const {
    return new (16u) uShlHitReactionConditionStick;
}

const MtDTI& uShlHitReactionSpline::getDTI() const {
    return uShlHitReactionSpline::DTI;
}

uShlHitReactionSpline::~uShlHitReactionSpline() {
}

void uShlHitReactionSpline::initSub() {
    this->uShlSpline::initSub();
    if (getOwner() == nullptr) {
        return;
    }
    mHitReaction.mCheckHitEfcCtrl[0].uId = getOwner()->getUnitParam();
    mHitReaction.mCheckHitEfcCtrl[0].clearTimer = 2.0f;
}

void uShlHitReactionSpline::updateSub() {
    this->uShlSpline::updateSub();
    mHitReaction.update(getDeltaTime());
}

void uShlHitReactionSpline::callbackCheck(cHitInfo* pHitInfo) {
    uShlBase::callbackCheck(pHitInfo);
    if (getShlParam()->mChangeEffectNo < 0) {
        return;
    }
    if (!mHitReaction.isCallEffect(pHitInfo, getShlParam()->mCanChangeFrame)) {
        return;
    }
    if (mpEfcHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandle, 4);
        mpEfcHandle = nullptr;
    }
    mpEfcHandle = nullptr;
    if (mprEpv == nullptr || getShlParam()->epvNoShl < 0) {
        return;
    }
    if (mpOwner != nullptr && !mpOwner->mIsPlayer && (getShlParam()->efOption & cShlParamBase::EO_PL_ONLY) != 0) {
        return;
    }
    sEffectExt::EfcParam param;
    if ((getShlParam()->efOption & cShlParamBase::EO_SHL_CONST) != 0) {
        param.setParent(getEfctParent(), -1);
    } else {
        param.setPos(mPos);
    }
    uDDOModel* pOrigin = this;
    if ((getShlParam()->efOption & cShlParamBase::EO_ORIGIN_ONER) != 0) {
        pOrigin = mpOwner;
    }
    param.setMaterialFlag(mMaterialFlag);
    mpEfcHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(getEpvResource(), getEpvIndex(), getShlParam()->mChangeEffectNo, param, pOrigin);
}

MtObject* uShlHitReactionSpline::MyDTI::newInstance() const {
    return new (16u) uShlHitReactionSpline;
}

const MtDTI& uShlHitReactionStick::getDTI() const {
    return uShlHitReactionStick::DTI;
}

uShlHitReactionStick::~uShlHitReactionStick() {
}

void uShlHitReactionStick::initSub() {
    this->uShlStick::initSub();
    if (getOwner() == nullptr) {
        return;
    }
    mHitReaction.mCheckHitEfcCtrl[0].uId = getOwner()->getUnitParam();
    mHitReaction.mCheckHitEfcCtrl[0].clearTimer = 2.0f;
}

void uShlHitReactionStick::updateSub() {
    this->uShlStick::updateSub();
    mHitReaction.update(getDeltaTime());
}

void uShlHitReactionStick::callbackCheck(cHitInfo* pHitInfo) {
    uShlBase::callbackCheck(pHitInfo);
    if (getShlParam()->mChangeEffectNo < 0) {
        return;
    }
    if (!mHitReaction.isCallEffect(pHitInfo, getShlParam()->mCanChangeFrame)) {
        return;
    }
    if (mpEfcHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandle, 4);
        mpEfcHandle = nullptr;
    }
    mpEfcHandle = nullptr;
    if (mprEpv == nullptr || getShlParam()->epvNoShl < 0) {
        return;
    }
    if (mpOwner != nullptr && !mpOwner->mIsPlayer && (getShlParam()->efOption & cShlParamBase::EO_PL_ONLY) != 0) {
        return;
    }
    sEffectExt::EfcParam param;
    if ((getShlParam()->efOption & cShlParamBase::EO_SHL_CONST) != 0) {
        param.setParent(getEfctParent(), -1);
    } else {
        param.setPos(mPos);
    }
    uDDOModel* pOrigin = this;
    if ((getShlParam()->efOption & cShlParamBase::EO_ORIGIN_ONER) != 0) {
        pOrigin = mpOwner;
    }
    param.setMaterialFlag(mMaterialFlag);
    mpEfcHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(getEpvResource(), getEpvIndex(), getShlParam()->mChangeEffectNo, param, pOrigin);
}

MtObject* uShlHitReactionStick::MyDTI::newInstance() const {
    return new (16u) uShlHitReactionStick;
}

inline uShlHitReactionSpline::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlHitReactionSpline::MyDTI uShlHitReactionSpline::DTI("uShlHitReactionSpline", &::uShlSpline::DTI, 11536ul, 0u, 0u);

inline cShlParamHitReactionSpline::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamHitReactionSpline::MyDTI cShlParamHitReactionSpline::DTI("cShlParamHitReactionSpline", &::cShlParamSpline::DTI, 512ul, 0u, 0u);

inline uShlHitReactionStick::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlHitReactionStick::MyDTI uShlHitReactionStick::DTI("uShlHitReactionStick", &::uShlStick::DTI, 11008ul, 0u, 0u);

inline cShlParamHitReactionStick::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamHitReactionStick::MyDTI cShlParamHitReactionStick::DTI("cShlParamHitReactionStick", &::cShlParamStick::DTI, 368ul, 0u, 0u);

inline cShlParamHitReactionConditionStick::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamHitReactionConditionStick::MyDTI cShlParamHitReactionConditionStick::DTI("cShlParamHitReactionConditionStick", &::cShlParamCondition<uShlCondition<uShlStick>, cShlParamStick>::DTI, 416ul, 0u, 0u);

