// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <xmmintrin.h>
#include "sShadow.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCRC.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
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
#include "cLightVolume.h"
#include "cSystem.h"
#include "cUnit.h"
#include "nDrawConstantTable.h"
#include "nDrawQuery.h"
#include "nDrawScene.h"
#include "sCamera.h"
#include "sRender.h"
#include "sUnit.h"
#include "uShadow.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

sShadow* sShadow::mpInstance;

MtObject* cShadowPriorityState::MyDTI::newInstance() const {
    return nullptr;
}

cShadowPriorityState::~cShadowPriorityState() {
    if (mpOcclusionQuery == nullptr) {
        return;
    }
    mpOcclusionQuery->release();
    mpOcclusionQuery = nullptr;
}

void cShadowPriorityState::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mPriority", &mPriority, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAttenuationDistance", &mAttenuationDistance, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAttenuationFade", &mAttenuationFade, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mState", &mState, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVisibleHistory", &mVisibleHistory, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOcclusionVisibleHistory", &mOcclusionVisibleHistory, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIntersectNearPlaneHistory", &mIntersectNearPlaneHistory, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFrameLastOcclusion", &mFrameLastOcclusion, 3u, 0u);
}

MtUI* cShadowPriorityState::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

__attribute__((weak)) void cShadowPriorityState::updatePriority(const sShadow& system, const sShadow::Context& context, uShadow* unit, u32 viewNum) {
    DDON_STUB("cShadowPriorityState::updatePriority")
    /* stub */
}

static auto ddon_emit_0x01ba7400 __attribute__((used)) = &sShadow::getFadeDistance;

static auto ddon_emit_0x01ba7410 __attribute__((used)) = &sShadow::getVisibleDistance;

f32 cShadowPriorityState::getPriorityProjectionArea(const sShadow::Context& context, const MtAABB& aabb) const {
    const MtRect& region = context.mRegion;
    f32 w = region.w();
    f32 h = region.h();
    f32 area = w * h;
    w *= 0.5f;
    h *= 0.5f;
    const MtMatrix vm = context.mView;
    const MtMatrix pj = context.mProj;
    const MtMatrix vp = context.mViewProj;
    f32 nc = context.mNearClip;
    MtVector3 points[8];
    aabb.getVertex(points);
    u32 clip = 0;
    MtVector3 tp[8];
    f32 cl = region.l;
    f32 cr = region.r;
    f32 ct = region.t;
    f32 cb = region.b;
    // workaround
    f32 t = cb;
    f32 r = cl;
    f32 l = cr;
    f32 b = ct;
    for (u32 i = 0; i < 8; i++) {
        tp[i] = points[i].transformCoord(vm);
        if (tp[i].z <= nc) {
            clip++;
            MtVector4 v = points[i].transform(vp);
            f32 iw = 1.0f / v.w;
            MtVector4 p;
            p.x = v.x * iw;
            p.y = v.y * iw;
            p.x = (p.x + 1.0f) * w;
            p.y = (1.0f - p.y) * h;
            if (p.x < l) {
                l = p.x;
            }
            if (p.x > r) {
                r = p.x;
            }
            if (p.y < t) {
                t = p.y;
            }
            if (p.y > b) {
                b = p.y;
            }
        }
    }
    if (clip == 0) {
        return 0.0f;
    }
    if (clip < 8) {
        static const u32 index[12][2] = {
            {0, 3}, {1, 2}, {4, 7}, {5, 6},
            {0, 4}, {1, 5}, {2, 6}, {3, 7},
            {0, 1}, {3, 2}, {4, 5}, {7, 6},
        };
        for (u32 i = 0; i < 12; i++) {
            u32 idx0 = index[i][0];
            u32 idx1 = index[i][1];
            bool e0 = tp[idx0].z <= nc;
            bool e1 = tp[idx1].z <= nc;
            if (e0 != e1) {
                f32 ratio = (nc - tp[idx0].z) / (tp[idx1].z - tp[idx0].z);
                MtVector3 mp = MtVector3::lerp(tp[idx0], tp[idx1], ratio);
                MtVector4 v = mp.transform(pj);
                f32 iw = 1.0f / v.w;
                MtVector4 p;
                p.x = v.x * iw;
                p.y = v.y * iw;
                p.x = (p.x + 1.0f) * w;
                p.y = (1.0f - p.y) * h;
                if (p.x < l) {
                    l = p.x;
                }
                if (p.x > r) {
                    r = p.x;
                }
                if (p.y < t) {
                    t = p.y;
                }
                if (p.y > b) {
                    b = p.y;
                }
            }
        }
    }
    l = l > cl ? l : cl;
    l = l < cr ? l : cr;
    r = r > cl ? r : cl;
    r = r < cr ? r : cr;
    t = t > ct ? t : ct;
    t = t < cb ? t : cb;
    b = b > ct ? b : ct;
    b = b < cb ? b : cb;
    f32 a = (r - l) * (b - t) / area;
    a = a < 1.0f ? a : 1.0f;
    a = a > 0.0f ? a : 0.0f;
    return a;
}

void cShadowPriorityState::updateState(const sShadow& system, uShadow* unit) {
    if (unit != nullptr) {
        f32 deltaTime = unit->getDeltaTime();
        f32 deltaCoeff = deltaTime * system.getAttenuationDelta();
        switch (mState) {
        case STATE_NO_ALLOC:
            if (mNotificationAlloc) {
                if (isVisibleTriggerCurrentFrame(system)) {
                    mAttenuationFade = 1.0f;
                    mState = STATE_VISIBLE_ALLOC;
                } else {
                    mAttenuationFade += deltaCoeff;
                    if (mAttenuationFade >= 1.0f) {
                        mAttenuationFade = 1.0f;
                        mState = STATE_VISIBLE_ALLOC;
                    } else {
                        mState = STATE_FADEIN;
                    }
                }
            }
            break;
        case STATE_VISIBLE_ALLOC:
            if (!isVisibleCurrentFrame() || !isVisibleOcclusion()) {
                mAttenuationFade = 0.0f;
                mState = STATE_NO_ALLOC;
            } else if (mRequestFadeout) {
                mAttenuationFade -= deltaCoeff;
                if (mAttenuationFade <= 0.0f) {
                    mAttenuationFade = 0.0f;
                    mState = STATE_NO_ALLOC;
                } else {
                    mState = STATE_FADEOUT;
                }
            }
            break;
        case STATE_FADEIN:
            if (!isVisibleCurrentFrame() || !isVisibleOcclusion()) {
                mAttenuationFade = 0.0f;
                mState = STATE_NO_ALLOC;
            } else if (mRequestFadeout) {
                mAttenuationFade -= deltaCoeff;
                if (mAttenuationFade <= 0.0f) {
                    mAttenuationFade = 0.0f;
                    mState = STATE_NO_ALLOC;
                } else {
                    mState = STATE_FADEOUT;
                }
            } else {
                mAttenuationFade += deltaCoeff;
                if (mAttenuationFade >= 1.0f) {
                    mAttenuationFade = 1.0f;
                    mState = STATE_VISIBLE_ALLOC;
                }
            }
            break;
        case STATE_FADEOUT:
            if (!isVisibleCurrentFrame() || !isVisibleOcclusion()) {
                mAttenuationFade = 0.0f;
                mState = STATE_NO_ALLOC;
            } else if (mNotificationAlloc) {
                mAttenuationFade += deltaCoeff;
                if (mAttenuationFade >= 1.0f) {
                    mAttenuationFade = 1.0f;
                    mState = STATE_VISIBLE_ALLOC;
                }
            } else {
                mAttenuationFade -= deltaCoeff;
                if (mAttenuationFade <= 0.0f) {
                    mAttenuationFade = 0.0f;
                    mState = STATE_NO_ALLOC;
                }
            }
            break;
        }
    }
    mNotificationAlloc = false;
    mRequestFadeout = false;
}

__attribute__((weak)) void cShadowPriorityState::issueOcclusionQuery(const sShadow& system, cDraw* pdraw, const uShadow* unit) {
    DDON_STUB("cShadowPriorityState::issueOcclusionQuery")
    /* stub */
}

u32 sShadow::Parameter::getShadowMapSize() const {
    if (mpResource != nullptr) {
        return mpResource->mShadowMapSize;
    } else {
        return 128;
    }
}

u32 sShadow::Parameter::getShadowMapType() const {
    if (mpResource != nullptr) {
        return mpResource->mShadowMapType;
    } else {
        return 0;
    }
}

nDraw::Texture* sShadow::Parameter::getDepthMap() const {
    if (mpResource != nullptr) {
        return mpResource->mDepthMap;
    } else {
        return nullptr;
    }
}

nDraw::Texture* sShadow::Parameter::getTempMap() const {
    if (mpResource != nullptr) {
        return mpResource->mTempMap;
    } else {
        return nullptr;
    }
}

nDraw::Texture* sShadow::Parameter::getDepthStencilMap() const {
    if (mpResource != nullptr) {
        return mpResource->mDepthStencilMap;
    } else {
        return nullptr;
    }
}

nDraw::Texture* sShadow::Parameter::getDepthMapCache() const {
    if (mpNode != nullptr) {
        if (mpNode->mpVCResource != nullptr) {
            return mpNode->mpVCResource->mDepthMapCache;
        }
    }
    return nullptr;
}

nDraw::Texture* sShadow::Parameter::getDepthStencilMapCache() const {
    if (mpNode != nullptr) {
        if (mpNode->mpVCResource != nullptr) {
            return mpNode->mpVCResource->mDepthStencilMapCache;
        }
    }
    return nullptr;
}

f32 sShadow::Parameter::getAttenuation() const {
    if (mpNode != nullptr) {
        if (mViewNum <= 7u) {
            if (mpNode->mpState[mViewNum] != nullptr) {
                if (mpNode->mpShadow != nullptr) {
                    if (mpNode->mpShadow->mManagedType != 1) {
                        return mpNode->mpState[mViewNum]->mAttenuationDistance * mpNode->mpState[mViewNum]->mAttenuationFade;
                    } else {
                        return mpNode->mpState[mViewNum]->mAttenuationDistance;
                    }
                } else {
                    return 0.0f;
                }
            } else {
                return 0.0f;
            }
        } else {
            return 0.0f;
        }
    } else {
        return 0.0f;
    }
}

bool sShadow::Parameter::isExecution() const {
    if (mpNode != nullptr) {
        if (mViewNum <= 7u) {
            if (mpNode->mpState[mViewNum] != nullptr) {
                if ((mpNode->mpState[mViewNum]->mVisibleHistory & 1u) != 0) {
                    return (mpNode->mpState[mViewNum]->mOcclusionVisibleHistory & 31u) != 0;
                }
            }
        }
    }
    return false;
}

MtObject* sShadow::Resource::MyDTI::newInstance() const {
    return new (16u) sShadow::Resource;
}

void sShadow::Resource::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mDepthMap", reinterpret_cast<MtObject* *>(&mDepthMap), 3u, 0u);
}

MtUI* sShadow::Resource::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* sShadow::ViewConsistentResource::MyDTI::newInstance() const {
    return new (16u) sShadow::ViewConsistentResource;
}

void sShadow::ViewConsistentResource::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mDepthMapCache", reinterpret_cast<MtObject* *>(&mDepthMapCache), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDepthStencilMapCache", reinterpret_cast<MtObject* *>(&mDepthStencilMapCache), 3u, 0u);
}

MtUI* sShadow::ViewConsistentResource::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* sShadow::ResourceGroup::MyDTI::newInstance() const {
    return new (16u) sShadow::ResourceGroup;
}

sShadow::ResourceGroup::~ResourceGroup() {
    releaseResources();
}

void sShadow::ResourceGroup::releaseResources() {
    if (mInitialized) {
        for (u32 i = 0; i < 16; i++) {
            if (mResources[i] != nullptr) {
                mResources[i]->release();
                delete mResources[i];
                mResources[i] = nullptr;
            }
        }
        mSystem->releaseAllNodeVCResource();
        for (u32 i = 0; i < 32; i++) {
            if (mResViewConsistent[i] != nullptr) {
                mResViewConsistent[i]->release();
                delete mResViewConsistent[i];
                mResViewConsistent[i] = nullptr;
            }
            mAllocTable[i] = 0xFFFFFFFFu;
        }
        mVcrIndex = 0;
        if (mSharedTexture.mRenderTarget != nullptr) {
            mSharedTexture.mRenderTarget->release();
            mSharedTexture.mRenderTarget = nullptr;
        }
        if (mSharedTexture.mDepthStencil != nullptr) {
            mSharedTexture.mDepthStencil->release();
            mSharedTexture.mDepthStencil = nullptr;
        }
        mInitialized = false;
    }
}

void sShadow::ResourceGroup::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mResourceType", &mResourceType, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "resource", reinterpret_cast<MT_MFUNC>(&::sShadow::ResourceGroup::getResource), reinterpret_cast<MT_MFUNC>(&::sShadow::ResourceGroup::setResource), 163u, reinterpret_cast<MT_MFUNC>(&::sShadow::ResourceGroup::getResourceNumber), reinterpret_cast<MT_MFUNC>(&::sShadow::ResourceGroup::setResourceNumber));
}

const sShadow::Resource* sShadow::ResourceGroup::getResource(u32 index) const {
    if (index < mResourceNum) {
        return mResources[index];
    } else {
        return nullptr;
    }
}

void sShadow::ResourceGroup::setResource(sShadow::Resource*, u32 index) {
}

u32 sShadow::ResourceGroup::getResourceNumber() const {
    return mResourceNum;
}

void sShadow::ResourceGroup::setResourceNumber(u32 num) {
    if (mResourceNum != ((num <= 16u) ? num : 16u)) {
        releaseResources();
        mResourceNum = (num <= 16u) ? num : 16u;
        acquireResources();
    }
}

MtUI* sShadow::ResourceGroup::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void sShadow::ResourceGroup::acquireResources() {
    if (mInitialized) {
        return;
    }
    mInitialized = true;
    u32 rt_offset = 0;
    u32 ds_offset = 0;
    u32 index = 0;
    for (u32 i = 0; i < mResourceNum; i++) {
        u32 rtScratch = 0;
        u32 dsScratch = 0;
        if (!mResources[i]) {
            sShadow::Resource* res = new (16u) sShadow::Resource();
            if (res) {
                res->mShadowMapType = mShadowMapType;
                res->mShadowMapSize = mShadowMapSize;
                if (mResourceType == RESOURCE_TYPE_SPOT) {
                    uSpotShadow::allocateShadowMap(mShadowMapType, mShadowMapSize, &res->mDepthMap, &res->mTempMap, &res->mDepthStencilMap, false, mSharedTexture, rt_offset, ds_offset, true, rtScratch, dsScratch);
                } else if (mResourceType == RESOURCE_TYPE_POINT) {
                    uPointShadow::allocateShadowMap(mShadowMapType, mShadowMapSize, &res->mDepthMap, &res->mTempMap, &res->mDepthStencilMap, false, mSharedTexture, rt_offset, ds_offset, true, rtScratch, dsScratch);
                } else {
                    delete res;
                    res = nullptr;
                }
                mResources[i] = res;
            }
        }
        if (mShadowMapCacheEnable) {
            for (u32 v = 0; v < mCachedViewNum; v++) {
                if (index < mCachedViewNum * mResourceNum && !mResViewConsistent[index]) {
                    sShadow::ViewConsistentResource* res = new (16u) sShadow::ViewConsistentResource();
                    if (res) {
                        res->mShadowMapType = mShadowMapType;
                        res->mShadowMapSize = mShadowMapSize;
                        res->mResourceType = mResourceType;
                        res->mUsed = false;
                        res->mIndex = index;
                        if (mResourceType == RESOURCE_TYPE_SPOT) {
                            uSpotShadow::allocateShadowMap(mShadowMapType, mShadowMapSize, &res->mDepthMapCache, nullptr, &res->mDepthStencilMapCache, true, mSharedTexture, rt_offset, ds_offset, false, rtScratch, dsScratch);
                        } else if (mResourceType == RESOURCE_TYPE_POINT) {
                            uPointShadow::allocateShadowMap(mShadowMapType, mShadowMapSize, &res->mDepthMapCache, nullptr, &res->mDepthStencilMapCache, true, mSharedTexture, rt_offset, ds_offset, false, rtScratch, dsScratch);
                        } else {
                            delete res;
                            res = nullptr;
                        }
                        mResViewConsistent[index] = res;
                        mAllocTable[index] = index;
                        if (res) {
                            index++;
                        }
                    }
                }
            }
        }
    }
    mVcrIndex = index;
    if (mShadowMapCacheEnable && mSystem) {
        sShadow* system = mSystem;
        for (u32 i = 0; i < system->mNodes.length(); i++) {
            sShadow::Node* node = static_cast<sShadow::Node*>(system->mNodes[i]);
            if (node && node->getShadowUnit()) {
                node->getShadowUnit()->invalidateShadowMapCache(0);
            }
        }
    }
}

f32 sShadow::getShadowSizeMulValue() const {
    if (mIsActiveShadowMulValue) {
        return mShadowSizeMulValue;
    } else {
        return 1.0f;
    }
}

void sShadow::invalidateAllShadowMapCache() {
    u32 n = 0;
    if (mNodes.mLength != 0) {
        do {
            Node* node = static_cast<Node*>(mNodes.mpArray[n]);
            if (node != nullptr) {
                if (node->mpShadow != nullptr) {
                    node->mpShadow->invalidateShadowMapCache(0u);
                }
            }
            n += 1u;
        } while (n < mNodes.mLength);
    }
}

MtObject* sShadow::Node::MyDTI::newInstance() const {
    return new (16u) sShadow::Node;
}

sShadow::Node::~Node() {
    for (u32 i = 0; i < 8; i++) {
        if (mpState[i] != nullptr) {
            delete mpState[i];
            mpState[i] = nullptr;
        }
    }
    releaseVCRes();
}

void sShadow::Node::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpShadow", reinterpret_cast<MtObject* *>(&mpShadow), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpState", reinterpret_cast<MtObject* *>(&mpState[0]), 34u, 8u);
    s << MtProperty(static_cast<MtObject*>(this), "mpVCResource", reinterpret_cast<MtObject* *>(&mpVCResource), 3u, 0u);
}

MtUI* sShadow::Node::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void sShadow::Node::updatePriority(const sShadow& system, const sShadow::Context& context, u32 viewNum) {
    if (viewNum < 8) {
        if (mpState[viewNum] == nullptr) {
            cShadowPriorityState* state = nullptr;
            uShadow* unit = mpShadow;
            if (unit != nullptr) {
                switch (unit->getShadowType()) {
                case uShadow::SHADOW_TYPE_SPOT:
                case uShadow::SHADOW_TYPE_POINT:
                    state = new (16u) cShadowPriorityState();
                }
            }
            mpState[viewNum] = state;
        }
        if (mpState[viewNum] != nullptr) {
            mpState[viewNum]->updatePriority(system, context, mpShadow, viewNum);
        }
    }
}

void sShadow::Context::updateView(u32 viewNum) {
    mViewNum = viewNum;
    if (viewNum >= 8) {
        mValid = false;
        return;
    }
    sCamera::Viewport* vp = sCamera::getInstance()->getViewport(static_cast<sCamera::VIEWPORT_NO>(viewNum));
    mValid = true;
    mRegion = vp->getRegion();
    mView = vp->getViewMat();
    mProj = vp->getProjMat();
    mViewProj = mView * mProj;
    MtMatrix ip = mProj.inverse();
    MtVector4 np = MtVector4(0.0f, 0.0f, 0.0f, 1.0f).transform(ip);
    mNearClip = np.z / np.w;
    MtMatrix iv = mView.inverseFast();
    mCameraPos = MtVector3(iv.m[3].x, iv.m[3].y, iv.m[3].z);
    const MtVector4* frustumVec = vp->getFrustum();
    MtPlane plane[6];
    for (u32 i = 0; i < 6; i++) {
        plane[i].normal.x = frustumVec[i].x;
        plane[i].normal.y = frustumVec[i].y;
        plane[i].normal.z = frustumVec[i].z;
        plane[i].dist = frustumVec[i].w;
    }
    mFrustum = MtFrustum(plane);
    MtVector4 v(1.0f, 1.0f, 0.0f, 1.0f);
    MtVector4 dv = v.transform(ip);
    if (dv.w > 0.0f) {
        dv *= 1.0f / dv.w;
    }
    MtVector3 e(fabsf(dv.x), fabsf(dv.y), fabsf(dv.z));
    mProjectionScreenObb = MtOBB(e, iv);
}

MtObject* sShadow::MyDTI::newInstance() const {
    return new (16u) sShadow(64u);
}

void* sShadow::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sShadow::DTI)->memAlloc(sz, align, sShadow::DTI.mID);
}

sShadow::~sShadow() {
    if (mpShadowCacheIDList != nullptr) {
        getAllocator()->memFree(mpShadowCacheIDList);
        mpShadowCacheIDList = nullptr;
    }
    mNodes.deleteAll(true);
    releaseResources();
}

void sShadow::reset() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    if (mNodes.mLength != 0) {
        u32 v0_0 = mNodes.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mNodes.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mNodes.mpArray[i0_3];
                v1_0 = mNodes.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mNodes.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNodes.mpArray));
    }
    mNodes.mpArray = nullptr;
    mNodes.mBufsiz = 0;
    mNodes.mLength = 0;
    void* t0 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(1024ul, 16u);
    memset(t0, 0, 1024ul);
    memcpy(t0, static_cast<const void*>(mNodes.mpArray), static_cast<size_t>(mNodes.mLength) * 8);
    MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNodes.mpArray));
    mNodes.mpArray = static_cast<MtObject* *>(t0);
    mNodes.mBufsiz = 128;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

__attribute__((weak)) void sShadow::move() {
    DDON_STUB("sShadow::move")
    /* stub */
}

void sShadow::updateShadowMapCache(u32 viewNum) {
    if (viewNum != 0) {
        return;
    }
    u32 crc0 = 0xFFFFFFFFu;
    u32 crc1 = 0xFFFFFFFFu;
    if (mContinuousShadowMapCacheValidation) {
        const u32 mode0 = nDraw::MODE_STATIC_SHADOW | nDraw::MODE_SHADOW0_CAST;
        const u32 mode1 = nDraw::MODE_STATIC_SHADOW | nDraw::MODE_SHADOW1_CAST;
        const u32 view = cUnit::VIEW_0;
        for (u32 i = 0; i < sUnit::getInstance()->getLineNum(); i++) {
            u32 moveLineId = sUnit::getInstance()->getMoveLineId(i);
            if (sUnit::getInstance()->getMoveLine(static_cast<MOVE_LINE>(moveLineId))->isDraw()) {
                cUnit* punit = sUnit::getInstance()->getTopUnit(static_cast<MOVE_LINE>(moveLineId));
                while (punit != nullptr) {
                    cUnit* pnext = punit->getNextUnit();
                    _mm_prefetch(reinterpret_cast<const char*>(pnext), _MM_HINT_T0);
                    u32 um = punit->getDrawMode();
                    // workaround
                    const u32 flags = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(punit) + 0x10);
                    if ((flags & 0x14807u) == 0x14802u && sUnit::getInstance()->isGroupDraw(punit)) {
                        u32 p = static_cast<u32>(reinterpret_cast<unsigned long>(punit));
                        if ((um & mode0) == mode0) {
                            crc0 = MtCRC::getHashBlock32(&p, sizeof(p), crc0);
                        }
                        if ((um & mode1) == mode1) {
                            crc1 = MtCRC::getHashBlock32(&p, sizeof(p), crc1);
                        }
                    }
                    punit = pnext;
                }
            }
        }
    }
    mShadowMapCacheSceneHash[viewNum][0] = crc0;
    mShadowMapCacheSceneHash[viewNum][1] = crc1;
}

static auto ddon_emit_0x01ba7480 __attribute__((used)) = &sShadow::isShadowMapCacheEnable;

void sShadow::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mManagementEnable", &mManagementEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "ShadowMapCacheEnable", reinterpret_cast<MT_MFUNC>(&::sShadow::isShadowMapCacheEnable), reinterpret_cast<MT_MFUNC>(&::sShadow::setShadowMapCacheEnable), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mContinuousShadowMapCacheValidation", &mContinuousShadowMapCacheValidation, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mToleranceFrameLengthUpdateShadowMapCache", &mToleranceFrameLengthUpdateShadowMapCache, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "InvalidateAllShadowMapCache", static_cast<MT_MFUNC>(&::sShadow::invalidateAllShadowMapCache), 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mCacheEnabledViewNum", reinterpret_cast<MT_MFUNC>(&::sShadow::getCacheEnabledViewNumber), reinterpret_cast<MT_MFUNC>(&::sShadow::setCacheEnabledViewNumber), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "SpotShadowMapSize", reinterpret_cast<MT_MFUNC>(&::sShadow::getSpotShadowMapSize), reinterpret_cast<MT_MFUNC>(&::sShadow::setSpotShadowMapSize), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "SpotShadowMapType", reinterpret_cast<MT_MFUNC>(&::sShadow::getSpotShadowMapType), reinterpret_cast<MT_MFUNC>(&::sShadow::setSpotShadowMapType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "PointShadowMapSize", reinterpret_cast<MT_MFUNC>(&::sShadow::getPointShadowMapSize), reinterpret_cast<MT_MFUNC>(&::sShadow::setPointShadowMapSize), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "PointShadowMapType", reinterpret_cast<MT_MFUNC>(&::sShadow::getPointShadowMapType), reinterpret_cast<MT_MFUNC>(&::sShadow::setPointShadowMapType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mQueryDispEnable", &mQueryDispEnable, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQueryFrameLatencyTolerance", &mQueryFrameLatencyTolerance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQueryVisibleThresholdPixelNumber", &mQueryVisibleThresholdPixelNumber, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mFadeDistance", reinterpret_cast<MT_MFUNC>(&::sShadow::getFadeDistance), reinterpret_cast<MT_MFUNC>(&::sShadow::setFadeDistance), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mVisibleDistance", reinterpret_cast<MT_MFUNC>(&::sShadow::getVisibleDistance), reinterpret_cast<MT_MFUNC>(&::sShadow::setVisibleDistance), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mResourceNum", reinterpret_cast<MT_MFUNC>(&::sShadow::getResourceNumber), reinterpret_cast<MT_MFUNC>(&::sShadow::setResourceNumber), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mAttenuationDelta", &mAttenuationDelta, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlendWeightPriority", &mBlendWeightPriority, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mThresholdPriorityDelta", &mThresholdPriorityDelta, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mResourceGroup", static_cast<MtObject*>(&mResourceGroup[0]), 33u, 2u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "Nodes", reinterpret_cast<MT_MFUNC>(&::sShadow::getNode), reinterpret_cast<MT_MFUNC>(&::sShadow::setNode), 163u, reinterpret_cast<MT_MFUNC>(&::sShadow::getNodeNum), reinterpret_cast<MT_MFUNC>(&::sShadow::setNodeNum));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mIsActiveShadowMulValue", reinterpret_cast<MT_MFUNC>(&::sShadow::isActiveShadowMulValue), reinterpret_cast<MT_MFUNC>(&::sShadow::setActiveShadowMulValue), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mShadowSizeMulValue", reinterpret_cast<MT_MFUNC>(&::sShadow::getShadowSizeMulValue), reinterpret_cast<MT_MFUNC>(&::sShadow::setShadowSizeMulValue), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mShadowDistanceMulValue", reinterpret_cast<MT_MFUNC>(&::sShadow::getShadowViewDistanceMulValue), reinterpret_cast<MT_MFUNC>(&::sShadow::setShadowViewDistanceMulValue), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mCommonPointShadowDistanceBias", &mCommonPointShadowDistanceBias, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCommonPointShadowDistanceBiasEnable", &mCommonPointShadowDistanceBiasEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRestoreShadowMapUseResolve", &mRestoreShadowMapUseResolve, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRestoreShadowMapCacheEnable", &mRestoreShadowMapCacheEnable, 0u, 0u);
}

void sShadow::setShadowMapCacheEnable(bool enable) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    if (mShadowMapCacheEnable != enable) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        mResourceGroup[0].releaseResources();
        mResourceGroup[1].releaseResources();
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        mShadowMapCacheEnable = enable;
        if (mResourceGroup[0].mShadowMapCacheEnable != enable) {
            mResourceGroup[0].releaseResources();
            mResourceGroup[0].mShadowMapCacheEnable = enable;
            mResourceGroup[0].acquireResources();
        }
        if (mResourceGroup[1].mShadowMapCacheEnable != enable) {
            mResourceGroup[1].releaseResources();
            mResourceGroup[1].mShadowMapCacheEnable = enable;
            mResourceGroup[1].acquireResources();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        mResourceGroup[0].acquireResources();
        mResourceGroup[1].acquireResources();
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
    return;
    abort();
}

u32 sShadow::getCacheEnabledViewNumber() const {
    return mCacheEnabledViewNumber;
}

void sShadow::setCacheEnabledViewNumber(u32 num) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    u32 v1_7;
    if (num > 2u) {
        v1_7 = 2;
    } else {
        v1_7 = (num == 0) ? 1u : num;
    }
    if (mCacheEnabledViewNumber != v1_7) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        mResourceGroup[0].releaseResources();
        mResourceGroup[1].releaseResources();
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        mCacheEnabledViewNumber = v1_7;
        if (mResourceGroup[0].mCachedViewNum != ((v1_7 <= 2u) ? v1_7 : 2u)) {
            mResourceGroup[0].releaseResources();
            mResourceGroup[0].mCachedViewNum = (v1_7 <= 2u) ? v1_7 : 2u;
            mResourceGroup[0].acquireResources();
        }
        u32 v4_9 = (v1_7 <= 2u) ? v1_7 : 2u;
        if (mResourceGroup[1].mCachedViewNum != v4_9) {
            mResourceGroup[1].releaseResources();
            mResourceGroup[1].mCachedViewNum = v4_9;
            mResourceGroup[1].acquireResources();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        mResourceGroup[0].acquireResources();
        mResourceGroup[1].acquireResources();
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
    return;
    abort();
}

u32 sShadow::getSpotShadowMapSize() const {
    return mResourceGroup[0].mShadowMapSize;
}

void sShadow::setSpotShadowMapSize(u32 size) {
    mResourceGroup[RESOURCE_TYPE_SPOT].setShadowMapSize(size);
}

u32 sShadow::getSpotShadowMapType() const {
    return mResourceGroup[0].mShadowMapType;
}

void sShadow::setSpotShadowMapType(u32 type) {
    if (mResourceGroup[0].mShadowMapType != type) {
        mResourceGroup[0].mShadowMapType = type;
        mResourceGroup[0].releaseResources();
        mResourceGroup[0].acquireResources();
    }
}

u32 sShadow::getPointShadowMapSize() const {
    return mResourceGroup[1].mShadowMapSize;
}

void sShadow::setPointShadowMapSize(u32 size) {
    mResourceGroup[RESOURCE_TYPE_POINT].setShadowMapSize(size);
}

u32 sShadow::getPointShadowMapType() const {
    return mResourceGroup[1].mShadowMapType;
}

void sShadow::setPointShadowMapType(u32 type) {
    if (mResourceGroup[1].mShadowMapType != type) {
        mResourceGroup[1].mShadowMapType = type;
        mResourceGroup[1].releaseResources();
        mResourceGroup[1].acquireResources();
    }
}

void sShadow::setFadeDistance(f32 distance) {
    if (distance >= mVisibleDistance) {
        mFadeDistance = mVisibleDistance + -1.0f;
    } else {
        mFadeDistance = distance;
    }
}

void sShadow::setVisibleDistance(f32 distance) {
    if (mFadeDistance >= distance) {
        mVisibleDistance = mFadeDistance + 1.0f;
    } else {
        mVisibleDistance = distance;
    }
}

u32 sShadow::getResourceNumber() const {
    return mResourceNum;
}

void sShadow::setResourceNumber(u32 num) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    if (mResourceNum != ((num <= 16u) ? num : 16u)) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        mResourceGroup[0].releaseResources();
        mResourceGroup[1].releaseResources();
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        mResourceNum = (num <= 16u) ? num : 16u;
        if (mResourceGroup[0].mResourceNum != ((num <= 16u) ? num : 16u)) {
            mResourceGroup[0].releaseResources();
            mResourceGroup[0].mResourceNum = (num <= 16u) ? num : 16u;
            mResourceGroup[0].acquireResources();
        }
        if (mResourceGroup[1].mResourceNum != ((num <= 16u) ? num : 16u)) {
            mResourceGroup[1].releaseResources();
            mResourceGroup[1].mResourceNum = (num <= 16u) ? num : 16u;
            mResourceGroup[1].acquireResources();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        mResourceGroup[0].acquireResources();
        mResourceGroup[1].acquireResources();
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
    return;
    abort();
}

sShadow::Node* sShadow::getNode(u32 index) {
    if (index < mNodes.mLength) {
        return static_cast<Node*>(mNodes.mpArray[index]);
    } else {
        return nullptr;
    }
}

void sShadow::setNode(sShadow::Node* unit, u32 index) {
}

u32 sShadow::getNodeNum() {
    return mNodes.mLength;
}

void sShadow::setNodeNum(u32 num) {
    if (num < mNodes.mLength) {
        u32 v0_0 = mNodes.mLength;
        u32 v0_3 = num;
        u32 v1_0;
        for (;;) {
            if (mNodes.mpArray[v0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mNodes.mpArray[v0_3];
                v1_0 = mNodes.mLength;
            }
            if ((v0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                v0_3 += 1u;
            } else {
                break;
            }
        }
    }
    mNodes.resize(num);
}

bool sShadow::isActiveShadowMulValue() const {
    return mIsActiveShadowMulValue;
}

void sShadow::setActiveShadowMulValue(bool NewIsActiveShadowMulValue) {
    if (mIsActiveShadowMulValue == NewIsActiveShadowMulValue) {
        return;
    }
    cSystem::cAutoCriticalSection CriticalSectionStart(this);
    mIsActiveShadowMulValue = NewIsActiveShadowMulValue;
    for (u32 t0 = 0, t1 = sUnit::getInstance()->getLineNum(); t0 < t1; t0++) {
        for (cUnit* t2 = sUnit::getInstance()->getTopUnit(static_cast<MOVE_LINE>(sUnit::getInstance()->getMoveLineId(t0))); t2 != nullptr; t2 = t2->getNextUnit()) {
            if (t2->isKindOf(uShadow::DTI)) {
                static_cast<uShadow*>(t2)->reflectSystemValueUpdateMapSize();
                static_cast<uShadow*>(t2)->reflectSystemValueUpdateShadowViewDistance();
            }
        }
    }
}

void sShadow::setShadowSizeMulValue(f32 NewShadowSizeMulValue) {
    if (mShadowSizeMulValue == NewShadowSizeMulValue) {
        return;
    }
    cSystem::cAutoCriticalSection CriticalSectionStart(this);
    mShadowSizeMulValue = NewShadowSizeMulValue;
    if (!mIsActiveShadowMulValue) {
        return;
    }
    for (u32 t0 = 0, t1 = sUnit::getInstance()->getLineNum(); t0 < t1; t0++) {
        for (cUnit* t2 = sUnit::getInstance()->getTopUnit(static_cast<MOVE_LINE>(sUnit::getInstance()->getMoveLineId(t0))); t2 != nullptr; t2 = t2->getNextUnit()) {
            if (t2->isKindOf(uShadow::DTI)) {
                static_cast<uShadow*>(t2)->reflectSystemValueUpdateMapSize();
            }
        }
    }
}

f32 sShadow::getShadowViewDistanceMulValue() const {
    if (mIsActiveShadowMulValue) {
        return mShadowDistanceMulValue;
    } else {
        return 1.0f;
    }
}

void sShadow::setShadowViewDistanceMulValue(f32 NewShadowDistanceMulValue) {
    if (mShadowDistanceMulValue == NewShadowDistanceMulValue) {
        return;
    }
    cSystem::cAutoCriticalSection CriticalSectionStart(this);
    mShadowDistanceMulValue = NewShadowDistanceMulValue;
    if (!mIsActiveShadowMulValue) {
        return;
    }
    for (u32 t0 = 0, t1 = sUnit::getInstance()->getLineNum(); t0 < t1; t0++) {
        for (cUnit* t2 = sUnit::getInstance()->getTopUnit(static_cast<MOVE_LINE>(sUnit::getInstance()->getMoveLineId(t0))); t2 != nullptr; t2 = t2->getNextUnit()) {
            if (t2->isKindOf(uShadow::DTI)) {
                static_cast<uShadow*>(t2)->reflectSystemValueUpdateShadowViewDistance();
            }
        }
    }
}

MtUI* sShadow::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sShadow::attach(uShadow* unit) {
    if (unit == nullptr) {
        return;
    }
    Node* node = new (16u) Node;
    node->setShadowUnit(unit);
    lock();
    mNodes.add(node);
    unlock();
}

void sShadow::detach(uShadow* unit) {
    if (unit == nullptr) {
        return;
    }
    lock();
    sShadow::Node* node = nullptr;
    for (u32 i = 0; i < mNodes.length(); i++) {
        node = static_cast<sShadow::Node*>(mNodes[i]);
        if (node != nullptr && node->getShadowUnit() == unit) {
            delete node;
            mNodes.erase(i);
            break;
        }
    }
    if (node != nullptr) {
        for (u32 f = 0; f < MAX_FRAME_NUM; f++) {
            for (u32 v = 0; v < 8; v++) {
                for (u32 r = 0; r < MAX_RESOURCE_NUM; r++) {
                    if (node == mBundleLists[f][v][r].getNode()) {
                        mBundleLists[f][v][r].Initialize();
                        break;
                    }
                }
            }
        }
    }
    unlock();
}

bool sShadow::requestResource(u32 viewNum, const uShadow* unit, sShadow::Parameter& param) {
    bool ret = false;
    if (mManagementEnable && unit != nullptr && viewNum < 8) {
        Bundle* bundle = nullptr;
        for (u32 r = 0; r < mResourceNum; r++) {
            if (mBundleLists[mCurrentFrameCount][viewNum][r].getShadowUnit() == unit) {
                bundle = &mBundleLists[mCurrentFrameCount][viewNum][r];
                break;
            }
        }
        if (bundle != nullptr) {
            const Resource* res = nullptr;
            uShadow* shadow = bundle->getShadowUnit();
            if (shadow != nullptr) {
                switch (shadow->getShadowType()) {
                case uShadow::SHADOW_TYPE_SPOT:
                    res = mResourceGroup[0].getResource(bundle->getResourceIndex());
                    break;
                case uShadow::SHADOW_TYPE_POINT:
                    res = mResourceGroup[1].getResource(bundle->getResourceIndex());
                    break;
                default:
                    break;
                }
            }
            if (res != nullptr) {
                param.mViewNum = viewNum;
                param.mpNode = bundle->getNode();
                param.mpResource = res;
                ret = true;
            }
        }
    }
    return ret;
}

bool sShadow::queryExecution(u32 viewNum, const uShadow* unit, f32& attenuation) {
    if (!mManagementEnable) {
        attenuation = 0.0f;
        return false;
    }
    if (unit == nullptr) {
        attenuation = 0.0f;
        return false;
    }
    if (viewNum <= 7u) {
        if (mNodes.mLength == 0) {
            attenuation = 0.0f;
            return false;
        }
    } else {
        attenuation = 0.0f;
        return false;
    }
    u32 i = 0;
    do {
        Node* target = static_cast<Node*>(mNodes.mpArray[i]);
        if (target != nullptr) {
            if (unit == target->mpShadow) {
                if (target->mpState[viewNum] != nullptr) {
                    if (unit->mManagedType != 1) {
                        attenuation = target->mpState[viewNum]->mAttenuationDistance * target->mpState[viewNum]->mAttenuationFade;
                    } else {
                        attenuation = target->mpState[viewNum]->mAttenuationDistance;
                    }
                    if ((target->mpState[viewNum]->mVisibleHistory & 1u) != 0) {
                        return (target->mpState[viewNum]->mOcclusionVisibleHistory & 31u) != 0;
                    }
                } else {
                    attenuation = 0.0f;
                }
                return false;
            }
        }
        i += 1u;
    } while (i < mNodes.mLength);
    attenuation = 0.0f;
    return false;
}

void sShadow::issueOcclusionQuery(cDraw* pdraw, const uShadow* unit) {
    if (mManagementEnable && mQueryEnable && pdraw != nullptr && unit != nullptr && (pdraw->getDrawMode() & nDraw::MODE_DEFAULT) != 0) {
        Node* target = nullptr;
        for (u32 i = 0; i < mNodes.length(); i++) {
            Node* node = static_cast<Node*>(mNodes[i]);
            if (node != nullptr && node->getShadowUnit() == unit) {
                target = node;
                break;
            }
        }
        switch (unit->getShadowType()) {
        case uShadow::SHADOW_TYPE_SPOT:
        case uShadow::SHADOW_TYPE_POINT:
            if (target != nullptr) {
                nDraw::DRAW_VIEW v = pdraw->getDrawView();
                target->issueOcclusionQuery(*this, pdraw, v);
            }
            break;
        }
    }
}

void sShadow::setupManagedShadow(cDraw* pdraw) {
    u32 v = pdraw->mContext.view;
    u32 v0_0;
    unsigned int i0_3;
    if (v > 7u) {
        return;
    } else {
        if ((sCamera::mpInstance)->mViewport[v].mVisible) {
            if ((sCamera::mpInstance)->mViewport[v].mpCamera != nullptr) {
                if (!mManagementEnable) {
                    if (mContinuousShadowMapCacheValidation) {
                        if (mNodes.mLength != 0) {
                            v0_0 = mNodes.mLength;
                            i0_3 = 0;
                        } else {
                            return;
                        }
                    } else {
                        return;
                    }
                } else {
                    if (mNodes.mLength != 0) {
                        v0_0 = mNodes.mLength;
                        i0_3 = 0;
                    } else {
                        return;
                    }
                }
            } else {
                return;
            }
        } else {
            return;
        }
    }
    u32 v1_0;
    for (;;) {
        Node* node = static_cast<Node*>(mNodes.mpArray[i0_3]);
        if (node == nullptr) {
            v1_0 = v0_0;
        } else {
            if (node->mpShadow == nullptr) {
                v1_0 = v0_0;
            } else {
                node->mpShadow->setupManaged(v);
                v1_0 = mNodes.mLength;
            }
        }
        if ((i0_3 + 1u) < v1_0) {
            v0_0 = v1_0;
            i0_3 += 1u;
        } else {
            break;
        }
    }
}

u32 sShadow::getShadowMapCacheSceneHash(u32 viewNum, u32 shadowGroup) {
    if (viewNum > 7 || shadowGroup > 1) {
        return 0xffffffff;
    }
    return mShadowMapCacheSceneHash[viewNum][shadowGroup];
}

uintptr sShadow::allocShadowCacheID(const uintptr req_cache_id) {
    lock();
    uintptr cache_id = AllocShadowCacheID(req_cache_id);
    unlock();
    return cache_id;
}

void sShadow::freeShadowCacheID(const uintptr cache_id) {
    if (mThreadSafe || cSystem::mJobSafe) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    for (u32 i = 0; i < getInstance()->mShadowCacheIDListMax; i++) {
        if (getInstance()->mpShadowCacheIDList[i] == cache_id) {
            getInstance()->mpShadowCacheIDList[i] = 0;
            break;
        }
    }
    if (mThreadSafe || cSystem::mJobSafe) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
}

const MtDTI& sShadow::getDTI() const {
    return sShadow::DTI;
}

const MtDTI& cShadowPriorityState::getDTI() const {
    return cShadowPriorityState::DTI;
}

const MtDTI& sShadow::Resource::getDTI() const {
    return sShadow::Resource::DTI;
}

const MtDTI& sShadow::ViewConsistentResource::getDTI() const {
    return sShadow::ViewConsistentResource::DTI;
}

const MtDTI& sShadow::ResourceGroup::getDTI() const {
    return sShadow::ResourceGroup::DTI;
}

const MtDTI& sShadow::Node::getDTI() const {
    return sShadow::Node::DTI;
}

inline cShadowPriorityState::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShadowPriorityState::MyDTI cShadowPriorityState::DTI("cShadowPriorityState", &::MtObject::DTI, 56ul, 0u, 1u);

inline sShadow::Resource::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sShadow::Resource::MyDTI sShadow::Resource::DTI("sShadow::Resource", &::MtObject::DTI, 40ul, 0u, 0u);

inline sShadow::ViewConsistentResource::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sShadow::ViewConsistentResource::MyDTI sShadow::ViewConsistentResource::DTI("sShadow::ViewConsistentResource", &::MtObject::DTI, 48ul, 0u, 0u);

inline sShadow::ResourceGroup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sShadow::ResourceGroup::MyDTI sShadow::ResourceGroup::DTI("sShadow::ResourceGroup", &::MtObject::DTI, 576ul, 0u, 0u);

inline sShadow::Node::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sShadow::Node::MyDTI sShadow::Node::DTI("sShadow::Node", &::MtObject::DTI, 96ul, 0u, 0u);

inline sShadow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sShadow::MyDTI sShadow::DTI("sShadow", &::cSystem::DTI, 7968ul, 0u, 0u);

inline cShadowPriorityState::cShadowPriorityState() {
    mPriority = 0.0f;
    mAttenuationDistance = 1.0f;
    mAttenuationFade = 0.0f;
    mState = 0;
    mVisibleHistory = 0;
    mOcclusionVisibleHistory = 0;
    mIntersectNearPlaneHistory = 0;
    mFrameLastOcclusion = 0;
    mNotificationAlloc = false;
    mRequestFadeout = false;
    mpOcclusionQuery = new (16u) nDraw::OcclusionQuery();
}

inline bool cShadowPriorityState::isVisibleCurrentFrame() const {
    return (mVisibleHistory & 1) != 0;
}

inline bool cShadowPriorityState::isVisibleOcclusion() const {
    return (mOcclusionVisibleHistory & 0x1f) != 0;
}

inline bool cShadowPriorityState::isVisibleTriggerCurrentFrame(const sShadow& system) const {
    bool ret = false;
    if (system.isQueryEnable()) {
        u32 trigger = mOcclusionVisibleHistory ^ (mOcclusionVisibleHistory >> 1);
        for (u32 i = 0; i < system.getQueryFrameLatencyTolerance(); i++) {
            u32 mask = ~(0xffffffff << (i + 2));
            if ((mVisibleHistory & mask) == mask && (trigger & mask) == (1u << i)) {
                ret = true;
                break;
            }
        }
    } else {
        ret = (mVisibleHistory & 3) == 1;
    }
    return ret;
}

inline void* cShadowPriorityState::operator new(size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(cShadowPriorityState::DTI)->memAlloc(sz, align, cShadowPriorityState::DTI.getID());
}

inline uintptr sShadow::AllocShadowCacheID(const uintptr req_cache_id) {
    // unproven
    uintptr request_id = req_cache_id;
    uintptr cache_id = request_id;
    const u32 MAX_ALLOCLOOP = 3;
    s32 entryNo = -1;
    for (u32 loop = 0; loop < MAX_ALLOCLOOP; loop++) {
        for (u32 i = 0; i < mpInstance->mShadowCacheIDListMax; i++) {
            if (mpInstance->mpShadowCacheIDList[i] == request_id) {
                cache_id = mpInstance->mShadowCacheIDRandParam * 64 + 0x3b8a40;
                mpInstance->mShadowCacheIDRandParam++;
                break;
            }
            if (entryNo < 0) {
                entryNo = mpInstance->mpShadowCacheIDList[i] == 0 ? static_cast<s32>(i) : entryNo;
            }
        }
        if (cache_id == request_id) {
            break;
        }
        request_id = cache_id;
    }
    if (entryNo >= 0) {
        mpInstance->mpShadowCacheIDList[entryNo] = cache_id;
    }
    return cache_id;
}

inline const sShadow::Resource* sShadow::getResource(const sShadow::Bundle& bundle) {
    // unproven
    u32 t = 0;
    uShadow* shadow = bundle.getShadowUnit();
    if (shadow == nullptr) {
        return nullptr;
    }
    switch (shadow->getShadowType()) {
    case uShadow::SHADOW_TYPE_SPOT:
        t = 0;
        break;
    case uShadow::SHADOW_TYPE_POINT:
        t = 1;
        break;
    default:
        return nullptr;
    }
    const sShadow::Resource* res = mResourceGroup[t].getResource(bundle.getResourceIndex());
    return res;
}

inline void sShadow::releaseAllNodeVCResource() {
    for (u32 i = 0; i < mNodes.length(); i++) {
        Node* node = static_cast<Node*>(mNodes[i]);
        if (node != nullptr) {
            node->releaseVCRes();
        }
    }
}

inline void sShadow::releaseResources() {
    lock();
    for (u32 i = 0; i < 2; i++) {
        mResourceGroup[i].releaseResources();
    }
    unlock();
}

inline void sShadow::releaseVCResource(sShadow::ViewConsistentResource* resource) {
    // unproven
    const u32 type = resource->getResourceType();
    if (type < 2) {
        mResourceGroup[type].releaseVCResource(resource);
    }
}

inline sShadow::Context::~Context() {
    // unproven
}

inline void sShadow::Node::issueOcclusionQuery(const sShadow& system, cDraw* pdraw, u32 viewNum) {
    if (viewNum < 8u && mpState[viewNum] != nullptr && mpShadow != nullptr) {
        mpState[viewNum]->issueOcclusionQuery(system, pdraw, mpShadow);
    }
}

inline void sShadow::Node::releaseVCRes() {
    if (mpVCResource != nullptr) {
        sShadow::getInstance()->releaseVCResource(mpVCResource);
    }
    mpVCResource = nullptr;
}

inline void sShadow::Node::setShadowUnit(uShadow* unit) {
    if (unit != nullptr) {
        mpShadow = unit;
    }
}

inline sShadow::ResourceGroup::ResourceGroup() {
    mInitialized = false;
    mSystem = nullptr;
    mResourceType = 0;
    mResourceNum = 0;
    mShadowMapSize = 128;
    mShadowMapType = 0;
    mShadowMapCacheEnable = false;
    for (u32 i = 0; i < 16; i++) {
        mResources[i] = nullptr;
    }
    mCachedViewNum = 1;
    mVcrIndex = 0;
    for (u32 i = 0; i < 32; i++) {
        mResViewConsistent[i] = nullptr;
        mAllocTable[i] = 0xffffffff;
    }
    mSharedTexture.mRenderTarget = nullptr;
    mSharedTexture.mDepthStencil = nullptr;
}

inline void* sShadow::ResourceGroup::operator new(size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI)->memAlloc(sz, align, DTI.getID());
}

inline void sShadow::ResourceGroup::releaseVCResource(sShadow::ViewConsistentResource* resource) {
    // unproven
    if (resource->mUsed && mVcrIndex < 32 && resource->mIndex < 32 && mResViewConsistent[resource->mIndex] == resource) {
        mAllocTable[mVcrIndex] = resource->mIndex;
        mVcrIndex++;
        resource->mUsed = false;
    }
}

inline void sShadow::ResourceGroup::setShadowMapSize(u32 size) {
    u32 mapSize = static_cast<u32>(static_cast<f32>(size) * sShadow::getInstance()->getShadowSizeMulValue());
    mapSize = mapSize < 2048u ? mapSize : 2048u;
    mapSize = mapSize > 32u ? mapSize : 32u;
    if (mapSize != mShadowMapSize) {
        mShadowMapSizeOriginal = size;
        mShadowMapSize = mapSize;
        releaseResources();
        acquireResources();
    }
}

