// Reconstructed from the game's DWARF debug information.
#include <new>
#include <algorithm>
#include "MtCollision.h"
#include "MtCollisionDefine.h"
#include "MtCollisionGjk.h"
#include "MtMath.h"
#include "MtPrimitive2D.h"
#include "MtPrimitive3D.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using f32 = float;
bool intersectCylinderSphereCoreEndPt(const MtVector3& CylinderEndPoint, const f32 r, const MtVector3& CylinderAxisDir, const MtSphere& s);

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

bool MtCollision::intersect(const MtLine& line, const MtPlane& plane, f32& t) {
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

bool MtCollision::intersect(const MtRay& ray, const MtPlane& plane, f32& t) {
    const f32 t0 = plane.normal.x;
    const f32 t1 = plane.normal.y;
    const f32 t2 = ray.dir.x;
    const f32 t3 = ray.dir.y;
    const f32 t4 = plane.normal.z;
    const f32 t5 = ray.dir.z;
    if (((((t0 * t2) + (t1 * t3)) + (t4 * t5)) > -1e-5f) && (1e-5f > (((t0 * t2) + (t1 * t3)) + (t4 * t5)))) {
        t = 3.4028235e38f;
        return false;
    }
    const f32 t6 = ray.from.x;
    const f32 t7 = ray.from.y;
    const f32 t8 = ray.from.z;
    const f32 t9 = plane.dist;
    t = (-(t9 + (((t0 * t6) + (t1 * t7)) + (t4 * t8)))) / (((t0 * t2) + (t1 * t3)) + (t4 * t5));
    return ((-(t9 + (((t0 * t6) + (t1 * t7)) + (t4 * t8)))) / (((t0 * t2) + (t1 * t3)) + (t4 * t5))) >= 0.0f;
}

bool MtCollision::intersect(const MtRayY& rayY, const MtPlane& plane) {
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

__attribute__((weak)) bool MtCollision::find(const MtRayY& RayY, const MtTriangle& tri, f32* pRayY_t, MtContact* pRayYContact, MtContact* pTriangleContact) {
    DDON_STUB("MtCollision::find")
    return {};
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

bool MtCollision::intersect(const MtLineSegment& ls, const MtPlane& plane) {
    f32 toi;
    return intersect(ls, plane, toi, 1.1920929e-07f);
}

bool MtCollision::intersect(const MtLineSegment& ls, const MtPlane& plane, f32& t, const f32 Epsilon) {
    const f32 epsilon = 0.00001f;
    const MtVector3 lsDir = ls.p1 - ls.p0;
    const f32 lsLenSq = lsDir.lengthSq();
    const MtVector3 lsDirN = lsDir * (1.0f / __builtin_sqrtf(lsLenSq));
    const f32 a = lsDirN.innerProduct(plane.getNormalFast());
    if (a > -epsilon && a < epsilon) {
        t = 3.40282347e+38f;
        return false;
    }
    t = -(ls.p0.innerProduct(plane.getNormalFast()) + plane.dist) / a;
    const f32 t2 = t * t;
    return t >= 0.0f && lsLenSq + Epsilon >= t2;
}

bool MtCollision::intersect(const MtSphere& s0, const MtVector3& pos) {
    return (s0.r * s0.r) >= ((((pos.x - s0.pos.x) * (pos.x - s0.pos.x)) + ((pos.y - s0.pos.y) * (pos.y - s0.pos.y))) + ((pos.z - s0.pos.z) * (pos.z - s0.pos.z)));
}

bool MtCollision::intersect(const MtSphere& s0, const MtLine& line) {
    const f32 t0 = s0.r;
    return (t0 * t0) >= MtCollision::sqrDistance(line, reinterpret_cast<const MtVector3&>(s0), static_cast<f32*>(nullptr));
}

bool MtCollision::intersect(const MtSphere& s0, const MtRay& ray) {
    const f32 t0 = s0.r;
    return (t0 * t0) >= MtCollision::sqrDistance(ray, reinterpret_cast<const MtVector3&>(s0), static_cast<f32*>(nullptr));
}

bool MtCollision::intersect(const MtSphere& s0, const MtLineSegment& ls) {
    const f32 t0 = s0.r;
    return (t0 * t0) >= MtCollision::sqrDistance(ls, reinterpret_cast<const MtVector3&>(s0), static_cast<f32*>(nullptr));
}

bool MtCollision::intersect(const MtSphere& s0, const MtSphere& s1) {
    return ((s0.r + s1.r) * (s0.r + s1.r)) >= ((((s1.pos.x - s0.pos.x) * (s1.pos.x - s0.pos.x)) + ((s1.pos.y - s0.pos.y) * (s1.pos.y - s0.pos.y))) + ((s1.pos.z - s0.pos.z) * (s1.pos.z - s0.pos.z)));
}

__attribute__((weak)) bool MtCollision::intersect(const MtSphere& s, const MtOBB& obb) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

bool MtCollision::intersect(const MtCapsule& capsule, const MtVector3& pos) {
    const f32 t0 = capsule.p1.x;
    const f32 t1 = capsule.p0.x;
    const f32 t2 = capsule.p0.y;
    const f32 t3 = capsule.p1.y;
    const f32 t4 = capsule.p1.z;
    const f32 t5 = capsule.p0.z;
    float t6 = 1.1920929e-7f;
    if (t6 > ((((t0 - t1) * (t0 - t1)) + ((t3 - t2) * (t3 - t2))) + ((t4 - t5) * (t4 - t5)))) {
        return (capsule.r * capsule.r) >= ((((pos.x - t1) * (pos.x - t1)) + ((pos.y - t2) * (pos.y - t2))) + ((pos.z - t5) * (pos.z - t5)));
    } else {
        const f32 sqrDist = MtCollision::sqrDistance(reinterpret_cast<const MtLineSegment&>(capsule), pos, static_cast<f32*>(nullptr));
        return (capsule.r * capsule.r) >= sqrDist;
    }
}

bool MtCollision::intersect(const MtCapsule& capsule, const MtLine& line) {
    const f32 t0 = capsule.p1.x - capsule.p0.x, t3 = capsule.p1.y - capsule.p0.y, t4 = capsule.p1.z - capsule.p0.z;
    if (t0 * t0 + t3 * t3 + t4 * t4 < 1.1920929e-07f) {
        const MtSphere _s0 = capsule.getSpherePoint0();
        const f32 t1 = capsule.r * capsule.r;
        return sqrDistance(line, reinterpret_cast<const MtVector3&>(_s0), nullptr) <= t1;
    }
    const MtLineSegment& t2 = reinterpret_cast<const MtLineSegment&>(capsule);
    const f32 distSq = sqrDistance(t2, line, nullptr, nullptr, 0.001f);
    return distSq <= capsule.r * capsule.r;
}

bool MtCollision::intersect(const MtCapsule& capsule, const MtRay& ray) {
    const f32 t0 = capsule.p1.x - capsule.p0.x, t3 = capsule.p1.y - capsule.p0.y, t4 = capsule.p1.z - capsule.p0.z;
    if (t0 * t0 + t3 * t3 + t4 * t4 < 1.1920929e-07f) {
        const MtSphere _s0 = capsule.getSpherePoint0();
        const f32 t1 = capsule.r * capsule.r;
        return sqrDistance(ray, reinterpret_cast<const MtVector3&>(_s0), nullptr) <= t1;
    }
    const MtLineSegment& t2 = reinterpret_cast<const MtLineSegment&>(capsule);
    const f32 distSq = sqrDistance(ray, t2, nullptr, nullptr, 0.001f);
    return distSq <= capsule.r * capsule.r;
}

bool MtCollision::intersect(const MtCapsule& capsule, const MtLineSegment& ls) {
    const f32 t0 = capsule.p1.x - capsule.p0.x, t2 = capsule.p1.y - capsule.p0.y, t3 = capsule.p1.z - capsule.p0.z;
    if (t0 * t0 + t2 * t2 + t3 * t3 < 1.1920929e-07f) {
        const MtSphere _s0 = capsule.getSpherePoint0();
        const f32 t1 = capsule.r * capsule.r;
        return sqrDistance(ls, reinterpret_cast<const MtVector3&>(_s0), nullptr) <= t1;
    }
    const MtLineSegment& capsule_axis = reinterpret_cast<const MtLineSegment&>(capsule);
    const f32 distSq = sqrDistance(capsule_axis, ls, nullptr, nullptr, 0.001f);
    return distSq <= capsule.r * capsule.r;
}

bool MtCollision::intersect(const MtCapsule& capsule, const MtSphere& sphere) {
    const MtLineSegment& _c0Axis = capsule.getAxisFast();
    if ((_c0Axis.p1 - _c0Axis.p0).lengthSq() < 1.1920929e-07f) {
        const MtSphere _s0(capsule.p0, capsule.r);
        return intersect(_s0, sphere);
    }
    const MtLineSegment& ls = capsule.getAxisFast();
    const f32 distSq = sqrDistance(ls, sphere.getPos(), nullptr);
    const f32 extent = capsule.r + sphere.r;
    return distSq <= extent * extent;
}

bool MtCollision::intersect(const MtCapsule& capsule0, const MtCapsule& capsule1) {
    const MtLineSegment& capsule0Axis = capsule0.getAxisFast();
    const MtLineSegment& capsule1Axis = capsule1.getAxisFast();
    if ((capsule0Axis.p1 - capsule0Axis.p0).lengthSq() < 1.1920929e-07f) {
        const MtSphere s0(capsule0.p0, capsule0.r);
        if ((capsule1Axis.p1 - capsule1Axis.p0).lengthSq() < 1.1920929e-07f) {
            const MtSphere s1(capsule0.p0, capsule0.r);
            return intersect(s0, s1);
        }
        return intersect(s0, capsule1);
    } else if ((capsule1Axis.p1 - capsule1Axis.p0).lengthSq() < 1.1920929e-07f) {
        const MtSphere s1(capsule0.p0, capsule0.r);
        return intersect(capsule0, s1);
    }
    const MtLineSegment& ls0 = capsule0.getAxisFast();
    const MtLineSegment& ls1 = capsule1.getAxisFast();
    const f32 distSq = sqrDistance(ls0, ls1, nullptr, nullptr, 0.001f);
    const f32 extent = capsule0.r + capsule1.r;
    return distSq <= extent * extent;
}

bool MtCollision::intersect(const MtCapsule& capsule, const MtAABB& aabb) {
    const MtLineSegment& _c0Axis = capsule.getAxisFast();
    const MtLineSegment& ls = _c0Axis;
    if (1.1920929e-7f > (ls.p1 - ls.p0).lengthSq()) {
        const MtSphere _s0 = capsule.getSpherePoint0();
        // workaround
        const f32 distSq = sqrDistance(aabb, *reinterpret_cast<const MtVector3*>(&_s0.pos));
        return _s0.r * _s0.r >= distSq;
    }
    const f32 distSq = sqrDistance(aabb, _c0Axis);
    return capsule.r * capsule.r >= distSq;
}

bool MtCollision::intersect(const MtCapsule& capsule, const MtOBB& obb) {
    const MtLineSegment& _c0Axis = capsule.getAxisFast();
    if (1.1920929e-7f > (_c0Axis.p1 - _c0Axis.p0).lengthSq()) {
        const MtSphere _s0 = capsule.getSpherePoint0();
        return intersect(_s0, obb);
    }
    const MtMatrix ObbMatrixInverse = obb.coord.inverse();
    const MtAABB LocalAABB(MtVector3(obb.extent.x * MtVector3::NegativeOne.x, obb.extent.y * MtVector3::NegativeOne.y, obb.extent.z * MtVector3::NegativeOne.z), obb.extent);
    const MtCapsule LocalCapsule = capsule.transform(ObbMatrixInverse);
    return intersect(LocalCapsule, LocalAABB);
}

bool MtCollision::intersect(const MtCapsule& capsule, const MtPlane& plane) {
    if (1.1920929e-7f > ((((capsule.p1.x - capsule.p0.x) * (capsule.p1.x - capsule.p0.x)) + ((capsule.p1.y - capsule.p0.y) * (capsule.p1.y - capsule.p0.y))) + ((capsule.p1.z - capsule.p0.z) * (capsule.p1.z - capsule.p0.z)))) {
        return capsule.r >= __builtin_fabsf(plane.dist + (((capsule.p0.x * plane.normal.x) + (capsule.p0.y * plane.normal.y)) + (capsule.p0.z * plane.normal.z)));
    } else {
        if (0.001f > __builtin_fabsf(((plane.normal.x * ((capsule.p1.x - capsule.p0.x) * (1.0f / __builtin_sqrtf((((capsule.p1.x - capsule.p0.x) * (capsule.p1.x - capsule.p0.x)) + ((capsule.p1.y - capsule.p0.y) * (capsule.p1.y - capsule.p0.y))) + ((capsule.p1.z - capsule.p0.z) * (capsule.p1.z - capsule.p0.z)))))) + (plane.normal.y * ((capsule.p1.y - capsule.p0.y) * (1.0f / __builtin_sqrtf((((capsule.p1.x - capsule.p0.x) * (capsule.p1.x - capsule.p0.x)) + ((capsule.p1.y - capsule.p0.y) * (capsule.p1.y - capsule.p0.y))) + ((capsule.p1.z - capsule.p0.z) * (capsule.p1.z - capsule.p0.z))))))) + (plane.normal.z * ((capsule.p1.z - capsule.p0.z) * (1.0f / __builtin_sqrtf((((capsule.p1.x - capsule.p0.x) * (capsule.p1.x - capsule.p0.x)) + ((capsule.p1.y - capsule.p0.y) * (capsule.p1.y - capsule.p0.y))) + ((capsule.p1.z - capsule.p0.z) * (capsule.p1.z - capsule.p0.z)))))))) {
            if (capsule.r >= (plane.dist + (((capsule.p0.x * plane.normal.x) + (capsule.p0.y * plane.normal.y)) + (capsule.p0.z * plane.normal.z)))) {
                return true;
            } else {
                return false;
            }
        } else {
            if (((plane.dist + (((capsule.p0.x * plane.normal.x) + (capsule.p0.y * plane.normal.y)) + (capsule.p0.z * plane.normal.z))) * (1.0f / (((plane.normal.x * ((capsule.p1.x - capsule.p0.x) * (1.0f / __builtin_sqrtf((((capsule.p1.x - capsule.p0.x) * (capsule.p1.x - capsule.p0.x)) + ((capsule.p1.y - capsule.p0.y) * (capsule.p1.y - capsule.p0.y))) + ((capsule.p1.z - capsule.p0.z) * (capsule.p1.z - capsule.p0.z)))))) + (plane.normal.y * ((capsule.p1.y - capsule.p0.y) * (1.0f / __builtin_sqrtf((((capsule.p1.x - capsule.p0.x) * (capsule.p1.x - capsule.p0.x)) + ((capsule.p1.y - capsule.p0.y) * (capsule.p1.y - capsule.p0.y))) + ((capsule.p1.z - capsule.p0.z) * (capsule.p1.z - capsule.p0.z))))))) + (plane.normal.z * ((capsule.p1.z - capsule.p0.z) * (1.0f / __builtin_sqrtf((((capsule.p1.x - capsule.p0.x) * (capsule.p1.x - capsule.p0.x)) + ((capsule.p1.y - capsule.p0.y) * (capsule.p1.y - capsule.p0.y))) + ((capsule.p1.z - capsule.p0.z) * (capsule.p1.z - capsule.p0.z))))))))) > -0.0f) {
                if (capsule.r >= (plane.dist + (((capsule.p0.x * plane.normal.x) + (capsule.p0.y * plane.normal.y)) + (capsule.p0.z * plane.normal.z)))) {
                    return true;
                } else {
                    return false;
                }
            } else {
                if ((-((plane.dist + (((capsule.p0.x * plane.normal.x) + (capsule.p0.y * plane.normal.y)) + (capsule.p0.z * plane.normal.z))) * (1.0f / (((plane.normal.x * ((capsule.p1.x - capsule.p0.x) * (1.0f / __builtin_sqrtf((((capsule.p1.x - capsule.p0.x) * (capsule.p1.x - capsule.p0.x)) + ((capsule.p1.y - capsule.p0.y) * (capsule.p1.y - capsule.p0.y))) + ((capsule.p1.z - capsule.p0.z) * (capsule.p1.z - capsule.p0.z)))))) + (plane.normal.y * ((capsule.p1.y - capsule.p0.y) * (1.0f / __builtin_sqrtf((((capsule.p1.x - capsule.p0.x) * (capsule.p1.x - capsule.p0.x)) + ((capsule.p1.y - capsule.p0.y) * (capsule.p1.y - capsule.p0.y))) + ((capsule.p1.z - capsule.p0.z) * (capsule.p1.z - capsule.p0.z))))))) + (plane.normal.z * ((capsule.p1.z - capsule.p0.z) * (1.0f / __builtin_sqrtf((((capsule.p1.x - capsule.p0.x) * (capsule.p1.x - capsule.p0.x)) + ((capsule.p1.y - capsule.p0.y) * (capsule.p1.y - capsule.p0.y))) + ((capsule.p1.z - capsule.p0.z) * (capsule.p1.z - capsule.p0.z)))))))))) > ((((capsule.p1.x - capsule.p0.x) * ((capsule.p1.x - capsule.p0.x) * (1.0f / __builtin_sqrtf((((capsule.p1.x - capsule.p0.x) * (capsule.p1.x - capsule.p0.x)) + ((capsule.p1.y - capsule.p0.y) * (capsule.p1.y - capsule.p0.y))) + ((capsule.p1.z - capsule.p0.z) * (capsule.p1.z - capsule.p0.z)))))) + ((capsule.p1.y - capsule.p0.y) * ((capsule.p1.y - capsule.p0.y) * (1.0f / __builtin_sqrtf((((capsule.p1.x - capsule.p0.x) * (capsule.p1.x - capsule.p0.x)) + ((capsule.p1.y - capsule.p0.y) * (capsule.p1.y - capsule.p0.y))) + ((capsule.p1.z - capsule.p0.z) * (capsule.p1.z - capsule.p0.z))))))) + ((capsule.p1.z - capsule.p0.z) * ((capsule.p1.z - capsule.p0.z) * (1.0f / __builtin_sqrtf((((capsule.p1.x - capsule.p0.x) * (capsule.p1.x - capsule.p0.x)) + ((capsule.p1.y - capsule.p0.y) * (capsule.p1.y - capsule.p0.y))) + ((capsule.p1.z - capsule.p0.z) * (capsule.p1.z - capsule.p0.z)))))))) {
                    if (capsule.r >= (plane.dist + (((capsule.p1.x * plane.normal.x) + (capsule.p1.y * plane.normal.y)) + (capsule.p1.z * plane.normal.z)))) {
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    return true;
                }
            }
        }
    }
}

bool MtCollision::intersect(const MtAABB& aabb, const MtLine& line) {
    f32 line_t;
    return MtCollision::intersect(aabb, line, &line_t);
}

bool MtCollision::intersect(const MtAABB& aabb, const MtLine& line, f32* pLine_t) {
    MtVector3 pos_to_max = aabb.maxpos - line.from;
    MtVector3 pos_to_min = aabb.minpos - line.from;
    f32 t_max = 3.40282347e+38f;
    f32 t_min = -3.40282347e+38f;
    f32 t1, t2;
    MtVector3 div;
    div.x = line.dir.x == 0.0f ? 0.0f : 1.0f / line.dir.x;
    div.y = line.dir.y == 0.0f ? 0.0f : 1.0f / line.dir.y;
    div.z = line.dir.z == 0.0f ? 0.0f : 1.0f / line.dir.z;
    pos_to_max *= div;
    pos_to_min *= div;
    if (fabsf(line.dir.x) < 0.001f) {
        if (aabb.minpos.x > line.from.x || line.from.x > aabb.maxpos.x) {
            return false;
        }
    } else {
        t1 = pos_to_min.x;
        t2 = pos_to_max.x;
        if (t1 > t2) {
            const f32 tmp = t1;
            t1 = t2;
            t2 = tmp;
        }
        if (t1 > t_min) {
            t_min = t1;
        }
        if (t2 < t_max) {
            t_max = t2;
        }
        if (t_min > t_max) {
            return false;
        }
    }
    if (fabsf(line.dir.y) < 0.001f) {
        if (aabb.minpos.y > line.from.y || line.from.y > aabb.maxpos.y) {
            return false;
        }
    } else {
        t1 = pos_to_min.y;
        t2 = pos_to_max.y;
        if (t1 > t2) {
            const f32 tmp = t1;
            t1 = t2;
            t2 = tmp;
        }
        if (t1 > t_min) {
            t_min = t1;
        }
        if (t2 < t_max) {
            t_max = t2;
        }
        if (t_min > t_max) {
            return false;
        }
    }
    if (fabsf(line.dir.z) < 0.001f) {
        if (aabb.minpos.z > line.from.z || line.from.z > aabb.maxpos.z) {
            return false;
        }
    } else {
        t1 = pos_to_min.z;
        t2 = pos_to_max.z;
        if (t1 > t2) {
            const f32 tmp = t1;
            t1 = t2;
            t2 = tmp;
        }
        if (t1 > t_min) {
            t_min = t1;
        }
        if (t2 < t_max) {
            t_max = t2;
        }
        if (t_min > t_max) {
            return false;
        }
    }
    if (pLine_t != nullptr) {
        *pLine_t = t_min;
    }
    return true;
}

bool MtCollision::intersect(const MtAABB& aabb, const MtRay& ray) {
    f32 line_t;
    return MtCollision::intersect(aabb, ray, &line_t);
}

bool MtCollision::intersect(const MtAABB& aabb, const MtRay& ray, f32* pRay_t) {
    MtVector3 pos_to_max = aabb.maxpos - ray.from;
    MtVector3 pos_to_min = aabb.minpos - ray.from;
    f32 t_max = 3.40282347e+38f;
    f32 t_min = -3.40282347e+38f;
    f32 t1, t2;
    MtVector3 div;
    div.x = ray.dir.x == 0.0f ? 0.0f : 1.0f / ray.dir.x;
    div.y = ray.dir.y == 0.0f ? 0.0f : 1.0f / ray.dir.y;
    div.z = ray.dir.z == 0.0f ? 0.0f : 1.0f / ray.dir.z;
    pos_to_max *= div;
    pos_to_min *= div;
    if (fabsf(ray.dir.x) < 0.001f) {
        if (aabb.minpos.x > ray.from.x || ray.from.x > aabb.maxpos.x) {
            return false;
        }
    } else {
        t1 = pos_to_min.x;
        t2 = pos_to_max.x;
        if (t1 < 0.0f && t2 < 0.0f) {
            return false;
        }
        if (t1 > t2) {
            const f32 tmp = t1;
            t1 = t2;
            t2 = tmp;
        }
        if (t1 > t_min) {
            t_min = t1;
        }
        if (t2 < t_max) {
            t_max = t2;
        }
        if (t_min > t_max) {
            return false;
        }
    }
    if (fabsf(ray.dir.y) < 0.001f) {
        if (aabb.minpos.y > ray.from.y || ray.from.y > aabb.maxpos.y) {
            return false;
        }
    } else {
        t1 = pos_to_min.y;
        t2 = pos_to_max.y;
        if (t1 < 0.0f && t2 < 0.0f) {
            return false;
        }
        if (t1 > t2) {
            const f32 tmp = t1;
            t1 = t2;
            t2 = tmp;
        }
        if (t1 > t_min) {
            t_min = t1;
        }
        if (t2 < t_max) {
            t_max = t2;
        }
        if (t_min > t_max) {
            return false;
        }
    }
    if (fabsf(ray.dir.z) < 0.001f) {
        if (aabb.minpos.z > ray.from.z || ray.from.z > aabb.maxpos.z) {
            return false;
        }
    } else {
        t1 = pos_to_min.z;
        t2 = pos_to_max.z;
        if (t1 < 0.0f && t2 < 0.0f) {
            return false;
        }
        if (t1 > t2) {
            const f32 tmp = t1;
            t1 = t2;
            t2 = tmp;
        }
        if (t1 > t_min) {
            t_min = t1;
        }
        if (t2 < t_max) {
            t_max = t2;
        }
        if (t_min > t_max) {
            return false;
        }
    }
    if (pRay_t != nullptr) {
        *pRay_t = t_min;
    }
    return true;
}

bool MtCollision::intersect(const MtAABB& aabb, const MtLineSegment& ls) {
    f32 line_t;
    return MtCollision::intersect(aabb, ls, &line_t);
}

bool MtCollision::intersect(const MtAABB& aabb, const MtLineSegment& ls, f32* pLS_t) {
    if ((ls.p1 - ls.p0).lengthSq() < 1.1920929e-07f) {
        if (pLS_t != nullptr) {
            *pLS_t = 0.0f;
        }
        return intersect(aabb, ls.p0);
    }
    const MtVector3 pos_to_max = aabb.maxpos - ls.p0;
    const MtVector3 pos_to_min = aabb.minpos - ls.p0;
    const MtVector3 dir = ls.p1 - ls.p0;
    const MtVector3 dirN = dir.normalizeFast();
    const MtVector3 dirNR(dirN.x != 0.0f ? 1.0f / dirN.x : 0.0f, dirN.y != 0.0f ? 1.0f / dirN.y : 0.0f, dirN.z != 0.0f ? 1.0f / dirN.z : 0.0f);
    const MtVector3 limit = dir * dirNR;
    const MtVector3 t1_4 = pos_to_min * dirNR;
    const MtVector3 t2_4 = pos_to_max * dirNR;
    f32 t_max = 3.40282347e+38f;
    f32 t_min = -3.40282347e+38f;
    f32 t1;
    f32 t2;
    if (fabsf(dirN.x) < 0.001f) {
        if (aabb.minpos.x > ls.p0.x || ls.p0.x > aabb.maxpos.x) {
            return false;
        }
    } else {
        t1 = t1_4.x;
        t2 = t2_4.x;
        if (t1 < 0.0f && t2 < 0.0f) {
            return false;
        }
        if (t1 > limit.x && t2 > limit.x) {
            return false;
        }
        if (t1 > t2) {
            const f32 tmp = t1;
            t1 = t2;
            t2 = tmp;
        }
        if (t1 > t_min) {
            t_min = t1;
        }
        if (t2 < t_max) {
            t_max = t2;
        }
        if (t_min > t_max) {
            return false;
        }
    }
    if (fabsf(dirN.z) < 0.001f) {
        if (aabb.minpos.z > ls.p0.z || ls.p0.z > aabb.maxpos.z) {
            return false;
        }
    } else {
        t1 = t1_4.z;
        t2 = t2_4.z;
        if (t1 < 0.0f && t2 < 0.0f) {
            return false;
        }
        if (t1 > limit.z && t2 > limit.z) {
            return false;
        }
        if (t1 > t2) {
            const f32 tmp = t1;
            t1 = t2;
            t2 = tmp;
        }
        if (t1 > t_min) {
            t_min = t1;
        }
        if (t2 < t_max) {
            t_max = t2;
        }
        if (t_min > t_max) {
            return false;
        }
    }
    if (fabsf(dirN.y) < 0.001f) {
        if (aabb.minpos.y > ls.p0.y || ls.p0.y > aabb.maxpos.y) {
            return false;
        }
    } else {
        t1 = t1_4.y;
        t2 = t2_4.y;
        if (t1 < 0.0f && t2 < 0.0f) {
            return false;
        }
        if (t1 > limit.y && t2 > limit.y) {
            return false;
        }
        if (t1 > t2) {
            const f32 tmp = t1;
            t1 = t2;
            t2 = tmp;
        }
        if (t1 > t_min) {
            t_min = t1;
        }
        if (t2 < t_max) {
            t_max = t2;
        }
        if (t_min > t_max) {
            return false;
        }
    }
    if (pLS_t != nullptr) {
        *pLS_t = t_min;
    }
    return true;
}

bool MtCollision::intersect(const MtAABB& aabb, const MtSphere& sphere) {
    f32 t1 = MtCollision::sqrDistance(aabb, reinterpret_cast<const MtVector3&>(sphere));
    return (sphere.r * sphere.r) >= t1;
}

bool MtCollision::intersect(const MtAABB& aabb, const MtOBB& obb) {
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

bool MtCollision::intersect(const MtOBB& obb0, const MtOBB& obb1) {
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

bool MtCollision::intersect(const MtAABB& aabb, const MtPlane& plane) {
    return (((__builtin_fabsf(plane.normal.x) * (aabb.maxpos.x - (0.5f * (aabb.maxpos.x + aabb.minpos.x)))) + (__builtin_fabsf(plane.normal.y) * (aabb.maxpos.y - (0.5f * (aabb.maxpos.y + aabb.minpos.y))))) + (__builtin_fabsf(plane.normal.z) * (aabb.maxpos.z - (0.5f * (aabb.maxpos.z + aabb.minpos.z))))) >= __builtin_fabsf(plane.dist + (((plane.normal.x * (0.5f * (aabb.maxpos.x + aabb.minpos.x))) + (plane.normal.y * (0.5f * (aabb.maxpos.y + aabb.minpos.y)))) + (plane.normal.z * (0.5f * (aabb.maxpos.z + aabb.minpos.z)))));
}

bool MtCollision::intersect(const MtOBB& obb, const MtVector3& pos) {
    const MtAABB lOBB(-obb.extent, obb.extent);
    const MtMatrix matInv = obb.coord.inverse();
    const MtVector3 lPos = pos.transform(matInv);
    return intersect(lOBB, lPos);
}

bool MtCollision::intersect(const MtOBB& obb, const MtLine& line) {
    const MtAABB LocalAABB(-obb.extent, obb.extent);
    const MtMatrix matI = obb.coord.inverse();
    const MtVector3 from = line.from.transform(matI);
    const MtVector3 dir = line.dir.transformNormal(matI).normalizeFast();
    MtLine LocalLine;
    LocalLine.from = from;
    LocalLine.dir = dir;
    return intersect(LocalAABB, LocalLine);
}

bool MtCollision::intersect(const MtOBB& obb, const MtRay& ray) {
    const MtAABB LocalAABB(-obb.extent, obb.extent);
    const MtMatrix matI = obb.coord.inverse();
    const MtVector3 from = ray.from.transform(matI);
    const MtVector3 dir = ray.dir.transformNormal(matI).normalizeFast();
    const MtRay LocalRay(from, dir);
    return intersect(LocalAABB, LocalRay);
}

bool MtCollision::intersect(const MtOBB& obb, const MtLineSegment& ls) {
    f32 t1;
    const MtAABB lOBB(MtVector3(-obb.extent.x, -obb.extent.y, -obb.extent.z), obb.extent);
    const MtMatrix matInv = obb.coord.inverse();
    const MtVector3 p0 = ls.p0.transform(matInv);
    const MtVector3 p1 = ls.p1.transform(matInv);
    const MtLineSegment lsL(p0, p1);
    return intersect(lOBB, lsL, &t1);
}

__attribute__((weak)) bool MtCollision::intersect(const MtOBB& obb, const MtSphere& sphere) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

bool MtCollision::intersect(const MtOBB& obb, const MtCapsule& capsule) {
    const MtAABB lOBB(MtVector3(-obb.extent.x, -obb.extent.y, -obb.extent.z), obb.extent);
    const MtMatrix matInv = obb.coord.inverse();
    const MtCapsule lCapsule = capsule.transform(matInv);
    return intersect(lOBB, lCapsule);
}

bool MtCollision::intersect(const MtOBB& obb, const MtAABB& aabb) {
    const MtVector3 t1 = aabb.maxpos + aabb.minpos;
    const MtVector3 t2(t1.x * 0.5f, t1.y * 0.5f, t1.z * 0.5f);
    MtOBB t3;
    t3.extent = aabb.maxpos - t2;
    t3.coord.m[0].x = 1.0f;
    new (&t3.coord.m[0].y) MtFloat4(0.0f, 0.0f, 0.0f, 0.0f);
    t3.coord.m[1].y = 1.0f;
    new (&t3.coord.m[1].z) MtFloat4(0.0f, 0.0f, 0.0f, 0.0f);
    t3.coord.m[2].z = 1.0f;
    t3.coord.m[2].w = 0.0f;
    t3.coord.m[3].x = t2.x;
    t3.coord.m[3].y = t2.y;
    t3.coord.m[3].z = t2.z;
    t3.coord.m[3].w = 1.0f;
    MtContact t4;
    MtContact t5;
    return closestCore(t3, obb, t4, t5, true, false);
}

bool MtCollision::intersect(const MtOBB& obb, const MtPlane& plane) {
    const MtVector3 u0 = obb.coord.m[0];
    const MtVector3 u1 = obb.coord.m[1];
    const MtVector3 u2 = obb.coord.m[2];
    const MtVector3 c = obb.coord.m[3];
    const MtVector3& n = plane.getNormalFast();
    const f32 r = __builtin_fabsf(u0.innerProduct(n)) * obb.extent.x
        + __builtin_fabsf(u1.innerProduct(n)) * obb.extent.y
        + __builtin_fabsf(u2.innerProduct(n)) * obb.extent.z;
    const f32 s = c.innerProduct(n) + plane.dist;
    return __builtin_fabsf(s) <= r;
}

bool MtCollision::intersect(const MtTriangle& tri, const MtVector3& pos, const bool FlgEnableDistanceCheck, const f32 HitDistanceEpsilon) {
    const MtPlane triPlane(tri.p0, tri.p1, tri.p2);
    if (FlgEnableDistanceCheck) {
        const f32 distance = triPlane.getNormalFast().innerProduct(pos) + triPlane.dist;
        const f32 distanceA = fabsf(distance);
        if (distanceA > HitDistanceEpsilon) {
            return false;
        }
    }
    return intersectFast(tri.p0, tri.p1, tri.p2, triPlane.getNormalFast(), pos, 0.01f);
}

bool MtCollision::intersect(const MtTriangle& tri, const MtLine& line) {
    f32 t;
    MtVector3 pos;
    return MtCollision::intersect(tri, line, pos, t);
}

__attribute__((weak)) bool MtCollision::intersect(const MtTriangle& tri, const MtLine& line, MtVector3& pos, f32& t) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

bool MtCollision::intersect(const MtTriangle& tri, const MtRay& ray) {
    f32 t;
    MtVector3 pos;
    return MtCollision::intersect(tri, ray, pos, t);
}

bool MtCollision::intersect(const MtTriangle& tri, const MtRay& ray, MtVector3& pos, f32& t) {
    const MtPlane triPlane(tri.p0, tri.p1, tri.p2);
    const MtVector3& triNormal = triPlane.getNormalFast();
    t = 0.0f;
    if (!intersect(ray, triPlane, t)) {
        return false;
    }
    pos = ray.from + ray.dir * t;
    return intersectFast(tri.p0, tri.p1, tri.p2, triNormal, pos, 0.01f);
}

bool MtCollision::intersect(const MtTriangle& tri, const MtLineSegment& ls) {
    MtVector3 pos;
    return intersect(tri, ls, pos);
}

bool MtCollision::intersect(const MtTriangle& tri, const MtLineSegment& ls, MtVector3& pos) {
    f32 t;
    return MtCollision::intersect(tri, ls, pos, t);
}

bool MtCollision::intersect(const MtTriangle& tri, const MtLineSegment& ls, MtVector3& pos, f32& t) {
    const MtPlane triPlane(tri.p0, tri.p1, tri.p2);
    const MtVector3& triNormal = triPlane.getNormalFast();
    t = 0.0f;
    if (!intersect(ls, triPlane, t, 1.1920929e-07f)) {
        if (t != 3.40282347e+38f) {
            return false;
        }
        f32 dist = distance(triPlane, ls.p0);
        if (fabsf(dist) >= 0.001f) {
            return false;
        }
        f32 t = 0.0f;
        MtLineSegment e01(tri.p0, tri.p1);
        if (sqrDistance(e01, ls, nullptr, &t, 0.001f) < 0.001f) {
            pos = ls.getPos(t);
            return true;
        }
        MtLineSegment e12(tri.p1, tri.p2);
        if (sqrDistance(e12, ls, nullptr, &t, 0.001f) < 0.001f) {
            pos = ls.getPos(t);
            return true;
        }
        MtLineSegment e02(tri.p0, tri.p2);
        if (sqrDistance(e02, ls, nullptr, &t, 0.001f) < 0.001f) {
            pos = ls.getPos(t);
            return true;
        }
        if (intersectFast(tri.p0, tri.p1, tri.p2, triNormal, ls.p0, 0.01f)) {
            pos = ls.p0;
            return true;
        }
        if (intersectFast(tri.p0, tri.p1, tri.p2, triNormal, ls.p1, 0.01f)) {
            pos = ls.p1;
            return true;
        }
        return false;
    }
    pos = ls.getPos(t);
    return intersectFast(tri.p0, tri.p1, tri.p2, triNormal, pos, 0.01f);
}

bool MtCollision::intersect(const MtTriangle& tri, const MtSphere& s) {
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

bool MtCollision::intersect(const MtTriangle& tri, const MtCapsule& cap) {
    const MtLineSegment& capAxis = cap.getAxisFast();
    if (capAxis.isDegeneracy(0.001f)) {
        MtSphere s(cap.p0, cap.r);
        return intersect(tri, s);
    }
    const f32 distSq = sqrDistance(tri, capAxis, nullptr);
    return distSq - cap.r * cap.r <= 0.001f;
}

bool MtCollision::intersect(const MtTriangle& tri, const MtAABB& aabb) {
        const MtVector3 center = aabb.getCenter();
    const MtVector3 extent = aabb.getExtent();
    const MtVector3 v0 = tri.p0 - center;
    const MtVector3 v1 = tri.p1 - center;
    const MtVector3 v2 = tri.p2 - center;
    const MtVector3 f0 = v1 - v0;
    const MtVector3 f1 = v2 - v1;
    const MtVector3 f2 = v0 - v2;
    f32 p0, p1, p2, r;
    MtVector3 separate_axis;
    
    separate_axis = MtVector3(0.0f, -f0.z, f0.y);
    p0 = separate_axis.innerProduct(v0);
    p2 = separate_axis.innerProduct(v2);
    r = extent.y * __builtin_fabsf(f0.z) + extent.z * __builtin_fabsf(f0.y);
    if (std::max(-std::max(p0, p2), std::min(p0, p2)) > r) {
        return false;
    }
    
    separate_axis = MtVector3(0.0f, -f1.z, f1.y);
    p0 = separate_axis.innerProduct(v0);
    p1 = separate_axis.innerProduct(v1);
    r = extent.y * __builtin_fabsf(f1.z) + extent.z * __builtin_fabsf(f1.y);
    if (std::max(-std::max(p0, p1), std::min(p0, p1)) > r) {
        return false;
    }
    
    separate_axis = MtVector3(0.0f, -f2.z, f2.y);
    p1 = separate_axis.innerProduct(v1);
    p2 = separate_axis.innerProduct(v2);
    r = extent.y * __builtin_fabsf(f2.z) + extent.z * __builtin_fabsf(f2.y);
    if (std::max(-std::max(p1, p2), std::min(p1, p2)) > r) {
        return false;
    }
    
    separate_axis = MtVector3(f0.z, 0.0f, -f0.x);
    p0 = separate_axis.innerProduct(v0);
    p2 = separate_axis.innerProduct(v2);
    r = extent.x * __builtin_fabsf(f0.z) + extent.z * __builtin_fabsf(f0.x);
    if (std::max(-std::max(p0, p2), std::min(p0, p2)) > r) {
        return false;
    }
    
    separate_axis = MtVector3(f1.z, 0.0f, -f1.x);
    p0 = separate_axis.innerProduct(v0);
    p1 = separate_axis.innerProduct(v1);
    r = extent.x * __builtin_fabsf(f1.z) + extent.z * __builtin_fabsf(f1.x);
    if (std::max(-std::max(p0, p1), std::min(p0, p1)) > r) {
        return false;
    }
    
    separate_axis = MtVector3(f2.z, 0.0f, -f2.x);
    p1 = separate_axis.innerProduct(v1);
    p2 = separate_axis.innerProduct(v2);
    r = extent.x * __builtin_fabsf(f2.z) + extent.z * __builtin_fabsf(f2.x);
    if (std::max(-std::max(p1, p2), std::min(p1, p2)) > r) {
        return false;
    }
    
    separate_axis = MtVector3(-f0.y, f0.x, 0.0f);
    p0 = separate_axis.innerProduct(v0);
    p2 = separate_axis.innerProduct(v2);
    r = extent.x * __builtin_fabsf(f0.y) + extent.y * __builtin_fabsf(f0.x);
    if (std::max(-std::max(p0, p2), std::min(p0, p2)) > r) {
        return false;
    }
    
    separate_axis = MtVector3(-f1.y, f1.x, 0.0f);
    p0 = separate_axis.innerProduct(v0);
    p1 = separate_axis.innerProduct(v1);
    r = extent.x * __builtin_fabsf(f1.y) + extent.y * __builtin_fabsf(f1.x);
    if (std::max(-std::max(p0, p1), std::min(p0, p1)) > r) {
        return false;
    }
    
    separate_axis = MtVector3(-f2.y, f2.x, 0.0f);
    p1 = separate_axis.innerProduct(v1);
    p2 = separate_axis.innerProduct(v2);
    r = extent.x * __builtin_fabsf(f2.y) + extent.y * __builtin_fabsf(f2.x);
    if (std::max(-std::max(p1, p2), std::min(p1, p2)) > r) {
        return false;
    }
    
    MtAABB taabb;
    MtTriangle t(tri.p0, tri.p1, tri.p2);
    t.getBoundingAABB(taabb);
    if (!intersect(taabb, aabb)) {
        return false;
    }
    
    const MtPlane plane(tri.p0, tri.p1, tri.p2);
    auto intersectPlane = [](const MtAABB& aabb, const MtPlane& plane) {
        const MtVector3 aabbCenter = (aabb.minpos + aabb.maxpos) * 0.5f;
        const MtVector3 aabbExtent = aabb.maxpos - aabbCenter;
        const MtVector3& planeNormal = plane.getNormalFast();
        const MtVector3 planeNormalA(__builtin_fabsf(planeNormal.x), __builtin_fabsf(planeNormal.y), __builtin_fabsf(planeNormal.z));
        const f32 r = aabbExtent.innerProduct(planeNormalA);
        const f32 s = planeNormal.innerProduct(aabbCenter) + plane.dist;
        return __builtin_fabsf(s) <= r;
    };
    return intersectPlane(aabb, plane);
}

bool MtCollision::intersect(const MtTriangle& tri, const MtOBB& obb) {
    MtAABB lOBB(-obb.extent, obb.extent);
    MtMatrix matInv = obb.coord.inverse();
    MtTriangle ltri(tri.p0.transform(matInv), tri.p1.transform(matInv), tri.p2.transform(matInv));
    return intersect(ltri, lOBB);
}

bool MtCollision::intersect(const MtTriangle& tri0, const MtTriangle& tri1) {
    u32 i;
    MtVector3 triNormal0 = tri0.getNormal();
    MtVector3 triNormal1 = tri1.getNormal();
    if (triNormal0.innerProduct(triNormal1) >= 0.999999881f) {
        MtLineSegment EdgeLS[3] = {
            MtLineSegment(tri1.p0, tri1.p1),
            MtLineSegment(tri1.p0, tri1.p2),
            MtLineSegment(tri1.p1, tri1.p2),
        };
        for (i = 0; i < 3; i++) {
            if (intersect(tri0, EdgeLS[i])) {
                return true;
            }
        }
        return false;
    }
    MtPlane triPlane0(triNormal0, tri0.p0);
    MtVector3 distVec(distance(triPlane0, tri1.p0), distance(triPlane0, tri1.p1), distance(triPlane0, tri1.p2));
    if ((distVec.x > 0.0f && distVec.y > 0.0f && distVec.z > 0.0f) || (distVec.x < 0.0f && distVec.y < 0.0f && distVec.z < 0.0f)) {
        return false;
    }
    f32 t;
    MtLineSegment EdgeLS[3];
    MtLineSegment CrossLS;
    MtVector3* pLsPt = &CrossLS.p0;
    MtLineSegment EdgeLS1_01(tri1.p0, tri1.p1);
    MtLineSegment EdgeLS1_02(tri1.p0, tri1.p2);
    MtLineSegment EdgeLS1_12(tri1.p1, tri1.p2);
    MtLineSegment EdgeLS0_01(tri0.p0, tri0.p1);
    MtLineSegment EdgeLS0_02(tri0.p0, tri0.p2);
    MtLineSegment EdgeLS0_12(tri0.p1, tri0.p2);
    if (find(EdgeLS1_01, triPlane0, &t, nullptr, nullptr)) {
        *pLsPt = EdgeLS1_01.getPos(t);
        pLsPt = &CrossLS.p1;
    }
    if (find(EdgeLS1_02, triPlane0, &t, nullptr, nullptr)) {
        *pLsPt = EdgeLS1_02.getPos(t);
        pLsPt = &CrossLS.p1;
    }
    if (find(EdgeLS1_12, triPlane0, &t, nullptr, nullptr)) {
        *pLsPt = EdgeLS1_12.getPos(t);
    }
    bool FlgDegeneracy = CrossLS.isDegeneracy(1.1920929e-07f);
    if (intersectFast(tri0.p0, tri0.p1, tri0.p2, triNormal0, CrossLS.p0, 0.01f) || intersectFast(tri0.p0, tri0.p1, tri0.p2, triNormal0, CrossLS.p1, 0.01f)) {
        return true;
    }
    if (FlgDegeneracy) {
        if (sqrDistance(EdgeLS0_01, CrossLS.p0, nullptr) < 0.001f || sqrDistance(EdgeLS0_02, CrossLS.p0, nullptr) < 0.001f || sqrDistance(EdgeLS0_12, CrossLS.p0, nullptr) < 0.001f) {
            return true;
        }
    } else {
        if (sqrDistance(EdgeLS0_01, CrossLS, nullptr, nullptr, 0.001f) < 0.001f || sqrDistance(EdgeLS0_02, CrossLS, nullptr, nullptr, 0.001f) < 0.001f || sqrDistance(EdgeLS0_12, CrossLS, nullptr, nullptr, 0.001f) < 0.001f) {
            return true;
        }
    }
    return false;
}

bool MtCollision::intersect(const MtCylinder& cylinder, const MtVector3& vertex) {
    if (sqrDistance(MtLine(cylinder.p0, cylinder.p1), vertex, nullptr) > cylinder.r * cylinder.r) {
        return false;
    }
    MtVector3 cylinder_direction = cylinder.p1 - cylinder.p0;
    MtVector3 vertex_to_start = cylinder.p0 - vertex;
    MtVector3 vertex_to_end = cylinder.p1 - vertex;
    if (cylinder_direction.innerProduct(vertex_to_start) > 0.0f) {
        return false;
    }
    if (cylinder_direction.innerProduct(vertex_to_end) < 0.0f) {
        return false;
    }
    return true;
}

bool MtCollision::intersect(const MtCylinder& cylinder, const MtLine& line) {
    const MtVector3 CylinderAxisDir = cylinder.p1 - cylinder.p0;
    const MtVector3 CylinderAxisDirM = cylinder.p0 - cylinder.p1;
    const f32 CylinderAxisLen = CylinderAxisDir.length();
    const MtLine CylinderLine(cylinder.p0, cylinder.p1);
    f32 CylinderLineToi;
    const f32 distSq = sqrDistance(CylinderLine, line, &CylinderLineToi, nullptr, 0.001f);
    if (distSq > cylinder.r * cylinder.r) {
        return false;
    }
    if (CylinderLineToi < 0.0f) {
        MtPlane p(CylinderAxisDirM.normalize(), cylinder.p0);
        return find(line, p, cylinder.p0, cylinder.r);
    }
    if (CylinderLineToi >= CylinderAxisLen - 0.001f) {
        MtPlane p(CylinderAxisDir.normalize(), cylinder.p1);
        return find(line, p, cylinder.p1, cylinder.r);
    }
    return true;
}

bool MtCollision::intersect(const MtCylinder& cylinder, const MtRay& ray) {
    const MtVector3 CylinderAxisDir = cylinder.p1 - cylinder.p0;
    const MtVector3 CylinderAxisDirM = cylinder.p0 - cylinder.p1;
    const f32 CylinderAxisLen = CylinderAxisDir.length();
    const MtLine CylinderLine(cylinder.p0, cylinder.p1);
    f32 CylinderLineToi;
    const f32 distSq = sqrDistance(ray, CylinderLine, nullptr, &CylinderLineToi, 0.001f);
    if (distSq > cylinder.r * cylinder.r) {
        return false;
    }
    if (CylinderLineToi < 0.0f) {
        MtPlane p(CylinderAxisDirM.normalize(), cylinder.p0);
        return find(ray, p, cylinder.p0, cylinder.r);
    }
    if (CylinderLineToi >= CylinderAxisLen - 0.001f) {
        MtPlane p(CylinderAxisDir.normalize(), cylinder.p1);
        return find(ray, p, cylinder.p1, cylinder.r);
    }
    return true;
}

bool MtCollision::intersect(const MtCylinder& cylinder, const MtLineSegment& ls) {
    const MtLineSegment& CylinderAxis = cylinder.getAxisFast();
    const MtVector3 CylinderAxisVec = CylinderAxis.p1 - CylinderAxis.p0;
    const f32 CylinderAxisLen = CylinderAxisVec.length();
    f32 CylinderAxisToi = 0.0f;
    f32 LSToi = 0.0f;
    const f32 distSq = sqrDistance(CylinderAxis, ls, &CylinderAxisToi, &LSToi, 0.001f);
    if (distSq > cylinder.r * cylinder.r) {
        return false;
    }
    const MtVector3 LSVec = ls.p1 - ls.p0;
    const f32 LSLen = LSVec.length();
    enum LS_TYPE {
        eNONE = 0,
        eCYLINDER_AXIS = 1,
        eCYLINDER_P0 = 2,
        eCYLINDER_P1 = 4,
        eLS_LINE = 8,
        eLS_P0 = 16,
        eLS_P1 = 32,
        eMIX_STATUS_TYPE0 = eCYLINDER_P0 | eLS_P0,
        eMIX_STATUS_TYPE1 = eCYLINDER_P1 | eLS_P0,
        eMIX_STATUS_TYPE2 = eCYLINDER_AXIS | eLS_P0,
        eMIX_STATUS_TYPE3 = eCYLINDER_P0 | eLS_P1,
        eMIX_STATUS_TYPE4 = eCYLINDER_P1 | eLS_P1,
        eMIX_STATUS_TYPE5 = eCYLINDER_AXIS | eLS_P1,
        eMIX_STATUS_TYPE6 = eCYLINDER_P0 | eLS_LINE,
        eMIX_STATUS_TYPE7 = eCYLINDER_P1 | eLS_LINE,
        eMIX_STATUS_TYPE8 = eCYLINDER_AXIS | eLS_LINE,
    };
    u32 CylinderNearestPosStatus = eNONE;
    if (CylinderAxisToi <= 0.0f) {
        CylinderNearestPosStatus = eCYLINDER_P0;
    } else if (CylinderAxisToi >= CylinderAxisLen - 0.001f) {
        CylinderNearestPosStatus = eCYLINDER_P1;
    } else {
        CylinderNearestPosStatus = eCYLINDER_AXIS;
    }
    u32 LSNearestPosStatus = eNONE;
    if (LSToi <= 0.0f) {
        LSNearestPosStatus = eLS_P0;
    } else if (LSToi >= LSLen - 0.001f) {
        LSNearestPosStatus = eLS_P1;
    } else {
        LSNearestPosStatus = eLS_LINE;
    }
    const u32 MixStatus = CylinderNearestPosStatus | LSNearestPosStatus;
    switch (MixStatus) {
    case eMIX_STATUS_TYPE0: {
        MtPlane p(-CylinderAxisVec.normalize(), CylinderAxis.p0);
        return find(ls, p, CylinderAxis.p0, cylinder.r);
    }
    case eMIX_STATUS_TYPE1: {
        MtPlane p(CylinderAxisVec.normalize(), CylinderAxis.p1);
        return find(ls, p, CylinderAxis.p1, cylinder.r);
    }
    case eMIX_STATUS_TYPE2:
        return true;
    case eMIX_STATUS_TYPE3: {
        MtPlane p(-CylinderAxisVec.normalize(), CylinderAxis.p0);
        return find(ls, p, CylinderAxis.p0, cylinder.r);
    }
    case eMIX_STATUS_TYPE4: {
        MtPlane p(CylinderAxisVec.normalize(), CylinderAxis.p1);
        return find(ls, p, CylinderAxis.p1, cylinder.r);
    }
    case eMIX_STATUS_TYPE5:
        return true;
    case eMIX_STATUS_TYPE6: {
        MtPlane p(-CylinderAxisVec.normalize(), CylinderAxis.p0);
        return find(ls, p, CylinderAxis.p0, cylinder.r);
    }
    case eMIX_STATUS_TYPE7: {
        MtPlane p(CylinderAxisVec.normalize(), CylinderAxis.p1);
        return find(ls, p, CylinderAxis.p1, cylinder.r);
    }
    case eMIX_STATUS_TYPE8:
        return true;
    }
    return false;
}

bool intersectCylinderSphereCoreEndPt(const MtVector3& CylinderEndPoint, const f32 r, const MtVector3& CylinderAxisDir, const MtSphere& s) {
    const MtVector3& spos = s.getPosFast();
    const MtVector3 toSphere = spos - CylinderEndPoint;
    const MtVector3 normal = CylinderAxisDir.normalize();
    const MtVector3 toSphereIP = toSphere - normal * toSphere.innerProduct(normal);
    const MtLineSegment lsCheck(CylinderEndPoint, CylinderEndPoint + toSphereIP.normalize() * r);
    return s.r * s.r >= MtCollision::sqrDistance(lsCheck, spos, nullptr);
}

bool MtCollision::intersect(const MtCylinder& cylinder, const MtSphere& sphere) {
    const MtLineSegment& CylinderAxis = cylinder.getAxisFast();
    const MtVector3 CylinderAxisDir = CylinderAxis.getDirNoNormalize();
    const f32 CylinderAxisLen = CylinderAxisDir.length();
    const MtVector3& spos = sphere.getPosFast();
    f32 LineNearPt = 0.0f;
    const f32 distSq = sqrDistance(CylinderAxis, spos, &LineNearPt);
    const f32 diff = LineNearPt - CylinderAxisLen;
    const f32 diffA = __builtin_fabsf(diff);
    const f32 TotalR = cylinder.r + sphere.r;
    if (distSq > TotalR * TotalR) {
        return false;
    }
    if (diffA <= 0.001f) {
        return ::intersectCylinderSphereCoreEndPt(CylinderAxis.p1, cylinder.r, CylinderAxisDir, sphere);
    }
    if (LineNearPt <= 0.0f) {
        return ::intersectCylinderSphereCoreEndPt(CylinderAxis.p0, cylinder.r, CylinderAxisDir, sphere);
    }
    return true;
}

bool MtCollision::intersect(const MtCylinder& cylinder, const MtCapsule& capsule) {
    const MtLineSegment& CylinderAxis = cylinder.getAxisFast();
    const MtLineSegment& CapsuleAxis = capsule.getAxisFast();
    f32 CapsuleAxisT = 0.0f;
    sqrDistance(CylinderAxis, CapsuleAxis, nullptr, &CapsuleAxisT, 0.001f);
    MtSphere s(CapsuleAxis.getPos(CapsuleAxisT), capsule.r);
    return intersect(cylinder, s);
}

bool MtCollision::intersect(const MtCylinder& cylinder, const MtAABB& aabb) {
    const MtLineSegment& Axis = cylinder.getAxisFast();
    const MtVector3 AxisV = Axis.getDirNoNormalize();
    const f32& AxisL = AxisV.length();
    const MtVector3 AxisN = AxisV * (1.0f / AxisL);
    f32 t;
    MtContact contact;
    if (closest(aabb, Axis, &contact, &t)) {
        return true;
    }
    if (contact.distance > cylinder.r) {
        return false;
    }
    const MtVector3 nposAxis = Axis.getPos(t);
    const MtVector3 dir = contact.pos - nposAxis;
    if (t <= 0.0f) {
        const MtVector3 n = -AxisN;
        const MtVector3 dirP = dir - n * dir.innerProduct(n);
        const f32 dirPLenSq = dirP.lengthSq();
        if (dirPLenSq < 1.1920929e-07f) {
            return intersect(aabb, Axis.p0);
        }
        const MtLineSegment ls(Axis.p0, Axis.p0 + dirP.normalize() * cylinder.r);
        return intersect(aabb, ls);
    }
    if (t >= AxisL - 0.001f) {
        const MtVector3& n = AxisN;
        const MtVector3 dirP = dir - n * dir.innerProduct(n);
        const f32 dirPLenSq = dirP.lengthSq();
        if (dirPLenSq < 1.1920929e-07f) {
            return intersect(aabb, Axis.p0);
        }
        const MtLineSegment ls(Axis.p1, Axis.p1 + dirP.normalize() * cylinder.r);
        return intersect(aabb, ls);
    }
    return true;
}

bool MtCollision::intersect(const MtCylinder& cylinder, const MtOBB& obb) {
    const MtMatrix matT = obb.coord.inverse();
    const MtVector4 v0 = cylinder.p0.transform(matT);
    const MtVector4 v1 = cylinder.p1.transform(matT);
    MtCylinder cylinderL;
    cylinderL.p0 = MtVector3(v0.x, v0.y, v0.z);
    cylinderL.p1 = MtVector3(v1.x, v1.y, v1.z);
    cylinderL.r = cylinder.r;
    const MtAABB aabbL(MtVector3(-obb.extent.x, -obb.extent.y, -obb.extent.z), obb.extent);
    return intersect(cylinderL, aabbL);
}

bool MtCollision::intersect(const MtCylinder& cylinder0, const MtCylinder& cylinder1) {
    MtCollisionGjk gjk(MtCollisionGjk::DEFAULT_EPSILON, 64u, 0.001f, 0.001f);
    return gjk.closest(cylinder0, cylinder1, nullptr, nullptr);
}

bool MtCollision::intersect(const MtCylinder& cylinder, const MtPlane& plane) {
    const MtLineSegment& Axis = cylinder.getAxisFast();
    const MtVector3 AxisV = Axis.p1 - Axis.p0;
    const f32& AxisL = AxisV.length();
    const MtVector3 AxisN = AxisV * (1.0f / AxisL);
    f32 t;
    MtContact contact;
    if (closest(Axis, plane, &t, &contact, false)) {
        return true;
    }
    if (t <= 0.0f) {
        const MtVector3 dir = -contact.normal * cylinder.r;
        const MtVector3 tmp = dir - AxisN * AxisN.innerProduct(dir);
        const MtRay ray(Axis.p0, tmp.normalize());
        if (!find(ray, plane, &t, nullptr, nullptr)) {
            return false;
        }
        return cylinder.r > t;
    }
    if (t >= AxisL - 0.001f) {
        const MtVector3 dir = -contact.normal * cylinder.r;
        const MtVector3 tmp = dir - AxisN * AxisN.innerProduct(dir);
        const MtRay ray(Axis.p0, tmp.normalize());
        if (!find(ray, plane, &t, nullptr, nullptr)) {
            return false;
        }
        return cylinder.r > t;
    }
    return cylinder.r > contact.distance;
}

__attribute__((weak)) bool MtCollision::intersect(const MtCylinder& cylinder, const MtTriangle& triangle) {
    DDON_STUB("MtCollision::intersect")
    return {};
}

inline bool MtCollision::closest(const MtPlaneXZ& planeXZ, const MtVector3& pos, MtContact* pPlaneContact) {
    const f32 dist = pos.y + planeXZ.dist;
    const f32 distA = __builtin_fabsf(dist);
    const bool hit = distA < 0.001f;
    if (pPlaneContact != nullptr) {
        if (dist > 0.0f) {
            pPlaneContact->initialize(MtVector3(pos.x, pos.y - dist, pos.z), MtVector3::AxisY, dist, 0.0f, hit);
        } else {
            pPlaneContact->initialize(MtVector3(pos.x, pos.y - dist, pos.z), MtVector3::AxisY * -1.0f, distA, 0.0f, hit);
        }
    }
    return hit;
}

inline f32 MtCollision::sqrDistance(const MtLineSegment& ls, const MtVector3& pos, f32& LS_t) {
    // unproven
    const MtVector3 t1 = ls.p1 - ls.p0;
    const MtVector3 t2 = pos - ls.p0;
    const MtVector3 t3 = t1.normalizeFast();
    const f32 t4 = t1.innerProduct(t3);
    const f32 t5 = t2.innerProduct(t3);
    LS_t = t4 < t5 ? t4 : t5;
    LS_t = LS_t > 0.0f ? LS_t : 0.0f;
    return (t2 - t3 * LS_t).lengthSq();
}

