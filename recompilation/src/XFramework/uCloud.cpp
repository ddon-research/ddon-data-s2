// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <ymath.h>
#include "uCloud.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtRandom.h"
#include "cDraw.h"
#include "cPrim.h"
#include "cPrimTexHandle.h"
#include "cResource.h"
#include "cUnit.h"
#include "nPrim.h"
#include "rCloud.h"
#include "sMain.h"
#include "sPrimitive.h"
#include "sUnit.h"
#include "uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uCloud::usage() {
}

const MtDTI& uCloud::getDTI() const {
    return uCloud::DTI;
}

uCloud::~uCloud() {
    MtMemoryAllocator::getAllocator(uCloud::DTI)->memFree(static_cast<void*>(mpParticleArray));
    if (mpResource == nullptr) {
        return;
    }
    mpResource->release();
    mpResource = nullptr;
}

MtUI* uCloud::createUI(MtProperty& prop) {
    return this->uCoord::createUI(prop);
}

void uCloud::createProperty(MtPropertyList& s) {
    this->uCoord::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mTimer", &mTimer, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStandBy", &mStandBy, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpResource", "resource", static_cast<void*>(&mpResource), 0u, 0u);
}

__attribute__((weak)) void uCloud::move() {
    DDON_STUB("uCloud::move")
    /* stub */
}

__attribute__((weak)) void uCloud::draw(cDraw* pdraw) {
    DDON_STUB("uCloud::draw")
    /* stub */
}

__attribute__((weak)) void uCloud::reset() {
    DDON_STUB("uCloud::reset")
    /* stub */
}

__attribute__((weak)) void uCloud::drawParticle(cDraw* pdraw, f32 alpha) {
    DDON_STUB("uCloud::drawParticle")
    /* stub */
}

inline uCloud::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCloud::MyDTI uCloud::DTI("uCloud", &::uCoord::DTI, 336ul, 0u, 0u);

__attribute__((weak)) MtObject* uCloud::MyDTI::newInstance() const {
    DDON_STUB("uCloud::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uCloudControl::getDTI() const {
    return uCloudControl::DTI;
}

uCloudControl::uCloudControl() {
    mScale = 1.0f;
    mMode = 0;
    mCenter = MtVector3(0.0f, 200000.0f, 0.0f);
    mInnerRadius = 0.0f;
    mOuterRadius = 2000000.0f;
    mAxis0 = 2000000.0f;
    mAxis1 = 2000000.0f;
    mAxisAngle = 0.0f;
    mThickness = 50000.0f;
    mFreq = 10.0f;
    mWind = MtVector3::Zero;
    mFar = 1000000.0f;
    mSunDirection = MtVector3::AxisY;
    mAmbientColor = MtColor::Black;
    for (u32 i = 0; i < 4; i++) {
        mpResourceArray[i] = nullptr;
        mAppearanceRatio[i] = 1.0f;
    }
    mGenerate = false;
    mTimer = 0.0f;
    mCloudLine = 10;
    mPlaybackSpeed = 1.0f;
    mMaxCloudRadius = 10000.0f;
    mPresetNum = 100;
    mPresetSkip = 1000;
    setDrawMode(1);
}

uCloudControl::~uCloudControl() {
    if (mpResourceArray[0] != nullptr) {
        mpResourceArray[0]->cResource::release();
        mpResourceArray[0] = nullptr;
    }
    if (mpResourceArray[1] != nullptr) {
        mpResourceArray[1]->cResource::release();
        mpResourceArray[1] = nullptr;
    }
    if (mpResourceArray[2] != nullptr) {
        mpResourceArray[2]->cResource::release();
        mpResourceArray[2] = nullptr;
    }
    if (mpResourceArray[3] == nullptr) {
        return;
    }
    mpResourceArray[3]->cResource::release();
    mpResourceArray[3] = nullptr;
}

MtUI* uCloudControl::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uCloudControl::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mMode", &mMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCenter", &mCenter, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScale", &mScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInnerRadius", &mInnerRadius, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOuterRadius", &mOuterRadius, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAxis0", &mAxis0, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAxis1", &mAxis1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAxisAngle", &mAxisAngle, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mThickness", &mThickness, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFar", &mFar, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFreq", &mFreq, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCloudLine", &mCloudLine, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Start", static_cast<MT_MFUNC>(&::uCloudControl::start), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "Stop", static_cast<MT_MFUNC>(&::uCloudControl::stop), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "mWind", &mWind, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSunDirection", &mSunDirection, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSunColor", &mSunColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAmbientColor", &mAmbientColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPlaybackSpeed", &mPlaybackSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPresetNum", &mPresetNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPresetSkip", &mPresetSkip, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Preset", static_cast<MT_MFUNC>(&::uCloudControl::presetEvent), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "mpResourceArray", "resource", static_cast<void*>(&mpResourceArray[0]), 32u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mAppearanceRatio", &mAppearanceRatio[0], 32u, 4u);
}

__attribute__((weak)) void uCloudControl::move() {
    DDON_STUB("uCloudControl::move")
    /* stub */
}

void uCloudControl::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mCenter.x = offset.x + mCenter.x;
    mCenter.y = offset.y + mCenter.y;
    mCenter.z = offset.z + mCenter.z;
}

MtVector3 uCloudControl::getCenterPos() const {
    return mCenter;
}

void uCloudControl::setSunDirection(const MtVector3& dir) {
    mSunDirection.x = dir.x;
    mSunDirection.y = dir.y;
    mSunDirection.z = dir.z;
    mSunDirection.pad_ = 0.0f;
}

void uCloudControl::setSunColor(const MtVector3& c) {
    mSunColor.x = c.x;
    mSunColor.y = c.y;
    mSunColor.z = c.z;
    mSunColor.pad_ = 0.0f;
}

void uCloudControl::setAmbientColor(MtColor c) {
    mAmbientColor.rgba = c.rgba;
}

void uCloudControl::start() {
    mGenerate = true;
    mTimer = mFreq;
}

void uCloudControl::stop() {
    mGenerate = false;
}

__attribute__((weak)) void uCloudControl::preset(u32 num, u32 skip_frame) {
    DDON_STUB("uCloudControl::preset")
    /* stub */
}

__attribute__((weak)) void uCloudControl::setupCloud(uCloud* pu) {
    DDON_STUB("uCloudControl::setupCloud")
    /* stub */
}

void uCloudControl::presetEvent() {
    preset(mPresetNum, mPresetSkip);
}

inline uCloudControl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCloudControl::MyDTI uCloudControl::DTI("uCloudControl", &::cUnit::DTI, 272ul, 0u, 0u);

MtObject* uCloudControl::MyDTI::newInstance() const {
    return new (16u) uCloudControl;
}

