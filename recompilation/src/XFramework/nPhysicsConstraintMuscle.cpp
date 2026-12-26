// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "nPhysicsConstraintMuscle.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "nPhysicsConstant.h"
#include "nPhysicsConstraintObject.h"
#include "nPhysicsMathMatrix3.h"
#include "nPhysicsMathQuaternion.h"
#include "nPhysicsMathVector3.h"
#include "nPhysicsStruct.h"
#include "nPhysicsSystem.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void nPhysics::Constraint::Muscle::CalculateAxisAndError(nPhysics::CONSTRAINT& constraint, const nPhysics::RIGID_BODY_DATA& rigid_body1, const nPhysics::RIGID_BODY_DATA& rigid_body2, MtFloat4A& angle_error, MtFloat4A& velocity_error) {
    DDON_STUB("nPhysics::Constraint::Muscle::CalculateAxisAndError")
    /* stub */
}

const MtDTI& nPhysics::Constraint::Muscle::getDTI() const {
    return nPhysics::Constraint::Muscle::DTI;
}

nPhysics::Constraint::Muscle::~Muscle() {
    ::nPhysics::Constraint::Object::RemoveConstraintInstance(mMuscleInstance);
}

__attribute__((weak)) void nPhysics::Constraint::Muscle::initialize(const nPhysics::Constraint::Muscle::INITIALIZER& initializer) {
    DDON_STUB("nPhysics::Constraint::Muscle::initialize")
    /* stub */
}

void nPhysics::Constraint::Muscle::setStatus(const u32 status) {
    u32 id = System::getInstance()->getConstraintID(mMuscleInstance);
    CONSTRAINT_HEADER* header = System::getInstance()->getConstraintHeader(id);
    
    mMuscleInstance->Header.Status = status;
    header->Status = status;
}

u32 nPhysics::Constraint::Muscle::getStatus() const {
    return mMuscleInstance->Header.Status;
}

void nPhysics::Constraint::Muscle::setDesireRotation(const MtQuaternion& rotation) {
    mMuscleInstance->setDesireRotation(rotation);
}

void nPhysics::Constraint::Muscle::setDesireVelocity(const MtVector3& velocity) {
    mMuscleInstance->setDesireVelocity(velocity);
}

inline nPhysics::Constraint::Muscle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nPhysics::Constraint::Muscle::MyDTI nPhysics::Constraint::Muscle::DTI("nPhysics::Constraint::Muscle", &::nPhysics::Constraint::Object::DTI, 112ul, 0u, 0u);

__attribute__((weak)) MtObject* nPhysics::Constraint::Muscle::MyDTI::newInstance() const {
    DDON_STUB("nPhysics::Constraint::Muscle::MyDTI::newInstance")
    return nullptr;
}

