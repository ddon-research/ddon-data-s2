// Reconstructed from the game's DWARF debug information.
#include <new>
#include <float.h>
#include "nPhysicsCollision.h"
#include "../MT/MtCollision.h"
#include "../MT/MtCollisionDefine.h"
#include "../MT/MtGeomTriangle.h"
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive3D.h"
#include "nPhysicsMathVector3.h"
#include "nPhysicsShape.h"
#include "nPhysicsStruct.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static bool IntersectTriangleAlwaysTrue(const nPhysics::SHAPE& shape, const nPhysics::SHAPE& triangle);

bool nPhysics::Collision::ClosestSphereVsSphere(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    MtContact contact[2];
    MtSphere sphere1;
    MtSphere sphere2;
    shape1.get(sphere1);
    shape2.get(sphere2);
    if (MtCollision::closest(sphere1, sphere2, &contact[0], &contact[1])) {
        contact_info.Position1 = contact[1].pos;
        contact_info.Position2 = contact[0].pos;
        contact_info.Normal = contact[1].normal;
        contact_info.Distance = contact[0].distance;
        return true;
    }
    return false;
}

bool nPhysics::Collision::ClosestSphereVsCapsule(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    MtContact contact[2];
    MtSphere sphere;
    MtCapsule capsule;
    shape1.get(sphere);
    shape2.get(capsule);
    if (MtCollision::closest(capsule, sphere, &contact[1], &contact[0])) {
        contact_info.Position1 = contact[1].pos;
        contact_info.Position2 = contact[0].pos;
        if (contact[1].normal.lengthSq() < 0.001f) {
            MtVector3 distance = capsule.p0 - capsule.p1;
            if (distance.lengthSq() < 0.001f) {
                contact[1].normal = MtVector3::AxisX;
            } else {
                if (fabsf(distance.z) > 0.707106769f) {
                    f32 work = distance.y * distance.y + distance.z * distance.z;
                    f32 temp = 1.0f / sqrtf(work);
                    contact[1].normal.x = 0.0f;
                    contact[1].normal.y = -(temp * distance.z);
                    contact[1].normal.z = temp * distance.y;
                } else {
                    f32 work = distance.x * distance.x + distance.y * distance.y;
                    f32 temp = 1.0f / sqrtf(work);
                    contact[1].normal.x = -(temp * distance.y);
                    contact[1].normal.y = temp * distance.x;
                    contact[1].normal.z = 0.0f;
                }
                contact[1].normal = contact[1].normal.normalizeFast();
            }
        }
        contact_info.Normal = contact[1].normal;
        contact_info.Distance = contact[0].distance;
        return true;
    }
    return false;
}

bool nPhysics::Collision::ClosestSphereVsOBB(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    MtContact contact[2];
    MtSphere sphere;
    MtOBB obb;
    
    shape1.get(sphere);
    shape2.get(obb);
    
    const MtVector3& extent = obb.extent;
    const MtAABB local_aabb(-extent, extent);
    const MtMatrix inverse_rotation_matrix = obb.coord.transpose();
    const MtVector3 local_position = (sphere.getPosFast() - obb.coord.pos()).transformNormal(inverse_rotation_matrix);
    const MtSphere local_sphere(local_position, sphere.r);
    
    if (MtCollision::closest(local_sphere, local_aabb, &contact[0], &contact[1])) {
        contact_info.Position1 = contact[0].pos.transformNormal(obb.coord) + MtVector3(obb.coord.m[3]);
        contact_info.Position2 = contact[1].pos.transformNormal(obb.coord) + MtVector3(obb.coord.m[3]);
        contact_info.Normal = contact[1].normal.transformNormal(obb.coord);
        contact_info.Distance = contact[0].distance;
        return true;
    }
    
    return false;
}

bool nPhysics::Collision::ClosestSphereVsTriangle(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    MtSphere sphere;
    MtTriangle triangle;
    MtVector3 normal;
    u32 attribute;
    shape1.get(sphere);
    shape2.get(triangle, normal, attribute);
    return Closest(triangle, normal, attribute, sphere, contact_info);
}

bool nPhysics::Collision::Closest(const MtTriangle& triangle, const MtVector3& normal, const u32 attribute, const MtSphere& sphere, nPhysics::CONTACT_INFO& contact_info) {
    u32 code = Closest(triangle, normal, attribute, sphere.pos, contact_info);
    if (sphere.r + 0.001f > contact_info.Distance) {
        const f32 normal_dot = normal.x * contact_info.Normal.x + normal.y * contact_info.Normal.y + normal.z * contact_info.Normal.z;
        if (normal_dot < 0.9f && normal_dot > -0.9f) {
            switch (code) {
            case 1: if (!(attribute & 2)) { return false; } break;
            case 4: if (!(attribute & 16)) { return false; } break;
            case 2: if (!(attribute & 4)) { return false; } break;
            case 3: if (!(attribute & 8)) { return false; } break;
            case 5: if (!(attribute & 32)) { return false; } break;
            case 6: if (!(attribute & 64)) { return false; } break;
            }
        }
        bool back = normal_dot < 0.0f;
        if (code == 0) {
            if (back) {
                contact_info.Normal = normal;
                contact_info.Distance = -(contact_info.Distance + sphere.r);
            } else {
                contact_info.Distance = contact_info.Distance - sphere.r;
            }
            contact_info.Position1 = MtVector3(contact_info.Position2) + normal * contact_info.Distance;
        } else if (back) {
            f32 line_t;
            MtLine line(MtVector3(contact_info.Position2) + (normal * sphere.r) * 2.0f, MtVector3(contact_info.Position2));
            if (!MtCollision::find(line, sphere, &line_t, nullptr, nullptr)) { return false; }
            contact_info.Position1 = line.getPos(line_t);
            contact_info.Distance = -(MtVector3(contact_info.Position1) - MtVector3(contact_info.Position2)).length();
        } else {
            f32 line_t;
            MtLine line(MtVector3(contact_info.Position2) - normal * sphere.r, MtVector3(contact_info.Position2));
            if (!MtCollision::find(line, sphere, &line_t, nullptr, nullptr)) { return false; }
            contact_info.Position1 = line.getPos(line_t);
            contact_info.Distance = -(MtVector3(contact_info.Position1) - MtVector3(contact_info.Position2)).length();
        }
        return true;
    }
    return false;
}

bool nPhysics::Collision::ClosestCapsuleVsSphere(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    CONTACT_INFO work_contact_info;
    if (ClosestSphereVsCapsule(shape2, shape1, work_contact_info)) {
        contact_info.Position1 = work_contact_info.Position2;
        contact_info.Position2 = work_contact_info.Position1;
        contact_info.Normal = -MtVector3(work_contact_info.Normal);
        contact_info.Distance = work_contact_info.Distance;
        return true;
    }
    return false;
}

bool nPhysics::Collision::ClosestCapsuleVsCapsule(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    MtContact contact[2];
    MtCapsule capsule1;
    MtCapsule capsule2;
    shape1.get(capsule1);
    shape2.get(capsule2);
    if (MtCollision::closest(capsule1, capsule2, &contact[0], &contact[1])) {
        contact_info.Position1 = contact[0].pos;
        contact_info.Position2 = contact[1].pos;
        contact_info.Normal = contact[1].normal;
        contact_info.Distance = contact[0].distance;
        return true;
    }
    return false;
}

bool nPhysics::Collision::ClosestCapsuleVsOBB(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    MtContact contact[2];
    MtCapsule capsule;
    MtOBB obb;
    shape1.get(capsule);
    shape2.get(obb);
    const MtVector3& extent = obb.extent;
    const MtAABB local_aabb(-extent, extent);
    const MtMatrix inverse_rotation_matrix(
        obb.coord.m[0].x, obb.coord.m[1].x, obb.coord.m[2].x, 0.0f,
        obb.coord.m[0].y, obb.coord.m[1].y, obb.coord.m[2].y, 0.0f,
        obb.coord.m[0].z, obb.coord.m[1].z, obb.coord.m[2].z, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f);
    const MtCapsule local_capsule(
        (capsule.p0 - obb.coord.pos()).transformNormal(inverse_rotation_matrix),
        (capsule.p1 - obb.coord.pos()).transformNormal(inverse_rotation_matrix),
        capsule.r);
    if (MtCollision::closest(local_aabb, local_capsule, &contact[1], &contact[0])) {
        contact_info.Position1 = contact[0].pos.transformNormal(obb.coord) + obb.coord.pos();
        contact_info.Position2 = contact[1].pos.transformNormal(obb.coord) + obb.coord.pos();
        contact_info.Normal = contact[1].normal.transformNormal(obb.coord);
        contact_info.Distance = contact[0].distance;
        return true;
    }
    return false;
}

bool nPhysics::Collision::ClosestCapsuleVsTriangle(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    MtCapsule capsule;
    MtTriangle triangle;
    MtVector3 normal;
    u32 attribute;
    shape1.get(capsule);
    shape2.get(triangle, normal, attribute);
    return Closest(triangle, normal, attribute, capsule, contact_info);
}

bool nPhysics::Collision::Closest(const MtTriangle& triangle, const MtVector3& normal, const u32 attribute, const MtCapsule& capsule, nPhysics::CONTACT_INFO& contact_info) {
    f32 length = (capsule.p0 - capsule.p1).length();
    if (length < 0.001f) {
        MtSphere sphere;
        sphere.pos = capsule.p0;
        sphere.r = capsule.r;
        return Closest(triangle, normal, attribute, sphere, contact_info);
    }
    if (Closest(triangle, normal, attribute, MtLineSegment(capsule.p0, capsule.p1), contact_info)) {
        f32 distance = contact_info.Distance - capsule.r;
        if (distance < -0.001f) {
            const nPhysics::Math::Vector3 position(contact_info.Position1);
            const nPhysics::Math::Vector3 contact_normal(contact_info.Normal);
            const f32 radius = capsule.r;
            nPhysics::Math::Vector3::MultiplySubtract(contact_normal, radius, position).store(contact_info.Position1);
            contact_info.Distance = distance;
            return true;
        }
    }
    return false;
}

bool nPhysics::Collision::ClosestOBBVsSphere(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    CONTACT_INFO work_contact_info;
    if (ClosestSphereVsOBB(shape2, shape1, work_contact_info)) {
        contact_info.Position1 = work_contact_info.Position2;
        contact_info.Position2 = work_contact_info.Position1;
        contact_info.Normal = -MtVector3(work_contact_info.Normal);
        contact_info.Distance = work_contact_info.Distance;
        return true;
    }
    return false;
}

bool nPhysics::Collision::ClosestOBBVsCapsule(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    CONTACT_INFO work_contact_info;
    if (ClosestCapsuleVsOBB(shape2, shape1, work_contact_info)) {
        contact_info.Position1 = work_contact_info.Position2;
        contact_info.Position2 = work_contact_info.Position1;
        contact_info.Normal = -MtVector3(work_contact_info.Normal);
        contact_info.Distance = work_contact_info.Distance;
        return true;
    }
    return false;
}

bool nPhysics::Collision::ClosestLineSegmentVsSphere(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    MtLineSegment line_segment;
    MtSphere sphere;
    f32 t;
    MtContact contact;
    shape1.get(line_segment);
    shape2.get(sphere);
    if (MtCollision::closest(sphere, line_segment, &contact, &t)) {
        contact_info.Position1 = contact.pos + contact.normal * contact.distance;
        contact_info.Position2 = contact.pos;
        contact_info.Normal = -contact.normal;
        contact_info.Distance = contact.distance;
        contact_info.MaterialNo1 = 0;
        contact_info.MaterialNo2 = shape2.get_material_no();
        return true;
    }
    return false;
}

bool nPhysics::Collision::ClosestLineSegmentVsCapsule(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    MtLineSegment line_segment;
    MtCapsule capsule;
    f32 t;
    MtContact contact;
    shape1.get(line_segment);
    shape2.get(capsule);
    if (MtCollision::closest(capsule, line_segment, &contact, &t)) {
        contact_info.Position1 = contact.pos + contact.normal * contact.distance;
        contact_info.Position2 = contact.pos;
        contact_info.Normal = -contact.normal;
        contact_info.Distance = contact.distance;
        contact_info.MaterialNo1 = 0;
        contact_info.MaterialNo2 = shape2.get_material_no();
        return true;
    }
    return false;
}

bool nPhysics::Collision::ClosestLineSegmentVsCylinder(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    MtLineSegment line_segment;
    MtCylinder cylinder;
    f32 t;
    MtContact contact;
    shape1.get(line_segment);
    shape2.get(cylinder);
    if (MtCollision::closest(cylinder, line_segment, &contact, &t)) {
        contact_info.Position1 = contact.pos + contact.normal * contact.distance;
        contact_info.Position2 = contact.pos;
        contact_info.Normal = -contact.normal;
        contact_info.Distance = contact.distance;
        contact_info.MaterialNo1 = 0;
        contact_info.MaterialNo2 = shape2.get_material_no();
        return true;
    }
    return false;
}

bool nPhysics::Collision::ClosestLineSegmentVsOBB(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    MtLineSegment line_segment;
    MtOBB obb;
    f32 t;
    MtContact contact;
    
    shape1.get(line_segment);
    shape2.get(obb);
    
    const MtAABB local_aabb(-obb.extent, obb.extent);
    const MtMatrix& obb_matrix = obb.coord;
    const MtMatrix inverse_rotation_matrix = obb_matrix.transpose();
    const MtVector3 obb_position = obb_matrix.pos();
    const MtLineSegment local_line_segment(
        (line_segment.p0 - obb_position).transformNormal(inverse_rotation_matrix),
        (line_segment.p1 - obb_position).transformNormal(inverse_rotation_matrix));
    
    if (MtCollision::closest(local_aabb, local_line_segment, &contact, &t)) {
        contact_info.Position1 = obb_position + (contact.pos + contact.normal * contact.distance).transformNormal(obb_matrix);
        contact_info.Position2 = obb_position + contact.pos.transformNormal(obb_matrix);
        contact_info.Normal = -contact.normal.transformNormal(obb_matrix);
        contact_info.Distance = contact.distance;
        contact_info.MaterialNo1 = 0;
        contact_info.MaterialNo2 = shape2.get_material_no();
        return true;
    }
    
    return false;
}

static __attribute__((used)) bool IntersectTriangleAlwaysTrue(const nPhysics::SHAPE& shape, const nPhysics::SHAPE& triangle) {
    return true;
}

__attribute__((weak)) bool nPhysics::Collision::IntersectTriangleXenoCollide(const nPhysics::SHAPE& shape, const nPhysics::SHAPE& triangle) {
    DDON_STUB("nPhysics::Collision::IntersectTriangleXenoCollide")
    return {};
}

bool nPhysics::Collision::IntersectTriangle(const nPhysics::SHAPE& shape, const nPhysics::SHAPE& triangle) {
    return IntersectTriangleFunctionTable[shape.get_type()](shape, triangle);
}

__attribute__((weak)) bool nPhysics::Collision::ClosestXenoCollide(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    DDON_STUB("nPhysics::Collision::ClosestXenoCollide")
    return {};
}

bool nPhysics::Collision::Closest(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    return ClosestFunctionTable[shape1.get_type()][shape2.get_type()](shape1, shape2, contact_info);
}

__attribute__((weak)) bool nPhysics::Collision::ContactXenoCollide(const nPhysics::SHAPE& shape1, const nPhysics::Math::Vector3& velocity1, const nPhysics::SHAPE& shape2, const nPhysics::Math::Vector3& velocity2, nPhysics::CONTACT_INFO& contact_info) {
    DDON_STUB("nPhysics::Collision::ContactXenoCollide")
    return {};
}

__attribute__((weak)) u32 nPhysics::Collision::Closest(const MtTriangle& triangle, const MtVector3& normal, const u32 attribute, const MtVector3& vertex, nPhysics::CONTACT_INFO& contact_info) {
    DDON_STUB("nPhysics::Collision::Closest")
    return {};
}

__attribute__((weak)) bool nPhysics::Collision::Closest(const MtTriangle& triangle, const MtVector3& normal, const u32 attribute, const MtLineSegment& segment, nPhysics::CONTACT_INFO& contact_info) {
    DDON_STUB("nPhysics::Collision::Closest")
    return {};
}

void nPhysics::Collision::MergeScrollContactInfo(nPhysics::CONTACT_INFO* output_contact_info, const nPhysics::CONTACT_INFO& input_contact_info, const s32 rigid_body_material_id, const s32 scroll_material_id) {
    const nPhysics::CUBE_MAP_ID cube_map_id = LookUpCubeMap(MtVector3(input_contact_info.Normal));
    u32 index = 4;
    f32 minimum_depth = -FLT_MAX;
    u32 minimum_index = 0;
    for (u32 k = 0; k < 4; k++) {
        if (output_contact_info[k].Distance > 0.0f) {
            index = k;
            break;
        }
        if (output_contact_info[k].Distance > minimum_depth) {
            minimum_depth = output_contact_info[k].Distance;
            minimum_index = k;
        }
    }
    if (index != 4) {
        output_contact_info[index] = input_contact_info;
        output_contact_info[index].MaterialNo1 = rigid_body_material_id;
        output_contact_info[index].MaterialNo2 = scroll_material_id;
        output_contact_info[index].CubeMapID = cube_map_id;
    } else if (minimum_depth > input_contact_info.Distance) {
        output_contact_info[minimum_index] = input_contact_info;
        output_contact_info[minimum_index].MaterialNo1 = rigid_body_material_id;
        output_contact_info[minimum_index].MaterialNo2 = scroll_material_id;
        output_contact_info[minimum_index].CubeMapID = cube_map_id;
    }
}

inline nPhysics::CUBE_MAP_ID nPhysics::Collision::LookUpCubeMap(const MtVector3& normal) {
    // unproven
    nPhysics::CUBE_MAP_ID result;
    switch (MtCollisionUtil::getVec3MaxElementID(normal.abs())) {
    case 0:
        result = normal.x < 0.0f ? CUBE_MAP_ID_RIGHT : CUBE_MAP_ID_LEFT;
        break;
    case 1:
        result = normal.y < 0.0f ? CUBE_MAP_ID_BOTTOM : CUBE_MAP_ID_TOP;
        break;
    case 2:
        result = normal.z < 0.0f ? CUBE_MAP_ID_BACK : CUBE_MAP_ID_FRONT;
        break;
    default:
        result = CUBE_MAP_ID_INVALID;
        break;
    }
    return result;
}

