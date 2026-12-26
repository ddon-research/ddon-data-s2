// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uVtxDisplacementCtrl.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtString.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nDrawBuffer.h"
#include "nDrawResource.h"
#include "nDrawTexture.h"
#include "rRenderTargetTexture.h"
#include "sRender.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uVtxDisplacementCtrl::usage() {
}

const MtDTI& uVtxDisplacementCtrl::getDTI() const {
    return uVtxDisplacementCtrl::DTI;
}

uVtxDisplacementCtrl::~uVtxDisplacementCtrl() {
    if (mpRTTexture != nullptr) {
        mpRTTexture->release();
        mpRTTexture = nullptr;
    }
    if (mpCPUTexture[0] != nullptr) {
        mpCPUTexture[0]->release();
        mpCPUTexture[0] = nullptr;
    }
    if (mpCPUTexture[1] == nullptr) {
        return;
    }
    mpCPUTexture[1]->release();
    mpCPUTexture[1] = nullptr;
}

void uVtxDisplacementCtrl::setup() {
    this->cUnit::setup();
}

void uVtxDisplacementCtrl::move() {
}

void uVtxDisplacementCtrl::moveAfter() {
}

void uVtxDisplacementCtrl::sync() {
}

__attribute__((weak)) void uVtxDisplacementCtrl::draw(cDraw* pdraw) {
    DDON_STUB("uVtxDisplacementCtrl::draw")
    /* stub */
}

MtUI* uVtxDisplacementCtrl::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uVtxDisplacementCtrl::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpRTTexture", "resource", reinterpret_cast<MT_MFUNC>(&::uVtxDisplacementCtrl::getRTTexture), reinterpret_cast<MT_MFUNC>(&::uVtxDisplacementCtrl::setRTTexture), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mCurve", &mCurve, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCurve2", &mCurve2, 2048u, 0u);
    this->cUnit::createProperty(s);
}

void uVtxDisplacementCtrl::setRTTexture(rRenderTargetTexture* pRTTexture) {
    if (mpRTTexture != nullptr) {
        mpRTTexture->release();
        mpRTTexture = nullptr;
    }
    if (mpCPUTexture[0] != nullptr) {
        mpCPUTexture[0]->release();
        mpCPUTexture[0] = nullptr;
    }
    if (mpCPUTexture[1] != nullptr) {
        mpCPUTexture[1]->release();
        mpCPUTexture[1] = nullptr;
    }
    mpRTTexture = pRTTexture;
    if (pRTTexture == nullptr) {
        return;
    }
    pRTTexture->addRef();
    mpCPUTexture[0] = new (16u) nDraw::Texture(mpRTTexture->mOrgWidth, mpRTTexture->mOrgHeight, 1u, 1u, static_cast<nDraw::FORMAT_TYPE>(mpRTTexture->mpTexture->mFormatType), nDraw::USAGE_DEFAULT, 16u, static_cast<nDraw::Texture*>(nullptr), 0u, static_cast<void*>(nullptr), nDraw::TEXMEMORY_VRAM);
    mpCPUTexture[1] = new (16u) nDraw::Texture(mpRTTexture->mOrgWidth, mpRTTexture->mOrgHeight, 1u, 1u, static_cast<nDraw::FORMAT_TYPE>(mpRTTexture->mpTexture->mFormatType), nDraw::USAGE_DEFAULT, 16u, static_cast<nDraw::Texture*>(nullptr), 0u, static_cast<void*>(nullptr), nDraw::TEXMEMORY_VRAM);
}

static auto ddon_emit_0x01b65140 __attribute__((used)) = &uVtxDisplacementCtrl::getRTTexture;

inline uVtxDisplacementCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uVtxDisplacementCtrl::MyDTI uVtxDisplacementCtrl::DTI("uVtxDisplacementCtrl", &::cUnit::DTI, 232ul, 0u, 0u);

__attribute__((weak)) MtObject* uVtxDisplacementCtrl::MyDTI::newInstance() const {
    DDON_STUB("uVtxDisplacementCtrl::MyDTI::newInstance")
    return nullptr;
}

