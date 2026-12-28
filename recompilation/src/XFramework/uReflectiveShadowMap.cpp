// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uReflectiveShadowMap.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cUnit.h"
#include "nDrawConstantTable.h"
#include "nDrawResource.h"
#include "nDrawScene.h"
#include "nDrawTexture.h"
#include "sRender.h"
#include "sUnit.h"
#include "uLight.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uReflectiveShadowMap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uReflectiveShadowMap::MyDTI uReflectiveShadowMap::DTI("uReflectiveShadowMap", &::cUnit::DTI, 240ul, 0u, 0u);

MtObject* uReflectiveShadowMap::MyDTI::newInstance() const {
    return new (16u) uReflectiveShadowMap;
}

void uReflectiveShadowMap::usage() {
}

uReflectiveShadowMap::~uReflectiveShadowMap() {
    if (mRSMBuffer0 != nullptr) {
        mRSMBuffer0->release();
        mRSMBuffer0 = nullptr;
    }
    if (mRSMBuffer1 != nullptr) {
        mRSMBuffer1->release();
        mRSMBuffer1 = nullptr;
    }
    if (mDepthStencil != nullptr) {
        mDepthStencil->release();
        mDepthStencil = nullptr;
    }
    if (mGBufferReduction != nullptr) {
        mGBufferReduction->release();
        mGBufferReduction = nullptr;
    }
    if (mDiffuseBufferReduction != nullptr) {
        mDiffuseBufferReduction->release();
        mDiffuseBufferReduction = nullptr;
    }
    if (mTempBuffer == nullptr) {
        return;
    }
    mTempBuffer->release();
    mTempBuffer = nullptr;
}

MtUI* uReflectiveShadowMap::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uReflectiveShadowMap::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mViewDistance", &mViewDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBackwardViewDistance", &mBackwardViewDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMapSize", reinterpret_cast<MT_MFUNC>(&::uReflectiveShadowMap::getMapSize), reinterpret_cast<MT_MFUNC>(&::uReflectiveShadowMap::setMapSize), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpTargetLight", reinterpret_cast<MtObject* *>(&mpTargetLight), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLightDir", &mLightDir, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLightColor", &mLightColor, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetLightEnable", &mTargetLightEnable, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIndirectLighting", &mIndirectLighting, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mReductionRatio", reinterpret_cast<MT_MFUNC>(&::uReflectiveShadowMap::getReductionRatio), reinterpret_cast<MT_MFUNC>(&::uReflectiveShadowMap::setReductionRatio), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mGatherType", &mGatherType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGatherSize", &mGatherSize, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGatherStep", &mGatherStep, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDistanceBias", &mDistanceBias, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLightingIntensity", &mLightingIntensity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlurSize", &mBlurSize, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlurFactorDepth", &mBlurFactorDepth, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlurFactorNormal", &mBlurFactorNormal, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUpsamplingType", &mUpsamplingType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUpsamplingFactorDepth", &mUpsamplingFactorDepth, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUpsamplingFactorNormal", &mUpsamplingFactorNormal, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRSMBuffer0", reinterpret_cast<MtObject* *>(&mRSMBuffer0), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRSMBuffer1", reinterpret_cast<MtObject* *>(&mRSMBuffer1), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGBufferReduction", reinterpret_cast<MtObject* *>(&mGBufferReduction), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDiffuseBufferReduction", reinterpret_cast<MtObject* *>(&mDiffuseBufferReduction), 3u, 0u);
}

static auto ddon_emit_0x01b63b30 __attribute__((used)) = &uReflectiveShadowMap::getMapSize;

void uReflectiveShadowMap::setMapSize(u32 size) {
    if (mMapSize == ((size + 31u) & 0xFFFFFFE0u)) {
        return;
    }
    mMapSize = (size + 31u) & 0xFFFFFFE0u;
    if (mRSMBuffer0 != nullptr) {
        mRSMBuffer0->release();
        mRSMBuffer0 = nullptr;
    }
    if (mRSMBuffer1 != nullptr) {
        mRSMBuffer1->release();
        mRSMBuffer1 = nullptr;
    }
    if (mDepthStencil == nullptr) {
        return;
    }
    mDepthStencil->release();
    mDepthStencil = nullptr;
}

static auto ddon_emit_0x01b63b40 __attribute__((used)) = &uReflectiveShadowMap::getReductionRatio;

void uReflectiveShadowMap::setReductionRatio(u32 ratio) {
    if (mReductionRatio == ratio) {
        return;
    }
    mReductionRatio = ratio;
    if (mGBufferReduction != nullptr) {
        mGBufferReduction->release();
        mGBufferReduction = nullptr;
    }
    if (mDiffuseBufferReduction != nullptr) {
        mDiffuseBufferReduction->release();
        mDiffuseBufferReduction = nullptr;
    }
    if (mTempBuffer == nullptr) {
        return;
    }
    mTempBuffer->release();
    mTempBuffer = nullptr;
}

void uReflectiveShadowMap::moveAfter() {
    uLight* v0_9 = mpTargetLight;
    const MtDTI* v0_0;
    MT_CTSTR v0_1;
    if (v0_9 != nullptr) {
        if ((v0_9->mBeFlag - 1u) > 1u) {
            mpTargetLight = nullptr;
            mTargetLightEnable = false;
            return;
        } else {
            mTargetLightEnable = false;
            const MtDTI& t0 = v0_9->getDTI();
            v0_1 = uInfiniteLight::DTI.mName;
            v0_0 = &t0;
        }
    } else {
        mTargetLightEnable = false;
        return;
    }
    for (;;) {
        if (v0_1 == v0_0->mName) {
            mTargetLightEnable = true;
            uInfiniteLight* plight = static_cast<uInfiniteLight*>(v0_9);
            mLightDir.x = plight->mDir.x;
            mLightDir.y = plight->mDir.y;
            mLightDir.z = plight->mDir.z;
            mLightDir.pad_ = 0.0f;
            f32 t1 = v0_9->mColor.y;
            f32 t2 = v0_9->mColor.z;
            mLightColor.x = v0_9->mColor.x;
            mLightColor.y = t1;
            mLightColor.z = t2;
            mLightColor.pad_ = 0.0f;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

void uReflectiveShadowMap::sync() {
    if (mRSMBuffer0 == nullptr) {
        mRSMBuffer0 = new (16u) nDraw::Texture(mMapSize, mMapSize, 1, 1, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 0, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    }
    if (mRSMBuffer1 == nullptr) {
        mRSMBuffer1 = new (16u) nDraw::Texture(mMapSize, mMapSize, 1, 1, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 0, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    }
    if (mDepthStencil == nullptr) {
        mDepthStencil = new (16u) nDraw::Texture(mMapSize, mMapSize, 1, 1, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 0, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    }
    f32 ratio;
    switch (mReductionRatio) {
    case 0: ratio = 0.25f; break;
    case 1: ratio = 0.2f; break;
    case 2: ratio = 0.166666672f; break;
    case 3: ratio = 0.125f; break;
    default: ratio = 0.25f; break;
    }
    mUpsamplingSize = 0.5f / ratio;
    MtSize size = sRender::getInstance()->getScreenSize();
    size.w = static_cast<s32>(size.w * ratio);
    size.h = static_cast<s32>(size.h * ratio);
    if (mGBufferReduction == nullptr) {
        mGBufferReduction = new (16u) nDraw::Texture(size.w, size.h, 1, 1, nDraw::FORMAT_R16G16B16A16_FLOAT, nDraw::USAGE_RENDERTARGET, 2, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    }
    if (mDiffuseBufferReduction == nullptr) {
        mDiffuseBufferReduction = new (16u) nDraw::Texture(size.w, size.h, 1, 1, nDraw::FORMAT_R16G16B16A16_FLOAT, nDraw::USAGE_RENDERTARGET, 2, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    }
    if (mTempBuffer == nullptr) {
        mTempBuffer = new (16u) nDraw::Texture(size.w, size.h, 1, 1, nDraw::FORMAT_R16G16B16A16_FLOAT, nDraw::USAGE_RENDERTARGET, 2, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    }
}

void uReflectiveShadowMap::draw(cDraw* pdraw) {
    if ((pdraw->mContext.drawmode & nDraw::MODE_DEFAULT) == 0) {
        return;
    }
    if (mpTargetLight == nullptr || !mTargetLightEnable || mRSMBuffer0 == nullptr || mRSMBuffer1 == nullptr || mDepthStencil == nullptr) {
        return;
    }
    if (mDiffuseBufferReduction == nullptr || mGBufferReduction == nullptr || mTempBuffer == nullptr) {
        return;
    }
    Context context;
    context.viewport = MtRect(0, 0, mMapSize, mMapSize);
    calcMatrices(pdraw, context);
    drawScene(pdraw, context);
    drawIndirectLighting(pdraw, context);
}

__attribute__((weak)) void uReflectiveShadowMap::calcMatrices(cDraw* pdraw, uReflectiveShadowMap::Context& contex) const {
    DDON_STUB("uReflectiveShadowMap::calcMatrices")
    /* stub */
}

void uReflectiveShadowMap::drawScene(cDraw* pdraw, const uReflectiveShadowMap::Context& context) {
    pdraw->setDrawPass(nDraw::PASS_SUBSCENE, false);
    pdraw->mContext.priority = 20;
    pdraw->mContext.drawmask_equal = pdraw->mContext.drawmask_equal;
    MtVector3 cameraPos(pdraw->getCameraPos());
    pdraw->beginBranch(nDraw::MODE_INDIRECT_LIGHT, "ReflectiveShadowMapScene");
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer  (0x259, false);
    if (pct) {
        pct->setVectorF(0x5800, &mLightDir.x);
    }
    pdraw->endConstantBuffer(0x259);
    pdraw->setDrawPass(nDraw::PASS_BEGIN, false);
    pdraw->mContext.priority = 1;
    pdraw->mContext.drawmask_equal = pdraw->mContext.drawmask_equal;
    pdraw->setupScene(context.view, context.proj, context.viewport, 100.0f);
    pdraw->setScissorRect(pdraw->getViewport());
    nDraw::RenderTargetView* targets[2];
    targets[0] = mRSMBuffer0->getRenderTargetView(0);
    targets[1] = mRSMBuffer1->getRenderTargetView(0);
    pdraw->setRenderTargets(2, targets, mDepthStencil->mpDSView[0], 0, 0);
    pdraw->clear(0x3f, MtColorF::Zero, 1.0f, 0);
    pdraw->setLODBase(cameraPos);
    sUnit::getInstance()->draw(pdraw);
    pdraw->endBranch();
}

__attribute__((weak)) void uReflectiveShadowMap::drawIndirectLighting(cDraw* pdraw, const uReflectiveShadowMap::Context& context) {
    DDON_STUB("uReflectiveShadowMap::drawIndirectLighting")
    /* stub */
}

const MtDTI& uReflectiveShadowMap::getDTI() const {
    return uReflectiveShadowMap::DTI;
}

