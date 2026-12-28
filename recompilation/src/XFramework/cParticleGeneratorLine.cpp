// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorLine.h"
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
#include "rEffectList.h"
#include "sGpuParticle.h"
#include "sPrimitive.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
namespace nEffect { MtColor calcKeyframeColor(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32 Rate); }

inline cParticleGeneratorLine::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorLine::MyDTI cParticleGeneratorLine::DTI("cParticleGeneratorLine", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorLine::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorLine;
}

void* cParticleGeneratorLine::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorLine::DTI)->memAlloc(sz, align, cParticleGeneratorLine::DTI.mID);
}

cParticleGeneratorLine::cParticleGeneratorLine() {
}

cParticleGeneratorLine::~cParticleGeneratorLine() {
}

bool cParticleGeneratorLine::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        rEffectList::EFL_PARTICLE_LINE* pLineParam = static_cast<rEffectList::EFL_PARTICLE_LINE*>(mpParticleParam);
        return constructParticleMapping(160u, getLineParticlePosSize(pLineParam->LineOfsNum, pLineParam->LineType, pLineParam->ClothType));
    } else {
        return false;
    }
}

void cParticleGeneratorLine::initParam() {
    cParticleGenerator::initParam();
    rEffectList::EFL_PARTICLE_LINE* pLineParam = static_cast<rEffectList::EFL_PARTICLE_LINE*>(mpParticleParam);
    u32 lineType = pLineParam->LineType;
    if (lineType == rEffectList::LINE_TYPE_FIX) {
        initParticleRotParam(pLineParam->getLineFixParam());
    } else if (lineType == rEffectList::LINE_TYPE_LENGTH || lineType == rEffectList::LINE_TYPE_ZIGZAG) {
        initParticleRotParam(pLineParam->getLineLengthParam());
    } else if (lineType == rEffectList::LINE_TYPE_CLOTH) {
        u32 clothType = pLineParam->ClothType;
        if (clothType == rEffectList::CLOTH_TYPE_CHAIN) {
            initParticleRotParam(pLineParam->getClothChainParam());
            mClothChainFlag = 1;
        } else if (clothType == rEffectList::CLOTH_TYPE_CURVE || clothType == rEffectList::CLOTH_TYPE_ZIGZAG) {
            initParticleRotParam(pLineParam->getClothCurveParam());
        }
    }
    if (mParticleType == rEffectList::PARTICLE_TYPE_LINE) {
        if (initCullingParam()) {
            mDrawType = mpParticleParam->GpuParticleType != 0 ? DRAW_TYPE_CULLING_GPU_LINE : DRAW_TYPE_CULLING_LINE;
        } else {
            mDrawType = mpParticleParam->GpuParticleType != 0 ? DRAW_TYPE_GPU_LINE : DRAW_TYPE_LINE;
        }
    } else {
        if (initCullingParam()) {
            mDrawType = DRAW_TYPE_CULLING_CLOTH_LINE;
        } else {
            mDrawType = DRAW_TYPE_CLOTH_LINE;
        }
    }
    const u32 t0 = pLineParam->ColorPlaceType;
    rEffectList::EFL_PARTICLE_DRAW_COMMON* pParam = static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam);
    mColorFlag = pParam->ColorFlag;
    mColor[0] = pParam->Color[0];
    mColor[1] = pParam->Color[1];
    mpOrgColor = pParam->Color;
    if (t0 != 0) {
        mPlaceColor[0] = pLineParam->PlaceColor[0];
        mPlaceColor[1] = pLineParam->PlaceColor[1];
        mpOrgPlaceColor = pLineParam->PlaceColor;
    }
}

bool cParticleGeneratorLine::allocMemory() {
    rEffectList::EFL_PARTICLE_LINE* pLineParam = static_cast<rEffectList::EFL_PARTICLE_LINE*>(mpParticleParam);
    u32 lineOfsNum = pLineParam->LineOfsNum;
    u32 originalBuffSize = 0;
    u32 drawBuffSize = 0;
    u32 vertexNum = lineOfsNum;
    if (pLineParam->LineDivideNum != 0) {
        drawBuffSize = lineOfsNum * 16;
        vertexNum = lineOfsNum + (lineOfsNum - 1) * pLineParam->LineDivideNum;
    }
    if (pLineParam->GpuParticleType != 0) {
        mpContext = sGpuParticle::getInstance()->createContextLine(mParticleNum * vertexNum);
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
    if (pLineParam->ClothType != 4 && lineOfsNum != 0) {
        originalBuffSize = ((cClothVertex::getParamBuffSize(pLineParam->ClothType, lineOfsNum) + 24) * mParticleNum + 15) & ~15u;
    }
    if (!initParticleMoveParam(originalBuffSize)) {
        return false;
    }
    setClothVertexBuff(pLineParam->ClothType, lineOfsNum, originalBuffSize, mAllocBuffSize - originalBuffSize);
    return true;
}

void cParticleGeneratorLine::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleLineWorldOffsetLoop(Offset);
}

void cParticleGeneratorLine::updateConst() {
    cParticleGenerator::updateConst();
    updateConstParticleLinePosLoop(static_cast<rEffectList::EFL_PARTICLE_LINE*>(mpParticleParam) + 1);
}

void cParticleGeneratorLine::update() {
    if (mpMoveTopParticle != nullptr && (mStatus & MAN_STATUS_PARTICLE_MOVE) != 0) {
        if (mParticleType == rEffectList::PARTICLE_TYPE_CLOTH_LINE) {
            rEffectList::EFL_PARTICLE_LINE* pLineParam = static_cast<rEffectList::EFL_PARTICLE_LINE*>(mpParticleParam);
            switch (pLineParam->ClothType) {
            case rEffectList::CLOTH_TYPE_CHAIN:
                updateParticleLineClothChainLoop(pLineParam->getClothChainParam());
                break;
            case rEffectList::CLOTH_TYPE_CURVE:
                updateParticleLineClothCurveLoop(pLineParam->getClothCurveParam());
                break;
            case rEffectList::CLOTH_TYPE_ZIGZAG:
                updateParticleLineClothZigzagLoop(pLineParam->getClothZigzagParam());
                break;
            case rEffectList::CLOTH_TYPE_STRAIGHT:
                updateParticleLineClothStraightLoop();
                break;
            }
        }
    }
}

void cParticleGeneratorLine::draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    switch (mDrawType) {
        case 4:
        {
            drawParticleLineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 17:
        {
            drawParticleClothLineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 22:
        {
            drawParticleGpuLineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 29:
        {
            drawParticleCullingLineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 41:
        {
            drawParticleCullingClothLineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        case 46:
        {
            drawParticleCullingGpuLineLoop(pDraw, Transparency, pDrawBuff);
            break;
        }
        default:
        {
            break;
        }
    }
}

void cParticleGeneratorLine::drawParticleLineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    if (pDrawBuff == nullptr) {
        return;
    }
    nPrim::Vertex* pVertex = reinterpret_cast<nPrim::Vertex*>(pDrawBuff);
    cPrim* pPrim = sPrimitive::getInstance()->getCPrim(pDraw, getDrawPass(), mpOwner);
    s32 otDepth = setPrimEnv(pDraw, pPrim);
    u32 skipMask = getLODSkipMask(pDraw);
    setTexture(pPrim);
    s32 zOfs = mpParticleParam->Zofs;
    u32 divNum = static_cast<rEffectList::EFL_PARTICLE_LINE*>(mpParticleParam)->LineDivideNum;
    cLine* pLine = static_cast<cLine*>(mpMoveTopParticle->skip(skipMask));
    cParticle* pNext;
    if (divNum != 0) {
        u32 vertexNum;
        if ((mParticleOptionFlag & rEffectList::PARTICLE_OPTION_FLAG_EXT_LINE_POS) != 0) {
            while (pLine != nullptr) {
                pNext = pLine->prefetchNext4(skipMask);
                vertexNum = setVertexPosDivExt(pLine, pVertex, pLine->getLineOfsNum(), divNum);
                if (vertexNum != 0) {
                    if (setLineVertexParamExt(pLine, pVertex, Transparency, vertexNum)) {
                        pPrim->drawLineStripG(pVertex, vertexNum, pLine->getMaterial(), zOfs, otDepth, pLine->getVolumeBlendRate());
                    }
                }
                pLine = static_cast<cLine*>(pNext);
            }
        } else {
            while (pLine != nullptr) {
                pNext = pLine->prefetchNext4(skipMask);
                vertexNum = setVertexPosDiv(pLine, pVertex, pLine->getLineOfsNum(), divNum);
                if (vertexNum != 0) {
                    if (setLineVertexParamExt(pLine, pVertex, Transparency, vertexNum)) {
                        pPrim->drawLineStripG(pVertex, vertexNum, pLine->getMaterial(), zOfs, otDepth, pLine->getVolumeBlendRate());
                    }
                }
                pLine = static_cast<cLine*>(pNext);
            }
        }
    } else {
        if ((mParticleOptionFlag & rEffectList::PARTICLE_OPTION_FLAG_EXT_LINE_POS) != 0) {
            u32 vertexNum;
            while (pLine != nullptr) {
                pNext = pLine->prefetchNext4(skipMask);
                vertexNum = setVertexPosExt(pLine, pVertex, pLine->getLineOfsNum());
                if (vertexNum != 0) {
                    if (setLineVertexParamExt(pLine, pVertex, Transparency, vertexNum)) {
                        pPrim->drawLineStripG(pVertex, vertexNum, pLine->getMaterial(), zOfs, otDepth, pLine->getVolumeBlendRate());
                    }
                }
                pLine = static_cast<cLine*>(pNext);
            }
        } else {
            while (pLine != nullptr) {
                pNext = pLine->prefetchNext4(skipMask);
                setVertexPos(pLine, pVertex, pLine->getLineOfsNum());
                if (setLineVertexParam(pLine, pVertex, Transparency)) {
                    pPrim->drawLineStripG(pVertex, pLine->getLineOfsNum(), pLine->getMaterial(), zOfs, otDepth, pLine->getVolumeBlendRate());
                }
                pLine = static_cast<cLine*>(pNext);
            }
        }
    }
}

void cParticleGeneratorLine::drawParticleClothLineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    if (pDrawBuff == nullptr) {
        return;
    }
    
    nPrim::Vertex* pVertex = reinterpret_cast<nPrim::Vertex*>(pDrawBuff);
    cPrim* pPrim = sPrimitive::getInstance()->getCPrim(pDraw, getDrawPass(), mpOwner);
    s32 otDepth = setPrimEnv(pDraw, pPrim);
    u32 skipMask = getLODSkipMask(pDraw);
    
    setTexture(pPrim);
    
    s32 zOfs = mpParticleParam->Zofs;
    u32 divNum = static_cast<rEffectList::EFL_PARTICLE_LINE*>(mpParticleParam)->LineDivideNum;
    cLine* pLine = static_cast<cLine*>(mpMoveTopParticle->skip(skipMask));
    cParticle* pNext;
    
    if (divNum != 0) {
        while (pLine != nullptr) {
            pNext = pLine->prefetchNext4(skipMask);
            u32 vertexNum = setVertexClothPosDiv(pLine, pVertex, pLine->getLineOfsNum(), divNum);
            if (vertexNum != 0) {
                if (setLineVertexParamExt(pLine, pVertex, Transparency, vertexNum)) {
                    pPrim->drawLineStripG(pVertex, vertexNum, pLine->getMaterial(), zOfs, otDepth, pLine->getVolumeBlendRate());
                }
            }
            pLine = static_cast<cLine*>(pNext);
        }
    } else {
        while (pLine != nullptr) {
            pNext = pLine->prefetchNext4(skipMask);
            setVertexClothPos(pLine, pVertex, pLine->getLineOfsNum());
            if (setLineVertexParam(pLine, pVertex, Transparency)) {
                pPrim->drawLineStripG(pVertex, pLine->getLineOfsNum(), pLine->getMaterial(), zOfs, otDepth, pLine->getVolumeBlendRate());
            }
            pLine = static_cast<cLine*>(pNext);
        }
    }
}

__attribute__((weak)) void cParticleGeneratorLine::drawParticleGpuLineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorLine::drawParticleGpuLineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorLine::drawParticleCullingLineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorLine::drawParticleCullingLineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorLine::drawParticleCullingClothLineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorLine::drawParticleCullingClothLineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorLine::drawParticleCullingGpuLineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorLine::drawParticleCullingGpuLineLoop")
    /* stub */
}

bool cParticleGeneratorLine::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    if (!cParticleGenerator::initParticle(pParticle, Param)) {
        return false;
    }
    rEffectList::EFL_PARTICLE_LINE* pLineParam = static_cast<rEffectList::EFL_PARTICLE_LINE*>(mpParticleParam);
    cLine* pLine = static_cast<cLine*>(pParticle);
    nEffect::KEYFRAME_INDEX* pIndex;
    pLine->initLine(pLineParam);
    pParticle->initMaterial(pLineParam->BlendState, 0, mPrimAttribute);
    initParticleIntensity(pParticle);
    pIndex = pLineParam->getKeyframeColorParam();
    MtColor color;
    if (pIndex != nullptr) {
        u32 keyframeRate = getParticleRandFix8();
        color = ::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate);
        if (pIndex->InitOnlyFlag == 0) {
            pParticle->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_COLOR);
        }
        pLine->initSrcHeadColorKeyframeRate(keyframeRate);
    } else {
        color = calcSrcColor();
    }
    pLine->initSrcHeadColor(color);
    pLine->initHeadColor(calcLifeColor(color, Param.mLifeRate));
    if (pLine->isColorPlace()) {
        pIndex = pLineParam->getKeyframePlaceColorParam();
        if (pIndex != nullptr) {
            u32 keyframeRate = getParticleRandFix8();
            color = ::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate);
            if (pIndex->InitOnlyFlag == 0) {
                pParticle->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_PLACE_COLOR);
            }
            pLine->initSrcPlaceColorKeyframeRate(keyframeRate);
        } else {
            color = calcSrcPlaceColor();
        }
        pLine->initSrcPlaceColor(color);
        pLine->initPlaceColor(calcLifeColor(color, Param.mLifeRate));
    } else {
        pLine->initSrcPlaceColor(color);
        pLine->initPlaceColor(pLine->getCurHeadColor());
    }
    initParticleScale(pParticle, 0.0f);
    initParticleLineOfs(pLine, pLineParam->getParam(), Param);
    if (mParticleCullingOffset != 0) {
        getParticleCulling(pParticle)->init(pLineParam->getCullingParam(), getWorldMatrix());
    }
    if (getColorCorrectType() != 0) {
        MtColor lcolor[2];
        lcolor[0] = pLine->getCurHeadColor();
        lcolor[1] = pLine->getCurPlaceColor();
        u32 intensity = pParticle->getCurIntIntensity();
        mpOwner->correctColorIntensity(this, lcolor, 2, &intensity);
        pLine->initHeadColor(lcolor[0]);
        pLine->initPlaceColor(lcolor[1]);
        pParticle->initIntIntensity(intensity);
    }
    setVolumeBlendRate(pParticle);
    return pParticle->isEnable();
}

bool cParticleGeneratorLine::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch4();
        if (moveParticleLine(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
    if (getColorCorrectType() != 0) {
        for (cLine* pLine = static_cast<cLine*>(mpMoveTopParticle); pLine != nullptr; pLine = static_cast<cLine*>(pLine->getNext())) {
            mpOwner->correctColorIntensity(this, pLine->getCurColorPtr(), 2, pLine->getCurIntIntensityPtr());
        }
    }
    if (mParticleCullingOffset != 0 && mpMoveTopParticle != nullptr) {
        moveParticleCullingLoop();
    }
    return true;
}

bool cParticleGeneratorLine::moveParticleLine(cParticle* pParticle) {
    cLine* pLine = static_cast<cLine*>(pParticle);
    u32 particleFlag = pParticle->getFlag();
    moveParticleIntensity(pParticle);
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->getKeyframeColorParam();
        pLine->setSrcHeadColor(::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pLine->getSrcHeadColorKeyframeRate()));
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_PLACE_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_LINE*>(mpParticleParam)->getKeyframePlaceColorParam();
        pLine->setSrcPlaceColor(::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pLine->getSrcPlaceColorKeyframeRate()));
    }
    if ((particleFlag & cParticle::PTCL_FLAG_UPDATE_LIFE) != 0) {
        f32 lifeRate = getParticleLifeCommon(pParticle)->mLifeRate;
        pLine->setCurHeadColor(calcLifeColor(pLine->getSrcHeadColor(), lifeRate));
        if (pLine->isColorPlace()) {
            pLine->setCurPlaceColor(calcLifeColor(pLine->getSrcPlaceColor(), lifeRate));
        } else {
            pLine->setCurPlaceColor(pLine->getCurHeadColor());
        }
    } else {
        pLine->updateCurHeadColor();
        pLine->updateCurPlaceColor();
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_SCALE) != 0) {
        if (!moveParticleScale(pParticle, 0.0f)) {
            return false;
        }
    }
    return moveParticleLineOfs(pLine, static_cast<rEffectList::EFL_PARTICLE_LINE*>(mpParticleParam)->getParam());
}

__attribute__((weak)) bool cParticleGeneratorLine::setLineVertexParamExt(cLine* pLine, nPrim::Vertex* pVertex, s32 Transparency, u32 VertexNum) {
    DDON_STUB("cParticleGeneratorLine::setLineVertexParamExt")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorLine::setLineVertexParam(cLine* pLine, nPrim::Vertex* pVertex, s32 Transparency) {
    DDON_STUB("cParticleGeneratorLine::setLineVertexParam")
    return {};
}

const MtDTI& cParticleGeneratorLine::getDTI() const {
    return cParticleGeneratorLine::DTI;
}

