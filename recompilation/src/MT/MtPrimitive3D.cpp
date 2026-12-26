// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include "MtPrimitive3D.h"
#include "MtCollision.h"
#include "MtCollisionMath.h"
#include "MtCollisionPrimitive3D.h"
#include "MtColor.h"
#include "MtMath.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

bool MtAABB::getSurfaceVertex(MtVector3& p0, MtVector3& p1, MtVector3& p2, MtVector3& p3, u32 VoronoiID) const {
    if (static_cast<int>(VoronoiID) <= 31) {
        if (static_cast<int>(VoronoiID) <= 15) {
            switch (VoronoiID - 1u) {
                case 0:
                {
                    p0.x = minpos.x;
                    p0.y = minpos.y;
                    p0.z = minpos.z;
                    p0.pad_ = 0.0f;
                    const f32 t0 = minpos.y;
                    const f32 t1 = maxpos.z;
                    p1.x = minpos.x;
                    p1.y = t0;
                    p1.z = t1;
                    p1.pad_ = 0.0f;
                    const f32 t2 = maxpos.y;
                    const f32 t3 = maxpos.z;
                    p2.x = minpos.x;
                    p2.y = t2;
                    p2.z = t3;
                    p2.pad_ = 0.0f;
                    const f32 t14 = maxpos.y;
                    const f32 t15 = minpos.z;
                    p3.x = minpos.x;
                    p3.y = t14;
                    p3.z = t15;
                    p3.pad_ = 0.0f;
                    return true;
                }
                case 1:
                {
                    const f32 t16 = minpos.y;
                    const f32 t17 = minpos.z;
                    p0.x = maxpos.x;
                    p0.y = t16;
                    p0.z = t17;
                    p0.pad_ = 0.0f;
                    const f32 t18 = minpos.y;
                    const f32 t19 = maxpos.z;
                    p1.x = maxpos.x;
                    p1.y = t18;
                    p1.z = t19;
                    p1.pad_ = 0.0f;
                    p2.x = maxpos.x;
                    p2.y = maxpos.y;
                    p2.z = maxpos.z;
                    p2.pad_ = 0.0f;
                    const f32 t30 = minpos.z;
                    const f32 t31 = maxpos.y;
                    p3.x = maxpos.x;
                    p3.y = t31;
                    p3.z = t30;
                    p3.pad_ = 0.0f;
                    return true;
                }
                case 3:
                {
                    p0.x = minpos.x;
                    p0.y = minpos.y;
                    p0.z = minpos.z;
                    p0.pad_ = 0.0f;
                    const f32 t20 = minpos.y;
                    const f32 t21 = maxpos.z;
                    p1.x = minpos.x;
                    p1.y = t20;
                    p1.z = t21;
                    p1.pad_ = 0.0f;
                    const f32 t22 = minpos.y;
                    const f32 t23 = maxpos.z;
                    p2.x = maxpos.x;
                    p2.y = t22;
                    p2.z = t23;
                    p2.pad_ = 0.0f;
                    const f32 t24 = minpos.y;
                    const f32 t25 = minpos.z;
                    p3.x = maxpos.x;
                    p3.y = t24;
                    p3.z = t25;
                    p3.pad_ = 0.0f;
                    return true;
                }
                case 7:
                {
                    const f32 t26 = maxpos.y;
                    const f32 t27 = minpos.z;
                    p0.x = minpos.x;
                    p0.y = t26;
                    p0.z = t27;
                    p0.pad_ = 0.0f;
                    const f32 t28 = maxpos.y;
                    const f32 t29 = maxpos.z;
                    p1.x = minpos.x;
                    p1.y = t28;
                    p1.z = t29;
                    p1.pad_ = 0.0f;
                    p2.x = maxpos.x;
                    p2.y = maxpos.y;
                    p2.z = maxpos.z;
                    p2.pad_ = 0.0f;
                    const f32 t30 = minpos.z;
                    const f32 t31 = maxpos.y;
                    p3.x = maxpos.x;
                    p3.y = t31;
                    p3.z = t30;
                    p3.pad_ = 0.0f;
                    return true;
                }
                default:
                {
                    return false;
                }
            }
        } else {
            if (VoronoiID == 16) {
                p0.x = minpos.x;
                p0.y = minpos.y;
                p0.z = minpos.z;
                p0.pad_ = 0.0f;
                const f32 t10 = minpos.y;
                const f32 t11 = minpos.z;
                p1.x = maxpos.x;
                p1.y = t10;
                p1.z = t11;
                p1.pad_ = 0.0f;
                const f32 t12 = minpos.z;
                const f32 t13 = maxpos.y;
                p2.x = maxpos.x;
                p2.y = t13;
                p2.z = t12;
                p2.pad_ = 0.0f;
                const f32 t14 = maxpos.y;
                const f32 t15 = minpos.z;
                p3.x = minpos.x;
                p3.y = t14;
                p3.z = t15;
                p3.pad_ = 0.0f;
                return true;
            } else {
                return false;
            }
        }
    } else {
        if (VoronoiID == 32) {
            const f32 t4 = maxpos.y;
            const f32 t5 = maxpos.z;
            p0.x = minpos.x;
            p0.y = t4;
            p0.z = t5;
            p0.pad_ = 0.0f;
            p1.x = maxpos.x;
            p1.y = maxpos.y;
            p1.z = maxpos.z;
            p1.pad_ = 0.0f;
            const f32 t6 = minpos.y;
            const f32 t7 = maxpos.z;
            p2.x = maxpos.x;
            p2.y = t6;
            p2.z = t7;
            p2.pad_ = 0.0f;
            const f32 t8 = minpos.y;
            const f32 t9 = maxpos.z;
            p3.x = minpos.x;
            p3.y = t8;
            p3.z = t9;
            p3.pad_ = 0.0f;
            return true;
        } else {
            return false;
        }
    }
}

bool MtAABB::getEdge(MtVector3& p0, MtVector3& p1, u32 VoronoiID) const {
    if (static_cast<int>(VoronoiID) <= 16) {
        switch (VoronoiID - 5u) {
            case 0:
            {
                const f32 t0 = minpos.y;
                const f32 t1 = minpos.z;
                p0.x = minpos.x;
                p0.y = t0;
                p0.z = t1;
                p0.pad_ = 0.0f;
                const f32 t2 = minpos.y;
                const f32 t34 = maxpos.z;
                p1.x = minpos.x;
                p1.y = t2;
                p1.z = t34;
                p1.pad_ = 0.0f;
                return true;
            }
            case 1:
            {
                const f32 t9 = minpos.y;
                const f32 t10 = minpos.z;
                p0.x = maxpos.x;
                p0.y = t9;
                p0.z = t10;
                p0.pad_ = 0.0f;
                const f32 t29 = minpos.y;
                const f32 t30 = maxpos.z;
                p1.x = maxpos.x;
                p1.y = t29;
                p1.z = t30;
                p1.pad_ = 0.0f;
                return true;
            }
            case 4:
            {
                const f32 t11 = maxpos.y;
                const f32 t12 = minpos.z;
                p0.x = minpos.x;
                p0.y = t11;
                p0.z = t12;
                p0.pad_ = 0.0f;
                const f32 t33 = maxpos.y;
                const f32 t34 = maxpos.z;
                p1.x = minpos.x;
                p1.y = t33;
                p1.z = t34;
                p1.pad_ = 0.0f;
                return true;
            }
            case 5:
            {
                const f32 t13 = minpos.z;
                const f32 t14 = maxpos.y;
                p0.x = maxpos.x;
                p0.y = t14;
                p0.z = t13;
                p0.pad_ = 0.0f;
                const f32 t33 = maxpos.y;
                const f32 t34 = maxpos.z;
                p1.x = maxpos.x;
                p1.y = t33;
                p1.z = t34;
                p1.pad_ = 0.0f;
                return true;
            }
            default:
            {
                return false;
            }
        }
    } else {
        if (static_cast<int>(VoronoiID) <= 32) {
            switch (VoronoiID - 17u) {
                case 0:
                {
                    const f32 t3 = minpos.y;
                    const f32 t4 = minpos.z;
                    p0.x = minpos.x;
                    p0.y = t3;
                    p0.z = t4;
                    p0.pad_ = 0.0f;
                    const f32 t5 = maxpos.y;
                    const f32 t6 = minpos.z;
                    p1.x = minpos.x;
                    p1.y = t5;
                    p1.z = t6;
                    p1.pad_ = 0.0f;
                    return true;
                }
                case 1:
                {
                    const f32 t15 = minpos.y;
                    const f32 t16 = minpos.z;
                    p0.x = maxpos.x;
                    p0.y = t15;
                    p0.z = t16;
                    p0.pad_ = 0.0f;
                    const f32 t23 = minpos.z;
                    const f32 t24 = maxpos.y;
                    p1.x = maxpos.x;
                    p1.y = t24;
                    p1.z = t23;
                    p1.pad_ = 0.0f;
                    return true;
                }
                case 3:
                {
                    const f32 t17 = minpos.y;
                    const f32 t18 = minpos.z;
                    p0.x = minpos.x;
                    p0.y = t17;
                    p0.z = t18;
                    p0.pad_ = 0.0f;
                    const f32 t19 = minpos.y;
                    const f32 t20 = minpos.z;
                    p1.x = maxpos.x;
                    p1.y = t19;
                    p1.z = t20;
                    p1.pad_ = 0.0f;
                    return true;
                }
                case 7:
                {
                    const f32 t21 = maxpos.y;
                    const f32 t22 = minpos.z;
                    p0.x = minpos.x;
                    p0.y = t21;
                    p0.z = t22;
                    p0.pad_ = 0.0f;
                    const f32 t23 = minpos.z;
                    const f32 t24 = maxpos.y;
                    p1.x = maxpos.x;
                    p1.y = t24;
                    p1.z = t23;
                    p1.pad_ = 0.0f;
                    return true;
                }
                default:
                {
                    return false;
                }
            }
        } else {
            switch (VoronoiID - 33u) {
                case 0:
                {
                    const f32 t7 = minpos.y;
                    const f32 t8 = maxpos.z;
                    p0.x = minpos.x;
                    p0.y = t7;
                    p0.z = t8;
                    p0.pad_ = 0.0f;
                    const f32 t33 = maxpos.y;
                    const f32 t34 = maxpos.z;
                    p1.x = minpos.x;
                    p1.y = t33;
                    p1.z = t34;
                    p1.pad_ = 0.0f;
                    return true;
                }
                case 1:
                {
                    const f32 t25 = minpos.y;
                    const f32 t26 = maxpos.z;
                    p0.x = maxpos.x;
                    p0.y = t25;
                    p0.z = t26;
                    p0.pad_ = 0.0f;
                    const f32 t33 = maxpos.y;
                    const f32 t34 = maxpos.z;
                    p1.x = maxpos.x;
                    p1.y = t33;
                    p1.z = t34;
                    p1.pad_ = 0.0f;
                    return true;
                }
                case 3:
                {
                    const f32 t27 = minpos.y;
                    const f32 t28 = maxpos.z;
                    p0.x = minpos.x;
                    p0.y = t27;
                    p0.z = t28;
                    p0.pad_ = 0.0f;
                    const f32 t29 = minpos.y;
                    const f32 t30 = maxpos.z;
                    p1.x = maxpos.x;
                    p1.y = t29;
                    p1.z = t30;
                    p1.pad_ = 0.0f;
                    return true;
                }
                case 7:
                {
                    const f32 t31 = maxpos.y;
                    const f32 t32 = maxpos.z;
                    p0.x = minpos.x;
                    p0.y = t31;
                    p0.z = t32;
                    p0.pad_ = 0.0f;
                    const f32 t33 = maxpos.y;
                    const f32 t34 = maxpos.z;
                    p1.x = maxpos.x;
                    p1.y = t33;
                    p1.z = t34;
                    p1.pad_ = 0.0f;
                    return true;
                }
                default:
                {
                    return false;
                }
            }
        }
    }
}

extern const unsigned char MtAABB_Empty_bytes[32] __asm__("_ZN6MtAABB5EmptyE");
alignas(16) const unsigned char MtAABB_Empty_bytes[32] __asm__("_ZN6MtAABB5EmptyE") = {
    0xff, 0xff, 0x7f, 0x7f, 0xff, 0xff, 0x7f, 0x7f, 0xff, 0xff, 0x7f, 0x7f, 0x00, 0x00, 0x00, 0x00,
    0xff, 0xff, 0x7f, 0xff, 0xff, 0xff, 0x7f, 0xff, 0xff, 0xff, 0x7f, 0xff, 0x00, 0x00, 0x00, 0x00,
};

f32 MtCapsule::getCapSurfaceAxisPos(const MtVector3& SurfacePos) const {
    f32 ret;
    MtCollision::sqrDistance(reinterpret_cast<const MtLineSegment&>(*this), SurfacePos, &ret);
    return ret;
}

MtCapsule MtCapsule::transform(const MtMatrix& mat) const {
    MtCapsule capsule;
    capsule.p0 = MtCollisionUtil::calcVec3MtxTransformPos(p0, mat);
    capsule.p1 = MtCollisionUtil::calcVec3MtxTransformPos(p1, mat);
    capsule.r = r * MtCollisionUtil::getMatrixScaleMaxScalar(mat);
    return capsule;
}

void MtCylinder::getBoundingAABB(MtAABB& aabb) const {
    const f32 t0 = p0.x;
    const f32 t1 = p0.y;
    const f32 t2 = p0.z;
    const f32 t3 = p1.x;
    const f32 t4 = p1.y;
    const f32 t5 = p1.z;
    aabb.minpos.pad_ = 0.0f;
    aabb.maxpos.pad_ = 0.0f;
    const f32 t6 = r;
    aabb.minpos.x = (!(t3 > t0) ? t3 : t0) - t6;
    aabb.minpos.y = (!(t4 > t1) ? t4 : t1) - t6;
    aabb.minpos.z = (!(t5 > t2) ? t5 : t2) - t6;
    aabb.maxpos.x = t6 + (!(t0 > t3) ? t3 : t0);
    aabb.maxpos.y = t6 + (!(t1 > t4) ? t4 : t1);
    aabb.maxpos.z = t6 + (!(t2 > t5) ? t5 : t2);
}

MtFrustum::MtFrustum(f32 fov, f32 aspect_ratio, f32 nearz, f32 farz) {
    infinite = false;
    init(fov, aspect_ratio, nearz, farz);
}

MtFrustum::MtFrustum(f32 fov, f32 aspect_ratio, f32 nearz) {
    infinite = true;
    init(fov, aspect_ratio, nearz, nearz);
}

MtFrustum::MtFrustum(MtPlane* plane) {
    infinite = false;
    for (u32 i = 0; i < 6; ++i) {
        planes[i] = plane[i];
    }
}

void MtFrustum::transform(const MtMatrix& mat) {
    const u32 plane_num = infinite ? 5 : 6;
    const MtMatrix inv_mat = mat.inverse().transpose();
    for (u32 i = 0; i < plane_num; ++i) {
        const MtVector4 plane = MtVector4(planes[i]).transform(inv_mat);
        planes[i] = MtPlane(plane * MtVector3(plane).length());
    }
}

MtFrustum::HIT_TYPE MtFrustum::isIntersect(const MtSphere& sphere) const {
    // workaround
    typedef f32 v4 __attribute__((ext_vector_type(4), aligned(4)));
    for (u32 t0 = 0; t0 < 6; t0++) {
        const v4 t1 = *reinterpret_cast<const v4*>(&planes[t0]);
        const f32 t2 = t1.w + (sphere.pos.z * t1.z + (sphere.pos.x * t1.x + sphere.pos.y * t1.y));
        if (-sphere.r >= t2) {
            return HIT_OUTSIDE;
        }
    }
    return HIT_INSIDE;
}

MtFrustum::HIT_TYPE MtFrustum::isIntersect(const MtOBB& obb) const {
    MtFrustum inv_frustum;
    const u32 plane_num = infinite ? 5 : 6;
    const MtMatrix inv_mat = obb.coord.transpose();
    for (u32 i = 0; i < plane_num; ++i) {
        const MtVector4 plane = MtVector4(planes[i]).transform(inv_mat);
        inv_frustum.planes[i] = MtPlane(plane * MtVector3(plane).length());
    }
    inv_frustum.infinite = infinite;
    const MtAABB aabb(-obb.extent, obb.extent);
    const u32 inv_plane_num = inv_frustum.infinite ? 5 : 6;
    const MtVector3 center = (aabb.maxpos + aabb.minpos) * 0.5f;
    const MtVector3 extent = aabb.maxpos - center;
    for (u32 i = 0; i < inv_plane_num; ++i) {
        const MtVector4 plane = inv_frustum.planes[i];
        const MtVector4 abs_plane = plane.abs();
        const f32 radius = extent.x * abs_plane.x + extent.y * abs_plane.y + extent.z * abs_plane.z;
        const f32 distance = center.x * plane.x + center.y * plane.y + center.z * plane.z + plane.w;
        if (!(distance + radius >= 0.0f)) {
            return HIT_OUTSIDE;
        }
    }
    return HIT_INSIDE;
}

void MtFrustum::init(f32 fov, f32 aspect_ratio, f32 nearz, f32 farz) {
    const f32 h = tanf(fov * 0.5f);
    const f32 w = h * aspect_ratio;
    const MtVector3 n[4] = {
        MtVector3(0.0f, 1.0f, -h),
        MtVector3(0.0f, -1.0f, -h),
        MtVector3(1.0f, 0.0f, -w),
        MtVector3(-1.0f, 0.0f, -w),
    };
    for (u32 i = 0; i < 4; ++i) {
        planes[i] = MtPlane(n[i].normalize(), MtVector3::Zero);
    }
    planes[4] = MtPlane(MtVector4(0.0f, 0.0f, -1.0f, -nearz));
    planes[5] = MtPlane(MtVector4(0.0f, 0.0f, 1.0f, farz));
}

void MtOBB::getBoundingAABB(MtAABB& aabb) const {
    MtVector3 v[8];
    const MtVector3 minExtent(-extent.x, -extent.y, -extent.z);
    const MtVector3 maxExtent = extent;
    
    v[0] = MtVector3(minExtent.x, minExtent.y, minExtent.z);
    v[1] = MtVector3(minExtent.x, minExtent.y, maxExtent.z);
    v[2] = MtVector3(maxExtent.x, minExtent.y, maxExtent.z);
    v[3] = MtVector3(maxExtent.x, minExtent.y, minExtent.z);
    v[4] = MtVector3(minExtent.x, maxExtent.y, minExtent.z);
    v[5] = MtVector3(minExtent.x, maxExtent.y, maxExtent.z);
    v[6] = MtVector3(maxExtent.x, maxExtent.y, maxExtent.z);
    v[7] = MtVector3(maxExtent.x, maxExtent.y, minExtent.z);
    
    for (u32 t1 = 0; t1 < 8; ++t1) {
        v[t1] = MtVector3(
            v[t1].x * coord.m[0].x + v[t1].y * coord.m[1].x + v[t1].z * coord.m[2].x + coord.m[3].x,
            v[t1].x * coord.m[0].y + v[t1].y * coord.m[1].y + v[t1].z * coord.m[2].y + coord.m[3].y,
            v[t1].x * coord.m[0].z + v[t1].y * coord.m[1].z + v[t1].z * coord.m[2].z + coord.m[3].z
        );
    }
    
    aabb.minpos = v[0];
    aabb.maxpos = v[0];
    aabb.inflate(v[1]);
    aabb.inflate(v[2]);
    aabb.inflate(v[3]);
    aabb.inflate(v[4]);
    aabb.inflate(v[5]);
    aabb.inflate(v[6]);
    aabb.inflate(v[7]);
}

void MtOBB::getVertex(MtVector3* out) const {
    const MtVector3& oneM = MtVector3::NegativeOne;
    const MtVector3& ep = extent;
    const MtVector3 em = ep * oneM;
    out[0] = MtVector3(em.x, em.y, em.z);
    out[1] = MtVector3(ep.x, em.y, em.z);
    out[2] = MtVector3(ep.x, ep.y, em.z);
    out[3] = MtVector3(em.x, ep.y, em.z);
    out[4] = MtVector3(em.x, em.y, ep.z);
    out[5] = MtVector3(ep.x, em.y, ep.z);
    out[6] = MtVector3(ep.x, ep.y, ep.z);
    out[7] = MtVector3(em.x, ep.y, ep.z);
    out[0] = out[0].transform(coord);
    out[1] = out[1].transform(coord);
    out[2] = out[2].transform(coord);
    out[3] = out[3].transform(coord);
    out[4] = out[4].transform(coord);
    out[5] = out[5].transform(coord);
    out[6] = out[6].transform(coord);
    out[7] = out[7].transform(coord);
}

MtVector3 MtOBB::getSupport(const MtVector3& v) const {
    MtVector3 vec = v;
    if (vec.lengthSq() == 0.0f) {
        vec = MtVector3(1.0f, 1.0f, 1.0f);
    }
    vec = vec.transformNormal(coord.inverse());
    MtVector3 p = extent;
    if (vec.x <= 0.0f) {
        p.x = -p.x;
    }
    if (vec.y <= 0.0f) {
        p.y = -p.y;
    }
    if (vec.z <= 0.0f) {
        p.z = -p.z;
    }
    p = p.transform(coord);
    return p;
}

MtOBB MtOBB::transform(const MtMatrix& matrix) const {
    MtOBB obb;
    const f32 len0 = matrix.m[0].length();
    const f32 len1 = matrix.m[1].length();
    const f32 len2 = matrix.m[2].length();
    MtMatrix UseMatrix;
    UseMatrix.m[0] = matrix.m[0] * (1.0f / len0);
    UseMatrix.m[1] = matrix.m[1] * (1.0f / len1);
    UseMatrix.m[2] = matrix.m[2] * (1.0f / len2);
    UseMatrix.m[3] = matrix.m[3];
    obb.coord = coord * UseMatrix;
    obb.extent = MtVector3(extent.x * len0, extent.y * len1, extent.z * len2);
    return obb;
}

MtVector2 MtRect3D_XZ::getCenter() const {
    const MtVector2 size = MtVector2(rt.x - lt.x, rb.y - lt.y);
    const MtVector2 sizeH = size * 0.5f;
    return MtVector2(lt.x + sizeH.x, lt.y + sizeH.y);
}

MtVector2 MtRect3D_XZ::getSize() const {
    MtVector2 result;
    const f32 t0 = rb.y;
    const f32 t1 = lt.y;
    result.x = rt.x - lt.x;
    result.y = t0 - t1;
    return result;
}

void MtTriangle::getBoundingSphere(MtSphere& sphere) const {
    const MtRay edge01(p0, (p1 - p0).normalize());
    const MtRay edge02(p0, (p2 - p0).normalize());
    const f32 t0 = edge01.dir.innerProduct(p2 - p0);
    const f32 t1 = edge02.dir.innerProduct(p1 - p0);
    const MtVector3 nposEdge01_2 = edge01.getPos(t0);
    const MtVector3 nposEdge02_1 = edge02.getPos(t1);
    const MtLine l0(p0 + (p1 - p0) * 0.5f, nposEdge01_2);
    const MtLine l1(p0 + (p2 - p0) * 0.5f, nposEdge02_1);
    f32 t;
    MtCollision::sqrDistance(l0, l1, &t, nullptr, 0.001f);
    const MtVector3 spos = l0.getPos(t);
    const f32 r = (p0 - l0.getPos(t0)).length();
    sphere.pos = spos;
    sphere.r = r;
}

bool MtTriangle::getNearestEdgeFromUVW(MtLineSegment& edge_out, MtVector3& NoEdgeVtxOut, u32 vid, f32 u, f32 v, f32 w) const {
    if (vid != 0) {
        return false;
    } else {
        if (u > v) {
            edge_out.p0.x = p0.x;
            edge_out.p0.y = p0.y;
            edge_out.p0.z = p0.z;
            edge_out.p0.pad_ = 0.0f;
            if (v > w) {
                edge_out.p1.x = p1.x;
                edge_out.p1.y = p1.y;
                edge_out.p1.z = p1.z;
                edge_out.p1.pad_ = 0.0f;
                NoEdgeVtxOut.x = p2.x;
                NoEdgeVtxOut.y = p2.y;
                NoEdgeVtxOut.z = p2.z;
            } else {
                edge_out.p1.x = p2.x;
                edge_out.p1.y = p2.y;
                edge_out.p1.z = p2.z;
                edge_out.p1.pad_ = 0.0f;
                NoEdgeVtxOut.x = p1.x;
                NoEdgeVtxOut.y = p1.y;
                NoEdgeVtxOut.z = p1.z;
            }
        } else {
            edge_out.p0.x = p1.x;
            edge_out.p0.y = p1.y;
            edge_out.p0.z = p1.z;
            edge_out.p0.pad_ = 0.0f;
            if (u > w) {
                edge_out.p1.x = p0.x;
                edge_out.p1.y = p0.y;
                edge_out.p1.z = p0.z;
                edge_out.p1.pad_ = 0.0f;
                NoEdgeVtxOut.x = p2.x;
                NoEdgeVtxOut.y = p2.y;
                NoEdgeVtxOut.z = p2.z;
            } else {
                edge_out.p1.x = p2.x;
                edge_out.p1.y = p2.y;
                edge_out.p1.z = p2.z;
                edge_out.p1.pad_ = 0.0f;
                NoEdgeVtxOut.x = p0.x;
                NoEdgeVtxOut.y = p0.y;
                NoEdgeVtxOut.z = p0.z;
            }
        }
        NoEdgeVtxOut.pad_ = 0.0f;
        return true;
    }
}

static auto ddon_emit_0x01badd90 __attribute__((used)) = &MtTriangle::isDegeneracy;

u32 MtTriangle::getDegeneracyType(bool FlgDegenerateFoundEnd) const {
    u32 ret = DEGENERACY_NONE;
    const MtVector3 vec01 = p1 - p0;
    const MtVector3 vec12 = p2 - p1;
    const MtVector3 vec20 = p0 - p2;
    const MtVector3 vec02 = p2 - p0;
    const f32 vec01Len = vec01.length();
    const f32 vec12Len = vec12.length();
    const f32 vec20Len = vec20.length();
    if (vec01Len >= MAX_EDGE_LENGTH || vec12Len >= MAX_EDGE_LENGTH || vec20Len >= MAX_EDGE_LENGTH) {
        ret |= DEGENERACY_EDGE_TOO_LONG;
        if (FlgDegenerateFoundEnd) {
            return ret;
        }
    }
    if (vec01Len < 1.1920929e-07f || vec12Len < 1.1920929e-07f || vec20Len < 1.1920929e-07f) {
        ret |= DEGENERACY_EDGE_TOO_SHORT;
        if (FlgDegenerateFoundEnd) {
            return ret;
        }
    }
    const MtVector3 vec01N = vec01 * (1.0f / vec01Len);
    const MtVector3 vec12N = vec12 * (1.0f / vec12Len);
    const f32 dot = vec01N.innerProduct(vec12N);
    const f32 dotA = fabsf(dot);
    if (dotA >= 1.0f - 1.1920929e-07f) {
        ret |= DEGENERACY_LINE;
        if (FlgDegenerateFoundEnd) {
            return ret;
        }
    }
    const MtVector3 cross = vec01.outerProduct(vec02);
    const f32 volumeTwice = cross.lengthSq();
    if (volumeTwice < 0.0001f) {
        ret |= DEGENERACY_POINT;
        if (FlgDegenerateFoundEnd) {
            return ret;
        }
    }
    const f32 d00 = vec01.innerProduct(vec01);
    const f32 d01 = vec01.innerProduct(vec02);
    const f32 d11 = vec02.innerProduct(vec02);
    const f32 denom = d00 * d11 - d01 * d01;
    if (denom == 0.0f) {
        ret |= DEGENERACY_OVERFLOW;
    }
    return ret;
}

MtVector3 MtTriangle::getInternalPos() const {
    const MtVector3 edge01 = p1 - p0;
    const MtVector3 edge02 = p2 - p0;
    const MtRay edgeRay01(p0, edge01.normalize());
    const MtRay edgeRay02(p0, edge02.normalize());
        const f32 t0 = edgeRay01.dir.innerProduct(p2 - p0);
    const f32 t1 = edgeRay02.dir.innerProduct(p1 - p0);
    const MtVector3 nposEdge01_2 = edgeRay01.getPos(t0);
    const MtVector3 nposEdge02_1 = edgeRay02.getPos(t1);
        const MtVector3 l0_From = edge01 * 0.5f + p0;
    const MtVector3 l1_From = edge02 * 0.5f + p0;
    const MtVector3 dir0 = nposEdge01_2 - l0_From;
    const MtVector3 dir1 = nposEdge02_1 - l0_From;
    const bool FlgEmpty0 = dir0.lengthSq() < 1.1920929e-07f;
    const bool FlgEmpty1 = dir1.lengthSq() < 1.1920929e-07f;
    if (FlgEmpty0 || FlgEmpty1) {
        return l0_From;
    }
    MtLine l0;
    l0.initialize2(l0_From, dir0.normalizeFast());
    MtLine l1;
    l1.initialize2(l1_From, dir1.normalizeFast());
    f32 t;
    MtCollision::sqrDistance(l0, l1, &t, nullptr, 0.001f);
    return l0.getPos(t);
}

