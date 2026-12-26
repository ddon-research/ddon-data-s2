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

void uReflectionMap::usage() {
}

const MtDTI& uReflectionMap::getDTI() const {
    return uReflectionMap::DTI;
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

__attribute__((weak)) void uReflectionMap::draw(cDraw* pdraw) {
    DDON_STUB("uReflectionMap::draw")
    /* stub */
}

void uReflectionMap::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNormal", &mNormal, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlurTap", &mBlurTap, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlurDispersion", &mBlurDispersion, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpReflectionMap", "resource", reinterpret_cast<MT_MFUNC>(&::uReflectionMap::getReflectionMap), reinterpret_cast<MT_MFUNC>(&::uReflectionMap::setReflectionMap), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MtUI* uReflectionMap::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

rTexture* uReflectionMap::getReflectionMap() const {
    return mpReflectionMap;
}

__attribute__((weak)) void uReflectionMap::setReflectionMap(rRenderTargetTexture* ptex) {
    DDON_STUB("uReflectionMap::setReflectionMap")
    /* stub */
}

__attribute__((weak)) void uReflectionMap::drawBlur(cDraw* pdraw) {
    DDON_STUB("uReflectionMap::drawBlur")
    /* stub */
}

inline uReflectionMap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uReflectionMap::MyDTI uReflectionMap::DTI("uReflectionMap", &::cUnit::DTI, 144ul, 0u, 0u);

MtObject* uReflectionMap::MyDTI::newInstance() const {
    return new (16u) uReflectionMap;
}

