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

inline uEnvMap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEnvMap::MyDTI uEnvMap::DTI("uEnvMap", &::cUnit::DTI, 272ul, 0u, 0u);

alignas(4) unsigned char uEnvMap_blur_vertices_bytes[480] __asm__("_ZN7uEnvMap13blur_verticesE") = {0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x80, 0xbf};

MtObject* uEnvMap::MyDTI::newInstance() const {
    return new (16u) uEnvMap;
}

void uEnvMap::usage() {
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

static auto ddon_emit_0x01b5e6d0 __attribute__((used)) = &uEnvMap::getTimeSharedRendering;

void uEnvMap::setTimeSharedRendering(bool v) {
    if (mTimeSharedRendering != v) {
        mTimeSharedRendering = v;
        mCurrentFace[0] = mCurrentFace[1] = 0;
        mCurrentMipLevel[0] = mCurrentMipLevel[1] = 0;
    }
}

static auto ddon_emit_0x01b5e6e0 __attribute__((used)) = &uEnvMap::getUpdateInterval;

void uEnvMap::setUpdateInterval(u32 i) {
    if (mUpdateInterval != i) {
        if (i == 0) {
            i = 1;
        }
        mUpdateInterval = i;
        mInnerUpdateInterval = i;
        mUpdateCount[0] = i - 1;
        mUpdateCount[1] = i - 1;
        mCurrentTexture = 0;
        mCurrentFace[0] = mCurrentFace[1] = 0;
        mCurrentMipLevel[0] = mCurrentMipLevel[1] = 0;
    }
}

static auto ddon_emit_0x01b5e6f0 __attribute__((used)) = &uEnvMap::getCubeMap;

void uEnvMap::setCubeMap(rRenderTargetTexture* ptex) {
    if (mpCubeMap == ptex) {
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
    u32 lv = mpCubeMap->mpTexture->getLevelCount();
    u32 w = mpCubeMap->mOrgWidth;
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
    nDraw::FORMAT_TYPE face_fmt = nDraw::FORMAT_R16G16B16A16_FLOAT;
    mpCubeMapFace = new (16u) nDraw::Texture(getDTI().getName(), "CubeMapFace", w, w, lv, 1u, face_fmt, nDraw::USAGE_RENDERTARGET, 0u, nDraw::TEXMEMORY_VRAM);
    mpCubeMapDepth = new (16u) nDraw::Texture(w, w, lv, 1u, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 0u, nullptr, 0u, nullptr, nDraw::TEXMEMORY_VRAM);
    u32 misc = 0x408008u;
    mpCubeMapSource[0] = new (16u) nDraw::Texture(w, w, lv, 6u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, misc, nullptr, 0u, nullptr, nDraw::TEXMEMORY_VRAM);
    mpCubeMapSource[1] = new (16u) nDraw::Texture(w, w, lv, 6u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, misc, nullptr, 0u, nullptr, nDraw::TEXMEMORY_VRAM);
    mpCubeMapSource[2] = new (16u) nDraw::Texture(w, w, lv, 6u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, misc, nullptr, 0u, nullptr, nDraw::TEXMEMORY_VRAM);
    if (mpCubeMap != nullptr) {
        u32 scene_w = mpCubeMap->mOrgWidth;
        if (mpScene != nullptr) {
            mpScene->release();
            mpScene = nullptr;
        }
        if (mSceneEnable) {
            nDraw::SCENE_DESC desc;
            desc.width = scene_w;
            desc.height = scene_w;
            desc.hdr_type = nDraw::HDR_FLOAT;
            desc.aa_type = nDraw::ANTIALIAS_NONE;
            desc.scene_attr = 0x4010u;
            desc.hdr_emphasis = 0.0f;
            desc.clear_color = 0;
            desc.dl_light = nDraw::DL_LIGHT_APPROXIMATE_SPECULAR;
            desc.dl_hdr = nDraw::DL_HDR_FLOAT;
            desc.dl_transparent = nDraw::DL_TRANSPARENT_SIZE_QUARTER_LAYER_4;
            mpScene = new (16u) nDraw::Scene(desc);
        }
    }
}

static auto ddon_emit_0x01b5e700 __attribute__((used)) = &uEnvMap::getSceneEnable;

void uEnvMap::setSceneEnable(bool enable) {
    if (mSceneEnable != enable) {
        mSceneEnable = enable;
        setupScene();
    }
}

MtUI* uEnvMap::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uEnvMap::move() {
    if (mpParent == nullptr) {
        return;
    }
    if ((mpParent->mBeFlag - 1u) > 1u) {
        mpParent = nullptr;
    }
}

void uEnvMap::sync() {
    if (sRender::getInstance()->getSceneAttribute() & 0x4000) {
        setSceneEnable(true);
    } else {
        setSceneEnable(false);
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

void uEnvMap::draw(cDraw* pdraw) {
    if (mpCubeMap == nullptr) {
        return;
    }
    if (mFirstTime) {
        mCurrentPos = mCenterPos;
        if (mCameraTarget) {
            mCurrentPos = MtVector3(pdraw->getCameraPos()) + MtVector3(pdraw->getCameraDir()) * pdraw->getCameraTargetDist();
        } else if (mpParent != nullptr) {
            mCurrentPos = mCurrentPos.transform(mpParent->getWorldMatrix(mParentNo));
        }
        mFirstTime = false;
    }
    u32 sli_flag = 0;
    u32 face = mCurrentFace[sli_flag];
    s32 ml = mCurrentMipLevel[sli_flag];
    u32 update_count = mUpdateCount[sli_flag];
    u32 face_num = 0;
    s32 ml_num = 0;
    s32 map_ml = mpCubeMap->mpTexture->getLevelCount() - 1;
    if (mTimeSharedRendering) {
        u32 time_remains = mInnerUpdateInterval - update_count;
        if (time_remains == 0) {
            time_remains = 1;
        }
        u32 face_remains = 6 - face;
        u32 ml_remains = map_ml - ml;
        if (face_remains + ml_remains != 0) {
            u32 num = (face_remains + ml_remains) / time_remains;
            num = (num != 0) ? num : 1;
            face_num = (num <= face_remains) ? num : face_remains;
            ml_num = num - face_num;
        }
    } else {
        if (face < 6) {
            face_num = 6 - face;
            ml_num = map_ml - ml;
        }
    }
    pdraw->setDrawPass(nDraw::PASS_SUBSCENE, false);
    pdraw->setDrawPriority(1);
    pdraw->beginBranch(nDraw::MODE_ENV, "EnvCube");
    sScene::getInstance()->setToneMapState(pdraw);
    if (face_num > 0) {
        for (u32 i = face; i < face + face_num; i++) {
            makeBaseCubeMap(pdraw, i);
        }
        mCurrentFace[sli_flag] += face_num;
    }
    if (ml_num > 0) {
        for (s32 i = ml; i < ml + ml_num;) {
            ++i;
            makeBluredCubeMap(pdraw, mCubicBlurPow * exp2f(1.0f - static_cast<f32>(i)), i);
        }
        mCurrentMipLevel[sli_flag] += ml_num;
    }
    if (mInnerUpdateInterval > 1) {
        makeBlendedCubeMap(pdraw);
    }
    pdraw->endBranch();
    mUpdateCount[sli_flag] = (update_count + 1) % mInnerUpdateInterval;
    if (mUpdateCount[sli_flag] == 0) {
        mCurrentTexture++;
        if (mCurrentTexture == 6) {
            mCurrentTexture = 3;
        }
        mCurrentFace[0] = 0;
        mCurrentFace[1] = 0;
        mCurrentMipLevel[0] = 0;
        mCurrentMipLevel[1] = 0;
        mCurrentPos = mCenterPos;
        if (mCameraTarget) {
            mCurrentPos = MtVector3(pdraw->getCameraPos()) + MtVector3(pdraw->getCameraDir()) * pdraw->getCameraTargetDist();
        } else if (mpParent != nullptr) {
            mCurrentPos = mCurrentPos.transform(mpParent->getWorldMatrix(mParentNo));
        }
    }
}

__attribute__((weak)) void uEnvMap::makeBaseCubeMap(cDraw* pdraw, u32 face) {
    DDON_STUB("uEnvMap::makeBaseCubeMap")
    /* stub */
}

__attribute__((weak)) void uEnvMap::makeBluredCubeMap(cDraw* pdraw, f32 blur_pow, s32 ml) {
    DDON_STUB("uEnvMap::makeBluredCubeMap")
    /* stub */
}

void uEnvMap::makeBlendedCubeMap(cDraw* pdraw) {
    nDraw::Texture* pSrc0 = *(mCurrentTexture >= 2 ? &mpCubeMapSource[(mCurrentTexture + 1) % 3] : &mpCubeMapSource[0]);
    nDraw::Texture* pSrc1 = *(mCurrentTexture >= 2 ? &mpCubeMapSource[(mCurrentTexture + 2) % 3] : &mpCubeMapSource[0]);
    u32 sli_flag = 0;
    f32 blend_factor = static_cast<f32>(mUpdateCount[sli_flag]) / static_cast<f32>(mUpdateInterval);
    pdraw->setDrawPass(nDraw::PASS_FILTER, false);
    pdraw->setDrawPriority(100);
    for (u32 face = 0; face < 6; face++) {
        for (u32 ml = 0; ml < mpCubeMap->mpTexture->getLevelCount(); ml++) {
            nDraw::RenderTargetView* rtview = mpCubeMap->mpTexture->getRenderTargetView(face * mpCubeMap->mpTexture->getLevelCount() + ml);
            pdraw->setRenderTarget(rtview, nullptr, 0, 0);
            pdraw->setViewport(MtRect(0, 0, rtview->getWidth(), rtview->getHeight()));
            nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x2ba, false);
            if (pct != nullptr) {
                pct->setScalarF(0x5000, static_cast<f32>(ml));
                pct->setScalarF(0x6000, blend_factor);
            }
            pdraw->endConstantBuffer(0x2ba);
            pdraw->setInputLayout(0x50217050, 0);
            pdraw->setTechnique(0x54624b37, 1, 0);
            pdraw->setDepthStencilState(440, 0);
            pdraw->setRasterizerState(449);
            pdraw->setBlendState(389, MtColor::White);
            pdraw->setTexture(0x05a3f339, pSrc0);
            pdraw->setTexture(0x8c5a13b0, pSrc1);
            pdraw->setPrimitiveTopology(static_cast<nDraw::PRIMITIVE_TOPOLOGY>(4));
            pdraw->beginDraw();
            void* pdbuf = pdraw->drawUP(4, sizeof(CUBIC_BLUR_VERTEX));
            if (pdbuf != nullptr) {
                memcpy(pdbuf, &blur_vertices[face * 4], sizeof(CUBIC_BLUR_VERTEX) * 4);
            }
            pdraw->endDraw();
        }
    }
}

const MtDTI& uEnvMap::getDTI() const {
    return uEnvMap::DTI;
}

inline void* uEnvMap::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uEnvMap::DTI.::MtDTI::getID());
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

inline uEnvMap::uEnvMap() {
    setDrawMode(nDraw::MODE_DEFAULT);
    mpCubeMap = nullptr;
    mpCubeMapSource[0] = nullptr;
    mpCubeMapSource[1] = nullptr;
    mpCubeMapSource[2] = nullptr;
    mpCubeMapFace = nullptr;
    mpCubeMapDepth = nullptr;
    mCenterPos = MtVector3::Zero;
    mNear = 1.0f;
    mFar = 500000.0f;
    mCameraTarget = true;
    mBkColor = MtColor::Black;
    mMSAA = MSAA_4X;
    mCubicBlurPow = 4096.0f;
    mpParent = nullptr;
    mParentNo = 0;
    mUpdateInterval = 1;
    mInnerUpdateInterval = 1;
    mUpdateCount[0] = 0;
    mUpdateCount[1] = 0;
    mCurrentPos = MtVector3::Zero;
    mCurrentTexture = 0;
    mTimeSharedRendering = false;
    mFogEnable = false;
    mpScene = nullptr;
    mCurrentFace[0] = 0;
    mCurrentFace[1] = 0;
    mCurrentMipLevel[0] = 0;
    mCurrentMipLevel[1] = 0;
    mSceneEnable = (sRender::getInstance()->getSceneAttribute() & 0x4000) != 0;
    mFirstTime = true;
}

