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

__attribute__((weak)) void nPhysics::Constraint::BallJoint::CalculateAxisAndError(nPhysics::CONSTRAINT& constraint, const nPhysics::RIGID_BODY_DATA& rigid_body1, const nPhysics::RIGID_BODY_DATA& rigid_body2, MtFloat4A& position_error, MtFloat4A& velocity_error) {
    DDON_STUB("nPhysics::Constraint::BallJoint::CalculateAxisAndError")
    /* stub */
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

__attribute__((weak)) void nPhysics::Constraint::BallJoint::setStatus(const u32 status) {
    DDON_STUB("nPhysics::Constraint::BallJoint::setStatus")
    /* stub */
}

u32 nPhysics::Constraint::BallJoint::getStatus() const {
    // Approximate from the ELF
    return *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(mBallJointInstance) + 10);
}

__attribute__((weak)) void nPhysics::Constraint::BallJoint::updatePosition(const MtVector3& position) {
    DDON_STUB("nPhysics::Constraint::BallJoint::updatePosition")
    /* stub */
}

__attribute__((weak)) void nPhysics::Constraint::BallJoint::setAdditionalRelativeVelocity(const MtVector3& velocity) {
    DDON_STUB("nPhysics::Constraint::BallJoint::setAdditionalRelativeVelocity")
    /* stub */
}

__attribute__((weak)) void nPhysics::Constraint::BallJoint::setLocalPosition1(const MtVector3& position) {
    DDON_STUB("nPhysics::Constraint::BallJoint::setLocalPosition1")
    /* stub */
}

inline nPhysics::Constraint::BallJoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nPhysics::Constraint::BallJoint::MyDTI nPhysics::Constraint::BallJoint::DTI("nPhysics::Constraint::BallJoint", &::nPhysics::Constraint::Object::DTI, 112ul, 0u, 0u);

__attribute__((weak)) MtObject* nPhysics::Constraint::BallJoint::MyDTI::newInstance() const {
    DDON_STUB("nPhysics::Constraint::BallJoint::MyDTI::newInstance")
    return nullptr;
}

