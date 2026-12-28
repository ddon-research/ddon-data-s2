// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorTexline.h"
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
#include "cPrim.h"
#include "nEffect.h"
#include "nPrim.h"
#include "rEffectAnim.h"
#include "rEffectList.h"
#include "sPrimitive.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
namespace nEffect { MtColor calcKeyframeColor(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32 Rate); }

inline cParticleGeneratorTexline::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorTexline::MyDTI cParticleGeneratorTexline::DTI("cParticleGeneratorTexline", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorTexline::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorTexline;
}

void* cParticleGeneratorTexline::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorTexline::DTI)->memAlloc(sz, align, cParticleGeneratorTexline::DTI.mID);
}

cParticleGeneratorTexline::cParticleGeneratorTexline() {
}

cParticleGeneratorTexline::~cParticleGeneratorTexline() {
}

bool cParticleGeneratorTexline::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        rEffectList::EFL_PARTICLE_TEXLINE* pTexlineParam = static_cast<rEffectList::EFL_PARTICLE_TEXLINE*>(mpParticleParam);
        return constructParticleMapping(192u, getLineParticlePosSize(pTexlineParam->LineOfsNum, pTexlineParam->LineType, pTexlineParam->ClothType));
    } else {
        return false;
    }
}

__attribute__((weak)) void cParticleGeneratorTexline::initParam() {
    DDON_STUB("cParticleGeneratorTexline::initParam")
    /* stub */
}

bool cParticleGeneratorTexline::allocMemory() {
    rEffectList::EFL_PARTICLE_TEXLINE* pTexlineParam = static_cast<rEffectList::EFL_PARTICLE_TEXLINE*>(mpParticleParam);
    unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pTexlineParam) + 368);
    if (pTexlineParam->LineDivideNum != 0) {
        if (mpOwner->updateDrawBuffSize((((((static_cast<unsigned int>(t0) >> 8) & 255u) - 1u) * pTexlineParam->LineDivideNum) * 64u) + (((static_cast<unsigned int>(t0) >> 8) & 255u) * 80u))) {
            if (pTexlineParam->ClothType != 4) {
                if (((static_cast<unsigned int>(t0) >> 8) & 255u) != 0) {
                    u32 t1 = cClothVertex::getParamBuffSize(pTexlineParam->ClothType, (static_cast<unsigned int>(t0) >> 8) & 255u);
                    u32 t2 = mParticleNum;
                    if (initParticleMoveParam(((t2 * (t1 + 24u)) + 15u) & 0xFFFFFFF0u)) {
                        setClothVertexBuff(pTexlineParam->ClothType, (static_cast<unsigned int>(t0) >> 8) & 255u, ((t2 * (t1 + 24u)) + 15u) & 0xFFFFFFF0u, mAllocBuffSize - (((t2 * (t1 + 24u)) + 15u) & 0xFFFFFFF0u));
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    if (initParticleMoveParam(0u)) {
                        setClothVertexBuff(pTexlineParam->ClothType, (static_cast<unsigned int>(t0) >> 8) & 255u, 0u, mAllocBuffSize);
                        return true;
                    } else {
                        return false;
                    }
                }
            } else {
                if (initParticleMoveParam(0u)) {
                    setClothVertexBuff(pTexlineParam->ClothType, (static_cast<unsigned int>(t0) >> 8) & 255u, 0u, mAllocBuffSize);
                    return true;
                } else {
                    return false;
                }
            }
        } else {
            return false;
        }
    } else {
        if (mpOwner->updateDrawBuffSize(((static_cast<unsigned int>(t0) >> 8) & 255u) * 64u)) {
            if (pTexlineParam->ClothType != 4) {
                if (((static_cast<unsigned int>(t0) >> 8) & 255u) != 0) {
                    u32 t1 = cClothVertex::getParamBuffSize(pTexlineParam->ClothType, (static_cast<unsigned int>(t0) >> 8) & 255u);
                    u32 t2 = mParticleNum;
                    if (initParticleMoveParam(((t2 * (t1 + 24u)) + 15u) & 0xFFFFFFF0u)) {
                        setClothVertexBuff(pTexlineParam->ClothType, (static_cast<unsigned int>(t0) >> 8) & 255u, ((t2 * (t1 + 24u)) + 15u) & 0xFFFFFFF0u, mAllocBuffSize - (((t2 * (t1 + 24u)) + 15u) & 0xFFFFFFF0u));
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    if (initParticleMoveParam(0u)) {
                        setClothVertexBuff(pTexlineParam->ClothType, (static_cast<unsigned int>(t0) >> 8) & 255u, 0u, mAllocBuffSize);
                        return true;
                    } else {
                        return false;
                    }
                }
            } else {
                if (initParticleMoveParam(0u)) {
                    setClothVertexBuff(pTexlineParam->ClothType, (static_cast<unsigned int>(t0) >> 8) & 255u, 0u, mAllocBuffSize);
                    return true;
                } else {
                    return false;
                }
            }
        } else {
            return false;
        }
    }
}

void cParticleGeneratorTexline::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleLineWorldOffsetLoop(Offset);
}

void cParticleGeneratorTexline::updateConst() {
    cParticleGenerator::updateConst();
    updateConstParticleLinePosLoop(static_cast<rEffectList::EFL_PARTICLE_TEXLINE*>(mpParticleParam) + 1);
}

void cParticleGeneratorTexline::update() {
    if (mpMoveTopParticle != nullptr && (mStatus & MAN_STATUS_PARTICLE_MOVE) != 0) {
        if (mParticleType == rEffectList::PARTICLE_TYPE_CLOTH_TEXLINE) {
            rEffectList::EFL_PARTICLE_TEXLINE* pTexlineParam = static_cast<rEffectList::EFL_PARTICLE_TEXLINE*>(mpParticleParam);
            switch (pTexlineParam->ClothType) {
            case rEffectList::CLOTH_TYPE_CHAIN:
                updateParticleLineClothChainLoop(pTexlineParam->getClothChainParam());
                break;
            case rEffectList::CLOTH_TYPE_CURVE:
                updateParticleLineClothCurveLoop(pTexlineParam->getClothCurveParam());
                break;
            case rEffectList::CLOTH_TYPE_ZIGZAG:
                updateParticleLineClothZigzagLoop(pTexlineParam->getClothZigzagParam());
                break;
            case rEffectList::CLOTH_TYPE_STRAIGHT:
                updateParticleLineClothStraightLoop();
                break;
            }
        }
    }
}

void cParticleGeneratorTexline::draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    switch (mDrawType) {
        case 3:
        {
            drawParticleTexlineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 16:
        {
            drawParticleClothTexlineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 28:
        {
            drawParticleCullingTexlineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 40:
        {
            drawParticleCullingClothTexlineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        default:
        {
            break;
        }
    }
}

void cParticleGeneratorTexline::drawParticleTexlineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    if (pDrawBuff == nullptr) {
        return;
    }
    nPrim::Vertex* pVertex = reinterpret_cast<nPrim::Vertex*>(pDrawBuff);
    cPrim* pPrim = sPrimitive::getInstance()->getCPrim(pDraw, getDrawPass(), mpOwner);
    s32 otDepth = setPrimEnv(pDraw, pPrim);
    u32 skipMask = getLODSkipMask(pDraw);
    setTexture(pPrim);
    s32 zOfs = mpParticleParam->Zofs;
    u32 divNum = static_cast<rEffectList::EFL_PARTICLE_TEXLINE*>(mpParticleParam)->LineDivideNum;
    cTexline* pTexline = static_cast<cTexline*>(mpMoveTopParticle->skip(skipMask));
    cParticle* pNext;
    if (divNum != 0) {
        u32 vertexNum;
        if ((mParticleOptionFlag & rEffectList::PARTICLE_OPTION_FLAG_EXT_LINE_POS) != 0) {
            while (pTexline != nullptr) {
                pNext = pTexline->prefetchNext4(skipMask);
                vertexNum = setVertexPosDivExt(pTexline, pVertex, pTexline->getLineOfsNum(), divNum);
                if (vertexNum != 0) {
                    if (setTexlineVertexParamExt(pTexline, pVertex, Transparency, vertexNum)) {
                        pPrim->drawLineStripGT(pVertex, vertexNum, pTexline->getMaterial(), zOfs, otDepth, pTexline->getVolumeBlendRate());
                    }
                }
                pTexline = static_cast<cTexline*>(pNext);
            }
        } else {
            while (pTexline != nullptr) {
                pNext = pTexline->prefetchNext4(skipMask);
                vertexNum = setVertexPosDiv(pTexline, pVertex, pTexline->getLineOfsNum(), divNum);
                if (vertexNum != 0) {
                    if (setTexlineVertexParamExt(pTexline, pVertex, Transparency, vertexNum)) {
                        pPrim->drawLineStripGT(pVertex, vertexNum, pTexline->getMaterial(), zOfs, otDepth, pTexline->getVolumeBlendRate());
                    }
                }
                pTexline = static_cast<cTexline*>(pNext);
            }
        }
    } else {
        if ((mParticleOptionFlag & rEffectList::PARTICLE_OPTION_FLAG_EXT_LINE_POS) != 0) {
            u32 vertexNum;
            while (pTexline != nullptr) {
                pNext = pTexline->prefetchNext4(skipMask);
                vertexNum = setVertexPosExt(pTexline, pVertex, pTexline->getLineOfsNum());
                if (vertexNum != 0) {
                    if (setTexlineVertexParamExt(pTexline, pVertex, Transparency, vertexNum)) {
                        pPrim->drawLineStripGT(pVertex, vertexNum, pTexline->getMaterial(), zOfs, otDepth, pTexline->getVolumeBlendRate());
                    }
                }
                pTexline = static_cast<cTexline*>(pNext);
            }
        } else {
            while (pTexline != nullptr) {
                pNext = pTexline->prefetchNext4(skipMask);
                setVertexPos(pTexline, pVertex, pTexline->getLineOfsNum());
                if (setTexlineVertexParam(pTexline, pVertex, Transparency)) {
                    pPrim->drawLineStripGT(pVertex, pTexline->getLineOfsNum(), pTexline->getMaterial(), zOfs, otDepth, pTexline->getVolumeBlendRate());
                }
                pTexline = static_cast<cTexline*>(pNext);
            }
        }
    }
}

void cParticleGeneratorTexline::drawParticleClothTexlineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    if (pDrawBuff == nullptr) {
        return;
    }
    nPrim::Vertex* pVertex = reinterpret_cast<nPrim::Vertex*>(pDrawBuff);
    cPrim* pPrim = sPrimitive::getInstance()->getCPrim(pDraw, getDrawPass(), mpOwner);
    s32 otDepth = setPrimEnv(pDraw, pPrim);
    u32 skipMask = getLODSkipMask(pDraw);
    setTexture(pPrim);
    s32 zOfs = mpParticleParam->Zofs;
    u32 divNum = static_cast<rEffectList::EFL_PARTICLE_TEXLINE*>(mpParticleParam)->LineDivideNum;
    cTexline* pTexline = static_cast<cTexline*>(mpMoveTopParticle->skip(skipMask));
    cParticle* pNext;
    if (divNum != 0) {
        u32 vertexNum;
        while (pTexline != nullptr) {
            pNext = pTexline->prefetchNext4(skipMask);
            vertexNum = setVertexClothPosDiv(pTexline, pVertex, pTexline->getLineOfsNum(), divNum);
            if (vertexNum != 0) {
                if (setTexlineVertexParamExt(pTexline, pVertex, Transparency, vertexNum)) {
                    pPrim->drawLineStripGT(pVertex, vertexNum, pTexline->getMaterial(), zOfs, otDepth, pTexline->getVolumeBlendRate());
                }
            }
            pTexline = static_cast<cTexline*>(pNext);
        }
    } else {
        while (pTexline != nullptr) {
            pNext = pTexline->prefetchNext4(skipMask);
            setVertexClothPos(pTexline, pVertex, pTexline->getLineOfsNum());
            if (setTexlineVertexParam(pTexline, pVertex, Transparency)) {
                pPrim->drawLineStripGT(pVertex, pTexline->getLineOfsNum(), pTexline->getMaterial(), zOfs, otDepth, pTexline->getVolumeBlendRate());
            }
            pTexline = static_cast<cTexline*>(pNext);
        }
    }
}

__attribute__((weak)) void cParticleGeneratorTexline::drawParticleCullingTexlineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorTexline::drawParticleCullingTexlineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorTexline::drawParticleCullingClothTexlineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorTexline::drawParticleCullingClothTexlineLoop")
    /* stub */
}

bool cParticleGeneratorTexline::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    if (!cParticleGenerator::initParticle(pParticle, Param)) {
        return false;
    }
    rEffectList::EFL_PARTICLE_TEXLINE* pTexlineParam = static_cast<rEffectList::EFL_PARTICLE_TEXLINE*>(mpParticleParam);
    cTexline* pTexline = static_cast<cTexline*>(pParticle);
    nEffect::KEYFRAME_INDEX* pIndex;
    pTexline->initTexline(pTexlineParam);
    cParticleAnimParam animParam;
    initParticleAnimParam(pParticle, animParam);
    pTexline->initAnim(mpResourceInfo->getAnim(), animParam);
    pParticle->initMaterial(pTexlineParam->BlendState, animParam.mAnimFlag, mPrimAttribute);
    initParticleIntensity(pParticle);
    pIndex = pTexlineParam->getKeyframeColorParam();
    MtColor color;
    if (pIndex != nullptr) {
        u32 keyframeRate = getParticleRandFix8();
        color = ::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate);
        if (pIndex->InitOnlyFlag == 0) {
            pParticle->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_COLOR);
        }
        pTexline->initSrcHeadColorKeyframeRate(keyframeRate);
    } else {
        color = calcSrcColor();
    }
    pTexline->initSrcHeadColor(color);
    pTexline->initHeadColor(calcLifeColor(color, Param.mLifeRate));
    if (pTexline->isColorPlace()) {
        pIndex = pTexlineParam->getKeyframePlaceColorParam();
        if (pIndex != nullptr) {
            u32 keyframeRate = getParticleRandFix8();
            color = ::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate);
            if (pIndex->InitOnlyFlag == 0) {
                pParticle->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_PLACE_COLOR);
            }
            pTexline->initSrcPlaceColorKeyframeRate(keyframeRate);
        } else {
            color = calcSrcPlaceColor();
        }
        pTexline->initSrcPlaceColor(color);
        pTexline->initPlaceColor(calcLifeColor(color, Param.mLifeRate));
    } else {
        pTexline->initSrcPlaceColor(color);
        pTexline->initPlaceColor(pTexline->getCurHeadColor());
    }
    initParticleScale(pParticle, 0.0f);
    initParticleLineOfs(pTexline, pTexlineParam->getParam(), Param);
    if (mParticleCullingOffset != 0) {
        getParticleCulling(pParticle)->init(pTexlineParam->getCullingParam(), getWorldMatrix());
    }
    if (getColorCorrectType() != 0) {
        MtColor lcolor[2];
        lcolor[0] = pTexline->getCurHeadColor();
        lcolor[1] = pTexline->getCurPlaceColor();
        u32 intensity = pParticle->getCurIntIntensity();
        mpOwner->correctColorIntensity(this, lcolor, 2, &intensity);
        pTexline->initHeadColor(lcolor[0]);
        pTexline->initPlaceColor(lcolor[1]);
        pParticle->initIntIntensity(intensity);
    }
    setVolumeBlendRate(pParticle);
    return pParticle->isEnable();
}

bool cParticleGeneratorTexline::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch4();
        if (moveParticleTexline(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
    if (getColorCorrectType() != 0) {
        for (cTexline* pTexline = static_cast<cTexline*>(mpMoveTopParticle); pTexline != nullptr; pTexline = static_cast<cTexline*>(pTexline->getNext())) {
            mpOwner->correctColorIntensity(this, pTexline->getCurColorPtr(), 2, pTexline->getCurIntIntensityPtr());
        }
    }
    if (mParticleCullingOffset != 0 && mpMoveTopParticle != nullptr) {
        moveParticleCullingLoop();
    }
    return true;
}

bool cParticleGeneratorTexline::moveParticleTexline(cParticle* pParticle) {
    cTexline* pTexline = static_cast<cTexline*>(pParticle);
    u32 particleFlag = pParticle->getFlag();
    if (pParticle->isAnimEnable()) {
        if (!moveParticleAnim(pParticle, pTexline->getAnim(), pTexline->getPatNoKeyframeRate())) {
            return false;
        }
        pTexline->updatePatNoRate();
    }
    moveParticleIntensity(pParticle);
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->getKeyframeColorParam();
        pTexline->setSrcHeadColor(::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pTexline->getSrcHeadColorKeyframeRate()));
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_PLACE_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_TEXLINE*>(mpParticleParam)->getKeyframePlaceColorParam();
        pTexline->setSrcPlaceColor(::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pTexline->getSrcPlaceColorKeyframeRate()));
    }
    if ((particleFlag & cParticle::PTCL_FLAG_UPDATE_LIFE) != 0) {
        f32 lifeRate = getParticleLifeCommon(pParticle)->mLifeRate;
        pTexline->setCurHeadColor(calcLifeColor(pTexline->getSrcHeadColor(), lifeRate));
        if (pTexline->isColorPlace()) {
            pTexline->setCurPlaceColor(calcLifeColor(pTexline->getSrcPlaceColor(), lifeRate));
        } else {
            pTexline->setCurPlaceColor(pTexline->getCurHeadColor());
        }
    } else {
        pTexline->updateCurHeadColor();
        pTexline->updateCurPlaceColor();
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_SCALE) != 0) {
        if (!moveParticleScale(pParticle, 0.0f)) {
            return false;
        }
    }
    return moveParticleLineOfs(pTexline, static_cast<rEffectList::EFL_PARTICLE_TEXLINE*>(mpParticleParam)->getParam());
}

__attribute__((weak)) bool cParticleGeneratorTexline::setTexlineVertexParamExt(cTexline* pTexline, nPrim::Vertex* pVertex, s32 Transparency, u32 VertexNum) {
    DDON_STUB("cParticleGeneratorTexline::setTexlineVertexParamExt")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorTexline::setTexlineVertexParam(cTexline* pTexline, nPrim::Vertex* pVertex, s32 Transparency) {
    DDON_STUB("cParticleGeneratorTexline::setTexlineVertexParam")
    return {};
}

void cParticleGeneratorTexline::setTexlineVertexPattern(cTexline* pTexline, nPrim::Vertex* pVertex, u32 VertexNum) {
    rEffectAnim::SEQ_PAT* pSeqPat = pTexline->getSeqPat(mpResourceInfo->getAnim(), mTimeInterpolationRate);
    u32 animFlag = pTexline->getAnim()->getAnimFlag();
    f32 u0, v0, u1, v1;
    if ((animFlag & rEffectAnim::ANIM_FLAG_ROT) != 0) {
        u0 = pSeqPat->U0;
        v0 = v1 = pSeqPat->V1;
        u1 = pSeqPat->U1;
        if ((animFlag & rEffectAnim::ANIM_FLAG_HFLIP) != 0) {
            f32 t0 = u0;
            u0 = u1;
            u1 = t0;
        }
    } else {
        u0 = u1 = pSeqPat->U0;
        v0 = pSeqPat->V0;
        v1 = pSeqPat->V1;
        if ((animFlag & rEffectAnim::ANIM_FLAG_VFLIP) != 0) {
            f32 t1 = v0;
            v0 = v1;
            v1 = t1;
        }
    }
    f32 coef = 1.0f / static_cast<f32>(VertexNum);
    f32 rate = coef;
    u32 max = VertexNum - 1;
    for (u32 ctr = 1; ctr < max; ctr++) {
        pVertex[ctr].tex_coord = nPrim::TexCoord(u0 + (u1 - u0) * rate, v0 + (v1 - v0) * rate);
        rate += coef;
    }
    pVertex[0].tex_coord = nPrim::TexCoord(u0, v0);
    pVertex[max].tex_coord = nPrim::TexCoord(u1, v1);
}

const MtDTI& cParticleGeneratorTexline::getDTI() const {
    return cParticleGeneratorTexline::DTI;
}

