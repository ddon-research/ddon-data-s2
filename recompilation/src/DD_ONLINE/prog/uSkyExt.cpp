// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <system_error>
#include <ymath.h>
#include "uSkyExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../XFramework/nDrawConstantTable.h"
#include "../../XFramework/nDrawResource.h"
#include "../../XFramework/nDrawTexture.h"
#include "../../XFramework/nGUI.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rSky.h"
#include "../../XFramework/rTexture.h"
#include "rWeatherInfo.h"
#include "res_ptr.h"
#include "../../XFramework/sUnit.h"
#include "sWeatherManager.h"
#include "../../XFramework/uSky.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uSkyExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSkyExt::MyDTI uSkyExt::DTI("uSkyExt", &::uSky::DTI, 1344ul, 0u, 0u);

inline uSkyReflection::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSkyReflection::MyDTI uSkyReflection::DTI("uSkyReflection", &::uSkyExt::DTI, 1344ul, 0u, 0u);

MtObject* uSkyExt::MyDTI::newInstance() const {
    return new (16u) uSkyExt(256u, 256u);
}

void* uSkyExt::operator new(size_t sz, u32 align) {
    return uSkyExt::getAllocator()->memAlloc(sz, align, uSkyExt::DTI.getID());
}

MtObject* uSkyReflection::MyDTI::newInstance() const {
    return new (16u) uSkyReflection;
}

uSkyExt::uSkyExt(u32 depth_x, u32 depth_y) : uSky(depth_x, depth_y) {
    mBaseSunColor = MtVector3::One * 14.0f;
    mRotX = -10.0f;
    mRotZ = 0.0f;
    mMoonScale = 1.0f;
    mSunDirforMoon = MtVector3(0.0f, 0.0f, 0.0f);
}

uSkyExt::~uSkyExt() {
}

void uSkyExt::setup() {
    createBuffer();
    sUnit::getInstance()->setUnitGroupBit(static_cast<cUnit*>(this), 0x600000000100000ul);
}

void uSkyExt::move() {
    updateWeather();
    uSky::move();
    rSky* p_res = getResource();
    if (p_res == nullptr) {
        return;
    }
    if (!getMoonEnable()) {
        return;
    }
    MtMatrix tmp_moon_mtx;
    MtVector3 tmp_dir = getSunDirection() * -1.0f;
    tmp_moon_mtx = MtMatrix::Identity;
    tmp_moon_mtx.setAxisZ(MtVector3(0.0f, -1.0f, 0.0f), tmp_dir);
    tmp_moon_mtx.mulRotateX(mRotX * 0.0174532942f);
    tmp_moon_mtx.mulRotateZ(mRotZ * 0.0174532942f);
    mMoonRotMat = tmp_moon_mtx;
    MtVector3 tmp_len_dir = MtVector3::AxisZ * (p_res->getMoonDistance() / p_res->getEarthRadius());
    MtVector3 moon_dir = tmp_len_dir.transform(tmp_moon_mtx);
    MtVector3 tmp_moon_dir = moon_dir.normalize();
    mMoonDirection = tmp_moon_dir;
    f32 moon_angle = atan2(moon_dir.x, moon_dir.z);
    MtVector3 vec = MtVector3::AxisZ;
    MtMatrix mat;
    u32 moon_age = sWeatherManager::getInstance()->getWeatherMoonAge();
    moon_angle += moon_age * 6.28318596f / 30.0f;
    moon_angle = nDDOMath::clampRadian(moon_angle);
    mat.setRotateY(moon_angle);
    vec = vec.transform(mat);
    mSunDirforMoon = vec;
}

void uSkyExt::updateWeather() {
    if (sWeatherManager::getInstance() != nullptr) {
        const cWeatherParam& src = sWeatherManager::getInstance()->getWeatherParamResult();
        setCloudiness(src.mCloudiness);
        setCloudHeight(src.mCloudHeight);
        setCloudThickness(src.mCloudThickness);
        setCloudScattering(src.mCloudScattering);
        setCloudEccentricity(src.mCloudEccentricity);
        setBaseSunColor(src.mSunColor);
        setMieScattering(src.mMieScattering);
        setMieDensity(src.mMieDensity);
        u32 weather_time = sWeatherManager::getInstance()->getWeatherTime();
        setTime(weather_time);
    }
}

void uSkyExt::createProperty(MtPropertyList& s) {
    this->uSky::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBaseSunColor", &mBaseSunColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRotX", &mRotX, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRotZ", &mRotZ, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoonScale", &mMoonScale, 0u, 0u);
}

MtVector3 uSkyExt::getBaseSunColor() const {
    return mBaseSunColor;
}

void uSkyExt::drawSun(cDraw* pdraw) {
    if (sWeatherManager::getInstance()->isDisableSun() != 0.0f) {
        return;
    }
    this->uSky::drawSun(pdraw);
}

void uSkyExt::drawMoon(cDraw* pdraw) {
    rSky* p_res = getResource();
    if (p_res == nullptr) {
        return;
    }
    if (!getMoonEnable()) {
        return;
    }
    rTexture* p_tex = mpMoonTextureEx.getResPtr();
    if (p_tex == nullptr) {
        p_tex = p_res->getMoonTexture();
    }
    if (p_tex == nullptr) {
        return;
    }
    MtVector3 center = MtVector3::AxisZ * (p_res->getMoonDistance() / p_res->getEarthRadius());
    MtVector3 cw = center.transform(mMoonRotMat);
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x31bu, false);
    if (pct != nullptr) {
        pct->setMatrixF(0xf00u, &mMoonRotMat.m[0].x);
        MtVector3 cx = (center - MtVector3::AxisX).transform(mMoonRotMat);
        MtVector3 cy = (center + MtVector3::AxisY).transform(mMoonRotMat);
        MtVector3 cz = (center - MtVector3::AxisZ).transform(mMoonRotMat);
        pct->setVectorF(0x14800u, cx - cw);
        pct->setVectorF(0x18800u, cy - cw);
        pct->setVectorF(0x1c800u, cz - cw);
        f32 rad = 1.0f;
        f32 color_rate = sWeatherManager::getInstance()->getWeatherMoonColorRate();
        f32 es = p_res->getEarthShine() * (1.0f + -sinf(rad) * tanf(rad) * logf(1.0f / tanf(rad * 0.5f)));
        MtVector3 ast_col = getMoonScatteredColor(pdraw->getCameraPos().y) * p_res->getMoonMultiplier() * color_rate;
        pct->setVectorF(0x10800u, MtVector4(ast_col, 1.0f));
        pct->setVectorF(0x21800u, MtVector4(ast_col * es, 1.0f));
        pct->setScalarF(0x1f000u, p_res->getMoonRadius());
        pct->setScalarF(0x20000u, p_res->getMoonBodySize() * mMoonScale * 0.5f);
    }
    pdraw->endConstantBuffer(0x31bu);
    pdraw->setDrawPass(nDraw::PASS_FILL, false);
    pdraw->setDrawPriority(static_cast<u32>(-4));
    pdraw->setInputLayout(0x9821b06eu, 0);
    struct VERTEX {
        MtFloat3 pos;
        MtFloat2 uv;
    };
    pdraw->setPrimitiveTopology(nDraw::PT_TRIANGLESTRIP);
    pdraw->setTechnique(0xe530bb4au, 3, 0);
    pdraw->setTexture(0xaf34338u, p_tex->getHandle());
    pdraw->beginDraw();
    VERTEX* vertices = static_cast<VERTEX*>(pdraw->drawUP(4, sizeof(VERTEX)));
    if (vertices != nullptr) {
        MtVector3 p = cw + pdraw->getCameraPos();
        vertices[0].pos = p;
        vertices[0].uv = MtFloat2(0.0f, 0.0f);
        vertices[1].pos = p;
        vertices[1].uv = MtFloat2(0.0f, 1.0f);
        vertices[2].pos = p;
        vertices[2].uv = MtFloat2(1.0f, 0.0f);
        vertices[3].pos = p;
        vertices[3].uv = MtFloat2(1.0f, 1.0f);
    }
    pdraw->endDraw();
}

MtVector3 uSkyExt::getSunDirforMoon() {
    return mSunDirforMoon;
}

void uSkyExt::setStarTexture(rTexture* pRes) {
    this->uSky::setStarTexture(pRes);
}

void uSkyExt::setStarIntensity(f32 starIntensity) {
    this->uSky::setStarIntensity(starIntensity);
}

void uSkyExt::setStarSize(f32 starSize) {
    this->uSky::setStarSize(starSize);
}

void uSkyExt::setStarrySkyIntensity(f32 starrySkyIntensity) {
    this->uSky::setStarrySkyIntensity(starrySkyIntensity);
}

void uSkyExt::setStarTwinkleAmplitude(f32 starTwinkleAmplitude) {
    this->uSky::setStarTwinkleAmplitude(starTwinkleAmplitude);
}

void uSkyExt::setStarCount(u32 cnt) {
    this->uSky::setStarCount(cnt);
}

MtVector3 uSkyExt::getMoonDirection() {
    return mMoonDirection;
}

uSkyReflection::~uSkyReflection() {
}

const MtDTI& uSkyExt::getDTI() const {
    return uSkyExt::DTI;
}

const MtDTI& uSkyReflection::getDTI() const {
    return uSkyReflection::DTI;
}

