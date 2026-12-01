// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nDrawMaterialSSS.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "nDraw.h"
#include "nDrawMaterial.h"
#include "nDrawResource.h"
#include "nDrawTexture.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void nDraw::MaterialSSS::usage() {
}

const MtDTI& nDraw::MaterialSSS::getDTI() const {
    return nDraw::MaterialSSS::DTI;
}

void nDraw::MaterialSSS::createProperty(MtPropertyList& s) {
    this->::nDraw::Material::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mpDiffuseTexture", reinterpret_cast<MtObject* *>(&mpDiffuseTexture[0]), 35u, 6u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mpDistortionTexture", reinterpret_cast<MtObject* *>(&mpDistortionTexture), 3u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mpLightMaskTexture", reinterpret_cast<MtObject* *>(&mpLightMaskTexture), 3u, 0u);
}

MtUI* nDraw::MaterialSSS::createUI(MtProperty& prop) {
    return this->::nDraw::Material::createUI(prop);
}

__attribute__((weak)) void nDraw::MaterialSSS::update(f32 dt) {
    Material::update(dt);
    nDraw::ConstantTable* pct = getConstantBuffer(0x97d31288u);
    if (pct != nullptr) {
        u32 t1 = static_cast<u32>(reinterpret_cast<const f32*>(pct)[4]);
        if (mMapSize != t1) {
            mMapSize = t1;
            releaseTexture();
            createTexture();
        }
        u32 t2 = static_cast<u32>(reinterpret_cast<const f32*>(pct)[3]);
        if (mLayerNum != t2) {
            mLayerNum = t2;
            releaseTexture();
            createTexture();
        }
    }
}

__attribute__((weak)) u32 nDraw::MaterialSSS::setDrawState(cDraw* pdraw, nDraw::PASS_TYPE overrideDrawPass) {
    DDON_STUB("nDraw::MaterialSSS::setDrawState")
    return {};
}

__attribute__((weak)) bool nDraw::MaterialSSS::beginDraw(cDraw* pdraw, u32 pass) {
    DDON_STUB("nDraw::MaterialSSS::beginDraw")
    return {};
}

__attribute__((weak)) void nDraw::MaterialSSS::endDraw(cDraw* pdraw, u32 pass) {
    DDON_STUB("nDraw::MaterialSSS::endDraw")
    /* stub */
}

nDraw::MaterialSSS::~MaterialSSS() {
    releaseTexture();
}

__attribute__((weak)) void nDraw::MaterialSSS::fillMargin(cDraw* pdraw, nDraw::Texture* ptex) {
    DDON_STUB("nDraw::MaterialSSS::fillMargin")
    /* stub */
}

__attribute__((weak)) void nDraw::MaterialSSS::blurDiffuse(cDraw* pdraw, nDraw::Texture* pdst, nDraw::Texture* psrc) {
    DDON_STUB("nDraw::MaterialSSS::blurDiffuse")
    /* stub */
}

__attribute__((weak)) void nDraw::MaterialSSS::releaseTexture() {
    // Approximate from the ELF
    if (mpLightMaskTexture != nullptr) {
        mpLightMaskTexture->release();
        mpLightMaskTexture = nullptr;
    }
    if (mpDistortionTexture != nullptr) {
        mpDistortionTexture->release();
        mpDistortionTexture = nullptr;
    }
    if (mpTempTexture != nullptr) {
        mpTempTexture->release();
        mpTempTexture = nullptr;
    }
    if (mpDiffuseTexture[0] != nullptr) {
        mpDiffuseTexture[0]->release();
        mpDiffuseTexture[0] = nullptr;
    }
    if (mpDiffuseTexture[1] != nullptr) {
        mpDiffuseTexture[1]->release();
        mpDiffuseTexture[1] = nullptr;
    }
    if (mpDiffuseTexture[2] != nullptr) {
        mpDiffuseTexture[2]->release();
        mpDiffuseTexture[2] = nullptr;
    }
    if (mpDiffuseTexture[3] != nullptr) {
        mpDiffuseTexture[3]->release();
        mpDiffuseTexture[3] = nullptr;
    }
    if (mpDiffuseTexture[4] != nullptr) {
        mpDiffuseTexture[4]->release();
        mpDiffuseTexture[4] = nullptr;
    }
    if (mpDiffuseTexture[5] != nullptr) {
        mpDiffuseTexture[5]->release();
        mpDiffuseTexture[5] = nullptr;
    }
}

__attribute__((weak)) void nDraw::MaterialSSS::createTexture() {
    DDON_STUB("nDraw::MaterialSSS::createTexture")
    /* stub */
}

inline nDraw::MaterialSSS::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::MaterialSSS::MyDTI nDraw::MaterialSSS::DTI("nDraw::MaterialSSS", &::nDraw::Material::DTI, 384ul, 0u, 0u);

__attribute__((weak)) MtObject* nDraw::MaterialSSS::MyDTI::newInstance() const {
    DDON_STUB("nDraw::MaterialSSS::MyDTI::newInstance")
    return nullptr;
}

