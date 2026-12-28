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
class MtObject;
class MtPropertyList;
class MtQuaternion;
class MtVector3;
class MtVector4;
class cDraw;
class rFacialAnimation;
class rFacialPattern;
class uModel;

// Declarations
class uFacial;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uFacial : public cUnit
{
public:
    class MyDTI;
    struct JointInfo;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct JointInfo
    {
    public:
        MtQuaternion quat_base;  // offset: 0x0
        MtVector4 trans_base;  // offset: 0x10
        MtVector3 scale_base;  // offset: 0x20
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
    uFacial();
    virtual ~uFacial();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    void attachModel(uModel* pModel);
    void detachModel();
    uModel* getModel();
    void setPattern(rFacialPattern* ppat);
    rFacialPattern* getPattern();
    void setAnimation(rFacialAnimation* pRAnimation);
    rFacialAnimation* getAnimation();
    void updateFrame();
    void setFrame(f32 fnum);
    f32 getFrame();
    s32 getFrameNum();
    s32 getREyeJointNo();
    void setREyeJointNo(s32 NewEyeJointNo);
    s32 getLEyeJointNo();
    void setLEyeJointNo(s32 NewEyeJointNo);
    bool getLoop();
    void setPause(bool);
    bool getPause();
    f32 getSpeed();
    virtual MT_CTSTR getName();  // vtable slot 14
protected:
    void setupFacialWork();
    void updateFacial();
    void updateEye();
    void updateEyeJoint(u32 TargetEyeJointNo);
    f32 getValue(u32 index);
private:
    void* memAlloc(u32 size);
    void memFree(void* p_addr);
protected:
    uModel* mpModel;  // offset: 0x48
    rFacialPattern* mpPattern;  // offset: 0x50
    rFacialAnimation* mpAnimation;  // offset: 0x58
    JointInfo* mpJointInfo;  // offset: 0x60
    u32 mJointInfoNum;  // offset: 0x68
    f32 mFrame;  // offset: 0x6c
    f32 mSpeed;  // offset: 0x70
    bool mLoop;  // offset: 0x74
    bool mPause;  // offset: 0x75
    s32* mpNowTrackKeyIndexArray;  // offset: 0x78
public:
    static MyDTI DTI;
};

inline void* uFacial::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uFacial::uFacial() {
    this->mpNowTrackKeyIndexArray = nullptr;
    this->mJointInfoNum = 0;
    this->mFrame = 0.0f;
    this->mpJointInfo = nullptr;
    this->mpAnimation = nullptr;
    this->mpPattern = nullptr;
    this->mpModel = nullptr;
    this->mSpeed = 1.0f;
    this->mLoop = true;
    this->mPause = false;
    this->::cUnit::mDrawMode = 1;
}

inline uModel* uFacial::getModel() {
    return this->mpModel;
}

inline rFacialPattern* uFacial::getPattern() {
    return this->mpPattern;
}

inline rFacialAnimation* uFacial::getAnimation() {
    return this->mpAnimation;
}

inline f32 uFacial::getFrame() {
    return this->mFrame;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void uFacial::memFree(void* p_addr) {
    // unproven
    MtMemoryAllocator::getAllocator(DTI)->memFree(p_addr);
}

inline void* uFacial::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uFacial::DTI)->memAlloc(sz, align, ::uFacial::DTI.::MtDTI::mID);
}

inline void uFacial::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uFacial::DTI)->memFree(p_addr);
}
