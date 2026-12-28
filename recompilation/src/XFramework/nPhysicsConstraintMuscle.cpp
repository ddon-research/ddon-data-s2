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
#include "nPhysicsRigidBody.h"
#include "nPhysicsStruct.h"
#include "nPhysicsSystem.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nPhysics::Constraint::Muscle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nPhysics::Constraint::Muscle::MyDTI nPhysics::Constraint::Muscle::DTI("nPhysics::Constraint::Muscle", &::nPhysics::Constraint::Object::DTI, 112ul, 0u, 0u);

MtObject* nPhysics::Constraint::Muscle::MyDTI::newInstance() const {
    return new (16u) nPhysics::Constraint::Muscle;
}

nPhysics::Constraint::Muscle::~Muscle() {
    ::nPhysics::Constraint::Object::RemoveConstraintInstance(mMuscleInstance);
}

void nPhysics::Constraint::Muscle::initialize(const nPhysics::Constraint::Muscle::INITIALIZER& initializer) {
    u32 id = nPhysics::System::getInstance()->getConstraintID(mMuscleInstance);
    nPhysics::CONSTRAINT_HEADER* header = nPhysics::System::getInstance()->getConstraintHeader(id);
    header->RigidBodyID1 = initializer.RigidBody[0]->getID();
    if (initializer.RigidBody[1]) {
        header->RigidBodyID2 = initializer.RigidBody[1]->getID();
    } else {
        header->RigidBodyID2 = nPhysics::System::getInstance()->getMaxRigidBody();
    }
    mMuscleInstance->ConstraintCache[0].Axis = MtVector3::AxisX;
    mMuscleInstance->ConstraintCache[1].Axis = MtVector3::AxisY;
    mMuscleInstance->ConstraintCache[2].Axis = MtVector3::AxisZ;
    header->ID = id;
    header->NumConstraint = 3;
    header->Type = nPhysics::CONSTRAINT::TYPE_MUSCLE;
    header->Status = 1;
    mMuscleInstance->Parameter[0] = nPhysics::Math::Vector4(initializer.LocalRotation[0].x, initializer.LocalRotation[0].y, initializer.LocalRotation[0].z, initializer.LocalRotation[0].w);
    mMuscleInstance->Parameter[1] = nPhysics::Math::Vector4(initializer.LocalRotation[1].x, initializer.LocalRotation[1].y, initializer.LocalRotation[1].z, initializer.LocalRotation[1].w);
    mMuscleInstance->Parameter[2] = nPhysics::Math::Vector4(MtQuaternion::Identity.x, MtQuaternion::Identity.y, MtQuaternion::Identity.z, MtQuaternion::Identity.w);
    mMuscleInstance->Parameter[7] = nPhysics::Math::Vector4(MtVector3::Zero.x, MtVector3::Zero.y, MtVector3::Zero.z, 0.0f);
    mMuscleInstance->Parameter[6] = nPhysics::Math::Vector4(MtQuaternion::Identity.x, MtQuaternion::Identity.y, MtQuaternion::Identity.z, MtQuaternion::Identity.w);
    mMuscleInstance->Parameter[3].mF32[0] = initializer.MaxSwingTorque;
    mMuscleInstance->Parameter[3].mF32[1] = initializer.MaxCorrectTorque;
    mMuscleInstance->Parameter[3].mF32[2] = initializer.MaxTwistTorque;
    mMuscleInstance->Header = *header;
    mMuscleInstance->SpringPower = initializer.SpringPower;
    mMuscleInstance->DampingPower = initializer.DampingPower;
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

__attribute__((weak)) void nPhysics::Constraint::Muscle::CalculateAxisAndError(nPhysics::CONSTRAINT& constraint, const nPhysics::RIGID_BODY_DATA& rigid_body1, const nPhysics::RIGID_BODY_DATA& rigid_body2, MtFloat4A& angle_error, MtFloat4A& velocity_error) {
    DDON_STUB("nPhysics::Constraint::Muscle::CalculateAxisAndError")
    /* stub */
}

const MtDTI& nPhysics::Constraint::Muscle::getDTI() const {
    return nPhysics::Constraint::Muscle::DTI;
}

inline nPhysics::Constraint::Muscle::Muscle() : nPhysics::Constraint::Object(nPhysics::CONSTRAINT::TYPE_MUSCLE) {
    mMuscleInstance = CreateConstraintInstance();
    if (mMuscleInstance == nullptr) {
        setError();
    }
}

inline void* nPhysics::Constraint::Muscle::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::nPhysics::Constraint::Muscle::DTI.::MtDTI::getID());
}

