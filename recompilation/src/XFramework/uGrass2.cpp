// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <ymath.h>
#include "uGrass2.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nDrawConstantTable.h"
#include "nDrawResource.h"
#include "nDrawShader.h"
#include "rGrass.h"
#include "rGrass2.h"
#include "sGrass.h"
#include "sScene.h"
#include "sShader2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uGrass2::usage() {
}

const MtDTI& uGrass2::getDTI() const {
    return uGrass2::DTI;
}

__attribute__((noinline)) uGrass2::~uGrass2() {
    DDON_STUB("uGrass2::~uGrass2")
    /* stub */
}

void uGrass2::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpGrass", "resource", reinterpret_cast<MT_MFUNC>(&::uGrass2::getResource), reinterpret_cast<MT_MFUNC>(&::uGrass2::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mFadeBeginDistance", &mFadeBeginDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFadeEndDistance", &mFadeEndDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNearClipDistance", &mNearClipDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFadeCurve", &mFadeCurve, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mForcedFade", &mForcedFade, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVisiblePercent", &mVisiblePercent, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPopping", &mPopping, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRenderMode", &mRenderMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTextureQuality", &mTextureQuality, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPCFType", &mPCFType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mZPrepassEnable", &mZPrepassEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBillboardMode", &mBillboardMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "AmbientOcclusionScale", &mAmbientOcclusion.x, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "AmbientOcclusionOffset", &mAmbientOcclusion.y, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "LightMapScale", &mAmbientOcclusion.z, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "LightMapOffset", &mAmbientOcclusion.w, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColorTweak", &mColorTweak, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLightGroup", &mLightGroup, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxLightNum", &mMaxLightNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSH", &mSH, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWindGroup", &mWindGroup, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOneFrameTrial", &mOneFrameTrial, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCacheBeginDistance", &mCacheBeginDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDebug", &mDebug, 0u, 0u);
}

MtUI* uGrass2::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uGrass2::setup() {
    (sGrass::mpInstance)->sGrass::addGrass(static_cast<MtObject*>(this));
}

__attribute__((weak)) void uGrass2::move() {
    DDON_STUB("uGrass2::move")
    /* stub */
}

__attribute__((weak)) void uGrass2::sync() {
    DDON_STUB("uGrass2::sync")
    /* stub */
}

void uGrass2::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mOffset.x = absolute_offset.x;
    mOffset.y = absolute_offset.y;
    mOffset.z = absolute_offset.z;
    mOffset.pad_ = 0.0f;
}

__attribute__((weak)) void uGrass2::draw(cDraw* pdraw) {
    DDON_STUB("uGrass2::draw")
    /* stub */
}

__attribute__((weak)) void uGrass2::setResource(rGrass2* p_resource) {
    DDON_STUB("uGrass2::setResource")
    /* stub */
}

rGrass2* uGrass2::getResource() {
    return mpGrass;
}

__attribute__((weak)) void uGrass2::drawPoint(cDraw* pdraw) {
    DDON_STUB("uGrass2::drawPoint")
    /* stub */
}

__attribute__((weak)) void uGrass2::setupCommon(cDraw* pdraw) {
    DDON_STUB("uGrass2::setupCommon")
    /* stub */
}

__attribute__((weak)) void uGrass2::setupTriangle(cDraw* pdraw) {
    DDON_STUB("uGrass2::setupTriangle")
    /* stub */
}

__attribute__((weak)) void uGrass2::setupPoint(cDraw* pdraw) {
    DDON_STUB("uGrass2::setupPoint")
    /* stub */
}

__attribute__((weak)) u32 uGrass2::drawEntry(cDraw* pdraw, uGrass2::Entry* p_entry) {
    DDON_STUB("uGrass2::drawEntry")
    return {};
}

__attribute__((weak)) void uGrass2::drawShadowReceiver(cDraw* pdraw) {
    DDON_STUB("uGrass2::drawShadowReceiver")
    /* stub */
}

__attribute__((weak)) void uGrass2::drawDefault(cDraw* pdraw) {
    DDON_STUB("uGrass2::drawDefault")
    /* stub */
}

__attribute__((weak)) nDraw::ConstantTable* uGrass2::calcBillboard(cDraw* pdraw, rGrass::cSetting& setting, const MtMatrix& billboard_matrix) {
    DDON_STUB("uGrass2::calcBillboard")
    return nullptr;
}

inline uGrass2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGrass2::MyDTI uGrass2::DTI("uGrass2", &::cUnit::DTI, 40992ul, 0u, 0u);

__attribute__((weak)) MtObject* uGrass2::MyDTI::newInstance() const {
    DDON_STUB("uGrass2::MyDTI::newInstance")
    return nullptr;
}

