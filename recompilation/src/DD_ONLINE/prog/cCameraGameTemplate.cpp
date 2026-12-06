// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCameraGameTemplate.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtEaseCurve.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../generated/shared/nCameraGame.h"
#include "nDDOUtility.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sWorkRate.h"
#include "../../XFramework/uCamera.h"
#include "uCameraGame.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cCamExParamTemplate::getDTI() const {
    return cCamExParamTemplate::DTI;
}

void* cCamExParamTemplate::operator new(size_t sz, u32 align) {
    return cCamExParamTemplate::getAllocator()->memAlloc(sz, align, cCamExParamTemplate::DTI.getID());
}

inline void cCamExParamTemplate::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cCamExParamTemplate::DTI)->memFree(p_addr);
}

void cCamExParamTemplate::createProperty(MtPropertyList& s) {
    createPropertyCommon(s);
    createPropertyCameraTarget(s);
    createPropertyCoord(s);
    createPropertyInterporate(s);
    createPropertyCtrl(s);
    createPropertyChangeInterporate(s);
    createPropertyAdjust(s);
    createPropertyEx(s);
    s << MtProperty(static_cast<MtObject*>(this), "mTemplateParamArray", static_cast<MtObject*>(&mTemplateParamArray), 0u, 0u);
}

cCamExParamTemplate::~cCamExParamTemplate() {
    // Approximate from the ELF
}

__attribute__((weak)) cCamImpBase* cCamExParamTemplate::createCamImpInstance(uCameraGame* pCamera) const {
    cCamImpTemplate* t1 = new (16) cCamImpTemplate();
    constexpr size_t t2 = 0x20;
    constexpr size_t t3 = 0x8;
    // workaround
    *reinterpret_cast<const cCamExParam**>(reinterpret_cast<u8*>(t1) + t2) = this;
    *reinterpret_cast<uCameraGame**>(reinterpret_cast<u8*>(t1) + t3) = pCamera;
    return t1;
}

__attribute__((weak)) void cCamExParamTemplate::copy(const cCamExParam* pParam) {
    DDON_STUB("cCamExParamTemplate::copy")
    /* stub */
}

inline cCamExParamTemplate::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamExParamTemplate::MyDTI cCamExParamTemplate::DTI("cCamExParamTemplate", &::cCamExParam::DTI, 512ul, 0u, 0u);

__attribute__((weak)) MtObject* cCamExParamTemplate::MyDTI::newInstance() const {
    return new (16u) cCamExParamTemplate;
}

const MtDTI& cCamImpTemplate::getDTI() const {
    return cCamImpTemplate::DTI;
}

cCamImpTemplate::~cCamImpTemplate() {
    if (mpImple == nullptr) {
        return;
    }
    delete mpImple;
    mpImple = nullptr;
}

__attribute__((weak)) void cCamImpTemplate::initSub(MtVector3& cameraPos, MtVector3& targetPos, f32& angX, f32& angY) {
    DDON_STUB("cCamImpTemplate::initSub")
    /* stub */
}

__attribute__((weak)) void cCamImpTemplate::ctrlSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
    DDON_STUB("cCamImpTemplate::ctrlSub")
    /* stub */
}

__attribute__((weak)) void cCamImpTemplate::moveSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
    // workaround
    constexpr size_t t1 = 0xdbc;
    bool stop = (*reinterpret_cast<u32*>(reinterpret_cast<u8*>(static_cast<sCameraExt*>(sCamera::getInstance())) + t1) & (1u << sCameraExt::GCF_PAUSE)) != 0;
    if (mpImple != nullptr) {
        mpImple->move(idealCam, idealTar, angX, angY);
    }
    if (stop) {
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(static_cast<sCameraExt*>(sCamera::getInstance())) + t1) &= ~(1u << sCameraExt::GCF_PAUSE);
    } else {
        mFrame += sWorkRate::getInstance()->calc(sWorkRate::WRB_GLOBAL);
    }
}

void cCamImpTemplate::interporateSub(MtVector3& cameraPos, MtVector3& targetPos) {
    if (mpImple == nullptr) {
        return;
    }
    mpImple->interporate(cameraPos, targetPos);
}

void cCamImpTemplate::adjustSub(MtVector3& cameraPos, MtVector3& targetPos, MtVector3& idealCam, MtVector3& idealTar) {
    if (mpImple == nullptr) {
        return;
    }
    mpImple->adjust(cameraPos, targetPos, idealCam, idealTar);
}

void cCamImpTemplate::finalSub() {
    mpC->mpTemplateParam = nullptr;
    if (mpImple == nullptr) {
        return;
    }
    mpImple->final(true);
    if (mpImple == nullptr) {
        return;
    }
    delete mpImple;
    mpImple = nullptr;
}

nCameraGame::CAMERA_TYPE cCamImpTemplate::getType() const {
    return nCameraGame::TYPE_TEMPLATE;
}

__attribute__((weak)) void cCamImpTemplate::createProperty(MtPropertyList& s) {
}

inline cCamImpTemplate::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamImpTemplate::MyDTI cCamImpTemplate::DTI("cCamImpTemplate", &::cCamImpBase::DTI, 208ul, 0u, 0u);

MtObject* cCamImpTemplate::MyDTI::newInstance() const {
    return new (16u) cCamImpTemplate;
}

