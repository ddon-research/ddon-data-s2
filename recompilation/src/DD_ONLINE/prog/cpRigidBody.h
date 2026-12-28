#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cpComponent.h"
#include "../../XFramework/nPhysicsListenerCollision.h"
#include "../../XFramework/sCollision.h"

// Forward declarations
class MtAllocator;
class MtCriticalSection;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtVector3;
class cDraw;
class rRagdoll;
class rRigidBody;
class rSoundPhysicsJoint;
class rSoundPhysicsList;
class uBaseModel;
class uModel;
class uRagdollExt;
class uRigidBodyExt;

// Declarations
class cPhysicsContactInfo;
class cpRigidBody;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;

class cPhysicsContactInfo : public MtObject
{
public:
    cPhysicsContactInfo();
    virtual ~cPhysicsContactInfo();
    void init();
    MtVector3 getHitPos() const;
    void setHitPos(MtVector3& pos);
    u32 getMaterialNo() const;
    void setMaterialNo(u32 No);
protected:
    u32 mMaterialNo;  // offset: 0x8
    MtVector3 mHitPos;  // offset: 0x10
};

class cpRigidBody : public cpComponent
{
public:
    enum
    {
        MAX_USE_NUM = 1000,
    };
public:
    class MyDTI;
    class Listener;
public:
    using COLLIDE_CALLBACK = void(MtObject::*)(const cPhysicsContactInfo*);
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class Listener : public nPhysics::Listener::Collision
    {
    public:
        Listener();
        virtual ~Listener() {}
        virtual void callbackCollide(const nPhysics::Listener::Collision::COLLIDE_EVENT& event);  // vtable slot 2
        void setOwnerClass(cpRigidBody* pOwnerClass);
    protected:
        cpRigidBody* mpOwnerClass;  // offset: 0x8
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
private:
    uRigidBodyExt* setRigidBodyUnit();
public:
    cpRigidBody();
    virtual ~cpRigidBody();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void sync();  // vtable slot 15
    void compMoveAfter();
    virtual void updatePtr();  // vtable slot 9
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    bool setRigidBody(uBaseModel* pOwner, MT_CTSTR Path, u32 mode, u32 MoveLine);
    bool setRigidBody(uBaseModel* pOwner, rRigidBody* pr);
    bool setRagdoll(uModel* pOwner, MT_CTSTR Path, u32 Mode);
    uRagdollExt* setRagdoll(uModel* pOwner, rRagdoll* pRes);
    bool setSoundResource(MT_CTSTR Path);
    rSoundPhysicsList* getSoundResource();
    bool setSoundJointResource(MT_CTSTR Path);
    rSoundPhysicsJoint* getSoundJointResource();
    void update();
    void syncUpdate();
    void draw(cDraw* pDraw);
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 11
    virtual void kill();  // vtable slot 8
    void release();
    void setListener();
    void resetListener();
    void addContactInfo(cPhysicsContactInfo* pInfo);
    void checkCallback();
    void resetCallback(u32 Index);
    void resetCallbackAll();
    virtual void setActive(bool IsActive);  // vtable slot 13
    void setMotionFix(bool);
    void setIsRelocateToMotion(bool);
    void setIsSleepFix(bool isSleepFix);
    bool getActive();
    void setOwnerModel(uBaseModel*);
    uBaseModel* getOwnerModel();
    uRagdollExt* getRagdollUnit();
    uRigidBodyExt* getRigidBodyUnit();
    f32 getBlendRate();
    void setBlendRate(f32);
    void setKeyFrame(bool isBool);
    void setKeyFrame(u32 RigidBodyIndex, bool isBool);
    void setMotionConstraint(bool isFlag);
    bool isMotionConstraint();
    void setRootConstraint(bool isFlag);
    bool isRootConstraint();
    void setMaxSwingTorque(f32 torque);
    f32 getMaxSwingTorque();
    void setMaxTwistTorque(f32 torque);
    f32 getMaxTwistTorque();
    void setMaxCorrectTorque(f32 torque);
    f32 getMaxCorrectTorque();
    void addForce(u32 Index, MtVector3& Power, f32 Time);
    void addForceAll(MtVector3& Power, MtVector3& Pos, f32 Time);
    void setForce();
    void addForceRadial(f32 Force, MtVector3& Pos, f32 ForceTime);
    void addTorqueAll(MtVector3& Torque, f32 TorqueTime);
    void setLinearVelocity(const MtVector3& velocity);
    void setAngularVelocity(const MtVector3& velocity);
    void setLinearVelocityRadial(f32 velocity, const MtVector3& Pos);
    void setScrollType(u32 Type);
    void setScrollType(u32 Index, u32 Type);
    void setScrollFilter(u32 Filter);
    void setScrollFilter(u32 Index, u32 Filter);
    void startRagdoll(bool isSleepFix, f32 fixTime);
    void setRigidBodyEnable(bool isEnable);
    void setRigidBodyEnable(u32 index, bool isEnable);
    void setRigidBodyCollisionBit(bool flag);
    void setCollideCallback(COLLIDE_CALLBACK Callback);
    COLLIDE_CALLBACK getCollideCallback();
    static u32 getMaterialId(const sCollision::SbcInfo& sbc_info);
private:
    rRagdoll* getRagdollResource();
    void setRagdollResource(rRagdoll* pRes);
    void setRagdollUnit();
    bool setUsage();
    void releaseUsage();
private:
    uBaseModel* mpOwnerModel;  // offset: 0x50
    bool mIsActive;  // offset: 0x58
    bool mIsMotionConst;  // offset: 0x59
    bool mIsRootConst;  // offset: 0x5a
    bool mIsMotFixForActive;  // offset: 0x5b
    bool mIsRelocateToMotion;  // offset: 0x5c
    f32 mBlendRate;  // offset: 0x60
    rRigidBody* mprRigidBody;  // offset: 0x68
    rRagdoll* mprRagdoll;  // offset: 0x70
    uRigidBodyExt* mpRigidBodyUnit;  // offset: 0x78
    uRagdollExt* mpRagdollUnit;  // offset: 0x80
    rSoundPhysicsList* mprSoundPhysicsList;  // offset: 0x88
    rSoundPhysicsJoint* mprSoundPhysicsJoint;  // offset: 0x90
    COLLIDE_CALLBACK mpCollideCallback;  // offset: 0x98
    bool mIsSleepFix;  // offset: 0xa8
    bool mIsSleepFixed;  // offset: 0xa9
    f32 mForceSleepFixTimer;  // offset: 0xac
    MtTypedArray<cPhysicsContactInfo> mContactArray[2];  // offset: 0xb0
protected:
    Listener mListener;  // offset: 0xf0
public:
    static MyDTI DTI;
private:
    static u16 mUseCounter;
    static MtCriticalSection mCS;
};

inline void* cpRigidBody::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../XFramework/nPhysicsRigidBody.h"
#include "sPhysicsExt.h"
#include "uRagdollExt.h"
#include "uRigidBodyExt.h"

inline cPhysicsContactInfo::cPhysicsContactInfo() {
    init();
}

inline void cPhysicsContactInfo::init() {
    mMaterialNo = 0;
    mHitPos = MtVector3::Zero;
}

inline void cPhysicsContactInfo::setHitPos(MtVector3& pos) {
    mHitPos = pos;
}

inline void cPhysicsContactInfo::setMaterialNo(u32 No) {
    mMaterialNo = No;
}

inline void cpRigidBody::addContactInfo(cPhysicsContactInfo* pInfo) {
    if (pInfo != nullptr) {
        mContactArray[static_cast<sPhysicsExt*>(nPhysics::System::getInstance())->getContactArrayIndex()].add(pInfo);
    }
}

inline cpRigidBody::COLLIDE_CALLBACK cpRigidBody::getCollideCallback() {
    return mpCollideCallback;
}

inline uBaseModel* cpRigidBody::getOwnerModel() {
    return mpOwnerModel;
}

inline uRigidBodyExt* cpRigidBody::getRigidBodyUnit() {
    return mpRigidBodyUnit;
}

inline void cpRigidBody::releaseUsage() {
    mCS.lock();
    if (mUseCounter != 0) {
        mUseCounter--;
    }
    mCS.unlock();
}

inline void cpRigidBody::resetCallback(u32 Index) {
    mContactArray[Index].deleteAll(true);
}

inline void cpRigidBody::setCollideCallback(cpRigidBody::COLLIDE_CALLBACK Callback) {
    mpCollideCallback = Callback;
}

inline void cpRigidBody::setRigidBodyEnable(bool isEnable) {
    if (mpRagdollUnit) {
        for (u32 ix = 0; ix < mpRagdollUnit->getNumRigidBody(); ix++) {
            setRigidBodyEnable(ix, isEnable);
        }
    }
}

inline void cpRigidBody::setRigidBodyEnable(u32 index, bool isEnable) {
    if (mpRagdollUnit) {
        nPhysics::RigidBody* pRigidBody = mpRagdollUnit->getRigidBody(index);
        if (pRigidBody) {
            if (isEnable) {
                pRigidBody->enable();
            } else {
                pRigidBody->disable();
            }
        }
    }
}

inline bool cpRigidBody::setUsage() {
    bool ret = false;
    u32 num = MAX_USE_NUM;
    mCS.lock();
    if (mUseCounter < num) {
        mUseCounter++;
        ret = true;
    }
    mCS.unlock();
    return ret;
}

inline cpRigidBody::Listener::Listener() {
    // unproven
}

inline void cpRigidBody::Listener::setOwnerClass(cpRigidBody* pOwnerClass) {
    mpOwnerClass = pOwnerClass;
}

inline MtAllocator* cpRigidBody::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpRigidBody::DTI);
}

inline void cpRigidBody::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpRigidBody::DTI)->memFree(p_addr);
}

inline void cpRigidBody::resetListener() {
    if (this->mpRagdollUnit != nullptr) {
        this->mpRagdollUnit->::uRagdollExt::setListener(static_cast<nPhysics::Listener::Collision*>(nullptr));
    }
    if (this->mpRigidBodyUnit == nullptr) {
        return;
    }
    this->mpRigidBodyUnit->::uRigidBodyExt::setListener(static_cast<nPhysics::Listener::Collision*>(nullptr));
}
