#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../XFramework/cResource.h"
#include "nDDOUtility.h"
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

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtDataWriter;
class MtObject;
class MtPropertyList;
class MtStream;
class MtVector3;
class cWeatherScriptCmds;
class rModel;
class rScheduler;
class rSky;
class rSoundRequest;
class rStarCatalog;
class rTexture;
class rWeatherEffectParam;

// Declarations
class cWeatherCloudModel;
class cWeatherFogInfo;
class cWeatherInfo;
class cWeatherParam;
class cWeatherParamEfcInfo;
class cWeatherParamInfo;
class rWeatherFogInfo;
class rWeatherInfoTbl;
class rWeatherParamEfcInfo;
class rWeatherParamInfoTbl;
class rWeatherStageInfo;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using cWeatherAttrFlag = nDDOUtility::cBitSet<32>;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;

class cWeatherCloudModel : public cWeatherObjectRes
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cWeatherCloudModel();
    virtual ~cWeatherCloudModel();
    void load(MtDataReader& r);
    void save(MtDataWriter& w);
public:
    res_ptr<rModel> mpModel;  // offset: 0x8
    u32 mColorType;  // offset: 0x10
    f32 mSunColorScale;  // offset: 0x14
    f32 mSaturationScale;  // offset: 0x18
    f32 mIntensityScale;  // offset: 0x1c
    f32 mFogMulRate;  // offset: 0x20
    f32 mFogAddRate;  // offset: 0x24
    u32 mViewType;  // offset: 0x28
    static MyDTI DTI;
};

class cWeatherFogInfo : public cWeatherObjectRes
{
public:
    enum ResStatus
    {
        DATA_VERSION = 3,
    };
    enum
    {
        CHG_MODE_LINEAR = 0,
        CHG_MODE_SMOOTH = 1,
        CHG_MODE_EXPONENT = 2,
        CHG_MODE_NUM = 3,
    };
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cWeatherFogInfo();
    virtual ~cWeatherFogInfo() {}
    static void lerp(cWeatherFogInfo* pDst, const cWeatherFogInfo& a, const cWeatherFogInfo& b, f32 rate);
    void lerp(const cWeatherFogInfo& a, const cWeatherFogInfo& b, f32 rate);
    static void blend(cWeatherFogInfo* pDst, const cWeatherFogInfo& a, const cWeatherFogInfo& b, f32 rate, u32 mode);
    void blendModeA(const cWeatherFogInfo& a, const cWeatherFogInfo& b, f32 rate);
    static void copy(cWeatherFogInfo* pDst, const cWeatherFogInfo& src);
    void copy(const cWeatherFogInfo& src);
    void resetParam();
public:
    u32 mTime;  // offset: 0x8
    f32 mStart;  // offset: 0xc
    f32 mEnd;  // offset: 0x10
    f32 mExponentDensity;  // offset: 0x14
    u32 mChgMode;  // offset: 0x18
    MtVector3 mColor;  // offset: 0x20
    static MyDTI DTI;
};

class cWeatherInfo : public cWeatherObjectRes
{
public:
    enum ResStatus
    {
        DATA_VERSION = 16,
    };
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cWeatherInfo();
    virtual ~cWeatherInfo();
public:
    u16 mID;  // offset: 0x8
    f32 mToFrame;  // offset: 0xc
    f32 mWaterLRate;  // offset: 0x10
    cWeatherScriptCmds mScriptsEfc;  // offset: 0x18
    cWeatherScriptCmds mScriptsSound;  // offset: 0xa0
    cWeatherAttrFlag mWeatherAttrFlag;  // offset: 0x128
    static MyDTI DTI;
};

class cWeatherParam : public cWeatherObjectRes
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cWeatherParam();
    static void copy(cWeatherParam* pDst, const cWeatherParam& src);
    static void lerp(cWeatherParam* pDst, const cWeatherParam& a, const cWeatherParam& b, f32 rate);
    static void setupDefault(cWeatherParam* pDst);
    void copy(const cWeatherParam&);
    void lerp(const cWeatherParam& a, const cWeatherParam& b, f32 rate);
    void setupDefault();
    void load(MtDataReader& r);
    void save(MtDataWriter& w);
public:
    MtVector3 mSunColor;  // offset: 0x10
    MtVector3 mMieScattering;  // offset: 0x20
    f32 mMieDensity;  // offset: 0x30
    f32 mCloudHeight;  // offset: 0x34
    f32 mCloudiness;  // offset: 0x38
    f32 mCloudThickness;  // offset: 0x3c
    f32 mCloudScattering;  // offset: 0x40
    f32 mCloudEccentricity;  // offset: 0x44
    f32 mMoonLRate;  // offset: 0x48
    f32 mSunIntensityRate;  // offset: 0x4c
    f32 mEnvMapBaseScale;  // offset: 0x50
    f32 mFogDensity;  // offset: 0x54
    static MyDTI DTI;
};

class cWeatherParamEfcInfo : public cWeatherObjectRes
{
public:
    enum
    {
        DATA_VERSION = 1,
    };
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cWeatherParamEfcInfo();
    virtual ~cWeatherParamEfcInfo();
public:
    s32 mWeatherID;  // offset: 0x8
    res_ptr<rWeatherEffectParam> mpEfcParam;  // offset: 0x10
    static MyDTI DTI;
};

class rWeatherFogInfo : public rTbl2<cWeatherFogInfo>
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    virtual bool loadData(MtDataReader& in, cWeatherFogInfo* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

class rWeatherInfoTbl : public rTbl2<cWeatherInfo>
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    virtual bool loadData(MtDataReader& in, cWeatherInfo* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

class rWeatherParamEfcInfo : public rTbl2<cWeatherParamEfcInfo>
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    virtual bool loadData(MtDataReader& in, cWeatherParamEfcInfo* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

class rWeatherStageInfo : public cResource
{
public:
    enum ResStatus
    {
        MAGIC_NUM = 1598640983,
        DATA_VERSION = 7,
    };
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    rWeatherStageInfo();
    virtual ~rWeatherStageInfo();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    rSky* getSkyRes();
    rSky* getRefSkyRes();
    rScheduler* getModelScheduler();
    rModel* getStarModel();
    rTexture* getStarTexture();
    rStarCatalog* getStarCatalog();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
public:
    res_ptr<rSky> mpSkyRes;  // offset: 0x70
    res_ptr<rSky> mpRefSkyRes;  // offset: 0x78
    res_ptr<rScheduler> mpModelScheduler;  // offset: 0x80
    res_ptr<rModel> mpStarModel;  // offset: 0x88
    res_ptr<rTexture> mpStarTex;  // offset: 0x90
    res_ptr<rStarCatalog> mpStarCatalog;  // offset: 0x98
    f32 mStarSize;  // offset: 0xa0
    f32 mStarrySkyIntensity;  // offset: 0xa4
    f32 mStarTwinkleAmplitude;  // offset: 0xa8
    MtVector3 mEnvMapBaseColor[2];  // offset: 0xb0
    f32 mEnvMapBlendColorScale[2];  // offset: 0xd0
    static MyDTI DTI;
};

class cWeatherParamInfo : public cWeatherObjectRes
{
public:
    enum ResStatus
    {
        DATA_VERSION = 12,
    };
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cWeatherParamInfo();
    virtual ~cWeatherParamInfo();
public:
    cWeatherParam mWeatherParam;  // offset: 0x10
    s32 mWeatherID;  // offset: 0x70
    f32 mWeatherSoundVolume;  // offset: 0x74
    f32 mWeatherStarIntensity;  // offset: 0x78
    f32 mLightMainIntensityScale;  // offset: 0x7c
    f32 mLightMainSatuationScale;  // offset: 0x80
    MtVector3 mLightSubDayColor;  // offset: 0x90
    MtVector3 mLightHemiDayColor;  // offset: 0xa0
    MtVector3 mLightHemiDayRevColor;  // offset: 0xb0
    res_ptr<rWeatherFogInfo> mpFogParam;  // offset: 0xc0
    res_ptr<rSoundRequest> mpSoundReq;  // offset: 0xc8
    MtTypedArray<cWeatherCloudModel> mClouds;  // offset: 0xd0
    static MyDTI DTI;
};

class rWeatherParamInfoTbl : public rTbl2<cWeatherParamInfo>
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    virtual bool loadData(MtDataReader& in, cWeatherParamInfo* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

inline void* cWeatherCloudModel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cWeatherFogInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cWeatherFogInfo::cWeatherFogInfo() {
    this->mTime = 0;
    this->mStart = 0.0f;
    this->mEnd = 100000.0f;
    this->mExponentDensity = 16.0f;
    this->mChgMode = 0;
    this->mColor.x = 0.266437f;
    this->mColor.y = 0.499144f;
    this->mColor.z = 0.783563f;
    this->mColor.pad_ = 0.0f;
}

inline void* cWeatherInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cWeatherInfo::~cWeatherInfo() {
}

inline void* cWeatherParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cWeatherParamEfcInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cWeatherParamInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rWeatherFogInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rWeatherInfoTbl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rWeatherParamEfcInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rWeatherParamInfoTbl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rWeatherStageInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rWeatherStageInfo::~rWeatherStageInfo() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../generated/shared/nDDOIO.h"

inline cWeatherCloudModel::cWeatherCloudModel() {
    mColorType = 0;
    mSunColorScale = 0.1f;
    mSaturationScale = 0.2f;
    mIntensityScale = 1.0f;
    mFogMulRate = 1.0f;
    mFogAddRate = 1.0f;
    mViewType = 0;
}

inline void* cWeatherCloudModel::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cWeatherCloudModel::DTI)->memAlloc(sz, align, cWeatherCloudModel::DTI.getID());
}

inline void cWeatherFogInfo::blend(cWeatherFogInfo* pDst, const cWeatherFogInfo& a, const cWeatherFogInfo& b, f32 rate, u32 mode) {
    if (pDst == nullptr) {
        return;
    }
    f32 blend;
    switch (mode) {
    case CHG_MODE_SMOOTH:
        blend = MtEaseCurve::Smooth.easeIn(rate);
        break;
    case CHG_MODE_EXPONENT:
        blend = MtEaseCurve::Exponent.easeIn(rate);
        break;
    default:
        blend = MtEaseCurve::Linear.easeIn(rate);
        break;
    }
    lerp(pDst, a, b, blend);
}

inline void cWeatherFogInfo::blendModeA(const cWeatherFogInfo& a, const cWeatherFogInfo& b, f32 rate) {
    blend(this, a, b, rate, a.mChgMode);
}

inline void cWeatherFogInfo::copy(cWeatherFogInfo* pDst, const cWeatherFogInfo& src) {
    pDst->mTime = src.mTime;
    pDst->mStart = src.mStart;
    pDst->mEnd = src.mEnd;
    pDst->mExponentDensity = src.mExponentDensity;
    pDst->mChgMode = src.mChgMode;
    pDst->mColor = src.mColor;
}

inline void cWeatherFogInfo::copy(const cWeatherFogInfo& src) {
    copy(this, src);
}

inline void cWeatherFogInfo::lerp(const cWeatherFogInfo& a, const cWeatherFogInfo& b, f32 rate) {
    lerp(this, a, b, rate);
}

inline void cWeatherFogInfo::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cWeatherFogInfo::DTI)->memFree(p_addr);
}

inline void* cWeatherFogInfo::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cWeatherFogInfo::DTI)->memAlloc(sz, align, ::cWeatherFogInfo::DTI.::MtDTI::getID());
}

inline void cWeatherFogInfo::resetParam() {
    // unproven
    mTime = 0;
    mStart = 0.0f;
    mEnd = 100000.0f;
    mExponentDensity = 16.0f;
    mChgMode = 0;
    mColor = MtVector3(0.266437f, 0.499144f, 0.783563f);
}

inline void cWeatherInfo::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cWeatherInfo::DTI)->memFree(p_addr);
}

inline void* cWeatherInfo::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cWeatherInfo::DTI)->memAlloc(sz, align, ::cWeatherInfo::DTI.::MtDTI::getID());
}

inline void cWeatherParam::copy(cWeatherParam* pDst, const cWeatherParam& src) {
    pDst->mSunColor = src.mSunColor;
    pDst->mMieScattering = src.mMieScattering;
    pDst->mMieDensity = src.mMieDensity;
    pDst->mCloudHeight = src.mCloudHeight;
    pDst->mCloudiness = src.mCloudiness;
    pDst->mCloudThickness = src.mCloudThickness;
    pDst->mEnvMapBaseScale = src.mEnvMapBaseScale;
    pDst->mFogDensity = src.mFogDensity;
    pDst->mCloudScattering = src.mCloudScattering;
    pDst->mCloudEccentricity = src.mCloudEccentricity;
    pDst->mMoonLRate = src.mMoonLRate;
    pDst->mSunIntensityRate = src.mSunIntensityRate;
}

inline void cWeatherParam::lerp(const cWeatherParam& a, const cWeatherParam& b, f32 rate) {
    lerp(this, a, b, rate);
}

inline void cWeatherParam::load(MtDataReader& r) {
    nDDOIO::readData(r, mSunColor);
    nDDOIO::readData(r, mMieScattering);
    nDDOIO::readData(r, mMieDensity);
    nDDOIO::readData(r, mCloudHeight);
    nDDOIO::readData(r, mCloudiness);
    nDDOIO::readData(r, mCloudThickness);
    nDDOIO::readData(r, mCloudScattering);
    nDDOIO::readData(r, mCloudEccentricity);
    nDDOIO::readData(r, mSunIntensityRate);
    nDDOIO::readData(r, mEnvMapBaseScale);
    nDDOIO::readData(r, mFogDensity);
    nDDOIO::readData(r, mMoonLRate);
}

inline void cWeatherParam::setupDefault() {
    // unproven
    setupDefault(this);
}

inline cWeatherParamEfcInfo::cWeatherParamEfcInfo() {
    mWeatherID = 0;
}

inline void cWeatherParamEfcInfo::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cWeatherParamEfcInfo::DTI)->memFree(p_addr);
}

inline void* cWeatherParamEfcInfo::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cWeatherParamEfcInfo::DTI)->memAlloc(sz, align, cWeatherParamEfcInfo::DTI.getID());
}

inline void* cWeatherParamEfcInfo::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cWeatherParamEfcInfo::DTI)->memAlloc(sz, align, ::cWeatherParamEfcInfo::DTI.::MtDTI::getID());
}

inline cWeatherParamInfo::cWeatherParamInfo() {
    mWeatherID = 0;
    mWeatherSoundVolume = 1.0f;
    mWeatherStarIntensity = 30.0f;
    mLightMainIntensityScale = 3.0f;
    mLightMainSatuationScale = 1.0f;
    MtVector3 t0;
    t0.x = 0.055f;
    t0.y = 0.112f;
    t0.z = 0.165f;
    mLightSubDayColor = t0;
    MtVector3 t1;
    t1.x = 0.055f;
    t1.y = 0.112f;
    t1.z = 0.165f;
    mLightHemiDayColor = t1;
    MtVector3 t2;
    t2.x = 0.03f;
    t2.y = 0.061f;
    t2.z = 0.09f;
    mLightHemiDayRevColor = t2;
    mClouds.setAutoDelete(true);
}

inline void cWeatherParamInfo::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cWeatherParamInfo::DTI)->memFree(p_addr);
}

inline void* cWeatherParamInfo::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cWeatherParamInfo::DTI)->memAlloc(sz, align, cWeatherParamInfo::DTI.getID());
}

inline void* cWeatherParamInfo::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cWeatherParamInfo::DTI)->memAlloc(sz, align, ::cWeatherParamInfo::DTI.::MtDTI::getID());
}

inline rScheduler* rWeatherStageInfo::getModelScheduler() {
    return mpModelScheduler.getResPtr();
}

inline rSky* rWeatherStageInfo::getRefSkyRes() {
    return mpRefSkyRes.getResPtr();
}

inline rSky* rWeatherStageInfo::getSkyRes() {
    return mpSkyRes.getResPtr();
}

inline rModel* rWeatherStageInfo::getStarModel() {
    return mpStarModel.getResPtr();
}

inline void* rWeatherStageInfo::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(rWeatherStageInfo::DTI)->memAlloc(sz, align, rWeatherStageInfo::DTI.getID());
}

inline rWeatherStageInfo::rWeatherStageInfo() {
    setAttribute(18u);
    mStarSize = 4.0f;
    mStarrySkyIntensity = 3.0f;
    mStarTwinkleAmplitude = 0.4f;
    MtVector3 t0;
    t0.x = 0.3f;
    t0.y = 0.3f;
    t0.z = 0.3f;
    mEnvMapBaseColor[0] = t0;
    MtVector3 t1;
    t1.x = 1.0f;
    t1.y = 1.0f;
    t1.z = 1.0f;
    mEnvMapBaseColor[1] = t1;
    mEnvMapBlendColorScale[0] = 0.8f;
    mEnvMapBlendColorScale[1] = 0.05f;
}

inline void cWeatherCloudModel::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cWeatherCloudModel::DTI)->memFree(p_addr);
}

inline void* cWeatherFogInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cWeatherFogInfo::DTI)->memAlloc(sz, align, ::cWeatherFogInfo::DTI.::MtDTI::getID());
}

inline void cWeatherFogInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cWeatherFogInfo::DTI)->memFree(p_addr);
}

inline void* cWeatherInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cWeatherInfo::DTI)->memAlloc(sz, align, ::cWeatherInfo::DTI.::MtDTI::getID());
}

inline void cWeatherInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cWeatherInfo::DTI)->memFree(p_addr);
}

inline void* cWeatherParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cWeatherParam::DTI)->memAlloc(sz, align, ::cWeatherParam::DTI.::MtDTI::getID());
}

inline void cWeatherParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cWeatherParam::DTI)->memFree(p_addr);
}

inline void cWeatherParamEfcInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cWeatherParamEfcInfo::DTI)->memFree(p_addr);
}

inline void cWeatherParamInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cWeatherParamInfo::DTI)->memFree(p_addr);
}

inline void* rWeatherFogInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rWeatherFogInfo::DTI)->memAlloc(sz, align, ::rWeatherFogInfo::DTI.::MtDTI::getID());
}

inline void rWeatherFogInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rWeatherFogInfo::DTI)->memFree(p_addr);
}

inline void* rWeatherInfoTbl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rWeatherInfoTbl::DTI)->memAlloc(sz, align, ::rWeatherInfoTbl::DTI.::MtDTI::getID());
}

inline void rWeatherInfoTbl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rWeatherInfoTbl::DTI)->memFree(p_addr);
}

inline void* rWeatherParamEfcInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rWeatherParamEfcInfo::DTI)->memAlloc(sz, align, ::rWeatherParamEfcInfo::DTI.::MtDTI::getID());
}

inline void rWeatherParamEfcInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rWeatherParamEfcInfo::DTI)->memFree(p_addr);
}

inline void* rWeatherParamInfoTbl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rWeatherParamInfoTbl::DTI)->memAlloc(sz, align, ::rWeatherParamInfoTbl::DTI.::MtDTI::getID());
}

inline void rWeatherParamInfoTbl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rWeatherParamInfoTbl::DTI)->memFree(p_addr);
}

inline void rWeatherStageInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rWeatherStageInfo::DTI)->memFree(p_addr);
}
