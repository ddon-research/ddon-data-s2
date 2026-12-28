// Reconstructed from the game's DWARF debug information.
#include <new>
#include <ymath.h>
#include "nCameraGame.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtPrimitive3D.h"
#include "nDDOMath.h"
#include "../../XFramework/sCamera.h"
#include "../../DD_ONLINE/prog/sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "../../XFramework/uCamera.h"
#include "../../DD_ONLINE/prog/uCameraGame.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void nCameraGame::calcCameraPos(MtVector3& out, const MtVector3& center, f32 angX, f32 angY, f32 dist) {
    MtMatrix mat;
    mat.setRotateX(angX);
    mat.mulRotateY(angY);
    mat.m[2].setLength(dist);
    out = center + mat.m[2];
}

bool nCameraGame::scrollCollision(MtVector3& pos0, const MtVector3& pos1, const MtVector3& camVec, const sCollision::Param& param) {
    MtVector3 vec = pos0 - pos1;
    if (vec.lengthSq() <= 0.001f) {
        return false;
    }
    uCameraGame* pCam = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
    if (pCam == nullptr) {
        return false;
    }
    if (static_cast<sCameraExt*>(sCamera::getInstance())->isPhotoMode()) {
        if (!pCam->isInter()) {
            return false;
        }
    }
    const f32 N_DIST = pCam->getNearPlane();
    f32 SPH_RAD = N_DIST * 1.3f;
    const f32 DIFF_LEN = 10.0f;
    MtVector3 adjVec = vec.normalize();
    f32 len = 1.0f - fabs(adjVec.innerProduct(camVec));
    len *= DIFF_LEN;
    SPH_RAD += len;
    bool bAdjust = false;
    sCollision::TriangleInfo tri;
    MtLineSegment sg(pos1, pos0);
    if (sCollision::getInstance()->findIntersection(sg, false, &tri, param)) {
        pos0 = tri.hit_pos;
        bAdjust = true;
    }
    {
        MtVector3 vec = -camVec;
        vec.setLength(N_DIST);
        MtVector3 ckPos = pos0 + vec;
        MtSphere sphere(ckPos, SPH_RAD);
        if (sCollision::getInstance()->isIntersect(sphere, param)) {
            sphere = MtSphere(MtVector3::Zero, SPH_RAD);
            sCollision::TriangleInfo CollisionResult;
            if (sCollision::getInstance()->castConvex(ckPos, pos1, sphere, &CollisionResult, param)) {
                pos0 = ckPos - vec;
                bAdjust = true;
            }
        }
    }
    return bAdjust;
}

bool nCameraGame::addAnlgAngle(f32& outA, f32 anlg, f32 maxDeg, bool isRev, f32 fTime) {
    bool ctrl = false;
    f32 t1 = anlg;
    *reinterpret_cast<u32*>(&t1) &= 0x7fffffff;
    if (t1 > 0.205f) {
        if (anlg > 0.85f) {
            anlg = 1.0f;
        } else if (anlg < -0.85f) {
            anlg = -1.0f;
        }
        if (isRev) {
            anlg = -anlg;
        }
        ctrl = true;
    }
    if (ctrl) {
        f32 rad = maxDeg * 0.017453294f;
        outA = nDDOMath::clampRadian(outA + rad * anlg * fTime);
    }
    return ctrl;
}

