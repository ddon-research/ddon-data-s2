// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtCollision.h"
#include "MtCollisionDefine.h"
#include "MtCollisionGjk.h"
#include "MtCollisionMinkowskiDiff.h"
#include "MtMath.h"
#include "MtPrimitive3D.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

bool MtCollision::contact(const MtSphere& s0, const MtSphere& s1, const MtVector3& v0, const MtVector3& v1, f32* t, MtContact* pSphere0Contact, MtContact* pSphere1Contact) {
    bool v0_Zero = v0.lengthSq() < 0.001f;
    bool v1_Zero = v1.lengthSq() < 0.001f;
    if (v0_Zero) {
        if (v1_Zero) {
            if (t != nullptr) {
                *t = 0.0f;
            }
            return closest(s0, s1, pSphere0Contact, pSphere1Contact);
        }
        return find(s0, s1, v1, t, pSphere0Contact, pSphere1Contact);
    }
    if (v1_Zero) {
        return find(s1, s0, v0, t, pSphere1Contact, pSphere0Contact);
    }
    if (closest(s0, s1, pSphere0Contact, pSphere1Contact)) {
        return true;
    }
    if (pSphere0Contact != nullptr) {
        pSphere0Contact->bFind = false;
    }
    if (pSphere1Contact != nullptr) {
        pSphere1Contact->bFind = false;
    }
    MtVector3 pos0 = s0.getPosFast();
    MtVector3 pos1 = s1.getPosFast();
    MtVector3 C0 = pos1 - pos0;
    MtVector3 C1 = (pos1 + v1) - (pos0 + v0);
    MtVector3 D = C1 - C0;
    f32 P = D.lengthSq();
    if (P <= 0.001f) {
        return false;
    }
    f32 Q = C0.innerProduct(D);
    if (fabsf(Q) < 0.001f) {
        return false;
    }
    f32 R = C0.lengthSq();
    f32 r = s0.r + s1.r;
    f32 Judge = Q * Q - P * (R - r * r);
    if (Judge < 0.0f) {
        return false;
    }
    f32 t_plus = (-Q + sqrtf(Judge)) / P;
    f32 t_minus = (-Q - sqrtf(Judge)) / P;
    if ((t_plus < 0.0f || t_plus > 1.0f) && (t_minus < 0.0f || t_minus > 1.0f)) {
        return false;
    }
    if (t != nullptr) {
        *t = t_minus;
    }
    MtVector3 ContactPos0 = pos0 + v0 * t_minus;
    MtVector3 ContactPos1 = pos1 + v1 * t_minus;
    MtVector3 to = (ContactPos1 - ContactPos0).normalize();
    if (pSphere0Contact != nullptr) {
        pSphere0Contact->pos = ContactPos0 + to * s0.r;
        pSphere0Contact->normal = -to;
        pSphere0Contact->distance = 0.0f;
        pSphere0Contact->toi = t_minus;
        pSphere0Contact->bFind = true;
    }
    if (pSphere1Contact != nullptr) {
        pSphere1Contact->pos = ContactPos1 - to * s1.r;
        pSphere1Contact->normal = to;
        pSphere1Contact->distance = 0.0f;
        pSphere1Contact->toi = t_minus;
        pSphere1Contact->bFind = true;
    }
    return true;
}

bool MtCollision::contact(const MtSphere& sphere, const MtCapsule& capsule, const MtVector3& v0, const MtVector3& v1, f32* t, MtContact* pSphereContact, MtContact* pCapsuleContact) {
    return contactTemplate(sphere, capsule, v0, v1, t, pSphereContact, pCapsuleContact);
}

bool MtCollision::contact(const MtCapsule& capsule, const MtSphere& sphere, const MtVector3& v0, const MtVector3& v1, f32* t, MtContact* pCapsuleContact, MtContact* pSphereContact) {
    return contactTemplate(capsule, sphere, v0, v1, t, pCapsuleContact, pSphereContact);
}

__attribute__((weak)) bool MtCollision::contact(const MtCapsule& capsule0, const MtCapsule& capsule1, const MtVector3& v0, const MtVector3& v1, f32* t, MtContact* pCapsule0Contact, MtContact* pCapsule1Contact) {
    DDON_STUB("MtCollision::contact")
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

template bool MtCollisionGjk::calcTOICoreTemplate<MtCollisionUtil::MtMinkowskiDiffBase<MtCapsule, MtCapsule> >(MtCollisionUtil::MtMinkowskiDiffBase<MtCapsule, MtCapsule>&, const MtVector3&, MtCollisionUtil::MtSimplexSolver&, MtContact*, MtContact*);

