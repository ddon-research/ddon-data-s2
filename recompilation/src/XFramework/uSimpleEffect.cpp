// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uSimpleEffect.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cPrim.h"
#include "cPrimTexHandle.h"
#include "cResource.h"
#include "cUnit.h"
#include "nPrim.h"
#include "rEffectAnim.h"
#include "rEffectList.h"
#include "rVertices.h"
#include "sEffect.h"
#include "sPrimitive.h"
#include "uBaseEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
void setMatFromAngle(MtMatrix* pMat, const MtVector3& Angle, u32 Order);
using s32 = int;
namespace nPrim { extern const s32 DEPTH_AUTO_CALC; }
using u32 = unsigned int;
namespace nEffect { void calcFixViewInvMat(MtMatrix* pViewInvMat, u32 BillboardType); }
namespace nEffect { MtMatrix getViewInverseMat(cDraw* pDraw); }
namespace nEffect { MtVector4 getViewInversePos(cDraw* pDraw); }

inline uSimpleEffect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSimpleEffect::MyDTI uSimpleEffect::DTI("uSimpleEffect", &::uBaseEffect::DTI, 560ul, 0u, 0u);

MtObject* uSimpleEffect::MyDTI::newInstance() const {
    return new (16u) uSimpleEffect;
}

void* uSimpleEffect::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uSimpleEffect::DTI)->memAlloc(sz, align, uSimpleEffect::DTI.mID);
}

uSimpleEffect::uSimpleEffect() {
    mpVertices = nullptr;
    mParticleNum = 0;
    mParticleCreateNum = 0;
    mpParticle = nullptr;
    mParticleDeltaTime = 1.0f;
    mParticleBuffSize = 0;
    mCreateFlag = 0;
    mpParticleParam = nullptr;
    mpGeneratorParam = nullptr;
    mpResourceInfo = nullptr;
    mListNo = 0;
    mStartRandCtr = 0;
    mParticleType = 27;
    mDrawPass = 17;
    mInitFlag = 0;
    mOfsInvalidMode = 0;
}

uSimpleEffect::~uSimpleEffect() {
    releaseParticles();
    if (mpVertices != nullptr) {
        mpVertices->release();
        mpVertices = nullptr;
    }
}

void uSimpleEffect::move() {
    MtProfiler::Profile __profile("uSimpleEffect::move", 0, false);
    if (!mCreateFlag) {
        return;
    }
    if (mKillNo && sEffect::getInstance()->checkKillNo(mKillNo)) {
        finish();
        return;
    }
    if (mInitFlag) {
        mParticleNum = 0;
        Particle* pParticle = mpParticle;
        while (pParticle != nullptr) {
            initParticle(pParticle);
            pParticle = pParticle->mpNext;
            ++mParticleNum;
        }
        mInitFlag = 0;
        updateParticleBuffSize();
    }
    if (getSleepMode()) {
        return;
    }
    updateDeltaTimeRate();
    if (mStatus & STATUS_INIT) {
        mStatus &= ~STATUS_INIT;
        mLoopNum = static_cast<u32>(mTimeInterpolationRate) + mLoopFrame - 1;
    } else {
        mTimeInterpolationRate += mDeltaTimeRate;
        mLoopNum = static_cast<u32>(mTimeInterpolationRate);
    }
    mTimeInterpolationRate -= static_cast<s32>(mTimeInterpolationRate);
    mIntTimeInterpolationRate = static_cast<s32>(mTimeInterpolationRate * 256.0f);
    mParticleDeltaTime = mDeltaTimeCoef * getDeltaTime() * (mBaseFps / sEffect::getInstance()->getFps());
    for (Particle* pParticle = mpParticle; pParticle != nullptr; pParticle = pParticle->mpNext) {
        if (pParticle->isEnable()) {
            moveParticle(pParticle);
        }
    }
    if (!(mStatus & STATUS_TIMER_CONTROL)) {
        mTimer += mLoopNum;
    }
}

void uSimpleEffect::draw(cDraw* pDraw) {
    MtProfiler::Profile __profile(nullptr, 0, false);
    if (mpEffectList == nullptr) { return; }
    if (getSleepMode()) { return; }
    if (!mCreateFlag || mInitFlag) { return; }
    cPrim* pPrim = sPrimitive::getInstance()->getCPrim(pDraw, static_cast<nDraw::PASS_TYPE>(mDrawPass), this);
    if (mLightGroupFlag != 0) {
        pPrim->setLight(uCoord::mPos, mLightGroupFlag);
    }
    pPrim->setTexture(mpResourceInfo->getTexture(0), mpResourceInfo->getTexture(1), mpResourceInfo->getTexture(2), nullptr);
    if (mpResourceInfo->getTexture(2) != nullptr) {
        pPrim->setFresnel(mpResourceInfo->getFresnelFactor(), mpResourceInfo->getFresnelBias(), mpResourceInfo->getFresnelExponent());
    }
    switch (mDrawType) {
    case DRAW_TYPE_BILLBOARD: drawParticleBillboard(pDraw, pPrim); break;
    case DRAW_TYPE_BILLBOARD_CENTER: drawParticleBillboardCenter(pDraw, pPrim); break;
    case DRAW_TYPE_POLYGON: drawParticlePolygon(pDraw, pPrim); break;
    case DRAW_TYPE_POLYGON_FIX: drawParticlePolygonFix(pDraw, pPrim); break;
    case DRAW_TYPE_SIZE_BILLBOARD: drawParticleSizeBillboard(pDraw, pPrim); break;
    case DRAW_TYPE_SIZE_BILLBOARD_CENTER: drawParticleSizeBillboardCenter(pDraw, pPrim); break;
    case DRAW_TYPE_CULLING_BILLBOARD: drawParticleCullingBillboard(pDraw, pPrim); break;
    case DRAW_TYPE_CULLING_BILLBOARD_CENTER: drawParticleCullingBillboardCenter(pDraw, pPrim); break;
    case DRAW_TYPE_CULLING_POLYGON: drawParticleCullingPolygon(pDraw, pPrim); break;
    case DRAW_TYPE_CULLING_POLYGON_FIX: drawParticleCullingPolygonFix(pDraw, pPrim); break;
    case DRAW_TYPE_CULLING_SIZE_BILLBOARD: drawParticleCullingSizeBillboard(pDraw, pPrim); break;
    case DRAW_TYPE_CULLING_SIZE_BILLBOARD_CENTER: drawParticleCullingSizeBillboardCenter(pDraw, pPrim); break;
    }
}

void uSimpleEffect::drawParticleBillboard(cDraw* pDraw, cPrim* pPrim) {
    rEffectAnim* pAnim = mpResourceInfo->getAnim();
    s32 zOfs = mpParticleParam->Zofs;
    MtVector3 ofs = mOfsInvalidMode ? mPos : MtVector3(mpJointParam->Ofs.x, mpJointParam->Ofs.y, mpJointParam->Ofs.z) + mPos;
    MtVector3 pos;
    rEffectAnim::SEQ_PAT* pSeqPat;
    for (Particle* pParticle = mpParticle; pParticle != nullptr; pParticle = pParticle->mpNext) {
        pos = ofs + pParticle->mPos;
        if (isParticleDraw(pDraw, pParticle, pos)) {
            pSeqPat = pParticle->getSeqPat(pAnim);
            const u16 intensity = pParticle->mIntensity;
            pPrim->drawParticle(pos, pParticle->mVolumeBlendRate, pSeqPat->Rect, pParticle->mColor, intensity, pParticle->getWidth(), pParticle->getHeight(), pParticle->mMaterial, static_cast<s16>(pParticle->getAngle() * 651.898621f), zOfs, ::nPrim::DEPTH_AUTO_CALC);
        }
    }
}

void uSimpleEffect::drawParticleBillboardCenter(cDraw* pDraw, cPrim* pPrim) {
    rEffectAnim* pAnim = mpResourceInfo->getAnim();
    s32 zOfs = mpParticleParam->Zofs;
    MtVector3 ofs = mOfsInvalidMode ? mPos : MtVector3(mpJointParam->Ofs.x, mpJointParam->Ofs.y, mpJointParam->Ofs.z) + mPos;
    MtVector3 pos;
    MtPoint patCenter = mpParticleParam->PatCenter;
    rEffectAnim::SEQ_PAT* pSeqPat;
    for (Particle* pParticle = mpParticle; pParticle != nullptr; pParticle = pParticle->mpNext) {
        pos = ofs + pParticle->mPos;
        if (isParticleDraw(pDraw, pParticle, pos)) {
            pSeqPat = pParticle->getSeqPat(pAnim);
            const u16 intensity = pParticle->mIntensity;
            pPrim->drawParticleEx(pos, patCenter, pParticle->mVolumeBlendRate, pSeqPat->Rect, pParticle->mColor, intensity, pParticle->getWidth(), pParticle->getHeight(), pParticle->mMaterial, static_cast<s16>(pParticle->getAngle() * 651.898621f), zOfs, ::nPrim::DEPTH_AUTO_CALC);
        }
    }
}

void uSimpleEffect::drawParticlePolygon(cDraw* pDraw, cPrim* pPrim) {
    rEffectAnim* pAnim = mpResourceInfo->getAnim();
    s32 zOfs = mpParticleParam->Zofs;
    MtVector3 ofs = mOfsInvalidMode ? mPos : MtVector3(mpJointParam->Ofs) + mPos;
    MtVector3 pos;
    u32 rotOrder = static_cast<rEffectList::EFL_PARTICLE_POLYGON*>(mpParticleParam)->RotOrder;
    rEffectAnim::SEQ_PAT* pSeqPat;
    MtMatrix mat;
    nPrim::Vertex vertex[4];
    for (Particle* pParticle = mpParticle; pParticle != nullptr; pParticle = pParticle->mpNext) {
        pos = ofs + pParticle->mPos;
        if (isParticleDraw(pDraw, pParticle, pos)) {
            pSeqPat = pAnim != nullptr ? pParticle->getSeqPat(pAnim) : nullptr;
            ::setMatFromAngle(&mat, pParticle->getRot(), rotOrder);
            mat.m[3] = MtVector4(pos, 1.0f);
            calcPolygonVertex(vertex, pParticle, pSeqPat, mat);
            pPrim->drawPolyFT4(vertex[0], vertex[1], vertex[2], vertex[3], pParticle->mMaterial, zOfs, ::nPrim::DEPTH_AUTO_CALC, pParticle->mVolumeBlendRate, false);
        }
    }
}

__attribute__((weak)) void uSimpleEffect::drawParticlePolygonFix(cDraw* pDraw, cPrim* pPrim) {
    DDON_STUB("uSimpleEffect::drawParticlePolygonFix")
    /* stub */
}

void uSimpleEffect::drawParticleSizeBillboard(cDraw* pDraw, cPrim* pPrim) {
    rEffectAnim* pAnim = mpResourceInfo->getAnim();
    s32 zOfs = mpParticleParam->Zofs;
    MtVector3 ofs = mOfsInvalidMode ? mPos : MtVector3(mpJointParam->Ofs.x, mpJointParam->Ofs.y, mpJointParam->Ofs.z) + mPos;
    MtVector3 pos;
    rEffectAnim::SEQ_PAT* pSeqPat;
    for (Particle* pParticle = mpParticle; pParticle != nullptr; pParticle = pParticle->mpNext) {
        pos = ofs + pParticle->mPos;
        if (isParticleDraw(pDraw, pParticle, pos)) {
            pSeqPat = pParticle->getSeqPat(pAnim);
            const u16 intensity = pParticle->mIntensity;
            pPrim->drawParticleNT(pos, pParticle->mVolumeBlendRate, pSeqPat->Rect, pParticle->getSize(), pParticle->mColor, intensity, pParticle->mMaterial, static_cast<s16>(pParticle->getAngle() * 651.898621f), zOfs, ::nPrim::DEPTH_AUTO_CALC);
        }
    }
}

__attribute__((weak)) void uSimpleEffect::drawParticleSizeBillboardCenter(cDraw* pDraw, cPrim* pPrim) {
    DDON_STUB("uSimpleEffect::drawParticleSizeBillboardCenter")
    /* stub */
}

void uSimpleEffect::drawParticleCullingBillboard(cDraw* pDraw, cPrim* pPrim) {
    rEffectList::EFL_PARAM_CULLING* pCullingParam = mpParticleParam->getCullingParam();
    MtVector3 camPos(::nEffect::getViewInversePos(pDraw));
    MtColor color;
    rEffectAnim* pAnim = mpResourceInfo->getAnim();
    s32 zOfs = mpParticleParam->Zofs;
    MtVector3 ofs = mOfsInvalidMode ? mPos : MtVector3(mpJointParam->Ofs.x, mpJointParam->Ofs.y, mpJointParam->Ofs.z) + mPos;
    MtVector3 pos;
    rEffectAnim::SEQ_PAT* pSeqPat;
    for (Particle* pParticle = mpParticle; pParticle != nullptr; pParticle = pParticle->mpNext) {
        pos = ofs + pParticle->mPos;
        if (!isParticleDraw(pDraw, pParticle, pos)) {
            continue;
        }
        color = pParticle->calcCullingColor(pCullingParam, (camPos - pos).length());
        if (color.a == 0) {
            continue;
        }
        pSeqPat = pParticle->getSeqPat(pAnim);
        const u16 intensity = pParticle->mIntensity;
        pPrim->drawParticle(pos, pParticle->mVolumeBlendRate, pSeqPat->Rect, color, intensity, pParticle->getWidth(), pParticle->getHeight(), pParticle->mMaterial, static_cast<s16>(pParticle->getAngle() * 651.898621f), zOfs, ::nPrim::DEPTH_AUTO_CALC);
    }
}

void uSimpleEffect::drawParticleCullingBillboardCenter(cDraw* pDraw, cPrim* pPrim) {
    rEffectList::EFL_PARAM_CULLING* pCullingParam = mpParticleParam->getCullingParam();
    MtVector3 camPos(::nEffect::getViewInversePos(pDraw));
    MtColor color;
    rEffectAnim* pAnim = mpResourceInfo->getAnim();
    s32 zOfs = mpParticleParam->Zofs;
    MtVector3 ofs = mOfsInvalidMode ? mPos : MtVector3(mpJointParam->Ofs.x, mpJointParam->Ofs.y, mpJointParam->Ofs.z) + mPos;
    MtVector3 pos;
    MtPoint patCenter = mpParticleParam->PatCenter;
    rEffectAnim::SEQ_PAT* pSeqPat;
    for (Particle* pParticle = mpParticle; pParticle != nullptr; pParticle = pParticle->mpNext) {
        pos = ofs + pParticle->mPos;
        if (!isParticleDraw(pDraw, pParticle, pos)) {
            continue;
        }
        color = pParticle->calcCullingColor(pCullingParam, (camPos - pos).length());
        if (color.a == 0) {
            continue;
        }
        pSeqPat = pParticle->getSeqPat(pAnim);
        const u16 intensity = pParticle->mIntensity;
        pPrim->drawParticleEx(pos, patCenter, pParticle->mVolumeBlendRate, pSeqPat->Rect, color, intensity, pParticle->getWidth(), pParticle->getHeight(), pParticle->mMaterial, static_cast<s16>(pParticle->getAngle() * 651.898621f), zOfs, ::nPrim::DEPTH_AUTO_CALC);
    }
}

void uSimpleEffect::drawParticleCullingPolygon(cDraw* pDraw, cPrim* pPrim) {
    rEffectList::EFL_PARAM_CULLING* pCullingParam = mpParticleParam->getCullingParam();
    MtVector3 camPos(::nEffect::getViewInversePos(pDraw));
    MtColor color;
    rEffectAnim* pAnim = mpResourceInfo->getAnim();
    s32 zOfs = mpParticleParam->Zofs;
    MtVector3 ofs = mOfsInvalidMode ? mPos : MtVector3(mpJointParam->Ofs) + mPos;
    MtVector3 pos;
    u32 rotOrder = static_cast<rEffectList::EFL_PARTICLE_POLYGON*>(mpParticleParam)->RotOrder;
    rEffectAnim::SEQ_PAT* pSeqPat;
    MtMatrix mat;
    nPrim::Vertex vertex[4];
    for (Particle* pParticle = mpParticle; pParticle != nullptr; pParticle = pParticle->mpNext) {
        pos = ofs + pParticle->mPos;
        if (isParticleDraw(pDraw, pParticle, pos)) {
            color = pParticle->calcCullingColor(pCullingParam, (camPos - pos).length());
            if (color.a != 0) {
                pSeqPat = pAnim != nullptr ? pParticle->getSeqPat(pAnim) : nullptr;
                ::setMatFromAngle(&mat, pParticle->getRot(), rotOrder);
                mat.m[3] = MtVector4(pos, 1.0f);
                calcPolygonVertex(vertex, pParticle, pSeqPat, mat);
                vertex[0].col = vertex[1].col = vertex[2].col = vertex[3].col = color;
                pPrim->drawPolyFT4(vertex[0], vertex[1], vertex[2], vertex[3], pParticle->mMaterial, zOfs, ::nPrim::DEPTH_AUTO_CALC, pParticle->mVolumeBlendRate, false);
            }
        }
    }
}

void uSimpleEffect::drawParticleCullingPolygonFix(cDraw* pDraw, cPrim* pPrim) {
    rEffectList::EFL_PARAM_CULLING* pCullingParam = mpParticleParam->getCullingParam();
    MtMatrix viewInvMat = ::nEffect::getViewInverseMat(pDraw);
    MtVector3 camPos(viewInvMat.m[3]);
    MtColor color;
    rEffectAnim* pAnim = mpResourceInfo->getAnim();
    s32 zOfs = mpParticleParam->Zofs;
    MtVector3 ofs = mOfsInvalidMode ? mPos : MtVector3(mpJointParam->Ofs) + mPos;
    MtVector3 pos;
    u32 rotOrder = static_cast<rEffectList::EFL_PARTICLE_POLYGON*>(mpParticleParam)->RotOrder;
    rEffectAnim::SEQ_PAT* pSeqPat;
    u32 billboardOrder = static_cast<rEffectList::EFL_PARTICLE_POLYGON*>(mpParticleParam)->PolygonBillboardOrder;
    ::nEffect::calcFixViewInvMat(&viewInvMat, static_cast<rEffectList::EFL_PARTICLE_POLYGON*>(mpParticleParam)->PolygonBillboardType);
    MtMatrix mat;
    nPrim::Vertex vertex[4];
    for (Particle* pParticle = mpParticle; pParticle != nullptr; pParticle = pParticle->mpNext) {
        pos = ofs + pParticle->mPos;
        if (isParticleDraw(pDraw, pParticle, pos)) {
            color = pParticle->calcCullingColor(pCullingParam, (camPos - pos).length());
            if (color.a != 0) {
                pSeqPat = pAnim != nullptr ? pParticle->getSeqPat(pAnim) : nullptr;
                ::setMatFromAngle(&mat, pParticle->getRot(), rotOrder);
                mat.m[3] = MtVector4::Zero;
                if (billboardOrder != 0) {
                    mat = viewInvMat * mat;
                } else {
                    mat = mat * viewInvMat;
                }
                mat.m[3] = MtVector4(pos, 1.0f);
                calcPolygonVertex(vertex, pParticle, pSeqPat, mat);
                vertex[0].col = vertex[1].col = vertex[2].col = vertex[3].col = color;
                pPrim->drawPolyFT4(vertex[0], vertex[1], vertex[2], vertex[3], pParticle->mMaterial, zOfs, ::nPrim::DEPTH_AUTO_CALC, pParticle->mVolumeBlendRate, false);
            }
        }
    }
}

void uSimpleEffect::drawParticleCullingSizeBillboard(cDraw* pDraw, cPrim* pPrim) {
    rEffectList::EFL_PARAM_CULLING* pCullingParam = mpParticleParam->getCullingParam();
    MtVector3 camPos(::nEffect::getViewInversePos(pDraw));
    MtColor color;
    rEffectAnim* pAnim = mpResourceInfo->getAnim();
    s32 zOfs = mpParticleParam->Zofs;
    MtVector3 ofs = mOfsInvalidMode ? mPos : MtVector3(mpJointParam->Ofs.x, mpJointParam->Ofs.y, mpJointParam->Ofs.z) + mPos;
    MtVector3 pos;
    rEffectAnim::SEQ_PAT* pSeqPat;
    for (Particle* pParticle = mpParticle; pParticle != nullptr; pParticle = pParticle->mpNext) {
        pos = ofs + pParticle->mPos;
        if (!isParticleDraw(pDraw, pParticle, pos)) {
            continue;
        }
        color = pParticle->calcCullingColor(pCullingParam, (camPos - pos).length());
        if (color.a == 0) {
            continue;
        }
        pSeqPat = pParticle->getSeqPat(pAnim);
        const u16 intensity = pParticle->mIntensity;
        pPrim->drawParticleNT(pos, pParticle->mVolumeBlendRate, pSeqPat->Rect, pParticle->getSize(), color, intensity, pParticle->mMaterial, static_cast<s16>(pParticle->getAngle() * 651.898621f), zOfs, ::nPrim::DEPTH_AUTO_CALC);
    }
}

void uSimpleEffect::drawParticleCullingSizeBillboardCenter(cDraw* pDraw, cPrim* pPrim) {
    rEffectList::EFL_PARAM_CULLING* pCullingParam = mpParticleParam->getCullingParam();
    MtVector3 camPos(::nEffect::getViewInversePos(pDraw));
    MtColor color;
    rEffectAnim* pAnim = mpResourceInfo->getAnim();
    s32 zOfs = mpParticleParam->Zofs;
    MtVector3 ofs = mOfsInvalidMode ? mPos : MtVector3(mpJointParam->Ofs.x, mpJointParam->Ofs.y, mpJointParam->Ofs.z) + mPos;
    MtVector3 pos;
    rEffectAnim::SEQ_PAT* pSeqPat;
    for (Particle* pParticle = mpParticle; pParticle != nullptr; pParticle = pParticle->mpNext) {
        pos = ofs + pParticle->mPos;
        if (!isParticleDraw(pDraw, pParticle, pos)) {
            continue;
        }
        color = pParticle->calcCullingColor(pCullingParam, (camPos - pos).length());
        if (color.a == 0) {
            continue;
        }
        pSeqPat = pAnim != nullptr ? pParticle->getSeqPat(pAnim) : nullptr;
        const MtFloat2 patCenter = pParticle->getPatCenter();
        const u16 intensity = pParticle->mIntensity;
        pPrim->drawParticleExNT(pos, patCenter, pParticle->mVolumeBlendRate, pSeqPat->Rect, pParticle->getSize(), color, intensity, pParticle->mMaterial, static_cast<s16>(pParticle->getAngle() * 651.898621f), zOfs, ::nPrim::DEPTH_AUTO_CALC);
    }
}

void uSimpleEffect::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 1024u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "SleepMode", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getSleepMode), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setSleepMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "SchedulerMode", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getSchedulerMode), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setSchedulerMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "EventMode", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getEventMode), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setEventMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "TimerControlMode", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getTimerControlMode), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setTimerControlMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "TextureOmitMode", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getTextureOmitMode), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setTextureOmitMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "VBInvalidMode", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getVBInvalidMode), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setVBInvalidMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "NoFogMode", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getNoFogMode), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setNoFogMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "OfsInvalidMode", reinterpret_cast<MT_MFUNC>(&::uSimpleEffect::getOfsInvalidMode), reinterpret_cast<MT_MFUNC>(&::uSimpleEffect::setOfsInvalidMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mDeltaTimeCoef", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getDeltaTimeCoef), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setDeltaTimeCoef), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mDeltaTimeRate", &mDeltaTimeRate, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTimeInterpolationRate", &mTimeInterpolationRate, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBaseFps", &mBaseFps, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mTimer", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getTimer), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setTimer), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mLoopFrame", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getLoopFrame), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setLoopFrame), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mKillNo", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getKillNo), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setKillNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mCullingGroup", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getCullingGroup), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setCullingGroup), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpEffectList", "resource", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getEffectList), reinterpret_cast<MT_MFUNC>(&::uSimpleEffect::setEffectList), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mListNo", reinterpret_cast<MT_MFUNC>(&::uSimpleEffect::getListNo), reinterpret_cast<MT_MFUNC>(&::uSimpleEffect::setListNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpVertices", "resource", reinterpret_cast<MT_MFUNC>(&::uSimpleEffect::getVertices), reinterpret_cast<MT_MFUNC>(&::uSimpleEffect::setVertices), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mParticleNum", &mParticleNum, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParticleCreateNum", &mParticleCreateNum, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParticleBuffSize", &mParticleBuffSize, 1u, 0u);
}

static auto ddon_emit_0x01bbd050 __attribute__((used)) = &uSimpleEffect::getOfsInvalidMode;

static auto ddon_emit_0x01bbd060 __attribute__((used)) = &uSimpleEffect::setOfsInvalidMode;

static auto ddon_emit_0x01bbd090 __attribute__((used)) = &uSimpleEffect::getListNo;

void uSimpleEffect::setListNo(u32 No) {
    if (mListNo != No) {
        u32 listNoMax = 0;
        if (mpEffectList != nullptr) {
            listNoMax = mpEffectList->getListNum();
            if (listNoMax != 0) {
                --listNoMax;
            }
        }
        if (No > listNoMax) {
            mListNo = mListNo == 0 ? listNoMax : 0;
        } else {
            mListNo = No;
        }
        if (mpEffectList != nullptr) {
            initEFLParam();
        }
        if (mParticleNum != 0) {
            mInitFlag = 1;
        }
    }
}

static auto ddon_emit_0x01bbd0a0 __attribute__((used)) = &uSimpleEffect::getVertices;

void uSimpleEffect::setVertices(rVertices* pVertices) {
    releaseParticles();
    if (mpVertices != nullptr) {
        mpVertices->release();
        mpVertices = nullptr;
    }
    mpVertices = pVertices;
    if (mpVertices != nullptr) {
        mpVertices->addRef();
        u32 vertexNum = mpVertices->getVertexNum();
        for (u32 ctr = 0; ctr < vertexNum; ++ctr) {
            if (addParticle(mpVertices->getVertex(ctr)) == -1) {
                return;
            }
        }
        if (mpEffectList == nullptr) {
            mInitFlag = 1;
        }
    }
}

MtUI* uSimpleEffect::createUI(MtProperty& prop) {
    return this->uBaseEffect::createUI(prop);
}

void uSimpleEffect::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uBaseEffect::applyWorldOffset(offset, MtVector3::Zero);
    for (Particle* pParticle = mpParticle;;) {
        if (pParticle == nullptr) {
            break;
        } else {
            pParticle->mPos.x = offset.x + pParticle->mPos.x;
            pParticle->mPos.y = offset.y + pParticle->mPos.y;
            pParticle->mPos.z = offset.z + pParticle->mPos.z;
            pParticle = pParticle->mpNext;
        }
    }
}

void uSimpleEffect::setEffectList(rEffectList* pEffectList) {
    mCreateFlag = 0;
    mpParticleParam = nullptr;
    mpGeneratorParam = nullptr;
    mpResourceInfo = nullptr;
    mStartRandCtr = 0;
    mParticleType = 27;
    mDrawPass = 17;
    this->uBaseEffect::setEffectList(pEffectList);
    if (mpEffectList != nullptr) {
        initEFLParam();
    }
    if (mParticleNum == 0) {
        return;
    }
    mInitFlag = 1;
}

bool uSimpleEffect::initEFLParam() {
    restart();
    u32 listNum = mpEffectList->getListNum();
    if (listNum != 0 && mListNo < listNum) {
        rEffectList::EFL_INDEX* pIndex = mpEffectList->getEFLIndex(mListNo);
        clearEFLParam();
        mParticleType = pIndex->ParticleType;
        switch (mParticleType) {
        case rEffectList::PARTICLE_TYPE_BILLBOARD:
        case rEffectList::PARTICLE_TYPE_POLYGON:
        case rEffectList::PARTICLE_TYPE_SIZE_BILLBOARD:
            mpResourceInfo = mpEffectList->getResourceInfo(mListNo);
            mpGeneratorParam = mpEffectList->getGeneratorParam(pIndex);
            mpParticleParam = static_cast<rEffectList::EFL_PARTICLE_PRIM_COMMON*>(mpEffectList->getParticleParam(pIndex));
            mpJointParam = mpEffectList->getJointParam(pIndex);
            initDrawParam();
            mCreateFlag = 1;
            return true;
        }
    }
    mStatus |= STATUS_IMPROPER_RESOURCE;
    return false;
}

uSimpleEffect::Particle* uSimpleEffect::allocateParticle() {
    Particle* pParticle = new Particle;
    if (pParticle == nullptr) {
        return nullptr;
    }
    if (mpParticle != nullptr) {
        mpParticle->mpPrev = pParticle;
        pParticle->mpNext = mpParticle;
    }
    mpParticle = pParticle;
    pParticle->mpPrev = nullptr;
    pParticle->mParticleNo = mParticleCreateNum;
    ++mParticleCreateNum;
    ++mParticleNum;
    updateParticleBuffSize();
    if (mCreateFlag != 0) {
        initParticle(pParticle);
    }
    return pParticle;
}

void uSimpleEffect::moveParticle(uSimpleEffect::Particle* pParticle) {
    pParticle->mAnim.setPatSpeed(mpParticleParam->PatSpeed * mParticleDeltaTime);
    pParticle->mAnim.move();
    pParticle->mPatNoRate = pParticle->mAnim.getPatNoRate();
    if (pParticle->mUpdateAlphaFlag != 0) {
        pParticle->mColor.a = static_cast<s32>(pParticle->mBaseAlpha * pParticle->mAlphaRate);
        pParticle->mUpdateAlphaFlag = 0;
    }
}

void uSimpleEffect::initDrawParam() {
    s32 randomNo;
    if (mpGeneratorParam->RandomNoNum <= 1) {
        randomNo = mpGeneratorParam->RandomNo[0];
    } else {
        randomNo = mpGeneratorParam->RandomNo[sEffect::getInstance()->getRandomU32(mStatus & STATUS_EVENT) % mpGeneratorParam->RandomNoNum];
    }
    if (randomNo < 0) {
        randomNo = sEffect::getInstance()->getRandomU32(mStatus & STATUS_EVENT) & 0xfff;
    }
    mRandCtr = randomNo;
    mStartRandCtr = randomNo;
    switch (mParticleType) {
    case rEffectList::PARTICLE_TYPE_BILLBOARD:
        if (mpParticleParam->ParticleOptionFlag & rEffectList::PARTICLE_OPTION_FLAG_PAT_CENTER) {
            mDrawType = DRAW_TYPE_BILLBOARD_CENTER;
        } else {
            mDrawType = DRAW_TYPE_BILLBOARD;
        }
        break;
    case rEffectList::PARTICLE_TYPE_POLYGON:
        if (static_cast<rEffectList::EFL_PARTICLE_POLYGON*>(mpParticleParam)->PolygonBillboardType) {
            mDrawType = DRAW_TYPE_POLYGON_FIX;
        } else {
            mDrawType = DRAW_TYPE_POLYGON;
        }
        break;
    case rEffectList::PARTICLE_TYPE_SIZE_BILLBOARD:
        if (mpParticleParam->ParticleOptionFlag & rEffectList::PARTICLE_OPTION_FLAG_PAT_CENTER) {
            mDrawType = DRAW_TYPE_SIZE_BILLBOARD_CENTER;
        } else {
            mDrawType = DRAW_TYPE_SIZE_BILLBOARD;
        }
        break;
    default:
        mDrawType = DRAW_TYPE_BILLBOARD;
        break;
    }
    if (mpParticleParam->CullingFlag & rEffectList::CULLING_FLAG_ON) {
        rEffectList::EFL_PARAM_CULLING* pCullingParam = mpParticleParam->getCullingParam();
        if (pCullingParam && (pCullingParam->CullingOptionFlag & rEffectList::CULLING_OPTION_FLAG_DIST)) {
            mDrawType += DRAW_TYPE_CULLING_OFFSET;
        }
    }
    switch (mpParticleParam->EntryType) {
    default:
        mDrawPass = 17 + (mpParticleParam->EntryType == 0);
        break;
    case 0:
        mDrawPass = 17;
        break;
    case 1:
        mDrawPass = 21;
        break;
    case 2:
        mDrawPass = 19;
        break;
    case 3:
        mDrawPass = 15;
        break;
    }
    mPrimAttribute = 0;
    mLightGroupFlag = 0;
    if (!(mStatus & STATUS_TEX_OMIT)) {
        mLightGroupFlag = mpParticleParam->LightGroupFlag;
        if (mLightGroupFlag) {
            mPrimAttribute |= nPrim::Material::ATTR_LIGHTING;
        }
        if (mpResourceInfo->getTexture(2)) {
            mPrimAttribute |= nPrim::Material::ATTR_FRESNEL;
        }
    }
    mPrimAttribute |= getPrimAttribute(mpParticleParam);
    setDrawMode(getDrawMode() | mpParticleParam->DrawMode);
}

void uSimpleEffect::initParticle(uSimpleEffect::Particle* pParticle) {
    pParticle->setEnable(true);
    f32 patNo = static_cast<f32>(mpParticleParam->getPatNo(getRand()));
    u32 animFlag = calcAnimFlag(mpParticleParam->AnimFlag, &mRandCtr);
    f32 patSpeed = mpParticleParam->PatSpeed * mParticleDeltaTime;
    pParticle->mAnim.init(mpResourceInfo->getAnim(), mpParticleParam->getSeqNo(getRand()), patNo, animFlag, patSpeed);
    pParticle->mPatNoRate = pParticle->mAnim.getPatNoRate();
    pParticle->mMaterial = getPrimMaterial(mpParticleParam->BlendState, animFlag, mPrimAttribute);
    pParticle->mMaterial.pad = 0;
    pParticle->mIntensity = static_cast<u32>(mpParticleParam->Intensity.calcRange(getRandF()) * 256.0f);
    pParticle->mColor = calcSrcColor(mpParticleParam->Color, mpParticleParam->ColorFlag, &mRandCtr);
    pParticle->mBaseAlpha = pParticle->mColor.a;
    pParticle->mAlphaRate = 1.0f;
    pParticle->mUpdateAlphaFlag = 0;
    if ((mStatus & STATUS_VB_INVALID) == 0) {
        if (mpParticleParam->VolumeBlendRateRange != 0) {
            pParticle->mVolumeBlendRate = mpParticleParam->VolumeBlendRate + getRand() % mpParticleParam->VolumeBlendRateRange;
        } else {
            pParticle->mVolumeBlendRate = mpParticleParam->VolumeBlendRate;
        }
    } else {
        pParticle->mVolumeBlendRate = 0;
    }
    switch (mParticleType) {
    case rEffectList::PARTICLE_TYPE_BILLBOARD:
        initParticleBillboard(pParticle);
        break;
    case rEffectList::PARTICLE_TYPE_POLYGON:
        initParticlePolygon(pParticle);
        break;
    case rEffectList::PARTICLE_TYPE_SIZE_BILLBOARD:
        initParticleSizeBillboard(pParticle);
        break;
    }
}

void uSimpleEffect::calcPolygonVertex(nPrim::Vertex* pVertex, uSimpleEffect::Particle* pParticle, rEffectAnim::SEQ_PAT* pSeqPat, const MtMatrix& Wmat) {
    rEffectList::EFL_PARTICLE_POLYGON* pPolygonParam = static_cast<rEffectList::EFL_PARTICLE_POLYGON*>(mpParticleParam);
    u32 animFlag = pParticle->mAnim.getAnimFlag();
    MtVector3 pos[4];
    calcPolygonVertexPos(pos, pPolygonParam->PolygonFixType, pPolygonParam->RotAxisType, pPolygonParam->PatCenter, pPolygonParam->DistortRate, Wmat, pParticle->getWidth(), pParticle->getHeight(), pSeqPat, animFlag);
    for (u32 ctr = 0; ctr < 4; ctr++) {
        pVertex[ctr].pos = MtFloat3(pos[ctr]);
        pVertex[ctr].hdr_intensity = pParticle->mIntensity;
        pVertex[ctr].col = pParticle->mColor;
    }
    if (mLightGroupFlag != 0) {
        MtVector3 axis;
        switch (pPolygonParam->RotAxisType) {
        case 0:
            axis = MtVector3::AxisX;
            break;
        case 1:
            axis = MtVector3(-1.0f, 0.0f, 0.0f);
            break;
        case 2:
            axis = MtVector3::AxisY;
            break;
        case 3:
            axis = MtVector3(0.0f, -1.0f, 0.0f);
            break;
        case 4:
        case 6:
            axis = MtVector3::AxisZ;
            break;
        case 5:
            axis = MtVector3(0.0f, 0.0f, -1.0f);
            break;
        default:
            axis = MtVector3::Zero;
            break;
        }
        pVertex[0].normal = axis.transformNormal(Wmat).normalize();
        if ((animFlag & rEffectAnim::ANIM_FLAG_HFLIP) != 0) {
            if ((animFlag & rEffectAnim::ANIM_FLAG_VFLIP) != 0) {
                pVertex[0].tangent = (pos[0] - pos[1]).normalize();
                pVertex[0].binormal = 0;
            } else {
                pVertex[0].tangent = (pos[0] - pos[1]).normalize();
                pVertex[0].binormal = 1;
            }
        } else {
            if ((animFlag & rEffectAnim::ANIM_FLAG_VFLIP) != 0) {
                pVertex[0].tangent = (pos[1] - pos[0]).normalize();
                pVertex[0].binormal = 1;
            } else {
                pVertex[0].tangent = (pos[1] - pos[0]).normalize();
                pVertex[0].binormal = 0;
            }
        }
    }
    f32 orgU0 = 0.0f, orgV0 = 0.0f, orgU1 = 1.0f, orgV1 = 1.0f;
    if (pSeqPat != nullptr) {
        orgU0 = pSeqPat->U0;
        orgV0 = pSeqPat->V0;
        orgU1 = pSeqPat->U1;
        orgV1 = pSeqPat->V1;
    }
    if ((animFlag & rEffectAnim::ANIM_FLAG_HFLIP) != 0) {
        f32 t0 = orgU0;
        orgU0 = orgU1;
        orgU1 = t0;
    }
    if ((animFlag & rEffectAnim::ANIM_FLAG_VFLIP) != 0) {
        f32 t1 = orgV0;
        orgV0 = orgV1;
        orgV1 = t1;
    }
    pVertex[0].tex_coord.u = pVertex[2].tex_coord.u = orgU0;
    pVertex[0].tex_coord.v = pVertex[1].tex_coord.v = orgV0;
    pVertex[1].tex_coord.u = pVertex[3].tex_coord.u = orgU1;
    pVertex[2].tex_coord.v = pVertex[3].tex_coord.v = orgV1;
}

const MtDTI& uSimpleEffect::getDTI() const {
    return uSimpleEffect::DTI;
}

uSimpleEffect::Particle::~Particle() {
}

inline s32 uSimpleEffect::addParticle(const MtVector3& Pos) {
    Particle* pParticle = allocateParticle();
    if (pParticle == nullptr) {
        return -1;
    }
    pParticle->mPos = Pos;
    return pParticle->mParticleNo;
}

inline void uSimpleEffect::initParticleBillboard(uSimpleEffect::Particle* pParticle) {
    rEffectList::EFL_PARTICLE_BILLBOARD* pBillboardParam = static_cast<rEffectList::EFL_PARTICLE_BILLBOARD*>(mpParticleParam);
    pParticle->mParamF32[2] = pBillboardParam->Angle.calcRange(getRandF());
    pParticle->mParamF32[4] = pBillboardParam->Scale.calcRange(getRandF());
    pParticle->mParamF32[5] = pBillboardParam->AspectRatio.calcRange(getRandF());
}

inline void uSimpleEffect::initParticlePolygon(uSimpleEffect::Particle* pParticle) {
    rEffectList::EFL_PARTICLE_POLYGON* pPolygonParam = static_cast<rEffectList::EFL_PARTICLE_POLYGON*>(mpParticleParam);
    for (u32 ctr = 0; ctr < 3; ctr++) {
        pParticle->mParamF32[ctr] = pPolygonParam->Rot[ctr].calcRange(getRandF());
    }
    f32 scale = pPolygonParam->Scale.calcRange(getRandF());
    pParticle->mParamF32[4] = scale * pPolygonParam->Width.calcRange(getRandF());
    pParticle->mParamF32[5] = scale * pPolygonParam->Height.calcRange(getRandF());
}

inline void uSimpleEffect::initParticleSizeBillboard(uSimpleEffect::Particle* pParticle) {
    rEffectList::EFL_PARTICLE_SIZE_BILLBOARD* pSizeBillboardParam = static_cast<rEffectList::EFL_PARTICLE_SIZE_BILLBOARD*>(mpParticleParam);
    MtFloat2 patCenterCoef = pSizeBillboardParam->PatCenterCoef;
    pParticle->mParamF32[2] = pSizeBillboardParam->Angle.calcRange(getRandF());
    f32 scale = pSizeBillboardParam->Scale.calcRange(getRandF());
    pParticle->mParamF32[4] = scale * pSizeBillboardParam->Width.calcRange(getRandF());
    pParticle->mParamF32[5] = scale * pSizeBillboardParam->Height.calcRange(getRandF());
    pParticle->mParamF32[0] = patCenterCoef.x * pParticle->mParamF32[4];
    pParticle->mParamF32[1] = patCenterCoef.y * pParticle->mParamF32[5];
}

inline bool uSimpleEffect::isParticleDraw(cDraw* pDraw, uSimpleEffect::Particle* pParticle, const MtVector3& Pos) const {
    // workaround
    extern MtVector4 getViewInversePos(cDraw*) __asm__("_ZN7nEffect17getViewInversePosEP5cDraw");
    if (!pParticle->isDraw()) {
        return false;
    }
    if (mCullingGroup != 8) {
        const MtVector3 dir = Pos - MtVector3(getViewInversePos(pDraw));
        if (dir.lengthSq() > sEffect::getInstance()->getCullingDistSq(mCullingGroup)) {
            return false;
        }
    }
    return true;
}

inline void uSimpleEffect::releaseParticles() {
    for (Particle* pParticle = mpParticle; pParticle != nullptr;) {
        Particle* pNext = pParticle->mpNext;
        delete pParticle;
        pParticle = pNext;
    }
    mpParticle = nullptr;
    mParticleNum = 0;
    updateParticleBuffSize();
}

