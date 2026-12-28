// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nPhysicsConstraintMotor.h"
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

inline nPhysics::Constraint::Motor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nPhysics::Constraint::Motor::MyDTI nPhysics::Constraint::Motor::DTI("nPhysics::Constraint::Motor", &::nPhysics::Constraint::Object::DTI, 112ul, 0u, 0u);

MtObject* nPhysics::Constraint::Motor::MyDTI::newInstance() const {
    return new (16u) nPhysics::Constraint::Motor;
}

nPhysics::Constraint::Motor::~Motor() {
    ::nPhysics::Constraint::Object::RemoveConstraintInstance(mMotorInstance);
}

void nPhysics::Constraint::Motor::setStatus(const u32 status) {
    u32 id = System::getInstance()->getConstraintID(mMotorInstance);
    CONSTRAINT_HEADER* header = System::getInstance()->getConstraintHeader(id);
    
    mMotorInstance->Header.Status = status;
    header->Status = status;
}

u32 nPhysics::Constraint::Motor::getStatus() const {
    return mMotorInstance->Header.Status;
}

__attribute__((weak)) void nPhysics::Constraint::Motor::CalculateAxisAndError(nPhysics::CONSTRAINT& constraint, const nPhysics::RIGID_BODY_DATA& rigid_body1, const nPhysics::RIGID_BODY_DATA& rigid_body2, MtFloat4A& angle_error, MtFloat4A& velocity_error) {
    DDON_STUB("nPhysics::Constraint::Motor::CalculateAxisAndError")
    /* stub */
}

const MtDTI& nPhysics::Constraint::Motor::getDTI() const {
    return nPhysics::Constraint::Motor::DTI;
}

inline nPhysics::Constraint::Motor::Motor() : nPhysics::Constraint::Object(nPhysics::CONSTRAINT::TYPE_MOTOR) {
    mMotorInstance = CreateConstraintInstance();
    if (mMotorInstance == nullptr) {
        setError();
    }
}

inline void* nPhysics::Constraint::Motor::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::nPhysics::Constraint::Motor::DTI.::MtDTI::getID());
}

