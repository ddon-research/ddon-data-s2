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
#include "nPhysicsConstraintObject.h"
#include "nPhysicsMathMatrix.h"
#include "nPhysicsMathMatrix3.h"
#include "nPhysicsMathQuaternion.h"
#include "nPhysicsMathVector3.h"
#include "nPhysicsRigidBody.h"
#include "nPhysicsSystem.h"
#include "rRagdoll.h"
#include "rSoundPhysicsJoint.h"
#include "uCnsRagdoll.h"
#include "uModel.h"
#include "uRigidBody.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cuSoundPhysicsJoint::~cuSoundPhysicsJoint() {
}

const MtDTI& uRagdoll::getDTI() const {
    return uRagdoll::DTI;
}

uRagdoll::uRagdoll() {
    // Approximate from the ELF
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

__attribute__((weak)) void uRagdoll::move() {
    DDON_STUB("uRagdoll::move")
    /* stub */
}

void uRagdoll::moveAfter() {
    // Approximate from the ELF
    if (mRagdollResource != nullptr) {
        if ((mStatus & 544u) == 32) {
            mStatus = mStatus | 1024u;
            if (getNumRigidBody() != 0) {
                for (unsigned int i0_3 = 0;;) {
                    mRigidBodyInfo[i0_3].mConstraint.mEnable = true;
                    if ((i0_3 + 1u) < getNumRigidBody()) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
            mModelUnit->updateWorldMatrix();
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 201) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 201)) & 251;
            if (getNumRigidBody() != 0) {
                for (unsigned int i2_3 = 0;;) {
                    mRigidBodyInfo[i2_3].mConstraint.mEnable = false;
                    if ((i2_3 + 1u) < getNumRigidBody()) {
                        i2_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 201) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 201)) & 223;
    }
}

void uRagdoll::kill() {
    // Approximate from the ELF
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

__attribute__((weak)) bool uRagdoll::setRagdollResource(rRagdoll* resource, const f32 scale) {
    DDON_STUB("uRagdoll::setRagdollResource")
    return {};
}

__attribute__((weak)) void uRagdoll::clearRagdollResource() {
    DDON_STUB("uRagdoll::clearRagdollResource")
    /* stub */
}

__attribute__((weak)) MtMatrix uRagdoll::getJointMatrix(s32 rigid_body_no) {
    DDON_STUB("uRagdoll::getJointMatrix")
    __builtin_unreachable();
}

void uRagdoll::setConstraintPriorityForModelJointUpdate(const u32 priority) {
    // Approximate from the ELF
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

__attribute__((weak)) bool uRagdoll::changeJoint(const u32 group) {
    DDON_STUB("uRagdoll::changeJoint")
    return {};
}

__attribute__((weak)) void uRagdoll::processJointSoundCallback() {
    DDON_STUB("uRagdoll::processJointSoundCallback")
    /* stub */
}

__attribute__((weak)) void uRagdoll::setJointSoundResource(rSoundPhysicsJoint* resource, void* callback_function, void* callback_argument) {
    DDON_STUB("uRagdoll::setJointSoundResource")
    /* stub */
}

inline uRagdoll::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uRagdoll::MyDTI uRagdoll::DTI("uRagdoll", &::uRigidBody::DTI, 544ul, 0u, 0u);

MtObject* uRagdoll::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) uRagdoll;
}

__attribute__((weak)) void uRagdoll::RIGID_BODY_INFO::initialize() {
    DDON_STUB("uRagdoll::RIGID_BODY_INFO::initialize")
    /* stub */
}

__attribute__((weak)) void uRagdoll::RIGID_BODY_INFO::updateLockConstraint(const MtVector3& position, const MtQuaternion& rotation, const MtVector3& linear_velocity, const MtVector3& angular_velocity) {
    DDON_STUB("uRagdoll::RIGID_BODY_INFO::updateLockConstraint")
    /* stub */
}

const MtDTI& uRagdoll::RIGID_BODY_INFO::getDTI() const {
    return uRagdoll::RIGID_BODY_INFO::DTI;
}

uRagdoll::RIGID_BODY_INFO::~RIGID_BODY_INFO() {
    (nPhysics::System::mInstance)->nPhysics::System::removeConstraint(static_cast<nPhysics::Constraint::Object*>(mLockConstraint));
    mConstraint.uCnsRagdoll::remove();
}

void uRagdoll::RIGID_BODY_INFO::setBlendRate(const f32 rate) {
    mConstraint.mBlend = rate;
}

inline uRagdoll::RIGID_BODY_INFO::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uRagdoll::RIGID_BODY_INFO::MyDTI uRagdoll::RIGID_BODY_INFO::DTI("uRagdoll::RIGID_BODY_INFO", &::MtObject::DTI, 384ul, 0u, 0u);

MtObject* uRagdoll::RIGID_BODY_INFO::MyDTI::newInstance() const {
    return new (16u) uRagdoll::RIGID_BODY_INFO;
}

const MtDTI& uRagdoll::JOINT_INFO::getDTI() const {
    return uRagdoll::JOINT_INFO::DTI;
}

uRagdoll::JOINT_INFO::~JOINT_INFO() {
    DDON_STUB("uRagdoll::JOINT_INFO::~JOINT_INFO")
    /* stub */
}

inline uRagdoll::JOINT_INFO::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uRagdoll::JOINT_INFO::MyDTI uRagdoll::JOINT_INFO::DTI("uRagdoll::JOINT_INFO", &::MtObject::DTI, 56ul, 0u, 0u);

MtObject* uRagdoll::JOINT_INFO::MyDTI::newInstance() const {
    return new (16u) uRagdoll::JOINT_INFO;
}

