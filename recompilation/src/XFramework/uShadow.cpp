// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <ymath.h>
#include "uShadow.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollision.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtRandom.h"
#include "cDraw.h"
#include "cLightVolume.h"
#include "cUnit.h"
#include "nDrawConstantTable.h"
#include "nDrawRasterizerState.h"
#include "nDrawResource.h"
#include "nDrawScene.h"
#include "nDrawTexture.h"
#include "nGUI.h"
#include "sRender.h"
#include "sScene.h"
#include "sShadow.h"
#include "sUnit.h"
#include "uFilter.h"
#include "uLight.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace {
static const SO_HANDLE shadowVarianceHandles[4] = {
    2249773669,
    4111577702,
    1611272807,
    318993000,
};
}

namespace {
static const SO_HANDLE shadowMapHandles[4] = {
    1332892560,
    1014707089,
    2841678738,
    3664376723,
};
}

namespace {
static const SO_HANDLE shadowIsOutOfRangeHandles[4] = {
    4020238187,
    2627114860,
    160249709,
    2055493486,
};
}

namespace {
static const SO_HANDLE shadowReceiveRTHandles[4] = {
    2965079931,
    3283281788,
    1453934461,
    631252862,
};
}

namespace {
static const SO_HANDLE shadowFilterHandles[4] = {
    3172456319,
    3458119552,
    1527060353,
    671905666,
};
}

namespace {
static const SO_HANDLE shadowFilterPointHandles[4] = {
    1573345155,
    785266564,
    3151337349,
    3369924486,
};
}

namespace {
static const SO_HANDLE shadowLightFaceHandles[4] = {
    2835662703,
    3658327920,
    1326843761,
    1008691058,
};
}

namespace {
static const SO_HANDLE shadowReceiveAttnHandles[4] = {
    2399758199,
    4227860344,
    1763420025,
    437438330,
};
}

namespace {
static const SO_HANDLE shadowReceiveCBHandles[4] = {
    4292944525,
    2364031630,
    435413647,
    1794802320,
};
}

MtObject* uShadow::MyDTI::newInstance() const {
    return nullptr;
}

void uShadow::usage() {
}

uShadow::uShadow() {
    sScene::getInstance()->attach(this);
    mpDepthStencilCache = nullptr;
    mpDepthMapCache = nullptr;
    mpDepthStencil = nullptr;
    mpDepthTempMap = nullptr;
    mpTempMap = nullptr;
    mpDepthMap = nullptr;
    mShadowViewDistance = 8192.0f;
    mShadowViewSize = MtVector4(1000.0f, 1000.0f, 0.0f, 0.0f);
    mShadowDepthBias = 0.0f;
    mShadowSlopeScaledDepthBias = 0.0f;
    mShadowDistanceScaledDepthBias = 0.0f;
    mNearClipDistance = 16.0f;
    mShadowGroup = 0;
    mShadowMapType = SHADOW_DEPTH_MAP;
    mPCFType = PCF_BILINEAR_3x3;
    mVSMBlurType = VSM_BLUR_GAUS_5x5;
    mDispersion = 1.0f;
    setBlurParam();
    mAlphaThreshold = 0.125f;
    mBackforwardViewDistance = 4000.0f;
    mBorderGradation = 0.35f;
    mTargetLightEnable = false;
    mpTargetLight = nullptr;
    mVarianceEpsilon = 0.0001f;
    mPmaxPower = 4.0f;
    mMapSize = 512;
    mStandBy = false;
    mInitialized = false;
    mMappedToLight = false;
    mDeferredShadow = false;
    mComparisonEnable = true;
    mLimitRangeEnable = false;
    mDrawEnable = true;
    mShadowAttn = 1.0f;
    mManagedType = MANAGED_TYPE_DISABLE;
    mPriorityBias = 0.0f;
    mStateCache.mShadowGroup = mShadowGroup;
    mStateCache.mShadowDepthBias = mShadowDepthBias;
    mStateCache.mShadowSlopeScaledDepthBias = mShadowSlopeScaledDepthBias;
    mStateCache.mShadowViewDistance = mShadowViewDistance;
    mStateCache.mNearClipDistance = mNearClipDistance;
    mStateCache.mAlphaThreshold = mAlphaThreshold;
    mStateCache.mBorderGradation = mBorderGradation;
    mValidShadowMapCache = false;
    mCacheCounter = 0;
    mShadowMapCacheEnable = false;
    mShadowMapCacheSceneHash = 0xffffffffu;
    mDrawCache = false;
    setDrawMode(1);
    for (u32 c = 0; c < 3; c++) {
        memset(&mRasterizerDesc[c], 0, sizeof(mRasterizerDesc[c]));
        mRasterizerDesc[c].fill_mode = 1;
        mRasterizerDesc[c].cull_mode = c;
        mRasterizerDesc[c].scissor_enable = 1;
        mpRasterizerState[c] = new (16u) nDraw::RasterizerState(&mRasterizerDesc[c]);
    }
    mCacheIDOffset = 0;
    mCacheID = reinterpret_cast<uintptr>(mpRasterizerState[0]) ^ reinterpret_cast<uintptr>(mpRasterizerState[1]) ^ reinterpret_cast<uintptr>(mpRasterizerState[2]);
    mCacheID <<= 6;
    mCacheID = sShadow::getInstance()->allocShadowCacheID(mCacheID);
    mIsPS3Disable = false;
    mIsPS4Disable = false;
    mIsPCDisable = false;
}

__attribute__((weak)) void uShadow::setBlurParam() {
    DDON_STUB("uShadow::setBlurParam")
    /* stub */
}

uShadow::~uShadow() {
    (sScene::mpInstance)->sScene::detach(static_cast<cUnit*>(this));
    if (mpDepthMap != nullptr) {
        mpDepthMap->release();
        mpDepthMap = nullptr;
    }
    if (mpTempMap != nullptr) {
        mpTempMap->release();
        mpTempMap = nullptr;
    }
    if (mpDepthTempMap != nullptr) {
        mpDepthTempMap->release();
        mpDepthTempMap = nullptr;
    }
    if (mpDepthStencil != nullptr) {
        mpDepthStencil->release();
        mpDepthStencil = nullptr;
    }
    if (mpDepthMapCache != nullptr) {
        mpDepthMapCache->release();
        mpDepthMapCache = nullptr;
    }
    if (mpDepthStencilCache != nullptr) {
        mpDepthStencilCache->release();
        mpDepthStencilCache = nullptr;
    }
    releaseShadowMapSub();
    if (mpRasterizerState[0] != nullptr) {
        mpRasterizerState[0]->release();
        mpRasterizerState[0] = nullptr;
    }
    if (mpRasterizerState[1] != nullptr) {
        mpRasterizerState[1]->release();
        mpRasterizerState[1] = nullptr;
    }
    if (mpRasterizerState[2] != nullptr) {
        mpRasterizerState[2]->release();
        mpRasterizerState[2] = nullptr;
    }
    if (mCacheID != 0) {
        (sShadow::mpInstance)->sShadow::freeShadowCacheID(mCacheID);
        mCacheID = 0;
    }
}

void uShadow::kill() {
    if (mCacheID != 0) {
        (sShadow::mpInstance)->sShadow::freeShadowCacheID(mCacheID);
        mCacheID = 0;
    }
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) != 0) {
        return;
    }
    if ((mBeFlag - 1u) <= 1u) {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
    }
}

void uShadow::setup() {
    this->cUnit::setup();
    mInitialized = true;
    if (mStandBy) {
        return;
    }
    if (mpDepthMap == nullptr) {
        createShadowMap();
    }
}

void uShadow::createCommonProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mShadowGroup", &mShadowGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mShadowMapType", reinterpret_cast<MT_MFUNC>(&::uShadow::getShadowMapType), reinterpret_cast<MT_MFUNC>(&::uShadow::setShadowMapType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMapSize", reinterpret_cast<MT_MFUNC>(&::uShadow::getMapSize), reinterpret_cast<MT_MFUNC>(&::uShadow::setMapSize), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "MapSize(True)", reinterpret_cast<MT_MFUNC>(&::uShadow::getMapSizeTrue), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mShadowViewDistance", &mShadowViewDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShadowDepthBias", &mShadowDepthBias, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mShadowSlopeScaledDepthBias", reinterpret_cast<MT_MFUNC>(&::uShadow::getShadowSlopeScaledDepthBias), reinterpret_cast<MT_MFUNC>(&::uShadow::setShadowSlopeScaledDepthBias), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mShadowDistanceScaledDepthBias", &mShadowDistanceScaledDepthBias, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mShadowSlopeDepthBias", reinterpret_cast<MT_MFUNC>(&::uShadow::getShadowDistanceScaledDepthBias), reinterpret_cast<MT_MFUNC>(&::uShadow::setShadowDistanceScaledDepthBias), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mAlphaThreshold", &mAlphaThreshold, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBackforwardViewDistance", &mBackforwardViewDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mStandBy", reinterpret_cast<MT_MFUNC>(&::uShadow::getStandBy), reinterpret_cast<MT_MFUNC>(&::uShadow::setStandBy), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mMappedToLight", reinterpret_cast<MT_MFUNC>(&::uShadow::isMappedToLight), reinterpret_cast<MT_MFUNC>(&::uShadow::setMappedToLight), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    if (mShadowType <= 1u) {
        s << MtProperty(static_cast<MtObject*>(this), "mDeferredShadow", &mDeferredShadow, 0u, 0u);
    }
    if ((mShadowType - 3u) <= 1u) {
        s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "ShadowMapCacheEnable", reinterpret_cast<MT_MFUNC>(&::uShadow::getShadowMapCacheEnable), reinterpret_cast<MT_MFUNC>(&::uShadow::setShadowMapCacheEnable), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    }
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mManagedType", reinterpret_cast<MT_MFUNC>(&::uShadow::getManagedType), reinterpret_cast<MT_MFUNC>(&::uShadow::setManagedType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mPriorityBias", &mPriorityBias, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDrawEnable", &mDrawEnable, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShadowAttn", &mShadowAttn, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mVSMBlurType", reinterpret_cast<MT_MFUNC>(&::uShadow::getVSMBlurType), reinterpret_cast<MT_MFUNC>(&::uShadow::setVSMBlurType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mDispersion", reinterpret_cast<MT_MFUNC>(&::uShadow::getDispersion), reinterpret_cast<MT_MFUNC>(&::uShadow::setDispersion), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mVarianceEpsilon", &mVarianceEpsilon, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPmaxPower", &mPmaxPower, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mPCFType", reinterpret_cast<MT_MFUNC>(&::uShadow::getPCFType), reinterpret_cast<MT_MFUNC>(&::uShadow::setPCFType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mBorderGradation", &mBorderGradation, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpDepthMap", reinterpret_cast<MtObject* *>(&mpDepthMap), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTempMap", reinterpret_cast<MtObject* *>(&mpTempMap), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpDepthTempMap", reinterpret_cast<MtObject* *>(&mpDepthTempMap), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpDepthStencil", reinterpret_cast<MtObject* *>(&mpDepthStencil), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpDepthMapCache", reinterpret_cast<MtObject* *>(&mpDepthMapCache), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpDepthStencilCache", reinterpret_cast<MtObject* *>(&mpDepthStencilCache), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mIsPS3Disable", reinterpret_cast<MT_MFUNC>(&::uShadow::getPS3DisableMode), reinterpret_cast<MT_MFUNC>(&::uShadow::setPS3DisableMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mIsPS4Disable", reinterpret_cast<MT_MFUNC>(&::uShadow::getPS4DisableMode), reinterpret_cast<MT_MFUNC>(&::uShadow::setPS4DisableMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mIsPCDisable", reinterpret_cast<MT_MFUNC>(&::uShadow::getPCDisableMode), reinterpret_cast<MT_MFUNC>(&::uShadow::setPCDisableMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

u32 uShadow::getShadowMapType() const {
    return mShadowMapType;
}

void uShadow::setShadowMapType(u32 type) {
    if (mShadowMapType != type) {
        mShadowMapType = type;
        if (mpDepthMap != nullptr) {
            mpDepthMap->release();
            mpDepthMap = nullptr;
        }
        if (mpTempMap != nullptr) {
            mpTempMap->release();
            mpTempMap = nullptr;
        }
        if (mpDepthTempMap != nullptr) {
            mpDepthTempMap->release();
            mpDepthTempMap = nullptr;
        }
        if (mpDepthStencil != nullptr) {
            mpDepthStencil->release();
            mpDepthStencil = nullptr;
        }
        if (mpDepthMapCache != nullptr) {
            mpDepthMapCache->release();
            mpDepthMapCache = nullptr;
        }
        if (mpDepthStencilCache != nullptr) {
            mpDepthStencilCache->release();
            mpDepthStencilCache = nullptr;
        }
        releaseShadowMapSub();
        createShadowMap();
    }
}

static auto ddon_emit_0x01b642d0 __attribute__((used)) = &uShadow::getMapSize;

void uShadow::setMapSize(u32 size) {
    mMapSizeOriginal = size;
    if (mManagedType != MANAGED_TYPE_ALLOCATION_CULLING) {
        f32 mul = sShadow::getInstance()->getShadowSizeMulValue();
        if (!(mul > 1.0f && isKindOf(uPointShadow::DTI))) {
            size = static_cast<u32>(static_cast<f32>(size) * mul);
            size = (size < 0x800) ? size : 0x800;
            size = (size > 0x10) ? size : 0x10;
        }
    }
    size = (size + 0x1f) & ~0x1f;
    if (mMapSize != size) {
        mMapSize = size;
        releaseShadowMap();
        createShadowMap();
        setBlurParam();
    }
}

static auto ddon_emit_0x01b642e0 __attribute__((used)) = &uShadow::getMapSizeTrue;

f32 uShadow::getShadowSlopeScaledDepthBias() const {
    return mShadowSlopeScaledDepthBias;
}

void uShadow::setShadowSlopeScaledDepthBias(f32 b) {
    if (mShadowSlopeScaledDepthBias == b) {
        return;
    }
    mShadowSlopeScaledDepthBias = b;
    mRasterizerDesc[0].dbias_slope = mShadowSlopeScaledDepthBias;
    if (mpRasterizerState[0] != nullptr) {
        mpRasterizerState[0]->release();
        mpRasterizerState[0] = nullptr;
    }
    mpRasterizerState[0] = new (16u) nDraw::RasterizerState(&mRasterizerDesc[0]);
    mRasterizerDesc[1].dbias_slope = b;
    if (mpRasterizerState[1] != nullptr) {
        mpRasterizerState[1]->release();
        mpRasterizerState[1] = nullptr;
    }
    mpRasterizerState[1] = new (16u) nDraw::RasterizerState(&mRasterizerDesc[1]);
    mRasterizerDesc[2].dbias_slope = b;
    if (mpRasterizerState[2] != nullptr) {
        mpRasterizerState[2]->release();
        mpRasterizerState[2] = nullptr;
    }
    mpRasterizerState[2] = new (16u) nDraw::RasterizerState(&mRasterizerDesc[2]);
}

f32 uShadow::getShadowDistanceScaledDepthBias() const {
    return mShadowDistanceScaledDepthBias;
}

void uShadow::setShadowDistanceScaledDepthBias(f32 b) {
    mShadowDistanceScaledDepthBias = b;
}

bool uShadow::getStandBy() const {
    return mStandBy;
}

void uShadow::setStandBy(bool s) {
    if (mStandBy != s) {
        mStandBy = s;
        if (s) {
            if (mpDepthMap != nullptr) {
                mpDepthMap->release();
                mpDepthMap = nullptr;
            }
            if (mpTempMap != nullptr) {
                mpTempMap->release();
                mpTempMap = nullptr;
            }
            if (mpDepthTempMap != nullptr) {
                mpDepthTempMap->release();
                mpDepthTempMap = nullptr;
            }
            if (mpDepthStencil != nullptr) {
                mpDepthStencil->release();
                mpDepthStencil = nullptr;
            }
            if (mpDepthMapCache != nullptr) {
                mpDepthMapCache->release();
                mpDepthMapCache = nullptr;
            }
            if (mpDepthStencilCache != nullptr) {
                mpDepthStencilCache->release();
                mpDepthStencilCache = nullptr;
            }
            releaseShadowMapSub();
        } else {
            createShadowMap();
        }
    }
}

static auto ddon_emit_0x01b642f0 __attribute__((used)) = &uShadow::isMappedToLight;

void uShadow::setMappedToLight(bool mappedToLight) {
    if (mMappedToLight == mappedToLight) {
        return;
    }
    mMappedToLight = mappedToLight;
}

static auto ddon_emit_0x01b64300 __attribute__((used)) = &uShadow::getShadowMapCacheEnable;

void uShadow::setShadowMapCacheEnable(bool enable) {
    if (mShadowMapCacheEnable != enable) {
        if (mpDepthMap != nullptr) {
            mpDepthMap->release();
            mpDepthMap = nullptr;
        }
        if (mpTempMap != nullptr) {
            mpTempMap->release();
            mpTempMap = nullptr;
        }
        if (mpDepthTempMap != nullptr) {
            mpDepthTempMap->release();
            mpDepthTempMap = nullptr;
        }
        if (mpDepthStencil != nullptr) {
            mpDepthStencil->release();
            mpDepthStencil = nullptr;
        }
        if (mpDepthMapCache != nullptr) {
            mpDepthMapCache->release();
            mpDepthMapCache = nullptr;
        }
        if (mpDepthStencilCache != nullptr) {
            mpDepthStencilCache->release();
            mpDepthStencilCache = nullptr;
        }
        releaseShadowMapSub();
        mShadowMapCacheEnable = enable;
        createShadowMap();
    }
}

static auto ddon_emit_0x01b64310 __attribute__((used)) = &uShadow::getManagedType;

void uShadow::setManagedType(u32 type) {
    if (mManagedType != type) {
        if (mpDepthMap != nullptr) {
            mpDepthMap->release();
            mpDepthMap = nullptr;
        }
        if (mpTempMap != nullptr) {
            mpTempMap->release();
            mpTempMap = nullptr;
        }
        if (mpDepthTempMap != nullptr) {
            mpDepthTempMap->release();
            mpDepthTempMap = nullptr;
        }
        if (mpDepthStencil != nullptr) {
            mpDepthStencil->release();
            mpDepthStencil = nullptr;
        }
        if (mpDepthMapCache != nullptr) {
            mpDepthMapCache->release();
            mpDepthMapCache = nullptr;
        }
        if (mpDepthStencilCache != nullptr) {
            mpDepthStencilCache->release();
            mpDepthStencilCache = nullptr;
        }
        releaseShadowMapSub();
        mpTempMap = nullptr;
        mpDepthMap = nullptr;
        mpDepthStencilCache = nullptr;
        mpDepthMapCache = nullptr;
        mpDepthStencil = nullptr;
        if (type == 0) {
            mDrawEnable = true;
        }
        mManagedType = type;
        mCacheCounter = 0;
        mValidShadowMapCache = false;
        createShadowMap();
    }
}

u32 uShadow::getVSMBlurType() const {
    return mVSMBlurType;
}

void uShadow::setVSMBlurType(u32 t) {
    if (mVSMBlurType != t) {
        mVSMBlurType = t;
        setBlurParam();
    }
}

f32 uShadow::getDispersion() const {
    return mDispersion;
}

void uShadow::setDispersion(f32 d) {
    if (mDispersion == d) {
        return;
    }
    mDispersion = d;
    setBlurParam();
}

u32 uShadow::getPCFType() const {
    if (mShadowMapType == 0) {
        return mPCFType;
    } else {
        return 0;
    }
}

void uShadow::setPCFType(u32 p) {
    if (mPCFType == p) {
        return;
    }
    mPCFType = p;
}

static auto ddon_emit_0x01b64320 __attribute__((used)) = &uShadow::getPS3DisableMode;

void uShadow::setPS3DisableMode(bool set) {
    mIsPS3Disable = set;
    if (mpHardwareDispCtrl == nullptr) {
        return;
    }
    if (set) {
        mpHardwareDispCtrl->mFlag = mpHardwareDispCtrl->mFlag | 1u;
    } else {
        mpHardwareDispCtrl->mFlag = mpHardwareDispCtrl->mFlag & 0xFFFFFFFEu;
    }
}

static auto ddon_emit_0x01b64330 __attribute__((used)) = &uShadow::getPS4DisableMode;

void uShadow::setPS4DisableMode(bool set) {
    mIsPS4Disable = set;
    if (mpHardwareDispCtrl == nullptr) {
        return;
    }
    if (set) {
        mpHardwareDispCtrl->mFlag = mpHardwareDispCtrl->mFlag | 2u;
    } else {
        mpHardwareDispCtrl->mFlag = mpHardwareDispCtrl->mFlag & 0xFFFFFFFDu;
    }
}

static auto ddon_emit_0x01b64340 __attribute__((used)) = &uShadow::getPCDisableMode;

void uShadow::setPCDisableMode(bool set) {
    mIsPCDisable = set;
    if (mpHardwareDispCtrl == nullptr) {
        return;
    }
    if (set) {
        mpHardwareDispCtrl->mFlag = mpHardwareDispCtrl->mFlag | 4u;
    } else {
        mpHardwareDispCtrl->mFlag = mpHardwareDispCtrl->mFlag & 0xFFFFFFFBu;
    }
}

void uShadow::draw(cDraw* pdraw) {
    if ((pdraw->mContext.drawmode & 1u) == 0) {
        return;
    }
    if (!mStandBy) {
        setupMultiShadow(pdraw);
        drawSub(pdraw);
    }
}

void uShadow::setupMultiShadow(cDraw* pdraw) {
    bool multi_shadow = sScene::getInstance()->isMultiShadowUnit();
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x25Bu, false);
    if (pct != nullptr) {
        pct->setScalarB(0x0u, multi_shadow);
        pdraw->endConstantBuffer(0x25Bu);
    }
}

void uShadow::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    MtOBB obb;
    if (getLimitRangeOBB(&obb)) {
        obb.coord.m[3] += MtVector4(offset, 0.0f);
    }
}

u64 uShadow::getSystemUnitGroup() const {
    return 2;
}

void uShadow::drawCaster(cDraw* pdraw, uShadow::ShadowMap& shadowMap) {
    pdraw->setDrawPass(nDraw::PASS_SUBSCENE, false);
    pdraw->setDrawPriority(1u);
    MtVector3 camera_pos = pdraw->getCameraPos();
    beginBranchCaster(pdraw, shadowMap);
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x25Eu, false);
    if (pct != nullptr) {
        pct->setScalarF(0x0u, mShadowDepthBias);
        pct->setScalarF(0x1000u, mShadowSlopeScaledDepthBias);
        pct->setScalarF(0x2000u, mAlphaThreshold);
    }
    pdraw->endConstantBuffer(0x25Eu);
    pdraw->setFunction(0x4D0B275Fu, mShadowDepthBias > 0.0f ? 0xED98E760u : 0xA9708761u);
    setupCasterDrawContext(pdraw);
    beginDrawCaster(pdraw, shadowMap.shadowMap, shadowMap.depthStencil, shadowMap.view, shadowMap.proj, shadowMap.viewport, shadowMap.clearShadowMap);
    for (u32 c = 0; c < 3; c++) {
        mpRasterizerState[c]->protect();
    }
    pct = pdraw->beginConstantBuffer(0x25Du, false);
    if (pct != nullptr) {
        nDraw::RasterizerState* state[4];
        memset(state, 0, sizeof(state));
        for (u32 i = 0; i < 3; i++) {
            state[i] = mpRasterizerState[i];
        }
        s32* p = reinterpret_cast<s32*>(pct->mBuffer);
        const s32* v = reinterpret_cast<const s32*>(state);
        for (u32 j = 0; j < 2u; j++) {
            p[0] = v[0];
            p[1] = v[1];
            p[2] = v[2];
            p[3] = v[3];
            p += 4;
            v += 4;
        }
    }
    pdraw->endConstantBuffer(0x25Du);
    setShadowCasterFrustum(pdraw, shadowMap.frustumVertices);
    if (shadowMap.drawMode != uShadow::ShadowMap::DrawModeStaticOnly) {
        pdraw->setLODBase(camera_pos);
    }
    uintptr id = pdraw->getCacheId();
    pdraw->setCacheId(id ^ (mCacheID + mCacheIDOffset));
    sUnit::mpInstance->draw(pdraw);
    pdraw->setCacheId(id);
    if (mShadowType != SHADOW_TYPE_POINT && mShadowMapType == SHADOW_VARIANCE_MAP && shadowMap.drawMode != uShadow::ShadowMap::DrawModeStaticOnly) {
        drawBlur(pdraw, shadowMap.shadowMap, shadowMap.viewport);
        makeMipMap(pdraw, shadowMap.shadowMap, mpTempMap);
    }
    pdraw->endBranch();
}

void uShadow::beginDrawCaster(cDraw* pdraw, nDraw::Texture* pdepth, nDraw::Texture* pDepthStencil, const MtMatrix& vm, const MtMatrix& pm, const MtRect& vp, bool clear) {
    pdraw->setDrawPass(nDraw::PASS_BEGIN, false);
    pdraw->setDrawPriority(1u);
    pdraw->setupScene(vm, pm, vp, 100.0f);
    pdraw->setScissorRect(pdraw->getViewport());
    pdraw->setRenderTarget(pdepth->mpRTView[0u], pDepthStencil->mpDSView[0u], 0u, 0u);
    if (clear) {
        pdraw->clear(0x3Fu, MtColorF::One, 1.0f, 0u);
    }
}

void uShadow::setupCasterDrawContext(cDraw* pdraw) {
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x259u, false);
    if (pct != nullptr) {
        pct->setVectorF(0x800u, MtFloat3(0.0f, 0.0f, 0.0f));
        pct->setScalarF(0x3000u, 0.0f);
        pct->setVectorF(0x5800u, MtFloat3(0.0f, 0.0f, 0.0f));
        pct->setScalarF(0x8000u, 0.0f);
        pct->setScalarF(0x9000u, 0.0f);
    }
    pdraw->setFunction(0x763u, 0xE57D2766u);
}

void uShadow::beginBranchCaster(cDraw* pdraw, uShadow::ShadowMap& shadowMap) {
    if (mShadowGroup == 0) {
        pdraw->beginBranch(nDraw::MODE_SHADOW0_CAST, "ShadowCast");
    } else {
        pdraw->beginBranch(nDraw::MODE_SHADOW1_CAST, "ShadowCast");
    }
}

u32 uShadow::getShadowType() const {
    return mShadowType;
}

void uShadow::drawBlur(cDraw* pdraw, nDraw::Texture* pdepth, const MtRect& rect) {
    setupBlurConstant(pdraw, mMapSize, MtVector4::Zero, MtVector4::One);
    pdraw->setDrawPass(nDraw::PASS_FILTER, false);
    pdraw->setDrawPriority(1u);
    pdraw->setTechnique(0x94385B33u, 0, 0u);
    pdraw->setFunction(0x80Au, 0x881E880Du);
    pdraw->setTexture(0x0AF34338u, pdepth);
    pdraw->setRenderTarget(mpTempMap->mpRTView[0u], nullptr, 0u, 0u);
    pdraw->setDepthStencilState(0x1B8u, 0);
    pdraw->setRasterizerState(0x1C1u);
    pdraw->setBlendState(0x185u, MtColor::White);
    uFilter::drawImage(pdraw, MtRect(0, 0, mMapSize, mMapSize), rect, MtSize(pdepth->getWidth(), pdepth->getHeight()), MtColor::White, 0.0f, 0.0f, 1.0f, 1.0f);
    pdraw->setFunction(0x80Au, 0x7BC8B80Eu);
    pdraw->setTexture(0x0AF34338u, mpTempMap);
    pdraw->setRenderTarget(pdepth->mpRTView[0u], nullptr, 0u, 0u);
    uFilter::drawImage(pdraw, rect, MtRect(0, 0, mMapSize, mMapSize), MtSize(mMapSize, mMapSize), MtColor::White, 0.0f, 0.0f, 1.0f, 1.0f);
}

void uShadow::setupBlurConstant(cDraw* pdraw, u32 size, const MtVector4& uv_min, const MtVector4& uv_max) {
    f32 offsets[11];
    u32 num = 0;
    if (mVSMBlurType <= VSM_BLUR_GAUS_11x11) {
        f32 off = 0.0f;
        f32 add = 0.0f;
        switch (mVSMBlurType) {
        case VSM_BLUR_GAUS_5x5:
            num = 5;
            off = -2.0f / size;
            add = 1.0f / size;
            break;
        case VSM_BLUR_GAUS_7x7:
            num = 7;
            off = -3.0f / size;
            add = 1.0f / size;
            break;
        case VSM_BLUR_GAUS_9x9:
            num = 9;
            off = -4.0f / size;
            add = 1.0f / size;
            break;
        case VSM_BLUR_GAUS_11x11:
            num = 11;
            off = -5.0f / size;
            add = 1.0f / size;
            break;
        default:
            break;
        }
        for (u32 i = 0; i < num; i++) {
            offsets[i] = off + add * i;
        }
        pdraw->mContext.states[0x2b3] = pdraw->mDefaultStates[0x17a];
    } else {
        switch (mVSMBlurType) {
        case VSM_BLUR_BOX_5x5:
            num = 3;
            offsets[0] = -1.5f / size;
            offsets[1] = 0.0f;
            offsets[2] = 1.5f / size;
            break;
        case VSM_BLUR_BOX_9x9:
            num = 5;
            offsets[0] = -2.5f / size;
            offsets[1] = -1.5f / size;
            offsets[2] = 0.0f;
            offsets[3] = 1.5f / size;
            offsets[4] = 2.5f / size;
            break;
        case VSM_BLUR_BOX_13x13:
            num = 7;
            offsets[0] = -3.5f / size;
            offsets[1] = -2.5f / size;
            offsets[2] = -1.5f / size;
            offsets[3] = 0.0f;
            offsets[4] = 1.5f / size;
            offsets[5] = 2.5f / size;
            offsets[6] = 3.5f / size;
            break;
        default:
            break;
        }
        pdraw->mContext.states[0x2b3] = pdraw->mDefaultStates[0x17b];
    }
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x210u, false);
    if (pct != nullptr) {
        pct->setScalarArrayF(0x4000u, offsets, num);
        pct->setScalarArrayF(0x30000u, mGaussianFilterWeights, num);
        pct->setVectorF(0x400u, &uv_min.x);
        pct->setVectorF(0x2400u, &uv_max.x);
    }
    pdraw->endConstantBuffer(0x210u);
    uFilter::setSampleCount(pdraw, num);
}

__attribute__((weak)) void uShadow::setupReceiver(cDraw* pdraw, bool enableFrustum, bool enableLimitRange) {
    DDON_STUB("uShadow::setupReceiver")
    /* stub */
}

bool uLightSpaceShadow::getCascade() const {
    return mCascadeEnable;
}

bool uStableShadow::getCascade() const {
    return mCascadeEnable;
}

void uShadow::setupLimitRange(cDraw* pdraw, bool enable, SO_HANDLE destHandle) {
    bool limitRangeEnable = false;
    if (mLimitRangeEnable && enable) {
        limitRangeEnable = true;
    }
    if (limitRangeEnable) {
        pdraw->setFunction(destHandle, 0xD21796B8u);
    } else if (destHandle != 0) {
        pdraw->setFunction(destHandle, destHandle);
    }
}

void uShadow::setupReceiverCommonConstant(uShadow::ShadowReceiveParam& param) const {
    if (mShadowMapType == SHADOW_VARIANCE_MAP) {
        param.varianceEpsilon = mVarianceEpsilon;
        param.pmaxPower = mPmaxPower;
    } else if (mpDepthMap != nullptr) {
        f32 w = static_cast<f32>(mpDepthMap->getWidth());
        f32 h = static_cast<f32>(mpDepthMap->getHeight());
        param.mapSize = MtFloat4(w, h, 1.0f / w, 1.0f / h);
    } else {
        param.mapSize = MtFloat4::One;
    }
    param.faceIncreaseAttn = 1.0f / mBorderGradation;
    param.faceDecreaseAttn = 1024.0f;
    if (mLimitRangeEnable) {
        MtOBB obb;
        if (getLimitRangeOBB(&obb)) {
            MtMatrix mat = obb.coord.inverseFast();
            mat.mulScale(MtVector3(1.0f / obb.extent.x, 1.0f / obb.extent.y, 1.0f / obb.extent.z));
            param.rangeMat = mat;
        }
    }
}

__attribute__((weak)) void uShadow::setShadowReceiveState(cDraw* pdraw, u32 slot) {
    DDON_STUB("uShadow::setShadowReceiveState")
    /* stub */
}

void uShadow::setNullShadowReceiveState(cDraw* pdraw, u32 slot) {
    if (slot >= 4) {
        return;
    }
    pdraw->setFunction(shadowIsOutOfRangeHandles[slot], shadowIsOutOfRangeHandles[slot]);
    pdraw->setFunction(shadowReceiveRTHandles[slot], shadowReceiveRTHandles[slot]);
    pdraw->setFunction(shadowLightFaceHandles[slot], shadowLightFaceHandles[slot]);
    pdraw->setFunction(shadowReceiveAttnHandles[slot], shadowReceiveAttnHandles[slot]);
    pdraw->mContext.states[shadowVarianceHandles[slot] & 0xFFFu] = pdraw->mDefaultStates[shadowVarianceHandles[slot] & 0xFFFu];
    pdraw->setTexture(shadowMapHandles[slot], nullptr);
}

static auto ddon_emit_0x01b64350 __attribute__((used)) = &uShadow::isLimitRangeEnable;

__attribute__((weak)) void uShadow::drawReceiver(cDraw* pdraw) {
    DDON_STUB("uShadow::drawReceiver")
    /* stub */
}

void uShadow::setFrustum(cDraw* pdraw, const MtMatrix& view, const MtMatrix& proj, f32 f) {
    // workaround
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x172u, false);
    if (pct) {
        MtVector3 far_pos(0.0f, 0.0f, -f);
        MtVector4 p_far_pos = far_pos.transform(proj);
        f32 fz = p_far_pos.z / p_far_pos.w;
        MtMatrix mat = view * proj;
        mat = mat.inverse();
        MtVector4 v[8] = {
            MtVector4(1.0f, 1.0f, fz, 1.0f),
            MtVector4(1.0f, 1.0f, 0.0f, 1.0f),
            MtVector4(-1.0f, 1.0f, fz, 1.0f),
            MtVector4(-1.0f, 1.0f, 0.0f, 1.0f),
            MtVector4(1.0f, -1.0f, fz, 1.0f),
            MtVector4(1.0f, -1.0f, 0.0f, 1.0f),
            MtVector4(-1.0f, -1.0f, fz, 1.0f),
            MtVector4(-1.0f, -1.0f, 0.0f, 1.0f),
        };
        MtVector4 dv[8];
        for (s32 k = 0; k < 8; k++) {
            dv[k] = v[k].transform(mat);
            dv[k] *= 1.0f / dv[k].w;
        }
        MtPlane plane[6];
        plane[0] = MtPlane(MtVector3(dv[4]), MtVector3(dv[1]), MtVector3(dv[0]));
        plane[1] = MtPlane(MtVector3(dv[2]), MtVector3(dv[3]), MtVector3(dv[6]));
        plane[2] = MtPlane(MtVector3(dv[0]), MtVector3(dv[1]), MtVector3(dv[2]));
        plane[3] = MtPlane(MtVector3(dv[6]), MtVector3(dv[5]), MtVector3(dv[4]));
        plane[4] = MtPlane(MtVector3(dv[0]), MtVector3(dv[2]), MtVector3(dv[4]));
        plane[5] = MtPlane(MtVector3(dv[5]), MtVector3(dv[3]), MtVector3(dv[1]));
        pct->setVectorArrayF(0xC00u, reinterpret_cast<const f32*>(plane), 6);
    }
    pdraw->endConstantBuffer(0x172u);
}

void uShadow::setShadowDepthBias(f32 b) {
    mShadowDepthBias = b;
}

void uShadow::setShadowViewDistance(f32 distance) {
    mShadowViewDistanceOriginal = distance;
    distance *= sShadow::getInstance()->getShadowViewDistanceMulValue();
    distance = (distance < 1000000.0f) ? distance : 1000000.0f;
    distance = (distance > 10.0f) ? distance : 10.0f;
    mShadowViewDistance = distance;
}

void uShadow::makeMipMapSubLevel(cDraw* pdraw, nDraw::Texture* ptexture, nDraw::Texture* ptemp, SO_HANDLE func, u32 flag) {
    struct VERTEX {
        MtFloat2 pos;
        MtFloat2 uv0;
    };
    pdraw->setTechnique(0xA583BB13u, 0, 0u);
    pdraw->setInputLayout(0xABEE5001u, 0u);
    pdraw->setPrimitiveTopology(nDraw::PT_TRIANGLESTRIP);
    for (u32 i = 1; i < ptexture->getLevelCount(); i++) {
        s32 w = ptexture->getWidth() >> i;
        s32 h = ptexture->getHeight() >> i;
        if (w == 0) {
            w = 1;
        }
        if (h == 0) {
            h = 1;
        }
        MtRect rc(0, 0, w, h);
        if (ptemp != nullptr) {
            pdraw->setRenderTarget(ptemp->mpRTView[0u], nullptr, 0u, 0u);
        } else {
            pdraw->setRenderTarget(ptexture->mpRTView[i], nullptr, 0u, 0u);
        }
        pdraw->setViewport(rc);
        nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x176u, false);
        if (pct != nullptr) {
            pct->setScalarF(0x0u, static_cast<f32>(i - 1u));
        }
        pdraw->endConstantBuffer(0x176u);
        const f32 pixelofsx = 0.0f;
        const f32 pixelofsy = 0.0f;
        pdraw->setFunction(0x9518440Eu, func);
        pdraw->setTexture(0x0AF34338u, ptexture);
        pdraw->beginDraw();
        VERTEX* vertices = static_cast<VERTEX*>(pdraw->drawUP(4u, sizeof(VERTEX)));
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
}

static auto ddon_emit_0x01b64360 __attribute__((used)) = &uShadow::setLimitRangeEnable;

bool uShadow::isMappedTo(uLight* light) const {
    return mMappedToLight && ((light != nullptr) && ((mpTargetLight != nullptr) && (light == mpTargetLight)));
}

void uShadow::setTargetLight(uLight* plight) {
    mpTargetLight = plight;
}

void uShadow::setTargetLightEnable(bool e) {
    mTargetLightEnable = e;
}

void uShadow::setupManaged(u32 viewNum) {
    if (mManagedType != MANAGED_TYPE_DISABLE && sShadow::getInstance()->mManagementEnable) {
        if (mManagedType == MANAGED_TYPE_ALLOCATION_CULLING) {
            if (mpDepthMap != nullptr) {
                mpDepthMap->release();
                mpDepthMap = nullptr;
            }
            if (mpTempMap != nullptr) {
                mpTempMap->release();
                mpTempMap = nullptr;
            }
            if (mpDepthStencil != nullptr) {
                mpDepthStencil->release();
                mpDepthStencil = nullptr;
            }
            if (mpDepthMapCache != nullptr) {
                mpDepthMapCache->release();
                mpDepthMapCache = nullptr;
            }
            if (mpDepthStencilCache != nullptr) {
                mpDepthStencilCache->release();
                mpDepthStencilCache = nullptr;
            }
            sShadow::Parameter param;
            if (sShadow::getInstance()->requestResource(viewNum, this, param)) {
                setMapSize(param.getShadowMapSize());
                setShadowMapType(param.getShadowMapType());
                mpDepthMap = param.getDepthMap();
                mpTempMap = param.getTempMap();
                mpDepthStencil = param.getDepthStencilMap();
                mShadowAttn = param.getAttenuation();
                mDrawEnable = param.isExecution();
                mpDepthMapCache = param.getDepthMapCache();
                mpDepthStencilCache = param.getDepthStencilMapCache();
                if (mpDepthMap != nullptr) {
                    mpDepthMap->addRef();
                }
                if (mpTempMap != nullptr) {
                    mpTempMap->addRef();
                }
                if (mpDepthStencil != nullptr) {
                    mpDepthStencil->addRef();
                }
                if (mpDepthMapCache != nullptr) {
                    mpDepthMapCache->addRef();
                }
                if (mpDepthStencilCache != nullptr) {
                    mpDepthStencilCache->addRef();
                }
                if (!sShadow::getInstance()->mShadowMapCacheEnable) {
                    if (mShadowMapCacheEnable) {
                        mDrawEnable = false;
                    }
                } else if (mShadowMapCacheEnable) {
                    if (mpDepthMapCache == nullptr && mpDepthStencilCache == nullptr) {
                        mDrawEnable = false;
                    }
                }
            } else {
                mpDepthMap = mpTempMap = nullptr;
                mpDepthStencil = mpDepthMapCache = mpDepthStencilCache = nullptr;
                mShadowAttn = 0.0f;
                mDrawEnable = false;
            }
        } else if (mManagedType == MANAGED_TYPE_CULLING) {
            mDrawEnable = sShadow::getInstance()->queryExecution(viewNum, this, mShadowAttn);
        }
    }
    if (viewNum == 0) {
        mDrawCache = false;
    }
    mDrawCache = mDrawCache || mDrawEnable;
    if (mShadowMapCacheEnable && viewNum == 0 && isDraw() && sShadow::getInstance()->mContinuousShadowMapCacheValidation && mCacheCounter == 1 && mValidShadowMapCache) {
        u32 hash = sShadow::getInstance()->getShadowMapCacheSceneHash(0, mShadowGroup);
        if (hash != mShadowMapCacheSceneHash) {
            u32 delayFrame = MtRandom::instance.nrand() >> 16;
            u32 toleranceFrame = sShadow::getInstance()->mToleranceFrameLengthUpdateShadowMapCache + 1;
            delayFrame %= toleranceFrame;
            invalidateShadowMapCache(delayFrame);
            if (mCacheCounter == 0 && mDrawEnable) {
                mCacheCounter = 1;
            }
        }
    }
}

void uShadow::invalidateShadowMapCache(u32 delayFrame) {
    if (mCacheCounter <= 1) {
        mCacheCounter = delayFrame == 0 ? 0 : delayFrame + 1;
        mValidShadowMapCache = delayFrame != 0 && mValidShadowMapCache;
    } else {
        mCacheCounter = delayFrame == 0 ? 0 : mCacheCounter;
        mValidShadowMapCache = delayFrame != 0 && mValidShadowMapCache;
    }
}

void uShadow::reflectSystemValueUpdateMapSize() {
    const f32 t1 = static_cast<f32>(mMapSizeOriginal);
    u32 size = static_cast<u32>(t1 * sShadow::mpInstance->getShadowSizeMulValue());
    size = size < 0x800u ? size : 0x800u;
    const u32 t2 = (size + 0x1fu) & ~0x1fu;
    size = size > 0x10u ? t2 : 0x20u;
    
    if (mMapSize == size) {
        return;
    }
    mMapSize = size;
    
    if (mpDepthMap != nullptr) {
        mpDepthMap->release();
        mpDepthMap = nullptr;
    }
    if (mpTempMap != nullptr) {
        mpTempMap->release();
        mpTempMap = nullptr;
    }
    if (mpDepthTempMap != nullptr) {
        mpDepthTempMap->release();
        mpDepthTempMap = nullptr;
    }
    if (mpDepthStencil != nullptr) {
        mpDepthStencil->release();
        mpDepthStencil = nullptr;
    }
    if (mpDepthMapCache != nullptr) {
        mpDepthMapCache->release();
        mpDepthMapCache = nullptr;
    }
    if (mpDepthStencilCache != nullptr) {
        mpDepthStencilCache->release();
        mpDepthStencilCache = nullptr;
    }
    releaseShadowMapSub();
    createShadowMap();
    setBlurParam();
}

void uShadow::reflectSystemValueUpdateShadowViewDistance() {
    f32 t0 = mShadowViewDistanceOriginal * sShadow::getInstance()->getShadowViewDistanceMulValue();
    t0 = (t0 < 1000000.0f) ? t0 : 1000000.0f;
    const f32 distance = (t0 > 10.0f) ? t0 : 10.0f;
    mShadowViewDistance = distance;
}

void uShadow::checkValidShadowMapCache() {
    if (!mShadowMapCacheEnable) {
        return;
    } else {
        u32 v0_0 = mShadowGroup;
        if ((v0_0 != mStateCache.mShadowGroup) || ((mStateCache.mShadowDepthBias != mShadowDepthBias) || ((mStateCache.mShadowSlopeScaledDepthBias != mShadowSlopeScaledDepthBias) || ((mStateCache.mShadowViewDistance != mShadowViewDistance) || ((mStateCache.mNearClipDistance != mNearClipDistance) || ((mStateCache.mAlphaThreshold != mAlphaThreshold) || (mStateCache.mBorderGradation != mBorderGradation))))))) {
            f32 v0_1 = mShadowDepthBias;
            mStateCache.mShadowGroup = v0_0;
            mStateCache.mShadowDepthBias = v0_1;
            mStateCache.mShadowSlopeScaledDepthBias = mShadowSlopeScaledDepthBias;
            mStateCache.mShadowViewDistance = mShadowViewDistance;
            mStateCache.mNearClipDistance = mNearClipDistance;
            mStateCache.mAlphaThreshold = mAlphaThreshold;
            mStateCache.mBorderGradation = mBorderGradation;
            mCacheCounter = 0;
            mValidShadowMapCache = false;
        }
    }
    if (checkValidShadowMapCacheSub()) {
        if (mValidShadowMapCache) {
            if (mCacheCounter > 1u) {
                mCacheCounter = mCacheCounter - 1u;
                if (mCacheCounter != 1) {
                    return;
                } else {
                    mCacheCounter = 0;
                }
            } else {
                return;
            }
        } else {
            goto region_f6fd43;
        }
    } else {
        mCacheCounter = 0;
    }
    mValidShadowMapCache = false;
    region_f6fd43:;
    if (mManagedType != 0) {
        if (((mBeFlag & 7u) == 2) && ((mUnitAttr & 18u) == 18)) {
            if (!mDrawCache) {
                return;
            }
        } else {
            return;
        }
    } else {
        if (((mBeFlag & 7u) == 2) && ((mUnitAttr & 18u) == 18)) {
            if (!mDrawEnable) {
                return;
            }
        } else {
            return;
        }
    }
    if (mCacheCounter != 0) {
        mValidShadowMapCache = true;
        mCacheCounter = 1;
        mShadowMapCacheSceneHash = (sShadow::mpInstance)->sShadow::getShadowMapCacheSceneHash(0u, mShadowGroup);
    } else {
        mCacheCounter = 1;
    }
}

MtObject* uShadow::cHardwareDispCtrlShadow::MyDTI::newInstance() const {
    return new (16u) uShadow::cHardwareDispCtrlShadow;
}

void* uShadow::cHardwareDispCtrlShadow::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uShadow::cHardwareDispCtrlShadow::DTI)->memAlloc(sz, align, uShadow::cHardwareDispCtrlShadow::DTI.mID);
}

bool uShadow::cHardwareDispCtrlShadow::isDispOperateHard() {
    uShadow* pOwner = static_cast<uShadow*>(mpOwner);
    if (!pOwner->isEnable()) {
        return false;
    }
    uLight* pTargetLight = pOwner->mpTargetLight;
    if (pTargetLight != nullptr) {
        cUnit::cHardwareDispCtrl* pTargetLightHDC = pTargetLight->getHardwareDispCtrl();
        if (pTargetLightHDC != nullptr) {
            if (!pTargetLight->isDraw() || !pTargetLightHDC->isDispOperateHard()) {
                return false;
            }
        }
    }
    return (mFlag & (1u << mHard)) == 0;
}

void uShadow::cHardwareDispCtrlShadow::update() {
    bool t0 = (sScene::mpInstance)->mLightRestrictPS4;
    bool t1 = (sScene::mpInstance)->mLightRestrictPC;
    if ((sScene::mpInstance)->mLightRestrictPS3) {
        mHard = 0;
    }
    if (t0) {
        mHard = 1;
    }
    if (t1) {
        mHard = 2;
    }
    this->cUnit::cHardwareDispCtrl::update();
}

MtObject* uLightSpaceShadow::MyDTI::newInstance() const {
    return new (16u) uLightSpaceShadow;
}

uLightSpaceShadow::uLightSpaceShadow() {
    mShadowType = SHADOW_TYPE_LSM;
    mLightDir = MtVector3::AxisY;
    mCascadeEnable = true;
    mSmoothCascade = false;
    mThreshold0 = 0.083333336f;
    mThreshold1 = 0.25f;
    mLSMMaxReduction = 0.0f;
    mLSMReductionCurve = MtEaseCurve::Linear;
    mAdjustNearPlane = false;
    mNearPlaneDistance = 16.0f;
}

uLightSpaceShadow::~uLightSpaceShadow() {
}

void uLightSpaceShadow::createProperty(MtPropertyList& s) {
    createCommonProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mLightDir", &mLightDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetLightEnable", &mTargetLightEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTargetLight", reinterpret_cast<MtObject* *>(&mpTargetLight), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mCascadeEnable", reinterpret_cast<MT_MFUNC>(&::uLightSpaceShadow::getCascade), reinterpret_cast<MT_MFUNC>(&::uLightSpaceShadow::setCascade), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mSmoothCascade", &mSmoothCascade, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mThreshold0", &mThreshold0, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mThreshold1", &mThreshold1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLSMMaxReduction", &mLSMMaxReduction, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLSMReductionCurve", &mLSMReductionCurve, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAdjustNearPlane", &mAdjustNearPlane, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNearPlaneDistance", &mNearPlaneDistance, 0u, 0u);
}

void uLightSpaceShadow::setCascade(bool v) {
    if (mCascadeEnable != v) {
        mCascadeEnable = v;
        if (mpDepthMap != nullptr) {
            mpDepthMap->release();
            mpDepthMap = nullptr;
        }
        if (mpTempMap != nullptr) {
            mpTempMap->release();
            mpTempMap = nullptr;
        }
        if (mpDepthTempMap != nullptr) {
            mpDepthTempMap->release();
            mpDepthTempMap = nullptr;
        }
        if (mpDepthStencil != nullptr) {
            mpDepthStencil->release();
            mpDepthStencil = nullptr;
        }
        if (mpDepthMapCache != nullptr) {
            mpDepthMapCache->release();
            mpDepthMapCache = nullptr;
        }
        if (mpDepthStencilCache != nullptr) {
            mpDepthStencilCache->release();
            mpDepthStencilCache = nullptr;
        }
        releaseShadowMapSub();
        createShadowMap();
    }
}

MtUI* uLightSpaceShadow::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uLightSpaceShadow::moveAfter() {
    if (mpTargetLight != nullptr && !mpTargetLight->isEnable()) {
        mpTargetLight = nullptr;
    }
    if (mTargetLightEnable && mpTargetLight != nullptr) {
        if (mpTargetLight->isKindOf(uInfiniteLight::DTI)) {
            uLight* light = mpTargetLight;
            if (light->isKindOf(uInfiniteLight::DTI)) {
                uInfiniteLight* plight = static_cast<uInfiniteLight*>(light);
                if (plight != nullptr) {
                    mLightDir = plight->getDir();
                }
            }
        }
    }
}

__attribute__((weak)) void uLightSpaceShadow::drawSub(cDraw* pdraw) {
    DDON_STUB("uLightSpaceShadow::drawSub")
    /* stub */
}

void uLightSpaceShadow::drawCascadeLSM(cDraw* pdraw, f32 nearp, f32 farp) {
    if (mpDepthMap == nullptr || !mDrawEnable) {
        return;
    }
    
    f32 near_far[3][2] = {
        { 0.0f, mThreshold0 },
        { mThreshold0 * 0.9f, mThreshold1 },
        { mThreshold1 * 0.9f, 1.0f },
    };
    
    f32 dist = farp - nearp;
    
    uShadow::ShadowMap shadowMap;
    shadowMap.shadowMap = mpDepthMap;
    shadowMap.depthStencil = mpDepthStencil;
    shadowMap.clearShadowMap = true;
    shadowMap.frustumVertices = nullptr;
    
    const uintptr id = pdraw->getCacheId();
    for (u32 nplane = 0; nplane < 3; ++nplane) {
        MtMatrix view;
        MtMatrix proj;
        f32 n = nearp + dist * near_far[nplane][0];
        f32 f = nearp + dist * near_far[nplane][1];
        calcMatrices(&view, &proj, pdraw, n, f);
    
        shadowMap.view = view;
        shadowMap.proj = proj;
        shadowMap.viewport = MtRect(0, mMapSize * nplane, mMapSize, mMapSize * (nplane + 1));
        shadowMap.drawMode = uShadow::ShadowMap::DrawModeNormal;
    
        pdraw->setCacheId(id ^ (mCacheID + mCacheIDOffset * 4 + nplane));
        drawCaster(pdraw, shadowMap);
        pdraw->setCacheId(id);
    }
    drawReceiver(pdraw);
}

void uLightSpaceShadow::setupCasterDrawContext(cDraw* pdraw) {
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x259u, false);
    if (pct != nullptr) {
        pct->setVectorF(0x5800u, -mLightDir);
        pct->setVectorF(0x800u, MtFloat3(0.0f, 0.0f, 0.0f));
        pct->setScalarF(0x3000u, 0.0f);
        pct->setScalarF(0x8000u, 1.0f);
        pct->setScalarF(0x9000u, 0.0f);
    }
    pdraw->endConstantBuffer(0x259u);
    pdraw->setFunction(0x763u, 0xE57D2766u);
    
    MtMatrix view, proj;
    MtVector3 cam_view = pdraw->getCameraDir();
    MtVector3 cam_pos = pdraw->getCameraPos();
    f32 length = pdraw->getCameraTargetDist();
    MtVector3 at = cam_pos + cam_view * length;
    MtVector3 eye = at + mLightDir * mBackforwardViewDistance;
    MtVector3 up;
    if (fabsf(mLightDir.y) > 0.9999f) {
        up = MtVector3(0.0f, 0.0f, 1.0f);
    } else {
        up = MtVector3(0.0f, 1.0f, 0.0f);
    }
    view.setLookAtRH(eye, at, up);
    proj.identity();
    proj.m[0].x = 1.0f / mShadowViewSize.x;
    proj.m[1].y = 1.0f / mShadowViewSize.y;
    proj.m[2].z = 1.0f / (1.0f - (mBackforwardViewDistance + mShadowViewDistance));
    MtMatrix vp = view * proj;
    pdraw->setOcclusion(false);
    pdraw->setupOcclusion(vp, vp.inverse());
}

void uLightSpaceShadow::setupViewIndependentReceiveState(uShadow::ShadowViewIndependentReceiveState& state) const {
    if (mCascadeEnable) {
        if (mShadowMapType == SHADOW_VARIANCE_MAP) {
            state.FShadowReceive = 0xf34f26e7;
            state.FShadowReceiveRT = 0x5a04e6e8;
            state.FShadowMultiReceiveRT = 0x5a04e6e8;
        } else {
            if (mSmoothCascade) {
                state.FShadowReceive = 0x8ba966e3;
                state.FShadowReceiveRT = 0x453cd6e4;
                state.FShadowMultiReceiveRT = 0xd2df078e;
            } else {
                state.FShadowReceive = 0xe56996e1;
                state.FShadowReceiveRT = 0x0b1e76e2;
                state.FShadowMultiReceiveRT = 0xe2c7078d;
            }
            if (mComparisonEnable) {
                switch (getPCFType()) {
                case PCF_BILINEAR_2x2:
                    state.FShadowFilter = 0x01f8a6c0;
                    break;
                case PCF_BILINEAR_3x3:
                    state.FShadowFilter = 0x73d8e6c3;
                    break;
                case PCF_BILINEAR_4x4:
                    state.FShadowFilter = 0x0df106c6;
                    break;
                default:
                    state.FShadowFilter = 0x510566bd;
                    break;
                }
            } else {
                switch (getPCFType()) {
                case PCF_BILINEAR_2x2:
                    state.FShadowFilter = 0x858ec6bf;
                    break;
                case PCF_BILINEAR_3x3:
                    state.FShadowFilter = 0xd024d6c2;
                    break;
                case PCF_BILINEAR_4x4:
                    state.FShadowFilter = 0x6816b6c5;
                    break;
                default:
                    state.FShadowFilter = 0x510566bd;
                    break;
                }
            }
        }
    } else {
        state.FShadowReceive = 0x61e846df;
        state.FShadowReceiveRT = 0xba1016e0;
        state.FShadowMultiReceiveRT = 0x682e178c;
        if (mShadowMapType == SHADOW_VARIANCE_MAP) {
            state.FShadowFilter = 0x278206c9;
        } else if (mComparisonEnable) {
            switch (getPCFType()) {
            case PCF_BILINEAR_2x2:
                state.FShadowFilter = 0x01f8a6c0;
                break;
            case PCF_BILINEAR_3x3:
                state.FShadowFilter = 0x73d8e6c3;
                break;
            case PCF_BILINEAR_4x4:
                state.FShadowFilter = 0x0df106c6;
                break;
            default:
                state.FShadowFilter = 0x510566bd;
                break;
            }
        } else {
            switch (getPCFType()) {
            case PCF_BILINEAR_2x2:
                state.FShadowFilter = 0x858ec6bf;
                break;
            case PCF_BILINEAR_3x3:
                state.FShadowFilter = 0xd024d6c2;
                break;
            case PCF_BILINEAR_4x4:
                state.FShadowFilter = 0x6816b6c5;
                break;
            default:
                state.FShadowFilter = 0x510566bd;
                break;
            }
        }
    }
    state.FShadowLightFace = 0x765c66d2;
    state.FShadowReceiveAttn = 0x08f6c6b2;
    state.SSShadowVariance = 0x9099a182;
}

__attribute__((weak)) void uLightSpaceShadow::setupViewDependentReceiveState(cDraw* pdraw, uShadow::ShadowReceiveParam& param, bool enableFrustum) {
    DDON_STUB("uLightSpaceShadow::setupViewDependentReceiveState")
    /* stub */
}

__attribute__((weak)) void uLightSpaceShadow::calcMatrices(MtMatrix* view, MtMatrix* proj, cDraw* pdraw, f32 cn, f32 cf) const {
    DDON_STUB("uLightSpaceShadow::calcMatrices")
    /* stub */
}

void uLightSpaceShadow::createShadowMap() {
    if (!mInitialized || mStandBy) {
        return;
    }
    u32 num = mCascadeEnable ? 3u : 1u;
    u32 misc = (mShadowMapType == SHADOW_DEPTH_MAP) ? 0u : 0xC0E000u;
    nDraw::FORMAT_TYPE dfmt = (mShadowMapType == SHADOW_DEPTH_MAP) ? nDraw::FORMAT_R32_FLOAT : nDraw::FORMAT_R16G16_UNORM;
    mpDepthMap = new (16u) nDraw::Texture(mMapSize, mMapSize * num, 1u, 1u, dfmt, nDraw::USAGE_RENDERTARGET, misc, nullptr, 0u, nullptr, nDraw::TEXMEMORY_VRAM);
    mpDepthStencil = new (16u) nDraw::Texture(getDTI().getName(), "DepthStencil", mMapSize, mMapSize * num, 1u, 1u, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 0u, nDraw::TEXMEMORY_VRAM);
    if (mShadowMapType == SHADOW_VARIANCE_MAP) {
        mpTempMap = new (16u) nDraw::Texture(DTI.getName(), "TempTexture", mMapSize, mMapSize, 1u, 1u, nDraw::FORMAT_R16G16_UNORM, nDraw::USAGE_RENDERTARGET, misc, nDraw::TEXMEMORY_VRAM);
    }
}

MtObject* uStableShadow::MyDTI::newInstance() const {
    return new (16u) uStableShadow;
}

uStableShadow::uStableShadow() {
    mShadowType = SHADOW_TYPE_SSM;
    mLightDir = MtVector3::AxisY;
    mCascadeEnable = true;
    mSmoothCascade = false;
    mShadowDistribution = 0.3f;
    mCascadeSplitCustomizeEnable = false;
    mThreshold0 = 0.083333336f;
    mThreshold1 = 0.25f;
    mCascadeMode = CASCADE_3WAY;
}

uStableShadow::~uStableShadow() {
}

void uStableShadow::createProperty(MtPropertyList& s) {
    createCommonProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mLightDir", &mLightDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetLightEnable", &mTargetLightEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTargetLight", reinterpret_cast<MtObject* *>(&mpTargetLight), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mCascadeEnable", reinterpret_cast<MT_MFUNC>(&::uStableShadow::getCascade), reinterpret_cast<MT_MFUNC>(&::uStableShadow::setCascade), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mCascadeMode", reinterpret_cast<MT_MFUNC>(&::uStableShadow::getCascadeMode), reinterpret_cast<MT_MFUNC>(&::uStableShadow::setCascadeMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mSmoothCascade", &mSmoothCascade, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShadowDistribution", &mShadowDistribution, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCascadeSplitCustomizeEnable", &mCascadeSplitCustomizeEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mThreshold0", &mThreshold0, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mThreshold1", &mThreshold1, 0u, 0u);
}

void uStableShadow::setCascade(bool v) {
    if (mCascadeEnable != v) {
        mCascadeEnable = v;
        if (mpDepthMap != nullptr) {
            mpDepthMap->release();
            mpDepthMap = nullptr;
        }
        if (mpTempMap != nullptr) {
            mpTempMap->release();
            mpTempMap = nullptr;
        }
        if (mpDepthTempMap != nullptr) {
            mpDepthTempMap->release();
            mpDepthTempMap = nullptr;
        }
        if (mpDepthStencil != nullptr) {
            mpDepthStencil->release();
            mpDepthStencil = nullptr;
        }
        if (mpDepthMapCache != nullptr) {
            mpDepthMapCache->release();
            mpDepthMapCache = nullptr;
        }
        if (mpDepthStencilCache != nullptr) {
            mpDepthStencilCache->release();
            mpDepthStencilCache = nullptr;
        }
        releaseShadowMapSub();
        createShadowMap();
    }
}

u32 uStableShadow::getCascadeMode() const {
    return mCascadeMode;
}

void uStableShadow::setCascadeMode(u32 v) {
    if (mCascadeMode != v) {
        mCascadeMode = v;
        if (mpDepthMap != nullptr) {
            mpDepthMap->release();
            mpDepthMap = nullptr;
        }
        if (mpTempMap != nullptr) {
            mpTempMap->release();
            mpTempMap = nullptr;
        }
        if (mpDepthTempMap != nullptr) {
            mpDepthTempMap->release();
            mpDepthTempMap = nullptr;
        }
        if (mpDepthStencil != nullptr) {
            mpDepthStencil->release();
            mpDepthStencil = nullptr;
        }
        if (mpDepthMapCache != nullptr) {
            mpDepthMapCache->release();
            mpDepthMapCache = nullptr;
        }
        if (mpDepthStencilCache != nullptr) {
            mpDepthStencilCache->release();
            mpDepthStencilCache = nullptr;
        }
        releaseShadowMapSub();
        createShadowMap();
    }
}

MtUI* uStableShadow::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uStableShadow::moveAfter() {
    if (mpTargetLight != nullptr && !mpTargetLight->isEnable()) {
        mpTargetLight = nullptr;
    }
    if (mTargetLightEnable && mpTargetLight != nullptr) {
        if (mpTargetLight->isKindOf(uInfiniteLight::DTI)) {
            uLight* t0 = mpTargetLight;
            if (t0->isKindOf(uInfiniteLight::DTI)) {
                uInfiniteLight* plight = static_cast<uInfiniteLight*>(t0);
                if (plight != nullptr) {
                    mLightDir = plight->mDir;
                }
            }
        }
    }
}

void uStableShadow::drawSub(cDraw* pdraw) {
    drawStable(pdraw);
}

void uStableShadow::drawStable(cDraw* pdraw) {
    if (!mpDepthMap || !mDrawEnable) {
        return;
    }
    u32 splitNum = mCascadeEnable ? mCascadeMode : 1;
    uShadow::ShadowMap shadowMap;
    shadowMap.shadowMap = mpDepthMap;
    shadowMap.depthStencil = mpDepthStencil;
    shadowMap.clearShadowMap = true;
    shadowMap.drawMode = uShadow::ShadowMap::DrawModeNormal;
    const uintptr id = pdraw->mContext.cacheId;
    MtMatrix view;
    MtMatrix proj;
    MtVector3 frustumVertices[8];
    for (u32 nplane = 0; nplane < splitNum; ++nplane) {
        calcMatrices(view, proj, frustumVertices, pdraw, nplane, splitNum);
        shadowMap.view = view;
        shadowMap.proj = proj;
        shadowMap.viewport = MtRect(0, mMapSize * nplane, mMapSize, mMapSize * (nplane + 1));
        shadowMap.frustumVertices = frustumVertices;
        pdraw->mContext.cacheId = id ^ (mCacheID + (mCacheIDOffset << 2) + nplane);
        drawCaster(pdraw, shadowMap);
        pdraw->mContext.cacheId = id;
    }
    drawReceiver(pdraw);
}

void uStableShadow::setupCasterDrawContext(cDraw* pdraw) {
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x259u, false);
    if (pct != nullptr) {
        pct->setVectorF(0x5800u, -mLightDir);
        pct->setVectorF(0x800u, MtFloat3(0.0f, 0.0f, 0.0f));
        pct->setScalarF(0x3000u, 0.0f);
        pct->setScalarF(0x8000u, 1.0f);
        pct->setScalarF(0x9000u, 0.0f);
    }
    pdraw->endConstantBuffer(0x259u);
    pdraw->setFunction(0x763u, 0xE57D2766u);
}

void uStableShadow::setupViewIndependentReceiveState(uShadow::ShadowViewIndependentReceiveState& state) const {
    if (mShadowMapType == 1) {
        if (mCascadeEnable) {
            state.FShadowReceive = 0x5d0bf6e5;
            state.FShadowReceiveRT = 0x5a01d6e6;
            state.FShadowMultiReceiveRT = 0x5a01d6e6;
        } else {
            state.FShadowReceive = 0xa97eb6d5;
            state.FShadowReceiveRT = 0xada616d6;
            state.FShadowMultiReceiveRT = 0x56a59789;
            state.FShadowFilter = 0x4c59a6c8;
        }
    } else {
        if (mCascadeEnable) {
            if (mSmoothCascade) {
                if (mCascadeMode == CASCADE_2WAY) {
                    state.FShadowReceive = 0xed2046dd;
                    state.FShadowReceiveRT = 0x29e716de;
                } else if (mCascadeMode == CASCADE_3WAY) {
                    state.FShadowReceive = 0x25edb6db;
                    state.FShadowReceiveRT = 0x4539e6dc;
                }
                state.FShadowMultiReceiveRT = 0xd2da378b;
            } else {
                if (mCascadeMode == CASCADE_2WAY) {
                    state.FShadowReceive = 0x1b35c6d9;
                    state.FShadowReceiveRT = 0x5398c6da;
                } else if (mCascadeMode == CASCADE_3WAY) {
                    state.FShadowReceive = 0x4b2d46d7;
                    state.FShadowReceiveRT = 0x0b1b46d8;
                }
                state.FShadowMultiReceiveRT = 0xe2c2378a;
            }
        } else {
            state.FShadowReceive = 0xa97eb6d5;
            state.FShadowReceiveRT = 0xada616d6;
            state.FShadowMultiReceiveRT = 0x56a59789;
        }
        bool comparison = mComparisonEnable;
        u32 pcf = mShadowMapType == 0 ? mPCFType : 0;
        if (comparison) {
            switch (pcf) {
            case 0: state.FShadowFilter = 0x01f8a6c0; break;
            case 1: state.FShadowFilter = 0x73d8e6c3; break;
            case 2: state.FShadowFilter = 0x0df106c6; break;
            default: state.FShadowFilter = 0x510566bd; break;
            }
        } else {
            switch (pcf) {
            case 0: state.FShadowFilter = 0x858ec6bf; break;
            case 1: state.FShadowFilter = 0xd024d6c2; break;
            case 2: state.FShadowFilter = 0x6816b6c5; break;
            default: state.FShadowFilter = 0x510566bd; break;
            }
        }
    }
    state.FShadowLightFace = 0x765c66d2;
    state.FShadowReceiveAttn = 0x08f6c6b2;
    state.SSShadowVariance = 0x93bbf17b;
}

__attribute__((weak)) void uStableShadow::setupViewDependentReceiveState(cDraw* pdraw, uShadow::ShadowReceiveParam& param, bool enableFrustum) {
    DDON_STUB("uStableShadow::setupViewDependentReceiveState")
    /* stub */
}

__attribute__((weak)) f32 uStableShadow::calcMatrices(MtMatrix& view, MtMatrix& proj, MtVector3* frustumVertices, cDraw* pdraw, u32 splitIndex, u32 splitIndexMax) const {
    DDON_STUB("uStableShadow::calcMatrices")
    return {};
}

__attribute__((weak)) void uStableShadow::setShadowCasterFrustum(cDraw* pdraw, const MtVector3* frustumVertices) const {
    DDON_STUB("uStableShadow::setShadowCasterFrustum")
    /* stub */
}

void uStableShadow::makeMipMap(cDraw* pdraw, nDraw::Texture* pdepth, nDraw::Texture* ptemp) {
    if (!mCascadeEnable) {
        makeMipMapSubLevel(pdraw, pdepth, static_cast<nDraw::Texture*>(nullptr), 0x753AD813u, u32());
    }
}

void uStableShadow::createShadowMap() {
    if (!mInitialized || mStandBy) {
        return;
    }
    u32 num = mCascadeEnable ? mCascadeMode : 1u;
    u32 ml = 1;
    if (!mCascadeEnable && mShadowMapType == SHADOW_VARIANCE_MAP) {
        u32 size = mMapSize;
        while (size > 8) {
            ml++;
            size >>= 1;
        }
    }
    u32 misc = (mShadowMapType == SHADOW_DEPTH_MAP) ? 0u : 0xC0E000u;
    nDraw::FORMAT_TYPE dfmt = (mShadowMapType == SHADOW_DEPTH_MAP) ? nDraw::FORMAT_R32_FLOAT : nDraw::FORMAT_R16G16_UNORM;
    mpDepthMap = new (16u) nDraw::Texture(mMapSize, mMapSize * num, ml, 1u, dfmt, nDraw::USAGE_RENDERTARGET, misc, nullptr, 0u, nullptr, nDraw::TEXMEMORY_VRAM);
    mpDepthStencil = new (16u) nDraw::Texture(getDTI().getName(), "DepthStencil", mMapSize, mMapSize * num, 1u, 1u, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 0u, nDraw::TEXMEMORY_VRAM);
    if (mShadowMapType == SHADOW_VARIANCE_MAP) {
        mpTempMap = new (16u) nDraw::Texture(DTI.getName(), "TempTexture", mMapSize, mMapSize, 1u, 1u, nDraw::FORMAT_R16G16_UNORM, nDraw::USAGE_RENDERTARGET, misc, nDraw::TEXMEMORY_VRAM);
    }
}

MtObject* uUniformShadow::MyDTI::newInstance() const {
    return new (16u) uUniformShadow;
}

uUniformShadow::~uUniformShadow() {
}

void uUniformShadow::createProperty(MtPropertyList& s) {
    createCommonProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mLightDir", &mLightDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetLightEnable", &mTargetLightEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTargetLight", reinterpret_cast<MtObject* *>(&mpTargetLight), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShadowViewSize", &mShadowViewSize, 0u, 0u);
}

MtUI* uUniformShadow::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uUniformShadow::moveAfter() {
    if (mpTargetLight != nullptr && !mpTargetLight->isEnable()) {
        mpTargetLight = nullptr;
    }
    if (mTargetLightEnable && mpTargetLight != nullptr) {
        if (mpTargetLight->isKindOf(uInfiniteLight::DTI)) {
            uLight* light = mpTargetLight;
            if (light->isKindOf(uInfiniteLight::DTI)) {
                uInfiniteLight* plight = static_cast<uInfiniteLight*>(light);
                if (plight != nullptr) {
                    mLightDir = plight->getDir();
                }
            }
        }
    }
}

void uUniformShadow::drawSub(cDraw* pdraw) {
    drawUniform(pdraw);
}

void uUniformShadow::drawUniform(cDraw* pdraw) {
    if (mpDepthMap && mDrawEnable) {
        MtMatrix view;
        MtMatrix proj;
        MtVector3 cam_view = pdraw->getCameraDir();
        MtVector3 cam_pos = pdraw->getCameraPos();
        f32 length = pdraw->getCameraTargetDist();
        MtVector3 at = cam_pos + cam_view * length;
        MtVector3 up = fabsf(mLightDir.y) > 0.9999f ? MtVector3(0.0f, 0.0f, 1.0f) : MtVector3(0.0f, 1.0f, 0.0f);
        MtVector3 x = mLightDir.outerProduct(up).normalize();
        MtVector3 y = x.outerProduct(mLightDir).normalize();
        f32 dx = mShadowViewSize.x / mMapSize;
        f32 dy = mShadowViewSize.y / mMapSize;
        f32 div = (dy < dx ? dy : dx) * 2.0f;
        f32 zv = at.innerProduct(mLightDir);
        f32 yv = floorf(at.innerProduct(y) / div) * div;
        f32 xv = floorf(at.innerProduct(x) / div) * div;
        at = mLightDir * zv + y * yv + x * xv;
        MtVector3 eye = mLightDir * mBackforwardViewDistance + at;
        view.setLookAtRH(eye, at, y);
        proj = MtMatrix::Identity;
        proj.m[0].x = 1.0f / mShadowViewSize.x;
        proj.m[1].y = 1.0f / mShadowViewSize.y;
        proj.m[2].z = 1.0f / (1.0f - (mBackforwardViewDistance + mShadowViewDistance));
        proj.m[3].z = proj.m[2].z;
        uShadow::ShadowMap shadowMap;
        shadowMap.shadowMap = mpDepthMap;
        shadowMap.depthStencil = mpDepthStencil;
        shadowMap.view = view;
        shadowMap.proj = proj;
        shadowMap.viewport = MtRect(0, 0, mMapSize, mMapSize);
        shadowMap.clearShadowMap = true;
        shadowMap.frustumVertices = nullptr;
        shadowMap.drawMode = uShadow::ShadowMap::DrawModeNormal;
        drawCaster(pdraw, shadowMap);
        drawReceiver(pdraw);
    }
}

void uUniformShadow::setupCasterDrawContext(cDraw* pdraw) {
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x259u, false);
    if (pct != nullptr) {
        pct->setVectorF(0x5800u, -mLightDir);
        pct->setVectorF(0x800u, MtFloat3(0.0f, 0.0f, 0.0f));
        pct->setScalarF(0x3000u, 0.0f);
        pct->setScalarF(0x8000u, 1.0f);
        pct->setScalarF(0x9000u, 0.0f);
    }
    pdraw->endConstantBuffer(0x259u);
    pdraw->setFunction(0x763u, 0xE57D2766u);
    pdraw->setFunction(0x4D0B275Fu, (mShadowMapType == SHADOW_DEPTH_MAP) ? 0xED98E760u : 0xA9708761u);
}

void uUniformShadow::setupViewIndependentReceiveState(uShadow::ShadowViewIndependentReceiveState& state) const {
    state.FShadowReceive = 0xA97EB6D5;
    state.FShadowReceiveRT = 0xADA616D6;
    state.FShadowMultiReceiveRT = 0x56A59789;
    u32 v0_0 = mShadowMapType;
    if (v0_0 == 1) {
        state.FShadowFilter = 0x4C59A6C8;
        state.FShadowLightFace = 0x765C66D2;
        state.FShadowReceiveAttn = 0x8187A6B0;
        state.SSShadowVariance = 0x93BBF17B;
        return;
    }
    bool v1_1 = mComparisonEnable;
    u32 v1_0;
    if (v0_0 != 0) {
        v1_0 = 0;
    } else {
        v1_0 = mPCFType;
    }
    v1_1 = v1_1;
    if (v1_1) {
        if (v1_0 == 2) {
            state.FShadowFilter = 0xDF106C6;
            state.FShadowLightFace = 0x765C66D2;
            state.FShadowReceiveAttn = 0x8187A6B0;
            state.SSShadowVariance = 0x93BBF17B;
            return;
        } else {
            if (v1_0 == 1) {
                state.FShadowFilter = 0x73D8E6C3;
                state.FShadowLightFace = 0x765C66D2;
                state.FShadowReceiveAttn = 0x8187A6B0;
                state.SSShadowVariance = 0x93BBF17B;
                return;
            }
            if (v1_0 == 0) {
                state.FShadowFilter = 0x1F8A6C0;
                state.FShadowLightFace = 0x765C66D2;
                state.FShadowReceiveAttn = 0x8187A6B0;
                state.SSShadowVariance = 0x93BBF17B;
                return;
            }
        }
    } else {
        if (v1_0 == 2) {
            state.FShadowFilter = 0x6816B6C5;
            state.FShadowLightFace = 0x765C66D2;
            state.FShadowReceiveAttn = 0x8187A6B0;
            state.SSShadowVariance = 0x93BBF17B;
            return;
        } else {
            if (v1_0 == 1) {
                state.FShadowFilter = 0xD024D6C2;
                state.FShadowLightFace = 0x765C66D2;
                state.FShadowReceiveAttn = 0x8187A6B0;
                state.SSShadowVariance = 0x93BBF17B;
                return;
            }
            if (v1_0 == 0) {
                state.FShadowFilter = 0x858EC6BF;
                state.FShadowLightFace = 0x765C66D2;
                state.FShadowReceiveAttn = 0x8187A6B0;
                state.SSShadowVariance = 0x93BBF17B;
                return;
            }
        }
    }
    state.FShadowFilter = 0x510566BD;
    state.FShadowLightFace = 0x765C66D2;
    state.FShadowReceiveAttn = 0x8187A6B0;
    state.SSShadowVariance = 0x93BBF17B;
}

__attribute__((weak)) void uUniformShadow::setupViewDependentReceiveState(cDraw* pdraw, uShadow::ShadowReceiveParam& param, bool enableFrustum) {
    DDON_STUB("uUniformShadow::setupViewDependentReceiveState")
    /* stub */
}

void uUniformShadow::makeMipMap(cDraw* pdraw, nDraw::Texture* pdepth, nDraw::Texture* ptemp) {
    makeMipMapSubLevel(pdraw, pdepth, static_cast<nDraw::Texture*>(nullptr), 0x753AD813u, u32());
}

void uUniformShadow::createShadowMap() {
    if (!mInitialized || mStandBy) {
        return;
    }
    u32 ml = 1;
    if (mShadowMapType == SHADOW_VARIANCE_MAP) {
        u32 size = mMapSize;
        while (size > 8) {
            ml++;
            size >>= 1;
        }
    }
    u32 misc = (mShadowMapType == SHADOW_DEPTH_MAP) ? 0u : 0xC0E000u;
    nDraw::FORMAT_TYPE dfmt = (mShadowMapType == SHADOW_DEPTH_MAP) ? nDraw::FORMAT_R32_FLOAT : nDraw::FORMAT_R16G16_UNORM;
    mpDepthMap = new (16u) nDraw::Texture(mMapSize, mMapSize, ml, 1u, dfmt, nDraw::USAGE_RENDERTARGET, misc, nullptr, 0u, nullptr, nDraw::TEXMEMORY_VRAM);
    mpDepthStencil = new (16u) nDraw::Texture(getDTI().getName(), "DepthStencil", mMapSize, mMapSize, 1u, 1u, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 0u, nDraw::TEXMEMORY_VRAM);
    if (mShadowMapType == SHADOW_VARIANCE_MAP) {
        mpTempMap = new (16u) nDraw::Texture(DTI.getName(), "TempTexture", mMapSize, mMapSize, 1u, 1u, nDraw::FORMAT_R16G16_UNORM, nDraw::USAGE_RENDERTARGET, misc, nDraw::TEXMEMORY_VRAM);
    }
}

MtObject* uSpotShadow::MyDTI::newInstance() const {
    return new (16u) uSpotShadow;
}

uSpotShadow::uSpotShadow() {
    mShadowType = 3;
    mLightPos = MtVector3(0.0f, 0.0f, 0.0f);
    mLightDir = MtVector3(0.0f, 0.0f, 1.0f);
    mLightCone = 45.0f;
    mLightSpread = 15.0f;
    mRangeOBB = MtOBB(MtVector3(200.0f, 200.0f, 200.0f), MtMatrix::Identity);
    mStateCache.mLightPos = mLightPos;
    mStateCache.mLightDir = mLightDir;
    mStateCache.mLightCone = mLightCone;
    mStateCache.mLightSpread = mLightSpread;
    mStateCache.mRangeOBB = mRangeOBB;
    mSharedTexture.mRenderTarget = nullptr;
    mSharedTexture.mDepthStencil = nullptr;
    if (sShadow::getInstance() != nullptr) {
        sShadow::getInstance()->attach(this);
    }
}

uSpotShadow::~uSpotShadow() {
    if (mSharedTexture.mRenderTarget != nullptr) {
        mSharedTexture.mRenderTarget->release();
        mSharedTexture.mRenderTarget = nullptr;
    }
    if (mSharedTexture.mDepthStencil != nullptr) {
        mSharedTexture.mDepthStencil->release();
        mSharedTexture.mDepthStencil = nullptr;
    }
    if ((sShadow::mpInstance) == nullptr) {
        return;
    }
    (sShadow::mpInstance)->sShadow::detach(static_cast<uShadow*>(this));
}

void uSpotShadow::createProperty(MtPropertyList& s) {
    createCommonProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mLightPos", &mLightPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLightDir", &mLightDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLightCone", &mLightCone, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLightSpread", &mLightSpread, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetLightEnable", &mTargetLightEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTargetLight", reinterpret_cast<MtObject* *>(&mpTargetLight), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "NearClipDistance", reinterpret_cast<MT_MFUNC>(&::uShadow::getNearClipDistance), reinterpret_cast<MT_MFUNC>(&::uShadow::setNearClipDistance), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "LimitRangeEnable", reinterpret_cast<MT_MFUNC>(&::uShadow::isLimitRangeEnable), reinterpret_cast<MT_MFUNC>(&::uShadow::setLimitRangeEnable), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mRangeOBB", &mRangeOBB, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRangeOBB.extent", &mRangeOBB.extent, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRangeOBB.coord", &mRangeOBB.coord, 0u, 0u);
}

static auto ddon_emit_0x01b643c0 __attribute__((used)) = &uShadow::getNearClipDistance;

static auto ddon_emit_0x01b643d0 __attribute__((used)) = &uShadow::setNearClipDistance;

MtUI* uSpotShadow::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uSpotShadow::moveAfter() {
    if (mpTargetLight != nullptr && !mpTargetLight->isEnable()) {
        mpTargetLight = nullptr;
    }
    if (mTargetLightEnable && mpTargetLight != nullptr) {
        if (mpTargetLight->isKindOf(uSpotLight::DTI)) {
            uLight* t0 = mpTargetLight;
            if (t0->isKindOf(uSpotLight::DTI)) {
                uSpotLight* plight = static_cast<uSpotLight*>(t0);
                if (plight != nullptr) {
                    mLightDir = plight->getWorldDir();
                    mLightPos = plight->getWorldPos();
                    mLightCone = plight->getCone();
                    mLightSpread = plight->getSpread();
                    mShadowViewDistance = plight->getEnd();
                    setupTargetLightLimitRange(plight);
                }
            }
        }
    }
    if (mManagedType != 0) {
        mVolume.updateMatrix(mLightPos, mLightDir, mLightCone, mShadowViewDistance);
    }
    checkValidShadowMapCache();
}

void uSpotShadow::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    uShadow::applyWorldOffset(offset, absolute_offset);
    mLightPos += offset;
    mStateCache.mLightPos += offset;
}

void uSpotShadow::drawSub(cDraw* pdraw) {
    if (mManagedType != 0) {
        if ((sShadow::mpInstance) != nullptr) {
            (sShadow::mpInstance)->sShadow::issueOcclusionQuery(pdraw, static_cast<const uShadow*>(this));
        }
    }
    drawSpot(pdraw);
}

void uSpotShadow::drawSpot(cDraw* pdraw) {
    if (mpDepthMap == nullptr || !mDrawEnable) {
        return;
    }
    ShadowMap shadowMap;
    shadowMap.viewport = MtRect(0, 0, mMapSize, mMapSize);
    shadowMap.frustumVertices = nullptr;
    MtVector3 at = mLightPos + mLightDir;
    MtVector3 eye = mLightPos;
    MtVector3 up;
    if (fabsf(mLightDir.y) > 0.9999f) {
        up = MtVector3(0.0f, 0.0f, 1.0f);
    } else {
        up = MtVector3(0.0f, 1.0f, 0.0f);
    }
    shadowMap.view.setLookAtRH(eye, at, up);
    shadowMap.proj.setPerspectiveFovRH(mNearClipDistance, mShadowViewDistance, mLightCone * 0.0174532942f, 1.0f);
    if (mShadowMapCacheEnable) {
        if (!mValidShadowMapCache) {
            shadowMap.shadowMap = mpDepthMapCache;
            shadowMap.depthStencil = mpDepthStencilCache;
            shadowMap.clearShadowMap = true;
            shadowMap.drawMode = ShadowMap::DrawModeStaticOnly;
            drawCaster(pdraw, shadowMap);
        }
        restoreShadowMapFromCache(pdraw);
        shadowMap.shadowMap = mpDepthMap;
        shadowMap.depthStencil = mpDepthStencil;
        shadowMap.clearShadowMap = false;
        shadowMap.drawMode = ShadowMap::DrawModeDynamicOnly;
    } else {
        shadowMap.shadowMap = mpDepthMap;
        shadowMap.depthStencil = mpDepthStencil;
        shadowMap.clearShadowMap = true;
        shadowMap.drawMode = ShadowMap::DrawModeNormal;
    }
    drawCaster(pdraw, shadowMap);
    drawReceiver(pdraw);
}

void uSpotShadow::setupCasterDrawContext(cDraw* pdraw) {
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x259u, false);
    if (pct != nullptr) {
        pct->setVectorF(0x800u, &mLightPos.x);
        pct->setScalarF(0x3000u, 1.0f / mShadowViewDistance);
        pct->setVectorF(0x5800u, &mLightDir.x);
        f32 Depth = (mShadowMapType == 0) ? 1.0f : 0.0f;
        pct->setScalarF(0x8000u, Depth);
        pct->setScalarF(0x9000u, (mShadowMapType == 0) ? 0.0f : 1.0f);
    }
    pdraw->endConstantBuffer(0x259u);
    pdraw->setFunction(0x763u, 0xE57D2766u);
}

void uSpotShadow::setupViewIndependentReceiveState(uShadow::ShadowViewIndependentReceiveState& state) const {
    u32 v0_1 = mShadowMapType;
    if (v0_1 == 1) {
        state.FShadowReceive = 0x313B96E9;
        state.FShadowReceiveRT = 0x2F2576EA;
        state.FShadowMultiReceiveRT = 0x1F5D278F;
        state.FShadowFilter = 0x4C59A6C8;
        state.FShadowLightFace = 0x2DA0E6D3;
        bool v7_0 = mMappedToLight;
        if (v7_0) {
            if (mManagedType != 0) {
                state.FShadowReceiveAttn = 0x94B586B1;
            } else {
                state.FShadowReceiveAttn = 0x8187A6B0;
            }
        } else {
            if (mManagedType != 0) {
                state.FShadowReceiveAttn = 0x80E456B6;
            } else {
                state.FShadowReceiveAttn = 0xEDC8B6B5;
            }
        }
        v7_0 = v7_0;
        state.SSShadowVariance = !v7_0 ? 0x93BBF17Bu : 0x47A52269u;
        return;
    }
    state.FShadowReceive = 0xA97EB6D5;
    state.FShadowReceiveRT = 0xADA616D6;
    state.FShadowMultiReceiveRT = 0x56A59789;
    bool v1_1 = mComparisonEnable;
    u32 v1_0;
    if (v0_1 != 0) {
        v1_0 = 0;
    } else {
        v1_0 = mPCFType;
    }
    v1_1 = v1_1;
    if (v1_1) {
        if (v1_0 != 2) {
            if (v1_0 == 1) {
                state.FShadowFilter = 0x73D8E6C3;
                state.FShadowLightFace = 0x2DA0E6D3;
                bool v7_0 = mMappedToLight;
                if (v7_0) {
                    if (mManagedType != 0) {
                        state.FShadowReceiveAttn = 0x94B586B1;
                    } else {
                        state.FShadowReceiveAttn = 0x8187A6B0;
                    }
                } else {
                    if (mManagedType != 0) {
                        state.FShadowReceiveAttn = 0x80E456B6;
                    } else {
                        state.FShadowReceiveAttn = 0xEDC8B6B5;
                    }
                }
                v7_0 = v7_0;
                state.SSShadowVariance = !v7_0 ? 0x93BBF17Bu : 0x47A52269u;
                return;
            }
            if (v1_0 == 0) {
                state.FShadowFilter = 0x1F8A6C0;
                state.FShadowLightFace = 0x2DA0E6D3;
                bool v7_0 = mMappedToLight;
                if (v7_0) {
                    if (mManagedType != 0) {
                        state.FShadowReceiveAttn = 0x94B586B1;
                    } else {
                        state.FShadowReceiveAttn = 0x8187A6B0;
                    }
                } else {
                    if (mManagedType != 0) {
                        state.FShadowReceiveAttn = 0x80E456B6;
                    } else {
                        state.FShadowReceiveAttn = 0xEDC8B6B5;
                    }
                }
                v7_0 = v7_0;
                state.SSShadowVariance = !v7_0 ? 0x93BBF17Bu : 0x47A52269u;
                return;
            }
        } else {
            state.FShadowFilter = 0xDF106C6;
            state.FShadowLightFace = 0x2DA0E6D3;
            bool v7_0 = mMappedToLight;
            if (v7_0) {
                if (mManagedType != 0) {
                    state.FShadowReceiveAttn = 0x94B586B1;
                } else {
                    state.FShadowReceiveAttn = 0x8187A6B0;
                }
            } else {
                if (mManagedType != 0) {
                    state.FShadowReceiveAttn = 0x80E456B6;
                } else {
                    state.FShadowReceiveAttn = 0xEDC8B6B5;
                }
            }
            v7_0 = v7_0;
            state.SSShadowVariance = !v7_0 ? 0x93BBF17Bu : 0x47A52269u;
            return;
        }
    } else {
        if (v1_0 != 2) {
            if (v1_0 == 1) {
                state.FShadowFilter = 0xD024D6C2;
                state.FShadowLightFace = 0x2DA0E6D3;
                bool v7_0 = mMappedToLight;
                if (v7_0) {
                    if (mManagedType != 0) {
                        state.FShadowReceiveAttn = 0x94B586B1;
                    } else {
                        state.FShadowReceiveAttn = 0x8187A6B0;
                    }
                } else {
                    if (mManagedType != 0) {
                        state.FShadowReceiveAttn = 0x80E456B6;
                    } else {
                        state.FShadowReceiveAttn = 0xEDC8B6B5;
                    }
                }
                v7_0 = v7_0;
                state.SSShadowVariance = !v7_0 ? 0x93BBF17Bu : 0x47A52269u;
                return;
            }
            if (v1_0 == 0) {
                state.FShadowFilter = 0x858EC6BF;
                state.FShadowLightFace = 0x2DA0E6D3;
                bool v7_0 = mMappedToLight;
                if (v7_0) {
                    if (mManagedType != 0) {
                        state.FShadowReceiveAttn = 0x94B586B1;
                    } else {
                        state.FShadowReceiveAttn = 0x8187A6B0;
                    }
                } else {
                    if (mManagedType != 0) {
                        state.FShadowReceiveAttn = 0x80E456B6;
                    } else {
                        state.FShadowReceiveAttn = 0xEDC8B6B5;
                    }
                }
                v7_0 = v7_0;
                state.SSShadowVariance = !v7_0 ? 0x93BBF17Bu : 0x47A52269u;
                return;
            }
        } else {
            state.FShadowFilter = 0x6816B6C5;
            state.FShadowLightFace = 0x2DA0E6D3;
            bool v7_0 = mMappedToLight;
            if (v7_0) {
                if (mManagedType != 0) {
                    state.FShadowReceiveAttn = 0x94B586B1;
                } else {
                    state.FShadowReceiveAttn = 0x8187A6B0;
                }
            } else {
                if (mManagedType != 0) {
                    state.FShadowReceiveAttn = 0x80E456B6;
                } else {
                    state.FShadowReceiveAttn = 0xEDC8B6B5;
                }
            }
            v7_0 = v7_0;
            state.SSShadowVariance = !v7_0 ? 0x93BBF17Bu : 0x47A52269u;
            return;
        }
    }
    state.FShadowFilter = 0x510566BD;
    state.FShadowLightFace = 0x2DA0E6D3;
    bool v7_0 = mMappedToLight;
    if (v7_0) {
        if (mManagedType != 0) {
            state.FShadowReceiveAttn = 0x94B586B1;
        } else {
            state.FShadowReceiveAttn = 0x8187A6B0;
        }
    } else {
        if (mManagedType != 0) {
            state.FShadowReceiveAttn = 0x80E456B6;
        } else {
            state.FShadowReceiveAttn = 0xEDC8B6B5;
        }
    }
    v7_0 = v7_0;
    state.SSShadowVariance = !v7_0 ? 0x93BBF17Bu : 0x47A52269u;
}

void uSpotShadow::setupViewDependentReceiveState(cDraw* pdraw, uShadow::ShadowReceiveParam& param, bool enableFrustum) {
    MtMatrix view;
    MtMatrix proj;
    MtVector3 at = mLightPos + mLightDir;
    MtVector3 eye = mLightPos;
    MtVector3 up;
    if (fabsf(mLightDir.y) > 0.9999f) {
        up = MtVector3(0.0f, 0.0f, 1.0f);
    } else {
        up = MtVector3(0.0f, 1.0f, 0.0f);
    }
    view.setLookAtRH(eye, at, up);
    proj.setPerspectiveFovRH(mNearClipDistance, mShadowViewDistance, mLightCone * 0.0174532942f, 1.0f);
    if (enableFrustum) {
        setFrustum(pdraw, view, proj, mShadowViewDistance);
    }
    param.lightPos = mLightPos;
    param.lightRangeInverse = 1.0f / mShadowViewDistance;
    param.lightDir = mLightDir;
    MtMatrix tex = MtMatrix::Identity;
    tex.m[0].x = 0.5f;
    tex.m[1].y = -0.5f;
    tex.m[3].x = 0.5f;
    tex.m[3].y = 0.5f;
    param.projectNear = view * proj * tex;
    param.distanceAttn = MtFloat2(mShadowViewDistance * 0.8f, mShadowViewDistance);
    param.angularAttn = MtFloat2(cosf((mLightCone - mLightSpread) * 0.0174532942f * 0.5f), cosf(mLightCone * 0.0174532942f * 0.5f));
    param.range = MtFloat4(mShadowViewDistance, mShadowViewDistance, mShadowViewDistance, 1.0f / mShadowViewDistance);
    param.attn = mShadowAttn;
}

bool uSpotShadow::getLimitRangeOBB(MtOBB* obb) const {
    if (mLimitRangeEnable) {
        if (obb != nullptr) {
            obb->extent.x = mRangeOBB.extent.x;
            obb->extent.y = mRangeOBB.extent.y;
            obb->extent.z = mRangeOBB.extent.z;
            obb->extent.pad_ = 0.0f;
            obb->coord.m[0].x = mRangeOBB.coord.m[0].x;
            obb->coord.m[0].y = mRangeOBB.coord.m[0].y;
            obb->coord.m[0].z = mRangeOBB.coord.m[0].z;
            obb->coord.m[0].w = mRangeOBB.coord.m[0].w;
            obb->coord.m[1] = mRangeOBB.coord.m[1];
            obb->coord.m[2] = mRangeOBB.coord.m[2];
            obb->coord.m[3] = mRangeOBB.coord.m[3];
            return true;
        }
    }
    return false;
}

MtSphere uSpotShadow::getBoundingSphere() const {
    f32 tt = tanf(mLightCone * 0.5f * 0.0174532942f);
    f32 r = sqrtf(tt * tt + 0.25f) * mShadowViewDistance;
    return MtSphere(mLightPos + mLightDir * (mShadowViewDistance * 0.5f), r);
}

__attribute__((weak)) void uSpotShadow::restoreShadowMapFromCache(cDraw* pdraw) {
    DDON_STUB("uSpotShadow::restoreShadowMapFromCache")
    /* stub */
}

void uSpotShadow::makeMipMap(cDraw* pdraw, nDraw::Texture* pdepth, nDraw::Texture* ptemp) {
    makeMipMapSubLevel(pdraw, pdepth, static_cast<nDraw::Texture*>(nullptr), 0x753AD813u, u32());
}

void uSpotShadow::createShadowMap() {
    if (mInitialized && !mStandBy && mManagedType != MANAGED_TYPE_ALLOCATION_CULLING) {
        mCacheCounter = 0;
        mValidShadowMapCache = false;
        u32 rt_offset_scratch = 0;
        u32 ds_offset_scratch = 0;
        u32 rt_offset = 0;
        u32 ds_offset = 0;
        u32 rtScratch = 0;
        u32 dsScratch = 0;
        allocateShadowMap(mShadowMapType, mMapSize, &mpDepthMap, &mpTempMap, &mpDepthStencil, false, mSharedTexture, rt_offset, ds_offset, false, rtScratch, dsScratch);
        if (mShadowMapCacheEnable) {
            const u32 t0 = mShadowMapType;
            const u32 t1 = mMapSize;
            const u32 t2 = t0 == SHADOW_DEPTH_MAP ? 0 : 0xc0e000;
            const nDraw::FORMAT_TYPE t3 = t0 == SHADOW_DEPTH_MAP ? nDraw::FORMAT_R32_FLOAT : nDraw::FORMAT_R16G16_UNORM;
            mpDepthMapCache = new (16u) nDraw::Texture(t1, t1, 1, 1, t3, nDraw::USAGE_RENDERTARGET, t2, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
            mpDepthStencilCache = new (16u) nDraw::Texture(t1, t1, 1, 1, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 0, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
        }
    }
}

void uSpotShadow::allocateShadowMap(u32 shadowMapType, u32 mapSize, nDraw::Texture* * depthMap, nDraw::Texture* * tempMap, nDraw::Texture* * depthStencil, bool cache, sShadow::SharedTexture& sharedTexture, u32& rt_offset, u32& ds_offset, bool scratch, u32& rtOffsetScratch, u32& dsOffsetScratch) {
    MT_CTSTR name = uSpotShadow::DTI.getName();
    u32 ml = 1;
    if (shadowMapType == SHADOW_VARIANCE_MAP && !cache && sharedTexture.mRenderTarget == nullptr && sharedTexture.mDepthStencil == nullptr) {
        u32 size = mapSize;
        while (size > 8) {
            ml++;
            size >>= 1;
        }
    }
    u32 misc = shadowMapType == SHADOW_DEPTH_MAP ? 0 : 0xc0e000;
    nDraw::FORMAT_TYPE dfmt = shadowMapType == SHADOW_DEPTH_MAP ? nDraw::FORMAT_R32_FLOAT : nDraw::FORMAT_R16G16_UNORM;
    if (depthMap != nullptr) {
        *depthMap = new (16u) nDraw::Texture(mapSize, mapSize, ml, 1, dfmt, nDraw::USAGE_RENDERTARGET, misc, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    }
    if (depthStencil != nullptr) {
        if (!cache) {
            *depthStencil = new (16u) nDraw::Texture(name, "DepthStencil", mapSize, mapSize, 1, 1, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 0, nDraw::TEXMEMORY_VRAM);
        } else {
            *depthStencil = new (16u) nDraw::Texture(mapSize, mapSize, 1, 1, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 0, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
        }
    }
    if (shadowMapType == SHADOW_VARIANCE_MAP && tempMap != nullptr) {
        if (!scratch) {
            *tempMap = new (16u) nDraw::Texture(name, "TempTexture", mapSize, mapSize, 1, 1, nDraw::FORMAT_R16G16_UNORM, nDraw::USAGE_RENDERTARGET, misc, nDraw::TEXMEMORY_VRAM);
        } else {
            *tempMap = new (16u) nDraw::Texture(mapSize, mapSize, 1, 1, nDraw::FORMAT_R16G16_UNORM, nDraw::USAGE_RENDERTARGET, misc, sharedTexture.mRenderTarget, rtOffsetScratch, nullptr, nDraw::TEXMEMORY_VRAM);
        }
    }
}

void uSpotShadow::releaseShadowMapSub() {
    if (mSharedTexture.mRenderTarget != nullptr) {
        mSharedTexture.mRenderTarget->release();
        mSharedTexture.mRenderTarget = nullptr;
    }
    if (mSharedTexture.mDepthStencil == nullptr) {
        return;
    }
    mSharedTexture.mDepthStencil->release();
    mSharedTexture.mDepthStencil = nullptr;
}

bool uSpotShadow::getBoundingVolume(cConvexBoundingVolume* * volume) const {
    if (mManagedType != 0 && volume != nullptr) {
        cConeVolume* v = const_cast<cConeVolume*>(&mVolume);
        *volume = v;
        return true;
    }
    return false;
}

void uSpotShadow::beginBranchCaster(cDraw* pdraw, uShadow::ShadowMap& shadowMap) {
    nDraw::DRAW_MODE drawmode = mShadowGroup != 0 ? nDraw::MODE_SHADOW1_CAST : nDraw::MODE_SHADOW0_CAST;
    u32 andMask = 0;
    u32 equalMask = 0;
    if (shadowMap.drawMode == uShadow::ShadowMap::DrawModeDynamicOnly) {
        andMask = drawmode | nDraw::MODE_STATIC_SHADOW;
        equalMask = drawmode;
    } else if (shadowMap.drawMode == uShadow::ShadowMap::DrawModeStaticOnly) {
        andMask = drawmode | nDraw::MODE_STATIC_SHADOW;
        equalMask = drawmode | nDraw::MODE_STATIC_SHADOW;
    }
    pdraw->beginBranch(drawmode, "ShadowCast");
    pdraw->mContext.drawmask_and = andMask;
    pdraw->mContext.drawmask_equal = equalMask;
}

bool uSpotShadow::checkValidShadowMapCacheSub() {
    bool valid = true;
    if (mStateCache.mRangeOBB.coord.m[0] != mRangeOBB.coord.m[0] ||
        mStateCache.mRangeOBB.coord.m[1] != mRangeOBB.coord.m[1] ||
        mStateCache.mRangeOBB.coord.m[2] != mRangeOBB.coord.m[2] ||
        mStateCache.mRangeOBB.coord.m[3] != mRangeOBB.coord.m[3] ||
        mStateCache.mRangeOBB.extent != mRangeOBB.extent) {
        valid = false;
        mStateCache.mRangeOBB = mRangeOBB;
    }
    if (!mStateCache.mLightPos.isNearEqual(mLightPos, MtVector3::Epsilon)) {
        valid = false;
        mStateCache.mLightPos = mLightPos;
    }
    if (mStateCache.mLightDir != mLightDir) {
        valid = false;
        mStateCache.mLightDir = mLightDir;
    }
    if (mStateCache.mLightCone != mLightCone) {
        valid = false;
        mStateCache.mLightCone = mLightCone;
    }
    if (mStateCache.mLightSpread != mLightSpread) {
        valid = false;
        mStateCache.mLightSpread = mLightSpread;
    }
    return valid;
}

MtObject* uPointShadow::MyDTI::newInstance() const {
    return new (16u) uPointShadow;
}

uPointShadow::uPointShadow() {
    mShadowType = 4;
    mShadowMapType = 1;
    mMapSize = 512;
    mLightPos = MtVector3::Zero;
    mRangeOBB = MtOBB(MtVector3(200.0f, 200.0f, 200.0f), MtMatrix::Identity);
    mShadowDistanceBias = sShadow::getInstance()->isCommonPointShadowDistanceBias() ? sShadow::getInstance()->getCommonPointShadowDistanceBias() : 0.0f;
    mLightPosCache = mLightPos;
    mRangeOBBCache = mRangeOBB;
    mSharedTexture.mRenderTarget = nullptr;
    mSharedTexture.mDepthStencil = nullptr;
    if (sShadow::getInstance() != nullptr) {
        sShadow::getInstance()->attach(this);
    }
}

uPointShadow::~uPointShadow() {
    if (mSharedTexture.mRenderTarget != nullptr) {
        mSharedTexture.mRenderTarget->release();
        mSharedTexture.mRenderTarget = nullptr;
    }
    if (mSharedTexture.mDepthStencil != nullptr) {
        mSharedTexture.mDepthStencil->release();
        mSharedTexture.mDepthStencil = nullptr;
    }
    if ((sShadow::mpInstance) == nullptr) {
        return;
    }
    (sShadow::mpInstance)->sShadow::detach(static_cast<uShadow*>(this));
}

void uPointShadow::createProperty(MtPropertyList& s) {
    createCommonProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mShadowDistanceBias", &mShadowDistanceBias, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLightPos", &mLightPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetLightEnable", &mTargetLightEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTargetLight", reinterpret_cast<MtObject* *>(&mpTargetLight), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "NearClipDistance", reinterpret_cast<MT_MFUNC>(&::uShadow::getNearClipDistance), reinterpret_cast<MT_MFUNC>(&::uShadow::setNearClipDistance), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "LimitRangeEnable", reinterpret_cast<MT_MFUNC>(&::uShadow::isLimitRangeEnable), reinterpret_cast<MT_MFUNC>(&::uShadow::setLimitRangeEnable), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mRangeOBB", &mRangeOBB, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRangeOBB.extent", &mRangeOBB.extent, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRangeOBB.coord", &mRangeOBB.coord, 0u, 0u);
}

MtUI* uPointShadow::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uPointShadow::moveAfter() {
    if (mpTargetLight != nullptr && !mpTargetLight->isEnable()) {
        mpTargetLight = nullptr;
    }
    if (mTargetLightEnable && mpTargetLight != nullptr) {
        if (mpTargetLight->isKindOf(uPointLight::DTI)) {
            uLight* t0 = mpTargetLight;
            if (t0->isKindOf(uPointLight::DTI)) {
                uPointLight* plight = static_cast<uPointLight*>(t0);
                if (plight != nullptr) {
                    mLightPos = getLightPos(plight);
                    mShadowViewDistance = plight->getEnd();
                    setupTargetLightLimitRange(plight);
                }
            }
        }
    }
    if (mManagedType != 0) {
        mVolume.updateMatrix(mLightPos, mShadowViewDistance);
    }
    checkValidShadowMapCache();
}

void uPointShadow::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    uShadow::applyWorldOffset(offset, absolute_offset);
    mLightPos += offset;
    mLightPosCache += offset;
}

void uPointShadow::drawSub(cDraw* pdraw) {
    if (mManagedType != 0) {
        if ((sShadow::mpInstance) != nullptr) {
            (sShadow::mpInstance)->sShadow::issueOcclusionQuery(pdraw, static_cast<const uShadow*>(this));
        }
    }
    drawPoint(pdraw);
}

void uPointShadow::drawPoint(cDraw* pdraw) {
    if (mpDepthMap == nullptr) {
        return;
    }
    if (!mDrawEnable) {
        return;
    }
    if (mShadowMapCacheEnable) {
        if (!mValidShadowMapCache) {
            drawCasterPoint(pdraw, mpDepthMapCache, mpDepthStencilCache, true, uShadow::ShadowMap::DrawModeStaticOnly);
        }
        drawCasterPoint(pdraw, mpDepthMap, mpDepthStencil, false, uShadow::ShadowMap::DrawModeDynamicOnly);
    } else {
        drawCasterPoint(pdraw, mpDepthMap, mpDepthStencil, true, uShadow::ShadowMap::DrawModeNormal);
    }
    fillMargin(pdraw);
    if (mShadowMapType == 1) {
        drawCubeBlur(pdraw);
    }
    drawReceiver(pdraw);
}

void uPointShadow::setupCasterDrawContext(cDraw* pdraw) {
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x259u, false);
    if (pct != nullptr) {
        pct->setVectorF(0x5800u, &MtVector3::Zero.x);
        pct->setVectorF(0x800u, &mLightPos.x);
        pct->setScalarF(0x3000u, 1.0f / mShadowViewDistance);
        pct->setScalarF(0x8000u, 0.0f);
        pct->setScalarF(0x9000u, 1.0f);
    }
    pdraw->endConstantBuffer(0x259u);
    pdraw->setFunction(0x763u, 0xE57D2766u);
}

void uPointShadow::setupViewIndependentReceiveState(uShadow::ShadowViewIndependentReceiveState& state) const {
    state.FShadowReceive = 0xF2B906EB;
    state.FShadowReceiveRT = 0xF2B906EB;
    state.FShadowMultiReceiveRT = 0x20870790;
    state.FShadowLightFace = 0x2DA0E6D3;
    if (mMappedToLight) {
        if (mManagedType != 0) {
            state.FShadowReceiveAttn = 0x94B586B1;
        } else {
            state.FShadowReceiveAttn = 0x8187A6B0;
        }
    } else {
        if (mManagedType != 0) {
            state.FShadowReceiveAttn = 0x1990D6B4;
        } else {
            state.FShadowReceiveAttn = 0xC6BF76B3;
        }
    }
    if (mShadowMapType == 0) {
        if (mPCFType != 2) {
            if (mPCFType == 1) {
                state.FShadowFilterPoint = 0xF2EB16CF;
            } else {
                if (mPCFType == 0) {
                    state.FShadowFilterPoint = 0xA74106CE;
                } else {
                    state.FShadowFilterPoint = 0x510566BD;
                }
            }
        } else {
            state.FShadowFilterPoint = 0x4AD976D0;
        }
    } else {
        if (mShadowMapType == 1) {
            state.FShadowFilterPoint = 0xCC4116D1;
        } else {
            state.FShadowFilterPoint = 0xA74106CE;
        }
    }
    state.SSShadowVariance = 0x93BBF17B;
}

void uPointShadow::setupViewDependentReceiveState(cDraw* pdraw, uShadow::ShadowReceiveParam& param, bool enableFrustum) {
    param.lightPos = mLightPos;
    param.lightRangeInverse = 1.0f / mShadowViewDistance;
    param.distanceBias = mShadowDistanceBias;
    param.range = MtFloat4(mShadowViewDistance, mShadowViewDistance, mShadowViewDistance, 1.0f / mShadowViewDistance);
    param.distanceAttn = MtFloat2(mShadowViewDistance * 0.8f, mShadowViewDistance);
    f32 margin_x = 8.0f / (mMapSize * 3);
    f32 margin_y = 8.0f / (mMapSize * 2);
    param.cubeFaceOffset = MtFloat2(margin_x, margin_y);
    f32 scale_x = static_cast<f32>(mMapSize - 16) / (mMapSize * 3);
    f32 scale_y = static_cast<f32>(mMapSize - 16) / (mMapSize * 2);
    param.cubeFaceScale = MtFloat2(scale_x, scale_y);
    param.attn = mShadowAttn;
    if (enableFrustum) {
        nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x172u, false);
        if (pct != nullptr) {
            MtPlane plane[6];
            plane[0] = MtPlane(MtVector3(MtVector3::AxisX), mLightPos - MtVector3::AxisX * mShadowViewDistance);
            plane[1] = MtPlane(-MtVector3::AxisX, mLightPos + MtVector3::AxisX * mShadowViewDistance);
            plane[2] = MtPlane(MtVector3(MtVector3::AxisY), mLightPos - MtVector3::AxisY * mShadowViewDistance);
            plane[3] = MtPlane(-MtVector3::AxisY, mLightPos + MtVector3::AxisY * mShadowViewDistance);
            plane[4] = MtPlane(MtVector3(MtVector3::AxisZ), mLightPos - MtVector3::AxisZ * mShadowViewDistance);
            plane[5] = MtPlane(-MtVector3::AxisZ, mLightPos + MtVector3::AxisZ * mShadowViewDistance);
            pct->setVectorArrayF(0xC00u, reinterpret_cast<const f32*>(plane), 6);
        }
        pdraw->endConstantBuffer(0x172u);
    }
}

bool uPointShadow::getLimitRangeOBB(MtOBB* obb) const {
    if (mLimitRangeEnable) {
        if (obb != nullptr) {
            obb->extent.x = mRangeOBB.extent.x;
            obb->extent.y = mRangeOBB.extent.y;
            obb->extent.z = mRangeOBB.extent.z;
            obb->extent.pad_ = 0.0f;
            obb->coord.m[0].x = mRangeOBB.coord.m[0].x;
            obb->coord.m[0].y = mRangeOBB.coord.m[0].y;
            obb->coord.m[0].z = mRangeOBB.coord.m[0].z;
            obb->coord.m[0].w = mRangeOBB.coord.m[0].w;
            obb->coord.m[1] = mRangeOBB.coord.m[1];
            obb->coord.m[2] = mRangeOBB.coord.m[2];
            obb->coord.m[3] = mRangeOBB.coord.m[3];
            return true;
        }
    }
    return false;
}

MtSphere uPointShadow::getBoundingSphere() const {
    return MtSphere(mLightPos, mShadowViewDistance);
}

void uPointShadow::drawCasterPoint(cDraw* pdraw, nDraw::Texture* pDepth, nDraw::Texture* pDepthStencil, bool clear, uShadow::ShadowMap::DrawMode drawMode) {
    if (drawMode == ShadowMap::DrawModeDynamicOnly) {
        restoreShadowMapFromCache(pdraw, MtRect(0, 0, 0, 0));
    }
    
    ShadowMap shadowMap;
    shadowMap.shadowMap = pDepth;
    shadowMap.depthStencil = pDepthStencil;
    shadowMap.clearShadowMap = clear;
    shadowMap.frustumVertices = nullptr;
    shadowMap.drawMode = drawMode;
    
    const f32 fov = 1.57079637f;
    shadowMap.proj.setPerspectiveFovLH(mNearClipDistance, mShadowViewDistance, fov, 1.0f);
    
    nDraw::ConstantTable* pct = pdraw->newConstantBuffer(0x242u);
    pct->setScalarB(0x4000u, true);
    pct->setScalarB(0x5000u, true);
    pct->setVectorF(0x800u, &mLightPos.x);
    pct->setScalarF(0x3000u, mShadowViewDistance);
    
    cUnit** pUnitArray = static_cast<cUnit**>(__builtin_alloca(sizeof(cUnit*) * 1024));
    MtSphere involve_sphere = getBoundingSphere();
    u32 involving_num = 0;
    
    for (u32 i = 0; i < 6; i++) {
        shadowMap.view.setLookAtLH(mLightPos, mLightPos + face_dir[i], up_dir[i]);
    
                s32 l = (i % 3) * mMapSize + 8;
        s32 t = (i / 3) * mMapSize + 8;
        u32 w = mMapSize;
        w -= 16;
        shadowMap.viewport = MtRect(l, t, l + w, t + w);
    
        mCacheIDOffset = i;
        drawInvolvingCaster(pdraw, shadowMap, pUnitArray, involving_num, involve_sphere, i == 0);
    
        if (i == 0) {
            nDraw::ConstantTable* pct = pdraw->newConstantBuffer(0x242u);
            pct->setScalarB(0x5000u, true);
        }
    }
    
    pdraw->setConstantBuffer(0x242u, nullptr, 0);
}

void uPointShadow::restoreShadowMapFromCache(cDraw* pdraw, const MtRect& srcRect) {
    nDraw::Scene* scene = pdraw->getScene();
    if (scene == nullptr) {
        return;
    }
    pdraw->setDrawPass(nDraw::PASS_SUBSCENE, false);
    pdraw->setDrawPriority(1);
    pdraw->beginBranch(nDraw::MODE_DEFAULT, "CopyShadowMapCache");
    MtSize sz(mMapSize * 3, mMapSize * 2);
    MtRect vp(0, 0, sz.w, sz.h);
    pdraw->setDrawPass(nDraw::PASS_FILTER, false);
    pdraw->setDrawPriority(1);
    pdraw->setRenderTarget(mpDepthMap->mpRTView[0], mpDepthStencil->mpDSView[0], 0, 0);
    pdraw->setViewport(vp);
    pdraw->setAlphaTest(false, nDraw::CMP_ALWAYS, 0, true);
    pdraw->clear(0x3Fu, MtColorF::One, 1.0f, 0);
    pdraw->setTechnique(0xa583bb13u, 0, 0);
    pdraw->setSamplerState(0x40eu, 0x40eu);
    pdraw->setBlendState(0x4d2c8185u, MtColor::White);
    pdraw->setTexture(0xaf34338u, mpDepthMapCache);
    pdraw->setTexture(0x377b633au, nullptr);
    uFilter::copyRegion(pdraw, vp, vp, sz);
    pdraw->setTechnique(0xa583bb13u, 12, 0);
    pdraw->setTexture(0xaf34338u, nullptr);
    pdraw->setTexture(0x377b633au, mpDepthStencilCache);
    uFilter::copyRegion(pdraw, vp, vp, sz);
    pdraw->endBranch();
}

void uShadow::drawInvolvingCaster(cDraw* pdraw, uShadow::ShadowMap& shadowMap, cUnit* * pInvolveArray, u32& arrayNum, MtSphere& involve_sphere, bool first) {
    pdraw->setDrawPass(nDraw::PASS_SUBSCENE, false);
    pdraw->setDrawPriority(1u);
    MtVector3 camera_pos = pdraw->getCameraPos();
    beginBranchCaster(pdraw, shadowMap);
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x25Eu, false);
    if (pct != nullptr) {
        pct->setScalarF(0x0u, mShadowDepthBias);
        pct->setScalarF(0x1000u, mShadowSlopeScaledDepthBias);
        pct->setScalarF(0x2000u, mAlphaThreshold);
    }
    pdraw->endConstantBuffer(0x25Eu);
    pdraw->setFunction(0x4D0B275Fu, mShadowDepthBias > 0.0f ? 0xED98E760u : 0xA9708761u);
    setupCasterDrawContext(pdraw);
    beginDrawCaster(pdraw, shadowMap.shadowMap, shadowMap.depthStencil, shadowMap.view, shadowMap.proj, shadowMap.viewport, shadowMap.clearShadowMap);
    for (u32 c = 0; c < 3; c++) {
        mpRasterizerState[c]->protect();
    }
    pct = pdraw->beginConstantBuffer(0x25Du, false);
    if (pct != nullptr) {
        nDraw::RasterizerState* state[4];
        memset(state, 0, sizeof(state));
        for (u32 i = 0; i < 3; i++) {
            state[i] = mpRasterizerState[i];
        }
        s32* p = reinterpret_cast<s32*>(pct->mBuffer);
        const s32* v = reinterpret_cast<const s32*>(state);
        for (u32 j = 0; j < 2u; j++) {
            p[0] = v[0];
            p[1] = v[1];
            p[2] = v[2];
            p[3] = v[3];
            p += 4;
            v += 4;
        }
    }
    pdraw->endConstantBuffer(0x25Du);
    setShadowCasterFrustum(pdraw, shadowMap.frustumVertices);
    if (shadowMap.drawMode != uShadow::ShadowMap::DrawModeStaticOnly) {
        pdraw->setLODBase(camera_pos);
    }
    uintptr id = pdraw->getCacheId();
    pdraw->setCacheId(id ^ (mCacheID + mCacheIDOffset));
    if (first) {
        arrayNum = sUnit::mpInstance->getInvolveSphereUnits(pdraw, pInvolveArray, 1024u, involve_sphere);
    }
    sUnit::mpInstance->drawInvolvingArray(pdraw, pInvolveArray, arrayNum);
    pdraw->setCacheId(id);
    if (mShadowType != SHADOW_TYPE_POINT && mShadowMapType == SHADOW_VARIANCE_MAP && shadowMap.drawMode != uShadow::ShadowMap::DrawModeStaticOnly) {
        drawBlur(pdraw, shadowMap.shadowMap, shadowMap.viewport);
        makeMipMap(pdraw, shadowMap.shadowMap, mpTempMap);
    }
    pdraw->endBranch();
}

void uPointShadow::fillMargin(cDraw* pdraw) {
    pdraw->setDrawPass(nDraw::PASS_SUBSCENE, false);
    pdraw->setDrawPriority(2u);
        pdraw->beginBranch(mShadowGroup != 0 ? nDraw::MODE_SHADOW1_CAST : nDraw::MODE_SHADOW0_CAST, "ShadowFillMargin");
    
    pdraw->setDrawPass(nDraw::PASS_FILTER, false);
    pdraw->setDrawPriority(1u);
    pdraw->setTechnique(0xa583bb13u, 0, 0);
    pdraw->setSamplerState(0x40eu, 0x40eu);
    pdraw->setDepthStencilState(0x1b8u, 0);
    pdraw->setRasterizerState(0x1c1u);
    pdraw->setBlendState(0x4d2c8185u, MtColor::White);
    
    u32 pxl = 0;
    u32 pxr = pxl + mMapSize;
    u32 pxt = 0;
    u32 pxb = pxt + mMapSize;
    u32 nxl = pxr;
    u32 nxr = nxl + mMapSize;
    u32 nxt = 0;
    u32 nxb = nxt + mMapSize;
    u32 pyl = nxr;
    u32 pyr = pyl + mMapSize;
    u32 pyt = 0;
    u32 pyb = pyt + mMapSize;
    u32 nyl = 0;
    u32 nyr = nyl + mMapSize;
    u32 nyt = pxb;
    u32 nyb = nyt + mMapSize;
    u32 pzl = nyr;
    u32 pzr = pzl + mMapSize;
    u32 pzt = nxb;
    u32 pzb = pzt + mMapSize;
    u32 nzl = pzr;
    u32 nzr = nzl + mMapSize;
    u32 nzt = pyb;
    u32 nzb = nzt + mMapSize;
    
    const MtRect face[6] = {
        MtRect(pxl, pxt, pxr, pxb),
        MtRect(nxl, nxt, nxr, nxb),
        MtRect(pyl, pyt, pyr, pyb),
        MtRect(nyl, nyt, nyr, nyb),
        MtRect(pzl, pzt, pzr, pzb),
        MtRect(nzl, nzt, nzr, nzb),
    };
    const MtRect left_face[6] = {
        MtRect(pzr - 16, pzt + 8, pzr - 8, pzb - 8),
        MtRect(nzr - 16, nzt + 8, nzr - 8, nzb - 8),
        MtRect(nxl + 8, nxt + 16, nxr - 8, nxt + 8),
        MtRect(nxr - 8, nxb - 16, nxl + 8, nxb - 8),
        MtRect(nxr - 16, nxt + 8, nxr - 8, nxb - 8),
        MtRect(pxr - 16, pxt + 8, pxr - 8, pxb - 8),
    };
    const MtRect right_face[6] = {
        MtRect(nzl + 8, nzt + 8, nzl + 16, nzb - 8),
        MtRect(pzl + 8, pzt + 8, pzl + 16, pzb - 8),
        MtRect(pxr - 8, pxt + 8, pxl + 8, pxt + 16),
        MtRect(pxl + 8, pxb - 8, pxr - 8, pxb - 16),
        MtRect(pxl + 8, pxt + 8, pxl + 16, pxb - 8),
        MtRect(nxl + 8, nxt + 8, nxl + 16, nxb - 8),
    };
    const MtRect upper_face[6] = {
        MtRect(pyr - 16, pyb - 8, pyr - 8, pyt + 8),
        MtRect(pyl + 16, pyt + 8, pyl + 8, pyb - 8),
        MtRect(nzr - 8, nzt + 16, nzl + 8, nzt + 8),
        MtRect(pzl + 8, pzb - 16, pzr - 8, pzb - 8),
        MtRect(pyl + 8, pyb - 16, pyr - 8, pyb - 8),
        MtRect(pyr - 8, pyt + 16, pyl + 8, pyt + 8),
    };
    const MtRect lower_face[6] = {
        MtRect(nyr - 8, nyt + 8, nyr - 16, nyb - 8),
        MtRect(nyl + 8, nyb - 8, nyl + 16, nyt + 8),
        MtRect(pzl + 8, pzt + 8, pzr - 8, pzt + 16),
        MtRect(nzr - 8, nzb - 8, nzl + 8, nzb - 16),
        MtRect(nyl + 8, nyt + 8, nyr - 8, nyt + 16),
        MtRect(nyr - 8, nyb - 8, nyl + 8, nyb - 16),
    };
    const MtPoint lt_face[6][2] = {
        { MtPoint(pzr - 8, pzt + 8), MtPoint(pzr - 24, pzt + 8) },
        { MtPoint(nzr - 8, nzt + 8), MtPoint(nzr - 24, nzt + 8) },
        { MtPoint(nzr - 9, nzt + 8), MtPoint(nzr - 9, nzt + 24) },
        { MtPoint(pzl + 9, pzb - 8), MtPoint(pzl + 9, pzb - 24) },
        { MtPoint(nxr - 8, nxt + 8), MtPoint(nxr - 24, nxt + 8) },
        { MtPoint(pxr - 8, pxt + 8), MtPoint(pxr - 24, pxt + 8) },
    };
    const MtPoint rt_face[6][2] = {
        { MtPoint(nzl + 8, nzt + 8), MtPoint(nzl + 24, nzt + 8) },
        { MtPoint(pzl + 8, pzt + 8), MtPoint(pzl + 24, pzt + 8) },
        { MtPoint(nzl + 8, nzt + 8), MtPoint(nzl + 8, nzt + 24) },
        { MtPoint(pzr - 9, pzb - 8), MtPoint(pzr - 9, pzb - 24) },
        { MtPoint(pxl + 8, pxt + 8), MtPoint(pxl + 24, pxt + 8) },
        { MtPoint(nxl + 8, nxt + 8), MtPoint(nxl + 24, nxt + 8) },
    };
    const MtPoint lb_face[6][2] = {
        { MtPoint(pzr - 8, pzb - 9), MtPoint(pzr - 24, pzb - 9) },
        { MtPoint(nzr - 8, nzb - 9), MtPoint(nzr - 24, nzb - 9) },
        { MtPoint(pzl + 8, pzt + 8), MtPoint(pzl + 8, pzt + 24) },
        { MtPoint(nzr - 9, nzb - 8), MtPoint(nzr - 9, nzb - 24) },
        { MtPoint(nxr - 8, nxb - 9), MtPoint(nxr - 24, nxb - 9) },
        { MtPoint(pxr - 8, pxb - 9), MtPoint(pxr - 24, pxb - 9) },
    };
    const MtPoint rb_face[6][2] = {
        { MtPoint(nzl + 8, nzb - 9), MtPoint(nzl + 24, nzb - 9) },
        { MtPoint(pzl + 8, pzb - 9), MtPoint(pzl + 24, pzb - 9) },
        { MtPoint(pzr - 9, pzt + 8), MtPoint(pzr - 9, pzt + 24) },
        { MtPoint(nzl + 8, nzb - 8), MtPoint(nzl + 8, nzb - 24) },
        { MtPoint(pxl + 8, pxb - 9), MtPoint(pxl + 24, pxb - 9) },
        { MtPoint(nxl + 8, nxb - 9), MtPoint(nxl + 24, nxb - 9) },
    };
    
    const MtRect left(0, 8, 8, mMapSize - 8);
    const MtRect right(mMapSize - 8, 8, mMapSize, mMapSize - 8);
    const MtRect top(8, 0, mMapSize - 8, 8);
    const MtRect bottom(8, mMapSize - 8, mMapSize - 8, mMapSize);
    const MtRect lt_corner(8, 8, 0, 0);
    const MtRect rt_corner(mMapSize - 8, 8, mMapSize, 0);
    const MtRect lb_corner(8, mMapSize - 8, 0, mMapSize);
    const MtRect rb_corner(mMapSize - 8, mMapSize - 8, mMapSize, mMapSize);
    
    pdraw->setRenderTarget(mpTempMap->mpRTView[0], nullptr, 0, 0);
    pdraw->setTexture(0xaf34338u, mpDepthMap);
    MtSize sz(mMapSize * 3, mMapSize * 2);
    uFilter::copyRegion(pdraw, sz, sz, sz);
    
    pdraw->setRenderTarget(mpDepthMap->mpRTView[0], nullptr, 0, 0);
    pdraw->setTexture(0xaf34338u, mpTempMap);
    pdraw->setViewport(MtRect(0, 0, mMapSize * 3, mMapSize * 2));
    pdraw->setInputLayout(0xabee5001u, 0);
    pdraw->setPrimitiveTopology(nDraw::PT_TRIANGLELIST);
    
    pdraw->beginDraw();
    VERTEX* vertices = static_cast<VERTEX*>(pdraw->drawUP(288, sizeof(VERTEX)));
    if (vertices != nullptr) {
        for (u32 i = 0; i < 6; i++) {
            MtPoint lt((i % 3) * mMapSize, (i / 3) * mMapSize);
            makeMarginVertices(&vertices[0], left + lt, left_face[i]);
            makeMarginVertices(&vertices[6], right + lt, right_face[i]);
            makeMarginVertices(&vertices[12], top + lt, upper_face[i]);
            makeMarginVertices(&vertices[18], bottom + lt, lower_face[i]);
            makeCornerMarginVertices(&vertices[24], lt_corner + lt, lt_face[i][0], lt_face[i][1]);
            makeCornerMarginVertices(&vertices[30], rt_corner + lt, rt_face[i][0], rt_face[i][1]);
            makeCornerMarginVertices(&vertices[36], lb_corner + lt, lb_face[i][0], lb_face[i][1]);
            makeCornerMarginVertices(&vertices[42], rb_corner + lt, rb_face[i][0], rb_face[i][1]);
            vertices += 48;
        }
    }
    pdraw->endDraw();
    
    pdraw->endBranch();
}

void uPointShadow::drawCubeBlur(cDraw* pdraw) {
    pdraw->setDrawPass(nDraw::PASS_SUBSCENE, false);
    pdraw->setDrawPriority(3);
    pdraw->beginBranch(mShadowGroup == 0 ? nDraw::MODE_SHADOW0_CAST : nDraw::MODE_SHADOW1_CAST, "ShadowCubeBlur");
    pdraw->setDrawPass(nDraw::PASS_FILTER, false);
    pdraw->setDrawPriority(1);
    pdraw->setTechnique(0x94385b33u, 0, 0);
    pdraw->setDepthStencilState(0x1b8u, 0);
    pdraw->setRasterizerState(0x1c1u);
    pdraw->setBlendState(0x4d2c8185u, MtColor::White);
    pdraw->setRenderTarget(mpTempMap->mpRTView[0], nullptr, 0, 0);
    pdraw->setTexture(0xaf34338u, mpDepthMap);
    for (u32 i = 0; i < 6; i++) {
        f32 l = static_cast<f32>(i % 3) / 3.0f;
        f32 t = static_cast<f32>(i / 3) * 0.5f;
        f32 r = static_cast<f32>(i % 3 + 1) / 3.0f;
        f32 b = static_cast<f32>(i / 3 + 1) * 0.5f;
        MtRect rgn((i % 3) * mMapSize, (i / 3) * mMapSize, (i % 3) * mMapSize + mMapSize, (i / 3) * mMapSize + mMapSize);
        setupBlurConstant(pdraw, mMapSize * 3, MtVector4(l, t, 0.0f, 0.0f), MtVector4(r, b, 0.0f, 0.0f));
        pdraw->setSamplerState(0x80au, 0x881e880du);
        uFilter::copyRegion(pdraw, rgn, rgn, MtSize(mMapSize * 3, mMapSize * 2));
    }
    pdraw->setRenderTarget(mpDepthMap->mpRTView[0], nullptr, 0, 0);
    pdraw->setTexture(0xaf34338u, mpTempMap);
    for (u32 i = 0; i < 6; i++) {
        f32 l = static_cast<f32>(i % 3) / 3.0f;
        f32 t = static_cast<f32>(i / 3) * 0.5f;
        f32 r = static_cast<f32>(i % 3 + 1) / 3.0f;
        f32 b = static_cast<f32>(i / 3 + 1) * 0.5f;
        MtRect rgn((i % 3) * mMapSize, (i / 3) * mMapSize, (i % 3) * mMapSize + mMapSize, (i / 3) * mMapSize + mMapSize);
        setupBlurConstant(pdraw, mMapSize * 2, MtVector4(l, t, 0.0f, 0.0f), MtVector4(r, b, 0.0f, 0.0f));
        pdraw->setSamplerState(0x80au, 0x7bc8b80eu);
        uFilter::copyRegion(pdraw, rgn, rgn, MtSize(mMapSize * 3, mMapSize * 2));
    }
    pdraw->endBranch();
}

void uPointShadow::makeMarginVertices(void* vertices, const MtRect& pos, const MtRect& tex) {
    f32 iw = 1.0f / (mMapSize * 3.0f);
    f32 ih = 1.0f / (mMapSize * 2.0f);
    f32 u0 = iw * tex.l;
    f32 u1 = iw * tex.r;
    f32 v0 = ih * tex.t;
    f32 v1 = ih * tex.b;
    f32 l = iw * (pos.l * 2.0f) - 1.0f;
    f32 t = ih * (pos.t * 2.0f) - 1.0f;
    f32 r = iw * (pos.r * 2.0f) - 1.0f;
    f32 b = ih * (pos.b * 2.0f) - 1.0f;
    VERTEX* pv = static_cast<VERTEX*>(vertices);
    if (abs(pos.r - pos.l) == abs(tex.r - tex.l)) {
        pv[0].pos = MtFloat2(l, -t); pv[0].uv = MtFloat2(u0, v0);
        pv[1].pos = MtFloat2(r, -t); pv[1].uv = MtFloat2(u1, v0);
        pv[2].pos = MtFloat2(l, -b); pv[2].uv = MtFloat2(u0, v1);
        pv[3].pos = MtFloat2(r, -t); pv[3].uv = MtFloat2(u1, v0);
        pv[4].pos = MtFloat2(l, -b); pv[4].uv = MtFloat2(u0, v1);
        pv[5].pos = MtFloat2(r, -b); pv[5].uv = MtFloat2(u1, v1);
    } else {
        pv[0].pos = MtFloat2(l, -t); pv[0].uv = MtFloat2(u0, v0);
        pv[1].pos = MtFloat2(r, -t); pv[1].uv = MtFloat2(u0, v1);
        pv[2].pos = MtFloat2(l, -b); pv[2].uv = MtFloat2(u1, v0);
        pv[3].pos = MtFloat2(r, -t); pv[3].uv = MtFloat2(u0, v1);
        pv[4].pos = MtFloat2(l, -b); pv[4].uv = MtFloat2(u1, v0);
        pv[5].pos = MtFloat2(r, -b); pv[5].uv = MtFloat2(u1, v1);
    }
}

void uPointShadow::createShadowMap() {
    if (!mInitialized || mStandBy || mManagedType == MANAGED_TYPE_ALLOCATION_CULLING) {
        return;
    }
    
    mCacheCounter = 0;
    mValidShadowMapCache = false;
    
    u32 rt_offset = 0;
    u32 ds_offset = 0;
    u32 rt_offset_scratch = 0;
    u32 ds_offset_scratch = 0;
    
    allocateShadowMap(mShadowMapType, mMapSize, &mpDepthMap, &mpTempMap,
                      &mpDepthStencil, false, mSharedTexture, rt_offset, ds_offset,
                      false, rt_offset_scratch, ds_offset_scratch);
    
    if (mShadowMapCacheEnable) {
        allocateShadowMap(mShadowMapType, mMapSize, &mpDepthMapCache, nullptr,
                          &mpDepthStencilCache, true, mSharedTexture, rt_offset, ds_offset,
                          false, rt_offset_scratch, ds_offset_scratch);
    }
}

void uPointShadow::allocateShadowMap(u32 shadowMapType, u32 mapSize, nDraw::Texture* * depthMap, nDraw::Texture* * tempMap, nDraw::Texture* * depthStencil, bool cache, sShadow::SharedTexture& sharedTexture, u32& rt_offset, u32& ds_offset, bool scratch, u32& rtOffsetScratch, u32& dsOffsetScratch) {
    MT_CTSTR name = uPointShadow::DTI.getName();
    u32 ml = 1;
    if (shadowMapType == SHADOW_VARIANCE_MAP) {
        u32 misc = 0xc0e000;
        if (depthMap != nullptr) {
            *depthMap = new (16u) nDraw::Texture(mapSize * 3, mapSize * 2, ml, 1, nDraw::FORMAT_R16G16_UNORM, nDraw::USAGE_RENDERTARGET, misc, sharedTexture.mRenderTarget, rt_offset, nullptr, nDraw::TEXMEMORY_VRAM);
        }
        if (tempMap != nullptr) {
            if (!scratch) {
                *tempMap = new (16u) nDraw::Texture(name, "TempTexture", mapSize * 3, mapSize * 2, ml, 1, nDraw::FORMAT_R16G16_UNORM, nDraw::USAGE_RENDERTARGET, misc, nDraw::TEXMEMORY_VRAM);
            } else {
                *tempMap = new (16u) nDraw::Texture(mapSize * 3, mapSize * 2, ml, 1, nDraw::FORMAT_R16G16_UNORM, nDraw::USAGE_RENDERTARGET, misc, sharedTexture.mRenderTarget, rtOffsetScratch, nullptr, nDraw::TEXMEMORY_VRAM);
            }
        }
    } else {
        if (depthMap != nullptr) {
            *depthMap = new (16u) nDraw::Texture(mapSize * 3, mapSize * 2, ml, 1, nDraw::FORMAT_R32_FLOAT, nDraw::USAGE_RENDERTARGET, 0, sharedTexture.mRenderTarget, rt_offset, nullptr, nDraw::TEXMEMORY_VRAM);
        }
        if (tempMap != nullptr) {
            if (!scratch) {
                *tempMap = new (16u) nDraw::Texture(name, "TempTexture", mapSize * 3, mapSize * 2, ml, 1, nDraw::FORMAT_R32_FLOAT, nDraw::USAGE_RENDERTARGET, 0, nDraw::TEXMEMORY_VRAM);
            } else {
                *tempMap = new (16u) nDraw::Texture(mapSize * 3, mapSize * 2, ml, 1, nDraw::FORMAT_R32_FLOAT, nDraw::USAGE_RENDERTARGET, 0, sharedTexture.mRenderTarget, rtOffsetScratch, nullptr, nDraw::TEXMEMORY_VRAM);
            }
        }
    }
    if (depthStencil != nullptr) {
        if (cache) {
            *depthStencil = new (16u) nDraw::Texture(mapSize * 3, mapSize * 2, ml, 1, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 0x80, sharedTexture.mDepthStencil, ds_offset, nullptr, nDraw::TEXMEMORY_VRAM);
        } else if (scratch) {
            *depthStencil = new (16u) nDraw::Texture(mapSize * 3, mapSize * 2, ml, 1, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 0, sharedTexture.mDepthStencil, dsOffsetScratch, nullptr, nDraw::TEXMEMORY_VRAM);
        } else {
            *depthStencil = new (16u) nDraw::Texture(name, "DepthStencil", mapSize * 3, mapSize * 2, ml, 1, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 0, nDraw::TEXMEMORY_VRAM);
        }
    }
}

void uPointShadow::releaseShadowMapSub() {
    if (mSharedTexture.mRenderTarget != nullptr) {
        mSharedTexture.mRenderTarget->release();
        mSharedTexture.mRenderTarget = nullptr;
    }
    if (mSharedTexture.mDepthStencil == nullptr) {
        return;
    }
    mSharedTexture.mDepthStencil->release();
    mSharedTexture.mDepthStencil = nullptr;
}

bool uPointShadow::getBoundingVolume(cConvexBoundingVolume* * volume) const {
    if (mManagedType != 0 && volume != nullptr) {
        cSphereVolume* v = const_cast<cSphereVolume*>(&mVolume);
        *volume = v;
        return true;
    }
    return false;
}

void uPointShadow::beginBranchCaster(cDraw* pdraw, uShadow::ShadowMap& shadowMap) {
    nDraw::DRAW_MODE drawmode = mShadowGroup != 0 ? nDraw::MODE_SHADOW1_CAST : nDraw::MODE_SHADOW0_CAST;
    u32 andMask = 0;
    u32 equalMask = 0;
    switch (shadowMap.drawMode) {
    case uShadow::ShadowMap::DrawModeStaticOnly:
        andMask = drawmode | nDraw::MODE_STATIC_SHADOW;
        equalMask = drawmode | nDraw::MODE_STATIC_SHADOW;
        break;
    case uShadow::ShadowMap::DrawModeDynamicOnly:
        andMask = drawmode | nDraw::MODE_STATIC_SHADOW;
        equalMask = drawmode;
        break;
    }
    pdraw->beginBranch(drawmode, "ShadowCast");
    pdraw->mContext.drawmask_and = andMask;
    pdraw->mContext.drawmask_equal = equalMask;
}

bool uPointShadow::checkValidShadowMapCacheSub() {
    bool valid = true;
    if (mRangeOBBCache.coord.m[0].x != mRangeOBB.coord.m[0].x ||
        mRangeOBBCache.coord.m[0].y != mRangeOBB.coord.m[0].y ||
        mRangeOBBCache.coord.m[0].z != mRangeOBB.coord.m[0].z ||
        mRangeOBBCache.coord.m[0].w != mRangeOBB.coord.m[0].w ||
        mRangeOBBCache.coord.m[1].x != mRangeOBB.coord.m[1].x ||
        mRangeOBBCache.coord.m[1].y != mRangeOBB.coord.m[1].y ||
        mRangeOBBCache.coord.m[1].z != mRangeOBB.coord.m[1].z ||
        mRangeOBBCache.coord.m[1].w != mRangeOBB.coord.m[1].w ||
        mRangeOBBCache.coord.m[2].x != mRangeOBB.coord.m[2].x ||
        mRangeOBBCache.coord.m[2].y != mRangeOBB.coord.m[2].y ||
        mRangeOBBCache.coord.m[2].z != mRangeOBB.coord.m[2].z ||
        mRangeOBBCache.coord.m[2].w != mRangeOBB.coord.m[2].w ||
        mRangeOBBCache.coord.m[3].x != mRangeOBB.coord.m[3].x ||
        mRangeOBBCache.coord.m[3].y != mRangeOBB.coord.m[3].y ||
        mRangeOBBCache.coord.m[3].z != mRangeOBB.coord.m[3].z ||
        mRangeOBBCache.coord.m[3].w != mRangeOBB.coord.m[3].w ||
        mRangeOBBCache.extent != mRangeOBB.extent) {
        mRangeOBBCache = mRangeOBB;
        valid = false;
    }
    if (!mLightPosCache.isNearEqual(mLightPos, MtVector3::Epsilon)) {
        mLightPosCache = mLightPos;
        valid = false;
    }
    return valid;
}

const MtDTI& uShadow::cHardwareDispCtrlShadow::getDTI() const {
    return uShadow::cHardwareDispCtrlShadow::DTI;
}

const MtDTI& uSpotShadow::getDTI() const {
    return uSpotShadow::DTI;
}

void uShadow::getDrawUnitState(u32& type, u32& priority) const {
    type = 4;
    priority = 0;
}

cUnit::cHardwareDispCtrl* uShadow::createHardwareDispCtrl() {
    return new (16u) cHardwareDispCtrlShadow(this);
}

bool uShadow::isShadowed(const MtSphere& boundary) const {
    return true;
}

bool uShadow::getLimitRangeOBB(MtOBB* obb) const {
    return false;
}

bool uSpotShadow::isShadowed(const MtSphere& boundary) const {
    return MtCollision::intersect(getBoundingSphere(), boundary);
}

void uSpotShadow::setLimitRangeOBB(const MtOBB& obb) {
    mRangeOBB.extent.x = obb.extent.x;
    mRangeOBB.extent.y = obb.extent.y;
    mRangeOBB.extent.z = obb.extent.z;
    mRangeOBB.extent.pad_ = 0.0f;
    mRangeOBB.coord.m[0].x = obb.coord.m[0].x;
    mRangeOBB.coord.m[0].y = obb.coord.m[0].y;
    mRangeOBB.coord.m[0].z = obb.coord.m[0].z;
    mRangeOBB.coord.m[0].w = obb.coord.m[0].w;
    mRangeOBB.coord.m[1] = obb.coord.m[1];
    mRangeOBB.coord.m[2] = obb.coord.m[2];
    mRangeOBB.coord.m[3] = obb.coord.m[3];
}

const MtDTI& uPointShadow::getDTI() const {
    return uPointShadow::DTI;
}

bool uPointShadow::isShadowed(const MtSphere& boundary) const {
    return MtCollision::intersect(getBoundingSphere(), boundary);
}

void uPointShadow::setLimitRangeOBB(const MtOBB& obb) {
    mRangeOBB.extent.x = obb.extent.x;
    mRangeOBB.extent.y = obb.extent.y;
    mRangeOBB.extent.z = obb.extent.z;
    mRangeOBB.extent.pad_ = 0.0f;
    mRangeOBB.coord.m[0].x = obb.coord.m[0].x;
    mRangeOBB.coord.m[0].y = obb.coord.m[0].y;
    mRangeOBB.coord.m[0].z = obb.coord.m[0].z;
    mRangeOBB.coord.m[0].w = obb.coord.m[0].w;
    mRangeOBB.coord.m[1] = obb.coord.m[1];
    mRangeOBB.coord.m[2] = obb.coord.m[2];
    mRangeOBB.coord.m[3] = obb.coord.m[3];
}

MtVector3 uPointShadow::getLightPos(uPointLight* pLight) {
    return pLight->mWPos;
}

const MtDTI& uShadow::getDTI() const {
    return uShadow::DTI;
}

MtSphere uShadow::getBoundingSphere() const {
    return MtSphere(MtVector3::Zero, 0.0f);
}

bool uShadow::getBoundingVolume(cConvexBoundingVolume* * volume) const {
    return false;
}

bool uShadow::checkValidShadowMapCacheSub() {
    return true;
}

const MtDTI& uLightSpaceShadow::getDTI() const {
    return uLightSpaceShadow::DTI;
}

const MtDTI& uStableShadow::getDTI() const {
    return uStableShadow::DTI;
}

const MtDTI& uUniformShadow::getDTI() const {
    return uUniformShadow::DTI;
}

inline uShadow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShadow::MyDTI uShadow::DTI("uShadow", &::cUnit::DTI, 432ul, 0u, 1u);

inline uShadow::cHardwareDispCtrlShadow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShadow::cHardwareDispCtrlShadow::MyDTI uShadow::cHardwareDispCtrlShadow::DTI("uShadow::cHardwareDispCtrlShadow", &::cUnit::cHardwareDispCtrl::DTI, 32ul, 0u, 0u);

inline uLightSpaceShadow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uLightSpaceShadow::MyDTI uLightSpaceShadow::DTI("uLightSpaceShadow", &::uShadow::DTI, 480ul, 0u, 0u);

inline uStableShadow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uStableShadow::MyDTI uStableShadow::DTI("uStableShadow", &::uShadow::DTI, 480ul, 0u, 0u);

inline uUniformShadow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uUniformShadow::MyDTI uUniformShadow::DTI("uUniformShadow", &::uShadow::DTI, 448ul, 0u, 0u);

inline uSpotShadow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSpotShadow::MyDTI uSpotShadow::DTI("uSpotShadow", &::uShadow::DTI, 896ul, 0u, 0u);

inline uPointShadow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uPointShadow::MyDTI uPointShadow::DTI("uPointShadow", &::uShadow::DTI, 752ul, 0u, 0u);

inline void* uLightSpaceShadow::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uLightSpaceShadow::DTI.::MtDTI::getID());
}

inline void uPointShadow::makeCornerMarginVertices(void* vertices, const MtRect& pos, const MtPoint& t0, const MtPoint& t1) {
    f32 iw = 1.0f / (mMapSize * 3.0f);
    f32 ih = 1.0f / (mMapSize * 2.0f);
    f32 u0 = iw * t0.x;
    f32 u1 = iw * t1.x;
    f32 uc = (u0 + u1) * 0.5f;
    f32 v0 = ih * t0.y;
    f32 v1 = ih * t1.y;
    f32 vc = (v0 + v1) * 0.5f;
    f32 l = iw * (pos.l * 2.0f) - 1.0f;
    f32 t = ih * (pos.t * 2.0f) - 1.0f;
    f32 r = iw * (pos.r * 2.0f) - 1.0f;
    f32 b = ih * (pos.b * 2.0f) - 1.0f;
    VERTEX* pv = static_cast<VERTEX*>(vertices);
    pv[0].pos = MtFloat2(l, -t); pv[0].uv = MtFloat2(u0, v0);
    pv[1].pos = MtFloat2(r, -t); pv[1].uv = MtFloat2(uc, vc);
    pv[2].pos = MtFloat2(l, -b); pv[2].uv = MtFloat2(uc, vc);
    pv[3].pos = MtFloat2(r, -t); pv[3].uv = MtFloat2(uc, vc);
    pv[4].pos = MtFloat2(l, -b); pv[4].uv = MtFloat2(uc, vc);
    pv[5].pos = MtFloat2(r, -b); pv[5].uv = MtFloat2(u1, v1);
}

inline void uShadow::releaseShadowMap() {
    if (mpDepthMap != nullptr) {
        mpDepthMap->release();
        mpDepthMap = nullptr;
    }
    if (mpTempMap != nullptr) {
        mpTempMap->release();
        mpTempMap = nullptr;
    }
    if (mpDepthTempMap != nullptr) {
        mpDepthTempMap->release();
        mpDepthTempMap = nullptr;
    }
    if (mpDepthStencil != nullptr) {
        mpDepthStencil->release();
        mpDepthStencil = nullptr;
    }
    if (mpDepthMapCache != nullptr) {
        mpDepthMapCache->release();
        mpDepthMapCache = nullptr;
    }
    if (mpDepthStencilCache != nullptr) {
        mpDepthStencilCache->release();
        mpDepthStencilCache = nullptr;
    }
    releaseShadowMapSub();
}

inline void uShadow::setupTargetLightLimitRange(uLight* light) {
    if (light != nullptr) {
        MtOBB obb;
        if (light->getLimitRangeOBB(&obb)) {
            setLimitRangeEnable((light->getAttr() & 0x80u) != 0);
            setLimitRangeOBB(obb);
        } else {
            setLimitRangeEnable(false);
        }
    }
}

inline void* uStableShadow::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uStableShadow::DTI.::MtDTI::getID());
}

inline void* uUniformShadow::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uUniformShadow::DTI.::MtDTI::getID());
}

inline uUniformShadow::uUniformShadow() {
    mShadowType = SHADOW_TYPE_UNIFORM;
    mLightDir = MtVector3::AxisY;
}

