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

__attribute__((weak)) bool nCameraGame::scrollCollision(MtVector3& pos0, const MtVector3& pos1, const MtVector3& camVec, const sCollision::Param& param) {
    DDON_STUB("nCameraGame::scrollCollision")
    return {};
}

__attribute__((weak)) void nCameraGame::calcCameraPos(MtVector3& out, const MtVector3& center, f32 angX, f32 angY, f32 dist) {
    DDON_STUB("nCameraGame::calcCameraPos")
    /* stub */
}

__attribute__((weak)) bool nCameraGame::addAnlgAngle(f32& outA, f32 anlg, f32 maxDeg, bool isRev, f32 fTime) {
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

