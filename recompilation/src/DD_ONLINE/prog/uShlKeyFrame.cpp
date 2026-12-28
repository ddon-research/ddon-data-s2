// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlKeyFrame.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtEaseCurve.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/uCoord.h"
#include "uShlBase.h"
#include "uShlSpeed.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cShlParamKeyFrame<uShlKeyFrame<uShlBase>, cShlParamBase>::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamKeyFrame<uShlKeyFrame<uShlBase>, cShlParamBase>::DTI)->memFree(p_addr);
}

cShlParamKeyFrame<uShlKeyFrame<uShlBase>, cShlParamBase>::~cShlParamKeyFrame() {
}

inline cShlParamKeyFrame<uShlKeyFrame<uShlBase>, cShlParamBase>::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamKeyFrame<uShlKeyFrame<uShlBase>, cShlParamBase>::MyDTI cShlParamKeyFrame<uShlKeyFrame<uShlBase>, cShlParamBase>::DTI("cShlParamKeyFrameBase", &::cShlParamBase::DTI, 448ul, 0u, 0u);

inline void cShlParamKeyFrame<uShlKeyFrame<uShlSpeed>, cShlParamSpeed>::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamKeyFrame<uShlKeyFrame<uShlSpeed>, cShlParamSpeed>::DTI)->memFree(p_addr);
}

cShlParamKeyFrame<uShlKeyFrame<uShlSpeed>, cShlParamSpeed>::~cShlParamKeyFrame() {
}

inline cShlParamKeyFrame<uShlKeyFrame<uShlSpeed>, cShlParamSpeed>::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamKeyFrame<uShlKeyFrame<uShlSpeed>, cShlParamSpeed>::MyDTI cShlParamKeyFrame<uShlKeyFrame<uShlSpeed>, cShlParamSpeed>::DTI("cShlParamKeyFrameSpeed", &::cShlParamSpeed::DTI, 592ul, 0u, 0u);

MtObject* uShlKeyFrame<uShlBase>::MyDTI::newInstance() const {
    return new (16u) uShlKeyFrame<uShlBase>;
}

MtObject* uShlKeyFrame<uShlSpeed>::MyDTI::newInstance() const {
    return new (16u) uShlKeyFrame<uShlSpeed>;
}

MtObject* cShlParamKeyFrame<uShlKeyFrame<uShlBase>, cShlParamBase>::MyDTI::newInstance() const {
    return new (16u) ::cShlParamKeyFrame<uShlKeyFrame<uShlBase>, cShlParamBase>;
}

MtObject* cShlParamKeyFrame<uShlKeyFrame<uShlSpeed>, cShlParamSpeed>::MyDTI::newInstance() const {
    return new (16u) ::cShlParamKeyFrame<uShlKeyFrame<uShlSpeed>, cShlParamSpeed>;
}

MtUI* cShlParamKeyFrame<uShlKeyFrame<uShlSpeed>, cShlParamSpeed>::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void cShlParamKeyFrame<uShlKeyFrame<uShlSpeed>, cShlParamSpeed>::createProperty(MtPropertyList& s) {
    this->::cShlParamSpeed::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "type", reinterpret_cast<s32*>(&this->type), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "curve", reinterpret_cast<s32*>(&this->curve), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "valueScale", &this->valueScale, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "keyFrame", &this->keyFrame, 0u, 0u);
}

const MtDTI& cShlParamKeyFrame<uShlKeyFrame<uShlSpeed>, cShlParamSpeed>::getDTI() const {
    return cShlParamKeyFrame<uShlKeyFrame<uShlSpeed>, cShlParamSpeed>::DTI;
}

MtDTI& cShlParamKeyFrame<uShlKeyFrame<uShlSpeed>, cShlParamSpeed>::getShlDTI() const {
    return ::uShlKeyFrame<uShlSpeed>::DTI;
}

void cShlParamKeyFrame<uShlKeyFrame<uShlSpeed>, cShlParamSpeed>::copy(const cShlParamBase* pParamBase) {
    this->::cShlParamSpeed::copy(pParamBase);
    const cShlParamKeyFrame<uShlKeyFrame<uShlSpeed>, cShlParamSpeed>::ThisClass* pParam = static_cast<const cShlParamKeyFrame<uShlKeyFrame<uShlSpeed>, cShlParamSpeed>::ThisClass*>(pParamBase);
    this->type = pParam->type;
    this->curve = pParam->curve;
    this->valueScale = pParam->valueScale;
    this->keyFrame.keyNum = pParam->keyFrame.keyNum;
    this->keyFrame.value[0] = pParam->keyFrame.value[0];
    this->keyFrame.value[1] = pParam->keyFrame.value[1];
    this->keyFrame.value[2] = pParam->keyFrame.value[2];
    this->keyFrame.value[3] = pParam->keyFrame.value[3];
    this->keyFrame.value[4] = pParam->keyFrame.value[4];
    this->keyFrame.value[5] = pParam->keyFrame.value[5];
    this->keyFrame.value[6] = pParam->keyFrame.value[6];
    this->keyFrame.value[7] = pParam->keyFrame.value[7];
    this->effectTimer = pParam->effectTimer;
}

MtUI* cShlParamKeyFrame<uShlKeyFrame<uShlBase>, cShlParamBase>::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void cShlParamKeyFrame<uShlKeyFrame<uShlBase>, cShlParamBase>::createProperty(MtPropertyList& s) {
    this->::cShlParamBase::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "type", reinterpret_cast<s32*>(&this->type), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "curve", reinterpret_cast<s32*>(&this->curve), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "valueScale", &this->valueScale, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "keyFrame", &this->keyFrame, 0u, 0u);
}

const MtDTI& cShlParamKeyFrame<uShlKeyFrame<uShlBase>, cShlParamBase>::getDTI() const {
    return cShlParamKeyFrame<uShlKeyFrame<uShlBase>, cShlParamBase>::DTI;
}

MtDTI& cShlParamKeyFrame<uShlKeyFrame<uShlBase>, cShlParamBase>::getShlDTI() const {
    return ::uShlKeyFrame<uShlBase>::DTI;
}

void cShlParamKeyFrame<uShlKeyFrame<uShlBase>, cShlParamBase>::copy(const cShlParamBase* pParamBase) {
    this->::cShlParamBase::copy(pParamBase);
    const cShlParamKeyFrame<uShlKeyFrame<uShlBase>, cShlParamBase>::ThisClass* pParam = static_cast<const cShlParamKeyFrame<uShlKeyFrame<uShlBase>, cShlParamBase>::ThisClass*>(pParamBase);
    this->type = pParam->type;
    this->curve = pParam->curve;
    this->valueScale = pParam->valueScale;
    this->keyFrame.keyNum = pParam->keyFrame.keyNum;
    this->keyFrame.value[0] = pParam->keyFrame.value[0];
    this->keyFrame.value[1] = pParam->keyFrame.value[1];
    this->keyFrame.value[2] = pParam->keyFrame.value[2];
    this->keyFrame.value[3] = pParam->keyFrame.value[3];
    this->keyFrame.value[4] = pParam->keyFrame.value[4];
    this->keyFrame.value[5] = pParam->keyFrame.value[5];
    this->keyFrame.value[6] = pParam->keyFrame.value[6];
    this->keyFrame.value[7] = pParam->keyFrame.value[7];
    this->effectTimer = pParam->effectTimer;
}

const MtDTI& uShlKeyFrame<uShlSpeed>::getDTI() const {
    return uShlKeyFrame<uShlSpeed>::DTI;
}

void uShlKeyFrame<uShlSpeed>::updateSub() {
    const cShlParamKeyFrame<uShlKeyFrame<uShlSpeed>, cShlParamSpeed>* pParam = static_cast<const cShlParamKeyFrame<uShlKeyFrame<uShlSpeed>, cShlParamSpeed>*>(getShlParamBase());
    uShlSpeed::updateSub();
    if (pParam->curve == cShlParamKeyFrame<uShlKeyFrame<uShlSpeed>, cShlParamSpeed>::CURVE_LINEAR) {
        updateKeyFrame(pParam->keyFrame.getValue(getTimer()) * pParam->valueScale);
    } else {
        f32 rate = getTimer() / mTimeMax;
        updateKeyFrame(mCurve.getValue(rate) * pParam->valueScale);
    }
}

void uShlKeyFrame<uShlSpeed>::initSub() {
    const cShlParamKeyFrame<uShlKeyFrame<uShlSpeed>, cShlParamSpeed>* pParam = static_cast<const cShlParamKeyFrame<uShlKeyFrame<uShlSpeed>, cShlParamSpeed>*>(getShlParamBase());
    uShlSpeed::initSub();
    if (pParam->curve == cShlParamKeyFrame<uShlKeyFrame<uShlSpeed>, cShlParamSpeed>::CURVE_SPLINE) {
        u32 max = pParam->keyFrame.keyNum;
        mTimeMax = pParam->keyFrame.value[max - 1].key;
        for (u32 i = 0; i < max && i < MtHermiteCurve::MAX_COUNT; i++) {
            mCurve.x[i] = pParam->keyFrame.value[i].key / mTimeMax;
            mCurve.y[i] = pParam->keyFrame.value[i].value;
        }
    }
}

const MtDTI& uShlKeyFrame<uShlBase>::getDTI() const {
    return uShlKeyFrame<uShlBase>::DTI;
}

void uShlKeyFrame<uShlBase>::updateSub() {
    const cShlParamKeyFrame<uShlKeyFrame<uShlBase>, cShlParamBase>* pParam = static_cast<const cShlParamKeyFrame<uShlKeyFrame<uShlBase>, cShlParamBase>*>(getShlParamBase());
    uShlBase::updateSub();
    if (pParam->curve == cShlParamKeyFrame<uShlKeyFrame<uShlBase>, cShlParamBase>::CURVE_LINEAR) {
        updateKeyFrame(pParam->keyFrame.getValue(getTimer()) * pParam->valueScale);
    } else {
        f32 rate = getTimer() / mTimeMax;
        updateKeyFrame(mCurve.getValue(rate) * pParam->valueScale);
    }
}

void uShlKeyFrame<uShlBase>::initSub() {
    const cShlParamKeyFrame<uShlKeyFrame<uShlBase>, cShlParamBase>* pParam = static_cast<const cShlParamKeyFrame<uShlKeyFrame<uShlBase>, cShlParamBase>*>(getShlParamBase());
    uShlBase::initSub();
    if (pParam->curve == cShlParamKeyFrame<uShlKeyFrame<uShlBase>, cShlParamBase>::CURVE_SPLINE) {
        u32 max = pParam->keyFrame.keyNum;
        mTimeMax = pParam->keyFrame.value[max - 1].key;
        for (u32 i = 0; i < max && i < MtHermiteCurve::MAX_COUNT; i++) {
            mCurve.x[i] = pParam->keyFrame.value[i].key / mTimeMax;
            mCurve.y[i] = pParam->keyFrame.value[i].value;
        }
    }
}

