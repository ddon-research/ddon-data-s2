// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uDPEnvMap.h"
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
#include "nDrawScene.h"
#include "nDrawTexture.h"
#include "rRenderTargetTexture.h"
#include "sRender.h"
#include "sResource.h"
#include "sUnit.h"
#include "uCamera.h"
#include "uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uDPEnvMap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uDPEnvMap::MyDTI uDPEnvMap::DTI("uDPEnvMap", &::cUnit::DTI, 208ul, 0u, 0u);

alignas(4) unsigned char uDPEnvMap_cubic_vertices_bytes[480] __asm__("_ZN9uDPEnvMap14cubic_verticesE") = {0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf};

MtObject* uDPEnvMap::MyDTI::newInstance() const {
    return new (16u) uDPEnvMap;
}

void uDPEnvMap::usage() {
}

uDPEnvMap::~uDPEnvMap() {
    if (mpScene != nullptr) {
        mpScene->release();
        mpScene = nullptr;
    }
    if (mpCubeMap != nullptr) {
        mpCubeMap->release();
        mpCubeMap = nullptr;
    }
    if (mpParaboloidMap[0] != nullptr) {
        mpParaboloidMap[0]->release();
        mpParaboloidMap[0] = nullptr;
    }
    if (mpParaboloidMap[1] != nullptr) {
        mpParaboloidMap[1]->release();
        mpParaboloidMap[1] = nullptr;
    }
    if (mpDepthStencil != nullptr) {
        mpDepthStencil->release();
        mpDepthStencil = nullptr;
    }
    if (mpTempMap == nullptr) {
        return;
    }
    mpTempMap->release();
    mpTempMap = nullptr;
}

void uDPEnvMap::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mCurrentPos.x = offset.x + mCurrentPos.x;
    mCurrentPos.y = offset.y + mCurrentPos.y;
    mCurrentPos.z = offset.z + mCurrentPos.z;
    if (mpParent != nullptr) {
        return;
    }
    mCenterPos.x = offset.x + mCenterPos.x;
    mCenterPos.y = offset.y + mCenterPos.y;
    mCenterPos.z = offset.z + mCenterPos.z;
}

void uDPEnvMap::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mCenterPos", &mCenterPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpCamera", reinterpret_cast<MtObject* *>(&mpCamera), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNear", &mNear, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFar", &mFar, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFogEnable", &mFogEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMSAA", &mMSAA, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpParent", reinterpret_cast<MtObject* *>(&mpParent), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParentNo", &mParentNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpCubeMap", "resource", reinterpret_cast<MT_MFUNC>(&::uDPEnvMap::getCubeMap), reinterpret_cast<MT_MFUNC>(&::uDPEnvMap::setCubeMap), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpParaboloidMap", reinterpret_cast<MtObject* *>(&mpParaboloidMap[0]), 35u, 2u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mParaboloidMapSize", reinterpret_cast<MT_MFUNC>(&::uDPEnvMap::getParaboloidMapSize), reinterpret_cast<MT_MFUNC>(&::uDPEnvMap::setParaboloidMapSize), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mSceneEnable", reinterpret_cast<MT_MFUNC>(&::uDPEnvMap::getSceneEnable), reinterpret_cast<MT_MFUNC>(&::uDPEnvMap::setSceneEnable), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpScene", reinterpret_cast<MtObject* *>(&mpScene), 2u, 0u);
}

static auto ddon_emit_0x01b5e670 __attribute__((used)) = &uDPEnvMap::getCubeMap;

void uDPEnvMap::setCubeMap(rRenderTargetTexture* ptex) {
    if (ptex == mpCubeMap) {
        return;
    }
    if (mpCubeMap != nullptr) {
        mpCubeMap->release();
        mpCubeMap = nullptr;
    }
    mpCubeMap = ptex;
    if (ptex == nullptr) {
        return;
    }
    ptex->addRef();
}

static auto ddon_emit_0x01b5e680 __attribute__((used)) = &uDPEnvMap::getParaboloidMapSize;

void uDPEnvMap::setParaboloidMapSize(u32 size) {
    if (mParaboloidMapSize != size) {
        mParaboloidMapSize = size;
        createParaboloidMap();
        setupScene();
    }
}

static auto ddon_emit_0x01b5e690 __attribute__((used)) = &uDPEnvMap::getSceneEnable;

void uDPEnvMap::setSceneEnable(bool enable) {
    if (mSceneEnable != enable) {
        mSceneEnable = enable;
        setupScene();
    }
}

MtUI* uDPEnvMap::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uDPEnvMap::move() {
    mCurrentPos = mCenterPos;
    if (mpParent != nullptr) {
        if (!mpParent->isEnable()) {
            mpParent = nullptr;
        } else {
            mCurrentPos = mCurrentPos.transform(mpParent->getWorldMatrix(mParentNo));
        }
    } else if (mpCamera != nullptr) {
        mCurrentPos = mpCamera->getTargetPos();
    }
}

void uDPEnvMap::sync() {
    if (sRender::getInstance()->getSceneAttribute() & 0x4000) {
        setSceneEnable(true);
    } else {
        setSceneEnable(false);
    }
}

void uDPEnvMap::setup() {
    createParaboloidMap();
    if (mpCubeMap != nullptr) {
        return;
    }
    rRenderTargetTexture* ptex = static_cast<rRenderTargetTexture*>(sResource::getInstance()->create(rRenderTargetTexture::DTI, "system\\texture\\XfEnvCube", sResource::MODE_BLOCKING));
    setCubeMap(ptex);
    if (ptex != nullptr) {
        ptex->release();
    }
    setupScene();
}

void uDPEnvMap::createParaboloidMap() {
    if (mpParaboloidMap[0] != nullptr) {
        mpParaboloidMap[0]->release();
        mpParaboloidMap[0] = nullptr;
    }
    if (mpParaboloidMap[1] != nullptr) {
        mpParaboloidMap[1]->release();
        mpParaboloidMap[1] = nullptr;
    }
    mpParaboloidMap[0] = new (16u) nDraw::Texture(uDPEnvMap::DTI.mName, "PB0", mParaboloidMapSize, mParaboloidMapSize, 0u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 0u, nDraw::TEXMEMORY_VRAM);
    mpParaboloidMap[1] = new (16u) nDraw::Texture(uDPEnvMap::DTI.mName, "PB1", mParaboloidMapSize, mParaboloidMapSize, 0u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 0u, nDraw::TEXMEMORY_VRAM);
    mpDepthStencil = new (16u) nDraw::Texture(uDPEnvMap::DTI.mName, "DepthStencil", mParaboloidMapSize, mParaboloidMapSize, 0u, 1u, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 0u, nDraw::TEXMEMORY_VRAM);
    mpTempMap = new (16u) nDraw::Texture(uDPEnvMap::DTI.mName, "Temp Map", mParaboloidMapSize, mParaboloidMapSize, 0u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 0u, nDraw::TEXMEMORY_VRAM);
}

void uDPEnvMap::draw(cDraw* pdraw) {
    // Approximate from the ELF
    if (mpCubeMap == nullptr) {
        return;
    }
    MtVector3 frame72;
    frame72.x = MtVector3::AxisY.x;
    frame72.y = MtVector3::AxisY.y;
    frame72.z = MtVector3::AxisY.z;
    frame72.pad_ = 0.0f;
    drawParaboloidMap(pdraw, mpParaboloidMap[0], frame72);
    MtVector3 frame88;
    frame88.x = -MtVector3::AxisY.x;
    frame88.y = -MtVector3::AxisY.y;
    frame88.z = -MtVector3::AxisY.z;
    frame88.pad_ = 0.0f;
    drawParaboloidMap(pdraw, mpParaboloidMap[1], frame88);
    drawCubeMap(pdraw);
}

__attribute__((weak)) void uDPEnvMap::drawParaboloidMap(cDraw* pdraw, nDraw::Texture* ptex, const MtVector3& dir) {
    DDON_STUB("uDPEnvMap::drawParaboloidMap")
    /* stub */
}

void uDPEnvMap::drawCubeMap(cDraw* pdraw) {
    pdraw->setDrawPass(nDraw::PASS_SUBSCENE, false);
    pdraw->setDrawPriority(1);
    pdraw->beginBranch(nDraw::MODE_ENV, "ParaboloidMap to CubeMap");
    pdraw->setDrawPass(nDraw::PASS_BEGIN, false);
    pdraw->setDrawPriority(1);
    pdraw->setTexture(0x6d000397, mpParaboloidMap[0]);
    pdraw->setTexture(0xa52e7398, mpParaboloidMap[1]);
    pdraw->setTechnique(0x3d37bb23, 0, 0);
    pdraw->setInputLayout(0xb4229048, 0);
    pdraw->setPrimitiveTopology(static_cast<nDraw::PRIMITIVE_TOPOLOGY>(4));
    MtMatrix view;
    view.setLookAtLH(mCurrentPos, mCurrentPos + MtVector3::AxisY, MtVector3::AxisZ);
    pdraw->setAlphaTest(false, static_cast<nDraw::COMPARISON_FUNC>(7), 0, true);
    u32 ml = mpCubeMap->mpTexture->getLevelCount();
    nDraw::ConstantTable* pct = pdraw->duplicateConstantBuffer(0x16f);
    if (pct) {
        pct->setMatrixF(0x1cf00, view.transpose());
    }
    for (u32 m = 0; m < ml; m++) {
        s32 w = mpCubeMap->mOrgWidth >> m;
        pdraw->setViewport(MtRect(0, 0, w, w));
        nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x176, false);
        if (pct) {
            pct->setScalarF(0, static_cast<f32>(m));
        }
        pdraw->endConstantBuffer(0x176);
        for (u32 face = 0; face < 6; face++) {
            pdraw->setRenderTarget(mpCubeMap->mpTexture->getRenderTargetView(face * ml + m), nullptr, 0, 0);
            pdraw->beginDraw();
            void* pv = pdraw->drawUP(4, sizeof(CUBIC_VERTEX));
            if (pv) {
                memcpy(pv, &cubic_vertices[face * 4], sizeof(CUBIC_VERTEX) * 4);
            }
            pdraw->endDraw();
        }
    }
    pdraw->endBranch();
}

const MtDTI& uDPEnvMap::getDTI() const {
    return uDPEnvMap::DTI;
}

inline void uDPEnvMap::setupScene() {
    // unproven
    if (mpScene != nullptr) {
        mpScene->release();
        mpScene = nullptr;
    }
    if (mSceneEnable) {
        nDraw::SCENE_DESC desc;
        desc.width = mParaboloidMapSize;
        desc.height = mParaboloidMapSize;
        desc.hdr_type = nDraw::HDR_FLOAT;
        desc.aa_type = nDraw::ANTIALIAS_NONE;
        desc.scene_attr = 0x4010;
        desc.clear_color = 0;
        desc.dl_light = nDraw::DL_LIGHT_APPROXIMATE_SPECULAR;
        desc.dl_hdr = nDraw::DL_HDR_FLOAT;
        desc.dl_transparent = nDraw::DL_TRANSPARENT_SIZE_QUARTER_LAYER_4;
        mpScene = new (16u) nDraw::Scene(desc);
    }
}

