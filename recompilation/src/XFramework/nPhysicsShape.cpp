// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nPhysicsShape.h"
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive3D.h"
#include "nPhysicsMathMatrix.h"
#include "nPhysicsMathVector3.h"
#include "nPhysicsMathVector4.h"
#include "nPhysicsStruct.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nPhysics::SHAPE nPhysics::SHAPE::MoveSphereOrOBB(const nPhysics::SHAPE& shape, const nPhysics::Math::Vector3& offset) {
    nPhysics::SHAPE result = shape;
    result.Parameter[0] = nPhysics::Math::Vector3(result.Parameter[0].getX(), result.Parameter[0].getY(), result.Parameter[0].getZ()) + offset;
    return result;
}

nPhysics::SHAPE nPhysics::SHAPE::MoveCapsuleOrCylinderOrLineSegment(const nPhysics::SHAPE& shape, const nPhysics::Math::Vector3& offset) {
    nPhysics::SHAPE result = shape;
    result.Parameter[0] = nPhysics::Math::Vector3(result.Parameter[0].getX(), result.Parameter[0].getY(), result.Parameter[0].getZ()) + offset;
    result.Parameter[1] = nPhysics::Math::Vector3(result.Parameter[1].getX(), result.Parameter[1].getY(), result.Parameter[1].getZ()) + offset;
    return result;
}

nPhysics::SHAPE nPhysics::SHAPE::MoveTriangle(const nPhysics::SHAPE& shape, const nPhysics::Math::Vector3& offset) {
    nPhysics::SHAPE result = shape;
    result.Parameter[0] = nPhysics::Math::Vector3(result.Parameter[0].getX(), result.Parameter[0].getY(), result.Parameter[0].getZ()) + offset;
    result.Parameter[1] = nPhysics::Math::Vector3(result.Parameter[1].getX(), result.Parameter[1].getY(), result.Parameter[1].getZ()) + offset;
    result.Parameter[2] = nPhysics::Math::Vector3(result.Parameter[2].getX(), result.Parameter[2].getY(), result.Parameter[2].getZ()) + offset;
    return result;
}

void nPhysics::SHAPE::TransformSphere(nPhysics::SHAPE& output_shape, nPhysics::AABB& circumscribed_aabb, const nPhysics::SHAPE& input_shape, const nPhysics::Math::Matrix& transform_matrix) {
    const nPhysics::Math::Vector3 t0(input_shape.Parameter[0].getX(), input_shape.Parameter[0].getY(), input_shape.Parameter[0].getZ());
    output_shape.Parameter[0] = nPhysics::Math::Vector3(
        t0.getX() * transform_matrix[0].getX() + transform_matrix[3].getX() + t0.getY() * transform_matrix[1].getX() + t0.getZ() * transform_matrix[2].getX(),
        t0.getX() * transform_matrix[0].getY() + transform_matrix[3].getY() + t0.getY() * transform_matrix[1].getY() + t0.getZ() * transform_matrix[2].getY(),
        t0.getX() * transform_matrix[0].getZ() + transform_matrix[3].getZ() + t0.getY() * transform_matrix[1].getZ() + t0.getZ() * transform_matrix[2].getZ());
    output_shape.Parameter[1] = input_shape.Parameter[1];
    circumscribed_aabb.Maximum.setX(output_shape.Parameter[0].getX()); circumscribed_aabb.Maximum.setY(output_shape.Parameter[0].getY()); circumscribed_aabb.Maximum.setZ(output_shape.Parameter[0].getZ());
    circumscribed_aabb.Minimum.setX(output_shape.Parameter[0].getX()); circumscribed_aabb.Minimum.setY(output_shape.Parameter[0].getY()); circumscribed_aabb.Minimum.setZ(output_shape.Parameter[0].getZ());
    circumscribed_aabb.Maximum += nPhysics::Math::Vector3(output_shape.Parameter[1].getX(), output_shape.Parameter[1].getY(), output_shape.Parameter[1].getZ());
    circumscribed_aabb.Minimum -= nPhysics::Math::Vector3(output_shape.Parameter[1].getX(), output_shape.Parameter[1].getY(), output_shape.Parameter[1].getZ());
}

void nPhysics::SHAPE::TransformCapsuleOrCylinder(nPhysics::SHAPE& output_shape, nPhysics::AABB& circumscribed_aabb, const nPhysics::SHAPE& input_shape, const nPhysics::Math::Matrix& transform_matrix) {
    const nPhysics::Math::Vector3 t0(input_shape.Parameter[0].getX(), input_shape.Parameter[0].getY(), input_shape.Parameter[0].getZ());
    output_shape.Parameter[0] = nPhysics::Math::Vector3(
        t0.getX() * transform_matrix[0].getX() + transform_matrix[3].getX() + t0.getY() * transform_matrix[1].getX() + t0.getZ() * transform_matrix[2].getX(),
        t0.getX() * transform_matrix[0].getY() + transform_matrix[3].getY() + t0.getY() * transform_matrix[1].getY() + t0.getZ() * transform_matrix[2].getY(),
        t0.getX() * transform_matrix[0].getZ() + transform_matrix[3].getZ() + t0.getY() * transform_matrix[1].getZ() + t0.getZ() * transform_matrix[2].getZ());
    const nPhysics::Math::Vector3 t1(input_shape.Parameter[1].getX(), input_shape.Parameter[1].getY(), input_shape.Parameter[1].getZ());
    output_shape.Parameter[1] = nPhysics::Math::Vector3(
        t1.getX() * transform_matrix[0].getX() + transform_matrix[3].getX() + t1.getY() * transform_matrix[1].getX() + t1.getZ() * transform_matrix[2].getX(),
        t1.getX() * transform_matrix[0].getY() + transform_matrix[3].getY() + t1.getY() * transform_matrix[1].getY() + t1.getZ() * transform_matrix[2].getY(),
        t1.getX() * transform_matrix[0].getZ() + transform_matrix[3].getZ() + t1.getY() * transform_matrix[1].getZ() + t1.getZ() * transform_matrix[2].getZ());
    output_shape.Parameter[2] = input_shape.Parameter[2];
    circumscribed_aabb.Maximum = nPhysics::Math::Vector3(output_shape.Parameter[0].getX(), output_shape.Parameter[0].getY(), output_shape.Parameter[0].getZ()).maximize(nPhysics::Math::Vector3(output_shape.Parameter[1].getX(), output_shape.Parameter[1].getY(), output_shape.Parameter[1].getZ()));
    circumscribed_aabb.Minimum = nPhysics::Math::Vector3(output_shape.Parameter[0].getX(), output_shape.Parameter[0].getY(), output_shape.Parameter[0].getZ()).minimize(nPhysics::Math::Vector3(output_shape.Parameter[1].getX(), output_shape.Parameter[1].getY(), output_shape.Parameter[1].getZ()));
    circumscribed_aabb.Maximum += nPhysics::Math::Vector3(output_shape.Parameter[2].getX(), output_shape.Parameter[2].getY(), output_shape.Parameter[2].getZ());
    circumscribed_aabb.Minimum -= nPhysics::Math::Vector3(output_shape.Parameter[2].getX(), output_shape.Parameter[2].getY(), output_shape.Parameter[2].getZ());
}

__attribute__((weak)) void nPhysics::SHAPE::TransformOBB(nPhysics::SHAPE& output_shape, nPhysics::AABB& circumscribed_aabb, const nPhysics::SHAPE& input_shape, const nPhysics::Math::Matrix& transform_matrix) {
    DDON_STUB("nPhysics::SHAPE::TransformOBB")
    /* stub */
}

void nPhysics::SHAPE::TransformLineSegment(nPhysics::SHAPE& output_shape, nPhysics::AABB& circumscribed_aabb, const nPhysics::SHAPE& input_shape, const nPhysics::Math::Matrix& transform_matrix) {
    const nPhysics::Math::Vector3 t0(input_shape.Parameter[0].getX(), input_shape.Parameter[0].getY(), input_shape.Parameter[0].getZ());
    output_shape.Parameter[0] = nPhysics::Math::Vector3(
        t0.getX() * transform_matrix[0].getX() + transform_matrix[3].getX() + t0.getY() * transform_matrix[1].getX() + t0.getZ() * transform_matrix[2].getX(),
        t0.getX() * transform_matrix[0].getY() + transform_matrix[3].getY() + t0.getY() * transform_matrix[1].getY() + t0.getZ() * transform_matrix[2].getY(),
        t0.getX() * transform_matrix[0].getZ() + transform_matrix[3].getZ() + t0.getY() * transform_matrix[1].getZ() + t0.getZ() * transform_matrix[2].getZ());
    const nPhysics::Math::Vector3 t1(input_shape.Parameter[1].getX(), input_shape.Parameter[1].getY(), input_shape.Parameter[1].getZ());
    output_shape.Parameter[1] = nPhysics::Math::Vector3(
        t1.getX() * transform_matrix[0].getX() + transform_matrix[3].getX() + t1.getY() * transform_matrix[1].getX() + t1.getZ() * transform_matrix[2].getX(),
        t1.getX() * transform_matrix[0].getY() + transform_matrix[3].getY() + t1.getY() * transform_matrix[1].getY() + t1.getZ() * transform_matrix[2].getY(),
        t1.getX() * transform_matrix[0].getZ() + transform_matrix[3].getZ() + t1.getY() * transform_matrix[1].getZ() + t1.getZ() * transform_matrix[2].getZ());
    circumscribed_aabb.Maximum = nPhysics::Math::Vector3(output_shape.Parameter[0].getX(), output_shape.Parameter[0].getY(), output_shape.Parameter[0].getZ()).maximize(nPhysics::Math::Vector3(output_shape.Parameter[1].getX(), output_shape.Parameter[1].getY(), output_shape.Parameter[1].getZ()));
    circumscribed_aabb.Minimum = nPhysics::Math::Vector3(output_shape.Parameter[0].getX(), output_shape.Parameter[0].getY(), output_shape.Parameter[0].getZ()).minimize(nPhysics::Math::Vector3(output_shape.Parameter[1].getX(), output_shape.Parameter[1].getY(), output_shape.Parameter[1].getZ()));
}

nPhysics::AABB nPhysics::SHAPE::GetCircumscribedAABBForSphere(const nPhysics::SHAPE& shape) {
    nPhysics::AABB output_aabb;
    const f32 t0 = shape.Parameter[0].mF32[0];
    const f32 t1 = shape.Parameter[0].mF32[1];
    const f32 t2 = shape.Parameter[0].mF32[2];
    const f32 t3 = shape.Parameter[1].mF32[0];
    const f32 t4 = shape.Parameter[1].mF32[1];
    const f32 t5 = shape.Parameter[1].mF32[2];
    output_aabb.Maximum.mF32[0] = t3 + t0;
    output_aabb.Maximum.mF32[1] = t4 + t1;
    output_aabb.Maximum.mF32[2] = t5 + t2;
    output_aabb.Minimum.mF32[0] = t0 - t3;
    output_aabb.Minimum.mF32[1] = t1 - t4;
    output_aabb.Minimum.mF32[2] = t2 - t5;
    return output_aabb;
}

nPhysics::AABB nPhysics::SHAPE::GetCircumscribedAABBForCapsuleOrCylinder(const nPhysics::SHAPE& shape) {
    nPhysics::AABB output_aabb;
    const f32 t0 = shape.Parameter[0].mF32[0];
    const f32 t1 = shape.Parameter[0].mF32[1];
    const f32 t2 = shape.Parameter[0].mF32[2];
    const f32 t3 = shape.Parameter[1].mF32[0];
    const f32 t4 = shape.Parameter[1].mF32[1];
    const f32 t5 = shape.Parameter[1].mF32[2];
    const f32 t6 = t0 > t3 ? t0 : t3;
    const f32 t7 = t1 > t4 ? t1 : t4;
    const f32 t8 = t2 > t5 ? t2 : t5;
    const f32 t9 = t0 < t3 ? t0 : t3;
    const f32 t10 = t1 < t4 ? t1 : t4;
    const f32 t11 = t2 < t5 ? t2 : t5;
    const f32 t12 = shape.Parameter[2].mF32[0];
    const f32 t13 = shape.Parameter[2].mF32[1];
    const f32 t14 = shape.Parameter[2].mF32[2];
    output_aabb.Maximum.mF32[0] = t12 + t6;
    output_aabb.Maximum.mF32[1] = t13 + t7;
    output_aabb.Maximum.mF32[2] = t14 + t8;
    output_aabb.Minimum.mF32[0] = t9 - t12;
    output_aabb.Minimum.mF32[1] = t10 - t13;
    output_aabb.Minimum.mF32[2] = t11 - t14;
    return output_aabb;
}

nPhysics::AABB nPhysics::SHAPE::GetCircumscribedAABBForOBB(const nPhysics::SHAPE& shape) {
    nPhysics::AABB output_aabb;
    nPhysics::Math::Vector3 axis[3];
    nPhysics::Math::Vector3 vertex[8];
    axis[0] = nPhysics::Math::Vector3(shape.Parameter[1]) * shape.Parameter[1].getW();
    axis[1] = nPhysics::Math::Vector3(shape.Parameter[2]) * shape.Parameter[2].getW();
    axis[2] = nPhysics::Math::Vector3(shape.Parameter[3]) * shape.Parameter[3].getW();
    vertex[0] = axis[0] + axis[1] - axis[2];
    vertex[1] = axis[0] - axis[1] - axis[2];
    vertex[2] = axis[0] + axis[1] + axis[2];
    vertex[3] = axis[0] - axis[1] + axis[2];
    vertex[4] = -vertex[0];
    vertex[5] = -vertex[1];
    vertex[6] = -vertex[2];
    vertex[7] = -vertex[3];
    nPhysics::Math::Vector3 max_extent;
    max_extent = vertex[0].maximize(vertex[1]);
    max_extent = max_extent.maximize(vertex[2]);
    max_extent = max_extent.maximize(vertex[3]);
    max_extent = max_extent.maximize(vertex[4]);
    max_extent = max_extent.maximize(vertex[5]);
    max_extent = max_extent.maximize(vertex[6]);
    max_extent = max_extent.maximize(vertex[7]);
    output_aabb.Maximum = shape.Parameter[0];
    output_aabb.Minimum = shape.Parameter[0];
    output_aabb.Maximum += max_extent;
    output_aabb.Minimum -= max_extent;
    return output_aabb;
}

nPhysics::AABB nPhysics::SHAPE::GetCircumscribedAABBForLineSegment(const nPhysics::SHAPE& shape) {
    nPhysics::AABB output_aabb;
    output_aabb.Maximum = nPhysics::Math::Vector3(shape.Parameter[0].getX(), shape.Parameter[0].getY(), shape.Parameter[0].getZ()).maximize(nPhysics::Math::Vector3(shape.Parameter[1].getX(), shape.Parameter[1].getY(), shape.Parameter[1].getZ()));
    output_aabb.Minimum = nPhysics::Math::Vector3(shape.Parameter[0].getX(), shape.Parameter[0].getY(), shape.Parameter[0].getZ()).minimize(nPhysics::Math::Vector3(shape.Parameter[1].getX(), shape.Parameter[1].getY(), shape.Parameter[1].getZ()));
    return output_aabb;
}

nPhysics::Math::Vector3 nPhysics::SHAPE::GetSupportMappingSphere(const nPhysics::SHAPE& shape, const nPhysics::Math::Vector3& direction) {
    return nPhysics::Math::Vector3::MultiplyAdd(shape.Parameter[1], direction, shape.Parameter[0]);
}

nPhysics::Math::Vector3 nPhysics::SHAPE::GetSupportMappingCapsule(const nPhysics::SHAPE& shape, const nPhysics::Math::Vector3& direction) {
    nPhysics::Math::Vector3 result;
    result = direction.dot(shape.Parameter[0]) < direction.dot(shape.Parameter[1]) ? shape.Parameter[1] : shape.Parameter[0];
    result = nPhysics::Math::Vector3::MultiplyAdd(direction, shape.Parameter[2], result);
    return result;
}

nPhysics::Math::Vector3 nPhysics::SHAPE::GetSupportMappingCylinder(const nPhysics::SHAPE& shape, const nPhysics::Math::Vector3& direction) {
    nPhysics::Math::Vector3 result;
    result = direction.dot(shape.Parameter[0]) < direction.dot(shape.Parameter[1]) ? shape.Parameter[1] : shape.Parameter[0];
    const nPhysics::Math::Vector3 axis = shape.Parameter[1] - shape.Parameter[0];
    const nPhysics::Math::Vector3 normalize_axis = axis.normalize();
    const nPhysics::Math::Vector3 tangent = nPhysics::Math::Vector3::MultiplySubtract(normalize_axis, direction.dot(normalize_axis), direction);
    if (tangent.length2() < 0.001f) {
        return result;
    }
    return nPhysics::Math::Vector3::MultiplyAdd(tangent.normalize(), shape.Parameter[2], result);
}

nPhysics::Math::Vector3 nPhysics::SHAPE::GetSupportMappingOBB(const nPhysics::SHAPE& shape, const nPhysics::Math::Vector3& direction) {
    nPhysics::Math::Vector3 result;
    if (nPhysics::Math::Vector3(shape.Parameter[1]).dot(direction) < 0.0f) {
        result = nPhysics::Math::Vector3::MultiplySubtract(shape.Parameter[1], shape.Parameter[1].getW(), shape.Parameter[0]);
    } else {
        result = nPhysics::Math::Vector3::MultiplyAdd(shape.Parameter[1], shape.Parameter[1].getW(), shape.Parameter[0]);
    }
    if (nPhysics::Math::Vector3(shape.Parameter[2]).dot(direction) < 0.0f) {
        result = nPhysics::Math::Vector3::MultiplySubtract(shape.Parameter[2], shape.Parameter[2].getW(), result);
    } else {
        result = nPhysics::Math::Vector3::MultiplyAdd(shape.Parameter[2], shape.Parameter[2].getW(), result);
    }
    if (nPhysics::Math::Vector3(shape.Parameter[3]).dot(direction) < 0.0f) {
        result = nPhysics::Math::Vector3::MultiplySubtract(shape.Parameter[3], shape.Parameter[3].getW(), result);
    } else {
        result = nPhysics::Math::Vector3::MultiplyAdd(shape.Parameter[3], shape.Parameter[3].getW(), result);
    }
    return result;
}

nPhysics::Math::Vector3 nPhysics::SHAPE::GetSupportMappingTriangle(const nPhysics::SHAPE& shape, const nPhysics::Math::Vector3& direction) {
    const f32 dot1 = direction.dot(nPhysics::Math::Vector3(shape.Parameter[0]));
    const f32 dot2 = direction.dot(nPhysics::Math::Vector3(shape.Parameter[1]));
    const f32 dot3 = direction.dot(nPhysics::Math::Vector3(shape.Parameter[2]));
    if (dot1 > dot2) {
        if (dot1 > dot3) {
            return shape.Parameter[0];
        } else {
            return shape.Parameter[2];
        }
    } else {
        if (dot2 > dot3) {
            return shape.Parameter[1];
        } else {
            return shape.Parameter[2];
        }
    }
}

nPhysics::Math::Vector3 nPhysics::SHAPE::GetSupportMappingLineSegment(const nPhysics::SHAPE& shape, const nPhysics::Math::Vector3& direction) {
    const nPhysics::Math::Vector4& t0 = nPhysics::Math::Vector3(shape.Parameter[0].getX(), shape.Parameter[0].getY(), shape.Parameter[0].getZ()).dot(direction) < nPhysics::Math::Vector3(shape.Parameter[1].getX(), shape.Parameter[1].getY(), shape.Parameter[1].getZ()).dot(direction) ? shape.Parameter[1] : shape.Parameter[0];
    return nPhysics::Math::Vector3(t0.getX(), t0.getY(), t0.getZ());
}

nPhysics::Math::Vector3 nPhysics::SHAPE::GetInternalPositionSphereOrOBB(const nPhysics::SHAPE& shape) {
    return nPhysics::Math::Vector3(shape.Parameter[0].getX(), shape.Parameter[0].getY(), shape.Parameter[0].getZ());
}

nPhysics::Math::Vector3 nPhysics::SHAPE::GetInternalPositionCapsuleOrCylinderOrLineSegment(const nPhysics::SHAPE& shape) {
    nPhysics::Math::Vector3 result;
    result = shape.Parameter[0];
    result += shape.Parameter[1];
    result *= 0.5f;
    return result;
}

nPhysics::Math::Vector3 nPhysics::SHAPE::GetInternalPositionTriangle(const nPhysics::SHAPE& shape) {
    const nPhysics::Math::Vector3 scale(1.0f / 3.0f);
    const nPhysics::Math::Vector3 thickness = nPhysics::Math::Vector3(shape.Parameter[3]) * shape.Parameter[0].getW();
    return nPhysics::Math::Vector3::MultiplyAdd(shape.Parameter[0] + shape.Parameter[1] + shape.Parameter[2], scale, thickness);
}

nPhysics::SHAPE nPhysics::SHAPE::move(const nPhysics::Math::Vector3& offset) const {
    return MoveFunctionTable[Type](*this, offset);
}

nPhysics::SHAPE nPhysics::SHAPE::transform(nPhysics::AABB& circumscribed_aabb, const nPhysics::Math::Matrix& transform_matrix) const {
    nPhysics::SHAPE result;
    result.set_type(get_type());
    result.set_material_no(get_material_no());
    TransformFunctionTable[get_type()](result, circumscribed_aabb, *this, transform_matrix);
    return result;
}

nPhysics::Math::Vector3 nPhysics::SHAPE::get_support_mapping(const nPhysics::Math::Vector3& direction) const {
    return GetSupportMappingFunctionTable[Type](*this, direction);
}

nPhysics::Math::Vector3 nPhysics::SHAPE::get_internal_position() const {
    return GetInternalPositionFunctionTable[Type](*this);
}

nPhysics::Math::Vector3 nPhysics::SHAPE::get_internal_position_of_triangle() const {
    const nPhysics::Math::Vector3 scale(1.0f / 3.0f);
    return nPhysics::Math::Vector3(Parameter[0] + Parameter[1] + Parameter[2]) * scale;
}

void nPhysics::SHAPE::set(const MtSphere& sphere) {
    Type = TYPE_SPHERE;
    Attribute = 0;
    Parameter[0].load(sphere.pos);
    Parameter[1].load(sphere.r);
}

void nPhysics::SHAPE::set(const MtCapsule& capsule) {
    Type = TYPE_CAPSULE;
    Attribute = 0;
    Parameter[0].load(capsule.p0);
    Parameter[1].load(capsule.p1);
    Parameter[2].load(capsule.r);
}

void nPhysics::SHAPE::set(const MtCylinder& cylinder) {
    Type = TYPE_CYLINDER;
    Attribute = 0;
    Parameter[0].load(cylinder.p0);
    Parameter[1].load(cylinder.p1);
    Parameter[2].load(cylinder.r);
}

void nPhysics::SHAPE::set(const MtOBB& obb) {
    Type = TYPE_OBB;
    Attribute = 0;
    
    // workaround
    const unsigned char* t1 = reinterpret_cast<const unsigned char*>(&obb);
    f32* t2 = reinterpret_cast<f32*>(&Parameter[0]);
    f32* t3 = reinterpret_cast<f32*>(&Parameter[1]);
    f32* t4 = reinterpret_cast<f32*>(&Parameter[2]);
    f32* t5 = reinterpret_cast<f32*>(&Parameter[3]);
    
    t2[0] = *reinterpret_cast<const f32*>(t1 + 0x30);
    t2[1] = *reinterpret_cast<const f32*>(t1 + 0x34);
    t2[2] = *reinterpret_cast<const f32*>(t1 + 0x38);
    t2[3] = *reinterpret_cast<const f32*>(t1 + 0x3c);
    
    t3[0] = *reinterpret_cast<const f32*>(t1 + 0x00);
    t3[1] = *reinterpret_cast<const f32*>(t1 + 0x04);
    t3[2] = *reinterpret_cast<const f32*>(t1 + 0x08);
    t3[3] = *reinterpret_cast<const f32*>(t1 + 0x0c);
    
    t4[0] = *reinterpret_cast<const f32*>(t1 + 0x10);
    t4[1] = *reinterpret_cast<const f32*>(t1 + 0x14);
    t4[2] = *reinterpret_cast<const f32*>(t1 + 0x18);
    t4[3] = *reinterpret_cast<const f32*>(t1 + 0x1c);
    
    t5[0] = *reinterpret_cast<const f32*>(t1 + 0x20);
    t5[1] = *reinterpret_cast<const f32*>(t1 + 0x24);
    t5[2] = *reinterpret_cast<const f32*>(t1 + 0x28);
    t5[3] = *reinterpret_cast<const f32*>(t1 + 0x2c);
    
    t3[3] = *reinterpret_cast<const f32*>(t1 + 0x40);
    t4[3] = *reinterpret_cast<const f32*>(t1 + 0x44);
    t5[3] = *reinterpret_cast<const f32*>(t1 + 0x48);
}

void nPhysics::SHAPE::set(const MtTriangle& triangle, const MtVector3& normal, const u32 attribute) {
    set_type(TYPE_TRIANGLE);
    set_attribute(attribute);
    Parameter[0].load(triangle.p0);
    Parameter[1].load(triangle.p1);
    Parameter[2].load(triangle.p2);
    Parameter[3].load(normal);
    const nPhysics::Math::Vector3 edge12 = nPhysics::Math::Vector3(Parameter[1].getX(), Parameter[1].getY(), Parameter[1].getZ()) - nPhysics::Math::Vector3(Parameter[0].getX(), Parameter[0].getY(), Parameter[0].getZ());
    const nPhysics::Math::Vector3 edge13 = nPhysics::Math::Vector3(Parameter[2].getX(), Parameter[2].getY(), Parameter[2].getZ()) - nPhysics::Math::Vector3(Parameter[0].getX(), Parameter[0].getY(), Parameter[0].getZ());
    Parameter[0].setW(nPhysics::Math::Vector3(Parameter[3].getX(), Parameter[3].getY(), Parameter[3].getZ()).dot(-edge13.cross(edge12)) * -0.01f);
}

void nPhysics::SHAPE::get(MtSphere& sphere) const {
    // workaround
    f32* const t1 = reinterpret_cast<f32*>(&sphere);
    
    t1[0] = reinterpret_cast<const f32 (&)[4]>(Parameter[0])[0];
    t1[1] = reinterpret_cast<const f32 (&)[4]>(Parameter[0])[1];
    t1[2] = reinterpret_cast<const f32 (&)[4]>(Parameter[0])[2];
    t1[3] = reinterpret_cast<const f32 (&)[4]>(Parameter[1])[0];
}

void nPhysics::SHAPE::get(MtCapsule& capsule) const {
    f32* const t1 = reinterpret_cast<f32*>(&capsule);
    t1[0] = reinterpret_cast<const f32 (&)[4]>(Parameter[0])[0];
    t1[1] = reinterpret_cast<const f32 (&)[4]>(Parameter[0])[1];
    t1[2] = reinterpret_cast<const f32 (&)[4]>(Parameter[0])[2];
    t1[4] = reinterpret_cast<const f32 (&)[4]>(Parameter[1])[0];
    t1[5] = reinterpret_cast<const f32 (&)[4]>(Parameter[1])[1];
    t1[6] = reinterpret_cast<const f32 (&)[4]>(Parameter[1])[2];
    t1[8] = reinterpret_cast<const f32 (&)[4]>(Parameter[2])[0];
}

void nPhysics::SHAPE::get(MtCylinder& cylinder) const {
    // workaround
    f32* const t1 = reinterpret_cast<f32*>(&cylinder);
    t1[0] = reinterpret_cast<const f32 (&)[4]>(Parameter[0])[0];
    t1[1] = reinterpret_cast<const f32 (&)[4]>(Parameter[0])[1];
    t1[2] = reinterpret_cast<const f32 (&)[4]>(Parameter[0])[2];
    t1[4] = reinterpret_cast<const f32 (&)[4]>(Parameter[1])[0];
    t1[5] = reinterpret_cast<const f32 (&)[4]>(Parameter[1])[1];
    t1[6] = reinterpret_cast<const f32 (&)[4]>(Parameter[1])[2];
    t1[8] = reinterpret_cast<const f32 (&)[4]>(Parameter[2])[0];
}

void nPhysics::SHAPE::get(MtOBB& obb) const {
    // workaround
    unsigned char* t1 = reinterpret_cast<unsigned char*>(&obb);
    const f32* t2 = reinterpret_cast<const f32*>(&Parameter[0]);
    const f32* t3 = reinterpret_cast<const f32*>(&Parameter[1]);
    const f32* t4 = reinterpret_cast<const f32*>(&Parameter[2]);
    const f32* t5 = reinterpret_cast<const f32*>(&Parameter[3]);
    
    *reinterpret_cast<f32*>(t1 + 0x30) = t2[0];
    *reinterpret_cast<f32*>(t1 + 0x34) = t2[1];
    *reinterpret_cast<f32*>(t1 + 0x38) = t2[2];
    *reinterpret_cast<f32*>(t1 + 0x3c) = t2[3];
    
    *reinterpret_cast<f32*>(t1 + 0x00) = t3[0];
    *reinterpret_cast<f32*>(t1 + 0x04) = t3[1];
    *reinterpret_cast<f32*>(t1 + 0x08) = t3[2];
    *reinterpret_cast<f32*>(t1 + 0x0c) = t3[3];
    
    *reinterpret_cast<f32*>(t1 + 0x10) = t4[0];
    *reinterpret_cast<f32*>(t1 + 0x14) = t4[1];
    *reinterpret_cast<f32*>(t1 + 0x18) = t4[2];
    *reinterpret_cast<f32*>(t1 + 0x1c) = t4[3];
    
    *reinterpret_cast<f32*>(t1 + 0x20) = t5[0];
    *reinterpret_cast<f32*>(t1 + 0x24) = t5[1];
    *reinterpret_cast<f32*>(t1 + 0x28) = t5[2];
    *reinterpret_cast<f32*>(t1 + 0x2c) = t5[3];
    
    *reinterpret_cast<f32*>(t1 + 0x40) = t3[3];
    *reinterpret_cast<f32*>(t1 + 0x44) = t4[3];
    *reinterpret_cast<f32*>(t1 + 0x48) = t5[3];
}

void nPhysics::SHAPE::get(MtTriangle& triangle, MtVector3& normal, u32& attribute) const {
    // workaround
    f32* const t1 = reinterpret_cast<f32*>(&triangle);
    f32* const t2 = reinterpret_cast<f32*>(&normal);
    
    t1[0] = reinterpret_cast<const f32 (&)[4]>(Parameter[0])[0];
    t1[1] = reinterpret_cast<const f32 (&)[4]>(Parameter[0])[1];
    t1[2] = reinterpret_cast<const f32 (&)[4]>(Parameter[0])[2];
    t1[4] = reinterpret_cast<const f32 (&)[4]>(Parameter[1])[0];
    t1[5] = reinterpret_cast<const f32 (&)[4]>(Parameter[1])[1];
    t1[6] = reinterpret_cast<const f32 (&)[4]>(Parameter[1])[2];
    t1[8] = reinterpret_cast<const f32 (&)[4]>(Parameter[2])[0];
    t1[9] = reinterpret_cast<const f32 (&)[4]>(Parameter[2])[1];
    t1[10] = reinterpret_cast<const f32 (&)[4]>(Parameter[2])[2];
    t2[0] = reinterpret_cast<const f32 (&)[4]>(Parameter[3])[0];
    t2[1] = reinterpret_cast<const f32 (&)[4]>(Parameter[3])[1];
    t2[2] = reinterpret_cast<const f32 (&)[4]>(Parameter[3])[2];
    attribute = Attribute;
}

void nPhysics::SHAPE::get(MtLineSegment& line_segment) const {
    Parameter[0].store(line_segment.p0);
    Parameter[1].store(line_segment.p1);
}

