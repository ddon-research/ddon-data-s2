// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include "uReflectionMap.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nDrawConstantTable.h"
#include "nDrawResource.h"
#include "nDrawTexture.h"
#include "nGUI.h"
#include "rRenderTargetTexture.h"
#include "rTexture.h"
#include "sScene.h"
#include "sUnit.h"
#include "uFilter.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uReflectionMap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uReflectionMap::MyDTI uReflectionMap::DTI("uReflectionMap", &::cUnit::DTI, 144ul, 0u, 0u);

MtObject* uReflectionMap::MyDTI::newInstance() const {
    return new (16u) uReflectionMap;
}

void uReflectionMap::usage() {
}

uReflectionMap::~uReflectionMap() {
    if (mpReflectionMap != nullptr) {
        mpReflectionMap->release();
        mpReflectionMap = nullptr;
    }
    if (mpDepthStencil != nullptr) {
        mpDepthStencil->release();
        mpDepthStencil = nullptr;
    }
    if (mpTempTexture == nullptr) {
        return;
    }
    mpTempTexture->release();
    mpTempTexture = nullptr;
}

MtUI* uReflectionMap::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uReflectionMap::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNormal", &mNormal, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlurTap", &mBlurTap, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlurDispersion", &mBlurDispersion, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpReflectionMap", "resource", reinterpret_cast<MT_MFUNC>(&::uReflectionMap::getReflectionMap), reinterpret_cast<MT_MFUNC>(&::uReflectionMap::setReflectionMap), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

rTexture* uReflectionMap::getReflectionMap() const {
    return mpReflectionMap;
}

void uReflectionMap::setReflectionMap(rRenderTargetTexture* ptex) {
    if (mpReflectionMap != nullptr) {
        mpReflectionMap->release();
        mpReflectionMap = nullptr;
    }
    if (mpDepthStencil != nullptr) {
        mpDepthStencil->release();
        mpDepthStencil = nullptr;
    }
    if (mpTempTexture != nullptr) {
        mpTempTexture->release();
        mpTempTexture = nullptr;
    }
    mpReflectionMap = ptex;
    if (ptex != nullptr) {
        ptex->addRef();
        mpDepthStencil = new (16u) nDraw::Texture(getDTI().getName(), "mpDepthStencil", mpReflectionMap->getWidth(), mpReflectionMap->getHeight(), 1u, 1u, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 0u, nDraw::TEXMEMORY_VRAM);
        mpTempTexture = new (16u) nDraw::Texture(getDTI().getName(), "mTempTexture", mpReflectionMap->getWidth(), mpReflectionMap->getHeight(), 1u, 1u, mpReflectionMap->mpTexture->getFormat(), nDraw::USAGE_RENDERTARGET, 0u, nDraw::TEXMEMORY_VRAM);
    }
}

void uReflectionMap::draw(cDraw* pdraw) {
    if (mpReflectionMap == nullptr) {
        return;
    }
    MtMatrix proj = pdraw->getProjMat();
    pdraw->setDrawPass(nDraw::PASS_SUBSCENE, false);
    pdraw->mContext.priority = 0;
    pdraw->beginBranch(nDraw::MODE_REFLECTION, "uReflectionMap");
    pdraw->setDrawPass(nDraw::PASS_SOLID, false);
    MtSize sz(mpReflectionMap->getWidth(), mpReflectionMap->getHeight());
    MtRect vp(sz);
    MtVector3 cam_pos(pdraw->getCameraPos());
    MtMatrix icmat(pdraw->getViewInverseMat());
    MtVector3 xaxis(icmat.m[0]);
    MtVector3 yaxis;
    MtVector3 zaxis(icmat.m[2]);
    xaxis = xaxis - mNormal * xaxis.innerProduct(mNormal) * 2.0f;
    zaxis = zaxis - mNormal * zaxis.innerProduct(mNormal) * 2.0f;
    yaxis = zaxis.outerProduct(xaxis);
    MtVector3 eye = cam_pos - mNormal * (cam_pos - mPos).innerProduct(mNormal) * 2.0f;
    MtMatrix view;
    view.m[0].x = xaxis.x;
    view.m[0].y = yaxis.x;
    view.m[0].z = zaxis.x;
    view.m[0].w = 0.0f;
    view.m[1].x = xaxis.y;
    view.m[1].y = yaxis.y;
    view.m[1].z = zaxis.y;
    view.m[1].w = 0.0f;
    view.m[2].x = xaxis.z;
    view.m[2].y = yaxis.z;
    view.m[2].z = zaxis.z;
    view.m[2].w = 0.0f;
    view.m[3].x = -eye.innerProduct(xaxis);
    view.m[3].y = -eye.innerProduct(yaxis);
    view.m[3].z = -eye.innerProduct(zaxis);
    view.m[3].w = 1.0f;
    pdraw->setRenderTarget(mpReflectionMap->mpTexture->mpRTView[0], mpDepthStencil->mpDSView[0], 0, 0);
    pdraw->setupScene(view, proj, vp, 100.0f);
    sScene::getInstance()->setFogState(pdraw, 0);
    pdraw->clear(0x3f, MtColorF::Zero, 1.0f, 0);
    sUnit::getInstance()->draw(pdraw);
    pdraw->setDrawPass(nDraw::PASS_FILTER, false);
    pdraw->mContext.priority = 0;
    if (mBlurTap >= 2 && mBlurTap <= 7) {
        drawBlur(pdraw);
    }
    pdraw->endBranch();
}

__attribute__((weak)) void uReflectionMap::drawBlur(cDraw* pdraw) {
    DDON_STUB("uReflectionMap::drawBlur")
    /* stub */
}

const MtDTI& uReflectionMap::getDTI() const {
    return uReflectionMap::DTI;
}

