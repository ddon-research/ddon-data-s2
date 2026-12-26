// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "nPhysicsConstraintConeTwist.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "nPhysicsConstant.h"
#include "nPhysicsConstraintBallJoint.h"
#include "nPhysicsConstraintObject.h"
#include "nPhysicsMathMatrix3.h"
#include "nPhysicsMathQuaternion.h"
#include "nPhysicsMathVector3.h"
#include "nPhysicsStruct.h"
#include "nPhysicsSystem.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void nPhysics::Constraint::ConeTwist::CalculateAxisAndError(nPhysics::CONSTRAINT& constraint, const nPhysics::RIGID_BODY_DATA& rigid_body1, const nPhysics::RIGID_BODY_DATA& rigid_body2, MtFloat4A& output_angle_error, MtFloat4A& output_velocity_error) {
    DDON_STUB("nPhysics::Constraint::ConeTwist::CalculateAxisAndError")
    /* stub */
}

const MtDTI& nPhysics::Constraint::ConeTwist::getDTI() const {
    return nPhysics::Constraint::ConeTwist::DTI;
}

nPhysics::Constraint::ConeTwist::~ConeTwist() {
    ::nPhysics::Constraint::Object::RemoveConstraintInstance(mConeTwistInstance);
}

__attribute__((weak)) void nPhysics::Constraint::ConeTwist::initialize(const nPhysics::Constraint::ConeTwist::INITIALIZER& initializer) {
    DDON_STUB("nPhysics::Constraint::ConeTwist::initialize")
    /* stub */
}

void nPhysics::Constraint::ConeTwist::setStatus(const u32 status) {
    BallJoint::setStatus(status);
    u32 id = static_cast<u32>((reinterpret_cast<uintptr>(mConeTwistInstance) - reinterpret_cast<uintptr>(nPhysics::System::mInstance->mConstraint)) / sizeof(nPhysics::CONSTRAINT));
    nPhysics::CONSTRAINT_HEADER* header = &nPhysics::System::mInstance->mConstraintHeader[nPhysics::System::mInstance->mConstraintID.mValidIDIndex[id]];
    mConeTwistInstance->Header.Status = status;
    header->Status = status;
}

u32 nPhysics::Constraint::ConeTwist::getStatus() const {
    return static_cast<const ::nPhysics::Constraint::BallJoint*>(this)->::nPhysics::Constraint::BallJoint::getStatus();
}

void nPhysics::Constraint::ConeTwist::updateRotation(const MtQuaternion& rotation) {
    reinterpret_cast<MtQuaternion&>(mConeTwistInstance->Parameter[1]) = rotation;
}

void nPhysics::Constraint::ConeTwist::setAdditionalRelativeVelocity(const MtVector3& linear_velocity, const MtVector3& angular_velocity) {
    nPhysics::Constraint::BallJoint::setAdditionalRelativeVelocity(linear_velocity);
    mConeTwistInstance->setAdditionalRelativeVelocity(angular_velocity);
}

inline nPhysics::Constraint::ConeTwist::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nPhysics::Constraint::ConeTwist::MyDTI nPhysics::Constraint::ConeTwist::DTI("nPhysics::Constraint::ConeTwist", &::nPhysics::Constraint::BallJoint::DTI, 120ul, 0u, 0u);

MtObject* nPhysics::Constraint::ConeTwist::MyDTI::newInstance() const {
    // workaround
    return new (MtMemoryAllocator::getAllocator(ConeTwist::DTI)->memAlloc(sizeof(ConeTwist), 16u, ConeTwist::DTI.getID())) ConeTwist;
}

inline nPhysics::Constraint::ConeTwist::ConeTwist() : nPhysics::Constraint::BallJoint(nPhysics::CONSTRAINT::TYPE_CONE_TWIST) {
    mConeTwistInstance = CreateConstraintInstance();
    if (mConeTwistInstance == nullptr) {
        mType = nPhysics::CONSTRAINT::TYPE_ERROR;
    }
}

