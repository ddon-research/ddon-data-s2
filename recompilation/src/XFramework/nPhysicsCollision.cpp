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

static __attribute__((used)) bool IntersectTriangleAlwaysTrue(const nPhysics::SHAPE& shape, const nPhysics::SHAPE& triangle) {
    return true;
}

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

__attribute__((weak)) bool nPhysics::Collision::ClosestSphereVsCapsule(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    DDON_STUB("nPhysics::Collision::ClosestSphereVsCapsule")
    return {};
}

__attribute__((weak)) bool nPhysics::Collision::ClosestSphereVsOBB(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    DDON_STUB("nPhysics::Collision::ClosestSphereVsOBB")
    return {};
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

__attribute__((weak)) bool nPhysics::Collision::ClosestCapsuleVsSphere(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    DDON_STUB("nPhysics::Collision::ClosestCapsuleVsSphere")
    return {};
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

__attribute__((weak)) bool nPhysics::Collision::ClosestCapsuleVsOBB(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    DDON_STUB("nPhysics::Collision::ClosestCapsuleVsOBB")
    return {};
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

__attribute__((weak)) bool nPhysics::Collision::ClosestOBBVsSphere(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    DDON_STUB("nPhysics::Collision::ClosestOBBVsSphere")
    return {};
}

__attribute__((weak)) bool nPhysics::Collision::ClosestOBBVsCapsule(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    DDON_STUB("nPhysics::Collision::ClosestOBBVsCapsule")
    return {};
}

__attribute__((weak)) bool nPhysics::Collision::ClosestLineSegmentVsSphere(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    DDON_STUB("nPhysics::Collision::ClosestLineSegmentVsSphere")
    return {};
}

__attribute__((weak)) bool nPhysics::Collision::ClosestLineSegmentVsCapsule(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    DDON_STUB("nPhysics::Collision::ClosestLineSegmentVsCapsule")
    return {};
}

__attribute__((weak)) bool nPhysics::Collision::ClosestLineSegmentVsCylinder(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    DDON_STUB("nPhysics::Collision::ClosestLineSegmentVsCylinder")
    return {};
}

__attribute__((weak)) bool nPhysics::Collision::ClosestLineSegmentVsOBB(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    DDON_STUB("nPhysics::Collision::ClosestLineSegmentVsOBB")
    return {};
}

bool nPhysics::Collision::IntersectTriangle(const nPhysics::SHAPE& shape, const nPhysics::SHAPE& triangle) {
    return IntersectTriangleFunctionTable[shape.get_type()](shape, triangle);
}

bool nPhysics::Collision::Closest(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    return ClosestFunctionTable[shape1.get_type()][shape2.get_type()](shape1, shape2, contact_info);
}

__attribute__((weak)) bool nPhysics::Collision::IntersectTriangleXenoCollide(const nPhysics::SHAPE& shape, const nPhysics::SHAPE& triangle) {
    DDON_STUB("nPhysics::Collision::IntersectTriangleXenoCollide")
    return {};
}

__attribute__((weak)) bool nPhysics::Collision::ClosestXenoCollide(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info) {
    DDON_STUB("nPhysics::Collision::ClosestXenoCollide")
    return {};
}

__attribute__((weak)) bool nPhysics::Collision::ContactXenoCollide(const nPhysics::SHAPE& shape1, const nPhysics::Math::Vector3& velocity1, const nPhysics::SHAPE& shape2, const nPhysics::Math::Vector3& velocity2, nPhysics::CONTACT_INFO& contact_info) {
    DDON_STUB("nPhysics::Collision::ContactXenoCollide")
    return {};
}

__attribute__((weak)) bool nPhysics::Collision::Closest(const MtTriangle& triangle, const MtVector3& normal, const u32 attribute, const MtSphere& sphere, nPhysics::CONTACT_INFO& contact_info) {
    DDON_STUB("nPhysics::Collision::Closest")
    return {};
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

