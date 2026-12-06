// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cParticleManager.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "cDraw.h"
#include "cParticle.h"
#include "cPrim.h"
#include "nDraw.h"
#include "nEffect.h"
#include "nPrim.h"
#include "rEffectList.h"
#include "rSoundRequest.h"
#include "sCamera.h"
#include "sEffect.h"
#include "sGpuParticle.h"
#include "sVibration.h"
#include "uCamera.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void cEffectCulling::init(rEffectList::EFL_PARAM_CULLING* pCullingParam, const MtMatrix& Wmat) {
    // Approximate from the ELF
    f32 t0 = pCullingParam->CullingRot.x;
    f32 t1 = pCullingParam->CullingRot.y;
    f32 t2 = pCullingParam->CullingRot.z;
    unsigned int t3 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pCullingParam) + 0);
    MtVector3 frame72;
    frame72.x = t0;
    frame72.y = t1;
    frame72.z = t2;
    frame72.pad_ = 0.0f;
    MtVector3 frame56(uEffect::calcDir(frame72, pCullingParam->CullingRotOrder, pCullingParam->CullingRotAxisType));
    f32 t4 = frame56.x;
    mLocalDir.x = t4;
    f32 t5 = frame56.y;
    mLocalDir.y = t5;
    f32 t6 = frame56.z;
    mLocalDir.z = t6;
    mLocalDir.pad_ = 0.0f;
    const f32 t7 = Wmat.m[0].x;
    const f32 t8 = Wmat.m[1].x;
    const f32 t9 = Wmat.m[2].x;
    const f32 t10 = Wmat.m[0].y;
    const f32 t11 = Wmat.m[1].y;
    const f32 t12 = Wmat.m[2].y;
    const f32 t13 = Wmat.m[0].z;
    const f32 t14 = Wmat.m[1].z;
    const f32 t15 = Wmat.m[2].z;
    mCullingDir[1].x = ((t4 * t7) + (t5 * t8)) + (t6 * t9);
    mCullingDir[1].y = ((t4 * t10) + (t5 * t11)) + (t6 * t12);
    mCullingDir[1].z = ((t4 * t13) + (t5 * t14)) + (t6 * t15);
    mCullingDir[1].pad_ = 0.0f;
    mCullingDir[0].x = mCullingDir[1].x;
    mCullingDir[0].y = mCullingDir[1].y;
    mCullingDir[0].z = mCullingDir[1].z;
    mCullingDir[0].pad_ = 0.0f;
}

void cEffectJoint::constructParam(uEffect* pOwner) {
    // Approximate from the ELF
    mpOwner = pOwner;
    if (pOwner->mpEffectList->mUnitJointParamOffset != 0) {
        mpJointParam = reinterpret_cast<rEffectList::EFL_JOINT*>(&pOwner->mpEffectList->mpParamBuff[pOwner->mpEffectList->mUnitJointParamOffset]);
    } else {
        mpJointParam = nullptr;
    }
    mAllocBuffSize = 0;
    mpAngle = nullptr;
    mpKeyframe = nullptr;
    mpExtendedBuff = nullptr;
    mRno = 0;
    mJointIndex = 0;
    mJointNo = 0;
    mStatus = 1;
}

__attribute__((weak)) void cEffectJoint::constructParam(uEffect* pOwner, u32 JointIndex, u32 JointNo) {
    DDON_STUB("cEffectJoint::constructParam")
    /* stub */
}

__attribute__((weak)) bool cEffectJoint::allocMemory() {
    DDON_STUB("cEffectJoint::allocMemory")
    return {};
}

void cEffectJoint::freeMemory() {
    if (mpExtendedBuff == nullptr) {
        return;
    }
    MtMemoryAllocator::getAllocator(uEffect::DTI)->memFree(static_cast<void*>(mpExtendedBuff));
    mpAngle = nullptr;
    mpKeyframe = nullptr;
    mpExtendedBuff = nullptr;
}

__attribute__((weak)) void cEffectJoint::initParam() {
    DDON_STUB("cEffectJoint::initParam")
    /* stub */
}

__attribute__((weak)) void cEffectJoint::move() {
    DDON_STUB("cEffectJoint::move")
    /* stub */
}

__attribute__((weak)) void cEffectJoint::updateLocalMatrix(MtMatrix& Lmat, MtVector3& Ofs) {
    DDON_STUB("cEffectJoint::updateLocalMatrix")
    /* stub */
}

__attribute__((weak)) void cEffectJoint::updateLocalMatrixExtended(MtMatrix& Lmat, MtVector3& Ofs, f32 InpRate) {
    DDON_STUB("cEffectJoint::updateLocalMatrixExtended")
    /* stub */
}

__attribute__((weak)) void cEffectJoint::updateLocalSubMatrix(MtMatrix& Lmat, MtVector3& Ofs) {
    DDON_STUB("cEffectJoint::updateLocalSubMatrix")
    /* stub */
}

__attribute__((weak)) void cEffectJoint::updateTimer() {
    DDON_STUB("cEffectJoint::updateTimer")
    /* stub */
}

__attribute__((weak)) void cEffectJoint::initRandCtr() {
    DDON_STUB("cEffectJoint::initRandCtr")
    /* stub */
}

__attribute__((weak)) MtVector3 cEffectJoint::calcJointKeyframeVector(nEffect::KEYFRAME_INDEX* pIndex, const MtFloat3& Rate) {
    DDON_STUB("cEffectJoint::calcJointKeyframeVector")
    __builtin_unreachable();
}

const MtDTI& cParticleManager::getDTI() const {
    return cParticleManager::DTI;
}

cParticleManager::cParticleManager() {
    DDON_STUB("cParticleManager::cParticleManager")
    /* stub */
}

cParticleManager::~cParticleManager() {
    // Approximate from the ELF
    if ((sEffect::mpInstance)->mVibrationEnable) {
        if ((mStatus & 32u) != 0) {
            (sVibration::mpInstance)->sVibration::stopVib(mVibrationId);
            mVibrationId = -1;
            u32 t0 = mStatus;
            mStatus = t0 & 0xFFFFFFCFu;
            if ((mStatus & 64u) != 0) {
                mpOwner->stopSoundSe(this);
                mStatus = mStatus & 0xFFFFFFBFu;
            }
            if (mpContext != nullptr) {
                (sGpuParticle::mpInstance)->sGpuParticle::destroyContext(mpContext);
                mpContext = nullptr;
            }
        } else {
            u32 t0 = mStatus;
            mStatus = t0 & 0xFFFFFFCFu;
            if ((mStatus & 64u) != 0) {
                mpOwner->stopSoundSe(this);
                mStatus = mStatus & 0xFFFFFFBFu;
            }
            if (mpContext != nullptr) {
                (sGpuParticle::mpInstance)->sGpuParticle::destroyContext(mpContext);
                mpContext = nullptr;
            }
        }
    } else {
        u32 t0 = mStatus;
        mStatus = t0 & 0xFFFFFFCFu;
        if ((mStatus & 64u) != 0) {
            mpOwner->stopSoundSe(this);
            mStatus = mStatus & 0xFFFFFFBFu;
        }
        if (mpContext != nullptr) {
            (sGpuParticle::mpInstance)->sGpuParticle::destroyContext(mpContext);
            mpContext = nullptr;
        }
    }
}

__attribute__((weak)) bool cParticleManager::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    DDON_STUB("cParticleManager::constructParam")
    return {};
}

bool cParticleManager::setParticleBuff(u8* pBuff) {
    mpParticleBuff = pBuff;
    return true;
}

__attribute__((weak)) void cParticleManager::initParam() {
    DDON_STUB("cParticleManager::initParam")
    /* stub */
}

void cParticleManager::resetParam() {
    mParticleRandCtr = mStartRandCtr;
    mRandCtr = mParticleRandCtr;
}

void cParticleManager::restart() {
    mStatus = (mStatus & 0x7FFFFFF8u) | 7u;
    mRno = 0;
    mParticleRandCtr = mStartRandCtr;
    mRandCtr = mParticleRandCtr;
}

void cParticleManager::finish(bool Mode) {
    if (!Mode) {
        return;
    }
    mKeepHoldFlag = 0;
}

void cParticleManager::setup() {
    mTimeInterpolationRate = mpOwner->mTimeInterpolationRate;
    mIntTimeInterpolationRate = mpOwner->mIntTimeInterpolationRate;
}

u32 cParticleManager::getParticleNum() const {
    return 0;
}

u32 cParticleManager::getParticleMoveNum() const {
    return 0;
}

bool cParticleManager::allocMemory() {
    return true;
}

__attribute__((weak)) bool cParticleManager::isDraw(cDraw* pDraw) const {
    DDON_STUB("cParticleManager::isDraw")
    return {};
}

rSoundRequest* cParticleManager::getSoundRequest() const {
    if (mpResourceInfo != nullptr) {
        return mpResourceInfo->mpSoundRequest;
    } else {
        return nullptr;
    }
}

__attribute__((weak)) void cParticleManager::initRandCtr() {
    DDON_STUB("cParticleManager::initRandCtr")
    /* stub */
}

__attribute__((weak)) void cParticleManager::setRequest() {
    DDON_STUB("cParticleManager::setRequest")
    /* stub */
}

void cParticleManager::stopRequest() {
    // Approximate from the ELF
    if ((sEffect::mpInstance)->mVibrationEnable) {
        if ((mStatus & 32u) != 0) {
            (sVibration::mpInstance)->sVibration::stopVib(mVibrationId);
            mVibrationId = -1;
            u32 t0 = mStatus;
            mStatus = t0 & 0xFFFFFFCFu;
            if ((mStatus & 64u) != 0) {
                mpOwner->stopSoundSe(this);
                mStatus = mStatus & 0xFFFFFFBFu;
            }
        } else {
            u32 t0 = mStatus;
            mStatus = t0 & 0xFFFFFFCFu;
            if ((mStatus & 64u) != 0) {
                mpOwner->stopSoundSe(this);
                mStatus = mStatus & 0xFFFFFFBFu;
            }
        }
    } else {
        u32 t0 = mStatus;
        mStatus = t0 & 0xFFFFFFCFu;
        if ((mStatus & 64u) != 0) {
            mpOwner->stopSoundSe(this);
            mStatus = mStatus & 0xFFFFFFBFu;
        }
    }
}

__attribute__((weak)) u32 cParticleManager::getParticleLifeSize() const {
    DDON_STUB("cParticleManager::getParticleLifeSize")
    return {};
}

__attribute__((weak)) void cParticleManager::initParticleLifeFrame(cParticle* pParticle, cParticleLifeFrame* pParticleLife) {
    DDON_STUB("cParticleManager::initParticleLifeFrame")
    /* stub */
}

__attribute__((weak)) void cParticleManager::initParticleLifeKeyframe(cParticle* pParticle, cParticleLifeKeyframe* pParticleLife) {
    DDON_STUB("cParticleManager::initParticleLifeKeyframe")
    /* stub */
}

__attribute__((weak)) void cParticleManager::initParticleLifeHideframe(cParticle* pParticle, cParticleLifeFrame* pParticleLife) {
    DDON_STUB("cParticleManager::initParticleLifeHideframe")
    /* stub */
}

__attribute__((weak)) void cParticleManager::initParticleLifeCurveframe(cParticle* pParticle, cParticleLifeCurveframe* pParticleLife) {
    DDON_STUB("cParticleManager::initParticleLifeCurveframe")
    /* stub */
}

__attribute__((weak)) bool cParticleManager::moveParticleLifeFrame(cParticle* pParticle, cParticleLifeFrame* pParticleLife) {
    DDON_STUB("cParticleManager::moveParticleLifeFrame")
    return {};
}

__attribute__((weak)) bool cParticleManager::moveParticleLifeKeyframe(cParticle* pParticle, cParticleLifeKeyframe* pParticleLife) {
    DDON_STUB("cParticleManager::moveParticleLifeKeyframe")
    return {};
}

__attribute__((weak)) bool cParticleManager::moveParticleLifeHideframe(cParticle* pParticle, cParticleLifeFrame* pParticleLife) {
    DDON_STUB("cParticleManager::moveParticleLifeHideframe")
    return {};
}

__attribute__((weak)) bool cParticleManager::moveParticleLifeCurveframe(cParticle* pParticle, cParticleLifeCurveframe* pParticleLife) {
    DDON_STUB("cParticleManager::moveParticleLifeCurveframe")
    return {};
}

__attribute__((weak)) u32 cParticleManager::getRemainderLifeFrame(cParticleLifeCommon* pParticleLifeCommon) const {
    DDON_STUB("cParticleManager::getRemainderLifeFrame")
    return {};
}

__attribute__((weak)) u32 cParticleManager::updateBoundaryControl() {
    DDON_STUB("cParticleManager::updateBoundaryControl")
    return {};
}

__attribute__((weak)) void cParticleManager::updateLevelCorrection() {
    DDON_STUB("cParticleManager::updateLevelCorrection")
    /* stub */
}

__attribute__((weak)) bool cParticleManager::isCulling(cDraw* pDraw) const {
    DDON_STUB("cParticleManager::isCulling")
    return {};
}

__attribute__((weak)) s32 cParticleManager::setPrimEnv(cDraw* pDraw, cPrim* pPrim) {
    DDON_STUB("cParticleManager::setPrimEnv")
    return {};
}

__attribute__((weak)) s32 cParticleManager::setPrimEnv(cDraw* pDraw) {
    DDON_STUB("cParticleManager::setPrimEnv")
    return {};
}

__attribute__((weak)) bool cParticleManager::setCullingParam(rEffectList::EFL_PARAM_CULLING* pDesParam, rEffectList::EFL_PARAM_CULLING* pOrgParam) {
    DDON_STUB("cParticleManager::setCullingParam")
    return {};
}

__attribute__((weak)) u32 cParticleManager::getKeyframeTimer(nEffect::KEYFRAME_INDEX* pIndex) const {
    DDON_STUB("cParticleManager::getKeyframeTimer")
    return {};
}

__attribute__((weak)) u32 cParticleManager::getKeyframeTimer(nEffect::KEYFRAME_INDEX* pIndex, cParticle* pParticle) const {
    DDON_STUB("cParticleManager::getKeyframeTimer")
    return {};
}

__attribute__((weak)) u32 cParticleManager::correctKeyframeTimer(nEffect::KEYFRAME_INDEX* pIndex, cParticle* pParticle) const {
    DDON_STUB("cParticleManager::correctKeyframeTimer")
    return {};
}

__attribute__((weak)) MtVector3 cParticleManager::calcGeneratorKeyframeVector(nEffect::KEYFRAME_INDEX* pIndex, const MtFloat3& Rate) {
    DDON_STUB("cParticleManager::calcGeneratorKeyframeVector")
    __builtin_unreachable();
}

__attribute__((weak)) MtColor cParticleManager::calcGeneratorKeyframeColor(nEffect::KEYFRAME_INDEX* pIndex, u32 Rate) {
    DDON_STUB("cParticleManager::calcGeneratorKeyframeColor")
    __builtin_unreachable();
}

__attribute__((weak)) f32 cParticleManager::calcGeneratorKeyframeF32(nEffect::KEYFRAME_INDEX* pIndex, f32 Rate) {
    DDON_STUB("cParticleManager::calcGeneratorKeyframeF32")
    return {};
}

__attribute__((weak)) bool cParticleManager::isBoundaryCulling(u32 ViewportNo) const {
    DDON_STUB("cParticleManager::isBoundaryCulling")
    return {};
}

inline cParticleManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleManager::MyDTI cParticleManager::DTI("cParticleManager", &::MtObject::DTI, 208ul, 0u, 1u);

MtObject* cParticleManager::MyDTI::newInstance() const {
    return nullptr;
}

