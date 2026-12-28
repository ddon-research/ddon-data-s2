// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nDrawMaterialSSS.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "nDraw.h"
#include "nDrawConstantTable.h"
#include "nDrawMaterial.h"
#include "nDrawResource.h"
#include "nDrawTexture.h"
#include "nGUI.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nDraw::MaterialSSS::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::MaterialSSS::MyDTI nDraw::MaterialSSS::DTI("nDraw::MaterialSSS", &::nDraw::Material::DTI, 384ul, 0u, 0u);

MtObject* nDraw::MaterialSSS::MyDTI::newInstance() const {
    return new (16u) ::nDraw::MaterialSSS;
}

void nDraw::MaterialSSS::usage() {
}

nDraw::MaterialSSS::~MaterialSSS() {
    releaseTexture();
}

void nDraw::MaterialSSS::releaseTexture() {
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

void nDraw::MaterialSSS::createTexture() {
    mpLightMaskTexture = new (16u) Texture(mMapSize, mMapSize, 1u, 1u, FORMAT_B8G8R8A8_UNORM, USAGE_RENDERTARGET, 0u, nullptr, 0u, nullptr, TEXMEMORY_VRAM);
    mpDistortionTexture = new (16u) Texture(getDTI().getName(), "Distortion texture", mMapSize, mMapSize, 1u, 1u, FORMAT_B8G8R8A8_UNORM, USAGE_RENDERTARGET, 0u, TEXMEMORY_VRAM);
    mpTempTexture = new (16u) Texture(getDTI().getName(), "Temp texture", mMapSize, mMapSize, 1u, 1u, FORMAT_B8G8R8A8_UNORM, USAGE_RENDERTARGET, 0x408000u, TEXMEMORY_VRAM);
    for (u32 i = 0; i < mLayerNum; i++) {
        mpDiffuseTexture[i] = new (16u) Texture(mMapSize, mMapSize, 1u, 1u, FORMAT_B8G8R8A8_UNORM, USAGE_RENDERTARGET, 0x408000u, nullptr, 0u, nullptr, TEXMEMORY_VRAM);
    }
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

void nDraw::MaterialSSS::update(f32 dt) {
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

u32 nDraw::MaterialSSS::setDrawState(cDraw* pdraw, nDraw::PASS_TYPE overrideDrawPass) {
    u32 pass_num = Material::setDrawState(pdraw, overrideDrawPass);
    if (mLayerNum == 0) {
        return 0;
    }
    SO_HANDLE map_handle[6] = { 0x47a6439f, 0x34af23a0, 0xa1b483a1, 0xd2bde3a2, 0x9be7d3a3, 0xe8eeb3a4 };
    for (u32 i = 0; i < 6; i++) {
        pdraw->setTexture(map_handle[i], mpDiffuseTexture[i]);
    }
    static const SV_HANDLE weight_handle[6] = { 0xa2400801, 0xa2404801, 0xa2408801, 0xa240c801, 0xa2410801, 0xa2414801 };
    if ((pdraw->getDrawMode() & 1) != 0) {
        MtVector3 weights[6];
        const nDraw::ConstantTable* pctb = pdraw->getConstantBuffer(0x289);
        for (u32 i = 0; i < 6; i++) {
            weights[i] = pctb->getVector3F(weight_handle[i]);
        }
        nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x289, false);
        if (pct != nullptr) {
            MtVector3 sum = MtVector4::Zero;
            for (u32 i = 0; i < 6; i++) {
                sum += weights[i];
            }
            sum.x = 1.0f / sum.x;
            sum.y = 1.0f / sum.y;
            sum.z = 1.0f / sum.z;
            for (u32 i = 0; i < mLayerNum - 1; i++) {
                MtVector3 weight = sum * weights[i];
                pct->setVectorF(weight_handle[i], weight);
            }
            MtVector3 last_weight = MtVector3::Zero;
            for (u32 i = mLayerNum - 1; i < 6; i++) {
                last_weight += weights[i];
            }
            pct->setVectorF(weight_handle[mLayerNum - 1], sum * last_weight);
            for (u32 i = mLayerNum; i < 6; i++) {
                pct->setVectorF(weight_handle[i], MtVector3::Zero);
            }
        }
        pdraw->endConstantBuffer(0x289);
    }
    if (pass_num != 0) {
        u32 drawmode = pdraw->getDrawMode();
        if ((drawmode & 1) != 0) {
            pass_num += 2;
        }
        if ((drawmode & 0x104) != 0) {
            pass_num += 1;
        }
    }
    return pass_num;
}

bool nDraw::MaterialSSS::beginDraw(cDraw* pdraw, u32 pass) {
    if ((pdraw->getDrawMode() & 1) != 0) {
        if (pass == 0) {
            pdraw->setDrawPass(nDraw::PASS_SUBSCENE, false);
            pdraw->setDrawPriority(0);
            pdraw->beginBranch(nDraw::MODE_DEFAULT, "SSSLightMaskClear");
            pdraw->setDrawPass(nDraw::PASS_BEGIN, false);
            pdraw->setRenderTarget(mpLightMaskTexture->getRenderTargetView(0), nullptr, 0, 0);
            pdraw->setViewport(MtRect(0, 0, mpLightMaskTexture->getWidth(), mpLightMaskTexture->getHeight()));
            pdraw->clear(0xf, MtColorF(0.0f, 0.0f, 0.0f, 0.0f), 1.0f, 0);
            pdraw->endBranch();
            pdraw->setDrawPass(nDraw::PASS_SUBSCENE, false);
            pdraw->setDrawPriority(30);
            pdraw->beginBranch(nDraw::MODE_DEFAULT, "SSSDist");
            pdraw->setDrawPass(nDraw::PASS_BEGIN, false);
            setTechniqueState(pdraw, 2);
            pdraw->setFunction(0x404, 0xa0370405);
            nDraw::Texture* ptex = mpDistortionTexture;
            pdraw->setRenderTarget(ptex->getRenderTargetView(0), nullptr, 0, 0);
            pdraw->setViewport(MtRect(0, 0, ptex->getWidth(), ptex->getHeight()));
            pdraw->setDepthStencilState(0x1b8, 0);
            pdraw->setRasterizerState(0x1c1);
            pdraw->setBlendState(0x4d2c8185, MtColor::White);
            pdraw->clear(0xf, MtColorF(0.0f, 0.0f, 0.0f, 0.0f), 1.0f, 0);
        } else if (pass == 1) {
            pdraw->setDrawPass(nDraw::PASS_SUBSCENE, false);
            pdraw->setDrawPriority(40);
            pdraw->beginBranch(nDraw::MODE_DEFAULT, "SSSIrradiance");
            pdraw->setDrawPass(nDraw::PASS_BEGIN, false);
            if (pdraw->getTexture(0xc496e377) != nullptr) {
                pdraw->setTexture(0xc496e377, mpLightMaskTexture);
            }
            setTechniqueState(pdraw, 1);
            pdraw->setFunction(0x404, 0xa0370405);
            nDraw::Texture* ptex = mpDiffuseTexture[0];
            pdraw->setRenderTarget(ptex->getRenderTargetView(0), nullptr, 0, 0);
            pdraw->setViewport(MtRect(0, 0, ptex->getWidth(), ptex->getHeight()));
            pdraw->setDepthStencilState(0x1b8, 0);
            pdraw->setRasterizerState(0x1c1);
            pdraw->setBlendState(0x4d2c8185, MtColor::White);
            pdraw->clear(0xf, MtColorF(0.0f, 0.0f, 0.0f, 1.0f), 1.0f, 0);
        }
    } else {
        nDraw::Texture* ptex = mpLightMaskTexture;
        nDraw::DRAW_MODE draw_mode = static_cast<nDraw::DRAW_MODE>(pdraw->getDrawMode() & 0xffff);
        pdraw->setDrawPass(nDraw::PASS_SUBSCENE, false);
        pdraw->setDrawPriority(20);
        pdraw->beginBranch(draw_mode, "SSSLightMask");
        pdraw->setDrawPass(nDraw::PASS_SOLID, false);
        pdraw->setFunction(0x404, 0xa0370405);
        pdraw->setRenderTarget(ptex->getRenderTargetView(0), nullptr, 0, 0);
        pdraw->setViewport(MtRect(0, 0, ptex->getWidth(), ptex->getHeight()));
        pdraw->setDepthStencilState(0x1b8, 0);
        pdraw->setRasterizerState(0x1c1);
    }
    return true;
}

void nDraw::MaterialSSS::endDraw(cDraw* pdraw, u32 pass) {
    if ((pdraw->mContext.drawmode & 1u) != 0) {
        switch (pass) {
        case 0:
            pdraw->setDrawPass(nDraw::PASS_FILTER, false);
            break;
        case 1:
            pdraw->setDrawPass(nDraw::PASS_FILTER, false);
            fillMargin(pdraw, mpDiffuseTexture[0]);
            for (u32 i = 1; i < mLayerNum; i++) {
                blurDiffuse(pdraw, mpDiffuseTexture[i], mpDiffuseTexture[i - 1]);
            }
            break;
        default:
            return;
        }
    } else {
        pdraw->setDrawPass(nDraw::PASS_END, false);
    }
    pdraw->endBranch();
}

void nDraw::MaterialSSS::fillMargin(cDraw* pdraw, nDraw::Texture* ptex) {
    pdraw->setupScene(MtMatrix::Identity, MtMatrix::Identity, MtRect(0, 0, ptex->getWidth(), ptex->getHeight()), 100.0f);
    pdraw->setBlendState(0x4d2c8185u, MtColor::White);
    pdraw->setRasterizerState(0x1c1u);
    pdraw->setDepthStencilState(0x1b8u, 0);
    f32 pixelofsx = 0.0f;
    f32 pixelofsy = 0.0f;
    struct VERTEX {
        MtFloat2 pos;
        MtFloat2 uv0;
    };
    pdraw->setInputLayout(0xabee5001u, 0);
    pdraw->setPrimitiveTopology(nDraw::PT_TRIANGLESTRIP);
    pdraw->setTechnique(0xa583bb13u, 0, 0);
    VERTEX* vertices;
    pdraw->setRenderTarget(mpTempTexture->mpRTView[0], nullptr, 0, 0);
    pdraw->setSamplerState(0x40eu, 0xfcf33744u);
    pdraw->setTexture(0x0af34338u, ptex);
    pdraw->beginDraw();
    vertices = static_cast<VERTEX*>(pdraw->drawUP(4, sizeof(VERTEX)));
    if (vertices != nullptr) {
        vertices[0].pos = MtFloat2(-1.0f + pixelofsx, 1.0f + pixelofsy);
        vertices[0].uv0 = MtFloat2(0.0f, 0.0f);
        vertices[1].pos = MtFloat2(-1.0f + pixelofsx, -1.0f + pixelofsy);
        vertices[1].uv0 = MtFloat2(0.0f, 1.0f);
        vertices[2].pos = MtFloat2(1.0f + pixelofsx, 1.0f + pixelofsy);
        vertices[2].uv0 = MtFloat2(1.0f, 0.0f);
        vertices[3].pos = MtFloat2(1.0f + pixelofsx, -1.0f + pixelofsy);
        vertices[3].uv0 = MtFloat2(1.0f, 1.0f);
    }
    pdraw->endDraw();
    pdraw->setRenderTarget(ptex->mpRTView[0], nullptr, 0, 0);
    pdraw->setSamplerState(0x40eu, 0x0f250745u);
    pdraw->setTexture(0x0af34338u, mpTempTexture);
    pdraw->beginDraw();
    vertices = static_cast<VERTEX*>(pdraw->drawUP(4, sizeof(VERTEX)));
    if (vertices != nullptr) {
        vertices[0].pos = MtFloat2(-1.0f + pixelofsx, 1.0f + pixelofsy);
        vertices[0].uv0 = MtFloat2(0.0f, 0.0f);
        vertices[1].pos = MtFloat2(-1.0f + pixelofsx, -1.0f + pixelofsy);
        vertices[1].uv0 = MtFloat2(0.0f, 1.0f);
        vertices[2].pos = MtFloat2(1.0f + pixelofsx, 1.0f + pixelofsy);
        vertices[2].uv0 = MtFloat2(1.0f, 0.0f);
        vertices[3].pos = MtFloat2(1.0f + pixelofsx, -1.0f + pixelofsy);
        vertices[3].uv0 = MtFloat2(1.0f, 1.0f);
    }
    pdraw->endDraw();
}

void nDraw::MaterialSSS::blurDiffuse(cDraw* pdraw, nDraw::Texture* pdst, nDraw::Texture* psrc) {
    pdraw->setupScene(MtMatrix::Identity, MtMatrix::Identity, MtRect(0, 0, pdst->getWidth(), pdst->getHeight()), 100.0f);
    pdraw->setBlendState(0x4d2c8185u, MtColor::White);
    pdraw->setRasterizerState(0x1c1u);
    pdraw->setDepthStencilState(0x1b8u, 0);
    pdraw->setTexture(0x931b734du, mpDistortionTexture);
    f32 pixelofsx = 0.0f;
    f32 pixelofsy = 0.0f;
    struct VERTEX {
        MtFloat2 pos;
        MtFloat2 uv0;
    };
    pdraw->setInputLayout(0xabee5001u, 0);
    pdraw->setPrimitiveTopology(nDraw::PT_TRIANGLESTRIP);
    pdraw->setTechnique(0xa583bb13u, 0, 0);
    VERTEX* vertices;
    pdraw->setRenderTarget(mpTempTexture->mpRTView[0], nullptr, 0, 0);
    pdraw->setSamplerState(0x40eu, 0xf7868746u);
    pdraw->setTexture(0x0af34338u, psrc);
    pdraw->beginDraw();
    vertices = static_cast<VERTEX*>(pdraw->drawUP(4, sizeof(VERTEX)));
    if (vertices != nullptr) {
        vertices[0].pos = MtFloat2(-1.0f + pixelofsx, 1.0f + pixelofsy);
        vertices[0].uv0 = MtFloat2(0.0f, 0.0f);
        vertices[1].pos = MtFloat2(-1.0f + pixelofsx, -1.0f + pixelofsy);
        vertices[1].uv0 = MtFloat2(0.0f, 1.0f);
        vertices[2].pos = MtFloat2(1.0f + pixelofsx, 1.0f + pixelofsy);
        vertices[2].uv0 = MtFloat2(1.0f, 0.0f);
        vertices[3].pos = MtFloat2(1.0f + pixelofsx, -1.0f + pixelofsy);
        vertices[3].uv0 = MtFloat2(1.0f, 1.0f);
    }
    pdraw->endDraw();
    pdraw->setRenderTarget(pdst->mpRTView[0], nullptr, 0, 0);
    pdraw->setSamplerState(0x40eu, 0x0450b747u);
    pdraw->setTexture(0x0af34338u, mpTempTexture);
    pdraw->beginDraw();
    vertices = static_cast<VERTEX*>(pdraw->drawUP(4, sizeof(VERTEX)));
    if (vertices != nullptr) {
        vertices[0].pos = MtFloat2(-1.0f + pixelofsx, 1.0f + pixelofsy);
        vertices[0].uv0 = MtFloat2(0.0f, 0.0f);
        vertices[1].pos = MtFloat2(-1.0f + pixelofsx, -1.0f + pixelofsy);
        vertices[1].uv0 = MtFloat2(0.0f, 1.0f);
        vertices[2].pos = MtFloat2(1.0f + pixelofsx, 1.0f + pixelofsy);
        vertices[2].uv0 = MtFloat2(1.0f, 0.0f);
        vertices[3].pos = MtFloat2(1.0f + pixelofsx, -1.0f + pixelofsy);
        vertices[3].uv0 = MtFloat2(1.0f, 1.0f);
    }
    pdraw->endDraw();
}

const MtDTI& nDraw::MaterialSSS::getDTI() const {
    return nDraw::MaterialSSS::DTI;
}

