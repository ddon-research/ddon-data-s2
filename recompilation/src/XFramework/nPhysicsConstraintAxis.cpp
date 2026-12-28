// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nPhysicsConstraintAxis.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "nPhysicsConstant.h"
#include "nPhysicsConstraintObject.h"
#include "nPhysicsMathMatrix3.h"
#include "nPhysicsMathVector3.h"
#include "nPhysicsStruct.h"
#include "nPhysicsSystem.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nPhysics::Constraint::Axis::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nPhysics::Constraint::Axis::MyDTI nPhysics::Constraint::Axis::DTI("nPhysics::Constraint::Axis", &::nPhysics::Constraint::Object::DTI, 112ul, 0u, 0u);

MtObject* nPhysics::Constraint::Axis::MyDTI::newInstance() const {
    return new (16u) nPhysics::Constraint::Axis;
}

nPhysics::Constraint::Axis::~Axis() {
    ::nPhysics::Constraint::Object::RemoveConstraintInstance(mAxisInstance);
}

void nPhysics::Constraint::Axis::setStatus(const u32 status) {
    u32 id = System::getInstance()->getConstraintID(mAxisInstance);
    CONSTRAINT_HEADER* header = System::getInstance()->getConstraintHeader(id);
    
    mAxisInstance->Header.Status = status;
    header->Status = status;
}

u32 nPhysics::Constraint::Axis::getStatus() const {
    return mAxisInstance->Header.Status;
}

__attribute__((weak)) void nPhysics::Constraint::Axis::CalculateAxisAndError(nPhysics::CONSTRAINT& constraint, const nPhysics::RIGID_BODY_DATA& rigid_body1, const nPhysics::RIGID_BODY_DATA& rigid_body2, MtFloat4A& position_error, MtFloat4A& velocity_error) {
    DDON_STUB("nPhysics::Constraint::Axis::CalculateAxisAndError")
    /* stub */
}

const MtDTI& nPhysics::Constraint::Axis::getDTI() const {
    return nPhysics::Constraint::Axis::DTI;
}

inline nPhysics::Constraint::Axis::Axis() : nPhysics::Constraint::Object(nPhysics::CONSTRAINT::TYPE_AXIS) {
    mAxisInstance = CreateConstraintInstance();
    if (mAxisInstance == nullptr) {
        setError();
    }
}

inline void* nPhysics::Constraint::Axis::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::nPhysics::Constraint::Axis::DTI.::MtDTI::getID());
}

