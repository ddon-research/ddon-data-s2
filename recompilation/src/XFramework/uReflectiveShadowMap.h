#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive2D.h"
#include "cUnit.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtMatrix;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtRect;
class MtUI;
class MtVector3;
class cDraw;
namespace nDraw { class Texture; }
class uLight;

// Declarations
class uReflectiveShadowMap;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class uReflectiveShadowMap : public cUnit
{
public:
    enum REDUCTION_RATIO
    {
        REDUCTION_RATIO_4 = 0,
        REDUCTION_RATIO_5 = 1,
        REDUCTION_RATIO_6 = 2,
        REDUCTION_RATIO_8 = 3,
    };
    enum GATHER_TYPE
    {
        GATHER_TYPE_FIXED = 0,
        GATHER_TYPE_FIXED_LARGE_SIZE = 1,
        GATHER_TYPE_FIXED_HIGH_QUALITY = 2,
        GATHER_TYPE_VARIABLE = 3,
        GATHER_TYPE_MAX = 4,
    };
    enum BLUR_SIZE
    {
        BLUR_SIZE_8 = 0,
        BLUR_SIZE_12 = 1,
        BLUR_SIZE_16 = 2,
        BLUR_SIZE_MAX = 3,
    };
    enum UPSAMPLING_TYPE
    {
        UPSAMPLING_TYPE_BILATERAL = 0,
        UPSAMPLING_TYPE_BILINEAR = 1,
    };
public:
    class MyDTI;
    struct Context;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct Context
    {
    public:
        MtMatrix view;  // offset: 0x0
        MtMatrix proj;  // offset: 0x40
        MtRect viewport;  // offset: 0x80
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
    uReflectiveShadowMap();
    virtual ~uReflectiveShadowMap();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void moveAfter();  // vtable slot 10
    virtual void sync();  // vtable slot 11
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    void setMapSize(u32 size);
    u32 getMapSize() const;
    void setReductionRatio(u32 ratio);
    u32 getReductionRatio() const;
private:
    void calcMatrices(cDraw* pdraw, Context& contex) const;
    void drawScene(cDraw* pdraw, const Context& context);
    void drawIndirectLighting(cDraw* pdraw, const Context& context);
    void releaseRSMTexture();
    void releaseTexture();
private:
    nDraw::Texture* mRSMBuffer0;  // offset: 0x48
    nDraw::Texture* mRSMBuffer1;  // offset: 0x50
    nDraw::Texture* mDepthStencil;  // offset: 0x58
    nDraw::Texture* mGBufferReduction;  // offset: 0x60
    nDraw::Texture* mDiffuseBufferReduction;  // offset: 0x68
    nDraw::Texture* mTempBuffer;  // offset: 0x70
    f32 mViewDistance;  // offset: 0x78
    f32 mBackwardViewDistance;  // offset: 0x7c
    u32 mMapSize;  // offset: 0x80
    MtVector3 mLightDir;  // offset: 0x90
    MtVector3 mLightColor;  // offset: 0xa0
    uLight* mpTargetLight;  // offset: 0xb0
    bool mTargetLightEnable;  // offset: 0xb8
    bool mIndirectLighting;  // offset: 0xb9
    u32 mReductionRatio;  // offset: 0xbc
    f32 mGatherSize;  // offset: 0xc0
    f32 mGatherStep;  // offset: 0xc4
    u32 mGatherType;  // offset: 0xc8
    f32 mDistanceBias;  // offset: 0xcc
    f32 mLightingIntensity;  // offset: 0xd0
    f32 mBlurFactorDepth;  // offset: 0xd4
    f32 mBlurFactorNormal;  // offset: 0xd8
    u32 mBlurSize;  // offset: 0xdc
    f32 mUpsamplingFactorDepth;  // offset: 0xe0
    f32 mUpsamplingFactorNormal;  // offset: 0xe4
    u32 mUpsamplingType;  // offset: 0xe8
    f32 mUpsamplingSize;  // offset: 0xec
public:
    static MyDTI DTI;
};

inline void* uReflectiveShadowMap::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 uReflectiveShadowMap::getMapSize() const {
    return this->mMapSize;
}

inline u32 uReflectiveShadowMap::getReductionRatio() const {
    return this->mReductionRatio;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* uReflectiveShadowMap::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uReflectiveShadowMap::DTI)->memAlloc(sz, align, ::uReflectiveShadowMap::DTI.::MtDTI::mID);
}

inline void uReflectiveShadowMap::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uReflectiveShadowMap::DTI)->memFree(p_addr);
}

inline uReflectiveShadowMap::uReflectiveShadowMap() {
    this->::cUnit::mDrawMode = 1;
    this->mTempBuffer = nullptr;
    this->mDiffuseBufferReduction = nullptr;
    this->mGBufferReduction = nullptr;
    this->mDepthStencil = nullptr;
    this->mRSMBuffer1 = nullptr;
    this->mRSMBuffer0 = nullptr;
    this->mViewDistance = 6000.0f;
    this->mBackwardViewDistance = 2000.0f;
    this->mMapSize = 128;
    this->mLightDir.x = ::MtVector3::AxisY.x;
    this->mLightDir.y = ::MtVector3::AxisY.y;
    this->mLightDir.z = ::MtVector3::AxisY.z;
    this->mLightDir.pad_ = 0.0f;
    this->mLightColor.x = ::MtVector3::One.x;
    this->mLightColor.y = ::MtVector3::One.y;
    this->mLightColor.z = ::MtVector3::One.z;
    this->mLightColor.pad_ = 0.0f;
    this->mpTargetLight = nullptr;
    this->mTargetLightEnable = false;
    this->mIndirectLighting = true;
    this->mReductionRatio = 0;
    this->mGatherSize = 10.0f;
    this->mGatherStep = 1.0f;
    this->mGatherType = 0;
    this->mDistanceBias = 50.0f;
    this->mLightingIntensity = 10000.0f;
    this->mBlurFactorDepth = 0.4f;
    this->mBlurFactorNormal = 2.0f;
    this->mBlurSize = 1;
    this->mUpsamplingFactorDepth = 1.0f;
    this->mUpsamplingFactorNormal = 4.0f;
    this->mUpsamplingType = 0;
    this->mUpsamplingSize = 2.0f;
}
