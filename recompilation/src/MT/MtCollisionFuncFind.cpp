// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include "MtCollision.h"
#include "MtCollisionDefine.h"
#include "MtCollisionEpa.h"
#include "MtCollisionGjk.h"
#include "MtCollisionMinkowskiDiff.h"
#include "MtCollisionPrimitive3D.h"
#include "MtMath.h"
#include "MtPrimitive3D.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

bool MtCollision::find(const MtLine& line, const MtSphere& sphere, f32* pRay_t, MtContact* pLineContact, MtContact* pSphereContact) {
    MtVector3 moveFrom = line.dir;
    moveFrom *= sphere.r * 2.0f;
    MtLine lLine;
    lLine.from = line.from - moveFrom;
    lLine.dir = line.dir;
    MtVector3 pos = sphere.pos;
    f32 r2 = sphere.r * sphere.r;
    f32 t = 0.0f;
    f32 sq = sqrDistance(lLine, pos, &t);
    if (sq > r2) {
        return false;
    }
    f32 diff = r2 - sq;
    f32 s = (diff > 0.0001f) ? sqrtf(diff) : 0.0f;
    MtVector3 hpos = lLine.getPos(t) - lLine.dir.normalize() * s;
    t -= moveFrom.length();
    if (pLineContact != nullptr) {
        pLineContact->pos = hpos;
        pLineContact->normal = -(hpos - pos).normalize();
        pLineContact->toi = t - s;
        pLineContact->distance = 0.0f;
    }
    if (pSphereContact != nullptr) {
        pSphereContact->pos = hpos;
        pSphereContact->normal = (hpos - pos).normalize();
        pSphereContact->distance = 0.0f;
    }
    if (pRay_t != nullptr) {
        *pRay_t = t - s;
    }
    return true;
}

__attribute__((weak)) bool MtCollision::find(const MtLine& line, const MtCapsule& capsule, f32* pRay_t, MtContact* pLineContact, MtContact* pCapsuleContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

bool MtCollision::find(const MtLine& line, const MtAABB& aabb, f32* pRay_t, MtContact* pLineContact, MtContact* pAABBContact) {
    MtVector3 aabbExtent = aabb.getExtent();
    MtVector3 moveFrom = line.dir;
    moveFrom *= aabbExtent.length() * 3.0f;
    MtRay lLineRay(line.from - moveFrom, line.dir);
    MtContact contact;
    bool ret = find(lLineRay, aabb, nullptr, &contact, nullptr);
    if (!ret) {
        return false;
    }
    MtVector3 dir = contact.pos - line.from;
    f32 toi = dir.length();
    MtVector3 dirN = dir.normalize();
    f32 dot = dirN.innerProduct(line.dir);
    contact.normal = -contact.normal;
    if (dot < 0.0f) {
        toi = -toi;
    }
    if (pLineContact != nullptr) {
        pLineContact->pos = contact.pos;
        pLineContact->normal = -contact.normal;
        pLineContact->toi = toi;
        pLineContact->distance = 0.0f;
        pLineContact->bFind = true;
    }
    if (pAABBContact != nullptr) {
        pAABBContact->pos = contact.pos;
        pAABBContact->normal = contact.normal;
        pAABBContact->toi = 0.0f;
        pAABBContact->distance = 0.0f;
        pAABBContact->bFind = true;
    }
    return true;
}

__attribute__((weak)) bool MtCollision::find(const MtRay& ray, const MtAABB& aabb, f32* pRay_t, MtContact* pRayContact, MtContact* pAABBContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

bool MtCollision::find(const MtLine& line, const MtOBB& obb, f32* pRay_t, MtContact* pLineContact, MtContact* pOBBContact) {
    const MtMatrix invrot = obb.coord.inverse();
    const MtVector3 from = line.from.transform(invrot);
    const MtVector3 dir = line.dir.transformNormal(invrot);
    MtLine lLine;
    lLine.from = from;
    lLine.dir = dir;
    const MtAABB lBox(-obb.extent, obb.extent);
    const bool bHit = find(lLine, lBox, pRay_t, pLineContact, pOBBContact);
    if (!bHit) {
        return false;
    }
    if (pLineContact != nullptr) {
        const MtVector3 wpos = pLineContact->pos.transform(obb.coord);
        const MtVector3 wnormal = pLineContact->normal.transformNormal(obb.coord);
        pLineContact->pos = wpos;
        pLineContact->normal = wnormal.normalize();
    }
    if (pOBBContact != nullptr) {
        const MtVector3 wpos = pOBBContact->pos.transform(obb.coord);
        const MtVector3 wnormal = pOBBContact->normal.transformNormal(obb.coord);
        pOBBContact->pos = wpos;
        pOBBContact->normal = wnormal.normalize();
    }
    return true;
}

bool MtCollision::find(const MtLine& line, const MtPlane& plane, f32* pRay_t, MtContact* pLineContact, MtContact* pPlaneContact) {
    const f32 epsilon = 0.00001f;
    const MtVector3& normal = plane.getNormalFast();
    const f32 a = line.dir.innerProduct(normal);
    const f32 dist = line.from.innerProduct(normal) + plane.dist;
    f32 t = 0.0f;
    MtLine lLine = line;
    bool bHit = true;
    if (a > -epsilon && a < epsilon) {
        bHit = false;
    } else if (__builtin_fabsf(dist) <= 1.1920929e-07f) {
        t = 0.0f;
    } else {
        t = dist * (-1.0f / a);
    }
    const MtVector3 hpos = lLine.getPos(t);
    if (pRay_t != nullptr) {
        *pRay_t = t;
    }
    if (pLineContact != nullptr) {
        pLineContact->initialize(hpos, -normal, 0.0f, t, bHit);
    }
    if (pPlaneContact != nullptr) {
        pPlaneContact->initialize(hpos, normal, 0.0f, 0.0f, bHit);
    }
    return bHit;
}

bool MtCollision::find(const MtLine& line, const MtTriangle& tri, f32* pLine_t, MtContact* pLineContact, MtContact* pTriangleContact) {
    MtContact contact;
    MtPlane plane(tri.p0, tri.p1, tri.p2);
    bool ret = find(line, plane, pLine_t, &contact, nullptr);
    if (!ret) {
        return false;
    }
    if (pLineContact != nullptr) {
        *pLineContact = contact;
    }
    if (pTriangleContact != nullptr) {
        pTriangleContact->pos = contact.pos;
        pTriangleContact->normal = -contact.normal;
        pTriangleContact->distance = 0.0f;
    }
    return intersectFast(tri.p0, tri.p1, tri.p2, plane.getNormalFast(), contact.pos, 0.01f);
}

bool MtCollision::find(const MtRay& ray, const MtSphere& sphere, f32* pRay_t, MtContact* pRayContact, MtContact* pSphereContact) {
    const bool bFirstHit = MtCollision::intersect(sphere, ray.from);
    MtLine lLine;
    lLine.from = ray.from;
    lLine.dir = ray.dir;
    const MtVector3& pos = sphere.getPosFast();
    const f32 r2 = sphere.r * sphere.r;
    f32 t;
    const f32 distSq = MtCollision::sqrDistance(lLine, pos, &t);
    if (t < 0.0f && !bFirstHit) {
        return false;
    }
    if (distSq > r2) {
        return false;
    }
    const f32 diff = r2 - distSq;
    f32 s = 0.0f;
    if (diff > 0.0001f) {
        s = sqrtf(diff);
    }
    const MtVector3 hposLine = lLine.from + lLine.dir * t;
    if (t < 0.0f || bFirstHit) {
        s = -s;
    }
    const f32 toiOut = t - s;
    const MtVector3 hpos = hposLine - ray.dir * s;
    const MtVector3 normal = hpos - sphere.pos;
    if (pRay_t != nullptr) {
        *pRay_t = toiOut;
    }
    const MtVector3 normalN = normal.normalize();
    if (pRayContact != nullptr) {
        pRayContact->initialize(hpos, -normalN, 0.0f, toiOut, true);
    }
    if (pSphereContact != nullptr) {
        pSphereContact->initialize(hpos, normalN, 0.0f, 0.0f, true);
    }
    return true;
}

bool MtCollision::find(const MtRay& ray, const MtCapsule& capsule, f32* pRay_t, MtContact* pRayContact, MtContact* pCapsuleContact) {
    const MtLineSegment& _c0Axis = capsule.getAxisFast();
    if (_c0Axis.isDegeneracy(1.1920929e-07f)) {
        const MtSphere _s0 = capsule.getSpherePoint0();
        return find(ray, _s0, pRay_t, pRayContact, pCapsuleContact);
    }
    const bool bFirstHit = intersect(capsule, ray.from);
    MtLine LocalLineRay;
    LocalLineRay.initialize2(ray.from, ray.dir);
    const MtLine LocalLineCapsule(capsule.p0, capsule.p1);
    u32 idx;
    MtVector3 ContactPos[2];
    f32 t_contacts[2];
    const MtVector3 d = capsule.p1 - capsule.p0;
    const MtVector3 m = ray.from - capsule.p0;
    const MtVector3 n = ray.dir;
    const MtVector3 dN = d.normalizeFast();
    const f32 r2 = capsule.r * capsule.r;
    const f32 Judge = n.innerProduct(dN);
    if (1.0f - __builtin_fabsf(Judge) <= 0.001f) {
        const f32 sDist = sqrDistance(LocalLineCapsule, LocalLineRay, nullptr, nullptr, 0.001f);
        if (sDist > r2) {
            return false;
        }
        MtSphere ColSphere;
        ColSphere.r = capsule.r;
        if (Judge >= 0.0f) {
            if (bFirstHit) {
                ColSphere.pos = capsule.p1;
                if (pCapsuleContact != nullptr) {
                    pCapsuleContact->toi = 0.0f;
                }
            } else {
                ColSphere.pos = capsule.p0;
                if (pCapsuleContact != nullptr) {
                    pCapsuleContact->toi = d.length();
                }
            }
        } else {
            if (bFirstHit) {
                ColSphere.pos = capsule.p0;
                if (pCapsuleContact != nullptr) {
                    pCapsuleContact->toi = d.length();
                }
            } else {
                ColSphere.pos = capsule.p1;
                if (pCapsuleContact != nullptr) {
                    pCapsuleContact->toi = 0.0f;
                }
            }
        }
        f32 t;
        const bool result = findCylinderEdge(LocalLineRay, ColSphere, bFirstHit, &t, pRayContact, pCapsuleContact);
        if (result && t >= 0.0f) {
            if (pRay_t != nullptr) {
                *pRay_t = t;
            }
            return true;
        }
        return false;
    }
    const f32 dd = d.innerProduct(d);
    const f32 nn = 1.0f;
    const f32 nd = n.innerProduct(d);
    const f32 md = m.innerProduct(d);
    const f32 mn = m.innerProduct(n);
    const f32 mm = m.innerProduct(m);
    const f32 a = dd * nn - nd * nd;
    const f32 b = dd * mn - nd * md;
    const f32 c = dd * (mm - r2) - md * md;
    const f32 Judge2 = b * b - a * c;
    if (Judge2 < 0.0f) {
        return false;
    }
    f32 ts[2];
    ts[0] = (-b - __builtin_sqrtf(Judge2)) / a;
    ts[1] = (-b + __builtin_sqrtf(Judge2)) / a;
    ContactPos[0] = LocalLineRay.getPos(ts[0]);
    ContactPos[1] = LocalLineRay.getPos(ts[1]);
    t_contacts[0] = (ContactPos[0] - LocalLineCapsule.from).innerProduct(LocalLineCapsule.dir);
    t_contacts[1] = (ContactPos[1] - LocalLineCapsule.from).innerProduct(LocalLineCapsule.dir);
    MtContact contacts[2];
    bool bSphere[2];
    bool bSphereRet[2];
    bool bEdgeOut = false;
    for (u32 i = 0; i < 2; i++) {
        if (t_contacts[i] <= 0.0f) {
            bSphere[i] = true;
            bSphereRet[i] = findCylinderEdge(LocalLineRay, MtSphere(capsule.p0, capsule.r), bEdgeOut, &ts[i], &contacts[i], nullptr);
        } else if (t_contacts[i] >= d.length()) {
            bSphere[i] = true;
            bSphereRet[i] = findCylinderEdge(LocalLineRay, MtSphere(capsule.p1, capsule.r), bEdgeOut, &ts[i], &contacts[i], nullptr);
        } else {
            bSphere[i] = false;
        }
        if (ts[i] < 0.0f) {
            bEdgeOut = true;
        }
    }
    if (ts[0] < 0.0f && ts[1] < 0.0f) {
        return false;
    }
    if (ts[0] < 0.0f) {
        idx = 1;
    } else if (ts[1] < 0.0f) {
        idx = 0;
    } else {
        idx = ts[0] < ts[1] ? 0 : 1;
    }
    if (bSphere[idx]) {
        if (pRay_t != nullptr) {
            *pRay_t = ts[idx];
        }
        if (pRayContact != nullptr) {
            pRayContact->initialize(contacts[idx].pos, -contacts[idx].normal, 0.0f, ts[idx], bSphereRet[idx]);
        }
        if (pCapsuleContact != nullptr) {
            pCapsuleContact->initialize(contacts[idx].pos, contacts[idx].normal, 0.0f, capsule.getCapSurfaceAxisPos(contacts[idx].pos), bSphereRet[idx]);
        }
        return bSphereRet[idx];
    }
    if (pRay_t != nullptr) {
        *pRay_t = ts[idx];
    }
    const MtVector3 ClosestPos = LocalLineCapsule.getPos(t_contacts[idx]);
    const MtVector3 to = ClosestPos - ContactPos[idx];
    const MtVector3 ContactNormal = to.normalize();
    if (pRayContact != nullptr) {
        pRayContact->initialize(ContactPos[idx], ContactNormal, 0.0f, ts[idx], true);
    }
    if (pCapsuleContact != nullptr) {
        pCapsuleContact->initialize(ContactPos[idx], -ContactNormal, 0.0f, capsule.getCapSurfaceAxisPos(ContactPos[idx]), true);
    }
    return true;
}

bool MtCollision::findCylinderEdge(const MtLine& line, const MtSphere& sphere, bool bMirror, f32* pRay_t, MtContact* pRayContact, MtContact* pCapsuleSphereContact) {
    const MtVector3& pos = sphere.getPosFast();
    const f32 r2 = sphere.r * sphere.r;
    f32 t = 0.0f;
    const f32 sq = sqrDistance(line, pos, &t);
    if (sq > r2) {
        return false;
    }
    const f32 diff = r2 - sq;
    f32 s = 0.0f;
    if (bMirror) {
        if (diff > 0.0001f) {
            s = -sqrtf(diff);
        }
    } else if (diff > 0.0001f) {
        s = sqrtf(diff);
    }
    const f32 outT = t - s;
    const MtVector3 hpos = line.getPos(t) - line.dir * s;
    const MtVector3 to = hpos - pos;
    const MtVector3 hnormal = to.normalize();
    if (pRay_t != nullptr) {
        *pRay_t = outT;
    }
    if (pRayContact != nullptr) {
        pRayContact->initialize(hpos, hnormal, 0.0f, outT, true);
    }
    if (pCapsuleSphereContact != nullptr) {
        pCapsuleSphereContact->initialize(hpos, -hnormal, 0.0f, 0.0f, true);
    }
    return true;
}

bool MtCollision::find(const MtRay& ray, const MtPlane& plane, f32* pRay_t, MtContact* pRayContact, MtContact* pPlaneContact) {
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

bool MtCollision::find(const MtRay& ray, const MtOBB& obb, f32* pRay_t, MtContact* pRayContact, MtContact* pOBBContact) {
    MtRay LocalRay;
    const MtAABB LocalAABB(-obb.extent, obb.extent);
    const MtMatrix ObbInverseMatrix = obb.coord.inverse();
    LocalRay.from = ray.from.transform(ObbInverseMatrix);
    LocalRay.dir = ray.dir.transformNormal(ObbInverseMatrix);
    const bool bHit = find(LocalRay, LocalAABB, pRay_t, pRayContact, pOBBContact);
    if (bHit) {
        if (pRayContact != nullptr) {
            const MtVector3 wpos = pRayContact->pos.transform(obb.coord);
            const MtVector3 wnormal = pRayContact->normal.transformNormal(obb.coord);
            pRayContact->pos = wpos;
            pRayContact->normal = wnormal.normalize();
        }
        if (pOBBContact != nullptr) {
            const MtVector3 wpos = pOBBContact->pos.transform(obb.coord);
            const MtVector3 wnormal = pOBBContact->normal.transformNormal(obb.coord);
            pOBBContact->pos = wpos;
            pOBBContact->normal = wnormal.normalize();
        }
    }
    return bHit;
}

bool MtCollision::find(const MtRay& ray, const MtPlaneXZ& planeXZ, f32* pRay_t, MtContact* pRayContact, MtContact* pPlaneContact) {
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

bool MtCollision::find(const MtRay& ray, const MtTriangle& tri, f32* pRay_t, MtContact* pRayContact, MtContact* pTriangleContact) {
    const MtPlane triPlane(tri.p0, tri.p1, tri.p2);
    MtContact contact;
    const bool ret = find(ray, triPlane, pRay_t, &contact, nullptr);
    if (!ret) {
        return false;
    }
    if (pRayContact != nullptr) {
        pRayContact->initialize(contact.pos, contact.normal, contact.distance, contact.toi, contact.bFind);
    }
    if (pTriangleContact != nullptr) {
        pTriangleContact->initialize(contact.pos, -contact.normal, contact.distance, contact.toi, contact.bFind);
    }
    return intersectFast(tri.p0, tri.p1, tri.p2, triPlane.getNormalFast(), contact.pos, 0.01f);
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

bool MtCollision::find(const MtRayY& rayY, const MtSphere& sphere, f32* pRay_t, MtContact* pRayContact, MtContact* pSphereContact) {
    const bool bFirstHit = intersect(sphere, rayY.from);
    const MtVector3& pos = sphere.getPosFast();
    const f32 r2 = sphere.r * sphere.r;
    const MtVector3 FromToCenter = pos - rayY.from;
    f32 t;
    const f32 distSq = sqrDiststanceForInside(rayY, pos, t);
    if (t < 0.0f && !bFirstHit) {
        return false;
    }
    if (distSq > r2) {
        return false;
    }
    const f32 diff = r2 - distSq;
    f32 s = 0.0f;
    if (diff > 0.0001f) {
        s = sqrtf(diff);
    }
    const MtVector3 hposLine = rayY.getPos(t);
    if (t < 0.0f || bFirstHit) {
        s = -s;
    }
    const f32 toiOut = t - s;
    const MtVector3 hpos(hposLine.x, hposLine.y - rayY.dir * s, hposLine.z);
    const MtVector3 normal = hpos - pos;
    if (pRay_t != nullptr) {
        *pRay_t = toiOut;
    }
    const MtVector3 normalN = normal.normalize();
    if (pRayContact != nullptr) {
        pRayContact->initialize(hpos, -normalN, 0.0f, toiOut, true);
    }
    if (pSphereContact != nullptr) {
        pSphereContact->initialize(hpos, normalN, 0.0f, 0.0f, true);
    }
    return true;
}

bool MtCollision::find(const MtRayY& rayY, const MtCapsule& capsule, f32* pRay_t, MtContact* pRayContact, MtContact* pCapsuleContact) {
    const MtLineSegment& _c0Axis = capsule.getAxisFast();
    if (_c0Axis.isDegeneracy(1.1920929e-07f)) {
        const MtSphere _s0 = capsule.getSpherePoint0();
        return find(rayY, _s0, pRay_t, pRayContact, pCapsuleContact);
    }
    const bool bFirstHit = intersect(capsule, rayY.from);
    const MtLine LocalLineCapsule(capsule.p0, capsule.p1);
    u32 idx;
    MtVector3 ContactPos[2];
    f32 t_contacts[2];
    const MtVector3 d = capsule.p1 - capsule.p0;
    const MtVector3 m = MtVector3(rayY.from) - capsule.p0;
    const MtVector3 dN = d.normalizeFast();
    const f32 r2 = capsule.r * capsule.r;
    const f32 Judge = rayY.dir * dN.y;
    if (1.0f - __builtin_fabsf(Judge) <= 0.001f) {
        const f32 sDist = sqrDiststanceForInside(rayY, LocalLineCapsule);
        if (sDist > r2) {
            return false;
        }
        MtSphere ColSphere;
        ColSphere.r = capsule.r;
        if (Judge >= 0.0f) {
            if (bFirstHit) {
                ColSphere.pos = capsule.p1;
                if (pCapsuleContact != nullptr) {
                    pCapsuleContact->toi = 0.0f;
                }
            } else {
                ColSphere.pos = capsule.p0;
                if (pCapsuleContact != nullptr) {
                    pCapsuleContact->toi = d.length();
                }
            }
        } else {
            if (bFirstHit) {
                ColSphere.pos = capsule.p0;
                if (pCapsuleContact != nullptr) {
                    pCapsuleContact->toi = d.length();
                }
            } else {
                ColSphere.pos = capsule.p1;
                if (pCapsuleContact != nullptr) {
                    pCapsuleContact->toi = 0.0f;
                }
            }
        }
        f32 t;
        const bool result = findCylinderEdge(rayY, ColSphere, bFirstHit, &t, pRayContact, pCapsuleContact);
        if (result && t >= 0.0f) {
            if (pRay_t != nullptr) {
                *pRay_t = t;
            }
            return true;
        }
        return false;
    }
    const f32 dd = d.innerProduct(d);
    const f32 nn = 1.0f;
    const f32 nd = rayY.dir * d.y;
    const f32 md = m.innerProduct(d);
    const f32 mn = m.y * rayY.dir;
    const f32 mm = m.innerProduct(m);
    const f32 a = dd * nn - nd * nd;
    const f32 b = dd * mn - nd * md;
    const f32 c = dd * (mm - r2) - md * md;
    const f32 Judge2 = b * b - a * c;
    if (Judge2 < 0.0f) {
        return false;
    }
    f32 ts[2];
    ts[0] = (-b - __builtin_sqrtf(Judge2)) / a;
    ts[1] = (-b + __builtin_sqrtf(Judge2)) / a;
    ContactPos[0] = rayY.getPos(ts[0]);
    ContactPos[1] = rayY.getPos(ts[1]);
    t_contacts[0] = (ContactPos[0] - LocalLineCapsule.from).innerProduct(LocalLineCapsule.dir);
    t_contacts[1] = (ContactPos[1] - LocalLineCapsule.from).innerProduct(LocalLineCapsule.dir);
    MtContact contacts[2];
    bool bSphere[2];
    bool bSphereRet[2];
    bool bEdgeOut = false;
    for (u32 i = 0; i < 2; i++) {
        if (t_contacts[i] <= 0.0f) {
            bSphere[i] = true;
            bSphereRet[i] = findCylinderEdge(rayY, MtSphere(capsule.p0, capsule.r), bEdgeOut, &ts[i], &contacts[i], nullptr);
        } else if (t_contacts[i] >= d.length()) {
            bSphere[i] = true;
            bSphereRet[i] = findCylinderEdge(rayY, MtSphere(capsule.p1, capsule.r), bEdgeOut, &ts[i], &contacts[i], nullptr);
        } else {
            bSphere[i] = false;
        }
        if (ts[i] < 0.0f) {
            bEdgeOut = true;
        }
    }
    if (ts[0] < 0.0f && ts[1] < 0.0f) {
        return false;
    }
    if (ts[0] < 0.0f) {
        idx = 1;
    } else if (ts[1] < 0.0f) {
        idx = 0;
    } else {
        idx = ts[0] < ts[1] ? 0 : 1;
    }
    if (bSphere[idx]) {
        if (pRay_t != nullptr) {
            *pRay_t = ts[idx];
        }
        if (pRayContact != nullptr) {
            pRayContact->initialize(contacts[idx].pos, -contacts[idx].normal, 0.0f, ts[idx], bSphereRet[idx]);
        }
        if (pCapsuleContact != nullptr) {
            pCapsuleContact->initialize(contacts[idx].pos, contacts[idx].normal, 0.0f, capsule.getCapSurfaceAxisPos(contacts[idx].pos), bSphereRet[idx]);
        }
        return bSphereRet[idx];
    }
    if (pRay_t != nullptr) {
        *pRay_t = ts[idx];
    }
    const MtVector3 ClosestPos = LocalLineCapsule.getPos(t_contacts[idx]);
    const MtVector3 to = ClosestPos - ContactPos[idx];
    const MtVector3 ContactNormal = to.normalize();
    if (pRayContact != nullptr) {
        pRayContact->initialize(ContactPos[idx], ContactNormal, 0.0f, ts[idx], true);
    }
    if (pCapsuleContact != nullptr) {
        pCapsuleContact->initialize(ContactPos[idx], -ContactNormal, 0.0f, capsule.getCapSurfaceAxisPos(ContactPos[idx]), true);
    }
    return true;
}

bool MtCollision::find(const MtRayY& rayY, const MtAABB& aabb, f32* pRay_t, MtContact* pRayContact, MtContact* pAABBContact) {
    const MtVector3 from(rayY.from.x, rayY.from.y, rayY.from.z);
    const bool bFirstHit = !(aabb.minpos.x > from.x || aabb.minpos.z > from.z ||
                             from.x > aabb.maxpos.x || from.z > aabb.maxpos.z ||
                             aabb.minpos.y > from.y || from.y > aabb.maxpos.y);
    const f32 cx = aabb.minpos.x + aabb.maxpos.x;
    const f32 cy = aabb.minpos.y + aabb.maxpos.y;
    const f32 cz = aabb.minpos.z + aabb.maxpos.z;
    const MtVector3 center(cx * 0.5f, cy * 0.5f, cz * 0.5f);
    const MtVector3 extent(aabb.maxpos.x - center.x,
                           aabb.maxpos.y - center.y,
                           aabb.maxpos.z - center.z);
    const MtRayY LocalRayY(MtVector3(from.x - center.x,
                                     from.y - center.y,
                                     from.z - center.z),
                           rayY.dir);
    MtContact contactRet;
    MtContact contact;
    f32 nearestT = 0.0f;
    f32 t = 0.0f;
    const MtVector3 SurfaceNormal = (0.0f > LocalRayY.dir) ? MtVector3::AxisY : -MtVector3::AxisY;
    const float SurfaceDist = bFirstHit ? extent.y : -extent.y;
    MtPlane plane(SurfaceNormal, SurfaceDist);
    const f32 dist = SurfaceNormal.y * LocalRayY.from.y + SurfaceDist;
    if (0.0f > dist) {
        return false;
    }
    const f32 denom = SurfaceNormal.y * LocalRayY.dir;
    if (1.0e-5f > fabsf(denom)) {
        return false;
    }
    t = -(SurfaceNormal.x * LocalRayY.from.x + SurfaceNormal.y * LocalRayY.from.y + SurfaceNormal.z * LocalRayY.from.z + SurfaceDist) / denom;
    if (0.0f > t) {
        return false;
    }
    const MtVector3 apos(fabsf(LocalRayY.from.x), 0.0f, fabsf(LocalRayY.from.z));
    if (apos.x > extent.x) {
        return false;
    }
    if (apos.z > extent.z) {
        return false;
    }
    nearestT = t;
    const MtVector3 hitPos(LocalRayY.from.x, LocalRayY.from.y + t * LocalRayY.dir, LocalRayY.from.z);
    if (pRay_t != nullptr) {
        *pRay_t = nearestT;
    }
    if (pRayContact != nullptr) {
        const MtVector3 pos(hitPos.x + center.x, hitPos.y + center.y, hitPos.z + center.z);
        const MtVector3 normal = bFirstHit ? SurfaceNormal : -SurfaceNormal;
        pRayContact->pos.x = pos.x;
        pRayContact->pos.y = pos.y;
        pRayContact->pos.z = pos.z;
        pRayContact->pos.pad_ = 0.0f;
        pRayContact->normal.x = normal.x;
        pRayContact->normal.y = normal.y;
        pRayContact->normal.z = normal.z;
        pRayContact->normal.pad_ = 0.0f;
        pRayContact->distance = 0.0f;
        pRayContact->toi = nearestT;
        pRayContact->bFind = true;
    }
    if (pAABBContact != nullptr) {
        const MtVector3 pos(hitPos.x + center.x, hitPos.y + center.y, hitPos.z + center.z);
        const MtVector3 normal = bFirstHit ? -SurfaceNormal : SurfaceNormal;
        pAABBContact->pos.x = pos.x;
        pAABBContact->pos.y = pos.y;
        pAABBContact->pos.z = pos.z;
        pAABBContact->pos.pad_ = 0.0f;
        pAABBContact->normal.x = normal.x;
        pAABBContact->normal.y = normal.y;
        pAABBContact->normal.z = normal.z;
        pAABBContact->normal.pad_ = 0.0f;
        pAABBContact->distance = 0.0f;
        pAABBContact->toi = 0.0f;
        pAABBContact->bFind = true;
    }
    return true;
}

bool MtCollision::find(const MtRayY& rayY, const MtOBB& obb, f32* pRay_t, MtContact* pRayContact, MtContact* pOBBContact) {
    const MtMatrix ObbInverseMatrix = obb.coord.inverse();
    const MtRay LocalRay = rayY.convertRay(&ObbInverseMatrix);
    const MtAABB LocalAABB(-obb.extent, obb.extent);
    const bool bHit = find(LocalRay, LocalAABB, pRay_t, pRayContact, pOBBContact);
    if (bHit) {
        if (pRayContact != nullptr) {
            const MtVector3 wpos = pRayContact->pos.transform(obb.coord);
            const MtVector3 wnormal = pRayContact->normal.transformNormal(obb.coord);
            pRayContact->pos = wpos;
            pRayContact->normal = wnormal.normalize();
        }
        if (pOBBContact != nullptr) {
            const MtVector3 wpos = pOBBContact->pos.transform(obb.coord);
            const MtVector3 wnormal = pOBBContact->normal.transformNormal(obb.coord);
            pOBBContact->pos = wpos;
            pOBBContact->normal = wnormal.normalize();
        }
    }
    return bHit;
}

bool MtCollision::find(const MtRayY& rayY, const MtPlaneXZ& planeXZ, f32* pRay_t, MtContact* pRayContact, MtContact* pPlaneContact) {
    const f32 dot = rayY.dir;
    const f32 dotA = fabsf(dot);
    if (0.001f > dotA) {
        return false;
    }
    const f32 dist0 = rayY.from.y + planeXZ.dist;
    const f32 t = -dist0 / dot;
    if (0.0f > t) {
        return false;
    }
    const f32 SetToi = t;
    const bool FlgFrontStart = dist0 >= 0.0f;
    const MtVector3 hpos(rayY.from.x, dot * t + rayY.from.y, rayY.from.z);
    const MtVector3 hnormal = FlgFrontStart
        ? MtVector3::AxisY
        : MtVector3(-MtVector3::AxisY.x, -MtVector3::AxisY.y, -MtVector3::AxisY.z);
    if (pRay_t) {
        *pRay_t = SetToi;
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

bool MtCollision::find(const MtLineSegment& ls, const MtSphere& sphere, f32* pLine_t, MtContact* pLSContact, MtContact* pSphereContact) {
    MtLine lineUse;
    const MtVector3 dir = ls.p1 - ls.p0;
    const MtVector3 dirN = dir.normalizeFast();
    const f32 dirLen = dir.length();
    const bool bFirstHit = intersect(sphere, ls.p0);
    if (bFirstHit) {
        bool bLastHit = intersect(sphere, ls.p1);
        if (bLastHit) {
            const f32 t = dirLen;
            const MtVector3 diff = ls.p1 - sphere.getPosFast();
            const f32 distance = diff.length() - sphere.r;
            if (pLine_t != nullptr) {
                *pLine_t = t;
            }
            if (pLSContact != nullptr) {
                pLSContact->initialize(ls.p1, dirN, distance, t, true);
            }
            if (pSphereContact != nullptr) {
                pSphereContact->initialize(ls.p1, -dirN, distance, t, true);
            }
            return true;
        }
        lineUse.initialize2(ls.p1, -dirN);
    } else {
        lineUse.initialize2(ls.p0, dirN);
    }
    const MtVector3& spos = sphere.getPosFast();
    const f32 r2 = sphere.r * sphere.r;
    f32 t = 0.0f;
    const f32 sq = sqrDistance(lineUse, spos, &t);
    if (t < 0.0f || sq > r2) {
        return false;
    }
    const f32 diff = r2 - sq;
    const f32 s = diff > 0.0001f ? __builtin_sqrtf(diff) : 0.0f;
    if (t - s > dirLen) {
        return false;
    }
    const MtVector3 hpos = lineUse.getPos(t) - lineUse.dir * s;
    t -= s;
    if (bFirstHit) {
        t = dirLen - t;
    }
    const MtVector3 normal = (hpos - spos).normalize();
    if (pLine_t != nullptr) {
        *pLine_t = t;
    }
    if (pLSContact != nullptr) {
        pLSContact->initialize(hpos, -normal, 0.0f, t, true);
    }
    if (pSphereContact != nullptr) {
        pSphereContact->initialize(hpos, normal, 0.0f, t, true);
    }
    return true;
}

__attribute__((weak)) bool MtCollision::find(const MtLineSegment& ls, const MtCapsule& capsule, f32* pLine_t, MtContact* pLSContact, MtContact* pCapsuleContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

__attribute__((weak)) bool MtCollision::find(const MtLineSegment& line, const MtAABB& aabb, f32* pLine_t, MtContact* pLSContact, MtContact* pAABBContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

bool MtCollision::find(const MtLineSegment& line, const MtOBB& obb, f32* pLine_t, MtContact* pLSContact, MtContact* pOBBContact) {
    const MtAABB lBox(-obb.extent, obb.extent);
    const MtMatrix invrot = obb.coord.inverse();
    const MtLineSegment lLine = line.transform(invrot);
    const MtVector3 lLineAxis = line.p1 - line.p0;
    const f32 lLineLenSq = lLineAxis.lengthSq();
    bool FlgHit;
    if (lLineLenSq > 0.001f) {
        f32 t;
        FlgHit = find(lLine, lBox, &t, pLSContact, pOBBContact);
        if (!FlgHit) {
            return false;
        }
        if (pLine_t != nullptr) {
            *pLine_t = t;
        }
        if (pLSContact != nullptr) {
            const MtVector3 wpos = MtVector3(pLSContact->pos.transform(obb.coord));
            const MtVector3 wnormal = pLSContact->normal.transformNormal(obb.coord);
            pLSContact->pos = wpos;
            pLSContact->normal = wnormal.normalize();
        }
        if (pOBBContact != nullptr) {
            const MtVector3 wpos = MtVector3(pOBBContact->pos.transform(obb.coord));
            const MtVector3 wnormal = pOBBContact->normal.transformNormal(obb.coord);
            pOBBContact->pos = wpos;
            pOBBContact->normal = wnormal.normalize();
        }
    } else {
        MtContact contact;
        FlgHit = closest(lBox, lLine.p0, &contact);
        if (!FlgHit) {
            return false;
        }
        if (pLine_t != nullptr) {
            *pLine_t = 0.0f;
        }
        const MtVector3 wpos = MtVector3(contact.pos.transform(obb.coord));
        const MtVector3 wnormal = contact.normal.transformNormal(obb.coord);
        contact.pos = wpos;
        contact.normal = wnormal.normalize();
        if (pOBBContact != nullptr) {
            *pOBBContact = contact;
        }
        if (pLSContact != nullptr) {
            pLSContact->initialize(line.p0, -contact.normal, contact.distance, 0.0f, true);
        }
    }
    return true;
}

bool MtCollision::find(const MtLineSegment& ls, const MtPlaneXZ& planeXZ, f32* pLS_t, MtContact* pLSContact, MtContact* pPlaneContact) {
    const MtVector3 lsDir = ls.p1 - ls.p0;
    const f32 lsLen = lsDir.length();
    const f32 dot = lsDir.y;
    const f32 dotA = fabsf(dot);
    if (0.001f > dotA) {
        return false;
    }
    const f32 dist0 = ls.p0.y + planeXZ.dist;
    const f32 t = -dist0 / dot;
    if (0.0f > t || t > 1.0f) {
        return false;
    }
    const bool FlgFrontStart = dist0 >= 0.0f;
    const MtVector3 hpos = MtVector3(lsDir.x * t, lsDir.y * t, lsDir.z * t) + ls.p0;
    MtVector3 hnormal = FlgFrontStart
        ? MtVector3::AxisY
        : MtVector3(-MtVector3::AxisY.x, -MtVector3::AxisY.y, -MtVector3::AxisY.z);
    const f32 SetToi = lsLen * t;
    if (pLS_t) {
        *pLS_t = SetToi;
    }
    if (pLSContact) {
        const MtVector3 t1(-hnormal.x, -hnormal.y, -hnormal.z);
        pLSContact->pos = hpos;
        pLSContact->normal = t1;
        pLSContact->distance = 0.0f;
        pLSContact->toi = SetToi;
        pLSContact->bFind = true;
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

__attribute__((weak)) bool MtCollision::find(const MtLineSegment& line, const MtTriangle& tri, f32* pLine_t, MtContact* pLSContact, MtContact* pTriangleContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

bool MtCollision::find(const MtLineSegment& ls, const MtPlane& plane, const MtVector3& CircleCenter, const f32 CircleRadius, f32& t, MtVector3& HitPosOut, const f32 epsilon) {
    bool t0 = MtCollision::intersect(ls, plane, t, epsilon);
    f32 t1 = t;
    const f32 t2 = ls.p1.x;
    const f32 t3 = ls.p0.x;
    const f32 t4 = ls.p0.y;
    const f32 t5 = ls.p1.y;
    const f32 t6 = ls.p1.z;
    const f32 t7 = ls.p0.z;
    if (t0) {
        const f32 t8 = CircleCenter.x;
        const f32 t9 = CircleCenter.y;
        const f32 t10 = CircleCenter.z;
        HitPosOut.x = t3 + (t1 * ((t2 - t3) * (1.0f / __builtin_sqrtf((((t2 - t3) * (t2 - t3)) + ((t5 - t4) * (t5 - t4))) + ((t6 - t7) * (t6 - t7))))));
        HitPosOut.y = t4 + (t1 * ((t5 - t4) * (1.0f / __builtin_sqrtf((((t2 - t3) * (t2 - t3)) + ((t5 - t4) * (t5 - t4))) + ((t6 - t7) * (t6 - t7))))));
        HitPosOut.z = t7 + (t1 * ((t6 - t7) * (1.0f / __builtin_sqrtf((((t2 - t3) * (t2 - t3)) + ((t5 - t4) * (t5 - t4))) + ((t6 - t7) * (t6 - t7))))));
        HitPosOut.pad_ = 0.0f;
        return (CircleRadius * CircleRadius) > (((((t3 + (t1 * ((t2 - t3) * (1.0f / __builtin_sqrtf((((t2 - t3) * (t2 - t3)) + ((t5 - t4) * (t5 - t4))) + ((t6 - t7) * (t6 - t7))))))) - t8) * ((t3 + (t1 * ((t2 - t3) * (1.0f / __builtin_sqrtf((((t2 - t3) * (t2 - t3)) + ((t5 - t4) * (t5 - t4))) + ((t6 - t7) * (t6 - t7))))))) - t8)) + (((t4 + (t1 * ((t5 - t4) * (1.0f / __builtin_sqrtf((((t2 - t3) * (t2 - t3)) + ((t5 - t4) * (t5 - t4))) + ((t6 - t7) * (t6 - t7))))))) - t9) * ((t4 + (t1 * ((t5 - t4) * (1.0f / __builtin_sqrtf((((t2 - t3) * (t2 - t3)) + ((t5 - t4) * (t5 - t4))) + ((t6 - t7) * (t6 - t7))))))) - t9))) + (((t7 + (t1 * ((t6 - t7) * (1.0f / __builtin_sqrtf((((t2 - t3) * (t2 - t3)) + ((t5 - t4) * (t5 - t4))) + ((t6 - t7) * (t6 - t7))))))) - t10) * ((t7 + (t1 * ((t6 - t7) * (1.0f / __builtin_sqrtf((((t2 - t3) * (t2 - t3)) + ((t5 - t4) * (t5 - t4))) + ((t6 - t7) * (t6 - t7))))))) - t10)));
    } else {
        HitPosOut.x = t3 + (t1 * ((t2 - t3) * (1.0f / __builtin_sqrtf((((t2 - t3) * (t2 - t3)) + ((t5 - t4) * (t5 - t4))) + ((t6 - t7) * (t6 - t7))))));
        HitPosOut.y = t4 + (t1 * ((t5 - t4) * (1.0f / __builtin_sqrtf((((t2 - t3) * (t2 - t3)) + ((t5 - t4) * (t5 - t4))) + ((t6 - t7) * (t6 - t7))))));
        HitPosOut.z = t7 + (t1 * ((t6 - t7) * (1.0f / __builtin_sqrtf((((t2 - t3) * (t2 - t3)) + ((t5 - t4) * (t5 - t4))) + ((t6 - t7) * (t6 - t7))))));
        HitPosOut.pad_ = 0.0f;
        return false;
    }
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

bool MtCollision::find(const MtAABB& aabb, const MtPlane& plane, const MtVector3& v0, f32* pAABB_t, MtContact* pAABBContact, MtContact* pPlaneContact) {
    if (MtCollision::closest(aabb, plane, pAABBContact, pPlaneContact, false)) {
        if (pAABB_t != nullptr) {
            *pAABB_t = 0.0f;
        }
        return true;
    }
    const MtVector3& planeNormal = plane.getNormalFast();
    const MtVector3 aabbExtent = aabb.getExtent();
    const f32 r = aabbExtent.x * fabsf(planeNormal.x) + aabbExtent.y * fabsf(planeNormal.y) + aabbExtent.z * fabsf(planeNormal.z);
    const MtSphere CheckSphere(aabb.getCenter(), r);
    f32 t;
    if (MtCollision::find(CheckSphere, plane, v0, &t, nullptr, nullptr)) {
        const MtVector3 v0N = v0.normalize();
        const MtAABB FitAABB = aabb + v0N * (t - 0.001f);
        MtContact contactClosest;
        MtCollision::closest(FitAABB, plane, &contactClosest, nullptr, false);
        if (pAABBContact != nullptr) {
            pAABBContact->initialize(contactClosest.pos, -contactClosest.normal, 0.0f, t, true);
        }
        if (pPlaneContact != nullptr) {
            pPlaneContact->initialize(contactClosest.pos, contactClosest.normal, 0.0f, 0.0f, true);
        }
        return true;
    }
    return false;
}

bool MtCollision::find(const MtSphere& sphere, const MtPlane& plane, const MtVector3& v0, f32* pSphere_t, MtContact* pSphereContact, MtContact* pPlaneContact) {
    if (closest(sphere, plane, pSphereContact, pPlaneContact)) {
        return true;
    }
    if (fabsf(v0.innerProduct(plane.getNormalFast())) < 0.0001f) {
        if (pSphereContact) {
            pSphereContact->initialize(MtVector3::Zero, MtVector3::Zero, 0.0f, 0.0f, false);
        }
        if (pPlaneContact) {
            pPlaneContact->initialize(MtVector3::Zero, MtVector3::Zero, 0.0f, 0.0f, false);
        }
        return false;
    }
    const MtVector3& spos = sphere.getPosFast();
    const f32 dist = plane.normal.x * spos.x + plane.normal.y * spos.y + plane.normal.z * spos.z + plane.dist;
    const bool FlgFrontStart = dist >= 0.0f;
    MtVector3 hnormal;
    f32 t;
    MtVector3 hpos;
    if (FlgFrontStart) {
        const f32 dot = v0.innerProduct(plane.getNormalFast());
        hnormal = plane.getNormalFast();
        t = -(dist - sphere.r) / dot;
        hpos = (spos + v0 * t) - (plane.getNormalFast() * sphere.r);
    } else {
        hnormal = -plane.getNormalFast();
        const f32 dot = v0.innerProduct(hnormal);
        t = (dist + sphere.r) / dot;
        hpos = (spos + v0 * t) + (plane.getNormalFast() * sphere.r);
    }
    const bool FlgHit = (t >= 0.0f) & (t <= 1.0f);
    const f32 setT = t * v0.length();
    if (pSphere_t) {
        *pSphere_t = setT;
    }
    if (pSphereContact) {
        pSphereContact->initialize(hpos, -hnormal, 0.0f, setT, FlgHit);
    }
    if (pPlaneContact) {
        pPlaneContact->initialize(hpos, hnormal, 0.0f, 0.0f, FlgHit);
    }
    return FlgHit;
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

bool MtCollision::find(const MtSphere& sphere, const MtCapsule& capsule, const MtVector3& v0, f32* pSphere_t, MtContact* pSphereContact, MtContact* pCapsuleContact) {
    if (v0.lengthSq() < 0.001f) {
        const bool ret = closest(capsule, sphere, pCapsuleContact, pSphereContact);
        if (pSphere_t != nullptr) {
            *pSphere_t = 0.0f;
        }
        return ret;
    }
    const f32 t0 = capsule.p1.x - capsule.p0.x, t1 = capsule.p1.y - capsule.p0.y, t2 = capsule.p1.z - capsule.p0.z;
    if (t0 * t0 + t1 * t1 + t2 * t2 < 1.1920929e-07f) {
        const MtSphere _s0 = capsule.getSpherePoint0();
        return find(sphere, _s0, v0, pSphere_t, pSphereContact, pCapsuleContact);
    }
    if (intersect(capsule, sphere)) {
        closest(capsule, sphere, pCapsuleContact, pSphereContact);
        if (pSphere_t != nullptr) {
            *pSphere_t = 0.0f;
        }
        if (pSphereContact != nullptr) {
            pSphereContact->bFind = true;
        }
        if (pCapsuleContact != nullptr) {
            pCapsuleContact->bFind = true;
        }
        return true;
    }
    const MtVector3 spos = sphere.pos;
    const MtCapsule lCapsule(capsule.p0, capsule.p1, capsule.r + sphere.r);
    const MtLineSegment ls(spos, spos + v0);
    f32 t;
    const bool ret = find(ls, lCapsule, &t, pSphereContact, pCapsuleContact);
    if (!ret) {
        return false;
    }
    if (t * t > v0.lengthSq()) {
        return false;
    }
    if (pSphere_t != nullptr) {
        *pSphere_t = t;
    }
    if (pSphereContact != nullptr) {
        pSphereContact->pos += pSphereContact->normal * sphere.r;
        pSphereContact->distance = 0.0f;
        pSphereContact->toi = t;
        pSphereContact->bFind = true;
    }
    if (pCapsuleContact != nullptr) {
        pCapsuleContact->pos -= pCapsuleContact->normal * sphere.r;
        pCapsuleContact->distance = 0.0f;
        pCapsuleContact->toi = capsule.getCapSurfaceAxisPos(pCapsuleContact->pos);
        pCapsuleContact->bFind = true;
    }
    return true;
}

bool MtCollision::find(const MtSphere& sphere, const MtAABB& aabb, const MtVector3& v0, f32* pSphere_t, MtContact* pSphereContact, MtContact* pAABBContact) {
    if (v0.lengthSq() < 0.001f) {
        const bool ret = closest(sphere, aabb, pSphereContact, pAABBContact);
        if (pSphere_t != nullptr) {
            *pSphere_t = 0.0f;
        }
        return ret;
    }
    MtContact contact0;
    MtContact contact1;
    if (closest(sphere, aabb, &contact0, &contact1)) {
        if (pSphere_t != nullptr) {
            *pSphere_t = 0.0f;
        }
        if (pSphereContact != nullptr) {
            pSphereContact->initialize(contact0.pos, contact0.normal, contact0.distance, 0.0f, true);
        }
        if (pAABBContact != nullptr) {
            pAABBContact->initialize(contact1.pos, contact1.normal, contact1.distance, 0.0f, true);
        }
        return true;
    }
    const MtVector3 v0N = v0.normalizeFast();
    const f32 v0Len = v0.length();
    const MtVector3 v0Back = v0N * (sphere.r * 2.0f);
    bool bRet = false;
    MtContact contact;
    const MtVector3& spos = sphere.getPosFast();
    const MtAABB laabb(aabb.minpos - MtVector3(sphere.r, sphere.r, sphere.r), aabb.maxpos + MtVector3(sphere.r, sphere.r, sphere.r));
    MtRay ray(spos - v0Back, v0N);
    f32 t;
    if (intersect(laabb, ray.from)) {
        return bRet;
    }
    if (!find(ray, laabb, &t, &contact, nullptr)) {
        return bRet;
    }
    if (t > v0Len + sphere.r * 2.0f) {
        return bRet;
    }
    ray.from = spos;
    const u32 vid = getVoronoiId(aabb, contact.pos);
    MtCapsule EdgeCapsule[3];
    u32 UseCapsuleNum = 0;
    bool FlgHit = false;
    switch (vid) {
    case MtCollisionUtil::AABB_VORONOI_P_YZX0:
    case MtCollisionUtil::AABB_VORONOI_P_YZX1:
    case MtCollisionUtil::AABB_VORONOI_P_ZXY0:
    case MtCollisionUtil::AABB_VORONOI_P_ZXY1:
    case MtCollisionUtil::AABB_VORONOI_P_XYZ0:
    case MtCollisionUtil::AABB_VORONOI_P_XYZ1:
        t -= sphere.r + sphere.r;
        FlgHit = true;
        break;
    case MtCollisionUtil::AABB_VORONOI_E_XY0Z0:
        EdgeCapsule[0].initialize(aabb.minpos, MtVector3(aabb.maxpos.x, aabb.minpos.y, aabb.minpos.z), sphere.r);
        UseCapsuleNum = 1;
        break;
    case MtCollisionUtil::AABB_VORONOI_E_XY1Z0:
        EdgeCapsule[0].initialize(MtVector3(aabb.minpos.x, aabb.maxpos.y, aabb.minpos.z), MtVector3(aabb.maxpos.x, aabb.maxpos.y, aabb.minpos.z), sphere.r);
        UseCapsuleNum = 1;
        break;
    case MtCollisionUtil::AABB_VORONOI_E_XY0Z1:
        EdgeCapsule[0].initialize(MtVector3(aabb.minpos.x, aabb.minpos.y, aabb.maxpos.z), MtVector3(aabb.maxpos.x, aabb.minpos.y, aabb.maxpos.z), sphere.r);
        UseCapsuleNum = 1;
        break;
    case MtCollisionUtil::AABB_VORONOI_E_XY1Z1:
        EdgeCapsule[0].initialize(MtVector3(aabb.minpos.x, aabb.maxpos.y, aabb.maxpos.z), aabb.maxpos, sphere.r);
        UseCapsuleNum = 1;
        break;
    case MtCollisionUtil::AABB_VORONOI_E_YZ0X0:
        EdgeCapsule[0].initialize(aabb.minpos, MtVector3(aabb.minpos.x, aabb.maxpos.y, aabb.minpos.z), sphere.r);
        UseCapsuleNum = 1;
        break;
    case MtCollisionUtil::AABB_VORONOI_E_YZ1X0:
        EdgeCapsule[0].initialize(MtVector3(aabb.minpos.x, aabb.minpos.y, aabb.maxpos.z), MtVector3(aabb.minpos.x, aabb.maxpos.y, aabb.maxpos.z), sphere.r);
        UseCapsuleNum = 1;
        break;
    case MtCollisionUtil::AABB_VORONOI_E_YZ0X1:
        EdgeCapsule[0].initialize(MtVector3(aabb.maxpos.x, aabb.minpos.y, aabb.minpos.z), MtVector3(aabb.maxpos.x, aabb.maxpos.y, aabb.minpos.z), sphere.r);
        UseCapsuleNum = 1;
        break;
    case MtCollisionUtil::AABB_VORONOI_E_YZ1X1:
        EdgeCapsule[0].initialize(MtVector3(aabb.maxpos.x, aabb.minpos.y, aabb.maxpos.z), aabb.maxpos, sphere.r);
        UseCapsuleNum = 1;
        break;
    case MtCollisionUtil::AABB_VORONOI_E_ZX0Y0:
        EdgeCapsule[0].initialize(aabb.minpos, MtVector3(aabb.minpos.x, aabb.minpos.y, aabb.maxpos.z), sphere.r);
        UseCapsuleNum = 1;
        break;
    case MtCollisionUtil::AABB_VORONOI_E_ZX1Y0:
        EdgeCapsule[0].initialize(MtVector3(aabb.maxpos.x, aabb.minpos.y, aabb.minpos.z), MtVector3(aabb.maxpos.x, aabb.minpos.y, aabb.maxpos.z), sphere.r);
        UseCapsuleNum = 1;
        break;
    case MtCollisionUtil::AABB_VORONOI_E_ZX0Y1:
        EdgeCapsule[0].initialize(MtVector3(aabb.minpos.x, aabb.maxpos.y, aabb.minpos.z), MtVector3(aabb.minpos.x, aabb.maxpos.y, aabb.maxpos.z), sphere.r);
        UseCapsuleNum = 1;
        break;
    case MtCollisionUtil::AABB_VORONOI_E_ZX1Y1:
        EdgeCapsule[0].initialize(MtVector3(aabb.maxpos.x, aabb.maxpos.y, aabb.minpos.z), aabb.maxpos, sphere.r);
        UseCapsuleNum = 1;
        break;
    case MtCollisionUtil::AABB_VORONOI_V_X0Y0Z0: {
        const MtVector3& BasePos = aabb.minpos;
        const MtSphere vs(BasePos, sphere.r);
        if (find(ray, vs, &t, &contact, nullptr)) {
            FlgHit = true;
        } else {
            EdgeCapsule[0].initialize(BasePos, MtVector3(aabb.maxpos.x, aabb.minpos.y, aabb.minpos.z), sphere.r);
            EdgeCapsule[1].initialize(BasePos, MtVector3(aabb.minpos.x, aabb.maxpos.y, aabb.minpos.z), sphere.r);
            EdgeCapsule[2].initialize(BasePos, MtVector3(aabb.minpos.x, aabb.minpos.y, aabb.maxpos.z), sphere.r);
            UseCapsuleNum = 3;
        }
        break;
    }
    case MtCollisionUtil::AABB_VORONOI_V_X1Y0Z0: {
        const MtVector3 BasePos(aabb.maxpos.x, aabb.minpos.y, aabb.minpos.z);
        const MtSphere vs(BasePos, sphere.r);
        if (find(ray, vs, &t, &contact, nullptr)) {
            FlgHit = true;
        } else {
            EdgeCapsule[0].initialize(BasePos, MtVector3(aabb.minpos.x, aabb.minpos.y, aabb.minpos.z), sphere.r);
            EdgeCapsule[1].initialize(BasePos, MtVector3(aabb.maxpos.x, aabb.maxpos.y, aabb.minpos.z), sphere.r);
            EdgeCapsule[2].initialize(BasePos, MtVector3(aabb.maxpos.x, aabb.minpos.y, aabb.maxpos.z), sphere.r);
            UseCapsuleNum = 3;
        }
        break;
    }
    case MtCollisionUtil::AABB_VORONOI_V_X0Y1Z0: {
        const MtVector3 BasePos(aabb.minpos.x, aabb.maxpos.y, aabb.minpos.z);
        const MtSphere vs(BasePos, sphere.r);
        if (find(ray, vs, &t, &contact, nullptr)) {
            FlgHit = true;
        } else {
            EdgeCapsule[0].initialize(BasePos, MtVector3(aabb.maxpos.x, aabb.maxpos.y, aabb.minpos.z), sphere.r);
            EdgeCapsule[1].initialize(BasePos, MtVector3(aabb.minpos.x, aabb.minpos.y, aabb.minpos.z), sphere.r);
            EdgeCapsule[2].initialize(BasePos, MtVector3(aabb.minpos.x, aabb.maxpos.y, aabb.maxpos.z), sphere.r);
            UseCapsuleNum = 3;
        }
        break;
    }
    case MtCollisionUtil::AABB_VORONOI_V_X1Y1Z0: {
        const MtVector3 BasePos(aabb.maxpos.x, aabb.maxpos.y, aabb.minpos.z);
        const MtSphere vs(BasePos, sphere.r);
        if (find(ray, vs, &t, &contact, nullptr)) {
            FlgHit = true;
        } else {
            EdgeCapsule[0].initialize(BasePos, MtVector3(aabb.minpos.x, aabb.maxpos.y, aabb.minpos.z), sphere.r);
            EdgeCapsule[1].initialize(BasePos, MtVector3(aabb.maxpos.x, aabb.minpos.y, aabb.minpos.z), sphere.r);
            EdgeCapsule[2].initialize(BasePos, MtVector3(aabb.maxpos.x, aabb.maxpos.y, aabb.maxpos.z), sphere.r);
            UseCapsuleNum = 3;
        }
        break;
    }
    case MtCollisionUtil::AABB_VORONOI_V_X0Y0Z1: {
        const MtVector3 BasePos(aabb.minpos.x, aabb.minpos.y, aabb.maxpos.z);
        const MtSphere vs(BasePos, sphere.r);
        if (find(ray, vs, &t, &contact, nullptr)) {
            FlgHit = true;
        } else {
            EdgeCapsule[0].initialize(BasePos, MtVector3(aabb.maxpos.x, aabb.minpos.y, aabb.maxpos.z), sphere.r);
            EdgeCapsule[1].initialize(BasePos, MtVector3(aabb.minpos.x, aabb.maxpos.y, aabb.maxpos.z), sphere.r);
            EdgeCapsule[2].initialize(BasePos, MtVector3(aabb.minpos.x, aabb.minpos.y, aabb.minpos.z), sphere.r);
            UseCapsuleNum = 3;
        }
        break;
    }
    case MtCollisionUtil::AABB_VORONOI_V_X1Y0Z1: {
        const MtVector3 BasePos(aabb.maxpos.x, aabb.minpos.y, aabb.maxpos.z);
        const MtSphere vs(BasePos, sphere.r);
        if (find(ray, vs, &t, &contact, nullptr)) {
            FlgHit = true;
        } else {
            EdgeCapsule[0].initialize(BasePos, MtVector3(aabb.minpos.x, aabb.minpos.y, aabb.maxpos.z), sphere.r);
            EdgeCapsule[1].initialize(BasePos, MtVector3(aabb.maxpos.x, aabb.maxpos.y, aabb.maxpos.z), sphere.r);
            EdgeCapsule[2].initialize(BasePos, MtVector3(aabb.maxpos.x, aabb.minpos.y, aabb.minpos.z), sphere.r);
            UseCapsuleNum = 3;
        }
        break;
    }
    case MtCollisionUtil::AABB_VORONOI_V_X0Y1Z1: {
        const MtVector3 BasePos(aabb.minpos.x, aabb.maxpos.y, aabb.maxpos.z);
        const MtSphere vs(BasePos, sphere.r);
        if (find(ray, vs, &t, &contact, nullptr)) {
            FlgHit = true;
        } else {
            EdgeCapsule[0].initialize(BasePos, MtVector3(aabb.maxpos.x, aabb.maxpos.y, aabb.maxpos.z), sphere.r);
            EdgeCapsule[1].initialize(BasePos, MtVector3(aabb.minpos.x, aabb.minpos.y, aabb.maxpos.z), sphere.r);
            EdgeCapsule[2].initialize(BasePos, MtVector3(aabb.minpos.x, aabb.maxpos.y, aabb.minpos.z), sphere.r);
            UseCapsuleNum = 3;
        }
        break;
    }
    case MtCollisionUtil::AABB_VORONOI_V_X1Y1Z1: {
        const MtVector3& BasePos = aabb.maxpos;
        const MtSphere vs(BasePos, sphere.r);
        if (find(ray, vs, &t, &contact, nullptr)) {
            FlgHit = true;
        } else {
            EdgeCapsule[0].initialize(BasePos, MtVector3(aabb.minpos.x, aabb.maxpos.y, aabb.maxpos.z), sphere.r);
            EdgeCapsule[1].initialize(BasePos, MtVector3(aabb.maxpos.x, aabb.minpos.y, aabb.maxpos.z), sphere.r);
            EdgeCapsule[2].initialize(BasePos, MtVector3(aabb.maxpos.x, aabb.maxpos.y, aabb.minpos.z), sphere.r);
            UseCapsuleNum = 3;
        }
        break;
    }
    }
    if (!FlgHit) {
        MtContact contactTemp;
        f32 t_temp;
        t = 3.40282347e+38f;
        for (u32 i = 0; i < UseCapsuleNum; i++) {
            if (find(ray, EdgeCapsule[i], &t_temp, &contactTemp, nullptr)) {
                if (t_temp > v0Len || t_temp > t) {
                    continue;
                }
                contact = contactTemp;
                t = t_temp;
                FlgHit = true;
            }
        }
        if (!FlgHit) {
            return bRet;
        }
    }
    if (t < 0.0f) {
        return bRet;
    }
    const MtVector3 HitPos = contact.normal * sphere.r + contact.pos;
    if (pSphere_t != nullptr) {
        *pSphere_t = t;
    }
    if (pSphereContact != nullptr) {
        pSphereContact->initialize(HitPos, contact.normal, 0.0f, t, true);
    }
    if (pAABBContact != nullptr) {
        pAABBContact->initialize(HitPos, -contact.normal, 0.0f, 0.0f, true);
    }
    return true;
}

__attribute__((weak)) bool MtCollision::find(const MtSphere& sphere, const MtOBB& obb, const MtVector3& v0, f32* pSphere_t, MtContact* pSphereContact, MtContact* pOBBContact) {
    DDON_STUB("MtCollision::find")
    return {};
}

bool MtCollision::find(const MtSphere& sphere, const MtPlaneXZ& planeXZ, const MtVector3& v0, f32* pSphere_t, MtContact* pSphereContact, MtContact* pPlaneContact) {
    if (__builtin_fabsf(sphere.getPos().y + planeXZ.dist) <= sphere.r) {
        closest(sphere, planeXZ, pSphereContact, pPlaneContact);
        return true;
    }
    const f32 dotFlat = v0.y;
    const f32 dotFlatA = __builtin_fabsf(dotFlat);
    if (dotFlatA < 0.001f) {
        return false;
    }
    const MtVector3& spos = sphere.getPosFast();
    const f32 dist = spos.y + planeXZ.dist;
    const bool FlgFrontStart = dist >= 0.0f;
    MtVector3 hnormal;
    f32 t;
    MtVector3 hpos;
    if (FlgFrontStart) {
        const f32 dot = v0.y;
        t = -(dist - sphere.r) / dot;
        hpos = sphere.getPos() + v0 * t;
        hpos.y -= sphere.r;
        hnormal = planeXZ.getNormalFast();
    } else {
        const f32 dot = -v0.y;
        t = (dist + sphere.r) / dot;
        hpos = sphere.getPos() + v0 * t;
        hpos.y += sphere.r;
        hnormal = -planeXZ.getNormalFast();
    }
    const bool FlgHit = (t >= 0.0f) & (t <= 1.0f);
    const f32 setT = t * v0.length();
    if (pSphere_t != nullptr) {
        *pSphere_t = setT;
    }
    if (pSphereContact != nullptr) {
        pSphereContact->initialize(hpos, -hnormal, 0.0f, setT, FlgHit);
    }
    if (pPlaneContact != nullptr) {
        pPlaneContact->initialize(hpos, hnormal, 0.0f, 0.0f, FlgHit);
    }
    return FlgHit;
}

bool MtCollision::find(const MtSphere& sphere, const MtTriangle& tri, const MtVector3& v0, f32* pSphere_t, MtContact* pSphereContact, MtContact* pTriangleContact) {
    MtContact contact;
    const MtPlane plane(tri.p0, tri.p1, tri.p2);
    const MtVector3& spos = sphere.getPosFast();
    const f32 r = sphere.r;
    bool ret = find(sphere, plane, v0, pSphere_t, &contact, nullptr);
    if (!ret) {
        return false;
    }
    const u32 vid = getCoGIdFast(tri, contact.pos);
    bool FlgStrightSet = true;
    if (vid == 0) {
        if (contact.toi == 0.0f) {
            closest(tri, sphere, nullptr, &contact);
        }
    } else if (contact.toi < r) {
        FlgStrightSet = closest(tri, sphere, nullptr, &contact);
    } else {
        FlgStrightSet = false;
    }
    if (FlgStrightSet) {
        contact.bFind = true;
        if (pSphereContact != nullptr) {
            *pSphereContact = contact;
        }
        if (pTriangleContact != nullptr) {
            pTriangleContact->initialize(contact.pos, -contact.normal, contact.distance, 0.0f, ret);
        }
        return true;
    }
    const MtLineSegment MoveSphereLS(spos, spos + v0);
    switch (vid) {
    case 1:
    case 3: {
        const MtCapsule TriEdgeCapsule(tri.p0, tri.p1, r);
        ret = find(MoveSphereLS, TriEdgeCapsule, pSphere_t, &contact, nullptr);
        break;
    }
    case 4:
    case 5: {
        const MtCapsule TriEdgeCapsule(tri.p1, tri.p2, r);
        ret = find(MoveSphereLS, TriEdgeCapsule, pSphere_t, &contact, nullptr);
        break;
    }
    case 2:
    case 6: {
        const MtCapsule TriEdgeCapsule(tri.p2, tri.p0, r);
        ret = find(MoveSphereLS, TriEdgeCapsule, pSphere_t, &contact, nullptr);
        break;
    }
    }
    const MtVector3 HitPos = contact.pos + contact.normal * sphere.r;
    if (pSphereContact != nullptr) {
        pSphereContact->initialize(HitPos, contact.normal, contact.distance, contact.toi, ret);
    }
    if (pTriangleContact != nullptr) {
        pTriangleContact->initialize(HitPos, -contact.normal, contact.distance, contact.toi, ret);
    }
    return ret;
}

bool MtCollision::find(const MtSphere& sphere, const MtTriangle& tri, const MtVector3& triNormal, const MtVector3& v0, MtContact& contact, const bool FlgEdgeEnable0, const bool FlgEdgeEnable1, const bool FlgEdgeEnable2) {
    const MtPlane plane(triNormal, tri.p0);
    const MtVector3& spos = sphere.getPosFast();
    const f32 r = sphere.r;
    bool ret = find(sphere, plane, v0, nullptr, &contact, nullptr);
    if (!ret) {
        return false;
    }
    const u32 vid = getCoGIdFast(tri, contact.pos);
    if (vid == 0) {
        return true;
    }
    if (intersect(tri, sphere)) {
        if (contact.toi == 0.0f) {
            closest(tri, sphere, nullptr, &contact);
        }
        return true;
    }
    const MtLineSegment MoveSphereSeg(spos, spos + v0);
    if (MoveSphereSeg.isDegeneracy(1.1920929e-07f)) {
        return closest(tri, sphere, nullptr, &contact);
    }
    MtLineSegment CheckEdgeLS;
    MtCapsule CheckEdgeCapsule;
    bool FlgEnableLastEdgeCheck = false;
    switch (vid) {
    case 1:
    case 3:
        if (!FlgEdgeEnable0) {
            CheckEdgeLS.initialize(tri.p0, tri.p1);
            FlgEnableLastEdgeCheck = true;
        } else {
            CheckEdgeCapsule.initialize(tri.p0, tri.p1, r);
        }
        break;
    case 4:
    case 5:
        if (!FlgEdgeEnable1) {
            CheckEdgeLS.initialize(tri.p1, tri.p2);
            FlgEnableLastEdgeCheck = true;
        } else {
            CheckEdgeCapsule.initialize(tri.p1, tri.p2, r);
        }
        break;
    case 2:
    case 6:
        if (!FlgEdgeEnable2) {
            CheckEdgeLS.initialize(tri.p2, tri.p0);
            FlgEnableLastEdgeCheck = true;
        } else {
            CheckEdgeCapsule.initialize(tri.p2, tri.p0, r);
        }
        break;
    }
    if (FlgEnableLastEdgeCheck) {
        const f32 distSq = sqrDistance(CheckEdgeLS, contact.pos, nullptr);
        return distSq < 0.001f;
    }
    ret = find(MoveSphereSeg, CheckEdgeCapsule, nullptr, &contact, nullptr);
    contact.pos += contact.normal * sphere.r;
    return ret;
}

bool MtCollision::findCore(const MtSphere& sphere, const MtRect3D_XZ& rect3dXZ, const MtVector3& v, MtContact& contact, u32& vid, bool FlgBackCulling) {
    const MtVector3 vN = v.normalize();
    if (FlgBackCulling) {
        if (vN.innerProduct(MtVector3::AxisY) > 0.0f) {
            return false;
        }
    }
    const MtPlane rect3dXZPlane = rect3dXZ.getPlane();
    if (!find(sphere, rect3dXZPlane, v, nullptr, &contact, nullptr)) {
        return false;
    }
    vid = getRect3dXZVoronoiID(rect3dXZ, contact.pos);
    bool FlgTypeEdge;
    MtCapsule edgeCapsule;
    MtSphere vertexSphere;
    switch (vid) {
    case 0:
        return true;
    case 1:
        edgeCapsule.initialize(rect3dXZ.getVertex3D_LT(), rect3dXZ.getVertex3D_LB(), sphere.r);
        FlgTypeEdge = true;
        break;
    case 2:
        edgeCapsule.initialize(rect3dXZ.getVertex3D_RT(), rect3dXZ.getVertex3D_RB(), sphere.r);
        FlgTypeEdge = true;
        break;
    case 4:
        edgeCapsule.initialize(rect3dXZ.getVertex3D_LT(), rect3dXZ.getVertex3D_RT(), sphere.r);
        FlgTypeEdge = true;
        break;
    case 8:
        edgeCapsule.initialize(rect3dXZ.getVertex3D_LB(), rect3dXZ.getVertex3D_RB(), sphere.r);
        FlgTypeEdge = true;
        break;
    case 5:
        vertexSphere.initialize(rect3dXZ.getVertex3D_LT(), sphere.r);
        FlgTypeEdge = false;
        break;
    case 9:
        vertexSphere.initialize(rect3dXZ.getVertex3D_LB(), sphere.r);
        FlgTypeEdge = false;
        break;
    case 6:
        vertexSphere.initialize(rect3dXZ.getVertex3D_RT(), sphere.r);
        FlgTypeEdge = false;
        break;
    case 10:
        vertexSphere.initialize(rect3dXZ.getVertex3D_RB(), sphere.r);
        FlgTypeEdge = false;
        break;
    default:
        return false;
    }
    const MtLineSegment CheckLS(sphere.getPosFast(), sphere.getPosFast() + v);
    bool FlgTypeClosest = false;
    if (FlgTypeEdge) {
        if (closest(edgeCapsule, CheckLS.p0, &contact)) {
            FlgTypeClosest = true;
        } else {
            if (!find(CheckLS, edgeCapsule, nullptr, &contact, nullptr)) {
                return false;
            }
        }
    } else {
        if (closest(vertexSphere, CheckLS.p0, &contact)) {
            FlgTypeClosest = true;
        } else {
            if (!find(CheckLS, vertexSphere, nullptr, &contact, nullptr)) {
                return false;
            }
        }
    }
    if (FlgTypeClosest) {
        contact.pos += contact.normal * contact.distance;
        contact.normal = -contact.normal;
    } else {
        contact.pos += contact.normal * sphere.r;
    }
    return true;
}

bool MtCollision::findCore(const MtSphere& sphere, const MtCollisionUtil::MtRect3DC& rect3D, const MtVector3& v, MtContact& contact, u32& vid, bool FlgBackCulling) {
    const MtVector3& rect3DNormal = rect3D.getNormal();
    const MtVector3 vN = v.normalize();
    if (FlgBackCulling) {
        if (vN.innerProduct(rect3DNormal) > 0.0f) {
            return false;
        }
    }
    const MtPlane rect3DPlane(rect3DNormal, rect3D.getVertexLT());
    if (!find(sphere, rect3DPlane, v, nullptr, &contact, nullptr)) {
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
    const MtLineSegment CheckLS(sphere.getPosFast(), sphere.getPosFast() + v);
    bool FlgTypeClosest = false;
    if (FlgTypeEdge) {
        if (closest(edgeCapsule, CheckLS.p0, &contact)) {
            FlgTypeClosest = true;
        } else {
            if (!find(CheckLS, edgeCapsule, nullptr, &contact, nullptr)) {
                return false;
            }
        }
    } else {
        if (closest(vertexSphere, CheckLS.p0, &contact)) {
            FlgTypeClosest = true;
        } else {
            if (!find(CheckLS, vertexSphere, nullptr, &contact, nullptr)) {
                return false;
            }
        }
    }
    if (FlgTypeClosest) {
        contact.pos += contact.normal * contact.distance;
        contact.normal = -contact.normal;
    } else {
        contact.pos -= contact.normal * sphere.r;
    }
    return true;
}

bool MtCollision::find(const MtCapsule& capsule, const MtSphere& Sphere, const MtVector3& v0, f32* pCap_t, MtContact* pCapsuleContact, MtContact* pSphereContact) {
    const MtVector3 t1 = capsule.p1 - capsule.p0;
    if (t1.x * t1.x + t1.y * t1.y + t1.z * t1.z < 1.1920929e-07f) {
        return find(capsule.getSpherePoint0(), Sphere, v0, pCap_t, pCapsuleContact, pSphereContact);
    }
    return findCapsuleCoreGJK<MtSphere>(capsule, Sphere, v0, pCap_t, pCapsuleContact, pSphereContact);
}

bool MtCollision::find(const MtCapsule& capsule, const MtCapsule& Capsule, const MtVector3& v0, f32* pCap0_t, MtContact* pCapsule0Contact, MtContact* pCapsule1Contact) {
    const f32 t1 = (capsule.p1 - capsule.p0).lengthSq();
    const f32 t2 = (Capsule.p1 - Capsule.p0).lengthSq();
    if (1.1920929e-7f > t1) {
        if (1.1920929e-7f > t2) {
            return find(capsule.getSpherePoint0(), Capsule.getSpherePoint0(), v0, pCap0_t, pCapsule0Contact, pCapsule1Contact);
        }
        return find(capsule.getSpherePoint0(), Capsule, v0, pCap0_t, pCapsule0Contact, pCapsule1Contact);
    }
    if (1.1920929e-7f > t2) {
        return findCapsuleCoreGJK(capsule, Capsule.getSpherePoint0(), v0, pCap0_t, pCapsule0Contact, pCapsule1Contact);
    }
    return findCapsuleCoreGJK(capsule, Capsule, v0, pCap0_t, pCapsule0Contact, pCapsule1Contact);
}

bool MtCollision::find(const MtCapsule& capsule, const MtAABB& AABB, const MtVector3& v0, f32* pCap_t, MtContact* pCapsuleContact, MtContact* pAABBContact) {
    const MtVector3 t1 = capsule.p1 - capsule.p0;
    if (t1.x * t1.x + t1.y * t1.y + t1.z * t1.z < 1.1920929e-07f) {
        return find(capsule.getSpherePoint0(), AABB, v0, pCap_t, pCapsuleContact, pAABBContact);
    }
    return findCapsuleCoreGJK<MtAABB>(capsule, AABB, v0, pCap_t, pCapsuleContact, pAABBContact);
}

bool MtCollision::find(const MtCapsule& capsule, const MtOBB& OBB, const MtVector3& v0, f32* pCap_t, MtContact* pCapsuleContact, MtContact* pOBBContact) {
    const MtVector3 t1 = capsule.p1 - capsule.p0;
    if (t1.x * t1.x + t1.y * t1.y + t1.z * t1.z < 1.1920929e-07f) {
        return find(capsule.getSpherePoint0(), OBB, v0, pCap_t, pCapsuleContact, pOBBContact);
    }
    return findCapsuleCoreGJK<MtOBB>(capsule, OBB, v0, pCap_t, pCapsuleContact, pOBBContact);
}

bool MtCollision::find(const MtCapsule& capsule, const MtTriangle& Triangle, const MtVector3& v0, f32* pCap_t, MtContact* pCapsuleContact, MtContact* pTriangleContact) {
    const MtVector3 t1 = capsule.p1 - capsule.p0;
    if (t1.x * t1.x + t1.y * t1.y + t1.z * t1.z < 1.1920929e-07f) {
        return find(capsule.getSpherePoint0(), Triangle, v0, pCap_t, pCapsuleContact, pTriangleContact);
    }
    return findCapsuleCoreGJK<MtTriangle>(capsule, Triangle, v0, pCap_t, pCapsuleContact, pTriangleContact);
}

__attribute__((weak)) bool MtCollision::findCore(const MtCapsule& capsule, const MtRect3D_XZ& rect3dXZ, const MtVector3& v, MtContact& contact, u32& vid, bool FlgBackCulling) {
    DDON_STUB("MtCollision::findCore")
    return {};
}

__attribute__((weak)) bool MtCollision::findCore(const MtCapsule& capsule, const MtCollisionUtil::MtRect3DC& rect3D, const MtVector3& v, MtContact& contact, u32& vid, bool FlgBackCulling) {
    DDON_STUB("MtCollision::findCore")
    return {};
}

bool MtCollision::find(const MtLine& line, const MtPlane& plane, const MtVector3& CircleCenter, const f32 CircleRadius) {
    f32 t0 = 0.0f;
    if (!intersect(line, plane, t0)) {
        return false;
    }
    MtVector3 tmp;
    tmp.x = line.from.x + line.dir.x * t0;
    tmp.y = line.from.y + line.dir.y * t0;
    tmp.z = line.from.z + line.dir.z * t0;
    tmp.x -= CircleCenter.x;
    tmp.y -= CircleCenter.y;
    tmp.z -= CircleCenter.z;
    return tmp.x * tmp.x + tmp.y * tmp.y + tmp.z * tmp.z < CircleRadius * CircleRadius;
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

bool MtCollision::find(const MtRay& ray, const MtPlane& plane, const MtVector3& CircleCenter, const f32 CircleRadius) {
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

bool MtCollision::find(const MtLineSegment& ls, const MtPlane& plane, const MtVector3& CircleCenter, const f32 CircleRadius) {
    f32 t0 = 0.0f;
    if (!intersect(ls, plane, t0, 1.1920929e-07f)) {
        return false;
    }
    const f32 t1 = ls.p1.x - ls.p0.x, t7 = ls.p1.y - ls.p0.y, t8 = ls.p1.z - ls.p0.z;
    const f32 t2 = 1.0f / __builtin_sqrtf(t1 * t1 + t7 * t7 + t8 * t8);
    const f32 t3 = ls.p0.z + t0 * (t8 * t2);
    const f32 t4 = ls.p0.y + t0 * (t7 * t2);
    const f32 t5 = ls.p0.x + t0 * (t1 * t2);
    const f32 t6 = t5 - CircleCenter.x, t9 = t4 - CircleCenter.y, t10 = t3 - CircleCenter.z;
    return t6 * t6 + t9 * t9 + t10 * t10 < CircleRadius * CircleRadius;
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

template <typename CONVEX_TYPE>
bool MtCollision::findCapsuleCoreGJK(const MtCapsule& capsule, const CONVEX_TYPE& geom1, const MtVector3& v0, f32* pCap_t, MtContact* pCapsuleContact, MtContact* pGeom1Contact) {
    if (closest(capsule, geom1, pCapsuleContact, pGeom1Contact)) {
        if (pCap_t != nullptr) {
            *pCap_t = 0.0f;
        }
        return true;
    }
    if (v0.lengthSq() < 0.001f) {
        return false;
    }
    MtCollisionGjk gjk(FINDCORE_CAPSULE_EPSILON, FINDCORE_CAPSULE_ITERATION, 0.001f, 0.001f);
    MtContact contactGJK;
    bool ret = gjk.calcTOITemplateV1(capsule, geom1, v0, &contactGJK, nullptr);
    if (!ret) {
        return false;
    }
    f32 t = 0.0f;
    const MtLineSegment& CapsuleAxis = capsule.getAxisFast();
    const MtLineSegment HitCapsuleAxis = CapsuleAxis + v0 * contactGJK.toi;
    MtSphere LastHitCheckSphere;
    if ((HitCapsuleAxis.p1 - HitCapsuleAxis.p0).lengthSq() < FLT_EPSILON) {
        LastHitCheckSphere.initialize(capsule.p0, capsule.r);
    } else {
        closest(geom1, HitCapsuleAxis, nullptr, &t);
        LastHitCheckSphere.initialize(CapsuleAxis.getPos(t), capsule.r);
    }
    return find(LastHitCheckSphere, geom1, v0, pCap_t, pCapsuleContact, pGeom1Contact);
}

template bool MtCollision::findCapsuleCoreGJK(const MtCapsule&, const MtSphere&, const MtVector3&, float*, MtContact*, MtContact*);

template bool MtCollision::findCapsuleCoreGJK(const MtCapsule&, const MtCapsule&, const MtVector3&, float*, MtContact*, MtContact*);

template bool MtCollision::findCapsuleCoreGJK(const MtCapsule&, const MtAABB&, const MtVector3&, float*, MtContact*, MtContact*);

template bool MtCollision::findCapsuleCoreGJK(const MtCapsule&, const MtOBB&, const MtVector3&, float*, MtContact*, MtContact*);

template bool MtCollision::findCapsuleCoreGJK(const MtCapsule&, const MtTriangle&, const MtVector3&, float*, MtContact*, MtContact*);

template MtCollisionUtil::EpaFace* MtCollisionEpa<MtAABB, MtTriangle>::addFace(unsigned short, unsigned short, unsigned short);

template bool MtCollisionEpa<MtAABB, MtTriangle>::getPenetrateDepth(MtCollisionUtil::MtMinkowskiDiffBase<MtAABB, MtTriangle>&, MtCollisionUtil::MtSimplexSolver&, MtContact&, MtContact&);

template bool MtCollisionEpa<MtAABB, MtTriangle>::isInsideOriginInTetrahedron(const MtVector3&, const MtVector3&, const MtVector3&, const MtVector3&);

template bool MtCollisionEpa<MtAABB, MtTriangle>::makeFirstConvex(MtCollisionUtil::MtMinkowskiDiffBase<MtAABB, MtTriangle>&, MtCollisionUtil::MtSimplexSolver&);

template const MtVector3& MtCollisionEpa<MtAABB, MtTriangle>::addVertex(MtCollisionUtil::MtMinkowskiDiffBase<MtAABB, MtTriangle>&, const MtVector3&);

template void MtCollisionEpa<MtAABB, MtTriangle>::searchExpandEdge(MtCollisionUtil::EpaFace&, unsigned int, const MtVector3&, unsigned int);

template bool MtCollisionGjk::calcTOICoreTemplate<MtCollisionUtil::MtMinkowskiDiffBase<MtCapsule, MtCollisionUtil::MtRect3DC> >(MtCollisionUtil::MtMinkowskiDiffBase<MtCapsule, MtCollisionUtil::MtRect3DC>&, const MtVector3&, MtCollisionUtil::MtSimplexSolver&, MtContact*, MtContact*);

template bool MtCollisionGjk::calcTOICoreTemplate<MtCollisionUtil::MtMinkowskiDiffBase<MtCapsule, MtRect3D_XZ> >(MtCollisionUtil::MtMinkowskiDiffBase<MtCapsule, MtRect3D_XZ>&, const MtVector3&, MtCollisionUtil::MtSimplexSolver&, MtContact*, MtContact*);

template bool MtCollisionGjk::calcTOICoreTemplate<MtCollisionUtil::MtMinkowskiDiffBase<MtCapsule, MtTriangle> >(MtCollisionUtil::MtMinkowskiDiffBase<MtCapsule, MtTriangle>&, const MtVector3&, MtCollisionUtil::MtSimplexSolver&, MtContact*, MtContact*);

template bool MtCollisionGjk::calcTOICoreTemplate<MtCollisionUtil::MtMinkowskiDiffBase<MtCapsule, MtOBB> >(MtCollisionUtil::MtMinkowskiDiffBase<MtCapsule, MtOBB>&, const MtVector3&, MtCollisionUtil::MtSimplexSolver&, MtContact*, MtContact*);

template bool MtCollisionGjk::calcTOICoreTemplate<MtCollisionUtil::MtMinkowskiDiffBase<MtCapsule, MtAABB> >(MtCollisionUtil::MtMinkowskiDiffBase<MtCapsule, MtAABB>&, const MtVector3&, MtCollisionUtil::MtSimplexSolver&, MtContact*, MtContact*);

template bool MtCollisionGjk::calcTOICoreTemplate<MtCollisionUtil::MtMinkowskiDiffBase<MtCapsule, MtSphere> >(MtCollisionUtil::MtMinkowskiDiffBase<MtCapsule, MtSphere>&, const MtVector3&, MtCollisionUtil::MtSimplexSolver&, MtContact*, MtContact*);

template bool MtCollisionGjk::calcTOICoreTemplate<MtCollisionUtil::MtMinkowskiDiffBase<MtAABB, MtTriangle> >(MtCollisionUtil::MtMinkowskiDiffBase<MtAABB, MtTriangle>&, const MtVector3&, MtCollisionUtil::MtSimplexSolver&, MtContact*, MtContact*);

template <typename CONVEX0, typename CONVEX1>
bool MtCollisionGjk::closest(const CONVEX0& Geom0, const CONVEX1& Geom1, MtContact* pContact0, MtContact* pContact1) {
    MtCollisionUtil::MtMinkowskiDiffBase<CONVEX0, CONVEX1> cso(&Geom0, &Geom1);
    mSolver.init();
    const MtVector3 pos0 = Geom0.getInternalPos();
    const MtVector3 pos1 = Geom1.getInternalPos();
    const MtVector3 csoCenter = -(pos1 - pos0);
    MtVector3 SeparateAxisN = csoCenter.normalize();
    MtVector3 SeparateAxis = csoCenter;
    MtVector3 w = cso.getSupportMargin(-SeparateAxisN);
    MtVector3 v0 = cso.getLastSupportA();
    MtVector3 v1 = cso.getLastSupportB();
    for (u32 i = 0; i < mIteration; i++) {
        if (isEndGjkLoop(SeparateAxis, w, 0.0001f)) {
            if (i == 0) {
                mSolver.addVertex(w, v0, v1);
            }
            break;
        }
        if (!mSolver.addVertex(w, v0, v1)) {
            break;
        }
        testDrawSolverVertex(mSolver, i, MtVector3::Zero);
        if (!mSolver.update(SeparateAxis, i)) {
            return false;
        }
        if (mEpsilon > SeparateAxis.lengthSq()) {
            break;
        }
        SeparateAxisN = SeparateAxis.normalizeFast();
        w = cso.getSupportMargin(-SeparateAxisN);
        v0 = cso.getLastSupportA();
        v1 = cso.getLastSupportB();
    }
    bool FlgHit = false;
    if (mEpsilon > SeparateAxis.lengthSq()) {
        FlgHit = true;
    }
    if (FlgHit) {
        if (pContact0 != nullptr || pContact1 != nullptr) {
            MtCollisionEpa<CONVEX0, CONVEX1> epa(mEpaEpsilon);
            MtContact contactA;
            MtContact contactB;
            const bool FlgRet = epa.getPenetrateDepth(cso, mSolver, contactA, contactB);
            if (pContact0 != nullptr) {
                *pContact0 = contactA;
            }
            if (pContact1 != nullptr) {
                *pContact1 = contactB;
            }
            return FlgRet;
        }
        return true;
    }
    if (pContact0 != nullptr || pContact1 != nullptr) {
        MtVector3 posA;
        MtVector3 posB;
        MtVector3 normalA;
        MtVector3 normalB;
        mSolver.getClosestPosRegistedSimplex(posA, posB, normalA, normalB, MtVector3::Zero, MtVector3::Zero);
        if (pContact0 != nullptr) {
            pContact0->initialize(posA, normalA.normalize(), normalA.length(), 0.0f, false);
        }
        if (pContact1 != nullptr) {
            pContact1->initialize(posB, normalB.normalize(), normalB.length(), 0.0f, false);
        }
    }
    return false;
}

template bool MtCollisionGjk::closest(const MtAABB&, const MtTriangle&, MtContact*, MtContact*);

template MtVector3 MtCollisionUtil::MtMinkowskiDiffBase<MtCapsule, MtOBB>::getSupportMargin(const MtVector3&);

