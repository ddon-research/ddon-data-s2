// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nPhysicsConstraintBallJoint.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "nPhysicsConstraintObject.h"
#include "nPhysicsMathMatrix3.h"
#include "nPhysicsMathVector3.h"
#include "nPhysicsStruct.h"
#include "nPhysicsSystem.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void nPhysics::Constraint::BallJoint::CalculateAxisAndError(nPhysics::CONSTRAINT& constraint, const nPhysics::RIGID_BODY_DATA& rigid_body1, const nPhysics::RIGID_BODY_DATA& rigid_body2, MtFloat4A& position_error, MtFloat4A& velocity_error) {
    const nPhysics::Math::Matrix3 transform1(rigid_body1.Rotation);
    const nPhysics::Math::Matrix3 transform2(rigid_body2.Rotation);
    const nPhysics::Math::Vector3 parameter1(constraint.Parameter[0].getX(), constraint.Parameter[0].getY(), constraint.Parameter[0].getZ());
    const nPhysics::Math::Vector3 world_relative_position1(
        transform1[0].getX() * parameter1.getX() + transform1[1].getX() * parameter1.getY() + transform1[2].getX() * parameter1.getZ(),
        transform1[0].getY() * parameter1.getX() + transform1[1].getY() * parameter1.getY() + transform1[2].getY() * parameter1.getZ(),
        transform1[0].getZ() * parameter1.getX() + transform1[1].getZ() * parameter1.getY() + transform1[2].getZ() * parameter1.getZ());
    const nPhysics::Math::Vector3 parameter2(constraint.Parameter[1].getX(), constraint.Parameter[1].getY(), constraint.Parameter[1].getZ());
    const nPhysics::Math::Vector3 world_relative_position2(
        transform2[0].getX() * parameter2.getX() + transform2[1].getX() * parameter2.getY() + transform2[2].getX() * parameter2.getZ(),
        transform2[0].getY() * parameter2.getX() + transform2[1].getY() * parameter2.getY() + transform2[2].getY() * parameter2.getZ(),
        transform2[0].getZ() * parameter2.getX() + transform2[1].getZ() * parameter2.getY() + transform2[2].getZ() * parameter2.getZ());
    const nPhysics::Math::Vector3 world_position1 = rigid_body1.Position + world_relative_position1;
    const nPhysics::Math::Vector3 world_position2 = rigid_body2.Position + world_relative_position2;
    constraint.Parameter[2] = world_relative_position1;
    constraint.Parameter[3] = world_relative_position2;
    const nPhysics::Math::Vector3 distance = world_position1 - world_position2;
    const nPhysics::Math::Vector3 relative_velocity = (rigid_body1.LinearVelocity - world_relative_position1.cross(rigid_body1.AngularVelocity))
        - (rigid_body2.LinearVelocity - world_relative_position2.cross(rigid_body2.AngularVelocity)) - nPhysics::Math::Vector3(constraint.Parameter[7].getX(), constraint.Parameter[7].getY(), constraint.Parameter[7].getZ());
    distance.store(position_error);
    relative_velocity.store(velocity_error);
    constraint.ConstraintCache[0].Minimum = -3.40282347e+38f;
    constraint.ConstraintCache[0].Maximum = 3.40282347e+38f;
    constraint.ConstraintCache[1].Minimum = -3.40282347e+38f;
    constraint.ConstraintCache[1].Maximum = 3.40282347e+38f;
    constraint.ConstraintCache[2].Minimum = -3.40282347e+38f;
    constraint.ConstraintCache[2].Maximum = 3.40282347e+38f;
}

const MtDTI& nPhysics::Constraint::BallJoint::getDTI() const {
    return nPhysics::Constraint::BallJoint::DTI;
}

nPhysics::Constraint::BallJoint::BallJoint(const nPhysics::CONSTRAINT::TYPE type) : nPhysics::Constraint::Object(type) {
    mBallJointInstance = ::nPhysics::Constraint::Object::CreateConstraintInstance();
}

nPhysics::Constraint::BallJoint::~BallJoint() {
    ::nPhysics::Constraint::Object::RemoveConstraintInstance(mBallJointInstance);
}

__attribute__((weak)) void nPhysics::Constraint::BallJoint::initialize(const nPhysics::Constraint::BallJoint::INITIALIZER& initializer) {
    DDON_STUB("nPhysics::Constraint::BallJoint::initialize")
    /* stub */
}

void nPhysics::Constraint::BallJoint::setStatus(const u32 status) {
    u32 id = static_cast<u32>((reinterpret_cast<uintptr>(mBallJointInstance) - reinterpret_cast<uintptr>(nPhysics::System::mInstance->mConstraint)) / sizeof(nPhysics::CONSTRAINT));
    nPhysics::CONSTRAINT_HEADER* header = &nPhysics::System::mInstance->mConstraintHeader[nPhysics::System::mInstance->mConstraintID.mValidIDIndex[id]];
    mBallJointInstance->Header.Status = status;
    header->Status = status;
}

u32 nPhysics::Constraint::BallJoint::getStatus() const {
    return mBallJointInstance->Header.Status;
}

void nPhysics::Constraint::BallJoint::updatePosition(const MtVector3& position) {
    const f32 t0 = position.x;
    const f32 t1 = position.y;
    const f32 t2 = position.z;
    mBallJointInstance->Parameter[1].mF32[0] = t0;
    mBallJointInstance->Parameter[1].mF32[1] = t1;
    mBallJointInstance->Parameter[1].mF32[2] = t2;
    mBallJointInstance->Parameter[1].mF32[3] = 0.0f;
}

void nPhysics::Constraint::BallJoint::setAdditionalRelativeVelocity(const MtVector3& velocity) {
    mBallJointInstance->setAdditionalRelativeVelocity(velocity);
}

void nPhysics::Constraint::BallJoint::setLocalPosition1(const MtVector3& position) {
    mBallJointInstance->setLocalPosition1(position);
}

inline nPhysics::Constraint::BallJoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nPhysics::Constraint::BallJoint::MyDTI nPhysics::Constraint::BallJoint::DTI("nPhysics::Constraint::BallJoint", &::nPhysics::Constraint::Object::DTI, 112ul, 0u, 0u);

MtObject* nPhysics::Constraint::BallJoint::MyDTI::newInstance() const {
    // workaround
    return new (MtMemoryAllocator::getAllocator(BallJoint::DTI)->memAlloc(sizeof(BallJoint), 16u, BallJoint::DTI.getID())) BallJoint;
}

inline nPhysics::Constraint::BallJoint::BallJoint() : nPhysics::Constraint::Object(nPhysics::CONSTRAINT::TYPE_BALL_JOINT) {
    mBallJointInstance = CreateConstraintInstance();
    if (mBallJointInstance == nullptr) {
        mType = nPhysics::CONSTRAINT::TYPE_ERROR;
    }
}

