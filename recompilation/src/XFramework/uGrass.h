#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "cBVHGrass.h"
#include "cUnit.h"
#include "nDraw.h"
#include "rGrass.h"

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
namespace nDraw { class Texture; }
class rGrass;
class rRenderTargetTexture;
class rTexture;
class uWind;

// Declarations
class uGrass;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class uGrass : public cUnit
{
public:
    enum CURVE_MODE
    {
        CM_DEFAULT = 0,
        CM_TRIANGLE = 1,
    };
    enum SHADER_MODE
    {
        SM_FAST = 0,
        SM_DEFAULT = 1,
        SM_QUALITY_FAST = 2,
        SM_QUALITY = 3,
    };
public:
    template <typename _NODE_> class cRenderOperatorCDRAW;
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    template <typename _NODE_>
    class cRenderOperatorCDRAW
    {
    public:
        cRenderOperatorCDRAW(cDraw* pdraw, f32 begin, f32 end, f32 visible_percent, bool popping, u32 vertex_offset, u32 index_offset, u32 max_index, u32 max_vertex, bool using_global_wind, u32 max_wind, const MtVector3& offset);
        virtual ~cRenderOperatorCDRAW();
        bool operator()(cNodeParam<_NODE_>* pNode);
        void draw(nDraw::PASS_TYPE pass, MtHermiteCurve& curve, u32 priority_offset, f32 begin, f32 section_width, u32 wind_group);
        void drawPoint(u32 priority_offset, f32 begin, f32 section_width);
        void drawFullLighting(nDraw::PASS_TYPE pass, MtHermiteCurve& curve, u32 priority_offset, f32 begin, f32 section_width, u32 light_group, u32 max_light_num, u32 wind_group);
    private:
        cDraw* mpDraw;  // offset: 0x8
        cNodeParam<_NODE_>* mpObject[1024];  // offset: 0x10
        f32 mMaxLength;  // offset: 0x2010
        f32 mMinLength;  // offset: 0x2014
        f32 mBeginDistance;  // offset: 0x2018
        f32 mEndDistance;  // offset: 0x201c
        f32 mVisiblePercent;  // offset: 0x2020
        u32 mObjectNum;  // offset: 0x2024
        bool mPoppingEnable;  // offset: 0x2028
        bool mGlobalWindEnable;  // offset: 0x2029
        MtVector3 mCameraPos;  // offset: 0x2030
        MtVector3 mCameraDir;  // offset: 0x2040
        u32 mVertexOffset;  // offset: 0x2050
        u32 mIndexOffset;  // offset: 0x2054
        u32 mMaxIndex;  // offset: 0x2058
        u32 mMaxVertex;  // offset: 0x205c
        u32 mMaxWind;  // offset: 0x2060
        MtVector3 mOffset;  // offset: 0x2070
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
    uGrass(rGrass* pGrass);
    virtual ~uGrass();
    virtual void setup();  // vtable slot 6
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void sync();  // vtable slot 11
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
    bool usePointMap() const;
    void setLightGroup(u32);
    u32 getLightGroup() const;
    void setMaxLightNum(u32 n);
    u32 getMaxLightNum();
    void setUVSwitchEnable(bool);
    rTexture* getDetailNormalTexture() const;
    void setDetailNormalTexture(rTexture* ptex);
    void setOffset(const MtVector3& offset);
    f32 getFadeBeginDistance() const;
    virtual void setFadeBeginDistance(f32 NewFadeBeginDistance);  // vtable slot 24
    void reflectSystemValueUpdateFadeBeginDistance();
    f32 getFadeEndDistance() const;
    virtual void setFadeEndDistance(f32 NewFadeEndDistance);  // vtable slot 25
    void reflectSystemValueUpdateFadeEndDistance();
    f32 getNearClipDistance() const;
    void setNearClipDistance(f32 NewNearClipDistance);
    void reflectSystemValueUpdateNearClipDistance();
    f32 getVisiblePercent() const;
    void setVisiblePercent(f32 NewVisiblePercent);
    void reflectSystemValueUpdateVisiblePercent();
    u32 getShaderMode();
    void setShaderMode(u32 mode);
    void reflectSystemValueUpdateShaderMode();
    rGrass* getResource() const;
private:
    void setResource(rGrass* pGrass);
    void updateWind();
    void updateSetting();
    void updateFocus();
    void setupVertices(cDraw* pdraw, rGrass::cSetting* psetting);
    void drawCommonSetup(cDraw* pdraw);
    void drawDefault(cDraw* pdraw, cRenderOperatorCDRAW<rGrass::cCluster>& ro);
    void drawShadowReceiver(cDraw* pdraw, cRenderOperatorCDRAW<rGrass::cCluster>& ro);
    void drawZPrePass(cDraw* pdraw, cRenderOperatorCDRAW<rGrass::cCluster>& ro);
public:
    void drawPointMap(cDraw* pdraw);
    void addDynamicEditArea(MtVector3&, MtVector3&, MtVector3&, nDraw::Texture*, f32, u32);
    rRenderTargetTexture* getDynamicEditMap();
    void doClear();
    void setDynamicEdit(bool);
    bool getDynamicEdit();
protected:
    rGrass* mpGrass;  // offset: 0x48
    f32 mFadeBeginDistance;  // offset: 0x50
    f32 mFadeEndDistance;  // offset: 0x54
    f32 mNearClipDistance;  // offset: 0x58
    f32 mVisiblePercent;  // offset: 0x5c
    MtHermiteCurve mHorizontalReduction;  // offset: 0x60
    u32 mMaxLightNum;  // offset: 0xa0
    u32 mLightGroup;  // offset: 0xa4
    u32 mWindGroup;  // offset: 0xa8
    MtVector4 mFadeParam;  // offset: 0xb0
    MtVector4 mAmbientOcclusionFactor;  // offset: 0xc0
    MtVector4 mGlobalWindParam;  // offset: 0xd0
    uWind* mpWind;  // offset: 0xe0
    f32 mPhase;  // offset: 0xe8
    f32 mElapsedTime;  // offset: 0xec
    f32 mWindUpdateTime;  // offset: 0xf0
    bool mAlphaTestEnable;  // offset: 0xf4
    bool mFixedBillboardEnable;  // offset: 0xf5
    bool mBillboardSwingEnable;  // offset: 0xf6
    bool mVTFShadow;  // offset: 0xf7
    bool mOldPointMap;  // offset: 0xf8
    bool mUsePointMap;  // offset: 0xf9
    bool mUseNormal;  // offset: 0xfa
    bool mUseVertexFog;  // offset: 0xfb
    bool mForcedFade;  // offset: 0xfc
    bool mPoppingGrass;  // offset: 0xfd
    bool mSH;  // offset: 0xfe
    bool mUVSwitchEnable;  // offset: 0xff
    f32 mAlphaTestThreshold;  // offset: 0x100
    rTexture* mpDetailNormalMap;  // offset: 0x108
    f32 mDetailNormalFactor;  // offset: 0x110
    f32 mDetailNormalWrap;  // offset: 0x114
    u32 mPCFType;  // offset: 0x118
    MtMatrix mPointViewProj;  // offset: 0x120
    u32 mCurveMode;  // offset: 0x160
    u32 mShaderMode;  // offset: 0x164
    u32 mBillboardPattern;  // offset: 0x168
    MtVector3 mOffset;  // offset: 0x170
    f32 mFadeBeginDistanceOriginal;  // offset: 0x180
    f32 mFadeEndDistanceOriginal;  // offset: 0x184
    f32 mNearClipDistanceOriginal;  // offset: 0x188
    f32 mVisiblePercentOriginal;  // offset: 0x18c
    u32 mShaderModeOriginal;  // offset: 0x190
public:
    static MyDTI DTI;
};

inline void* uGrass::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void uGrass::setMaxLightNum(u32 n) {
    this->mMaxLightNum = n;
}

inline u32 uGrass::getMaxLightNum() {
    return this->mMaxLightNum;
}

inline rTexture* uGrass::getDetailNormalTexture() const {
    return this->mpDetailNormalMap;
}

inline rGrass* uGrass::getResource() const {
    return this->mpGrass;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

template <typename _NODE_>
uGrass::cRenderOperatorCDRAW<_NODE_>::~cRenderOperatorCDRAW() {
}

inline bool uGrass::usePointMap() const {
    return mUsePointMap;
}

inline void* uGrass::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGrass::DTI)->memAlloc(sz, align, ::uGrass::DTI.::MtDTI::mID);
}

inline void uGrass::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGrass::DTI)->memFree(p_addr);
}
