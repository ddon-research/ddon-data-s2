#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "cUnit.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtMatrix;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class cDraw;
class rTexture;
class uCoord;

// Declarations
class uAmbientShadow;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uAmbientShadow : public cUnit
{
public:
    enum ProjectionType
    {
        PT_GROUND = 0,
        PT_PERSPECTIVE = 1,
    };
    enum BlendType
    {
        BT_MAX = 0,
        BT_ALPHA = 1,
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
    uAmbientShadow();
    virtual ~uAmbientShadow();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void moveAfter();  // vtable slot 10
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    void setTexture(rTexture* ptex);
    uCoord* getParent() const;
    void setParent(uCoord* parent);
private:
    MtMatrix getGroundMatrix() const;
    MtVector3 getGroundDir() const;
    MtMatrix getPerspectiveMatrix() const;
    MtVector3 getPerspectiveDir() const;
private:
    MtVector3 mPos;  // offset: 0x50
    MtVector3 mDir;  // offset: 0x60
    uCoord* mpParent;  // offset: 0x70
    s32 mParentNo;  // offset: 0x78
    MtVector3 mWPos;  // offset: 0x80
    MtVector3 mWDir;  // offset: 0x90
    u32 mProjectionType;  // offset: 0xa0
    u32 mAmbientMaskGroup;  // offset: 0xa4
    u32 mBlendType;  // offset: 0xa8
    u32 mPriority;  // offset: 0xac
    rTexture* mpTexture;  // offset: 0xb0
    f32 mSize;  // offset: 0xb8
    f32 mFov;  // offset: 0xbc
    f32 mStart;  // offset: 0xc0
    f32 mEnd;  // offset: 0xc4
    f32 mStartDecay;  // offset: 0xc8
    f32 mEndDecay;  // offset: 0xcc
    f32 mSpread;  // offset: 0xd0
    f32 mIntensity;  // offset: 0xd4
public:
    static MyDTI DTI;
};

inline void* uAmbientShadow::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* uAmbientShadow::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uAmbientShadow::DTI)->memAlloc(sz, align, ::uAmbientShadow::DTI.::MtDTI::mID);
}

inline void uAmbientShadow::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uAmbientShadow::DTI)->memFree(p_addr);
}

inline uAmbientShadow::uAmbientShadow() {
    this->::cUnit::mDrawMode = 19;
    this->mAmbientMaskGroup = 0;
    this->mPos.x = ::MtVector3::Zero.x;
    this->mPos.y = ::MtVector3::Zero.y;
    this->mPos.z = ::MtVector3::Zero.z;
    this->mPos.pad_ = 0.0f;
    this->mpParent = nullptr;
    this->mParentNo = -1;
    this->mProjectionType = 0;
    this->mSize = 50.0f;
    this->mStart = 1.0f;
    this->mEnd = 100.0f;
    this->mStartDecay = 10.0f;
    this->mEndDecay = 50.0f;
    this->mDir.x = ::MtVector3::AxisZ.x;
    this->mDir.y = ::MtVector3::AxisZ.y;
    this->mDir.z = ::MtVector3::AxisZ.z;
    this->mDir.pad_ = 0.0f;
    this->mFov = 30.0f;
    this->mSpread = 0.0f;
    this->mIntensity = 1.0f;
    this->mpTexture = nullptr;
    this->mBlendType = 0;
    this->mPriority = 4096;
}
