// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "nPhysicsConstraintConeTwist.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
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

__attribute__((weak)) void nPhysics::Constraint::ConeTwist::setStatus(const u32 status) {
    DDON_STUB("nPhysics::Constraint::ConeTwist::setStatus")
    /* stub */
}

u32 nPhysics::Constraint::ConeTwist::getStatus() const {
    return static_cast<const ::nPhysics::Constraint::BallJoint*>(this)->::nPhysics::Constraint::BallJoint::getStatus();
}

__attribute__((weak)) void nPhysics::Constraint::ConeTwist::updateRotation(const MtQuaternion& rotation) {
    DDON_STUB("nPhysics::Constraint::ConeTwist::updateRotation")
    /* stub */
}

__attribute__((weak)) void nPhysics::Constraint::ConeTwist::setAdditionalRelativeVelocity(const MtVector3& linear_velocity, const MtVector3& angular_velocity) {
    DDON_STUB("nPhysics::Constraint::ConeTwist::setAdditionalRelativeVelocity")
    /* stub */
}

inline nPhysics::Constraint::ConeTwist::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nPhysics::Constraint::ConeTwist::MyDTI nPhysics::Constraint::ConeTwist::DTI("nPhysics::Constraint::ConeTwist", &::nPhysics::Constraint::BallJoint::DTI, 120ul, 0u, 0u);

__attribute__((weak)) MtObject* nPhysics::Constraint::ConeTwist::MyDTI::newInstance() const {
    DDON_STUB("nPhysics::Constraint::ConeTwist::MyDTI::newInstance")
    return nullptr;
}

