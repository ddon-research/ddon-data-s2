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

void uWater::usage() {
}

const MtDTI& uWater::getDTI() const {
    return uWater::DTI;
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

__attribute__((noinline)) uWater::~uWater() {
    DDON_STUB("uWater::~uWater")
    /* stub */
}

void uWater::setup() {
    if (mpEnvMap == nullptr) {
        mpEnvMap = static_cast<rTexture*>((sResource::mpInstance)->create(rTexture::DTI, "system\\texture\\DefaultCube_CM", 1u));
    }
    if (mpModel == nullptr) {
        createMesh();
    }
}

__attribute__((weak)) void uWater::move() {
    DDON_STUB("uWater::move")
    /* stub */
}

__attribute__((weak)) void uWater::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    DDON_STUB("uWater::applyWorldOffset")
    /* stub */
}

__attribute__((weak)) void uWater::draw(cDraw* pdraw) {
    DDON_STUB("uWater::draw")
    /* stub */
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

MtUI* uWater::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

rModel* uWater::getModel() {
    return mpModel;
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

__attribute__((weak)) void uWater::setShadowReceiveEnable(bool v) {
    DDON_STUB("uWater::setShadowReceiveEnable")
    /* stub */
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

__attribute__((weak)) void uWater::setRippleNum(u32 num) {
    DDON_STUB("uWater::setRippleNum")
    /* stub */
}

f32 uWater::getBubbleMaskThreshold() const {
    return mBubbleMaskThreshold;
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

MtVector2 uWater::getBubbleOffset() const {
    MtVector2 result;
    const f32 t0 = mBubbleOffset.y;
    result.x = mBubbleOffset.x;
    result.y = t0;
    return result;
}

void uWater::setBubbleOffset(const MtVector2& value) {
    mBubbleOffset.x = value.x;
    mBubbleOffset.y = value.y;
}

MtVector2 uWater::getBubbleOffsetSpeed() const {
    MtVector2 result;
    const f32 t0 = mBubbleOffsetSpeed.y;
    result.x = mBubbleOffsetSpeed.x;
    result.y = t0;
    return result;
}

void uWater::setBubbleOffsetSpeed(const MtVector2& value) {
    mBubbleOffsetSpeed.x = value.x;
    mBubbleOffsetSpeed.y = value.y;
}

__attribute__((weak)) MtVector2 uWater::getMaskingBubbleOffset() const {
    DDON_STUB("uWater::getMaskingBubbleOffset")
    __builtin_unreachable();
}

void uWater::setMaskingBubbleOffset(const MtVector2& value) {
    mBubbleOffset.z = value.x;
    mBubbleOffset.w = value.y;
}

__attribute__((weak)) MtVector2 uWater::getMaskingBubbleOffsetSpeed() const {
    DDON_STUB("uWater::getMaskingBubbleOffsetSpeed")
    __builtin_unreachable();
}

void uWater::setMaskingBubbleOffsetSpeed(const MtVector2& value) {
    mBubbleOffsetSpeed.z = value.x;
    mBubbleOffsetSpeed.w = value.y;
}

__attribute__((weak)) void uWater::setupWave(cDraw* pdraw) {
    DDON_STUB("uWater::setupWave")
    /* stub */
}

__attribute__((weak)) void uWater::drawReflection(cDraw* pdraw) {
    DDON_STUB("uWater::drawReflection")
    /* stub */
}

__attribute__((weak)) void uWater::drawRefraction(cDraw* pdraw) {
    DDON_STUB("uWater::drawRefraction")
    /* stub */
}

__attribute__((weak)) void uWater::drawRipple(cDraw* pdraw) {
    DDON_STUB("uWater::drawRipple")
    /* stub */
}

__attribute__((weak)) void uWater::drawWaterDepth(cDraw* pdraw, nDraw::Texture* pdepth, const MtMatrix& vm, const MtMatrix& pm, const MtRect& vp) {
    DDON_STUB("uWater::drawWaterDepth")
    /* stub */
}

__attribute__((weak)) void uWater::drawCaustics(cDraw* pdraw) {
    DDON_STUB("uWater::drawCaustics")
    /* stub */
}

__attribute__((weak)) void uWater::drawModel(cDraw* pdraw) {
    DDON_STUB("uWater::drawModel")
    /* stub */
}

__attribute__((weak)) void uWater::drawMesh(cDraw* pdraw) {
    DDON_STUB("uWater::drawMesh")
    /* stub */
}

__attribute__((weak)) void uWater::drawBlur(cDraw* pdraw, nDraw::Texture* ptex) {
    DDON_STUB("uWater::drawBlur")
    /* stub */
}

__attribute__((weak)) void uWater::drawShadowRecv(cDraw* pdraw) {
    DDON_STUB("uWater::drawShadowRecv")
    /* stub */
}

__attribute__((weak)) void uWater::setCausticsParam(cDraw* pdraw, u32 place) {
    DDON_STUB("uWater::setCausticsParam")
    /* stub */
}

__attribute__((weak)) void uWater::setFogParam(cDraw* pdraw, u32 place) {
    DDON_STUB("uWater::setFogParam")
    /* stub */
}

__attribute__((weak)) void uWater::setSceneRefraction(cDraw* pdraw) {
    DDON_STUB("uWater::setSceneRefraction")
    /* stub */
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

__attribute__((weak)) void uWater::createMesh() {
    DDON_STUB("uWater::createMesh")
    /* stub */
}

inline uWater::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uWater::MyDTI uWater::DTI("uWater", &::cUnit::DTI, 1088ul, 0u, 0u);

MtObject* uWater::MyDTI::newInstance() const {
    return new (16u) uWater;
}

__attribute__((weak)) void uWater::Animation::move(f32 delta_time) {
    DDON_STUB("uWater::Animation::move")
    /* stub */
}

inline void uWater::createRippleMap() {
    // unproven
    u32 miplevels = (mRippleProjectionMode != RP_XZ_PLANE) ? 1u : 0u;
    mpRippleMap = new (16u) nDraw::Texture(mRippleMapSize, mRippleMapSize, miplevels, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 0xB0F000u, nullptr, 0u, nullptr, nDraw::TEXMEMORY_VRAM);
    mpRippleHeightMap = new (16u) nDraw::Texture(getDTI().getName(), "HeightMap", mRippleMapSize, mRippleMapSize, 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 0u, nDraw::TEXMEMORY_VRAM);
}

inline void uWater::Animation::deactive() {
    // unproven
    if (mpAnimation != nullptr) {
        mpAnimation->release();
        mpAnimation = nullptr;
    }
    mpAnimation = nullptr;
}

