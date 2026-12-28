// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include "cLightVolume.h"
#include "../MT/MtAllocator.h"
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

cSphereVolume::cSphereVolume() {
    mMat = MtMatrix::Identity;
    mSphere = MtSphere(MtVector3::One, 1.0f);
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

cConeVolume::cConeVolume() {
    mMat = MtMatrix::Identity;
    mFrustum = MtFrustum(1.0f, 1.0f, 1.0f);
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

cLightVolume* cLightVolume::CreateLightVolume(uLight* light) {
    cLightVolume* lightVolume;
    if (light->isBound()) {
        if (light->isKindOf(uPointLight::DTI)) {
            lightVolume = new cLightVolumePoint();
        } else if (light->isKindOf(uCapsuleLight::DTI)) {
            lightVolume = new cLightVolumeCapsule();
        } else if (light->isKindOf(uSpotLight::DTI)) {
            lightVolume = new cLightVolumeSpot();
        } else if (light->isKindOf(uCuboidLight::DTI)) {
            lightVolume = new cLightVolumeCuboid();
        } else {
            lightVolume = new cLightVolumeAxisAlingedBox();
        }
    } else {
        lightVolume = new cLightVolumeRectangle();
    }
    return lightVolume;
}

void cLightVolumePolyhedron::update(uLight* light) {
    if (light == nullptr) {
        return;
    }
    u32 mode = light->getDrawMode();
    if (light->mLightFunction != 0 && light->isBound()) {
        light->setDrawMode(mode | (nDraw::MODE_DEFAULT | nDraw::MODE_ENV));
        updateWorldMatrix(light);
    } else {
        light->setDrawMode(mode & ~(nDraw::MODE_DEFAULT | nDraw::MODE_ENV));
    }
}

bool cLightVolumePolyhedron::isCulling(cDraw* pdraw, uLight* light) {
    if (!light->mBound) {
        return true;
    }
    const MtSphere& sphere = light->mBoundingSphere;
    s32 intersect = pdraw->intersectSphere(sphere);
    if (intersect <= 0) {
        return true;
    }
    if (pdraw->cullingSphere(sphere)) {
        return true;
    }
    if (sRender::getInstance()->mDeferredLightingFadeOutLighting) {
        const MtMatrix& view = pdraw->getViewMat();
        f32 distance = fabsf(view.m[0].z * sphere.pos.x + view.m[1].z * sphere.pos.y + view.m[2].z * sphere.pos.z + view.m[3].z);
        f32 offDistance = sRender::getInstance()->mDeferredLightingFadeOutLightingDistance;
        if ((light->mAttr & uLight::ATTR_FADEOUT) && (distance > offDistance)) {
            return true;
        }
        nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x27c, false);
        if (pct != nullptr) {
            f32 temp = (offDistance - distance) / (offDistance * 0.2f);
            temp = temp < 1.0f ? temp : 1.0f;
            temp = 0.0f < temp ? temp : 0.0f;
            f32 attn = (light->mAttr & uLight::ATTR_FADEOUT) ? temp : 1.0f;
            pct->setScalarF(0, attn);
            f32 logRnageCoeffEnc = sRender::getInstance()->mDeferredLightingLogRangeCoeffEncode;
            pct->setScalarF(0x3000, logRnageCoeffEnc);
            f32 r = sphere.r;
            MtVector4 bound(distance - r, distance + r, 0.0f, 0.0f);
            pct->setVectorF(0x1400, &bound.x);
        }
    } else {
        nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x27c, false);
        if (pct != nullptr) {
            pct->setScalarF(0, 1.0f);
            f32 logRnageCoeffEnc = sRender::getInstance()->mDeferredLightingLogRangeCoeffEncode;
            pct->setScalarF(0x3000, logRnageCoeffEnc);
            const MtMatrix& view = pdraw->getViewMat();
            f32 distance = fabsf(view.m[0].z * sphere.pos.x + view.m[1].z * sphere.pos.y + view.m[2].z * sphere.pos.z + view.m[3].z);
            f32 r = sphere.r;
            MtVector4 bound(distance - r, distance + r, 0.0f, 0.0f);
            pct->setVectorF(0x1400, &bound.x);
            pct->setScalarF(0, 0.0f);
        }
    }
    pdraw->endConstantBuffer(0x27c);
    return false;
}

__attribute__((weak)) void cLightVolumePolyhedron::drawVolume(cDraw* pdraw, uLight* light, bool transparent) {
    DDON_STUB("cLightVolumePolyhedron::drawVolume")
    /* stub */
}

void cLightVolumeAxisAlingedBox::updateWorldMatrix(uLight* light) {
    if (light == nullptr) {
        return;
    }
    const MtAABB& aabb = light->getBoundingBox();
    mWmat.setScale(aabb.maxpos - (aabb.maxpos + aabb.minpos) * 0.5f);
    mWmat.mulTranslate((aabb.minpos + aabb.maxpos) * 0.5f);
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

void cLightVolumePoint::updateWorldMatrix(uLight* light) {
    if (light == nullptr) {
        return;
    }
    uPointLight* pl = static_cast<uPointLight*>(light);
    f32 radius = pl->mEnd * 1.0823922f;
    MtMatrix transform;
    transform.setTranslate(pl->mWPos);
    mVolume.mMat.setScale(MtVector3(radius, radius, radius));
    mVolume.mMat = mVolume.mMat * transform;
    mVolume.mSphere.pos = pl->mWPos;
    mVolume.mSphere.r = radius;
}

bool cLightVolumePoint::isIntersectNearClip(cDraw* pdraw, uLight* light) {
    return mVolume.isIntersect(getNearClipOBB(pdraw));
}

void cLightVolumePoint::drawPolyhedron(cDraw* pdraw) {
    mVolume.draw(pdraw);
}

__attribute__((weak)) void cLightVolumeCapsule::updateWorldMatrix(uLight* light) {
    DDON_STUB("cLightVolumeCapsule::updateWorldMatrix")
    /* stub */
}

bool cLightVolumeCapsule::isIntersectNearClip(cDraw* pdraw, uLight* light) {
    return MtCollision::intersect(mObb, getNearClipOBB(pdraw));
}

__attribute__((weak)) void cLightVolumeCapsule::drawPolyhedron(cDraw* pdraw) {
    DDON_STUB("cLightVolumeCapsule::drawPolyhedron")
    /* stub */
}

void cLightVolumeSpot::updateWorldMatrix(uLight* light) {
    if (light == nullptr) {
        return;
    }
    uSpotLight* sl = static_cast<uSpotLight*>(light);
    mVolume.updateMatrix(sl->mWPos, sl->mWDir, sl->mCone, sl->mEnd);
}

bool cLightVolumeSpot::isIntersectNearClip(cDraw* pdraw, uLight* light) {
    const MtOBB& obb = getNearClipOBB(pdraw);
    return mVolume.isIntersect(obb);
}

void cLightVolumeSpot::drawPolyhedron(cDraw* pdraw) {
    mVolume.draw(pdraw);
}

__attribute__((weak)) void cLightVolumeCuboid::updateWorldMatrix(uLight* light) {
    DDON_STUB("cLightVolumeCuboid::updateWorldMatrix")
    /* stub */
}

bool cLightVolumeCuboid::isIntersectNearClip(cDraw* pdraw, uLight* light) {
    return MtCollision::intersect(mObb, getNearClipOBB(pdraw));
}

__attribute__((weak)) void cLightVolumeCuboid::drawPolyhedron(cDraw* pdraw) {
    DDON_STUB("cLightVolumeCuboid::drawPolyhedron")
    /* stub */
}

cLightVolumeRectangle::~cLightVolumeRectangle() {
}

void cLightVolumeRectangle::update(uLight* light) {
    if (light == nullptr) {
        return;
    }
    u32 mode = light->getDrawMode();
    if (light->mLightFunction != 0 && !sRender::getInstance()->isDeferredLightingHybridLighting()) {
        light->setDrawMode(mode | (nDraw::MODE_DEFAULT | nDraw::MODE_ENV));
    } else {
        light->setDrawMode(mode & ~(nDraw::MODE_DEFAULT | nDraw::MODE_ENV));
    }
}

__attribute__((weak)) void cLightVolumeRectangle::drawVolume(cDraw* pdraw, uLight* light, bool transparent) {
    DDON_STUB("cLightVolumeRectangle::drawVolume")
    /* stub */
}

const MtMatrix& cSphereVolume::getMatrix() const {
    return mMat;
}

const MtMatrix& cConeVolume::getMatrix() const {
    return mMat;
}

const MtMatrix& cLightVolumeAxisAlingedBox::getMatrix() const {
    return mWmat;
}

const MtMatrix& cLightVolumePoint::getMatrix() const {
    return mVolume.mMat;
}

const MtMatrix& cLightVolumeCapsule::getMatrix() const {
    return mWmat;
}

const MtMatrix& cLightVolumeSpot::getMatrix() const {
    return mVolume.mMat;
}

const MtMatrix& cLightVolumeCuboid::getMatrix() const {
    return mWmat;
}

bool cLightVolume::isCulling(cDraw* pdraw, uLight* light) {
    return false;
}

inline void cLightVolume::operator delete(void* padr) {
    // unproven
    MtMemoryAllocator::getAllocator(cUnit::DTI)->memFree(padr);
}

inline void* cLightVolume::operator new(size_t s) {
    // unproven
    return MtMemoryAllocator::getAllocator(cUnit::DTI)->memAlloc(s, 16);
}

inline cLightVolumeAxisAlingedBox::cLightVolumeAxisAlingedBox() {
    // unproven
}

inline cLightVolumeCapsule::cLightVolumeCapsule() {
    // unproven
}

inline cLightVolumeCuboid::cLightVolumeCuboid() {
    // unproven
}

inline cLightVolumePoint::cLightVolumePoint() {
    // unproven
}

inline cLightVolumePolyhedron::cLightVolumePolyhedron() {
    // unproven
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

inline cLightVolumeRectangle::cLightVolumeRectangle() {
    // unproven
}

inline cLightVolumeSpot::cLightVolumeSpot() {
    // unproven
}

