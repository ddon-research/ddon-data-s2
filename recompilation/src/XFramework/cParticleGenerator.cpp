// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cParticleGenerator.h"
#include "../MT/MtCollision.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtSpline.h"
#include "cDraw.h"
#include "cEffect.h"
#include "cParticle.h"
#include "cParticleManager.h"
#include "cPrim.h"
#include "cPrimTexHandle.h"
#include "cUnit.h"
#include "nEffect.h"
#include "nPrim.h"
#include "rEffectAnim.h"
#include "rEffectList.h"
#include "rEffectStrip.h"
#include "sCollision.h"
#include "sEffect.h"
#include "sGpuParticle.h"
#include "sMain.h"
#include "sUnit.h"
#include "uBaseEffect.h"
#include "uEffect.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cParticleGenerator::getDTI() const {
    return cParticleGenerator::DTI;
}

cParticleGenerator::cParticleGenerator() {
    DDON_STUB("cParticleGenerator::cParticleGenerator")
    /* stub */
}

__attribute__((noinline)) cParticleGenerator::~cParticleGenerator() {
    DDON_STUB("cParticleGenerator::~cParticleGenerator")
    /* stub */
}

__attribute__((weak)) bool cParticleGenerator::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    DDON_STUB("cParticleGenerator::constructParam")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::setParticleBuff(u8* pBuff) {
    DDON_STUB("cParticleGenerator::setParticleBuff")
    return {};
}

__attribute__((weak)) void cParticleGenerator::initParam() {
    DDON_STUB("cParticleGenerator::initParam")
    /* stub */
}

void cParticleGenerator::resetParam() {
    // Approximate from the ELF
    this->cParticleManager::resetParam();
    if (((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 104)) >> 12) & 15u) <= 6u) {
        if (((102ul >> static_cast<unsigned long>((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 104)) >> 12) & 15u)) & 1ul) != 0) {
            mKeepHoldFlag = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpLifeParam) + 12);
        } else {
            mKeepHoldFlag = 1;
        }
    } else {
        mKeepHoldFlag = 1;
    }
    mPathInitFlag = 0;
    if (0.0f > mpGeneratorParam->SetFrameDist) {
        mSetFrameOfs = static_cast<float>(*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(mpGeneratorParam) + 82));
    } else {
        mSetFrameOfs = 0.0f;
    }
    if (0.0f > mpGeneratorParam->IntervalFrameDist) {
        mIntervalFrameOfs = static_cast<float>(*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(mpGeneratorParam) + 86));
    } else {
        mIntervalFrameOfs = 0.0f;
    }
}

__attribute__((weak)) void cParticleGenerator::restart() {
    DDON_STUB("cParticleGenerator::restart")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::finish(bool Mode) {
    DDON_STUB("cParticleGenerator::finish")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::setup() {
    DDON_STUB("cParticleGenerator::setup")
    /* stub */
}

u32 cParticleGenerator::getParticleNum() const {
    return mParticleNum;
}

u32 cParticleGenerator::getParticleMoveNum() const {
    return mParticleMoveNum;
}

bool cParticleGenerator::allocMemory() {
    return initParticleMoveParam(0u);
}

__attribute__((weak)) void cParticleGenerator::updateWorldMatrix() {
    DDON_STUB("cParticleGenerator::updateWorldMatrix")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::applyWorldOffset(const MtVector3& Offset) {
    DDON_STUB("cParticleGenerator::applyWorldOffset")
    /* stub */
}

__attribute__((weak)) bool cParticleGenerator::move() {
    DDON_STUB("cParticleGenerator::move")
    return {};
}

void cParticleGenerator::updateConst() {
    // Approximate from the ELF
    updateWorldMatrix();
    if (mpPath != nullptr) {
        if ((mPathInitFlag & 1u) != 0) {
            if ((mMoveType & 15u) == 3) {
                calcPathStripLength(false);
            }
        } else {
            if ((mMoveType & 15u) == 4) {
                initPathChain();
            } else {
                if ((mMoveType & 15u) == 3) {
                    calcPathStripLength(true);
                }
            }
            mPathInitFlag = 1;
        }
    }
    if (mpMoveTopParticle != nullptr) {
        if ((mStatus & 4u) != 0) {
            for (cParticle* v0_3 = mpMoveTopParticle;;) {
                updateConstParticleMove(v0_3);
                if (v0_3->mpNext != nullptr) {
                    v0_3 = v0_3->mpNext;
                } else {
                    break;
                }
            }
        }
    }
}

bool cParticleGenerator::isDraw(cDraw* pDraw) const {
    if (this->cParticleManager::isDraw(pDraw)) {
        return mpMoveTopParticle != nullptr;
    } else {
        return false;
    }
}

cParticle* cParticleGenerator::closeParticle(cParticle* pParticle) {
    // Approximate from the ELF
    pParticle->kill();
    cParticle* t0 = pParticle->mpNext;
    if (pParticle->mpPrev != nullptr) {
        pParticle->mpPrev->mpNext = t0;
        cParticle* t1 = pParticle->mpNext;
        if (t1 != nullptr) {
            t1->mpPrev = pParticle->mpPrev;
            if (mpStockTopParticle != nullptr) {
                cParticle* t2 = mpStockBotParticle;
                pParticle->mpPrev = t2;
                t2->mpNext = pParticle;
                mpStockBotParticle = pParticle;
                cParticle* t3 = pParticle->mpNext;
                pParticle->mpNext = nullptr;
                return t3;
            } else {
                pParticle->mpPrev = nullptr;
                mpStockBotParticle = pParticle;
                mpStockTopParticle = pParticle;
                pParticle->mpNext = nullptr;
                return t1;
            }
        } else {
            mpMoveBotParticle = pParticle->mpPrev;
            if (mpStockTopParticle != nullptr) {
                cParticle* t2 = mpStockBotParticle;
                pParticle->mpPrev = t2;
                t2->mpNext = pParticle;
                mpStockBotParticle = pParticle;
                cParticle* t3 = pParticle->mpNext;
                pParticle->mpNext = nullptr;
                return t3;
            } else {
                pParticle->mpPrev = nullptr;
                mpStockBotParticle = pParticle;
                mpStockTopParticle = pParticle;
                pParticle->mpNext = nullptr;
                return nullptr;
            }
        }
    } else {
        mpMoveTopParticle = t0;
        if (mpMoveTopParticle != nullptr) {
            t0->mpPrev = nullptr;
            if (mpStockTopParticle != nullptr) {
                cParticle* t2 = mpStockBotParticle;
                pParticle->mpPrev = t2;
                t2->mpNext = pParticle;
                mpStockBotParticle = pParticle;
                cParticle* t3 = pParticle->mpNext;
                pParticle->mpNext = nullptr;
                return t3;
            } else {
                pParticle->mpPrev = nullptr;
                mpStockBotParticle = pParticle;
                mpStockTopParticle = pParticle;
                pParticle->mpNext = nullptr;
                return t0;
            }
        } else {
            mpMoveBotParticle = nullptr;
            if (mpStockTopParticle != nullptr) {
                cParticle* t2 = mpStockBotParticle;
                pParticle->mpPrev = t2;
                t2->mpNext = pParticle;
                mpStockBotParticle = pParticle;
                cParticle* t3 = pParticle->mpNext;
                pParticle->mpNext = nullptr;
                return t3;
            } else {
                pParticle->mpPrev = nullptr;
                mpStockBotParticle = pParticle;
                mpStockTopParticle = pParticle;
                pParticle->mpNext = nullptr;
                return nullptr;
            }
        }
    }
}

__attribute__((weak)) u32 cParticleGenerator::getParticleMoveSize(u32 MoveType) {
    DDON_STUB("cParticleGenerator::getParticleMoveSize")
    return {};
}

__attribute__((weak)) u32 cParticleGenerator::getLineParticlePosSize(u32 LineOfsNum, u32 LineType, u32 ClothType) {
    DDON_STUB("cParticleGenerator::getLineParticlePosSize")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::constructParticleMapping(u32 ParticleSize, u32 ParticlePosSize) {
    DDON_STUB("cParticleGenerator::constructParticleMapping")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::initCullingParam() {
    if (!(mpParticleParam->CullingFlag & rEffectList::CULLING_FLAG_ON)) {
        return false;
    }
    
    if ((mpParticleParam->CullingFlag & rEffectList::CULLING_FLAG_GENERATOR) && mpCulling) {
        const u32 t1 = mpParticleParam->CullingParamOffset;
        // workaround
        mpCulling->init(t1 ? reinterpret_cast<rEffectList::EFL_PARAM_CULLING*>(reinterpret_cast<u8*>(mpParticleParam) + t1) : nullptr,
                        *reinterpret_cast<const MtMatrix*>(mpJoint));
    }
    
    return true;
}

__attribute__((weak)) bool cParticleGenerator::initParticleMoveParam(u32 OriginalBuffSize) {
    DDON_STUB("cParticleGenerator::initParticleMoveParam")
    return {};
}

__attribute__((weak)) void cParticleGenerator::setClothVertexBuff(u32 ClothType, u32 LineOfsNum, u32 BuffSize, u32 BuffOffset) {
    DDON_STUB("cParticleGenerator::setClothVertexBuff")
    /* stub */
}

void cParticleGenerator::movePath(bool ConstUpdateMode) {
    if ((mPathInitFlag & 1u) != 0) {
        if ((mMoveType & 15u) == 4) {
            if (!ConstUpdateMode) {
                movePathChain();
            }
        } else {
            if ((mMoveType & 15u) == 3) {
                calcPathStripLength(false);
            }
        }
    } else {
        if ((mMoveType & 15u) == 4) {
            initPathChain();
        } else {
            if ((mMoveType & 15u) == 3) {
                calcPathStripLength(true);
            }
        }
        mPathInitFlag = 1;
    }
}

__attribute__((weak)) u32 cParticleGenerator::updateSingleGenerator() {
    DDON_STUB("cParticleGenerator::updateSingleGenerator")
    return {};
}

__attribute__((weak)) u32 cParticleGenerator::updateLoopGenerator() {
    DDON_STUB("cParticleGenerator::updateLoopGenerator")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::initParticlePos(cParticle* pParticle, cParticleMoveCommon* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticlePos")
    return {};
}

__attribute__((weak)) void cParticleGenerator::initParticleMove(cParticle* pParticle, cParticleMoveCommon* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleMove")
    /* stub */
}

__attribute__((weak)) bool cParticleGenerator::moveParticleLoop() {
    DDON_STUB("cParticleGenerator::moveParticleLoop")
    return {};
}

__attribute__((weak)) void cParticleGenerator::moveParticleCullingLoop() {
    DDON_STUB("cParticleGenerator::moveParticleCullingLoop")
    /* stub */
}

__attribute__((weak)) bool cParticleGenerator::moveParticleMove(cParticle* pParticle, cParticleMoveCommon* pParticleMove, bool ConstUpdateMode) {
    DDON_STUB("cParticleGenerator::moveParticleMove")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::isSynchroBoundary(cSynchronization::BoundaryParam& Param) const {
    DDON_STUB("cParticleGenerator::isSynchroBoundary")
    return {};
}

void cParticleGenerator::applyParticleWorldOffsetLoop(const MtVector3& Offset) {
    // Approximate from the ELF
    for (cParticle* pParticle = mpMoveTopParticle;;) {
        if (pParticle == nullptr) {
            break;
        } else {
            pParticle->mPos[0].x = Offset.x + pParticle->mPos[0].x;
            pParticle->mPos[0].y = Offset.y + pParticle->mPos[0].y;
            pParticle->mPos[0].z = Offset.z + pParticle->mPos[0].z;
            pParticle->mPos[1].x = Offset.x + pParticle->mPos[1].x;
            pParticle->mPos[1].y = Offset.y + pParticle->mPos[1].y;
            pParticle->mPos[1].z = Offset.z + pParticle->mPos[1].z;
            pParticle = pParticle->mpNext;
        }
    }
}

__attribute__((weak)) void cParticleGenerator::applyParticleLineWorldOffsetLoop(const MtVector3& Offset) {
    DDON_STUB("cParticleGenerator::applyParticleLineWorldOffsetLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::updateConstParticleLinePosLoop(void* pParam) {
    DDON_STUB("cParticleGenerator::updateConstParticleLinePosLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::updateConstParticleMatrixLoop() {
    DDON_STUB("cParticleGenerator::updateConstParticleMatrixLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::updateConstParticleMove(cParticle* pParticle) {
    DDON_STUB("cParticleGenerator::updateConstParticleMove")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::updateParticleLineClothChainLoop(rEffectList::EFL_PARAM_CLOTH_CHAIN* pClothChainParam) {
    DDON_STUB("cParticleGenerator::updateParticleLineClothChainLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::updateParticleLineClothCurveLoop(rEffectList::EFL_PARAM_CLOTH_CURVE* pClothCurveParam) {
    DDON_STUB("cParticleGenerator::updateParticleLineClothCurveLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::updateParticleLineClothZigzagLoop(rEffectList::EFL_PARAM_CLOTH_ZIGZAG* pClothZigzagParam) {
    DDON_STUB("cParticleGenerator::updateParticleLineClothZigzagLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::updateParticleLineClothStraightLoop() {
    DDON_STUB("cParticleGenerator::updateParticleLineClothStraightLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleAnimParam(cParticle* pParticle, cParticleAnimParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleAnimParam")
    /* stub */
}

__attribute__((weak)) bool cParticleGenerator::moveParticleAnim(cParticle* pParticle, cEffectAnim* pAnim, f32 KeyframeRate) {
    DDON_STUB("cParticleGenerator::moveParticleAnim")
    return {};
}

__attribute__((weak)) void cParticleGenerator::initParticleIntensity(cParticle* pParticle) {
    DDON_STUB("cParticleGenerator::initParticleIntensity")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleIntensity(cParticle* pParticle) {
    DDON_STUB("cParticleGenerator::moveParticleIntensity")
    /* stub */
}

__attribute__((weak)) f32 cParticleGenerator::initParticleScale(cParticle* pParticle, f32 ScaleMin) {
    DDON_STUB("cParticleGenerator::initParticleScale")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::moveParticleScale(cParticle* pParticle, f32 ScaleMin) {
    DDON_STUB("cParticleGenerator::moveParticleScale")
    return {};
}

__attribute__((weak)) void cParticleGenerator::initParticleRot(cParticle* pParticle, MtVector3& Rot, MtVector3& RotAdd, MtRangeF* pRotRange, MtRangeF* pRotAddRange, u32 KeyframeRotParamOffset) {
    DDON_STUB("cParticleGenerator::initParticleRot")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleRot(cMatrixParticle* pMatrixParticle, MtRangeF* pRotRange, MtRangeF* pRotAddRange, u32 KeyframeRotParamOffset) {
    DDON_STUB("cParticleGenerator::initParticleRot")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleRot(cParticle* pParticle, MtVector3& CurRot, const MtVector3& OldRot, MtVector3& RotAdd, u32 KeyframeRotParamOffset, f32 RotAddCoef) {
    DDON_STUB("cParticleGenerator::moveParticleRot")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleRot(cMatrixParticle* pMatrixParticle, u32 KeyframeRotParamOffset, f32 RotAddCoef) {
    DDON_STUB("cParticleGenerator::moveParticleRot")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleModelScale(cParticle* pParticle, MtVector3& ModelScale, MtVector3& ModelScaleAdd, MtRangeF* pModelScaleRange, MtRangeF* pModelScaleAddRange, u32 KeyframeModelScaleParamOffset) {
    DDON_STUB("cParticleGenerator::initParticleModelScale")
    /* stub */
}

__attribute__((weak)) bool cParticleGenerator::initParticleTexScroll(cParticle* pParticle, rEffectList::EFL_PARAM_TEX_SCROLL* pTexScrollParam, u32 WorkOffset) {
    DDON_STUB("cParticleGenerator::initParticleTexScroll")
    return {};
}

__attribute__((weak)) void cParticleGenerator::moveParticleTexScroll(cParticle* pParticle, rEffectList::EFL_PARAM_TEX_SCROLL* pTexScrollParam, u32 WorkOffset) {
    DDON_STUB("cParticleGenerator::moveParticleTexScroll")
    /* stub */
}

__attribute__((weak)) MtColor cParticleGenerator::calcSrcColor() {
    DDON_STUB("cParticleGenerator::calcSrcColor")
    __builtin_unreachable();
}

__attribute__((weak)) MtColor cParticleGenerator::calcSrcPlaceColor() {
    DDON_STUB("cParticleGenerator::calcSrcPlaceColor")
    __builtin_unreachable();
}

__attribute__((weak)) MtMatrix cParticleGenerator::calcParticleMatrix(u32 ParticleFlag, const MtVector3& Rot, const MtVector3& Dir, f32 Scale) {
    DDON_STUB("cParticleGenerator::calcParticleMatrix")
    __builtin_unreachable();
}

__attribute__((weak)) MtMatrix cParticleGenerator::calcParticleMatrix(u32 ParticleFlag, const MtVector3& Rot, const MtVector3& Dir, const MtVector3& ModelScale) {
    DDON_STUB("cParticleGenerator::calcParticleMatrix")
    __builtin_unreachable();
}

__attribute__((weak)) MtMatrix cParticleGenerator::calcModelParticleMatrix(u32 ParticleFlag, const MtVector3& Rot, const MtVector3& Dir, const MtVector3& ModelScale) {
    DDON_STUB("cParticleGenerator::calcModelParticleMatrix")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector3 cParticleGenerator::calcParticleParentRotation(cParticle* pParticle) {
    DDON_STUB("cParticleGenerator::calcParticleParentRotation")
    __builtin_unreachable();
}

__attribute__((weak)) void cParticleGenerator::initParticleLineOfs(cLineParticle* pLineParticle, void* pParam, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleLineOfs")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleLineFixOfs(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_LINE_FIX* pLineFixParam) {
    DDON_STUB("cParticleGenerator::initParticleLineFixOfs")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleLineFixEndOfs(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_LINE_FIX_END* pLineFixEndParam, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleLineFixEndOfs")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleLineChainOfs(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_CHAIN* pChainParam) {
    DDON_STUB("cParticleGenerator::initParticleLineChainOfs")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleLineLengthParam(cLineParticle* pLineParticle, cEffectLineLength* pLineLength, rEffectList::EFL_PARAM_LINE_LENGTH* pLineLengthParam) {
    DDON_STUB("cParticleGenerator::initParticleLineLengthParam")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleLineZigzagOfs(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_LINE_ZIGZAG* pLineZigzagParam) {
    DDON_STUB("cParticleGenerator::initParticleLineZigzagOfs")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleLineClothChain(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_CLOTH_CHAIN* pClothChainParam) {
    DDON_STUB("cParticleGenerator::initParticleLineClothChain")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleLineClothCurve(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_CLOTH_CURVE* pClothCurveParam) {
    DDON_STUB("cParticleGenerator::initParticleLineClothCurve")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleLineClothZigzag(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_CLOTH_ZIGZAG* pClothZigzagParam) {
    DDON_STUB("cParticleGenerator::initParticleLineClothZigzag")
    /* stub */
}

__attribute__((weak)) bool cParticleGenerator::moveParticleLineOfs(cLineParticle* pLineParticle, void* pParam) {
    unsigned long t1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pLineParticle) + 0x90);
    switch (static_cast<u32>(static_cast<u8>(t1 >> 32))) {
        case rEffectList::LINE_TYPE_FOLLOW:
            moveParticleLineFollowOfs(pLineParticle);
            return true;
        case rEffectList::LINE_TYPE_FIX:
            moveParticleLineFixOfs(pLineParticle, static_cast<rEffectList::EFL_PARAM_LINE_FIX*>(pParam));
            return true;
        case rEffectList::LINE_TYPE_FIX_END: {
            // workaround
            rEffectList::EFL_PARAM_LINE_FIX_END* t2;
            moveParticleLineFixEndOfs(pLineParticle, t2);
            return true;
        }
        case rEffectList::LINE_TYPE_CHAIN:
            moveParticleLineChainOfs(pLineParticle, static_cast<rEffectList::EFL_PARAM_CHAIN*>(pParam));
            return true;
        case rEffectList::LINE_TYPE_LENGTH: {
            if (!moveParticleLineLengthParam(
                    pLineParticle,
                    reinterpret_cast<cEffectLineLength*>(reinterpret_cast<u8*>(pLineParticle) + mParticleSize + (((t1 >> 40) & 0xFFu) * (sizeof(MtVector3) * 2))),
                    static_cast<rEffectList::EFL_PARAM_LINE_LENGTH*>(pParam))) {
                return false;
            }
            // workaround
            rEffectList::EFL_PARAM_LINE_LENGTH* t3;
            calcParticleLineLengthOfs(
                pLineParticle,
                t3,
                ((*reinterpret_cast<volatile unsigned int*>(reinterpret_cast<char*>(mpJoint) + 0x118) & 0x80u) != 0) || (mConstUpdateFlag != 0));
            return true;
        }
        case rEffectList::LINE_TYPE_CLOTH:
            if ((mpOwner->mStatus & uEffect::STATUS_CHAIN_RESET) != 0) {
                pLineParticle->mStatus |= cParticle::PTCL_STATUS_RESET_CLOTH;
            }
            switch (static_cast<u32>(t1 >> 60)) {
                case rEffectList::CLOTH_TYPE_CHAIN:
                    moveParticleLineClothChain(pLineParticle, static_cast<rEffectList::EFL_PARAM_CLOTH_CHAIN*>(pParam));
                    break;
                case rEffectList::CLOTH_TYPE_CURVE:
                    moveParticleLineClothCurve(pLineParticle, static_cast<rEffectList::EFL_PARAM_CLOTH_CURVE*>(pParam));
                    break;
                case rEffectList::CLOTH_TYPE_ZIGZAG:
                    moveParticleLineClothZigzag(pLineParticle, static_cast<rEffectList::EFL_PARAM_CLOTH_ZIGZAG*>(pParam));
                    break;
            }
            return true;
        case rEffectList::LINE_TYPE_ZIGZAG:
            return moveParticleLineZigzagOfs(pLineParticle, static_cast<rEffectList::EFL_PARAM_LINE_ZIGZAG*>(pParam));
        default:
            mpOwner->moveParticleLineCustomOfs(this, pLineParticle);
            return true;
    }
}

__attribute__((weak)) void cParticleGenerator::moveParticleLineFollowOfs(cLineParticle* pLineParticle) {
    DDON_STUB("cParticleGenerator::moveParticleLineFollowOfs")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleLineFixOfs(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_LINE_FIX* pLineFixParam) {
    DDON_STUB("cParticleGenerator::moveParticleLineFixOfs")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleLineFixEndOfs(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_LINE_FIX_END* pLineFixEndParam) {
    DDON_STUB("cParticleGenerator::moveParticleLineFixEndOfs")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleLineChainOfs(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_CHAIN* pChainParam) {
    DDON_STUB("cParticleGenerator::moveParticleLineChainOfs")
    /* stub */
}

__attribute__((weak)) bool cParticleGenerator::moveParticleLineLengthParam(cLineParticle* pLineParticle, cEffectLineLength* pLineLength, rEffectList::EFL_PARAM_LINE_LENGTH* pLineLengthParam) {
    DDON_STUB("cParticleGenerator::moveParticleLineLengthParam")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::moveParticleLineZigzagOfs(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_LINE_ZIGZAG* pLineZigzagParam) {
    DDON_STUB("cParticleGenerator::moveParticleLineZigzagOfs")
    return {};
}

__attribute__((weak)) void cParticleGenerator::moveParticleLineClothChain(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_CLOTH_CHAIN* pClothChainParam) {
    DDON_STUB("cParticleGenerator::moveParticleLineClothChain")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleLineClothCurve(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_CLOTH_CURVE* pClothCurveParam) {
    DDON_STUB("cParticleGenerator::moveParticleLineClothCurve")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleLineClothZigzag(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_CLOTH_ZIGZAG* pClothZigzagParam) {
    DDON_STUB("cParticleGenerator::moveParticleLineClothZigzag")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::calcParticleLineFollowOfs(cLineParticle* pLineParticle, bool UpdateOldFlag) {
    DDON_STUB("cParticleGenerator::calcParticleLineFollowOfs")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::calcParticleLineFixOfs(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_LINE_FIX* pLineFixParam, bool UpdateOldFlag) {
    DDON_STUB("cParticleGenerator::calcParticleLineFixOfs")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::calcParticleLineLengthOfs(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_LINE_LENGTH* pLineLengthParam, bool UpdateOldFlag) {
    DDON_STUB("cParticleGenerator::calcParticleLineLengthOfs")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::calcParticleLineZigzagOfs(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_LINE_ZIGZAG* pLineZigzagParam, bool UpdateOldFlag) {
    DDON_STUB("cParticleGenerator::calcParticleLineZigzagOfs")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::calcParticleLineZigzagOfsAmplitude(cLineParticle* pLineParticle, rEffectList::EFL_PARAM_LINE_ZIGZAG* pLineZigzagParam) {
    DDON_STUB("cParticleGenerator::calcParticleLineZigzagOfsAmplitude")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initChain(cEffectChain* pChain, rEffectList::EFL_PARAM_CHAIN* pChainParam, const MtVector3& Pos, const MtVector3& Dir, u32 ParticleFlag) {
    DDON_STUB("cParticleGenerator::initChain")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveChain(cEffectChain* pChain, rEffectList::EFL_PARAM_CHAIN* pChainParam, const MtVector3& Pos, const MtVector3& Dir, u32 ParticleFlag) {
    DDON_STUB("cParticleGenerator::moveChain")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::setVolumeBlendRate(cParticle* pParticle) {
    DDON_STUB("cParticleGenerator::setVolumeBlendRate")
    /* stub */
}

__attribute__((weak)) u32 cParticleGenerator::getLODSkipMask(cDraw* pDraw) {
    DDON_STUB("cParticleGenerator::getLODSkipMask")
    return {};
}

__attribute__((weak)) void cParticleGenerator::setTexture(cPrim* pPrim) {
    DDON_STUB("cParticleGenerator::setTexture")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::setBaseMap(cPrim* pPrim) {
    DDON_STUB("cParticleGenerator::setBaseMap")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::setVertexPos(cParticle* pParticle, nPrim::Vertex* pVertex, u32 OfsNum) {
    DDON_STUB("cParticleGenerator::setVertexPos")
    /* stub */
}

__attribute__((weak)) u32 cParticleGenerator::setVertexPosExt(cParticle* pParticle, nPrim::Vertex* pVertex, u32 OfsNum) {
    DDON_STUB("cParticleGenerator::setVertexPosExt")
    return {};
}

__attribute__((weak)) u32 cParticleGenerator::setVertexPosDiv(cParticle* pParticle, nPrim::Vertex* pVertex, u32 OfsNum, u32 DivNum) {
    DDON_STUB("cParticleGenerator::setVertexPosDiv")
    return {};
}

__attribute__((weak)) u32 cParticleGenerator::setVertexPosDivExt(cParticle* pParticle, nPrim::Vertex* pVertex, u32 OfsNum, u32 DivNum) {
    DDON_STUB("cParticleGenerator::setVertexPosDivExt")
    return {};
}

__attribute__((weak)) void cParticleGenerator::setVertexPos(cParticle* pParticle, MtVector3* pPos, u32 OfsNum) {
    DDON_STUB("cParticleGenerator::setVertexPos")
    /* stub */
}

__attribute__((weak)) u32 cParticleGenerator::setVertexPosExt(cParticle* pParticle, MtVector3* pPos, u32 OfsNum) {
    DDON_STUB("cParticleGenerator::setVertexPosExt")
    return {};
}

__attribute__((weak)) void cParticleGenerator::setVertexClothPos(cParticle* pParticle, nPrim::Vertex* pVertex, u32 OfsNum) {
    DDON_STUB("cParticleGenerator::setVertexClothPos")
    /* stub */
}

u32 cParticleGenerator::setVertexClothPosDiv(cParticle* pParticle, nPrim::Vertex* pVertex, u32 OfsNum, u32 DivNum) {
    return calcVertexPosDiv(pVertex, mpClothVertex[pParticle->mParticleNo].mPos, OfsNum, DivNum);
}

__attribute__((weak)) void cParticleGenerator::setVertexPos(cParticle* pParticle, sGpuParticle::Particle* pVertex, u32 OfsNum) {
    DDON_STUB("cParticleGenerator::setVertexPos")
    /* stub */
}

__attribute__((weak)) u32 cParticleGenerator::setVertexPosExt(cParticle* pParticle, sGpuParticle::Particle* pVertex, u32 OfsNum) {
    DDON_STUB("cParticleGenerator::setVertexPosExt")
    return {};
}

__attribute__((weak)) u32 cParticleGenerator::setVertexPosDiv(cParticle* pParticle, sGpuParticle::Particle* pVertex, u32 OfsNum, u32 DivNum) {
    DDON_STUB("cParticleGenerator::setVertexPosDiv")
    return {};
}

__attribute__((weak)) u32 cParticleGenerator::setVertexPosDivExt(cParticle* pParticle, sGpuParticle::Particle* pVertex, u32 OfsNum, u32 DivNum) {
    DDON_STUB("cParticleGenerator::setVertexPosDivExt")
    return {};
}

__attribute__((weak)) u32 cParticleGenerator::calcVertexPosDiv(nPrim::Vertex* pVertex, MtVector3* pBasePos, u32 OfsNum, u32 DivNum) {
    DDON_STUB("cParticleGenerator::calcVertexPosDiv")
    return {};
}

__attribute__((weak)) u32 cParticleGenerator::calcVertexPosDiv(sGpuParticle::Particle* pVertex, MtVector3* pBasePos, u32 OfsNum, u32 DivNum) {
    DDON_STUB("cParticleGenerator::calcVertexPosDiv")
    return {};
}

bool cParticleGenerator::extractLinePos(nPrim::Vertex* pVertex, u32 Max, cEffectValueU32& Line) {
    // Approximate from the ELF
    nPrim::Vertex* p0_0 = pVertex;
    unsigned int i0_2 = 0xFFFFFFFF;
    f32 v0_4 = mParticleScale * (mParticleScale * 0.1f);
    unsigned int v1_2;
    unsigned int v1_3;
    f32 v1_5;
    f32 v1_6;
    f32 v1_7;
    for (;;) {
        if ((i0_2 + 1u) >= Max) {
            Line.mValue0 = i0_2 + 1u;
            Line.mValue1 = 0;
            return false;
        } else {
            v1_7 = pVertex[i0_2 + 2u].pos.x;
            v1_6 = pVertex[i0_2 + 2u].pos.y;
            v1_5 = pVertex[i0_2 + 2u].pos.z;
            if (((((p0_0->pos.x - v1_7) * (p0_0->pos.x - v1_7)) + ((p0_0->pos.y - v1_6) * (p0_0->pos.y - v1_6))) + ((p0_0->pos.z - v1_5) * (p0_0->pos.z - v1_5))) > v0_4) {
                v1_2 = i0_2 + 1u;
                v1_3 = i0_2 + 2u;
                break;
            } else {
                p0_0 += 1;
                i0_2 += 1u;
            }
        }
    }
    unsigned int v2_4 = v1_3;
    f32 v2_6 = v1_5;
    f32 v2_7 = v1_6;
    f32 v2_8 = v1_7;
    unsigned int v3_3;
    for (;;) {
        if (v2_4 >= Max) {
            v3_3 = v2_4;
            break;
        } else {
            if (v0_4 >= ((((v2_7 - pVertex[v2_4 + 1u].pos.y) * (v2_7 - pVertex[v2_4 + 1u].pos.y)) + ((v2_8 - pVertex[v2_4 + 1u].pos.x) * (v2_8 - pVertex[v2_4 + 1u].pos.x))) + ((v2_6 - pVertex[v2_4 + 1u].pos.z) * (v2_6 - pVertex[v2_4 + 1u].pos.z)))) {
                v3_3 = v2_4;
                break;
            } else {
                v2_4 += 1u;
                v2_6 = pVertex[v2_4 + 1u].pos.z;
                v2_7 = pVertex[v2_4 + 1u].pos.y;
                v2_8 = pVertex[v2_4 + 1u].pos.x;
            }
        }
    }
    if (v1_2 < v3_3) {
        Line.mValue0 = v1_2;
        Line.mValue1 = v3_3;
        return true;
    } else {
        Line.mValue0 = v1_2;
        Line.mValue1 = v3_3;
        return false;
    }
}

bool cParticleGenerator::extractLinePos(MtVector3* pPos, u32 Max, cEffectValueU32& Line) {
    // Approximate from the ELF
    MtVector3* p0_0 = pPos;
    unsigned int i0_2 = 0xFFFFFFFF;
    f32 v0_4 = mParticleScale * (mParticleScale * 0.1f);
    unsigned int v1_2;
    unsigned int v1_3;
    f32 v1_5;
    f32 v1_6;
    f32 v1_7;
    for (;;) {
        if ((i0_2 + 1u) >= Max) {
            Line.mValue0 = i0_2 + 1u;
            Line.mValue1 = 0;
            return false;
        } else {
            v1_6 = pPos[i0_2 + 2u].x;
            v1_5 = pPos[i0_2 + 2u].y;
            v1_7 = pPos[i0_2 + 2u].z;
            if (((((p0_0->x - v1_6) * (p0_0->x - v1_6)) + ((p0_0->y - v1_5) * (p0_0->y - v1_5))) + ((p0_0->z - v1_7) * (p0_0->z - v1_7))) > v0_4) {
                v1_2 = i0_2 + 1u;
                v1_3 = i0_2 + 2u;
                break;
            } else {
                p0_0 += 1;
                i0_2 += 1u;
            }
        }
    }
    unsigned int v2_4 = v1_3;
    f32 v2_6 = v1_5;
    f32 v2_7 = v1_6;
    f32 v2_8 = v1_7;
    unsigned int v3_3;
    for (;;) {
        if (v2_4 >= Max) {
            v3_3 = v2_4;
            break;
        } else {
            if (v0_4 >= ((((v2_6 - pPos[v2_4 + 1u].y) * (v2_6 - pPos[v2_4 + 1u].y)) + ((v2_7 - pPos[v2_4 + 1u].x) * (v2_7 - pPos[v2_4 + 1u].x))) + ((v2_8 - pPos[v2_4 + 1u].z) * (v2_8 - pPos[v2_4 + 1u].z)))) {
                v3_3 = v2_4;
                break;
            } else {
                v2_4 += 1u;
                v2_6 = pPos[v2_4 + 1u].y;
                v2_7 = pPos[v2_4 + 1u].x;
                v2_8 = pPos[v2_4 + 1u].z;
            }
        }
    }
    if (v1_2 < v3_3) {
        Line.mValue0 = v1_2;
        Line.mValue1 = v3_3;
        return true;
    } else {
        Line.mValue0 = v1_2;
        Line.mValue1 = v3_3;
        return false;
    }
}

__attribute__((weak)) void cParticleGenerator::setSetFrame() {
    DDON_STUB("cParticleGenerator::setSetFrame")
    /* stub */
}

__attribute__((weak)) bool cParticleGenerator::setIntervalFrame() {
    DDON_STUB("cParticleGenerator::setIntervalFrame")
    return {};
}

u32 cParticleGenerator::correctSetNum(u32 SetNum) {
    // Approximate from the ELF
    if (mParticleVolume == 1) {
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 480);
        if (mDecreaseWaitTimer == 0) {
            if (SetNum <= 1u) {
                if (SetNum != 0) {
                    mDecreaseWaitTimer = 1;
                    return SetNum;
                } else {
                    return 0;
                }
            } else {
                if (mDecreaseModNum != 0) {
                    mDecreaseModNum = 0;
                    return mDecreaseModNum + (SetNum >> 1);
                } else {
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 480) = ((SetNum & 1u) * 0x10000u) | (t0 & 0xFF00FFFFu);
                    return SetNum >> 1;
                }
            }
        } else {
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 480) = static_cast<unsigned int>(static_cast<unsigned long>(t0 & 0xFFFF00FFu) | static_cast<unsigned long>(static_cast<unsigned short>(((t0 >> 8) * 256u) + 0xFF00u)));
            return 0;
        }
    } else {
        if (mParticleVolume == 0) {
            unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 480);
            if (mDecreaseWaitTimer != 0) {
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 480) = static_cast<unsigned int>(static_cast<unsigned long>(t1 & 0xFFFF00FFu) | static_cast<unsigned long>(static_cast<unsigned short>(((t1 >> 8) * 256u) + 0xFF00u)));
                return 0;
            } else {
                if (SetNum <= 3u) {
                    if (SetNum != 0) {
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 480) = static_cast<unsigned int>(static_cast<unsigned long>(t1 & 0xFFFF00FFu) | static_cast<unsigned long>(static_cast<unsigned short>((SetNum * 0xFF00u) + 768u)));
                        return 1;
                    } else {
                        return 0;
                    }
                } else {
                    if (mDecreaseModNum != 0) {
                        mDecreaseModNum = 0;
                        return mDecreaseModNum + (SetNum >> 2);
                    } else {
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 480) = ((SetNum & 3u) * 0x10000u) | (t1 & 0xFF00FFFFu);
                        return SetNum >> 2;
                    }
                }
            }
        } else {
            return SetNum;
        }
    }
}

__attribute__((weak)) MtVector3 cParticleGenerator::calcParticleOfs(u32 SetNo, u32 RangeType, u32 RangeDivideNum, MtRangeF* pRange, uEffect* pChild) {
    DDON_STUB("cParticleGenerator::calcParticleOfs")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector3 cParticleGenerator::calcParticleOfsKeyframe(u32 SetNo, uEffect* pChild) {
    DDON_STUB("cParticleGenerator::calcParticleOfsKeyframe")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector3 cParticleGenerator::calcParticleDir(const MtVector3& Ofs) {
    DDON_STUB("cParticleGenerator::calcParticleDir")
    __builtin_unreachable();
}

bool cParticleGenerator::initRangeStripOfs(cEffectStrip& Strip, MtVector3& Ofs, MtVector3& Dir, u32 SetNo) {
    switch (mpGeneratorParam->RangeStripType) {
        case 0:
        {
            return initRangeStripOfsVertex(Strip, Ofs, Dir, SetNo);
        }
        case 1:
        {
            initRangeStripOfsPathCommon(Strip, SetNo);
            return calcRangeStripOfsPathLinear(Strip, Ofs, Dir);
        }
        case 2:
        {
            initRangeStripOfsPathCommon(Strip, SetNo);
            return calcRangeStripOfsPathHermite(Strip, Ofs, Dir);
        }
        case 3:
        {
            initRangeStripOfsPathCommon(Strip, SetNo);
            return calcRangeStripOfsPathSpline(Strip, Ofs, Dir);
        }
        case 4:
        {
            return initRangeStripOfsModel(Strip, Ofs, Dir, SetNo);
        }
        default:
        {
            return false;
        }
    }
}

__attribute__((weak)) bool cParticleGenerator::initRangeStripOfsVertex(cEffectStrip& Strip, MtVector3& Ofs, MtVector3& Dir, u32 SetNo) {
    DDON_STUB("cParticleGenerator::initRangeStripOfsVertex")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::initRangeStripOfsModel(cEffectStrip& Strip, MtVector3& Ofs, MtVector3& Dir, u32 SetNo) {
    DDON_STUB("cParticleGenerator::initRangeStripOfsModel")
    return {};
}

__attribute__((weak)) void cParticleGenerator::initRangeStripOfsPathCommon(cEffectStrip& Strip, u32 SetNo) {
    DDON_STUB("cParticleGenerator::initRangeStripOfsPathCommon")
    /* stub */
}

__attribute__((weak)) bool cParticleGenerator::calcRangeStripOfs(cEffectStrip& Strip, MtVector3& Ofs, MtVector3& Dir) {
    DDON_STUB("cParticleGenerator::calcRangeStripOfs")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::calcRangeStripOfsPathLinear(cEffectStrip& Strip, MtVector3& Ofs, MtVector3& Dir) {
    DDON_STUB("cParticleGenerator::calcRangeStripOfsPathLinear")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::calcRangeStripOfsPathHermite(cEffectStrip& Strip, MtVector3& Ofs, MtVector3& Dir) {
    DDON_STUB("cParticleGenerator::calcRangeStripOfsPathHermite")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::calcRangeStripOfsPathSpline(cEffectStrip& Strip, MtVector3& Ofs, MtVector3& Dir) {
    DDON_STUB("cParticleGenerator::calcRangeStripOfsPathSpline")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::calcRangeStripOfsModel(cEffectStrip& Strip, MtVector3& Ofs, MtVector3& Dir) {
    DDON_STUB("cParticleGenerator::calcRangeStripOfsModel")
    return {};
}

__attribute__((weak)) MtVector3 cParticleGenerator::calcMoveDir(const MtVector3& Rot, const MtVector3& Dir, u32 ParticleFlag) {
    DDON_STUB("cParticleGenerator::calcMoveDir")
    __builtin_unreachable();
}

__attribute__((weak)) u32 cParticleGenerator::moveParticlePosEasyCollision(cParticleMoveCommon* pParticleMove, const MtVector3& OldPos, const MtVector3& OldSpeedVec, MtVector3& Pos, MtVector3& SpeedVec) {
    DDON_STUB("cParticleGenerator::moveParticlePosEasyCollision")
    return {};
}

__attribute__((weak)) u32 cParticleGenerator::moveParticlePosCollisionBounce(cParticleMoveCommon* pParticleMove, const MtVector3& HitPos, const MtVector3& HitDir, const MtVector3& OldSpeedVec, f32 Radius, bool CorrectSphereFlag, MtVector3& Pos, MtVector3& SpeedVec) {
    DDON_STUB("cParticleGenerator::moveParticlePosCollisionBounce")
    return {};
}

void cParticleGenerator::setCollEffect(rEffectList* pEffectList, u32 GroupFlag, u32 MaterialFlag, const MtVector3& Dir, const MtVector3& Pos, u32 Order, u32 AxisType) {
    // Approximate from the ELF
    if (!mpOwner->isCreateChildUnit()) {
        return;
    }
    uEffect* pEffect = mpOwner->openEffect();
    if (pEffect == nullptr) {
        return;
    }
    sUnit* t0 = sUnit::mpInstance;
    t0->addBottom(static_cast<MOVE_LINE>(t0->getNextMoveLineId(mpOwner->mMoveLine)), static_cast<cUnit*>(pEffect), static_cast<const cUnit*>(mpOwner));
    uEffect* t1 = mpOwner;
    pEffect->mDeltaTimeCoef = t1->mDeltaTimeCoef;
    pEffect->mScale.x = t1->mScale.x;
    pEffect->mScale.y = t1->mScale.y;
    pEffect->mScale.z = t1->mScale.z;
    pEffect->mScale.pad_ = 0.0f;
    pEffect->mParticleScale = t1->mParticleScale;
    unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 312);
    pEffect->mKillNo = (t2 & 0xFFFF00000000ul) >> 32;
    pEffect->setParticleVolume(mpOwner->mParticleVolume);
    unsigned long t3 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEffect) + 312);
    unsigned long t4 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpOwner) + 320);
    unsigned long t5 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEffect) + 320);
    pEffect->mFilterVolume = t4;
    unsigned long t6 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpOwner) + 320);
    pEffect->mLifeFrameVolume = mpOwner->mLifeFrameVolume;
    pEffect->mStatus = ((mpOwner->mStatus & 128u) == 0) ? (pEffect->mStatus & 0xFFFFFF7Fu) : (pEffect->mStatus | 128u);
    pEffect->setParam(pEffectList, GroupFlag, MaterialFlag, Dir, Pos, Order, AxisType);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pEffect) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpOwner) + 16)) & 0x3FF0000u) | ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pEffect) + 16)) & 0xFC00FFFFu);
    pEffect->setChildUnitLevel(mpOwner);
}

__attribute__((weak)) bool cParticleGenerator::correctParticlePosCollision(MtVector3& Pos, MtVector3& Ofs, MtVector3& Dir, bool DirFlag) {
    DDON_STUB("cParticleGenerator::correctParticlePosCollision")
    return {};
}

__attribute__((weak)) u32 cParticleGenerator::moveParticlePosStandardCollision(cParticleMoveCommon* pParticleMove, const MtVector3& OldPos, const MtVector3& OldSpeedVec, MtVector3& Pos, MtVector3& SpeedVec) {
    DDON_STUB("cParticleGenerator::moveParticlePosStandardCollision")
    return {};
}

__attribute__((weak)) u32 cParticleGenerator::calcParticleMovePathStripPos(cParticleMovePathStrip* pParticleMove, MtVector3& Pos, u32 DataIndex) {
    DDON_STUB("cParticleGenerator::calcParticleMovePathStripPos")
    return {};
}

__attribute__((weak)) void cParticleGenerator::updateParticleMovePathStripDistance(cParticleMovePathStrip* pParticleMove, u32 DataIndex) {
    if (pParticleMove->mMoveStatus & cParticle::PTCL_MOVE_STATUS_CALC_PATH_REACH_CONTROL) {
        rEffectList::EFL_MOVE_PATH_STRIP* pMovePathStripParam =
            static_cast<rEffectList::EFL_MOVE_PATH_STRIP*>(mpMoveParam);
        s32 frame = pParticleMove->mReachFrame;
        s32 timer = pParticleMove->mReachTimer;
        if (pMovePathStripParam->PathStripFlag & rEffectStrip::STRIP_FLAG_PATH_LOOP) {
            if (pParticleMove->mMoveStatus & cParticle::PTCL_MOVE_STATUS_CALC_PATH_REACH) {
                ++timer;
                if (static_cast<u32>(timer) >= static_cast<u32>(frame))
                    timer = 0;
            } else {
                --timer;
                if (timer <= 0)
                    timer = frame;
            }
        } else {
            if (pParticleMove->mMoveStatus & cParticle::PTCL_MOVE_STATUS_CALC_PATH_REACH) {
                ++timer;
                if (static_cast<u32>(timer) > static_cast<u32>(frame))
                    timer = frame;
            } else {
                --timer;
                if (timer < 0)
                    timer = 0;
            }
        }
    
        // workaround
        rEffectStrip* t1 = *reinterpret_cast<rEffectStrip**>(reinterpret_cast<u8*>(mpResourceInfo) + 0x38);
        u32 t2 = pMovePathStripParam->PathStripPartsNo;
        // workaround
        u8* t3 = *reinterpret_cast<u8**>(reinterpret_cast<u8*>(t1) + 0x70);
        u32 t4 = reinterpret_cast<rEffectStrip::PARTS_PARAM*>(
            t3 + reinterpret_cast<u32*>(t3)[t2])->VertexNum
            + ((pMovePathStripParam->PathStripFlag & rEffectStrip::STRIP_FLAG_PATH_LOOP) != 0) - 1;
        pParticleMove->mDistance[DataIndex] =
            reinterpret_cast<f32*>(mpPath + 1)[t4 * pMovePathStripParam->PathCurveDivideNum - 1]
            * pMovePathStripParam->ReachCurve.easeIn(static_cast<f32>(timer) / static_cast<f32>(frame));
        pParticleMove->mReachTimer = timer;
    } else {
        pParticleMove->mDistance[DataIndex] =
            pParticleMove->mDistance[DataIndex ^ 1] + pParticleMove->mSpeed;
    }
}

__attribute__((weak)) u32 cParticleGenerator::calcParticleMovePathChainPos(cParticleMovePathChain* pParticleMove, MtVector3& Pos, u32 DataIndex, u32 PathDataIndex) {
    DDON_STUB("cParticleGenerator::calcParticleMovePathChainPos")
    return {};
}

__attribute__((weak)) u32 cParticleGenerator::calcParticleMovePathKeyframePos(cParticleMovePathKeyframe* pParticleMove, const MtVector3& Ofs, MtVector3& Pos) {
    DDON_STUB("cParticleGenerator::calcParticleMovePathKeyframePos")
    return {};
}

__attribute__((weak)) u32 cParticleGenerator::calcParticleMovePathLinePos(cParticleMovePathLine* pParticleMove, MtVector3& Pos, u32 DataIndex) {
    DDON_STUB("cParticleGenerator::calcParticleMovePathLinePos")
    return {};
}

__attribute__((weak)) MtVector3 cParticleGenerator::calcParticleMovePathRangeStripPos(cEffectStrip& Strip, const MtVector3& Ofs) {
    DDON_STUB("cParticleGenerator::calcParticleMovePathRangeStripPos")
    __builtin_unreachable();
}

__attribute__((weak)) void cParticleGenerator::shiftParticleMoveAdd(cParticle* pParticle, cParticleMoveAdd* pParticleMove, const MtVector3& SpeedVec) {
    DDON_STUB("cParticleGenerator::shiftParticleMoveAdd")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::calcPathStripLength(bool InitFlag) {
    DDON_STUB("cParticleGenerator::calcPathStripLength")
    /* stub */
}

__attribute__((weak)) f32 cParticleGenerator::getPathStripLengthHermite(f32* LengthArray, MtVector3* PosArray, f32 BaseLength, u32 DivideNum) {
    DDON_STUB("cParticleGenerator::getPathStripLengthHermite")
    return {};
}

__attribute__((weak)) void cParticleGenerator::initPathChain() {
    DDON_STUB("cParticleGenerator::initPathChain")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::movePathChain() {
    DDON_STUB("cParticleGenerator::movePathChain")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleMoveCommon(cParticleMoveCommon* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleMoveCommon")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleMoveNone(cParticle* pParticle, cParticleMoveNone* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleMoveNone")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleMoveAdd(cParticle* pParticle, cParticleMoveAdd* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleMoveAdd")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleMoveAddFast(cParticle* pParticle, cParticleMoveAdd* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleMoveAddFast")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleMoveMul(cParticle* pParticle, cParticleMoveMul* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleMoveMul")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleMoveMulFast(cParticle* pParticle, cParticleMoveMul* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleMoveMulFast")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleMovePathStrip(cParticle* pParticle, cParticleMovePathStrip* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleMovePathStrip")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleMovePathChain(cParticle* pParticle, cParticleMovePathChain* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleMovePathChain")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleMovePathKeyframe(cParticle* pParticle, cParticleMovePathKeyframe* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleMovePathKeyframe")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleMovePathLine(cParticle* pParticle, cParticleMovePathLine* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleMovePathLine")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::initParticleMoveSpinCommon(cParticle* pParticle, cParticleMoveSpin* pParticleMove, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGenerator::initParticleMoveSpinCommon")
    /* stub */
}

__attribute__((weak)) bool cParticleGenerator::moveParticleMoveNone(cParticle* pParticle, cParticleMoveNone* pParticleMove, bool ConstUpdateMode) {
    DDON_STUB("cParticleGenerator::moveParticleMoveNone")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::moveParticleMoveAdd(cParticle* pParticle, cParticleMoveAdd* pParticleMove) {
    DDON_STUB("cParticleGenerator::moveParticleMoveAdd")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::moveParticleMoveAddFast(cParticle* pParticle, cParticleMoveAdd* pParticleMove) {
    DDON_STUB("cParticleGenerator::moveParticleMoveAddFast")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::moveParticleMoveMul(cParticle* pParticle, cParticleMoveMul* pParticleMove, bool CollisionFlag) {
    DDON_STUB("cParticleGenerator::moveParticleMoveMul")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::moveParticleMoveMulFast(cParticle* pParticle, cParticleMoveMul* pParticleMove) {
    DDON_STUB("cParticleGenerator::moveParticleMoveMulFast")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::moveParticleMovePathStrip(cParticle* pParticle, cParticleMovePathStrip* pParticleMove, bool ConstUpdateMode) {
    DDON_STUB("cParticleGenerator::moveParticleMovePathStrip")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::moveParticleMovePathChain(cParticle* pParticle, cParticleMovePathChain* pParticleMove, bool ConstUpdateMode) {
    DDON_STUB("cParticleGenerator::moveParticleMovePathChain")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::moveParticleMovePathKeyframe(cParticle* pParticle, cParticleMovePathKeyframe* pParticleMove, bool ConstUpdateMode) {
    DDON_STUB("cParticleGenerator::moveParticleMovePathKeyframe")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::moveParticleMovePathLine(cParticle* pParticle, cParticleMovePathLine* pParticleMove, bool ConstUpdateMode) {
    DDON_STUB("cParticleGenerator::moveParticleMovePathLine")
    return {};
}

__attribute__((weak)) bool cParticleGenerator::moveParticleMoveSpinCommon(cParticle* pParticle, cParticleMoveSpin* pParticleMove, bool CollisionFlag) {
    DDON_STUB("cParticleGenerator::moveParticleMoveSpinCommon")
    return {};
}

__attribute__((weak)) void cParticleGenerator::correctParticleMoveSpin(cParticle* pParticle, cParticleMoveSpin* pParticleMove) {
    DDON_STUB("cParticleGenerator::correctParticleMoveSpin")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleMoveNoneLoop() {
    DDON_STUB("cParticleGenerator::moveParticleMoveNoneLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleMoveAddLoop() {
    DDON_STUB("cParticleGenerator::moveParticleMoveAddLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleMoveAddFastLoop() {
    DDON_STUB("cParticleGenerator::moveParticleMoveAddFastLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleMoveMulLoop() {
    DDON_STUB("cParticleGenerator::moveParticleMoveMulLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleMoveMulFastLoop() {
    DDON_STUB("cParticleGenerator::moveParticleMoveMulFastLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleMovePathStripLoop() {
    DDON_STUB("cParticleGenerator::moveParticleMovePathStripLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleMovePathChainLoop() {
    DDON_STUB("cParticleGenerator::moveParticleMovePathChainLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleMovePathKeyframeLoop() {
    DDON_STUB("cParticleGenerator::moveParticleMovePathKeyframeLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleMovePathLineLoop() {
    DDON_STUB("cParticleGenerator::moveParticleMovePathLineLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleMoveCustomLoop() {
    DDON_STUB("cParticleGenerator::moveParticleMoveCustomLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleMoveSpinLoop() {
    DDON_STUB("cParticleGenerator::moveParticleMoveSpinLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleMoveSpinFastLoop() {
    DDON_STUB("cParticleGenerator::moveParticleMoveSpinFastLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleLifeFrameLoop() {
    DDON_STUB("cParticleGenerator::moveParticleLifeFrameLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleLifeKeyframeLoop() {
    DDON_STUB("cParticleGenerator::moveParticleLifeKeyframeLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleLifeHideframeLoop() {
    DDON_STUB("cParticleGenerator::moveParticleLifeHideframeLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGenerator::moveParticleLifeCurveframeLoop() {
    DDON_STUB("cParticleGenerator::moveParticleLifeCurveframeLoop")
    /* stub */
}

inline cParticleGenerator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGenerator::MyDTI cParticleGenerator::DTI("cParticleGenerator", &::cParticleManager::DTI, 560ul, 0u, 1u);

MtObject* cParticleGenerator::MyDTI::newInstance() const {
    return nullptr;
}

