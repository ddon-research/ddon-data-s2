#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "uCnsLookAt.h"
#include "uCnsRotateLimit.h"
#include "uConstraint.h"
#include "uModel.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class cDraw;
class cResource;
class rCnsLookAtEyeball;
class uCnsLookAt;
class uCnsRotateLimit;
class uModel;

// Declarations
class uCnsLookAtEyeball;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class uCnsLookAtEyeball : public uConstraint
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
    uCnsLookAtEyeball();
    virtual ~uCnsLookAtEyeball();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void draw(cDraw* pDraw);  // vtable slot 12
    void drawRotLimit(cDraw* pDraw, uCnsRotateLimit& cns);
    virtual void setResource(cResource* pRes);  // vtable slot 32
    virtual cResource* getResource();  // vtable slot 33
    virtual void move();  // vtable slot 9
    virtual void adjust(uModel::Joint* pJnt, uModel* pModel);  // vtable slot 29
    virtual void remove();  // vtable slot 31
    virtual void update();  // vtable slot 30
    virtual void setModel(uModel* pmod);  // vtable slot 35
    void set(uModel* pModel, u32 rEyeJntNo, u32 lEyeJntNo, u32 Pri);
    void set(uModel* pModel, rCnsLookAtEyeball* pRes);
    void setTargetPos(const MtVector3& pos);
    const MtVector3& getTaretPos();
    MtVector3 getTargetWPos();
    void setTargetWPos(const MtVector3& pos);
    void setTargetModel(uModel* pModel);
    uModel* getTargetModel();
    void setTargetJoint(u32 JntNo);
    u32 getTargetJoint();
    MtVector3 getTargetPos() const;
    rCnsLookAtEyeball* getCnsLookatEyeball();
    void setCnsLookAtEyeballRes(rCnsLookAtEyeball* pRes);
    u32 getREyeJntNo();
    u32 getLEyeJntNo();
    bool setREyeJntNo(u32 JntNo);
    bool setLEyeJntNo(u32 JntNo);
    f32 getLimitInside() const;
    f32 getLimitOutside() const;
    f32 getLimitUp() const;
    f32 getLimitDown() const;
    void setLimitInside(f32 deg);
    void setLimitOutside(f32 deg);
    void setLimitUp(f32 deg);
    void setLimitDown(f32 deg);
    void updateLimit();
private:
    void setREyeJntNoForProperty(u32 JntNo);
    void setLEyeJntNoForProperty(u32 JntNo);
protected:
    rCnsLookAtEyeball* mpResource;  // offset: 0x98
    uModel* mpTargetModel;  // offset: 0xa0
    MtVector3 mTargetPos;  // offset: 0xb0
    MtVector3 mTargetWPos;  // offset: 0xc0
    uCnsLookAt mREyeCns;  // offset: 0xd0
    uCnsLookAt mLEyeCns;  // offset: 0x1a0
    uCnsRotateLimit mREyeLimit;  // offset: 0x270
    uCnsRotateLimit mLEyeLimit;  // offset: 0x340
    u32 mREyeJointNo;  // offset: 0x410
    u32 mLEyeJointNo;  // offset: 0x414
    u32 mTargetJointNo;  // offset: 0x418
    f32 mRotLimitInside;  // offset: 0x41c
    f32 mRotLimitOutside;  // offset: 0x420
    f32 mRotLimitUp;  // offset: 0x424
    f32 mRotLimitDown;  // offset: 0x428
public:
    static MyDTI DTI;
};

inline void* uCnsLookAtEyeball::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 uCnsLookAtEyeball::getTargetJoint() {
    return this->mTargetJointNo;
}

inline u32 uCnsLookAtEyeball::getREyeJntNo() {
    return this->mREyeJointNo;
}

inline u32 uCnsLookAtEyeball::getLEyeJntNo() {
    return this->mLEyeJointNo;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* uCnsLookAtEyeball::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uCnsLookAtEyeball::DTI)->memAlloc(sz, align, ::uCnsLookAtEyeball::DTI.::MtDTI::mID);
}

inline void uCnsLookAtEyeball::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCnsLookAtEyeball::DTI)->memFree(p_addr);
}
