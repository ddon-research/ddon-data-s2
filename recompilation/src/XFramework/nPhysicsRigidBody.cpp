// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "nPhysicsRigidBody.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "nPhysicsBase.h"
#include "nPhysicsCommand.h"
#include "nPhysicsConstant.h"
#include "nPhysicsInertiaTensor.h"
#include "nPhysicsList.h"
#include "nPhysicsMass.h"
#include "nPhysicsMathMatrix3.h"
#include "nPhysicsPower.h"
#include "nPhysicsShapes.h"
#include "nPhysicsStruct.h"
#include "nPhysicsSystem.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nPhysics::RigidBody::getDTI() const {
    return nPhysics::RigidBody::DTI;
}

void* nPhysics::RigidBody::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nPhysics::RigidBody::DTI)->memAlloc(sz, align, ::nPhysics::RigidBody::DTI.mID);
}

void nPhysics::RigidBody::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nPhysics::RigidBody::DTI)->memFree(p_addr);
}

nPhysics::RigidBody::RigidBody() {
    mCollisionInformation = nullptr;
    mStatus = nullptr;
    mInformation = nullptr;
    mPower = nullptr;
    mTransformedShapes = nullptr;
    mShapes = nullptr;
    mInterpolationData = nullptr;
    mNextData = nullptr;
    mPreviousData = nullptr;
    mCurrentData = nullptr;
}

nPhysics::RigidBody::~RigidBody() {
    DDON_STUB("nPhysics::RigidBody::~RigidBody")
    /* stub */
}

MtVector3 nPhysics::RigidBody::getPosition() const {
    return mInterpolationData->Position;
}

MtQuaternion nPhysics::RigidBody::getRotation() const {
    return reinterpret_cast<const MtQuaternion&>(mInterpolationData->Rotation);
}

MtVector3 nPhysics::RigidBody::getLinearVelocity() const {
    const MtVector3 t0 = mInterpolationData->LinearVelocity;
    return MtVector3(nPhysics::System::mInstance->mRealStepPerSecond * t0.x, nPhysics::System::mInstance->mRealStepPerSecond * t0.y, nPhysics::System::mInstance->mRealStepPerSecond * t0.z);
}

void nPhysics::RigidBody::setLinearVelocity(const MtVector3& velocity) {
    mInterpolationData->LinearVelocity = velocity * nPhysics::System::mInstance->mStepTime;
    nPhysics::Command::SET_LINEAR_VELOCITY command;
    command.ID = mID;
    nPhysics::System::mInstance->send_command(&command, sizeof(command));
}

MtVector3 nPhysics::RigidBody::getAngularVelocity() const {
    const MtVector3 t0 = mInterpolationData->AngularVelocity;
    return MtVector3(nPhysics::System::mInstance->mRealStepPerSecond * t0.x, nPhysics::System::mInstance->mRealStepPerSecond * t0.y, nPhysics::System::mInstance->mRealStepPerSecond * t0.z);
}

void nPhysics::RigidBody::setPosture(const MtVector3& position, const MtQuaternion& rotation, const MtVector3& linear_velocity, const MtVector3& angular_velocity) {
    mInterpolationData->Position = position;
    mInterpolationData->Rotation = rotation;
    mInterpolationData->LinearVelocity = linear_velocity * nPhysics::System::mInstance->mStepTime;
    mInterpolationData->AngularVelocity = angular_velocity * nPhysics::System::mInstance->mStepTime;
    nPhysics::Command::SET_POSTURE command;
    command.ID = mID;
    nPhysics::System::mInstance->send_command(&command, sizeof(command));
}

void nPhysics::RigidBody::addForcePrivate(const MtVector4& force) {
    mPower->add_force(nPhysics::Math::Vector4(force));
}

void nPhysics::RigidBody::addTorquePrivate(const MtVector4& torque) {
    mPower->add_torque(nPhysics::Math::Vector4(torque));
}

__attribute__((weak)) void nPhysics::RigidBody::sleepSystem() {
    DDON_STUB("nPhysics::RigidBody::sleepSystem")
    /* stub */
}

__attribute__((weak)) void nPhysics::RigidBody::wakeupSystem() {
    DDON_STUB("nPhysics::RigidBody::wakeupSystem")
    /* stub */
}

void nPhysics::RigidBody::addForce(const MtVector3& force, const MtVector3& position, const f32 time) {
    if (mStatus->CurrentStatus & 0x81c010) {
        return;
    }
    nPhysics::Command::ADD_POSITION_FORCE command;
    command.ID = mID;
    nPhysics::System* t0 = nPhysics::System::mInstance;
    command.Force.x = force.x * t0->mStepTime;
    command.Force.y = force.y * t0->mStepTime;
    command.Force.z = force.z * t0->mStepTime;
    command.Time = time * t0->mRealStepPerSecond;
    command.Position.x = position.x;
    command.Position.y = position.y;
    command.Position.z = position.z;
    t0->send_command(&command, sizeof(command));
}

void nPhysics::RigidBody::addTorque(const MtVector3& torque, const f32 time) {
    if (mStatus->CurrentStatus & 0x81c010) {
        return;
    }
    nPhysics::Command::ADD_TORQUE command;
    command.ID = mID;
    nPhysics::System* t0 = nPhysics::System::mInstance;
    command.Torque.x = torque.x * t0->mStepTime;
    command.Torque.y = torque.y * t0->mStepTime;
    command.Torque.z = torque.z * t0->mStepTime;
    command.Time = time * t0->mRealStepPerSecond;
    t0->send_command(&command, sizeof(command));
}

MtVector3 nPhysics::RigidBody::getVelocityOfPosition(const MtVector3& position) const {
    return mInterpolationData->LinearVelocity * nPhysics::System::mInstance->mRealStepPerSecond + (mInterpolationData->AngularVelocity * nPhysics::System::mInstance->mRealStepPerSecond).cross(position);
}

__attribute__((weak)) void nPhysics::RigidBody::initialize(const nPhysics::RigidBody::INITIALIZER& initializer) {
    DDON_STUB("nPhysics::RigidBody::initialize")
    /* stub */
}

void nPhysics::RigidBody::clear() {
    mCollisionInformation->PrimaryFilter = 0xffffffffu;
    mCollisionInformation->SecondaryFilter = 0xffffffffu;
    mCollisionInformation->PrimaryAttribute = 0xffffffffu;
    mCollisionInformation->SecondaryAttribute = 0xffffffffu;
    mCollisionInformation->ID = 0;
    mCollisionInformation->Bit = 0;
    mCollisionInformation->Group = mID;
    mCollisionInformation->reserve = 0;
    mCurrentData->Position = MtVector3::Zero;
    mCurrentData->Rotation = MtQuaternion::Identity;
    mCurrentData->LinearVelocity = MtVector3::Zero;
    mCurrentData->AngularVelocity = MtVector3::Zero;
    *mPreviousData = *mCurrentData;
    *mInterpolationData = *mCurrentData;
    mStatus->clear();
    mInformation->VelocityParameter.setZ(1.0f);
    mInformation->VelocityParameter.setW(1.0f);
    mInformation->VelocityParameter.setX(nPhysics::Constant::DEFAULT_MAX_LINEAR_VELOCITY * nPhysics::System::mInstance->mStepTime);
    mInformation->VelocityParameter.setY(nPhysics::Constant::DEFAULT_MAX_ANGULAR_VELOCITY * nPhysics::System::mInstance->mStepTime);
    mInformation->clear_aggressive_sleep_count();
    mInformation->Parameter.setZ(1.6f);
    mInformation->Parameter.setX(0.0f);
    mInformation->Parameter.setY(2.0f);
    mStatusListener2 = nullptr;
    mCollisionListener2 = nullptr;
    mCollisionListener = nullptr;
    mCollideFunction = nullptr;
    mContactFunction = nullptr;
    mSeparateFunction = nullptr;
    mStatusListener = nullptr;
    mSleepFunction = nullptr;
    mWakeupFunction = nullptr;
    mInertiaTensor = MtMatrix::Zero;
    mMass = 0.0f;
    mOriginalMass = 0.0f;
    mUserData = 0;
    mShapes->NumShape = 0;
    mShapes->ScrollType = 0x7fffffffu;
    mShapes->ScrollFilter = 0x3fffffffu;
    clearVelocity();
}

__attribute__((weak)) void nPhysics::RigidBody::sleep() {
    DDON_STUB("nPhysics::RigidBody::sleep")
    /* stub */
}

__attribute__((weak)) void nPhysics::RigidBody::wakeup() {
    DDON_STUB("nPhysics::RigidBody::wakeup")
    /* stub */
}

void nPhysics::RigidBody::destroy() {
    nPhysics::RIGID_BODY_STATUS* t0 = mStatus;
    if ((t0->CurrentStatus & 0x800000u) != 0) {
        if ((t0->Status & 0x800000u) != 0) {
            t0->AddState = t0->AddState & 0xFF7FFFFFu;
            t0->RemoveState = t0->RemoveState | 0x800000u;
            t0->CurrentStatus = t0->CurrentStatus & 0xFF7FFFFFu;
            (::nPhysics::System::mInstance)->::nPhysics::System::enable_rigid_body(this);
        }
    }
    (::nPhysics::System::mInstance)->::nPhysics::System::removeRigidBody(this);
}

void nPhysics::RigidBody::enable() {
    nPhysics::RIGID_BODY_STATUS* t0 = mStatus;
    if ((t0->CurrentStatus & 0x800000u) == 0) {
        return;
    }
    if ((t0->Status & 0x800000u) == 0) {
        return;
    }
    t0->AddState = t0->AddState & 0xFF7FFFFFu;
    t0->RemoveState = t0->RemoveState | 0x800000u;
    t0->CurrentStatus = t0->CurrentStatus & 0xFF7FFFFFu;
    (::nPhysics::System::mInstance)->::nPhysics::System::enable_rigid_body(this);
}

void nPhysics::RigidBody::disable() {
    nPhysics::RIGID_BODY_STATUS* t0 = mStatus;
    if ((t0->CurrentStatus & 0x800000u) != 0) {
        return;
    }
    if ((t0->Status & 0x800000u) == 0) {
        t0->AddState = t0->AddState | 0x800000u;
        t0->RemoveState = t0->RemoveState & 0xFF7FFFFFu;
        t0->CurrentStatus = t0->CurrentStatus | 0x800000u;
        (::nPhysics::System::mInstance)->::nPhysics::System::disable_rigid_body(this);
    }
}

void nPhysics::RigidBody::setID(const u32 id) {
    mID = id;
    mCurrentData = &nPhysics::System::mInstance->mCurrentRigidBodyData[id];
    mPreviousData = &nPhysics::System::mInstance->mPreservedRigidBodyData[id * 2];
    mNextData = &nPhysics::System::mInstance->mPreservedRigidBodyData[(id * 2) + 1ul];
    mInterpolationData = &nPhysics::System::mInstance->mInterpolationRigidBodyData[id];
    mShapes = &nPhysics::System::mInstance->mRigidBodyShapes[id];
    mTransformedShapes = &nPhysics::System::mInstance->mTransformedRigidBodyShapes[id];
    mPower = &nPhysics::System::mInstance->mRigidBodyPower[id];
    mInformation = &nPhysics::System::mInstance->mRigidBodyInformation[id];
    mStatus = &nPhysics::System::mInstance->mRigidBodyStatus[id];
    mCollisionInformation = &nPhysics::System::mInstance->mCollisionInformation[id];
}

inline nPhysics::RigidBody::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nPhysics::RigidBody::MyDTI nPhysics::RigidBody::DTI("nPhysics::RigidBody", &::nPhysics::Base::DTI, 336ul, 0u, 0u);

MtObject* nPhysics::RigidBody::MyDTI::newInstance() const {
    return new (16u) ::nPhysics::RigidBody;
}

inline void nPhysics::RigidBody::clearVelocity() {
    mCurrentData->LinearVelocity = MtVector3::Zero;
    mPreviousData->LinearVelocity = MtVector3::Zero;
    mCurrentData->AngularVelocity = MtVector3::Zero;
    mPreviousData->AngularVelocity = MtVector3::Zero;
}

inline void* nPhysics::RigidBody::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nPhysics::RigidBody::DTI)->memAlloc(sz, align, ::nPhysics::RigidBody::DTI.::MtDTI::getID());
}

