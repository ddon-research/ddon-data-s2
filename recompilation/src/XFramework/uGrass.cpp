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

inline uGrass::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGrass::MyDTI uGrass::DTI("uGrass", &::cUnit::DTI, 416ul, 0u, 0u);

MtObject* uGrass::MyDTI::newInstance() const {
    return new (16u) uGrass(static_cast<rGrass*>(nullptr));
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

f32 uGrass::getVisiblePercent() const {
    return mVisiblePercentOriginal;
}

void uGrass::setVisiblePercent(f32 NewVisiblePercent) {
    f32 original = (NewVisiblePercent < 1.0f) ? NewVisiblePercent : 1.0f;
    mVisiblePercentOriginal = (original > 0.0f) ? original : 0.0f;
    f32 visible = mVisiblePercentOriginal * sGrass::getInstance()->getGrassVisiblePercentMulValue();
    visible = (visible < 1.0f) ? visible : 1.0f;
    mVisiblePercent = (visible > 0.0f) ? visible : 0.0f;
}

f32 uGrass::getFadeBeginDistance() const {
    return mFadeBeginDistanceOriginal;
}

f32 uGrass::getFadeEndDistance() const {
    return mFadeEndDistanceOriginal;
}

f32 uGrass::getNearClipDistance() const {
    return mNearClipDistanceOriginal;
}

void uGrass::setNearClipDistance(f32 NewNearClipDistance) {
    mNearClipDistanceOriginal = NewNearClipDistance;
    mNearClipDistance = NewNearClipDistance * (sGrass::mpInstance)->sGrass::getGrassNearClipDistanceMulValue();
}

u32 uGrass::getShaderMode() {
    return mShaderMode;
}

static auto ddon_emit_0x01b5f610 __attribute__((used)) = &uGrass::getMaxLightNum;

static auto ddon_emit_0x01b5f620 __attribute__((used)) = &uGrass::setMaxLightNum;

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

MtUI* uGrass::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uGrass::setup() {
    if (mUsePointMap) {
        (sGrass::mpInstance)->sGrass::initLightMask();
        mOldPointMap = mUsePointMap;
    } else {
        mOldPointMap = false;
    }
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

void uGrass::move() {
    if (sMain::getInstance()->isPause()) {
        return;
    }
    if (mpGrass == nullptr) {
        return;
    }
    f32* pFadeBegin;
    f32* pFadeEnd;
    if (!mForcedFade && sGrass::getInstance()->mForcedFade) {
        pFadeEnd = &sGrass::getInstance()->mFadeEndDistance;
        pFadeBegin = &sGrass::getInstance()->mFadeBeginDistance;
    } else {
        pFadeBegin = &mFadeBeginDistance;
        pFadeEnd = &mFadeEndDistance;
    }
    f32 fadeBegin = *pFadeBegin;
    f32 fadeEnd = *pFadeEnd;
    f32 invRange = 1.0f / (fadeEnd - fadeBegin);
    mFadeParam.x = invRange * fadeEnd + 0.5f;
    mFadeParam.y = -invRange;
    mFadeParam.z = fadeBegin;
    mFadeParam.w = fadeEnd;
    if (mpWind != nullptr && mpWind->isEnable()) {
        f32 dt = sMain::getInstance()->getDeltaTime() / sMain::getInstance()->getFps();
        mWindUpdateTime += dt;
        mElapsedTime += mPhase * dt;
        mElapsedTime = fmodf(mElapsedTime, 6.28318548f);
        updateWind();
        mGlobalWindParam.z = mElapsedTime;
        mGlobalWindParam.w = sinf((mWindUpdateTime - 0.5) * 3.14159265f) * 0.5f + 0.5f;
        for (u32 i = 0; i < rGrass::MAX_SETTING; ++i) {
            mpGrass->getSettingList()[i].getGlobalWindParam()->z = mGlobalWindParam.z;
            mpGrass->getSettingList()[i].getGlobalWindParam()->w = mGlobalWindParam.w;
        }
    } else {
        mpWind = nullptr;
    }
}

__attribute__((weak)) void uGrass::updateWind() {
    DDON_STUB("uGrass::updateWind")
    /* stub */
}

void uGrass::setupVertices(cDraw* pdraw, rGrass::cSetting* psetting) {
    if (mpGrass->getGrassType() == rGrass::GT_CHAIN) {
        pdraw->setConstantBuffer(0x2f7, static_cast<const nDraw::ConstantTable*>(static_cast<const void*>(&psetting->mChain)), 0);
    } else {
        f32 width = psetting->getScale();
        f32 height = width * psetting->getAspect() * 2.0f;
        f32 cb = psetting->getCurveBeginValue();
        f32 ce = psetting->getCurveEndValue();
        MtVector4 BB[4];
        MtVector3 BD;
        if (mFixedBillboardEnable) {
            BB[0] = MtVector4(-width, 0.0f, -0.0f, cb);
            BB[1] = MtVector4(width, 0.0f, 0.0f, cb);
            BB[2] = MtVector4(-width, height, -0.0f, ce);
            BB[3] = MtVector4(width, height, 0.0f, ce);
        } else {
            MtVector3 ray = pdraw->getCameraDir();
            f32 pitch = -asinf(ray.y * (1.0f / ray.length()));
            pitch = pitch > 1.2f ? 1.2f : pitch;
            pitch = pitch < -1.2f ? -1.2f : pitch;
            MtMatrix rot;
            rot.setRotateX(pitch);
            rot *= pdraw->getViewInverseMat();
            if (pdraw->isClockwise()) {
                BB[0] = MtVector4(-width, 0.0f, 0.0f, 0.0f).transformNormal(rot);
                BB[1] = MtVector4(width, 0.0f, 0.0f, 0.0f).transformNormal(rot);
                BB[2] = MtVector4(-width, height, 0.0f, 0.0f).transformNormal(rot);
                BB[3] = MtVector4(width, height, 0.0f, 0.0f).transformNormal(rot);
            } else {
                BB[0] = MtVector4(width, 0.0f, 0.0f, 0.0f).transformNormal(rot);
                BB[1] = MtVector4(-width, 0.0f, 0.0f, 0.0f).transformNormal(rot);
                BB[2] = MtVector4(width, height, 0.0f, 0.0f).transformNormal(rot);
                BB[3] = MtVector4(-width, height, 0.0f, 0.0f).transformNormal(rot);
            }
            BB[0].w = cb;
            BB[1].w = cb;
            BB[2].w = ce;
            BB[3].w = ce;
        }
        BD = MtVector3(BB[0] - BB[1]).normalize();
        nDraw::ConstantTable* pctGrass = pdraw->beginConstantBuffer(0x2f8, true);
        if (pctGrass != nullptr) {
            pctGrass->setVectorArrayF(0x4c00, BB[0], 4);
            pctGrass->setVectorF(0x800, BD);
            pdraw->endConstantBuffer(0x2f8);
        }
    }
}

__attribute__((weak)) void uGrass::drawCommonSetup(cDraw* pdraw) {
    DDON_STUB("uGrass::drawCommonSetup")
    /* stub */
}

__attribute__((weak)) void uGrass::drawDefault(cDraw* pdraw, uGrass::cRenderOperatorCDRAW<rGrass::cCluster>& ro) {
    DDON_STUB("uGrass::drawDefault")
    /* stub */
}

__attribute__((weak)) void uGrass::drawPointMap(cDraw* pdraw) {
    DDON_STUB("uGrass::drawPointMap")
    /* stub */
}

void uGrass::drawShadowReceiver(cDraw* pdraw, uGrass::cRenderOperatorCDRAW<rGrass::cCluster>& ro) {
    drawCommonSetup(pdraw);
    pdraw->setAlphaTest(true, nDraw::CMP_GREATER_EQUAL, static_cast<u8>(mAlphaTestThreshold * 255.0f), mAlphaTestEnable);
    pdraw->setPrimitiveTopology(nDraw::PT_TRIANGLELIST);
    u32 PASS = 4 - ((pdraw->getDrawMode() & nDraw::MODE_SHADOW0_RECV) != 0);
    pdraw->setTechnique(0xc5357b41, PASS, 0x172f3b44);
    const SO_HANDLE blend_states[2][2] = {{246227562, 2107916907}, {1157030510, 939491951}};
    const u32 RECV_NO = (pdraw->getDrawMode() & nDraw::MODE_SHADOW0_RECV) == 0;
    const u32 MULTI_SHADOW = pdraw->getConstantBuffer(603)->getScalarB(0);
    pdraw->setBlendState(blend_states[MULTI_SHADOW][RECV_NO], MtColor::White);
    for (u32 i = 0; i < 8; ++i) {
        rGrass::cSetting* psetting = &mpGrass->mSettingList[i];
        if (psetting->mRatio == 0.0f) {
            continue;
        }
        if (psetting->mpAlbedoMap == nullptr) {
            pdraw->setTexture(0x29f233cb, nullptr);
        } else {
            pdraw->setTexture(0x29f233cb, psetting->mpAlbedoMap->getHandle());
        }
        setupVertices(pdraw, psetting);
        nDraw::ConstantTable* pctRoot = pdraw->beginConstantBuffer(761, true);
        if (pctRoot != nullptr) {
            pctRoot->setVectorF(0xc00, &psetting->mGlobalWindParam.x);
            pdraw->endConstantBuffer(761);
        }
        ro.draw(nDraw::PASS_LIGHT_MASK, mHorizontalReduction, 1001 + i * 256, psetting->mBegin, psetting->mWidth, mWindGroup);
    }
    pdraw->setAlphaTest(false, nDraw::CMP_ALWAYS, 0, true);
}

__attribute__((weak)) void uGrass::draw(cDraw* pdraw) {
    DDON_STUB("uGrass::draw")
    /* stub */
}

void uGrass::setFadeBeginDistance(f32 NewFadeBeginDistance) {
    mFadeBeginDistanceOriginal = NewFadeBeginDistance;
    mFadeBeginDistance = NewFadeBeginDistance * (sGrass::mpInstance)->sGrass::getGrassFadeBeginDistanceMulValue();
}

void uGrass::reflectSystemValueUpdateFadeBeginDistance() {
    f32 t0 = mFadeBeginDistanceOriginal;
    mFadeBeginDistance = t0 * (sGrass::mpInstance)->sGrass::getGrassFadeBeginDistanceMulValue();
}

void uGrass::setFadeEndDistance(f32 NewFadeEndDistance) {
    mFadeEndDistanceOriginal = NewFadeEndDistance;
    mFadeEndDistance = NewFadeEndDistance * (sGrass::mpInstance)->sGrass::getGrassFadeEndDistanceMulValue();
}

void uGrass::reflectSystemValueUpdateFadeEndDistance() {
    f32 t0 = mFadeEndDistanceOriginal;
    mFadeEndDistance = t0 * (sGrass::mpInstance)->sGrass::getGrassFadeEndDistanceMulValue();
}

void uGrass::reflectSystemValueUpdateNearClipDistance() {
    f32 t0 = mNearClipDistanceOriginal;
    mNearClipDistance = t0 * (sGrass::mpInstance)->sGrass::getGrassNearClipDistanceMulValue();
}

void uGrass::reflectSystemValueUpdateVisiblePercent() {
    f32 visible = mVisiblePercentOriginal * sGrass::getInstance()->getGrassVisiblePercentMulValue();
    visible = (visible < 1.0f) ? visible : 1.0f;
    mVisiblePercent = (visible > 0.0f) ? visible : 0.0f;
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

void uGrass::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mOffset.x = absolute_offset.x;
    mOffset.y = absolute_offset.y;
    mOffset.z = absolute_offset.z;
    mOffset.pad_ = 0.0f;
}

const MtDTI& uGrass::getDTI() const {
    return uGrass::DTI;
}

template uGrass::cRenderOperatorCDRAW<rGrass::cCluster>::~cRenderOperatorCDRAW();

