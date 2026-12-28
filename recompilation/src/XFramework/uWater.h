#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive3D.h"
#include "cSwing.h"
#include "cUnit.h"
#include "rEffectAnim.h"

// Forward declarations
class MtAABB;
class MtAllocator;
class MtColor;
class MtDTI;
struct MtFloat2;
struct MtFloat3;
class MtLineSegment;
class MtMatrix;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtRect;
class MtUI;
class MtVector2;
class MtVector3;
class MtVector4;
class cDraw;
class cEffectAnim;
class cSwing;
namespace nDraw { class IndexBuffer; }
namespace nDraw { class Texture; }
namespace nDraw { class VertexBuffer; }
class rEffectAnim;
class rModel;
class rTexture;

// Declarations
class uWater;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;

class uWater : public cUnit
{
public:
    enum PLACEMENT
    {
        ABOVE = 0,
        BELOW = 1,
    };
    enum DETAIL_COORDINATE
    {
        DC_WORLD = 0,
        DC_UV = 1,
    };
    enum BUBBLE_MODE
    {
        BM_DEPTH = 0,
        BM_HEIGHT = 1,
        BM_NORMAL = 2,
    };
    enum BUBBLE_COORDINATE
    {
        BC_WORLD = 0,
        BC_UV = 1,
    };
    enum RESOLUTION
    {
        LOW = 0,
        NORMAL = 1,
        HIGH = 2,
    };
    enum RIPPLE_PROJECTION_MODE
    {
        RP_XZ_PLANE = 0,
        RP_FRUSTUM = 1,
    };
public:
    class MyDTI;
    class Animation;
    struct WAVE_PARAM;
    struct RippleVertexDecl;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class Animation
    {
    public:
        struct Initializer;
    public:
        struct Initializer
        {
        public:
            rEffectAnim* mpAnimation;  // offset: 0x0
            u32 mSequenceNumber;  // offset: 0x8
            f32 mPatternSpeed;  // offset: 0xc
            MtVector3 mPos;  // offset: 0x10
            MtVector3 mSize;  // offset: 0x20
            MtVector3 mVelocity;  // offset: 0x30
            MtVector3 mScaling;  // offset: 0x40
        };
    public:
        Animation();
        ~Animation();
        void init(const Initializer& ini);
        void move(f32 delta_time);
        MtFloat2 getPos() const;
        MtFloat3 getSize() const;
        rEffectAnim::SEQ_PAT* getSeqPat();
        bool isActive() const;
        void deactive();
        void translate(const MtVector3& offset);
        static void* operator new(size_t size);
        static void operator delete(void* ptr);
        static void* operator new[](size_t size);
        static void operator delete[](void* ptr);
    private:
        cEffectAnim mAnim;  // offset: 0x0
        MtFloat2 mPos;  // offset: 0x10
        MtFloat2 mVelocity;  // offset: 0x18
        MtFloat3 mSize;  // offset: 0x20
        MtFloat3 mScaling;  // offset: 0x2c
        f32 mPatternSpeed;  // offset: 0x38
        rEffectAnim* mpAnimation;  // offset: 0x40
    };
public:
    struct WAVE_PARAM
    {
    public:
        MtVector4 winds[8];  // offset: 0x0
        MtVector4 params[8];  // offset: 0x80
        u32 counter;  // offset: 0x100
        f32 wave_factor;  // offset: 0x104
    };
public:
    struct RippleVertexDecl
    {
    public:
        f32 x;  // offset: 0x0
        f32 y;  // offset: 0x4
        f32 z;  // offset: 0x8
        f32 h;  // offset: 0xc
        f32 u;  // offset: 0x10
        f32 v;  // offset: 0x14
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
    uWater();
    virtual ~uWater();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    const MtVector3& getPos() const;
    const MtVector3& getAngle() const;
    const MtVector3& getScale() const;
    const MtMatrix& getWmat() const;
    rModel* getModel();
    bool getWaterMaskEnable() const;
    void setWaterMaskEnable(bool);
    bool getReflectionEnable() const;
    void setReflectionEnable(bool b);
    bool getRefractionEnable() const;
    void setRefractionEnable(bool b);
    bool getRippleEnable() const;
    void setRippleEnable(bool b);
    bool getShadowReceiveEnable() const;
    void setShadowReceiveEnable(bool v);
    u32 getResolution() const;
    void setResolution(u32 res);
    u32 getRippleMapSize() const;
    void setRippleMapSize(u32 size);
    u32 getRippleProjectionMode() const;
    void setRippleProjectionMode(u32 rp);
    u32 getRippleNum() const;
    void setRippleNum(u32 num);
    f32 getBubbleMaskThreshold() const;
    void setBubbleMaskThreshold(f32 value);
    MtVector2 getBubbleOffset() const;
    void setBubbleOffset(const MtVector2& value);
    MtVector2 getBubbleOffsetSpeed() const;
    void setBubbleOffsetSpeed(const MtVector2& value);
    MtVector2 getMaskingBubbleOffset() const;
    void setMaskingBubbleOffset(const MtVector2& value);
    MtVector2 getMaskingBubbleOffsetSpeed() const;
    void setMaskingBubbleOffsetSpeed(const MtVector2& value);
    void createRipple(rEffectAnim* panim, u32 seq, f32 pat_spd, const MtVector3& pos, const MtVector3& vel, const MtVector3& size, const MtVector3& scaling);
    f32 getWaterHeight(const MtVector3& wp);
    u32 getPlace() const;
    void setPlace(PLACEMENT p);
    f32 getFluctuationBase() const;
    void setFluctuationBase(f32 d);
    const MtAABB& getBoundingBox() const;
    const cSwing& getSwing() const;
    bool getWindEnable() const;
    u32 getMaxWindNum() const;
    f32 getOceanWaveFactor() const;
    bool estimateIntersection(const MtLineSegment& ls, MtVector3& hit_pos, MtVector3& hit_normal, f32 split_distance);
private:
    bool estimateHitWind(const MtLineSegment& ls, MtVector3& hit_pos, MtVector3& hit_normal, f32 split_distance);
    bool estimateHitDefault(const MtLineSegment& ls, MtVector3& hit_pos, MtVector3& hit_normal, f32 split_distance);
    f32 waveHeight(const WAVE_PARAM& wave_param, const MtVector3& src);
    MtVector3 falsePositionWind(const WAVE_PARAM& wave_param, f32 t_begin, f32 t_end, f32 p_begin, f32 p_end, const MtVector3& origin, const MtVector3& direction);
    MtVector3 falsePositionDefault(f32 t_begin, f32 t_end, f32 p_begin, f32 p_end, const MtVector3& origin, const MtVector3& direction);
    bool isVisible(cDraw* pdraw);
    void setupWave(cDraw* pdraw);
    void drawReflection(cDraw* pdraw);
    void drawRefraction(cDraw* pdraw);
    void drawRipple(cDraw* pdraw);
    void drawWaterDepth(cDraw* pdraw, nDraw::Texture* pdepth, const MtMatrix& vm, const MtMatrix& pm, const MtRect& vp);
    void drawCaustics(cDraw* pdraw);
    void drawModel(cDraw* pdraw);
    void drawMesh(cDraw* pdraw);
    void drawBlur(cDraw* pdraw, nDraw::Texture* ptex);
    void drawShadowRecv(cDraw* pdraw);
    void setCausticsParam(cDraw* pdraw, u32 place);
    void setFogParam(cDraw* pdraw, u32 place);
    void setSceneRefraction(cDraw* pdraw);
    void setModel(rModel* pmodel);
    u32 getMeshDivX() const;
    void setMeshDivX(u32 v);
    u32 getMeshDivY() const;
    void setMeshDivY(u32 v);
    void createMesh();
    void createRippleMap();
    void setSimpleWater();
    void setOceanWater();
    void setRiverWater();
private:
    rModel* mpModel;  // offset: 0x48
    rTexture* mpDetailMap;  // offset: 0x50
    rTexture* mpDetailMap2;  // offset: 0x58
    rTexture* mpEnvMap;  // offset: 0x60
    rTexture* mpCausticsTexture;  // offset: 0x68
    rTexture* mpRippleAnimationTexture;  // offset: 0x70
    rTexture* mpBubbleTexture;  // offset: 0x78
    rTexture* mpBubbleTexture2;  // offset: 0x80
    rTexture* mpBubbleMaskTexture;  // offset: 0x88
    nDraw::Texture* mpWavePosition;  // offset: 0x90
    nDraw::Texture* mpWaveNormal;  // offset: 0x98
    nDraw::Texture* mpReflectionMap;  // offset: 0xa0
    nDraw::Texture* mpRefractionMap;  // offset: 0xa8
    nDraw::Texture* mpRippleMap;  // offset: 0xb0
    nDraw::Texture* mpRippleHeightMap;  // offset: 0xb8
    nDraw::Texture* mpRippleTempMap;  // offset: 0xc0
    nDraw::Texture* mpShadowMap;  // offset: 0xc8
    nDraw::Texture* mpShadowDepthMap;  // offset: 0xd0
    nDraw::Texture* mpTempShadowMap;  // offset: 0xd8
    nDraw::Texture* mpTempCascadeShadowMap;  // offset: 0xe0
    nDraw::Texture* mpTempShadowCopyMap;  // offset: 0xe8
    rEffectAnim* mpTestAnimation;  // offset: 0xf0
    nDraw::Texture* mpFilterTempMap;  // offset: 0xf8
    nDraw::Texture* mpDepthStencil;  // offset: 0x100
    nDraw::Texture* mpWaterDepth;  // offset: 0x108
    MtMatrix mWmat;  // offset: 0x110
    MtVector3 mPos;  // offset: 0x150
    MtVector3 mAngle;  // offset: 0x160
    MtVector3 mScale;  // offset: 0x170
    MtAABB mBoundingBox;  // offset: 0x180
    MtVector4 mWaveDir;  // offset: 0x1a0
    MtVector4 mWaveHeight;  // offset: 0x1b0
    MtVector4 mWaveSpeed;  // offset: 0x1c0
    MtVector4 mWavePhase;  // offset: 0x1d0
    MtVector4 mWaveScale;  // offset: 0x1e0
    MtFloat2 mDetailSpeed;  // offset: 0x1f0
    MtFloat2 mDetailPhase;  // offset: 0x1f8
    f32 mDetailHeight;  // offset: 0x200
    f32 mDetailScale;  // offset: 0x204
    MtFloat2 mDetailSpeed2;  // offset: 0x208
    MtFloat2 mDetailPhase2;  // offset: 0x210
    f32 mDetailHeight2;  // offset: 0x218
    f32 mDetailScale2;  // offset: 0x21c
    MtVector3 mRippleCenter;  // offset: 0x220
    u32 mDetailCoordinate;  // offset: 0x230
    f32 mRippleHeight;  // offset: 0x234
    f32 mRippleDetailScale;  // offset: 0x238
    f32 mRippleScale;  // offset: 0x23c
    u32 mBubbleMode;  // offset: 0x240
    u32 mBubbleCoordinate;  // offset: 0x244
    f32 mBubbleStart;  // offset: 0x248
    f32 mBubbleEnd;  // offset: 0x24c
    MtFloat2 mBubbleScale;  // offset: 0x250
    MtFloat2 mBubblePhase;  // offset: 0x258
    MtVector4 mBubbleOffset;  // offset: 0x260
    MtVector4 mBubbleOffsetSpeed;  // offset: 0x270
    MtFloat2 mBubbleMaskThresholdParam;  // offset: 0x280
    f32 mBubbleMaskScale;  // offset: 0x288
    f32 mBubbleMaskOffset;  // offset: 0x28c
    MtVector3 mBubbleDir;  // offset: 0x290
    f32 mBubbleMaskThreshold;  // offset: 0x2a0
    f32 mBubbleMaskBlendFactor;  // offset: 0x2a4
    f32 mReflectionClipOffset;  // offset: 0x2a8
    f32 mRefractionClipOffset;  // offset: 0x2ac
    u32 mPlace;  // offset: 0x2b0
    bool mAutoFog;  // offset: 0x2b4
    bool mDynamicReflectionEnable;  // offset: 0x2b5
    bool mDynamicRefractionEnable;  // offset: 0x2b6
    bool mRippleEnable;  // offset: 0x2b7
    bool mBubbleEnable;  // offset: 0x2b8
    bool mShadowReceiveEnable;  // offset: 0x2b9
    bool mOceanWaveEnable;  // offset: 0x2ba
    bool mWaterMaskEnable;  // offset: 0x2bb
    f32 mOceanWaveFactor;  // offset: 0x2bc
    bool mBubbleMapEnable;  // offset: 0x2c0
    bool mVolumeBlendEnable;  // offset: 0x2c1
    u32 mResolution;  // offset: 0x2c4
    bool mBlurEnable;  // offset: 0x2c8
    f32 mBlurDispersion;  // offset: 0x2cc
    u32 mRippleMapSize;  // offset: 0x2d0
    MtColor mReflectionColor;  // offset: 0x2d4
    MtColor mWaterFogColor;  // offset: 0x2d8
    f32 mWaterFogStart;  // offset: 0x2dc
    f32 mWaterFogEnd;  // offset: 0x2e0
    MtColor mAirFogColor;  // offset: 0x2e4
    f32 mAirFogStart;  // offset: 0x2e8
    f32 mAirFogEnd;  // offset: 0x2ec
    MtColor mShadowFogColor;  // offset: 0x2f0
    f32 mFluctuationStart;  // offset: 0x2f4
    f32 mFluctuationEnd;  // offset: 0x2f8
    f32 mFluctuationBase;  // offset: 0x2fc
    f32 mAboveFresnelExp;  // offset: 0x300
    f32 mAboveFresnelBias;  // offset: 0x304
    f32 mAboveFresnelFactor;  // offset: 0x308
    f32 mBelowFresnelExp;  // offset: 0x30c
    f32 mBelowFresnelBias;  // offset: 0x310
    f32 mBelowFresnelFactor;  // offset: 0x314
    f32 mReflectionScale;  // offset: 0x318
    f32 mRefractionScale;  // offset: 0x31c
    bool mAboveCausticsEnable;  // offset: 0x320
    MtVector4 mAboveCausticsColor;  // offset: 0x330
    MtVector3 mAboveCausticsDir;  // offset: 0x340
    f32 mAboveCausticsRange;  // offset: 0x350
    f32 mAboveCausticsScale;  // offset: 0x354
    f32 mAboveCausticsIncStart;  // offset: 0x358
    f32 mAboveCausticsIncEnd;  // offset: 0x35c
    f32 mAboveCausticsDecStart;  // offset: 0x360
    f32 mAboveCausticsDecEnd;  // offset: 0x364
    bool mBelowCausticsEnable;  // offset: 0x368
    MtVector4 mBelowCausticsColor;  // offset: 0x370
    MtVector3 mBelowCausticsDir;  // offset: 0x380
    f32 mBelowCausticsRange;  // offset: 0x390
    f32 mBelowCausticsScale;  // offset: 0x394
    f32 mBelowCausticsIncStart;  // offset: 0x398
    f32 mBelowCausticsIncEnd;  // offset: 0x39c
    f32 mBelowCausticsDecStart;  // offset: 0x3a0
    f32 mBelowCausticsDecEnd;  // offset: 0x3a4
    bool mLightingEnable;  // offset: 0x3a8
    u32 mMaxLightNum;  // offset: 0x3ac
    u32 mLightGroup;  // offset: 0x3b0
    f32 mLightSpecularShininess;  // offset: 0x3b4
    u32 mFilterPriority;  // offset: 0x3b8
    u32 mRippleNum;  // offset: 0x3bc
    u32 mRippleProjectionMode;  // offset: 0x3c0
    Animation* mpRippleList;  // offset: 0x3c8
    void* mpRippleVertexBuffer;  // offset: 0x3d0
    u16* mpRippleIndexBuffer;  // offset: 0x3d8
    nDraw::VertexBuffer* mpMeshVertex;  // offset: 0x3e0
    nDraw::IndexBuffer* mpMeshIndex;  // offset: 0x3e8
    u32 mMeshDivX;  // offset: 0x3f0
    u32 mMeshDivZ;  // offset: 0x3f4
    bool mWindEnable;  // offset: 0x3f8
    cSwing mSwing;  // offset: 0x400
    u32 mMaxWindNum;  // offset: 0x418
    bool mInitialized;  // offset: 0x41c
    u32 mWaveSurfaceSwap : 1;  // offset: 0x41c
    u32 mReserved : 31;  // offset: 0x420
    nDraw::Texture* mpWaveSurface[2];  // offset: 0x428
public:
    static MyDTI DTI;
};

inline void* uWater::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* uWater::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uWater::DTI);
}

inline void* uWater::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uWater::DTI)->memAlloc(sz, align, ::uWater::DTI.::MtDTI::mID);
}

inline void uWater::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uWater::DTI)->memFree(p_addr);
}
