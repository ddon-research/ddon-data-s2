// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <ymath.h>
#include "uRagdoll.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProfiler.h"
#include "cResource.h"
#include "cSoundPhysicsJoint.h"
#include "nPhysicsConstraintBallJoint.h"
#include "nPhysicsConstraintConeTwist.h"
#include "nPhysicsConstraintHinge.h"
#include "nPhysicsConstraintMuscle.h"
#include "nPhysicsConstraintObject.h"
#include "nPhysicsMathMatrix.h"
#include "nPhysicsMathMatrix3.h"
#include "nPhysicsMathQuaternion.h"
#include "nPhysicsMathVector3.h"
#include "nPhysicsRigidBody.h"
#include "nPhysicsSystem.h"
#include "rRagdoll.h"
#include "rRigidBody.h"
#include "rSoundPhysicsJoint.h"
#include "uCnsRagdoll.h"
#include "uModel.h"
#include "uRigidBody.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uRagdoll::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uRagdoll::MyDTI uRagdoll::DTI("uRagdoll", &::uRigidBody::DTI, 544ul, 0u, 0u);

inline uRagdoll::RIGID_BODY_INFO::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uRagdoll::RIGID_BODY_INFO::MyDTI uRagdoll::RIGID_BODY_INFO::DTI("uRagdoll::RIGID_BODY_INFO", &::MtObject::DTI, 384ul, 0u, 0u);

inline uRagdoll::JOINT_INFO::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uRagdoll::JOINT_INFO::MyDTI uRagdoll::JOINT_INFO::DTI("uRagdoll::JOINT_INFO", &::MtObject::DTI, 56ul, 0u, 0u);

MtObject* uRagdoll::MyDTI::newInstance() const {
    return new (16u) uRagdoll;
}

uRagdoll::uRagdoll() {
    mModelUnit = nullptr;
    mInheritMotionFrame = 0;
    mJointInfo = nullptr;
    mRigidBodyInfo = nullptr;
    mRagdollResource = nullptr;
    mStatus = 32;
    mConstraintOffset.x = MtVector3::Zero.x;
    mConstraintOffset.y = MtVector3::Zero.y;
    mConstraintOffset.z = MtVector3::Zero.z;
    mConstraintOffset.pad_ = 0.0f;
    mJointSoundResource = nullptr;
    mJointSound = nullptr;
}

uRagdoll::~uRagdoll() {
    clearRagdollResource();
    mModelUnit = nullptr;
}

bool uRagdoll::setRagdollResource(rRagdoll* resource, const f32 scale) {
    clearRagdollResource();
    MtAllocator* allocator = MtMemoryAllocator::getAllocator(DTI);
    if (mModelUnit == nullptr || resource == nullptr) {
        return false;
    }
    mRagdollResource = resource;
    resource->addRef();
    if (!setRigidBodyResource(mRagdollResource, scale)) {
        clearRagdollResource();
        return false;
    }
    mRigidBodyInfo = new (16u) RIGID_BODY_INFO[getNumRigidBody()];
    for (u32 i = 0; i < getNumRigidBody(); i++) {
        const rRagdoll::RIGID_BODY* rigid_body = mRagdollResource->getRigidBody(i);
        i[mRigidBodyInfo].mRagdollResource = mRagdollResource;
        mRigidBodyInfo[i].mRigidBodyResource = mRagdollResource;
        mRigidBodyInfo[i].mIndex = i;
        mRigidBodyInfo[i].mAttachedUnit = this;
        mRigidBodyInfo[i].mAttachedJointNo = mRagdollResource->rRigidBody::getRigidBody(i).JointNo;
        mRigidBodyInfo[i].mParent = &mRigidBodyInfo[rigid_body->Parent];
        mRigidBodyInfo[i].mChild = &mRigidBodyInfo[rigid_body->Child];
        mRigidBodyInfo[i].mSibling = &mRigidBodyInfo[rigid_body->Sibling];
        mRigidBodyInfo[i].initialize();
    }
    mJointInfo = new (16u) JOINT_INFO[mRagdollResource->getNumJoint()];
    mCurrentJointGroup = -1;
    if (!changeJoint(0)) {
        clearRagdollResource();
        return false;
    }
    MtMatrix world_matrix = mModelUnit->getWorldMatrix(-1);
    for (u32 i = 0; i < mRagdollResource->getNumJoint(); i++) {
        const rRagdoll::JOINT* joint = mRagdollResource->getJoint(i);
        const s32 parent_joint_no = static_cast<u8>(mRagdollResource->rRigidBody::getRigidBody(joint->ParentIndex).JointNo);
        const s32 child_joint_no = static_cast<u8>(mRagdollResource->rRigidBody::getRigidBody(joint->ChildIndex).JointNo);
        mJointInfo[i].mParentJointIndex = mModelUnit->mJointTable[parent_joint_no];
        mJointInfo[i].mChildJointIndex = mModelUnit->mJointTable[child_joint_no];
        mJointInfo[i].mJointNo = child_joint_no;
    }
    return true;
}

void uRagdoll::clearRagdollResource() {
    clearJointSoundResource();
    clearRigidBodySoundResource();
    if (mRagdollResource != nullptr) {
        mRagdollResource->release();
        mRagdollResource = nullptr;
    }
    if (mRigidBodyInfo != nullptr) {
        delete[] mRigidBodyInfo;
        mRigidBodyInfo = nullptr;
    }
    if (mJointInfo != nullptr) {
        delete[] mJointInfo;
        mJointInfo = nullptr;
    }
    uRigidBody::clearRigidBodyResource();
}

void uRagdoll::RIGID_BODY_INFO::initialize() {
    mInstance = mAttachedUnit->getRigidBody(mIndex);
    mOriginalMass = mRigidBodyResource->getRigidBody(mIndex).Mass;
    if (mRagdollResource->getRigidBody(mIndex)->isRoot()) {
        mConstraint.setPri(0);
        mStatus |= 1 << STATE_ROOT;
    } else {
        mConstraint.setPri(1);
    }
    mStatus |= 1 << STATE_ALTERABLE;
    const s32 joint_no = mRigidBodyResource->getRigidBody(mIndex).JointNo;
    mConstraint.setModel(mAttachedUnit->mModelUnit);
    mConstraint.setJoint(joint_no);
    mConstraint.setBlend(1.0f, 1.0f);
    mConstraint.mpRagdoll = mAttachedUnit;
    mConstraint.mRigidBodyNo = mIndex;
    mConstraint.setEnable(false);
}

__attribute__((weak)) bool uRagdoll::changeJoint(const u32 group) {
    DDON_STUB("uRagdoll::changeJoint")
    return {};
}

void uRagdoll::setJointSoundResource(rSoundPhysicsJoint* resource, void* callback_function, void* callback_argument) {
    if (resource != nullptr) {
        resource->addRef();
    }
    clearJointSoundResource();
    mJointSoundResource = resource;
    if (resource != nullptr) {
        resource->addRef();
        mJointSound = new cuSoundPhysicsJoint();
        mJointSound->setResource(mJointSoundResource);
        mJointSound->setRequestCallback(callback_function, callback_argument);
        nPhysics::System::getInstance()->addStepEndCallback(this, static_cast<MT_MFUNC>(&uRagdoll::processJointSoundCallback));
        resource->release();
    }
}

void uRagdoll::processJointSoundCallback() {
    if (mJointSoundResource != nullptr) {
        for (u32 i = 0; i < getNumJoint(); i++) {
            MtVector3 joint_position = MtVector3(mModelUnit->getWorldMatrix(mJointInfo[i].getJointNo()).m[3]);
            const nPhysics::RigidBody* rigid_body[2] = {mJointInfo[i].mBallJoint->getRigidBody(0), mJointInfo[i].mBallJoint->getRigidBody(1)};
            MtVector3 velocity = rigid_body[1]->getAngularVelocity() - rigid_body[0]->getAngularVelocity();
            f32 speed = velocity.length();
            mJointSound->requestSe(speed, mModelUnit, mJointInfo[i].getJointNo(), reinterpret_cast<uintptr>(&mJointInfo[i]));
        }
    }
}

__attribute__((weak)) void uRagdoll::move() {
    DDON_STUB("uRagdoll::move")
    /* stub */
}

void uRagdoll::RIGID_BODY_INFO::updateLockConstraint(const MtVector3& position, const MtQuaternion& rotation, const MtVector3& linear_velocity, const MtVector3& angular_velocity) {
    if (mLockConstraint == nullptr) {
        nPhysics::System::getInstance()->lockCreateEntity();
        mLockConstraint = static_cast<nPhysics::Constraint::ConeTwist*>(nPhysics::System::getInstance()->createConstraint(nPhysics::Constraint::ConeTwist::DTI));
        nPhysics::System::getInstance()->unlockCreateEntity();
        if (mLockConstraint == nullptr) {
            return;
        }
        nPhysics::Constraint::ConeTwist::INITIALIZER initializer;
        initializer.RigidBody[0] = mInstance;
        initializer.SpringPower = 0.05f;
        mLockConstraint->initialize(initializer);
        mLockConstraint->setLocalPosition1(MtVector3::Zero);
    }
    mLockConstraint->setAdditionalRelativeVelocity(linear_velocity, angular_velocity);
    mLockConstraint->updatePosition(position);
    mLockConstraint->updateRotation(rotation);
}

void uRagdoll::moveAfter() {
    if (mRagdollResource == nullptr) {
        return;
    }
    if (isActive() && isUpdateWorldMatrix()) {
        enableRagdollConstraint();
        mModelUnit->updateWorldMatrix();
        disableRagdollConstraint();
    }
    remove_state(STATE_TRANSITION_MOMENT);
}

void uRagdoll::kill() {
    (nPhysics::System::mInstance)->nPhysics::System::removeStepEndCallback(static_cast<MtObject*>(this), static_cast<MT_MFUNC>(&::uRagdoll::processJointSoundCallback));
    if (getNumRigidBody() != 0) {
        for (unsigned int i0_3 = 0;;) {
            mRigidBodyInfo[i0_3].mConstraint.uCnsRagdoll::move();
            if ((i0_3 + 1u) < getNumRigidBody()) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    this->uRigidBody::kill();
}

__attribute__((weak)) MtMatrix uRagdoll::getJointMatrix(s32 rigid_body_no) {
    DDON_STUB("uRagdoll::getJointMatrix")
    __builtin_unreachable();
}

void uRagdoll::setConstraintPriorityForModelJointUpdate(const u32 priority) {
    if (getNumRigidBody() != 0) {
        for (unsigned int i0_3 = 0;;) {
            if ((mRigidBodyInfo[i0_3].mStatus & 1u) != 0) {
                (&mRigidBodyInfo[i0_3].mConstraint)->setPri(priority);
            } else {
                (&mRigidBodyInfo[i0_3].mConstraint)->setPri(priority + 1u);
            }
            if ((i0_3 + 1u) < getNumRigidBody()) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

MtObject* uRagdoll::RIGID_BODY_INFO::MyDTI::newInstance() const {
    return new (16u) uRagdoll::RIGID_BODY_INFO;
}

uRagdoll::RIGID_BODY_INFO::~RIGID_BODY_INFO() {
    (nPhysics::System::mInstance)->nPhysics::System::removeConstraint(static_cast<nPhysics::Constraint::Object*>(mLockConstraint));
    mConstraint.uCnsRagdoll::remove();
}

void uRagdoll::RIGID_BODY_INFO::setBlendRate(const f32 rate) {
    mConstraint.mBlend = rate;
}

MtObject* uRagdoll::JOINT_INFO::MyDTI::newInstance() const {
    return new (16u) uRagdoll::JOINT_INFO;
}

uRagdoll::JOINT_INFO::~JOINT_INFO() {
    (nPhysics::System::mInstance)->nPhysics::System::removeConstraint(static_cast<nPhysics::Constraint::Object*>(mBallJoint));
    (nPhysics::System::mInstance)->nPhysics::System::removeConstraint(static_cast<nPhysics::Constraint::Object*>(mMuscle));
}

const MtDTI& uRagdoll::getDTI() const {
    return uRagdoll::DTI;
}

const MtDTI& uRagdoll::RIGID_BODY_INFO::getDTI() const {
    return uRagdoll::RIGID_BODY_INFO::DTI;
}

const MtDTI& uRagdoll::JOINT_INFO::getDTI() const {
    return uRagdoll::JOINT_INFO::DTI;
}

cuSoundPhysicsJoint::~cuSoundPhysicsJoint() {
}

inline cuSoundPhysicsJoint::cuSoundPhysicsJoint() {
    // unproven
}

inline void* cuSoundPhysicsJoint::operator new(size_t size) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uRagdoll::DTI)->memAlloc(size, 16);
}

inline void uRagdoll::clearJointSoundResource() {
    nPhysics::System::getInstance()->removeStepEndCallback(this, static_cast<MT_MFUNC>(&uRagdoll::processJointSoundCallback));
    if (mJointSound != nullptr) {
        delete mJointSound;
        mJointSound = nullptr;
    }
    if (mJointSoundResource != nullptr) {
        mJointSoundResource->release();
        mJointSoundResource = nullptr;
    }
}

inline void uRagdoll::disableRagdollConstraint() {
    remove_state(STATE_ENABLE_RAGDOLL_CONSTRAINT);
    for (u32 i = 0; i < getNumRigidBody(); i++) {
        mRigidBodyInfo[i].disableRagdollConstraint();
    }
}

inline void uRagdoll::enableRagdollConstraint() {
    add_state(STATE_ENABLE_RAGDOLL_CONSTRAINT);
    for (u32 i = 0; i < getNumRigidBody(); i++) {
        mRigidBodyInfo[i].enableRagdollConstraint();
    }
}

inline void uRagdoll::JOINT_INFO::operator delete[](void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::uRagdoll::JOINT_INFO::DTI)->memFree(p_addr);
}

inline void* uRagdoll::JOINT_INFO::operator new[](size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(DTI)->memAlloc(sz, align, DTI.mID);
}

inline void uRagdoll::RIGID_BODY_INFO::operator delete[](void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::uRagdoll::RIGID_BODY_INFO::DTI)->memFree(p_addr);
}

inline void* uRagdoll::RIGID_BODY_INFO::operator new[](size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(DTI)->memAlloc(sz, align, DTI.mID);
}

