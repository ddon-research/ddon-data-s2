#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "cUnit.h"

// Forward declarations
class MtAABB;
class MtAllocator;
class MtDTI;
struct MtFloat3;
class MtObject;
class MtPlane;
class MtProperty;
class MtPropertyList;
class MtSphere;
class MtUI;
class MtVector3;
class cDraw;

// Declarations
class uShallowWind;
class uWind;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uWind : public cUnit
{
public:
    enum
    {
        WIND_GENERATOR_MAX = 4,
    };
public:
    class MyDTI;
    class WindGenerator;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class WindGenerator : private MtObject
    {
    public:
        enum
        {
            WGEN_TYPE_PLANE = 0,
            WGEN_TYPE_P_SPHERE = 1,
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
        WindGenerator();
        virtual ~WindGenerator() {}
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        MtVector3 getPlaneNormal();
        void setPlaneNormal(const MtFloat3& normal);
        f32 getPlaneDist();
        void setPlaneDist(f32 dist);
        MtVector3 getSpherePos();
        void setSpherePos(const MtFloat3& pos);
        f32 getSphereRadius();
        void setSphereRadius(f32 radius);
        void updateGeneratorWPos();
    public:
        uWind* mpParent;  // offset: 0x8
        bool mBeFlag;  // offset: 0x10
        u32 mGeneratorType;  // offset: 0x14
        f32 mMaxForce;  // offset: 0x18
        f32 mForceRandomRatio;  // offset: 0x1c
        f32 mForceBiasRatio;  // offset: 0x20
        f32 mLogisticCoef;  // offset: 0x24
        u32 mLogisticTime;  // offset: 0x28
        MtPlane mLocalPlane;  // offset: 0x30
        MtSphere mLocalSphere;  // offset: 0x40
        f32 mLogisticVal;  // offset: 0x50
        f32 mCurrentForce;  // offset: 0x54
        u32 mLogisticCtr;  // offset: 0x58
        MtPlane mPlane;  // offset: 0x60
        MtSphere mSphere;  // offset: 0x70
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
    uWind();
    virtual ~uWind();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
    virtual void sync() {}  // vtable slot 11
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    MtVector3 getWindForce(const MtVector3& pos);
    MtAABB getAABB();
    void setBasePos(MtVector3& pos);
    MtVector3 getBasePos();
protected:
    void clear();
    void reset();
    virtual void updateSolver();  // vtable slot 24
    virtual void updateOrgWind();  // vtable slot 25
    void setAABB();
    s32 getGridIdxFromWPos(const MtVector3& pos);
    MtVector3 getGridWPosFromIdx(u32 idx);
    MtVector3 getBiasWind(u32 idx);
    void updateGeneratorWPos();
    u32 getIteratorX();
    void setIteratorX(u32 x);
    u32 getIteratorZ();
    void setIteratorZ(u32 z);
    f32 getGridPitch();
    void setGridPitch(f32 pitch);
private:
    void* memAlloc(u32 size, u32 align);
    void memFree(void* p_addr);
protected:
    MtVector3* mpVectorBuff[3];  // offset: 0x48
    MtVector3* mpCurrentVectorBuff;  // offset: 0x60
    MtVector3* mpNextVectorBuff;  // offset: 0x68
    MtVector3* mpNextNextVectorBuff;  // offset: 0x70
    f32 mDeltaTime;  // offset: 0x78
    u32 mIteratorX;  // offset: 0x7c
    u32 mIteratorZ;  // offset: 0x80
    f32 mGridPitch;  // offset: 0x84
    f32 mDumpingCoef;  // offset: 0x88
    bool mRecoveriable;  // offset: 0x8c
    f32 mUpdateInterval;  // offset: 0x90
    f32 mUpdateCtr;  // offset: 0x94
    MtVector3 mBasePos;  // offset: 0xa0
    f32 mBaseScale;  // offset: 0xb0
    MtAABB mAABB;  // offset: 0xc0
    u32 mGeneratorNum;  // offset: 0xe0
    WindGenerator mWindGenerator[4];  // offset: 0xf0
public:
    static MyDTI DTI;
};

class uShallowWind : public uWind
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
    uShallowWind();
    virtual ~uShallowWind();
    virtual void setup();  // vtable slot 6
    void clear();
    virtual void updateSolver();  // vtable slot 24
    virtual void updateOrgWind();  // vtable slot 25
    virtual void draw(cDraw* pdraw);  // vtable slot 12
protected:
    f32 getGroundHeight(u32 x, u32 z);
    void setGroundHeight(u32 x, u32 z, f32 height);
    void updateAdvect();
    void updateHeightField();
    void updateVelocities();
    f32 interpolate(u32 type, f32 z, f32 x);
private:
    void* memAlloc(u32 size, u32 align);
    void memFree(void* p_addr);
protected:
    f32* mpSurfaceHeight;  // offset: 0x2f0
    f32* mpGroundHeight;  // offset: 0x2f8
    f32* mpWaterDepth;  // offset: 0x300
    f32* mpAdvectX;  // offset: 0x308
    f32* mpAdvectZ;  // offset: 0x310
    f32* mpWaterDepthDash;  // offset: 0x318
    f32* mpAdvectXDash;  // offset: 0x320
    f32* mpAdvectZDash;  // offset: 0x328
    f32 mStableHeight;  // offset: 0x330
    f32 mTimeStep;  // offset: 0x334
    f32 mGravity;  // offset: 0x338
    f32 mDxInv;  // offset: 0x33c
    f32 mGlobalDX;  // offset: 0x340
    f32 mGlobalDZ;  // offset: 0x344
public:
    static MyDTI DTI;
};

inline void* uShallowWind::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uShallowWind::uShallowWind() {
    this->::uWind::mIteratorX = 40;
    this->::uWind::mIteratorZ = 40;
    this->mTimeStep = 0.016f;
    this->mGravity = -9.8f;
    this->mDxInv = 1.0f;
    this->mGlobalDX = 0.0f;
    this->mGlobalDZ = 0.0f;
    this->mpAdvectZDash = nullptr;
    this->mpAdvectXDash = nullptr;
    this->mpWaterDepthDash = nullptr;
    this->mpAdvectZ = nullptr;
    this->mpAdvectX = nullptr;
    this->mpWaterDepth = nullptr;
    this->mpGroundHeight = nullptr;
    this->mpSurfaceHeight = nullptr;
}

inline void* uWind::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtVector3 uWind::getBasePos() {
    return this->mBasePos;
}

inline void* uWind::WindGenerator::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline f32 uWind::WindGenerator::getPlaneDist() {
    return this->mLocalPlane.dist;
}

inline f32 uWind::WindGenerator::getSphereRadius() {
    return this->mLocalSphere.r;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline uWind::WindGenerator::WindGenerator() {
    // unproven
    mBeFlag = false;
    mGeneratorType = 0;
    mMaxForce = 1.0f;
    mForceRandomRatio = 0.5f;
    mForceBiasRatio = 0.0f;
    mCurrentForce = 0.0f;
    mLogisticCoef = 3.9f;
    mLogisticVal = 0.01f;
    mLogisticTime = 16;
    mLogisticCtr = 0;
    mLocalPlane.normal = MtVector3::AxisZ;
    mLocalPlane.dist = 0.0f;
    mLocalSphere.pos = MtVector3::Zero;
    mLocalSphere.r = 50.0f;
    mpParent = nullptr;
}

inline MtAllocator* uWind::WindGenerator::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uWind::WindGenerator::DTI);
}

inline void* uShallowWind::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uShallowWind::DTI)->memAlloc(sz, align, ::uShallowWind::DTI.::MtDTI::mID);
}

inline void uShallowWind::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uShallowWind::DTI)->memFree(p_addr);
}

inline void* uWind::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uWind::DTI)->memAlloc(sz, align, ::uWind::DTI.::MtDTI::mID);
}

inline void uWind::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uWind::DTI)->memFree(p_addr);
}

inline void uWind::WindGenerator::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uWind::WindGenerator::DTI)->memFree(p_addr);
}
