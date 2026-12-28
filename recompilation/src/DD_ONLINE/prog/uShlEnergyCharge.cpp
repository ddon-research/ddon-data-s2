// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlEnergyCharge.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "../../XFramework/cResource.h"
#include "cpObjCollision.h"
#include "cpShlShotCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "uControl.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cShlParamEnergyCharge::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamEnergyCharge::DTI)->memFree(p_addr);
}

MtObject* uShlEnergyCharge::MyDTI::newInstance() const {
    return new (16u) uShlEnergyCharge;
}

MtObject* cShlParamEnergyCharge::MyDTI::newInstance() const {
    return new (16u) cShlParamEnergyCharge;
}

uShlEnergyCharge::~uShlEnergyCharge() {
}

void uShlEnergyCharge::updatePtr() {
    this->uShlBase::updatePtr();
}

void uShlEnergyCharge::setup() {
    uShlBase::setup();
    mDamageLimit = getShlParam()->mMaxPowerVal;
}

void uShlEnergyCharge::updateSub() {
}

void uShlEnergyCharge::callbackCheck(cHitInfo* pHitInfo) {
    this->uShlBase::callbackCheck(pHitInfo);
}

void uShlEnergyCharge::callbackDamage(cHitInfo* pHitInfo) {
    this->uShlBase::callbackDamage(pHitInfo);
}

void uShlEnergyCharge::executeAddDamage() {
    if (mDamageShlIntervalTime > 0.0f) {
        mDamage = 0.0f + mDamage;
    } else {
        mDamage = mDamage + 1.0f;
    }
}

void uShlEnergyCharge::kill() {
    if (this->mpOwner != nullptr) {
        this->setFinishEfct();
    }
    if (this->mShotReqInfo.isNotifyDelete()) {
        if (this->mpOwner != nullptr) {
            this->mpOwner->notifyDeleteShell(this->mShotReqInfo.getWork());
        }
    }
    this->mLockOnTarget = nullptr;
    this->requestLoopStopSE();
    MtVector3 finishSePos(this->mPos);
    uCoord* pParent = this->uCoord::getParent();
    if (pParent != nullptr) {
        finishSePos = pParent->mPos;
    }
    this->requestSE(this->getShlParam()->seNoFinish, finishSePos);
    this->requestShlVibration(2);
    this->requestCmnCastSE(30);
    if (this->mpEfcHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(this->mpEfcHandle, 4);
        this->mpEfcHandle = nullptr;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(&this->mEnchantEfcHandle, 1);
    if (this->mprEpv != nullptr) {
        this->mprEpv->release();
        this->mprEpv = nullptr;
    }
    if (this->mprSE != nullptr) {
        this->mprSE->release();
        this->mprSE = nullptr;
    }
    this->mpAtkNode = nullptr;
    this->getObjCollisionPtr()->mGripAttackOnly.clear();
    uControl* pCtrl = this->getCtrl();
    if (pCtrl != nullptr) {
        pCtrl->disconnectModel(false);
        pCtrl->kill();
    }
    uDDOModel::kill();
}

void cShlParamEnergyCharge::createProperty(MtPropertyList& s) {
    this->cShlParamBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxPowerVal", &mMaxPowerVal, 0u, 0u);
}

const MtDTI& cShlParamEnergyCharge::getDTI() const {
    return cShlParamEnergyCharge::DTI;
}

MtDTI& cShlParamEnergyCharge::getShlDTI() const {
    return uShlEnergyCharge::DTI;
}

void cShlParamEnergyCharge::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    const cShlParamEnergyCharge* pParam = static_cast<const cShlParamEnergyCharge*>(pParamBase);
    mMaxPowerVal = pParam->mMaxPowerVal;
}

const MtDTI& uShlEnergyCharge::getDTI() const {
    return uShlEnergyCharge::DTI;
}

inline uShlEnergyCharge::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlEnergyCharge::MyDTI uShlEnergyCharge::DTI("uShlEnergyCharge", &::uShlBase::DTI, 10928ul, 0u, 0u);

inline cShlParamEnergyCharge::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamEnergyCharge::MyDTI cShlParamEnergyCharge::DTI("cShlParamEnergyCharge", &::cShlParamBase::DTI, 368ul, 0u, 0u);

