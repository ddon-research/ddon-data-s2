// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <ymath.h>
#include "uGrass.h"
#include "../MT/MtCollection.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cBVHGrass.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nDraw.h"
#include "nDrawConstantTable.h"
#include "nDrawResource.h"
#include "rGrass.h"
#include "rTexture.h"
#include "sGrass.h"
#include "sMain.h"
#include "sScene.h"
#include "uShadow.h"
#include "uWind.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGrass::getDTI() const {
    return uGrass::DTI;
}

uGrass::uGrass(rGrass* pGrass) {
    setDrawMode(1);
    mForcedFade = false;
    mPoppingGrass = false;
    mSH = false;
    mUVSwitchEnable = false;
    mBillboardPattern = 4;
    mWindGroup = 1;
    mpGrass = pGrass;
    if (mpGrass != nullptr) {
        mpGrass->addRef();
    }
    sGrass::getInstance()->addGrass(this);
    mpWind = nullptr;
    mElapsedTime = 0.0f;
    mWindUpdateTime = 0.0f;
    mFadeBeginDistance = 3000.0f;
    mFadeEndDistance = 300000.0f;
    mNearClipDistance = 100.0f;
    mAmbientOcclusionFactor.x = 1.0f;
    mAmbientOcclusionFactor.y = 0.06f;
    mAmbientOcclusionFactor.z = 1.0f;
    mAmbientOcclusionFactor.w = 0.0f;
    mGlobalWindParam.x = 100.0f;
    mGlobalWindParam.y = 1.0f;
    mGlobalWindParam.z = 0.0f;
    mGlobalWindParam.w = 0.0f;
    mVisiblePercent = 1.0f;
    mPhase = 1.0f;
    mAlphaTestEnable = false;
    mFixedBillboardEnable = true;
    mBillboardSwingEnable = false;
    mVTFShadow = false;
    mUsePointMap = false;
    mUseNormal = false;
    mUseVertexFog = true;
    mPCFType = uShadow::PCF_BILINEAR_2x2;
    mMaxLightNum = 4;
    mLightGroup = 1;
    mCurveMode = CM_DEFAULT;
    mpDetailNormalMap = nullptr;
    mDetailNormalFactor = 1.0f;
    mDetailNormalWrap = 1.0f;
    mAlphaTestThreshold = 0.5f;
    mHorizontalReduction = MtHermiteCurve::Zero;
    mShaderMode = SM_DEFAULT;
    setShaderMode(SM_DEFAULT);
    mOffset = MtVector3::Zero;
    mFadeBeginDistanceOriginal = mFadeBeginDistance;
    mFadeEndDistanceOriginal = mFadeEndDistance;
    mNearClipDistanceOriginal = mNearClipDistance;
    mVisiblePercentOriginal = mVisiblePercent;
    mShaderModeOriginal = mShaderMode;
}

uGrass::~uGrass() {
    (sGrass::mpInstance)->sGrass::removeGrass(static_cast<MtObject*>(this));
    if (mUsePointMap) {
        (sGrass::mpInstance)->sGrass::releaseLightMask();
    }
    if (mpGrass == nullptr) {
        return;
    }
    mpGrass->release();
    mpGrass = nullptr;
}

void uGrass::setup() {
    if (mUsePointMap) {
        (sGrass::mpInstance)->sGrass::initLightMask();
        mOldPointMap = mUsePointMap;
    } else {
        mOldPointMap = false;
    }
}

void uGrass::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpGrass", "resource", reinterpret_cast<MT_MFUNC>(&::uGrass::getResource), reinterpret_cast<MT_MFUNC>(&::uGrass::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mVisiblePercent", reinterpret_cast<MT_MFUNC>(&::uGrass::getVisiblePercent), reinterpret_cast<MT_MFUNC>(&::uGrass::setVisiblePercent), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mPoppingGrass", &mPoppingGrass, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHorizontalReduction", &mHorizontalReduction, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mFadeBeginDistance", reinterpret_cast<MT_MFUNC>(&::uGrass::getFadeBeginDistance), reinterpret_cast<MT_MFUNC>(&::uGrass::setFadeBeginDistance), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mFadeEndDistance", reinterpret_cast<MT_MFUNC>(&::uGrass::getFadeEndDistance), reinterpret_cast<MT_MFUNC>(&::uGrass::setFadeEndDistance), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mNearClipDistance", reinterpret_cast<MT_MFUNC>(&::uGrass::getNearClipDistance), reinterpret_cast<MT_MFUNC>(&::uGrass::setNearClipDistance), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mForcedFade", &mForcedFade, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mShaderMode", reinterpret_cast<MT_MFUNC>(&::uGrass::getShaderMode), reinterpret_cast<MT_MFUNC>(&::uGrass::setShaderMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mCurveMode", &mCurveMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPCFType", &mPCFType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFixedBillboardEnable", &mFixedBillboardEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBillboardSwingEnable", &mBillboardSwingEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAlphaTestThreshold", &mAlphaTestThreshold, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUVSwitchEnable", &mUVSwitchEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBillboardPattern", &mBillboardPattern, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "AmbientOcclusionScale", &mAmbientOcclusionFactor.x, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "AmbientOcclusionOffset", &mAmbientOcclusionFactor.y, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "LightMapScale", &mAmbientOcclusionFactor.z, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "LightMapOffset", &mAmbientOcclusionFactor.w, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLightGroup", &mLightGroup, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMaxLightNum", reinterpret_cast<MT_MFUNC>(&::uGrass::getMaxLightNum), reinterpret_cast<MT_MFUNC>(&::uGrass::setMaxLightNum), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mSH", &mSH, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpWind", reinterpret_cast<MtObject* *>(&mpWind), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPhase", &mPhase, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWindGroup", &mWindGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpDetailNormalMap", "resource", reinterpret_cast<MT_MFUNC>(&::uGrass::getDetailNormalTexture), reinterpret_cast<MT_MFUNC>(&::uGrass::setDetailNormalTexture), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mDetailNormalFactor", &mDetailNormalFactor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDetailNormalWrap", &mDetailNormalWrap, 0u, 0u);
}

MtUI* uGrass::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uGrass::sync() {
    if (mUsePointMap != mOldPointMap) {
        mOldPointMap = mUsePointMap;
        if (mUsePointMap) {
            (sGrass::mpInstance)->sGrass::initLightMask();
        } else {
            (sGrass::mpInstance)->sGrass::releaseLightMask();
        }
    }
}

__attribute__((weak)) void uGrass::move() {
    DDON_STUB("uGrass::move")
    /* stub */
}

__attribute__((weak)) void uGrass::draw(cDraw* pdraw) {
    DDON_STUB("uGrass::draw")
    /* stub */
}

void uGrass::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mOffset.x = absolute_offset.x;
    mOffset.y = absolute_offset.y;
    mOffset.z = absolute_offset.z;
    mOffset.pad_ = 0.0f;
}

static auto ddon_emit_0x01b5f620 __attribute__((used)) = &uGrass::setMaxLightNum;

static auto ddon_emit_0x01b5f610 __attribute__((used)) = &uGrass::getMaxLightNum;

static auto ddon_emit_0x01b5f630 __attribute__((used)) = &uGrass::getDetailNormalTexture;

void uGrass::setDetailNormalTexture(rTexture* ptex) {
    if (mpDetailNormalMap != nullptr) {
        mpDetailNormalMap->release();
    }
    mpDetailNormalMap = ptex;
    if (ptex == nullptr) {
        return;
    }
    ptex->addRef();
}

f32 uGrass::getFadeBeginDistance() const {
    return mFadeBeginDistanceOriginal;
}

void uGrass::setFadeBeginDistance(f32 NewFadeBeginDistance) {
    mFadeBeginDistanceOriginal = NewFadeBeginDistance;
    mFadeBeginDistance = NewFadeBeginDistance * (sGrass::mpInstance)->sGrass::getGrassFadeBeginDistanceMulValue();
}

void uGrass::reflectSystemValueUpdateFadeBeginDistance() {
    f32 t0 = mFadeBeginDistanceOriginal;
    mFadeBeginDistance = t0 * (sGrass::mpInstance)->sGrass::getGrassFadeBeginDistanceMulValue();
}

f32 uGrass::getFadeEndDistance() const {
    return mFadeEndDistanceOriginal;
}

void uGrass::setFadeEndDistance(f32 NewFadeEndDistance) {
    mFadeEndDistanceOriginal = NewFadeEndDistance;
    mFadeEndDistance = NewFadeEndDistance * (sGrass::mpInstance)->sGrass::getGrassFadeEndDistanceMulValue();
}

void uGrass::reflectSystemValueUpdateFadeEndDistance() {
    f32 t0 = mFadeEndDistanceOriginal;
    mFadeEndDistance = t0 * (sGrass::mpInstance)->sGrass::getGrassFadeEndDistanceMulValue();
}

f32 uGrass::getNearClipDistance() const {
    return mNearClipDistanceOriginal;
}

void uGrass::setNearClipDistance(f32 NewNearClipDistance) {
    mNearClipDistanceOriginal = NewNearClipDistance;
    mNearClipDistance = NewNearClipDistance * (sGrass::mpInstance)->sGrass::getGrassNearClipDistanceMulValue();
}

void uGrass::reflectSystemValueUpdateNearClipDistance() {
    f32 t0 = mNearClipDistanceOriginal;
    mNearClipDistance = t0 * (sGrass::mpInstance)->sGrass::getGrassNearClipDistanceMulValue();
}

f32 uGrass::getVisiblePercent() const {
    return mVisiblePercentOriginal;
}

__attribute__((weak)) void uGrass::setVisiblePercent(f32 NewVisiblePercent) {
    DDON_STUB("uGrass::setVisiblePercent")
    /* stub */
}

__attribute__((weak)) void uGrass::reflectSystemValueUpdateVisiblePercent() {
    DDON_STUB("uGrass::reflectSystemValueUpdateVisiblePercent")
    /* stub */
}

u32 uGrass::getShaderMode() {
    return mShaderMode;
}

void uGrass::setShaderMode(u32 mode) {
    mShaderModeOriginal = mShaderMode;
    u32 t0 = (sGrass::mpInstance)->sGrass::getGrassModeMinValue();
    mShaderMode = (mode < t0) ? t0 : mode;
    mAlphaTestEnable = false;
    switch ((mode < t0) ? t0 : mode) {
        case 0:
        {
            mVTFShadow = true;
            mUseVertexFog = true;
            mUsePointMap = true;
            mUseNormal = false;
            break;
        }
        case 1:
        {
            mVTFShadow = true;
            mUseVertexFog = true;
            mUsePointMap = true;
            mUseNormal = true;
            break;
        }
        case 2:
        {
            mVTFShadow = false;
            mUseVertexFog = true;
            mUsePointMap = true;
            mUseNormal = true;
            break;
        }
        case 3:
        {
            mVTFShadow = false;
            mUseVertexFog = false;
            mUsePointMap = false;
            mUseNormal = true;
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGrass::reflectSystemValueUpdateShaderMode() {
    u32 t0 = (sGrass::mpInstance)->sGrass::getGrassModeMinValue();
    mShaderMode = (mShaderModeOriginal < t0) ? t0 : mShaderModeOriginal;
    mAlphaTestEnable = false;
    switch ((mShaderModeOriginal < t0) ? t0 : mShaderModeOriginal) {
        case 0:
        {
            mVTFShadow = true;
            mUseVertexFog = true;
            mUsePointMap = true;
            mUseNormal = false;
            break;
        }
        case 1:
        {
            mVTFShadow = true;
            mUseVertexFog = true;
            mUsePointMap = true;
            mUseNormal = true;
            break;
        }
        case 2:
        {
            mVTFShadow = false;
            mUseVertexFog = true;
            mUsePointMap = true;
            mUseNormal = true;
            break;
        }
        case 3:
        {
            mVTFShadow = false;
            mUseVertexFog = false;
            mUsePointMap = false;
            mUseNormal = true;
            break;
        }
        default:
        {
            break;
        }
    }
}

static auto ddon_emit_0x01b5f5c0 __attribute__((used)) = &uGrass::getResource;

void uGrass::setResource(rGrass* pGrass) {
    if (mpGrass != nullptr) {
        mpGrass->release();
    }
    mpGrass = pGrass;
    if (pGrass == nullptr) {
        return;
    }
    pGrass->addRef();
}

__attribute__((weak)) void uGrass::updateWind() {
    DDON_STUB("uGrass::updateWind")
    /* stub */
}

__attribute__((weak)) void uGrass::setupVertices(cDraw* pdraw, rGrass::cSetting* psetting) {
    DDON_STUB("uGrass::setupVertices")
    /* stub */
}

__attribute__((weak)) void uGrass::drawCommonSetup(cDraw* pdraw) {
    DDON_STUB("uGrass::drawCommonSetup")
    /* stub */
}

__attribute__((weak)) void uGrass::drawDefault(cDraw* pdraw, uGrass::cRenderOperatorCDRAW<rGrass::cCluster>& ro) {
    DDON_STUB("uGrass::drawDefault")
    /* stub */
}

__attribute__((weak)) void uGrass::drawShadowReceiver(cDraw* pdraw, uGrass::cRenderOperatorCDRAW<rGrass::cCluster>& ro) {
    DDON_STUB("uGrass::drawShadowReceiver")
    /* stub */
}

__attribute__((weak)) void uGrass::drawPointMap(cDraw* pdraw) {
    DDON_STUB("uGrass::drawPointMap")
    /* stub */
}

inline uGrass::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGrass::MyDTI uGrass::DTI("uGrass", &::cUnit::DTI, 416ul, 0u, 0u);

MtObject* uGrass::MyDTI::newInstance() const {
    return new (16u) uGrass(static_cast<rGrass*>(nullptr));
}

template uGrass::cRenderOperatorCDRAW<rGrass::cCluster>::~cRenderOperatorCDRAW();

