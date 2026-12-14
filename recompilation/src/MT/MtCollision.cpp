// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtCollision.h"
#include "MtCollisionDefine.h"
#include "MtCollisionGjk.h"
#include "MtCollisionMath.h"
#include "MtCollisionPrimitive3D.h"
#include "MtMath.h"
#include "MtPrimitive3D.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

bool MtCollision::intersect(const MtLine& line, const MtVector3& pos, f32 epsilon) {
    return epsilon > MtCollision::sqrDistance(line, pos, static_cast<f32*>(nullptr));
}

bool MtCollision::intersect(const MtLine& line0, const MtLine& line1, f32 epsilon) {
    return epsilon > MtCollision::sqrDistance(line0, line1, static_cast<f32*>(nullptr), static_cast<f32*>(nullptr), 0.001f);
}

bool MtCollision::intersect(const MtLine& line, const MtRay& ray, f32 epsilon) {
    return epsilon > MtCollision::sqrDistance(ray, line, static_cast<f32*>(nullptr), static_cast<f32*>(nullptr), 0.001f);
}

bool MtCollision::intersect(const MtLine& line, const MtLineSegment& ls, f32 epsilon) {
    return epsilon > MtCollision::sqrDistance(ls, line, static_cast<f32*>(nullptr), static_cast<f32*>(nullptr), 0.001f);
}

bool MtCollision::intersect(const MtLine& line, const MtPlane& plane) {
    if ((((plane.normal.x * line.dir.x) + (plane.normal.y * line.dir.y)) + (plane.normal.z * line.dir.z)) > -1e-5f) {
        if (1e-5f > (((plane.normal.x * line.dir.x) + (plane.normal.y * line.dir.y)) + (plane.normal.z * line.dir.z))) {
            return 1.1920929e-7f >= __builtin_fabsf(plane.dist + (((plane.normal.x * line.from.x) + (plane.normal.y * line.from.y)) + (plane.normal.z * line.from.z)));
        }
    }
    return true;
}

__attribute__((weak)) bool MtCollision::intersect(const MtLine& line, const MtPlane& plane, f32& t) {
    // Approximate from the ELF
    const f32 t0 = plane.normal.x;
    const f32 t1 = plane.normal.y;
    const f32 t2 = plane.normal.z;
    const f32 t3 = line.from.x;
    const f32 t4 = line.from.y;
    const f32 t5 = line.from.z;
    const f32 t6 = plane.dist;
    if ((((t0 * line.dir.x) + (t1 * line.dir.y)) + (t2 * line.dir.z)) > -1e-5f) {
        if (1e-5f > (((t0 * line.dir.x) + (t1 * line.dir.y)) + (t2 * line.dir.z))) {
            t = 3.4028235e38f;
            return 1.1920929e-7f >= __builtin_fabsf(t6 + (((t0 * t3) + (t1 * t4)) + (t2 * t5)));
        }
    }
    t = (-(t6 + (((t0 * t3) + (t1 * t4)) + (t2 * t5)))) / (((t0 * line.dir.x) + (t1 * line.dir.y)) + (t2 * line.dir.z));
    return true;
}

bool MtCollision::intersect(const MtRay& ray, const MtVector3& pos, f32 epsilon) {
    return epsilon > MtCollision::sqrDistance(ray, pos, static_cast<f32*>(nullptr));
}

bool MtCollision::intersect(const MtRay& ray, const MtLine& line, f32 epsilon) {
    return epsilon > MtCollision::sqrDistance(ray, line, static_cast<f32*>(nullptr), static_cast<f32*>(nullptr), 0.001f);
}

bool MtCollision::intersect(const MtRay& ray0, const MtRay& ray1, f32 epsilon) {
    return epsilon > MtCollision::sqrDistance(ray0, ray1, static_cast<f32*>(nullptr), static_cast<f32*>(nullptr), 0.001f);
}

bool MtCollision::intersect(const MtRay& ray, const MtLineSegment& ls, f32 epsilon) {
    return epsilon > MtCollision::sqrDistance(ray, ls, static_cast<f32*>(nullptr), static_cast<f32*>(nullptr), 0.001f);
}

bool MtCollision::intersect(const MtRay& ray, const MtPlane& plane) {
    if ((((plane.normal.x * ray.dir.x) + (plane.normal.y * ray.dir.y)) + (plane.normal.z * ray.dir.z)) > -1e-5f) {
        if (1e-5f > (((plane.normal.x * ray.dir.x) + (plane.normal.y * ray.dir.y)) + (plane.normal.z * ray.dir.z))) {
            return false;
        }
    }
    return ((-(plane.dist + (((plane.normal.x * ray.from.x) + (plane.normal.y * ray.from.y)) + (plane.normal.z * ray.from.z)))) / (((plane.normal.x * ray.dir.x) + (plane.normal.y * ray.dir.y)) + (plane.normal.z * ray.dir.z))) >= 0.0f;
}

__attribute__((weak)) bool MtCollision::intersect(const MtRay& ray, const MtPlane& plane, f32& t) {
    const f32 epsilon = 1e-5f;
    const f32 a = (plane.normal.x * ray.dir.x + plane.normal.y * ray.dir.y) + plane.normal.z * ray.dir.z;
    if (a > -epsilon && epsilon > a) {
        t = 3.4028235e38f;
        return false;
    }
    t = -((plane.normal.x * ray.from.x + plane.normal.y * ray.from.y) + plane.normal.z * ray.from.z + plane.dist) / a;
    return t >= 0.0f;
}

bool MtCollision::intersect(const MtRayY& rayY, const MtPlane& plane) {
    // Approximate from the ELF
    if (1e-5f > __builtin_fabsf(plane.normal.y * rayY.dir)) {
        return false;
    } else {
        if (0.0f > ((-(plane.dist + (((plane.normal.y * rayY.from.y) + (plane.normal.x * rayY.from.x)) + (plane.normal.z * rayY.from.z)))) / (plane.normal.y * rayY.dir))) {
            return false;
        } else {
            return true;
        }
    }
}

bool MtCollision::intersect(const MtRayY& rayY, const MtTriangle& triangle) {
    return MtCollision::find(rayY, triangle, static_cast<f32*>(nullptr), static_cast<MtContact*>(nullptr), static_cast<MtContact*>(nullptr));
}

bool MtCollision::intersect(const MtLineSegment& ls, const MtVector3& pos, f32 epsilon) {
    return epsilon > MtCollision::sqrDistance(ls, pos, static_cast<f32*>(nullptr));
}

bool MtCollision::intersect(const MtLineSegment& ls, const MtLine& line, f32 epsilon) {
    return epsilon > MtCollision::sqrDistance(ls, line, static_cast<f32*>(nullptr), static_cast<f32*>(nullptr), 0.001f);
}

bool MtCollision::intersect(const MtLineSegment& ls, const MtRay& ray, f32 epsilon) {
    f32 t1 = MtCollision::sqrDistance(ray, ls, static_cast<f32*>(nullptr), static_cast<f32*>(nullptr), 0.001f);
    return 1.1920929e-7f > t1;
}

bool MtCollision::intersect(const MtLineSegment& ls0, const MtLineSegment& ls1, f32 epsilon) {
    return epsilon > MtCollision::sqrDistance(ls0, ls1, static_cast<f32*>(nullptr), static_cast<f32*>(nullptr), 0.001f);
}

__attribute__((weak)) bool MtCollision::intersect(const MtLineSegment& ls, const MtPlane& plane) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtLineSegment& ls, const MtPlane& plane, f32& t, const f32 Epsilon) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

bool MtCollision::intersect(const MtSphere& s0, const MtVector3& pos) {
    return (s0.r * s0.r) >= ((((pos.x - s0.pos.x) * (pos.x - s0.pos.x)) + ((pos.y - s0.pos.y) * (pos.y - s0.pos.y))) + ((pos.z - s0.pos.z) * (pos.z - s0.pos.z)));
}

__attribute__((weak)) bool MtCollision::intersect(const MtSphere& s0, const MtLine& line) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtSphere& s0, const MtRay& ray) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtSphere& s0, const MtLineSegment& ls) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

bool MtCollision::intersect(const MtSphere& s0, const MtSphere& s1) {
    return ((s0.r + s1.r) * (s0.r + s1.r)) >= ((((s1.pos.x - s0.pos.x) * (s1.pos.x - s0.pos.x)) + ((s1.pos.y - s0.pos.y) * (s1.pos.y - s0.pos.y))) + ((s1.pos.z - s0.pos.z) * (s1.pos.z - s0.pos.z)));
}

__attribute__((weak)) bool MtCollision::intersect(const MtSphere& s, const MtOBB& obb) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtCapsule& capsule, const MtVector3& pos) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtCapsule& capsule, const MtLine& line) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtCapsule& capsule, const MtRay& ray) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtCapsule& capsule, const MtLineSegment& ls) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtCapsule& capsule, const MtSphere& sphere) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtCapsule& capsule0, const MtCapsule& capsule1) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtCapsule& capsule, const MtAABB& aabb) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtCapsule& capsule, const MtOBB& obb) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtCapsule& capsule, const MtPlane& plane) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

bool MtCollision::intersect(const MtAABB& aabb, const MtLine& line) {
    f32 line_t;
    return MtCollision::intersect(aabb, line, &line_t);
}

bool MtCollision::intersect(const MtAABB& aabb, const MtRay& ray) {
    f32 line_t;
    return MtCollision::intersect(aabb, ray, &line_t);
}

bool MtCollision::intersect(const MtAABB& aabb, const MtLineSegment& ls) {
    f32 line_t;
    return MtCollision::intersect(aabb, ls, &line_t);
}

__attribute__((weak)) bool MtCollision::intersect(const MtAABB& aabb, const MtSphere& sphere) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtAABB& aabb, const MtOBB& obb) {
    MtOBB aabbOBB;
    const MtVector3 t1 = aabb.maxpos + aabb.minpos;
    const MtVector3 t6(t1.x * 0.5f, t1.y * 0.5f, t1.z * 0.5f);
    aabbOBB.extent = aabb.maxpos - t6;
    aabbOBB.coord.m[0].x = 1.0f;
    new (&aabbOBB.coord.m[0].y) MtFloat4(0.0f, 0.0f, 0.0f, 0.0f);
    aabbOBB.coord.m[1].y = 1.0f;
    new (&aabbOBB.coord.m[1].z) MtFloat4(0.0f, 0.0f, 0.0f, 0.0f);
    aabbOBB.coord.m[2].z = 1.0f;
    aabbOBB.coord.m[2].w = 0.0f;
    aabbOBB.coord.m[3].x = t6.x;
    aabbOBB.coord.m[3].y = t6.y;
    aabbOBB.coord.m[3].z = t6.z;
    aabbOBB.coord.m[3].w = 1.0f;
    
    alignas(MtContact) unsigned char t2[sizeof(MtContact)];
    MtContact& t3 = *reinterpret_cast<MtContact*>(t2);
    new (&t3.pos) MtVector3();
    new (&t3.normal) MtVector3();
    t3.distance = 3.40282347e+38f;
    t3.toi = 0.0f;
    t3.bFind = false;
    
    alignas(MtContact) unsigned char t4[sizeof(MtContact)];
    MtContact& t5 = *reinterpret_cast<MtContact*>(t4);
    new (&t5.pos) MtVector3();
    new (&t5.normal) MtVector3();
    t5.distance = 3.40282347e+38f;
    t5.toi = 0.0f;
    t5.bFind = false;
    return MtCollision::closestCore(aabbOBB, obb, t3, t5, true, false);
}

bool MtCollision::intersect(const MtAABB& aabb, const MtPlane& plane) {
    return (((__builtin_fabsf(plane.normal.x) * (aabb.maxpos.x - (0.5f * (aabb.maxpos.x + aabb.minpos.x)))) + (__builtin_fabsf(plane.normal.y) * (aabb.maxpos.y - (0.5f * (aabb.maxpos.y + aabb.minpos.y))))) + (__builtin_fabsf(plane.normal.z) * (aabb.maxpos.z - (0.5f * (aabb.maxpos.z + aabb.minpos.z))))) >= __builtin_fabsf(plane.dist + (((plane.normal.x * (0.5f * (aabb.maxpos.x + aabb.minpos.x))) + (plane.normal.y * (0.5f * (aabb.maxpos.y + aabb.minpos.y)))) + (plane.normal.z * (0.5f * (aabb.maxpos.z + aabb.minpos.z)))));
}

__attribute__((weak)) bool MtCollision::intersect(const MtAABB& aabb, const MtLine& line, f32* pLine_t) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtAABB& aabb, const MtRay& ray, f32* pRay_t) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtAABB& aabb, const MtLineSegment& ls, f32* pLS_t) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtOBB& obb, const MtVector3& pos) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtOBB& obb, const MtLine& line) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtOBB& obb, const MtRay& ray) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtOBB& obb, const MtLineSegment& ls) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtOBB& obb, const MtSphere& sphere) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtOBB& obb, const MtCapsule& capsule) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtOBB& obb, const MtAABB& aabb) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtOBB& obb0, const MtOBB& obb1) {
    alignas(MtContact) unsigned char t1[sizeof(MtContact)];
    MtContact& contact0 = *reinterpret_cast<MtContact*>(t1);
    new (&contact0.pos) MtVector3();
    new (&contact0.normal) MtVector3();
    contact0.distance = 3.40282347e+38f;
    contact0.toi = 0.0f;
    contact0.bFind = false;
    
    alignas(MtContact) unsigned char t2[sizeof(MtContact)];
    MtContact& contact1 = *reinterpret_cast<MtContact*>(t2);
    new (&contact1.pos) MtVector3();
    new (&contact1.normal) MtVector3();
    contact1.distance = 3.40282347e+38f;
    contact1.toi = 0.0f;
    contact1.bFind = false;
    
    return MtCollision::closestCore(obb0, obb1, contact0, contact1, true, false);
}

__attribute__((weak)) bool MtCollision::intersect(const MtOBB& obb, const MtPlane& plane) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtTriangle& tri, const MtVector3& pos, const bool FlgEnableDistanceCheck, const f32 HitDistanceEpsilon) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

bool MtCollision::intersect(const MtTriangle& tri, const MtLine& line) {
    // Approximate from the ELF
    MtVector3 pos;
    f32 t;
    return MtCollision::intersect(tri, line, pos, t);
}

__attribute__((weak)) bool MtCollision::intersect(const MtTriangle& tri, const MtLine& line, MtVector3& pos, f32& t) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

bool MtCollision::intersect(const MtTriangle& tri, const MtRay& ray) {
    // Approximate from the ELF
    MtVector3 pos;
    f32 t;
    return MtCollision::intersect(tri, ray, pos, t);
}

__attribute__((weak)) bool MtCollision::intersect(const MtTriangle& tri, const MtRay& ray, MtVector3& pos, f32& t) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

bool MtCollision::intersect(const MtTriangle& tri, const MtLineSegment& ls) {
    // Approximate from the ELF
    MtVector3 pos;
    f32 frame28;
    return MtCollision::intersect(tri, ls, pos, frame28);
}

bool MtCollision::intersect(const MtTriangle& tri, const MtSphere& s) {
    // Approximate from the ELF
    const f32 t0 = s.pos.x;
    const f32 t1 = s.pos.y;
    const f32 t2 = s.pos.z;
    MtVector3 frame56;
    frame56.x = t0;
    frame56.y = t1;
    frame56.z = t2;
    frame56.pad_ = 0.0f;
    f32 distSq = MtCollision::sqrDistance(tri, frame56);
    return 0.001f >= (distSq - (s.r * s.r));
}

__attribute__((weak)) bool MtCollision::intersect(const MtTriangle& tri, const MtCapsule& cap) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtTriangle& tri, const MtAABB& aabb) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtTriangle& tri, const MtOBB& obb) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtTriangle& tri0, const MtTriangle& tri1) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

bool MtCollision::intersect(const MtTriangle& tri, const MtLineSegment& ls, MtVector3& pos) {
    f32 t;
    return MtCollision::intersect(tri, ls, pos, t);
}

__attribute__((weak)) bool MtCollision::intersect(const MtTriangle& tri, const MtLineSegment& ls, MtVector3& pos, f32& t) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

bool MtCollision::intersectFast(const MtVector3& triPt0, const MtVector3& triPt1, const MtVector3& triPt2, const MtVector3& triNormal, const MtVector3& pos, f32 epsilon) {
    if ((-epsilon) > (((triNormal.x * (((triPt0.y - pos.y) * (triPt1.z - triPt0.z)) - ((triPt1.y - triPt0.y) * (triPt0.z - pos.z)))) + (triNormal.y * (((triPt1.x - triPt0.x) * (triPt0.z - pos.z)) - ((triPt0.x - pos.x) * (triPt1.z - triPt0.z))))) + (triNormal.z * (((triPt1.y - triPt0.y) * (triPt0.x - pos.x)) - ((triPt1.x - triPt0.x) * (triPt0.y - pos.y)))))) {
        return false;
    } else {
        if ((-epsilon) > (((triNormal.x * (((triPt1.y - pos.y) * (triPt2.z - triPt1.z)) - ((triPt1.z - pos.z) * (triPt2.y - triPt1.y)))) + (triNormal.y * (((triPt1.z - pos.z) * (triPt2.x - triPt1.x)) - ((triPt1.x - pos.x) * (triPt2.z - triPt1.z))))) + (triNormal.z * (((triPt1.x - pos.x) * (triPt2.y - triPt1.y)) - ((triPt1.y - pos.y) * (triPt2.x - triPt1.x)))))) {
            return false;
        } else {
            return !((-epsilon) > (((triNormal.x * (((triPt0.z - triPt2.z) * (triPt2.y - pos.y)) - ((triPt0.y - triPt2.y) * (triPt2.z - pos.z)))) + (triNormal.y * (((triPt0.x - triPt2.x) * (triPt2.z - pos.z)) - ((triPt0.z - triPt2.z) * (triPt2.x - pos.x))))) + (triNormal.z * (((triPt0.y - triPt2.y) * (triPt2.x - pos.x)) - ((triPt0.x - triPt2.x) * (triPt2.y - pos.y))))));
        }
    }
}

__attribute__((weak)) bool MtCollision::intersect(const MtCylinder& cylinder, const MtVector3& vertex) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtCylinder& cylinder, const MtLine& line) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtCylinder& cylinder, const MtRay& ray) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtCylinder& cylinder, const MtLineSegment& ls) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtCylinder& cylinder, const MtSphere& sphere) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtCylinder& cylinder, const MtCapsule& capsule) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtCylinder& cylinder, const MtAABB& aabb) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtCylinder& cylinder, const MtOBB& obb) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtCylinder& cylinder, const MtPlane& plane) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtCylinder& cylinder, const MtTriangle& triangle) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) bool MtCollision::intersect(const MtCylinder& cylinder0, const MtCylinder& cylinder1) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

__attribute__((weak)) f32 MtCollision::sqrDistance(const MtLine& line, const MtVector3& pos, f32* pLine_t) {
    const f32 t0 = pos.x;
    const f32 t1 = pos.y;
    const f32 t2 = line.from.x;
    const f32 t3 = line.from.y;
    const f32 t4 = pos.z;
    const f32 t5 = line.from.z;
    const f32 t6 = line.dir.x;
    const f32 t7 = line.dir.y;
    const f32 t8 = line.dir.z;
    if (pLine_t != nullptr) {
        *pLine_t = ((t6 * (t0 - t2)) + (t7 * (t1 - t3))) + (t8 * (t4 - t5));
    }
    return ((((t0 - t2) - (t6 * (((t6 * (t0 - t2)) + (t7 * (t1 - t3))) + (t8 * (t4 - t5))))) * ((t0 - t2) - (t6 * (((t6 * (t0 - t2)) + (t7 * (t1 - t3))) + (t8 * (t4 - t5)))))) + (((t1 - t3) - (t7 * (((t6 * (t0 - t2)) + (t7 * (t1 - t3))) + (t8 * (t4 - t5))))) * ((t1 - t3) - (t7 * (((t6 * (t0 - t2)) + (t7 * (t1 - t3))) + (t8 * (t4 - t5))))))) + (((t4 - t5) - (t8 * (((t6 * (t0 - t2)) + (t7 * (t1 - t3))) + (t8 * (t4 - t5))))) * ((t4 - t5) - (t8 * (((t6 * (t0 - t2)) + (t7 * (t1 - t3))) + (t8 * (t4 - t5))))));
}

__attribute__((weak)) f32 MtCollision::sqrDistance(const MtLine& line0, const MtLine& line1, f32* pLine0_t, f32* pLine1_t, f32 FlatCheckEpsilon) {
    DDON_STUB("MtCollision::sqrDistance")
    return {};
}

__attribute__((weak)) f32 MtCollision::sqrDistance(const MtRay& ray, const MtVector3& pos, f32* pRay_t) {
    DDON_STUB("MtCollision::sqrDistance")
    return {};
}

__attribute__((weak)) f32 MtCollision::sqrDistance(const MtRay& ray, const MtLine& line, f32* pRay_t, f32* pLine_t, f32 FlatCheckEpsilon) {
    DDON_STUB("MtCollision::sqrDistance")
    return {};
}

__attribute__((weak)) f32 MtCollision::sqrDistance(const MtRay& ray0, const MtRay& ray1, f32* pRay0_t, f32* pRay1_t, f32 FlatCheckEpsilon) {
    DDON_STUB("MtCollision::sqrDistance")
    return {};
}

__attribute__((weak)) f32 MtCollision::sqrDistance(const MtRay& ray, const MtLineSegment& ls, f32* pRay_t, f32* pLS_t, f32 FlatCheckEpsilon) {
    DDON_STUB("MtCollision::sqrDistance")
    return {};
}

__attribute__((weak)) f32 MtCollision::sqrDistance(const MtLineSegment& ls, const MtVector3& pos, f32* pLS_t) {
    DDON_STUB("MtCollision::sqrDistance")
    return {};
}

__attribute__((weak)) f32 MtCollision::sqrDistance(const MtLineSegment& ls, const MtLine& line, f32* pLS_t, f32* pLine_t, f32 FlatCheckEpsilon) {
    DDON_STUB("MtCollision::sqrDistance")
    return {};
}

__attribute__((weak)) f32 MtCollision::sqrDistance(const MtLineSegment& ls0, const MtLineSegment& ls1, f32* pLS0_t, f32* pLine1_t, f32 FlatCheckEpsilon) {
    const MtVector3 dir0 = ls0.p1 - ls0.p0;
    const MtVector3 dir1 = ls1.p1 - ls1.p0;
    const MtVector3 dir0N = dir0.normalizeFast();
    const MtVector3 dir1N = dir1.normalizeFast();
    const f32 ls0_len = dir0.innerProduct(dir0N);
    const f32 ls1_len = dir1.innerProduct(dir1N);
    const f32 ip = dir0N.innerProduct(dir1N);
    const f32 ip2 = ip * ip;
    f32 s;
    f32 t;
    f32 distSq;
    
    if (FlatCheckEpsilon >= 1.0f - ip2) {
        const bool reverse = ip < 0.0f;
        MtLineSegment ls_tmp;
        ls_tmp.p0 = reverse ? ls1.p1 : ls1.p0;
        ls_tmp.p1 = reverse ? ls1.p0 : ls1.p1;
        const f32 l00 = ls0.p0.innerProduct(dir0N);
        const f32 l01 = ls0.p1.innerProduct(dir0N);
        const f32 l10 = ls_tmp.p0.innerProduct(dir0N);
        const f32 l11 = ls_tmp.p1.innerProduct(dir0N);
    
        if (l10 <= l00 && l00 <= l11) {
            s = 0.0f;
            distSq = sqrDistance(ls_tmp, ls0.p0, t);
        } else if (l10 <= l01 && l01 <= l11) {
            s = ls0_len;
            distSq = sqrDistance(ls_tmp, ls0.p1, t);
        } else if (l00 <= l10 && l10 <= l01) {
            t = 0.0f;
            distSq = sqrDistance(ls0, ls_tmp.p0, s);
        } else if (l11 < l00) {
            s = 0.0f;
            t = ls1_len;
            distSq = (ls0.p0 - ls_tmp.p1).lengthSq();
        } else {
            s = ls0_len;
            t = 0.0f;
            distSq = (ls0.p1 - ls_tmp.p0).lengthSq();
        }
        if (reverse) {
            t = ls1_len - t;
        }
    } else {
        const MtVector3 pq = ls0.p0 - ls1.p0;
        const MtVector3 qp = ls1.p0 - ls0.p0;
        const f32 pqVq = pq.innerProduct(dir1N);
        const f32 qpVp = qp.innerProduct(dir0N);
        const f32 d = 1.0f / (1.0f - ip2);
        s = (qpVp + ip * pqVq) * d;
    
        if (s > ls0_len || s < 0.0f) {
            const MtVector3& Ps = s > ls0_len ? ls0.p1 : ls0.p0;
            s = s > ls0_len ? ls0_len : 0.0f;
            const f32 t_tmp = (Ps - ls1.p0).innerProduct(dir1) / dir1.lengthSq();
            if (t_tmp > 1.0f) {
                t = ls1_len;
                distSq = sqrDistance(ls0, ls1.p1, s);
            } else if (t_tmp < 0.0f) {
                t = 0.0f;
                distSq = sqrDistance(ls0, ls1.p0, s);
            } else {
                distSq = sqrDistance(ls1, Ps, t);
            }
        } else {
            t = (pqVq + ip * qpVp) * d;
            if (t > ls1_len) {
                t = ls1_len;
                distSq = sqrDistance(ls0, ls1.p1, s);
            } else if (t < 0.0f) {
                t = 0.0f;
                distSq = sqrDistance(ls0, ls1.p0, s);
            } else {
                const MtVector3 Ps = ls0.p0 + dir0N * s;
                const MtVector3 Qt = ls1.p0 + dir1N * t;
                distSq = (Ps - Qt).lengthSq();
            }
        }
    }
    if (pLS0_t) {
        *pLS0_t = s;
    }
    if (pLine1_t) {
        *pLine1_t = t;
    }
    return distSq;
}

__attribute__((weak)) f32 MtCollision::sqrDistance(const MtLineSegment& ls, const MtVector3& pos, MtVector3& NearestVec, MtVector3& NearestPt, f32& NearestLen) {
    DDON_STUB("MtCollision::sqrDistance")
    return {};
}

__attribute__((weak)) f32 MtCollision::sqrDistance(const MtAABB& aabb, const MtVector3& pos) {
    DDON_STUB("MtCollision::sqrDistance")
    return {};
}

f32 MtCollision::sqrDistance(const MtAABB& aabb, const MtLineSegment& ls) {
    f32 line_t;
    return MtCollision::sqrDistance(aabb, ls, &line_t);
}

__attribute__((weak)) f32 MtCollision::sqrDistance(const MtAABB& aabb, const MtLine& line, f32* pLine_t) {
    if (intersect(aabb, line, pLine_t)) {
        return 0.0f;
    }
    
    const MtAABB aabb_o(MtVector3::Zero, MtVector3::Zero);
    const MtVector3 to(-line.dir.x, -line.dir.y, -line.dir.z);
    const u32 vid0 = getVoronoiId(aabb_o, to);
    const u32 vid1 = getVoronoiId(aabb_o, line.dir);
    const u32 vid = vid0 | vid1;
    const f32 dist = getMinimumDistSq(aabb, line, static_cast<MtCollisionUtil::AABB_VORONOI_ID>(vid), pLine_t);
    const f32 dist_min = 3.40282347e+38f;
    return dist < dist_min ? dist : dist_min;
}

__attribute__((weak)) f32 MtCollision::sqrDistance(const MtAABB& aabb, const MtRay& ray, f32* pRay_t) {
    DDON_STUB("MtCollision::sqrDistance")
    return {};
}

__attribute__((weak)) f32 MtCollision::sqrDistance(const MtAABB& aabb, const MtLineSegment& ls, f32* pLS_t) {
    DDON_STUB("MtCollision::sqrDistance")
    return {};
}

__attribute__((weak)) f32 MtCollision::sqrDistance(const MtAABB& aabb, const MtVector3& pos, MtVector3& NearPos) {
    DDON_STUB("MtCollision::sqrDistance")
    return {};
}

__attribute__((weak)) f32 MtCollision::sqrDistance(const MtOBB& obb, const MtVector3& pos, MtVector3& NearPos) {
    DDON_STUB("MtCollision::sqrDistance")
    return {};
}

__attribute__((weak)) f32 MtCollision::sqrDistance(const MtTriangle& tri, const MtVector3& pos) {
    DDON_STUB("MtCollision::sqrDistance")
    return {};
}

__attribute__((weak)) f32 MtCollision::sqrDistance(const MtTriangle& tri, const MtLineSegment& ls, f32* pLS_t) {
    DDON_STUB("MtCollision::sqrDistance")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtLine& line, const MtPlane& plane, f32* pLine_t, MtContact* pPlaneContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtRay& ray, const MtPlane& plane, f32* pLine_t, MtContact* pPlaneContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtLineSegment& ls, const MtPlaneXZ& planeXZ, f32* pLS_t, MtContact* pPlaneContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closestCore(const MtLineSegment& ls, const MtRect3D_XZ& rect3dXZ, f32& t, MtContact& contact) {
    DDON_STUB("MtCollision::closestCore")
    return {};
}

__attribute__((weak)) bool MtCollision::closestCore(const MtLineSegment& ls, const MtCollisionUtil::MtRect3DC& rect3D, f32& t, MtContact& contact) {
    DDON_STUB("MtCollision::closestCore")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtSphere& s, const MtVector3& pos, MtContact* pSphereContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtSphere& s, const MtLine& line, MtContact* pSphereContact, f32* pLine_t) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtSphere& s, const MtRay& ray, MtContact* pSphereContact, f32* pLine_t) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtSphere& s, const MtLineSegment& ls, MtContact* pSphereContact, f32* pLine_t) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtSphere& s0, const MtSphere& s1, MtContact* pSphere0Contact, MtContact* pSphere1Contact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtSphere& sphere, const MtAABB& aabb, MtContact* pSphereContact, MtContact* pAABBContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtSphere& sphere, const MtPlane& plane, MtContact* pSphereContact, MtContact* pPlaneContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtSphere& sphere, const MtPlaneXZ& planeXZ, MtContact* pSphereContact, MtContact* pPlaneContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closestCore(const MtSphere& sphere, const MtCollisionUtil::MtRect3DC& rect3D, MtContact& contact, u32& vid) {
    DDON_STUB("MtCollision::closestCore")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtCapsule& cap, const MtVector3& pos, MtContact* pCapsuleContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtCapsule& cap, const MtLine& line, MtContact* pCapsuleContact, f32* pLine_t) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtCapsule& cap, const MtRay& ray, MtContact* pCapsuleContact, f32* pLine_t) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtCapsule& cap, const MtLineSegment& ls, MtContact* pCapsuleContact, f32* pLine_t) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtCapsule& cap, const MtSphere& sphere, MtContact* pCapsuleContact, MtContact* pSphereContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtCapsule& c0, const MtCapsule& c1, MtContact* pCapsule0Contact, MtContact* pCapsule1Contact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtCapsule& capsule, const MtPlane& plane, MtContact* pCapsuleContact, MtContact* pPlaneContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtAABB& aabb, const MtVector3& pos, MtContact* pAABBContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtAABB& aabb, const MtLine& line, MtContact* pAABBContact, f32* pLine_t) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtAABB& aabb, const MtRay& ray, MtContact* pAABBContact, f32* pLine_t) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtAABB& aabb, const MtLineSegment& ls, MtContact* pAABBContact, f32* pLine_t) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtAABB& aabb, const MtCapsule& cap, MtContact* pAABBContact, MtContact* pCapsuleContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtAABB& aabb0, const MtAABB& aabb1, MtContact* pAABBContact0, MtContact* pAABBContact1, bool FlgOutputHitPos, bool FlgCheckNoHitResult) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtAABB& aabb, const MtOBB& obb, MtContact* pAABBContact, MtContact* pObbContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtAABB& aabb, const MtPlane& plane, MtContact* pAABBContact, MtContact* pPlaneContact, bool FlgForceNoHit) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtAABB& aabb, const MtPlaneXZ& planeXZ, MtContact* pAABBContact, MtContact* pPlaneContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closestCommon(const MtAABB& aabb, const MtVector3& pos, MtContact* pAABBContact) {
    DDON_STUB("MtCollision::closestCommon")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtOBB& obb, const MtVector3& pos, MtContact* pOBBContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtOBB& obb, const MtLine& line, MtContact* pOBBContact, f32* pLine_t) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtOBB& obb, const MtRay& ray, MtContact* pOBBContact, f32* pLine_t) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtOBB& obb, const MtLineSegment& ls, MtContact* pOBBContact, f32* pLine_t) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtOBB& obb, const MtSphere& sphere, MtContact* pOBBContact, MtContact* pSphereContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtOBB& obb, const MtCapsule& cap, MtContact* pOBBContact, MtContact* pCapsuleContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtOBB& obb1, const MtOBB& obb2, MtContact* obb1_closest, MtContact* obb2_closest) {
    alignas(MtContact) unsigned char t1[sizeof(MtContact)];
    MtContact& contact1 = *reinterpret_cast<MtContact*>(t1);
    new (&contact1.pos) MtVector3();
    new (&contact1.normal) MtVector3();
    contact1.distance = 3.40282347e+38f;
    contact1.toi = 0.0f;
    contact1.bFind = false;
    
    alignas(MtContact) unsigned char t2[sizeof(MtContact)];
    MtContact& contact2 = *reinterpret_cast<MtContact*>(t2);
    new (&contact2.pos) MtVector3();
    new (&contact2.normal) MtVector3();
    contact2.distance = 3.40282347e+38f;
    contact2.toi = 0.0f;
    contact2.bFind = false;
    
    const bool FlgHit = MtCollision::closestCore(obb1, obb2, contact1, contact2, false, true);
    if (obb1_closest) {
        *obb1_closest = contact1;
    }
    if (obb2_closest) {
        *obb2_closest = contact2;
    }
    return FlgHit;
}

__attribute__((weak)) bool MtCollision::closest(const MtOBB& obb, const MtPlane& plane, MtContact* pOBBContact, MtContact* pPlaneContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtOBB& obb, const MtPlaneXZ& planeXZ, MtContact* pOBBContact, MtContact* pPlaneContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closestCore(const MtOBB& obb1, const MtOBB& obb2, MtContact& contact1, MtContact& contact2, bool FlgNoHitEnd, bool FlgEnableOutput) {
    DDON_STUB("MtCollision::closestCore")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtPlane& plane, const MtVector3& pos, MtContact* pPlaneContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closestExpansion(const MtPlane& plane, const MtLineSegment& ls, f32& dist0, f32& dist1, MtContact* pPlaneContact, f32* pLine_t, bool FlgLegacyMode) {
    DDON_STUB("MtCollision::closestExpansion")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtTriangle& tri, const MtVector3& pos, MtContact* pTriangleContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtTriangle& tri, const MtLine& line, MtContact* pTriangleContact, f32* pLine_t) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtTriangle& tri, const MtRay& ray, MtContact* pTriangleContact, f32* pRay_t) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtTriangle& tri, const MtLineSegment& ls, MtContact* pTriangleContact, f32* pLine_t) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtTriangle& tri, const MtSphere& s, MtContact* pTriangleContact, MtContact* pSphereContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtTriangle& tri, const MtCapsule& capsule, MtContact* pTriangleContact, MtContact* pCapsuleContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtTriangle& triangle, const MtAABB& aabb, MtContact* pTriangleContact, MtContact* pAABBContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtTriangle& triangle, const MtOBB& obb, MtContact* pTriangleContact, MtContact* pOBBContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closestExpansion(const MtTriangle& tri, const MtLineSegment& ls, MtVector3& triNormalOut, f32& dist0, f32& dist1, MtContact* pTriangleContact, f32* pLine_t, bool FlgAntiZeroNormalEnable) {
    DDON_STUB("MtCollision::closestExpansion")
    return {};
}

__attribute__((weak)) bool MtCollision::closestCoreTriVsAABBForOutside(const MtTriangle& tri, const MtAABB& aabb, MtContact* pTriangleContact, MtContact* pAABBContact) {
    DDON_STUB("MtCollision::closestCoreTriVsAABBForOutside")
    return {};
}

__attribute__((weak)) bool MtCollision::closestExpansionCoreTriVsLS_CaseFlat(const MtTriangle& tri, const MtLineSegment& ls, const MtVector3& triNormal, f32& dist0, f32& dist1, MtContact* pTriangleContact, f32* pLine_t, bool FlgAntiZeroNormalEnable) {
    DDON_STUB("MtCollision::closestExpansionCoreTriVsLS_CaseFlat")
    return {};
}

__attribute__((weak)) bool MtCollision::closestExpansionCoreTriVsLS_CaseHit(const MtTriangle& tri, const MtLineSegment& ls, const MtVector3& triNormal, f32& dist0, f32& dist1, MtContact* pTriangleContact, f32* pLine_t, bool FlgAntiZeroNormalEnable) {
    DDON_STUB("MtCollision::closestExpansionCoreTriVsLS_CaseHit")
    return {};
}

__attribute__((weak)) bool MtCollision::closestExpansionCoreTriVsLS_CaseDefault(const MtTriangle& tri, const MtLineSegment& ls, const MtVector3& triNormal, f32& dist0, f32& dist1, MtContact* pTriangleContact, f32* pLine_t, bool FlgAntiZeroNormalEnable) {
    DDON_STUB("MtCollision::closestExpansionCoreTriVsLS_CaseDefault")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtCylinder& cylinder, const MtVector3& pos, MtContact& CylinderContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtCylinder& cylinder, const MtLine& line, MtContact* pCylinderContact, f32* pLine_t) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtCylinder& cylinder, const MtRay& ray, MtContact* pCylinderContact, f32* pRay_t) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtCylinder& cylinder, const MtLineSegment& ls, MtContact* pCylinderContact, f32* pLS_t) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtCylinder& cylinder, const MtSphere& sphere, MtContact* pCylinderContact, MtContact* pSphereContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closest(const MtCylinder& cylinder, const MtCapsule& capsule, MtContact* pCylinderContact, MtContact* pCapsuleContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

__attribute__((weak)) bool MtCollision::closestXZ(const MtSphere& s0, const MtSphere& s1, MtContact* pSphere0Contact, MtContact* pSphere1Contact) {
    DDON_STUB("MtCollision::closestXZ")
    return {};
}

__attribute__((weak)) bool MtCollision::closestXZ(const MtCapsule& capsule, const MtSphere& sphere, MtContact* pCapsuleContact, MtContact* pSphereContact) {
    DDON_STUB("MtCollision::closestXZ")
    return {};
}

__attribute__((weak)) bool MtCollision::closestXZ(const MtCapsule& c0, const MtCapsule& c1, MtContact* pCapsule0Contact, MtContact* pCapsule1Contact) {
    DDON_STUB("MtCollision::closestXZ")
    return {};
}

__attribute__((weak)) bool MtCollision::closestXZ(const MtCapsule& capsule, const MtAABB& aabb, MtContact* pCapsuleContact, MtContact* pAABBContact) {
    DDON_STUB("MtCollision::closestXZ")
    return {};
}

__attribute__((weak)) bool MtCollision::closestXZ(const MtCapsule& capsule, const MtOBB& obb, MtContact* pCapsuleContact, MtContact* pOBBContact) {
    DDON_STUB("MtCollision::closestXZ")
    return {};
}

__attribute__((weak)) MtVector3 MtCollision::closestXZCapsule_CreateRepairNormalXZ(const MtLineSegment& capsuleAxis, const MtVector3& capsuleAxisVec, const MtVector3& BasePos) {
    DDON_STUB("MtCollision::closestXZCapsule_CreateRepairNormalXZ")
    __builtin_unreachable();
}

__attribute__((weak)) bool MtCollision::closestXZ(const MtAABB& aabb, const MtVector3& pos, MtContact* pAABBContact) {
    DDON_STUB("MtCollision::closestXZ")
    return {};
}

__attribute__((weak)) bool MtCollision::closestXZ(const MtAABB& aabb, const MtSphere& sphere, MtContact* pAABBContact, MtContact* pSphereContact) {
    DDON_STUB("MtCollision::closestXZ")
    return {};
}

__attribute__((weak)) bool MtCollision::closestXZ(const MtOBB& obb, const MtSphere& sphere, MtContact* pOBBContact, MtContact* pSphereContact) {
    DDON_STUB("MtCollision::closestXZ")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtLine& line, const MtSphere& sphere, f32* pRay_t, MtContact* pLineContact, MtContact* pSphereContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtLine& line, const MtCapsule& capsule, f32* pRay_t, MtContact* pLineContact, MtContact* pCapsuleContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtLine& line, const MtAABB& aabb, f32* pRay_t, MtContact* pLineContact, MtContact* pAABBContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtLine& line, const MtOBB& obb, f32* pRay_t, MtContact* pLineContact, MtContact* pOBBContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtLine& line, const MtPlane& plane, f32* pRay_t, MtContact* pLineContact, MtContact* pPlaneContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtLine& line, const MtTriangle& tri, f32* pLine_t, MtContact* pLineContact, MtContact* pTriangleContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtRay& ray, const MtSphere& sphere, f32* pRay_t, MtContact* pRayContact, MtContact* pSphereContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtRay& ray, const MtCapsule& capsule, f32* pRay_t, MtContact* pRayContact, MtContact* pCapsuleContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtRay& ray, const MtAABB& aabb, f32* pRay_t, MtContact* pRayContact, MtContact* pAABBContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtRay& ray, const MtOBB& obb, f32* pRay_t, MtContact* pRayContact, MtContact* pOBBContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtRay& ray, const MtPlane& plane, f32* pRay_t, MtContact* pRayContact, MtContact* pPlaneContact) {
    const f32 epsilon = 1e-5f;
    f32 t1 = plane.normal.x;
    f32 t2 = plane.normal.y;
    f32 t3 = plane.normal.z;
    const f32 a = (t1 * ray.dir.x + t2 * ray.dir.y) + t3 * ray.dir.z;
    if (a > -epsilon && epsilon > a) {
        return false;
    }
    const f32 dist = ((t1 * ray.from.x + t2 * ray.from.y) + t3 * ray.from.z) + plane.dist;
    const f32 t = -dist / a;
    if (0.0f > t) {
        return false;
    }
    
    const bool FlgFrontStart = dist >= 0.0f;
    if (!FlgFrontStart) {
        t1 = -t1;
        t2 = -t2;
        t3 = -t3;
    }
    if (pRay_t) {
        *pRay_t = t;
    }
    if (pRayContact) {
        f32 t4 = t * ray.dir.x;
        f32 t5 = t * ray.dir.y;
        f32 t6 = t * ray.dir.z;
        t4 += ray.from.x;
        t5 += ray.from.y;
        t6 += ray.from.z;
        const f32 t7 = -t1;
        const f32 t8 = -t2;
        const f32 t9 = -t3;
        pRayContact->pos.x = t4;
        pRayContact->pos.y = t5;
        pRayContact->pos.z = t6;
        pRayContact->pos.pad_ = 0.0f;
        pRayContact->normal.x = t7;
        pRayContact->normal.y = t8;
        pRayContact->normal.z = t9;
        pRayContact->normal.pad_ = 0.0f;
        pRayContact->distance = 0.0f;
        pRayContact->toi = t;
        pRayContact->bFind = true;
    }
    if (pPlaneContact) {
        f32 t10 = t * ray.dir.x;
        f32 t11 = t * ray.dir.y;
        f32 t12 = t * ray.dir.z;
        t10 += ray.from.x;
        t11 += ray.from.y;
        t12 += ray.from.z;
        pPlaneContact->pos.x = t10;
        pPlaneContact->pos.y = t11;
        pPlaneContact->pos.z = t12;
        pPlaneContact->pos.pad_ = 0.0f;
        pPlaneContact->normal.x = t1;
        pPlaneContact->normal.y = t2;
        pPlaneContact->normal.z = t3;
        pPlaneContact->normal.pad_ = 0.0f;
        pPlaneContact->distance = 0.0f;
        pPlaneContact->toi = t;
        pPlaneContact->bFind = true;
    }
    return true;
}

__attribute__((weak)) bool MtCollision::find(const MtRay& ray, const MtPlaneXZ& planeXZ, f32* pRay_t, MtContact* pRayContact, MtContact* pPlaneContact) {
    const MtVector3 rayDir = ray.dir;
    const f32 dot = rayDir.y;
    const f32 dotA = __builtin_fabsf(dot);
    if (0.001f > dotA) {
        return false;
    }
    const f32 dist0 = ray.from.y + planeXZ.dist;
    const f32 t = -dist0 / dot;
    if (0.0f > t) {
        return false;
    }
    const f32 SetToi = t;
    const bool FlgFrontStart = dist0 >= 0.0f;
    const MtVector3 hpos = MtVector3(rayDir.x * t, rayDir.y * t, rayDir.z * t) + ray.from;
    const MtVector3 hnormal = FlgFrontStart
        ? MtVector3::AxisY
        : MtVector3(-MtVector3::AxisY.x, -MtVector3::AxisY.y, -MtVector3::AxisY.z);
    if (pRay_t) {
        *pRay_t = t;
    }
    if (pRayContact) {
        const MtVector3 t1(-hnormal.x, -hnormal.y, -hnormal.z);
        pRayContact->pos = hpos;
        pRayContact->normal = t1;
        pRayContact->distance = 0.0f;
        pRayContact->toi = SetToi;
        pRayContact->bFind = true;
    }
    if (pPlaneContact) {
        pPlaneContact->pos = hpos;
        pPlaneContact->normal = hnormal;
        pPlaneContact->distance = 0.0f;
        pPlaneContact->toi = SetToi;
        pPlaneContact->bFind = true;
    }
    return true;
}

__attribute__((weak)) bool MtCollision::find(const MtRay& ray, const MtTriangle& tri, f32* pRay_t, MtContact* pRayContact, MtContact* pTriangleContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::findCylinderEdge(const MtLine& line, const MtSphere& sphere, bool bMirror, f32* pRay_t, MtContact* pRayContact, MtContact* pCapsuleSphereContact) {
    DDON_STUB("MtCollision::findCylinderEdge")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtRayY& rayY, const MtSphere& sphere, f32* pRay_t, MtContact* pRayContact, MtContact* pSphereContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtRayY& rayY, const MtCapsule& capsule, f32* pRay_t, MtContact* pRayContact, MtContact* pCapsuleContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtRayY& rayY, const MtAABB& aabb, f32* pRay_t, MtContact* pRayContact, MtContact* pAABBContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtRayY& rayY, const MtOBB& obb, f32* pRay_t, MtContact* pRayContact, MtContact* pOBBContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtRayY& rayY, const MtPlaneXZ& planeXZ, f32* pRay_t, MtContact* pRayContact, MtContact* pPlaneContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtRayY& RayY, const MtTriangle& tri, f32* pRayY_t, MtContact* pRayYContact, MtContact* pTriangleContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::findCylinderEdge(const MtRayY& rayY, const MtSphere& sphere, bool bMirror, f32* pRay_t, MtContact* pRayContact, MtContact* pCapsuleSphereContact) {
    DDON_STUB("MtCollision::findCylinderEdge")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtLineSegment& ls, const MtSphere& sphere, f32* pLine_t, MtContact* pLSContact, MtContact* pSphereContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtLineSegment& ls, const MtCapsule& capsule, f32* pLine_t, MtContact* pLSContact, MtContact* pCapsuleContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtLineSegment& line, const MtAABB& aabb, f32* pLine_t, MtContact* pLSContact, MtContact* pAABBContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtLineSegment& line, const MtOBB& obb, f32* pLine_t, MtContact* pLSContact, MtContact* pOBBContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtLineSegment& ls, const MtPlane& plane, f32* pLS_t, MtContact* pLSContact, MtContact* pPlaneContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtLineSegment& ls, const MtPlaneXZ& planeXZ, f32* pLS_t, MtContact* pLSContact, MtContact* pPlaneContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtLineSegment& line, const MtTriangle& tri, f32* pLine_t, MtContact* pLSContact, MtContact* pTriangleContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::findCore(const MtLineSegment& ls, const MtTriangle& tri, const MtVector3& triNormal, MtContact& contact, bool FlgEnableFlatCheck, bool FlgEnableFrontCheck) {
    DDON_STUB("MtCollision::findCore")
    return {};
}

__attribute__((weak)) bool MtCollision::findCore(const MtLineSegment& ls, const MtRect3D_XZ& rect3dXZ, f32& t, MtContact& contact, bool FlgBackCulling) {
    DDON_STUB("MtCollision::findCore")
    return {};
}

__attribute__((weak)) bool MtCollision::findCore(const MtLineSegment& ls, const MtCollisionUtil::MtRect3DC& rect3D, f32& t, MtContact& contact, bool FlgBackCulling) {
    DDON_STUB("MtCollision::findCore")
    return {};
}

bool MtCollision::find(const MtAABB& aabb, const MtSphere& sphere, const MtVector3& v0, f32* pAABB0_t, MtContact* pAABBContact, MtContact* pSphereContact) {
    return MtCollision::findAABBCore(aabb, sphere, v0, pAABB0_t, pAABBContact, pSphereContact);
}

bool MtCollision::find(const MtAABB& aabb, const MtCapsule& capsule, const MtVector3& v0, f32* pAABB_t, MtContact* pAABBContact, MtContact* pCapsuleContact) {
    return MtCollision::findAABBCore(aabb, capsule, v0, pAABB_t, pAABBContact, pCapsuleContact);
}

bool MtCollision::find(const MtAABB& aabb0, const MtAABB& aabb01, const MtVector3& v0, f32* pAABB0_t, MtContact* pAABB0Contact, MtContact* pAABB1Contact) {
    return MtCollision::findAABBCore(aabb0, aabb01, v0, pAABB0_t, pAABB0Contact, pAABB1Contact);
}

bool MtCollision::find(const MtAABB& aabb, const MtOBB& obb, const MtVector3& v0, f32* pAABB_t, MtContact* pAABBContact, MtContact* pOBBContact) {
    return MtCollision::findAABBCore(aabb, obb, v0, pAABB_t, pAABBContact, pOBBContact);
}

__attribute__((weak)) bool MtCollision::find(const MtAABB& aabb, const MtPlane& plane, const MtVector3& v0, f32* pAABB_t, MtContact* pAABBContact, MtContact* pPlaneContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

bool MtCollision::find(const MtAABB& aabb, const MtPlaneXZ& planeXZ, const MtVector3& v0, f32* pAABB_t, MtContact* pAABBContact, MtContact* pPlaneContact) {
    MtPlane plane;
    plane.normal.x = MtVector3::AxisY.x;
    plane.normal.y = MtVector3::AxisY.y;
    plane.normal.z = MtVector3::AxisY.z;
    plane.dist = planeXZ.dist;
    return MtCollision::find(aabb, plane, v0, pAABB_t, pAABBContact, pPlaneContact);
}

__attribute__((weak)) bool MtCollision::find(const MtAABB& aabb, const MtTriangle& tri, const MtVector3& v0, f32* pAABB_t, MtContact* pAABBContact, MtContact* pTriangleContact, f32 epsilon, f32 GjkSolverEpsilon) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtSphere& s0, const MtSphere& s1, const MtVector3& v0, f32* pSphere_t, MtContact* pSphere0Contact, MtContact* pSphere1Contact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtSphere& sphere, const MtCapsule& capsule, const MtVector3& v0, f32* pSphere_t, MtContact* pSphereContact, MtContact* pCapsuleContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtSphere& sphere, const MtAABB& aabb, const MtVector3& v0, f32* pSphere_t, MtContact* pSphereContact, MtContact* pAABBContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtSphere& sphere, const MtOBB& obb, const MtVector3& v0, f32* pSphere_t, MtContact* pSphereContact, MtContact* pOBBContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtSphere& sphere, const MtPlane& plane, const MtVector3& v0, f32* pSphere_t, MtContact* pSphereContact, MtContact* pPlaneContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtSphere& sphere, const MtPlaneXZ& planeXZ, const MtVector3& v0, f32* pSphere_t, MtContact* pSphereContact, MtContact* pPlaneContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtSphere& sphere, const MtTriangle& tri, const MtVector3& v0, f32* pSphere_t, MtContact* pSphereContact, MtContact* pTriangleContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtSphere& sphere, const MtTriangle& tri, const MtVector3& triNormal, const MtVector3& v0, MtContact& contact, const bool FlgEdgeEnable0, const bool FlgEdgeEnable1, const bool FlgEdgeEnable2) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::findCore(const MtSphere& sphere, const MtRect3D_XZ& rect3dXZ, const MtVector3& v, MtContact& contact, u32& vid, bool FlgBackCulling) {
    DDON_STUB("MtCollision::findCore")
    return {};
}

__attribute__((weak)) bool MtCollision::findCore(const MtSphere& sphere, const MtCollisionUtil::MtRect3DC& rect3D, const MtVector3& v, MtContact& contact, u32& vid, bool FlgBackCulling) {
    DDON_STUB("MtCollision::findCore")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtCapsule& capsule, const MtSphere& Sphere, const MtVector3& v0, f32* pCap_t, MtContact* pCapsuleContact, MtContact* pSphereContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtCapsule& capsule, const MtAABB& AABB, const MtVector3& v0, f32* pCap_t, MtContact* pCapsuleContact, MtContact* pAABBContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtCapsule& capsule, const MtOBB& OBB, const MtVector3& v0, f32* pCap_t, MtContact* pCapsuleContact, MtContact* pOBBContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtCapsule& capsule, const MtCapsule& Capsule, const MtVector3& v0, f32* pCap0_t, MtContact* pCapsule0Contact, MtContact* pCapsule1Contact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtCapsule& capsule, const MtTriangle& Triangle, const MtVector3& v0, f32* pCap_t, MtContact* pCapsuleContact, MtContact* pTriangleContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::findCore(const MtCapsule& capsule, const MtRect3D_XZ& rect3dXZ, const MtVector3& v, MtContact& contact, u32& vid, bool FlgBackCulling) {
    DDON_STUB("MtCollision::findCore")
    return {};
}

__attribute__((weak)) bool MtCollision::findCore(const MtCapsule& capsule, const MtCollisionUtil::MtRect3DC& rect3D, const MtVector3& v, MtContact& contact, u32& vid, bool FlgBackCulling) {
    DDON_STUB("MtCollision::findCore")
    return {};
}

__attribute__((weak)) bool MtCollision::contact(const MtSphere& s0, const MtSphere& s1, const MtVector3& v0, const MtVector3& v1, f32* t, MtContact* pSphere0Contact, MtContact* pSphere1Contact) {
    DDON_STUB("MtCollision::contact")
    return {};
}

__attribute__((weak)) bool MtCollision::contact(const MtSphere& sphere, const MtCapsule& capsule, const MtVector3& v0, const MtVector3& v1, f32* t, MtContact* pSphereContact, MtContact* pCapsuleContact) {
    DDON_STUB("MtCollision::contact")
    return {};
}

__attribute__((weak)) bool MtCollision::contact(const MtCapsule& capsule, const MtSphere& sphere, const MtVector3& v0, const MtVector3& v1, f32* t, MtContact* pCapsuleContact, MtContact* pSphereContact) {
    DDON_STUB("MtCollision::contact")
    return {};
}

__attribute__((weak)) bool MtCollision::contact(const MtCapsule& capsule0, const MtCapsule& capsule1, const MtVector3& v0, const MtVector3& v1, f32* t, MtContact* pCapsule0Contact, MtContact* pCapsule1Contact) {
    DDON_STUB("MtCollision::contact")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtLine& line, const MtPlane& plane, const MtVector3& CircleCenter, const f32 CircleRadius) {
    DDON_STUB("MtCollision::find")
    return {};
}

bool MtCollision::find(const MtLine& line, const MtPlane& plane, const MtVector3& CircleCenter, const f32 CircleRadius, f32& t, MtVector3& HitPosOut) {
    bool t0 = MtCollision::intersect(line, plane, t);
    f32 t1 = t;
    const f32 t2 = line.dir.x;
    const f32 t3 = line.dir.y;
    const f32 t4 = line.dir.z;
    const f32 t5 = line.from.x;
    const f32 t6 = line.from.y;
    const f32 t7 = line.from.z;
    if (t0) {
        const f32 t8 = CircleCenter.x;
        const f32 t9 = CircleCenter.y;
        const f32 t10 = CircleCenter.z;
        HitPosOut.x = t5 + (t1 * t2);
        HitPosOut.y = t6 + (t1 * t3);
        HitPosOut.z = t7 + (t1 * t4);
        HitPosOut.pad_ = 0.0f;
        return (CircleRadius * CircleRadius) > (((((t5 + (t1 * t2)) - t8) * ((t5 + (t1 * t2)) - t8)) + (((t6 + (t1 * t3)) - t9) * ((t6 + (t1 * t3)) - t9))) + (((t7 + (t1 * t4)) - t10) * ((t7 + (t1 * t4)) - t10)));
    } else {
        HitPosOut.x = t5 + (t1 * t2);
        HitPosOut.y = t6 + (t1 * t3);
        HitPosOut.z = t7 + (t1 * t4);
        HitPosOut.pad_ = 0.0f;
        return false;
    }
}

__attribute__((weak)) bool MtCollision::find(const MtRay& ray, const MtPlane& plane, const MtVector3& CircleCenter, const f32 CircleRadius) {
        f32 t1 = 0.0f;
        if (!intersect(ray, plane, t1)) {
            return false;
        }
    
        MtVector3 tmp;
        tmp.z = t1 * ray.dir.z + ray.from.z;
        tmp.y = t1 * ray.dir.y + ray.from.y;
        tmp.x = t1 * ray.dir.x + ray.from.x;
        return CircleRadius * CircleRadius > (tmp - CircleCenter).lengthSq();
}

bool MtCollision::find(const MtRay& ray, const MtPlane& plane, const MtVector3& CircleCenter, const f32 CircleRadius, f32& t, MtVector3& HitPosOut) {
    bool t0 = MtCollision::intersect(ray, plane, t);
    f32 t1 = t;
    const f32 t2 = ray.dir.x;
    const f32 t3 = ray.dir.y;
    const f32 t4 = ray.dir.z;
    const f32 t5 = ray.from.x;
    const f32 t6 = ray.from.y;
    const f32 t7 = ray.from.z;
    if (t0) {
        const f32 t8 = CircleCenter.x;
        const f32 t9 = CircleCenter.y;
        const f32 t10 = CircleCenter.z;
        HitPosOut.x = t5 + (t1 * t2);
        HitPosOut.y = t6 + (t1 * t3);
        HitPosOut.z = t7 + (t1 * t4);
        HitPosOut.pad_ = 0.0f;
        return (CircleRadius * CircleRadius) > (((((t5 + (t1 * t2)) - t8) * ((t5 + (t1 * t2)) - t8)) + (((t6 + (t1 * t3)) - t9) * ((t6 + (t1 * t3)) - t9))) + (((t7 + (t1 * t4)) - t10) * ((t7 + (t1 * t4)) - t10)));
    } else {
        HitPosOut.x = t5 + (t1 * t2);
        HitPosOut.y = t6 + (t1 * t3);
        HitPosOut.z = t7 + (t1 * t4);
        HitPosOut.pad_ = 0.0f;
        return false;
    }
}

__attribute__((weak)) bool MtCollision::find(const MtLineSegment& ls, const MtPlane& plane, const MtVector3& CircleCenter, const f32 CircleRadius) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtLineSegment& ls, const MtPlane& plane, const MtVector3& CircleCenter, const f32 CircleRadius, f32& t, MtVector3& HitPosOut, const f32 epsilon) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) u32 MtCollision::clipObbByPlane(const MtOBB& obb, const MtPlane& plane, MtLineSegment* OutputEdge) {
    DDON_STUB("MtCollision::clipObbByPlane")
    return {};
}

__attribute__((weak)) bool MtCollision::getCrossLine(const MtPlane& plane0, const MtPlane& plane1, MtLine& line) {
    DDON_STUB("MtCollision::getCrossLine")
    return {};
}

__attribute__((weak)) bool MtCollision::clipLineSegmentByPlane(const MtPlane& ClipPlane, const MtVector3* InputVertexArray, u32 InputVertexNum, MtVector3* OutputVertexArray, f32* OutputDepthArray, u32& OutputVertexNum) {
    DDON_STUB("MtCollision::clipLineSegmentByPlane")
    return {};
}

__attribute__((weak)) bool MtCollision::safeClosest(MtTriangle& tri0, MtTriangle& tri1, MtContact* pContact0, MtContact* pContact1) {
    DDON_STUB("MtCollision::safeClosest")
    return {};
}

u32 MtCollision::closestSeparateAxis(f32 MinA, f32 MaxA, f32 MinB, f32 MaxB, f32& depth, bool& FlgHitPlusDirection) {
    if ((MinA == MaxA) && (MinB == MaxB)) {
        return 2;
    }
    if ((MinA == MinB) && (MaxA == MaxB)) {
        return 2;
    }
    if (MinA >= MaxB) {
        depth = MinA - MaxB;
        FlgHitPlusDirection = false;
        return 0;
    } else {
        if (MinB >= MaxA) {
            depth = MinB - MaxA;
            FlgHitPlusDirection = true;
            return 0;
        } else {
            depth = !((MinB - MaxA) > (MinA - MaxB)) ? (MinA - MaxB) : (MinB - MaxA);
            FlgHitPlusDirection = (MinB - MaxA) > (MinA - MaxB);
            return 1;
        }
    }
}

__attribute__((weak)) u32 MtCollision::getCoGId(const MtTriangle& tri, const MtVector3& pos, f32* pu, f32* pv, f32* pw) {
    DDON_STUB("MtCollision::getCoGId")
    return {};
}

void MtCollision::getCoGId2(MtCollisionUtil::MtVectorU4& ret, const MtTriangle& tri, const MtVector3& pos0, const MtVector3& pos1) {
    // Approximate from the ELF
    if (((((((tri.p2.x - tri.p0.x) * (tri.p2.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p2.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p2.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (tri.p1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))))) >= (((((((tri.p2.x - tri.p0.x) * (tri.p2.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p2.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p2.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos0.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p2.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos0.z - tri.p0.z))))) + ((((((tri.p2.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos0.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (tri.p1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos0.z - tri.p0.z))))))) {
        if (0.0f > ((((((tri.p2.x - tri.p0.x) * (tri.p2.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p2.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p2.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos0.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p2.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos0.z - tri.p0.z)))))) {
            ret.u4[0] = static_cast<unsigned int>(static_cast<unsigned long>(0.0f > ((((((tri.p2.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos0.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (tri.p1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos0.z - tri.p0.z)))))) | 2);
        } else {
            ret.u4[0] = static_cast<unsigned int>(0.0f > ((((((tri.p2.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos0.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (tri.p1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos0.z - tri.p0.z))))));
        }
    } else {
        if (0.0f > ((((((tri.p2.x - tri.p0.x) * (tri.p2.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p2.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p2.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos0.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p2.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos0.z - tri.p0.z)))))) {
            ret.u4[0] = 6;
        } else {
            ret.u4[0] = static_cast<unsigned int>(static_cast<unsigned long>(0.0f > ((((((tri.p2.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos0.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (tri.p1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos0.z - tri.p0.z)))))) | 4);
        }
    }
    if (((((((tri.p2.x - tri.p0.x) * (tri.p2.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p2.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p2.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (tri.p1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))))) >= (((((((tri.p2.x - tri.p0.x) * (tri.p2.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p2.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p2.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p2.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos1.z - tri.p0.z))))) + ((((((tri.p2.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (tri.p1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos1.z - tri.p0.z))))))) {
        if (0.0f > ((((((tri.p2.x - tri.p0.x) * (tri.p2.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p2.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p2.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p2.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos1.z - tri.p0.z)))))) {
            ret.u4[1] = static_cast<unsigned int>(static_cast<unsigned long>(0.0f > ((((((tri.p2.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (tri.p1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos1.z - tri.p0.z)))))) | 2);
        } else {
            ret.u4[1] = static_cast<unsigned int>(0.0f > ((((((tri.p2.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (tri.p1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos1.z - tri.p0.z))))));
        }
    } else {
        if (0.0f > ((((((tri.p2.x - tri.p0.x) * (tri.p2.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p2.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p2.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p2.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos1.z - tri.p0.z)))))) {
            ret.u4[1] = 6;
        } else {
            ret.u4[1] = static_cast<unsigned int>(static_cast<unsigned long>(0.0f > ((((((tri.p2.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (tri.p1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos1.z - tri.p0.z)))))) | 4);
        }
    }
}

u32 MtCollision::getVoronoiId(const MtAABB& aabb, const MtVector3& pos) {
    if (aabb.minpos.x > pos.x) {
        if (aabb.minpos.y > pos.y) {
            if (aabb.minpos.z > pos.z) {
                return 21;
            } else {
                if (pos.z > aabb.maxpos.z) {
                    return 37;
                } else {
                    return 5;
                }
            }
        } else {
            if (pos.y > aabb.maxpos.y) {
                if (aabb.minpos.z > pos.z) {
                    return 25;
                } else {
                    if (pos.z > aabb.maxpos.z) {
                        return 41;
                    } else {
                        return 9;
                    }
                }
            } else {
                if (aabb.minpos.z > pos.z) {
                    return 17;
                } else {
                    if (pos.z > aabb.maxpos.z) {
                        return 33;
                    } else {
                        return 1;
                    }
                }
            }
        }
    } else {
        if (pos.x > aabb.maxpos.x) {
            if (aabb.minpos.y > pos.y) {
                if (aabb.minpos.z > pos.z) {
                    return 22;
                } else {
                    if (pos.z > aabb.maxpos.z) {
                        return 38;
                    } else {
                        return 6;
                    }
                }
            } else {
                if (pos.y > aabb.maxpos.y) {
                    if (aabb.minpos.z > pos.z) {
                        return 26;
                    } else {
                        if (pos.z > aabb.maxpos.z) {
                            return 42;
                        } else {
                            return 10;
                        }
                    }
                } else {
                    if (aabb.minpos.z > pos.z) {
                        return 18;
                    } else {
                        if (pos.z > aabb.maxpos.z) {
                            return 34;
                        } else {
                            return 2;
                        }
                    }
                }
            }
        } else {
            if (aabb.minpos.y > pos.y) {
                if (aabb.minpos.z > pos.z) {
                    return 20;
                } else {
                    if (pos.z > aabb.maxpos.z) {
                        return 36;
                    } else {
                        return 4;
                    }
                }
            } else {
                if (pos.y > aabb.maxpos.y) {
                    if (aabb.minpos.z > pos.z) {
                        return 24;
                    } else {
                        if (pos.z > aabb.maxpos.z) {
                            return 40;
                        } else {
                            return 8;
                        }
                    }
                } else {
                    if (aabb.minpos.z > pos.z) {
                        return 16;
                    } else {
                        if (pos.z > aabb.maxpos.z) {
                            return 32;
                        } else {
                            return 0;
                        }
                    }
                }
            }
        }
    }
}

__attribute__((weak)) f32 MtCollision::getMinimumDistSq(const MtAABB& aabb, const MtLine& line, MtCollisionUtil::AABB_VORONOI_ID voronoi, f32* pLine_t) {
    DDON_STUB("MtCollision::getMinimumDistSq")
    return {};
}

__attribute__((weak)) f32 MtCollision::getMinimumDistSq(const MtAABB& aabb, const MtRay& ray, MtCollisionUtil::AABB_VORONOI_ID voronoi, f32* pLine_t) {
    DDON_STUB("MtCollision::getMinimumDistSq")
    return {};
}

bool MtCollision::getMinimumDistSqEdge(const MtAABB& aabb, MtLineSegment& edge_ls, bool* edge, u32 index) {
    if (edge[index]) {
        switch (index) {
            case 0:
            {
                edge_ls.p0.x = aabb.minpos.x;
                edge_ls.p0.y = aabb.maxpos.y;
                edge_ls.p0.z = aabb.maxpos.z;
                edge_ls.p1.x = aabb.maxpos.x;
                edge_ls.p1.y = edge_ls.p0.y;
                edge_ls.p1.z = edge_ls.p0.z;
                return true;
            }
            case 1:
            {
                edge_ls.p0.x = aabb.maxpos.x;
                edge_ls.p0.y = aabb.maxpos.y;
                edge_ls.p0.z = aabb.maxpos.z;
                edge_ls.p1.x = edge_ls.p0.x;
                edge_ls.p1.y = aabb.minpos.y;
                edge_ls.p1.z = edge_ls.p0.z;
                return true;
            }
            case 2:
            {
                edge_ls.p0.x = aabb.maxpos.x;
                edge_ls.p0.y = aabb.minpos.y;
                edge_ls.p0.z = aabb.maxpos.z;
                edge_ls.p1.x = aabb.minpos.x;
                edge_ls.p1.y = edge_ls.p0.y;
                edge_ls.p1.z = edge_ls.p0.z;
                return true;
            }
            case 3:
            {
                edge_ls.p0.x = aabb.minpos.x;
                edge_ls.p0.y = aabb.minpos.y;
                edge_ls.p0.z = aabb.maxpos.z;
                edge_ls.p1.x = edge_ls.p0.x;
                edge_ls.p1.y = aabb.maxpos.y;
                edge_ls.p1.z = edge_ls.p0.z;
                return true;
            }
            case 4:
            {
                edge_ls.p0.x = aabb.minpos.x;
                edge_ls.p0.y = aabb.maxpos.y;
                edge_ls.p0.z = aabb.minpos.z;
                edge_ls.p1.x = aabb.maxpos.x;
                edge_ls.p1.y = edge_ls.p0.y;
                edge_ls.p1.z = edge_ls.p0.z;
                return true;
            }
            case 5:
            {
                edge_ls.p0.x = aabb.maxpos.x;
                edge_ls.p0.y = aabb.maxpos.y;
                edge_ls.p0.z = aabb.minpos.z;
                edge_ls.p1.x = edge_ls.p0.x;
                edge_ls.p1.y = aabb.minpos.y;
                edge_ls.p1.z = edge_ls.p0.z;
                return true;
            }
            case 6:
            {
                edge_ls.p0.x = aabb.maxpos.x;
                edge_ls.p0.y = aabb.minpos.y;
                edge_ls.p0.z = aabb.minpos.z;
                edge_ls.p1.x = aabb.minpos.x;
                edge_ls.p1.y = edge_ls.p0.y;
                edge_ls.p1.z = edge_ls.p0.z;
                return true;
            }
            case 7:
            {
                edge_ls.p0.x = aabb.minpos.x;
                edge_ls.p0.y = aabb.minpos.y;
                edge_ls.p0.z = aabb.minpos.z;
                edge_ls.p1.x = edge_ls.p0.x;
                edge_ls.p1.y = aabb.maxpos.y;
                edge_ls.p1.z = edge_ls.p0.z;
                return true;
            }
            case 8:
            {
                edge_ls.p0.x = aabb.minpos.x;
                edge_ls.p0.y = aabb.maxpos.y;
                edge_ls.p0.z = aabb.minpos.z;
                edge_ls.p1.x = edge_ls.p0.x;
                edge_ls.p1.y = edge_ls.p0.y;
                edge_ls.p1.z = aabb.maxpos.z;
                return true;
            }
            case 9:
            {
                edge_ls.p0.x = aabb.maxpos.x;
                edge_ls.p0.y = aabb.maxpos.y;
                edge_ls.p0.z = aabb.minpos.z;
                edge_ls.p1.x = edge_ls.p0.x;
                edge_ls.p1.y = edge_ls.p0.y;
                edge_ls.p1.z = aabb.maxpos.z;
                return true;
            }
            case 10:
            {
                edge_ls.p0.x = aabb.maxpos.x;
                edge_ls.p0.y = aabb.minpos.y;
                edge_ls.p0.z = aabb.minpos.z;
                edge_ls.p1.x = edge_ls.p0.x;
                edge_ls.p1.y = edge_ls.p0.y;
                edge_ls.p1.z = aabb.maxpos.z;
                return true;
            }
            case 11:
            {
                edge_ls.p0.x = aabb.minpos.x;
                edge_ls.p0.y = aabb.minpos.y;
                edge_ls.p0.z = aabb.minpos.z;
                edge_ls.p1.x = edge_ls.p0.x;
                edge_ls.p1.y = edge_ls.p0.y;
                edge_ls.p1.z = aabb.maxpos.z;
                return true;
            }
            default:
            {
                return true;
            }
        }
    } else {
        return false;
    }
}

__attribute__((weak)) bool MtCollision::getAABBEdge(MtLineSegment& edge, const MtAABB& aabb, u32 VoronoiID) {
    DDON_STUB("MtCollision::getAABBEdge")
    return {};
}

__attribute__((weak)) u32 MtCollision::getAABBEdgeList(MtLineSegment* edge, const MtAABB& aabb, u32 VoronoiID) {
    DDON_STUB("MtCollision::getAABBEdgeList")
    return {};
}

bool MtCollision::getAABBVertex(MtVector3& pos, const MtAABB& aabb, u32 VoronoiID) {
    // Approximate from the ELF
    if (static_cast<int>(VoronoiID) <= 36) {
        switch (VoronoiID - 21u) {
            case 0:
            {
                pos.x = aabb.minpos.x;
                pos.y = aabb.minpos.y;
                pos.z = aabb.minpos.z;
                pos.pad_ = 0.0f;
                return true;
            }
            case 1:
            {
                const f32 t1 = aabb.minpos.y;
                const f32 t2 = aabb.minpos.z;
                pos.x = aabb.maxpos.x;
                pos.y = t1;
                pos.z = t2;
                pos.pad_ = 0.0f;
                return true;
            }
            case 4:
            {
                const f32 t3 = aabb.maxpos.y;
                const f32 t4 = aabb.minpos.z;
                pos.x = aabb.minpos.x;
                pos.y = t3;
                pos.z = t4;
                pos.pad_ = 0.0f;
                return true;
            }
            case 5:
            {
                const f32 t5 = aabb.minpos.z;
                const f32 t6 = aabb.maxpos.y;
                pos.x = aabb.maxpos.x;
                pos.y = t6;
                pos.z = t5;
                pos.pad_ = 0.0f;
                return true;
            }
            default:
            {
                return false;
            }
        }
    } else {
        switch (VoronoiID - 37u) {
            case 0:
            {
                const f32 t0 = aabb.minpos.y;
                const f32 t10 = aabb.maxpos.z;
                pos.x = aabb.minpos.x;
                pos.y = t0;
                pos.z = t10;
                pos.pad_ = 0.0f;
                return true;
            }
            case 1:
            {
                const f32 t7 = aabb.minpos.y;
                const f32 t8 = aabb.maxpos.z;
                pos.x = aabb.maxpos.x;
                pos.y = t7;
                pos.z = t8;
                pos.pad_ = 0.0f;
                return true;
            }
            case 4:
            {
                const f32 t9 = aabb.maxpos.y;
                const f32 t10 = aabb.maxpos.z;
                pos.x = aabb.minpos.x;
                pos.y = t9;
                pos.z = t10;
                pos.pad_ = 0.0f;
                return true;
            }
            case 5:
            {
                pos.x = aabb.maxpos.x;
                pos.y = aabb.maxpos.y;
                pos.z = aabb.maxpos.z;
                pos.pad_ = 0.0f;
                return true;
            }
            default:
            {
                return false;
            }
        }
    }
}

