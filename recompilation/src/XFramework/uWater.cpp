// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <ymath.h>
#include "uWater.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cSwing.h"
#include "cUnit.h"
#include "nDrawBuffer.h"
#include "nDrawConstantTable.h"
#include "nDrawIndexBuffer.h"
#include "nDrawResource.h"
#include "nDrawScene.h"
#include "nDrawTexture.h"
#include "nDrawVertexBuffer.h"
#include "nGUI.h"
#include "rEffectAnim.h"
#include "rModel.h"
#include "rTexture.h"
#include "sCamera.h"
#include "sRender.h"
#include "sResource.h"
#include "sScene.h"
#include "sUnit.h"
#include "uCamera.h"
#include "uFilter.h"
#include "uShadow.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uWater::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uWater::MyDTI uWater::DTI("uWater", &::cUnit::DTI, 1088ul, 0u, 0u);

void uWater::Animation::move(f32 delta_time) {
    if (mpAnimation != nullptr) {
        mAnim.setPatSpeedEx(delta_time * mPatternSpeed);
        if (!mAnim.move()) {
            mpAnimation->release();
            mpAnimation = nullptr;
            return;
        }
        mPos.x += mVelocity.x * delta_time;
        mPos.y += mVelocity.y * delta_time;
        mSize.x += mScaling.x * delta_time;
        mSize.y += mScaling.y * delta_time;
        mSize.z += mScaling.z * delta_time;
        mSize = MtVector3::Zero.maximize(mSize);
    }
}

MtObject* uWater::MyDTI::newInstance() const {
    return new (16u) uWater;
}

void uWater::usage() {
}

uWater::uWater() {
    setDrawMode(1);
    mWmat = MtMatrix::Identity;
    mPos = MtVector3::Zero;
    mAngle = MtVector3::Zero;
    mScale = MtVector3::One;
    mBoundingBox = MtAABB::Empty;
    mWaveDir = MtVector4(0.0f, 0.0f, 0.0f, 0.0f);
    mWaveHeight = MtVector4(20.0f, 0.0f, 0.0f, 0.0f);
    mWaveSpeed = MtVector4(0.1f, 0.1f, 0.1f, 0.1f);
    mWavePhase = MtVector4::Zero;
    mWaveScale = MtVector4(1000.0f, 1.0f, 1.0f, 1.0f);
    mRippleCenter = MtVector3::Zero;
    mRippleHeight = 64.0f;
    mRippleScale = 5000.0f;
    mRippleDetailScale = 1.0f;
    mDetailHeight = 1.0f;
    mDetailPhase.x = 0.0f;
    mDetailPhase.y = 0.0f;
    mDetailSpeed.x = 0.0f;
    mDetailSpeed.y = 0.0f;
    mDetailScale = 100.0f;
    mDetailHeight2 = 0.33f;
    mDetailPhase2.x = 0.0f;
    mDetailPhase2.y = 0.0f;
    mDetailSpeed2.x = 0.0f;
    mDetailSpeed2.y = 0.0f;
    mDetailScale2 = 77.0f;
    mDetailCoordinate = DC_WORLD;
    mWaterMaskEnable = true;
    mpBubbleMaskTexture = nullptr;
    mpBubbleTexture2 = nullptr;
    mpBubbleTexture = nullptr;
    mpRippleAnimationTexture = nullptr;
    mpCausticsTexture = nullptr;
    mpEnvMap = nullptr;
    mpDetailMap2 = nullptr;
    mpDetailMap = nullptr;
    mpModel = nullptr;
    mpRefractionMap = nullptr;
    mpReflectionMap = nullptr;
    mpTempShadowCopyMap = nullptr;
    mpTempCascadeShadowMap = nullptr;
    mpTempShadowMap = nullptr;
    mpShadowDepthMap = nullptr;
    mpShadowMap = nullptr;
    mpWaterDepth = nullptr;
    mpDepthStencil = nullptr;
    mpFilterTempMap = nullptr;
    mpMeshIndex = nullptr;
    mpMeshVertex = nullptr;
    mMeshDivX = 10;
    mMeshDivZ = 10;
    mpRippleHeightMap = nullptr;
    mpRippleMap = nullptr;
    mPlace = 0;
    mAutoFog = true;
    mShadowReceiveEnable = false;
    mDynamicReflectionEnable = false;
    mDynamicRefractionEnable = false;
    mRippleEnable = false;
    mBubbleEnable = false;
    mReflectionClipOffset = 0.0f;
    mRefractionClipOffset = 0.0f;
    mBubbleMode = BM_DEPTH;
    mBubbleCoordinate = BC_WORLD;
    mAboveCausticsEnable = false;
    mBelowCausticsEnable = false;
    mVolumeBlendEnable = true;
    mResolution = NORMAL;
    mBlurEnable = false;
    mBlurDispersion = 5.0f;
    mRippleMapSize = 512;
    mFluctuationStart = 0.0f;
    mFluctuationEnd = 0.0001f;
    mReflectionScale = 0.0f;
    mRefractionScale = 0.0f;
    mFluctuationBase = 16.0f;
    mAboveFresnelExp = 0.87f;
    mAboveFresnelBias = 0.0f;
    mAboveFresnelFactor = 1.0f;
    mBelowFresnelExp = 0.87f;
    mBelowFresnelBias = 0.0f;
    mBelowFresnelFactor = 1.0f;
    mReflectionColor.rgba = 0xffffffffu;
    mWaterFogColor.rgba = 0xfffff59au;
    mWaterFogStart = 0.0f;
    mWaterFogEnd = 1000.0f;
    mAirFogColor.rgba = 0xff808080u;
    mAirFogStart = 100000.0f;
    mAirFogEnd = 150000.0f;
    mShadowFogColor.rgba = 0xff807b4du;
    mAboveCausticsColor = MtVector4(1.0f, 1.0f, 1.0f, 1.0f);
    mAboveCausticsDir = MtVector3::AxisY;
    mAboveCausticsRange = 1000.0f;
    mAboveCausticsScale = 100.0f;
    mAboveCausticsIncStart = 0.0f;
    mAboveCausticsIncEnd = 50.0f;
    mAboveCausticsDecStart = 1000.0f;
    mAboveCausticsDecEnd = 1500.0f;
    mBelowCausticsColor = MtVector4(1.0f, 1.0f, 1.0f, 1.0f);
    mBelowCausticsDir = -MtVector3::AxisY;
    mBelowCausticsRange = 1000.0f;
    mBelowCausticsScale = 100.0f;
    mBelowCausticsIncStart = 0.0f;
    mBelowCausticsIncEnd = 50.0f;
    mBelowCausticsDecStart = 1000.0f;
    mBelowCausticsDecEnd = 1500.0f;
    mRippleNum = 0;
    mRippleProjectionMode = RP_FRUSTUM;
    mpRippleIndexBuffer = nullptr;
    mpRippleVertexBuffer = nullptr;
    mpRippleList = nullptr;
    mBubbleScale = MtFloat2(100.0f, 500.0f);
    mBubblePhase = MtFloat2(100.0f, 100.0f);
    mBubbleStart = 0.0f;
    mBubbleEnd = 50.0f;
    mLightingEnable = false;
    mMaxLightNum = 8;
    mLightGroup = 1;
    mLightSpecularShininess = 100.0f;
    mWindEnable = false;
    mMaxWindNum = 0;
    mOceanWaveEnable = false;
    mOceanWaveFactor = -0.3666667f;
    mpTestAnimation = nullptr;
    mpWaveNormal = nullptr;
    mpWavePosition = nullptr;
    setBubbleOffset(MtVector2::Zero);
    setBubbleOffsetSpeed(MtVector2::Zero);
    setMaskingBubbleOffset(MtVector2::Zero);
    setMaskingBubbleOffsetSpeed(MtVector2::Zero);
    setBubbleMaskThreshold(0.0f);
    mBubbleMaskBlendFactor = 0.985f;
    mBubbleMaskScale = 5000.0f;
    mBubbleMaskOffset = 0.0f;
    mBubbleDir = MtVector3::AxisX;
    mBubbleMapEnable = false;
    memset(mpWaveSurface, 0, sizeof(mpWaveSurface));
}

void uWater::setBubbleOffset(const MtVector2& value) {
    mBubbleOffset.x = value.x;
    mBubbleOffset.y = value.y;
}

void uWater::setBubbleOffsetSpeed(const MtVector2& value) {
    mBubbleOffsetSpeed.x = value.x;
    mBubbleOffsetSpeed.y = value.y;
}

void uWater::setMaskingBubbleOffset(const MtVector2& value) {
    mBubbleOffset.z = value.x;
    mBubbleOffset.w = value.y;
}

void uWater::setMaskingBubbleOffsetSpeed(const MtVector2& value) {
    mBubbleOffsetSpeed.z = value.x;
    mBubbleOffsetSpeed.w = value.y;
}

void uWater::setBubbleMaskThreshold(f32 value) {
    mBubbleMaskThreshold = value;
    if (value >= 0.9999f) {
        mBubbleMaskThresholdParam.x = 0.0f;
        mBubbleMaskThresholdParam.y = 1.0f;
    } else {
        mBubbleMaskThresholdParam.x = (-value) / (1.0f - value);
        mBubbleMaskThresholdParam.y = 1.0f / (1.0f - value);
    }
}

uWater::~uWater() {
    if (mpModel != nullptr) {
        mpModel->release();
        mpModel = nullptr;
    }
    if (mpDetailMap != nullptr) {
        mpDetailMap->release();
        mpDetailMap = nullptr;
    }
    if (mpDetailMap2 != nullptr) {
        mpDetailMap2->release();
        mpDetailMap2 = nullptr;
    }
    if (mpEnvMap != nullptr) {
        mpEnvMap->release();
        mpEnvMap = nullptr;
    }
    if (mpCausticsTexture != nullptr) {
        mpCausticsTexture->release();
        mpCausticsTexture = nullptr;
    }
    if (mpRippleAnimationTexture != nullptr) {
        mpRippleAnimationTexture->release();
        mpRippleAnimationTexture = nullptr;
    }
    if (mpBubbleTexture != nullptr) {
        mpBubbleTexture->release();
        mpBubbleTexture = nullptr;
    }
    if (mpBubbleTexture2 != nullptr) {
        mpBubbleTexture2->release();
        mpBubbleTexture2 = nullptr;
    }
    if (mpBubbleMaskTexture != nullptr) {
        mpBubbleMaskTexture->release();
        mpBubbleMaskTexture = nullptr;
    }
    if (mpReflectionMap != nullptr) {
        mpReflectionMap->release();
        mpReflectionMap = nullptr;
    }
    if (mpRippleMap != nullptr) {
        mpRippleMap->release();
        mpRippleMap = nullptr;
    }
    if (mpRippleHeightMap != nullptr) {
        mpRippleHeightMap->release();
        mpRippleHeightMap = nullptr;
    }
    if (mpRefractionMap != nullptr) {
        mpRefractionMap->release();
        mpRefractionMap = nullptr;
    }
    if (mpShadowMap != nullptr) {
        mpShadowMap->release();
        mpShadowMap = nullptr;
    }
    if (mpShadowDepthMap != nullptr) {
        mpShadowDepthMap->release();
        mpShadowDepthMap = nullptr;
    }
    if (mpTempShadowMap != nullptr) {
        mpTempShadowMap->release();
        mpTempShadowMap = nullptr;
    }
    if (mpTempCascadeShadowMap != nullptr) {
        mpTempCascadeShadowMap->release();
        mpTempCascadeShadowMap = nullptr;
    }
    if (mpTempShadowCopyMap != nullptr) {
        mpTempShadowCopyMap->release();
        mpTempShadowCopyMap = nullptr;
    }
    if (mpDepthStencil != nullptr) {
        mpDepthStencil->release();
        mpDepthStencil = nullptr;
    }
    if (mpWaterDepth != nullptr) {
        mpWaterDepth->release();
        mpWaterDepth = nullptr;
    }
    if (mpFilterTempMap != nullptr) {
        mpFilterTempMap->release();
        mpFilterTempMap = nullptr;
    }
    delete[] mpRippleList;
    ::MtMemoryAllocator::getAllocator(::uWater::DTI)->memFree(mpRippleVertexBuffer);
    ::MtMemoryAllocator::getAllocator(::uWater::DTI)->memFree(mpRippleIndexBuffer);
    if (mpMeshVertex != nullptr) {
        mpMeshVertex->release();
        mpMeshVertex = nullptr;
    }
    if (mpMeshIndex != nullptr) {
        mpMeshIndex->release();
        mpMeshIndex = nullptr;
    }
    if (mpTestAnimation != nullptr) {
        mpTestAnimation->release();
        mpTestAnimation = nullptr;
    }
    if (mpWaveSurface[0] != nullptr) {
        mpWaveSurface[0]->release();
        mpWaveSurface[0] = nullptr;
    }
    if (mpWaveSurface[1] != nullptr) {
        mpWaveSurface[1]->release();
        mpWaveSurface[1] = nullptr;
    }
}

void uWater::setup() {
    if (mpEnvMap == nullptr) {
        mpEnvMap = static_cast<rTexture*>((sResource::mpInstance)->create(rTexture::DTI, "system\\texture\\DefaultCube_CM", 1u));
    }
    if (mpModel == nullptr) {
        createMesh();
    }
}

void uWater::createMesh() {
    if (mpMeshVertex) {
        mpMeshVertex->release();
        mpMeshVertex = nullptr;
    }
    if (mpMeshIndex) {
        mpMeshIndex->release();
        mpMeshIndex = nullptr;
    }
    struct vertex_data {
        MtFloat3 pos;
        s16 u;
        s16 v;
    };
    mpMeshVertex = new (16u) nDraw::VertexBuffer(sizeof(vertex_data) * (mMeshDivX + 2) * (mMeshDivZ + 2), nDraw::USAGE_DEFAULT, nullptr);
    vertex_data* pv = static_cast<vertex_data*>(mpMeshVertex->map(nDraw::MAP_WRITE));
    for (u32 z = 0; z < mMeshDivZ + 2; z++) {
        for (u32 x = 0; x < mMeshDivX + 2; x++) {
            pv->pos.x = x * 1000.0f / (mMeshDivX + 1) - 500.0f;
            pv->pos.y = 0.0f;
            pv->pos.z = z * 1000.0f / (mMeshDivZ + 1) - 500.0f;
            pv->u = static_cast<s16>(x * 0x7fff / (mMeshDivX + 1));
            pv->v = static_cast<s16>(z * 0x7fff / (mMeshDivZ + 1));
            pv++;
        }
    }
    mpMeshVertex->unmap();
    mpMeshIndex = new (16u) nDraw::IndexBuffer(sizeof(u16) * ((mMeshDivX + 2) * 2 + 2) * (mMeshDivZ + 1), nDraw::USAGE_DEFAULT, nullptr);
    u16* pi = static_cast<u16*>(mpMeshIndex->map(nDraw::MAP_WRITE));
    for (u32 z = 0; z < mMeshDivZ + 1; z++) {
        u32 index0 = (mMeshDivX + 2) * z;
        u32 index1 = (mMeshDivX + 2) * (z + 1);
        u32 x = 0;
        for (; x < mMeshDivX + 2; x++, index0++, index1++) {
            *pi++ = index0;
            *pi++ = index1;
        }
        *pi++ = index1 - 1;
        *pi++ = (mMeshDivX + 2) * (z + 1);
    }
    mpMeshIndex->unmap();
}

MtUI* uWater::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uWater::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mDynamicReflection", reinterpret_cast<MT_MFUNC>(&::uWater::getReflectionEnable), reinterpret_cast<MT_MFUNC>(&::uWater::setReflectionEnable), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mDynamicRefraction", reinterpret_cast<MT_MFUNC>(&::uWater::getRefractionEnable), reinterpret_cast<MT_MFUNC>(&::uWater::setRefractionEnable), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mRippleEnable", reinterpret_cast<MT_MFUNC>(&::uWater::getRippleEnable), reinterpret_cast<MT_MFUNC>(&::uWater::setRippleEnable), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mBubbleEnable", &mBubbleEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAboveCausticsEnable", &mAboveCausticsEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBelowCausticsEnable", &mBelowCausticsEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mShadowReceiveEnable", reinterpret_cast<MT_MFUNC>(&::uWater::getShadowReceiveEnable), reinterpret_cast<MT_MFUNC>(&::uWater::setShadowReceiveEnable), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mResolution", reinterpret_cast<MT_MFUNC>(&::uWater::getResolution), reinterpret_cast<MT_MFUNC>(&::uWater::setResolution), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mBlurEnable", &mBlurEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlurDispersion", &mBlurDispersion, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mRippleMapSize", reinterpret_cast<MT_MFUNC>(&::uWater::getRippleMapSize), reinterpret_cast<MT_MFUNC>(&::uWater::setRippleMapSize), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mAutoFog", &mAutoFog, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPlace", &mPlace, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mReflectionClipOffset", &mReflectionClipOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRefractionClipOffset", &mRefractionClipOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVolumeBlendEnable", &mVolumeBlendEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWaterMaskEnable", &mWaterMaskEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAngle", &mAngle, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScale", &mScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpModel", "resource", reinterpret_cast<MT_MFUNC>(&::uWater::getModel), reinterpret_cast<MT_MFUNC>(&::uWater::setModel), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMeshDivX", reinterpret_cast<MT_MFUNC>(&::uWater::getMeshDivX), reinterpret_cast<MT_MFUNC>(&::uWater::setMeshDivX), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMeshDivZ", reinterpret_cast<MT_MFUNC>(&::uWater::getMeshDivY), reinterpret_cast<MT_MFUNC>(&::uWater::setMeshDivY), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mWaveDir", &mWaveDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWaveHeight", &mWaveHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWaveSpeed", &mWaveSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWaveScale", &mWaveScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWindEnable", &mWindEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxWindNum", &mMaxWindNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSwing", static_cast<MtObject*>(&mSwing), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOceanWaveEnable", &mOceanWaveEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOceanWaveFactor", &mOceanWaveFactor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDetailCoordinate", &mDetailCoordinate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDetailHeight", &mDetailHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDetailSpeed", &mDetailSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDetailScale", &mDetailScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDetailHeight2", &mDetailHeight2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDetailSpeed2", &mDetailSpeed2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDetailScale2", &mDetailScale2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFluctuationStart", &mFluctuationStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFluctuationEnd", &mFluctuationEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mReflectionScale", &mReflectionScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRefractionScale", &mRefractionScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFluctuationBase", &mFluctuationBase, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAboveFresnelExp", &mAboveFresnelExp, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAboveFresnelBias", &mAboveFresnelBias, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAboveFresnelFactor", &mAboveFresnelFactor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBelowFresnelExp", &mBelowFresnelExp, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBelowFresnelBias", &mBelowFresnelBias, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBelowFresnelFactor", &mBelowFresnelFactor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWaterFogColor", &mWaterFogColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAirFogColor", &mAirFogColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWaterFogStart", &mWaterFogStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWaterFogEnd", &mWaterFogEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAirFogStart", &mAirFogStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAirFogEnd", &mAirFogEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShadowFogColor", &mShadowFogColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mReflectionColor", &mReflectionColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLightingEnable", &mLightingEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxLightNum", &mMaxLightNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLightGroup", &mLightGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLightSpecularShininess", &mLightSpecularShininess, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAboveCausticsColor", &mAboveCausticsColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAboveCausticsDir", &mAboveCausticsDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAboveCausticsScale", &mAboveCausticsScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAboveCausticsRange", &mAboveCausticsRange, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAboveCausticsIncStart", &mAboveCausticsIncStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAboveCausticsIncEnd", &mAboveCausticsIncEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAboveCausticsDecStart", &mAboveCausticsDecStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAboveCausticsDecEnd", &mAboveCausticsDecEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBelowCausticsColor", &mBelowCausticsColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBelowCausticsDir", &mBelowCausticsDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBelowCausticsScale", &mBelowCausticsScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBelowCausticsRange", &mBelowCausticsRange, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBelowCausticsIncStart", &mBelowCausticsIncStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBelowCausticsIncEnd", &mBelowCausticsIncEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBelowCausticsDecStart", &mBelowCausticsDecStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBelowCausticsDecEnd", &mBelowCausticsDecEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mRippleProjectionMode", reinterpret_cast<MT_MFUNC>(&::uWater::getRippleProjectionMode), reinterpret_cast<MT_MFUNC>(&::uWater::setRippleProjectionMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mRippleCenter", &mRippleCenter, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRippleHeight", &mRippleHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRippleScale", &mRippleScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRippleDetailScale", &mRippleDetailScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mRippleNum", reinterpret_cast<MT_MFUNC>(&::uWater::getRippleNum), reinterpret_cast<MT_MFUNC>(&::uWater::setRippleNum), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mBubbleMode", &mBubbleMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBubbleCoordinate", &mBubbleCoordinate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBubbleScale", &mBubbleScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBubblePhase", &mBubblePhase, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBubbleStart", &mBubbleStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBubbleEnd", &mBubbleEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR2, "BubbleOffset", reinterpret_cast<MT_MFUNC>(&::uWater::getBubbleOffset), reinterpret_cast<MT_MFUNC>(&::uWater::setBubbleOffset), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR2, "BubbleOffsetSpeed", reinterpret_cast<MT_MFUNC>(&::uWater::getBubbleOffsetSpeed), reinterpret_cast<MT_MFUNC>(&::uWater::setBubbleOffsetSpeed), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR2, "MaskingBubbleOffset", reinterpret_cast<MT_MFUNC>(&::uWater::getMaskingBubbleOffset), reinterpret_cast<MT_MFUNC>(&::uWater::setMaskingBubbleOffset), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR2, "MaskingBubbleOffsetSpeed", reinterpret_cast<MT_MFUNC>(&::uWater::getMaskingBubbleOffsetSpeed), reinterpret_cast<MT_MFUNC>(&::uWater::setMaskingBubbleOffsetSpeed), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mBubbleDir", &mBubbleDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBubbleMaskOffset", &mBubbleMaskOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBubbleMaskScale", &mBubbleMaskScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mBubbleMaskThreshold", reinterpret_cast<MT_MFUNC>(&::uWater::getBubbleMaskThreshold), reinterpret_cast<MT_MFUNC>(&::uWater::setBubbleMaskThreshold), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mBubbleMapEnable", &mBubbleMapEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBubbleMaskBlendFactor", &mBubbleMaskBlendFactor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpDetailMap", "resource", static_cast<void*>(&mpDetailMap), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpDetailMap2", "resource", static_cast<void*>(&mpDetailMap2), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpEnvMap", "resource", static_cast<void*>(&mpEnvMap), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpCausticsTexture", "resource", static_cast<void*>(&mpCausticsTexture), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpRippleAnimationTexture", "resource", static_cast<void*>(&mpRippleAnimationTexture), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpBubbleTexture", "resource", static_cast<void*>(&mpBubbleTexture), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpBubbleTexture2", "resource", static_cast<void*>(&mpBubbleTexture2), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpBubbleMaskTexture", "resource", static_cast<void*>(&mpBubbleMaskTexture), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpWaveSurface[0]", reinterpret_cast<MtObject* *>(&mpWaveSurface[0]), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpWaveSurface[1]", reinterpret_cast<MtObject* *>(&mpWaveSurface[1]), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpReflectionMap", reinterpret_cast<MtObject* *>(&mpReflectionMap), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpRefractionMap", reinterpret_cast<MtObject* *>(&mpRefractionMap), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpWaterDepth", reinterpret_cast<MtObject* *>(&mpWaterDepth), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpRippleMap", reinterpret_cast<MtObject* *>(&mpRippleMap), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpRippleHeightMap", reinterpret_cast<MtObject* *>(&mpRippleHeightMap), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpShadowMap", reinterpret_cast<MtObject* *>(&mpShadowMap), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTempShadowMap", reinterpret_cast<MtObject* *>(&mpTempShadowMap), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTempCascadeShadowMap", reinterpret_cast<MtObject* *>(&mpTempCascadeShadowMap), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTestAnimation", "resource", static_cast<void*>(&mpTestAnimation), 0u, 0u);
}

bool uWater::getReflectionEnable() const {
    return mDynamicReflectionEnable;
}

void uWater::setReflectionEnable(bool b) {
    if (b == mDynamicReflectionEnable) {
        return;
    }
    mDynamicReflectionEnable = b;
    if (b) {
        u32 w = sRender::getInstance()->getScreenSize().w;
        u32 h = sRender::getInstance()->getScreenSize().h;
        switch (mResolution) {
        case LOW:
            w /= 4;
            h /= 4;
            break;
        case NORMAL:
            w /= 2;
            h /= 2;
            break;
        }
        mpReflectionMap = new (16u) nDraw::Texture(w, h, 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2u, nullptr, 0u, nullptr, nDraw::TEXMEMORY_VRAM);
        if (mpDepthStencil == nullptr) {
            mpDepthStencil = new (16u) nDraw::Texture(getDTI().getName(), "mpDepthStencil", w, h, 1u, 1u, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 2u, nDraw::TEXMEMORY_VRAM);
        }
        if (mpWaterDepth == nullptr) {
            mpWaterDepth = new (16u) nDraw::Texture(getDTI().getName(), "mpWaterDepth", w, h, 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 0xA0A002u, nDraw::TEXMEMORY_VRAM);
        }
        if (mpFilterTempMap == nullptr) {
            mpFilterTempMap = new (16u) nDraw::Texture(getDTI().getName(), "FilterTempMap", w, h, 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2u, nDraw::TEXMEMORY_VRAM);
        }
    } else {
        if (mpReflectionMap != nullptr) {
            mpReflectionMap->release();
            mpReflectionMap = nullptr;
        }
        if (!mDynamicRefractionEnable) {
            if (mpFilterTempMap != nullptr) {
                mpFilterTempMap->release();
                mpFilterTempMap = nullptr;
            }
            if (mpDepthStencil != nullptr) {
                mpDepthStencil->release();
                mpDepthStencil = nullptr;
            }
            if (mpWaterDepth != nullptr) {
                mpWaterDepth->release();
                mpWaterDepth = nullptr;
            }
        }
    }
}

bool uWater::getRefractionEnable() const {
    return mDynamicRefractionEnable;
}

void uWater::setRefractionEnable(bool b) {
    if (b == mDynamicRefractionEnable) {
        return;
    }
    mDynamicRefractionEnable = b;
    if (mpRefractionMap != nullptr) {
        mpRefractionMap->release();
        mpRefractionMap = nullptr;
    }
    if (b) {
        u32 w = sRender::getInstance()->getScreenSize().w;
        u32 h = sRender::getInstance()->getScreenSize().h;
        switch (mResolution) {
        case LOW:
            w /= 4;
            h /= 4;
            break;
        case NORMAL:
            w /= 2;
            h /= 2;
            break;
        }
        mpRefractionMap = new (16u) nDraw::Texture(w, h, 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2u, nullptr, 0u, nullptr, nDraw::TEXMEMORY_VRAM);
        if (mpDepthStencil == nullptr) {
            mpDepthStencil = new (16u) nDraw::Texture(getDTI().getName(), "mpDepthStencil", w, h, 1u, 1u, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 2u, nDraw::TEXMEMORY_VRAM);
        }
        if (mpWaterDepth == nullptr) {
            mpWaterDepth = new (16u) nDraw::Texture(getDTI().getName(), "mpWaterDepth", w, h, 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 0xA0A002u, nDraw::TEXMEMORY_VRAM);
        }
        if (mpFilterTempMap == nullptr) {
            mpFilterTempMap = new (16u) nDraw::Texture(getDTI().getName(), "FilterTempMap", w, h, 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2u, nDraw::TEXMEMORY_VRAM);
        }
    } else {
        if (!mDynamicReflectionEnable) {
            if (mpFilterTempMap != nullptr) {
                mpFilterTempMap->release();
                mpFilterTempMap = nullptr;
            }
            if (mpDepthStencil != nullptr) {
                mpDepthStencil->release();
                mpDepthStencil = nullptr;
            }
            if (mpWaterDepth != nullptr) {
                mpWaterDepth->release();
                mpWaterDepth = nullptr;
            }
        }
        if (mpRefractionMap != nullptr) {
            mpRefractionMap->release();
            mpRefractionMap = nullptr;
        }
    }
}

bool uWater::getRippleEnable() const {
    return mRippleEnable;
}

void uWater::setRippleEnable(bool b) {
    if (b == mRippleEnable) {
        return;
    }
    mRippleEnable = b;
    if (b) {
        createRippleMap();
        for (u32 i = 0; i < mRippleNum; i++) {
            mpRippleList[i].deactive();
        }
    } else {
        if (mpRippleMap != nullptr) {
            mpRippleMap->release();
            mpRippleMap = nullptr;
        }
        if (mpRippleHeightMap != nullptr) {
            mpRippleHeightMap->release();
            mpRippleHeightMap = nullptr;
        }
    }
}

bool uWater::getShadowReceiveEnable() const {
    return mShadowReceiveEnable;
}

void uWater::setShadowReceiveEnable(bool v) {
    if (mShadowReceiveEnable != v) {
        mShadowReceiveEnable = v;
        if (v) {
            u32 w = sRender::getInstance()->getScreenSize().w;
            u32 h = sRender::getInstance()->getScreenSize().h;
            if (mpShadowMap == nullptr) {
                mpShadowMap = new (16u) nDraw::Texture(w / 2, h / 2, 1, 1, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
            }
            if (mpShadowDepthMap == nullptr) {
                mpShadowDepthMap = new (16u) nDraw::Texture(getDTI().getName(), "ShadowDepth", w / 2, h / 2, 1, 1, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 2, nDraw::TEXMEMORY_VRAM);
            }
            if (mpTempShadowMap == nullptr) {
                mpTempShadowMap = new (16u) nDraw::Texture(getDTI().getName(), "TempDepthMap", 256, 256, 1, 1, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2, nDraw::TEXMEMORY_VRAM);
            }
            if (mpTempCascadeShadowMap == nullptr) {
                mpTempCascadeShadowMap = new (16u) nDraw::Texture(getDTI().getName(), "TempCascadeDepthMap", 256, 768, 1, 1, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2, nDraw::TEXMEMORY_VRAM);
            }
            if (mpTempShadowCopyMap == nullptr) {
                mpTempShadowCopyMap = new (16u) nDraw::Texture(getDTI().getName(), "TempShadowCopy", 256, 256, 1, 1, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2, nDraw::TEXMEMORY_VRAM);
            }
        } else {
            if (mpShadowMap != nullptr) {
                mpShadowMap->release();
                mpShadowMap = nullptr;
            }
            if (mpShadowDepthMap != nullptr) {
                mpShadowDepthMap->release();
                mpShadowDepthMap = nullptr;
            }
            if (mpTempShadowMap != nullptr) {
                mpTempShadowMap->release();
                mpTempShadowMap = nullptr;
            }
            if (mpTempCascadeShadowMap != nullptr) {
                mpTempCascadeShadowMap->release();
                mpTempCascadeShadowMap = nullptr;
            }
            if (mpTempShadowCopyMap != nullptr) {
                mpTempShadowCopyMap->release();
                mpTempShadowCopyMap = nullptr;
            }
        }
    }
}

u32 uWater::getResolution() const {
    return mResolution;
}

void uWater::setResolution(u32 res) {
    if (mResolution == res) {
        return;
    }
    mResolution = res;
    u32 w = sRender::getInstance()->getScreenSize().w;
    u32 h = sRender::getInstance()->getScreenSize().h;
    switch (res) {
    case LOW:
        w /= 4;
        h /= 4;
        break;
    case NORMAL:
        w /= 2;
        h /= 2;
        break;
    }
    if (mDynamicReflectionEnable) {
        if (mpReflectionMap != nullptr) {
            mpReflectionMap->release();
            mpReflectionMap = nullptr;
        }
        mpReflectionMap = new (16u) nDraw::Texture(w, h, 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2u, nullptr, 0u, nullptr, nDraw::TEXMEMORY_VRAM);
    }
    if (mDynamicRefractionEnable) {
        if (mpRefractionMap != nullptr) {
            mpRefractionMap->release();
            mpRefractionMap = nullptr;
        }
        mpRefractionMap = new (16u) nDraw::Texture(w, h, 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2u, nullptr, 0u, nullptr, nDraw::TEXMEMORY_VRAM);
    }
    if (mpDepthStencil != nullptr) {
        mpDepthStencil->release();
        mpDepthStencil = nullptr;
    }
    if (mpWaterDepth != nullptr) {
        mpWaterDepth->release();
        mpWaterDepth = nullptr;
    }
    if (mpFilterTempMap != nullptr) {
        mpFilterTempMap->release();
        mpFilterTempMap = nullptr;
    }
    if (mpRefractionMap != nullptr || mpReflectionMap != nullptr) {
        mpDepthStencil = new (16u) nDraw::Texture(getDTI().getName(), "mpDepthStencil", w, h, 1u, 1u, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 2u, nDraw::TEXMEMORY_VRAM);
        mpWaterDepth = new (16u) nDraw::Texture(getDTI().getName(), "mpWaterDepth", w, h, 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 0xA0A002u, nDraw::TEXMEMORY_VRAM);
        mpFilterTempMap = new (16u) nDraw::Texture(getDTI().getName(), "FilterTempMap", w, h, 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2u, nDraw::TEXMEMORY_VRAM);
    }
}

u32 uWater::getRippleMapSize() const {
    return mRippleMapSize;
}

void uWater::setRippleMapSize(u32 size) {
    if (mRippleMapSize == size) {
        return;
    }
    if (mpRippleMap != nullptr) {
        mpRippleMap->release();
        mpRippleMap = nullptr;
    }
    if (mpRippleHeightMap != nullptr) {
        mpRippleHeightMap->release();
        mpRippleHeightMap = nullptr;
    }
    mRippleMapSize = size;
    if (mRippleEnable) {
        createRippleMap();
    }
}

rModel* uWater::getModel() {
    return mpModel;
}

void uWater::setModel(rModel* pmodel) {
    if (mpModel != nullptr) {
        mpModel->release();
        mpModel = nullptr;
    }
    mpModel = pmodel;
    if (pmodel != nullptr) {
        pmodel->addRef();
        if (mpMeshVertex != nullptr) {
            mpMeshVertex->release();
            mpMeshVertex = nullptr;
        }
        if (mpMeshIndex != nullptr) {
            mpMeshIndex->release();
            mpMeshIndex = nullptr;
        }
    } else {
        createMesh();
    }
}

u32 uWater::getMeshDivX() const {
    return mMeshDivX;
}

void uWater::setMeshDivX(u32 v) {
    if (mMeshDivX != v) {
        mMeshDivX = v;
        createMesh();
    }
}

u32 uWater::getMeshDivY() const {
    return mMeshDivZ;
}

void uWater::setMeshDivY(u32 v) {
    if (mMeshDivZ != v) {
        mMeshDivZ = v;
        createMesh();
    }
}

u32 uWater::getRippleProjectionMode() const {
    return mRippleProjectionMode;
}

void uWater::setRippleProjectionMode(u32 rp) {
    if (mRippleProjectionMode == rp) {
        return;
    }
    mRippleProjectionMode = rp;
    if (mRippleEnable) {
        if (mpRippleMap != nullptr) {
            mpRippleMap->release();
            mpRippleMap = nullptr;
        }
        if (mpRippleHeightMap != nullptr) {
            mpRippleHeightMap->release();
            mpRippleHeightMap = nullptr;
        }
        createRippleMap();
    }
}

u32 uWater::getRippleNum() const {
    return mRippleNum;
}

void uWater::setRippleNum(u32 num) {
    if (mRippleNum != num) {
        delete[] mpRippleList;
        getAllocator()->memFree(mpRippleVertexBuffer);
        getAllocator()->memFree(mpRippleIndexBuffer);
        mpRippleList = new Animation[num];
        mpRippleVertexBuffer = getAllocator()->memAlloc(static_cast<size_t>(num) * 96, 16);
        mpRippleIndexBuffer = static_cast<u16*>(getAllocator()->memAlloc(static_cast<size_t>(num) * 6 * sizeof(u16), 16));
        mRippleNum = num;
        for (u32 i = 0; i < num; i++) {
            mpRippleIndexBuffer[i * 6 + 0] = i * 4 + 0;
            mpRippleIndexBuffer[i * 6 + 1] = i * 4 + 1;
            mpRippleIndexBuffer[i * 6 + 2] = i * 4 + 2;
            mpRippleIndexBuffer[i * 6 + 3] = i * 4 + 1;
            mpRippleIndexBuffer[i * 6 + 4] = i * 4 + 2;
            mpRippleIndexBuffer[i * 6 + 5] = i * 4 + 3;
        }
    }
}

MtVector2 uWater::getBubbleOffset() const {
    MtVector2 result;
    const f32 t0 = mBubbleOffset.y;
    result.x = mBubbleOffset.x;
    result.y = t0;
    return result;
}

MtVector2 uWater::getBubbleOffsetSpeed() const {
    MtVector2 result;
    const f32 t0 = mBubbleOffsetSpeed.y;
    result.x = mBubbleOffsetSpeed.x;
    result.y = t0;
    return result;
}

MtVector2 uWater::getMaskingBubbleOffset() const {
    return MtVector2(mBubbleOffset.z, mBubbleOffset.w);
}

MtVector2 uWater::getMaskingBubbleOffsetSpeed() const {
    return MtVector2(mBubbleOffsetSpeed.z, mBubbleOffsetSpeed.w);
}

f32 uWater::getBubbleMaskThreshold() const {
    return mBubbleMaskThreshold;
}

__attribute__((weak)) void uWater::move() {
    DDON_STUB("uWater::move")
    /* stub */
}

__attribute__((weak)) void uWater::draw(cDraw* pdraw) {
    DDON_STUB("uWater::draw")
    /* stub */
}

void uWater::setupWave(cDraw* pdraw) {
    MtVector4 w_dir[4];
    for (u32 i = 0; i < 4; i++) {
        f32 dir_x = mWaveDir[i] * (3.14159265f * (1.0f / 180.0f));
        f32 dir_z = dir_x + 1.57079625f;
        w_dir[i] = MtVector4(cosf(dir_x), sinf(dir_x), cosf(dir_z), sinf(dir_z));
    }
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x2c7u, false);
    if (pct != nullptr) {
        pct->setVectorF(0xc00u, MtVector4(w_dir[0].x, w_dir[1].x, w_dir[2].x, w_dir[3].x));
        pct->setVectorF(0x4c00u, MtVector4(w_dir[0].y, w_dir[1].y, w_dir[2].y, w_dir[3].y));
        pct->setVectorF(0x8c00u, MtVector4(w_dir[0].z, w_dir[1].z, w_dir[2].z, w_dir[3].z));
        pct->setVectorF(0xcc00u, MtVector4(w_dir[0].w, w_dir[1].w, w_dir[2].w, w_dir[3].w));
        pct->setVectorF(0x10c00u, mWaveHeight);
        pct->setVectorF(0x14c00u, mWavePhase);
        pct->setVectorF(0x18c00u, MtVector4(1.0f / mWaveScale.x, 1.0f / mWaveScale.y, 1.0f / mWaveScale.z, 1.0f / mWaveScale.w) * 2.0f * 3.14159265f);
        if (mpModel != nullptr) {
            pct->setVectorF(0x1c400u, MtVector4(100.0f, 100.0f, 0.0f, 0.0f));
        } else {
            pct->setVectorF(0x1c400u, MtVector4(1000.0f * mScale.x / (mMeshDivX + 1), 1000.0f * mScale.z / (mMeshDivZ + 1), 0.0f, 0.0f));
        }
        pct->setScalarF(0x1e000u, mOceanWaveFactor);
        pdraw->endConstantBuffer(0x2c7u);
    }
}

void uWater::drawModel(cDraw* pdraw) {
    if (mpModel == nullptr) {
        drawMesh(pdraw);
        return;
    }
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x173u, false);
    if (pct != nullptr) {
        pct->setMatrixF(0xe00u, mWmat.transpose());
    }
    pdraw->endConstantBuffer(0x173u);
    pdraw->setFunction(0xd3d3750au, 0x50bu);
    const rModel::PRIMITIVE_INFO* pprim = mpModel->getPrimitives();
    u32 prim_num = mpModel->getPrimitiveNum();
    nDraw::VertexBuffer* pvbuf = mpModel->getVertexBuffer();
    pdraw->setIndexBuffer(mpModel->getIndexBuffer(), 0u);
    u32 i = 0;
    while (i < prim_num) {
        const rModel::PRIMITIVE_INFO* pbase = &pprim[i];
        if (pbase->bridge) {
            i++;
            continue;
        }
        pdraw->setInputLayout(pbase->inputlayout, 0u);
        pdraw->setVertexBuffer(0u, pvbuf, pbase->vertex_stride, pbase->vertex_base);
        pdraw->setPrimitiveTopology(static_cast<nDraw::PRIMITIVE_TOPOLOGY>(pbase->topology));
        pdraw->beginDraw();
        while (i < prim_num) {
            const rModel::PRIMITIVE_INFO* pp = &pprim[i];
            if (pp->material_no != pbase->material_no) {
                break;
            }
            pdraw->drawIndexed(pp->index_num, pp->index_ofs, pp->index_base);
            i++;
        }
        pdraw->endDraw();
    }
}

__attribute__((weak)) void uWater::drawShadowRecv(cDraw* pdraw) {
    DDON_STUB("uWater::drawShadowRecv")
    /* stub */
}

__attribute__((weak)) void uWater::drawReflection(cDraw* pdraw) {
    DDON_STUB("uWater::drawReflection")
    /* stub */
}

void uWater::drawRefraction(cDraw* pdraw) {
    pdraw->setDrawPass(nDraw::PASS_SOLID, false);
    MtRect vp = pdraw->getViewport();
    MtSize sz = pdraw->getRenderTargetSize();
    vp.l = static_cast<s32>(static_cast<f32>(vp.l) * mpRefractionMap->getWidth() / sz.w);
    vp.t = static_cast<s32>(static_cast<f32>(vp.t) * mpRefractionMap->getHeight() / sz.h);
    vp.r = static_cast<s32>(static_cast<f32>(vp.r) * mpRefractionMap->getWidth() / sz.w);
    vp.b = static_cast<s32>(static_cast<f32>(vp.b) * mpRefractionMap->getHeight() / sz.h);
    pdraw->setDrawPass(nDraw::PASS_SUBSCENE, false);
    pdraw->setDrawPriority(1);
    MtMatrix view_offset = MtMatrix::Identity;
    view_offset.m[3].y = mRefractionClipOffset;
    drawWaterDepth(pdraw, mpWaterDepth, view_offset * pdraw->getViewMat(), pdraw->getProjMat(), vp);
    pdraw->beginBranch(nDraw::MODE_REFRACTION, "WaterRefraction");
    pdraw->setDrawPass(nDraw::PASS_BEGIN, false);
    pdraw->setDrawPriority(1);
    pdraw->setRenderTarget(mpRefractionMap->getRenderTargetView(0), mpDepthStencil->mpDSView[0], 0, 0);
    pdraw->setViewport(vp);
    sScene::getInstance()->setFogState(pdraw, 0);
    MtColor clear_col;
    if (mPlace == ABOVE) {
        setFogParam(pdraw, BELOW);
        clear_col = mWaterFogColor;
        setCausticsParam(pdraw, BELOW);
    } else {
        setFogParam(pdraw, ABOVE);
        clear_col = mAirFogColor;
        setCausticsParam(pdraw, ABOVE);
    }
    MtColorF colf(static_cast<u32>(clear_col.r) * (1.0f / 255.0f), static_cast<u32>(clear_col.g) * (1.0f / 255.0f), static_cast<u32>(clear_col.b) * (1.0f / 255.0f), 0.0f);
    pdraw->clear(0x3f, colf, 1.0f, 0);
    pdraw->setFunction(0xdac705e2u, 0x791au);
    pdraw->setTexture(0x3a0003beu, mpWaterDepth);
    pdraw->setTexture(0x0f58a3b8u, mpCausticsTexture ? mpCausticsTexture->getHandle() : nullptr);
    const uintptr id = pdraw->getCacheId();
    pdraw->setCacheId(reinterpret_cast<uintptr>(this));
    sUnit::getInstance()->draw(pdraw);
    pdraw->setCacheId(id);
    pdraw->setDrawPass(nDraw::PASS_FILTER, false);
    pdraw->setDrawPriority(1);
    if (mBlurEnable) {
        drawBlur(pdraw, mpRefractionMap);
    }
    pdraw->endBranch();
}

__attribute__((weak)) void uWater::drawRipple(cDraw* pdraw) {
    DDON_STUB("uWater::drawRipple")
    /* stub */
}

void uWater::drawCaustics(cDraw* pdraw) {
    if (mPlace == ABOVE && !mAboveCausticsEnable) {
        return;
    }
    if (mPlace == BELOW && !mBelowCausticsEnable) {
        return;
    }
    if (mpCausticsTexture == nullptr) {
        return;
    }
    setCausticsParam(pdraw, mPlace);
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(528, false);
    if (pct != nullptr) {
        pct->setVectorF(0x400, &MtVector4::Zero.x);
        pct->setVectorF(0x2400, &MtVector4::One.x);
        pdraw->endConstantBuffer(528);
    }
    pdraw->setTechnique(0x316adb18, 0, 0);
    pdraw->setSamplerState(1237, 0xf44688fe);
    pdraw->setSamplerState(1235, 1235);
    pdraw->setTexture(0x3a0003be, pdraw->getScene()->getDepthTexture());
    pdraw->setTexture(0x0f58a3b8, mpCausticsTexture ? mpCausticsTexture->getHandle() : nullptr);
    pdraw->setBlendState(398, MtColor::White);
    pdraw->setDepthStencilState(440, 0);
    pdraw->setRasterizerState(449);
    uFilter::copyRegion(pdraw, pdraw->getViewport(), pdraw->getViewport(), pdraw->getRenderTargetSize());
}

void uWater::setSceneRefraction(cDraw* pdraw) {
    if (mPlace == ABOVE) {
        setCausticsParam(pdraw, BELOW);
    } else {
        setCausticsParam(pdraw, ABOVE);
    }
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x2cau, false);
    if (pct != nullptr) {
        MtColor fog_color;
        f32 fog_start = 0.0f;
        f32 fog_inv_range = 0.0f;
        if (mPlace == BELOW) {
            if (mAirFogStart < mAirFogEnd) {
                fog_start = mAirFogStart;
                fog_inv_range = 1.0f / (mAirFogEnd - mAirFogStart);
            }
            fog_color = mAirFogColor;
        } else {
            if (mWaterFogStart < mWaterFogEnd) {
                fog_start = mWaterFogStart;
                fog_inv_range = 1.0f / (mWaterFogEnd - mWaterFogStart);
            }
            fog_color = mWaterFogColor;
        }
        MtColorF c(static_cast<u32>(fog_color.r) * (1.0f / 255.0f), static_cast<u32>(fog_color.g) * (1.0f / 255.0f), static_cast<u32>(fog_color.b) * (1.0f / 255.0f), static_cast<u32>(fog_color.a) * (1.0f / 255.0f));
        pct->setVectorF(0x800u, &c.r);
        pct->setScalarF(0x3000u, c.a);
        pct->setScalarF(0x4000u, fog_start);
        pct->setScalarF(0x5000u, fog_inv_range);
        pdraw->endConstantBuffer(0x2cau);
    }
}

__attribute__((weak)) void uWater::drawWaterDepth(cDraw* pdraw, nDraw::Texture* pdepth, const MtMatrix& vm, const MtMatrix& pm, const MtRect& vp) {
    DDON_STUB("uWater::drawWaterDepth")
    /* stub */
}

__attribute__((weak)) void uWater::setCausticsParam(cDraw* pdraw, u32 place) {
    DDON_STUB("uWater::setCausticsParam")
    /* stub */
}

void uWater::setFogParam(cDraw* pdraw, u32 place) {
    MtVector4 fog_color;
    f32 fog_start = 0.0f;
    f32 fog_inv_range = 0.0f;
    f32 h = (mBoundingBox.minpos.y + mBoundingBox.maxpos.y) * 0.5f;
    if (place == 0) {
        if (mAirFogEnd > mAirFogStart) {
            fog_inv_range = 1.0f / (mAirFogEnd - mAirFogStart);
            fog_start = mAirFogStart;
        }
        fog_color.x = static_cast<f32>(static_cast<s32>(mAirFogColor.r)) / 255.0f;
        fog_color.y = static_cast<f32>(static_cast<s32>(mAirFogColor.g)) / 255.0f;
        fog_color.z = static_cast<f32>(static_cast<s32>(mAirFogColor.b)) / 255.0f;
        fog_color.w = static_cast<f32>(static_cast<s32>(mAirFogColor.a)) / 255.0f;
        if (mAirFogColor.a == 0) {
            sScene::getInstance()->setFogState(pdraw, 0);
        }
    } else {
        if (mWaterFogEnd > mWaterFogStart) {
            fog_inv_range = 1.0f / (mWaterFogEnd - mWaterFogStart);
            fog_start = mWaterFogStart;
        }
        fog_color.x = static_cast<f32>(static_cast<s32>(mWaterFogColor.r)) / 255.0f;
        fog_color.y = static_cast<f32>(static_cast<s32>(mWaterFogColor.g)) / 255.0f;
        fog_color.z = static_cast<f32>(static_cast<s32>(mWaterFogColor.b)) / 255.0f;
        fog_color.w = static_cast<f32>(static_cast<s32>(mWaterFogColor.a)) / 255.0f;
        if (mWaterFogColor.a == 0) {
            sScene::getInstance()->setFogState(pdraw, 0);
        }
    }
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x213u, false);
    if (pct != nullptr) {
        pct->setVectorF(0x800u, &fog_color.x);
        pct->setScalarF(0x3000u, fog_color.w);
        pct->setScalarF(0x6000u, fog_start);
        pct->setScalarF(0x7000u, fog_inv_range);
        pct->setScalarF(0x4000u, h);
        pdraw->endConstantBuffer(0x213u);
    }
}

__attribute__((weak)) void uWater::drawBlur(cDraw* pdraw, nDraw::Texture* ptex) {
    DDON_STUB("uWater::drawBlur")
    /* stub */
}

void uWater::drawMesh(cDraw* pdraw) {
    pdraw->setPrimitiveTopology(nDraw::PT_TRIANGLESTRIP);
    pdraw->setInputLayout(0x40521053, 0);
    pdraw->setVertexBuffer(0, mpMeshVertex, 16, 0);
    pdraw->setIndexBuffer(mpMeshIndex, 0);
    pdraw->beginDraw();
    pdraw->drawIndexed((mMeshDivX * 2 + 6) * (mMeshDivZ + 1), 0, 0);
    pdraw->endDraw();
}

void uWater::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mPos += offset;
    for (u32 i = 0; i < mRippleNum; i++) {
        if (mpRippleList[i].isActive()) {
            mpRippleList[i].translate(offset);
        }
    }
    MtVector4 wl = mWaveScale * (1.0f / (2.0f * 3.14159265f));
    for (u32 i = 0; i < 4; i++) {
        f32 dir_x = mWaveDir[i] * (3.14159265f * (1.0f / 180.0f));
        f32 i_x = cosf(dir_x);
        f32 i_z = sinf(dir_x);
        f32 d = offset.x * i_x + offset.z * i_z;
        mWavePhase[i] += d / wl[i];
    }
}

const MtDTI& uWater::getDTI() const {
    return uWater::DTI;
}

inline void uWater::createRippleMap() {
    // unproven
    u32 miplevels = (mRippleProjectionMode != RP_XZ_PLANE) ? 1u : 0u;
    mpRippleMap = new (16u) nDraw::Texture(mRippleMapSize, mRippleMapSize, miplevels, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 0xB0F000u, nullptr, 0u, nullptr, nDraw::TEXMEMORY_VRAM);
    mpRippleHeightMap = new (16u) nDraw::Texture(getDTI().getName(), "HeightMap", mRippleMapSize, mRippleMapSize, 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 0u, nDraw::TEXMEMORY_VRAM);
}

inline uWater::Animation::Animation() : mpAnimation(nullptr) {
    // unproven
}

inline void uWater::Animation::deactive() {
    // unproven
    if (mpAnimation != nullptr) {
        mpAnimation->release();
        mpAnimation = nullptr;
    }
    mpAnimation = nullptr;
}

inline bool uWater::Animation::isActive() const {
    return mpAnimation != nullptr;
}

inline void uWater::Animation::operator delete[](void* ptr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::uWater::DTI)->memFree(ptr);
}

inline void* uWater::Animation::operator new[](size_t size) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uWater::DTI)->memAlloc(size, 16);
}

inline void uWater::Animation::translate(const MtVector3& offset) {
    mPos.x += offset.x;
    mPos.y += offset.z;
}

inline uWater::Animation::~Animation() {
    // unproven
    if (mpAnimation != nullptr) {
        mpAnimation->release();
        mpAnimation = nullptr;
    }
}

