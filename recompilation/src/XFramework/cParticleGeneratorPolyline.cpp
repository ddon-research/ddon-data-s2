// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorPolyline.h"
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
#include "sGpuParticle.h"
#include "sPrimitive.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using f32 = float;
using u32 = unsigned int;
namespace nEffect { f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, f32 Rate); }
using u32 = unsigned int;
namespace nEffect { MtColor calcKeyframeColor(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32 Rate); }

MtObject* cParticleGeneratorPolyline::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorPolyline;
}

void* cParticleGeneratorPolyline::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorPolyline::DTI)->memAlloc(sz, align, cParticleGeneratorPolyline::DTI.mID);
}

cParticleGeneratorPolyline::cParticleGeneratorPolyline() {
}

cParticleGeneratorPolyline::~cParticleGeneratorPolyline() {
}

bool cParticleGeneratorPolyline::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        rEffectList::EFL_PARTICLE_POLYLINE* pPolylineParam = static_cast<rEffectList::EFL_PARTICLE_POLYLINE*>(mpParticleParam);
        u32 size = getLineParticlePosSize((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pPolylineParam) + 368)) >> 8) & 255u, pPolylineParam->LineType, pPolylineParam->ClothType);
        if (pPolylineParam->TexScrollParamOffset != 0) {
            return constructParticleMapping(224u, size + 32u);
        } else {
            return constructParticleMapping(224u, size);
        }
    } else {
        return false;
    }
}

void cParticleGeneratorPolyline::initParam() {
    cParticleGenerator::initParam();
    rEffectList::EFL_PARTICLE_POLYLINE* pPolylineParam = static_cast<rEffectList::EFL_PARTICLE_POLYLINE*>(mpParticleParam);
    u32 lineType = pPolylineParam->LineType;
    if (lineType == rEffectList::LINE_TYPE_FIX) {
        initParticleRotParam(pPolylineParam->getLineFixParam());
    } else if (lineType == rEffectList::LINE_TYPE_LENGTH || lineType == rEffectList::LINE_TYPE_ZIGZAG) {
        initParticleRotParam(pPolylineParam->getLineLengthParam());
    } else if (lineType == rEffectList::LINE_TYPE_CLOTH) {
        u32 clothType = pPolylineParam->ClothType;
        if (clothType == rEffectList::CLOTH_TYPE_CHAIN) {
            initParticleRotParam(pPolylineParam->getClothChainParam());
            mClothChainFlag = 1;
        } else if (clothType == rEffectList::CLOTH_TYPE_CURVE || clothType == rEffectList::CLOTH_TYPE_ZIGZAG) {
            initParticleRotParam(pPolylineParam->getClothCurveParam());
        }
    }
    if (mParticleType == rEffectList::PARTICLE_TYPE_POLYLINE) {
        if (mpResourceInfo->getAnim() != nullptr) {
            if (initCullingParam()) {
                mDrawType = mpParticleParam->GpuParticleType != 0 ? DRAW_TYPE_CULLING_GPU_POLYLINE : DRAW_TYPE_CULLING_POLYLINE;
            } else {
                mDrawType = mpParticleParam->GpuParticleType != 0 ? DRAW_TYPE_GPU_POLYLINE : DRAW_TYPE_POLYLINE;
            }
        } else {
            if (initCullingParam()) {
                mDrawType = DRAW_TYPE_CULLING_REPEAT_POLYLINE;
            } else {
                mDrawType = DRAW_TYPE_REPEAT_POLYLINE;
            }
            mPatRotFlag = (pPolylineParam->AnimFlag & rEffectAnim::ANIM_FLAG_ROT) != 0;
        }
    } else {
        if (mpResourceInfo->getAnim() != nullptr) {
            if (initCullingParam()) {
                mDrawType = DRAW_TYPE_CULLING_CLOTH_POLYLINE;
            } else {
                mDrawType = DRAW_TYPE_CLOTH_POLYLINE;
            }
        } else {
            if (initCullingParam()) {
                mDrawType = DRAW_TYPE_CULLING_CLOTH_REPEAT_POLYLINE;
            } else {
                mDrawType = DRAW_TYPE_CLOTH_REPEAT_POLYLINE;
            }
            mPatRotFlag = (pPolylineParam->AnimFlag & rEffectAnim::ANIM_FLAG_ROT) != 0;
        }
    }
    const u32 t0 = pPolylineParam->ColorPlaceType;
    rEffectList::EFL_PARTICLE_DRAW_COMMON* pParam = static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam);
    mColorFlag = pParam->ColorFlag;
    mColor[0] = pParam->Color[0];
    mColor[1] = pParam->Color[1];
    mpOrgColor = pParam->Color;
    if (t0 != 0) {
        mPlaceColor[0] = pPolylineParam->PlaceColor[0];
        mPlaceColor[1] = pPolylineParam->PlaceColor[1];
        mpOrgPlaceColor = pPolylineParam->PlaceColor;
    }
}

bool cParticleGeneratorPolyline::allocMemory() {
    rEffectList::EFL_PARTICLE_POLYLINE* pPolylineParam = static_cast<rEffectList::EFL_PARTICLE_POLYLINE*>(mpParticleParam);
    u32 lineOfsNum = pPolylineParam->LineOfsNum;
    u32 originalBuffSize = 0;
    u32 drawBuffSize = 0;
    u32 vertexNum = lineOfsNum;
    if (pPolylineParam->LineDivideNum != 0) {
        drawBuffSize = lineOfsNum * 16;
        vertexNum = lineOfsNum + (lineOfsNum - 1) * pPolylineParam->LineDivideNum;
    }
    if (pPolylineParam->GpuParticleType != 0) {
        mpContext = sGpuParticle::getInstance()->createContextPolyline(mParticleNum * vertexNum);
        if (mpContext == nullptr) {
            mpOwner->mStatus |= uBaseEffect::STATUS_GPU_MALLOC_ERROR;
            return false;
        }
        drawBuffSize += vertexNum * 32;
    } else {
        drawBuffSize += vertexNum * 64;
    }
    if (!mpOwner->updateDrawBuffSize(drawBuffSize)) {
        return false;
    }
    if (pPolylineParam->ClothType != 4 && lineOfsNum != 0) {
        originalBuffSize = ((cClothVertex::getParamBuffSize(pPolylineParam->ClothType, lineOfsNum) + 24) * mParticleNum + 15) & ~15u;
    }
    if (!initParticleMoveParam(originalBuffSize)) {
        return false;
    }
    setClothVertexBuff(pPolylineParam->ClothType, lineOfsNum, originalBuffSize, mAllocBuffSize - originalBuffSize);
    return true;
}

void cParticleGeneratorPolyline::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleLineWorldOffsetLoop(Offset);
}

void cParticleGeneratorPolyline::updateConst() {
    cParticleGenerator::updateConst();
    updateConstParticleLinePosLoop(static_cast<rEffectList::EFL_PARTICLE_POLYLINE*>(mpParticleParam) + 1);
}

void cParticleGeneratorPolyline::update() {
    if (mpMoveTopParticle != nullptr && (mStatus & MAN_STATUS_PARTICLE_MOVE) != 0) {
        if (mParticleType == rEffectList::PARTICLE_TYPE_CLOTH_POLYLINE) {
            rEffectList::EFL_PARTICLE_POLYLINE* pPolylineParam = static_cast<rEffectList::EFL_PARTICLE_POLYLINE*>(mpParticleParam);
            switch (pPolylineParam->ClothType) {
            case rEffectList::CLOTH_TYPE_CHAIN:
                updateParticleLineClothChainLoop(pPolylineParam->getClothChainParam());
                break;
            case rEffectList::CLOTH_TYPE_CURVE:
                updateParticleLineClothCurveLoop(pPolylineParam->getClothCurveParam());
                break;
            case rEffectList::CLOTH_TYPE_ZIGZAG:
                updateParticleLineClothZigzagLoop(pPolylineParam->getClothZigzagParam());
                break;
            case rEffectList::CLOTH_TYPE_STRAIGHT:
                updateParticleLineClothStraightLoop();
                break;
            }
        }
    }
}

void cParticleGeneratorPolyline::draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    switch (mDrawType) {
        case 1:
        {
            drawParticlePolylineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 12:
        {
            drawParticleRepeatPolylineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 15:
        {
            drawParticleClothPolylineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 19:
        {
            drawParticleClothRepeatPolylineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 24:
        {
            drawParticleGpuPolylineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 26:
        {
            drawParticleCullingPolylineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 36:
        {
            drawParticleCullingRepeatPolylineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 39:
        {
            drawParticleCullingClothPolylineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 43:
        {
            drawParticleCullingClothRepeatPolylineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 48:
        {
            drawParticleCullingGpuPolylineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        default:
        {
            break;
        }
    }
}

void cParticleGeneratorPolyline::drawParticlePolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    if (pDrawBuff == nullptr) {
        return;
    }
    nPrim::Vertex* pVertex = reinterpret_cast<nPrim::Vertex*>(pDrawBuff);
    cPrim* pPrim = sPrimitive::getInstance()->getCPrim(pDraw, getDrawPass(), mpOwner);
    s32 otDepth = setPrimEnv(pDraw, pPrim);
    u32 skipMask = getLODSkipMask(pDraw);
    setTexture(pPrim);
    s32 zOfs = mpParticleParam->Zofs;
    u32 divNum = static_cast<rEffectList::EFL_PARTICLE_POLYLINE*>(mpParticleParam)->LineDivideNum;
    cPolyline* pPolyline = static_cast<cPolyline*>(getMoveTopParticle()->skip(skipMask));
    cParticle* pNext;
    nPrim::Rect rect(0);
    if (divNum != 0) {
        if ((mParticleOptionFlag & rEffectList::PARTICLE_OPTION_FLAG_EXT_LINE_POS) != 0) {
            while (pPolyline != nullptr) {
                pNext = pPolyline->prefetchNext4(skipMask);
                u32 vertexNum = setVertexPosDivExt(pPolyline, pVertex, pPolyline->getLineOfsNum(), divNum);
                if (vertexNum != 0) {
                    if (setPolylineVertexParamExt(pPolyline, pVertex, rect, Transparency, vertexNum)) {
                        pPrim->drawPolyLineGT(pVertex, vertexNum, rect, pPolyline->getMaterial(), zOfs, otDepth, pPolyline->getVolumeBlendRate());
                    }
                }
                pPolyline = static_cast<cPolyline*>(pNext);
            }
        } else {
            while (pPolyline != nullptr) {
                pNext = pPolyline->prefetchNext4(skipMask);
                u32 vertexNum = setVertexPosDiv(pPolyline, pVertex, pPolyline->getLineOfsNum(), divNum);
                if (vertexNum != 0) {
                    if (setPolylineVertexParamExt(pPolyline, pVertex, rect, Transparency, vertexNum)) {
                        pPrim->drawPolyLineGT(pVertex, vertexNum, rect, pPolyline->getMaterial(), zOfs, otDepth, pPolyline->getVolumeBlendRate());
                    }
                }
                pPolyline = static_cast<cPolyline*>(pNext);
            }
        }
    } else {
        if ((mParticleOptionFlag & rEffectList::PARTICLE_OPTION_FLAG_EXT_LINE_POS) != 0) {
            while (pPolyline != nullptr) {
                pNext = pPolyline->prefetchNext4(skipMask);
                u32 vertexNum = setVertexPosExt(pPolyline, pVertex, pPolyline->getLineOfsNum());
                if (vertexNum != 0) {
                    if (setPolylineVertexParamExt(pPolyline, pVertex, rect, Transparency, vertexNum)) {
                        pPrim->drawPolyLineGT(pVertex, vertexNum, rect, pPolyline->getMaterial(), zOfs, otDepth, pPolyline->getVolumeBlendRate());
                    }
                }
                pPolyline = static_cast<cPolyline*>(pNext);
            }
        } else {
            while (pPolyline != nullptr) {
                pNext = pPolyline->prefetchNext4(skipMask);
                setVertexPos(pPolyline, pVertex, pPolyline->getLineOfsNum());
                if (setPolylineVertexParam(pPolyline, pVertex, rect, Transparency)) {
                    pPrim->drawPolyLineGT(pVertex, pPolyline->getLineOfsNum(), rect, pPolyline->getMaterial(), zOfs, otDepth, pPolyline->getVolumeBlendRate());
                }
                pPolyline = static_cast<cPolyline*>(pNext);
            }
        }
    }
}

void cParticleGeneratorPolyline::drawParticleRepeatPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    if (pDrawBuff == nullptr) {
        return;
    }
    nPrim::Vertex* pVertex = reinterpret_cast<nPrim::Vertex*>(pDrawBuff);
    cPrim* pPrim = sPrimitive::getInstance()->getCPrim(pDraw, getDrawPass(), mpOwner);
    s32 otDepth = setPrimEnv(pDraw, pPrim);
    u32 skipMask = getLODSkipMask(pDraw);
    setTexture(pPrim);
    s32 zOfs = mpParticleParam->Zofs;
    u32 divNum = static_cast<rEffectList::EFL_PARTICLE_POLYLINE*>(mpParticleParam)->LineDivideNum;
    cPolyline* pPolyline = static_cast<cPolyline*>(getMoveTopParticle()->skip(skipMask));
    cParticle* pNext;
    if (divNum != 0) {
        while (pPolyline != nullptr) {
            pNext = pPolyline->prefetchNext4(skipMask);
            u32 vertexNum = setVertexPosDivExt(pPolyline, pVertex, pPolyline->getLineOfsNum(), divNum);
            if (vertexNum != 0) {
                if (setPolylineVertexParamRepeat(pPolyline, pVertex, Transparency, vertexNum)) {
                    pPrim->drawPolyLineGT(pVertex, vertexNum, pPolyline->getMaterial(), zOfs, otDepth, pPolyline->getVolumeBlendRate(), 0.0f);
                }
            }
            pPolyline = static_cast<cPolyline*>(pNext);
        }
    } else {
        while (pPolyline != nullptr) {
            pNext = pPolyline->prefetchNext4(skipMask);
            u32 vertexNum = setVertexPosExt(pPolyline, pVertex, pPolyline->getLineOfsNum());
            if (vertexNum != 0) {
                if (setPolylineVertexParamRepeat(pPolyline, pVertex, Transparency, vertexNum)) {
                    pPrim->drawPolyLineGT(pVertex, vertexNum, pPolyline->getMaterial(), zOfs, otDepth, pPolyline->getVolumeBlendRate(), 0.0f);
                }
            }
            pPolyline = static_cast<cPolyline*>(pNext);
        }
    }
}

void cParticleGeneratorPolyline::drawParticleClothPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    if (pDrawBuff == nullptr) {
        return;
    }
    nPrim::Vertex* pVertex = reinterpret_cast<nPrim::Vertex*>(pDrawBuff);
    cPrim* pPrim = sPrimitive::getInstance()->getCPrim(pDraw, getDrawPass(), mpOwner);
    s32 otDepth = setPrimEnv(pDraw, pPrim);
    u32 skipMask = getLODSkipMask(pDraw);
    setTexture(pPrim);
    s32 zOfs = mpParticleParam->Zofs;
    u32 divNum = static_cast<rEffectList::EFL_PARTICLE_POLYLINE*>(mpParticleParam)->LineDivideNum;
    cPolyline* pPolyline = static_cast<cPolyline*>(getMoveTopParticle()->skip(skipMask));
    cParticle* pNext;
    nPrim::Rect rect(0);
    if (divNum != 0) {
        while (pPolyline != nullptr) {
            pNext = pPolyline->prefetchNext4(skipMask);
            u32 vertexNum = setVertexClothPosDiv(pPolyline, pVertex, pPolyline->getLineOfsNum(), divNum);
            if (vertexNum != 0) {
                if (setPolylineVertexParamExt(pPolyline, pVertex, rect, Transparency, vertexNum)) {
                    pPrim->drawPolyLineGT(pVertex, vertexNum, rect, pPolyline->getMaterial(), zOfs, otDepth, pPolyline->getVolumeBlendRate());
                }
            }
            pPolyline = static_cast<cPolyline*>(pNext);
        }
    } else {
        while (pPolyline != nullptr) {
            pNext = pPolyline->prefetchNext4(skipMask);
            setVertexClothPos(pPolyline, pVertex, pPolyline->getLineOfsNum());
            if (setPolylineVertexParam(pPolyline, pVertex, rect, Transparency)) {
                pPrim->drawPolyLineGT(pVertex, pPolyline->getLineOfsNum(), rect, pPolyline->getMaterial(), zOfs, otDepth, pPolyline->getVolumeBlendRate());
            }
            pPolyline = static_cast<cPolyline*>(pNext);
        }
    }
}

void cParticleGeneratorPolyline::drawParticleClothRepeatPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    if (pDrawBuff == nullptr) {
        return;
    }
    nPrim::Vertex* pVertex = reinterpret_cast<nPrim::Vertex*>(pDrawBuff);
    cPrim* pPrim = sPrimitive::getInstance()->getCPrim(pDraw, getDrawPass(), mpOwner);
    s32 otDepth = setPrimEnv(pDraw, pPrim);
    u32 skipMask = getLODSkipMask(pDraw);
    setTexture(pPrim);
    s32 zOfs = mpParticleParam->Zofs;
    u32 divNum = static_cast<rEffectList::EFL_PARTICLE_POLYLINE*>(mpParticleParam)->LineDivideNum;
    cPolyline* pPolyline = static_cast<cPolyline*>(getMoveTopParticle()->skip(skipMask));
    cParticle* pNext;
    if (divNum != 0) {
        while (pPolyline != nullptr) {
            pNext = pPolyline->prefetchNext4(skipMask);
            u32 vertexNum = setVertexClothPosDiv(pPolyline, pVertex, pPolyline->getLineOfsNum(), divNum);
            if (vertexNum != 0) {
                if (setPolylineVertexParamRepeat(pPolyline, pVertex, Transparency, vertexNum)) {
                    pPrim->drawPolyLineGT(pVertex, vertexNum, pPolyline->getMaterial(), zOfs, otDepth, pPolyline->getVolumeBlendRate(), 0.0f);
                }
            }
            pPolyline = static_cast<cPolyline*>(pNext);
        }
    } else {
        while (pPolyline != nullptr) {
            pNext = pPolyline->prefetchNext4(skipMask);
            setVertexClothPos(pPolyline, pVertex, pPolyline->getLineOfsNum());
            if (setPolylineVertexParamRepeat(pPolyline, pVertex, Transparency, pPolyline->getLineOfsNum())) {
                pPrim->drawPolyLineGT(pVertex, pPolyline->getLineOfsNum(), pPolyline->getMaterial(), zOfs, otDepth, pPolyline->getVolumeBlendRate(), 0.0f);
            }
            pPolyline = static_cast<cPolyline*>(pNext);
        }
    }
}

__attribute__((weak)) void cParticleGeneratorPolyline::drawParticleGpuPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPolyline::drawParticleGpuPolylineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolyline::drawParticleCullingPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPolyline::drawParticleCullingPolylineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolyline::drawParticleCullingRepeatPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPolyline::drawParticleCullingRepeatPolylineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolyline::drawParticleCullingClothPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPolyline::drawParticleCullingClothPolylineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolyline::drawParticleCullingClothRepeatPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPolyline::drawParticleCullingClothRepeatPolylineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolyline::drawParticleCullingGpuPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPolyline::drawParticleCullingGpuPolylineLoop")
    /* stub */
}

__attribute__((weak)) bool cParticleGeneratorPolyline::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorPolyline::initParticle")
    return {};
}

bool cParticleGeneratorPolyline::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch4();
        if (moveParticlePolyline(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
    if (getColorCorrectType() != 0) {
        for (cPolyline* pPolyline = static_cast<cPolyline*>(mpMoveTopParticle); pPolyline != nullptr; pPolyline = static_cast<cPolyline*>(pPolyline->getNext())) {
            mpOwner->correctColorIntensity(this, pPolyline->getCurColorPtr(), 2, pPolyline->getCurIntIntensityPtr());
        }
    }
    if (mParticleCullingOffset != 0 && mpMoveTopParticle != nullptr) {
        moveParticleCullingLoop();
    }
    return true;
}

bool cParticleGeneratorPolyline::moveParticlePolyline(cParticle* pParticle) {
    cPolyline* pPolyline = static_cast<cPolyline*>(pParticle);
    u32 particleFlag = pParticle->getFlag();
    if (pParticle->isAnimEnable()) {
        if (!moveParticleAnim(pParticle, pPolyline->getAnim(), pPolyline->getPatNoKeyframeRate())) {
            return false;
        }
        pPolyline->updatePatNoRate();
    } else if (pPolyline->isTexScroll()) {
        moveParticleTexScroll(pParticle, static_cast<rEffectList::EFL_PARTICLE_POLYLINE*>(mpParticleParam)->getTexScrollParam(), pPolyline->getTexScrollWorkOffset());
    }
    moveParticleIntensity(pParticle);
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_POLYLINE*>(mpParticleParam)->getKeyframeColorParam();
        pPolyline->setSrcHeadColor(::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pPolyline->getSrcHeadColorKeyframeRate()));
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_PLACE_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_POLYLINE*>(mpParticleParam)->getKeyframePlaceColorParam();
        pPolyline->setSrcPlaceColor(::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pPolyline->getSrcPlaceColorKeyframeRate()));
    }
    if ((particleFlag & cParticle::PTCL_FLAG_UPDATE_LIFE) != 0) {
        f32 lifeRate = getParticleLifeCommon(pParticle)->mLifeRate;
        pPolyline->setCurHeadColor(calcLifeColor(pPolyline->getSrcHeadColor(), lifeRate));
        if (pPolyline->isColorPlace()) {
            pPolyline->setCurPlaceColor(calcLifeColor(pPolyline->getSrcPlaceColor(), lifeRate));
        } else {
            pPolyline->setCurPlaceColor(pPolyline->getCurHeadColor());
        }
    } else {
        pPolyline->updateCurHeadColor();
        pPolyline->updateCurPlaceColor();
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_SCALE) != 0) {
        if (!moveParticleScale(pParticle, 0.0f)) {
            return false;
        }
    }
    f32 scale = pParticle->getCurScale() * mParticleScale;
    f32 size = pPolyline->getSrcHeadSize();
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_HEAD_SIZE) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_POLYLINE*>(mpParticleParam)->getKeyframeHeadSizeParam();
        size = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pPolyline->getSrcHeadSizeAdd());
        if (size < 0.0f) {
            size = 0.0f;
        }
        pPolyline->setSrcHeadSize(size);
    } else if ((pParticle->getStatus() & cParticle::PTCL_STATUS_CALC_HEAD_SIZE) != 0) {
        size += pPolyline->getSrcHeadSizeAdd();
        if (size <= 0.0f) {
            return false;
        }
        pPolyline->setSrcHeadSize(size);
    }
    pPolyline->setCurHeadSize(scale * size);
    if (pPolyline->isSizePlace()) {
        size = pPolyline->getSrcPlaceSize();
        if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_PLACE_SIZE) != 0) {
            nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_POLYLINE*>(mpParticleParam)->getKeyframePlaceSizeParam();
            size = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pPolyline->getSrcPlaceSizeAdd());
            if (size < 0.0f) {
                size = 0.0f;
            }
            pPolyline->setSrcPlaceSize(size);
        } else if ((pParticle->getStatus() & cParticle::PTCL_STATUS_CALC_PLACE_SIZE) != 0) {
            size += pPolyline->getSrcPlaceSizeAdd();
            if (size <= 0.0f) {
                return false;
            }
            pPolyline->setSrcPlaceSize(size);
        }
        pPolyline->setCurPlaceSize(scale * size);
    } else {
        pPolyline->setCurPlaceSize(pPolyline->getCurHeadSize());
    }
    return moveParticleLineOfs(pPolyline, static_cast<rEffectList::EFL_PARTICLE_POLYLINE*>(mpParticleParam)->getParam());
}

__attribute__((weak)) bool cParticleGeneratorPolyline::setPolylineVertexParamExt(cPolyline* pPolyline, nPrim::Vertex* pVertex, nPrim::Rect& Rect, s32 Transparency, u32 VertexNum) {
    DDON_STUB("cParticleGeneratorPolyline::setPolylineVertexParamExt")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorPolyline::setPolylineVertexParam(cPolyline* pPolyline, nPrim::Vertex* pVertex, nPrim::Rect& Rect, s32 Transparency) {
    DDON_STUB("cParticleGeneratorPolyline::setPolylineVertexParam")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorPolyline::setPolylineVertexParamRepeat(cPolyline* pPolyline, nPrim::Vertex* pVertex, s32 Transparency, u32 VertexNum) {
    DDON_STUB("cParticleGeneratorPolyline::setPolylineVertexParamRepeat")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorPolyline::setPolylineVertexParamExt(cPolyline* pPolyline, sGpuParticle::Particle* pVertex, nPrim::Rect& Rect, s32 Transparency, u32 VertexNum) {
    DDON_STUB("cParticleGeneratorPolyline::setPolylineVertexParamExt")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorPolyline::setPolylineVertexParam(cPolyline* pPolyline, sGpuParticle::Particle* pVertex, nPrim::Rect& Rect, s32 Transparency) {
    DDON_STUB("cParticleGeneratorPolyline::setPolylineVertexParam")
    return {};
}

MtObject* cParticleGeneratorLitePolyline::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorLitePolyline;
}

void* cParticleGeneratorLitePolyline::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorLitePolyline::DTI)->memAlloc(sz, align, cParticleGeneratorLitePolyline::DTI.mID);
}

cParticleGeneratorLitePolyline::cParticleGeneratorLitePolyline() {
}

cParticleGeneratorLitePolyline::~cParticleGeneratorLitePolyline() {
}

bool cParticleGeneratorLitePolyline::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        rEffectList::EFL_PARTICLE_POLYLINE* pPolylineParam = static_cast<rEffectList::EFL_PARTICLE_POLYLINE*>(mpParticleParam);
        return constructParticleMapping(224u, getLineParticlePosSize((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pPolylineParam) + 368)) >> 8) & 255u, pPolylineParam->LineType, pPolylineParam->ClothType));
    } else {
        return false;
    }
}

__attribute__((weak)) void cParticleGeneratorLitePolyline::initParam() {
    DDON_STUB("cParticleGeneratorLitePolyline::initParam")
    /* stub */
}

bool cParticleGeneratorLitePolyline::allocMemory() {
    if (mpOwner->updateDrawBuffSize(((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 368)) >> 2) & 0x3FC0u)) {
        return initParticleMoveParam(0u);
    } else {
        return false;
    }
}

void cParticleGeneratorLitePolyline::draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    if (mDrawType == 12) {
        drawParticleRepeatPolylineLoop(pDraw, Transparency, pDrawBuff);
    } else {
        if (mDrawType == 1) {
            drawParticlePolylineLoop(pDraw, Transparency, pDrawBuff);
        }
    }
}

bool cParticleGeneratorLitePolyline::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    if (!cParticleGenerator::initParticle(pParticle, Param)) {
        return false;
    }
    rEffectList::EFL_PARTICLE_POLYLINE* pPolylineParam = static_cast<rEffectList::EFL_PARTICLE_POLYLINE*>(mpParticleParam);
    cPolyline* pPolyline = static_cast<cPolyline*>(pParticle);
    pPolyline->initPolyline(pPolylineParam);
    cParticleAnimParam animParam;
    initParticleAnimParam(pParticle, animParam);
    if (pPolyline->initAnim(mpResourceInfo->getAnim(), animParam)) {
        f32 repeatCoef = pPolylineParam->PatRepeatCoef.calcRange(getParticleRandF());
        if (mPatRotFlag) {
            repeatCoef *= getTextureInvH() / getTextureInvW();
        } else {
            repeatCoef *= getTextureInvW() / getTextureInvH();
        }
        pPolyline->initPatRepeatCoef(repeatCoef);
    }
    pParticle->initMaterial(pPolylineParam->BlendState, animParam.mAnimFlag, mPrimAttribute);
    initParticleIntensity(pParticle);
    MtColor color = calcSrcColor();
    pPolyline->initSrcHeadColor(color);
    pPolyline->initHeadColor(calcLifeColor(color, Param.mLifeRate));
    if (pPolyline->isColorPlace()) {
        color = calcSrcPlaceColor();
        pPolyline->initSrcPlaceColor(color);
        pPolyline->initPlaceColor(calcLifeColor(color, Param.mLifeRate));
    } else {
        pPolyline->initSrcPlaceColor(color);
        pPolyline->initPlaceColor(pPolyline->getCurHeadColor());
    }
    f32 scale = initParticleScale(pParticle, 0.0f);
    scale *= mParticleScale;
    f32 size = pPolylineParam->HeadSize.calcRange(getParticleRandF());
    f32 sizeAdd = pPolylineParam->HeadSizeAdd.calcRange(getParticleRandF());
    if (sizeAdd != 0.0f) {
        pParticle->enableStatus(cParticle::PTCL_STATUS_CALC_HEAD_SIZE);
    }
    pPolyline->initSrcHeadSize(size, sizeAdd);
    pPolyline->initHeadSize(scale * size);
    pPolyline->initSrcPlaceSize(size, sizeAdd);
    pPolyline->initPlaceSize(scale * size);
    initParticleLineOfs(pPolyline, pPolylineParam->getParam(), Param);
    if (getColorCorrectType() != 0) {
        MtColor lcolor[2];
        lcolor[0] = pPolyline->getCurHeadColor();
        lcolor[1] = pPolyline->getCurPlaceColor();
        u32 intensity = pParticle->getCurIntIntensity();
        mpOwner->correctColorIntensity(this, lcolor, 2, &intensity);
        pPolyline->initHeadColor(lcolor[0]);
        pPolyline->initPlaceColor(lcolor[1]);
        pParticle->initIntIntensity(intensity);
    }
    setVolumeBlendRate(pParticle);
    return pParticle->isEnable();
}

bool cParticleGeneratorLitePolyline::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch4();
        if (moveParticleLitePolyline(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
    if (getColorCorrectType() != 0) {
        for (cPolyline* pPolyline = static_cast<cPolyline*>(mpMoveTopParticle); pPolyline != nullptr; pPolyline = static_cast<cPolyline*>(pPolyline->getNext())) {
            mpOwner->correctColorIntensity(this, pPolyline->getCurColorPtr(), 2, pPolyline->getCurIntIntensityPtr());
        }
    }
    return true;
}

bool cParticleGeneratorLitePolyline::moveParticleLitePolyline(cParticle* pParticle) {
    cPolyline* pPolyline = static_cast<cPolyline*>(pParticle);
    u32 particleFlag = pParticle->getFlag();
    if (pParticle->isAnimEnable()) {
        if (!moveParticleAnim(pParticle, pPolyline->getAnim(), pPolyline->getPatNoKeyframeRate())) {
            return false;
        }
        pPolyline->updatePatNoRate();
    }
    moveParticleIntensity(pParticle);
    if ((particleFlag & cParticle::PTCL_FLAG_UPDATE_LIFE) != 0) {
        f32 lifeRate = getParticleLifeCommon(pParticle)->mLifeRate;
        pPolyline->setCurHeadColor(calcLifeColor(pPolyline->getSrcHeadColor(), lifeRate));
        if (pPolyline->isColorPlace()) {
            pPolyline->setCurPlaceColor(calcLifeColor(pPolyline->getSrcPlaceColor(), lifeRate));
        } else {
            pPolyline->setCurPlaceColor(pPolyline->getCurHeadColor());
        }
    } else {
        pPolyline->updateCurHeadColor();
        pPolyline->updateCurPlaceColor();
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_SCALE) != 0) {
        if (!moveParticleScale(pParticle, 0.0f)) {
            return false;
        }
    }
    f32 scale = pParticle->getCurScale() * mParticleScale;
    f32 size = pPolyline->getSrcHeadSize();
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_CALC_HEAD_SIZE) != 0) {
        size += pPolyline->getSrcHeadSizeAdd();
        if (size <= 0.0f) {
            return false;
        }
        pPolyline->setSrcHeadSize(size);
    }
    pPolyline->setCurHeadSize(scale * size);
    pPolyline->setCurPlaceSize(pPolyline->getCurHeadSize());
    return moveParticleLineOfs(pPolyline, static_cast<rEffectList::EFL_PARTICLE_POLYLINE*>(mpParticleParam)->getParam());
}

const MtDTI& cParticleGeneratorPolyline::getDTI() const {
    return cParticleGeneratorPolyline::DTI;
}

const MtDTI& cParticleGeneratorLitePolyline::getDTI() const {
    return cParticleGeneratorLitePolyline::DTI;
}

inline cParticleGeneratorPolyline::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorPolyline::MyDTI cParticleGeneratorPolyline::DTI("cParticleGeneratorPolyline", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

inline cParticleGeneratorLitePolyline::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorLitePolyline::MyDTI cParticleGeneratorLitePolyline::DTI("cParticleGeneratorLitePolyline", &::cParticleGeneratorPolyline::DTI, 560ul, 0u, 0u);

