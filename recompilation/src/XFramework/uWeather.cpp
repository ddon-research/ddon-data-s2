// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uWeather.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cUnit.h"
#include "nDraw.h"
#include "sUnit.h"
#include "uCloud.h"
#include "uLight.h"
#include "uSky.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uWeather::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uWeather::MyDTI uWeather::DTI("uWeather", &::cUnit::DTI, 2496ul, 0u, 0u);

MtObject* uWeather::MyDTI::newInstance() const {
    return new (16u) uWeather;
}

void uWeather::usage() {
}

uWeather::~uWeather() {
    if (mpInfiniteLight != nullptr) {
        if ((mpInfiniteLight->mBeFlag - 1u) <= 1u) {
            mpInfiniteLight->kill();
        }
    }
    if (mpHemiSphereLight == nullptr) {
        return;
    }
    if ((mpHemiSphereLight->mBeFlag - 1u) <= 1u) {
        mpHemiSphereLight->kill();
    }
}

void uWeather::setup() {
    if (mpInfiniteLight == nullptr) {
        uInfiniteLight* t0 = new (16u) uInfiniteLight;
        mpInfiniteLight = t0;
        t0->mColor.x = MtVector3::Zero.x;
        t0->mColor.y = MtVector3::Zero.y;
        t0->mColor.z = MtVector3::Zero.z;
        t0->mColor.pad_ = 0.0f;
        (sUnit::mpInstance)->sUnit::addBottom(static_cast<MOVE_LINE>(mLightUnitLine), static_cast<cUnit*>(t0), u64(0));
        if (mpHemiSphereLight == nullptr) {
            uHemiSphereLight* t1 = new (16u) uHemiSphereLight;
            mpHemiSphereLight = t1;
            t1->mColor.x = MtVector3::Zero.x;
            t1->mColor.y = MtVector3::Zero.y;
            t1->mColor.z = MtVector3::Zero.z;
            t1->mColor.pad_ = 0.0f;
            t1->mRevColor.x = MtVector3::Zero.x;
            t1->mRevColor.y = MtVector3::Zero.y;
            t1->mRevColor.z = MtVector3::Zero.z;
            t1->mRevColor.pad_ = 0.0f;
            (sUnit::mpInstance)->sUnit::addBottom(static_cast<MOVE_LINE>(mLightUnitLine), static_cast<cUnit*>(t1), u64(0));
            mSkyUnit.uSky::setup();
            (&mCloudUnit[0])->setup();
            (&mCloudUnit[1])->setup();
            (&mCloudUnit[2])->setup();
            (&mCloudUnit[3])->setup();
        } else {
            mSkyUnit.uSky::setup();
            (&mCloudUnit[0])->setup();
            (&mCloudUnit[1])->setup();
            (&mCloudUnit[2])->setup();
            (&mCloudUnit[3])->setup();
        }
    } else {
        if (mpHemiSphereLight == nullptr) {
            uHemiSphereLight* t1 = new (16u) uHemiSphereLight;
            mpHemiSphereLight = t1;
            t1->mColor.x = MtVector3::Zero.x;
            t1->mColor.y = MtVector3::Zero.y;
            t1->mColor.z = MtVector3::Zero.z;
            t1->mColor.pad_ = 0.0f;
            t1->mRevColor.x = MtVector3::Zero.x;
            t1->mRevColor.y = MtVector3::Zero.y;
            t1->mRevColor.z = MtVector3::Zero.z;
            t1->mRevColor.pad_ = 0.0f;
            (sUnit::mpInstance)->sUnit::addBottom(static_cast<MOVE_LINE>(mLightUnitLine), static_cast<cUnit*>(t1), u64(0));
            mSkyUnit.uSky::setup();
            (&mCloudUnit[0])->setup();
            (&mCloudUnit[1])->setup();
            (&mCloudUnit[2])->setup();
            (&mCloudUnit[3])->setup();
        } else {
            mSkyUnit.uSky::setup();
            (&mCloudUnit[0])->setup();
            (&mCloudUnit[1])->setup();
            (&mCloudUnit[2])->setup();
            (&mCloudUnit[3])->setup();
        }
    }
    mStandBy = false;
}

MtUI* uWeather::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uWeather::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mInfiniteLightScale", &mInfiniteLightScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHemiSphereLightScale", &mHemiSphereLightScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCloudSunColorScale", &mCloudSunColorScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCloudAmbientColorScale", &mCloudAmbientColorScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mLightUnitLine", reinterpret_cast<MT_MFUNC>(&::uWeather::getLightUnitLine), reinterpret_cast<MT_MFUNC>(&::uWeather::setLightUnitLine), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mSkyUnit", static_cast<MtObject*>(&mSkyUnit), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCloudUnit", static_cast<MtObject*>(&mCloudUnit[0]), 32u, 4u);
}

u32 uWeather::getLightUnitLine() const {
    return mLightUnitLine;
}

void uWeather::setLightUnitLine(u32 l) {
    mLightUnitLine = l;
    if (!mStandBy) {
        if (mpInfiniteLight != nullptr) {
            if ((mpInfiniteLight->mBeFlag - 1u) <= 1u) {
                mpInfiniteLight->kill();
                mpInfiniteLight = nullptr;
                uInfiniteLight* t0 = new (16u) uInfiniteLight;
                mpInfiniteLight = t0;
                t0->mColor.x = MtVector3::Zero.x;
                t0->mColor.y = MtVector3::Zero.y;
                t0->mColor.z = MtVector3::Zero.z;
                t0->mColor.pad_ = 0.0f;
                (sUnit::mpInstance)->sUnit::addBottom(static_cast<MOVE_LINE>(mLightUnitLine), static_cast<cUnit*>(t0), u64(0));
                if (mpHemiSphereLight != nullptr) {
                    if ((mpHemiSphereLight->mBeFlag - 1u) <= 1u) {
                        mpHemiSphereLight->kill();
                        mpHemiSphereLight = nullptr;
                        uHemiSphereLight* t1 = new (16u) uHemiSphereLight;
                        mpHemiSphereLight = t1;
                        t1->mColor.x = MtVector3::Zero.x;
                        t1->mColor.y = MtVector3::Zero.y;
                        t1->mColor.z = MtVector3::Zero.z;
                        t1->mColor.pad_ = 0.0f;
                        t1->mRevColor.x = MtVector3::Zero.x;
                        t1->mRevColor.y = MtVector3::Zero.y;
                        t1->mRevColor.z = MtVector3::Zero.z;
                        t1->mRevColor.pad_ = 0.0f;
                        (sUnit::mpInstance)->sUnit::addBottom(static_cast<MOVE_LINE>(mLightUnitLine), static_cast<cUnit*>(t1), u64(0));
                    } else {
                        mpHemiSphereLight = nullptr;
                        uHemiSphereLight* t1 = new (16u) uHemiSphereLight;
                        mpHemiSphereLight = t1;
                        t1->mColor.x = MtVector3::Zero.x;
                        t1->mColor.y = MtVector3::Zero.y;
                        t1->mColor.z = MtVector3::Zero.z;
                        t1->mColor.pad_ = 0.0f;
                        t1->mRevColor.x = MtVector3::Zero.x;
                        t1->mRevColor.y = MtVector3::Zero.y;
                        t1->mRevColor.z = MtVector3::Zero.z;
                        t1->mRevColor.pad_ = 0.0f;
                        (sUnit::mpInstance)->sUnit::addBottom(static_cast<MOVE_LINE>(mLightUnitLine), static_cast<cUnit*>(t1), u64(0));
                    }
                } else {
                    uHemiSphereLight* t1 = new (16u) uHemiSphereLight;
                    mpHemiSphereLight = t1;
                    t1->mColor.x = MtVector3::Zero.x;
                    t1->mColor.y = MtVector3::Zero.y;
                    t1->mColor.z = MtVector3::Zero.z;
                    t1->mColor.pad_ = 0.0f;
                    t1->mRevColor.x = MtVector3::Zero.x;
                    t1->mRevColor.y = MtVector3::Zero.y;
                    t1->mRevColor.z = MtVector3::Zero.z;
                    t1->mRevColor.pad_ = 0.0f;
                    (sUnit::mpInstance)->sUnit::addBottom(static_cast<MOVE_LINE>(mLightUnitLine), static_cast<cUnit*>(t1), u64(0));
                }
            } else {
                mpInfiniteLight = nullptr;
                uInfiniteLight* t0 = new (16u) uInfiniteLight;
                mpInfiniteLight = t0;
                t0->mColor.x = MtVector3::Zero.x;
                t0->mColor.y = MtVector3::Zero.y;
                t0->mColor.z = MtVector3::Zero.z;
                t0->mColor.pad_ = 0.0f;
                (sUnit::mpInstance)->sUnit::addBottom(static_cast<MOVE_LINE>(mLightUnitLine), static_cast<cUnit*>(t0), u64(0));
                if (mpHemiSphereLight != nullptr) {
                    if ((mpHemiSphereLight->mBeFlag - 1u) <= 1u) {
                        mpHemiSphereLight->kill();
                        mpHemiSphereLight = nullptr;
                        uHemiSphereLight* t1 = new (16u) uHemiSphereLight;
                        mpHemiSphereLight = t1;
                        t1->mColor.x = MtVector3::Zero.x;
                        t1->mColor.y = MtVector3::Zero.y;
                        t1->mColor.z = MtVector3::Zero.z;
                        t1->mColor.pad_ = 0.0f;
                        t1->mRevColor.x = MtVector3::Zero.x;
                        t1->mRevColor.y = MtVector3::Zero.y;
                        t1->mRevColor.z = MtVector3::Zero.z;
                        t1->mRevColor.pad_ = 0.0f;
                        (sUnit::mpInstance)->sUnit::addBottom(static_cast<MOVE_LINE>(mLightUnitLine), static_cast<cUnit*>(t1), u64(0));
                    } else {
                        mpHemiSphereLight = nullptr;
                        uHemiSphereLight* t1 = new (16u) uHemiSphereLight;
                        mpHemiSphereLight = t1;
                        t1->mColor.x = MtVector3::Zero.x;
                        t1->mColor.y = MtVector3::Zero.y;
                        t1->mColor.z = MtVector3::Zero.z;
                        t1->mColor.pad_ = 0.0f;
                        t1->mRevColor.x = MtVector3::Zero.x;
                        t1->mRevColor.y = MtVector3::Zero.y;
                        t1->mRevColor.z = MtVector3::Zero.z;
                        t1->mRevColor.pad_ = 0.0f;
                        (sUnit::mpInstance)->sUnit::addBottom(static_cast<MOVE_LINE>(mLightUnitLine), static_cast<cUnit*>(t1), u64(0));
                    }
                } else {
                    uHemiSphereLight* t1 = new (16u) uHemiSphereLight;
                    mpHemiSphereLight = t1;
                    t1->mColor.x = MtVector3::Zero.x;
                    t1->mColor.y = MtVector3::Zero.y;
                    t1->mColor.z = MtVector3::Zero.z;
                    t1->mColor.pad_ = 0.0f;
                    t1->mRevColor.x = MtVector3::Zero.x;
                    t1->mRevColor.y = MtVector3::Zero.y;
                    t1->mRevColor.z = MtVector3::Zero.z;
                    t1->mRevColor.pad_ = 0.0f;
                    (sUnit::mpInstance)->sUnit::addBottom(static_cast<MOVE_LINE>(mLightUnitLine), static_cast<cUnit*>(t1), u64(0));
                }
            }
        } else {
            uInfiniteLight* t0 = new (16u) uInfiniteLight;
            mpInfiniteLight = t0;
            t0->mColor.x = MtVector3::Zero.x;
            t0->mColor.y = MtVector3::Zero.y;
            t0->mColor.z = MtVector3::Zero.z;
            t0->mColor.pad_ = 0.0f;
            (sUnit::mpInstance)->sUnit::addBottom(static_cast<MOVE_LINE>(mLightUnitLine), static_cast<cUnit*>(t0), u64(0));
            if (mpHemiSphereLight != nullptr) {
                if ((mpHemiSphereLight->mBeFlag - 1u) <= 1u) {
                    mpHemiSphereLight->kill();
                    mpHemiSphereLight = nullptr;
                    uHemiSphereLight* t1 = new (16u) uHemiSphereLight;
                    mpHemiSphereLight = t1;
                    t1->mColor.x = MtVector3::Zero.x;
                    t1->mColor.y = MtVector3::Zero.y;
                    t1->mColor.z = MtVector3::Zero.z;
                    t1->mColor.pad_ = 0.0f;
                    t1->mRevColor.x = MtVector3::Zero.x;
                    t1->mRevColor.y = MtVector3::Zero.y;
                    t1->mRevColor.z = MtVector3::Zero.z;
                    t1->mRevColor.pad_ = 0.0f;
                    (sUnit::mpInstance)->sUnit::addBottom(static_cast<MOVE_LINE>(mLightUnitLine), static_cast<cUnit*>(t1), u64(0));
                } else {
                    mpHemiSphereLight = nullptr;
                    uHemiSphereLight* t1 = new (16u) uHemiSphereLight;
                    mpHemiSphereLight = t1;
                    t1->mColor.x = MtVector3::Zero.x;
                    t1->mColor.y = MtVector3::Zero.y;
                    t1->mColor.z = MtVector3::Zero.z;
                    t1->mColor.pad_ = 0.0f;
                    t1->mRevColor.x = MtVector3::Zero.x;
                    t1->mRevColor.y = MtVector3::Zero.y;
                    t1->mRevColor.z = MtVector3::Zero.z;
                    t1->mRevColor.pad_ = 0.0f;
                    (sUnit::mpInstance)->sUnit::addBottom(static_cast<MOVE_LINE>(mLightUnitLine), static_cast<cUnit*>(t1), u64(0));
                }
            } else {
                uHemiSphereLight* t1 = new (16u) uHemiSphereLight;
                mpHemiSphereLight = t1;
                t1->mColor.x = MtVector3::Zero.x;
                t1->mColor.y = MtVector3::Zero.y;
                t1->mColor.z = MtVector3::Zero.z;
                t1->mColor.pad_ = 0.0f;
                t1->mRevColor.x = MtVector3::Zero.x;
                t1->mRevColor.y = MtVector3::Zero.y;
                t1->mRevColor.z = MtVector3::Zero.z;
                t1->mRevColor.pad_ = 0.0f;
                (sUnit::mpInstance)->sUnit::addBottom(static_cast<MOVE_LINE>(mLightUnitLine), static_cast<cUnit*>(t1), u64(0));
            }
        }
    }
}

void uWeather::move() {
    if (mpInfiniteLight && !mpInfiniteLight->isEnable()) {
        mpInfiniteLight = nullptr;
    }
    if (!mpInfiniteLight) {
        mpInfiniteLight = new (16u) uInfiniteLight;
        mpInfiniteLight->setColor(MtVector3::Zero);
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(mLightUnitLine), mpInfiniteLight, static_cast<u64>(0));
    }
    if (mpHemiSphereLight && !mpHemiSphereLight->isEnable()) {
        mpHemiSphereLight = nullptr;
    }
    if (!mpHemiSphereLight) {
        mpHemiSphereLight = new (16u) uHemiSphereLight;
        mpHemiSphereLight->setColor(MtVector3::Zero);
        mpHemiSphereLight->mRevColor = MtVector3::Zero;
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(mLightUnitLine), mpHemiSphereLight, static_cast<u64>(0));
    }
    MtVector3 sun_dir = mSkyUnit.getSunDirection();
    mSkyUnit.move();
    for (u32 i = 0; i < mCloudControlNum; i++) {
        mCloudUnit[i].setSunDirection(sun_dir);
        mCloudUnit[i].setSunColor(mSkyUnit.getSunScatteredColor(mCloudUnit[i].getCenterPos().y) * mCloudSunColorScale);
        MtVector3 sky_amb = mSkyUnit.getAmbientColor(mCloudUnit[i].getCenterPos().y, mCloudAmbientColorScale);
        MtColor amb(static_cast<u8>(sky_amb.x * 255.0f), static_cast<u8>(sky_amb.y * 255.0f), static_cast<u8>(sky_amb.z * 255.0f), 255);
        mCloudUnit[i].setAmbientColor(amb);
        mCloudUnit[i].move();
    }
    MtVector3 sun_color = mSkyUnit.getSunScatteredColor(100.0f);
    mpInfiniteLight->setDir(sun_dir);
    mpInfiniteLight->setColor(mSkyUnit.getSunScatteredColor(100.0f) * mInfiniteLightScale);
    mpHemiSphereLight->setColor(mSkyUnit.getAmbientColor(100.0f, mHemiSphereLightScale));
}

void uWeather::draw(cDraw* pdraw) {
    mSkyUnit.uSky::draw(pdraw);
    (&mCloudUnit[0])->draw(pdraw);
    (&mCloudUnit[1])->draw(pdraw);
    (&mCloudUnit[2])->draw(pdraw);
    (&mCloudUnit[3])->draw(pdraw);
}

const MtDTI& uWeather::getDTI() const {
    return uWeather::DTI;
}

inline void* uWeather::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uWeather::DTI.::MtDTI::getID());
}

inline uWeather::uWeather() : mSkyUnit(256, 256) {
    mLightUnitLine = 8;
    mpInfiniteLight = nullptr;
    mpHemiSphereLight = nullptr;
    mInfiniteLightScale = 1.0f;
    mHemiSphereLightScale = 1.0f;
    mCloudSunColorScale = 1.0f;
    mCloudAmbientColorScale = 1.0f;
    setDrawMode(nDraw::MODE_DEFAULT);
    mStandBy = true;
}

