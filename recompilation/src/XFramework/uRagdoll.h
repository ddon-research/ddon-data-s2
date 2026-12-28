#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "cSoundPhysicsJoint.h"
#include "uCnsRagdoll.h"
#include "uRigidBody.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtMatrix;
class MtObject;
class MtQuaternion;
class MtVector3;
namespace nPhysics { namespace Constraint { class BallJoint; } }
namespace nPhysics { namespace Constraint { class ConeTwist; } }
namespace nPhysics { namespace Constraint { class Muscle; } }
namespace nPhysics { class RigidBody; }
class rRagdoll;
class rRigidBody;
class rSoundPhysicsJoint;
class uCnsRagdoll;
class uModel;

// Declarations
class cuSoundPhysicsJoint;
class uRagdoll;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cuSoundPhysicsJoint : public cSoundPhysicsJoint
{
public:
    cuSoundPhysicsJoint();
    virtual ~cuSoundPhysicsJoint();
    static void* operator new(size_t size);
    static void* operator new[](size_t);
    static void operator delete(void* address);
    static void operator delete[](void*);
};

class uRagdoll : public uRigidBody
{
public:
    enum STATE
    {
        STATE_ACTIVE = 5,
        STATE_MARIONETTE = 6,
        STATE_FIX_MOTION = 7,
        STATE_FOLLOW_MOTION = 8,
        STATE_DISABLE_UPDATE_WORLD_MATRIX = 9,
        STATE_ENABLE_RAGDOLL_CONSTRAINT = 10,
        STATE_DELAY_MOTION = 11,
        STATE_INTERPOLATE_MOTION = 12,
        STATE_TRANSITION_MOMENT = 13,
        STATE_MAX = 14,
    };
public:
    class MyDTI;
    class RIGID_BODY_INFO;
    class JOINT_INFO;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class RIGID_BODY_INFO : public MtObject
    {
        friend class uRagdoll;
    public:
        enum STATE
        {
            STATE_ROOT = 0,
            STATE_FOLLOW = 1,
            STATE_ALTERABLE = 2,
            STATE_MAX = 3,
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
    private:
        void initialize();
        void returnMass();
        void changeMass(const f32 mass);
        void removeLockConstraint();
        void updateLockConstraint(const MtVector3& position, const MtQuaternion& rotation, const MtVector3& linear_velocity, const MtVector3& angular_velocity);
        void moveRagdollConstraint();
        void enableRagdollConstraint();
        void disableRagdollConstraint();
        void setRagdollResource(rRagdoll* resource);
        void setRigidBodyResource(rRigidBody* resource);
        void setIndex(const u32 index);
        void attachUnit(uRagdoll* unit);
        void setAttachedJointNo(const s32 joint_no);
        void setParent(uRagdoll::RIGID_BODY_INFO* parent);
        void setChild(uRagdoll::RIGID_BODY_INFO* child);
        void setSibling(uRagdoll::RIGID_BODY_INFO* sibling);
        void addState(const u32 state);
        void removeState(const u32);
        u32 getStatus() const;
        bool checkState(const u32 state) const;
        const uRagdoll::RIGID_BODY_INFO& operator=(const uRagdoll::RIGID_BODY_INFO& source);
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
        RIGID_BODY_INFO();
        virtual ~RIGID_BODY_INFO();
        u32 getIndex();
        nPhysics::RigidBody* getInstance();
        void alterable();
        void unalterable();
        bool isAlterable();
        void enable();
        void disable();
        bool isEnable();
        void setEnable(const bool);
        void enableRoot();
        void disableRoot();
        bool isRoot();
        void enableFollow();
        void disableFollow();
        bool isFollow() const;
        void setFollow(const bool);
        f32 getOriginalMass() const;
        f32 getBlendRate();
        void setBlendRate(const f32 rate);
        uRagdoll::RIGID_BODY_INFO* getParent();
        uRagdoll::RIGID_BODY_INFO* getChild();
        uRagdoll::RIGID_BODY_INFO* getSibling();
        void setRagdollConstraintPriority(const u32 priority);
        u32 getRagdollConstraintPriority() const;
        s32 getAttachedJointNo() const;
    private:
        s32 mIndex;  // offset: 0x8
        u32 mStatus;  // offset: 0xc
        nPhysics::RigidBody* mInstance;  // offset: 0x10
        uCnsRagdoll mConstraint;  // offset: 0x20
        rRagdoll* mRagdollResource;  // offset: 0x140
        rRigidBody* mRigidBodyResource;  // offset: 0x148
        uRagdoll* mAttachedUnit;  // offset: 0x150
        f32 mOriginalMass;  // offset: 0x158
        s32 mAttachedJointNo;  // offset: 0x15c
        uRagdoll::RIGID_BODY_INFO* mParent;  // offset: 0x160
        uRagdoll::RIGID_BODY_INFO* mChild;  // offset: 0x168
        uRagdoll::RIGID_BODY_INFO* mSibling;  // offset: 0x170
        nPhysics::Constraint::ConeTwist* mLockConstraint;  // offset: 0x178
    public:
        static MyDTI DTI;
    };
public:
    class JOINT_INFO : public MtObject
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
        JOINT_INFO();
        virtual ~JOINT_INFO();
        void enable();
        void disable();
        bool isEnable() const;
        void setEnable(const bool);
        u8 getJointNo();
        void setJointNo(const u8);
        void setMaxSwingTorque(const f32 torque);
        f32 getMaxSwingTorque() const;
        void setMaxCorrectTorque(const f32 torque);
        f32 getMaxCorrectTorque() const;
        void setMaxTwistTorque(const f32 torque);
        f32 getMaxTwistTorque() const;
        void setSpringPower(const f32 power);
        f32 getSpringPower() const;
        void setDampingPower(const f32 power);
        f32 getDampingPower() const;
        const uRagdoll::JOINT_INFO& operator=(const uRagdoll::JOINT_INFO& info);
    public:
        u32 mParentJointIndex : 8;  // offset: 0x8
        u32 mChildJointIndex : 8;  // offset: 0x8
        u32 mJointNo : 8;  // offset: 0x8
        u32 mEnable : 1;  // offset: 0x8
        u32 Reserve : 7;  // offset: 0x8
        nPhysics::Constraint::BallJoint* mBallJoint;  // offset: 0x10
        nPhysics::Constraint::Muscle* mMuscle;  // offset: 0x18
        f32 mMaxSwingTorque;  // offset: 0x20
        f32 mMaxTwistTorque;  // offset: 0x24
        f32 mMaxCorrectTorque;  // offset: 0x28
        f32 mSpringPower;  // offset: 0x2c
        f32 mDampingPower;  // offset: 0x30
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
    uRagdoll();
    virtual ~uRagdoll();
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    virtual void kill();  // vtable slot 16
    u32 getNumJoint() const;
    void setNumJoint(const u32);
    bool setRagdollResource(rRagdoll* resource, const f32 scale);
    rRagdoll* getRagdollResource();
protected:
    void clearRagdollResource();
public:
    void set(uModel*, rRagdoll*);
    void sleep();
    void clearResource();
    void setConstraintOffset(const MtVector3& offset);
    MtMatrix getJointMatrix(s32 rigid_body_no);
    f32 getBlendRate(const u32) const;
    void setBlendRateIndex(const f32, const u32);
    void setBlendRate(const f32 rate);
    void moveConstraint();
    RIGID_BODY_INFO* getRigidBodyInfo(const u32 index);
    RIGID_BODY_INFO* getRigidBodyInfoFromJointNo(const s32 joint_no);
    void setRigidBodyInfo(RIGID_BODY_INFO* rigid_body_info, const u32 index);
    void enableRigidBody();
    void disableRigidBody();
private:
    void add_state(const STATE state);
    void remove_state(const STATE state);
    bool check_state(const STATE state) const;
public:
    void enableMotionConstraint();
    void disableMotionConstraint();
    bool isMotionConstraint() const;
    void enableRagdoll();
    void disableRagdoll();
    bool isActive() const;
    void enableMarionette();
    void disableMarionette();
    bool isMarionette() const;
    void fixMotion();
    void unfixMotion();
    bool isFixedMotion() const;
    void enableFollowMotion();
    void disableFollowMotion();
    void followMotion(const bool);
    bool isFollowMotion() const;
    void enableMotionPosture();
    void disableMotionPosture();
    bool isMotionPosture() const;
    void enablePreserveVelocity();
    void disablePreserveVelocity();
    bool isPreserveVelocity() const;
    void enableUpdateWorldMatrix();
    void disableUpdateWorldMatrix();
    bool isUpdateWorldMatrix() const;
    bool isDelayMotion() const;
    void enableJoint(const s32 joint_no);
    void disableJoint(const s32 joint_no);
    void inheritMotion();
    void transition();
    void enableRagdollConstraint();
    void disableRagdollConstraint();
    void setConstraintPriorityForModelJointUpdate(const u32 priority);
    u32 getConstraintPriorityForModelJointUpdate() const;
    void setMaxSwingTorque(const f32 torque);
    f32 getMaxSwingTorque() const;
    void setMaxCorrectTorque(const f32 torque);
    f32 getMaxCorrectTorque() const;
    void setMaxTwistTorque(const f32 torque);
    f32 getMaxTwistTorque() const;
    void setMaxSwingTorqueFromIndex(const u32 index, const f32 torque);
    f32 getMaxSwingTorqueFromIndex(const u32 index) const;
    void setMaxCorrectTorqueFromIndex(const u32 index, const f32 torque);
    f32 getMaxCorrectTorqueFromIndex(const u32 index) const;
    void setMaxTwistTorqueFromIndex(const u32 index, const f32 torque);
    f32 getMaxTwistTorqueFromIndex(const u32 index) const;
    void setSpringPower(const f32 power);
    f32 getSpringPower() const;
    void setDampingPower(const f32 power);
    f32 getDampingPower() const;
    bool changeJoint(const u32 group);
    u32 getCurrentJointGroup();
protected:
    void setRagdollResourceForUI(rRagdoll*);
    void changeJointForUI(const u32);
private:
    void processJointSoundCallback();
public:
    void setJointSoundResource(rSoundPhysicsJoint* resource, void* callback_function, void* callback_argument);
    rSoundPhysicsJoint* getJointSoundResource() const;
protected:
    void clearJointSoundResource();
private:
    JOINT_INFO* getJointInfo(const u32 index);
    void setJointInfo(JOINT_INFO* joint_info, const u32 index);
private:
    rRagdoll* mRagdollResource;  // offset: 0x1d0
    RIGID_BODY_INFO* mRigidBodyInfo;  // offset: 0x1d8
    JOINT_INFO* mJointInfo;  // offset: 0x1e0
    MtVector3 mConstraintOffset;  // offset: 0x1f0
    u32 mCurrentJointGroup;  // offset: 0x200
    u32 mInheritMotionFrame;  // offset: 0x204
    f32 mInterpolateRate;  // offset: 0x208
    cuSoundPhysicsJoint* mJointSound;  // offset: 0x210
    rSoundPhysicsJoint* mJointSoundResource;  // offset: 0x218
public:
    static MyDTI DTI;
};

inline void* uRagdoll::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uRagdoll::RIGID_BODY_INFO::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uRagdoll::RIGID_BODY_INFO::RIGID_BODY_INFO() {
    this->mIndex = -1;
    this->mStatus = 0;
    this->mInstance = nullptr;
    this->mLockConstraint = nullptr;
    this->mParent = nullptr;
    this->mRigidBodyResource = nullptr;
    this->mRagdollResource = nullptr;
}

inline void* uRagdoll::JOINT_INFO::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uRagdoll::JOINT_INFO::JOINT_INFO() {
    this->mMuscle = nullptr;
    this->mBallJoint = nullptr;
    this->mMaxSwingTorque = 200.0f;
    this->mMaxTwistTorque = 200.0f;
    this->mMaxCorrectTorque = 200.0f;
    this->mSpringPower = 0.15f;
    this->mDampingPower = -0.1f;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"
#include "rRagdoll.h"

inline void uRagdoll::add_state(const uRagdoll::STATE state) {
    // unproven
    mStatus |= 1u << state;
}

inline bool uRagdoll::check_state(const uRagdoll::STATE state) const {
    // unproven
    return (mStatus & (1u << state)) != 0;
}

inline void uRagdoll::disableMarionette() {
    remove_state(STATE_MARIONETTE);
}

inline void uRagdoll::disableRagdoll() {
    remove_state(STATE_ACTIVE);
}

inline void uRagdoll::enableMarionette() {
    reset_motion_velocity(); add_state(STATE_MARIONETTE);
}

inline void uRagdoll::enableRagdoll() {
    add_state(STATE_ACTIVE);
}

inline void uRagdoll::fixMotion() {
    reset_motion_velocity(); add_state(STATE_FIX_MOTION);
}

inline u32 uRagdoll::getNumJoint() const {
    if (mRagdollResource != nullptr) {
        return mRagdollResource->getNumJoint();
    }
    return 0;
}

inline bool uRagdoll::isActive() const {
    return check_state(STATE_ACTIVE);
}

inline bool uRagdoll::isUpdateWorldMatrix() const {
    return !check_state(STATE_DISABLE_UPDATE_WORLD_MATRIX);
}

inline void uRagdoll::remove_state(const uRagdoll::STATE state) {
    // unproven
    mStatus &= ~(1u << state);
}

inline void uRagdoll::setBlendRate(const f32 rate) {
    for (u32 i = 0; i < getNumRigidBody(); i++) {
        mRigidBodyInfo[i].setBlendRate(rate);
    }
}

inline void uRagdoll::unfixMotion() {
    remove_state(STATE_FIX_MOTION);
}

inline u8 uRagdoll::JOINT_INFO::getJointNo() {
    return mJointNo;
}

inline void uRagdoll::RIGID_BODY_INFO::disableRagdollConstraint() {
    mConstraint.setEnable(false);
}

inline void uRagdoll::RIGID_BODY_INFO::enableRagdollConstraint() {
    mConstraint.setEnable(true);
}

inline void cuSoundPhysicsJoint::operator delete(void* address) {
    ::MtMemoryAllocator::getAllocator(::uRagdoll::DTI)->memFree(address);
}

inline void* uRagdoll::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uRagdoll::DTI)->memAlloc(sz, align, ::uRagdoll::DTI.::MtDTI::mID);
}

inline void uRagdoll::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uRagdoll::DTI)->memFree(p_addr);
}

inline void* uRagdoll::RIGID_BODY_INFO::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uRagdoll::RIGID_BODY_INFO::DTI)->memAlloc(sz, align, ::uRagdoll::RIGID_BODY_INFO::DTI.::MtDTI::mID);
}

inline void uRagdoll::RIGID_BODY_INFO::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uRagdoll::RIGID_BODY_INFO::DTI)->memFree(p_addr);
}

inline void* uRagdoll::JOINT_INFO::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uRagdoll::JOINT_INFO::DTI)->memAlloc(sz, align, ::uRagdoll::JOINT_INFO::DTI.::MtDTI::mID);
}

inline void uRagdoll::JOINT_INFO::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uRagdoll::JOINT_INFO::DTI)->memFree(p_addr);
}
