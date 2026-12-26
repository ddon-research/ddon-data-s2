// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <algorithm>
#include <stdlib.h>
#include <x86intrin.h>
#include "sCamera.h"
#include "../MT/MtCRC.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSynchronize.h"
#include "cDraw.h"
#include "cResource.h"
#include "cSystem.h"
#include "nDrawConstantTable.h"
#include "nDrawScene.h"
#include "rSceneTexture.h"
#include "sMain.h"
#include "sOccluder.h"
#include "sRender.h"
#include "sScene.h"
#include "sShadow.h"
#include "sUnit.h"
#include "sVibration.h"
#include "uCamera.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sCamera::getDTI() const {
    return sCamera::DTI;
}

sCamera::sCamera() {
    u32 i;
    mpInstance = this;
    for (i = 0; i < 8; i++) {
        mViewport[i].mNo = i;
        mViewport[i].mPriority = 7 - i;
    }
    mViewport[0].mVisible = true;
    mScreenRect = MtRect(sRender::mpInstance->getScreenSize());
    mSubPixelOfsX = 0.0f;
    mSubPixelOfsY = 0.0f;
    mViewSubFrame = 0.0f;
    mWorldSubFrame = 0.0f;
    mPause = false;
    mBlankColor = MtColor::Black;
    mBGColor = MtColor(0xff404040);
    mVirtualRect = mScreenRect;
    mVirtualRect.l *= 2;
    mVirtualRect.t *= 2;
    mVirtualRect.r *= 2;
    mVirtualRect.b *= 2;
    setInstancingDissolveDefaultParam();
}

sCamera::~sCamera() {
    mpInstance = nullptr;
}

void sCamera::reset() {
    for (u32 i = 0; i < MAX_VIEWPORT; i++) {
        mViewport[i].mpCamera = nullptr;
        mViewport[i].mVisible = false;
        mViewport[i].mMode = REGION_FULLSCREEN;
        if (mViewport[i].mpSceneTexture != nullptr) {
            mViewport[i].mpSceneTexture->release();
            mViewport[i].mpSceneTexture = nullptr;
        }
        mViewport[i].mPriority = MAX_VIEWPORT - 1 - i;
    }
    mViewport[0].mVisible = true;
    mBGColor.rgba = 0xFF404040;
    mBlankColor.rgba = MtColor::Black.rgba;
}

void sCamera::move() {
    bool pauseFlag = sMain::getInstance()->isPause() || mPause;
    for (u32 i = 0; i < 8; i++) {
        Viewport* pv = &mViewport[i];
        pv->updateRegion();
        uCamera* pcam = pv->mpCamera;
        if (pcam != nullptr) {
            f32 aspect = static_cast<f32>(pv->mRegion.r - pv->mRegion.l) / static_cast<f32>(pv->mRegion.b - pv->mRegion.t);
            if (pv->mpSceneTexture == nullptr) {
                aspect *= sRender::getInstance()->getAdjustAspectRate();
            }
            if (pv->mMode == REGION_VIRTUAL) {
                aspect = static_cast<f32>(mVirtualRect.r - mVirtualRect.l) / static_cast<f32>(mVirtualRect.b - mVirtualRect.t);
            }
            pcam->setAspect(aspect);
        }
        if (!pauseFlag) {
            pv->mPrevViewMat = pv->mViewMat;
            pv->mPrevProjMat = pv->mProjMat;
        }
        if (pcam != nullptr) {
            if (sVibration::getInstance() != nullptr) {
                if (sVibration::getInstance()->isCameraVibration(i)) {
                    pv->mViewMat = sVibration::getInstance()->getCameraVibrationViewMatrix(i, pcam);
                } else {
                    pv->mViewMat = pcam->getViewMat();
                }
            } else {
                pv->mViewMat = pcam->getViewMat();
            }
            pv->mProjMat = pcam->getProjMat();
            if (pv->mMode == REGION_VIRTUAL) {
                MtMatrix vmat;
                MtRect rgn = pv->mRegion;
                f32 sx = static_cast<f32>(mVirtualRect.r - mVirtualRect.l) / static_cast<f32>(rgn.r - rgn.l);
                f32 sy = static_cast<f32>(mVirtualRect.b - mVirtualRect.t) / static_cast<f32>(rgn.b - rgn.t);
                f32 ox = static_cast<f32>(rgn.l) / static_cast<f32>(mVirtualRect.r - mVirtualRect.l);
                f32 oy = static_cast<f32>(rgn.t) / static_cast<f32>(mVirtualRect.b - mVirtualRect.t);
                vmat = MtMatrix::Identity;
                vmat.m[0].x = sx;
                vmat.m[1].y = sy;
                vmat.m[3].x = (sx * 0.5f - sx * ox) * 2.0f - 1.0f;
                vmat.m[3].y = (sy * 0.5f - sy * oy) * -2.0f + 1.0f;
                pv->mProjMat *= vmat;
            }
            if (!pcam->isEnable()) {
                setCamera(static_cast<VIEWPORT_NO>(i), nullptr);
            } else {
                pv->updateFrustum();
            }
        } else {
            pv->mViewMat = MtMatrix::Identity;
            pv->mProjMat = MtMatrix::Identity;
        }
    }
}

void sCamera::draw(cDraw* pdraw, nDraw::Scene* pscene, u32 display_no) {
        pscene->setClearColor(mBGColor);
    sOccluder::getInstance()->reset();
    
    for (u32 i = 0; i < MAX_VIEWPORT; ++i) {
        if (mViewport[i].mVisible && mViewport[i].mDisplay == display_no) {
            pdraw->setDrawPass(nDraw::PASS_SUBSCENE, false);
            pdraw->mContext.priority = mViewport[i].mPriority;
            pdraw->mContext.view = i;
            if (mViewport[i].setup(pdraw)) {
                MtRect rc = mViewport[i].mRegion;
                u32 crc = MtCRC::getCRC(&rc, sizeof(rc), 0xffffffff);
                pdraw->setCacheId(crc);
    
                rSceneTexture* pstex = mViewport[i].mpSceneTexture;
                if (pstex != nullptr) {
                    pdraw->beginScene(pstex->mpScene, nDraw::MODE_DEFAULT, pstex->mPath);
                } else {
                    pdraw->beginScene(pscene, nDraw::MODE_DEFAULT, "Scene");
                }
                sUnit::getInstance()->draw(pdraw);
                pdraw->endScene();
            }
        }
    }
}

void sCamera::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mViewport", static_cast<MtObject*>(&mViewport[0]), 32u, 8u);
    s << MtProperty(static_cast<MtObject*>(this), "mBGColor", &mBGColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlankColor", &mBlankColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVirtualRect", &mVirtualRect, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPause", &mPause, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInstancingDissolveStartDistance", &mInstancingDissolveStartDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInstancingDissolveEndDistance", &mInstancingDissolveEndDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInstancingDissolveAlpha", &mInstancingDissolveAlpha, 0u, 0u);
}

MtUI* sCamera::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sCamera::clearBlank(cDraw* pdraw, const MtRect& srect) {
    const u32 MAX_RECT = 32;
    MtRect buf1[MAX_RECT];
    MtRect buf2[MAX_RECT];
    MtRect* psrc = buf1;
    MtRect* pdst = buf2;
    u32 snum = 1;
    u32 dnum = 0;
    psrc[0] = srect;
    
    for (u32 vp = 0; vp < MAX_VIEWPORT; ++vp) {
        Viewport* pvp = &mViewport[vp];
        if (pvp->mVisible && pvp->mpSceneTexture == nullptr) {
            dnum = 0;
            for (u32 i = 0; i < snum; ++i) {
                dnum += psrc[i].tessellate(pvp->mRegion, &pdst[dnum]);
            }
            std::swap(psrc, pdst);
            snum = dnum;
        }
    }
    
    for (u32 i = 0; i < snum; ++i) {
        if (psrc[i].r != psrc[i].l && psrc[i].b != psrc[i].t) {
            MtColorF cf(static_cast<f32>(mBlankColor.r) * (1.0f / 255.0f), static_cast<f32>(mBlankColor.g) * (1.0f / 255.0f),
                        static_cast<f32>(mBlankColor.b) * (1.0f / 255.0f), static_cast<f32>(mBlankColor.a) * (1.0f / 255.0f));
            pdraw->setViewport(psrc[i]);
            pdraw->clear(15, cf, 1.0f, 0);
        }
    }
}

void sCamera::updateViewportFrustum(uCamera* pCamera) {
    if (pCamera == nullptr) {
        return;
    }
    if ((pCamera->mBeFlag - 1u) > 1u) {
        return;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    if (pCamera == mViewport[0].mpCamera) {
        mViewport[0].updateFrustum();
    }
    if (pCamera == mViewport[1].mpCamera) {
        mViewport[1].updateFrustum();
    }
    if (pCamera == mViewport[2].mpCamera) {
        mViewport[2].updateFrustum();
    }
    if (pCamera == mViewport[3].mpCamera) {
        mViewport[3].updateFrustum();
    }
    if (pCamera == mViewport[4].mpCamera) {
        mViewport[4].updateFrustum();
    }
    if (pCamera == mViewport[5].mpCamera) {
        mViewport[5].updateFrustum();
    }
    if (pCamera == mViewport[6].mpCamera) {
        mViewport[6].updateFrustum();
    }
    if (pCamera == mViewport[7].mpCamera) {
        mViewport[7].updateFrustum();
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
        return;
    }
    abort();
}

bool sCamera::isDispAABB(sCamera::VIEWPORT_NO vp, const MtAABB& a) {
    if (mViewport[vp].mpCamera == nullptr) {
        return false;
    }
    
    const MtVector4* pfrustum = mViewport[vp].mFrustum;
    MtVector3 c = (a.maxpos + a.minpos) * 0.5f;
    MtVector3 d = a.maxpos - c;
    MtVector4 m;
    bool ret = true;
    for (u32 i = 0; i < 6; ++i) {
        _mm_storeu_ps(&m.x, _mm_and_ps(_mm_loadu_ps(&pfrustum[i].x), _mm_castsi128_ps(_mm_set1_epi32(0x7fffffff))));
        f32 NP = m.x * d.x + m.y * d.y;
        NP = m.z * d.z + NP;
        f32 MP = pfrustum[i].x * c.x + pfrustum[i].y * c.y + pfrustum[i].z * c.z + pfrustum[i].w;
        if (NP + MP < 0.0f) {
            ret = false;
            break;
        }
    }
    return ret;
}

bool sCamera::isDispSphere(sCamera::VIEWPORT_NO vp, const MtSphere& a) {
    if (mViewport[vp].mpCamera != nullptr) {
        if ((-a.r) > (mViewport[vp].mFrustum[0].w + (((a.pos.x * mViewport[vp].mFrustum[0].x) + (a.pos.y * mViewport[vp].mFrustum[0].y)) + (a.pos.z * mViewport[vp].mFrustum[0].z)))) {
            return false;
        } else {
            if ((-a.r) > (mViewport[vp].mFrustum[1].w + (((a.pos.x * mViewport[vp].mFrustum[1].x) + (a.pos.y * mViewport[vp].mFrustum[1].y)) + (a.pos.z * mViewport[vp].mFrustum[1].z)))) {
                return false;
            } else {
                if ((-a.r) > (mViewport[vp].mFrustum[2].w + (((a.pos.x * mViewport[vp].mFrustum[2].x) + (a.pos.y * mViewport[vp].mFrustum[2].y)) + (a.pos.z * mViewport[vp].mFrustum[2].z)))) {
                    return false;
                } else {
                    if ((-a.r) > (mViewport[vp].mFrustum[3].w + (((a.pos.x * mViewport[vp].mFrustum[3].x) + (a.pos.y * mViewport[vp].mFrustum[3].y)) + (a.pos.z * mViewport[vp].mFrustum[3].z)))) {
                        return false;
                    } else {
                        if ((-a.r) > (mViewport[vp].mFrustum[4].w + (((a.pos.x * mViewport[vp].mFrustum[4].x) + (a.pos.y * mViewport[vp].mFrustum[4].y)) + (a.pos.z * mViewport[vp].mFrustum[4].z)))) {
                            return false;
                        } else {
                            if ((-a.r) > (mViewport[vp].mFrustum[5].w + (((a.pos.x * mViewport[vp].mFrustum[5].x) + (a.pos.y * mViewport[vp].mFrustum[5].y)) + (a.pos.z * mViewport[vp].mFrustum[5].z)))) {
                                return false;
                            } else {
                                return true;
                            }
                        }
                    }
                }
            }
        }
    } else {
        return false;
    }
}

void sCamera::setInstancingDissolveDefaultParam() {
    mInstancingDissolveStartDistance = 450.0f;
    mInstancingDissolveEndDistance = 300.0f;
    mInstancingDissolveAlpha = 0.5f;
}

void sCamera::setInstancingDissolveEmLargeParam() {
    mInstancingDissolveStartDistance = 1000.0f;
    mInstancingDissolveEndDistance = 500.0f;
    mInstancingDissolveAlpha = 0.3f;
}

void sCamera::setInstancingDissolveEventParam() {
    mInstancingDissolveStartDistance = 0.0f;
    mInstancingDissolveEndDistance = 0.0f;
    mInstancingDissolveAlpha = 1.0f;
}

sCamera* sCamera::mpInstance;

MtObject* sCamera::MyDTI::newInstance() const {
    return new (16u) sCamera;
}

const MtDTI& sCamera::Viewport::getDTI() const {
    return sCamera::Viewport::DTI;
}

sCamera::Viewport::~Viewport() {
    if (mpSceneTexture == nullptr) {
        return;
    }
    mpSceneTexture->release();
    mpSceneTexture = nullptr;
}

MtUI* sCamera::Viewport::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

__attribute__((weak)) bool sCamera::Viewport::setup(cDraw* pdraw) {
    DDON_STUB("sCamera::Viewport::setup")
    return {};
}

void sCamera::Viewport::updateRegion() {
    MtRect r;
    if (sRender::getInstance()->getScreenSize().w != 0 && sRender::getInstance()->getScreenSize().h != 0) {
        r = MtRect(0, 0, sRender::getInstance()->getScreenSize().w, sRender::getInstance()->getScreenSize().h);
        sCamera::getInstance()->mScreenRect = r;
    } else {
        r = sCamera::getInstance()->mScreenRect;
    }
    if (mpSceneTexture != nullptr) {
        nDraw::Scene* pscene = mpSceneTexture->mpScene;
        r = MtRect(0, 0, pscene->mpRTMainTarget->mpRTView[0]->getWidth(), pscene->mpRTMainTarget->mpRTView[0]->getHeight());
    }
    switch (mMode) {
    case REGION_FULLSCREEN:
        mRegion = r;
        break;
    case REGION_TOP:
        mRegion = r;
        mRegion.b = (r.t + r.b) / 2;
        break;
    case REGION_BOTTOM:
        mRegion = r;
        mRegion.t = (r.t + r.b) / 2;
        break;
    case REGION_LEFT:
        mRegion = r;
        mRegion.r = (r.l + r.r) / 2;
        break;
    case REGION_RIGHT:
        mRegion = r;
        mRegion.l = (r.l + r.r) / 2;
        break;
    case REGION_TOPLEFT:
        mRegion = r;
        mRegion.r = (r.l + r.r) / 2;
        mRegion.b = (r.t + r.b) / 2;
        break;
    case REGION_BOTTOMLEFT:
        mRegion = r;
        mRegion.r = (r.l + r.r) / 2;
        mRegion.t = (r.t + r.b) / 2;
        break;
    case REGION_TOPRIGHT:
        mRegion = r;
        mRegion.l = (r.l + r.r) / 2;
        mRegion.b = (r.t + r.b) / 2;
        break;
    case REGION_BOTTOMRIGHT:
        mRegion = r;
        mRegion.l = (r.l + r.r) / 2;
        mRegion.t = (r.t + r.b) / 2;
        break;
    case REGION_FREE:
    default:
        break;
    }
}

void sCamera::Viewport::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mNo", &mNo, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVisible", &mVisible, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDisplay", &mDisplay, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPriority", &mPriority, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMode", &mMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRegion", &mRegion, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpCamera", reinterpret_cast<MtObject* *>(&mpCamera), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpSceneTexture", "resource", static_cast<void*>(&mpSceneTexture), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTestCamera", reinterpret_cast<MtObject* *>(&mpTestCamera), 16u, 0u);
}

__attribute__((weak)) void sCamera::Viewport::updateFrustum() {
    DDON_STUB("sCamera::Viewport::updateFrustum")
    /* stub */
}

MtObject* sCamera::Viewport::MyDTI::newInstance() const {
    return new (16u) sCamera::Viewport;
}

inline sCamera::Viewport::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCamera::Viewport::MyDTI sCamera::Viewport::DTI("sCamera::Viewport", &::MtObject::DTI, 416ul, 0u, 0u);

inline sCamera::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCamera::MyDTI sCamera::DTI("sCamera", &::cSystem::DTI, 3440ul, 0u, 0u);

inline void* sCamera::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::sCamera::DTI)->memAlloc(sz, align, ::sCamera::DTI.::MtDTI::mID);
}

