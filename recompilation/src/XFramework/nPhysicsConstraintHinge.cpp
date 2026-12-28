// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "nPhysicsConstraintHinge.h"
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

inline nPhysics::Constraint::Hinge::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nPhysics::Constraint::Hinge::MyDTI nPhysics::Constraint::Hinge::DTI("nPhysics::Constraint::Hinge", &::nPhysics::Constraint::BallJoint::DTI, 120ul, 0u, 0u);

MtObject* nPhysics::Constraint::Hinge::MyDTI::newInstance() const {
    return new (16u) nPhysics::Constraint::Hinge;
}

nPhysics::Constraint::Hinge::~Hinge() {
    ::nPhysics::Constraint::Object::RemoveConstraintInstance(mHingeInstance);
}

__attribute__((weak)) void nPhysics::Constraint::Hinge::initialize(const nPhysics::Constraint::Hinge::INITIALIZER& initializer) {
    DDON_STUB("nPhysics::Constraint::Hinge::initialize")
    /* stub */
}

void nPhysics::Constraint::Hinge::setStatus(const u32 status) {
    BallJoint::setStatus(status);
    
    u32 id = System::getInstance()->getConstraintID(mHingeInstance);
    CONSTRAINT_HEADER* header = System::getInstance()->getConstraintHeader(id);
    
    mHingeInstance->Header.Status = status;
    header->Status = status;
}

u32 nPhysics::Constraint::Hinge::getStatus() const {
    return static_cast<const ::nPhysics::Constraint::BallJoint*>(this)->::nPhysics::Constraint::BallJoint::getStatus();
}

__attribute__((weak)) void nPhysics::Constraint::Hinge::CalculateAxisAndError(nPhysics::CONSTRAINT& constraint, const nPhysics::RIGID_BODY_DATA& rigid_body1, const nPhysics::RIGID_BODY_DATA& rigid_body2, MtFloat4A& output_angle_error, MtFloat4A& output_velocity_error) {
    DDON_STUB("nPhysics::Constraint::Hinge::CalculateAxisAndError")
    /* stub */
}

const MtDTI& nPhysics::Constraint::Hinge::getDTI() const {
    return nPhysics::Constraint::Hinge::DTI;
}

inline nPhysics::Constraint::Hinge::Hinge() : nPhysics::Constraint::BallJoint(nPhysics::CONSTRAINT::TYPE_HINGE) {
    mHingeInstance = CreateConstraintInstance();
    if (mHingeInstance == nullptr) {
        setError();
    }
}

inline void* nPhysics::Constraint::Hinge::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::nPhysics::Constraint::Hinge::DTI.::MtDTI::getID());
}

