// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cParticleGeneratorTrail.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "cDraw.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "cParticleManager.h"
#include "nEffect.h"
#include "nPrim.h"
#include "rEffectList.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
namespace nEffect { MtColor calcKeyframeColor(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32 Rate); }

const MtDTI& cParticleGeneratorTrail::getDTI() const {
    return cParticleGeneratorTrail::DTI;
}

void* cParticleGeneratorTrail::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorTrail::DTI)->memAlloc(sz, align, cParticleGeneratorTrail::DTI.mID);
}

cParticleGeneratorTrail::cParticleGeneratorTrail() {
}

cParticleGeneratorTrail::~cParticleGeneratorTrail() {
}

bool cParticleGeneratorTrail::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        rEffectList::EFL_PARTICLE_TRAIL* pTrailParam = static_cast<rEffectList::EFL_PARTICLE_TRAIL*>(mpParticleParam);
        return constructParticleMapping(240u, (((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pTrailParam) + 368)) >> 48) == 0) ? static_cast<unsigned int>((((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pTrailParam) + 368)) * 16ul) & 0xFFFF0ul) * 3ul) : static_cast<unsigned int>(((((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pTrailParam) + 368)) * 16ul) & 0xFFFF0ul) * 3ul) + 32ul));
    } else {
        return false;
    }
}

void cParticleGeneratorTrail::initParam() {
    cParticleGenerator::initParam();
    mDrawType = initCullingParam() ? DRAW_TYPE_CULLING_TRAIL : DRAW_TYPE_TRAIL;
    if (mpResourceInfo->getAnim() != nullptr) {
        rEffectList::EFL_PARTICLE_TRAIL* pTrailParam = static_cast<rEffectList::EFL_PARTICLE_TRAIL*>(mpParticleParam);
        mPatRotFlag = (pTrailParam->AnimFlag & rEffectAnim::ANIM_FLAG_ROT) ? 1 : 0;
    }
    rEffectList::EFL_PARTICLE_TRAIL* t0 = static_cast<rEffectList::EFL_PARTICLE_TRAIL*>(mpParticleParam);
    initColor(t0->ColorFlag, t0->Color);
}

bool cParticleGeneratorTrail::allocMemory() {
    // Approximate from the ELF
    rEffectList::EFL_PARTICLE_TRAIL* pTrailParam = static_cast<rEffectList::EFL_PARTICLE_TRAIL*>(mpParticleParam);
    if (((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pTrailParam) + 368)) >> 16) & 15u) != 0) {
        if (mpOwner->updateDrawBuffSize(((((pTrailParam->TrailMaxOfsNum - 1u) * ((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pTrailParam) + 368)) >> 16) & 15u)) * 64u) + (((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pTrailParam) + 368)) >> 20) & 15u) * 64u)) + (pTrailParam->TrailMaxOfsNum * 80u))) {
            return initParticleMoveParam(0u);
        }
    } else {
        if (mpOwner->updateDrawBuffSize((((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pTrailParam) + 368)) >> 20) & 15u) * 64u) + (pTrailParam->TrailMaxOfsNum * 64u))) {
            return initParticleMoveParam(0u);
        }
    }
    return false;
}

void cParticleGeneratorTrail::applyWorldOffset(const MtVector3& Offset) {
    cParticleGenerator::applyWorldOffset(Offset);
    cTrail* pTrail = static_cast<cTrail*>(mpMoveTopParticle);
    if (pTrail != nullptr) {
        u32 ofsNum = pTrail->getTrailOfsNum();
        MtVector3* pPosArray;
        while (pTrail != nullptr) {
            pTrail->applyWorldOffset(Offset);
            pPosArray = reinterpret_cast<MtVector3*>(getParticlePosBuff(pTrail)) + ofsNum * 2;
            for (u32 ctr = 0; ctr < ofsNum; ctr++) {
                pPosArray[ctr] += Offset;
            }
            pTrail = static_cast<cTrail*>(pTrail->getNext());
        }
    }
}

void cParticleGeneratorTrail::updateConst() {
    updateWorldMatrix();
    if (mpPath != nullptr) {
        movePath(true);
    }
    if (mpMoveTopParticle != nullptr) {
        if ((mStatus & 4u) != 0) {
            for (cParticle* v0_3 = mpMoveTopParticle;;) {
                updateConstParticleMove(v0_3);
                calcParticleTrailOfs(static_cast<cTrail*>(v0_3), true);
                if (v0_3->mpNext != nullptr) {
                    v0_3 = v0_3->mpNext;
                } else {
                    break;
                }
            }
        }
    }
}

void cParticleGeneratorTrail::draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    enum { IF_NONE = 0, IF_DIVIDE = 1, IF_EXTRACT = 2, IF_BOTH = 3 };
    rEffectList::EFL_PARTICLE_TRAIL* t0 = static_cast<rEffectList::EFL_PARTICLE_TRAIL*>(mpParticleParam);
    u32 localType = t0->TrailDivideNum ? IF_DIVIDE : IF_NONE;
    if (mParticleOptionFlag & rEffectList::PARTICLE_OPTION_FLAG_EXT_LINE_POS) {
        localType |= IF_EXTRACT;
    }
    switch (mDrawType) {
    case DRAW_TYPE_TRAIL:
        switch (localType) {
        case IF_NONE:
            drawParticleTrailLoop<false, false, false>(pDraw, Transparency, pDrawBuff);
            break;
        case IF_DIVIDE:
            drawParticleTrailLoop<false, true, false>(pDraw, Transparency, pDrawBuff);
            break;
        case IF_EXTRACT:
            drawParticleTrailLoop<false, false, true>(pDraw, Transparency, pDrawBuff);
            break;
        case IF_BOTH:
            drawParticleTrailLoop<false, true, true>(pDraw, Transparency, pDrawBuff);
            break;
        }
        break;
    case DRAW_TYPE_CULLING_TRAIL:
        switch (localType) {
        case IF_NONE:
            drawParticleTrailLoop<true, false, false>(pDraw, Transparency, pDrawBuff);
            break;
        case IF_DIVIDE:
            drawParticleTrailLoop<true, true, false>(pDraw, Transparency, pDrawBuff);
            break;
        case IF_EXTRACT:
            drawParticleTrailLoop<true, false, true>(pDraw, Transparency, pDrawBuff);
            break;
        case IF_BOTH:
            drawParticleTrailLoop<true, true, true>(pDraw, Transparency, pDrawBuff);
            break;
        }
        break;
    }
}

__attribute__((weak)) bool cParticleGeneratorTrail::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorTrail::initParticle")
    return {};
}

bool cParticleGeneratorTrail::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch4();
        if (moveParticleTrail(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
    if (getColorCorrectType() != 0) {
        for (cTrail* pTrail = static_cast<cTrail*>(mpMoveTopParticle); pTrail != nullptr; pTrail = static_cast<cTrail*>(pTrail->getNext())) {
            mpOwner->correctColorIntensity(this, pTrail->getCurColorPtr(), 1, pTrail->getCurIntIntensityPtr());
        }
    }
    if (mParticleCullingOffset != 0 && mpMoveTopParticle != nullptr) {
        moveParticleCullingLoop();
    }
    return true;
}

bool cParticleGeneratorTrail::moveParticleTrail(cParticle* pParticle) {
    cTrail* pTrail = static_cast<cTrail*>(pParticle);
    u32 particleFlag = pParticle->getFlag();
    if (pParticle->isAnimEnable()) {
        if (!moveParticleAnim(pParticle, pTrail->getAnim(), pTrail->getPatNoKeyframeRate())) {
            return false;
        }
        pTrail->updatePatNoRate();
    }
    if (pTrail->isTexScroll()) {
        moveParticleTexScroll(pParticle, static_cast<rEffectList::EFL_PARTICLE_TRAIL*>(mpParticleParam)->getTexScrollParam(), pTrail->getTexScrollWorkOffset());
    }
    moveParticleIntensity(pParticle);
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->getKeyframeColorParam();
        pTrail->setSrcColor(::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pTrail->getSrcColorKeyframeRate()));
    }
    if ((particleFlag & cParticle::PTCL_FLAG_UPDATE_LIFE) != 0) {
        pTrail->setCurColor(calcLifeColor(pTrail->getSrcColor(), getParticleLifeCommon(pParticle)->mLifeRate));
    } else {
        pTrail->updateCurColor();
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_SCALE) != 0) {
        if (!moveParticleScale(pParticle, 0.0f)) {
            return false;
        }
    }
    pTrail->setCurSize(pTrail->getSrcSize() * pParticle->getCurScale() * mParticleScale);
    return moveParticleTrailPos(pTrail);
}

__attribute__((weak)) bool cParticleGeneratorTrail::moveParticleTrailPos(cTrail* pTrail) {
    DDON_STUB("cParticleGeneratorTrail::moveParticleTrailPos")
    return {};
}

__attribute__((weak)) void cParticleGeneratorTrail::calcParticleTrailOfs(cTrail* pTrail, bool UpdateOldFlag) {
    DDON_STUB("cParticleGeneratorTrail::calcParticleTrailOfs")
    /* stub */
}

void cParticleGeneratorTrail::setTrailVertexColor(cTrail* pTrail, nPrim::Vertex* pVertex, const MtColor& Color, const MtRangeU16& FrameRange, u32 VertexNum, u32 DivNum) {
    if (pTrail->isVertexProcessing()) {
        u32 ctr = 0;
        f32 interval = static_cast<f32>(pTrail->getSamplingInterval()) / static_cast<f32>(DivNum + 1);
        u32 frameAppear = pTrail->getVertexAppearFrame();
        u32 frameKeep = pTrail->getVertexKeepFrame();
        u32 frameVanish = pTrail->getVertexVanishFrame();
        u32 frameStop = pTrail->getTimer() - pTrail->getLastSamplingTimer();
        u32 frameMin = FrameRange.s;
        MtColor color = Color;
        if (!pTrail->isSamplingUpdateEnable()) {
            if (pTrail->isUpdateLifeOnFinish()) {
                frameMin += frameStop;
            } else {
                color.a -= frameStop * color.a / (frameVanish - frameAppear);
            }
        }
        u32 frameMax = frameMin + FrameRange.r;
        if (frameMax > frameVanish) {
            u32 frameDelta = frameMax - frameMin;
            u32 killedDelta = frameMax - frameVanish;
            u32 killedNum = (frameDelta > killedDelta) ? (VertexNum * killedDelta / frameDelta) : VertexNum;
            for (; ctr < killedNum; ctr++) {
                pVertex[ctr].col = MtColor(color.r, color.g, color.b, 0);
            }
            frameMax = frameVanish;
        }
        if (frameMax > frameKeep && frameMax > frameMin) {
            u32 vertexNum = VertexNum - ctr;
            u32 frameDelta = frameMax - frameMin;
            u32 vanishDelta = frameMax - frameKeep;
            u32 vanishNum = (frameDelta > vanishDelta) ? (vertexNum * vanishDelta / frameDelta) : vertexNum;
            f32 vanishRatePerFrame = 1.0f / static_cast<f32>(frameVanish - frameKeep);
            f32 vanishRatePerVtx = interval * vanishRatePerFrame;
            f32 vanishRateInit = 1.0f - static_cast<f32>(vanishDelta) * vanishRatePerFrame;
            f32 vanishRate = vanishRateInit;
            u32 vanishEnd = ctr + vanishNum;
            for (; ctr < vanishEnd; ctr++) {
                pVertex[ctr].col = MtColor(color.r, color.g, color.b, static_cast<u32>(color.a * vanishRate));
                vanishRate += vanishRatePerVtx;
            }
            frameMax = frameKeep;
        }
        if (frameMax > frameAppear && frameMax > frameMin) {
            u32 vertexNum = VertexNum - ctr;
            u32 frameDelta = frameMax - frameMin;
            u32 keepDelta = frameMax - frameAppear;
            u32 keepNum = (frameDelta > keepDelta) ? (vertexNum * keepDelta / frameDelta) : vertexNum;
            u32 keepEnd = ctr + keepNum;
            for (; ctr < keepEnd; ctr++) {
                pVertex[ctr].col = color;
            }
            frameMax = frameAppear;
        }
        if (ctr < VertexNum && frameMax > frameMin) {
            u32 appearDelta = frameMax - frameMin;
            f32 appearRatePerFrame = 1.0f / ((static_cast<f32>(frameAppear) > interval) ? static_cast<f32>(frameAppear) : interval);
            f32 appearRatePerVtx = interval * appearRatePerFrame;
            f32 appearRateInit = static_cast<f32>(appearDelta) * appearRatePerFrame;
            f32 appearRate = appearRateInit;
            for (; ctr < VertexNum; ctr++) {
                pVertex[ctr].col = MtColor(color.r, color.g, color.b, static_cast<u32>(color.a * appearRate));
                appearRate -= appearRatePerVtx;
            }
        }
    } else {
        for (u32 ctr = 0; ctr < VertexNum; ctr++) {
            pVertex[ctr].col = Color;
        }
    }
    u32 vertexLast = VertexNum - 1;
    if (pVertex[vertexLast].col.a != 0) {
        pVertex[vertexLast].col.a = 0;
        pVertex[vertexLast - 1].col.a >>= 1;
    }
    if (pVertex[0].col.a != 0) {
        pVertex[0].col.a = 0;
        pVertex[1].col.a >>= 1;
    }
}

void cParticleGeneratorTrail::setTrailVertexSize(cTrail* pTrail, nPrim::Vertex* pVertex, const MtRangeU16& FrameRange, u32 VertexNum, u32 DivNum) {
    f32 size = pTrail->interpolateSize(mTimeInterpolationRate);
    u32 scalableVertexNum = 0;
    if (pTrail->isVertexProcessing()) {
        u32 frameMin = FrameRange.s;
        u32 frameRange = FrameRange.r;
        if (!pTrail->isUpdateSizeOnFinish()) {
            frameMin += pTrail->getTimer() - pTrail->getLastSamplingTimer();
        }
        u32 frameMax = frameMin + frameRange;
        u32 frameWait = pTrail->getVertexSizeWaitFrame();
        f32 sizeAdd = pTrail->getSrcVtxSizeAdd() * mParticleScale;
        if (sizeAdd > 0.0f && frameMax > frameWait) {
            u32 frameDelta = frameMax - frameWait;
            scalableVertexNum = frameRange > frameDelta ? frameDelta * VertexNum / frameRange : VertexNum;
            f32 interval = static_cast<f32>(pTrail->getSamplingInterval()) / static_cast<f32>(DivNum + 1);
            f32 sizeAddPerVtx = sizeAdd * interval;
            f32 sizeAddInit = sizeAdd * static_cast<f32>(frameDelta);
            pVertex->scale = size + sizeAddInit;
            for (u32 ctr = 1; ctr < scalableVertexNum; ctr++) {
                pVertex[ctr].scale = pVertex[ctr - 1].scale - sizeAddPerVtx;
            }
        }
    }
    for (u32 ctr = scalableVertexNum; ctr < VertexNum; ctr++) {
        pVertex[ctr].scale = size;
    }
}

void cParticleGeneratorTrail::setTrailVertexTexCoord(cTrail* pTrail, nPrim::Vertex* pVertex, const MtRectF& TexRect, u32 VertexNum) {
    f32 inpRate = mTimeInterpolationRate;
    s32 intInpRate = mIntTimeInterpolationRate;
    u32 intensity = pTrail->interpolateIntensity(intInpRate);
    f32 repeatCoef;
    f32 size = pTrail->interpolateSize(inpRate);
    repeatCoef = (TexRect.r - TexRect.l) * pTrail->getPatRepeatCoef() / size;
    f32 tu;
    f32 tv;
    if (pTrail->isTexScroll()) {
        MtFloat2 uv = pTrail->interpolateTexScrollOffset(inpRate);
        if (uv.x < 0.0f) {
            uv.x += 1.0f;
        }
        if (uv.y < 0.0f) {
            uv.y += 1.0f;
        }
        tu = TexRect.l + uv.x;
        tv = TexRect.b + uv.y;
    } else {
        tu = TexRect.l;
        tv = TexRect.b;
    }
    f32 vanishLength = pTrail->getVanishLength();
    if (vanishLength > 0.0f) {
        MtVector3 nextPos = pTrail->getCurPos();
        const MtVector3* pOfs = static_cast<const MtVector3*>(pTrail->calcOffset(mParticleSize));
        if (pTrail->getCurDataIndex() != 0) {
            nextPos += pOfs[pTrail->getTrailOfsNum()];
        } else {
            nextPos += pOfs[0];
        }
        vanishLength -= (nextPos - MtVector3(pVertex->pos)).length();
        tu += repeatCoef * vanishLength;
    }
    s32 quot = static_cast<s32>(tu);
    tu -= static_cast<f32>(quot);
    pVertex->tex_coord.u = tu;
    pVertex->tex_coord.v = tv;
    pVertex->hdr_intensity = intensity;
    u32 ctr = 1;
    for (; ctr < VertexNum; ctr++) {
        tu += repeatCoef * (MtVector3(pVertex[ctr].pos) - MtVector3(pVertex[ctr - 1].pos)).length();
        pVertex[ctr].tex_coord.u = tu;
        pVertex[ctr].tex_coord.v = tv;
        pVertex[ctr].hdr_intensity = intensity;
    }
}

__attribute__((weak)) u32 cParticleGeneratorTrail::extendTrailVertexTexCoordRepeat(nPrim::Vertex* pVertex, u32 VertexNum, u32 ExtNum) {
    DDON_STUB("cParticleGeneratorTrail::extendTrailVertexTexCoordRepeat")
    return {};
}

MtVector3* cParticleGeneratorTrail::getTrailVertexBasePosition(cTrail* pTrail, nPrim::Vertex* pVertex, u32 DivNum) {
    u32 ofsNum = pTrail->getTrailOfsNum();
    u32 sampleNum = pTrail->getCurrentSamplingNum();
    u32 vertexNum = (ofsNum - 1) * DivNum + ofsNum;
    MtVector3* pBasePos = reinterpret_cast<MtVector3*>(pVertex + vertexNum);
    f32 inpRate = mTimeInterpolationRate;
    MtVector3* pOldOfsArray = reinterpret_cast<MtVector3*>(getParticlePosBuff(pTrail));
    MtVector3* pCurOfsArray = pOldOfsArray + ofsNum;
    if (pTrail->getCurDataIndex() == 0) {
        pCurOfsArray = pOldOfsArray;
        pOldOfsArray = pOldOfsArray + ofsNum;
    }
    MtVector3 oldPos = pTrail->getOldPos();
    MtVector3 curPos = pTrail->getCurPos();
    for (u32 ctr = 0; ctr < sampleNum; ctr++) {
        pBasePos[ctr] = MtVector3::lerp(oldPos + pOldOfsArray[ctr], curPos + pCurOfsArray[ctr], inpRate);
    }
    return pBasePos;
}

inline cParticleGeneratorTrail::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorTrail::MyDTI cParticleGeneratorTrail::DTI("cParticleGeneratorTrail", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorTrail::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorTrail;
}

