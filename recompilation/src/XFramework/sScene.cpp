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
#include "nDrawTexture.h"
#include "nDrawVertexBuffer.h"
#include "rTexture.h"
#include "sCamera.h"
#include "sMain.h"
#include "sRender.h"
#include "sResource.h"
#include "sShader2.h"
#include "sUnit.h"
#include "uFilter.h"
#include "uFog.h"
#include "uGrassEffect.h"
#include "uGrassWind.h"
#include "uLight.h"
#include "uShadow.h"
#include "uShadowRegion.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern const MT_ENUM elf_type_24f5590[9] __asm__("_ZZN6sScene16getWindGroupTypeEvE4type") __attribute__((visibility("hidden")));
extern const MT_ENUM elf_type_24f5380[33] __asm__("_ZZN6sScene17getLightGroupTypeEvE4type") __attribute__((visibility("hidden")));

uFog::FOG_PARAM* sScene_mFogZeroParam;

const MtDTI& sScene::getDTI() const {
    return sScene::DTI;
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

void sScene::resetEnvelopeFlag() {
    memset(mEnvelopeFlag, 0, 256ul);
}

void sScene::begin() {
    if (mpEnvelopeBase == nullptr) {
        if (::sMain::getInstance()->isPause() || ::sCamera::getInstance()->isPause()) {
            for (s32 i = 0; i < static_cast<s32>(ENVELOPE_TEX_NUM / 2); i++) {
                s32 i2 = ENVELOPE_TEX_NUM - 1 - i;
                nDraw::Texture* ptmp = mpEnvelopeTex[i];
                mpEnvelopeTex[i] = mpEnvelopeTex[i2];
                mpEnvelopeTex[i2] = ptmp;
            }
        } else {
            for (s32 i = ENVELOPE_TEX_NUM - 2; i >= 0; i--) {
                nDraw::Texture* ptmp = mpEnvelopeTex[i];
                mpEnvelopeTex[i] = mpEnvelopeTex[i + 1];
                mpEnvelopeTex[i + 1] = ptmp;
            }
        }
        nDraw::Texture* pet = mpEnvelopeTex[0];
        MtRect rt(0, 0, ENVELOPE_W, 0);
        for (u32 i = 0; i < ENVELOPE_H; i++) {
            if (mEnvelope[i] != 0) {
                rt.b = i + 5;
            }
        }
        s32 eh = ENVELOPE_H;
        rt.b = (rt.b <= eh) ? rt.b : eh;
        if (rt.b != 0) {
            nDraw::MAPPED_TEXTURE ldesc = pet->map(0, nDraw::MAP_WRITE_DISCARD, &rt);
            mpEnvelopeBase = static_cast<u8*>(ldesc.pdata);
            mEnvelopePitch = ldesc.pitch;
        } else {
            mpEnvelopeBase = mpEnvelopeBasePrev = nullptr;
            mEnvelopePitch = 0;
        }
        memset(mEnvelopeFlag, 0, sizeof(mEnvelopeFlag));
    }
}

void sScene::end() {
    if (mpEnvelopeBase == nullptr) {
        return;
    }
    const f32 t = sCamera::getInstance()->getWorldSubFrame();
    if (t > 0.0f) {
        const nDraw::MAPPED_TEXTURE ldesc = mpEnvelopeTex[1]->map(0, nDraw::MAP_WRITE_DISCARD, nullptr);
        for (u32 y = 0; y < 64; y++) {
            if (mEnvelope[y] == 0) {
                continue;
            }
            const f32* psrc = reinterpret_cast<const f32*>(static_cast<u8*>(ldesc.pdata) + mEnvelopePitch * y);
            f32* pdst = reinterpret_cast<f32*>(mpEnvelopeBase + mEnvelopePitch * y);
            for (u32 x = 0; x < 3072; x++) {
                pdst[x] = psrc[x] * t + pdst[x] * (1.0f - t);
            }
        }
        mpEnvelopeTex[1]->unmap(0);
    }
    if (mpEnvelopeBase != nullptr) {
        nDraw::Texture* pet = mpEnvelopeTex[0];
        pet->unmap(0);
    }
    mpEnvelopeBasePrev = mpEnvelopeBase;
    mpEnvelopeBase = nullptr;
    mEnvelopePitch = 0;
}

void sScene::setup(cDraw* pdraw) {
    nDraw::ConstantTable* pct;
    pct = pdraw->beginConstantBuffer(0x174u, true);
    if (pct != nullptr) {
        pct->setVectorF(0xC00u, &mTestParam.x);
        pct->setVectorF(0x4800u, &mTestDirection.x);
        pct->setVectorF(0x8C00u, &mTestColor.x);
        pct->setVectorF(0xCC00u, &mDummyColor.x);
        pct->setScalarF(0x7000u, mTestType);
    }
    pdraw->endConstantBuffer(0x174u);
    if (mpTestTexture != nullptr) {
        pdraw->setTexture(0xA742C33Cu, mpTestTexture->mpTexture);
    } else {
        pdraw->setTexture(0xA742C33Cu, nullptr);
    }
    pct = pdraw->beginConstantBuffer(0x250u, true);
    if (pct != nullptr) {
        pct->setScalarI(0u, -1);
    }
    pdraw->endConstantBuffer(0x250u);
    pdraw->setTexture(0xF1D7E37Fu, mpSysTexture[5]);
    if (sRender::getInstance()->mSRGBEnable) {
        pdraw->setFunction(0x400u, 0x45EF7401u);
    } else {
        pdraw->setFunction(0x400u, 0x400u);
    }
}

__attribute__((weak)) void sScene::setLightState(cDraw* pdraw, u32 light_group, u32 max_dynamic_light, const MtSphere& boundary) {
    DDON_STUB("sScene::setLightState")
    /* stub */
}

__attribute__((weak)) void sScene::setAmbientState(cDraw* pdraw, u32 light_group, u32 ambient_type, const MtSphere& boundary) {
    DDON_STUB("sScene::setAmbientState")
    /* stub */
}

void sScene::setFogState(cDraw* pdraw, u32 group) {
    u32 view = 1 << pdraw->mContext.view;
    const sScene::UNIT_MAP* psmap = &mUnitMap[5];
    uFog* pfog = nullptr;
    for (u32 i = 0; i < psmap->count; i++) {
        uFog* punit = static_cast<uFog*>(mpUnitPool[psmap->offset + i]);
        if (!sUnit::getInstance()->isDrawUnit(punit)) {
            continue;
        }
        if ((punit->mDrawMode & pdraw->mContext.drawmode) == 0) {
            continue;
        }
        if ((punit->mDrawView & view) == 0) {
            continue;
        }
        if (punit->mGroup & group) {
            pfog = punit;
        }
    }
    if (mIsUberFog) {
        if (pfog != nullptr && pfog->isValidDrawBySystem()) {
            pfog->setState(pdraw);
        }
        if (group == 0) {
            pdraw->setConstantBuffer(0x213u, reinterpret_cast<const nDraw::ConstantTable*>(sScene_mFogZeroParam), 0);
        }
        pdraw->setFunction(0x4F1u, 0x587A24EFu);
        pdraw->setFunction(0x4DBu, 0xAEFC84F0u);
    } else if (pfog != nullptr && pfog->isValidDrawBySystem()) {
        pfog->setState(pdraw);
    } else {
        pdraw->setFunction(0x4F1u, 0x4F1u);
        pdraw->setFunction(0x4F9u, 0x4F9u);
        pdraw->setFunction(0x4DBu, 0x4DBu);
    }
}

bool sScene::setShadowState(cDraw* pdraw, u32 shadow_group) {
    u32 view = 1 << pdraw->getDrawView();
    const UNIT_MAP* psmap = &mUnitMap[4];
    for (u32 i = 0; i < psmap->count; i++) {
        uShadow* pshadow = static_cast<uShadow*>(mpUnitPool[psmap->offset + i]);
        if (!::sUnit::getInstance()->isDrawUnit(pshadow)) {
            continue;
        }
        if (!(pshadow->getDrawView() & view)) {
            continue;
        }
        if (pshadow->isMappedToLight()) {
            continue;
        }
        if (pshadow->getShadowGroup() == shadow_group) {
            pshadow->setupReceiver(pdraw, true, true);
            return true;
        }
    }
    return false;
}

__attribute__((weak)) void sScene::setWindState(cDraw* pdraw, u32 max_wind, const MtAABB& boundary, const u32 wind_type_mask, const u32 wind_group_mask, const f32 freq_factor, const f32 dir_power_scale, const f32 point_power_scale) {
    DDON_STUB("sScene::setWindState")
    /* stub */
}

__attribute__((weak)) u32 sScene::getWind(u32 max_wind, const MtAABB& boundary, cUnit* * ppwinds, const u32 wind_type_mask, const u32 wind_group_mask) {
    DDON_STUB("sScene::getWind")
    return {};
}

void sScene::setToneMapState(cDraw* pdraw) {
    u32 view = 1u << pdraw->getDrawView();
    const UNIT_MAP* psmap = &mUnitMap[6];
    uToneMapControl* ptm = nullptr;
    for (u32 i = 0; i < psmap->count; i++) {
        uToneMapControl* punit = static_cast<uToneMapControl*>(mpUnitPool[psmap->offset + i]);
        if (!sUnit::getInstance()->isDrawUnit(punit)) {
            continue;
        }
        if ((punit->getDrawMode() & pdraw->getDrawMode()) == 0) {
            continue;
        }
        if ((punit->getDrawView() & view) != 0) {
            ptm = punit;
        }
    }
    if (ptm != nullptr) {
        ptm->setState(pdraw);
        return;
    }
    const f32 cr = 2.0f;
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x177u, true);
    if (pct != nullptr) {
        pct->setScalarF(0x0u, 0.5f);
        pct->setScalarF(0x1000u, cr);
        pct->setScalarF(0x2000u, 1.0f);
        pct->setScalarF(0x3000u, 1.0f);
    }
    pdraw->endConstantBuffer(0x177u);
    pdraw->setFunction(0x40bu, 0x40bu);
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

const MT_ENUM* sScene::getLightGroupType() {
    return elf_type_24f5380;
}

const MT_CTSTR* sScene::getLightGroupTips() {
    return nullptr;
}

const MT_ENUM* sScene::getWindGroupType() {
    return elf_type_24f5590;
}

const MT_CTSTR* sScene::getWindGroupTips() {
    return nullptr;
}

void sScene::setMultiShadowState(cDraw* pdraw, u32 shadowGroupMask, u32 maxNumGroup0, u32 maxNumGroup1, const MtSphere& boundary) const {
    const u32 view = pdraw->mContext.view;
    const u32 NUM_SHADOW_GROUP = 2;
    const u32 MAX_SHADOW_PER_GROUP = 2;
    uShadow* shadows[NUM_SHADOW_GROUP][MAX_SHADOW_PER_GROUP];
    u32 shadowNum[NUM_SHADOW_GROUP] = {0, 0};
    const u32 maxNum[NUM_SHADOW_GROUP] = {
        maxNumGroup0 > MAX_SHADOW_PER_GROUP ? MAX_SHADOW_PER_GROUP : maxNumGroup0,
        maxNumGroup1 > MAX_SHADOW_PER_GROUP ? MAX_SHADOW_PER_GROUP : maxNumGroup1,
    };
    
    const UNIT_MAP* psmap = &mUnitMap[4];
    for (u32 i = 0; i < psmap->count; i++) {
        uShadow* pshadow = static_cast<uShadow*>(mpUnitPool[psmap->offset + i]);
        const u32 group = pshadow->getShadowGroup();
        const u32 mask = 1 << group;
        if ((shadowGroupMask & mask) == 0) {
            continue;
        }
        if (!sUnit::getInstance()->isDrawUnit(pshadow)) {
            continue;
        }
        if ((pshadow->getDrawView() & (1 << view)) == 0) {
            continue;
        }
        if (pshadow->isMappedToLight()) {
            continue;
        }
        if (!pshadow->isShadowed(boundary)) {
            continue;
        }
        const u32 type = pshadow->getShadowType();
        bool exist = false;
        const u32 num = shadowNum[group];
        for (u32 k = 0; k < num; k++) {
            const u32 t = shadows[group][k]->getShadowType();
            if (t > type) {
                for (u32 m = num; m > k; m--) {
                    shadows[group][m] = shadows[group][m - 1];
                }
                shadows[group][k] = pshadow;
                if (num < maxNum[group]) {
                    shadowNum[group]++;
                }
                exist = true;
                break;
            }
        }
        if (!exist && num < maxNum[group]) {
            shadows[group][num] = pshadow;
            shadowNum[group]++;
        }
    }
    
    for (u32 g = 0; g < NUM_SHADOW_GROUP; g++) {
        const u32 num = shadowNum[g];
        for (u32 k = 0; k < MAX_SHADOW_PER_GROUP; k++) {
            if (k < num) {
                uShadow* s = shadows[g][k];
                if (s != nullptr) {
                    s->setShadowReceiveState(pdraw, g * MAX_SHADOW_PER_GROUP + k);
                }
            } else {
                uShadow::setNullShadowReceiveState(pdraw, g * MAX_SHADOW_PER_GROUP + k);
            }
        }
    }
}

void sScene::resetMultiShadowState(cDraw* pdraw) const {
    uShadow::setNullShadowReceiveState(pdraw, 0u);
    uShadow::setNullShadowReceiveState(pdraw, 1u);
    uShadow::setNullShadowReceiveState(pdraw, 2u);
    uShadow::setNullShadowReceiveState(pdraw, 3u);
}

u32 sScene::createEnvelope(u32 num) {
    s32 block = (num + ENVELOPE_BLOCK - 1) / ENVELOPE_BLOCK;
    lock();
    for (s32 i = 0; i < ENVELOPE_H; i++) {
        u32 e = mEnvelope[i];
        const u32 bmax = ENVELOPE_W / (ENVELOPE_BLOCK * 3);
        u32 bmask = 0xffffffff;
        if (e == bmask) {
            continue;
        }
        u32 mask = (1 << block) - 1;
        for (u32 j = 0; j + block <= bmax; j++) {
            if (!(e & (mask << j))) {
                mEnvelope[i] |= mask << j;
                ENVELOPE_HANDLE h;
                h.line = i;
                h.ofs = j;
                h.block = block;
                unlock();
                return h.handle;
            }
        }
    }
    unlock();
    return 0xffffffff;
}

void sScene::releaseEnvelope(u32 handle) {
    if (handle == 0xFFFFFFFF) {
        return;
    }
    ENVELOPE_HANDLE h;
    h.handle = handle;
    lock();
    mEnvelope[h.line] &= ~(((1u << h.block) - 1) << h.ofs);
    unlock();
}

void* sScene::lockEnvelope(u32 handle) {
    if (handle == 0xffffffff) {
        return nullptr;
    }
    if (mpEnvelopeBase == nullptr) {
        return nullptr;
    }
    ENVELOPE_HANDLE h;
    h.handle = handle;
    u32 mask = 1 << h.ofs;
    if (mEnvelopeFlag[h.line] & mask) {
        return nullptr;
    }
    {
        cAutoCriticalSection cs(this);
        u32 flag = mEnvelopeFlag[h.line];
        if (flag & mask) {
            return nullptr;
        }
        mEnvelopeFlag[h.line] = flag | mask;
    }
    return mpEnvelopeBase + h.line * mEnvelopePitch + h.ofs * ENVELOPE_BLOCK * 3 * sizeof(MtVector4);
}

void sScene::unlockEnvelope(u32 handle) {
}

void sScene::setEnvelope(cDraw* pdraw, u32 handle) {
    sScene::ENVELOPE_HANDLE h;
    h.handle = handle;
    pdraw->setTexture(0xE06EA356u, mpEnvelopeTex[0]);
    pdraw->setTexture(0x7C770357u, mpEnvelopeTex[1]);
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x216u, false);
    if (pct != nullptr) {
        pct->setVectorF(0x1400u, MtFloat2(h.ofs * 8 * 0.00390625f, h.line * 0.015625f));
        pct->setScalarF(0u, 0.00390625f);
    }
    pdraw->endConstantBuffer(0x216u);
    u32 block_num = (h.block * 24 + 15) / 16;
    if (block_num > 15) {
        return;
    }
    if (mpEnvelopeBase != nullptr) {
        void* pdst = mpEnvelopeBase + h.line * mEnvelopePitch + h.ofs * 8 * 48;
        pdraw->setConstantBuffer(0x217u, static_cast<const nDraw::ConstantTable*>(pdst), block_num);
        pdraw->setConstantBuffer(0x219u, static_cast<const nDraw::ConstantTable*>(pdst), block_num);
    }
    if (mpEnvelopeBasePrev != nullptr) {
        void* pdst_prev = mpEnvelopeBasePrev + h.line * mEnvelopePitch + h.ofs * 8 * 48;
        pdraw->setConstantBuffer(0x218u, static_cast<const nDraw::ConstantTable*>(pdst_prev), block_num);
    }
}

u32 sScene::getTextureDetail(MT_CTSTR path) {
    return mTextureDetail;
}

u32 sScene::getTextureMipLimite(MT_CTSTR path) {
    return mTextureMipLimite;
}

void sScene::setupLightGroup(cDraw* pdraw, u32 light_group) {
    u32 lightGroupCurrent = 0;
    const nDraw::ConstantTable* pct = pdraw->getConstantBuffer(0x21bu);
    if (pct != nullptr) {
        lightGroupCurrent = static_cast<u32>(pct->getScalarF(0u) * 255.0f);
    }
    u32 lg = light_group & 0xff;
    if (lightGroupCurrent != lg) {
        nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x21bu, false);
        if (pct != nullptr) {
            pct->setScalarF(0u, lg / 255.0f);
        }
        pdraw->endConstantBuffer(0x21bu);
    }
}

void sScene::detachNode(sScene::Node& node) {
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

s32 sScene::compare(const void* p1, const void* p2) {
    uintptr id1 = getUnitID(*static_cast<cUnit* const*>(p1));
    uintptr id2 = getUnitID(*static_cast<cUnit* const*>(p2));
    if (id1 == id2) {
        return 0;
    }
    return (id1 < id2) ? -1 : 1;
}

void sScene::initSysGeom() {
    sScene* pscene;
    mpSysGeometry[GEOM_SPHERE] = createSphere(3, sShader2::getInstance()->getInputLayout(42));
    mpSysGeometry[GEOM_CUBE] = pscene->createCube(4, sShader2::getInstance()->getInputLayout(42));
    mpSysGeometry[GEOM_2DPLANE] = create2DPlane();
    mpSysGeometry[GEOM_I2GLINE] = createI2GLine();
    mpSysGeometry[GEOM_SPHERE_D2] = pscene->createSphere(2, sShader2::getInstance()->getInputLayout(42));
    mpSysGeometry[GEOM_CONE_D2] = pscene->createCone(2, sShader2::getInstance()->getInputLayout(42));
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

nDraw::VertexBuffer* sScene::createCone(u32 div, nDraw::InputLayout* pvdecl) {
    u32 dnum = 24;
    MtFloat3* pdst = static_cast<MtFloat3*>(MtMemory::getAllocator(7)->memAlloc(sizeof(MtFloat3) * dnum, 16));
    pdst[0] = MtFloat3(-1.0f, -1.0f, 0.0f);
    pdst[1] = MtFloat3(1.0f, -1.0f, 0.0f);
    pdst[2] = MtFloat3(0.0f, 0.0f, 1.0f);
    pdst[3] = MtFloat3(1.0f, -1.0f, 0.0f);
    pdst[4] = MtFloat3(1.0f, 1.0f, 0.0f);
    pdst[5] = MtFloat3(0.0f, 0.0f, 1.0f);
    pdst[6] = MtFloat3(1.0f, 1.0f, 0.0f);
    pdst[7] = MtFloat3(-1.0f, 1.0f, 0.0f);
    pdst[8] = MtFloat3(0.0f, 0.0f, 1.0f);
    pdst[9] = MtFloat3(-1.0f, 1.0f, 0.0f);
    pdst[10] = MtFloat3(-1.0f, -1.0f, 0.0f);
    pdst[11] = MtFloat3(0.0f, 0.0f, 1.0f);
    pdst[13] = MtFloat3(-1.0f, -1.0f, 0.0f);
    pdst[12] = MtFloat3(1.0f, -1.0f, 0.0f);
    pdst[14] = MtFloat3(0.0f, 0.0f, 0.0f);
    pdst[16] = MtFloat3(1.0f, -1.0f, 0.0f);
    pdst[15] = MtFloat3(1.0f, 1.0f, 0.0f);
    pdst[17] = MtFloat3(0.0f, 0.0f, 0.0f);
    pdst[19] = MtFloat3(1.0f, 1.0f, 0.0f);
    pdst[18] = MtFloat3(-1.0f, 1.0f, 0.0f);
    pdst[20] = MtFloat3(0.0f, 0.0f, 0.0f);
    pdst[22] = MtFloat3(-1.0f, 1.0f, 0.0f);
    pdst[21] = MtFloat3(-1.0f, -1.0f, 0.0f);
    pdst[23] = MtFloat3(0.0f, 0.0f, 0.0f);
    for (u32 i = 0; i < dnum; i++) {
        pdst[i] = MtVector3(pdst[i]).normalize();
    }
    for (u32 i = 0; i < div; i++) {
        MtFloat3* psrc = pdst;
        u32 snum = dnum;
        dnum = 0;
        pdst = static_cast<MtFloat3*>(MtMemory::getAllocator(7)->memAlloc(sizeof(MtFloat3) * snum * 2, 16));
        for (u32 j = 0; j < snum;) {
            MtVector3 p0 = psrc[j++];
            MtVector3 p1 = psrc[j++];
            MtVector3 p2 = psrc[j++];
            MtVector3 c0 = ((p0 + p1) * 0.5f).normalize();
            pdst[dnum++] = p0;
            pdst[dnum++] = c0;
            pdst[dnum++] = p2;
            pdst[dnum++] = c0;
            pdst[dnum++] = p1;
            pdst[dnum++] = p2;
        }
        MtMemory::getAllocator(7)->memFree(psrc);
    }
    nDraw::VertexBuffer* pbuf = new (16u) nDraw::VertexBuffer(dnum * pvdecl->getStride(), nDraw::USAGE_DEFAULT, nullptr);
    void* pdbuf = pbuf->map(nDraw::MAP_WRITE_DISCARD);
    for (u32 i = 0; i < dnum; i++) {
        u32 n = pvdecl->getElementNum();
        u32 stride = pvdecl->getStride();
        const nDraw::INPUT_ELEMENT* elements = pvdecl->getElements();
        for (u32 j = 0; j < n; j++) {
            const nDraw::INPUT_ELEMENT& e = elements[j];
            MtVector4 s;
            if (strcasecmp(e.sname, "Position") == 0) {
                s = MtVector4(pdst[i], 0.0f);
            } else {
                s = MtVector4::Zero;
            }
            nDraw::InputLayout::write(static_cast<u8*>(pdbuf) + stride * i, e, &s.x);
        }
    }
    pbuf->unmap();
    MtMemory::getAllocator(7)->memFree(pdst);
    return pbuf;
}

bool sScene::isMultiShadowUnit() {
    const UNIT_MAP* psmap = &mUnitMap[4];
    u32 count[2] = {0, 0};
    for (u32 i = 0; i < psmap->count; i++) {
        const uShadow* pshadow = static_cast<uShadow*>(mpUnitPool[psmap->offset + i]);
        if (sUnit::getInstance()->isDrawUnit(pshadow) && !pshadow->isMappedToLight()) {
            count[pshadow->getShadowGroup()]++;
        }
    }
    const bool ret = (count[0] < count[1] ? count[1] : count[0]) > 1;
    return ret;
}

uShadow* sScene::getShadowUnit(uLight* light) {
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

bool sScene::attachNode(uGrassWind* wind, sScene::Node& node) {
    if (wind == nullptr || mpTree[1] == nullptr) {
        return false;
    }
    if (!wind->isKindOf(uGrassWindPoint::DTI) && !wind->isKindOf(uGrassWindLine::DTI)) {
        return false;
    }
    MtAABB bound;
    wind->getAABB(bound);
    lock();
    cDynamicBVHCollision::Node* n = mpTree[1]->insertLeaf(bound, wind);
    unlock();
    node.attr = 1;
    node.handle = n;
    return true;
}

void sScene::updateNode(const MtAABB& bound, const sScene::Node& node) {
    cDynamicBVHCollision::Node* n = static_cast<cDynamicBVHCollision::Node*>(node.handle);
    if (n == nullptr) {
        return;
    }
    u32 type = node.attr & 15u;
    if (type >= 2) {
        return;
    }
    if (mpTree[type] != nullptr && (n->mAABB.minpos.x != bound.minpos.x || n->mAABB.minpos.y != bound.minpos.y || n->mAABB.minpos.z != bound.minpos.z || n->mAABB.maxpos.x != bound.maxpos.x || n->mAABB.maxpos.y != bound.maxpos.y || n->mAABB.maxpos.z != bound.maxpos.z)) {
        if (cSystem::mJobSafe | mThreadSafe) {
            mCS.lock();
        }
        mpTree[type]->updateLeaf(bound, n, cDynamicBVHCollision::UPDATE_LV2);
        if (cSystem::mJobSafe | mThreadSafe) {
            mCS.unlock();
        }
    }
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

sScene* sScene::mpInstance;

MtObject* sScene::MyDTI::newInstance() const {
    return new (16u) sScene(2048u);
}

const MtDTI& sScene::TextureInfo::getDTI() const {
    return sScene::TextureInfo::DTI;
}

void sScene::TextureInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mEnable", &mEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mName", &mName, 3u, 0u);
}

MtObject* sScene::TextureInfo::MyDTI::newInstance() const {
    return new (16u) sScene::TextureInfo;
}

inline sScene::TextureInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sScene::TextureInfo::MyDTI sScene::TextureInfo::DTI("sScene::TextureInfo", &::MtObject::DTI, 32ul, 0u, 0u);

inline sScene::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sScene::MyDTI sScene::DTI("sScene", &::cSystem::DTI, 5168ul, 0u, 0u);

inline nDraw::VertexBuffer* sScene::create2DPlane() {
    struct VERTEX {
        f32 x;
        f32 y;
        f32 z;
        u32 color;
        f32 u;
        f32 v;
    };
    nDraw::VertexBuffer* pvb = new (16) nDraw::VertexBuffer(sizeof(VERTEX) * 4, nDraw::USAGE_DEFAULT, nullptr);
    // workaround
    volatile VERTEX* pvertex = static_cast<volatile VERTEX*>(pvb->map(nDraw::MAP_WRITE_DISCARD));
    pvertex[0].x = -1.0f;
    pvertex[0].y = 1.0f;
    pvertex[0].z = 0.0f;
    pvertex[0].color = 0xffffffff;
    pvertex[0].u = 0.0f;
    pvertex[0].v = 0.0f;
    pvertex[1].x = -1.0f;
    pvertex[1].y = -1.0f;
    pvertex[1].z = 0.0f;
    pvertex[1].color = 0xffffffff;
    pvertex[1].u = 0.0f;
    pvertex[1].v = 1.0f;
    pvertex[2].x = 1.0f;
    pvertex[2].y = 1.0f;
    pvertex[2].z = 0.0f;
    pvertex[2].color = 0xffffffff;
    pvertex[2].u = 1.0f;
    pvertex[2].v = 0.0f;
    pvertex[3].x = 1.0f;
    pvertex[3].y = -1.0f;
    pvertex[3].z = 0.0f;
    pvertex[3].color = 0xffffffff;
    pvertex[3].u = 1.0f;
    pvertex[3].v = 1.0f;
    pvb->unmap();
    return pvb;
}

inline nDraw::VertexBuffer* sScene::createI2GLine() {
    const u32 num = 4096;
    nDraw::VertexBuffer* pvb = new (16) nDraw::VertexBuffer(sizeof(f32) * num, nDraw::USAGE_DEFAULT, nullptr);
    f32* pvertex = static_cast<f32*>(MtMemory::mpAllocatorType[7]->memAlloc(sizeof(f32) * num, 16));
    for (u32 i = 0; i < num; i++) {
        pvertex[i] = static_cast<f32>(i);
    }
    memcpy(pvb->map(nDraw::MAP_WRITE_DISCARD), pvertex, sizeof(f32) * num);
    pvb->unmap();
    MtMemory::mpAllocatorType[7]->memFree(pvertex);
    return pvb;
}

inline uintptr sScene::getUnitID(const cUnit* punit) {
    u32 type = 9;
    u32 priority = 0;
    if (punit->isEnable()) {
        punit->getDrawUnitState(type, priority);
    }
    return (static_cast<uintptr>(type) << UNIT_TYPE_POS) | (static_cast<uintptr>(priority) << UNIT_PRI_POS) | ((reinterpret_cast<uintptr>(punit) >> 4) & UNIT_ADDR);
}

