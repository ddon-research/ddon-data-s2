// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlFriendSupport.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cEfcHandle.h"
#include "../../XFramework/cUnit.h"
#include "cpEffectProvider.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cShlParamFriendSupport::getDTI() const {
    return cShlParamFriendSupport::DTI;
}

inline void cShlParamFriendSupport::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamFriendSupport::DTI)->memFree(p_addr);
}

MtDTI& cShlParamFriendSupport::getShlDTI() const {
    return uShlFriendSupport::DTI;
}

cShlParamFriendSupport::~cShlParamFriendSupport() {
}

void cShlParamFriendSupport::createProperty(MtPropertyList& s) {
    this->cShlParamBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mCheckShl", &mCheckShl, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mConstInterval", &mConstInterval, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpeedInit", &mSpeedInit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAccel", &mAccel, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpeedLimit", &mSpeedLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDistanceLimit", &mDistanceLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFlgStopArrive", &mFlgStopArrive, 0u, 0u);
}

void cShlParamFriendSupport::createPropertyEffect(MtPropertyList& s) {
    this->cShlParamBase::createPropertyEffect(s);
    s << MtProperty(static_cast<MtObject*>(this), "mJobCommonEffectIndex", &mJobCommonEffectIndex, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJobCommonEffectNo", &mJobCommonEffectNo, 0u, 0u);
}

void cShlParamFriendSupport::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    const cShlParamFriendSupport* pParam = static_cast<const cShlParamFriendSupport*>(pParamBase);
    mCheckShl = pParam->mCheckShl;
    mConstInterval = pParam->mConstInterval;
    mSpeedInit = pParam->mSpeedInit;
    mAccel = pParam->mAccel;
    mSpeedLimit = pParam->mSpeedLimit;
    mDistanceLimit = pParam->mDistanceLimit;
    mFlgStopArrive = pParam->mFlgStopArrive;
    mJobCommonEffectIndex = pParam->mJobCommonEffectIndex;
    mJobCommonEffectNo = pParam->mJobCommonEffectNo;
}

MtObject* cShlParamFriendSupport::MyDTI::newInstance() const {
    return new (16u) cShlParamFriendSupport;
}

const MtDTI& uShlFriendSupport::getDTI() const {
    return uShlFriendSupport::DTI;
}

const cShlParamFriendSupport* uShlFriendSupport::getShlParam() const {
    return static_cast<const cShlParamFriendSupport*>(getShlParamBase());
}

uShlFriendSupport::~uShlFriendSupport() {
}

void uShlFriendSupport::initSub() {
    uShlBase::initSub();
    const cShlParamFriendSupport* pParam = static_cast<const cShlParamFriendSupport*>(getShlParamBase());
    if (pParam != nullptr) {
        uDDOModel* pHuman = getOwner();
        if (pHuman != nullptr && pHuman->isHuman() && pParam->mJobCommonEffectIndex > 0) {
            rEffectProvider* pEpv = pHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
            sEffectExt::EfcParam param;
            param.setParent(this, -1);
            mpJobCommonEfcHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, pParam->mJobCommonEffectIndex, pParam->mJobCommonEffectNo, param, pHuman);
        }
        mSpeedY = pParam->mSpeedInit;
    }
}

void uShlFriendSupport::callbackCheck(cHitInfo* pHitInfo) {
    this->uShlBase::callbackCheck(pHitInfo);
}

__attribute__((weak)) void uShlFriendSupport::updateSub() {
    DDON_STUB("uShlFriendSupport::updateSub")
    /* stub */
}

void uShlFriendSupport::updateEfcHandle() {
    this->uShlBase::updateEfcHandle();
    if (mpJobCommonEfcHandle == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpJobCommonEfcHandle)) {
        return;
    }
    mpJobCommonEfcHandle->mpOwner = nullptr;
    mpJobCommonEfcHandle = nullptr;
}

void uShlFriendSupport::kill() {
    this->uShlBase::kill();
    if (mpJobCommonEfcHandle == nullptr) {
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpJobCommonEfcHandle, 4u);
    mpJobCommonEfcHandle = nullptr;
}

MtObject* uShlFriendSupport::MyDTI::newInstance() const {
    return new (16u) uShlFriendSupport;
}

inline uShlFriendSupport::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlFriendSupport::MyDTI uShlFriendSupport::DTI("uShlFriendSupport", &::uShlBase::DTI, 10944ul, 0u, 0u);

inline cShlParamFriendSupport::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamFriendSupport::MyDTI cShlParamFriendSupport::DTI("cShlParamFriendSupport", &::cShlParamBase::DTI, 400ul, 0u, 0u);

