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

inline nPhysics::InertiaTensor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nPhysics::InertiaTensor::MyDTI nPhysics::InertiaTensor::DTI("nPhysics::InertiaTensor", &::MtObject::DTI, 272ul, 0u, 0u);

MtObject* nPhysics::InertiaTensor::MyDTI::newInstance() const {
    return new (16u) ::nPhysics::InertiaTensor;
}

nPhysics::InertiaTensor::InertiaTensor() {
    mBasic = MtMatrix::Zero;
    mCurrentInverse = MtMatrix::Zero;
    mCurrent = MtMatrix::Zero;
    mCurrentInverse = MtMatrix::Zero;
}

void nPhysics::InertiaTensor::update(const MtQuaternion& rotation) {
    MtMatrix posture;
    posture.setRotateQuaternion(rotation);
    mCurrent = mBasic;
    mCurrentInverse = mBasicInverse;
    Rotation(mCurrent, posture);
    Rotation(mCurrentInverse, posture);
}

void nPhysics::InertiaTensor::setInertiaTensor(const MtMatrix& inertia_tensor) {
    mBasic = inertia_tensor;
    mBasic.m[3] = MtVector4::AxisW;
    mBasicInverse = mBasic.inverse();
    update(MtQuaternion::Identity);
}

void nPhysics::InertiaTensor::add(const MtMatrix& inertia_tensor) {
    mBasic.m[0] += inertia_tensor.m[0] * nPhysics::System::mInstance->mInertiaTensorScale;
    mBasic.m[1] += inertia_tensor.m[1] * nPhysics::System::mInstance->mInertiaTensorScale;
    mBasic.m[2] += inertia_tensor.m[2] * nPhysics::System::mInstance->mInertiaTensorScale;
    mBasic.m[3] = MtVector4::AxisW;
    mBasicInverse = mBasic.inverse();
    update(MtQuaternion::Identity);
}

MtMatrix nPhysics::InertiaTensor::calculate(const MtOBB& obb, const f32 mass) {
    MtVector3 side_length = obb.extent * 2.0f;
    MtVector3 offset = obb.coord.m[3];
    MtVector3 length = side_length * side_length;
    MtMatrix result;
    f32 mass_x_scale = mass;
    f32 work = mass_x_scale * (1.0f / 12.0f);
    MtMatrix posture = obb.coord;
    result = MtMatrix::Identity;
    result.m[0].x = (length.y + length.z) * work;
    result.m[1].y = (length.x + length.z) * work;
    result.m[2].z = (length.x + length.y) * work;
    Rotation(result, posture);
    Translation(result, mass_x_scale, offset);
    result.m[3] = MtVector4::AxisW;
    return result;
}

MtMatrix nPhysics::InertiaTensor::calculate(const MtSphere& sphere, const f32 mass) {
    f32 radius = sphere.r;
    MtVector3 offset = sphere.pos;
    f32 mass_x_scale = mass;
    f32 work = 0.4f * radius * radius * mass_x_scale;
    MtMatrix result;
    result = MtMatrix::Identity;
    result.m[0].x = work;
    result.m[1].y = work;
    result.m[2].z = work;
    Translation(result, mass_x_scale, offset);
    result.m[3] = MtVector4::AxisW;
    return result;
}

MtMatrix nPhysics::InertiaTensor::calculate(const MtCapsule& capsule, const f32 mass) {
    f32 radius = capsule.r;
    f32 cylinder_height = (capsule.p0 - capsule.p1).length();
    MtMatrix result;
    MtVector3 offset;
    f32 sphere_mass = 4.0f * radius / (4.0f * radius + 3.0f * cylinder_height) * mass;
    f32 cylinder_mass = 3.0f * cylinder_height / (4.0f * radius + 3.0f * cylinder_height) * mass;
    result = calculate(MtSphere(MtVector3::Zero, radius), sphere_mass);
        result.m[0][0] += cylinder_height * cylinder_height * 0.25f * sphere_mass;
    result.m[2][2] += cylinder_height * cylinder_height * 0.25f * sphere_mass;
    if (cylinder_height > 0.001f) {
        MtQuaternion rotate_quaternion;
        MtMatrix rotate_matrix;
                result.m[0][0] += cylinder_mass * (radius * radius * 0.25f + cylinder_height * cylinder_height / 12.0f);
        result.m[1][1] += radius * radius * 0.5f * cylinder_mass;
        result.m[2][2] += cylinder_mass * (radius * radius * 0.25f + cylinder_height * cylinder_height / 12.0f);
        rotate_quaternion.setRotationArc(MtVector3::AxisY, (capsule.p0 - capsule.p1).normalize());
        rotate_matrix.setRotateQuaternion(rotate_quaternion);
        Rotation(result, rotate_matrix);
        offset = (capsule.p0 + capsule.p1) * 0.5f;
    } else {
        offset = capsule.p0;
    }
    Translation(result, mass, offset);
    result.m[3] = MtVector4::AxisW;
    return result;
}

MtMatrix nPhysics::InertiaTensor::calculate(const MtCylinder& cylinder, const f32 mass) {
    f32 radius = cylinder.r;
    MtVector3 offset = (cylinder.p0 + cylinder.p1) * 0.5f;
    MtVector3 direction = cylinder.p0 - cylinder.p1;
    f32 height = direction.length();
    MtMatrix result;
    if (height > 0.001f) {
        MtMatrix rotate_matrix;
        MtQuaternion rotate_quaternion;
        result = MtMatrix::Identity;
        result.m[0].x = (radius * radius * 0.25f + height * height / 12.0f) * mass;
        result.m[1].y = radius * radius * 0.5f * mass;
        result.m[2].z = result.m[0].x;
        result.m[3] = MtVector4::Zero;
        rotate_quaternion.setRotationArc(MtVector3::AxisY, direction.normalize());
        rotate_matrix.setRotateQuaternion(rotate_quaternion);
        Rotation(result, rotate_matrix);
        Translation(result, mass, offset);
        result.m[3] = MtVector4::Zero;
    } else {
        result = MtMatrix::Zero;
    }
    return result;
}

const MtDTI& nPhysics::InertiaTensor::getDTI() const {
    return nPhysics::InertiaTensor::DTI;
}

inline void nPhysics::InertiaTensor::Rotation(MtMatrix& base, const MtMatrix& matrix) {
    MtMatrix rot = matrix;
    rot.m[3] = MtVector4::AxisW;
    base.m[3] = MtVector4::AxisW;
    base = rot.transpose() * base * rot;
}

inline void nPhysics::InertiaTensor::Translation(MtMatrix& base, const f32 mass, const MtVector3& vector) {
    // unproven
    f32 xx = vector.x * vector.x;
    f32 yy = vector.y * vector.y;
    f32 zz = vector.z * vector.z;
    base.m[0].x += (yy + zz) * mass;
    base.m[0].y -= vector.x * vector.y * mass;
    base.m[0].z -= vector.x * vector.z * mass;
    base.m[1].x -= vector.x * vector.y * mass;
    base.m[1].y += (xx + zz) * mass;
    base.m[1].z -= vector.y * vector.z * mass;
    base.m[2].x -= vector.x * vector.z * mass;
    base.m[2].y -= vector.y * vector.z * mass;
    base.m[2].z += (xx + yy) * mass;
}

