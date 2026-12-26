// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include "cLightVolume.h"
#include "../MT/MtCollision.h"
#include "../MT/MtColor.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "cDraw.h"
#include "cUnit.h"
#include "nDrawConstantTable.h"
#include "nDrawResource.h"
#include "nDrawScene.h"
#include "nDrawTexture.h"
#include "nDrawVertexBuffer.h"
#include "sRender.h"
#include "sScene.h"
#include "sShader2.h"
#include "uLight.h"
#include "uShadow.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cConeVolume::cConeVolume() {
    mMat = MtMatrix::Identity;
    mFrustum = MtFrustum(1.0f, 1.0f, 1.0f);
}

const MtMatrix& cConeVolume::getMatrix() const {
    return mMat;
}

void cConeVolume::draw(cDraw* pdraw) const {
    u32 stride = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sShader2::mpInstance) + 744)) + 52);
    if ((pdraw->mContext.sstate.topology & 255u) != 3) {
        pdraw->mContext.sstate.modified = 1;
        pdraw->mContext.sstate.topology = 3;
    }
    if (pdraw->mContext.gstate.offset[0] == 0) {
        if ((sScene::mpInstance)->mpSysGeometry[5] == pdraw->mContext.gstate.pvbuf[0]) {
            if (stride != pdraw->mContext.gstate.stride[0]) {
                if ((sScene::mpInstance)->mpSysGeometry[5] != nullptr) {
                    (sScene::mpInstance)->mpSysGeometry[5]->::nDraw::Resource::mRefFrame = (nDraw::Resource::mProtectFrame) + (nDraw::Resource::mRenderFrame);
                }
                pdraw->mContext.gstate.pvbuf[0] = (sScene::mpInstance)->mpSysGeometry[5];
                pdraw->mContext.gstate.stride[0] = static_cast<unsigned char>(stride);
                pdraw->mContext.gstate.offset[0] = 0;
                pdraw->mContext.gstate.modified = 1;
            }
        } else {
            if ((sScene::mpInstance)->mpSysGeometry[5] != nullptr) {
                (sScene::mpInstance)->mpSysGeometry[5]->::nDraw::Resource::mRefFrame = (nDraw::Resource::mProtectFrame) + (nDraw::Resource::mRenderFrame);
            }
            pdraw->mContext.gstate.pvbuf[0] = (sScene::mpInstance)->mpSysGeometry[5];
            pdraw->mContext.gstate.stride[0] = static_cast<unsigned char>(stride);
            pdraw->mContext.gstate.offset[0] = 0;
            pdraw->mContext.gstate.modified = 1;
        }
    } else {
        if ((sScene::mpInstance)->mpSysGeometry[5] != nullptr) {
            (sScene::mpInstance)->mpSysGeometry[5]->::nDraw::Resource::mRefFrame = (nDraw::Resource::mProtectFrame) + (nDraw::Resource::mRenderFrame);
        }
        pdraw->mContext.gstate.pvbuf[0] = (sScene::mpInstance)->mpSysGeometry[5];
        pdraw->mContext.gstate.stride[0] = static_cast<unsigned char>(stride);
        pdraw->mContext.gstate.offset[0] = 0;
        pdraw->mContext.gstate.modified = 1;
    }
    pdraw->beginDraw();
    pdraw->draw((sScene::mpInstance)->mpSysGeometry[5]->::nDraw::Buffer::mBufSize / stride, 0u);
    pdraw->endDraw();
}

bool cConeVolume::isIntersect(const MtOBB& obb) const {
    return mFrustum.isIntersect(obb) != MtFrustum::HIT_OUTSIDE;
}

void cConeVolume::updateMatrix(const MtVector3& pos, const MtVector3& dir, f32 degCone, f32 distanceEnd) {
    const f32 scale = 1.0823922f;
    f32 tt = tanf(degCone * 0.5f * 0.017453294f);
    f32 d = distanceEnd;
    f32 rr = tt * d;
    f32 r = rr * scale;
    MtQuaternion q;
    q.setRotationArc(MtVector3(0.0f, 0.0f, -1.0f), dir);
    MtMatrix rotTrans;
    rotTrans.setRotateQuaternion(q);
    rotTrans.mulTranslate(pos);
    mMat.setScale(MtVector3(r, r, d));
    mMat.mulTranslate(MtVector3(0.0f, 0.0f, -d));
    mMat *= rotTrans;
    f32 farDist = d * scale;
    f32 nearDist = farDist - d;
    mFrustum = MtFrustum(degCone * 0.017453294f, 1.0f, nearDist, farDist);
    MtMatrix mat;
    mat.setTranslate(MtVector3(0.0f, 0.0f, nearDist));
    mat *= rotTrans;
    mFrustum.transform(mat);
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

__attribute__((weak)) void cLightVolumeAxisAlingedBox::updateWorldMatrix(uLight* light) {
    DDON_STUB("cLightVolumeAxisAlingedBox::updateWorldMatrix")
    /* stub */
}

const MtMatrix& cLightVolumeAxisAlingedBox::getMatrix() const {
    return mWmat;
}

bool cLightVolumeAxisAlingedBox::isIntersectNearClip(cDraw* pdraw, uLight* light) {
    bool result = false;
    if (light != nullptr) {
        result = MtCollision::intersect(light->getBoundingBox(), getNearClipOBB(pdraw));
    }
    return result;
}

__attribute__((weak)) void cLightVolumeAxisAlingedBox::drawPolyhedron(cDraw* pdraw) {
    DDON_STUB("cLightVolumeAxisAlingedBox::drawPolyhedron")
    /* stub */
}

__attribute__((weak)) void cLightVolumeCapsule::updateWorldMatrix(uLight* light) {
    DDON_STUB("cLightVolumeCapsule::updateWorldMatrix")
    /* stub */
}

const MtMatrix& cLightVolumeCapsule::getMatrix() const {
    return mWmat;
}

bool cLightVolumeCapsule::isIntersectNearClip(cDraw* pdraw, uLight* light) {
    return MtCollision::intersect(mObb, getNearClipOBB(pdraw));
}

__attribute__((weak)) void cLightVolumeCapsule::drawPolyhedron(cDraw* pdraw) {
    DDON_STUB("cLightVolumeCapsule::drawPolyhedron")
    /* stub */
}

__attribute__((weak)) void cLightVolumeCuboid::updateWorldMatrix(uLight* light) {
    DDON_STUB("cLightVolumeCuboid::updateWorldMatrix")
    /* stub */
}

const MtMatrix& cLightVolumeCuboid::getMatrix() const {
    return mWmat;
}

bool cLightVolumeCuboid::isIntersectNearClip(cDraw* pdraw, uLight* light) {
    return MtCollision::intersect(mObb, getNearClipOBB(pdraw));
}

__attribute__((weak)) void cLightVolumeCuboid::drawPolyhedron(cDraw* pdraw) {
    DDON_STUB("cLightVolumeCuboid::drawPolyhedron")
    /* stub */
}

__attribute__((weak)) void cLightVolumePoint::updateWorldMatrix(uLight* light) {
    DDON_STUB("cLightVolumePoint::updateWorldMatrix")
    /* stub */
}

const MtMatrix& cLightVolumePoint::getMatrix() const {
    return mVolume.mMat;
}

bool cLightVolumePoint::isIntersectNearClip(cDraw* pdraw, uLight* light) {
    return mVolume.isIntersect(getNearClipOBB(pdraw));
}

__attribute__((weak)) void cLightVolumePoint::drawPolyhedron(cDraw* pdraw) {
    DDON_STUB("cLightVolumePoint::drawPolyhedron")
    /* stub */
}

void cLightVolumePolyhedron::update(uLight* light) {
    // Approximate from the ELF
    if (light == nullptr) {
        return;
    }
    if (light->mLightFunction != 0) {
        if ((light->mBound & 1u) != 0) {
            light->mDrawMode = light->mDrawMode | 17u;
            updateWorldMatrix(light);
        } else {
            light->mDrawMode = light->mDrawMode & 0xFFFFFFEEu;
        }
    } else {
        light->mDrawMode = light->mDrawMode & 0xFFFFFFEEu;
    }
}

__attribute__((weak)) bool cLightVolumePolyhedron::isCulling(cDraw* pdraw, uLight* light) {
    DDON_STUB("cLightVolumePolyhedron::isCulling")
    return {};
}

__attribute__((weak)) void cLightVolumePolyhedron::drawVolume(cDraw* pdraw, uLight* light, bool transparent) {
    DDON_STUB("cLightVolumePolyhedron::drawVolume")
    /* stub */
}

cLightVolumeRectangle::~cLightVolumeRectangle() {
}

void cLightVolumeRectangle::update(uLight* light) {
    // Approximate from the ELF
    if (light == nullptr) {
        return;
    }
    if (light->mLightFunction != 0) {
        if ((sRender::mpInstance)->mDeferredLightingHybridLighting) {
            light->mDrawMode = light->mDrawMode & 0xFFFFFFEEu;
        } else {
            light->mDrawMode = light->mDrawMode | 17u;
        }
    } else {
        light->mDrawMode = light->mDrawMode & 0xFFFFFFEEu;
    }
}

__attribute__((weak)) void cLightVolumeRectangle::drawVolume(cDraw* pdraw, uLight* light, bool transparent) {
    DDON_STUB("cLightVolumeRectangle::drawVolume")
    /* stub */
}

void cLightVolumeSpot::updateWorldMatrix(uLight* light) {
    if (light == nullptr) {
        return;
    }
    uSpotLight* sl = static_cast<uSpotLight*>(light);
    mVolume.updateMatrix(sl->mWPos, sl->mWDir, sl->mCone, sl->mEnd);
}

const MtMatrix& cLightVolumeSpot::getMatrix() const {
    return mVolume.mMat;
}

bool cLightVolumeSpot::isIntersectNearClip(cDraw* pdraw, uLight* light) {
    const MtOBB& obb = getNearClipOBB(pdraw);
    return mVolume.isIntersect(obb);
}

__attribute__((weak)) void cLightVolumeSpot::drawPolyhedron(cDraw* pdraw) {
    DDON_STUB("cLightVolumeSpot::drawPolyhedron")
    /* stub */
}

cSphereVolume::cSphereVolume() {
    mMat = MtMatrix::Identity;
    mSphere = MtSphere(MtVector3::One, 1.0f);
}

const MtMatrix& cSphereVolume::getMatrix() const {
    return mMat;
}

void cSphereVolume::draw(cDraw* pdraw) const {
    u32 stride = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sShader2::mpInstance) + 744)) + 52);
    if ((pdraw->mContext.sstate.topology & 255u) != 3) {
        pdraw->mContext.sstate.modified = 1;
        pdraw->mContext.sstate.topology = 3;
    }
    if (pdraw->mContext.gstate.offset[0] == 0) {
        if ((sScene::mpInstance)->mpSysGeometry[4] == pdraw->mContext.gstate.pvbuf[0]) {
            if (stride != pdraw->mContext.gstate.stride[0]) {
                if ((sScene::mpInstance)->mpSysGeometry[4] != nullptr) {
                    (sScene::mpInstance)->mpSysGeometry[4]->::nDraw::Resource::mRefFrame = (nDraw::Resource::mProtectFrame) + (nDraw::Resource::mRenderFrame);
                }
                pdraw->mContext.gstate.pvbuf[0] = (sScene::mpInstance)->mpSysGeometry[4];
                pdraw->mContext.gstate.stride[0] = static_cast<unsigned char>(stride);
                pdraw->mContext.gstate.offset[0] = 0;
                pdraw->mContext.gstate.modified = 1;
            }
        } else {
            if ((sScene::mpInstance)->mpSysGeometry[4] != nullptr) {
                (sScene::mpInstance)->mpSysGeometry[4]->::nDraw::Resource::mRefFrame = (nDraw::Resource::mProtectFrame) + (nDraw::Resource::mRenderFrame);
            }
            pdraw->mContext.gstate.pvbuf[0] = (sScene::mpInstance)->mpSysGeometry[4];
            pdraw->mContext.gstate.stride[0] = static_cast<unsigned char>(stride);
            pdraw->mContext.gstate.offset[0] = 0;
            pdraw->mContext.gstate.modified = 1;
        }
    } else {
        if ((sScene::mpInstance)->mpSysGeometry[4] != nullptr) {
            (sScene::mpInstance)->mpSysGeometry[4]->::nDraw::Resource::mRefFrame = (nDraw::Resource::mProtectFrame) + (nDraw::Resource::mRenderFrame);
        }
        pdraw->mContext.gstate.pvbuf[0] = (sScene::mpInstance)->mpSysGeometry[4];
        pdraw->mContext.gstate.stride[0] = static_cast<unsigned char>(stride);
        pdraw->mContext.gstate.offset[0] = 0;
        pdraw->mContext.gstate.modified = 1;
    }
    pdraw->beginDraw();
    pdraw->draw((sScene::mpInstance)->mpSysGeometry[4]->::nDraw::Buffer::mBufSize / stride, 0u);
    pdraw->endDraw();
}

bool cSphereVolume::isIntersect(const MtOBB& obb) const {
    return MtCollision::intersect(mSphere, obb);
}

void cSphereVolume::updateMatrix(const MtVector3& pos, f32 radius) {
    const f32 scale = 1.08239222f;
    f32 r = radius * scale;
    MtMatrix trans;
    trans.setTranslate(pos);
    mMat.setScale(MtVector3(r, r, r));
    mMat *= trans;
    mSphere.pos = pos;
    mSphere.r = r;
}

inline const MtOBB& cLightVolumePolyhedron::getNearClipOBB(cDraw* pdraw) {
    const MtMatrix& ip = pdraw->getProjInverseMat();
    const MtMatrix& iv = pdraw->getViewInverseMat();
    MtVector4 v(1.0f, 1.0f, 0.0f, 1.0f);
    MtVector4 dv = v.transform(ip);
    if (dv.w > 0.0f) {
        dv *= 1.0f / dv.w;
    }
    MtVector3 e(fabsf(dv.x), fabsf(dv.y), fabsf(dv.z));
    mNearClipOBB = MtOBB(e, iv);
    return mNearClipOBB;
}

