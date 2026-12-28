#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "cUnit.h"
#include "nDraw.h"

// Forward declarations
class MtAllocator;
class MtColor;
class MtDTI;
class MtEaseCurve;
struct MtFloat2;
class MtHermiteCurve;
class MtMatrix;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtRect;
class MtSize;
class MtSphere;
class MtUI;
class MtVector3;
class MtVector4;
class cDraw;
namespace nDraw { class BlendState; }
namespace nDraw { class DepthStencilState; }
namespace nDraw { class Scene; }
namespace nDraw { class Texture; }
class rTexture;
class uCameraGame;
class uMovieExt;
class uSkyGodRaysFilter;
class uTimeCtrlGodRaysFilter;

// Declarations
class uBloomFilter;
class uBlurFilter;
class uBokehFilter;
class uChromaticAberrationFilter;
class uColorCorrectFilter;
class uColorFogFilter;
class uCrossFadeFilter;
class uDOFFilter;
class uEdgeAntiAliasingFilter;
class uFilter;
class uFishEyeFilter;
class uGodRaysFilter;
class uHazeFilter;
class uImagePlaneFilter;
class uLightScatteringFilter;
class uMotionBlurFilter;
class uNoiseFogFilter;
class uOutlineFilter;
class uRadialBlurFilter;
class uTVNoiseFilter;
class uTangentBlurFilter;
class uToneMapControl;
class uVolumeNoiseFilter;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = __uint64_t;
using u8 = unsigned char;

class uFilter : public cUnit
{
    friend class uMovieExt;
public:
    enum PASS
    {
        PASS_SOLID = 1,
        PASS_TRANSPARENT = 3,
        PASS_DISTORTION = 4,
        PASS_FILTER = 5,
        PASS_SCREEN = 6,
    };
    enum BS_TYPE
    {
        BS_DISABLE = 0,
        BS_BLENDALPHA = 1,
        BS_BLENDADD = 2,
        BS_BLENDSUB = 3,
        BS_ADD = 4,
        BS_SUB = 5,
        BS_MAX = 6,
        BS_MIN = 7,
        BS_BLENDINVALPHA = 8,
        BS_BLENDADDINV = 9,
        BS_BLENDSUBINV = 10,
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
    uFilter();
    virtual ~uFilter();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual u64 getSystemUnitGroup() const;  // vtable slot 8
    void setPass(PASS pass);
    u32 getPass();
    void setPriority(u32 pri);
    u32 getPriority();
    static void copyRegion(cDraw* pdraw, const MtRect& dst_rect, const MtRect& src_rect, const MtSize& src_size);
    static void drawRegion(cDraw* pdraw, const MtRect& dst_rect, const MtRect& src_rect, const MtSize& src_size);
    static void setSampleCount(cDraw* pdraw, u32 nSamples);
    static void drawImage(cDraw* pdraw, const MtRect& dstRect, const MtRect& srcRect, const MtSize& srcTex, MtColor c, f32 tl, f32 tt, f32 tw, f32 th);
    static void drawImage(cDraw* pdraw, f32 off_x, f32 off_y, MtColor c, f32 tl, f32 tt, f32 tw, f32 th);
    static void setSampleOffsets_GaussBlur(u32 num, f32* poffsets, f32* pweights, u32 w, f32 delta, f32 dispersion);
    void setDrawPass(cDraw* pdraw);
    static f32 calcCullingAngleRate(f32 CullingRate, f32 CullingAngleStart, f32 CullingAngleEnd, bool CullingBothDir, bool CullingOverlap, const MtVector3& CameraDir, const MtVector3& ParticleDir);
    static f32 calcScreenAttenuate(cDraw* pDraw, f32 ScreenAttenuateRate, f32 ScreenAttenuateDist, const MtVector3& Pos);
    u32 getScreenLayer() const;
    void setScreenLayer(u32 layer);
private:
    static f32 GaussianDistribution(f32 x, f32 y, f32 rho);
protected:
    u16 mPass;  // offset: 0x48
    u32 mPriority;  // offset: 0x4c
    u32 mScreenLayer;  // offset: 0x50
public:
    static MyDTI DTI;
};

class uFishEyeFilter : public uFilter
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
    uFishEyeFilter();
    virtual ~uFishEyeFilter();
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    nDraw::Texture* mpTempTexture;  // offset: 0x58
    f32 mCurvature;  // offset: 0x60
public:
    static MyDTI DTI;
};

class uGodRaysFilter : public uFilter
{
    friend class uSkyGodRaysFilter;
    friend class uTimeCtrlGodRaysFilter;
public:
    enum MODE
    {
        MODE_POLAR = 0,
        MODE_ORTHONORMAL = 1,
        MODE_ORTHONORMAL_FAST = 2,
        MODE_TK_VERSION = 3,
    };
    enum QUALITY_LEVEL
    {
        QUALITY_HIGH = 0,
        QUALITY_NORMAL = 1,
        QUALITY_FAST = 2,
    };
public:
    class MyDTI;
    class GodRaysParam;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class GodRaysParam
    {
    public:
        void init();
        void update(const uGodRaysFilter::GodRaysParam& Param);
        void createTextures(uFilter* pOwner);
        void releaseTextures();
        bool isTexturesCreated() const;
    public:
        MtVector4 mColor;  // offset: 0x0
        MtVector3 mDirection;  // offset: 0x10
        MtVector3 mPoint;  // offset: 0x20
        u32 mMode : 4;  // offset: 0x30
        u32 mQuality : 4;  // offset: 0x30
        u32 mIterativeNum : 8;  // offset: 0x30
        u32 mUsePoint : 1;  // offset: 0x30
        u32 mUseLDR : 1;  // offset: 0x30
        u32 mCutoff : 1;  // offset: 0x30
        u32 mShadow : 1;  // offset: 0x30
        u32 mGray : 1;  // offset: 0x30
        u32 mPadding0332 : 3;  // offset: 0x30
        u32 mCullingEnable : 1;  // offset: 0x30
        u32 mCullingBothDir : 1;  // offset: 0x30
        u32 mCullingOverlap : 1;  // offset: 0x30
        u32 mScreenAttenuateFlag : 1;  // offset: 0x30
        u32 mOcclusionAlphaEnable : 1;  // offset: 0x30
        u32 mOcclusionBlurWidthEnable : 1;  // offset: 0x30
        u32 mPadding0233 : 2;  // offset: 0x30
        f32 mMaskRadius;  // offset: 0x34
        f32 mMaskWeight;  // offset: 0x38
        f32 mDecay;  // offset: 0x3c
        f32 mThreshold;  // offset: 0x40
        f32 mGamma;  // offset: 0x44
        f32 mDirectionLength;  // offset: 0x48
        nDraw::Texture* mpBlur[5];  // offset: 0x50
        nDraw::Texture* mpFinal;  // offset: 0x78
        nDraw::Texture* mpTempTexture;  // offset: 0x80
        f32 mStartZ;  // offset: 0x88
        f32 mEndZ;  // offset: 0x8c
        MtVector3 mCullingDir;  // offset: 0x90
        f32 mCullingAngleStart;  // offset: 0xa0
        f32 mCullingAngleEnd;  // offset: 0xa4
        f32 mCullingRate;  // offset: 0xa8
        f32 mShadowFactor;  // offset: 0xac
        f32 mScale;  // offset: 0xb0
        f32 mShadowThreshold;  // offset: 0xb4
        f32 mScreenAttenuateDist;  // offset: 0xb8
        f32 mScreenAttenuateRate;  // offset: 0xbc
        nDraw::Texture* mpOcclusionFactor;  // offset: 0xc0
        f32 mOcclusionSphereRadius;  // offset: 0xc8
        f32 mOcclusionBlurWidthOffset;  // offset: 0xcc
        f32 mOcclusionBlurWidthScale;  // offset: 0xd0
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
    uGodRaysFilter();
    virtual ~uGodRaysFilter();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void moveAfter();  // vtable slot 10
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    void pointEnable(bool);
    bool isPointEnable();
    bool isDirectionEnable();
    void setDirection(const MtVector3& direction);
    void setDirectionLength(const float& length);
    void setPoint(const MtVector3&);
    void setColor(const MtColor&);
    void setColor(const MtVector4& value);
    void setScale(const f32& value);
    void setGamma(const f32& value);
    const MtVector3& getDirection() const;
    const f32& getDirectionLength() const;
    const MtVector3& getPoint() const;
    const MtVector4& getColor() const;
    const f32& getScale() const;
    const f32& getGamma() const;
    static void drawGodRays(cDraw* pdraw, uFilter* pOwner, const GodRaysParam& Param, f32 Transparency);
    static void drawGodRaysPolarCoordinate(cDraw* pdraw, const GodRaysParam& Param);
    static void drawGodRaysOrthonormalCoordinate(cDraw* pdraw, const GodRaysParam& Param);
    static void drawGodRaysOrthonormalCoordinateFast(cDraw* pdraw, const GodRaysParam& Param);
    bool isPolar();
    bool isOrthonormal();
    void setMode(u32 mode);
    u32 getMode();
    void setLevel(u32 quality);
    u32 getLevel();
    bool isShadow();
    bool isNotShadow();
    void setShadow(bool b);
    bool isUsePoint();
    void setUsePoint(bool b);
    bool isUseLDR();
    void setUseLDR(bool b);
    bool isCutoff();
    void setCutoff(bool b);
    u32 getIterativeNum();
    void setIterativeNum(u32 IterativeNum);
    bool isGray();
    void setGray(bool b);
    bool isOcclusionFactorEnable();
    bool isOcclusionAlphaEnable();
    void setOcclusionAlphaEnable(bool b);
    bool isOcclusionBlurWidthEnable();
    void setOcclusionBlurWidthEnable(bool b);
    void setDecay(f32);
    void setThreshold(f32);
    void setShadowThreshold(f32);
    void setStartZ(f32);
    void setEndZ(f32);
    void setShadowFactor(f32);
    f32 getDecay() const;
    f32 getThreshold() const;
    f32 getShadowThreshold() const;
    f32 getStartZ() const;
    f32 getEndZ() const;
    f32 getShadowFactor() const;
private:
    GodRaysParam mParam;  // offset: 0x60
    bool mUpdate;  // offset: 0x140
public:
    static const u32 MAX_LEVEL = 5;
    static MyDTI DTI;
};

class uHazeFilter : public uFilter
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
    uHazeFilter();
    virtual ~uHazeFilter();
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    MtVector3 mUVWOffset;  // offset: 0x60
    MtVector4 mDirection;  // offset: 0x70
    MtVector3 mCameraPosPrev;  // offset: 0x80
    MtVector3 mCameraPos;  // offset: 0x90
    f32 mSpeed;  // offset: 0xa0
    f32 mNoiseTexScale;  // offset: 0xa4
    f32 mMoveScale;  // offset: 0xa8
    f32 mHazeScale;  // offset: 0xac
    rTexture* mpVolumeNoiseTexture;  // offset: 0xb0
    rTexture* mpHazeSrc;  // offset: 0xb8
    bool mInvSrc;  // offset: 0xc0
    bool mSrcZ;  // offset: 0xc1
    f32 mDepthStart;  // offset: 0xc4
    f32 mDepthEnd;  // offset: 0xc8
    f32 mHeightStart;  // offset: 0xcc
    f32 mHeightEnd;  // offset: 0xd0
    nDraw::Texture* mpTempTexture;  // offset: 0xd8
public:
    static MyDTI DTI;
};

class uImagePlaneFilter : public uFilter
{
public:
    enum BLEND_TYPE
    {
        BLEND_NONE = 0,
        BLEND_ALPHA = 1,
        BLEND_ADD = 2,
        BLEND_SUB = 3,
        BLEND_MODULATE = 4,
        BLEND_MIN = 5,
        BLEND_MAX = 6,
        BLEND_SCREEN = 7,
        BLEND_OVERLAY = 8,
        BLEND_SOFTLIGHT = 9,
        BLEND_HARDLIGHT = 10,
        BLEND_DODGE = 11,
        BLEND_BURN = 12,
        BLEND_DARKEN = 13,
        BLEND_LIGHTEN = 14,
        BLEND_DIFFERENCE = 15,
        BLEND_EXCLUSION = 16,
        __BLEND_TYPE__U32 = -1,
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
    uImagePlaneFilter();
    virtual ~uImagePlaneFilter();
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setColor(const MtVector4& c);
    void setTexture(rTexture* ptex);
    void setBlendType(BLEND_TYPE type);
    BLEND_TYPE getBlendType();
protected:
    MtVector4 mColor;  // offset: 0x60
    rTexture* mpTexture;  // offset: 0x70
    MtFloat2 mPos;  // offset: 0x78
    MtFloat2 mScale;  // offset: 0x80
    f32 mAngle;  // offset: 0x88
    BLEND_TYPE mBlendType;  // offset: 0x8c
public:
    static MyDTI DTI;
};

class uLightScatteringFilter : public uFilter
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
    uLightScatteringFilter();
    virtual ~uLightScatteringFilter();
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    MtVector3 mMeiScattering;  // offset: 0x60
    MtVector3 mRaylieghScattering;  // offset: 0x70
    MtVector3 mSunColor;  // offset: 0x80
    MtVector3 mSunDir;  // offset: 0x90
    f32 mMeiDirective;  // offset: 0xa0
    f32 mBlendFactor;  // offset: 0xa4
public:
    static MyDTI DTI;
};

class uMotionBlurFilter : public uFilter
{
public:
    enum SAMPLE_LEVEL
    {
        SAMPLE_4 = 0,
        SAMPLE_8 = 1,
        __SAMPLE_LEVEL__U32 = -1,
    };
    enum RESOLUTION
    {
        RESOLUTION_FULL = 0,
        RESOLUTION_THREE_QUARTER = 1,
        RESOLUTION_TWO_THIRD = 2,
        RESOLUTION_HALF = 3,
        __RESOLUTION__U32 = -1,
    };
    enum VRESOLUTION
    {
        VRESOLUTION_FULL = 0,
        VRESOLUTION_HALF = 1,
        VRESOLUTION_ONE_THIRD = 2,
        VRESOLUTION_ONE_QUARTER = 3,
        __VRESOLUTION__U32 = -1,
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
    uMotionBlurFilter();
    virtual ~uMotionBlurFilter();
    virtual void sync();  // vtable slot 11
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setDepthLimit(f32);
    f32 getDepthLimit();
    void setStretchBlur(bool);
    bool isStretchBlur();
    void setFullSceneBlurDesc(f32, f32, f32);
    void setStretchBlurDesc(f32, f32, f32);
    void setReconstructBlur(bool enable);
    bool isReconstructBlur() const;
protected:
    void drawStretchBlur(cDraw* pdraw);
    void drawReconstructBlur(cDraw* pdraw);
protected:
    nDraw::Texture* mpTempTexture;  // offset: 0x58
    nDraw::Texture* mpBlurTempTexture;  // offset: 0x60
    nDraw::Texture* mpVelocityMap;  // offset: 0x68
    nDraw::Texture* mpVelocityDepthMap;  // offset: 0x70
    nDraw::Texture* mpTileMax;  // offset: 0x78
    nDraw::Texture* mpNeighborMax;  // offset: 0x80
    f32 mDepthLimit;  // offset: 0x88
    f32 mFBLimit;  // offset: 0x8c
    f32 mFBScale;  // offset: 0x90
    f32 mFBDepthBias;  // offset: 0x94
    bool mStretchBlur;  // offset: 0x98
    bool mCameraBlur;  // offset: 0x99
    bool mMedianBlur;  // offset: 0x9a
    bool mReconstructBlur;  // offset: 0x9b
    u32 mFeedbackNum;  // offset: 0x9c
    SAMPLE_LEVEL mSampleLevel;  // offset: 0xa0
    RESOLUTION mResolution;  // offset: 0xa4
    RESOLUTION mPrevFrameResolution;  // offset: 0xa8
    VRESOLUTION mVelocityResolution;  // offset: 0xac
    VRESOLUTION mPrevFrameVelocityResolution;  // offset: 0xb0
    f32 mOBLimit;  // offset: 0xb4
    f32 mSBScale;  // offset: 0xb8
    f32 mSBDepthBias;  // offset: 0xbc
    f32 mRBScale;  // offset: 0xc0
public:
    static MyDTI DTI;
};

class uNoiseFogFilter : public uFilter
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
    uNoiseFogFilter();
    virtual ~uNoiseFogFilter();
    virtual void move();  // vtable slot 9
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    MtVector4 mColor;  // offset: 0x60
    MtVector3 mUVWOffset;  // offset: 0x70
    MtVector4 mDirection;  // offset: 0x80
    MtVector3 mCameraPosPrev;  // offset: 0x90
    MtVector3 mCameraPos;  // offset: 0xa0
    f32 mSpeed;  // offset: 0xb0
    f32 mTexScale;  // offset: 0xb4
    f32 mBias;  // offset: 0xb8
    f32 mMoveScale;  // offset: 0xbc
    f32 mDepthStart;  // offset: 0xc0
    f32 mDepthEnd;  // offset: 0xc4
    f32 mHeightStart;  // offset: 0xc8
    f32 mHeightEnd;  // offset: 0xcc
    rTexture* mpVolumeNoiseTexture;  // offset: 0xd0
public:
    static MyDTI DTI;
};

class uOutlineFilter : public uFilter
{
public:
    enum OUTLINE_TYPE
    {
        OUTLINE_NONE = 0,
        OUTLINE_GEOMETRY = 1,
        OUTLINE_STENCILID = 2,
        OUTLINE_COMPLEX_1 = 3,
        OUTLINE_COMPLEX_4 = 4,
        OUTLINE_COMPLEX_12 = 5,
        __OUTLINE_TYPE__S32 = -2147483647,
    };
    enum FILTER_TYPE
    {
        FILTER_NONE = 0,
        FILTER_THICK = 1,
        FILTER_BLUR = 2,
        FILTER_BLUR2 = 3,
        FILTER_BLOOM = 4,
        __FILTER_TYPE__S32 = -2147483647,
    };
    enum COMPOSITE_TYPE
    {
        COMPOSITE_MODULATE = 0,
        COMPOSITE_BLEND = 1,
        COMPOSITE_ADD = 2,
        __COMPOSITE_TYPE__S32 = -2147483647,
    };
public:
    class MyDTI;
    class Detector;
    struct OUTLINE_DETECTOR;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class Detector : public MtObject
    {
    public:
        enum TYPE
        {
            TYPE_NONE = 0,
            TYPE_ID = 1,
            TYPE_DEPTH = 2,
            TYPE_DEPTH_WRAP = 3,
            TYPE_GEOMETRY = 4,
            __FORCE_U32__ = -1,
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
        Detector();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        void setType(TYPE);
        TYPE getType() const;
        void setIDStart(u32);
        void setIDEnd(u32);
        void setDepthStart(f32);
        void setDepthEnd(f32);
        void setDepthBias(f32);
    public:
        TYPE mType;  // offset: 0x8
        u32 mIDStart;  // offset: 0xc
        u32 mIDEnd;  // offset: 0x10
        f32 mDepthStart;  // offset: 0x14
        f32 mDepthEnd;  // offset: 0x18
        f32 mDepthBias;  // offset: 0x1c
        static MyDTI DTI;
    };
public:
    struct OUTLINE_DETECTOR
    {
    public:
        f32 idstart;  // offset: 0x0
        f32 idend;  // offset: 0x4
        f32 zstart;  // offset: 0x8
        f32 zinvrange;  // offset: 0xc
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
    uOutlineFilter();
    virtual ~uOutlineFilter();
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    COMPOSITE_TYPE getCompositeType() const;
    void setCompositeType(COMPOSITE_TYPE);
    FILTER_TYPE getFilterType() const;
    void setFilterType(FILTER_TYPE);
    u32 getFilterLevel() const;
    void setFilterLevel(u32);
    OUTLINE_TYPE getOutlineType() const;
    void setOutlineType(OUTLINE_TYPE v);
    void setColor(const MtVector4&, u32);
    MtVector4 getColor(u32) const;
    void setMultiColor(bool);
    bool isMultiColor() const;
    Detector* getDetector(u32);
protected:
    bool isNoComplex();
    void drawComplex(cDraw* pdraw);
    void drawGeometry(cDraw* pdraw);
    void drawImageBase(cDraw* pdraw);
    bool isSingleColor();
protected:
    OUTLINE_TYPE mOutlineType;  // offset: 0x54
    FILTER_TYPE mFilterType;  // offset: 0x58
    Detector mDetector[4];  // offset: 0x60
    COMPOSITE_TYPE mCompositeType;  // offset: 0xe0
    u32 mFilterLevel;  // offset: 0xe4
    bool mMultiColor;  // offset: 0xe8
    MtVector4 mColor[4];  // offset: 0xf0
    bool mFadeEnable;  // offset: 0x130
    f32 mFadeStart;  // offset: 0x134
    f32 mFadeEnd;  // offset: 0x138
    f32 mFadeLimite;  // offset: 0x13c
    f32 mGeometryThick;  // offset: 0x140
    bool mGeometryIDTest;  // offset: 0x144
    f32 mOutlineDarkness;  // offset: 0x148
    nDraw::Texture* mpTempTexture;  // offset: 0x150
    nDraw::Texture* mpTempTexture2;  // offset: 0x158
    nDraw::Texture* mpMiniTexture;  // offset: 0x160
    nDraw::Texture* mpMiniTexture2;  // offset: 0x168
    rTexture* mpMaskTexture[4];  // offset: 0x170
public:
    static MyDTI DTI;
};

class uRadialBlurFilter : public uFilter
{
public:
    enum MODE
    {
        MODE_2D = 0,
        MODE_3D = 1,
        MODE_3DZ = 2,
        MODE_2D_NORMAL = 3,
        MODE_3D_NORMAL = 4,
        MODE_3DZ_NORMAL = 5,
    };
public:
    class MyDTI;
    class RadialBlurParam;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class RadialBlurParam
    {
    public:
        void init();
        void update(const uRadialBlurFilter::RadialBlurParam& Param);
        void createTextures(uFilter* pOwner);
        void releaseTextures();
        bool isTexturesCreated() const;
    public:
        MtVector4 mCenter;  // offset: 0x0
        MtVector3 mPos;  // offset: 0x10
        MtVector4 mColor;  // offset: 0x20
        MtVector4 mMaskRectUV;  // offset: 0x30
        u32 mMode : 8;  // offset: 0x40
        u32 mSamples : 8;  // offset: 0x40
        u32 mBlendStateType : 8;  // offset: 0x40
        u32 mMaskRectEnable : 8;  // offset: 0x40
        f32 mBlurStart;  // offset: 0x44
        f32 mBlurWidth;  // offset: 0x48
        f32 mBrightThreshold;  // offset: 0x4c
        f32 mStartZ;  // offset: 0x50
        f32 mEndZ;  // offset: 0x54
        f32 mStartH;  // offset: 0x58
        f32 mEndH;  // offset: 0x5c
        f32 mStartW;  // offset: 0x60
        f32 mEndW;  // offset: 0x64
        f32 mMaskScale;  // offset: 0x68
        rTexture* mpMaskTexture;  // offset: 0x70
        MtVector3 mCullingDir;  // offset: 0x80
        f32 mCullingAngleStart;  // offset: 0x90
        f32 mCullingAngleEnd;  // offset: 0x94
        f32 mCullingRate;  // offset: 0x98
        u32 mCullingEnable : 8;  // offset: 0x9c
        u32 mCullingBothDir : 8;  // offset: 0x9c
        u32 mCullingOverlap : 8;  // offset: 0x9c
        u32 mScreenAttenuateFlag : 1;  // offset: 0x9c
        u32 mOcclusionBlurWidthEnable : 1;  // offset: 0x9c
        u32 mOcclusionAlphaEnable : 1;  // offset: 0x9c
        u32 padding058f : 5;  // offset: 0x9c
        f32 mScreenAttenuateDist;  // offset: 0xa0
        f32 mScreenAttenuateRate;  // offset: 0xa4
        nDraw::Texture* mpOcclusionFactor;  // offset: 0xa8
        f32 mOcclusionSphereRadius;  // offset: 0xb0
        f32 mOcclusionBlurWidthOffset;  // offset: 0xb4
        f32 mOcclusionBlurWidthScale;  // offset: 0xb8
        nDraw::Texture* mpLinearRTexture;  // offset: 0xc0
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
    uRadialBlurFilter();
    virtual ~uRadialBlurFilter();
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setMode(u32 m);
    u32 getMode();
    void setBlurStart(f32);
    void setBlurWidth(f32);
    u32 getSamples();
    void setSamples(u32 n);
    void setCenter(const MtVector4&);
    const MtVector4 getCenter();
    void setWPos(const MtVector3&);
    const MtVector3 getWPos();
    void setColor(const MtVector4&);
    void setBrightThreshold(f32);
    const MtVector4 getColor() const;
    f32 getBrightThreshold() const;
    void setBlendStateType(u32 t);
    u32 getBlendStateType();
    rTexture* getMaskTexture();
    void setMaskTexture(rTexture* ptex);
    const MtFloat2 getMaskLT();
    void setMaskLT(const MtFloat2& v);
    const MtFloat2 getMaskRB();
    void setMaskRB(const MtFloat2& v);
    bool isOcclusionFactorEnable();
    bool isOcclusionBlurWidthEnable();
    void setOcclusionBlurWidthEnable(bool b);
    bool isOcclusionAlphaEnable();
    void setOcclusionAlphaEnable(bool b);
    static void drawRadialBlur(cDraw* pdraw, uFilter* pOwner, const RadialBlurParam& Param, f32 Transparency);
protected:
    RadialBlurParam mParam;  // offset: 0x60
public:
    static MyDTI DTI;
};

class uTVNoiseFilter : public uFilter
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
    uTVNoiseFilter();
    virtual ~uTVNoiseFilter();
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    MtVector3 mNoisyUVOffset;  // offset: 0x60
    bool mRandomUVOffset;  // offset: 0x70
    f32 mNoisePower;  // offset: 0x74
    f32 mNoisePowerCroma;  // offset: 0x78
    f32 mScaleY;  // offset: 0x7c
    f32 mScaleCrCb;  // offset: 0x80
    u32 mScanlineSize;  // offset: 0x84
    f32 mScanlineAlpha;  // offset: 0x88
    rTexture* mpTVNoiseTexture;  // offset: 0x90
    rTexture* mpTVMaskTexture;  // offset: 0x98
    bool mEnableBlankScan;  // offset: 0xa0
    f32 mBlankOfs_y;  // offset: 0xa4
    f32 mBlankSpeed;  // offset: 0xa8
    u8 mBlankAlpha;  // offset: 0xac
    f32 mBlankSize;  // offset: 0xb0
    f32 mShockNoiseFreq;  // offset: 0xb4
    f32 mHSyncNoiseAmplitude;  // offset: 0xb8
    f32 mVSyncNoiseAmplitude;  // offset: 0xbc
    f32 mShockDetailReduction;  // offset: 0xc0
    f32 mHSyncBlankWidth;  // offset: 0xc4
    f32 mVSyncBlankWidth;  // offset: 0xc8
    MtVector4 mVSyncBlankColor;  // offset: 0xd0
    u32 mShockNoiseTime;  // offset: 0xe0
    f32 mHSyncNoiseValue;  // offset: 0xe4
    f32 mVSyncNoiseValue;  // offset: 0xe8
    f32 mHSyncLag;  // offset: 0xec
    f32 mVSyncLag;  // offset: 0xf0
    f32 mDetailReduction;  // offset: 0xf4
    f32 mHSyncNoiseOffset;  // offset: 0xf8
    nDraw::Texture* mpTempTexture;  // offset: 0x100
public:
    static MyDTI DTI;
};

class uTangentBlurFilter : public uFilter
{
public:
    enum BLUR_TYPE
    {
        BLUR_4POINT = 0,
        BLUR_8POINT = 1,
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
    uTangentBlurFilter();
    virtual ~uTangentBlurFilter();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    void setVelocityScale(f32);
    f32 getVelocityScale();
    void setBlurType(BLUR_TYPE);
    u32 getBlurType();
private:
    u32 mBlurType;  // offset: 0x54
    f32 mVelocityScale;  // offset: 0x58
    nDraw::Texture* mpTexture;  // offset: 0x60
public:
    static MyDTI DTI;
};

class uToneMapControl : public uFilter
{
public:
    enum TONEMAP_TYPE
    {
        TONEMAP_NONE = 0,
        TONEMAP_LINEAR = 1,
        TONEMAP_EXPOSURE = 2,
        TONEMAP_EXPOSUREEX = 3,
        TONEMAP_REINHARD = 4,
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
    uToneMapControl();
    virtual ~uToneMapControl();
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void setState(cDraw* pdraw);  // vtable slot 24
    virtual void getDrawUnitState(u32& type, u32& priority) const;  // vtable slot 18
protected:
    void drawAvgLuminance(cDraw* pdraw);
protected:
    nDraw::Texture* mpLogScene;  // offset: 0x58
    nDraw::Texture* mpLogScene64;  // offset: 0x60
    nDraw::Texture* mpLogScene16;  // offset: 0x68
    nDraw::Texture* mpLogScene4;  // offset: 0x70
    nDraw::Texture* mpLogScene4C;  // offset: 0x78
    u32 mToneMapType;  // offset: 0x80
    f32 mAvgLuminance[10];  // offset: 0x84
    f32 mCurLuminance[10];  // offset: 0xac
    f32 mToneMapFactor[10];  // offset: 0xd4
    f32 mMidGray;  // offset: 0xfc
    f32 mMinLuminance;  // offset: 0x100
    f32 mMaxLuminance;  // offset: 0x104
    f32 mBtSensitivity;  // offset: 0x108
    f32 mDkSensitivity;  // offset: 0x10c
    f32 mDelayTime;  // offset: 0x110
    MtHermiteCurve mAdjustCurve;  // offset: 0x114
    f32 mCenterRegion;  // offset: 0x154
    f32 mCenterWeight;  // offset: 0x158
    f32 mCompressRange;  // offset: 0x15c
    nDraw::Texture* mpAvgLuminance[4];  // offset: 0x160
public:
    static MyDTI DTI;
protected:
    static const u32 MAX_LOGSCENE = 4;
};

class uVolumeNoiseFilter : public uFilter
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
    uVolumeNoiseFilter();
    virtual ~uVolumeNoiseFilter();
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    MtVector4 mColor;  // offset: 0x60
    MtVector3 mUVWOffset;  // offset: 0x70
    MtVector4 mDirection;  // offset: 0x80
    MtVector3 mCameraPosPrev;  // offset: 0x90
    MtVector3 mCameraPos;  // offset: 0xa0
    f32 mSpeed;  // offset: 0xb0
    f32 mTexScale;  // offset: 0xb4
    f32 mBias;  // offset: 0xb8
    f32 mMoveScale;  // offset: 0xbc
    MtEaseCurve mEaseCurve;  // offset: 0xc0
    f32 mDepthCenter;  // offset: 0xc8
    bool mHeight;  // offset: 0xcc
    f32 mHeightStart;  // offset: 0xd0
    f32 mHeightEnd;  // offset: 0xd4
    u32 mBlendStateType;  // offset: 0xd8
    rTexture* mpVolumeNoiseTexture;  // offset: 0xe0
public:
    static MyDTI DTI;
};

class uBloomFilter : public uFilter
{
public:
    class MyDTI;
    class BloomParam;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class BloomParam
    {
    public:
        void init();
        void update(const uBloomFilter::BloomParam& Param);
        void createTextures(uFilter* pOwner);
        void releaseTextures();
        bool isTexturesCreated() const;
        f32 getAttenuationStartZ() const;
        void setAttenuationStartZ(f32 StartZ);
        f32 getAttenuationEndZ() const;
        void setAttenuationEndZ(f32 EndZ);
        void setAttenuation(f32 StartZ, f32 EndZ);
    public:
        nDraw::Texture* mpRTGlareTemp[4];  // offset: 0x0
        nDraw::Texture* mpRTBloom[4];  // offset: 0x20
        MtVector3 mBloomColor;  // offset: 0x40
        f32 mBloomDispersion;  // offset: 0x50
        f32 mBloomThreshold;  // offset: 0x54
        f32 mStartZ;  // offset: 0x58
        f32 mEndZ;  // offset: 0x5c
        MtVector3 mPos;  // offset: 0x60
        MtVector3 mCullingDir;  // offset: 0x70
        f32 mCullingAngleStart;  // offset: 0x80
        f32 mCullingAngleEnd;  // offset: 0x84
        f32 mCullingRate;  // offset: 0x88
        f32 mScreenAttenuateDist;  // offset: 0x8c
        f32 mScreenAttenuateRate;  // offset: 0x90
        s32 mStencilID;  // offset: 0x94
        bool mAttenuationEnable;  // offset: 0x98
        bool mCullingEnable;  // offset: 0x99
        bool mCullingBothDir;  // offset: 0x9a
        bool mCullingOverlap;  // offset: 0x9b
        bool mScreenAttenuateFlag;  // offset: 0x9c
        bool mConeFilter;  // offset: 0x9d
        bool mLegacy;  // offset: 0x9e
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
    uBloomFilter();
    virtual ~uBloomFilter();
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void move();  // vtable slot 9
    static void drawBloom(cDraw* pdraw, uFilter* pOwner, const BloomParam& Param, f32 Transparency);
    MtVector3 getColor() const;
    void setColor(const MtVector3&);
    void setThrethold(f32);
    f32 getThrethold() const;
    f32 getAttenuationStartZ() const;
    void setAttenuationStartZ(f32);
    f32 getAttenuationEndZ() const;
    void setAttenuationEndZ(f32);
    void setAttenuation(f32, f32);
    bool getCTREmulation() const;
    void setCTREmulation(bool);
protected:
    static void drawBloomPass(cDraw* pdraw, uFilter* pOwner, const BloomParam& Param);
private:
    BloomParam mParam;  // offset: 0x60
public:
    static MyDTI DTI;
    static const u32 MAX_MTGLEVEL = 4;
private:
    static bool mCTREmulation;
};

class uBlurFilter : public uFilter
{
public:
    enum BLUR_TYPE
    {
        BLUR_GAUSSIAN = 1,
        BLUR_MASKGAUSSIAN = 2,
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
    uBlurFilter();
    virtual ~uBlurFilter();
    virtual void move();  // vtable slot 9
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void draw(cDraw* pdraw);  // vtable slot 12
protected:
    void setupMaskParam(cDraw* pdraw);
protected:
    u32 mType;  // offset: 0x54
    MtVector4 mColor;  // offset: 0x60
    u32 mBlurCount;  // offset: 0x70
    f32 mBlurParam;  // offset: 0x74
    nDraw::Texture* mpTempTexture[2];  // offset: 0x78
    u32 mBlendStateType;  // offset: 0x88
    nDraw::Texture* mpMaskTexture;  // offset: 0x90
    f32 mNearDistance;  // offset: 0x98
    f32 mAttenuation;  // offset: 0x9c
    MtSphere mSpheres[4];  // offset: 0xa0
    s32 mStencilID;  // offset: 0xe0
    bool mUseAlphaMask;  // offset: 0xe4
public:
    static MyDTI DTI;
protected:
    static const u32 MAX_SPHERE = 4;
};

class uChromaticAberrationFilter : public uFilter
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
    uChromaticAberrationFilter();
    virtual ~uChromaticAberrationFilter();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pdraw);  // vtable slot 12
private:
    f32 mDistortion;  // offset: 0x54
    f32 mSoftness;  // offset: 0x58
    f32 mScaler;  // offset: 0x5c
    f32 mFocusBegin;  // offset: 0x60
    f32 mFocusEnd;  // offset: 0x64
    bool mUseMask;  // offset: 0x68
    rTexture* mpDistortionTexture;  // offset: 0x70
    bool mToneCurve;  // offset: 0x78
    u32 mSampleCount;  // offset: 0x7c
    MtHermiteCurve mToneCurveR;  // offset: 0x80
    MtHermiteCurve mToneCurveG;  // offset: 0xc0
    MtHermiteCurve mToneCurveB;  // offset: 0x100
    nDraw::Texture* mpToneMap;  // offset: 0x140
    nDraw::Texture* mpTexture;  // offset: 0x148
    nDraw::Texture* mpTempTexture[4];  // offset: 0x150
public:
    static MyDTI DTI;
};

class uColorCorrectFilter : public uFilter
{
public:
    class MyDTI;
    class Corrector;
    struct Params;
    class ColorCorrectParam;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct Params
    {
    public:
        void init();
        MtMatrix getMatrix() const;
        bool isEnable() const;
        void setEnable(bool);
        u32 getType() const;
        void setType(u32 type);
        MtVector3 getFactor() const;
        void setFactor(const MtVector3& v);
        MtVector3 getFactor2() const;
        void setFactor2(const MtVector3&);
    public:
        bool mEnable;  // offset: 0x0
        u32 mType;  // offset: 0x4
        MtVector3 mFactor;  // offset: 0x10
        MtVector3 mFactor2;  // offset: 0x20
    };
public:
    class ColorCorrectParam
    {
    public:
        void init();
        void update(const uColorCorrectFilter::ColorCorrectParam& Param);
        void createTextures();
        void releaseTextures();
        bool isTexturesCreated() const;
        uColorCorrectFilter::Params* getCorrectorParams(u32 index);
        MtVector3 getPosition() const;
        void setPosition(const MtVector3& Pos);
        MtVector3 getGamma() const;
        void setGamma(const MtVector3& Gamma);
        f32 getAttenuationStartZ() const;
        void setAttenuationStartZ(f32 StartZ);
        f32 getAttenuationEndZ() const;
        void setAttenuationEndZ(f32 EndZ);
        void setAttenuation(f32 StartZ, f32 EndZ);
        void updateMatrix();
        rTexture* getVolumeColorCorrect();
        void setVolumeColorCorrect(rTexture* ptex);
    public:
        uColorCorrectFilter::Params mParams[16];  // offset: 0x0
        MtVector3 mPos;  // offset: 0x300
        MtMatrix mMatrix;  // offset: 0x310
        MtHermiteCurve mToneCurveR;  // offset: 0x350
        MtHermiteCurve mToneCurveG;  // offset: 0x390
        MtHermiteCurve mToneCurveB;  // offset: 0x3d0
        MtVector3 mGamma;  // offset: 0x410
        nDraw::Texture* mpToneMap;  // offset: 0x420
        f32 mStartZ;  // offset: 0x428
        f32 mEndZ;  // offset: 0x42c
        u32 mAttenuationEnable;  // offset: 0x430
        MtVector3 mCullingDir;  // offset: 0x440
        f32 mCullingAngleStart;  // offset: 0x450
        f32 mCullingAngleEnd;  // offset: 0x454
        f32 mCullingRate;  // offset: 0x458
        bool mCullingEnable;  // offset: 0x45c
        bool mCullingBothDir;  // offset: 0x45d
        bool mCullingOverlap;  // offset: 0x45e
        bool mScreenAttenuateFlag;  // offset: 0x45f
        f32 mScreenAttenuateDist;  // offset: 0x460
        f32 mScreenAttenuateRate;  // offset: 0x464
        u32 mVolumeInterpolateQuality;  // offset: 0x468
        rTexture* mpVolumeColorCorrect;  // offset: 0x470
    };
public:
    class Corrector : public MtObject
    {
        friend class uColorCorrectFilter;
    public:
        enum TYPE
        {
            TYPE_UNUSED = 0,
            TYPE_HUE = 1,
            TYPE_CONTRAST = 2,
            TYPE_CONTRAST2 = 3,
            TYPE_CHROMA = 4,
            TYPE_CHROMA2 = 5,
            TYPE_BRIGHTNESS = 6,
            TYPE_BRIGHTNESS2 = 7,
            TYPE_SCALE = 8,
            TYPE_SCALE2 = 9,
            TYPE_INPUTLEVEL = 10,
            TYPE_INPUTLEVEL2 = 11,
            TYPE_OUTPUTLEVEL = 12,
            TYPE_OUTPUTLEVEL2 = 13,
            TYPE_SEPIA = 14,
            TYPE_SEPIA2 = 15,
            TYPE_NEGA = 16,
            TYPE_NEGA2 = 17,
            TYPE_GRAYSCALE = 18,
            TYPE_RREPLACE = 19,
            TYPE_GREPLACE = 20,
            TYPE_BREPLACE = 21,
            TYPE_ADD = 22,
            TYPE_SUB = 23,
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
        Corrector();
        virtual ~Corrector() {}
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        MtMatrix getMatrix() const;
        bool isEnable() const;
        void setEnable(bool);
        u32 getType() const;
        void setType(u32);
        MtVector3 getFactor() const;
        void setFactor(const MtVector3&);
        MtVector3 getFactor2() const;
        void setFactor2(const MtVector3&);
    protected:
        uColorCorrectFilter::Params mParams;  // offset: 0x10
    public:
        static MyDTI DTI;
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
    uColorCorrectFilter();
    virtual ~uColorCorrectFilter();
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    Corrector* getCorrector(u32);
    MtVector3 getGamma() const;
    void setGamma(const MtVector3&);
    f32 getAttenuationStartZ() const;
    void setAttenuationStartZ(f32 StartZ);
    f32 getAttenuationEndZ() const;
    void setAttenuationEndZ(f32 EndZ);
    void setAttenuation(f32, f32);
    static void drawColorCorrect(cDraw* pdraw, uFilter* pOwner, const ColorCorrectParam& Param, f32 Transparency);
protected:
    void setToneCurve(const MtHermiteCurve& curve);
    MtHermiteCurve getToneCurve();
protected:
    Corrector mCorrector[16];  // offset: 0x60
    ColorCorrectParam mParam;  // offset: 0x460
public:
    static MyDTI DTI;
    static const u32 MAX_CORRECTOR = 16;
};

class uColorFogFilter : public uFilter
{
public:
    enum FOG_TYPE
    {
        FOG_LINEAR = 0,
        FOG_EASE = 1,
        FOG_EXP = 2,
        FOG_EXP2 = 3,
        FOG_LINEAR_H = 4,
        FOG_EASE_H = 5,
        FOG_EXP_H = 6,
        FOG_EXP2_H = 7,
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
    uColorFogFilter();
    virtual ~uColorFogFilter();
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    u32 mType;  // offset: 0x54
    MtVector4 mColor;  // offset: 0x60
    MtEaseCurve mEaseCurve;  // offset: 0x70
    f32 mDensity;  // offset: 0x78
    f32 mDepthStart;  // offset: 0x7c
    f32 mDepthEnd;  // offset: 0x80
    f32 mHeightStart;  // offset: 0x84
    f32 mHeightEnd;  // offset: 0x88
    u32 mBlendStateType;  // offset: 0x8c
public:
    static MyDTI DTI;
};

class uCrossFadeFilter : public uFilter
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
    uCrossFadeFilter();
    virtual ~uCrossFadeFilter();
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void capture();
protected:
    f32 mBlend;  // offset: 0x54
    bool mCached;  // offset: 0x58
public:
    static MyDTI DTI;
};

class uDOFFilter : public uFilter
{
    friend class uCameraGame;
public:
    enum DOF_TYPE
    {
        DOF_DETAIL = 0,
        DOF_SIMPLE = 1,
        DOF_SIMPLE2 = 2,
    };
    enum BLUR_TYPE
    {
        BLUR_POINTSAMPLE = 0,
        BLUR_LINEARSAMPLE = 1,
        BLUR_OLD = 2,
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
    uDOFFilter();
    virtual ~uDOFFilter();
    virtual void move();  // vtable slot 9
    virtual void sync();  // vtable slot 11
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setGSDOF(bool enable);
    bool isGSDOF() const;
    u32 getBlurCount();
    void setBlurCount(u32 n);
    f32 getNear();
    void setNear(f32 f);
    f32 getFar();
    void setFar(f32 f);
    f32 getFocal();
    void setFocal(f32 f);
    f32 getBlurSize();
    void setBlurSize(f32);
    f32 getAperture();
    void setAperture(f32);
    f32 getFocalLength();
    void setFocalLength(f32);
    f32 getFarBlurLimit();
    void setFarBlurLimit(f32 f);
    f32 getNearBlurLimit();
    void setNearBlurLimit(f32 f);
    const MtVector3& getGradateColor() const;
    void setGradateColor(const MtVector3&);
    f32 getLowCoCScale() const;
    void setLowCoCScale(f32);
    bool getSimple_Convert();
    void setSimple_Convert(bool);
protected:
    void drawNormalDOF(cDraw* pdraw);
    void drawGSDOF(cDraw* pdraw);
protected:
    u32 mBlurCount;  // offset: 0x54
    u32 mType;  // offset: 0x58
    u32 mBlurType;  // offset: 0x5c
    bool mSimple;  // offset: 0x60
    bool mbGSDOF;  // offset: 0x61
    MtVector3 mGradateColor;  // offset: 0x70
    f32 mBlurSize;  // offset: 0x80
    nDraw::Texture* mpTempTexture[2];  // offset: 0x88
    f32 mAperture;  // offset: 0x98
    f32 mFocalLength;  // offset: 0x9c
    f32 mLowCoCScale;  // offset: 0xa0
    f32 mCoCScale;  // offset: 0xa4
    f32 mCoCBias;  // offset: 0xa8
    f32 mFarBlurLimit;  // offset: 0xac
    f32 mNearBlurLimit;  // offset: 0xb0
    f32 mNear;  // offset: 0xb4
    f32 mFar;  // offset: 0xb8
    f32 mFocal;  // offset: 0xbc
    nDraw::Texture* mpTempAccTexture;  // offset: 0xc0
    nDraw::BlendState* mpGSDOFBlendState;  // offset: 0xc8
    nDraw::DepthStencilState* mpGSDOFDepthState;  // offset: 0xd0
    rTexture* mpDiaphragm;  // offset: 0xd8
public:
    static MyDTI DTI;
};

class uEdgeAntiAliasingFilter : public uFilter
{
public:
    enum DETECTION_TYPE
    {
        DETECTION_DEPTH = 0,
        DETECTION_DEPTH_FAST = 1,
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
    uEdgeAntiAliasingFilter();
    virtual ~uEdgeAntiAliasingFilter();
    virtual void sync();  // vtable slot 11
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setEdgeDetectionType(DETECTION_TYPE);
    DETECTION_TYPE getEdgeDetectionType() const;
    void setDepthFactor(f32);
    f32 getDepthFactor() const;
private:
    void resolve(cDraw* pdraw, nDraw::Scene* scene, MtRect& rgn, nDraw::PASS_TYPE dpass, bool enableTransparent);
private:
    u32 mEdgeDetectionType;  // offset: 0x54
    u32 mAntiAliasingType;  // offset: 0x58
    f32 mDepthFactor;  // offset: 0x5c
    f32 mDepthMinimum;  // offset: 0x60
    f32 mSamplingFactor;  // offset: 0x64
    nDraw::Texture* mpTempTexture;  // offset: 0x68
    bool mEnableTransparent;  // offset: 0x70
    bool mCheckEdgeWeight;  // offset: 0x71
public:
    static MyDTI DTI;
};

class uBokehFilter : public uDOFFilter
{
public:
    enum PATTERN_TEMPLATE
    {
        PT_CIRCLE = 0,
        PT_SQUARE = 1,
        PT_HEXAGON = 2,
        PT_MAX = 3,
        PT_CUSTOM = -1,
    };
public:
    class MyDTI;
    struct PatternTemplate;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct PatternTemplate
    {
    public:
        u32 count;  // offset: 0x0
        MtFloat2 pattern[25];  // offset: 0x4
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
    uBokehFilter();
    virtual ~uBokehFilter();
    virtual void sync();  // vtable slot 11
    virtual void moveAfter();  // vtable slot 10
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    bool getUseFarReductionEnable(bool);
    bool getCorrectReductionNoiseEnable(bool);
    bool getCorrectColorBleedingEnable(bool);
    bool getNearEnable(bool);
    bool getFarEnable(bool);
    bool getFastEnable(bool);
    bool getFP16Enable(bool);
    bool getDitheringEnable(bool);
    void setUseFarReductionEnable(bool);
    void setCorrectReductionNoiseEnable(bool);
    void setCorrectColorBleedingEnable(bool);
    void setNearEnable(bool);
    void setFarEnable(bool);
    void setFastEnable(bool);
    void setFP16Enable(bool);
    void setDitheringEnable(bool);
    f32 getScaleNear();
    f32 getScaleFar();
    f32 getMipScaleNear();
    f32 getMipScaleFar();
    void setScaleNear(f32);
    void setScaleFar(f32);
    void setMipScaleNear(f32);
    void setMipScaleFar(f32);
    void setPreset(u32);
    void setMipScale(f32);
    void setMipBias(f32);
    void setAlphaScale(f32);
    void setScale(f32);
    u32 getPreset() const;
    f32 getMipScale() const;
    f32 getMipBias() const;
    f32 getAlphaScale() const;
    f32 getScale() const;
private:
    void setComposite(cDraw* pdraw, f32 mipscale, MtFloat2* tappattern);
private:
    u32 mPattern;  // offset: 0xe0
    u32 mTapCount;  // offset: 0xe4
    MtFloat2 mTapPattern[25];  // offset: 0xe8
    nDraw::Texture* mpSmallZ;  // offset: 0x1b0
    nDraw::Texture* mpInflateZ;  // offset: 0x1b8
    nDraw::Texture* mpNearTexture;  // offset: 0x1c0
    nDraw::Texture* mpFarTexture;  // offset: 0x1c8
    f32 mScale;  // offset: 0x1d0
    f32 mScaleNear;  // offset: 0x1d4
    f32 mScaleFar;  // offset: 0x1d8
    f32 mAlphaScale;  // offset: 0x1dc
    f32 mMipScale;  // offset: 0x1e0
    f32 mMipScaleNear;  // offset: 0x1e4
    f32 mMipScaleFar;  // offset: 0x1e8
    f32 mMipBias;  // offset: 0x1ec
    f32 mRangeCompression;  // offset: 0x1f0
    bool mUseFarReduction;  // offset: 0x1f4
    bool mCorrectReductionNoise;  // offset: 0x1f5
    bool mCorrectColorBleeding;  // offset: 0x1f6
    bool mDisableNear;  // offset: 0x1f7
    bool mDisableFar;  // offset: 0x1f8
    bool mFast;  // offset: 0x1f9
    bool mFP16;  // offset: 0x1fa
    bool mDithering;  // offset: 0x1fb
    u32 mPreset;  // offset: 0x1fc
public:
    static MyDTI DTI;
private:
    static const u32 MAX_TAP = 25;
    static PatternTemplate mPatternTemplates[3];
};

inline void* uBloomFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uBlurFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uBokehFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uChromaticAberrationFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uColorCorrectFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline f32 uColorCorrectFilter::getAttenuationStartZ() const {
    return this->mParam.mStartZ;
}

inline f32 uColorCorrectFilter::getAttenuationEndZ() const {
    return this->mParam.mEndZ;
}

inline void* uColorCorrectFilter::Corrector::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uColorFogFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uCrossFadeFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uDOFFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline bool uDOFFilter::isGSDOF() const {
    return this->mbGSDOF;
}

inline u32 uDOFFilter::getBlurCount() {
    return this->mBlurCount;
}

inline void* uEdgeAntiAliasingFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uFishEyeFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGodRaysFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void uGodRaysFilter::setMode(u32 mode) {
    if (this->mParam.mMode != mode) {
        this->mUpdate = true;
    }
    this->mParam.mMode = mode;
}

inline u32 uGodRaysFilter::getMode() {
    return this->mParam.mMode;
}

inline void uGodRaysFilter::setLevel(u32 quality) {
    if (this->mParam.mQuality != quality) {
        this->mUpdate = true;
    }
    this->mParam.mQuality = quality;
}

inline u32 uGodRaysFilter::getLevel() {
    return this->mParam.mQuality;
}

inline void uGodRaysFilter::setUsePoint(bool b) {
    this->mParam.mUsePoint = b;
}

inline void uGodRaysFilter::setUseLDR(bool b) {
    this->mParam.mUseLDR = b;
}

inline void uGodRaysFilter::setCutoff(bool b) {
    this->mParam.mCutoff = b;
}

inline u32 uGodRaysFilter::getIterativeNum() {
    return this->mParam.mIterativeNum;
}

inline void uGodRaysFilter::setIterativeNum(u32 IterativeNum) {
    this->mParam.mIterativeNum = IterativeNum;
}

inline void uGodRaysFilter::setGray(bool b) {
    this->mParam.mGray = b;
}

inline void* uHazeFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uImagePlaneFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uLightScatteringFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uMotionBlurFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline bool uMotionBlurFilter::isReconstructBlur() const {
    return this->mReconstructBlur;
}

inline void* uNoiseFogFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uOutlineFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uOutlineFilter::OUTLINE_TYPE uOutlineFilter::getOutlineType() const {
    return this->mOutlineType;
}

inline void* uOutlineFilter::Detector::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uOutlineFilter::Detector::Detector() {
    this->mType = static_cast<uOutlineFilter::Detector::TYPE>(0);
    this->mDepthStart = 0.0f;
    this->mDepthEnd = 300.0f;
    this->mDepthBias = 0.01f;
    this->mIDStart = 0;
    this->mIDEnd = 255;
}

inline void* uRadialBlurFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void uRadialBlurFilter::setMode(u32 m) {
    this->mParam.mMode = m;
}

inline u32 uRadialBlurFilter::getMode() {
    return this->mParam.mMode;
}

inline u32 uRadialBlurFilter::getSamples() {
    return this->mParam.mSamples;
}

inline void uRadialBlurFilter::setSamples(u32 n) {
    this->mParam.mSamples = n;
}

inline void uRadialBlurFilter::setBlendStateType(u32 t) {
    this->mParam.mBlendStateType = t;
}

inline u32 uRadialBlurFilter::getBlendStateType() {
    return this->mParam.mBlendStateType;
}

inline rTexture* uRadialBlurFilter::getMaskTexture() {
    return this->mParam.mpMaskTexture;
}

inline void uRadialBlurFilter::setMaskLT(const MtFloat2& v) {
    this->mParam.mMaskRectUV.x = v.x;
    this->mParam.mMaskRectUV.y = v.y;
}

inline void uRadialBlurFilter::setMaskRB(const MtFloat2& v) {
    this->mParam.mMaskRectUV.z = v.x;
    this->mParam.mMaskRectUV.w = v.y;
}

inline void uRadialBlurFilter::setOcclusionBlurWidthEnable(bool b) {
    this->mParam.mOcclusionBlurWidthEnable = b;
}

inline void uRadialBlurFilter::setOcclusionAlphaEnable(bool b) {
    this->mParam.mOcclusionAlphaEnable = b;
}

inline void* uTVNoiseFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uTangentBlurFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uToneMapControl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uVolumeNoiseFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* uBloomFilter::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uBloomFilter::DTI);
}

inline uColorCorrectFilter::Params* uColorCorrectFilter::ColorCorrectParam::getCorrectorParams(u32 index) {
    return &mParams[index];
}

inline void uColorCorrectFilter::ColorCorrectParam::setGamma(const MtVector3& Gamma) {
    mGamma = Gamma;
}

inline void uColorCorrectFilter::ColorCorrectParam::setPosition(const MtVector3& Pos) {
    mPos = Pos;
}

inline void uColorCorrectFilter::Params::setFactor(const MtVector3& v) {
    mFactor = v;
}

inline void uColorCorrectFilter::Params::setType(u32 type) {
    mType = type;
}

inline MtAllocator* uColorFogFilter::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uColorFogFilter::DTI);
}

inline MtAllocator* uCrossFadeFilter::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uCrossFadeFilter::DTI);
}

inline f32 uDOFFilter::getFarBlurLimit() {
    return mFarBlurLimit;
}

inline f32 uDOFFilter::getNearBlurLimit() {
    return mNearBlurLimit;
}

inline void uDOFFilter::setFarBlurLimit(f32 f) {
    mFarBlurLimit = f;
}

inline void uDOFFilter::setNearBlurLimit(f32 f) {
    mNearBlurLimit = f;
}

inline MtAllocator* uEdgeAntiAliasingFilter::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uEdgeAntiAliasingFilter::DTI);
}

inline void uFilter::setPass(uFilter::PASS pass) {
    // unproven
    mPass = pass;
}

inline void uFilter::setPriority(u32 pri) {
    // unproven
    mPriority = pri;
}

inline void uFilter::setScreenLayer(u32 layer) {
    mScreenLayer = layer;
}

inline MtAllocator* uFishEyeFilter::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uFishEyeFilter::DTI);
}

inline bool uGodRaysFilter::isOcclusionFactorEnable() {
    if (mParam.mOcclusionAlphaEnable || mParam.mOcclusionBlurWidthEnable) {
        return true;
    }
    return false;
}

inline void uGodRaysFilter::setColor(const MtVector4& value) {
    mParam.mColor = value;
}

inline void uGodRaysFilter::setDirection(const MtVector3& direction) {
    mParam.mDirection = direction;
}

inline void uGodRaysFilter::setGamma(const f32& value) {
    mParam.mGamma = value;
}

inline void uGodRaysFilter::setScale(const f32& value) {
    mParam.mScale = value;
}

inline MtAllocator* uImagePlaneFilter::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uImagePlaneFilter::DTI);
}

inline void uImagePlaneFilter::setBlendType(uImagePlaneFilter::BLEND_TYPE type) {
    mBlendType = type;
}

inline void uImagePlaneFilter::setColor(const MtVector4& c) {
    mColor = c;
}

inline MtAllocator* uLightScatteringFilter::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uLightScatteringFilter::DTI);
}

inline MtAllocator* uMotionBlurFilter::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uMotionBlurFilter::DTI);
}

inline MtAllocator* uTVNoiseFilter::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uTVNoiseFilter::DTI);
}

inline MtAllocator* uTangentBlurFilter::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uTangentBlurFilter::DTI);
}

inline void uBloomFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uBloomFilter::DTI)->memFree(p_addr);
}

inline void* uBlurFilter::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uBlurFilter::DTI)->memAlloc(sz, align, ::uBlurFilter::DTI.::MtDTI::mID);
}

inline void uBlurFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uBlurFilter::DTI)->memFree(p_addr);
}

inline void* uBokehFilter::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uBokehFilter::DTI)->memAlloc(sz, align, ::uBokehFilter::DTI.::MtDTI::mID);
}

inline void uBokehFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uBokehFilter::DTI)->memFree(p_addr);
}

inline void* uChromaticAberrationFilter::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uChromaticAberrationFilter::DTI)->memAlloc(sz, align, ::uChromaticAberrationFilter::DTI.::MtDTI::mID);
}

inline void uChromaticAberrationFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uChromaticAberrationFilter::DTI)->memFree(p_addr);
}

inline void* uColorCorrectFilter::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uColorCorrectFilter::DTI)->memAlloc(sz, align, ::uColorCorrectFilter::DTI.::MtDTI::mID);
}

inline void uColorCorrectFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uColorCorrectFilter::DTI)->memFree(p_addr);
}

inline void uColorCorrectFilter::Corrector::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uColorCorrectFilter::Corrector::DTI)->memFree(p_addr);
}

inline void uColorFogFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uColorFogFilter::DTI)->memFree(p_addr);
}

inline void uCrossFadeFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCrossFadeFilter::DTI)->memFree(p_addr);
}

inline void uDOFFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uDOFFilter::DTI)->memFree(p_addr);
}

inline void uEdgeAntiAliasingFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uEdgeAntiAliasingFilter::DTI)->memFree(p_addr);
}

inline void uFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uFilter::DTI)->memFree(p_addr);
}

inline void uFishEyeFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uFishEyeFilter::DTI)->memFree(p_addr);
}

inline void uGodRaysFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGodRaysFilter::DTI)->memFree(p_addr);
}

inline void uHazeFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uHazeFilter::DTI)->memFree(p_addr);
}

inline void uImagePlaneFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uImagePlaneFilter::DTI)->memFree(p_addr);
}

inline void uLightScatteringFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uLightScatteringFilter::DTI)->memFree(p_addr);
}

inline void uMotionBlurFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uMotionBlurFilter::DTI)->memFree(p_addr);
}

inline void uNoiseFogFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uNoiseFogFilter::DTI)->memFree(p_addr);
}

inline void uOutlineFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uOutlineFilter::DTI)->memFree(p_addr);
}

inline void* uOutlineFilter::Detector::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uOutlineFilter::Detector::DTI)->memAlloc(sz, align, ::uOutlineFilter::Detector::DTI.::MtDTI::mID);
}

inline void uOutlineFilter::Detector::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uOutlineFilter::Detector::DTI)->memFree(p_addr);
}

inline void uRadialBlurFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uRadialBlurFilter::DTI)->memFree(p_addr);
}

inline void uTVNoiseFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uTVNoiseFilter::DTI)->memFree(p_addr);
}

inline void uTangentBlurFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uTangentBlurFilter::DTI)->memFree(p_addr);
}

inline void* uToneMapControl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uToneMapControl::DTI)->memAlloc(sz, align, ::uToneMapControl::DTI.::MtDTI::mID);
}

inline void uToneMapControl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uToneMapControl::DTI)->memFree(p_addr);
}

inline void uVolumeNoiseFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uVolumeNoiseFilter::DTI)->memFree(p_addr);
}
