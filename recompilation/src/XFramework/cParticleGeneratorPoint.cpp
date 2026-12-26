// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorPoint.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "cDraw.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "cParticleManager.h"
#include "nEffect.h"
#include "rEffectList.h"
#include "sGpuParticle.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nEffect { MtVector3 getCameraPos(cDraw* pDraw); }
using f32 = float;
using s32 = int;
namespace nEffect { s32 calcCullingRate(const rEffectList::EFL_PARAM_CULLING& CullingParam, f32 CameraDist, const MtVector3& CameraDir, const MtVector3& ParticleDir, s32 Transparency); }
using u32 = unsigned int;
namespace nEffect { MtColor calcKeyframeColor(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32 Rate); }

const MtDTI& cParticleGeneratorPoint::getDTI() const {
    return cParticleGeneratorPoint::DTI;
}

void* cParticleGeneratorPoint::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorPoint::DTI)->memAlloc(sz, align, cParticleGeneratorPoint::DTI.mID);
}

cParticleGeneratorPoint::cParticleGeneratorPoint() {
}

cParticleGeneratorPoint::~cParticleGeneratorPoint() {
}

bool cParticleGeneratorPoint::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return constructParticleMapping(144u, 0u);
    } else {
        return false;
    }
}

void cParticleGeneratorPoint::initParam() {
    cParticleGenerator::initParam();
    mDrawType = initCullingParam() ? DRAW_TYPE_CULLING_POINT : DRAW_TYPE_POINT;
    initColor(static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->ColorFlag, static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->Color);
}

bool cParticleGeneratorPoint::allocMemory() {
    if ((mpContext = (sGpuParticle::mpInstance)->sGpuParticle::createContextPoint(mParticleNum)) != nullptr) {
        return initParticleMoveParam(0u);
    } else {
        mpOwner->mStatus = mpOwner->mStatus | 0x8000000u;
        return false;
    }
}

void cParticleGeneratorPoint::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

void cParticleGeneratorPoint::draw(cDraw* pDraw, s32 Transparency, u8*) {
    if (mDrawType == 45) {
        drawParticleCullingPointLoop(pDraw, Transparency);
    } else {
        if (mDrawType == 21) {
            drawParticlePointLoop(pDraw, Transparency);
        }
    }
}

bool cParticleGeneratorPoint::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    if (!cParticleGenerator::initParticle(pParticle, Param)) {
        return false;
    }
    rEffectList::EFL_PARTICLE_POINT* pPointParam = static_cast<rEffectList::EFL_PARTICLE_POINT*>(mpParticleParam);
    cPointParticle* pPoint = static_cast<cPointParticle*>(pParticle);
    nEffect::KEYFRAME_INDEX* pIndex;
    pPoint->initMaterial(pPointParam->BlendState, 0, mPrimAttribute);
    initParticleIntensity(pParticle);
    pIndex = pPointParam->getKeyframeColorParam();
    MtColor color;
    if (pIndex != nullptr) {
        u32 keyframeRate = getParticleRandFix8();
        color = ::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate);
        if (pIndex->InitOnlyFlag == 0) {
            pParticle->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_COLOR);
        }
        pPoint->initSrcColorKeyframeRate(keyframeRate);
    } else {
        color = calcSrcColor();
    }
    pPoint->initSrcColor(color);
    pPoint->initColor(calcLifeColor(color, Param.mLifeRate));
    if (mParticleCullingOffset != 0) {
        getParticleCulling(pParticle)->init(pPointParam->getCullingParam(), getWorldMatrix());
    }
    if (getColorCorrectType() != 0) {
        MtColor color = pPoint->getCurColor();
        u32 intensity = pPoint->getCurIntIntensity();
        mpOwner->correctColorIntensity(this, &color, 1, &intensity);
        pPoint->initColor(color);
        pPoint->initIntIntensity(intensity);
    }
    setVolumeBlendRate(pParticle);
    return pParticle->isEnable();
}

bool cParticleGeneratorPoint::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch3();
        moveParticlePoint(pParticle);
        pParticle = pParticle->getNext();
        mParticleMoveNum++;
    }
    if (getColorCorrectType() != 0) {
        for (cPointParticle* pPoint = static_cast<cPointParticle*>(mpMoveTopParticle); pPoint != nullptr; pPoint = static_cast<cPointParticle*>(pPoint->getNext())) {
            mpOwner->correctColorIntensity(this, pPoint->getCurColorPtr(), 1, pPoint->getCurIntIntensityPtr());
        }
    }
    if (mParticleCullingOffset != 0 && mpMoveTopParticle != nullptr) {
        moveParticleCullingLoop();
    }
    return true;
}

bool cParticleGeneratorPoint::moveParticlePoint(cParticle* pParticle) {
    cPointParticle* pPoint = static_cast<cPointParticle*>(pParticle);
    u32 particleFlag = pParticle->getFlag();
    moveParticleIntensity(pParticle);
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_POINT*>(mpParticleParam)->getKeyframeColorParam();
        pPoint->setSrcColor(::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pPoint->getSrcColorKeyframeRate()));
    }
    if ((particleFlag & cParticle::PTCL_FLAG_UPDATE_LIFE) != 0) {
        pPoint->setCurColor(calcLifeColor(pPoint->getSrcColor(), getParticleLifeCommon(pParticle)->mLifeRate));
    } else {
        pPoint->updateCurColor();
    }
    return true;
}

__attribute__((weak)) void cParticleGeneratorPoint::drawParticlePointLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorPoint::drawParticlePointLoop")
    /* stub */
}

void cParticleGeneratorPoint::drawParticleCullingPointLoop(cDraw* pDraw, s32 Transparency) {
    if (mpContext == nullptr) {
        return;
    }
    rEffectList::EFL_PARAM_CULLING cullingParam;
    setCullingParam(&cullingParam, nullptr);
    u32 skipMask = getLODSkipMask(pDraw);
    f32 inpRate = mTimeInterpolationRate;
    s32 intInpRate = mIntTimeInterpolationRate;
    cPointParticle* pPoint = static_cast<cPointParticle*>(mpMoveTopParticle->skip(skipMask));
    cParticle* pNext;
    u32 drawNum = 0;
    MtVector3 camPos = ::nEffect::getCameraPos(pDraw);
    MtVector3 camDir, pos;
    f32 camDist;
    s32 alphaRate = 0;
    MtColor color;
    if ((cullingParam.CullingFlag & rEffectList::CULLING_FLAG_PARTICLE) == 0) {
        camDir = camPos - getWorldPos();
        camDist = camDir.length();
        camDir = camDir.normalize();
        alphaRate = ::nEffect::calcCullingRate(cullingParam, camDist, camDir, interpolateCullingDir(inpRate), Transparency);
    }
    while (pPoint != nullptr) {
        pNext = pPoint->prefetchNext1(skipMask);
        pos = pPoint->interpolatePos(inpRate);
        if ((cullingParam.CullingFlag & rEffectList::CULLING_FLAG_PARTICLE) != 0) {
            camDir = camPos - pos;
            camDist = camDir.length();
            camDir = camDir.normalize();
            alphaRate = ::nEffect::calcCullingRate(cullingParam, camDist, camDir, getParticleCulling(pPoint)->interpolateDir(pPoint->getCurDataIndex(), inpRate), Transparency);
        }
        if (alphaRate != 0) {
            color = pPoint->interpolateColor(intInpRate);
            const s32 t0 = (color.a * alphaRate) >> 8;
            color.a = t0;
            if (static_cast<u8>(t0) != 0) {
                if (drawNum == 0) {
                    if (mpContext->allocateParticle(pDraw) != 0) {
                        return;
                    }
                }
                mpContext->setParticle(pDraw, sGpuParticle::Particle(pos, color, 0, 0, pPoint->interpolateIntensity(intInpRate), 0));
                drawNum++;
            }
        }
        pPoint = static_cast<cPointParticle*>(pNext);
    }
    if (drawNum == 0) {
        return;
    }
    rEffectList::EFL_PARTICLE_POINT* pPointParam = static_cast<rEffectList::EFL_PARTICLE_POINT*>(mpParticleParam);
    mpContext->drawParticleArray(pDraw, static_cast<nDraw::PASS_TYPE>(mDrawPass), drawNum, nPrim::Material(pPointParam->BlendState, mPrimAttribute, 0), setPrimEnv(pDraw));
}

inline cParticleGeneratorPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorPoint::MyDTI cParticleGeneratorPoint::DTI("cParticleGeneratorPoint", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorPoint::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorPoint;
}

