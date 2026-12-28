// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpShlKeyFrame.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtEaseCurve.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cpComponent.h"
#include "cpShlBase.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/uCoord.h"
#include "uShlBase.h"
#include "uShlComponentCtrl.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cShlParamCompKeyFrame::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamCompKeyFrame::DTI)->memFree(p_addr);
}

MtObject* cpShlKeyFrame::MyDTI::newInstance() const {
    return new (16u) cpShlKeyFrame;
}

void cpShlKeyFrame::initSub() {
    cpShlBase::initSub();
    cShlParamCompKeyFrame* pParam = static_cast<cShlParamCompKeyFrame*>(mpParam);
    if (pParam->curve == cShlParamCompKeyFrame::CURVE_SPLINE) {
        u32 max = pParam->keyFrame.keyNum;
        mTimeMax = pParam->keyFrame.value[max - 1].key;
        for (u32 i = 0; i < max && i < MtHermiteCurve::MAX_COUNT; i++) {
            mCurve.x[i] = pParam->keyFrame.value[i].key / mTimeMax;
            mCurve.y[i] = pParam->keyFrame.value[i].value;
        }
    }
}

void cpShlKeyFrame::updateSub() {
    cpShlBase::updateSub();
    uShlComponentCtrl* pShl = static_cast<uShlComponentCtrl*>(getOwner());
    cShlParamCompKeyFrame* pParam = static_cast<cShlParamCompKeyFrame*>(mpParam);
    if (pParam->curve == cShlParamCompKeyFrame::CURVE_LINEAR) {
        updateKeyFrame(pParam->keyFrame.getValue(pShl->getTimer()) * pParam->valueScale);
    } else {
        f32 rate = pShl->getTimer() / mTimeMax;
        updateKeyFrame(mCurve.getValue(rate) * pParam->valueScale);
    }
}

MtObject* cShlParamCompKeyFrame::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cShlParamCompKeyFrame::DTI)->memAlloc(sizeof(cShlParamCompKeyFrame), 16u, cShlParamCompKeyFrame::DTI.getID())) cShlParamCompKeyFrame;
}

const MtDTI& cpShlKeyFrame::getDTI() const {
    return cpShlKeyFrame::DTI;
}

void cShlParamCompKeyFrame::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "type", reinterpret_cast<s32*>(&type), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "curve", reinterpret_cast<s32*>(&curve), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "valueScale", &valueScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "keyFrame", &keyFrame, 0u, 0u);
}

const MtDTI& cShlParamCompKeyFrame::getDTI() const {
    return cShlParamCompKeyFrame::DTI;
}

const MtDTI& cShlParamCompKeyFrame::getComponentDTI() const {
    return cpShlKeyFrame::DTI;
}

void cShlParamCompKeyFrame::copy(const cShlParamComponent* pParamBase) {
    this->cShlParamComponent::copy(pParamBase);
    const cShlParamCompKeyFrame* pParam = static_cast<const cShlParamCompKeyFrame*>(pParamBase);
    type = pParam->type;
    curve = pParam->curve;
    valueScale = pParam->valueScale;
    keyFrame.keyNum = pParam->keyFrame.keyNum;
    keyFrame.value[0] = pParam->keyFrame.value[0];
    keyFrame.value[1] = pParam->keyFrame.value[1];
    keyFrame.value[2] = pParam->keyFrame.value[2];
    keyFrame.value[3] = pParam->keyFrame.value[3];
    keyFrame.value[4] = pParam->keyFrame.value[4];
    keyFrame.value[5] = pParam->keyFrame.value[5];
    keyFrame.value[6] = pParam->keyFrame.value[6];
    keyFrame.value[7] = pParam->keyFrame.value[7];
    effectTimer = pParam->effectTimer;
}

inline cpShlKeyFrame::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpShlKeyFrame::MyDTI cpShlKeyFrame::DTI("cpShlKeyFrame", &::cpShlBase::DTI, 160ul, 0u, 0u);

inline cShlParamCompKeyFrame::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamCompKeyFrame::MyDTI cShlParamCompKeyFrame::DTI("cShlParamCompKeyFrame", &::cShlParamComponent::DTI, 104ul, 0u, 0u);

