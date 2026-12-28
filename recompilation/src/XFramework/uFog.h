#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "cUnit.h"

// Forward declarations
class MtAllocator;
class MtDTI;
struct MtFloat2;
struct MtFloat3;
struct MtFloat4;
class MtHermiteCurve;
class MtMatrix;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtQuaternion;
class MtRect;
class MtSize;
class MtUI;
class MtVector3;
class cDraw;
namespace nDraw { class Texture; }
class rImplicitSurface;
class rModel;
class rTexture;

// Declarations
class uColorFog;
class uFog;
class uLightScatteringFog;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using u32 = unsigned int;
using SO_HANDLE = u32;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u64 = __uint64_t;

class uFog : public cUnit
{
public:
    enum RENDER_TYPE
    {
        RENDER_INTEGRATE = 0,
        RENDER_HYBRID = 1,
        RENDER_POSTPROCESS = 2,
        __RENDER_TYPE__U32 = -1,
    };
    enum HEIGHT_TYPE
    {
        HEIGHT_NONE = 0,
        HEIGHT_WORLD_Y = 1,
        HEIGHT_DISTANCE = 2,
        HEIGHT_VOLUME = 3,
        __HEIGHT_TYPE__U32 = -1,
    };
    enum GROUP_TYPE
    {
        GROUP_0 = 1,
    };
public:
    class MyDTI;
    struct FOG_PARAM;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct alignas(8) FOG_PARAM
    {
    public:
        MtFloat3 FogColor;  // offset: 0x0
        f32 FogDensity;  // offset: 0xc
        f32 FogHStart;  // offset: 0x10
        f32 FogHInvRange;  // offset: 0x14
        f32 FogStart;  // offset: 0x18
        f32 FogInvRange;  // offset: 0x1c
        MtFloat3 FogHColor;  // offset: 0x20
        f32 FogHDensity;  // offset: 0x2c
        f32 FogUVScale;  // offset: 0x30
        f32 FogHSlopeBias;  // offset: 0x34
        MtFloat2 FogUVOffset;  // offset: 0x38
        f32 FogDiffuseBlend;  // offset: 0x40
        f32 FogLinearRate;  // offset: 0x44
        f32 FogWorldYRate;  // offset: 0x48
        f32 FogDistanceRate;  // offset: 0x4c
        f32 FogDistanceEstRate;  // offset: 0x50
        f32 FogDistanceNmlRate;  // offset: 0x54
        f32 FogDistanceTblRate;  // offset: 0x58
        f32 FogDistanceColTblRate;  // offset: 0x5c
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
    uFog();
    virtual ~uFog();
    RENDER_TYPE getRenderType() const;
    void setRenderType(RENDER_TYPE);
    u32 getGroup();
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    virtual void sync();  // vtable slot 11
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual u64 getSystemUnitGroup() const;  // vtable slot 8
    virtual void setState(cDraw* pdraw) {}  // vtable slot 24
    virtual bool isValidDrawBySystem() const;  // vtable slot 25
    void setHeightType(HEIGHT_TYPE);
    HEIGHT_TYPE getHeightType() const;
    void setHeightMap(rTexture* ptex);
    rTexture* getHeightMap();
    void setUVScale(f32);
    f32 getUVScale() const;
    void setUVOffset(const MtFloat2&);
    MtFloat2 getUVOffset() const;
    f32 getHeightStart();
    void setHeightStart(f32 v);
    f32 getHeightEnd();
    void setHeightEnd(f32 v);
    f32 getHeightDensity();
    void setHeightDensity(f32 v);
    MtVector3 getHeightColor();
    void setHeightColor(const MtVector3& v);
    f32 getHeightSlopeBias();
    void setHeightSlopeBias(f32);
    virtual void getDrawUnitState(u32& type, u32& priority) const;  // vtable slot 18
    void setLegacyMode(bool);
    bool getLegacyMode() const;
    bool hideHeightFog();
    bool hideVolumeFog();
    void copyRegion(cDraw* pdraw, const MtRect& dst_rect, const MtRect& src_rect, const MtSize& src_size);
    void drawDepth(cDraw* pdraw);
    void drawModel(cDraw* pdraw);
    void drawImplicitSurface(cDraw* pdraw);
public:
    RENDER_TYPE mRenderType;  // offset: 0x48
    SO_HANDLE mFogFunction;  // offset: 0x4c
    SO_HANDLE mFogVTFFunction;  // offset: 0x50
    SO_HANDLE mHeightFunction;  // offset: 0x54
    SO_HANDLE mHeightVTFFunction;  // offset: 0x58
    FOG_PARAM mFogParam;  // offset: 0x60
    HEIGHT_TYPE mHeightType;  // offset: 0xc0
    u32 mGroup;  // offset: 0xc4
    f32 mHeightStart;  // offset: 0xc8
    f32 mHeightEnd;  // offset: 0xcc
    f32 mHeightDensity;  // offset: 0xd0
    MtVector3 mHeightColor;  // offset: 0xe0
    MtFloat2 mUVOffset;  // offset: 0xf0
    f32 mUVScale;  // offset: 0xf8
    f32 mHeightSlopeBias;  // offset: 0xfc
    rTexture* mpHeightMap;  // offset: 0x100
    MtVector3 mPos;  // offset: 0x110
    MtQuaternion mQuat;  // offset: 0x120
    MtVector3 mScale;  // offset: 0x130
    MtMatrix mWmat;  // offset: 0x140
    rModel* mpModel;  // offset: 0x180
    rImplicitSurface* mpImplicitSurface;  // offset: 0x188
    nDraw::Texture* mpFogFrontDepth;  // offset: 0x190
    nDraw::Texture* mpFogBackDepth;  // offset: 0x198
    nDraw::Texture* mpDummy;  // offset: 0x1a0
    nDraw::Texture* mpFogFrontDepthSmall;  // offset: 0x1a8
    nDraw::Texture* mpFogBackDepthSmall;  // offset: 0x1b0
    bool mUseHighPrecisionModel;  // offset: 0x1b8
    bool mLegacyMode;  // offset: 0x1b9
    static MyDTI DTI;
};

class uLightScatteringFog : public uFog
{
public:
    class MyDTI;
    struct LS_PARAM;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct alignas(16) LS_PARAM
    {
    public:
        MtFloat4 LSFactor0;  // offset: 0x0
        MtFloat4 LSFactor1;  // offset: 0x10
        MtFloat4 LSFactor2;  // offset: 0x20
        MtFloat4 LSSunColor;  // offset: 0x30
        MtFloat3 LSSunDir;  // offset: 0x40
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
    uLightScatteringFog();
    virtual ~uLightScatteringFog();
    virtual void moveAfter();  // vtable slot 10
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void setState(cDraw* pdraw);  // vtable slot 24
    virtual bool isValidDrawBySystem() const;  // vtable slot 25
    MtVector3 getMeiScattering() const;
    MtVector3 getRaylieghScattering() const;
    MtVector3 getSunColor() const;
    MtVector3 getSunDirection() const;
    f32 getMeiDirective() const;
    f32 getDensity() const;
    void setMeiScattering(const MtVector3&);
    void setRaylieghScattering(const MtVector3&);
    void setSunColor(const MtVector3&);
    void setSunDirection(const MtVector3&);
    void setMeiDirective(f32);
    void setDensity(f32);
protected:
    MtVector3 mMeiScattering;  // offset: 0x1c0
    MtVector3 mRaylieghScattering;  // offset: 0x1d0
    MtVector3 mSunColor;  // offset: 0x1e0
    MtVector3 mSunDir;  // offset: 0x1f0
    f32 mMeiDirective;  // offset: 0x200
    f32 mDensity;  // offset: 0x204
    LS_PARAM mLSParam;  // offset: 0x210
public:
    static MyDTI DTI;
};

class uColorFog : public uFog
{
public:
    enum DISTANCE_TYPE
    {
        DISTANCE_NONE = 0,
        DISTANCE_LINEAR = 1,
        DISTANCE_EXP = 2,
        DISTANCE_EXP2 = 3,
        DISTANCE_TABLE = 4,
        DISTANCE_REVEXP = 5,
        DISTANCE_REVEXP2 = 6,
        __DISTANCE_TYPE_DWORD__ = 2147483647,
    };
    enum COLOR_TYPE
    {
        COLOR_CONSTANT = 0,
        COLOR_TABLE = 1,
        __COLOR_TYPE_DWORD__ = 2147483647,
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
    uColorFog();
    virtual ~uColorFog();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual void moveAfter();  // vtable slot 10
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void setState(cDraw* pdraw);  // vtable slot 24
    virtual bool isValidDrawBySystem() const;  // vtable slot 25
    void setDistanceType(DISTANCE_TYPE);
    DISTANCE_TYPE getDistanceType() const;
    void setColorType(COLOR_TYPE);
    COLOR_TYPE getColorType();
    void setColor(const MtVector3& c);
    const MtVector3 getColor() const;
    void setStart(f32 v);
    f32 getStart() const;
    void setEnd(f32 v);
    f32 getEnd() const;
    void setDensity(f32 v);
    f32 getDensity() const;
    void setExponentDensity(f32 v);
    f32 getExponentDensity() const;
    void setRangeBase(bool);
    bool isRangeBase() const;
    const nDraw::Texture* getFogTable() const;
    void setDensityCurve(const MtHermiteCurve&);
    const MtHermiteCurve& getDensityCurve() const;
    void setRCurve(const MtHermiteCurve&);
    const MtHermiteCurve& getRCurve() const;
    void setGCurve(const MtHermiteCurve&);
    const MtHermiteCurve& getGCurve() const;
    void setBCurve(const MtHermiteCurve&);
    const MtHermiteCurve& getBCurve() const;
protected:
    bool hideColorTable();
    bool hideDensityCurve();
    bool readonlyStartEnd();
    bool readonlyExpDensity();
protected:
    DISTANCE_TYPE mDistanceType;  // offset: 0x1bc
    COLOR_TYPE mFogColorType;  // offset: 0x1c0
    f32 mStart;  // offset: 0x1c4
    f32 mEnd;  // offset: 0x1c8
    f32 mExponentDensity;  // offset: 0x1cc
    f32 mDensity;  // offset: 0x1d0
    MtVector3 mColor;  // offset: 0x1e0
    bool mRangeBase;  // offset: 0x1f0
    bool mDiffuseBlend;  // offset: 0x1f1
    f32 mDiffuseBlendFactor;  // offset: 0x1f4
    nDraw::Texture* mpFogTable;  // offset: 0x1f8
    SO_HANDLE mDistanceFunction;  // offset: 0x200
    MtHermiteCurve mCurve;  // offset: 0x204
    MtHermiteCurve mRCurve;  // offset: 0x244
    MtHermiteCurve mGCurve;  // offset: 0x284
    MtHermiteCurve mBCurve;  // offset: 0x2c4
public:
    static MyDTI DTI;
};

inline void* uColorFog::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void uColorFog::setStart(f32 v) {
    this->mStart = v;
}

inline void uColorFog::setEnd(f32 v) {
    this->mEnd = v;
}

inline void uColorFog::setDensity(f32 v) {
    this->mDensity = v;
}

inline void uColorFog::setExponentDensity(f32 v) {
    this->mExponentDensity = v;
}

inline void* uFog::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void uFog::setHeightStart(f32 v) {
    this->mHeightStart = v;
}

inline void uFog::setHeightEnd(f32 v) {
    this->mHeightEnd = v;
}

inline void uFog::setHeightDensity(f32 v) {
    this->mHeightDensity = v;
}

inline void* uLightScatteringFog::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void uColorFog::setColor(const MtVector3& c) {
    mColor = c;
}

inline void uFog::setHeightColor(const MtVector3& v) {
    mHeightColor = v;
}

inline void* uColorFog::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uColorFog::DTI)->memAlloc(sz, align, ::uColorFog::DTI.::MtDTI::mID);
}

inline void uColorFog::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uColorFog::DTI)->memFree(p_addr);
}

inline void uFog::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uFog::DTI)->memFree(p_addr);
}

inline void* uLightScatteringFog::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uLightScatteringFog::DTI)->memAlloc(sz, align, ::uLightScatteringFog::DTI.::MtDTI::mID);
}

inline void uLightScatteringFog::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uLightScatteringFog::DTI)->memFree(p_addr);
}
