// Reconstructed from the game's DWARF debug information.
#include <new>
#include <float.h>
#include "MtCollision.h"
#include "MtCollisionDefine.h"
#include "MtMath.h"
#include "MtPrimitive3D.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

bool MtCollision::closestXZ(const MtSphere& s0, const MtSphere& s1, MtContact* pSphere0Contact, MtContact* pSphere1Contact) {
    MtContact contact00;
    MtContact contact01;
    const bool FlgHit = closest(s0, s1, &contact00, &contact01);
    if (!FlgHit) {
        if (pSphere0Contact != nullptr) {
            *pSphere0Contact = contact00;
        }
        if (pSphere1Contact != nullptr) {
            *pSphere1Contact = contact01;
        }
        return false;
    }
    MtVector3 normalXZ(contact00.normal.x, 0.0f, contact00.normal.z);
    if (normalXZ.lengthSq() < 1.1920929e-07f) {
        normalXZ = MtVector3::AxisX;
    }
    const f32 normalXZLen = normalXZ.length();
    const MtVector3 PushDirection = normalXZ * (1.0f / normalXZLen);
    const f32 PushLen = contact00.distance + (s0.r + s1.r) * 2.0f;
    const MtVector3 PushVector = PushDirection * PushLen;
    MtVector3 PushVectorM = PushVector * -2.0f;
    const MtSphere PushedShape = s1 + PushVector;
    MtContact contact10;
    MtContact contact11;
    find(PushedShape, s0, PushVectorM, nullptr, &contact10, &contact11);
    const MtVector3 PushVectorT = PushVectorM.normalize() * contact10.toi;
    const MtVector3 normalD = PushedShape.getPosFast() + PushVectorT - s1.getPosFast();
    const f32 normalDLen = normalD.length();
    const MtVector3 normalDN = normalD.normalize();
    if (pSphere0Contact != nullptr) {
        pSphere0Contact->initialize(contact10.pos, normalDN, -normalDLen, 0.0f, true);
    }
    if (pSphere1Contact != nullptr) {
        pSphere1Contact->initialize(contact10.pos - normalDN * normalDLen, -normalDN, -normalDLen, 0.0f, true);
    }
    return true;
}

MtVector3 MtCollision::closestXZCapsule_CreateRepairNormalXZ(const MtLineSegment& capsuleAxis, const MtVector3& capsuleAxisVec, const MtVector3& BasePos) {
    const f32 LsRatio = getLineRatio(capsuleAxis, BasePos);
    const MtVector3 nposLS = capsuleAxisVec * LsRatio + capsuleAxis.p0;
    const MtVector3 dir = nposLS - BasePos;
    MtVector3 normalXZ;
    if (dir.lengthSq() < FLT_EPSILON) {
        const f32 dot = capsuleAxisVec.innerProduct(MtVector3::AxisX);
        const f32 dotA = fabsf(dot);
        const MtVector3& UseBaseVector = dotA > 0.999f ? MtVector3::AxisY : MtVector3::AxisX;
        const MtVector3 crossAxis_Base = capsuleAxisVec.outerProduct(UseBaseVector);
        const MtVector3 normalNew = crossAxis_Base.outerProduct(capsuleAxisVec);
        normalXZ = MtVector3(normalNew.x, 0.0f, normalNew.z);
    } else {
        const MtVector3 normalNew = capsuleAxisVec.outerProduct(dir);
        normalXZ = MtVector3(normalNew.x, 0.0f, normalNew.z);
    }
    normalXZ = normalXZ.normalize();
    return normalXZ;
}

bool MtCollision::closestXZ(const MtCapsule& capsule, const MtSphere& sphere, MtContact* pCapsuleContact, MtContact* pSphereContact) {
    const MtLineSegment& capsuleAxis = capsule.getAxisFast();
    const MtVector3 capsuleAxisVec = capsuleAxis.getDirNoNormalize();
    const f32 capsuleAxisVecLen = capsuleAxisVec.length();
    if (capsuleAxisVec.lengthSq() < 1.1920929e-07f) {
        const MtSphere& s0 = capsule.getSpherePoint0();
        return closestXZ(s0, sphere, pCapsuleContact, pSphereContact);
    }
    MtContact contact00, contact01;
    const bool FlgHit = closest(capsule, sphere, &contact00, &contact01);
    if (!FlgHit || contact00.normal.y == 0.0f) {
        if (pCapsuleContact != nullptr) {
            *pCapsuleContact = contact00;
        }
        if (pSphereContact != nullptr) {
            *pSphereContact = contact01;
        }
        return FlgHit;
    }
    MtVector3 normalXZ(contact00.normal.x, 0.0f, contact00.normal.z);
    if (normalXZ.lengthSq() < 1.1920929e-07f) {
        normalXZ = closestXZCapsule_CreateRepairNormalXZ(capsuleAxis, capsuleAxisVec, sphere.getPosFast());
    }
    const f32 normalXZLen = normalXZ.length();
    const MtVector3 PushDirection = normalXZ * (1.0f / normalXZLen);
    const f32 PushLen = capsuleAxisVecLen + (capsule.r + sphere.r) * 2.0f + contact00.distance;
    const MtVector3 PushVector = PushDirection * PushLen;
    MtVector3 PushVectorM = PushVector * -2.0f;
    const MtSphere PushedShape = sphere + PushVector;
    MtContact contact10;
    MtContact contact11;
    find(PushedShape, capsule, PushVectorM, nullptr, &contact10, &contact11);
    const MtVector3 PushVectorT = PushVectorM.normalize() * contact10.toi;
    const MtVector3 normalD = PushedShape.getPosFast() + PushVectorT - sphere.getPosFast();
    const f32 normalDLen = normalD.length();
    const MtVector3 normalDN = normalD.normalize();
    if (pCapsuleContact != nullptr) {
        pCapsuleContact->initialize(contact10.pos, normalDN, -normalDLen, 0.0f, true);
    }
    if (pSphereContact != nullptr) {
        pSphereContact->initialize(contact10.pos - normalDN * normalDLen, -normalDN, -normalDLen, 0.0f, true);
    }
    return true;
}

bool MtCollision::closestXZ(const MtCapsule& c0, const MtCapsule& c1, MtContact* pCapsule0Contact, MtContact* pCapsule1Contact) {
    const MtLineSegment& capsule0Axis = c0.getAxisFast();
    const MtVector3 capsule0AxisVec = capsule0Axis.getDirNoNormalize();
    const MtVector3 capsule1AxisVec = c1.p1 - c1.p0;
    const f32 capsule1AxisVecLen = capsule1AxisVec.length();
    const MtLineSegment& capsule1Axis = c1.getAxisFast();
    const bool FlgDegeneracy0 = capsule0Axis.isDegeneracy(1.1920929e-07f);
    const bool FlgDegeneracy1 = capsule1Axis.isDegeneracy(1.1920929e-07f);
    if (FlgDegeneracy0) {
        const MtSphere s0 = c0.getSpherePoint0();
        if (FlgDegeneracy1) {
            const MtSphere s1 = c1.getSpherePoint0();
            return closestXZ(s0, s1, pCapsule0Contact, pCapsule1Contact);
        }
        return closestXZ(c1, s0, pCapsule1Contact, pCapsule0Contact);
    }
    if (FlgDegeneracy1) {
        const MtSphere s1 = c1.getSpherePoint0();
        return closestXZ(c0, s1, pCapsule0Contact, pCapsule1Contact);
    }
    MtContact contact00, contact01;
    const bool FlgHit = closest(c0, c1, &contact00, &contact01);
    if (!FlgHit || contact00.normal.y == 0.0f) {
        if (pCapsule0Contact != nullptr) {
            pCapsule0Contact->initialize(contact00);
        }
        if (pCapsule1Contact != nullptr) {
            pCapsule1Contact->initialize(contact01);
        }
        return FlgHit;
    }
    MtVector3 normalXZ(contact00.normal.x, 0.0f, contact00.normal.z);
    if (normalXZ.lengthSq() < 1.1920929e-07f) {
        normalXZ = closestXZCapsule_CreateRepairNormalXZ(capsule0Axis, capsule0AxisVec, contact01.pos);
    }
    const f32 normalXZLen = normalXZ.length();
    const MtVector3 PushDirection = normalXZ * (1.0f / normalXZLen);
    const f32 PushLen = capsule1AxisVecLen + (c0.r + c1.r) * 2.0f;
    const MtVector3 PushVector = PushDirection * PushLen;
    MtVector3 PushVectorM = PushVector * -2.0f;
    const MtCapsule PushedShape = c1 + PushVector;
    MtContact contact10;
    MtContact contact11;
    find(PushedShape, c0, PushVectorM, nullptr, &contact10, &contact11);
    const MtVector3 PushVectorT = PushVectorM.normalize() * contact10.toi;
    const MtVector3 normalD = PushedShape.p0 + PushVectorT - c1.p0;
    const f32 normalDLen = normalD.length();
    const MtVector3 normalDN = normalD.normalize();
    if (pCapsule0Contact != nullptr) {
        pCapsule0Contact->initialize(contact10.pos, normalDN, -normalDLen, 0.0f, true);
    }
    if (pCapsule1Contact != nullptr) {
        pCapsule1Contact->initialize(contact10.pos - normalDN * normalDLen, -normalDN, -normalDLen, 0.0f, true);
    }
    return true;
}

bool MtCollision::closestXZ(const MtCapsule& capsule, const MtAABB& aabb, MtContact* pCapsuleContact, MtContact* pAABBContact) {
    const MtLineSegment& capsuleAxis = capsule.getAxisFast();
    const MtVector3 capsuleAxisVec = capsuleAxis.getDirNoNormalize();
    const f32 capsuleAxisVecLen = capsuleAxisVec.length();
    if (capsuleAxisVec.lengthSq() < 1.1920929e-07f) {
        const MtSphere& s0 = capsule.getSpherePoint0();
        return closestXZ(aabb, s0, pAABBContact, pCapsuleContact);
    }
    MtContact contact01, contact00;
    const bool FlgHit = closest(aabb, capsule, &contact00, &contact01);
    if (!FlgHit || contact01.normal.y == 0.0f) {
        if (pCapsuleContact != nullptr) {
            *pCapsuleContact = contact01;
        }
        if (pAABBContact != nullptr) {
            *pAABBContact = contact00;
        }
        return FlgHit;
    }
    MtVector3 normalXZ(contact00.normal.x, 0.0f, contact00.normal.z);
    if (normalXZ.lengthSq() < 1.1920929e-07f) {
        normalXZ = closestXZCapsule_CreateRepairNormalXZ(capsuleAxis, capsuleAxisVec, contact00.pos);
    }
    const f32 normalXZLen = normalXZ.length();
    const MtVector3 PushDirection = normalXZ * (1.0f / normalXZLen);
    const f32 PushLen = capsuleAxisVecLen + (capsule.r + aabb.getExtent().length()) * 2.0f;
    const MtVector3 PushVector = PushDirection * PushLen;
    MtVector3 PushVectorM = PushVector * -2.0f;
    const MtCapsule PushedShape = capsule + PushVector;
    MtContact contact10;
    MtContact contact11;
    find(PushedShape, aabb, PushVectorM, nullptr, &contact10, &contact11);
    const MtVector3 PushVectorT = PushVectorM.normalize() * contact10.toi;
    const MtVector3 normalD = PushedShape.p0 + PushVectorT - capsule.p0;
    const f32 normalDLen = normalD.length();
    const MtVector3 normalDN = normalD.normalize();
    if (pCapsuleContact != nullptr) {
        pCapsuleContact->initialize(contact10.pos - normalDN * normalDLen, -normalDN, -normalDLen, 0.0f, true);
    }
    if (pAABBContact != nullptr) {
        pAABBContact->initialize(contact10.pos, normalDN, -normalDLen, 0.0f, true);
    }
    return true;
}

bool MtCollision::closestXZ(const MtCapsule& capsule, const MtOBB& obb, MtContact* pCapsuleContact, MtContact* pOBBContact) {
    const MtLineSegment& capsuleAxis = capsule.getAxisFast();
    const MtVector3 capsuleAxisVec = capsuleAxis.getDirNoNormalize();
    const f32 capsuleAxisVecLen = capsuleAxisVec.length();
    if (capsuleAxisVec.lengthSq() < 1.1920929e-07f) {
        const MtSphere& s0 = capsule.getSpherePoint0();
        return closestXZ(obb, s0, pOBBContact, pCapsuleContact);
    }
    MtContact contact01, contact00;
    const bool FlgHit = closest(obb, capsule, &contact00, &contact01);
    if (!FlgHit || contact01.normal.y == 0.0f) {
        if (pCapsuleContact != nullptr) {
            *pCapsuleContact = contact01;
        }
        if (pOBBContact != nullptr) {
            *pOBBContact = contact00;
        }
        return FlgHit;
    }
    MtVector3 normalXZ(contact00.normal.x, 0.0f, contact00.normal.z);
    if (normalXZ.lengthSq() < 1.1920929e-07f) {
        normalXZ = closestXZCapsule_CreateRepairNormalXZ(capsuleAxis, capsuleAxisVec, contact00.pos);
    }
    const f32 normalXZLen = normalXZ.length();
    const MtVector3 PushDirection = normalXZ * (1.0f / normalXZLen);
    const f32 PushLen = capsuleAxisVecLen + (capsule.r + obb.extent.length()) * 2.0f;
    const MtVector3 PushVector = PushDirection * PushLen;
    MtVector3 PushVectorM = PushVector * -2.0f;
    const MtCapsule PushedShape = capsule + PushVector;
    MtContact contact10;
    MtContact contact11;
    find(PushedShape, obb, PushVectorM, nullptr, &contact10, &contact11);
    const MtVector3 PushVectorT = PushVectorM.normalize() * contact10.toi;
    const MtVector3 normalD = PushedShape.p0 + PushVectorT - capsule.p0;
    const f32 normalDLen = normalD.length();
    const MtVector3 normalDN = normalD.normalize();
    if (pCapsuleContact != nullptr) {
        pCapsuleContact->initialize(contact10.pos - normalDN * normalDLen, -normalDN, -normalDLen, 0.0f, true);
    }
    if (pOBBContact != nullptr) {
        pOBBContact->initialize(contact10.pos, normalDN, -normalDLen, 0.0f, true);
    }
    return true;
}

bool MtCollision::closestXZ(const MtAABB& aabb, const MtVector3& pos, MtContact* pAABBContact) {
    if (!closestCommon(aabb, pos, pAABBContact)) {
        return false;
    }
    const MtVector3 center = (aabb.minpos + aabb.maxpos) * 0.5f;
    const MtVector3 vec = pos - center;
    MtVector3 SurfaceNormal[3], SurfaceDist;
    aabb.getCandidateSurfaceAABB(vec, SurfaceNormal, SurfaceDist);
    MtVector3 dists;
    dists.x = pos.innerProduct(SurfaceNormal[0]);
    dists.y = pos.innerProduct(SurfaceNormal[1]);
    dists.z = pos.innerProduct(SurfaceNormal[2]);
    dists += SurfaceDist;
    dists.y = -3.40282347e+38f;
    const u32 MaxElemID = dists.x > dists.y ? (dists.x > dists.z ? 0 : 2) : (dists.y > dists.z ? 1 : 2);
    if (pAABBContact != nullptr) {
        pAABBContact->initialize(pos - SurfaceNormal[MaxElemID] * dists[MaxElemID], SurfaceNormal[MaxElemID], dists[MaxElemID], 0.0f, true);
    }
    return true;
}

bool MtCollision::closestXZ(const MtAABB& aabb, const MtSphere& sphere, MtContact* pAABBContact, MtContact* pSphereContact) {
    const MtVector3& spos = sphere.getPosFast();
    const f32 r = sphere.r;
    MtContact contact;
    if (!intersect(aabb, sphere)) {
        return closest(sphere, aabb, pSphereContact, pAABBContact);
    }
    const MtAABB aabbR(aabb.minpos - r, aabb.maxpos + r);
    closestXZ(aabbR, spos, &contact);
    const MtVector3 NearPosS = spos - contact.normal * r;
    const MtVector3 PushDirection = MtVector3(contact.normal.x, 0.0f, contact.normal.z);
    const MtVector3 PushVector = PushDirection * ((r + aabb.getExtent().length()) * 2.0f);
    MtVector3 PushVectorM = PushVector * -2.0f;
    const MtSphere PushedSphere(spos + PushVector, r);
    f32 t;
    find(PushedSphere, aabb, PushVectorM, &t, nullptr, nullptr);
    const MtVector3 PushVectorT = PushVectorM.normalize() * t;
    const MtVector3 normal = PushedSphere.getPosFast() + PushVectorT - spos;
    const f32 normalLen = normal.length();
    const MtVector3 normalN = normal.normalize();
    if (!intersect(spos, aabb)) {
        MtVector3 npos;
        sqrDistance(aabb, spos, npos);
        if (pAABBContact != nullptr) {
            pAABBContact->initialize(npos, normalN, -normalLen, 0.0f, true);
        }
        if (pSphereContact != nullptr) {
            pSphereContact->initialize(npos - normal, -normalN, -normalLen, 0.0f, true);
        }
    } else {
        if (pAABBContact != nullptr) {
            pAABBContact->initialize(NearPosS + normal, normalN, -normalLen, 0.0f, true);
        }
        if (pSphereContact != nullptr) {
            pSphereContact->initialize(NearPosS, -normalN, -normalLen, 0.0f, true);
        }
    }
    return true;
}

bool MtCollision::closestXZ(const MtOBB& obb, const MtSphere& sphere, MtContact* pOBBContact, MtContact* pSphereContact) {
    if (!intersect(obb, sphere)) {
        return closest(obb, sphere, pOBBContact, pSphereContact);
    }
    const MtVector3& pos = sphere.getPosFast();
    const MtPlane PlaneXZ(MtVector3::AxisY, pos);
    MtLineSegment aClipEdge[6];
    const u32 ClipEdgeNum = clipObbByPlane(obb, PlaneXZ, aClipEdge);
    u32 UseEdgeIndex = 0xffffffff;
    f32 NearestDistSq = 3.40282347e+38f;
    f32 NearestEdgeT = 3.40282347e+38f;
    for (u32 i = 0; i < ClipEdgeNum; i++) {
        f32 t = 0.0f;
        const f32 distSq = sqrDistance(aClipEdge[i], pos, &t);
        if (distSq >= NearestDistSq) {
            continue;
        }
        UseEdgeIndex = i;
        NearestDistSq = distSq;
        NearestEdgeT = t;
    }
    if (UseEdgeIndex == 0xffffffff) {
        return closest(obb, sphere, pOBBContact, pSphereContact);
    }
    const MtVector3 npos = aClipEdge[UseEdgeIndex].getPos(NearestEdgeT);
    const MtVector3 normal = npos - pos;
    const f32 normalLen = normal.length();
    const MtVector3 normalN = normal.normalize();
    const f32 PushLen = normalLen + sphere.r * 2.0f + obb.extent.length();
    const MtVector3 PushVec = -normalN * PushLen;
    const MtSphere spherePushed = sphere - PushVec;
    MtContact contact;
    find(spherePushed, obb, PushVec, nullptr, &contact, nullptr);
    const f32 r = sphere.r;
    const MtVector3 posFit = spherePushed.getPosFast() - normalN * contact.toi;
    const MtVector3 normalS = posFit - pos;
    const f32 normalSLen = normalS.length();
    const MtVector3 normalSN = normalS.normalize();
    const f32 distS = -normalSLen;
    if (pOBBContact != nullptr) {
        pOBBContact->initialize(posFit - normalSN * r, normalSN, distS, 0.0f, true);
    }
    if (pSphereContact != nullptr) {
        pSphereContact->initialize(pos - normalSN * r, -normalSN, distS, 0.0f, true);
    }
    return true;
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

