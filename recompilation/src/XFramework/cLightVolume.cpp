// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include "cLightVolume.h"
#include "../MT/MtCollision.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "cDraw.h"
#include "cUnit.h"
#include "nDrawResource.h"
#include "nDrawScene.h"
#include "nDrawTexture.h"
#include "sRender.h"
#include "sScene.h"
#include "sShader2.h"
#include "uLight.h"
#include "uShadow.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cConeVolume::cConeVolume() {
    DDON_STUB("cConeVolume::cConeVolume")
    /* stub */
}

const MtMatrix& cConeVolume::getMatrix() const {
    return mMat;
}

__attribute__((weak)) void cConeVolume::draw(cDraw* pdraw) const {
    DDON_STUB("cConeVolume::draw")
    /* stub */
}

bool cConeVolume::isIntersect(const MtOBB& obb) const {
    return mFrustum.isIntersect(obb) != MtFrustum::HIT_OUTSIDE;
}

__attribute__((weak)) void cConeVolume::updateMatrix(const MtVector3& pos, const MtVector3& dir, f32 degCone, f32 distanceEnd) {
    DDON_STUB("cConeVolume::updateMatrix")
    /* stub */
}

__attribute__((weak)) void cLightVolume::draw(cDraw* pdraw, uLight* light) {
    DDON_STUB("cLightVolume::draw")
    /* stub */
}

__attribute__((weak)) cLightVolume* cLightVolume::CreateLightVolume(uLight* light) {
    DDON_STUB("cLightVolume::CreateLightVolume")
    return nullptr;
}

bool cLightVolume::isCulling(cDraw* pdraw, uLight* light) {
    return false;
}

cSphereVolume::cSphereVolume() {
    DDON_STUB("cSphereVolume::cSphereVolume")
    /* stub */
}

const MtMatrix& cSphereVolume::getMatrix() const {
    return mMat;
}

__attribute__((weak)) void cSphereVolume::draw(cDraw* pdraw) const {
    DDON_STUB("cSphereVolume::draw")
    /* stub */
}

bool cSphereVolume::isIntersect(const MtOBB& obb) const {
    return MtCollision::intersect(mSphere, obb);
}

__attribute__((weak)) void cSphereVolume::updateMatrix(const MtVector3& pos, f32 radius) {
    DDON_STUB("cSphereVolume::updateMatrix")
    /* stub */
}

