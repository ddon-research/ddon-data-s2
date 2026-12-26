// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <ymath.h>
#include "uEnvMap.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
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
#include "sScene.h"
#include "sUnit.h"
#include "uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uEnvMap::usage() {
}

const MtDTI& uEnvMap::getDTI() const {
    return uEnvMap::DTI;
}

uEnvMap::~uEnvMap() {
    if (mpScene != nullptr) {
        mpScene->release();
        mpScene = nullptr;
    }
    if (mpCubeMap != nullptr) {
        mpCubeMap->release();
        mpCubeMap = nullptr;
    }
    if (mpCubeMapSource[0] != nullptr) {
        mpCubeMapSource[0]->release();
        mpCubeMapSource[0] = nullptr;
    }
    if (mpCubeMapSource[1] != nullptr) {
        mpCubeMapSource[1]->release();
        mpCubeMapSource[1] = nullptr;
    }
    if (mpCubeMapSource[2] != nullptr) {
        mpCubeMapSource[2]->release();
        mpCubeMapSource[2] = nullptr;
    }
    if (mpCubeMapFace != nullptr) {
        mpCubeMapFace->release();
        mpCubeMapFace = nullptr;
    }
    if (mpCubeMapDepth != nullptr) {
        mpCubeMapDepth->release();
        mpCubeMapDepth = nullptr;
    }
}

void uEnvMap::setup() {
    if (mpCubeMap != nullptr) {
        return;
    }
    rRenderTargetTexture* ptex = static_cast<rRenderTargetTexture*>((sResource::mpInstance)->create(rRenderTargetTexture::DTI, "system\\texture\\XfEnvCube", 1u));
    setCubeMap(ptex);
    if (ptex == nullptr) {
        return;
    }
    ptex->release();
}

void uEnvMap::move() {
    if (mpParent == nullptr) {
        return;
    }
    if ((mpParent->mBeFlag - 1u) > 1u) {
        mpParent = nullptr;
    }
}

__attribute__((weak)) void uEnvMap::sync() {
    DDON_STUB("uEnvMap::sync")
    /* stub */
}

void uEnvMap::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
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

__attribute__((weak)) void uEnvMap::draw(cDraw* pdraw) {
    DDON_STUB("uEnvMap::draw")
    /* stub */
}

void uEnvMap::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mCenterPos", &mCenterPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCameraTarget", &mCameraTarget, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNear", &mNear, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFar", &mFar, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBkColor", &mBkColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFogEnable", &mFogEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mTimeSharedRendering", reinterpret_cast<MT_MFUNC>(&::uEnvMap::getTimeSharedRendering), reinterpret_cast<MT_MFUNC>(&::uEnvMap::setTimeSharedRendering), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mMSAA", &mMSAA, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mUpdateInterval", reinterpret_cast<MT_MFUNC>(&::uEnvMap::getUpdateInterval), reinterpret_cast<MT_MFUNC>(&::uEnvMap::setUpdateInterval), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpParent", reinterpret_cast<MtObject* *>(&mpParent), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParentNo", &mParentNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCubicBlurPow", &mCubicBlurPow, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpCubeMap", "resource", reinterpret_cast<MT_MFUNC>(&::uEnvMap::getCubeMap), reinterpret_cast<MT_MFUNC>(&::uEnvMap::setCubeMap), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpCubeMapFace", reinterpret_cast<MtObject* *>(&mpCubeMapFace), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpCubeMapSource", reinterpret_cast<MtObject* *>(&mpCubeMapSource[0]), 34u, 3u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mSceneEnable", reinterpret_cast<MT_MFUNC>(&::uEnvMap::getSceneEnable), reinterpret_cast<MT_MFUNC>(&::uEnvMap::setSceneEnable), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpScene", reinterpret_cast<MtObject* *>(&mpScene), 2u, 0u);
}

MtUI* uEnvMap::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

__attribute__((weak)) void uEnvMap::setCubeMap(rRenderTargetTexture* ptex) {
    DDON_STUB("uEnvMap::setCubeMap")
    /* stub */
}

static auto ddon_emit_0x01b5e6f0 __attribute__((used)) = &uEnvMap::getCubeMap;

__attribute__((weak)) void uEnvMap::setUpdateInterval(u32 i) {
    DDON_STUB("uEnvMap::setUpdateInterval")
    /* stub */
}

static auto ddon_emit_0x01b5e6e0 __attribute__((used)) = &uEnvMap::getUpdateInterval;

__attribute__((weak)) void uEnvMap::setTimeSharedRendering(bool v) {
    DDON_STUB("uEnvMap::setTimeSharedRendering")
    /* stub */
}

static auto ddon_emit_0x01b5e6d0 __attribute__((used)) = &uEnvMap::getTimeSharedRendering;

void uEnvMap::setSceneEnable(bool enable) {
    if (mSceneEnable != enable) {
        mSceneEnable = enable;
        setupScene();
    }
}

static auto ddon_emit_0x01b5e700 __attribute__((used)) = &uEnvMap::getSceneEnable;

__attribute__((weak)) void uEnvMap::makeBaseCubeMap(cDraw* pdraw, u32 face) {
    DDON_STUB("uEnvMap::makeBaseCubeMap")
    /* stub */
}

__attribute__((weak)) void uEnvMap::makeBluredCubeMap(cDraw* pdraw, f32 blur_pow, s32 ml) {
    DDON_STUB("uEnvMap::makeBluredCubeMap")
    /* stub */
}

__attribute__((weak)) void uEnvMap::makeBlendedCubeMap(cDraw* pdraw) {
    DDON_STUB("uEnvMap::makeBlendedCubeMap")
    /* stub */
}

inline uEnvMap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEnvMap::MyDTI uEnvMap::DTI("uEnvMap", &::cUnit::DTI, 272ul, 0u, 0u);

alignas(4) unsigned char uEnvMap_blur_vertices_bytes[480] __asm__("_ZN7uEnvMap13blur_verticesE") = {0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf};

__attribute__((weak)) MtObject* uEnvMap::MyDTI::newInstance() const {
    DDON_STUB("uEnvMap::MyDTI::newInstance")
    return nullptr;
}

inline void uEnvMap::setupScene() {
    // unproven
    if (mpCubeMap == nullptr) {
        return;
    }
    u32 size = mpCubeMap->getWidth();
    if (mpScene != nullptr) {
        mpScene->release();
        mpScene = nullptr;
    }
    if (mSceneEnable) {
        nDraw::SCENE_DESC desc;
        desc.width = size;
        desc.height = size;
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

