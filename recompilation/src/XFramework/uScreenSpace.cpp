// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uScreenSpace.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cPrim.h"
#include "cPrimTexHandle.h"
#include "cResource.h"
#include "cUnit.h"
#include "nDrawResource.h"
#include "nDrawTexture.h"
#include "nPrim.h"
#include "rRenderTargetTexture.h"
#include "sPrimitive.h"
#include "sRender.h"
#include "sUnit.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uScreenSpace::usage() {
}

const MtDTI& uScreenSpace::getDTI() const {
    return uScreenSpace::DTI;
}

void* uScreenSpace::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uScreenSpace::DTI)->memAlloc(sz, align, uScreenSpace::DTI.mID);
}

uScreenSpace::~uScreenSpace() {
    if (mpRenderTarget != nullptr) {
        mpRenderTarget->release();
        mpRenderTarget = nullptr;
    }
    releaseTexture();
}

void uScreenSpace::setup() {
    if (mpRenderTarget == nullptr) {
        if (mpColorTarget == nullptr) {
            createTexture(mTextureSize);
        }
    }
    this->cUnit::setup();
}

void uScreenSpace::draw(cDraw* p_draw) {
    nDraw::Texture* p_rt = mpRenderTarget != nullptr ? mpRenderTarget->mpTexture : mpColorTarget;
    nDraw::Texture* p_ds = mpDepthTarget;
    if (!drawScene(p_draw, p_rt, p_ds)) {
        return;
    }
    if (mDraw2D) {
        cPrim* p_prim = sPrimitive::getInstance()->getCPrim(p_draw, static_cast<nDraw::PASS_TYPE>(mPass), this);
        nPrim::Material mat = nPrim::Material::Default;
        mat.tex_handle = p_prim->setTexture(p_rt, nullptr, nullptr, nullptr);
        mat.attribute = mAttribute;
        p_prim->draw2DPolyFT4(mVertices[0].getVertex(), mVertices[1].getVertex(), mVertices[2].getVertex(), mVertices[3].getVertex(), mat, mDepth);
    }
}

MtUI* uScreenSpace::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uScreenSpace::createProperty(MtPropertyList& prop_list) {
    this->cUnit::createProperty(prop_list);
    prop_list << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mTextureSize", reinterpret_cast<MT_MFUNC>(&::uScreenSpace::getTextureSize), reinterpret_cast<MT_MFUNC>(&::uScreenSpace::setTextureSize), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    prop_list << MtProperty(static_cast<MtObject*>(this), "mpCamera", reinterpret_cast<MtObject* *>(&mpCamera), 16u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mCameraPos", &mCameraPos, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mCameraUp", &mCameraUp, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mCameraTarget", &mCameraTarget, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mNearPlane", &mNearPlane, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mFarPlane", &mFarPlane, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mFOV", &mFOV, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mSceneDrawMode", &mSceneDrawMode, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mSceneView", &mSceneView, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mClearColor", &mClearColor, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mDepthToAlpha", &mDepthToAlpha, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mFXAA", &mFXAA, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mDistortionEnabled", reinterpret_cast<MT_MFUNC>(&::uScreenSpace::isDistortionEnabled), reinterpret_cast<MT_MFUNC>(&::uScreenSpace::setDistortionEnable), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    prop_list << MtProperty(static_cast<MtObject*>(this), "mpColorTarget", reinterpret_cast<MtObject* *>(&mpColorTarget), 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mpDistortionTex", reinterpret_cast<MtObject* *>(&mpDistortionTex), 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mpRenderTarget", "resource", reinterpret_cast<MT_MFUNC>(&::uScreenSpace::getRenderTarget), reinterpret_cast<MT_MFUNC>(&::uScreenSpace::setRenderTarget), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    prop_list << MtProperty(static_cast<MtObject*>(this), "mPass", &mPass, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mPriority", &mPriority, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mLayer", &mLayer, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mDraw2D", &mDraw2D, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mAttribute", &mAttribute, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mDepth", &mDepth, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mPointTable", static_cast<MtObject*>(&mPointTable), 0u, 0u);
}

static auto ddon_emit_0x01b63d60 __attribute__((used)) = &uScreenSpace::setTextureSize;

static auto ddon_emit_0x01b63d50 __attribute__((used)) = &uScreenSpace::getTextureSize;

static auto ddon_emit_0x01b63d90 __attribute__((used)) = &uScreenSpace::getRenderTarget;

void uScreenSpace::setRenderTarget(rRenderTargetTexture* p_rt) {
    if (mpRenderTarget != nullptr) {
        mpRenderTarget->release();
        mpRenderTarget = nullptr;
        if (p_rt != nullptr) {
            releaseTexture();
            mpRenderTarget = p_rt;
            p_rt->addRef();
            createDepth(mpRenderTarget);
        } else {
            mpRenderTarget = nullptr;
            createTexture(mTextureSize);
        }
    } else {
        if (p_rt != nullptr) {
            releaseTexture();
            mpRenderTarget = p_rt;
            p_rt->addRef();
            createDepth(mpRenderTarget);
        } else {
            mpRenderTarget = nullptr;
        }
    }
}

static auto ddon_emit_0x01b63d80 __attribute__((used)) = &uScreenSpace::isDistortionEnabled;

void uScreenSpace::setDistortionEnable(bool enable) {
    static const u32 size[6] = {
        128,
        256,
        512,
        1024,
        2048,
        0,
    };
    if (mDistortionEnabled != enable) {
        mDistortionEnabled = enable;
        createDistortion(size[mTextureSize], size[mTextureSize]);
    }
}

__attribute__((weak)) s32 uScreenSpace::createTexture(u32 sz) {
    DDON_STUB("uScreenSpace::createTexture")
    return {};
}

s32 uScreenSpace::releaseTexture() {
    if (mpColorTarget != nullptr) {
        mpColorTarget->release();
        mpColorTarget = nullptr;
    }
    if (mpDepthTarget != nullptr) {
        mpDepthTarget->release();
        mpDepthTarget = nullptr;
    }
    if (mpTempColorTarget != nullptr) {
        mpTempColorTarget->release();
        mpTempColorTarget = nullptr;
    }
    if (mpDistortionTex != nullptr) {
        mpDistortionTex->release();
        mpDistortionTex = nullptr;
    }
    return 0;
}

s32 uScreenSpace::createDepth(rRenderTargetTexture* p_rt) {
    const nDraw::FORMAT_TYPE dep_tf = nDraw::FORMAT_D24_UNORM_S8_UINT;
    const nDraw::FORMAT_TYPE col_tf = p_rt->getHandle()->getFormat();
    u32 d_flag = 0x80;
    if (mpDepthTarget != nullptr) {
        mpDepthTarget->release();
        mpDepthTarget = nullptr;
    }
    // workaround
    mpDepthTarget = new(16) nDraw::Texture(getDTI().getName(), "DepthTarget", *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(p_rt) + 0xf0), *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(p_rt) + 0xf4), 1, 1, dep_tf, nDraw::USAGE_DEPTHSTENCIL, d_flag, nDraw::TEXMEMORY_VRAM);
    // workaround
    mpTempColorTarget = new(16) nDraw::Texture(getDTI().getName(), "TempColor", *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(p_rt) + 0xf0), *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(p_rt) + 0xf4), 1, 1, col_tf, nDraw::USAGE_RENDERTARGET, 0, nDraw::TEXMEMORY_VRAM);
    // workaround
    createDistortion(*reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(p_rt) + 0xf0), *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(p_rt) + 0xf4));
    return 0;
}

void uScreenSpace::drawUnit(cDraw* p_draw) {
    for (u32 ui = 0; ui < sUnit::getInstance()->mLineNum; ui++) {
        const u32 moveLineId = sUnit::getInstance()->getMoveLineId(ui);
        if (sUnit::getInstance()->mMoveLine[moveLineId].mDraw) {
            for (cUnit* p_unit = sUnit::getInstance()->mMoveLine[moveLineId].mpTop; p_unit != nullptr; p_unit = p_unit->mpNextUnit) {
                if (p_unit != this && p_unit->isDraw() && (p_unit->mDrawView & mSceneView) != 0 && (p_unit->mDrawMode & mSceneDrawMode) != 0) {
                    p_unit->draw(p_draw);
                }
            }
        }
    }
}

__attribute__((weak)) s32 uScreenSpace::drawScene(cDraw* p_draw, nDraw::Texture* p_rt, nDraw::Texture* p_ds) {
    DDON_STUB("uScreenSpace::drawScene")
    return {};
}

void uScreenSpace::createDistortion(u32 width, u32 height) {
    if (mDistortionEnabled) {
        if (width != 0 && height != 0) {
            if (mpDistortionTex != nullptr) {
                mpDistortionTex->release();
                mpDistortionTex = nullptr;
            }
            mpDistortionTex = new (16u) nDraw::Texture(width, height, 1, 1, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 0, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
        } else {
            if (mpDistortionTex != nullptr) {
                mpDistortionTex->release();
                mpDistortionTex = nullptr;
            }
        }
    } else {
        if (mpDistortionTex != nullptr) {
            mpDistortionTex->release();
            mpDistortionTex = nullptr;
        }
    }
}

inline uScreenSpace::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uScreenSpace::MyDTI uScreenSpace::DTI("uScreenSpace", &::cUnit::DTI, 672ul, 0u, 0u);

MtObject* uScreenSpace::MyDTI::newInstance() const {
    return new (16u) uScreenSpace;
}

