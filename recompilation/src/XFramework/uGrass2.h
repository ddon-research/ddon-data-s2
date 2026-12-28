#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "cUnit.h"
#include "rGrass.h"
#include "rGrass2.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtHermiteCurve;
class MtMatrix;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class MtVector4;
class cDraw;
namespace nDraw { class ConstantTable; }
namespace nDraw { class VertexBuffer; }
class rGrass2;
class uGrassReceiver;

// Declarations
class uGrass2;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class uGrass2 : public cUnit
{
    friend class uGrassReceiver;
public:
    enum TEXTUREQUALITY
    {
        TQ_BILINEAR = 0,
        TQ_TRILINEAR = 1,
        TQ_ANISOTROPIC = 2,
        TQ_MAX = 3,
    };
    enum PCF_FILTER
    {
        PCF_DEFAULT = 0,
        PCF_BILINEAR_2x2 = 1,
        PCF_BILINEAR_3x3 = 2,
        PCF_BILINEAR_4x4 = 3,
        PCF_BILINEAR_6x6 = 4,
        PCF_BILINEAR_8x8 = 5,
    };
    enum QUALITYLEVEL
    {
        QL_DIFFUSE_ONLY = 1,
        QL_PER_PIXEL_LIGHTING = 2,
        QL_PER_PIXEL_SHADOW = 4,
        QL_REQUIRE_VTF = 8,
        QL_DEFERRED_RENDERING = 16,
        QL_FAST = 9,
        QL_GOOD = 8,
        QL_BETTER = 2,
        QL_BEST = 6,
        QL_DR = 16,
    };
public:
    template <typename _SOURCE, typename _DATA> class CacheManager;
    class MyDTI;
    struct Entry;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct Entry
    {
    public:
        u32 geom_lod : 2;  // offset: 0x0
        u32 dummy : 30;  // offset: 0x0
        f32 lod;  // offset: 0x4
        u32 pri;  // offset: 0x8
        const rGrass2::Cell* p_cell;  // offset: 0x10
        nDraw::VertexBuffer* p_vb;  // offset: 0x18
    };
public:
    template <typename _SOURCE, typename _DATA>
    class CacheManager
    {
    public:
        class Cache;
    public:
        class Cache
        {
        public:
            _DATA& instance();
        private:
            _DATA DATA;  // offset: 0x0
            _SOURCE* KEY;  // offset: 0x680
            u32 LRU;  // offset: 0x688
        };
    public:
        CacheManager();
        ~CacheManager();
        _DATA& get(_SOURCE* p_source);
        _SOURCE* key(u32 index);
        _DATA& instance(u32 index);
        void destroy();
        void update();
    private:
        u32 mCountDown;  // offset: 0x0
        u32 mCounter;  // offset: 0x4
        Cache mCache[24];  // offset: 0x10
        Cache* mpIndex[24];  // offset: 0x9d90
    public:
        static const u32 CACHE_NUM = 24;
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
    uGrass2();
    virtual ~uGrass2();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void sync();  // vtable slot 11
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    bool usingPointLightMaskMap() const;
    void setAmbientOcclusionScale(f32 value);
    f32 getAmbientOcclusionScale();
    void setAmbientOcclusionOffset(f32 value);
    f32 getAmbientOcclusionOffset();
    void setLightMapScale(f32 value);
    f32 getLightMapScale();
    void setLightMapOffset(f32 value);
    f32 getLightMapOffset();
    void setLightGroup(u32 group);
    u32 getLightGroup();
    void setWindGroup(u32 group);
    u32 getWindGroup();
    MtVector4 getColorTweak();
    void setColorTweak(const MtVector3& color);
    f32 getColorTweakBlendFactor();
    void setColorTweakBlendFactor(f32 factor);
    void setTextureQuality(TEXTUREQUALITY quality);
    TEXTUREQUALITY getTextureQuality();
    void setShadowFilterQuality(PCF_FILTER quality);
    PCF_FILTER getShadowFilterQuality();
    void setSHEnable(bool enable);
    bool getSHEnable();
    void setResource(rGrass2* p_resource);
    rGrass2* getResource();
    void setNearClipDistance(f32 clip_distance);
    f32 getNearClipDistance();
    void setFadeBeginDistance(f32 value);
    f32 getFadeBeginDistance();
    void setFadeEndDistance(f32 value);
    f32 getFadeEndDistance();
    void setFadeCurve(MtHermiteCurve& curve);
    MtHermiteCurve getFadeCurve();
    void drawPoint(cDraw* pdraw);
    bool isZPrepassEnable() const;
    void setZPrepassEnable(const bool);
protected:
    void setupCommon(cDraw* pdraw);
    void setupTriangle(cDraw* pdraw);
    void setupPoint(cDraw* pdraw);
    u32 drawEntry(cDraw* pdraw, Entry* p_entry);
    void drawShadowReceiver(cDraw* pdraw);
    void drawDefault(cDraw* pdraw);
    void drawDeferred(cDraw* pdraw);
    nDraw::ConstantTable* calcBillboard(cDraw* pdraw, rGrass::cSetting& setting, const MtMatrix& billboard_matrix);
protected:
    u32 mOneFrameTrial;  // offset: 0x48
    f32 mCacheBeginDistance;  // offset: 0x4c
    bool mDebug;  // offset: 0x50
    bool mPopping;  // offset: 0x51
    bool mUsingPointLightMask;  // offset: 0x52
    bool mForcedFade;  // offset: 0x53
    bool mSH;  // offset: 0x54
    bool mBillboardMode;  // offset: 0x55
    bool mZPrepassEnable;  // offset: 0x56
    f32 mFadeBeginDistance;  // offset: 0x58
    f32 mFadeEndDistance;  // offset: 0x5c
    u32 mMaxLightNum;  // offset: 0x60
    u32 mLightGroup;  // offset: 0x64
    u32 mWindGroup;  // offset: 0x68
    u32 mTextureQuality;  // offset: 0x6c
    f32 mVisiblePercent;  // offset: 0x70
    f32 mNearClipDistance;  // offset: 0x74
    MtVector4 mAmbientOcclusion;  // offset: 0x80
    MtVector4 mFadeParam;  // offset: 0x90
    MtVector4 mColorTweak;  // offset: 0xa0
    MtHermiteCurve mFadeCurve;  // offset: 0xb0
    u32 mRenderMode;  // offset: 0xf0
    u32 mPCFType;  // offset: 0xf4
    rGrass2* mpGrass;  // offset: 0xf8
    MtVector3 mOffset;  // offset: 0x100
    CacheManager<rGrass2::Cluster, rGrass2::Grass> mCache;  // offset: 0x110
    nDraw::ConstantTable* mpGrassMaterials[3][8];  // offset: 0x9f60
public:
    static MyDTI DTI;
protected:
    static const u32 MAX_ENTRY = 512;
};

inline void* uGrass2::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* uGrass2::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uGrass2::DTI);
}

inline bool uGrass2::usingPointLightMaskMap() const {
    return (mRenderMode & QL_PER_PIXEL_SHADOW) == 0;
}

inline void uGrass2::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGrass2::DTI)->memFree(p_addr);
}
