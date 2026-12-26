#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive3D.h"

// Forward declarations
class MtAABB;
struct MtFloat2;
class MtVector3;
class cUnit;
class uBaseEffect;
class uEffect;
class uSynchroAdhesion;
class uSynchroModel;

// Declarations
class cEffectTransparency;
class cEffectValueU32;
class cSynchronization;
class cTextureScroll;

// Type aliases from DWARF
using f32 = float;
using u32 = unsigned int;

class cEffectTransparency
{
    friend class uBaseEffect;
    friend class uEffect;
    friend class uSynchroAdhesion;
    friend class uSynchroModel;
public:
    cEffectTransparency();
    cEffectTransparency(f32);
    cEffectTransparency(const cEffectTransparency& Param);
    f32 getTransparency() const;
    f32 getViewTransparency(u32 ViewportNo) const;
    void setTransparency(f32 Rate);
    void setViewTransparency(f32, u32);
    void applyTransparency(f32 Value);
    void applyViewTransparency(f32, u32);
    void copyParam(const cEffectTransparency& OrgParam);
private:
    f32 mTransparency[8];  // offset: 0x0
};

class cEffectValueU32
{
public:
    u32 mValue0;  // offset: 0x0
    u32 mValue1;  // offset: 0x4
};

class cSynchronization
{
public:
    class BoundaryParam;
public:
    class BoundaryParam
    {
    public:
        BoundaryParam();
        ~BoundaryParam();
        u32 updateDrawView(u32 DrawView);
        void enable(const cSynchronization::BoundaryParam& Param);
        void disable();
    private:
        bool isBoundaryCulling(u32 ViewportNo);
    public:
        MtVector3 mPos;  // offset: 0x0
        MtAABB mBox;  // offset: 0x10
        f32 mRadius;  // offset: 0x30
        f32 mDistanceSQ;  // offset: 0x34
        u32 mRadiusEnable : 8;  // offset: 0x38
        u32 mBoxEnable : 8;  // offset: 0x38
        u32 mDistanceEnable : 8;  // offset: 0x38
        u32 mType : 8;  // offset: 0x38
        u32 mPadding323c;  // offset: 0x3c
    };
public:
    cSynchronization();
    ~cSynchronization();
    void init(cUnit* pParent);
    void update(u32 DrawMode, u32 DrawView);
    void enableCulling(const MtVector3& Pos, f32 DistSq);
    void disableCulling();
    void enableBoundary(const BoundaryParam& Param);
    void disableBoundary();
    bool isRelation() const;
    void updateDraw(cUnit* pUnit);
private:
    cUnit* mpParent;  // offset: 0x0
    u32 mDrawMode : 16;  // offset: 0x8
    u32 mDrawView : 16;  // offset: 0x8
    u32 mCullingFlag;  // offset: 0xc
    f32 mCullingDistSq;  // offset: 0x10
    MtVector3 mCullingPos;  // offset: 0x20
    BoundaryParam mBoundaryParam;  // offset: 0x30
};

class cTextureScroll
{
public:
    MtFloat2 interpolateTexOffset(u32 DataIndex, f32 InpRate, const MtFloat2& PatOfs) const;
    MtFloat2 getTexOffset(u32 DataIndex, const MtFloat2& PatOfs) const;
public:
    MtFloat2 mOffset[2];  // offset: 0x0
    f32 mSpeedU;  // offset: 0x10
    f32 mSpeedV;  // offset: 0x14
    u32 mStatus;  // offset: 0x18
    f32 mSpeedCoef;  // offset: 0x1c
};

inline cSynchronization::~cSynchronization() {
}

inline cSynchronization::BoundaryParam::~BoundaryParam() {
}

inline cEffectTransparency::cEffectTransparency() {
    // unproven
    setTransparency(1.0f);
}

inline void cEffectTransparency::copyParam(const cEffectTransparency& OrgParam) {
    for (u32 i = 0; i < 8; i++) {
        mTransparency[i] = OrgParam.mTransparency[i];
    }
}

inline f32 cEffectTransparency::getViewTransparency(u32 ViewportNo) const {
    if (ViewportNo < 8) {
        return mTransparency[ViewportNo];
    }
    return mTransparency[0];
}

inline void cEffectTransparency::setTransparency(f32 Rate) {
    // unproven
    for (u32 i = 0; i < 8; i++) {
        mTransparency[i] = Rate;
    }
}

inline cSynchronization::cSynchronization() {
    init(nullptr);
}

inline void cSynchronization::init(cUnit* pParent) {
    mpParent = pParent;
    mDrawMode = 0;
    mDrawView = 0;
    mCullingFlag = 0;
    mBoundaryParam.mRadiusEnable = 0;
    mBoundaryParam.mBoxEnable = 0;
    mBoundaryParam.mDistanceEnable = 0;
}

inline cSynchronization::BoundaryParam::BoundaryParam() {
    mRadiusEnable = 0;
    mBoxEnable = 0;
    mDistanceEnable = 0;
}

inline MtFloat2 cTextureScroll::interpolateTexOffset(u32 DataIndex, f32 InpRate, const MtFloat2& PatOfs) const {
    // unproven
    const MtFloat2& t0 = mOffset[DataIndex ^ 1];
    const MtFloat2& t1 = mOffset[DataIndex];
    f32 t2 = 1.0f - InpRate;
    f32 u = t0.x * t2 + t1.x * InpRate;
    f32 v = t0.y * t2 + t1.y * InpRate;
    u += PatOfs.x;
    v += PatOfs.y;
    if (u < -1.0f) {
        u += static_cast<f32>(static_cast<s32>(-u)) + 1.0f;
    } else if (u > 1.0f) {
        u -= static_cast<f32>(static_cast<s32>(u)) + 1.0f;
    }
    if (v < -1.0f) {
        v += static_cast<f32>(static_cast<s32>(-v)) + 1.0f;
    } else if (v > 1.0f) {
        v -= static_cast<f32>(static_cast<s32>(v)) + 1.0f;
    }
    return MtFloat2(u, v);
}
