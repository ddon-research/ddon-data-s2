// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "uSky.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtRandom.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nDrawConstantTable.h"
#include "nDrawIndexBuffer.h"
#include "nDrawResource.h"
#include "nDrawTexture.h"
#include "nDrawVertexBuffer.h"
#include "nGUI.h"
#include "rSky.h"
#include "rTexture.h"
#include "sRender.h"
#include "sResource.h"
#include "sUnit.h"
#include "uFilter.h"
#include "uFog.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uSkyFog::MyDTI::newInstance() const {
    return new (16u) uSkyFog(nullptr);
}

uSkyFog::~uSkyFog() {
}

void uSkyFog::setState(cDraw* pdraw) {
    if (mpSkyUnit != nullptr && (mpSkyUnit->getBeFlag() == 1 || mpSkyUnit->getBeFlag() == 2) && mpSkyUnit->mpResource != nullptr) {
        pdraw->setFunction(0x394d34f1u, 0xa48u);
        pdraw->setFunction(0x049524f9u, 0xa48u);
        pdraw->setFunction(0x4dbu, 0x4dbu);
        pdraw->setConstantBuffer(0x319u, reinterpret_cast<const nDraw::ConstantTable*>(&mpSkyUnit->mFogConstantBuffer[mpSkyUnit->mConstantBufferFlag]), 0);
    }
}

static auto ddon_emit_0x01b64e10 __attribute__((used)) = &uSky::getResource;

MtUI* uSkyFog::createUI(MtProperty& prop) {
    return this->uFog::createUI(prop);
}

void uSkyFog::createProperty(MtPropertyList& s) {
    this->uFog::createProperty(s);
}

MtObject* uSky::MyDTI::newInstance() const {
    return new (16u) uSky(256u, 256u);
}

void uSky::usage() {
}

uSky::uSky(u32 depth_map_width, u32 depth_map_height) {
    mpResource = nullptr;
    mNorthAxis = 0;
    mTime = 0;
    mSunDirection = MtVector3::AxisY;
    f32 m_a = expf(-0.4f);
    f32 m_base = logf(0.96f) / ((powf(m_a, 10.0f) - 1.0f) / logf(m_a) * 12.566371f);
    mMieScattering.x = -0.01f / m_base;
    mMieScattering.y = -0.01f / m_base;
    mMieScattering.z = -0.01f / m_base;
    mRayleighScatteringK = MtVector3::One;
    mMieScatteringK = MtVector3::One;
    mCloudScatteringK = 1.0f;
    mMieDensity = 1.0f;
    mEccentricity = 0.4f;
    mCloudiness = 0.0f;
    mCloudHeight = 1000.0f;
    mCloudThickness = 0.0f;
    mCloudScattering = 0.0f;
    mCloudEccentricity = 0.4f;
    mLastEarthRadius = mLastAtmosphereHeight = mLastAtmosphereAverageDensityHeight = mLastAerosolHeight = mLastAerosolAverageDensityHeight = 0.0f;
    mUpdateMap = true;
    mPreComputeLoopCount = 50;
    mLoopCount = 20;
    mDivX = 32;
    mDivY = 32;
    mCorrectHorizon = true;
    mpVertex = nullptr;
    mpIndex = nullptr;
    mpRayleighScatterMap = mpMieScatterMap = mpCloudScatterMap = mpCloudScatterTempMap = nullptr;
    mpRayleighDepthMap = new (16u) nDraw::Texture(depth_map_width, depth_map_height, 1, 1, nDraw::FORMAT_R32_FLOAT, nDraw::USAGE_RENDERTARGET, 0, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    mpMieDepthMap = new (16u) nDraw::Texture(depth_map_width, depth_map_height, 1, 1, nDraw::FORMAT_R32_FLOAT, nDraw::USAGE_RENDERTARGET, 0, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    mUseFog = false;
    mFogUnitLine = 9;
    mpFogUnit = nullptr;
    mFogSunColorScale = MtVector3::One * 2.0f;
    mFogRayleighScale = 2.0f;
    mFogMieScale = 2.0f;
    mConstantBufferFlag = 0;
    mSubScenePriority = 0x8000;
    mDrawMode = 1;
    mStarRandomSeed = 0x12345678;
    mStarNum = 1000;
    mpStarVertexBuffer = nullptr;
    mpStarIndexBuffer = nullptr;
    mpStarTexture = nullptr;
    mStarIntensity = 1.0f;
    mStarSize = 2.0f;
    mpStarCatalog = nullptr;
    mpStarrySkyColorTexture = new (16u) nDraw::Texture(128, 1, 1, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 0, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    mStarrySkyIntensity = 1.0f;
    mTwinkleAmplitude = 0.5f;
    mMoonEnable = false;
    mMoonDirection = MtVector3::AxisZ;
    mMoonColor = MtColor::White;
    mHeightOffset = 0.0f;
}

uSky::~uSky() {
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
    if (mpRayleighDepthMap != nullptr) {
        mpRayleighDepthMap->release();
        mpRayleighDepthMap = nullptr;
    }
    if (mpMieDepthMap != nullptr) {
        mpMieDepthMap->release();
        mpMieDepthMap = nullptr;
    }
    if (mpRayleighScatterMap != nullptr) {
        mpRayleighScatterMap->release();
        mpRayleighScatterMap = nullptr;
    }
    if (mpMieScatterMap != nullptr) {
        mpMieScatterMap->release();
        mpMieScatterMap = nullptr;
    }
    if (mpCloudScatterMap != nullptr) {
        mpCloudScatterMap->release();
        mpCloudScatterMap = nullptr;
    }
    if (mpCloudScatterTempMap != nullptr) {
        mpCloudScatterTempMap->release();
        mpCloudScatterTempMap = nullptr;
    }
    if (mpVertex != nullptr) {
        mpVertex->release();
        mpVertex = nullptr;
    }
    if (mpIndex != nullptr) {
        mpIndex->release();
        mpIndex = nullptr;
    }
    if (mpFogUnit != nullptr) {
        if ((mpFogUnit->mBeFlag - 1u) <= 1u) {
            mpFogUnit->kill();
        }
    }
    if (mpStarVertexBuffer != nullptr) {
        mpStarVertexBuffer->release();
        mpStarVertexBuffer = nullptr;
    }
    if (mpStarIndexBuffer != nullptr) {
        mpStarIndexBuffer->release();
        mpStarIndexBuffer = nullptr;
    }
    if (mpStarTexture != nullptr) {
        mpStarTexture->release();
        mpStarTexture = nullptr;
    }
    if (mpStarCatalog != nullptr) {
        mpStarCatalog->release();
        mpStarCatalog = nullptr;
    }
    if (mpStarrySkyColorTexture != nullptr) {
        mpStarrySkyColorTexture->release();
        mpStarrySkyColorTexture = nullptr;
    }
}

void uSky::setup() {
    createBuffer();
    createStar();
    if (mpStarTexture != nullptr) {
        return;
    }
    mpStarTexture = static_cast<rTexture*>((sResource::mpInstance)->create(rTexture::DTI, "sample\\sky\\star", 1u));
}

void uSky::createBuffer() {
    if (mpRayleighScatterMap != nullptr) {
        mpRayleighScatterMap->release();
        mpRayleighScatterMap = nullptr;
    }
    if (mpMieScatterMap != nullptr) {
        mpMieScatterMap->release();
        mpMieScatterMap = nullptr;
    }
    if (mpCloudScatterMap != nullptr) {
        mpCloudScatterMap->release();
        mpCloudScatterMap = nullptr;
    }
    if (mpCloudScatterTempMap != nullptr) {
        mpCloudScatterTempMap->release();
        mpCloudScatterTempMap = nullptr;
    }
    mpRayleighScatterMap = new (16u) nDraw::Texture(mDivX, mDivY, 1, 1, nDraw::FORMAT_R16G16B16A16_FLOAT, nDraw::USAGE_RENDERTARGET, 0, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    mpMieScatterMap = new (16u) nDraw::Texture(mDivX, mDivY, 1, 1, nDraw::FORMAT_R16G16B16A16_FLOAT, nDraw::USAGE_RENDERTARGET, 0, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    mpCloudScatterMap = new (16u) nDraw::Texture(mDivX, mDivY, 1, 1, nDraw::FORMAT_R16G16B16A16_FLOAT, nDraw::USAGE_RENDERTARGET, 0, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    mpCloudScatterTempMap = new (16u) nDraw::Texture(getDTI().mName, "Temp cloud", mDivX, mDivY, 1, 1, nDraw::FORMAT_R16G16B16A16_FLOAT, nDraw::USAGE_RENDERTARGET, 0, nDraw::TEXMEMORY_VRAM);
    if (mpVertex != nullptr) {
        mpVertex->release();
        mpVertex = nullptr;
    }
    if (mpIndex != nullptr) {
        mpIndex->release();
        mpIndex = nullptr;
    }
    u32 w = mDivX;
    u32 h = mDivY;
    mpVertex = new (16u) nDraw::VertexBuffer(w * h * sizeof(MtFloat2), nDraw::USAGE_DEFAULT, nullptr);
    MtFloat2* pv = static_cast<MtFloat2*>(mpVertex->map(nDraw::MAP_WRITE));
    for (u32 y = 0; y < h; y++) {
        f32 yy = y * -2.0f / (h - 1) + 1.0f;
        for (u32 x = 0; x < w; x++) {
            pv->x = x * 2.0f / (w - 1) - 1.0f;
            pv->y = yy;
            pv++;
        }
    }
    mpVertex->unmap();
    mpIndex = new (16u) nDraw::IndexBuffer((w + 1) * 2 * sizeof(u16) * (h - 1), nDraw::USAGE_DEFAULT, nullptr);
    u16* pi = static_cast<u16*>(mpIndex->map(nDraw::MAP_WRITE));
    for (u32 y = 0; y < h - 1; y++) {
        for (u32 x = 0; x < w; x++) {
            pi[0] = y * w + x;
            pi[1] = (y + 1) * w + x;
            pi += 2;
        }
        pi[0] = (y + 1) * w + w - 1;
        pi[1] = (y + 1) * w;
        pi += 2;
    }
    mpIndex->unmap();
}

__attribute__((weak)) void uSky::createStar() {
    DDON_STUB("uSky::createStar")
    /* stub */
}

void uSky::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mTime", &mTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U8, "mHour", reinterpret_cast<MT_MFUNC>(&::uSky::getHour), reinterpret_cast<MT_MFUNC>(&::uSky::setHour), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U8, "mMinute", reinterpret_cast<MT_MFUNC>(&::uSky::getMinute), reinterpret_cast<MT_MFUNC>(&::uSky::setMinute), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U8, "mSecond", reinterpret_cast<MT_MFUNC>(&::uSky::getSecond), reinterpret_cast<MT_MFUNC>(&::uSky::setSecond), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mNorthAxis", &mNorthAxis, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMieScattering", &mMieScattering, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEccentricity", &mEccentricity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMieDensity", &mMieDensity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpResource", "resource", reinterpret_cast<MT_MFUNC>(&::uSky::getResource), reinterpret_cast<MT_MFUNC>(&::uSky::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mSubScenePriority", &mSubScenePriority, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeightOffset", &mHeightOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCloudiness", &mCloudiness, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCloudHeight", &mCloudHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCloudThickness", &mCloudThickness, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCloudScattering", &mCloudScattering, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCloudEccentricity", &mCloudEccentricity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPreComputeLoopCount", &mPreComputeLoopCount, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLoopCount", &mLoopCount, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mDivX", reinterpret_cast<MT_MFUNC>(&::uSky::getDivX), reinterpret_cast<MT_MFUNC>(&::uSky::setDivX), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mDivY", reinterpret_cast<MT_MFUNC>(&::uSky::getDivY), reinterpret_cast<MT_MFUNC>(&::uSky::setDivY), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mCorrectHorizon", &mCorrectHorizon, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpRayleighDepthMap", reinterpret_cast<MtObject* *>(&mpRayleighDepthMap), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpMieDepthMap", reinterpret_cast<MtObject* *>(&mpMieDepthMap), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpRayleighScatterMap", reinterpret_cast<MtObject* *>(&mpRayleighScatterMap), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpMieScatterMap", reinterpret_cast<MtObject* *>(&mpMieScatterMap), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpCloudScatterMap", reinterpret_cast<MtObject* *>(&mpCloudScatterMap), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "UseFog", reinterpret_cast<MT_MFUNC>(&::uSky::getUseFog), reinterpret_cast<MT_MFUNC>(&::uSky::setUseFog), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "FogUnitLine", reinterpret_cast<MT_MFUNC>(&::uSky::getFogUnitLine), reinterpret_cast<MT_MFUNC>(&::uSky::setFogUnitLine), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mFogSunColorScale", &mFogSunColorScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFogRayleighScale", &mFogRayleighScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFogMieScale", &mFogMieScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mStarNum", reinterpret_cast<MT_MFUNC>(&::uSky::getStarNum), reinterpret_cast<MT_MFUNC>(&::uSky::setStarNum), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpStarTexture", "resource", static_cast<void*>(&mpStarTexture), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mStarRandomSeed", reinterpret_cast<MT_MFUNC>(&::uSky::getStarRandomSeed), reinterpret_cast<MT_MFUNC>(&::uSky::setStarRandomSeed), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpStarCatalog", "resource", reinterpret_cast<MT_MFUNC>(&::uSky::getStarCatalog), reinterpret_cast<MT_MFUNC>(&::uSky::setStarCatalog), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mStarIntensity", &mStarIntensity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStarSize", &mStarSize, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStarrySkyIntensity", &mStarrySkyIntensity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTwinkleAmplitude", &mTwinkleAmplitude, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpStarrySkyColorTexture", reinterpret_cast<MtObject* *>(&mpStarrySkyColorTexture), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoonEnable", &mMoonEnable, 0u, 0u);
}

static auto ddon_emit_0x01b64e30 __attribute__((used)) = &uSky::getHour;

void uSky::setHour(u32 h) {
    if (h > 23) {
        h = 23;
    }
    u32 m = mTime / 60000 % 60;
    u32 s = mTime / 1000 % 60;
    mTime = (h * 3600 + m * 60 + s) * 1000 % 86400000;
}

static auto ddon_emit_0x01b64e50 __attribute__((used)) = &uSky::getMinute;

void uSky::setMinute(u32 m) {
    if (m > 59) {
        m = 59;
    }
    u32 h = mTime / 3600000;
    u32 s = mTime / 1000 % 60;
    mTime = (h * 3600 + m * 60 + s) * 1000 % 86400000;
}

static auto ddon_emit_0x01b64e80 __attribute__((used)) = &uSky::getSecond;

void uSky::setSecond(u32 s) {
    if (s > 59) {
        s = 59;
    }
    u32 h = mTime / 3600000;
    u32 m = mTime / 60000 % 60;
    mTime = (h * 3600 + m * 60 + s) * 1000 % 86400000;
}

void uSky::setResource(rSky* pres) {
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
    mpResource = pres;
    if (pres == nullptr) {
        return;
    }
    pres->addRef();
}

u32 uSky::getDivX() const {
    return mDivX;
}

void uSky::setDivX(u32 d) {
    if (mDivX != d) {
        mDivX = d;
        createBuffer();
    }
}

u32 uSky::getDivY() const {
    return mDivY;
}

void uSky::setDivY(u32 d) {
    if (mDivY != d) {
        mDivY = d;
        createBuffer();
    }
}

bool uSky::getUseFog() const {
    return mUseFog;
}

void uSky::setUseFog(bool u) {
    if (mUseFog != u) {
        mUseFog = u;
        if (u) {
            if (mpFogUnit == nullptr) {
                mpFogUnit = new (16u) uSkyFog(this);
                sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(mFogUnitLine), mpFogUnit, u64(0));
            }
        } else if (mpFogUnit != nullptr && mpFogUnit->isEnable()) {
            mpFogUnit->kill();
            mpFogUnit = nullptr;
        }
    }
}

u32 uSky::getFogUnitLine() const {
    return mFogUnitLine;
}

void uSky::setFogUnitLine(u32 l) {
    if (mFogUnitLine != l) {
        mFogUnitLine = l;
        if (mUseFog) {
            if (mpFogUnit != nullptr && mpFogUnit->isEnable()) {
                mpFogUnit->kill();
            }
            mpFogUnit = new (16) uSkyFog(this);
            sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(mFogUnitLine), mpFogUnit, u64(0));
        }
    }
}

u32 uSky::getStarNum() const {
    return mStarNum;
}

void uSky::setStarNum(u32 num) {
    if (mStarNum != num) {
        mStarNum = num;
        createStar();
    }
}

u32 uSky::getStarRandomSeed() const {
    return mStarRandomSeed;
}

void uSky::setStarRandomSeed(u32 seed) {
    if (mStarRandomSeed != seed) {
        mStarRandomSeed = seed;
        createStar();
    }
}

rStarCatalog* uSky::getStarCatalog() const {
    return mpStarCatalog;
}

void uSky::setStarCatalog(rStarCatalog* pres) {
    if (mpStarCatalog != nullptr) {
        mpStarCatalog->release();
        mpStarCatalog = nullptr;
    }
    mpStarCatalog = pres;
    if (pres != nullptr) {
        pres->addRef();
    }
    createStar();
}

MtUI* uSky::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

__attribute__((weak)) void uSky::move() {
    DDON_STUB("uSky::move")
    /* stub */
}

void uSky::setupConstantBuffer() {
    uSky::SKY_CBUFFER* pcb = &mConstantBuffer[mConstantBufferFlag];
    uSky::SKYFOG_CBUFFER* pfcb = &mFogConstantBuffer[mConstantBufferFlag];
    pcb->mEarthRadius = mpResource->mEarthRadius * 1000.0f;
    pcb->mAtmosphereHeight = mpResource->mAtmosphereHeight * 1000.0f;
    pcb->mAtmosphereAverageDensityHeight = mpResource->mAtmosphereAverageDensityHeight * 1000.0f;
    pcb->mAerosolHeight = mpResource->mAerosolHeight * 1000.0f;
    pcb->mAerosolAverageDensityHeight = mpResource->mAerosolAverageDensityHeight * 1000.0f;
    pcb->mRayleighScatteringK = mRayleighScatteringK * 4.0f * 3.14159274f;
    pcb->mRayleighScatteringPhaseK = mRayleighScatteringK * 0.75f;
    f32 g = mEccentricity;
    pcb->mMieScatteringK = mMieScatteringK * 4.0f * 3.14159274f;
    pcb->mMieScatteringPhaseK = mMieScatteringK * (1.0f - g * g);
    pcb->mEccentricity = MtFloat2(1.0f + g * g, -2.0f * g);
    g = mCloudEccentricity;
    pcb->mCloudScatteringK = mCloudScatteringK * 4.0f * 3.14159274f;
    pcb->mCloudScatteringPhaseK = mCloudScatteringK * (1.0f - g * g);
    pcb->mCloudEccentricity = MtFloat2(1.0f + g * g, -2.0f * g);
    pcb->mRayleighSecondaryScatteringK = mRayleighScatteringK * 4.0f * 3.14159274f * mpResource->mSecondaryScattering;
    pcb->mMieSecondaryScatteringK = mMieScatteringK * 4.0f * 3.14159274f * mpResource->mSecondaryScattering;
    pcb->mCloudSecondaryScatteringK = mCloudScatteringK * 4.0f * 3.14159274f * mpResource->mSecondaryScattering;
    pcb->mCloudHeightMax = mCloudHeight + mCloudThickness;
    pcb->mCloudHeightMin = mCloudHeight;
    pcb->mHeightOffset = mHeightOffset;
    pcb->mSunColor = mpResource->getSunColor();
    pcb->mSunDirection = mSunDirection;
    pcb->mStarrySkyBlendFactor = powf(mSunDirection.y < 0.0f ? 1.0f : 1.0f - mSunDirection.y, 16.0f);
    pcb->mStarrySkyIntensity = mStarrySkyIntensity * 0.01f;
    pcb->mOpticalDepthMapSize = mpRayleighDepthMap->getWidth();
    pcb->mScatterMapSize = MtFloat2(mDivX, mDivY);
    new (pfcb) uSky::SKYFOG_CBUFFER(*reinterpret_cast<const uSky::SKYFOG_CBUFFER*>(pcb));
    MtVector3 comb_k = (mRayleighScatteringK * mFogRayleighScale + mMieScatteringK * mFogMieScale) * 4.0f * 3.14159274f;
    pfcb->mSunColor = getSunScatteredColor(-mHeightOffset) * mFogSunColorScale;
    pfcb->mCombinedScatteringK = comb_k;
    pfcb->mInverseCombinedScatteringK = MtVector3(1.0f / comb_k.x, 1.0f / comb_k.y, 1.0f / comb_k.z);
    pfcb->mRayleighScatteringPhaseK = mRayleighScatteringK * 0.75f * mFogRayleighScale;
    pfcb->mMieScatteringPhaseK = mMieScatteringK * (1.0f - g * g) * mFogMieScale;
    pfcb->mEccentricity = pcb->mEccentricity;
}

void uSky::draw(cDraw* pdraw) {
    if (mpResource == nullptr) {
        return;
    }
    setConstantBuffer(pdraw);
    uFilter::setSampleCount(pdraw, mPreComputeLoopCount);
    if (mUpdateMap) {
        drawDepthMap(pdraw);
    }
    draw1stPass(pdraw);
    draw2ndPass(pdraw);
    drawStar(pdraw);
    drawSun(pdraw);
    drawMoon(pdraw);
}

void uSky::setConstantBuffer(cDraw* pdraw) {
    pdraw->setConstantBuffer(0x318u, reinterpret_cast<const nDraw::ConstantTable*>(&mConstantBuffer[mConstantBufferFlag]), 0);
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x31au, false);
    if (pct != nullptr) {
        pct->setVectorF(0x800u, getSunDirforMoon());
    }
    pdraw->endConstantBuffer(0x31au);
}

void uSky::drawDepthMap(cDraw* pdraw) {
    pdraw->setDrawPass(nDraw::PASS_SUBSCENE, false);
    pdraw->mContext.priority = mSubScenePriority;
    pdraw->beginBranch(nDraw::MODE_DEFAULT, "Rayleigh/Mie Depth Map");
    pdraw->setDrawPass(nDraw::PASS_BEGIN, false);
    pdraw->mContext.priority = 0;
    MtSize sz(mpRayleighDepthMap->mWidth, mpRayleighDepthMap->mHeight);
    MtRect dst(0, 0, sz.w, sz.h);
    pdraw->setRenderTarget(*mpRayleighDepthMap->mpRTView, nullptr, 0, 0);
    pdraw->clear(15, MtColorF(0.0f, 0.0f, 0.0f, 0.0f), 1.0f, 0);
    pdraw->setBlendState(static_cast<SO_HANDLE>(389), MtColor::White);
    pdraw->setRasterizerState(static_cast<SO_HANDLE>(449));
    pdraw->setDepthStencilState(static_cast<SO_HANDLE>(440), 0);
    if (pdraw->mContext.technique != 0xa583bb13u || pdraw->mContext.techpass != 0 || pdraw->mContext.dmytechnique != 0) {
        pdraw->mContext.technique = 0xa583bb13u;
        pdraw->mContext.techpass = 0;
        pdraw->mContext.dmytechnique = 0;
        pdraw->mContext.sstate.modified = 1;
        pdraw->mContext.sstate.modifiedcrc = 1;
        pdraw->mContext.sstate.tech_index = 0xb13;
        pdraw->mContext.sstate.tech_pass = 0;
    }
    if (pdraw->mContext.states[1038].ivalue != pdraw->mDefaultStates[2604].ivalue) {
        if ((pdraw->mES & 128) != 0) {
            pdraw->mStateCue[pdraw->mStateCuePt].index = 1038;
            pdraw->mStateCue[pdraw->mStateCuePt].layout = 0;
            pdraw->mStateCue[pdraw->mStateCuePt].state = pdraw->mContext.states[1038];
            pdraw->mStateCuePt += 1;
        }
        pdraw->mContext.states[1038].ivalue = pdraw->mDefaultStates[2604].ivalue;
        pdraw->mContext.states[1038].crc = 0x550b8a2c;
        pdraw->mContext.sstate.modified = 1;
        pdraw->mContext.sstate.modifiedcrc = 1;
    }
    sRender::getInstance()->copyRegion(pdraw, dst, dst, sz, false, false);
    pdraw->setRenderTarget(*mpMieDepthMap->mpRTView, nullptr, 0, 0);
    pdraw->clear(15, MtColorF(0.0f, 0.0f, 0.0f, 0.0f), 1.0f, 0);
    if (pdraw->mContext.states[1038].ivalue != pdraw->mDefaultStates[2605].ivalue) {
        if ((pdraw->mES & 128) != 0) {
            pdraw->mStateCue[pdraw->mStateCuePt].index = 1038;
            pdraw->mStateCue[pdraw->mStateCuePt].layout = 0;
            pdraw->mStateCue[pdraw->mStateCuePt].state = pdraw->mContext.states[1038];
            pdraw->mStateCuePt += 1;
        }
        pdraw->mContext.states[1038].ivalue = pdraw->mDefaultStates[2605].ivalue;
        pdraw->mContext.states[1038].crc = 0xdcb83a2du;
        pdraw->mContext.sstate.modified = 1;
        pdraw->mContext.sstate.modifiedcrc = 1;
    }
    sRender::getInstance()->copyRegion(pdraw, dst, dst, sz, false, false);
    pdraw->endBranch();
}

__attribute__((weak)) void uSky::draw1stPass(cDraw* pdraw) {
    DDON_STUB("uSky::draw1stPass")
    /* stub */
}

void uSky::draw2ndPass(cDraw* pdraw) {
    pdraw->setDrawPass(nDraw::PASS_FILL, false);
    pdraw->setDrawPriority(0);
    pdraw->setIndexBuffer(mpIndex, 0);
    pdraw->setVertexBuffer(0, mpVertex, 8, 0);
    pdraw->setPrimitiveTopology(nDraw::PT_TRIANGLESTRIP);
    pdraw->setInputLayout(0xce69f06du, 0);
    pdraw->setTechnique(0xe530bb4au, 1, 0);
    pdraw->setTexture(0x23a7c3e9u, mpRayleighDepthMap);
    pdraw->setTexture(0x6329c3eau, mpMieDepthMap);
    pdraw->setTexture(0x6edb93ebu, mpRayleighScatterMap);
    pdraw->setTexture(0x319d33ecu, mpMieScatterMap);
    pdraw->setTexture(0x367b03eeu, mpStarrySkyColorTexture);
    if (mCorrectHorizon) {
        pdraw->setFunction(0xa43u, 0x788e0a45u);
    } else {
        pdraw->setFunction(0xa43u, 0xf6a45a44u);
    }
    if (mCloudThickness > 0.0f && mCloudiness * mCloudScattering > 0.0f) {
        pdraw->setTexture(0x766823edu, mpCloudScatterMap);
    } else {
        pdraw->setTexture(0x766823edu, nullptr);
    }
    pdraw->beginDraw();
    pdraw->drawIndexed((mDivX * 2 + 2) * (mDivY - 2) + mDivX * 2, 0, 0);
    pdraw->endDraw();
}

__attribute__((weak)) void uSky::drawStar(cDraw* pdraw) {
    DDON_STUB("uSky::drawStar")
    /* stub */
}

MtVector3 uSky::getSunScatteredColor(f32 h) const {
    if (mpResource != nullptr) {
        return mpResource->getSunColor() * getOutScatter(mHeightOffset + h, mSunDirection);
    }
    return MtVector3::Zero;
}

void uSky::setupBlurParam(cDraw* pdraw) {
    const u32 w = mpCloudScatterMap->getWidth();
    f32 weights[5];
    f32 d = 1.0f;
    f32 n = 0.0f;
    for (s32 x = -2; x <= 2; x++) {
        f32 w = expf(-(x * x) / d);
        weights[x + 2] = w;
        n += w;
    }
    for (u32 i = 0; i < 5; i++) {
        weights[i] *= 1.0f / n;
    }
    uFilter::setSampleCount(pdraw, 5);
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x210u, false);
    if (pct != nullptr) {
        f32 offsets[5];
        const f32 iw = 1.0f / w;
        for (s32 i = -2; i <= 2; i++) {
            offsets[i + 2] = i * iw;
        }
        pct->setVectorF(0x400u, &MtVector4::Zero.x);
        pct->setVectorF(0x2400u, &MtVector4::One.x);
        pct->setScalarArrayF(0x4000u, offsets, 5);
        pct->setScalarArrayF(0x30000u, weights, 5);
        pdraw->endConstantBuffer(0x210u);
    }
}

void uSky::drawSun(cDraw* pdraw) {
    if (mpResource->mpSunTexture == nullptr) {
        return;
    }
    MtVector3 center = MtVector3::AxisZ * 1000.0f;
    MtVector3 cw = center.transform(mSunRotMat);
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x31bu, false);
    if (pct != nullptr) {
        pct->setMatrixF(0xF00u, &mSunRotMat.m[0].x);
        MtVector3 cx = (center - MtVector3::AxisX).transform(mSunRotMat);
        MtVector3 cy = (center + MtVector3::AxisY).transform(mSunRotMat);
        MtVector3 cz = (center - MtVector3::AxisZ).transform(mSunRotMat);
        pct->setVectorF(0x14800u, cx - cw);
        pct->setVectorF(0x18800u, cy - cw);
        pct->setVectorF(0x1c800u, cz - cw);
        pct->setVectorF(0x10800u, MtVector4(getSunScatteredColor(pdraw->getCameraPos().y) * mpResource->mSunMultiplier, 1.0f));
        pct->setScalarF(0x1f000u, mpResource->mSunRadius);
        pct->setScalarF(0x20000u, mpResource->mSunBodySize * 0.5f);
    }
    pdraw->endConstantBuffer(0x31bu);
    pdraw->setDrawPass(nDraw::PASS_FILL, false);
    pdraw->setDrawPriority(0x7FFFFFCu);
    struct VERTEX {
        MtFloat3 pos;
        MtFloat2 uv;
    };
    pdraw->setInputLayout(0x9821b06eu, 0);
    pdraw->setPrimitiveTopology(nDraw::PT_TRIANGLESTRIP);
    pdraw->setTechnique(0xe530bb4au, 2, 0);
    pdraw->setTexture(0xaf34338u, mpResource->mpSunTexture->mpTexture);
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

void uSky::drawMoon(cDraw* pdraw) {
    if (!mMoonEnable || mpResource->mpMoonTexture == nullptr) {
        return;
    }
    MtVector3 center = MtVector3::AxisZ * (mpResource->mMoonDistance / mpResource->mEarthRadius);
    MtVector3 cw = center.transform(mMoonRotMat);
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x31bu, false);
    if (pct != nullptr) {
        pct->setMatrixF(0xF00u, &mMoonRotMat.m[0].x);
        MtVector3 cx = (center - MtVector3::AxisX).transform(mMoonRotMat);
        MtVector3 cy = (center + MtVector3::AxisY).transform(mMoonRotMat);
        MtVector3 cz = (center - MtVector3::AxisZ).transform(mMoonRotMat);
        pct->setVectorF(0x14800u, cx - cw);
        pct->setVectorF(0x18800u, cy - cw);
        pct->setVectorF(0x1c800u, cz - cw);
        f32 rad = fabsf(mTime / 86400000.0f - mpResource->mMoonAge / 30.0f) * 2.0f * 3.14159265f * 0.5f;
        f32 es = mpResource->mEarthShine * (1.0f - sinf(rad) * tanf(rad) * logf(1.0f / tanf(rad * 0.5f)));
        MtVector3 ast_col = getMoonScatteredColor(pdraw->getCameraPos().y) * mpResource->mMoonMultiplier;
        pct->setVectorF(0x10800u, MtVector4(ast_col, 1.0f));
        pct->setVectorF(0x21800u, MtVector4(ast_col * es, 1.0f));
        pct->setScalarF(0x1f000u, mpResource->mMoonRadius);
        pct->setScalarF(0x20000u, mpResource->mMoonBodySize * 0.5f);
    }
    pdraw->endConstantBuffer(0x31bu);
    pdraw->setDrawPass(nDraw::PASS_FILL, false);
    pdraw->setDrawPriority(0x7FFFFFCu);
    struct VERTEX {
        MtFloat3 pos;
        MtFloat2 uv;
    };
    pdraw->setInputLayout(0x9821b06eu, 0);
    pdraw->setPrimitiveTopology(nDraw::PT_TRIANGLESTRIP);
    pdraw->setTechnique(0xe530bb4au, 3, 0);
    pdraw->setTexture(0xaf34338u, mpResource->mpMoonTexture->mpTexture);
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

MtVector3 uSky::getMoonScatteredColor(f32 h) const {
    if (mpResource != nullptr) {
        return mpResource->getMoonColor() * getOutScatter(mHeightOffset + h, mMoonDirection);
    }
    return MtVector3::Zero;
}

MtVector3 uSky::getOutScatter(f32 h, const MtVector3& light_dir) const {
    f32 earth_r = mpResource->mEarthRadius * 1000.0f;
    f32 atm_h = mpResource->mAtmosphereHeight * 1000.0f;
    f32 ars_h = mpResource->mAerosolHeight * 1000.0f;
    f32 atm_ave_h = mpResource->mAtmosphereAverageDensityHeight * 1000.0f;
    f32 ars_ave_h = mpResource->mAerosolAverageDensityHeight * 1000.0f;
    f32 pa_h = h * 0.01f;
    MtFloat2 begin(0.0f, pa_h + earth_r);
    MtFloat2 dir(sqrtf(1.0f - light_dir.y * light_dir.y), light_dir.y);
    MtFloat2 atm_t = getCrossPoint(begin, dir, earth_r + atm_h);
    if (atm_t.y > 0.0f) {
        f32 rd = getOpticalDepth(begin, dir, atm_t.y, earth_r, atm_h, atm_ave_h);
        MtFloat2 ars_t = getCrossPoint(begin, dir, earth_r + ars_h);
        f32 md = 0.0f;
        if (ars_t.y > 0.0f) {
            MtFloat2 ars_begin = begin;
            MtFloat2 ars_dir = dir;
            f32 t = ars_t.y;
            if (ars_t.x > 0.0f) {
                t = ars_t.y - ars_t.x;
                MtVector3 bp = MtVector3(0.0f, begin.y, 0.0f) + light_dir * ars_t.x;
                ars_begin = MtFloat2(0.0f, bp.length() - earth_r);
                ars_dir.y = bp.normalize().innerProduct(light_dir);
                ars_dir.x = sqrtf(1.0f - ars_dir.y * ars_dir.y);
            }
            md = getOpticalDepth(ars_begin, ars_dir, t, earth_r, atm_h, ars_ave_h);
        }
        MtVector3 rsc = mRayleighScatteringK * rd;
        MtVector3 msc = mMieScatteringK * md;
        MtVector3 tsc = rsc + msc;
        f32 csc = 0.0f;
        if (mCloudiness > 0.0f) {
            f32 c_h = mCloudHeight + mCloudThickness;
            f32 c_l = mCloudHeight;
            MtFloat2 t_hi = getCrossPoint(begin, dir, earth_r + c_h);
            MtFloat2 t_lo = getCrossPoint(begin, dir, earth_r + c_l);
            f32 t_lh = t_lo.x < 0.0f ? t_hi.y : t_lo.x;
            MtFloat2 ct = t_hi.x < 0.0f ? MtFloat2(0.0f, 0.0f) : MtFloat2(t_hi.x, t_lh);
            ct = pa_h > c_h ? ct : MtFloat2(0.0f, t_lh);
            ct = pa_h < c_l ? MtFloat2(t_lo.y, t_hi.y) : ct;
            f32 l = ct.y - ct.x > 0.0f ? ct.y - ct.x : 0.0f;
            csc = l * mCloudScatteringK;
        }
        MtVector3 sc;
        sc.x = expf((tsc.x + csc) * (-4.0f * 3.14159265f));
        sc.y = expf((tsc.y + csc) * (-4.0f * 3.14159265f));
        sc.z = expf((tsc.z + csc) * (-4.0f * 3.14159265f));
        return sc;
    }
    return MtVector3::Zero;
}

void uSky::setNorthAxis(uSky::NORTH_AXIS n) {
    mNorthAxis = static_cast<u32>(n);
}

void uSky::setTime(u32 t) {
    mTime = t % 0x5265C00u;
}

void uSky::setMieScattering(const MtVector3& ms) {
    mMieScattering.x = ms.x;
    mMieScattering.y = ms.y;
    mMieScattering.z = ms.z;
    mMieScattering.pad_ = 0.0f;
}

void uSky::setMieDensity(f32 d) {
    mMieDensity = d;
}

void uSky::setCloudScattering(f32 cs) {
    mCloudScattering = cs;
}

void uSky::setCloudiness(f32 c) {
    mCloudiness = c;
}

void uSky::setCloudEccentricity(f32 c) {
    mCloudEccentricity = c;
}

void uSky::setCloudHeight(f32 h) {
    mCloudHeight = h;
}

void uSky::setCloudThickness(f32 t) {
    mCloudThickness = t;
}

__attribute__((weak)) MtVector3 uSky::getAmbientColor(f32 h, f32 scale) const {
    DDON_STUB("uSky::getAmbientColor")
    __builtin_unreachable();
}

MtVector3 uSky::getBaseSunColor() const {
    if (mpResource != nullptr) {
        return mpResource->mSunColor;
    } else {
        return MtVector3::Zero;
    }
}

void uSky::setStarTexture(rTexture* pRes) {
    if (pRes == mpStarTexture) {
        return;
    }
    if (mpStarTexture != nullptr) {
        mpStarTexture->release();
        mpStarTexture = nullptr;
    }
    if (pRes == nullptr) {
        return;
    }
    mpStarTexture = pRes;
    pRes->addRef();
}

void uSky::setStarIntensity(f32 starIntensity) {
    mStarIntensity = starIntensity;
}

void uSky::setStarSize(f32 starSize) {
    mStarSize = starSize;
}

void uSky::setStarrySkyIntensity(f32 starrySkyIntensity) {
    mStarrySkyIntensity = starrySkyIntensity;
}

void uSky::setStarTwinkleAmplitude(f32 starTwinkleAmplitude) {
    mTwinkleAmplitude = starTwinkleAmplitude;
}

void uSky::setStarCount(u32 cnt) {
    if (mStarNum != cnt) {
        mStarNum = cnt;
        createStar();
    }
}

const MtDTI& uSkyFog::getDTI() const {
    return uSkyFog::DTI;
}

const MtDTI& uSky::getDTI() const {
    return uSky::DTI;
}

MtVector3 uSky::getSunDirforMoon() {
    return MtVector3(1.0f, 0.0f, 0.0f);
}

inline uSkyFog::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSkyFog::MyDTI uSkyFog::DTI("uSkyFog", &::uFog::DTI, 464ul, 0u, 0u);

inline uSky::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSky::MyDTI uSky::DTI("uSky", &::cUnit::DTI, 1280ul, 0u, 0u);

inline MtFloat2 uSky::getCrossPoint(const MtFloat2& begin, const MtFloat2& dir, f32 r) const {
    f32 b = (begin.x * dir.x + begin.y * dir.y) * 2.0f;
    f32 c = begin.x * begin.x + begin.y * begin.y - r * r;
    f32 d = b * b - 4.0f * c;
    if (d < 0.0f) {
        return MtFloat2(-1.0f, -1.0f);
    }
    d = sqrtf(d);
    return MtFloat2((-b - d) * 0.5f, (-b + d) * 0.5f);
}

inline f32 uSky::getOpticalDepth(const MtFloat2& begin, const MtFloat2& dir, f32 t, f32 earth_radius, f32 atmosphere_height, f32 average_height) const {
    f32 dt = t / mPreComputeLoopCount;
    f32 inv_ave_h = 1.0f / average_height;
    MtFloat2 step(dir.x * dt, dir.y * dt);
    f32 depth = 0.0f;
    MtFloat2 p = begin;
    f32 prev = expf(-(sqrtf(p.x * p.x + p.y * p.y) - earth_radius) * inv_ave_h);
    for (u32 i = 0; i < mPreComputeLoopCount; i++) {
        p.x += step.x;
        p.y += step.y;
        f32 h = sqrtf(p.x * p.x + p.y * p.y) - earth_radius;
        f32 cur = h > 0.0f ? expf(-h * inv_ave_h) : 1.0f;
        depth += (prev + cur) * 0.5f;
        prev = cur;
    }
    return depth * dt;
}

inline void* uSkyFog::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uSkyFog::DTI)->memAlloc(sz, align, ::uSkyFog::DTI.getID());
}

inline uSkyFog::uSkyFog(uSky* psky) : uFog() {
    mpSkyUnit = psky;
}

