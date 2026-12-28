// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtCollision.h"
#include "MtCollisionDefine.h"
#include "MtMath.h"
#include "MtPrimitive3D.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

f32 MtCollision::sqrDistance(const MtLine& line, const MtVector3& pos, f32* pLine_t) {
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

f32 MtCollision::sqrDistance(const MtLine& line0, const MtLine& line1, f32* pLine0_t, f32* pLine1_t, f32 FlatCheckEpsilon) {
    const MtVector3 pq = line0.from - line1.from;
    const MtVector3 qp = line1.from - line0.from;
    const f32 ip = line1.dir.innerProduct(line0.dir);
    const f32 pqVq = pq.innerProduct(line1.dir);
    const f32 qpVp = qp.innerProduct(line0.dir);
    const f32 ip2 = 1.0f - ip * ip;
    f32 s = 0.0f;
    f32 t = 0.0f;
    f32 distSq = -1.0f;
    if (ip2 <= FlatCheckEpsilon) {
        t = pqVq;
        distSq = (pq - line1.dir * t).lengthSq();
    } else {
        const f32 d = 1.0f / ip2;
        s = (qpVp + pqVq * ip) * d;
        t = (pqVq + qpVp * ip) * d;
    }
    if (distSq < 0.0f) {
        const MtVector3 Ps = line0.from + line0.dir * s;
        const MtVector3 Qt = line1.from + line1.dir * t;
        distSq = (Ps - Qt).lengthSq();
    }
    if (pLine0_t != nullptr) {
        *pLine0_t = s;
    }
    if (pLine1_t != nullptr) {
        *pLine1_t = t;
    }
    return distSq;
}

f32 MtCollision::sqrDistance(const MtRay& ray, const MtVector3& pos, f32* pRay_t) {
    MtVector3 diff = pos - ray.from;
    f32 t = diff.innerProduct(ray.dir);
    if (t < 0.0f) {
        t = 0.0f;
    }
    diff = diff - ray.dir * t;
    if (pRay_t != nullptr) {
        *pRay_t = t;
    }
    return diff.lengthSq();
}

f32 MtCollision::sqrDistance(const MtRay& ray, const MtLine& line, f32* pRay_t, f32* pLine_t, f32 FlatCheckEpsilon) {
    MtVector3 pq = ray.from - line.from;
    MtVector3 qp = line.from - ray.from;
    f32 ip = line.dir.innerProduct(ray.dir);
    f32 pqVq = pq.innerProduct(line.dir);
    f32 qpVp = qp.innerProduct(ray.dir);
    f32 ip2 = 1.0f - ip * ip;
    f32 s = 0.0f;
    f32 t = 0.0f;
    f32 distSq = -1.0f;
    if (ip2 <= FlatCheckEpsilon) {
        t = pqVq;
        distSq = (pq - line.dir * t).lengthSq();
    } else {
        f32 d = 1.0f / ip2;
        s = (qpVp + pqVq * ip) * d;
        t = (pqVq + qpVp * ip) * d;
        if (s < 0.0f) {
            s = 0.0f;
            t = pqVq;
            distSq = (pq - line.dir * t).lengthSq();
        }
    }
    if (distSq < 0.0f) {
        MtVector3 Ps = ray.from + ray.dir * s;
        MtVector3 Qt = line.from + line.dir * t;
        distSq = (Ps - Qt).lengthSq();
    }
    if (pRay_t != nullptr) {
        *pRay_t = s;
    }
    if (pLine_t != nullptr) {
        *pLine_t = t;
    }
    return distSq;
}

f32 MtCollision::sqrDistance(const MtRay& ray0, const MtRay& ray1, f32* pRay0_t, f32* pRay1_t, f32 FlatCheckEpsilon) {
    MtVector3 pq = ray0.from - ray1.from;
    MtVector3 qp = ray1.from - ray0.from;
    f32 ip = ray1.dir.innerProduct(ray0.dir);
    f32 pqVq = pq.innerProduct(ray1.dir);
    f32 qpVp = qp.innerProduct(ray0.dir);
    f32 ip2 = 1.0f - ip * ip;
    f32 s;
    f32 t;
    f32 distSq = -1.0f;
    if (ip2 <= FlatCheckEpsilon) {
        f32 r0 = ray0.from.innerProduct(ray0.dir);
        f32 r1 = ray1.from.innerProduct(ray0.dir);
        if (r0 > r1) {
            s = 0.0f;
            t = pqVq < 0.0f ? 0.0f : pqVq;
            distSq = (pq - ray1.dir * t).lengthSq();
        } else {
            t = 0.0f;
            s = qpVp < 0.0f ? 0.0f : qpVp;
            distSq = (qp - ray0.dir * s).lengthSq();
        }
    } else {
        f32 d = 1.0f / ip2;
        s = (qpVp + pqVq * ip) * d;
        t = (pqVq + qpVp * ip) * d;
        if (s < 0.0f && t < 0.0f) {
            if (s < t) {
                s = 0.0f;
                t = pqVq < 0.0f ? 0.0f : pqVq;
                distSq = (pq - ray1.dir * t).lengthSq();
            } else {
                t = 0.0f;
                s = qpVp < 0.0f ? 0.0f : qpVp;
                distSq = (qp - ray0.dir * s).lengthSq();
            }
        } else if (s < 0.0f) {
            s = 0.0f;
            t = pqVq < 0.0f ? 0.0f : pqVq;
            distSq = (pq - ray1.dir * t).lengthSq();
        } else if (t < 0.0f) {
            t = 0.0f;
            s = qpVp < 0.0f ? 0.0f : qpVp;
            distSq = (qp - ray0.dir * s).lengthSq();
        }
    }
    if (distSq < 0.0f) {
        MtVector3 Ps = ray0.from + ray0.dir * s;
        MtVector3 Qt = ray1.from + ray1.dir * t;
        distSq = (Ps - Qt).lengthSq();
    }
    if (pRay0_t != nullptr) {
        *pRay0_t = s;
    }
    if (pRay1_t != nullptr) {
        *pRay1_t = t;
    }
    return distSq;
}

f32 MtCollision::sqrDistance(const MtRay& ray, const MtLineSegment& ls, f32* pRay_t, f32* pLS_t, f32 FlatCheckEpsilon) {
    MtVector3 dir = ls.p1 - ls.p0;
    dir = dir.normalizeFast();
    const f32 ls_len = (ls.p1 - ls.p0).innerProduct(dir);
    const MtVector3 pq = ray.from - ls.p0;
    const MtVector3 qp = ls.p0 - ray.from;
    const f32 ip = dir.innerProduct(ray.dir);
    const f32 pqVq = pq.innerProduct(dir);
    const f32 qpVp = qp.innerProduct(ray.dir);
    const f32 ip2 = 1.0f - ip * ip;
    f32 s = 0.0f;
    f32 t = 0.0f;
    f32 distSq = -1.0f;
    if (ip2 <= FlatCheckEpsilon) {
        if (ls.p0.innerProduct(ray.dir) > ls.p1.innerProduct(ray.dir)) {
            distSq = sqrDistance(ray, ls.p0, &s);
            t = 0.0f;
        } else {
            distSq = sqrDistance(ray, ls.p1, &s);
            t = ls_len;
        }
    } else {
        const f32 d = 1.0f / ip2;
        s = (qpVp + pqVq * ip) * d;
        t = (pqVq + qpVp * ip) * d;
        if (t > ls_len) {
            if ((ls.p1 - ray.from).innerProduct(ray.dir) < 0.0f) {
                distSq = sqrDistance(ls, ray.from, t);
                s = 0.0f;
            } else {
                distSq = sqrDistance(ray, ls.p1, &s);
                t = ls_len;
            }
        } else if (t < 0.0f) {
            if (qpVp < 0.0f) {
                distSq = sqrDistance(ls, ray.from, t);
                s = 0.0f;
            } else {
                distSq = sqrDistance(ray, ls.p0, &s);
                t = 0.0f;
            }
        }
        if (s < 0.0f) {
            distSq = sqrDistance(ls, ray.from, t);
            s = 0.0f;
        }
    }
    if (distSq < 0.0f) {
        const MtVector3 Ps = ray.from + ray.dir * s;
        const MtVector3 Qt = ls.p0 + dir * t;
        distSq = (Ps - Qt).lengthSq();
    }
    if (pRay_t != nullptr) {
        *pRay_t = s;
    }
    if (pLS_t != nullptr) {
        *pLS_t = t;
    }
    return distSq;
}

f32 MtCollision::sqrDistance(const MtLineSegment& ls, const MtVector3& pos, f32* pLS_t) {
    f32 t;
    const f32 distSq = sqrDistance(ls, pos, t);
    if (pLS_t != nullptr) {
        *pLS_t = t;
    }
    return distSq;
}

__attribute__((weak)) f32 MtCollision::sqrDistance(const MtLineSegment& ls, const MtLine& line, f32* pLS_t, f32* pLine_t, f32 FlatCheckEpsilon) {
    DDON_STUB("MtCollision::sqrDistance")
    return {};
}

f32 MtCollision::sqrDistance(const MtLineSegment& ls0, const MtLineSegment& ls1, f32* pLS0_t, f32* pLine1_t, f32 FlatCheckEpsilon) {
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

f32 MtCollision::sqrDistance(const MtLineSegment& ls, const MtVector3& pos, MtVector3& NearestVec, MtVector3& NearestPt, f32& NearestLen) {
    const MtVector3 dir = ls.p1 - ls.p0;
    const MtVector3 diff = pos - ls.p0;
    const f32 dirLen = dir.length();
    const MtVector3 dirN = dir * (1.0f / dirLen);
    NearestLen = diff.innerProduct(dirN);
    NearestLen = NearestLen > dirLen ? dirLen : NearestLen;
    NearestLen = NearestLen > 0.0f ? NearestLen : 0.0f;
    NearestPt = dirN * NearestLen;
    NearestVec = diff - NearestPt;
    NearestPt += ls.p0;
    return NearestVec.lengthSq();
}

f32 MtCollision::sqrDistance(const MtAABB& aabb, const MtVector3& pos) {
    MtVector3 npos = pos;
    if (pos.x < aabb.minpos.x) npos.x = aabb.minpos.x;
    if (pos.x > aabb.maxpos.x) npos.x = aabb.maxpos.x;
    if (pos.y < aabb.minpos.y) npos.y = aabb.minpos.y;
    if (pos.y > aabb.maxpos.y) npos.y = aabb.maxpos.y;
    if (pos.z < aabb.minpos.z) npos.z = aabb.minpos.z;
    if (pos.z > aabb.maxpos.z) npos.z = aabb.maxpos.z;
    return (pos - npos).lengthSq();
}

f32 MtCollision::sqrDistance(const MtAABB& aabb, const MtVector3& pos, MtVector3& NearPos) {
    MtVector3 npos = pos;
    if (pos.x < aabb.minpos.x) npos.x = aabb.minpos.x;
    if (pos.x > aabb.maxpos.x) npos.x = aabb.maxpos.x;
    if (pos.y < aabb.minpos.y) npos.y = aabb.minpos.y;
    if (pos.y > aabb.maxpos.y) npos.y = aabb.maxpos.y;
    if (pos.z < aabb.minpos.z) npos.z = aabb.minpos.z;
    if (pos.z > aabb.maxpos.z) npos.z = aabb.maxpos.z;
    const MtVector3 diff = pos - npos;
    NearPos = npos;
    return diff.lengthSq();
}

f32 MtCollision::sqrDistance(const MtAABB& aabb, const MtLine& line, f32* pLine_t) {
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

f32 MtCollision::sqrDistance(const MtAABB& aabb, const MtRay& ray, f32* pRay_t) {
    if (intersect(aabb, ray, pRay_t)) {
        return 0.0f;
    }
    u32 vid0, vid1;
    f32 line_t = 0.0f;
    f32 dist = 3.40282347e+38f;
    f32 dist_min = 3.40282347e+38f;
    vid0 = getVoronoiId(aabb, ray.from);
    switch (vid0) {
    case 1: dist = aabb.minpos.x - ray.from.x; break;
    case 2: dist = ray.from.x - aabb.maxpos.x; break;
    case 4: dist = aabb.minpos.y - ray.from.y; break;
    case 8: dist = ray.from.y - aabb.maxpos.y; break;
    case 16: dist = aabb.minpos.z - ray.from.z; break;
    case 32: dist = ray.from.z - aabb.maxpos.z; break;
    }
    if (dist < dist_min) {
        dist_min = dist * dist;
    }
    const MtAABB boxZero(MtVector3::Zero, MtVector3::Zero);
    vid1 = getVoronoiId(boxZero, ray.dir);
    dist = getMinimumDistSq(aabb, ray, static_cast<MtCollisionUtil::AABB_VORONOI_ID>(vid0 | vid1), pRay_t);
    if (dist < dist_min) {
        return dist;
    }
    if (pRay_t != nullptr) {
        *pRay_t = line_t;
    }
    return dist_min;
}

f32 MtCollision::sqrDistance(const MtAABB& aabb, const MtLineSegment& ls) {
    f32 line_t;
    return MtCollision::sqrDistance(aabb, ls, &line_t);
}

__attribute__((weak)) f32 MtCollision::sqrDistance(const MtAABB& aabb, const MtLineSegment& ls, f32* pLS_t) {
    DDON_STUB("MtCollision::sqrDistance")
    return {};
}

f32 MtCollision::sqrDistance(const MtOBB& obb, const MtVector3& pos, MtVector3& NearPos) {
    const MtAABB lOBB(-obb.extent, obb.extent);
    const MtMatrix matInv = obb.coord.inverse();
    const MtVector3 lPos = pos.transform(matInv);
    MtVector3 lNearPos;
    const f32 distSq = sqrDistance(lOBB, lPos, lNearPos);
    NearPos = lNearPos.transform(obb.coord);
    return distSq;
}

f32 MtCollision::sqrDistance(const MtTriangle& tri, const MtVector3& pos) {
    u32 vid = getCoGId(tri, pos, nullptr, nullptr, nullptr);
    f32 distSq = 0.0f;
    switch (vid) {
    case 1: {
        MtLineSegment ls(tri.p0, tri.p1);
        f32 t;
        distSq = sqrDistance(ls, pos, t);
        break;
    }
    case 4: {
        MtLineSegment ls(tri.p1, tri.p2);
        f32 t;
        distSq = sqrDistance(ls, pos, t);
        break;
    }
    case 2: {
        MtLineSegment ls(tri.p2, tri.p0);
        f32 t;
        distSq = sqrDistance(ls, pos, t);
        break;
    }
    case 3: {
        MtVector3 vec = pos - tri.p0;
        distSq = vec.lengthSq();
        break;
    }
    case 5: {
        MtVector3 vec = pos - tri.p1;
        distSq = vec.lengthSq();
        break;
    }
    case 6: {
        MtVector3 vec = pos - tri.p2;
        distSq = vec.lengthSq();
        break;
    }
    case 0: {
        MtVector3 v01 = tri.p1 - tri.p0;
        MtVector3 v02 = tri.p2 - tri.p0;
        MtVector3 normal = v02.outerProduct(v01);
        normal = normal.normalizeFast();
        MtPlane plane(normal, tri.p0);
        distSq = plane.getNormalFast().innerProduct(pos) + plane.dist;
        distSq = distSq * distSq;
        break;
    }
    }
    return distSq;
}

__attribute__((weak)) f32 MtCollision::sqrDistance(const MtTriangle& tri, const MtLineSegment& ls, f32* pLS_t) {
    DDON_STUB("MtCollision::sqrDistance")
    return {};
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

