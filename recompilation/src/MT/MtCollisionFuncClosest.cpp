// Reconstructed from the game's DWARF debug information.
#include <new>
#include <algorithm>
#include "MtCollision.h"
#include "MtCollisionDefine.h"
#include "MtCollisionEpa.h"
#include "MtCollisionMath.h"
#include "MtCollisionMinkowskiDiff.h"
#include "MtCollisionPrimitive3D.h"
#include "MtMath.h"
#include "MtPrimitive3D.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

bool MtCollision::closest(const MtLine& line, const MtPlane& plane, f32* pLine_t, MtContact* pPlaneContact) {
    f32 ip = plane.normal.x * line.dir.x + plane.normal.y * line.dir.y + plane.normal.z * line.dir.z;
    f32 dist = line.from.x * plane.normal.x + line.from.y * plane.normal.y + line.from.z * plane.normal.z + plane.dist;
    f32 t = 0.0f;
    bool hit = true;
    MtContact cont;
    cont.normal = MtVector3(plane.normal.x, plane.normal.y, plane.normal.z);
    cont.distance = 0.0f;
    if (0.001f > __builtin_fabsf(ip)) {
        if (0.001f >= dist) {
            cont.pos = line.from;
        } else {
            cont.pos = MtVector3(line.from.x - plane.normal.x * dist, line.from.y - plane.normal.y * dist, line.from.z - plane.normal.z * dist);
            cont.distance = __builtin_fabsf(dist);
            hit = false;
        }
    } else {
        f32 t1 = dist * (1.0f / ip);
        t = -t1;
        cont.pos = MtVector3(line.from.x - line.dir.x * t1, line.from.y - line.dir.y * t1, line.from.z - line.dir.z * t1);
    }
    cont.toi = t;
    if (pLine_t != nullptr) {
        *pLine_t = t;
    }
    if (pPlaneContact != nullptr) {
        *pPlaneContact = cont;
    }
    return hit;
}

bool MtCollision::closest(const MtRay& ray, const MtPlane& plane, f32* pLine_t, MtContact* pPlaneContact) {
    MtVector3 dir = ray.dir;
    f32 ip = dir.x * plane.normal.x + dir.y * plane.normal.y + dir.z * plane.normal.z;
    f32 dist = ray.from.x * plane.normal.x + ray.from.y * plane.normal.y + ray.from.z * plane.normal.z + plane.dist;
    f32 t = 0.0f;
    bool hit = false;
    MtContact cont;
    cont.normal = MtVector3(plane.normal.x, plane.normal.y, plane.normal.z);
    cont.distance = 0.0f;
    if (0.001f > __builtin_fabsf(ip)) {
        if (0.001f > __builtin_fabsf(dist)) {
            cont.pos = ray.from;
            hit = pLine_t != nullptr;
        } else {
            cont.pos = MtVector3(ray.from.x - plane.normal.x * dist, ray.from.y - plane.normal.y * dist, ray.from.z - plane.normal.z * dist);
            cont.distance = __builtin_fabsf(dist);
        }
    } else {
        t = -(dist * (1.0f / ip));
        if (t < 0.0f) {
            t = 0.0f;
            cont.pos = MtVector3(ray.from.x - plane.normal.x * dist, ray.from.y - plane.normal.y * dist, ray.from.z - plane.normal.z * dist);
            cont.distance = __builtin_fabsf(dist);
        } else {
            cont.pos = MtVector3(ray.from.x + dir.x * t, ray.from.y + dir.y * t, ray.from.z + dir.z * t);
            hit = true;
        }
    }
    cont.toi = t;
    if (pLine_t != nullptr) {
        *pLine_t = t;
    }
    if (pPlaneContact != nullptr) {
        *pPlaneContact = cont;
    }
    return hit;
}

bool MtCollision::closest(const MtLineSegment& ls, const MtPlaneXZ& planeXZ, f32* pLS_t, MtContact* pPlaneContact) {
    const MtVector3& PlaneNormal = MtVector3::AxisY;
    const f32 dist0 = ls.p0.y + planeXZ.dist;
    const f32 dist1 = ls.p1.y + planeXZ.dist;
    const MtVector3 lsDir = ls.p1 - ls.p0;
    const f32 lsDirLen = lsDir.length();
    MtContact contact;
    const f32 dot_ls_normal = lsDir.y;
    const f32 dot_ls_normalA = __builtin_fabsf(dot_ls_normal);
    bool hit = false;
    f32 t = 0.0f;
    if (dot_ls_normalA < 0.001f) {
        const f32 dist0A = __builtin_fabsf(dist0);
        if (dist0A < 0.001f) {
            if (pLS_t != nullptr) {
                *pLS_t = 0.0f;
            }
            if (pPlaneContact != nullptr) {
                pPlaneContact->initialize(ls.p0, PlaneNormal, 0.0f, 0.0f, true);
            }
            return true;
        }
        MtVector3 nposPlane = ls.p0;
        nposPlane.y -= dist0;
        contact.initialize(nposPlane, PlaneNormal, dist0A, 0.0f, false);
    } else if (dist0 < 0.0f && dist1 > 0.0f) {
        const f32 dist0A = -dist0;
        if (dist0A > dist1) {
            closest(planeXZ, ls.p1, &contact);
            t = lsDirLen;
        } else {
            closest(planeXZ, ls.p0, &contact);
            t = 0.0f;
        }
        contact.normal = contact.normal * -1.0f;
        contact.distance = -contact.distance;
        contact.bFind = true;
        hit = true;
    } else if (dist0 > 0.0f && dist1 < 0.0f) {
        const f32 dist1A = -dist1;
        if (dist1A > dist0) {
            closest(planeXZ, ls.p0, &contact);
            t = 0.0f;
        } else {
            closest(planeXZ, ls.p1, &contact);
            t = lsDirLen;
        }
        contact.normal = contact.normal * -1.0f;
        contact.distance = -contact.distance;
        contact.bFind = true;
        hit = true;
    } else {
        t = -(dist0 / dot_ls_normal);
        if (t < 0.0f) {
            MtVector3 nposPlane = ls.p0;
            nposPlane.y -= dist0;
            const bool cmpDist0 = dist0 >= 0.0f;
            const MtVector3 n = cmpDist0 ? PlaneNormal : PlaneNormal * -1.0f;
            const f32 distA = __builtin_fabsf(dist0);
            contact.initialize(nposPlane, n, distA, 0.0f, false);
            t = 0.0f;
        } else if (t > 1.0f) {
            MtVector3 nposPlane = ls.p1;
            nposPlane.y -= dist1;
            const bool cmpDist1 = dist1 >= 0.0f;
            const MtVector3 n = cmpDist1 ? PlaneNormal : PlaneNormal * -1.0f;
            const f32 distA = __builtin_fabsf(dist1);
            contact.initialize(nposPlane, n, distA, 0.0f, false);
            t = lsDirLen;
        } else {
            const MtVector3 nposPlane = lsDir * t + ls.p0;
            const f32 distMin = dist1 < dist0 ? dist1 : dist0;
            contact.initialize(nposPlane, PlaneNormal, distMin, 0.0f, true);
            hit = true;
            t *= lsDirLen;
        }
    }
    if (pLS_t != nullptr) {
        *pLS_t = t;
    }
    if (pPlaneContact != nullptr) {
        pPlaneContact->initialize(contact);
    }
    return hit;
}

bool MtCollision::closestCore(const MtLineSegment& ls, const MtRect3D_XZ& rect3dXZ, f32& t, MtContact& contact) {
    const MtPlane rect3dXZPlane = rect3dXZ.getPlane();
    MtContact contactPlaneXZ;
    const bool FlgHit = closest(ls, rect3dXZPlane, &t, &contactPlaneXZ, false);
    MtVector3 npos;
    if (FlgHit) {
        find(ls, rect3dXZPlane, &t, nullptr, nullptr);
        npos = ls.getPos(t);
    } else {
        npos = contactPlaneXZ.pos;
    }
    const u32 vid = getRect3dXZVoronoiID(rect3dXZ, npos);
    if (vid == MtCollisionUtil::AABB_VORONOI_INTERNAL) {
        contact = contactPlaneXZ;
        return FlgHit;
    }
    u32 CheckLSNum = 1;
    MtLineSegment edgeLS[2];
    switch (vid) {
    case MtCollisionUtil::AABB_X_MIN_BIT:
        edgeLS[0].initialize(rect3dXZ.getVertex3D_LT(), rect3dXZ.getVertex3D_LB());
        break;
    case MtCollisionUtil::AABB_X_MAX_BIT:
        edgeLS[0].initialize(rect3dXZ.getVertex3D_RT(), rect3dXZ.getVertex3D_RB());
        break;
    case MtCollisionUtil::AABB_Y_MIN_BIT:
        edgeLS[0].initialize(rect3dXZ.getVertex3D_LT(), rect3dXZ.getVertex3D_RT());
        break;
    case MtCollisionUtil::AABB_Y_MAX_BIT:
        edgeLS[0].initialize(rect3dXZ.getVertex3D_LB(), rect3dXZ.getVertex3D_RB());
        break;
    case MtCollisionUtil::AABB_X_MIN_BIT | MtCollisionUtil::AABB_Y_MIN_BIT:
        CheckLSNum = 2;
        edgeLS[0].initialize(rect3dXZ.getVertex3D_LT(), rect3dXZ.getVertex3D_LB());
        edgeLS[1].initialize(rect3dXZ.getVertex3D_LT(), rect3dXZ.getVertex3D_RT());
        break;
    case MtCollisionUtil::AABB_X_MIN_BIT | MtCollisionUtil::AABB_Y_MAX_BIT:
        CheckLSNum = 2;
        edgeLS[0].initialize(rect3dXZ.getVertex3D_LT(), rect3dXZ.getVertex3D_LB());
        edgeLS[1].initialize(rect3dXZ.getVertex3D_LB(), rect3dXZ.getVertex3D_RB());
        break;
    case MtCollisionUtil::AABB_X_MAX_BIT | MtCollisionUtil::AABB_Y_MIN_BIT:
        CheckLSNum = 2;
        edgeLS[0].initialize(rect3dXZ.getVertex3D_RT(), rect3dXZ.getVertex3D_RB());
        edgeLS[1].initialize(rect3dXZ.getVertex3D_LT(), rect3dXZ.getVertex3D_RT());
        break;
    case MtCollisionUtil::AABB_X_MAX_BIT | MtCollisionUtil::AABB_Y_MAX_BIT:
        CheckLSNum = 2;
        edgeLS[0].initialize(rect3dXZ.getVertex3D_RT(), rect3dXZ.getVertex3D_RB());
        edgeLS[1].initialize(rect3dXZ.getVertex3D_LB(), rect3dXZ.getVertex3D_RB());
        break;
    default:
        return false;
    }
    MtVector3 nposRect3D;
    if (CheckLSNum == 1) {
        f32 t2;
        sqrDistance(ls, edgeLS[0], &t, &t2, 0.001f);
        nposRect3D = edgeLS[0].getPos(t2);
    } else {
        f32 t1_0, t1_1;
        f32 t2_0, t2_1;
        const f32 distSq0 = sqrDistance(ls, edgeLS[0], &t1_0, &t2_0, 0.001f);
        const f32 distSq1 = sqrDistance(ls, edgeLS[1], &t1_1, &t2_1, 0.001f);
        if (distSq0 < distSq1) {
            t = t1_0;
            nposRect3D = edgeLS[0].getPos(t2_0);
        } else {
            t = t1_1;
            nposRect3D = edgeLS[1].getPos(t2_1);
        }
    }
    const MtVector3 nposLS = ls.getPos(t);
    const MtVector3 normal = nposLS - nposRect3D;
    const f32 normalLen = normal.length();
    const MtVector3 normalN = normal.normalize();
    const bool FltHitEdge = normalLen < 1.1920929e-07f;
    contact.initialize(nposRect3D, normalN, normalLen, 0.0f, FltHitEdge);
    return FltHitEdge;
}

bool MtCollision::closestCore(const MtLineSegment& ls, const MtCollisionUtil::MtRect3DC& rect3D, f32& t, MtContact& contact) {
    const MtVector3& rect3DNormal = rect3D.getNormal();
    const MtPlane rect3DPlane(rect3DNormal, rect3D.getVertexLT());
    MtContact contactPlaneXZ;
    const bool FlgHit = closest(ls, rect3DPlane, &t, &contactPlaneXZ, true);
    MtVector3 npos;
    if (FlgHit) {
        find(ls, rect3DPlane, &t, nullptr, nullptr);
        npos = ls.getPos(t);
    } else {
        npos = contactPlaneXZ.pos;
    }
    const u32 vid = getRect3DVoronoiID(rect3D, npos);
    if (vid == MtCollisionUtil::AABB_VORONOI_INTERNAL) {
        contact = contactPlaneXZ;
        return FlgHit;
    }
    u32 CheckLSNum = 1;
    MtLineSegment edgeLS[2];
    switch (vid) {
    case MtCollisionUtil::AABB_X_MIN_BIT:
        edgeLS[0].initialize(rect3D.getVertexLT(), rect3D.getVertexLB());
        break;
    case MtCollisionUtil::AABB_X_MAX_BIT:
        edgeLS[0].initialize(rect3D.getVertexRT(), rect3D.getVertexRB());
        break;
    case MtCollisionUtil::AABB_Y_MIN_BIT:
        edgeLS[0].initialize(rect3D.getVertexLT(), rect3D.getVertexRT());
        break;
    case MtCollisionUtil::AABB_Y_MAX_BIT:
        edgeLS[0].initialize(rect3D.getVertexLB(), rect3D.getVertexRB());
        break;
    case MtCollisionUtil::AABB_X_MIN_BIT | MtCollisionUtil::AABB_Y_MIN_BIT:
        CheckLSNum = 2;
        edgeLS[0].initialize(rect3D.getVertexLT(), rect3D.getVertexLB());
        edgeLS[1].initialize(rect3D.getVertexLT(), rect3D.getVertexRT());
        break;
    case MtCollisionUtil::AABB_X_MIN_BIT | MtCollisionUtil::AABB_Y_MAX_BIT:
        CheckLSNum = 2;
        edgeLS[0].initialize(rect3D.getVertexLT(), rect3D.getVertexLB());
        edgeLS[1].initialize(rect3D.getVertexLB(), rect3D.getVertexRB());
        break;
    case MtCollisionUtil::AABB_X_MAX_BIT | MtCollisionUtil::AABB_Y_MIN_BIT:
        CheckLSNum = 2;
        edgeLS[0].initialize(rect3D.getVertexRT(), rect3D.getVertexRB());
        edgeLS[1].initialize(rect3D.getVertexLT(), rect3D.getVertexRT());
        break;
    case MtCollisionUtil::AABB_X_MAX_BIT | MtCollisionUtil::AABB_Y_MAX_BIT:
        CheckLSNum = 2;
        edgeLS[0].initialize(rect3D.getVertexRT(), rect3D.getVertexRB());
        edgeLS[1].initialize(rect3D.getVertexLB(), rect3D.getVertexRB());
        break;
    default:
        return false;
    }
    MtVector3 nposRect3D;
    if (CheckLSNum == 1) {
        f32 t2;
        sqrDistance(ls, edgeLS[0], &t, &t2, 0.001f);
        nposRect3D = edgeLS[0].getPos(t2);
    } else {
        f32 t1_0, t1_1;
        f32 t2_0, t2_1;
        const f32 distSq0 = sqrDistance(ls, edgeLS[0], &t1_0, &t2_0, 0.001f);
        const f32 distSq1 = sqrDistance(ls, edgeLS[1], &t1_1, &t2_1, 0.001f);
        if (distSq0 < distSq1) {
            t = t1_0;
            nposRect3D = edgeLS[0].getPos(t2_0);
        } else {
            t = t1_1;
            nposRect3D = edgeLS[1].getPos(t2_1);
        }
    }
    const MtVector3 nposLS = ls.getPos(t);
    const MtVector3 normal = nposLS - nposRect3D;
    const f32 normalLen = normal.length();
    const MtVector3 normalN = normal.normalize();
    const bool FltHitEdge = normalLen < 1.1920929e-07f;
    contact.initialize(nposRect3D, normalN, normalLen, 0.0f, FltHitEdge);
    return FltHitEdge;
}

bool MtCollision::closest(const MtSphere& s, const MtVector3& pos, MtContact* pSphereContact) {
    const MtVector3& spos = s.getPosFast();
    const MtVector3 dist_vec = pos - spos;
    const f32 lengthSq = dist_vec.lengthSq();
    const bool hit = lengthSq <= s.r * s.r;
    f32 length;
    MtVector3 dist_vecN;
    if (lengthSq < 0.001f) {
        length = 0.0f;
        dist_vecN = MtVector3::AxisX;
    } else {
        length = sqrtf(lengthSq);
        dist_vecN = dist_vec * (1.0f / length);
    }
    if (pSphereContact != nullptr) {
        const f32 depth = length - s.r;
        pSphereContact->initialize(spos + dist_vecN * s.r, dist_vecN, depth, 0.0f, hit);
    }
    return hit;
}

bool MtCollision::closest(const MtSphere& s, const MtLine& line, MtContact* pSphereContact, f32* pLine_t) {
    const MtVector3& spos = s.getPosFast();
    f32 t = 0.0f;
    f32 sqdist = sqrDistance(line, spos, &t);
    f32 dist = __builtin_sqrtf(sqdist);
    if (pSphereContact != nullptr) {
        pSphereContact->normal = line.getPos(t) - spos;
        pSphereContact->normal *= 1.0f / dist;
        pSphereContact->pos = spos + pSphereContact->normal * s.r;
        pSphereContact->distance = dist - s.r;
    }
    if (pLine_t != nullptr) {
        *pLine_t = t;
    }
    return dist <= s.r;
}

bool MtCollision::closest(const MtSphere& s, const MtRay& ray, MtContact* pSphereContact, f32* pLine_t) {
    const MtVector3& spos = s.getPosFast();
    f32 t;
    f32 sqdist = sqrDistance(ray, spos, &t);
    f32 dist = __builtin_sqrtf(sqdist);
    if (pSphereContact != nullptr) {
        pSphereContact->normal = ray.getPos(t) - spos;
        pSphereContact->normal *= 1.0f / dist;
        pSphereContact->pos = spos + pSphereContact->normal * s.r;
        pSphereContact->distance = dist - s.r;
    }
    if (pLine_t != nullptr) {
        *pLine_t = t;
    }
    return dist <= s.r;
}

bool MtCollision::closest(const MtSphere& s, const MtLineSegment& ls, MtContact* pSphereContact, f32* pLine_t) {
    const MtVector3& spos = s.getPosFast();
    f32 t = 0.0f;
    f32 sqdist = sqrDistance(ls, spos, &t);
    f32 dist = __builtin_sqrtf(sqdist);
    if (pSphereContact != nullptr) {
        pSphereContact->normal = ls.getPos(t) - spos;
        pSphereContact->normal *= 1.0f / dist;
        pSphereContact->pos = spos + pSphereContact->normal * s.r;
        pSphereContact->distance = dist - s.r;
    }
    if (pLine_t != nullptr) {
        *pLine_t = t;
    }
    return dist <= s.r;
}

bool MtCollision::closest(const MtSphere& s0, const MtSphere& s1, MtContact* pSphere0Contact, MtContact* pSphere1Contact) {
    const MtVector3& spos0 = reinterpret_cast<const MtVector3&>(s0.pos);
    const MtVector3& spos1 = reinterpret_cast<const MtVector3&>(s1.pos);
    const MtVector3 dist_vec = spos1 - spos0;
    const f32 lengthSq = dist_vec.lengthSq();
    const f32 extent = s0.r + s1.r;
    const bool hit = lengthSq <= extent * extent;
    f32 length;
    MtVector3 dist_vecN;
    if (lengthSq < 0.001f) {
        length = 0.0f;
        dist_vecN = MtVector3::AxisX;
    } else {
        length = __builtin_sqrtf(lengthSq);
        dist_vecN = dist_vec * (1.0f / length);
    }
    const f32 depth = length - extent;
    if (pSphere0Contact != nullptr) {
        pSphere0Contact->pos = spos0 + dist_vecN * s0.r;
        pSphere0Contact->normal = dist_vecN;
        pSphere0Contact->distance = depth;
        pSphere0Contact->toi = 0.0f;
        pSphere0Contact->bFind = hit;
    }
    if (pSphere1Contact != nullptr) {
        pSphere1Contact->pos = spos1 - dist_vecN * s1.r;
        pSphere1Contact->normal = -dist_vecN;
        pSphere1Contact->distance = depth;
        pSphere1Contact->toi = 0.0f;
        pSphere1Contact->bFind = hit;
    }
    return hit;
}

bool MtCollision::closest(const MtSphere& sphere, const MtAABB& aabb, MtContact* pSphereContact, MtContact* pAABBContact) {
    MtContact contact;
    const MtVector3& spos = sphere.getPosFast();
    const f32 r = sphere.r;
    closest(aabb, spos, &contact);
    const f32 dist = contact.distance - r;
    const bool FlgHit = dist <= 0.0f;
    if (pSphereContact != nullptr) {
        pSphereContact->initialize(spos - contact.normal * r, -contact.normal, dist, 0.0f, FlgHit);
    }
    if (pAABBContact != nullptr) {
        pAABBContact->initialize(contact.pos, contact.normal, dist, 0.0f, FlgHit);
    }
    return FlgHit;
}

__attribute__((weak)) bool MtCollision::closest(const MtAABB& aabb, const MtVector3& pos, MtContact* pAABBContact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

bool MtCollision::closest(const MtSphere& sphere, const MtPlane& plane, MtContact* pSphereContact, MtContact* pPlaneContact) {
    const MtVector3& spos = sphere.getPosFast();
    const MtVector3& planeNormal = plane.getNormalFast();
    const f32 distancePt = spos.innerProduct(planeNormal) + plane.dist;
    const f32 distancePtA = fabsf(distancePt);
    const bool hit = distancePtA < sphere.r;
    if (distancePt > 0.0f) {
        const f32 distance = distancePt - sphere.r;
        if (pSphereContact != nullptr) {
            pSphereContact->initialize(spos - planeNormal * sphere.r, -planeNormal, distance, 0.0f, hit);
        }
        if (pPlaneContact != nullptr) {
            pPlaneContact->initialize(spos - planeNormal * distancePt, planeNormal, distance, 0.0f, hit);
        }
    } else {
        const f32 distance = -sphere.r - distancePt;
        if (pSphereContact != nullptr) {
            pSphereContact->initialize(spos + planeNormal * sphere.r, planeNormal, distance, 0.0f, hit);
        }
        if (pPlaneContact != nullptr) {
            pPlaneContact->initialize(spos - planeNormal * distancePt, -planeNormal, distance, 0.0f, hit);
        }
    }
    return hit;
}

bool MtCollision::closest(const MtSphere& sphere, const MtPlaneXZ& planeXZ, MtContact* pSphereContact, MtContact* pPlaneContact) {
    const MtVector3& spos = sphere.getPosFast();
    const f32 distancePt = spos.y + planeXZ.dist;
    const f32 distancePtA = __builtin_fabsf(distancePt);
    const bool hit = distancePtA < sphere.r;
    if (distancePt > 0.0f) {
        const f32 distance = distancePt - sphere.r;
        if (pSphereContact != nullptr) {
            MtVector3 hpos = spos;
            hpos.y -= sphere.r;
            pSphereContact->initialize(hpos, -planeXZ.getNormalFast(), distance, 0.0f, hit);
        }
        if (pPlaneContact != nullptr) {
            MtVector3 hpos = spos;
            hpos.y -= distancePt;
            pPlaneContact->initialize(hpos, planeXZ.getNormalFast(), distance, 0.0f, hit);
        }
    } else {
        const f32 distance = -sphere.r - distancePt;
        if (pSphereContact != nullptr) {
            MtVector3 hpos = spos;
            hpos.y += sphere.r;
            pSphereContact->initialize(hpos, planeXZ.getNormalFast(), distance, 0.0f, hit);
        }
        if (pPlaneContact != nullptr) {
            MtVector3 hpos = spos;
            hpos.y -= distancePt;
            pPlaneContact->initialize(hpos, -planeXZ.getNormalFast(), distance, 0.0f, hit);
        }
    }
    return hit;
}

bool MtCollision::closestCore(const MtSphere& sphere, const MtCollisionUtil::MtRect3DC& rect3D, MtContact& contact, u32& vid) {
    const MtVector3& rect3DNormal = rect3D.getNormal();
    const MtPlane rect3DPlane(rect3DNormal, rect3D.getVertexLT());
    if (!closest(sphere, rect3DPlane, &contact, nullptr)) {
        return false;
    }
    vid = getRect3DVoronoiID(rect3D, contact.pos);
    bool FlgTypeEdge;
    MtCapsule edgeCapsule;
    MtSphere vertexSphere;
    switch (vid) {
    case 0:
        return true;
    case 1:
        edgeCapsule.initialize(rect3D.getVertexLT(), rect3D.getVertexLB(), sphere.r);
        FlgTypeEdge = true;
        break;
    case 2:
        edgeCapsule.initialize(rect3D.getVertexRT(), rect3D.getVertexRB(), sphere.r);
        FlgTypeEdge = true;
        break;
    case 4:
        edgeCapsule.initialize(rect3D.getVertexLT(), rect3D.getVertexRT(), sphere.r);
        FlgTypeEdge = true;
        break;
    case 8:
        edgeCapsule.initialize(rect3D.getVertexLB(), rect3D.getVertexRB(), sphere.r);
        FlgTypeEdge = true;
        break;
    case 5:
        vertexSphere.initialize(rect3D.getVertexLT(), sphere.r);
        FlgTypeEdge = false;
        break;
    case 9:
        vertexSphere.initialize(rect3D.getVertexLB(), sphere.r);
        FlgTypeEdge = false;
        break;
    case 6:
        vertexSphere.initialize(rect3D.getVertexRT(), sphere.r);
        FlgTypeEdge = false;
        break;
    case 10:
        vertexSphere.initialize(rect3D.getVertexRB(), sphere.r);
        FlgTypeEdge = false;
        break;
    default:
        return false;
    }
    const MtVector3& spos = sphere.getPosFast();
    if (FlgTypeEdge) {
        return closest(edgeCapsule, spos, &contact);
    }
    return closest(vertexSphere, spos, &contact);
}

bool MtCollision::closest(const MtCapsule& cap, const MtVector3& pos, MtContact* pCapsuleContact) {
    const MtVector3 v = cap.p1 - cap.p0;
    if (v.lengthSq() < 1.1920929e-07f) {
        const MtSphere s0(cap.p0, cap.r);
        return closest(s0, pos, pCapsuleContact);
    }
    const MtLineSegment& ls = cap.getAxisFast();
    f32 t = 0.0f;
    const f32 distSq = sqrDistance(ls, pos, &t);
    f32 dist = sqrtf(distSq);
    const f32 extent = cap.r;
    const MtVector3 cross_pos = ls.getPos(t);
    MtVector3 normal = pos - cross_pos;
    if (distSq < 0.001f) {
        const MtVector3 ls_vec = v.normalizeFast();
        if (fabsf(MtVector3::AxisX.innerProduct(ls_vec)) > 0.999f) {
            normal = MtVector3::AxisY;
        } else {
            normal = MtVector3::AxisX;
        }
        normal = ls_vec.outerProduct(normal);
        normal = normal.outerProduct(ls_vec);
        normal = normal.normalizeFast();
    } else {
        normal = normal * (1.0f / dist);
    }
    dist -= extent;
    const bool FlgHit = dist <= 0.0f;
    if (pCapsuleContact != nullptr) {
        pCapsuleContact->initialize(cross_pos + normal * cap.r, normal, dist, 0.0f, FlgHit);
    }
    return FlgHit;
}

bool MtCollision::closest(const MtCapsule& cap, const MtLine& line, MtContact* pCapsuleContact, f32* pLine_t) {
    const MtLineSegment& _c0Axis = cap.getAxisFast();
    if ((_c0Axis.p1 - _c0Axis.p0).lengthSq() < 1.1920929e-07f) {
        const MtSphere _s0 = cap.getSpherePoint0();
        return closest(_s0, line, pCapsuleContact, pLine_t);
    }
    MtLineSegment ls = cap.getAxisFast();
    f32 s, t;
    f32 distSq = sqrDistance(ls, line, &s, &t, 0.001f);
    f32 dist = sqrtf(distSq);
    MtVector3 cross_pos0 = ls.getPos(s);
    MtVector3 cross_pos1 = line.getPos(t);
    MtVector3 normal = cross_pos1 - cross_pos0;
    if (distSq < 0.001f) {
        MtVector3 ls_vec = cap.p1 - cap.p0;
        ls_vec = ls_vec.normalizeFast();
        if (fabsf(MtVector3::AxisX.innerProduct(ls_vec)) > 0.999f) {
            normal = MtVector3::AxisY;
        } else {
            normal = MtVector3::AxisX;
        }
        normal = ls_vec.outerProduct(normal);
        normal = normal.outerProduct(ls_vec);
        normal = normal.normalizeFast();
    } else {
        normal = normal * (1.0f / dist);
    }
    dist -= cap.r;
    if (pCapsuleContact != nullptr) {
        pCapsuleContact->normal = normal;
        pCapsuleContact->pos = cross_pos0 + normal * cap.r;
        pCapsuleContact->distance = dist;
    }
    if (pLine_t != nullptr) {
        *pLine_t = t;
    }
    return dist <= 0.0f;
}

bool MtCollision::closest(const MtCapsule& cap, const MtRay& ray, MtContact* pCapsuleContact, f32* pLine_t) {
    const MtLineSegment& _c0Axis = cap.getAxisFast();
    if ((_c0Axis.p1 - _c0Axis.p0).lengthSq() < 1.1920929e-07f) {
        const MtSphere _s0 = cap.getSpherePoint0();
        return closest(_s0, ray, pCapsuleContact, pLine_t);
    }
    MtLineSegment ls = cap.getAxisFast();
    f32 s, t;
    f32 distSq = sqrDistance(ray, ls, &t, &s, 0.001f);
    f32 dist = sqrtf(distSq);
    MtVector3 cross_pos0 = ls.getPos(s);
    MtVector3 cross_pos1 = ray.getPos(t);
    MtVector3 normal = cross_pos1 - cross_pos0;
    if (distSq < 0.001f) {
        MtVector3 ls_vec = cap.p1 - cap.p0;
        ls_vec = ls_vec.normalizeFast();
        if (fabsf(MtVector3::AxisX.innerProduct(ls_vec)) > 0.999f) {
            normal = MtVector3::AxisY;
        } else {
            normal = MtVector3::AxisX;
        }
        normal = ls_vec.outerProduct(normal);
        normal = normal.outerProduct(ls_vec);
        normal = normal.normalizeFast();
    } else {
        normal = normal * (1.0f / dist);
    }
    dist -= cap.r;
    if (pCapsuleContact != nullptr) {
        pCapsuleContact->normal = normal;
        pCapsuleContact->pos = cross_pos0 + normal * cap.r;
        pCapsuleContact->distance = dist;
    }
    if (pLine_t != nullptr) {
        *pLine_t = t;
    }
    return dist <= 0.0f;
}

bool MtCollision::closest(const MtCapsule& cap, const MtLineSegment& ls, MtContact* pCapsuleContact, f32* pLine_t) {
    const MtLineSegment& _c0Axis = cap.getAxisFast();
    if ((_c0Axis.p1 - _c0Axis.p0).lengthSq() < 1.1920929e-07f) {
        const MtSphere _s0 = cap.getSpherePoint0();
        return closest(_s0, ls, pCapsuleContact, pLine_t);
    }
    MtLineSegment ls_cap = cap.getAxisFast();
    f32 s;
    f32 t = 0.0f;
    f32 distSq = sqrDistance(ls_cap, ls, &s, &t, 0.001f);
    f32 dist = sqrtf(distSq);
    MtVector3 cross_pos0 = ls_cap.getPos(s);
    MtVector3 cross_pos1 = ls.getPos(t);
    MtVector3 normal = cross_pos1 - cross_pos0;
    if (distSq < 0.001f) {
        MtVector3 ls_vec = cap.p1 - cap.p0;
        ls_vec = ls_vec.normalizeFast();
        if (fabsf(MtVector3::AxisX.innerProduct(ls_vec)) > 0.999f) {
            normal = MtVector3::AxisY;
        } else {
            normal = MtVector3::AxisX;
        }
        normal = ls_vec.outerProduct(normal);
        normal = normal.outerProduct(ls_vec);
        normal = normal.normalizeFast();
    } else {
        normal = normal * (1.0f / dist);
    }
    bool FlgHit = dist <= cap.r;
    dist -= cap.r;
    if (pCapsuleContact != nullptr) {
        pCapsuleContact->pos = cross_pos0 + normal * cap.r;
        pCapsuleContact->normal = normal;
        pCapsuleContact->distance = dist;
        pCapsuleContact->toi = 0.0f;
        pCapsuleContact->bFind = FlgHit;
    }
    if (pLine_t != nullptr) {
        *pLine_t = t;
    }
    return FlgHit;
}

bool MtCollision::closest(const MtCapsule& cap, const MtSphere& sphere, MtContact* pCapsuleContact, MtContact* pSphereContact) {
    const MtLineSegment& _c0Axis = cap.getAxisFast();
    if ((_c0Axis.p1 - _c0Axis.p0).lengthSq() < 1.1920929e-07f) {
        const MtSphere _s0 = cap.getSpherePoint0();
        return closest(_s0, sphere, pCapsuleContact, pSphereContact);
    }
    f32 t;
    const MtLineSegment& ls = cap.getAxisFast();
    const f32 distSq = sqrDistance(ls, MtVector3(sphere.pos), &t);
    const f32 dist = sqrtf(distSq);
    const f32 extent = cap.r + sphere.r;
    const MtVector3 cross_pos = ls.getPos(t);
    const MtVector3 normal = sphere.getPos() - cross_pos;
    const MtVector3 spos = sphere.getPos();
    MtVector3 normalN;
    if (distSq < 0.001f) {
        const MtVector3 ls_vec = ls.p1 - ls.p0;
        const MtVector3 ls_vecN = ls_vec.normalize();
        normalN = ls_vecN.outerProduct(normal);
        normalN = normalN.outerProduct(ls_vecN);
        normalN = normalN.normalize();
    } else {
        normalN = normal.normalize();
    }
    const f32 SetDist = dist - extent;
    const bool FlgHit = SetDist <= 0.0f;
    if (pCapsuleContact != nullptr) {
        pCapsuleContact->initialize(cross_pos + normalN * cap.r, normalN, SetDist, 0.0f, FlgHit);
    }
    if (pSphereContact != nullptr) {
        pSphereContact->initialize(spos - normalN * sphere.r, -normalN, SetDist, 0.0f, FlgHit);
    }
    return FlgHit;
}

__attribute__((weak)) bool MtCollision::closest(const MtCapsule& c0, const MtCapsule& c1, MtContact* pCapsule0Contact, MtContact* pCapsule1Contact) {
    DDON_STUB("MtCollision::closest")
    return {};
}

bool MtCollision::closest(const MtCapsule& capsule, const MtPlane& plane, MtContact* pCapsuleContact, MtContact* pPlaneContact) {
    const MtLineSegment& _c0Axis = capsule.getAxisFast();
    if ((_c0Axis.p1 - _c0Axis.p0).lengthSq() < 1.1920929e-07f) {
        const MtSphere _s0 = capsule.getSpherePoint0();
        return closest(_s0, plane, pCapsuleContact, pPlaneContact);
    }
    const MtLineSegment& CapsuleAxis = capsule.getAxisFast();
    f32 nposT = 0.0f;
    MtContact contact;
    const bool FlgAxisHit = closest(CapsuleAxis, plane, &nposT, &contact, false);
    bool ret = FlgAxisHit || (contact.distance < capsule.r);
    const f32 distance = contact.distance - capsule.r;
    if (pCapsuleContact != nullptr) {
        const MtVector3 nposLS = CapsuleAxis.getPos(nposT);
        const MtVector3 r4 = capsule.getRadiusByVector3();
        const MtVector3 normalM = contact.normal * MtVector3::NegativeOne;
        const MtVector3 npos = MtVector4(nposLS, 0.0f) + MtVector4(r4, 0.0f) * MtVector4(normalM, 0.0f);
        pCapsuleContact->initialize(npos, normalM, distance, 0.0f, ret);
    }
    if (pPlaneContact != nullptr) {
        pPlaneContact->initialize(contact.pos, contact.normal, distance, 0.0f, ret);
    }
    return ret;
}

bool MtCollision::closestCommon(const MtAABB& aabb, const MtVector3& pos, MtContact* pAABBContact) {
    MtVector3 npos;
    const f32 distSq = MtCollision::sqrDistance(aabb, pos, npos);
    float t1 = 1.1920929e-7f;
    if (t1 > distSq) {
        return true;
    } else {
        if (pAABBContact != nullptr) {
            float t2 = 1.0f;
            const f32 t3 = pos.x;
            const f32 t4 = pos.y;
            f32 t5 = npos.x;
            f32 t6 = npos.y;
            const f32 t7 = pos.z;
            f32 t8 = npos.z;
            pAABBContact->pos.x = t5;
            pAABBContact->pos.y = t6;
            pAABBContact->pos.z = t8;
            pAABBContact->pos.pad_ = 0.0f;
            pAABBContact->normal.x = (t3 - t5) * (t2 / __builtin_sqrtf(distSq));
            pAABBContact->normal.y = (t4 - t6) * (t2 / __builtin_sqrtf(distSq));
            pAABBContact->normal.z = (t7 - t8) * (t2 / __builtin_sqrtf(distSq));
            pAABBContact->normal.pad_ = 0.0f;
            pAABBContact->distance = __builtin_sqrtf(distSq);
            pAABBContact->toi = 0.0f;
            pAABBContact->bFind = false;
            return false;
        } else {
            return false;
        }
    }
}

bool MtCollision::closest(const MtAABB& aabb, const MtLine& line, MtContact* pAABBContact, f32* pLine_t) {
    f32 line_t = 0.0f;
    bool hit = false;
    if (sqrDistance(aabb, line, &line_t) < 1.1920929e-7f) {
        hit = true;
    }
    if (pAABBContact != nullptr) {
        MtVector3 closest_p = line.getPos(line_t);
        if (closest(aabb, closest_p, pAABBContact)) {
            hit = true;
        }
    }
    if (pLine_t != nullptr) {
        *pLine_t = line_t;
    }
    return hit;
}

bool MtCollision::closest(const MtAABB& aabb, const MtRay& ray, MtContact* pAABBContact, f32* pLine_t) {
    f32 line_t = 0.0f;
    bool hit = false;
    if (sqrDistance(aabb, ray, &line_t) < 1.1920929e-7f) {
        hit = true;
    }
    if (pAABBContact != nullptr) {
        MtVector3 closest_p = ray.getPos(line_t);
        if (closest(aabb, closest_p, pAABBContact)) {
            hit = true;
        }
    }
    if (pLine_t != nullptr) {
        *pLine_t = line_t;
    }
    return hit;
}

bool MtCollision::closest(const MtAABB& aabb, const MtLineSegment& ls, MtContact* pAABBContact, f32* pLine_t) {
    f32 line_t = 0.0f;
    bool hit = false;
    if (ls.isDegeneracy(1.1920929e-07f)) {
        if (pLine_t != nullptr) {
            *pLine_t = 0.0f;
        }
        return closest(aabb, ls.p0, pAABBContact);
    }
    if (!intersect(aabb, ls, &line_t)) {
        sqrDistance(aabb, ls, &line_t);
        if (pLine_t != nullptr) {
            *pLine_t = line_t;
        }
        if (pAABBContact != nullptr) {
            hit = closest(aabb, ls.getPos(line_t), pAABBContact);
        }
        return hit;
    }
    const MtVector3 aabbSize = aabb.getSize();
    const MtVector3 aabbExtentP = aabbSize * 0.5f;
    const MtVector3 aabbExtentM = -aabbExtentP;
    const MtVector3 lsDir = ls.getDirNoNormalize();
    const MtVector3 lsDirN = ls.getDir();
    f32 depthNow;
    bool FlgDirectionPlus;
    const MtVector3 aabbCenter = aabb.getCenter();
    const MtAABB aabbL(aabbExtentM, aabbExtentP);
    const MtLineSegment lsL = ls - aabbCenter;
    const MtVector3 SeparateAxisXYZN[3] = {
        MtVector3::AxisX.outerProduct(lsDirN).normalize(),
        MtVector3::AxisY.outerProduct(lsDirN).normalize(),
        MtVector3::AxisZ.outerProduct(lsDirN).normalize(),
    };
    f32 depthMax_XYZ = -3.40282347e+38f;
    MtVector3 SeparateAxis_XYZ;
    if (!(SeparateAxisXYZN[0].lengthSq() < 1.1920929e-07f)) {
        MtVector3 SeparateAxisN = SeparateAxisXYZN[0];
        if (__builtin_fabsf(lsDirN.innerProduct(SeparateAxisN)) < 0.0001f) {
            SeparateAxisN = -SeparateAxisN;
        }
        const f32 dot0 = SeparateAxisN.innerProduct(lsL.p0);
        const f32 dot1 = SeparateAxisN.innerProduct(lsL.p1);
        const f32 lsMin = std::min(dot0, dot1);
        const f32 lsMax = std::max(dot0, dot1);
        const f32 aabbMax = __builtin_fabsf(SeparateAxisN.y) * aabbExtentP.y + __builtin_fabsf(SeparateAxisN.z) * aabbExtentP.z;
        const f32 aabbMin = -aabbMax;
        closestSeparateAxis(lsMin, lsMax, aabbMin, aabbMax, depthNow, FlgDirectionPlus);
        if (depthNow >= depthMax_XYZ) {
            depthMax_XYZ = depthNow;
            SeparateAxis_XYZ = FlgDirectionPlus ? SeparateAxisN : SeparateAxisN * MtVector3::NegativeOne;
        }
    }
    if (!(SeparateAxisXYZN[1].lengthSq() < 1.1920929e-07f)) {
        MtVector3 SeparateAxisN = SeparateAxisXYZN[1];
        if (__builtin_fabsf(lsDirN.innerProduct(SeparateAxisN)) < 0.0001f) {
            SeparateAxisN = -SeparateAxisN;
        }
        const f32 dot0 = SeparateAxisN.innerProduct(lsL.p0);
        const f32 dot1 = SeparateAxisN.innerProduct(lsL.p1);
        const f32 lsMin = std::min(dot0, dot1);
        const f32 lsMax = std::max(dot0, dot1);
        const f32 aabbMax = __builtin_fabsf(SeparateAxisN.x) * aabbExtentP.x + __builtin_fabsf(SeparateAxisN.z) * aabbExtentP.z;
        const f32 aabbMin = -aabbMax;
        closestSeparateAxis(lsMin, lsMax, aabbMin, aabbMax, depthNow, FlgDirectionPlus);
        if (depthNow >= depthMax_XYZ) {
            depthMax_XYZ = depthNow;
            SeparateAxis_XYZ = FlgDirectionPlus ? SeparateAxisN : SeparateAxisN * MtVector3::NegativeOne;
        }
    }
    if (!(SeparateAxisXYZN[2].lengthSq() < 1.1920929e-07f)) {
        MtVector3 SeparateAxisN = SeparateAxisXYZN[2];
        if (__builtin_fabsf(lsDirN.innerProduct(SeparateAxisN)) < 0.0001f) {
            SeparateAxisN = -SeparateAxisN;
        }
        const f32 dot0 = SeparateAxisN.innerProduct(lsL.p0);
        const f32 dot1 = SeparateAxisN.innerProduct(lsL.p1);
        const f32 lsMin = std::min(dot0, dot1);
        const f32 lsMax = std::max(dot0, dot1);
        const f32 aabbMax = __builtin_fabsf(SeparateAxisN.x) * aabbExtentP.x + __builtin_fabsf(SeparateAxisN.y) * aabbExtentP.y;
        const f32 aabbMin = -aabbMax;
        closestSeparateAxis(lsMin, lsMax, aabbMin, aabbMax, depthNow, FlgDirectionPlus);
        if (depthNow >= depthMax_XYZ) {
            depthMax_XYZ = depthNow;
            SeparateAxis_XYZ = FlgDirectionPlus ? SeparateAxisN : SeparateAxisN * MtVector3::NegativeOne;
        }
    }
    MtContact contact_AABB_XYZ;
    MtAABB lsAABB;
    ls.getBoundingAABB(lsAABB);
    closest(lsAABB, aabb, &contact_AABB_XYZ, nullptr, true, true);
    f32 depthMax;
    MtVector3 SeparateAxis;
    const bool FlgUseXYZ = depthMax_XYZ > contact_AABB_XYZ.distance;
    if (FlgUseXYZ) {
        depthMax = depthMax_XYZ;
        SeparateAxis = SeparateAxis_XYZ;
    } else {
        depthMax = contact_AABB_XYZ.distance;
        SeparateAxis = contact_AABB_XYZ.normal;
    }
    const MtVector3 PushVector = SeparateAxis * (depthMax * 1.1f);
    const MtLineSegment lsPushed = ls + PushVector;
    f32 t_pushed;
    sqrDistance(aabb, lsPushed, &t_pushed);
    if (pLine_t != nullptr) {
        *pLine_t = t_pushed;
    }
    if (pAABBContact != nullptr) {
        const MtVector3 nposLSPushed = lsPushed.getPos(t_pushed);
        MtContact contactPushedAABB;
        closest(aabb, nposLSPushed, &contactPushedAABB);
        pAABBContact->initialize(contactPushedAABB.pos, -SeparateAxis, depthMax, 0.0f, true);
    }
    return true;
}

bool MtCollision::closest(const MtAABB& aabb0, const MtAABB& aabb1, MtContact* pAABBContact0, MtContact* pAABBContact1, bool FlgOutputHitPos, bool FlgCheckNoHitResult) {
    const MtVector3 axisP[3] = {MtVector3::AxisX, MtVector3::AxisY, MtVector3::AxisZ};
    const bool FlgHit = intersect(aabb0, aabb1);
    const MtVector3 aabb0Center = aabb0.getCenter();
    const MtAABB aabb0L = aabb0 - aabb0Center;
    const MtAABB aabb1L = aabb1 - aabb0Center;
    const MtVector3 diffMaxMin = aabb0L.maxpos - aabb1L.minpos;
    const MtVector3 diffMinMax = aabb0L.minpos - aabb1L.maxpos;
    if (FlgHit) {
        const MtVector3 aabb1LExtent = aabb1L.getExtent();
        const MtVector3 diffMaxMinM = diffMaxMin * MtVector3::NegativeOne;
        const u32 diffMaxMin_MaxID = MtCollisionUtil::getVec3MaxElementID(diffMaxMinM);
        const u32 diffMinMax_MaxID = MtCollisionUtil::getVec3MaxElementID(diffMinMax);
        f32 depth;
        MtVector3 hnormal;
        MtVector3 vertex0[4];
        MtVector3 vertex1[4];
        u32 AxisIndex;
        if (diffMaxMinM[diffMaxMin_MaxID] > diffMinMax[diffMinMax_MaxID]) {
            depth = diffMaxMinM[diffMaxMin_MaxID];
            hnormal = axisP[diffMaxMin_MaxID];
            AxisIndex = diffMaxMin_MaxID;
            if (FlgOutputHitPos) {
                switch (diffMaxMin_MaxID) {
                case 0:
                    vertex0[0] = MtVector3(aabb0.maxpos.x, aabb0.minpos.y, aabb0.minpos.z);
                    vertex0[1] = MtVector3(aabb0.maxpos.x, aabb0.minpos.y, aabb0.maxpos.z);
                    vertex0[2] = MtVector3(aabb0.maxpos.x, aabb0.maxpos.y, aabb0.maxpos.z);
                    vertex0[3] = MtVector3(aabb0.maxpos.x, aabb0.maxpos.y, aabb0.minpos.z);
                    vertex1[0] = MtVector3(aabb1.minpos.x, aabb1.minpos.y, aabb1.minpos.z);
                    vertex1[1] = MtVector3(aabb1.minpos.x, aabb1.minpos.y, aabb1.maxpos.z);
                    vertex1[2] = MtVector3(aabb1.minpos.x, aabb1.maxpos.y, aabb1.maxpos.z);
                    vertex1[3] = MtVector3(aabb1.minpos.x, aabb1.maxpos.y, aabb1.minpos.z);
                    break;
                case 1:
                    vertex0[0] = MtVector3(aabb0.minpos.x, aabb0.maxpos.y, aabb0.minpos.z);
                    vertex0[1] = MtVector3(aabb0.minpos.x, aabb0.maxpos.y, aabb0.maxpos.z);
                    vertex0[2] = MtVector3(aabb0.maxpos.x, aabb0.maxpos.y, aabb0.maxpos.z);
                    vertex0[3] = MtVector3(aabb0.maxpos.x, aabb0.maxpos.y, aabb0.minpos.z);
                    vertex1[0] = MtVector3(aabb1.minpos.x, aabb1.minpos.y, aabb1.minpos.z);
                    vertex1[1] = MtVector3(aabb1.minpos.x, aabb1.minpos.y, aabb1.maxpos.z);
                    vertex1[2] = MtVector3(aabb1.maxpos.x, aabb1.minpos.y, aabb1.maxpos.z);
                    vertex1[3] = MtVector3(aabb1.maxpos.x, aabb1.minpos.y, aabb1.minpos.z);
                    break;
                case 2:
                    vertex0[0] = MtVector3(aabb0.minpos.x, aabb0.maxpos.y, aabb0.maxpos.z);
                    vertex0[1] = MtVector3(aabb0.maxpos.x, aabb0.maxpos.y, aabb0.maxpos.z);
                    vertex0[2] = MtVector3(aabb0.maxpos.x, aabb0.minpos.y, aabb0.maxpos.z);
                    vertex0[3] = MtVector3(aabb0.minpos.x, aabb0.minpos.y, aabb0.maxpos.z);
                    vertex1[0] = MtVector3(aabb1.minpos.x, aabb1.minpos.y, aabb1.minpos.z);
                    vertex1[1] = MtVector3(aabb1.maxpos.x, aabb1.minpos.y, aabb1.minpos.z);
                    vertex1[2] = MtVector3(aabb1.maxpos.x, aabb1.maxpos.y, aabb1.minpos.z);
                    vertex1[3] = MtVector3(aabb1.minpos.x, aabb1.maxpos.y, aabb1.minpos.z);
                    break;
                }
            }
        } else {
            depth = diffMinMax[diffMinMax_MaxID];
            hnormal = -axisP[diffMinMax_MaxID];
            AxisIndex = diffMinMax_MaxID;
            if (FlgOutputHitPos) {
                switch (diffMinMax_MaxID) {
                case 0:
                    vertex0[0] = MtVector3(aabb0.minpos.x, aabb0.minpos.y, aabb0.minpos.z);
                    vertex0[1] = MtVector3(aabb0.minpos.x, aabb0.minpos.y, aabb0.maxpos.z);
                    vertex0[2] = MtVector3(aabb0.minpos.x, aabb0.maxpos.y, aabb0.maxpos.z);
                    vertex0[3] = MtVector3(aabb0.minpos.x, aabb0.maxpos.y, aabb0.minpos.z);
                    vertex1[0] = MtVector3(aabb1.maxpos.x, aabb1.minpos.y, aabb1.minpos.z);
                    vertex1[1] = MtVector3(aabb1.maxpos.x, aabb1.minpos.y, aabb1.maxpos.z);
                    vertex1[2] = MtVector3(aabb1.maxpos.x, aabb1.maxpos.y, aabb1.maxpos.z);
                    vertex1[3] = MtVector3(aabb1.maxpos.x, aabb1.maxpos.y, aabb1.minpos.z);
                    break;
                case 1:
                    vertex0[0] = MtVector3(aabb0.minpos.x, aabb0.minpos.y, aabb0.minpos.z);
                    vertex0[1] = MtVector3(aabb0.minpos.x, aabb0.minpos.y, aabb0.maxpos.z);
                    vertex0[2] = MtVector3(aabb0.maxpos.x, aabb0.minpos.y, aabb0.maxpos.z);
                    vertex0[3] = MtVector3(aabb0.maxpos.x, aabb0.minpos.y, aabb0.minpos.z);
                    vertex1[0] = MtVector3(aabb1.minpos.x, aabb1.maxpos.y, aabb1.minpos.z);
                    vertex1[1] = MtVector3(aabb1.minpos.x, aabb1.maxpos.y, aabb1.maxpos.z);
                    vertex1[2] = MtVector3(aabb1.maxpos.x, aabb1.maxpos.y, aabb1.maxpos.z);
                    vertex1[3] = MtVector3(aabb1.maxpos.x, aabb1.maxpos.y, aabb1.minpos.z);
                    break;
                case 2:
                    vertex0[0] = MtVector3(aabb0.minpos.x, aabb0.minpos.y, aabb0.minpos.z);
                    vertex0[1] = MtVector3(aabb0.maxpos.x, aabb0.minpos.y, aabb0.minpos.z);
                    vertex0[2] = MtVector3(aabb0.maxpos.x, aabb0.maxpos.y, aabb0.minpos.z);
                    vertex0[3] = MtVector3(aabb0.minpos.x, aabb0.maxpos.y, aabb0.minpos.z);
                    vertex1[0] = MtVector3(aabb1.minpos.x, aabb1.maxpos.y, aabb1.maxpos.z);
                    vertex1[1] = MtVector3(aabb1.maxpos.x, aabb1.maxpos.y, aabb1.maxpos.z);
                    vertex1[2] = MtVector3(aabb1.maxpos.x, aabb1.minpos.y, aabb1.maxpos.z);
                    vertex1[3] = MtVector3(aabb1.minpos.x, aabb1.minpos.y, aabb1.maxpos.z);
                    break;
                }
            }
        }
        if (!FlgOutputHitPos) {
            if (pAABBContact0 != nullptr) {
                pAABBContact0->initialize(MtVector3::Zero, hnormal, depth, 0.0f, true);
            }
            if (pAABBContact1 != nullptr) {
                pAABBContact1->initialize(MtVector3::Zero, -hnormal, depth, 0.0f, true);
            }
            return true;
        }
        bool FlgFoundHitPos = false;
        MtVector3 hpos0, hpos1;
        for (u32 i = 0; i < 4; i++) {
            if (intersect(vertex0[i], aabb1)) {
                hpos0 = vertex0[i];
                hpos1 = vertex0[i] + hnormal * depth;
                FlgFoundHitPos = true;
                break;
            }
            if (intersect(vertex1[i], aabb0)) {
                hpos0 = vertex1[i] - hnormal * depth;
                hpos1 = vertex1[i];
                FlgFoundHitPos = true;
                break;
            }
        }
        if (!FlgFoundHitPos) {
            for (u32 i = 0; i < 4; i++) {
                MtVector3 NearPos;
                bool FlgFoundNearPos = false;
                if (AxisIndex == 0) {
                    FlgFoundNearPos = !(vertex0[i].y < aabb1.minpos.y || vertex0[i].y > aabb1.maxpos.y || vertex0[i].z < aabb1.minpos.z || vertex0[i].z > aabb1.maxpos.z);
                } else if (AxisIndex == 1) {
                    FlgFoundNearPos = !(vertex0[i].x < aabb1.minpos.x || vertex0[i].x > aabb1.maxpos.x || vertex0[i].z < aabb1.minpos.z || vertex0[i].z > aabb1.maxpos.z);
                } else {
                    FlgFoundNearPos = !(vertex0[i].x < aabb1.minpos.x || vertex0[i].x > aabb1.maxpos.x || vertex0[i].y < aabb1.minpos.y || vertex0[i].y > aabb1.maxpos.y);
                }
                if (FlgFoundNearPos) {
                    hpos0 = NearPos;
                    hpos1 = NearPos + hnormal * depth;
                }
            }
        }
        if (pAABBContact0 != nullptr) {
            pAABBContact0->initialize(hpos0, hnormal, depth, 0.0f, true);
        }
        if (pAABBContact1 != nullptr) {
            pAABBContact1->initialize(hpos1, -hnormal, depth, 0.0f, true);
        }
        return true;
    }
    if (!FlgCheckNoHitResult) {
        return false;
    }
    u32 HitAxisCode = 0;
    const u32 HIT_X = 1;
    const u32 HIT_Y = 2;
    const u32 HIT_Z = 4;
    if (aabb0.minpos[0] <= aabb1.maxpos[0] && aabb1.minpos[0] <= aabb0.maxpos[0]) {
        HitAxisCode |= HIT_X;
    }
    if (aabb0.minpos[1] <= aabb1.maxpos[1] && aabb1.minpos[1] <= aabb0.maxpos[1]) {
        HitAxisCode |= HIT_Y;
    }
    if (aabb0.minpos[2] <= aabb1.maxpos[2] && aabb1.minpos[2] <= aabb0.maxpos[2]) {
        HitAxisCode |= HIT_Z;
    }
    switch (HitAxisCode) {
    case HIT_X | HIT_Y:
    case HIT_X | HIT_Z:
    case HIT_Y | HIT_Z: {
        u32 VidShiftNum;
        u32 HitAxisIndex;
        switch (HitAxisCode) {
        case HIT_X | HIT_Y: HitAxisIndex = 2; VidShiftNum = 4; break;
        case HIT_X | HIT_Z: HitAxisIndex = 1; VidShiftNum = 2; break;
        case HIT_Y | HIT_Z: HitAxisIndex = 0; VidShiftNum = 0; break;
        }
        MtVector3 npos0, npos1, hnormal;
        f32 distance;
        u32 vid0, vid1;
        const MtVector3 diffMaxMinA = diffMaxMin.abs();
        const MtVector3 diffMinMaxA = diffMinMax.abs();
        if (diffMaxMinA[HitAxisIndex] < diffMinMaxA[HitAxisIndex]) {
            hnormal = axisP[HitAxisIndex];
            distance = diffMaxMinA[HitAxisIndex];
            vid0 = 2 << VidShiftNum;
            vid1 = 1 << VidShiftNum;
        } else {
            hnormal = -axisP[HitAxisIndex];
            distance = diffMinMaxA[HitAxisIndex];
            vid0 = 1 << VidShiftNum;
            vid1 = 2 << VidShiftNum;
        }
        if (!FlgOutputHitPos) {
            if (pAABBContact0 != nullptr) {
                pAABBContact0->initialize(MtVector3::Zero, hnormal, distance, 0.0f, true);
            }
            if (pAABBContact1 != nullptr) {
                pAABBContact1->initialize(MtVector3::Zero, -hnormal, distance, 0.0f, true);
            }
            return false;
        }
        MtVector3 vertex0[4];
        MtVector3 vertex1[4];
        aabb0.getSurfaceVertex(vertex0[0], vertex0[1], vertex0[2], vertex0[3], vid0);
        bool FlgFoundNearPos = false;
        for (u32 i = 0; i < 4; i++) {
            switch (HitAxisIndex) {
            case 0:
                if (!(vertex0[i].y < aabb1.minpos.y || vertex0[i].y > aabb1.maxpos.y || vertex0[i].z > aabb1.maxpos.z || vertex0[i].z < aabb1.minpos.z)) {
                    npos0 = vertex0[i];
                    FlgFoundNearPos = true;
                }
                break;
            case 1:
                if (!(vertex0[i].x < aabb1.minpos.x || vertex0[i].x > aabb1.maxpos.x || vertex0[i].z > aabb1.maxpos.z || vertex0[i].z < aabb1.minpos.z)) {
                    npos0 = vertex0[i];
                    FlgFoundNearPos = true;
                }
                break;
            case 2:
                if (!(vertex0[i].x < aabb1.minpos.x || vertex0[i].x > aabb1.maxpos.x || vertex0[i].y > aabb1.maxpos.y || vertex0[i].y < aabb1.minpos.y)) {
                    npos0 = vertex0[i];
                    FlgFoundNearPos = true;
                }
                break;
            }
            if (FlgFoundNearPos) {
                npos1 = npos0 + hnormal * distance;
                break;
            }
        }
        if (!FlgFoundNearPos) {
            FlgFoundNearPos = false;
            aabb1.getSurfaceVertex(vertex1[0], vertex1[1], vertex1[2], vertex1[3], vid1);
            for (u32 i = 0; i < 4; i++) {
                switch (HitAxisIndex) {
                case 0:
                    if (!(vertex1[i].y < aabb0.minpos.y || vertex1[i].y > aabb0.maxpos.y || vertex1[i].z > aabb0.maxpos.z || vertex1[i].z < aabb0.minpos.z)) {
                        npos1 = vertex1[i];
                        FlgFoundNearPos = true;
                    }
                    break;
                case 1:
                    if (!(vertex1[i].x < aabb0.minpos.x || vertex1[i].x > aabb0.maxpos.x || vertex1[i].z > aabb0.maxpos.z || vertex1[i].z < aabb0.minpos.z)) {
                        npos1 = vertex1[i];
                        FlgFoundNearPos = true;
                    }
                    break;
                case 2:
                    if (!(vertex1[i].x < aabb0.minpos.x || vertex1[i].x > aabb0.maxpos.x || vertex1[i].y > aabb0.maxpos.y || vertex1[i].y < aabb0.minpos.y)) {
                        npos1 = vertex1[i];
                        FlgFoundNearPos = true;
                    }
                    break;
                }
                if (FlgFoundNearPos) {
                    npos0 = npos1 - hnormal * distance;
                    break;
                }
            }
            if (!FlgFoundNearPos) {
                const f32 distancerSq = distance * distance;
                const MtLineSegment edge0_0[2] = {MtLineSegment(vertex0[0], vertex0[1]), MtLineSegment(vertex0[2], vertex0[3])};
                const MtLineSegment edge1_0[2] = {MtLineSegment(vertex1[0], vertex1[3]), MtLineSegment(vertex1[1], vertex1[2])};
                for (u32 i = 0; i < 2; i++) {
                    f32 t0, t1;
                    const f32 distSq = sqrDistance(edge0_0[i], edge1_0[i], &t0, &t1, 0.001f);
                    if (__builtin_fabsf(distancerSq - distSq) < 1.1920929e-07f) {
                        npos0 = edge0_0[i].getPos(t0);
                        FlgFoundNearPos = true;
                        break;
                    }
                }
                if (!FlgFoundNearPos) {
                    const MtLineSegment edge0_1[2] = {MtLineSegment(vertex0[0], vertex0[3]), MtLineSegment(vertex0[1], vertex0[2])};
                    const MtLineSegment edge1_1[2] = {MtLineSegment(vertex1[0], vertex1[1]), MtLineSegment(vertex1[2], vertex1[3])};
                    for (u32 i = 0; i < 2; i++) {
                        f32 t0, t1;
                        const f32 distSq = sqrDistance(edge0_1[i], edge1_1[i], &t0, &t1, 0.001f);
                        if (__builtin_fabsf(distancerSq - distSq) < 1.1920929e-07f) {
                            npos0 = edge0_1[i].getPos(t0);
                            break;
                        }
                    }
                }
                npos1 = npos0 + hnormal * distance;
            }
        }
        if (pAABBContact0 != nullptr) {
            pAABBContact0->initialize(npos0, hnormal, distance, 0.0f, false);
        }
        if (pAABBContact1 != nullptr) {
            pAABBContact1->initialize(npos1, -hnormal, distance, 0.0f, false);
        }
        break;
    }
    case HIT_X:
    case HIT_Y:
    case HIT_Z: {
        const MtVector3 aabb1Center = aabb1.getCenter();
        const MtVector3 toCenter01 = aabb1Center - aabb0Center;
        u32 vid0 = 0;
        u32 vid1 = 0;
        switch (HitAxisCode) {
        case HIT_X:
            if (toCenter01.y < 0.0f) {
                vid0 |= MtCollisionUtil::AABB_Y_MIN_BIT;
                vid1 |= MtCollisionUtil::AABB_Y_MAX_BIT;
            } else {
                vid0 |= MtCollisionUtil::AABB_Y_MAX_BIT;
                vid1 |= MtCollisionUtil::AABB_Y_MIN_BIT;
            }
            if (toCenter01.z < 0.0f) {
                vid0 |= MtCollisionUtil::AABB_Z_MIN_BIT;
                vid1 |= MtCollisionUtil::AABB_Z_MAX_BIT;
            } else {
                vid0 |= MtCollisionUtil::AABB_Z_MAX_BIT;
                vid1 |= MtCollisionUtil::AABB_Z_MIN_BIT;
            }
            break;
        case HIT_Y:
            if (toCenter01.x < 0.0f) {
                vid0 |= MtCollisionUtil::AABB_X_MIN_BIT;
                vid1 |= MtCollisionUtil::AABB_X_MAX_BIT;
            } else {
                vid0 |= MtCollisionUtil::AABB_X_MAX_BIT;
                vid1 |= MtCollisionUtil::AABB_X_MIN_BIT;
            }
            if (toCenter01.z < 0.0f) {
                vid0 |= MtCollisionUtil::AABB_Z_MIN_BIT;
                vid1 |= MtCollisionUtil::AABB_Z_MAX_BIT;
            } else {
                vid0 |= MtCollisionUtil::AABB_Z_MAX_BIT;
                vid1 |= MtCollisionUtil::AABB_Z_MIN_BIT;
            }
            break;
        case HIT_Z:
            if (toCenter01.x < 0.0f) {
                vid0 |= MtCollisionUtil::AABB_X_MIN_BIT;
                vid1 |= MtCollisionUtil::AABB_X_MAX_BIT;
            } else {
                vid0 |= MtCollisionUtil::AABB_X_MAX_BIT;
                vid1 |= MtCollisionUtil::AABB_X_MIN_BIT;
            }
            if (toCenter01.y < 0.0f) {
                vid0 |= MtCollisionUtil::AABB_Y_MIN_BIT;
                vid1 |= MtCollisionUtil::AABB_Y_MAX_BIT;
            } else {
                vid0 |= MtCollisionUtil::AABB_Y_MAX_BIT;
                vid1 |= MtCollisionUtil::AABB_Y_MIN_BIT;
            }
            break;
        }
        MtLineSegment edge0, edge1;
        aabb0.getEdge(edge0.p0, edge0.p1, vid0);
        aabb1.getEdge(edge1.p0, edge1.p1, vid1);
        MtVector3 npos0;
        MtVector3 npos1;
        const bool FlgDegeneracy0 = edge0.isDegeneracy(1.1920929e-07f);
        const bool FlgDegeneracy1 = edge1.isDegeneracy(1.1920929e-07f);
        if (FlgDegeneracy0) {
            npos0 = edge0.p0;
            npos1 = edge0.p1;
        } else {
            f32 t0, t1;
            sqrDistance(edge0, edge1, &t0, &t1, 0.001f);
            npos0 = edge0.getPos(t0);
            npos1 = edge1.getPos(t1);
        }
        const MtVector3 hnormal = npos1 - npos0;
        const MtVector3 hnormalN = hnormal.normalize();
        const f32 distance = hnormal.length();
        if (!FlgOutputHitPos) {
            if (pAABBContact0 != nullptr) {
                pAABBContact0->initialize(MtVector3::Zero, hnormalN, distance, 0.0f, false);
            }
            if (pAABBContact1 != nullptr) {
                pAABBContact1->initialize(MtVector3::Zero, -hnormalN, distance, 0.0f, false);
            }
        } else {
            if (pAABBContact0 != nullptr) {
                pAABBContact0->initialize(npos0, hnormalN, distance, 0.0f, false);
            }
            if (pAABBContact1 != nullptr) {
                pAABBContact1->initialize(npos1, -hnormalN, distance, 0.0f, false);
            }
        }
        break;
    }
    default: {
        const MtVector3 aabb1Center = aabb1.getCenter();
        const MtVector3 toCenter01 = aabb1Center - aabb0Center;
        const MtVector3 npos0 = aabb0.getSupport(toCenter01);
        const MtVector3 npos1 = aabb1.getSupport(-toCenter01);
        const MtVector3 hnormal = npos1 - npos0;
        const MtVector3 hnormalN = hnormal.normalize();
        const f32 distance = hnormal.length();
        if (!FlgOutputHitPos) {
            if (pAABBContact0 != nullptr) {
                pAABBContact0->initialize(MtVector3::Zero, hnormalN, distance, 0.0f, false);
            }
            if (pAABBContact1 != nullptr) {
                pAABBContact1->initialize(MtVector3::Zero, -hnormalN, distance, 0.0f, false);
            }
        } else {
            if (pAABBContact0 != nullptr) {
                pAABBContact0->initialize(npos0, hnormalN, distance, 0.0f, false);
            }
            if (pAABBContact1 != nullptr) {
                pAABBContact1->initialize(npos1, -hnormalN, distance, 0.0f, false);
            }
        }
        break;
    }
    }
    return false;
}

bool MtCollision::closest(const MtAABB& aabb, const MtCapsule& cap, MtContact* pAABBContact, MtContact* pCapsuleContact) {
    if ((cap.p1 - cap.p0).lengthSq() < 0.001f) {
        const MtSphere s = cap.getSpherePoint0();
        return closest(s, aabb, pCapsuleContact, pAABBContact);
    }
    MtContact contactAABB, contactCapsule;
    const MtLineSegment& CapsuleAxis = cap.getAxisFast();
    closest(aabb, CapsuleAxis, &contactAABB, static_cast<f32*>(nullptr));
    const bool FlgHit = contactAABB.distance < cap.r;
    const f32 UseDistance = contactAABB.distance - cap.r;
    if (pAABBContact != nullptr) {
        pAABBContact->initialize(contactAABB.pos, contactAABB.normal, UseDistance, 0.0f, FlgHit);
    }
    if (pCapsuleContact != nullptr) {
        pCapsuleContact->initialize(contactAABB.pos + contactAABB.normal * UseDistance, -contactAABB.normal, UseDistance, 0.0f, FlgHit);
    }
    return FlgHit;
}

bool MtCollision::closest(const MtAABB& aabb, const MtOBB& obb, MtContact* pAABBContact, MtContact* pObbContact) {
    MtOBB aabbOBB;
    aabb.convertOBB(aabbOBB);
    return closest(aabbOBB, obb, pAABBContact, pObbContact);
}

bool MtCollision::closest(const MtOBB& obb1, const MtOBB& obb2, MtContact* obb1_closest, MtContact* obb2_closest) {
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

bool MtCollision::closest(const MtAABB& aabb, const MtPlane& plane, MtContact* pAABBContact, MtContact* pPlaneContact, bool FlgForceNoHit) {
    const MtVector3& planeNormal = plane.getNormalFast();
    const MtVector3 planeNormalM = planeNormal * MtVector3::NegativeOne;
    const MtVector3 sposFront = aabb.getSupportConst(planeNormal);
    const MtVector3 sposBack = aabb.getSupportConst(planeNormalM);
    const f32 distFront = sposFront.innerProduct(planeNormal) + plane.dist;
    const f32 distBack = sposBack.innerProduct(planeNormal) + plane.dist;
    if (!FlgForceNoHit && ((distFront > 0.0f && distBack < 0.0f) || (distFront < 0.0f && distBack > 0.0f))) {
        const f32 distFrontA = __builtin_fabsf(distFront);
        const f32 distBackA = __builtin_fabsf(distBack);
        if (distFrontA < distBackA) {
            const MtVector3& nposAABB = sposFront;
            const f32 dist = distFront;
            const MtVector3 nposPlane = nposAABB - planeNormal * dist;
            if (pAABBContact != nullptr) {
                pAABBContact->initialize(nposAABB, planeNormal, -dist, 0.0f, true);
            }
            if (pPlaneContact != nullptr) {
                pPlaneContact->initialize(nposPlane, -planeNormal, -dist, 0.0f, true);
            }
        } else {
            const MtVector3& nposAABB = sposBack;
            const f32 dist = distBack;
            const MtVector3 nposPlane = nposAABB - planeNormal * dist;
            if (pAABBContact != nullptr) {
                pAABBContact->initialize(nposAABB, -planeNormal, dist, 0.0f, true);
            }
            if (pPlaneContact != nullptr) {
                pPlaneContact->initialize(nposPlane, planeNormal, dist, 0.0f, true);
            }
        }
        return true;
    }
    if (distFront > 0.0f) {
        const MtVector3& nposAABB = sposBack;
        const f32 dist = distBack;
        const MtVector3 nposPlane = nposAABB - planeNormal * dist;
        if (pAABBContact != nullptr) {
            pAABBContact->initialize(nposAABB, -planeNormal, dist, 0.0f, false);
        }
        if (pPlaneContact != nullptr) {
            pPlaneContact->initialize(nposPlane, planeNormal, dist, 0.0f, false);
        }
    } else {
        const MtVector3& nposAABB = sposFront;
        const f32 dist = distFront;
        const MtVector3 nposPlane = nposAABB - planeNormal * dist;
        if (pAABBContact != nullptr) {
            pAABBContact->initialize(nposAABB, planeNormal, -dist, 0.0f, false);
        }
        if (pPlaneContact != nullptr) {
            pPlaneContact->initialize(nposPlane, -planeNormal, -dist, 0.0f, false);
        }
    }
    return false;
}

bool MtCollision::closest(const MtAABB& aabb, const MtPlaneXZ& planeXZ, MtContact* pAABBContact, MtContact* pPlaneContact) {
    f32 v0_9 = MtVector3::AxisY.x;
    f32 v0_8 = MtVector3::AxisY.y;
    f32 v0_7 = MtVector3::AxisY.z;
    f32 v0_2 = aabb.minpos.x;
    f32 v0_6 = aabb.minpos.y;
    f32 v0_3 = aabb.maxpos.y;
    f32 v0_1 = aabb.minpos.z;
    f32 v1_4;
    f32 v1_5;
    if ((v0_3 + planeXZ.dist) > 0.0f) {
        if (0.0f > (v0_6 + planeXZ.dist)) {
            v1_4 = v0_6 + planeXZ.dist;
            v1_5 = v0_3 + planeXZ.dist;
            goto region_d89c0f;
        }
    }
    f32 v0_4;
    v0_4 = v0_6 + planeXZ.dist;
    f32 v0_5;
    v0_5 = v0_3 + planeXZ.dist;
    if (0.0f > v0_5) {
        if (v0_4 > 0.0f) {
            v1_4 = v0_4;
            v1_5 = v0_5;
            goto region_d89c0f;
        }
    }
    f32 v8_6;
    if (v0_5 > 0.0f) {
        if (pAABBContact != nullptr) {
            pAABBContact->pos.x = v0_2;
            pAABBContact->pos.y = v0_6;
            pAABBContact->pos.z = v0_1;
            pAABBContact->pos.pad_ = 0.0f;
            pAABBContact->normal.x = -v0_9;
            pAABBContact->normal.y = -v0_8;
            pAABBContact->normal.z = -v0_7;
            pAABBContact->normal.pad_ = 0.0f;
            pAABBContact->distance = v0_4;
            pAABBContact->toi = 0.0f;
            pAABBContact->bFind = false;
        }
        if (pPlaneContact == nullptr) {
            return false;
        } else {
            pPlaneContact->pos.x = v0_2 - (v0_4 * v0_9);
            pPlaneContact->pos.y = v0_6 - (v0_4 * v0_8);
            pPlaneContact->pos.z = v0_1 - (v0_4 * v0_7);
            pPlaneContact->pos.pad_ = 0.0f;
            pPlaneContact->normal.x = MtVector3::AxisY.x;
            pPlaneContact->normal.y = MtVector3::AxisY.y;
            pPlaneContact->normal.z = MtVector3::AxisY.z;
            v8_6 = v0_4;
        }
    } else {
        if (pAABBContact != nullptr) {
            pAABBContact->pos.x = v0_2;
            pAABBContact->pos.y = v0_3;
            pAABBContact->pos.z = v0_1;
            pAABBContact->pos.pad_ = 0.0f;
            pAABBContact->normal.x = MtVector3::AxisY.x;
            pAABBContact->normal.y = MtVector3::AxisY.y;
            pAABBContact->normal.z = MtVector3::AxisY.z;
            pAABBContact->normal.pad_ = 0.0f;
            pAABBContact->distance = -v0_5;
            pAABBContact->toi = 0.0f;
            pAABBContact->bFind = false;
        }
        if (pPlaneContact == nullptr) {
            return false;
        } else {
            const f32 t5 = MtVector3::AxisY.x;
            const f32 t6 = MtVector3::AxisY.y;
            const f32 t7 = MtVector3::AxisY.z;
            pPlaneContact->pos.x = v0_2 - (v0_5 * v0_9);
            pPlaneContact->pos.y = v0_3 - (v0_5 * v0_8);
            pPlaneContact->pos.z = v0_1 - (v0_5 * v0_7);
            pPlaneContact->pos.pad_ = 0.0f;
            pPlaneContact->normal.x = -t5;
            pPlaneContact->normal.y = -t6;
            pPlaneContact->normal.z = -t7;
            v8_6 = -v0_5;
        }
    }
    pPlaneContact->normal.pad_ = 0.0f;
    pPlaneContact->distance = v8_6;
    pPlaneContact->toi = 0.0f;
    pPlaneContact->bFind = false;
    return false;
    region_d89c0f:;
    bool b4_0;
    f32 v4_6;
    if (__builtin_fabsf(v1_4) > __builtin_fabsf(v1_5)) {
        if (pAABBContact != nullptr) {
            pAABBContact->pos.x = v0_2;
            pAABBContact->pos.y = v0_3;
            pAABBContact->pos.z = v0_1;
            pAABBContact->pos.pad_ = 0.0f;
            pAABBContact->normal.x = MtVector3::AxisY.x;
            pAABBContact->normal.y = MtVector3::AxisY.y;
            pAABBContact->normal.z = MtVector3::AxisY.z;
            pAABBContact->normal.pad_ = 0.0f;
            pAABBContact->distance = -v1_5;
            pAABBContact->toi = 0.0f;
            pAABBContact->bFind = true;
        }
        if (pPlaneContact == nullptr) {
            return true;
        } else {
            const f32 t1 = MtVector3::AxisY.x;
            const f32 t2 = MtVector3::AxisY.y;
            const f32 t3 = MtVector3::AxisY.z;
            pPlaneContact->pos.x = v0_2 - (v1_5 * v0_9);
            pPlaneContact->pos.y = v0_3 - (v1_5 * v0_8);
            pPlaneContact->pos.z = v0_1 - (v1_5 * v0_7);
            pPlaneContact->pos.pad_ = 0.0f;
            pPlaneContact->normal.x = -t1;
            pPlaneContact->normal.y = -t2;
            pPlaneContact->normal.z = -t3;
            b4_0 = true;
            v4_6 = -v1_5;
        }
    } else {
        if (pAABBContact != nullptr) {
            pAABBContact->pos.x = v0_2;
            pAABBContact->pos.y = v0_6;
            pAABBContact->pos.z = v0_1;
            pAABBContact->pos.pad_ = 0.0f;
            pAABBContact->normal.x = -v0_9;
            pAABBContact->normal.y = -v0_8;
            pAABBContact->normal.z = -v0_7;
            pAABBContact->normal.pad_ = 0.0f;
            pAABBContact->distance = v1_4;
            pAABBContact->toi = 0.0f;
            pAABBContact->bFind = true;
        }
        if (pPlaneContact == nullptr) {
            return true;
        } else {
            pPlaneContact->pos.x = v0_2 - (v1_4 * v0_9);
            pPlaneContact->pos.y = v0_6 - (v1_4 * v0_8);
            pPlaneContact->pos.z = v0_1 - (v1_4 * v0_7);
            pPlaneContact->pos.pad_ = 0.0f;
            pPlaneContact->normal.x = MtVector3::AxisY.x;
            pPlaneContact->normal.y = MtVector3::AxisY.y;
            pPlaneContact->normal.z = MtVector3::AxisY.z;
            b4_0 = true;
            v4_6 = v1_4;
        }
    }
    pPlaneContact->normal.pad_ = 0.0f;
    pPlaneContact->distance = v4_6;
    pPlaneContact->toi = 0.0f;
    pPlaneContact->bFind = true;
    return b4_0;
}

bool MtCollision::closest(const MtOBB& obb, const MtVector3& pos, MtContact* pOBBContact) {
    const MtVector3& extent = obb.extent;
    const MtAABB lobb(-extent, extent);
    const MtMatrix invrot = obb.coord.inverse();
    const MtVector3 lpos = pos.transform(invrot);
    const bool hit = closest(lobb, lpos, pOBBContact);
    if (pOBBContact != nullptr) {
        const MtVector3 wpos = pOBBContact->pos.transform(obb.coord);
        const MtVector3 wnormal = pOBBContact->normal.transformNormal(obb.coord);
        pOBBContact->pos = wpos;
        pOBBContact->normal = wnormal.normalize();
    }
    return hit;
}

bool MtCollision::closest(const MtOBB& obb, const MtLine& line, MtContact* pOBBContact, f32* pLine_t) {
    const MtVector3& extent = obb.extent;
    const MtAABB lobb(-extent, extent);
    const MtMatrix invrot = obb.coord.inverse();
    const MtVector3 from = line.from.transform(invrot);
    const MtVector3 dir = line.dir.transformNormal(invrot);
    const MtLine lline(from, dir);
    const bool hit = closest(lobb, lline, pOBBContact, pLine_t);
    if (pOBBContact != nullptr) {
        const MtVector3 wpos = pOBBContact->pos.transform(obb.coord);
        const MtVector3 wnormal = pOBBContact->normal.transformNormal(obb.coord);
        pOBBContact->pos = wpos;
        pOBBContact->normal = wnormal.normalize();
    }
    return hit;
}

bool MtCollision::closest(const MtOBB& obb, const MtRay& ray, MtContact* pOBBContact, f32* pLine_t) {
    const MtVector3& extent = obb.extent;
    const MtAABB lobb(-extent, extent);
    const MtMatrix invrot = obb.coord.inverse();
    const MtVector3 from = ray.from.transform(invrot);
    const MtVector3 dir = ray.dir.transformNormal(invrot);
    const MtRay lray(from, dir);
    const bool hit = closest(lobb, lray, pOBBContact, pLine_t);
    if (pOBBContact != nullptr) {
        const MtVector3 wpos = pOBBContact->pos.transform(obb.coord);
        const MtVector3 wnormal = pOBBContact->normal.transformNormal(obb.coord);
        pOBBContact->pos = wpos;
        pOBBContact->normal = wnormal.normalize();
    }
    return hit;
}

bool MtCollision::closest(const MtOBB& obb, const MtLineSegment& ls, MtContact* pOBBContact, f32* pLine_t) {
    const MtVector3& extent = obb.extent;
    const MtAABB lobb(-extent, extent);
    const MtMatrix invrot = obb.coord.inverse();
    const MtVector3 p0 = ls.p0.transform(invrot);
    const MtVector3 p1 = ls.p1.transform(invrot);
    const MtLineSegment lls(p0, p1);
    const bool hit = closest(lobb, lls, pOBBContact, pLine_t);
    if (pOBBContact != nullptr) {
        const MtVector3 wpos = pOBBContact->pos.transform(obb.coord);
        const MtVector3 wnormal = pOBBContact->normal.transformNormal(obb.coord);
        pOBBContact->pos = wpos;
        pOBBContact->normal = wnormal.normalize();
    }
    return hit;
}

bool MtCollision::closest(const MtOBB& obb, const MtSphere& sphere, MtContact* pOBBContact, MtContact* pSphereContact) {
    const MtVector3& extent = obb.extent;
    const MtAABB lobb(-extent, extent);
    const MtMatrix invrot = obb.coord.inverse();
    const MtVector3 lpos = sphere.getPosFast().transform(invrot);
    const MtSphere lsphere(lpos, sphere.r);
    const bool hit = closest(lsphere, lobb, pSphereContact, pOBBContact);
    if (pOBBContact != nullptr) {
        const MtVector3 wpos = pOBBContact->pos.transform(obb.coord);
        const MtVector3 wnormal = pOBBContact->normal.transformNormal(obb.coord);
        pOBBContact->pos = wpos;
        pOBBContact->normal = wnormal.normalize();
    }
    if (pSphereContact != nullptr) {
        const MtVector3 wpos = pSphereContact->pos.transform(obb.coord);
        const MtVector3 wnormal = pSphereContact->normal.transformNormal(obb.coord);
        pSphereContact->pos = wpos;
        pSphereContact->normal = wnormal.normalize();
    }
    return hit;
}

bool MtCollision::closest(const MtOBB& obb, const MtCapsule& cap, MtContact* pOBBContact, MtContact* pCapsuleContact) {
    const MtVector3 extent = obb.extent;
    const MtAABB lobb(-extent, extent);
    const MtMatrix invrot = obb.coord.inverse();
    const MtVector3 lpos0 = cap.p0.transform(invrot);
    const MtVector3 lpos1 = cap.p1.transform(invrot);
    const MtCapsule lcapsule(lpos0, lpos1, cap.r);
    const bool hit = closest(lobb, lcapsule, pOBBContact, pCapsuleContact);
    if (pOBBContact != nullptr) {
        const MtVector3 wpos = pOBBContact->pos.transform(obb.coord);
        const MtVector3 wnormal = pOBBContact->normal.transformNormal(obb.coord);
        pOBBContact->pos = wpos;
        pOBBContact->normal = wnormal.normalize();
    }
    if (pCapsuleContact != nullptr) {
        const MtVector3 wpos = pCapsuleContact->pos.transform(obb.coord);
        const MtVector3 wnormal = pCapsuleContact->normal.transformNormal(obb.coord);
        pCapsuleContact->pos = wpos;
        pCapsuleContact->normal = wnormal.normalize();
    }
    return hit;
}

__attribute__((weak)) bool MtCollision::closestCore(const MtOBB& obb1, const MtOBB& obb2, MtContact& contact1, MtContact& contact2, bool FlgNoHitEnd, bool FlgEnableOutput) {
    DDON_STUB("MtCollision::closestCore")
    return {};
}

bool MtCollision::closest(const MtOBB& obb, const MtPlane& plane, MtContact* pOBBContact, MtContact* pPlaneContact) {
    const MtVector3& planeNormal = plane.getNormalFast();
    const MtVector3 planeNormalM = planeNormal * MtVector3::NegativeOne;
    const MtVector3 sposFront = obb.getSupport(planeNormal);
    const MtVector3 sposBack = obb.getSupportConst(planeNormalM);
    const f32 distFront = distance(plane, sposFront);
    const f32 distBack = distance(plane, sposBack);
    if ((distFront > 0.0f && distBack < 0.0f) || (distFront < 0.0f && distBack > 0.0f)) {
        const f32 distFrontA = fabsf(distFront);
        const f32 distBackA = fabsf(distBack);
        if (distFrontA < distBackA) {
            const MtVector3& nposOBB = sposFront;
            const f32 dist = distFront;
            const MtVector3 nposPlane = nposOBB - planeNormal * dist;
            if (pOBBContact != nullptr) {
                pOBBContact->initialize(nposOBB, planeNormal, -dist, 0.0f, true);
            }
            if (pPlaneContact != nullptr) {
                pPlaneContact->initialize(nposPlane, -planeNormal, -dist, 0.0f, true);
            }
        } else {
            const MtVector3& nposOBB = sposBack;
            const f32 dist = distBack;
            const MtVector3 nposPlane = nposOBB - planeNormal * dist;
            if (pOBBContact != nullptr) {
                pOBBContact->initialize(nposOBB, -planeNormal, dist, 0.0f, true);
            }
            if (pPlaneContact != nullptr) {
                pPlaneContact->initialize(nposPlane, planeNormal, dist, 0.0f, true);
            }
        }
        return true;
    }
    if (distFront > 0.0f) {
        const MtVector3& nposOBB = sposBack;
        const f32 dist = distBack;
        const MtVector3 nposPlane = nposOBB - planeNormal * dist;
        if (pOBBContact != nullptr) {
            pOBBContact->initialize(nposOBB, -planeNormal, dist, 0.0f, false);
        }
        if (pPlaneContact != nullptr) {
            pPlaneContact->initialize(nposPlane, planeNormal, dist, 0.0f, false);
        }
    } else {
        const MtVector3& nposOBB = sposFront;
        const f32 dist = distFront;
        const MtVector3 nposPlane = nposOBB - planeNormal * dist;
        if (pOBBContact != nullptr) {
            pOBBContact->initialize(nposOBB, planeNormal, -dist, 0.0f, false);
        }
        if (pPlaneContact != nullptr) {
            pPlaneContact->initialize(nposPlane, -planeNormal, -dist, 0.0f, false);
        }
    }
    return false;
}

bool MtCollision::closest(const MtOBB& obb, const MtPlaneXZ& planeXZ, MtContact* pOBBContact, MtContact* pPlaneContact) {
    const MtVector3& planeNormal = MtVector3::AxisY;
    const MtVector3 planeNormalM = planeNormal * MtVector3::NegativeOne;
    const MtVector3 sposFront = obb.getSupport(planeNormal);
    const MtVector3 sposBack = obb.getSupportConst(planeNormalM);
    const f32 distFront = sposFront.y + planeXZ.dist;
    const f32 distBack = sposBack.y + planeXZ.dist;
    if ((distFront > 0.0f && distBack < 0.0f) || (distFront < 0.0f && distBack > 0.0f)) {
        const f32 distFrontA = __builtin_fabsf(distFront);
        const f32 distBackA = __builtin_fabsf(distBack);
        if (distFrontA < distBackA) {
            const MtVector3& nposOBB = sposFront;
            const f32 dist = distFront;
            const MtVector3 nposPlane = nposOBB - planeNormal * dist;
            if (pOBBContact != nullptr) {
                pOBBContact->initialize(nposOBB, planeNormal, -dist, 0.0f, true);
            }
            if (pPlaneContact != nullptr) {
                pPlaneContact->initialize(nposPlane, -planeNormal, -dist, 0.0f, true);
            }
        } else {
            const MtVector3& nposOBB = sposBack;
            const f32 dist = distBack;
            const MtVector3 nposPlane = nposOBB - planeNormal * dist;
            if (pOBBContact != nullptr) {
                pOBBContact->initialize(nposOBB, -planeNormal, dist, 0.0f, true);
            }
            if (pPlaneContact != nullptr) {
                pPlaneContact->initialize(nposPlane, planeNormal, dist, 0.0f, true);
            }
        }
        return true;
    }
    if (distFront > 0.0f) {
        const MtVector3& nposOBB = sposBack;
        const f32 dist = distBack;
        const MtVector3 nposPlane = nposOBB - planeNormal * dist;
        if (pOBBContact != nullptr) {
            pOBBContact->initialize(nposOBB, -planeNormal, dist, 0.0f, false);
        }
        if (pPlaneContact != nullptr) {
            pPlaneContact->initialize(nposPlane, planeNormal, dist, 0.0f, false);
        }
    } else {
        const MtVector3& nposOBB = sposFront;
        const f32 dist = distFront;
        const MtVector3 nposPlane = nposOBB - planeNormal * dist;
        if (pOBBContact != nullptr) {
            pOBBContact->initialize(nposOBB, planeNormal, -dist, 0.0f, false);
        }
        if (pPlaneContact != nullptr) {
            pPlaneContact->initialize(nposPlane, -planeNormal, -dist, 0.0f, false);
        }
    }
    return false;
}

bool MtCollision::closest(const MtPlane& plane, const MtVector3& pos, MtContact* pPlaneContact) {
    const MtVector3& planeNormal = plane.getNormalFast();
    const f32 distance = pos.innerProduct(planeNormal) + plane.dist;
    const f32 distanceA = __builtin_fabsf(distance);
    const bool hit = distanceA < 0.001f;
    if (pPlaneContact != nullptr) {
        if (distance > 0.0f) {
            pPlaneContact->initialize(pos - planeNormal * distance, planeNormal, distance, 0.0f, hit);
        } else {
            pPlaneContact->initialize(pos - planeNormal * distance, -planeNormal, distanceA, 0.0f, hit);
        }
    }
    return hit;
}

bool MtCollision::closestExpansion(const MtPlane& plane, const MtLineSegment& ls, f32& dist0, f32& dist1, MtContact* pPlaneContact, f32* pLine_t, bool FlgLegacyMode) {
    const MtVector3& PlaneNormal = plane.getNormalFast();
    const MtVector3 dir = ls.p1 - ls.p0;
    const f32 dirLen = dir.length();
    const MtVector3 dirN = dir * (1.0f / dirLen);
    bool hit = false;
    MtContact contact;
    f32 t = 0.0f;
    const f32 dot = PlaneNormal.innerProduct(dirN);
    const f32 ls_len = dir.innerProduct(dirN);
    const f32 dotA = __builtin_fabsf(dot);
    const f32 dot2 = dir.innerProduct(PlaneNormal);
    dist0 = ls.p0.innerProduct(PlaneNormal) + plane.dist;
    dist1 = ls.p1.innerProduct(PlaneNormal) + plane.dist;
    if (dotA < 0.001f) {
        const f32 dist0A = __builtin_fabsf(dist0);
        if (dist0A < 0.001f) {
            if (pLine_t != nullptr) {
                *pLine_t = 0.0f;
            }
            if (pPlaneContact != nullptr) {
                pPlaneContact->initialize(ls.p0, PlaneNormal, 0.0f, 0.0f, true);
            }
            return true;
        }
        const MtVector3 nposPlane = ls.p0 - PlaneNormal * dist0;
        const bool cmpDist0 = dist0 >= 0.0f;
        const MtVector3 n = cmpDist0 ? PlaneNormal : -PlaneNormal;
        const f32 distA = __builtin_fabsf(dist0);
        contact.initialize(nposPlane, n, distA, 0.0f, false);
    } else if (!FlgLegacyMode && dist0 < 0.0f && dist1 > 0.0f) {
        const f32 dist0A = -dist0;
        if (dist0A > dist1) {
            closest(plane, ls.p1, &contact);
            t = ls_len;
        } else {
            closest(plane, ls.p0, &contact);
            t = 0.0f;
        }
        contact.normal = -contact.normal;
        contact.distance = -contact.distance;
        hit = true;
    } else if (!FlgLegacyMode && dist0 > 0.0f && dist1 < 0.0f) {
        const f32 dist1A = -dist1;
        if (dist1A > dist0) {
            closest(plane, ls.p0, &contact);
            t = 0.0f;
        } else {
            closest(plane, ls.p1, &contact);
            t = ls_len;
        }
        contact.normal = -contact.normal;
        contact.distance = -contact.distance;
        hit = true;
    } else {
        t = -(dist0 / dot2);
        if (t < 0.0f) {
            const MtVector3 nposPlane = ls.p0 - PlaneNormal * dist0;
            const bool cmpDist0 = dist0 >= 0.0f;
            const MtVector3 n = cmpDist0 ? PlaneNormal : -PlaneNormal;
            const f32 distA = __builtin_fabsf(dist0);
            contact.initialize(nposPlane, n, distA, 0.0f, false);
            t = 0.0f;
        } else if (t > 1.0f) {
            const MtVector3 nposPlane = ls.p1 - PlaneNormal * dist1;
            const bool cmpDist1 = dist1 >= 0.0f;
            const MtVector3 n = cmpDist1 ? PlaneNormal : -PlaneNormal;
            const f32 distA = __builtin_fabsf(dist1);
            contact.initialize(nposPlane, n, distA, 0.0f, false);
            t = ls_len;
        } else {
            const MtVector3 nposPlane = ls.p0 + dir * t;
            const f32 distMin = std::min(dist0, dist1);
            contact.initialize(nposPlane, PlaneNormal, distMin, 0.0f, true);
            hit = true;
            t *= dirLen;
        }
    }
    if (pLine_t != nullptr) {
        *pLine_t = t;
    }
    if (pPlaneContact != nullptr) {
        pPlaneContact->initialize(contact.pos, contact.normal, contact.distance, 0.0f, hit);
    }
    return hit;
}

bool MtCollision::closest(const MtTriangle& tri, const MtVector3& pos, MtContact* pTriangleContact) {
    const MtPlane plane(tri.p0, tri.p1, tri.p2);
    const u32 vid = getCoGIdFast(tri, pos);
    bool hit = false;
    MtContact cont;
    f32 distSq;
    switch (vid) {
    case MtCollisionUtil::TRI_VORONOI_EDGE01: {
        MtLineSegment ls;
        f32 t = 0.0f;
        ls.p0 = tri.p0;
        ls.p1 = tri.p1;
        distSq = sqrDistance(ls, pos, &t);
        const MtVector3 cross_pos = ls.getPos(t);
        if (distSq < 0.001f) {
            cont.pos = cross_pos;
            cont.normal = plane.getNormalFast();
            cont.distance = 0.0f;
        } else {
            cont.pos = cross_pos;
            cont.normal = pos - cross_pos;
            cont.normal = cont.normal.normalizeFast();
            cont.distance = sqrtf(distSq);
        }
        break;
    }
    case MtCollisionUtil::TRI_VORONOI_EDGE12: {
        MtLineSegment ls;
        f32 t = 0.0f;
        ls.p0 = tri.p1;
        ls.p1 = tri.p2;
        distSq = sqrDistance(ls, pos, &t);
        const MtVector3 cross_pos = ls.getPos(t);
        if (distSq < 0.001f) {
            hit = true;
            cont.pos = cross_pos;
            cont.normal = plane.getNormalFast();
            cont.distance = 0.0f;
        } else {
            cont.pos = cross_pos;
            cont.normal = pos - cross_pos;
            cont.normal = cont.normal.normalizeFast();
            cont.distance = sqrtf(distSq);
        }
        break;
    }
    case MtCollisionUtil::TRI_VORONOI_EDGE20: {
        MtLineSegment ls;
        f32 t = 0.0f;
        ls.p0 = tri.p2;
        ls.p1 = tri.p0;
        distSq = sqrDistance(ls, pos, &t);
        const MtVector3 cross_pos = ls.getPos(t);
        if (distSq < 0.001f) {
            hit = true;
            cont.pos = cross_pos;
            cont.normal = plane.getNormalFast();
            cont.distance = 0.0f;
        } else {
            cont.pos = cross_pos;
            cont.normal = pos - cross_pos;
            cont.normal = cont.normal.normalizeFast();
            cont.distance = sqrtf(distSq);
        }
        break;
    }
    case MtCollisionUtil::TRI_VORONOI_V0: {
        const MtVector3 vec = pos - tri.p0;
        distSq = vec.lengthSq();
        if (distSq < 0.001f) {
            hit = true;
            cont.pos = tri.p0;
            cont.normal = plane.getNormalFast();
            cont.distance = 0.0f;
        } else {
            cont.pos = tri.p0;
            cont.normal = vec.normalizeFast();
            cont.distance = sqrtf(distSq);
        }
        break;
    }
    case MtCollisionUtil::TRI_VORONOI_V1: {
        const MtVector3 vec = pos - tri.p1;
        distSq = vec.lengthSq();
        if (distSq < 0.001f) {
            hit = true;
            cont.pos = tri.p1;
            cont.normal = plane.getNormalFast();
            cont.distance = 0.0f;
        } else {
            cont.pos = tri.p1;
            cont.normal = vec.normalizeFast();
            cont.distance = sqrtf(distSq);
        }
        break;
    }
    case MtCollisionUtil::TRI_VORONOI_V2: {
        const MtVector3 vec = pos - tri.p2;
        distSq = vec.lengthSq();
        if (distSq < 0.001f) {
            hit = true;
            cont.pos = tri.p2;
            cont.normal = plane.getNormalFast();
            cont.distance = 0.0f;
        } else {
            cont.pos = tri.p2;
            cont.normal = vec.normalizeFast();
            cont.distance = sqrtf(distSq);
        }
        break;
    }
    case MtCollisionUtil::TRI_VORONOI_INTERNAL: {
        const f32 dist = distance(plane, pos);
        if (__builtin_fabsf(dist) < 0.001f) {
            hit = true;
            cont.pos = pos;
            cont.normal = plane.getNormalFast();
            cont.distance = 0.0f;
        } else {
            cont.pos = pos - plane.getNormalFast() * dist;
            cont.normal = plane.getNormalFast();
            cont.distance = __builtin_fabsf(dist);
            if (dist < 0.0f) {
                cont.normal = -cont.normal;
            }
        }
        break;
    }
    }
    if (pTriangleContact != nullptr) {
        pTriangleContact->initialize(cont);
    }
    return hit;
}

bool MtCollision::closest(const MtTriangle& tri, const MtLine& line, MtContact* pTriangleContact, f32* pLine_t) {
    const MtPlane triPlane(tri.p0, tri.p1, tri.p2);
    MtContact contact;
    f32 toi;
    const bool ret = find(line, triPlane, &toi, &contact, nullptr);
    if (!ret) {
        if (pLine_t != nullptr) {
            *pLine_t = 0.0f;
        }
        return closest(tri, line.from, pTriangleContact);
    }
    f32 u, v, w;
    const u32 vid = getCoGId(tri, contact.pos, &u, &v, &w);
    if (pLine_t != nullptr) {
        *pLine_t = toi;
    }
    if (pTriangleContact != nullptr) {
        switch (vid) {
        case 0: {
            MtLineSegment NearEdge;
            MtVector3 AnotherPos;
            tri.getNearestEdgeFromUVW(NearEdge, AnotherPos, 0, u, v, w);
            MtVector3 NearestVec;
            MtVector3 NearestPos;
            f32 NearestLen;
            const f32 distSq = sqrDistance(NearEdge, contact.pos, NearestVec, NearestPos, NearestLen);
            const MtVector3 NearestVecN = NearestVec.normalize();
            const MtVector3 NearestVecNM = NearestVecN * MtVector3::NegativeOne;
            pTriangleContact->initialize(NearestPos, NearestVecNM, -sqrtf(distSq), 0.0f, true);
            break;
        }
        case 1:
        case 2:
        case 4: {
            MtLineSegment edgeLS;
            f32 Line_t;
            f32 edge_t;
            tri.getEdgeFromVID(edgeLS, vid);
            sqrDistance(edgeLS, line, &edge_t, &Line_t, 0.001f);
            const MtVector3 nposLine = line.getPos(Line_t);
            const MtVector3 nposEdge = edgeLS.getPos(edge_t);
            const MtVector3 normal = nposEdge - nposLine;
            const MtVector3 normalN = normal.normalize();
            const f32 normalLen = normal.length();
            pTriangleContact->initialize(nposLine, normalN, normalLen, 0.0f, false);
            break;
        }
        case 3:
        case 5:
        case 6: {
            MtVector3 nposEdge;
            f32 Line_t;
            tri.getVertexFromVID(nposEdge, vid);
            sqrDistance(line, nposEdge, &Line_t);
            const MtVector3 nposLine = line.getPos(Line_t);
            const MtVector3 normal = nposEdge - nposLine;
            const MtVector3 normalN = normal.normalize();
            const f32 normalLen = normal.length();
            pTriangleContact->initialize(nposLine, normalN, normalLen, 0.0f, false);
            break;
        }
        }
    }
    return vid == 0;
}

bool MtCollision::closest(const MtTriangle& tri, const MtRay& ray, MtContact* pTriangleContact, f32* pRay_t) {
    const MtPlane triPlane(tri.p0, tri.p1, tri.p2);
    MtContact contact;
    f32 toi;
    const bool ret = find(ray, triPlane, &toi, &contact, nullptr);
    if (!ret) {
        if (pRay_t != nullptr) {
            *pRay_t = 0.0f;
        }
        return closest(tri, ray.from, pTriangleContact);
    }
    f32 u, v, w;
    const u32 vid = getCoGId(tri, contact.pos, &u, &v, &w);
    if (pRay_t != nullptr) {
        *pRay_t = toi;
    }
    if (pTriangleContact != nullptr) {
        switch (vid) {
        case 0: {
            MtLineSegment NearEdge;
            MtVector3 AnotherPos;
            tri.getNearestEdgeFromUVW(NearEdge, AnotherPos, 0, u, v, w);
            MtVector3 NearestVec;
            MtVector3 NearestPos;
            f32 NearestLen;
            const f32 distSq = sqrDistance(NearEdge, contact.pos, NearestVec, NearestPos, NearestLen);
            if (distSq > toi * toi) {
                pTriangleContact->initialize(contact.pos, ray.dir, -toi, 0.0f, true);
            } else {
                const MtVector3 NearestVecN = NearestVec.normalize();
                const MtVector3 NearestVecNM = NearestVecN * MtVector3::NegativeOne;
                pTriangleContact->initialize(NearestPos, NearestVecNM, -sqrtf(distSq), 0.0f, true);
            }
            break;
        }
        case 1:
        case 2:
        case 4: {
            MtLineSegment edgeLS;
            f32 ray_t;
            f32 edge_t;
            tri.getEdgeFromVID(edgeLS, vid);
            sqrDistance(ray, edgeLS, &ray_t, &edge_t, 0.001f);
            const MtVector3 nposRay = ray.getPos(ray_t);
            const MtVector3 nposEdge = edgeLS.getPos(edge_t);
            const MtVector3 normal = nposEdge - nposRay;
            const MtVector3 normalN = normal.normalize();
            const f32 normalLen = normal.length();
            pTriangleContact->initialize(nposRay, normalN, normalLen, 0.0f, false);
            break;
        }
        case 3:
        case 5:
        case 6: {
            MtVector3 nposEdge;
            f32 ray_t;
            tri.getVertexFromVID(nposEdge, vid);
            sqrDistance(ray, nposEdge, &ray_t);
            const MtVector3 nposRay = ray.getPos(ray_t);
            const MtVector3 normal = nposEdge - nposRay;
            const MtVector3 normalN = normal.normalize();
            const f32 normalLen = normal.length();
            pTriangleContact->initialize(nposRay, normalN, normalLen, 0.0f, false);
            break;
        }
        }
    }
    return vid == 0;
}

bool MtCollision::closest(const MtTriangle& tri, const MtLineSegment& ls, MtContact* pTriangleContact, f32* pLine_t) {
    f32 dist0, dist1;
    MtVector3 triNormal;
    return closestExpansion(tri, ls, triNormal, dist0, dist1, pTriangleContact, pLine_t, false);
}

bool MtCollision::closestExpansion(const MtTriangle& tri, const MtLineSegment& ls, MtVector3& triNormalOut, f32& dist0, f32& dist1, MtContact* pTriangleContact, f32* pLine_t, bool FlgAntiZeroNormalEnable) {
    const MtVector3 ls_dir = ls.p1 - ls.p0;
    const MtVector3 ls_dirN = ls_dir.normalizeFast();
    const MtPlane triPlane(tri.p0, tri.p1, tri.p2);
    const MtVector3& triNormal = triPlane.getNormalFast();
    MtContact contactTriPlaneLS;
    triNormalOut = triNormal;
    dist0 = triNormal.innerProduct(ls.p0) + triPlane.dist;
    dist1 = triNormal.innerProduct(ls.p1) + triPlane.dist;
    const f32 dot = ls_dirN.innerProduct(triNormal);
    const f32 dist0A = fabsf(dist0);
    const f32 dist1A = fabsf(dist1);
    const f32 dotA = fabsf(dot);
    const f32 distAMin = dist1A < dist0A ? dist1A : dist0A;
    if (dotA < 0.001f && distAMin < 0.001f) {
        return closestExpansionCoreTriVsLS_CaseFlat(tri, ls, triNormal, dist0, dist1, pTriangleContact, pLine_t, FlgAntiZeroNormalEnable);
    }
    if (intersect(tri, ls)) {
        return closestExpansionCoreTriVsLS_CaseHit(tri, ls, triNormal, dist0, dist1, pTriangleContact, pLine_t, FlgAntiZeroNormalEnable);
    }
    closestExpansionCoreTriVsLS_CaseDefault(tri, ls, triNormal, dist0, dist1, pTriangleContact, pLine_t, FlgAntiZeroNormalEnable);
    return false;
}

bool MtCollision::closest(const MtTriangle& tri, const MtSphere& s, MtContact* pTriangleContact, MtContact* pSphereContact) {
    MtContact contact0;
    MtContact contact1;
    closest(tri, s.getPosFast(), &contact0);
    contact0.distance -= s.r;
    contact1.normal = -contact0.normal;
    contact1.pos = s.getPosFast() - contact0.normal * s.r;
    contact1.distance = contact0.distance;
    contact1.bFind = contact0.distance < 0.001f;
    contact0.bFind = contact1.bFind;
    if (pTriangleContact != nullptr) {
        *pTriangleContact = contact0;
    }
    if (pSphereContact != nullptr) {
        *pSphereContact = contact1;
    }
    return contact1.bFind;
}

bool MtCollision::closest(const MtTriangle& tri, const MtCapsule& capsule, MtContact* pTriangleContact, MtContact* pCapsuleContact) {
    MtContact TriangleContactL;
    MtContact CapsuleContactL;
    const MtLineSegment CapsuleAxis(capsule.p0, capsule.p1);
    const MtVector3 CapsuleAxisDir = CapsuleAxis.p1 - CapsuleAxis.p0;
    MtVector3 CapsuleAxisDirLen4;
    MtVector3 CapsuleAxisLenDirR4;
    MtVector3 CapsuleAxisDirLenSq4;
    MtVector3 CapsuleAxisDirN;
    CapsuleAxisDirLenSq4.x = CapsuleAxisDirLenSq4.y = CapsuleAxisDirLenSq4.z = CapsuleAxisDir.x * CapsuleAxisDir.x + CapsuleAxisDir.y * CapsuleAxisDir.y + CapsuleAxisDir.z * CapsuleAxisDir.z;
    CapsuleAxisDirLen4.x = CapsuleAxisDirLen4.y = CapsuleAxisDirLen4.z = CapsuleAxisDir.length();
    CapsuleAxisLenDirR4.x = CapsuleAxisLenDirR4.y = CapsuleAxisLenDirR4.z = 1.0f / CapsuleAxisDirLen4.x;
    CapsuleAxisDirN = CapsuleAxisDir * CapsuleAxisLenDirR4;
    const MtVector3 epsilon4(1.1920929e-07f);
    const MtVector3 CapsuleR4(capsule.r);
    f32 t;
    f32 dist0;
    f32 dist1;
    MtVector3 triNormal;
    closestExpansion(tri, CapsuleAxis, triNormal, dist0, dist1, &TriangleContactL, &t, true);
    const MtVector3 t4(t);
    const bool FlgHit = TriangleContactL.distance < capsule.r;
    TriangleContactL.distance -= capsule.r;
    TriangleContactL.bFind = FlgHit;
    const MtVector3 nposCapsuleAxis = CapsuleAxisDirN * t4 + capsule.p0;
    CapsuleContactL.pos = nposCapsuleAxis - TriangleContactL.normal * CapsuleR4;
    CapsuleContactL.normal = -TriangleContactL.normal;
    CapsuleContactL.distance = TriangleContactL.distance;
    CapsuleContactL.bFind = FlgHit;
    if (pTriangleContact != nullptr) {
        *pTriangleContact = TriangleContactL;
    }
    if (pCapsuleContact != nullptr) {
        *pCapsuleContact = CapsuleContactL;
    }
    return FlgHit;
}

bool MtCollision::closest(const MtTriangle& triangle, const MtAABB& aabb, MtContact* pTriangleContact, MtContact* pAABBContact) {
    const MtVector3 aabbSize = aabb.getSize();
    const MtVector3 aabbExtentP = aabbSize * 0.5f;
    const MtVector3 aabbExtentM = -aabbExtentP;
    const MtPlane triPlane(triangle.p0, triangle.p1, triangle.p2);
    const MtVector3& triNormal = triPlane.getNormalFast();
    const MtVector3 triEdgeVec[3] = {triangle.p1 - triangle.p0, triangle.p2 - triangle.p1, triangle.p0 - triangle.p2};
    f32 depthNow;
    const MtVector3 aabbCenter = aabb.getCenter();
    const MtAABB aabbL(aabbExtentM, aabbExtentP);
    const MtTriangle triangleL = triangle - aabbCenter;
    bool FlgDirectionPlus;
    static const u32 CALC_DOT_AXIS[3][2] = {{0, 2}, {0, 1}, {1, 2}};
    f32 depthMax_XYZ = -3.40282347e+38f;
    MtVector3 SeparateAxis_XYZ(-3.40282347e+38f, -3.40282347e+38f, -3.40282347e+38f);
    for (u32 i = 0; i < 3; i++) {
        const MtVector3 SeparateAxis(0.0f, -triEdgeVec[i].z, triEdgeVec[i].y);
        MtVector3 SeparateAxisN = SeparateAxis.normalize();
        if (SeparateAxisN.lengthSq() < 1.1920929e-07f) {
            continue;
        }
        if (SeparateAxisN.innerProduct(triNormal) > 0.0f) {
            SeparateAxisN = -SeparateAxisN;
        }
        const f32 dot0 = SeparateAxisN.innerProduct((&triangleL.p0)[CALC_DOT_AXIS[i][0]]);
        const f32 dot1 = SeparateAxisN.innerProduct((&triangleL.p0)[CALC_DOT_AXIS[i][1]]);
        const f32 aabbMax = __builtin_fabsf(SeparateAxisN.y) * aabbExtentP.y + __builtin_fabsf(SeparateAxisN.z) * aabbExtentP.z;
        const f32 aabbMin = -aabbMax;
        const f32 triMin = std::min(dot0, dot1);
        const f32 triMax = std::max(dot0, dot1);
        switch (closestSeparateAxis(triMin, triMax, aabbMin, aabbMax, depthNow, FlgDirectionPlus)) {
        case 0: return closestCoreTriVsAABBForOutside(triangle, aabb, pTriangleContact, pAABBContact);
        case 2: continue;
        }
        if (depthNow >= depthMax_XYZ) {
            depthMax_XYZ = depthNow;
            SeparateAxis_XYZ = FlgDirectionPlus ? SeparateAxisN : SeparateAxisN * MtVector3::NegativeOne;
        }
    }
    for (u32 i = 0; i < 3; i++) {
        const MtVector3 SeparateAxis(triEdgeVec[i].z, 0.0f, -triEdgeVec[i].x);
        MtVector3 SeparateAxisN = SeparateAxis.normalize();
        if (SeparateAxisN.lengthSq() < 1.1920929e-07f) {
            continue;
        }
        if (SeparateAxisN.innerProduct(triNormal) > 0.0f) {
            SeparateAxisN = -SeparateAxisN;
        }
        const f32 dot0 = SeparateAxisN.innerProduct((&triangleL.p0)[CALC_DOT_AXIS[i][0]]);
        const f32 dot1 = SeparateAxisN.innerProduct((&triangleL.p0)[CALC_DOT_AXIS[i][1]]);
        const f32 aabbMax = __builtin_fabsf(SeparateAxisN.x) * aabbExtentP.x + __builtin_fabsf(SeparateAxisN.z) * aabbExtentP.z;
        const f32 aabbMin = -aabbMax;
        const f32 triMin = std::min(dot0, dot1);
        const f32 triMax = std::max(dot0, dot1);
        switch (closestSeparateAxis(triMin, triMax, aabbMin, aabbMax, depthNow, FlgDirectionPlus)) {
        case 0: return closestCoreTriVsAABBForOutside(triangle, aabb, pTriangleContact, pAABBContact);
        case 2: continue;
        }
        if (depthNow >= depthMax_XYZ) {
            depthMax_XYZ = depthNow;
            SeparateAxis_XYZ = FlgDirectionPlus ? SeparateAxisN : SeparateAxisN * MtVector3::NegativeOne;
        }
    }
    for (u32 i = 0; i < 3; i++) {
        const MtVector3 SeparateAxis(-triEdgeVec[i].y, triEdgeVec[i].x, 0.0f);
        MtVector3 SeparateAxisN = SeparateAxis.normalize();
        if (SeparateAxisN.lengthSq() < 1.1920929e-07f) {
            continue;
        }
        if (SeparateAxisN.innerProduct(triNormal) > 0.0f) {
            SeparateAxisN *= MtVector3::NegativeOne;
        }
        const f32 dot0 = SeparateAxisN.innerProduct((&triangleL.p0)[CALC_DOT_AXIS[i][0]]);
        const f32 dot1 = SeparateAxisN.innerProduct((&triangleL.p0)[CALC_DOT_AXIS[i][1]]);
        const f32 aabbMax = __builtin_fabsf(SeparateAxisN.x) * aabbExtentP.x + __builtin_fabsf(SeparateAxisN.y) * aabbExtentP.y;
        const f32 aabbMin = -aabbMax;
        const f32 triMin = std::min(dot0, dot1);
        const f32 triMax = std::max(dot0, dot1);
        switch (closestSeparateAxis(triMin, triMax, aabbMin, aabbMax, depthNow, FlgDirectionPlus)) {
        case 0: return closestCoreTriVsAABBForOutside(triangle, aabb, pTriangleContact, pAABBContact);
        case 2: continue;
        }
        if (depthNow >= depthMax_XYZ) {
            depthMax_XYZ = depthNow;
            SeparateAxis_XYZ = FlgDirectionPlus ? SeparateAxisN : SeparateAxisN * MtVector3::NegativeOne;
        }
    }
    MtContact contact_AABB_XYZ;
    MtAABB triangleAABB;
    triangle.getBoundingAABB(triangleAABB);
    if (!closest(triangleAABB, aabb, &contact_AABB_XYZ, nullptr, true, true)) {
        return closestCoreTriVsAABBForOutside(triangle, aabb, pTriangleContact, pAABBContact);
    }
    MtContact contact_TriNormal;
    if (!closest(aabb, triPlane, nullptr, &contact_TriNormal, false)) {
        return closestCoreTriVsAABBForOutside(triangle, aabb, pTriangleContact, pAABBContact);
    }
    f32 depthMax = depthMax_XYZ;
    MtVector3 SeparateAxis = SeparateAxis_XYZ;
    if (contact_AABB_XYZ.distance > depthMax) {
        depthMax = contact_AABB_XYZ.distance;
        SeparateAxis = contact_AABB_XYZ.normal;
    }
    if (contact_TriNormal.distance > depthMax) {
        depthMax = contact_TriNormal.distance;
        SeparateAxis = contact_TriNormal.normal;
    }
    const MtVector3 PushVector = SeparateAxis * (depthMax * 1.1f);
    const MtTriangle trianglePushed = triangle + PushVector;
    MtContact contactPushedTri, contactPushedAABB;
    closestCoreTriVsAABBForOutside(trianglePushed, aabb, &contactPushedTri, &contactPushedAABB);
    const MtVector3 hposTri = contactPushedTri.pos - PushVector;
    const MtVector3& hposAABB = contactPushedAABB.pos;
    const MtVector3 normal = hposAABB - hposTri;
    const MtVector3 normalN = normal.normalize();
    const f32 normalLen = normal.length();
    if (pTriangleContact != nullptr) {
        pTriangleContact->initialize(hposTri, -normalN, -normalLen, 0.0f, true);
    }
    if (pAABBContact != nullptr) {
        pAABBContact->initialize(hposAABB, normalN, -normalLen, 0.0f, true);
    }
    return true;
}

bool MtCollision::closestCoreTriVsAABBForOutside(const MtTriangle& tri, const MtAABB& aabb, MtContact* pTriangleContact, MtContact* pAABBContact) {
    const MtPlane triPlane(tri.p0, tri.p1, tri.p2);
    MtContact contactTriagnle, contactPlane, contactAABB;
    closest(aabb, triPlane, &contactAABB, &contactPlane, false);
    const u32 vid = getCoGIdFast(tri, contactPlane.pos);
    switch (vid) {
    case MtCollisionUtil::TRI_VORONOI_INTERNAL:
        contactTriagnle = contactPlane;
        break;
    case MtCollisionUtil::TRI_VORONOI_EDGE01:
    case MtCollisionUtil::TRI_VORONOI_EDGE12:
    case MtCollisionUtil::TRI_VORONOI_EDGE20: {
        MtLineSegment triEdge;
        f32 t;
        tri.getEdgeFromVID(triEdge, vid);
        closest(aabb, triEdge, &contactAABB, &t);
        contactTriagnle.initialize(triEdge.getPos(t), contactAABB.normal * MtVector3::NegativeOne, contactAABB.distance, contactAABB.toi, contactAABB.bFind);
        break;
    }
    case MtCollisionUtil::TRI_VORONOI_V0:
    case MtCollisionUtil::TRI_VORONOI_V1:
    case MtCollisionUtil::TRI_VORONOI_V2: {
        MtVector3 nposTri;
        tri.getVertexFromVID(nposTri, vid);
        closest(aabb, nposTri, &contactAABB);
        contactTriagnle.initialize(nposTri, contactAABB.normal * MtVector3::NegativeOne, contactAABB.distance, contactAABB.toi, contactAABB.bFind);
        break;
    }
    }
    const bool FlgHit = contactTriagnle.distance == 0.0f;
    if (pTriangleContact) {
        pTriangleContact->initialize(contactTriagnle.pos, contactTriagnle.normal, contactTriagnle.distance, contactTriagnle.toi, FlgHit);
    }
    if (pAABBContact) {
        pAABBContact->initialize(contactAABB.pos, contactAABB.normal, contactAABB.distance, contactAABB.toi, FlgHit);
    }
    return FlgHit;
}

bool MtCollision::closest(const MtTriangle& triangle, const MtOBB& obb, MtContact* pTriangleContact, MtContact* pOBBContact) {
    const MtMatrix& ObbMatrix = obb.getMatrix();
    const MtMatrix ObbMatrixI = ObbMatrix.inverse();
    const MtTriangle triangleL(
        triangle.p0.transform(ObbMatrixI),
        triangle.p1.transform(ObbMatrixI),
        triangle.p2.transform(ObbMatrixI));
    const MtAABB obbL(-obb.getExtent(), obb.getExtent());
    const bool ret = MtCollision::closest(triangleL, obbL, pTriangleContact, pOBBContact);
    if (pTriangleContact != nullptr) {
        pTriangleContact->pos = pTriangleContact->pos.transform(ObbMatrix);
        pTriangleContact->normal = pTriangleContact->normal.transformNormal(ObbMatrix);
    }
    if (pOBBContact != nullptr) {
        pOBBContact->pos = pOBBContact->pos.transform(ObbMatrix);
        pOBBContact->normal = pOBBContact->normal.transformNormal(ObbMatrix);
    }
    return ret;
}

__attribute__((weak)) bool MtCollision::closestExpansionCoreTriVsLS_CaseFlat(const MtTriangle& tri, const MtLineSegment& ls, const MtVector3& triNormal, f32& dist0, f32& dist1, MtContact* pTriangleContact, f32* pLine_t, bool FlgAntiZeroNormalEnable) {
    const MtVector3 ls_dir = ls.getDirNoNormalize();
    const MtVector3 ls_dirN = ls_dir.normalizeFast();
    alignas(16) MtCollisionUtil::MtVectorU4 result;
    getCoGId2(result, tri, ls.p0, ls.p1);
    const u32 vid0 = result.getElem(0);
    const u32 vid1 = result.getElem(1);
    if (vid0 == 0) {
        if (pTriangleContact != nullptr) {
            pTriangleContact->initialize(ls.p0, triNormal, 0.0f, 0.0f, true);
        }
        if (pLine_t != nullptr) {
            *pLine_t = 0.0f;
        }
        return true;
    }
    if (vid1 == 0) {
        if (pTriangleContact != nullptr) {
            pTriangleContact->initialize(ls.p1, triNormal, 0.0f, 0.0f, true);
        }
        if (pLine_t != nullptr) {
            *pLine_t = 0.0f;
        }
        return true;
    }
    MtLineSegment aEdges[3] = {
        MtLineSegment(tri.p0, tri.p1),
        MtLineSegment(tri.p1, tri.p2),
        MtLineSegment(tri.p2, tri.p0),
    };
    f32 NearestDistanceSq = 3.40282347e+38f;
    u32 NearestEdgeIndex = 0;
    f32 NearestLS_s = 0.0f;
    f32 NearestEdge_t = 0.0f;
    for (u32 i = 0; i < 3; i++) {
        f32 s, t;
        const f32 NowDistanceSq = sqrDistance(ls, aEdges[i], &s, &t, 0.001f);
        if (NowDistanceSq >= NearestDistanceSq) {
            continue;
        }
        NearestDistanceSq = NowDistanceSq;
        NearestEdgeIndex = i;
        NearestLS_s = s;
        NearestEdge_t = t;
    }
    if (pLine_t != nullptr) {
        *pLine_t = NearestLS_s;
    }
    if (pTriangleContact != nullptr) {
        const MtVector3 nposEdge = aEdges[NearestEdgeIndex].getPos(NearestEdge_t);
        const bool FlgHit = NearestDistanceSq < 0.001f;
        MtVector3 normal;
        f32 distance;
        if (FlgHit) {
            normal = -ls_dirN;
            distance = 0.0f;
        } else {
            const MtVector3 nposLS = ls.getPos(NearestLS_s);
            const MtVector3 diff = nposLS - nposEdge;
            normal = diff.normalizeFast();
            distance = sqrtf(NearestDistanceSq);
        }
        pTriangleContact->initialize(nposEdge, normal, distance, 0.0f, FlgHit);
    }
    return false;
}

bool MtCollision::closestExpansionCoreTriVsLS_CaseHit(const MtTriangle& tri, const MtLineSegment& ls, const MtVector3& triNormal, f32& dist0, f32& dist1, MtContact* pTriangleContact, f32* pLine_t, bool FlgAntiZeroNormalEnable) {
    const MtPlane triPlane(triNormal, tri.p0);
    MtContact contactLS;
    f32 FindTriPlaneLS_t = 0.0f;
    find(ls, triPlane, &FindTriPlaneLS_t, &contactLS, nullptr);
    f32 u;
    f32 v;
    f32 w;
    const u32 vid = getCoGId(tri, contactLS.pos, &u, &v, &w);
    if (vid == MtCollisionUtil::TRI_VORONOI_INTERNAL) {
        MtLineSegment edge;
        MtVector3 AnotherPos;
        tri.getNearestEdgeFromUVW(edge, AnotherPos, vid, u, v, w);
        f32 toiPt = 0.0f;
        const f32 distSqEdge = sqrDistance(edge, contactLS.pos, &toiPt);
        if (FlgAntiZeroNormalEnable && distSqEdge < 1.1920929e-07f) {
            if (pTriangleContact != nullptr) {
                f32 toiAnotherPos = 0.0f;
                const MtLine edgeLine(edge.p0, edge.p1);
                sqrDistance(edgeLine, AnotherPos, &toiAnotherPos);
                const MtVector3 nposEdgeAnothrePos = edge.getPos(toiAnotherPos);
                const MtVector3 normal = nposEdgeAnothrePos - AnotherPos;
                const MtVector3 normalN = normal.normalizeFast();
                pTriangleContact->initialize(contactLS.pos, normalN, 0.0f, 0.0f, true);
            }
            if (pLine_t != nullptr) {
                *pLine_t = FindTriPlaneLS_t;
            }
            return true;
        }
        MtContact contactTriPlaneLSClosest;
        f32 ClosestTriPlaneLS_t = 0.0f;
        closest(ls, triPlane, &ClosestTriPlaneLS_t, &contactTriPlaneLSClosest, false);
        const f32 distSq = contactTriPlaneLSClosest.distance * contactTriPlaneLSClosest.distance;
        const MtVector3 PlaneProjectLsPt0 = ls.p0 + triNormal * dist0;
        const MtVector3 PlaneProjectLsPt1 = ls.p1 + triNormal * dist1;
        const u32 vid_Outline[2] = {getCoGIdFast(tri, PlaneProjectLsPt0), getCoGIdFast(tri, PlaneProjectLsPt1)};
        f32 NearestDistSq = distSqEdge;
        MtVector3 nposLS = contactLS.pos;
        MtVector3 nposTri = edge.getPos(toiPt);
        f32 nposEdgeT = FindTriPlaneLS_t;
        for (u32 i = 0; i < 2; i++) {
            switch (vid_Outline[i]) {
            case MtCollisionUtil::TRI_VORONOI_EDGE01:
            case MtCollisionUtil::TRI_VORONOI_EDGE20:
            case MtCollisionUtil::TRI_VORONOI_EDGE12: {
                MtLineSegment edgeLS;
                f32 ls_t;
                f32 edge_t;
                tri.getEdgeFromVID(edgeLS, vid_Outline[i]);
                const f32 distSqNow = sqrDistance(ls, edgeLS, &ls_t, &edge_t, 0.001f);
                if (distSqNow < NearestDistSq) {
                    NearestDistSq = distSqNow;
                    nposEdgeT = ls_t;
                    nposLS = ls.getPos(ls_t);
                    nposTri = edgeLS.getPos(edge_t);
                }
                break;
            }
            case MtCollisionUtil::TRI_VORONOI_V0:
            case MtCollisionUtil::TRI_VORONOI_V1:
            case MtCollisionUtil::TRI_VORONOI_V2: {
                MtVector3 nposEdge2;
                f32 ls_t;
                tri.getVertexFromVID(nposEdge2, vid_Outline[i]);
                const f32 distSqNow = sqrDistance(ls, nposEdge2, &ls_t);
                if (distSqNow < NearestDistSq) {
                    NearestDistSq = distSqNow;
                    nposEdgeT = ls_t;
                    nposLS = ls.getPos(ls_t);
                    nposTri = nposEdge2;
                }
                break;
            }
            default:
                break;
            }
        }
        if (distSq < NearestDistSq) {
            if (pTriangleContact != nullptr) {
                *pTriangleContact = contactTriPlaneLSClosest;
            }
            if (pLine_t != nullptr) {
                *pLine_t = ClosestTriPlaneLS_t;
            }
        } else {
            if (pTriangleContact != nullptr) {
                const MtVector3 normal = nposTri - nposLS;
                const f32 dist = __builtin_sqrtf(NearestDistSq);
                pTriangleContact->initialize(nposTri, normal.normalize(), -dist, 0.0f, true);
            }
            if (pLine_t != nullptr) {
                *pLine_t = nposEdgeT;
            }
        }
        return true;
    }
    MtLineSegment edgeLS;
    MtVector3 npos;
    f32 distSq;
    f32 s = 0.0f;
    f32 t = 0.0f;
    switch (vid) {
    case MtCollisionUtil::TRI_VORONOI_EDGE01:
        edgeLS.initialize(tri.p0, tri.p1);
        distSq = sqrDistance(ls, edgeLS, &s, &t, 0.001f);
        npos = edgeLS.getPos(t);
        break;
    case MtCollisionUtil::TRI_VORONOI_EDGE20:
        edgeLS.initialize(tri.p2, tri.p0);
        distSq = sqrDistance(ls, edgeLS, &s, &t, 0.001f);
        npos = edgeLS.getPos(t);
        break;
    case MtCollisionUtil::TRI_VORONOI_EDGE12:
        edgeLS.initialize(tri.p1, tri.p2);
        distSq = sqrDistance(ls, edgeLS, &s, &t, 0.001f);
        npos = edgeLS.getPos(t);
        break;
    case MtCollisionUtil::TRI_VORONOI_V0:
        distSq = sqrDistance(ls, tri.p0, &s);
        npos = tri.p0;
        break;
    case MtCollisionUtil::TRI_VORONOI_V1:
        distSq = sqrDistance(ls, tri.p1, &s);
        npos = tri.p1;
        break;
    case MtCollisionUtil::TRI_VORONOI_V2:
        distSq = sqrDistance(ls, tri.p2, &s);
        npos = tri.p2;
        break;
    default:
        distSq = 3.40282347e+38f;
        s = 0.0f;
        break;
    }
    const MtVector3 nposLS = ls.getPos(s);
    if (distSq < 0.001f) {
        if (pTriangleContact != nullptr) {
            pTriangleContact->initialize(nposLS, triNormal, 0.0f, 0.0f, true);
        }
        if (pLine_t != nullptr) {
            *pLine_t = s;
        }
        return true;
    }
    if (pTriangleContact != nullptr) {
        const MtVector3 n = nposLS - npos;
        const MtVector3 n2 = n.normalizeFast();
        pTriangleContact->initialize(npos, n2, __builtin_sqrtf(distSq), 0.0f, false);
    }
    if (pLine_t != nullptr) {
        *pLine_t = s;
    }
    return false;
}

__attribute__((weak)) bool MtCollision::closestExpansionCoreTriVsLS_CaseDefault(const MtTriangle& tri, const MtLineSegment& ls, const MtVector3& triNormal, f32& dist0, f32& dist1, MtContact* pTriangleContact, f32* pLine_t, bool FlgAntiZeroNormalEnable) {
    const MtPlane triPlane(triNormal, tri.p0);
    MtContact contactTriPlaneLSClosest;
    f32 TriPlaneLS_t;
    closest(triPlane, ls, &contactTriPlaneLSClosest, &TriPlaneLS_t);
    MtContact cont0, cont1;
    f32 s = 0.0f;
    const u32 vid = getCoGIdFast(tri, contactTriPlaneLSClosest.pos);
    switch (vid) {
    case MtCollisionUtil::TRI_VORONOI_INTERNAL:
        cont0 = contactTriPlaneLSClosest;
        break;
    case MtCollisionUtil::TRI_VORONOI_EDGE01:
    case MtCollisionUtil::TRI_VORONOI_EDGE20:
    case MtCollisionUtil::TRI_VORONOI_EDGE12: {
        MtLineSegment edge;
        switch (vid) {
        case MtCollisionUtil::TRI_VORONOI_EDGE01: edge = MtLineSegment(tri.p0, tri.p1); break;
        case MtCollisionUtil::TRI_VORONOI_EDGE20: edge = MtLineSegment(tri.p2, tri.p0); break;
        case MtCollisionUtil::TRI_VORONOI_EDGE12: edge = MtLineSegment(tri.p1, tri.p2); break;
        }
        sqrDistance(ls, edge, &TriPlaneLS_t, &s, 0.001f);
        const MtVector3 nposLS = ls.getPos(TriPlaneLS_t);
        const MtVector3 nposEdge = edge.getPos(s);
        const MtVector3 normal = nposLS - nposEdge;
        const f32 normalLen = normal.length();
        const MtVector3 normalN = normal.normalize();
        cont0.initialize(nposEdge, normalN, normalLen, 0.0f, false);
        break;
    }
    case MtCollisionUtil::TRI_VORONOI_V0:
    case MtCollisionUtil::TRI_VORONOI_V1:
    case MtCollisionUtil::TRI_VORONOI_V2: {
        MtLineSegment aEdge[2];
        switch (vid) {
        case MtCollisionUtil::TRI_VORONOI_V0:
            aEdge[0] = MtLineSegment(tri.p0, tri.p1);
            aEdge[1] = MtLineSegment(tri.p2, tri.p0);
            break;
        case MtCollisionUtil::TRI_VORONOI_V1:
            aEdge[0] = MtLineSegment(tri.p0, tri.p1);
            aEdge[1] = MtLineSegment(tri.p1, tri.p2);
            break;
        case MtCollisionUtil::TRI_VORONOI_V2:
            aEdge[0] = MtLineSegment(tri.p2, tri.p0);
            aEdge[1] = MtLineSegment(tri.p1, tri.p2);
            break;
        }
        f32 s0 = 0.0f;
        f32 t0 = 0.0f;
        f32 s1 = 0.0f;
        f32 t1 = 0.0f;
        const f32 distSq0 = sqrDistance(ls, aEdge[0], &t0, &s0, 0.001f);
        const f32 distSq1 = sqrDistance(ls, aEdge[1], &t1, &s1, 0.001f);
        MtVector3 nposLS, pt;
        f32 normalLen;
        if (distSq0 < distSq1) {
            nposLS = ls.getPos(t0);
            pt = aEdge[0].getPos(s0);
            normalLen = __builtin_sqrtf(distSq0);
            TriPlaneLS_t = t0;
        } else {
            nposLS = ls.getPos(t1);
            pt = aEdge[1].getPos(s1);
            normalLen = __builtin_sqrtf(distSq1);
            TriPlaneLS_t = t1;
        }
        const MtVector3 normal = nposLS - pt;
        const MtVector3 normalN = normal.normalize();
        cont0.initialize(pt, normalN, normalLen, 0.0f, false);
        break;
    }
    }
    if (pTriangleContact != nullptr) {
        *pTriangleContact = cont0;
    }
    if (pLine_t != nullptr) {
        *pLine_t = TriPlaneLS_t;
    }
    return false;
}

bool MtCollision::closest(const MtCylinder& cylinder, const MtVector3& pos, MtContact& CylinderContact) {
    const MtVector3 CylinderAxisVec = cylinder.p1 - cylinder.p0;
    const f32 CylinderAxisVecLen = CylinderAxisVec.length();
    const MtVector3 CylinderAxisVecN = CylinderAxisVec * (1.0f / CylinderAxisVecLen);
    const MtLineSegment& CylinderAxisLS = cylinder.getAxisFast();
    const f32 CylinderAxisVecLenH = CylinderAxisVecLen * 0.5f;
    f32 CylinderAxisLSToi = 0.0f;
    sqrDistance(CylinderAxisLS, pos, &CylinderAxisLSToi);
    bool FlgOverMin = CylinderAxisLSToi <= 0.0f;
    bool FlgOverMax = CylinderAxisLSToi >= CylinderAxisVecLen - 0.001f;
    bool FlgTotal = FlgOverMin || FlgOverMax;
    if (FlgTotal) {
        const MtVector3 NearPosAxis = FlgOverMin ? cylinder.p0 : cylinder.p1;
        const MtVector3 Direction = pos - NearPosAxis;
        const MtVector3 NearPosPlane = pos - CylinderAxisVecN * Direction.innerProduct(CylinderAxisVecN);
        const MtVector3 DirectionTemp = NearPosPlane - NearPosAxis;
        const f32 DirectionTempLenSq = DirectionTemp.lengthSq();
        const MtVector3 NearPosSurface = DirectionTempLenSq > cylinder.r * cylinder.r ? NearPosAxis + DirectionTemp.normalize() * cylinder.r : NearPosPlane;
        const MtVector3 normal = pos - NearPosSurface;
        CylinderContact.initialize(NearPosSurface, normal.normalize(), normal.length(), 0.0f, false);
        return false;
    }
    const MtVector3 NearPosAxis = CylinderAxisLS.getPos(CylinderAxisLSToi);
    const MtVector3 Direction = pos - NearPosAxis;
    const f32 DirectionLen = Direction.length();
    const MtVector3 DirectionN = Direction.normalize();
    const MtVector3 NearPosSurface = NearPosAxis + DirectionN * cylinder.r;
    bool ret = cylinder.r > DirectionLen;
    if (!ret) {
        CylinderContact.initialize(NearPosSurface, DirectionN, DirectionLen - cylinder.r, 0.0f, false);
        return false;
    }
    const f32 SideIncludeDistance = -(cylinder.r - DirectionLen);
    const MtPlane EndPosPlane = CylinderAxisLSToi > CylinderAxisVecLenH ? MtPlane(CylinderAxisVecN, cylinder.p1) : MtPlane(-CylinderAxisVecN, cylinder.p0);
    const f32 EndPlaneIncludeDistance = distance(EndPosPlane, pos);
    if (SideIncludeDistance > EndPlaneIncludeDistance) {
        CylinderContact.initialize(NearPosSurface, DirectionN, SideIncludeDistance, 0.0f, true);
    } else {
        const MtVector3 PlaneNormal = EndPosPlane.getNormal();
        const MtVector3 EndPosSurface = pos - PlaneNormal * EndPlaneIncludeDistance;
        CylinderContact.initialize(EndPosSurface, PlaneNormal, EndPlaneIncludeDistance, 0.0f, true);
    }
    return true;
}

bool MtCollision::closest(const MtCylinder& cylinder, const MtLine& line, MtContact* pCylinderContact, f32* pLine_t) {
    const MtVector3 CylinderAxisVec = cylinder.p1 - cylinder.p0;
    const MtVector3 CylinderAxisVecN = CylinderAxisVec.normalizeFast();
    const MtLineSegment& CylinderAxisLS = cylinder.getAxisFast();
    f32 CylinderAxisLSToi;
    f32 LineToi;
    sqrDistance(CylinderAxisLS, line, &CylinderAxisLSToi, &LineToi, 0.001f);
    f32 t = 0.0f;
    MtVector3 hitPos;
    const MtVector3 nposCylinder = CylinderAxisLS.getPos(CylinderAxisLSToi);
    const MtPlane nposPlaneCylinder(CylinderAxisVecN, nposCylinder);
    bool FlgHit = find(line, nposPlaneCylinder, nposCylinder, cylinder.r, t, hitPos);
    if (!FlgHit) {
        if (pLine_t != nullptr) {
            *pLine_t = LineToi;
        }
        return closest(cylinder, line.getPos(LineToi), pCylinderContact);
    }
    const MtVector3 nposC_to_hitPos = hitPos - nposCylinder;
    const f32 nposC_to_hitPosLenSq = nposC_to_hitPos.lengthSq();
    bool FlgRetHit = nposC_to_hitPosLenSq <= cylinder.r * cylinder.r;
    if (pLine_t != nullptr) {
        *pLine_t = t;
    }
    if (pCylinderContact != nullptr) {
        const f32 nposC_to_hitPosLen = __builtin_sqrtf(nposC_to_hitPosLenSq);
        const MtVector3 nposC_to_hitPosN = nposC_to_hitPos.normalize();
        const MtVector3 nposC_to_hitPosR = nposC_to_hitPosN * cylinder.r;
        const MtVector3 nposCSurface = nposCylinder + nposC_to_hitPosR;
        if (FlgRetHit) {
            pCylinderContact->initialize(nposCSurface, nposC_to_hitPosN, -(cylinder.r - nposC_to_hitPosLen), 0.0f, true);
        } else {
            pCylinderContact->initialize(nposCSurface, nposC_to_hitPosN, nposC_to_hitPosLen - cylinder.r, 0.0f, false);
        }
    }
    return FlgRetHit;
}

__attribute__((weak)) bool MtCollision::closest(const MtCylinder& cylinder, const MtRay& ray, MtContact* pCylinderContact, f32* pRay_t) {
    DDON_STUB("MtCollision::closest")
    return {};
}

bool MtCollision::closest(const MtCylinder& cylinder, const MtLineSegment& ls, MtContact* pCylinderContact, f32* pLS_t) {
    const MtVector3 CylinderAxisVec = cylinder.p1 - cylinder.p0;
    const f32 CylinderAxisVecLen = CylinderAxisVec.length();
    const MtVector3 CylinderAxisVecN = CylinderAxisVec.normalizeFast();
    const MtLineSegment& CylinderAxisLS = cylinder.getAxisFast();
    const MtVector3 LSVec = ls.getDirNoNormalize();
    const f32 LSLen = LSVec.length();
    const MtVector3 LSVecN = LSVec.normalize();
    const f32 dotDir = CylinderAxisVecN.innerProduct(LSVecN);
    f32 CylinderAxisLSToi = 0.0f;
    f32 LSToi = 0.0f;
    f32 t = 0.0f;
    MtVector3 hitPos;
    sqrDistance(CylinderAxisLS, ls, &CylinderAxisLSToi, &LSToi, 0.001f);
    const MtVector3 nposCylinder = CylinderAxisLS.getPos(CylinderAxisLSToi);
    const MtVector3 nposLS = ls.getPos(LSToi);
    const MtPlane nposPlaneCylinder(CylinderAxisVecN, nposCylinder);
    if (fabsf(dotDir) <= 1.1920929e-07f) {
        if (pLS_t != nullptr) {
            *pLS_t = LSToi;
        }
        return closest(cylinder, ls.getPos(LSToi), pCylinderContact);
    }
    const bool FlgHitLSNearPlane = find(ls, nposPlaneCylinder, nposCylinder, cylinder.r, t, hitPos, 0.1f);
    if (!FlgHitLSNearPlane) {
        f32 t0 = 0.0f;
        f32 t1 = 0.0f;
        const f32 distSq = sqrDistance(CylinderAxisLS, ls, &t0, &t1, 0.001f);
        const bool FlgNear0 = t0 <= 0.001f;
        const bool FlgNear1 = t0 >= CylinderAxisVecLen - 0.001f;
        if (FlgNear0 || FlgNear1) {
            const MtVector3 nposCylPt = FlgNear0 ? cylinder.p0 : cylinder.p1;
            const f32 lsPtDist0 = distance(nposPlaneCylinder, ls.p0);
            const f32 lsPtDist1 = distance(nposPlaneCylinder, ls.p1);
            const f32 r2 = cylinder.r * cylinder.r;
            const MtLineSegment ls2D(ls.p0 - CylinderAxisVecN * lsPtDist0, ls.p1 - CylinderAxisVecN * lsPtDist1);
            const MtVector3 Pt0ToNpos = nposCylPt - ls2D.p0;
            const MtVector3 Pt1ToNpos = nposCylPt - ls2D.p1;
            const f32 Pt0ToNposLenSq = Pt0ToNpos.lengthSq();
            const f32 Pt1ToNposLenSq = Pt1ToNpos.lengthSq();
            const bool FlgInside0 = Pt0ToNposLenSq < r2;
            const bool FlgInside1 = Pt1ToNposLenSq < r2;
            const f32 lsPtDist0A = fabsf(lsPtDist0);
            const f32 lsPtDist1A = fabsf(lsPtDist1);
            const MtLineSegment lsNear(nposCylPt, nposLS);
            const MtVector3 lsNearVec = lsNear.p1 - lsNear.p0;
            const MtVector3 lsNearVec2D = lsNearVec - CylinderAxisVecN * CylinderAxisVecN.innerProduct(lsNearVec);
            const MtVector3 nposCylSurf = nposCylPt + lsNearVec2D.normalize() * cylinder.r;
            sqrDistance(ls, nposCylSurf, &t);
            const MtVector3 nposLSSide = ls.getPos(t);
            const MtVector3 normalSide = nposLSSide - nposCylSurf;
            const f32 normalSideLen = normalSide.length();
            const MtVector3 normalSideN = normalSide.normalize();
            f32 distN = normalSideLen;
            u32 id = 0;
            if (FlgInside0 && lsPtDist0A < distN) {
                distN = lsPtDist0A;
                id = 1;
            }
            if (FlgInside1 && lsPtDist1A < distN) {
                distN = lsPtDist1A;
                id = 2;
            }
            switch (id) {
            case 0:
                if (pLS_t != nullptr) {
                    *pLS_t = t;
                }
                if (pCylinderContact != nullptr) {
                    pCylinderContact->initialize(nposCylSurf, normalSideN, normalSideLen, 0.0f, false);
                }
                break;
            case 1:
                if (pLS_t != nullptr) {
                    *pLS_t = FlgNear0 ? 0.0f : LSLen;
                }
                if (pCylinderContact != nullptr) {
                    pCylinderContact->initialize(ls2D.p0, FlgNear0 ? -CylinderAxisVecN : CylinderAxisVecN, lsPtDist0A, 0.0f, false);
                }
                break;
            case 2:
                if (pLS_t != nullptr) {
                    *pLS_t = FlgNear0 ? 0.0f : LSLen;
                }
                if (pCylinderContact != nullptr) {
                    pCylinderContact->initialize(ls2D.p1, FlgNear0 ? -CylinderAxisVecN : CylinderAxisVecN, lsPtDist1A, 0.0f, false);
                }
                break;
            }
            return false;
        }
        const MtVector3 nposCyl = CylinderAxisLS.getPos(t0);
        const MtVector3 nposVec = nposLS - nposCyl;
        const MtVector3 nposVecN = nposVec.normalize();
        const MtVector3 nposVecR = nposVecN * cylinder.r;
        if (pLS_t != nullptr) {
            *pLS_t = t1;
        }
        if (pCylinderContact != nullptr) {
            pCylinderContact->initialize(nposCyl + nposVecR, nposVecN, __builtin_sqrtf(distSq) - cylinder.r, 0.0f, false);
        }
        return false;
    }
    const MtVector3 nposC_to_hitPos = hitPos - nposCylinder;
    const f32 nposC_to_hitPosLenSq = nposC_to_hitPos.lengthSq();
    const bool FlgHitCylinderInside = nposC_to_hitPosLenSq <= cylinder.r * cylinder.r;
    if (pLS_t != nullptr) {
        *pLS_t = t;
    }
    if (pCylinderContact == nullptr) {
        return FlgHitCylinderInside;
    }
    f32 nposC_to_hitPosLen;
    MtVector3 nposC_to_hitPosN;
    if (nposC_to_hitPosLenSq <= 1.1920929e-07f) {
        nposC_to_hitPosLen = 0.0f;
        MtVector3 PushBaseDirection = LSVecN;
        if (dotDir >= 0.999f) {
            if (CylinderAxisVecN.innerProduct(MtVector3::AxisX) >= 0.999f) {
                PushBaseDirection = MtVector3::AxisX;
            } else if (CylinderAxisVecN.innerProduct(MtVector3::AxisY) >= 0.999f) {
                PushBaseDirection = MtVector3::AxisY;
            } else {
                PushBaseDirection = MtVector3::AxisZ;
            }
        }
        const MtVector3 PushBasePos = ls.p0 + PushBaseDirection * 2.0f;
        const MtVector3 NormalCalcTempPos = PushBasePos - nposPlaneCylinder.getNormalFast() * distance(nposPlaneCylinder, PushBasePos);
        nposC_to_hitPosN = (NormalCalcTempPos - nposCylinder).normalize();
    } else {
        nposC_to_hitPosLen = __builtin_sqrtf(nposC_to_hitPosLenSq);
        nposC_to_hitPosN = nposC_to_hitPos.normalize();
    }
    const MtVector3 nposC_to_hitPosR = nposC_to_hitPosN * cylinder.r;
    const MtVector3 nposCSurface = nposCylinder + nposC_to_hitPosR;
    if (!FlgHitCylinderInside) {
        pCylinderContact->initialize(nposCSurface, nposC_to_hitPosN, nposC_to_hitPosLen - cylinder.r, 0.0f, false);
        return false;
    }
    const f32 distSide = -(cylinder.r - nposC_to_hitPosLen);
    const bool FlgInsidePt0 = intersect(cylinder, ls.p0);
    const bool FlgInsidePt1 = intersect(cylinder, ls.p1);
    if (!FlgInsidePt0 && !FlgInsidePt1) {
        pCylinderContact->initialize(nposCSurface, nposC_to_hitPosN, distSide, 0.0f, true);
        return true;
    }
    const MtPlane EndPtPlane0(-CylinderAxisVecN, cylinder.p0);
    const MtPlane EndPtPlane1(CylinderAxisVecN, cylinder.p1);
    const MtVector3* pUseEndPt = nullptr;
    const MtPlane* pUseEndPtPlane = nullptr;
    f32 distAxis = -3.40282347e+38f;
    if (FlgInsidePt0) {
        const f32 dotDirAxis = CylinderAxisVecN.innerProduct(LSVecN);
        pUseEndPt = &ls.p0;
        t = 0.0f;
        if (dotDirAxis > 0.0f) {
            pUseEndPtPlane = &EndPtPlane1;
            distAxis = distance(EndPtPlane1, ls.p0);
        } else {
            pUseEndPtPlane = &EndPtPlane0;
            distAxis = distance(EndPtPlane0, ls.p0);
        }
    }
    if (FlgInsidePt1) {
        const f32 dotDirAxis = CylinderAxisVecN.innerProduct(-LSVecN);
        const MtPlane* pUsePlane;
        f32 dist;
        if (dotDirAxis > 0.0f) {
            pUsePlane = &EndPtPlane1;
            dist = distance(EndPtPlane1, ls.p1);
        } else {
            pUsePlane = &EndPtPlane0;
            dist = distance(EndPtPlane0, ls.p1);
        }
        if (dist > distAxis || !FlgInsidePt0) {
            distAxis = dist;
            pUseEndPt = &ls.p1;
            pUseEndPtPlane = pUsePlane;
            t = LSLen;
        }
    }
    if (distSide > distAxis) {
        pCylinderContact->initialize(nposCSurface, nposC_to_hitPosN, distSide, 0.0f, true);
        return true;
    }
    if (pLS_t != nullptr) {
        *pLS_t = t;
    }
    const MtVector3& PlaneNormal = pUseEndPtPlane->getNormalFast();
    const MtVector3 posSet = *pUseEndPt - PlaneNormal * distAxis;
    pCylinderContact->initialize(posSet, PlaneNormal, distAxis, 0.0f, true);
    return true;
}

bool MtCollision::closest(const MtCylinder& cylinder, const MtSphere& sphere, MtContact* pCylinderContact, MtContact* pSphereContact) {
    MtContact contactC;
    closest(cylinder, sphere.getPosFast(), &contactC);
    bool FlgHit = contactC.distance <= sphere.r;
    f32 dist = contactC.distance - sphere.r;
    if (pCylinderContact != nullptr) {
        pCylinderContact->initialize(contactC.pos, contactC.normal, dist, 0.0f, FlgHit);
    }
    if (pSphereContact != nullptr) {
        pSphereContact->initialize(sphere.getPosFast() - contactC.normal * sphere.r, -contactC.normal, dist, 0.0f, FlgHit);
    }
    return FlgHit;
}

bool MtCollision::closest(const MtCylinder& cylinder, const MtCapsule& capsule, MtContact* pCylinderContact, MtContact* pCapsuleContact) {
    MtContact contactC;
    f32 t;
    closest(cylinder, capsule.getAxisFast(), &contactC, &t);
    bool FlgHit = contactC.distance <= capsule.r;
    f32 dist = contactC.distance - capsule.r;
    if (pCylinderContact != nullptr) {
        pCylinderContact->initialize(contactC.pos, contactC.normal, dist, 0.0f, FlgHit);
    }
    if (pCapsuleContact != nullptr) {
        pCapsuleContact->initialize(contactC.pos + contactC.normal * dist, -contactC.normal, dist, 0.0f, FlgHit);
    }
    return FlgHit;
}

bool MtCollision::safeClosest(MtTriangle& tri0, MtTriangle& tri1, MtContact* pContact0, MtContact* pContact1) {
    u32 i, j;
    f32 NearestDist = 3.40282347e+38f, TmpDist;
    MtContact contactTmp;
    MtVector3 posTmpA, posTmpB;
    MtVector3 posA, posB;
    f32 t0 = 0.0f;
    f32 t1 = 0.0f;
    MtLineSegment triEdge0[3];
    u32 DegeneracyBit0 = 0;
    triEdge0[0].initialize(tri0.p0, tri0.p1);
    if (triEdge0[0].isDegeneracy(1.1920929e-07f)) {
        DegeneracyBit0 |= 1 << 0;
    }
    triEdge0[1].initialize(tri0.p1, tri0.p2);
    if (triEdge0[1].isDegeneracy(1.1920929e-07f)) {
        DegeneracyBit0 |= 1 << 1;
    }
    triEdge0[2].initialize(tri0.p2, tri0.p0);
    if (triEdge0[2].isDegeneracy(1.1920929e-07f)) {
        DegeneracyBit0 |= 1 << 2;
    }
    MtLineSegment triEdge1[3];
    u32 DegeneracyBit1 = 0;
    triEdge1[0].initialize(tri1.p0, tri1.p1);
    if (triEdge1[0].isDegeneracy(1.1920929e-07f)) {
        DegeneracyBit1 |= 1 << 0;
    }
    triEdge1[1].initialize(tri1.p1, tri1.p2);
    if (triEdge1[1].isDegeneracy(1.1920929e-07f)) {
        DegeneracyBit1 |= 1 << 1;
    }
    triEdge1[2].initialize(tri1.p2, tri1.p0);
    if (triEdge1[2].isDegeneracy(1.1920929e-07f)) {
        DegeneracyBit1 |= 1 << 2;
    }
    for (i = 0; i < 3; i++) {
        MtLineSegment& EdgeNow0 = triEdge0[i];
        if (!(DegeneracyBit0 & (1 << i))) {
            for (j = 0; j < 3; j++) {
                MtLineSegment& EdgeNow1 = triEdge1[j];
                if (!(DegeneracyBit1 & (1 << j))) {
                    TmpDist = __builtin_sqrtf(sqrDistance(EdgeNow0, EdgeNow1, &t0, &t1, 0.001f));
                    posTmpA = EdgeNow0.getPos(t0);
                    posTmpB = EdgeNow1.getPos(t1);
                } else {
                    TmpDist = __builtin_sqrtf(sqrDistance(EdgeNow0, EdgeNow1.p0, &t0));
                    posTmpA = EdgeNow0.getPos(t0);
                    posTmpB = EdgeNow1.p0;
                }
                if (TmpDist < NearestDist) {
                    NearestDist = TmpDist;
                    posA = posTmpA;
                    posB = posTmpB;
                }
            }
        } else {
            for (j = 0; j < 3; j++) {
                MtLineSegment& EdgeNow1 = triEdge1[j];
                if (!(DegeneracyBit1 & (1 << j))) {
                    TmpDist = __builtin_sqrtf(sqrDistance(EdgeNow1, EdgeNow0.p0, &t1));
                    posTmpA = EdgeNow0.p0;
                    posTmpB = EdgeNow1.getPos(t1);
                } else {
                    TmpDist = (EdgeNow0.p0 - EdgeNow1.p0).length();
                    posTmpA = EdgeNow0.p0;
                    posTmpB = EdgeNow1.p0;
                }
                if (TmpDist < NearestDist) {
                    NearestDist = TmpDist;
                    posA = posTmpA;
                    posB = posTmpB;
                }
            }
        }
    }
    MtVector3* aTriPt0 = tri0;
    MtVector3* aTriPt1 = tri1;
    if (tri1.getDegeneracyType(true) == MtTriangle::DEGENERACY_NONE) {
        for (i = 0; i < 3; i++) {
            closest(tri1, aTriPt0[i], &contactTmp);
            TmpDist = contactTmp.distance;
            posTmpA = aTriPt0[i];
            posTmpB = contactTmp.pos;
            if (TmpDist < NearestDist) {
                NearestDist = TmpDist;
                posA = posTmpA;
                posB = posTmpB;
            }
        }
    }
    if (tri0.getDegeneracyType(true) == MtTriangle::DEGENERACY_NONE) {
        for (i = 0; i < 3; i++) {
            closest(tri0, aTriPt1[i], &contactTmp);
            TmpDist = contactTmp.distance;
            posTmpA = contactTmp.pos;
            posTmpB = aTriPt1[i];
            if (TmpDist < NearestDist) {
                NearestDist = TmpDist;
                posA = posTmpA;
                posB = posTmpB;
            }
        }
    }
    MtVector3 normal = posB - posA;
    f32 normalLen = normal.length();
    MtVector3 normalN = normal.normalize();
    bool FlgHit = normalLen < 1.1920929e-07f;
    if (pContact0 != nullptr) {
        pContact0->initialize(posA, normalN, normalLen, 0.0f, FlgHit);
    }
    if (pContact1 != nullptr) {
        pContact1->initialize(posB, -normalN, normalLen, 0.0f, FlgHit);
    }
    return FlgHit;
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

template MtCollisionUtil::EpaFace* MtCollisionEpa<MtCylinder, MtCylinder>::addFace(unsigned short, unsigned short, unsigned short);

template bool MtCollisionEpa<MtCylinder, MtCylinder>::getPenetrateDepth(MtCollisionUtil::MtMinkowskiDiffBase<MtCylinder, MtCylinder>&, MtCollisionUtil::MtSimplexSolver&, MtContact&, MtContact&);

template bool MtCollisionEpa<MtCylinder, MtCylinder>::isInsideOriginInTetrahedron(const MtVector3&, const MtVector3&, const MtVector3&, const MtVector3&);

template bool MtCollisionEpa<MtCylinder, MtCylinder>::makeFirstConvex(MtCollisionUtil::MtMinkowskiDiffBase<MtCylinder, MtCylinder>&, MtCollisionUtil::MtSimplexSolver&);

template void MtCollisionEpa<MtCylinder, MtCylinder>::searchExpandEdge(MtCollisionUtil::EpaFace&, unsigned int, const MtVector3&, unsigned int);

template MtVector3 MtCollisionUtil::MtMinkowskiDiffBase<MtCylinder, MtCylinder>::getSupportMargin(const MtVector3&);

