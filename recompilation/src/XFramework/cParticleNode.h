#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive2D.h"
#include "cParticleManager.h"
#include "nPrim.h"

// Forward declarations
class MtAllocator;
class MtColor;
class MtDTI;
struct MtFloat3;
class MtMatrix;
class MtObject;
class MtPoint;
class MtVector3;
class MtVector4;
class cDraw;
class cParticle;
class cParticleLifeCommon;
namespace nPrim { struct Material; }
class uEffect;

// Declarations
class cParticleNode;
class cParticleNodeInfinite;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cParticleNode : public cParticleManager
{
public:
    enum NODE_DRAW_TYPE
    {
        NODE_DRAW_TYPE_BEZIER = 0,
        NODE_DRAW_TYPE_SPLINE = 1,
        NODE_DRAW_TYPE_BEZIER_ANIM = 2,
        NODE_DRAW_TYPE_SPLINE_ANIM = 3,
        NODE_DRAW_TYPE_LOOP_BEZIER = 4,
        NODE_DRAW_TYPE_LOOP_SPLINE = 5,
        NODE_DRAW_TYPE_LOOP_BEZIER_ANIM = 6,
        NODE_DRAW_TYPE_LOOP_SPLINE_ANIM = 7,
        NODE_DRAW_TYPE_LOOP_OFS = 4,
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
    cParticleNode();
    virtual ~cParticleNode();
    virtual bool constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo);  // vtable slot 6
    virtual void initParam();  // vtable slot 8
    virtual void resetParam();  // vtable slot 9
    virtual void restart();  // vtable slot 10
    virtual void finish(bool Mode);  // vtable slot 11
    virtual void setup();  // vtable slot 12
    virtual u32 getParticleNum() const;  // vtable slot 13
    virtual u32 getParticleMoveNum() const;  // vtable slot 14
    virtual bool allocMemory();  // vtable slot 15
    virtual void updateWorldMatrix();  // vtable slot 16
    virtual void applyWorldOffset(const MtVector3& Offset);  // vtable slot 17
    virtual bool move();  // vtable slot 18
    virtual void updateConst();  // vtable slot 19
    virtual void update();  // vtable slot 20
    virtual void draw(cDraw* pDraw, s32 Transparency, u8*);  // vtable slot 21
    MtColor getColor(u32 No) const;
    void setColor(const MtColor& Color, u32 No);
    void setAllColor(const MtColor& Color);
    u32 getIntensity() const;
    void setIntensity(u32);
    const MtVector4& getOfs(u32 No) const;
    const MtVector4& getRange(u32 No) const;
    const MtVector4& getColorVec(u32 No) const;
    const MtVector4& getAspect(u32) const;
    const MtVector4& getParam(u32, u32) const;
    const MtMatrix& getMatrix() const;
    f32 getDrawVolume(u32) const;
    void setDrawVolume(f32 Volume);
    void setDrawVolume(f32 Volume, u32 ViewportNo);
protected:
    cParticle* getCoreParticle();
    cParticleLifeCommon* getCoreParticleLifeCommon();
    void initParamCommon();
    void initCoreParticle();
    bool moveCoreParticle();
    void resetNodeParam();
private:
    void drawGpuParticle(cDraw* pDraw, f32 Transparency, u32 ParticleNum);
    u32 getNodeDrawType() const;
    void initNodeLoop();
    bool isDrawTime(f32 Time) const;
    bool isDrawTimeLoop(f32 Time) const;
    template <bool NODE_INP_BEZIER> MtVector4 getParticleAspect(f32 Time) const;
    template <bool NODE_INP_BEZIER> MtColor getParticleColor(f32 Time, f32 Transparency) const;
    template <bool NODE_RANGE_BOX> MtVector3 calcParticlePos(const MtVector3& Ofs, const MtVector3& Range, u32 ParticleNo) const;
    template <bool NODE_RANGE_BOX, bool NODE_INP_BEZIER, bool NODE_ANIM> u32 drawGpuParticleLoopOff(cDraw* pDraw, f32 Transparency, u32 ParticleNum);
    template <bool NODE_ANIM> u32 getParticlePatNo(f32 PatNo);
    template <bool NODE_RANGE_BOX, bool NODE_INP_BEZIER, bool NODE_ANIM> u32 drawGpuParticleLoopOn(cDraw* pDraw, f32 Transparency, u32 ParticleNum);
    template <bool NODE_INP_BEZIER> MtVector3 calcParticleOfs(f32 Time) const;
    template <bool NODE_INP_BEZIER> MtVector3 calcParticleRange(f32 Time) const;
    template <bool NODE_RANGE_BOX, bool NODE_INP_BEZIER> MtVector3 getParticlePos(f32 Time, u32 ParticleNo) const;
protected:
    MtMatrix mParam[4];  // offset: 0xd0
    MtMatrix mMatrix;  // offset: 0x1d0
    nPrim::Material mMaterial;  // offset: 0x210
    u32 mParticleNum : 16;  // offset: 0x218
    u32 mParticleMoveNum : 16;  // offset: 0x218
    f32 mLifeRate;  // offset: 0x21c
    f32 mParticleScaleBase;  // offset: 0x220
    f32 mParticleScale;  // offset: 0x224
    f32 mParticleSpeed;  // offset: 0x228
    f32 mTime;  // offset: 0x22c
    MtPoint mPatPoint;  // offset: 0x230
    u32 mPatSize : 16;  // offset: 0x238
    u32 mPatColNum : 16;  // offset: 0x238
    u32 mPatTotalNum : 16;  // offset: 0x23c
    u32 mPatNoMax : 8;  // offset: 0x23c
    u32 mNodeLoopFlag : 1;  // offset: 0x23c
    u32 mLoopStartFlag : 1;  // offset: 0x23c
    u32 mPatNoInpFlag : 1;  // offset: 0x23c
    u32 mColorVecFlag : 1;  // offset: 0x23c
    u32 mNode0416f : 4;  // offset: 0x23c
    u32 mNodeFrame : 16;  // offset: 0x240
    u32 mNodeLoopNum : 16;  // offset: 0x240
    u32 mNodeLoopCtr : 16;  // offset: 0x244
    u32 mWaitTimer : 16;  // offset: 0x244
    u32 mIntensity : 16;  // offset: 0x248
    u32 mNodeInpType : 8;  // offset: 0x248
    u32 mNodeDrawType : 8;  // offset: 0x248
    u32 mNodeRangeType : 8;  // offset: 0x24c
    u32 mNode0817d : 8;  // offset: 0x24c
    u32 mNode0817e : 8;  // offset: 0x24c
    u32 mNode0817f : 8;  // offset: 0x24c
    f32 mDrawVolume[8];  // offset: 0x250
public:
    static MyDTI DTI;
};

class cParticleNodeInfinite : public cParticleNode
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
    cParticleNodeInfinite();
    virtual ~cParticleNodeInfinite();
    virtual bool constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo);  // vtable slot 6
    virtual void initParam();  // vtable slot 8
    virtual void resetParam();  // vtable slot 9
    virtual void restart();  // vtable slot 10
    virtual u32 getParticleNum() const;  // vtable slot 13
    virtual u32 getParticleMoveNum() const;  // vtable slot 14
    virtual bool allocMemory();  // vtable slot 15
    virtual bool move();  // vtable slot 18
    virtual void update();  // vtable slot 20
    virtual void draw(cDraw* pDraw, s32 Transparency, u8*);  // vtable slot 21
private:
    void initInfNodeLoop();
    template <bool NODE_RANGE_BOX> MtFloat3 calcInfParticleRange(u32 ParticleNo) const;
    template <bool NODE_RANGE_BOX> void setupInfParticle();
public:
    static MyDTI DTI;
};

inline void* cParticleNode::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cParticleNodeInfinite::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtSpline.h"
#include "cParticle.h"

template <bool NODE_INP_BEZIER>
MtVector4 cParticleNode::getParticleAspect(f32 Time) const {
    if (NODE_INP_BEZIER) {
        MtBezier bezier;
        bezier.setVector4(mParam[3].m);
        return bezier.calcVector4(Time);
    } else {
        MtSpline spline;
        spline.setVector4(mParam[3].m);
        return spline.calcVector4(Time);
    }
}

template <bool NODE_ANIM>
u32 cParticleNode::getParticlePatNo(f32 PatNo) {
    if (NODE_ANIM) {
        s32 patNo = static_cast<s32>(PatNo);
        if (patNo < 0) {
            return 0;
        }
        return patNo > static_cast<s32>(mPatNoMax) ? mPatNoMax : patNo;
    }
    return 0;
}

inline cParticle* cParticleNode::getCoreParticle() {
    return reinterpret_cast<cParticle*>(mpParticleBuff);
}

inline cParticleLifeCommon* cParticleNode::getCoreParticleLifeCommon() {
    return reinterpret_cast<cParticleLifeCommon*>(mpParticleBuff + sizeof(cParticle));
}

inline u32 cParticleNode::getNodeDrawType() const {
    return (mNodeLoopFlag != 0 || (mNodeLoopCtr != 0 && mNodeLoopCtr < mNodeLoopNum)) ? mNodeDrawType + NODE_DRAW_TYPE_LOOP_OFS : mNodeDrawType;
}

inline void cParticleNode::initNodeLoop() {
    if (mNodeLoopNum) {
        mNodeLoopCtr = mNodeLoopNum - 1;
        mNodeLoopFlag = 0;
    } else {
        mNodeLoopCtr = 0;
        mNodeLoopFlag = 1;
    }
    mTime = mLoopStartFlag ? 0.0f : -1.0f;
    for (s32 ctr = 0; ctr < 8; ctr++) {
        mDrawVolume[ctr] = 1.0f;
    }
}

inline bool cParticleNode::isDrawTime(f32 Time) const {
    // unproven
    if (mNodeLoopCtr == 0) {
        if (Time >= 1.0f) {
            return false;
        }
        if (mNodeLoopNum != 1) {
            return true;
        }
    }
    return !(Time < 0.0f);
}

inline void cParticleNode::setDrawVolume(f32 Volume) {
    // unproven
    for (u32 i = 0; i < 8; i++) {
        mDrawVolume[i] = Volume;
    }
}

inline void cParticleNodeInfinite::initInfNodeLoop() {
    mNodeLoopCtr = 0;
    mNodeLoopFlag = 1;
    for (s32 ctr = 0; ctr < 8; ctr++) {
        mDrawVolume[ctr] = 1.0f;
    }
}

inline void cParticleNode::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cParticleNode::DTI)->memFree(p_addr);
}

inline void cParticleNodeInfinite::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cParticleNodeInfinite::DTI)->memFree(p_addr);
}
