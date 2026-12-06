// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "sScene.h"
#include "../MT/MtCollision.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeomAABB.h"
#include "../MT/MtGeomSphere.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtRandom.h"
#include "../MT/MtSynchronize.h"
#include "../MT/MtType.h"
#include "cDraw.h"
#include "cDynamicBVHCollision.h"
#include "cResource.h"
#include "cSystem.h"
#include "cUnit.h"
#include "nDraw.h"
#include "nDrawBuffer.h"
#include "nDrawConstantTable.h"
#include "nDrawInputLayout.h"
#include "nDrawResource.h"
#include "nDrawShader.h"
#include "nDrawTexture.h"
#include "nDrawVertexBuffer.h"
#include "rTexture.h"
#include "sApp.h"
#include "sCamera.h"
#include "sMain.h"
#include "sRender.h"
#include "sResource.h"
#include "sShader2.h"
#include "sUnit.h"
#include "uFog.h"
#include "uGrassEffect.h"
#include "uGrassWind.h"
#include "uLight.h"
#include "uShadow.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

uFog::FOG_PARAM* sScene_mFogZeroParam;

const MtDTI& sScene::getDTI() const {
    return sScene::DTI;
}

sScene::sScene(u32 max_pool) {
    DDON_STUB("sScene::sScene")
    /* stub */
}

__attribute__((noinline)) sScene::~sScene() {
    DDON_STUB("sScene::~sScene")
    /* stub */
}

__attribute__((weak)) void sScene::reset() {
    DDON_STUB("sScene::reset")
    /* stub */
}

void sScene::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mUseApproximateLighting", &mUseApproximateLighting, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUseBruteForceLighting", &mUseBruteForceLighting, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUberWindThreshold", &mUberWindThreshold, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUnitNum", &mUnitNum, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUseBVH", &mUseBVH, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShowLightTree", &mShowLightTree, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShowWindTree", &mShowWindTree, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDebugView", &mDebugView, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTestParam", &mTestParam, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTestPosition", &mTestPosition, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTestDirection", &mTestDirection, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTestColor", &mTestColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTestType", &mTestType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDummyColor", &mDummyColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTestTexture", "resource", static_cast<void*>(&mpTestTexture), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWireFrame", &mWireFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTextureInfos", static_cast<MtObject*>(&mTextureInfos[0]), 32u, mTextureInfoNum);
    s << MtProperty(static_cast<MtObject*>(this), "mUberWindThreshold", &mUberWindThreshold, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsUberFog", &mIsUberFog, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsUberFog2", &mIsUberFog2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCorrectBloomPassageFrame", &mCorrectBloomPassageFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCorrectBloomUseFrame", &mCorrectBloomUseFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCorrectBloomNearestDistance", &mCorrectBloomNearestDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCorrectBloomMaxThreshold", &mCorrectBloomMaxThreshold, 0u, 0u);
}

MtUI* sScene::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sScene::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mpTree[0]->cDynamicBVHCollision::applyWorldOffset(offset);
    mpTree[1]->cDynamicBVHCollision::applyWorldOffset(offset);
}

__attribute__((weak)) void sScene::move() {
    DDON_STUB("sScene::move")
    /* stub */
}

__attribute__((weak)) void sScene::resetEnvelopeFlag() {
    DDON_STUB("sScene::resetEnvelopeFlag")
    /* stub */
}

__attribute__((weak)) void sScene::begin() {
    DDON_STUB("sScene::begin")
    /* stub */
}

__attribute__((weak)) void sScene::end() {
    DDON_STUB("sScene::end")
    /* stub */
}

__attribute__((weak)) void sScene::setup(cDraw* pdraw) {
    DDON_STUB("sScene::setup")
    /* stub */
}

__attribute__((weak)) void sScene::setLightState(cDraw* pdraw, u32 light_group, u32 max_dynamic_light, const MtSphere& boundary) {
    DDON_STUB("sScene::setLightState")
    /* stub */
}

__attribute__((weak)) void sScene::setAmbientState(cDraw* pdraw, u32 light_group, u32 ambient_type, const MtSphere& boundary) {
    DDON_STUB("sScene::setAmbientState")
    /* stub */
}

__attribute__((weak)) void sScene::setFogState(cDraw* pdraw, u32 group) {
    DDON_STUB("sScene::setFogState")
    /* stub */
}

__attribute__((weak)) bool sScene::setShadowState(cDraw* pdraw, u32 shadow_group) {
    DDON_STUB("sScene::setShadowState")
    return {};
}

__attribute__((weak)) void sScene::setWindState(cDraw* pdraw, u32 max_wind, const MtAABB& boundary, const u32 wind_type_mask, const u32 wind_group_mask, const f32 freq_factor, const f32 dir_power_scale, const f32 point_power_scale) {
    DDON_STUB("sScene::setWindState")
    /* stub */
}

__attribute__((weak)) u32 sScene::getWind(u32 max_wind, const MtAABB& boundary, cUnit* * ppwinds, const u32 wind_type_mask, const u32 wind_group_mask) {
    DDON_STUB("sScene::getWind")
    return {};
}

__attribute__((weak)) void sScene::setToneMapState(cDraw* pdraw) {
    DDON_STUB("sScene::setToneMapState")
    /* stub */
}

void sScene::attach(cUnit* punit) {
    // Approximate from the ELF
    if (punit == nullptr) {
        return;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        u32 t0 = mUnitNum;
        if (t0 < (mUnitPoolMax >> 1)) {
            mUnitNum = t0 + 1u;
            mpUnitPool[t0] = punit;
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        }
    } else {
        u32 t0 = mUnitNum;
        if (t0 < (mUnitPoolMax >> 1)) {
            mUnitNum = t0 + 1u;
            mpUnitPool[t0] = punit;
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        }
    }
}

void sScene::detach(cUnit* punit) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    u32 v0_0 = mUnitNum;
    if (v0_0 != 0) {
        cUnit* * v0_1 = mpUnitPool;
        cUnit* * p0_2 = v0_1;
        for (unsigned int i0_3 = 0;;) {
            if (punit == (*p0_2)) {
                mUnitNum = v0_0 - 1u;
                *p0_2 = v0_1[v0_0 - 1u];
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                        return;
                    }
                }
                return;
            } else {
                if ((i0_3 + 1u) < v0_0) {
                    p0_2 += 1;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

__attribute__((weak)) const MT_ENUM* sScene::getLightGroupType() {
    DDON_STUB("sScene::getLightGroupType")
    return nullptr;
}

const MT_CTSTR* sScene::getLightGroupTips() {
    return nullptr;
}

__attribute__((weak)) const MT_ENUM* sScene::getWindGroupType() {
    DDON_STUB("sScene::getWindGroupType")
    return nullptr;
}

const MT_CTSTR* sScene::getWindGroupTips() {
    return nullptr;
}

__attribute__((weak)) void sScene::setMultiShadowState(cDraw* pdraw, u32 shadowGroupMask, u32 maxNumGroup0, u32 maxNumGroup1, const MtSphere& boundary) const {
    DDON_STUB("sScene::setMultiShadowState")
    /* stub */
}

void sScene::resetMultiShadowState(cDraw* pdraw) const {
    uShadow::setNullShadowReceiveState(pdraw, 0u);
    uShadow::setNullShadowReceiveState(pdraw, 1u);
    uShadow::setNullShadowReceiveState(pdraw, 2u);
    uShadow::setNullShadowReceiveState(pdraw, 3u);
}

__attribute__((weak)) u32 sScene::createEnvelope(u32 num) {
    DDON_STUB("sScene::createEnvelope")
    return {};
}

__attribute__((weak)) void sScene::releaseEnvelope(u32 handle) {
    DDON_STUB("sScene::releaseEnvelope")
    /* stub */
}

__attribute__((weak)) void* sScene::lockEnvelope(u32 handle) {
    DDON_STUB("sScene::lockEnvelope")
    return nullptr;
}

__attribute__((weak)) void sScene::unlockEnvelope(u32 handle) {
}

__attribute__((weak)) void sScene::setEnvelope(cDraw* pdraw, u32 handle) {
    DDON_STUB("sScene::setEnvelope")
    /* stub */
}

u32 sScene::getTextureDetail(MT_CTSTR path) {
    return mTextureDetail;
}

u32 sScene::getTextureMipLimite(MT_CTSTR path) {
    return mTextureMipLimite;
}

__attribute__((weak)) void sScene::setupLightGroup(cDraw* pdraw, u32 light_group) {
    DDON_STUB("sScene::setupLightGroup")
    /* stub */
}

__attribute__((weak)) void sScene::detachNode(sScene::Node& node) {
    if (node.handle == nullptr) {
        return;
    }
    
    u32 type = node.attr & 0xfu;
    if (type > 1u) {
        return;
    }
    
    cDynamicBVHCollision* t = mpTree[type];
    if (t != nullptr && t->isEnableRoot()) {
        cDynamicBVHCollision::Node* n = static_cast<cDynamicBVHCollision::Node*>(node.handle);
        if (mThreadSafe | cSystem::mJobSafe) {
            mCS.lock();
        }
    
        u32 pn = t->getInsertLeafNum();
        t->removeLeaf(n);
        if (pn != 0 && !t->isEnableRoot()) {
            t->removeAll();
        }
    
        if (mThreadSafe | cSystem::mJobSafe) {
            mCS.unlock();
        }
    }
    
    node.attr = 0;
    node.handle = nullptr;
}

__attribute__((weak)) s32 sScene::compare(const void* p1, const void* p2) {
    DDON_STUB("sScene::compare")
    return {};
}

__attribute__((weak)) void sScene::initSysGeom() {
    DDON_STUB("sScene::initSysGeom")
    /* stub */
}

__attribute__((weak)) void sScene::initSysTexture() {
    DDON_STUB("sScene::initSysTexture")
    /* stub */
}

__attribute__((weak)) nDraw::VertexBuffer* sScene::createSphere(u32 div, nDraw::InputLayout* pvdecl) {
    DDON_STUB("sScene::createSphere")
    return nullptr;
}

__attribute__((weak)) nDraw::VertexBuffer* sScene::createCube(u32 div, nDraw::InputLayout* pvdecl) {
    DDON_STUB("sScene::createCube")
    return nullptr;
}

__attribute__((weak)) nDraw::VertexBuffer* sScene::createCone(u32 div, nDraw::InputLayout* pvdecl) {
    DDON_STUB("sScene::createCone")
    return nullptr;
}

__attribute__((weak)) bool sScene::isMultiShadowUnit() {
    DDON_STUB("sScene::isMultiShadowUnit")
    return {};
}

uShadow* sScene::getShadowUnit(uLight* light) {
    // Approximate from the ELF
    cUnit* v2_8;
    if (light == nullptr) {
        v2_8 = nullptr;
    } else {
        if (mUnitMap[4].count == 0) {
            v2_8 = nullptr;
        } else {
            for (unsigned int i0_3 = 0;;) {
                cUnit* t0 = mpUnitPool[i0_3 + mUnitMap[4].offset];
                if ((sUnit::mpInstance)->sUnit::isDrawUnit(t0)) {
                    if (static_cast<uShadow*>(t0)->isMappedTo(light)) {
                        v2_8 = t0;
                        break;
                    }
                }
                if ((i0_3 + 1u) < mUnitMap[4].count) {
                    i0_3 += 1u;
                } else {
                    v2_8 = nullptr;
                    break;
                }
            }
        }
    }
    return static_cast<uShadow*>(v2_8);
}

bool sScene::attachNode(uLight* light, sScene::Node& node) {
    // Approximate from the ELF
    if (light != nullptr) {
        if ((light->mBound & 1u) != 0) {
            if (mpTree[0] != nullptr) {
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                        abort();
                    }
                    cDynamicBVHCollision::Node* n = mpTree[0]->cDynamicBVHCollision::insertLeaf(light->mBoundingBox, static_cast<MtObject*>(light));
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                    node.attr = 0;
                    node.handle = static_cast<void*>(n);
                    return true;
                } else {
                    cDynamicBVHCollision::Node* n = mpTree[0]->cDynamicBVHCollision::insertLeaf(light->mBoundingBox, static_cast<MtObject*>(light));
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                    node.attr = 0;
                    node.handle = static_cast<void*>(n);
                    return true;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

__attribute__((weak)) bool sScene::attachNode(uGrassWind* wind, sScene::Node& node) {
    DDON_STUB("sScene::attachNode")
    return {};
}

__attribute__((weak)) void sScene::updateNode(const MtAABB& bound, const sScene::Node& node) {
    DDON_STUB("sScene::updateNode")
    /* stub */
}

__attribute__((weak)) u32 sScene::callbackLightEnumeration(MtGeometry& TraverseConvex, MtObject* pLeaf, void* pUserPtr) {
    DDON_STUB("sScene::callbackLightEnumeration")
    return {};
}

__attribute__((weak)) u32 sScene::callbackSHLightEnumeration(MtGeometry& TraverseConvex, MtObject* pLeaf, void* pUserPtr) {
    DDON_STUB("sScene::callbackSHLightEnumeration")
    return {};
}

__attribute__((weak)) u32 sScene::callbackWindEnumeration(MtGeometry& TraverseConvex, MtObject* pLeaf, void* pUserPtr) {
    DDON_STUB("sScene::callbackWindEnumeration")
    return {};
}

__attribute__((weak)) u32 sScene::pickDynamicLightFromScene(uLight* * outputLightTbl, nDraw::DRAW_VIEW dview, u32 light_group, u32 max_dynamic_light, const MtSphere& boundary) {
    DDON_STUB("sScene::pickDynamicLightFromScene")
    return {};
}

void sScene::addCorrectBloomPassageFrame(f32 add) {
    mCorrectBloomPassageFrame = mCorrectBloomPassageFrame + add;
    if (mCorrectBloomPassageFrame > mCorrectBloomUseFrame) {
        mCorrectBloomPassageFrame = mCorrectBloomUseFrame;
    }
    if (0.0f > mCorrectBloomPassageFrame) {
        mCorrectBloomPassageFrame = 0.0f;
    }
}

inline sScene::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sScene::MyDTI sScene::DTI("sScene", &::cSystem::DTI, 5168ul, 0u, 0u);

sScene* sScene::mpInstance;

__attribute__((weak)) MtObject* sScene::MyDTI::newInstance() const {
    DDON_STUB("sScene::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sScene::TextureInfo::getDTI() const {
    return sScene::TextureInfo::DTI;
}

__attribute__((weak)) void sScene::TextureInfo::createProperty(MtPropertyList& s) {
    DDON_STUB("sScene::TextureInfo::createProperty")
    /* stub */
}

inline sScene::TextureInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sScene::TextureInfo::MyDTI sScene::TextureInfo::DTI("sScene::TextureInfo", &::MtObject::DTI, 32ul, 0u, 0u);

MtObject* sScene::TextureInfo::MyDTI::newInstance() const {
    return new (16u) sScene::TextureInfo;
}

