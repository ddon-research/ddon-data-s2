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
#include "../MT/MtPrimitive3D.h"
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

inline uCloud::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCloud::MyDTI uCloud::DTI("uCloud", &::uCoord::DTI, 336ul, 0u, 0u);

inline uCloudControl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCloudControl::MyDTI uCloudControl::DTI("uCloudControl", &::cUnit::DTI, 272ul, 0u, 0u);

MtObject* uCloud::MyDTI::newInstance() const {
    return new (16u) uCloud(nullptr);
}

void uCloud::usage() {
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

void uCloud::draw(cDraw* pdraw) {
    if (mpResource == nullptr || mStandBy) {
        return;
    }
    if (pdraw->intersectSphere(MtSphere(mPos, mBoundaryRadius)) < 0) {
        return;
    }
    f32 alpha = 1.0f;
    if (mpControl != nullptr) {
        MtVector3 dir = mPos - MtVector3(pdraw->getCameraPos());
        f32 l = sqrtf(dir.x * dir.x + dir.z * dir.z);
        f32 f = mBoundaryRadius + mpControl->getFar();
        if (l >= f) {
            alpha = (f - l) / mBoundaryRadius;
            if (alpha < 0.0f) {
                return;
            }
            if (alpha > 1.0f) {
                alpha = 1.0f;
            }
        }
    }
    drawParticle(pdraw, alpha);
}

__attribute__((weak)) void uCloud::drawParticle(cDraw* pdraw, f32 alpha) {
    DDON_STUB("uCloud::drawParticle")
    /* stub */
}

void uCloud::reset() {
    MtMemoryAllocator::getAllocator(uCloud::DTI)->memFree(mpParticleArray);
    mpParticleArray = nullptr;
    mParticleNum = 0;
    if (mpResource != nullptr) {
        if (mpResource->getRandomSeed() < 0) {
            mRandom.init(MtRandom::getInstance().randomU32());
        } else {
            mRandom.init(mpResource->getRandomSeed());
        }
        mParticleNum = mpResource->getParticleNum();
        mpParticleArray = static_cast<Particle*>(MtMemoryAllocator::getAllocator(uCloud::DTI)->memAlloc(sizeof(Particle) * mParticleNum, 16));
        memset(mpParticleArray, 0, sizeof(Particle) * mParticleNum);
        Particle* p = mpParticleArray;
        mDissipationPeriod = 0;
        for (u32 i = 0; i < mParticleNum; i++, p++) {
            p->mPos = mpResource->getGeneratePoint(i);
            p->mPos.x += (mRandom.randomF32() * 2.0f - 1.0f) * mpResource->getPointFluctuation();
            p->mPos.y += (mRandom.randomF32() * 2.0f - 1.0f) * mpResource->getPointFluctuation();
            p->mPos.z += (mRandom.randomF32() * 2.0f - 1.0f) * mpResource->getPointFluctuation();
            p->mVelocity = mpResource->getGenerateVelocity(i);
            p->mVelocity.x += (mRandom.randomF32() * 2.0f - 1.0f) * mpResource->getVelocityFluctuation();
            p->mVelocity.y += (mRandom.randomF32() * 2.0f - 1.0f) * mpResource->getVelocityFluctuation();
            p->mVelocity.z += (mRandom.randomF32() * 2.0f - 1.0f) * mpResource->getVelocityFluctuation();
            p->mAlpha = 0.0f;
            s32 wait_time = mpResource->getWaitTime(i);
            wait_time += ((mRandom.randomU32() & 0xffff) * mpResource->getWaitTimeFluctuation() >> 16);
            wait_time -= mpResource->getWaitTimeFluctuation() / 2;
            p->mWaitTime = wait_time < 0 ? 0 : (wait_time < 65535 ? static_cast<u16>(wait_time) : 65535);
            p->mTexcoord[0] = mpResource->getTexcoord(i)[0];
            p->mTexcoord[1] = mpResource->getTexcoord(i)[1];
            p->mTexcoord[2] = mpResource->getTexcoord(i)[2];
            p->mTexcoord[3] = mpResource->getTexcoord(i)[3];
            p->mSize = mpResource->getGenerateSize(i) + (mRandom.randomF32() * 2.0f - 1.0f) * mpResource->getSizeFluctuation();
            if (p->mTexcoord[3] != 0 && p->mTexcoord[2] != p->mTexcoord[3]) {
                p->mAspect = static_cast<f32>(p->mTexcoord[2]) / static_cast<f32>(p->mTexcoord[3]);
            } else {
                p->mAspect = 1.0f;
            }
            p->mAspect *= mpResource->getAspectRatio(i);
            if ((mpResource->getAttribute() & 1) && (MtRandom::getInstance().randomU32() & 0x8000)) {
                p->mAspect = -p->mAspect;
            }
            if ((mpResource->getAttribute() & 2) && (MtRandom::getInstance().randomU32() & 0x8000)) {
                p->mAspect = -p->mAspect;
                p->mSize = -p->mSize;
            }
            mDissipationPeriod = p->mWaitTime > mDissipationPeriod ? p->mWaitTime : mDissipationPeriod;
        }
    } else {
        mpParticleArray = nullptr;
    }
    mTimer = 0.0f;
}

MtObject* uCloudControl::MyDTI::newInstance() const {
    return new (16u) uCloudControl;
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
    s << MtProperty(static_cast<MtObject*>(this), "Start", static_cast<MT_MFUNC>(&::uCloudControl::start), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Stop", static_cast<MT_MFUNC>(&::uCloudControl::stop), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWind", &mWind, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSunDirection", &mSunDirection, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSunColor", &mSunColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAmbientColor", &mAmbientColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPlaybackSpeed", &mPlaybackSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPresetNum", &mPresetNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPresetSkip", &mPresetSkip, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Preset", static_cast<MT_MFUNC>(&::uCloudControl::presetEvent), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpResourceArray", "resource", static_cast<void*>(&mpResourceArray[0]), 32u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mAppearanceRatio", &mAppearanceRatio[0], 32u, 4u);
}

void uCloudControl::start() {
    mGenerate = true;
    mTimer = mFreq;
}

void uCloudControl::stop() {
    mGenerate = false;
}

void uCloudControl::presetEvent() {
    preset(mPresetNum, mPresetSkip);
}

void uCloudControl::move() {
    if (!mGenerate) {
        return;
    }
    f32 dt = getDeltaTime() / sMain::getInstance()->getFps();
    mTimer -= dt;
    while (mTimer < 0.0f) {
        uCloud* pu = new (16u) uCloud(this);
        if (pu == nullptr) {
            return;
        }
        setupCloud(pu);
        pu->mStandBy = false;
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(mCloudLine), pu, u64(0));
        mTimer += mFreq;
    }
}

void uCloudControl::setupCloud(uCloud* pu) {
    MtVector3 pos = mCenter;
    if (mMode == CT_CYLINDER) {
        f32 y = (MtRandom::getInstance().randomF32() - 0.5f) * mThickness;
        f32 rad = MtRandom::getInstance().randomF32() * 2.0f * 3.14159274f;
        f32 in_r = mInnerRadius / mOuterRadius;
        in_r *= in_r;
        f32 u = MtRandom::getInstance().randomF32() * (1.0f - in_r) + in_r;
        f32 su = sqrtf(u) * mOuterRadius;
        f32 x = su * sinf(rad);
        f32 z = su * cosf(rad);
        pos.x += x;
        pos.y += y;
        pos.z += z;
    } else {
        f32 y = (MtRandom::getInstance().randomF32() - 0.5f) * mThickness;
        f32 a0 = (MtRandom::getInstance().randomF32() - 0.5f) * mAxis0;
        f32 a1 = (MtRandom::getInstance().randomF32() - 0.5f) * mAxis1;
        f32 rad = mAxisAngle * 0.0174532942f;
        f32 x = a0 * cosf(rad) - a1 * sinf(rad);
        f32 z = a0 * sinf(rad) + a1 * cosf(rad);
        pos.x += x;
        pos.y += y;
        pos.z += z;
    }
    pos.pad_ = 0.0f;
    pu->setPos(pos);
    pu->setAngle(MtRandom::getInstance().randomF32() * 2.0f * 3.14159274f);
    f32 total_ratio = 0.0f;
    rCloud* res[mMaxCloudResource];
    f32 ratio[mMaxCloudResource];
    u32 num = 0;
    for (u32 i = 0; i < mMaxCloudResource; i++) {
        if (mpResourceArray[i] != nullptr) {
            res[num] = mpResourceArray[i];
            ratio[num] = mAppearanceRatio[i];
            total_ratio += mAppearanceRatio[i];
            num++;
        }
    }
    if (num > 0) {
        f32 r = MtRandom::getInstance().randomF32() * total_ratio;
        f32 cr = 0.0f;
        for (u32 i = 0; i < num; i++) {
            cr += ratio[i];
            if (cr > r) {
                pu->setResource(res[i]);
                break;
            }
        }
    }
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

void uCloudControl::preset(u32 num, u32 skip_frame) {
    for (; num > 0; num--) {
        uCloud* pu = new (16u) uCloud(this);
        if (pu == nullptr) {
            return;
        }
        setupCloud(pu);
        pu->skip(static_cast<f32>(MtRandom::getInstance().nrand() % skip_frame));
        if (pu->isEnable()) {
            sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(mCloudLine), pu, u64(0));
            pu->mStandBy = false;
        }
    }
}

const MtDTI& uCloud::getDTI() const {
    return uCloud::DTI;
}

const MtDTI& uCloudControl::getDTI() const {
    return uCloudControl::DTI;
}

inline void* uCloud::operator new(size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI)->memAlloc(sz, align, DTI.getID());
}

inline void uCloud::setResource(rCloud* pres) {
    if (mpResource == pres) {
        return;
    }
    mpResource = pres;
    if (mpResource != nullptr) {
        mpResource->addRef();
    }
    reset();
}

inline void uCloud::skip(f32) {
    // unproven
}

inline uCloud::uCloud(uCloudControl* pcontrol) {
    mpControl = pcontrol;
    mTimer = 0.0f;
    mDissipationCount = 0;
    mDissipationPeriod = 0;
    mpParticleArray = nullptr;
    mpResource = nullptr;
    mStandBy = true;
    mBoundaryRadius = 1.0f;
    setDrawMode(1);
}

inline f32 uCloudControl::getFar() const {
    return mFar;
}

inline void* uCloudControl::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uCloudControl::DTI.::MtDTI::getID());
}

