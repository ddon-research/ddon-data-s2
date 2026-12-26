// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "rWeatherInfo.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtDataWriter.h"
#include "../../MT/MtEaseCurve.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtStream.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nDDOIO.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nWeather.h"
#include "../../XFramework/rModel.h"
#include "../../XFramework/rScheduler.h"
#include "../../XFramework/rSky.h"
#include "../../XFramework/rSoundRequest.h"
#include "rTbl2.h"
#include "../../XFramework/rTexture.h"
#include "rWeatherEffectParam.h"
#include "rWeatherScript.h"
#include "res_ptr.h"
#include "../../XFramework/sResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

#ifndef DDON_SIGNATURE_PROBE
extern template __attribute__((noinline)) void rTbl2<cWeatherInfo>::allocData(unsigned int);
extern template __attribute__((noinline)) void rTbl2<cWeatherParamEfcInfo>::allocData(unsigned int);
#endif

using u32 = unsigned int;
bool calcWeatherFogInfoTime(cWeatherFogInfo* pDst, rWeatherFogInfo* pRes, u32 time);
using u32 = unsigned int;
bool calcWeatherFogInfoTime(cWeatherFogInfo* pDst, cWeatherParamInfo* pRes, u32 time);

const MtDTI& cWeatherCloudModel::getDTI() const {
    return cWeatherCloudModel::DTI;
}

cWeatherCloudModel::~cWeatherCloudModel() {
}

void cWeatherCloudModel::load(MtDataReader& r) {
    char t0[64];
    const MtDTI* t1;
    r.readString(t0, 64u);
    if (t0[0] != '\0') {
        t1 = MtDTI::from(t0, cResource::DTI);
        r.readString(t0, 64u);
        mpModel.mpPtr = static_cast<rModel*>(sResource::getInstance()->create(*t1, t0, 1u));
    }
    nDDOIO::readData(r, mColorType);
    nDDOIO::readData(r, mSunColorScale);
    nDDOIO::readData(r, mSaturationScale);
    nDDOIO::readData(r, mIntensityScale);
    nDDOIO::readData(r, mFogMulRate);
    nDDOIO::readData(r, mFogAddRate);
    nDDOIO::readData(r, mViewType);
}

MtObject* cWeatherCloudModel::MyDTI::newInstance() const {
    return new (16u) cWeatherCloudModel;
}

const MtDTI& cWeatherFogInfo::getDTI() const {
    return cWeatherFogInfo::DTI;
}

void cWeatherFogInfo::lerp(cWeatherFogInfo* pDst, const cWeatherFogInfo& a, const cWeatherFogInfo& b, f32 rate) {
    if (pDst == nullptr) {
        return;
    }
    pDst->mTime = nDDOMath::lerp(a.mTime, b.mTime, rate);
    const f32 t0 = a.mColor.y;
    const f32 t1 = b.mColor.y;
    const f32 t2 = a.mColor.z;
    const f32 t3 = b.mColor.z;
    pDst->mColor.x = (a.mColor.x * (1.0f - rate)) + (b.mColor.x * rate);
    pDst->mColor.y = (t0 * (1.0f - rate)) + (t1 * rate);
    pDst->mColor.z = (t2 * (1.0f - rate)) + (t3 * rate);
    pDst->mColor.pad_ = 0.0f;
    pDst->mExponentDensity = nDDOMath::lerp(a.mExponentDensity, b.mExponentDensity, rate);
    pDst->mStart = nDDOMath::lerp(a.mStart, b.mStart, rate);
    pDst->mEnd = nDDOMath::lerp(a.mEnd, b.mEnd, rate);
}

MtObject* cWeatherFogInfo::MyDTI::newInstance() const {
    return new (16u) cWeatherFogInfo;
}

const MtDTI& cWeatherInfo::getDTI() const {
    return cWeatherInfo::DTI;
}

cWeatherInfo::cWeatherInfo() {
    mID = 0;
    mToFrame = 200.0f;
    mWaterLRate = 1.0f;
}

MtObject* cWeatherInfo::MyDTI::newInstance() const {
    return new (16u) cWeatherInfo;
}

const MtDTI& cWeatherParam::getDTI() const {
    return cWeatherParam::DTI;
}

cWeatherParam::cWeatherParam() {
    mSunColor.x = 21.6f;
    mSunColor.y = 23.49f;
    mSunColor.z = 27.0f;
    mSunColor.pad_ = 0.0f;
    mMieScattering = static_cast<MtVector3>(7.554876f);
    mMieDensity = 1.0f;
    mCloudHeight = 4000.0f;
    mCloudiness = 0.0f;
    mCloudThickness = 100.0f;
    mCloudScattering = 0.0f;
    mCloudEccentricity = 0.4f;
    mMoonLRate = 1.0f;
    mSunIntensityRate = 1.0f;
    mEnvMapBaseScale = 1.0f;
    mFogDensity = 1.0f;
}

void cWeatherParam::lerp(cWeatherParam* pDst, const cWeatherParam& a, const cWeatherParam& b, f32 rate) {
    // Approximate from the ELF
    if (0.0f >= rate) {
        pDst->mSunColor.x = a.mSunColor.x;
        pDst->mSunColor.y = a.mSunColor.y;
        pDst->mSunColor.z = a.mSunColor.z;
        pDst->mSunColor.pad_ = 0.0f;
        pDst->mMieScattering.x = a.mMieScattering.x;
        pDst->mMieScattering.y = a.mMieScattering.y;
        pDst->mMieScattering.z = a.mMieScattering.z;
        pDst->mMieScattering.pad_ = 0.0f;
        pDst->mMieDensity = a.mMieDensity;
        pDst->mCloudHeight = a.mCloudHeight;
        pDst->mCloudiness = a.mCloudiness;
        pDst->mCloudThickness = a.mCloudThickness;
        pDst->mEnvMapBaseScale = a.mEnvMapBaseScale;
        pDst->mFogDensity = a.mFogDensity;
        pDst->mCloudScattering = a.mCloudScattering;
        pDst->mCloudEccentricity = a.mCloudEccentricity;
        pDst->mMoonLRate = a.mMoonLRate;
        pDst->mSunIntensityRate = a.mSunIntensityRate;
    } else {
        if (1.0f > rate) {
            const f32 t0 = a.mSunColor.y;
            const f32 t1 = b.mSunColor.y;
            const f32 t2 = a.mSunColor.z;
            const f32 t3 = b.mSunColor.z;
            pDst->mSunColor.x = (a.mSunColor.x * (1.0f - rate)) + (b.mSunColor.x * rate);
            pDst->mSunColor.y = (t0 * (1.0f - rate)) + (t1 * rate);
            pDst->mSunColor.z = (t2 * (1.0f - rate)) + (t3 * rate);
            pDst->mSunColor.pad_ = 0.0f;
            const f32 t4 = a.mMieScattering.y;
            const f32 t5 = b.mMieScattering.y;
            const f32 t6 = a.mMieScattering.z;
            const f32 t7 = b.mMieScattering.z;
            pDst->mMieScattering.x = (a.mMieScattering.x * (1.0f - rate)) + (b.mMieScattering.x * rate);
            pDst->mMieScattering.y = (t4 * (1.0f - rate)) + (t5 * rate);
            pDst->mMieScattering.z = (t6 * (1.0f - rate)) + (t7 * rate);
            pDst->mMieScattering.pad_ = 0.0f;
            pDst->mMieDensity = nDDOMath::lerp(a.mMieDensity, b.mMieDensity, rate);
            pDst->mCloudHeight = nDDOMath::lerp(a.mCloudHeight, b.mCloudHeight, rate);
            pDst->mCloudiness = nDDOMath::lerp(a.mCloudiness, b.mCloudiness, rate);
            pDst->mCloudThickness = nDDOMath::lerp(a.mCloudThickness, b.mCloudThickness, rate);
            pDst->mCloudScattering = nDDOMath::lerp(a.mCloudScattering, b.mCloudScattering, rate);
            pDst->mCloudEccentricity = nDDOMath::lerp(a.mCloudEccentricity, b.mCloudEccentricity, rate);
            pDst->mSunIntensityRate = nDDOMath::lerp(a.mSunIntensityRate, b.mSunIntensityRate, rate);
            pDst->mEnvMapBaseScale = nDDOMath::lerp(a.mEnvMapBaseScale, b.mEnvMapBaseScale, rate);
            pDst->mFogDensity = nDDOMath::lerp(a.mFogDensity, b.mFogDensity, rate);
            pDst->mMoonLRate = nDDOMath::lerp(a.mMoonLRate, b.mMoonLRate, rate);
        } else {
            pDst->mSunColor.x = b.mSunColor.x;
            pDst->mSunColor.y = b.mSunColor.y;
            pDst->mSunColor.z = b.mSunColor.z;
            pDst->mSunColor.pad_ = 0.0f;
            pDst->mMieScattering.x = b.mMieScattering.x;
            pDst->mMieScattering.y = b.mMieScattering.y;
            pDst->mMieScattering.z = b.mMieScattering.z;
            pDst->mMieScattering.pad_ = 0.0f;
            pDst->mMieDensity = b.mMieDensity;
            pDst->mCloudHeight = b.mCloudHeight;
            pDst->mCloudiness = b.mCloudiness;
            pDst->mCloudThickness = b.mCloudThickness;
            pDst->mEnvMapBaseScale = b.mEnvMapBaseScale;
            pDst->mFogDensity = b.mFogDensity;
            pDst->mCloudScattering = b.mCloudScattering;
            pDst->mCloudEccentricity = b.mCloudEccentricity;
            pDst->mMoonLRate = b.mMoonLRate;
            pDst->mSunIntensityRate = b.mSunIntensityRate;
        }
    }
}

void cWeatherParam::setupDefault(cWeatherParam* pDst) {
    pDst->mSunColor.x = 21.6f;
    pDst->mSunColor.y = 23.49f;
    pDst->mSunColor.z = 27.0f;
    pDst->mSunColor.pad_ = 0.0f;
    pDst->mMieScattering.x = 7.554876f;
    pDst->mMieScattering.y = 7.554876f;
    pDst->mMieScattering.z = 7.554876f;
    pDst->mMieScattering.pad_ = 0.0f;
    pDst->mMieDensity = 1.0f;
    pDst->mCloudHeight = 4000.0f;
    pDst->mCloudiness = 0.0f;
    pDst->mCloudThickness = 100.0f;
    pDst->mCloudScattering = 0.0f;
    pDst->mCloudEccentricity = 0.4f;
    pDst->mMoonLRate = 1.0f;
    pDst->mSunIntensityRate = 1.0f;
    pDst->mEnvMapBaseScale = 1.0f;
    pDst->mFogDensity = 1.0f;
}

MtObject* cWeatherParam::MyDTI::newInstance() const {
    return new (16u) cWeatherParam;
}

const MtDTI& cWeatherParamEfcInfo::getDTI() const {
    return cWeatherParamEfcInfo::DTI;
}

cWeatherParamEfcInfo::~cWeatherParamEfcInfo() {
}

MtObject* cWeatherParamEfcInfo::MyDTI::newInstance() const {
    return new (16u) cWeatherParamEfcInfo;
}

const MtDTI& cWeatherParamInfo::getDTI() const {
    return cWeatherParamInfo::DTI;
}

cWeatherParamInfo::~cWeatherParamInfo() {
}

MtObject* cWeatherParamInfo::MyDTI::newInstance() const {
    return new (16u) cWeatherParamInfo;
}

const MtDTI& rWeatherFogInfo::getDTI() const {
    return rWeatherFogInfo::DTI;
}

bool rWeatherFogInfo::loadData(MtDataReader& in, cWeatherFogInfo* pData) {
    pData->mTime = in.readU32();
    pData->mStart = in.readF32();
    pData->mEnd = in.readF32();
    pData->mExponentDensity = in.readF32();
    pData->mColor = in.readV3();
    return true;
}

MT_CTSTR rWeatherFogInfo::getExt() const {
    return "wtf";
}

u32 rWeatherFogInfo::getDataVersion() const {
    return 3;
}

MtObject* rWeatherFogInfo::MyDTI::newInstance() const {
    return new (16u) rWeatherFogInfo;
}

const MtDTI& rWeatherInfoTbl::getDTI() const {
    return rWeatherInfoTbl::DTI;
}

bool rWeatherInfoTbl::loadData(MtDataReader& in, cWeatherInfo* pData) {
    pData->mID = in.readU16();
    pData->mToFrame = in.readF32();
    pData->mWaterLRate = in.readF32();
    cWeatherAttrFlag* held0 = &pData->mWeatherAttrFlag;
    u32 t0 = in.readU32();
    in.read(static_cast<void*>(held0), t0 * 4u);
    pData->mScriptsEfc.load(in);
    pData->mScriptsSound.load(in);
    return true;
}

MT_CTSTR rWeatherInfoTbl::getExt() const {
    return "wta";
}

u32 rWeatherInfoTbl::getDataVersion() const {
    return 16;
}

MtObject* rWeatherInfoTbl::MyDTI::newInstance() const {
    return new (16u) rWeatherInfoTbl;
}

const MtDTI& rWeatherParamEfcInfo::getDTI() const {
    return rWeatherParamEfcInfo::DTI;
}

bool rWeatherParamEfcInfo::loadData(MtDataReader& in, cWeatherParamEfcInfo* pData) {
    nDDOIO::readData(in, pData->mWeatherID);
    char t0[64];
    const MtDTI* t1;
    in.readString(t0, 64u);
    if (t0[0] != '\0') {
        t1 = MtDTI::from(t0, cResource::DTI);
        in.readString(t0, 64u);
        pData->mpEfcParam.mpPtr = static_cast<rWeatherEffectParam*>(sResource::getInstance()->create(*t1, t0, 1u));
    }
    return true;
}

MT_CTSTR rWeatherParamEfcInfo::getExt() const {
    return "wte";
}

u32 rWeatherParamEfcInfo::getDataVersion() const {
    return 1;
}

MtObject* rWeatherParamEfcInfo::MyDTI::newInstance() const {
    return new (16u) rWeatherParamEfcInfo;
}

const MtDTI& rWeatherParamInfoTbl::getDTI() const {
    return rWeatherParamInfoTbl::DTI;
}

bool rWeatherParamInfoTbl::loadData(MtDataReader& in, cWeatherParamInfo* pData) {
    pData->mWeatherParam.load(in);
    nDDOIO::readData(in, pData->mWeatherID);
    nDDOIO::readData(in, pData->mWeatherSoundVolume);
    nDDOIO::readData(in, pData->mWeatherStarIntensity);
    nDDOIO::readData(in, pData->mLightMainIntensityScale);
    nDDOIO::readData(in, pData->mLightMainSatuationScale);
    nDDOIO::readData(in, pData->mLightSubDayColor);
    nDDOIO::readData(in, pData->mLightHemiDayColor);
    nDDOIO::readData(in, pData->mLightHemiDayRevColor);
    char t0[64];
    const MtDTI* t1;
    in.readString(t0, 64u);
    if (t0[0] != '\0') {
        t1 = MtDTI::from(t0, cResource::DTI);
        in.readString(t0, 64u);
        pData->mpFogParam.mpPtr = static_cast<rWeatherFogInfo*>(sResource::getInstance()->create(*t1, t0, 1u));
    }
    in.readString(t0, 64u);
    if (t0[0] != '\0') {
        t1 = MtDTI::from(t0, cResource::DTI);
        in.readString(t0, 64u);
        pData->mpSoundReq.mpPtr = static_cast<rSoundRequest*>(sResource::getInstance()->create(*t1, t0, 1u));
    }
    nDDOIO::readMtArray(in, pData->mClouds);
    return true;
}

MT_CTSTR rWeatherParamInfoTbl::getExt() const {
    return "wtl";
}

u32 rWeatherParamInfoTbl::getDataVersion() const {
    return 12;
}

MtObject* rWeatherParamInfoTbl::MyDTI::newInstance() const {
    return new (16u) rWeatherParamInfoTbl;
}

const MtDTI& rWeatherStageInfo::getDTI() const {
    return rWeatherStageInfo::DTI;
}

void rWeatherStageInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpSkyRes", "resource", static_cast<void*>(&mpSkyRes), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpRefSkyRes", "resource", static_cast<void*>(&mpRefSkyRes), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpModelScheduler", "resource", static_cast<void*>(&mpModelScheduler), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpStarModel", "resource", static_cast<void*>(&mpStarModel), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpStarTex", "resource", static_cast<void*>(&mpStarTex), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpStarCatalog", "resource", static_cast<void*>(&mpStarCatalog), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStarSize", &mStarSize, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStarrySkyIntensity", &mStarrySkyIntensity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStarTwinkleAmplitude", &mStarTwinkleAmplitude, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnvMapBaseColor", &mEnvMapBaseColor[0], 2080u, 2u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnvMapBlendColorScale", &mEnvMapBlendColorScale[0], 2080u, 2u);
}

MT_CTSTR rWeatherStageInfo::getExt() const {
    return "wsi";
}

bool rWeatherStageInfo::load(MtStream& in) {
    char t0[64];
    const MtDTI* t1;
    MtDataReader r(in, 4096u);
    u32 magic;
    u32 version;
    nDDOIO::readData(r, magic);
    nDDOIO::readData(r, version);
    if (magic != MAGIC_NUM || version != DATA_VERSION) {
        return false;
    }
    r.readString(t0, 64u);
    if (t0[0] != '\0') {
        t1 = MtDTI::from(t0, cResource::DTI);
        r.readString(t0, 64u);
        mpSkyRes.mpPtr = static_cast<rSky*>(sResource::getInstance()->create(*t1, t0, 1u));
    }
    r.readString(t0, 64u);
    if (t0[0] != '\0') {
        t1 = MtDTI::from(t0, cResource::DTI);
        r.readString(t0, 64u);
        mpRefSkyRes.mpPtr = static_cast<rSky*>(sResource::getInstance()->create(*t1, t0, 1u));
    }
    r.readString(t0, 64u);
    if (t0[0] != '\0') {
        t1 = MtDTI::from(t0, cResource::DTI);
        r.readString(t0, 64u);
        mpModelScheduler.mpPtr = static_cast<rScheduler*>(sResource::getInstance()->create(*t1, t0, 1u));
    }
    r.readString(t0, 64u);
    if (t0[0] != '\0') {
        t1 = MtDTI::from(t0, cResource::DTI);
        r.readString(t0, 64u);
        mpStarModel.mpPtr = static_cast<rModel*>(sResource::getInstance()->create(*t1, t0, 1u));
    }
    r.readString(t0, 64u);
    if (t0[0] != '\0') {
        t1 = MtDTI::from(t0, cResource::DTI);
        r.readString(t0, 64u);
        mpStarTex.mpPtr = static_cast<rTexture*>(sResource::getInstance()->create(*t1, t0, 1u));
    }
    r.readString(t0, 64u);
    if (t0[0] != '\0') {
        t1 = MtDTI::from(t0, cResource::DTI);
        r.readString(t0, 64u);
        mpStarCatalog.mpPtr = static_cast<rStarCatalog*>(sResource::getInstance()->create(*t1, t0, 1u));
    }
    nDDOIO::readData(r, mStarSize);
    nDDOIO::readData(r, mStarrySkyIntensity);
    nDDOIO::readData(r, mStarTwinkleAmplitude);
    for (u32 i = 0; i < 2; i++) {
        nDDOIO::readData(r, mEnvMapBaseColor[i]);
    }
    for (u32 i = 0; i < 2; i++) {
        nDDOIO::readData(r, mEnvMapBlendColorScale[i]);
    }
    return true;
}

bool rWeatherStageInfo::save(MtStream& out) {
    MtDataWriter w(out, 4096u, 4096u);
    u32 magic = MAGIC_NUM;
    u32 version = DATA_VERSION;
    nDDOIO::writeData(w, magic);
    nDDOIO::writeData(w, version);
    cResource* t0;
    t0 = mpSkyRes.mpPtr;
    if (t0 != nullptr) {
        w.writeString(t0->getDTI().getName());
        w.writeString(t0->getPath());
    } else {
        w.writeString("");
    }
    t0 = mpRefSkyRes.mpPtr;
    if (t0 != nullptr) {
        w.writeString(t0->getDTI().getName());
        w.writeString(t0->getPath());
    } else {
        w.writeString("");
    }
    t0 = mpModelScheduler.mpPtr;
    if (t0 != nullptr) {
        w.writeString(t0->getDTI().getName());
        w.writeString(t0->getPath());
    } else {
        w.writeString("");
    }
    t0 = mpStarModel.mpPtr;
    if (t0 != nullptr) {
        w.writeString(t0->getDTI().getName());
        w.writeString(t0->getPath());
    } else {
        w.writeString("");
    }
    t0 = mpStarTex.mpPtr;
    if (t0 != nullptr) {
        w.writeString(t0->getDTI().getName());
        w.writeString(t0->getPath());
    } else {
        w.writeString("");
    }
    t0 = mpStarCatalog.mpPtr;
    if (t0 != nullptr) {
        w.writeString(t0->getDTI().getName());
        w.writeString(t0->getPath());
    } else {
        w.writeString("");
    }
    nDDOIO::writeData(w, mStarSize);
    nDDOIO::writeData(w, mStarrySkyIntensity);
    nDDOIO::writeData(w, mStarTwinkleAmplitude);
    for (u32 i = 0; i < 2; i++) {
        MtFloat3 t1;
        t1.x = mEnvMapBaseColor[i].x;
        t1.y = mEnvMapBaseColor[i].y;
        t1.z = mEnvMapBaseColor[i].z;
        w.writeV3(t1);
    }
    for (u32 i = 0; i < 2; i++) {
        nDDOIO::writeData(w, mEnvMapBlendColorScale[i]);
    }
    return true;
}

MtObject* rWeatherStageInfo::MyDTI::newInstance() const {
    return new (16u) rWeatherStageInfo;
}

__attribute__((weak)) bool calcWeatherFogInfoTime(cWeatherFogInfo* pDst, rWeatherFogInfo* pRes, u32 time) {
    DDON_STUB("calcWeatherFogInfoTime")
    return {};
}

bool calcWeatherFogInfoTime(cWeatherFogInfo* pDst, cWeatherParamInfo* pRes, u32 time) {
    if (pRes != nullptr) {
        if (pRes->mpFogParam.mpPtr != nullptr) {
            return ::calcWeatherFogInfoTime(pDst, pRes->mpFogParam.mpPtr, time);
        }
    }
    return false;
}

inline cWeatherInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cWeatherInfo::MyDTI cWeatherInfo::DTI("cWeatherInfo", &::cWeatherObjectRes::DTI, 304ul, 0u, 0u);

inline rWeatherInfoTbl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rWeatherInfoTbl::MyDTI rWeatherInfoTbl::DTI("rWeatherInfoTbl", &::rTbl2Base::DTI, 128ul, 0u, 0u);

inline cWeatherParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cWeatherParam::MyDTI cWeatherParam::DTI("cWeatherParam", &::cWeatherObjectRes::DTI, 96ul, 0u, 0u);

inline cWeatherCloudModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cWeatherCloudModel::MyDTI cWeatherCloudModel::DTI("cWeatherCloudModel", &::cWeatherObjectRes::DTI, 48ul, 0u, 0u);

inline cWeatherParamInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cWeatherParamInfo::MyDTI cWeatherParamInfo::DTI("cWeatherParamInfo", &::cWeatherObjectRes::DTI, 240ul, 0u, 0u);

inline rWeatherParamInfoTbl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rWeatherParamInfoTbl::MyDTI rWeatherParamInfoTbl::DTI("rWeatherParamInfoTbl", &::rTbl2Base::DTI, 128ul, 0u, 0u);

inline cWeatherParamEfcInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cWeatherParamEfcInfo::MyDTI cWeatherParamEfcInfo::DTI("cWeatherParamEfcInfo", &::cWeatherObjectRes::DTI, 24ul, 0u, 0u);

inline rWeatherParamEfcInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rWeatherParamEfcInfo::MyDTI rWeatherParamEfcInfo::DTI("rWeatherParamEfcInfo", &::rTbl2Base::DTI, 128ul, 0u, 0u);

inline cWeatherFogInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cWeatherFogInfo::MyDTI cWeatherFogInfo::DTI("cWeatherFogInfo", &::cWeatherObjectRes::DTI, 48ul, 0u, 0u);

inline rWeatherFogInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rWeatherFogInfo::MyDTI rWeatherFogInfo::DTI("rWeatherFogInfo", &::rTbl2Base::DTI, 128ul, 0u, 0u);

inline rWeatherStageInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rWeatherStageInfo::MyDTI rWeatherStageInfo::DTI("rWeatherStageInfo", &::cResource::DTI, 224ul, 0u, 0u);

template MtTypedArray<cWeatherCloudModel>::~MtTypedArray();

template void nDDOIO::readMtArray(MtDataReader&, MtTypedArray<cWeatherCloudModel>&);

template cWeatherFogInfo* rTbl2<cWeatherFogInfo>::getData(unsigned int);

template cWeatherInfo* rTbl2<cWeatherInfo>::getData(unsigned int);

template cWeatherParamEfcInfo* rTbl2<cWeatherParamEfcInfo>::getData(unsigned int);

template cWeatherParamInfo* rTbl2<cWeatherParamInfo>::getData(unsigned int);

template bool rTbl2<cWeatherFogInfo>::load(MtStream&);

template bool rTbl2<cWeatherInfo>::load(MtStream&);

template bool rTbl2<cWeatherParamEfcInfo>::load(MtStream&);

template bool rTbl2<cWeatherParamInfo>::load(MtStream&);

template bool rTbl2<cWeatherFogInfo>::loadCore(MtDataReader&);

template bool rTbl2<cWeatherInfo>::loadCore(MtDataReader&);

template bool rTbl2<cWeatherParamEfcInfo>::loadCore(MtDataReader&);

template bool rTbl2<cWeatherParamInfo>::loadCore(MtDataReader&);

template const cWeatherFogInfo* rTbl2<cWeatherFogInfo>::getData(unsigned int) const;

template const cWeatherInfo* rTbl2<cWeatherInfo>::getData(unsigned int) const;

template const cWeatherParamEfcInfo* rTbl2<cWeatherParamEfcInfo>::getData(unsigned int) const;

template const cWeatherParamInfo* rTbl2<cWeatherParamInfo>::getData(unsigned int) const;

template unsigned int rTbl2<cWeatherFogInfo>::getDataNum() const;

template unsigned int rTbl2<cWeatherInfo>::getDataNum() const;

template unsigned int rTbl2<cWeatherParamEfcInfo>::getDataNum() const;

template unsigned int rTbl2<cWeatherParamInfo>::getDataNum() const;

template rTbl2<cWeatherFogInfo>::~rTbl2();

template rTbl2<cWeatherInfo>::~rTbl2();

template rTbl2<cWeatherParamEfcInfo>::~rTbl2();

template rTbl2<cWeatherParamInfo>::~rTbl2();

template void rTbl2<cWeatherInfo>::allocData(unsigned int);

template void rTbl2<cWeatherParamEfcInfo>::allocData(unsigned int);

