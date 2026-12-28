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
#include "nDraw.h"
#include "nDrawBuffer.h"
#include "nDrawResource.h"
#include "nDrawTexture.h"
#include "rRenderTargetTexture.h"
#include "sRender.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uVtxDisplacementCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uVtxDisplacementCtrl::MyDTI uVtxDisplacementCtrl::DTI("uVtxDisplacementCtrl", &::cUnit::DTI, 232ul, 0u, 0u);

MtObject* uVtxDisplacementCtrl::MyDTI::newInstance() const {
    return new (16u) uVtxDisplacementCtrl;
}

void uVtxDisplacementCtrl::usage() {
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

void uVtxDisplacementCtrl::draw(cDraw* pdraw) {
    MtProfiler::Profile __profile("uVtxDisplacementCtrl::draw", 0, false);
    u32 flip = sRender::getInstance()->getFrameCount() % 2;
    if (mpRTTexture == nullptr || mpCPUTexture[flip] == nullptr) {
        return;
    }
    nDraw::MAPPED_TEXTURE mapTex1 = mpCPUTexture[flip]->map(nDraw::MAP_READ, nDraw::MAP_WRITE_DISCARD, nullptr);
    f32* pCPUTexture = static_cast<f32*>(mapTex1.pdata);
    u8* pCPUTextureByte = static_cast<u8*>(mapTex1.pdata);
    if (pCPUTexture != nullptr) {
        u32 count = mpCPUTexture[flip]->getWidth();
        for (u32 x = 0; x < mpCPUTexture[flip]->getWidth(); x++) {
            f32 point = static_cast<f32>(x) / static_cast<f32>(mpCPUTexture[flip]->getWidth() - 1);
            f32 value = 0.0f;
            if (point <= 1.0f) {
                value = mCurve.getValue(point);
            }
            pCPUTexture[x] = value;
        }
        if (mpCPUTexture[flip]->getHeight() == 4) {
            pCPUTextureByte += static_cast<size_t>(mapTex1.pitch) * 3;
            pCPUTexture = reinterpret_cast<f32*>(pCPUTextureByte);
            for (u32 x = 0; x < mpCPUTexture[flip]->getWidth(); x++) {
                f32 point = static_cast<f32>(x) / static_cast<f32>(mpCPUTexture[flip]->getWidth() - 1);
                f32 value = 0.0f;
                if (point <= 1.0f) {
                    value = mCurve2.getValue(point);
                }
                pCPUTexture[x] = value;
            }
        }
    }
    mpCPUTexture[flip]->unmap(0);
    pdraw->setDrawPass(nDraw::PASS_SUBSCENE, false);
    pdraw->setDrawPriority(0);
    pdraw->beginBranch(nDraw::MODE_DEFAULT, "Tattoo");
    MtRect dst(0, 0, mpRTTexture->mOrgWidth, mpRTTexture->mOrgHeight);
    MtRect src(0, 0, mpCPUTexture[flip]->getWidth(), mpCPUTexture[flip]->getHeight());
    MtSize sz(mpCPUTexture[flip]->getWidth(), mpCPUTexture[flip]->getHeight());
    pdraw->setBlendState(0x185u, MtColor::White);
    pdraw->setRasterizerState(0x1c1u);
    pdraw->setDepthStencilState(0x1b8u, 0);
    pdraw->setAlphaTest(false, nDraw::CMP_ALWAYS, 0, true);
    pdraw->setSamplerState(0x40eu, 0x40eu);
    pdraw->setTechnique(0xa583bb13u, 0, 0u);
    pdraw->setTexture(0x0af34338u, mpCPUTexture[flip]);
    pdraw->setRenderTarget(mpRTTexture->mpTexture->getRenderTargetView(0), nullptr, 0, 0);
    sRender::getInstance()->copyRegion(pdraw, dst, src, sz, false, false);
    pdraw->endBranch();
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

static auto ddon_emit_0x01b65140 __attribute__((used)) = &uVtxDisplacementCtrl::getRTTexture;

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

const MtDTI& uVtxDisplacementCtrl::getDTI() const {
    return uVtxDisplacementCtrl::DTI;
}

inline void* uVtxDisplacementCtrl::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uVtxDisplacementCtrl::DTI.::MtDTI::getID());
}

inline uVtxDisplacementCtrl::uVtxDisplacementCtrl() {
    setDrawMode(nDraw::MODE_DEFAULT);
    mpRTTexture = nullptr;
    mpCPUTexture[0] = nullptr;
    mpCPUTexture[1] = nullptr;
    mCurve = MtHermiteCurve::Linear;
    mCurve2 = MtHermiteCurve::Linear;
}

