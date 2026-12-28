#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "nWeather.h"
#include "uFogExt.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtVector3;
class cIndoorSkyFogParam;
class cWeatherFogInfo;

// Declarations
class cCommonSkyFogData;
class cDayNightColorFogParam;
class uDayNightColorFog;
class uSkyColorFog;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cCommonSkyFogData : public MtObject
{
public:
    enum COMMON_SKY_FOG_KIND
    {
        CSFK_NONE = 0,
        CSFK_WEATHER = 1,
        CSFK_INDOOR = 2,
        CSFK_EVENT = 3,
        CSFK_NUM = 4,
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
    cCommonSkyFogData();
    virtual ~cCommonSkyFogData() {}
    void setEnable(bool);
    void setColor(MtVector3&);
    void setIntensity(f32);
    void setDensity(f32);
    void setExponentDensity(f32);
    void setStart(f32);
    void setEnd(f32);
    void setSupplementFrame(f32);
    void setKind(u32);
    bool isEnable();
    MtVector3 getColor();
    f32 getIntensity();
    f32 getDensity();
    f32 getExponentDensity();
    f32 getStart();
    f32 getEnd();
    f32 getSupplementFrame();
    u32 getKind();
    void copyData(cCommonSkyFogData* pData);
    bool isSameData(cCommonSkyFogData* pData);
    void init();
    void initFromData(cCommonSkyFogData* pData);
    void initFromData(cIndoorSkyFogParam* pData, MtVector3& color, f32 exdensity, f32 frame, bool enable, u32 kind);
    void initFromData(cWeatherFogInfo* pData, f32 density, f32 frame, u32 kind);
    void updateDataFromLerp(cCommonSkyFogData* pData, f32 rate);
    void updateDataFromLerp(cCommonSkyFogData* pStart, cCommonSkyFogData* pEnd, f32 rate);
private:
    bool mIsEnable;  // offset: 0x8
    MtVector3 mColor;  // offset: 0x10
    f32 mIntensity;  // offset: 0x20
    f32 mDensity;  // offset: 0x24
    f32 mExponentDensity;  // offset: 0x28
    f32 mStart;  // offset: 0x2c
    f32 mEnd;  // offset: 0x30
    f32 mSupplementFrame;  // offset: 0x34
    u32 mKind;  // offset: 0x38
    u32 mId;  // offset: 0x3c
public:
    static MyDTI DTI;
};

class cDayNightColorFogParam : public cWeatherObjectRes
{
public:
    enum DAY_NIGHT_FOG_KIND
    {
        DNFK_NONE = 0,
        DNFK_RESOURCE = 1,
        DNFK_WEATHER = 2,
        DNFK_PARTS = 3,
        DNFK_NUM = 4,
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
    cDayNightColorFogParam();
    virtual ~cDayNightColorFogParam() {}
    void setIsEnable(bool);
    bool isSameData(cDayNightColorFogParam* pData);
    void lerp(const cDayNightColorFogParam& a, const cDayNightColorFogParam& b, f32 rate);
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    f32 mHeightStart;  // offset: 0x8
    f32 mHeightEnd;  // offset: 0xc
    f32 mHeightDensity;  // offset: 0x10
    MtVector3 mHeightColor;  // offset: 0x20
    f32 mStart;  // offset: 0x30
    f32 mEnd;  // offset: 0x34
    f32 mDensity;  // offset: 0x38
    MtVector3 mColor;  // offset: 0x40
    f32 mDiffuseBlendFactor;  // offset: 0x50
    bool mIsEnable;  // offset: 0x54
    f32 mSupplementFrame;  // offset: 0x58
    s32 mId;  // offset: 0x5c
    u32 mKind;  // offset: 0x60
    static MyDTI DTI;
};

class uDayNightColorFog : public uColorFogExt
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
    uDayNightColorFog();
    virtual ~uDayNightColorFog();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    bool getDiffuseBlend() const;
    void setDiffuseBlend(bool);
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    cDayNightColorFogParam mBase;  // offset: 0x310
    cDayNightColorFogParam mNight;  // offset: 0x380
    f32 mChgSpeed;  // offset: 0x3f0
    cDayNightColorFogParam mReflectData;  // offset: 0x400
    cDayNightColorFogParam mStartData;  // offset: 0x470
    cDayNightColorFogParam mEndData;  // offset: 0x4e0
    f32 mBlendRatemBlendPassage;  // offset: 0x550
    static MyDTI DTI;
};

class uSkyColorFog : public uColorFogExt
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
    uSkyColorFog();
    virtual ~uSkyColorFog();
    virtual void move();  // vtable slot 9
    void updateEndData(cCommonSkyFogData* lEndData);
    cCommonSkyFogData* getSkyFogEndData();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
private:
    f32 mBlendPassage;  // offset: 0x304
    cCommonSkyFogData mReflectData;  // offset: 0x310
    cCommonSkyFogData mStartData;  // offset: 0x350
    cCommonSkyFogData mEndData;  // offset: 0x390
public:
    static MyDTI DTI;
};

inline void* cCommonSkyFogData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDayNightColorFogParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uDayNightColorFog::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uSkyColorFog::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline cCommonSkyFogData::cCommonSkyFogData() {
    init();
}

inline void cCommonSkyFogData::copyData(cCommonSkyFogData* pData) {
    mColor = pData->mColor;
    mIntensity = pData->mIntensity;
    mDensity = pData->mDensity;
    mExponentDensity = pData->mExponentDensity;
    mStart = pData->mStart;
    mEnd = pData->mEnd;
    mKind = pData->mKind;
    mId = pData->mId;
}

inline MtVector3 cCommonSkyFogData::getColor() {
    // unproven
    return mColor;
}

inline f32 cCommonSkyFogData::getDensity() {
    return mDensity;
}

inline f32 cCommonSkyFogData::getEnd() {
    return mEnd;
}

inline f32 cCommonSkyFogData::getExponentDensity() {
    return mExponentDensity;
}

inline f32 cCommonSkyFogData::getIntensity() {
    return mIntensity;
}

inline u32 cCommonSkyFogData::getKind() {
    // unproven
    return mKind;
}

inline f32 cCommonSkyFogData::getStart() {
    return mStart;
}

inline f32 cCommonSkyFogData::getSupplementFrame() {
    // unproven
    return mSupplementFrame;
}

inline void cCommonSkyFogData::initFromData(cCommonSkyFogData* pData) {
    mIsEnable = pData->mIsEnable;
    mSupplementFrame = pData->mSupplementFrame;
    copyData(pData);
}

inline bool cCommonSkyFogData::isEnable() {
    return mIsEnable;
}

inline bool cCommonSkyFogData::isSameData(cCommonSkyFogData* pData) {
    return mId == pData->mId;
}

inline void uSkyColorFog::updateEndData(cCommonSkyFogData* lEndData) {
    if (!mEndData.isSameData(lEndData)) {
        if (mEndData.getKind() == cCommonSkyFogData::CSFK_NONE) {
            mBlendPassage = lEndData->getSupplementFrame();
        } else {
            mBlendPassage = 0.0f;
            mStartData.initFromData(&mReflectData);
        }
        mEndData.initFromData(lEndData);
    } else {
        mEndData.initFromData(lEndData);
    }
}

inline MtAllocator* cCommonSkyFogData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cCommonSkyFogData::DTI);
}

inline void* cCommonSkyFogData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCommonSkyFogData::DTI)->memAlloc(sz, align, ::cCommonSkyFogData::DTI.::MtDTI::getID());
}

inline void* cDayNightColorFogParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDayNightColorFogParam::DTI)->memAlloc(sz, align, ::cDayNightColorFogParam::DTI.::MtDTI::getID());
}

inline void cDayNightColorFogParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDayNightColorFogParam::DTI)->memFree(p_addr);
}

inline void* uDayNightColorFog::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uDayNightColorFog::DTI)->memAlloc(sz, align, ::uDayNightColorFog::DTI.::MtDTI::getID());
}

inline void uDayNightColorFog::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uDayNightColorFog::DTI)->memFree(p_addr);
}

inline void uSkyColorFog::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSkyColorFog::DTI)->memFree(p_addr);
}
