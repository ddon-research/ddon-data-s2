#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive3D.h"
#include "cUnit.h"

// Forward declarations
class MtAABB;
class MtAllocator;
class MtDTI;
class MtMatrix;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtQuaternion;
class MtSphere;
class MtUI;
class MtVector3;
class uCoord;

// Declarations
class uCapsuleShadowRegion;
class uCuboidShadowRegion;
class uPointShadowRegion;
class uShadowRegion;
class uSpotShadowRegion;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uShadowRegion : public cUnit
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
    uShadowRegion();
    virtual ~uShadowRegion();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void moveAfter();  // vtable slot 10
    virtual f32 calcIntensity(const MtSphere& sphere) const;  // vtable slot 24
    u32 getShadowGroup() const;
    void setShadowGroup(u32 group);
    u32 getAttr();
    void setAttr(u32 attr);
    virtual bool getBoundary(MtSphere* pdst);  // vtable slot 13
    const MtSphere& getBoundingSphere() const;
    const MtAABB& getBoundingBox() const;
    void setParent(uCoord*, s32);
    bool isCovered(const MtSphere& sphere);
    bool isCovered(const MtAABB&);
    virtual void getDrawUnitState(u32& type, u32& priority) const;  // vtable slot 18
protected:
    u32 mAttr : 16;  // offset: 0x48
    u32 mGroup : 16;  // offset: 0x48
    f32 mIntensity;  // offset: 0x4c
    uCoord* mpParent;  // offset: 0x50
    s32 mParentNo;  // offset: 0x58
    MtAABB mBoundingBox;  // offset: 0x60
    MtSphere mBoundingSphere;  // offset: 0x80
public:
    static MyDTI DTI;
};

class uSpotShadowRegion : public uShadowRegion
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
    uSpotShadowRegion();
    virtual ~uSpotShadowRegion();
    virtual void moveAfter();  // vtable slot 10
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual f32 calcIntensity(const MtSphere& sphere) const;  // vtable slot 24
    const MtVector3& getDir() const;
    void setDir(const MtVector3&);
    void setTargetPos(const MtVector3&);
    const MtVector3& getTargetPos();
    void setTargetMode(bool);
    bool isTargetMode();
    const MtVector3& getPos() const;
    void setPos(const MtVector3&);
    f32 getStart();
    f32 getEnd();
    f32 getCone();
    f32 getSpread();
    void setAttenuation(f32, f32, f32, f32);
    void setTarget(uCoord*, s32);
    const MtVector3& getWorldPos() const;
    const MtVector3& getWorldDir() const;
protected:
    MtVector3 mPos;  // offset: 0x90
    MtVector3 mTargetPos;  // offset: 0xa0
    MtVector3 mDir;  // offset: 0xb0
    MtVector3 mWPos;  // offset: 0xc0
    MtVector3 mWDir;  // offset: 0xd0
    f32 mStart;  // offset: 0xe0
    f32 mEnd;  // offset: 0xe4
    f32 mCone;  // offset: 0xe8
    f32 mSpread;  // offset: 0xec
    bool mTargetMode;  // offset: 0xf0
    uCoord* mpTarget;  // offset: 0xf8
    s32 mTargetNo;  // offset: 0x100
public:
    static MyDTI DTI;
};

class uCapsuleShadowRegion : public uShadowRegion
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
    uCapsuleShadowRegion();
    virtual ~uCapsuleShadowRegion();
    virtual void moveAfter();  // vtable slot 10
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual f32 calcIntensity(const MtSphere& sphere) const;  // vtable slot 24
    const MtVector3& getPosA() const;
    const MtVector3& getPosB() const;
    void setPosA(const MtVector3&);
    void setPosB(const MtVector3&);
    f32 getStart();
    f32 getEnd();
    void setAttenuation(f32, f32);
    const MtVector3& getWorldPosA() const;
    const MtVector3& getWorldPosB() const;
protected:
    MtVector3 mPosA;  // offset: 0x90
    MtVector3 mPosB;  // offset: 0xa0
    MtVector3 mWPosA;  // offset: 0xb0
    MtVector3 mWPosB;  // offset: 0xc0
    f32 mStart;  // offset: 0xd0
    f32 mEnd;  // offset: 0xd4
public:
    static MyDTI DTI;
};

class uCuboidShadowRegion : public uShadowRegion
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
    uCuboidShadowRegion();
    virtual ~uCuboidShadowRegion();
    virtual void moveAfter();  // vtable slot 10
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual f32 calcIntensity(const MtSphere& sphere) const;  // vtable slot 24
    const MtVector3& getDecayStart() const;
    void setDecayStart(const MtVector3& vec);
private:
    MtVector3 calcScaling() const;
    MtVector3 calcCenter() const;
    void adjustCenter();
    MtVector3 getAngle() const;
    void setAngle(const MtVector3& ang);
private:
    f32 mTopFace;  // offset: 0x90
    f32 mBottomFace;  // offset: 0x94
    f32 mFrontFace;  // offset: 0x98
    f32 mBackFace;  // offset: 0x9c
    f32 mLeftFace;  // offset: 0xa0
    f32 mRightFace;  // offset: 0xa4
    MtVector3 mCenter;  // offset: 0xb0
    MtQuaternion mQuat;  // offset: 0xc0
    MtMatrix mWmat;  // offset: 0xd0
    MtMatrix mGlobalMat;  // offset: 0x110
    MtMatrix mIWmat;  // offset: 0x150
    MtVector3 mDecayStart;  // offset: 0x190
    MtVector3 mInvDecay;  // offset: 0x1a0
public:
    static MyDTI DTI;
};

class uPointShadowRegion : public uShadowRegion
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
    uPointShadowRegion();
    virtual ~uPointShadowRegion();
    virtual void moveAfter();  // vtable slot 10
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual f32 calcIntensity(const MtSphere& sphere) const;  // vtable slot 24
    const MtVector3& getPos() const;
    void setPos(const MtVector3&);
    f32 getStart();
    f32 getEnd();
    void setAttenuation(f32, f32);
    const MtVector3& getWorldPos() const;
protected:
    MtVector3 mPos;  // offset: 0x90
    MtVector3 mWPos;  // offset: 0xa0
    f32 mStart;  // offset: 0xb0
    f32 mEnd;  // offset: 0xb4
public:
    static MyDTI DTI;
};

inline void* uCapsuleShadowRegion::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uCuboidShadowRegion::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uPointShadowRegion::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uShadowRegion::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 uShadowRegion::getShadowGroup() const {
    return this->mGroup;
}

inline void uShadowRegion::setShadowGroup(u32 group) {
    this->mGroup = group;
}

inline u32 uShadowRegion::getAttr() {
    return this->mAttr;
}

inline void uShadowRegion::setAttr(u32 attr) {
    this->mAttr = attr;
}

inline void* uSpotShadowRegion::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* uCapsuleShadowRegion::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uCapsuleShadowRegion::DTI);
}

inline MtAllocator* uPointShadowRegion::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uPointShadowRegion::DTI);
}

inline MtAllocator* uSpotShadowRegion::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uSpotShadowRegion::DTI);
}

inline void uCapsuleShadowRegion::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCapsuleShadowRegion::DTI)->memFree(p_addr);
}

inline void uCuboidShadowRegion::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCuboidShadowRegion::DTI)->memFree(p_addr);
}

inline void uPointShadowRegion::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uPointShadowRegion::DTI)->memFree(p_addr);
}

inline void uShadowRegion::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uShadowRegion::DTI)->memFree(p_addr);
}

inline void uSpotShadowRegion::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSpotShadowRegion::DTI)->memFree(p_addr);
}
