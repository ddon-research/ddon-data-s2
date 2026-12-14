// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nPhysicsInertiaTensor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "nPhysicsSystem.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nPhysics::InertiaTensor::getDTI() const {
    return nPhysics::InertiaTensor::DTI;
}

nPhysics::InertiaTensor::InertiaTensor() {
    // Approximate from the ELF
    mBasic.m[0].x = ::MtMatrix::Zero.m[0].x;
    mBasic.m[0].y = ::MtMatrix::Zero.m[0].y;
    mBasic.m[0].z = ::MtMatrix::Zero.m[0].z;
    mBasic.m[0].w = ::MtMatrix::Zero.m[0].w;
    mBasic.m[1] = ::MtMatrix::Zero.m[1];
    mBasic.m[2] = ::MtMatrix::Zero.m[2];
    mBasic.m[3] = ::MtMatrix::Zero.m[3];
    mCurrentInverse.m[0].x = ::MtMatrix::Zero.m[0].x;
    mCurrentInverse.m[0].y = ::MtMatrix::Zero.m[0].y;
    mCurrentInverse.m[0].z = ::MtMatrix::Zero.m[0].z;
    mCurrentInverse.m[0].w = ::MtMatrix::Zero.m[0].w;
    mCurrentInverse.m[1] = ::MtMatrix::Zero.m[1];
    mCurrentInverse.m[2] = ::MtMatrix::Zero.m[2];
    mCurrentInverse.m[3] = ::MtMatrix::Zero.m[3];
    mCurrent.m[0].x = ::MtMatrix::Zero.m[0].x;
    mCurrent.m[0].y = ::MtMatrix::Zero.m[0].y;
    mCurrent.m[0].z = ::MtMatrix::Zero.m[0].z;
    mCurrent.m[0].w = ::MtMatrix::Zero.m[0].w;
    mCurrent.m[1] = ::MtMatrix::Zero.m[1];
    mCurrent.m[2] = ::MtMatrix::Zero.m[2];
    mCurrent.m[3] = ::MtMatrix::Zero.m[3];
    mCurrentInverse.m[0].x = ::MtMatrix::Zero.m[0].x;
    mCurrentInverse.m[0].y = ::MtMatrix::Zero.m[0].y;
    mCurrentInverse.m[0].z = ::MtMatrix::Zero.m[0].z;
    mCurrentInverse.m[0].w = ::MtMatrix::Zero.m[0].w;
    mCurrentInverse.m[1] = ::MtMatrix::Zero.m[1];
    mCurrentInverse.m[2] = ::MtMatrix::Zero.m[2];
    mCurrentInverse.m[3] = ::MtMatrix::Zero.m[3];
}

void nPhysics::InertiaTensor::setInertiaTensor(const MtMatrix& inertia_tensor) {
    // Approximate from the ELF
    mBasic.m[0].x = inertia_tensor.m[0].x;
    mBasic.m[0].y = inertia_tensor.m[0].y;
    mBasic.m[0].z = inertia_tensor.m[0].z;
    mBasic.m[0].w = inertia_tensor.m[0].w;
    mBasic.m[1] = inertia_tensor.m[1];
    mBasic.m[2] = inertia_tensor.m[2];
    mBasic.m[3] = inertia_tensor.m[3];
    mBasic.m[3] = ::MtVector4::AxisW;
    MtMatrix frame104(mBasic.inverse());
    mBasicInverse.m[0].x = frame104.m[0].x;
    mBasicInverse.m[0].y = frame104.m[0].y;
    mBasicInverse.m[0].z = frame104.m[0].z;
    mBasicInverse.m[0].w = frame104.m[0].w;
    mBasicInverse.m[1] = frame104.m[1];
    mBasicInverse.m[2] = frame104.m[2];
    mBasicInverse.m[3] = frame104.m[3];
    update(::MtQuaternion::Identity);
}

__attribute__((weak)) void nPhysics::InertiaTensor::update(const MtQuaternion& rotation) {
    DDON_STUB("nPhysics::InertiaTensor::update")
    /* stub */
}

__attribute__((weak)) void nPhysics::InertiaTensor::add(const MtMatrix& inertia_tensor) {
    DDON_STUB("nPhysics::InertiaTensor::add")
    /* stub */
}

__attribute__((weak)) MtMatrix nPhysics::InertiaTensor::calculate(const MtOBB& obb, const f32 mass) {
    DDON_STUB("nPhysics::InertiaTensor::calculate")
    __builtin_unreachable();
}

__attribute__((weak)) MtMatrix nPhysics::InertiaTensor::calculate(const MtSphere& sphere, const f32 mass) {
    DDON_STUB("nPhysics::InertiaTensor::calculate")
    __builtin_unreachable();
}

__attribute__((weak)) MtMatrix nPhysics::InertiaTensor::calculate(const MtCapsule& capsule, const f32 mass) {
    DDON_STUB("nPhysics::InertiaTensor::calculate")
    __builtin_unreachable();
}

__attribute__((weak)) MtMatrix nPhysics::InertiaTensor::calculate(const MtCylinder& cylinder, const f32 mass) {
    DDON_STUB("nPhysics::InertiaTensor::calculate")
    __builtin_unreachable();
}

inline nPhysics::InertiaTensor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nPhysics::InertiaTensor::MyDTI nPhysics::InertiaTensor::DTI("nPhysics::InertiaTensor", &::MtObject::DTI, 272ul, 0u, 0u);

MtObject* nPhysics::InertiaTensor::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nPhysics::InertiaTensor;
}

