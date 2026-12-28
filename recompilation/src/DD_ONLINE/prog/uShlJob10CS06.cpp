// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlJob10CS06.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uShlBase.h"
#include "uShlCustomSpline.h"
#include "uShlSpline.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uShlJob10CS06::MyDTI::newInstance() const {
    return new (16u) uShlJob10CS06;
}

MtObject* cShlParamJob10CS06::MyDTI::newInstance() const {
    return new (16u) cShlParamJob10CS06;
}

uShlJob10CS06::~uShlJob10CS06() {
}

void uShlJob10CS06::updatePtr() {
    this->uShlBase::updatePtr();
}

void uShlJob10CS06::setup() {
    this->uShlSpline::setup();
}

void uShlJob10CS06::callChargeEfc() {
    if (getOwner() != nullptr) {
        uDDOModel* pOrigin = getOwner();
        sEffectExt::EfcParam param;
        param.setParent(this, -1);
        param.setMaterialFlag(mMaterialFlag);
        if ((getShlParam()->efOption & cShlParamBase::EO_ORIGIN_ONER) == 0) {
            pOrigin = this;
        }
        static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(mprEpv, getEpvIndex(), 4, param, pOrigin);
    }
}

void uShlJob10CS06::callChargeSe() {
    if (mpOwner == nullptr) {
        return;
    }
    requestSE(101, static_cast<uCoord*>(this));
}

void uShlJob10CS06::callMaxChargeEfc() {
    if (mpEfcHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandle, 4u);
        mpEfcHandle = nullptr;
    }
    mpEfcHandle = nullptr;
    if (getOwner() != nullptr) {
        uDDOModel* pOrigin = getOwner();
        sEffectExt::EfcParam param;
        param.setParent(this, -1);
        param.setMaterialFlag(mMaterialFlag);
        if ((getShlParamBase()->efOption & cShlParamBase::EO_ORIGIN_ONER) == 0) {
            pOrigin = this;
        }
        mpEfcHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(mprEpv, getEpvIndex(), 2, param, pOrigin);
        requestLoopStopSE();
        requestSE(106, this, getShlParamBase()->seLoopJoint);
        requestSE(212, this, getShlParamBase()->seLoopJoint);
        mIsRequestLoopStopSE = false;
    }
}

void uShlJob10CS06::kill() {
    this->uShlBase::kill();
}

void cShlParamJob10CS06::createProperty(MtPropertyList& s) {
    this->cShlParamCustomSpline::createProperty(s);
}

const MtDTI& cShlParamJob10CS06::getDTI() const {
    return cShlParamJob10CS06::DTI;
}

MtDTI& cShlParamJob10CS06::getShlDTI() const {
    return uShlJob10CS06::DTI;
}

void cShlParamJob10CS06::copy(const cShlParamBase* pParamBase) {
    cShlParamSpline::copy(pParamBase);
    const cShlParamCustomSpline* pParam = static_cast<const cShlParamCustomSpline*>(pParamBase);
    mCustomTime[0] = pParam->mCustomTime[0];
    mCustomTime[1] = pParam->mCustomTime[1];
    mCustomTime[2] = pParam->mCustomTime[2];
    mCustomTime[3] = pParam->mCustomTime[3];
    mCustomTime[4] = pParam->mCustomTime[4];
    mCustomTime[5] = pParam->mCustomTime[5];
    mCustomTime[6] = pParam->mCustomTime[6];
    mCustomTime[7] = pParam->mCustomTime[7];
    mCustomTime[8] = pParam->mCustomTime[8];
    mCustomTime[9] = pParam->mCustomTime[9];
    mMyCustomSkillId = pParam->mMyCustomSkillId;
}

const MtDTI& uShlJob10CS06::getDTI() const {
    return uShlJob10CS06::DTI;
}

inline uShlJob10CS06::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlJob10CS06::MyDTI uShlJob10CS06::DTI("uShlJob10CS06", &::uShlCustomSpline::DTI, 11472ul, 0u, 0u);

inline cShlParamJob10CS06::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamJob10CS06::MyDTI cShlParamJob10CS06::DTI("cShlParamJob10CS06", &::cShlParamCustomSpline::DTI, 560ul, 0u, 0u);

