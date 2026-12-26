#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtRandom.h"
#include "cUnit.h"
#include "uCoord.h"

// Forward declarations
class MtAllocator;
class MtColor;
class MtDTI;
class MtMatrix;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtRandom;
class MtUI;
class MtVector3;
class cDraw;
class rCloud;

// Declarations
class uCloud;
class uCloudControl;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;

class uCloud : public uCoord
{
public:
    enum PHASE
    {
        WAIT = 0,
        FORMATION = 1,
        HOLD = 2,
        DISSIPATION = 3,
        END = 4,
    };
public:
    class MyDTI;
    struct Particle;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct Particle
    {
    public:
        MtVector3 mPos;  // offset: 0x0
        MtVector3 mVelocity;  // offset: 0x10
        u32 mPhase;  // offset: 0x20
        f32 mSize;  // offset: 0x24
        f32 mAspect;  // offset: 0x28
        f32 mAlpha;  // offset: 0x2c
        u32 mWaitTime;  // offset: 0x30
        u16 mTexcoord[4];  // offset: 0x34
        MtMatrix mWmat;  // offset: 0x40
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
    uCloud(uCloudControl* pcontrol);
    virtual ~uCloud();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    void skip(f32);
    void start();
    void stop();
    void reset();
    void dissipation();
    void setResource(rCloud* pres);
    f32 getTimer() const;
    bool isStandBy() const;
private:
    bool checkBoundary(cDraw* pdraw);
    void drawParticle(cDraw* pdraw, f32 alpha);
private:
    uCloudControl* mpControl;  // offset: 0x110
    rCloud* mpResource;  // offset: 0x118
    Particle* mpParticleArray;  // offset: 0x120
    MtRandom mRandom;  // offset: 0x128
    u32 mParticleNum;  // offset: 0x138
    u32 mDissipationCount;  // offset: 0x13c
    f32 mTimer;  // offset: 0x140
    u32 mDissipationPeriod;  // offset: 0x144
    f32 mBoundaryRadius;  // offset: 0x148
    bool mStandBy;  // offset: 0x14c
public:
    static MyDTI DTI;
};

class uCloudControl : public cUnit
{
public:
    enum CreationType
    {
        CT_CYLINDER = 0,
        CT_RECTANGULAR = 1,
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
    uCloudControl();
    virtual ~uCloudControl();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void move();  // vtable slot 9
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
    u32 getMode() const;
    void setMode(u32 m);
    f32 getScale() const;
    void setScale(f32 s);
    MtVector3 getCenterPos() const;
    void setCenterPos(const MtVector3& pos);
    f32 getInnerRadius() const;
    void setInnerRadius(f32 r);
    f32 getOuterRadius() const;
    void setOuterRadius(f32 r);
    f32 getAxis0() const;
    void setAxis0(f32 l);
    f32 getAxis1() const;
    void setAxis1(f32 l);
    f32 getAxisAngle() const;
    void setAxisAngle(f32 a);
    f32 getThickness() const;
    void setThickness(f32 t);
    f32 getFreq() const;
    void setFreq(f32 f);
    MtVector3 getWind() const;
    void setWind(const MtVector3& w);
    MtVector3 getSunDirection() const;
    void setSunDirection(const MtVector3& dir);
    MtVector3 getSunColor() const;
    void setSunColor(const MtVector3& c);
    MtColor getAmbientColor() const;
    void setAmbientColor(MtColor c);
    u32 getCloudLine() const;
    void setCloudLine(u32 l);
    f32 getFar() const;
    void start();
    void stop();
    f32 getPlaybackSpeed() const;
    void setPlaybackSpeed(f32 s);
    void skip(f32 time);
    void preset(u32 num, u32 skip_frame);
private:
    void setupCloud(uCloud* pu);
    void presetEvent();
private:
    u32 mMode;  // offset: 0x48
    MtVector3 mCenter;  // offset: 0x50
    f32 mInnerRadius;  // offset: 0x60
    f32 mOuterRadius;  // offset: 0x64
    f32 mAxis0;  // offset: 0x68
    f32 mAxis1;  // offset: 0x6c
    f32 mAxisAngle;  // offset: 0x70
    f32 mThickness;  // offset: 0x74
    f32 mScale;  // offset: 0x78
    f32 mFreq;  // offset: 0x7c
    MtVector3 mWind;  // offset: 0x80
    MtVector3 mSunDirection;  // offset: 0x90
    MtVector3 mSunColor;  // offset: 0xa0
    MtColor mAmbientColor;  // offset: 0xb0
    rCloud* mpResourceArray[4];  // offset: 0xb8
    f32 mAppearanceRatio[4];  // offset: 0xd8
    u32 mCloudLine;  // offset: 0xe8
    bool mGenerate;  // offset: 0xec
    f32 mTimer;  // offset: 0xf0
    f32 mPlaybackSpeed;  // offset: 0xf4
    f32 mMaxCloudRadius;  // offset: 0xf8
    f32 mFar;  // offset: 0xfc
    u32 mPresetNum;  // offset: 0x100
    u32 mPresetSkip;  // offset: 0x104
public:
    static MyDTI DTI;
private:
    static const u32 mMaxCloudResource = 4;
};

inline void* uCloud::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uCloudControl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void uCloud::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCloud::DTI)->memFree(p_addr);
}

inline void* uCloudControl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uCloudControl::DTI)->memAlloc(sz, align, ::uCloudControl::DTI.::MtDTI::mID);
}

inline void uCloudControl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCloudControl::DTI)->memFree(p_addr);
}
