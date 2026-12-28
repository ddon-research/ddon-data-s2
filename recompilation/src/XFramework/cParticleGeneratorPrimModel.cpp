// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include "cParticleGeneratorPrimModel.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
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

using f32 = float;
using u32 = unsigned int;
namespace nEffect { f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, f32 Rate); }
using u32 = unsigned int;
namespace nEffect { MtColor calcKeyframeColor(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32 Rate); }
using u32 = unsigned int;
namespace nEffect { MtVector3 calcKeyframeVector3(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, const MtFloat3& Rate, u32* pStatus); }

inline cParticleGeneratorPrimModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorPrimModel::MyDTI cParticleGeneratorPrimModel::DTI("cParticleGeneratorPrimModel", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorPrimModel::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorPrimModel;
}

void* cParticleGeneratorPrimModel::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorPrimModel::DTI)->memAlloc(sz, align, cParticleGeneratorPrimModel::DTI.mID);
}

cParticleGeneratorPrimModel::cParticleGeneratorPrimModel() {
}

cParticleGeneratorPrimModel::~cParticleGeneratorPrimModel() {
}

bool cParticleGeneratorPrimModel::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        rEffectList::EFL_PARTICLE_PRIM_MODEL* pPrimModelParam = static_cast<rEffectList::EFL_PARTICLE_PRIM_MODEL*>(mpParticleParam);
        if (pPrimModelParam->TexScrollParamOffset != 0) {
            return constructParticleMapping(368u, 32u);
        } else {
            return constructParticleMapping(368u, 0u);
        }
    } else {
        return false;
    }
}

void cParticleGeneratorPrimModel::initParam() {
    cParticleGenerator::initParam();
    rEffectList::EFL_PARTICLE_PRIM_MODEL* pPrimModelParam = static_cast<rEffectList::EFL_PARTICLE_PRIM_MODEL*>(mpParticleParam);
    mParticleRotOrder = pPrimModelParam->RotOrder;
    mParticleDirAxisType = pPrimModelParam->DirAxisType;
    if (mParticleDirAxisType != 6) {
        mParticleFlagBase |= cParticle::PTCL_FLAG_DEPEND_DIR;
    }
    mDrawType = initCullingParam() ? DRAW_TYPE_CULLING_PRIM_MODEL : DRAW_TYPE_PRIM_MODEL;
    mSubPosDistCoef = pPrimModelParam->SubPosDistCoef;
    mPrimModelType = pPrimModelParam->PrimModelType;
    mProjectionType = pPrimModelParam->ProjectionType;
    u32 t0 = pPrimModelParam->ColorPlaceType;
    initColor(static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->ColorFlag, static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->Color);
    if (t0 != 0) {
        mPlaceColor[0] = pPrimModelParam->PlaceColor[0];
        mPlaceColor[1] = pPrimModelParam->PlaceColor[1];
        mpOrgPlaceColor = pPrimModelParam->PlaceColor;
    }
}

bool cParticleGeneratorPrimModel::allocMemory() {
    rEffectList::EFL_PARTICLE_PRIM_MODEL* pPrimModelParam = static_cast<rEffectList::EFL_PARTICLE_PRIM_MODEL*>(mpParticleParam);
    u32 primModelDrawVertexNum = (pPrimModelParam->RotDrawEnd - pPrimModelParam->RotDrawStart) * 2 + 4;
    // workaround
    u32 drawBuffSize = primModelDrawVertexNum * sizeof(MtVector3);
    if (pPrimModelParam->PrimModelType == rEffectList::PRIM_MODEL_TYPE_TEX_SPHERE && pPrimModelParam->ProjectionType == rEffectList::SPHERE_PROJ_TYPE_XZ_PLANE) {
        drawBuffSize = primModelDrawVertexNum * (sizeof(MtVector3) + sizeof(nPrim::TexCoord));
    }
    if (pPrimModelParam->NormAttenuateFlag) {
        drawBuffSize += (primModelDrawVertexNum * sizeof(s32) + 15) & ~15;
    }
    if (mpOwner->updateDrawBuffSize(drawBuffSize)) {
        return initParticleMoveParam(0);
    }
    return false;
}

void cParticleGeneratorPrimModel::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

void cParticleGeneratorPrimModel::updateConst() {
    this->cParticleGenerator::updateConst();
    updateConstParticleMatrixLoop();
}

void cParticleGeneratorPrimModel::draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    if (pDrawBuff == nullptr) {
        return;
    }
    if ((mDrawType & 255u) == 6) {
        switch (mPrimModelType) {
            case 0:
            {
                drawParticlePrimModelRingLoop(pDraw, Transparency, pDrawBuff);
                break;
            }
            case 1:
            {
                drawParticlePrimModelTexRingLoop(pDraw, Transparency, pDrawBuff);
                break;
            }
            case 2:
            {
                drawParticlePrimModelSphereLoop(pDraw, Transparency, pDrawBuff);
                break;
            }
            case 3:
            {
                if (mProjectionType != 0) {
                    drawParticlePrimModelTexSphereXZLoop(pDraw, Transparency, pDrawBuff);
                } else {
                    drawParticlePrimModelTexSphereLoop(pDraw, Transparency, pDrawBuff);
                }
                break;
            }
            case 4:
            {
                drawParticlePrimModelGridLoop(pDraw, Transparency, pDrawBuff);
                break;
            }
            case 5:
            {
                drawParticlePrimModelTexGridLoop(pDraw, Transparency, pDrawBuff);
                break;
            }
            default:
            {
                break;
            }
        }
    } else {
        switch (mPrimModelType) {
            case 0:
            {
                drawParticleCullingPrimModelRingLoop(pDraw, Transparency, pDrawBuff);
                break;
            }
            case 1:
            {
                drawParticleCullingPrimModelTexRingLoop(pDraw, Transparency, pDrawBuff);
                break;
            }
            case 2:
            {
                drawParticleCullingPrimModelSphereLoop(pDraw, Transparency, pDrawBuff);
                break;
            }
            case 3:
            {
                if (mProjectionType != 0) {
                    drawParticleCullingPrimModelTexSphereXZLoop(pDraw, Transparency, pDrawBuff);
                } else {
                    drawParticleCullingPrimModelTexSphereLoop(pDraw, Transparency, pDrawBuff);
                }
                break;
            }
            case 4:
            {
                drawParticleCullingPrimModelGridLoop(pDraw, Transparency, pDrawBuff);
                break;
            }
            case 5:
            {
                drawParticleCullingPrimModelTexGridLoop(pDraw, Transparency, pDrawBuff);
                break;
            }
            default:
            {
                break;
            }
        }
    }
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawParticlePrimModelRingLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPrimModel::drawParticlePrimModelRingLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawParticlePrimModelTexRingLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPrimModel::drawParticlePrimModelTexRingLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawParticlePrimModelSphereLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPrimModel::drawParticlePrimModelSphereLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawParticlePrimModelTexSphereLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPrimModel::drawParticlePrimModelTexSphereLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawParticlePrimModelTexSphereXZLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPrimModel::drawParticlePrimModelTexSphereXZLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawParticlePrimModelGridLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPrimModel::drawParticlePrimModelGridLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawParticlePrimModelTexGridLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPrimModel::drawParticlePrimModelTexGridLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawParticleCullingPrimModelRingLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPrimModel::drawParticleCullingPrimModelRingLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawParticleCullingPrimModelTexRingLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPrimModel::drawParticleCullingPrimModelTexRingLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawParticleCullingPrimModelSphereLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPrimModel::drawParticleCullingPrimModelSphereLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawParticleCullingPrimModelTexSphereLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPrimModel::drawParticleCullingPrimModelTexSphereLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawParticleCullingPrimModelTexSphereXZLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPrimModel::drawParticleCullingPrimModelTexSphereXZLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawParticleCullingPrimModelGridLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPrimModel::drawParticleCullingPrimModelGridLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawParticleCullingPrimModelTexGridLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPrimModel::drawParticleCullingPrimModelTexGridLoop")
    /* stub */
}

__attribute__((weak)) bool cParticleGeneratorPrimModel::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorPrimModel::initParticle")
    return {};
}

bool cParticleGeneratorPrimModel::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch4();
        if (moveParticlePrimModel(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
    if (getColorCorrectType() != 0) {
        for (cPrimModel* pPrimModel = static_cast<cPrimModel*>(mpMoveTopParticle); pPrimModel != nullptr; pPrimModel = static_cast<cPrimModel*>(pPrimModel->getNext())) {
            mpOwner->correctColorIntensity(this, pPrimModel->getCurColorPtr(), 2, pPrimModel->getCurIntIntensityPtr());
        }
    }
    if (mParticleCullingOffset != 0 && mpMoveTopParticle != nullptr) {
        moveParticlePrimModelCullingLoop();
    }
    return true;
}

bool cParticleGeneratorPrimModel::moveParticlePrimModel(cParticle* pParticle) {
    cPrimModel* pPrimModel = static_cast<cPrimModel*>(pParticle);
    u32 particleFlag = pParticle->getFlag();
    if (pParticle->isAnimEnable()) {
        if (!moveParticleAnim(pParticle, pPrimModel->getAnim(), pPrimModel->getPatNoKeyframeRate())) {
            return false;
        }
        pPrimModel->updatePatNoRate();
    } else if (pPrimModel->isTexScroll()) {
        moveParticleTexScroll(pParticle, static_cast<rEffectList::EFL_PARTICLE_PRIM_MODEL*>(mpParticleParam)->getTexScrollParam(), pPrimModel->getTexScrollWorkOffset());
    }
    moveParticleIntensity(pParticle);
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->getKeyframeColorParam();
        pPrimModel->setSrcHeadColor(::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pPrimModel->getSrcHeadColorKeyframeRate()));
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_PLACE_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_PRIM_MODEL*>(mpParticleParam)->getKeyframePlaceColorParam();
        pPrimModel->setSrcPlaceColor(::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pPrimModel->getSrcPlaceColorKeyframeRate()));
    }
    if ((particleFlag & cParticle::PTCL_FLAG_UPDATE_LIFE) != 0) {
        f32 lifeRate = getParticleLifeCommon(pParticle)->mLifeRate;
        pPrimModel->setCurHeadColor(calcLifeColor(pPrimModel->getSrcHeadColor(), lifeRate));
        if (pPrimModel->isColorPlace()) {
            pPrimModel->setCurPlaceColor(calcLifeColor(pPrimModel->getSrcPlaceColor(), lifeRate));
        } else {
            pPrimModel->setCurPlaceColor(pPrimModel->getCurHeadColor());
        }
    } else {
        pPrimModel->updateCurHeadColor();
        pPrimModel->updateCurPlaceColor();
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_SCALE) != 0) {
        if (!moveParticleScale(pParticle, 0.0f)) {
            return false;
        }
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_MODEL_SCALE) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_PRIM_MODEL*>(mpParticleParam)->getKeyframeModelScaleParam();
        pPrimModel->setCurModelScale(::nEffect::calcKeyframeVector3(pIndex, getKeyframeTimer(pIndex, pParticle), pPrimModel->getModelScaleKeyframeRate(), nullptr));
    } else {
        pPrimModel->updateModelScale();
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_ROT) != 0) {
        moveParticleRot(pPrimModel, static_cast<rEffectList::EFL_PARTICLE_PRIM_MODEL*>(mpParticleParam)->KeyframeRotParamOffset, static_cast<rEffectList::EFL_PARTICLE_PRIM_MODEL*>(mpParticleParam)->RotAddCoef);
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_UPPER_RADIUS) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_PRIM_MODEL*>(mpParticleParam)->getKeyframeUpperRadiusParam();
        pPrimModel->setCurUpperRadius(::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pPrimModel->getUpperRadiusKeyframeRate()));
    } else {
        pPrimModel->updateUpperRadius();
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_LOWER_RADIUS) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_PRIM_MODEL*>(mpParticleParam)->getKeyframeLowerRadiusParam();
        pPrimModel->setCurLowerRadius(::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pPrimModel->getLowerRadiusKeyframeRate()));
    } else {
        pPrimModel->updateLowerRadius();
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_UPPER_HEIGHT) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_PRIM_MODEL*>(mpParticleParam)->getKeyframeUpperHeightParam();
        pPrimModel->setCurUpperHeight(::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pPrimModel->getUpperHeightKeyframeRate()));
    } else {
        pPrimModel->updateUpperHeight();
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_LOWER_HEIGHT) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_PRIM_MODEL*>(mpParticleParam)->getKeyframeLowerHeightParam();
        pPrimModel->setCurLowerHeight(::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pPrimModel->getLowerHeightKeyframeRate()));
    } else {
        pPrimModel->updateLowerHeight();
    }
    pPrimModel->setCurDir(getParticleMoveCommon(pParticle)->mCurDir.normalize());
    if (isConstUpdate()) {
        pPrimModel->setOldDir(pPrimModel->getCurDir());
    }
    return true;
}

void cParticleGeneratorPrimModel::moveParticlePrimModelCullingLoop() {
    cPrimModel* pPrimModel = static_cast<cPrimModel*>(mpMoveTopParticle);
    while (pPrimModel != nullptr) {
        pPrimModel->prefetch3();
        MtMatrix wmat = calcParticleMatrix(pPrimModel->getFlag(), pPrimModel->getCurRot(), pPrimModel->getCurDir(), pPrimModel->getCurModelScale());
        getParticleCulling(pPrimModel)->move(pPrimModel->getCurDataIndex(), wmat);
        pPrimModel = static_cast<cPrimModel*>(pPrimModel->getNext());
    }
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawPrimModelRingAttenuate(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam, const MtVector3& CameraPos) {
    DDON_STUB("cParticleGeneratorPrimModel::drawPrimModelRingAttenuate")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawPrimModelRing(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam) {
    DDON_STUB("cParticleGeneratorPrimModel::drawPrimModelRing")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawPrimModelTexRingAttenuate(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam, const MtVector3& CameraPos) {
    DDON_STUB("cParticleGeneratorPrimModel::drawPrimModelTexRingAttenuate")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawPrimModelTexRing(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam) {
    DDON_STUB("cParticleGeneratorPrimModel::drawPrimModelTexRing")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawPrimModelSphereAttenuate(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam, const MtVector3& CameraPos) {
    DDON_STUB("cParticleGeneratorPrimModel::drawPrimModelSphereAttenuate")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawPrimModelSphere(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam) {
    DDON_STUB("cParticleGeneratorPrimModel::drawPrimModelSphere")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawPrimModelTexSphereAttenuate(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam, const MtVector3& CameraPos) {
    DDON_STUB("cParticleGeneratorPrimModel::drawPrimModelTexSphereAttenuate")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawPrimModelTexSphere(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam) {
    DDON_STUB("cParticleGeneratorPrimModel::drawPrimModelTexSphere")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawPrimModelTexSphereXZAttenuate(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam, const MtVector3& CameraPos) {
    DDON_STUB("cParticleGeneratorPrimModel::drawPrimModelTexSphereXZAttenuate")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawPrimModelTexSphereXZ(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam) {
    DDON_STUB("cParticleGeneratorPrimModel::drawPrimModelTexSphereXZ")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawPrimModelGrid(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam) {
    DDON_STUB("cParticleGeneratorPrimModel::drawPrimModelGrid")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawPrimModelTexGrid(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam) {
    DDON_STUB("cParticleGeneratorPrimModel::drawPrimModelTexGrid")
    /* stub */
}

bool cParticleGeneratorPrimModel::setPrimModelVertexPattern(cPrimModel* pPrimModel, nPrim::TexCoord* pCoord) {
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
    if (pPrimModel->isAnimEnable()) {
        rEffectAnim::SEQ_PAT* pSeqPat = pPrimModel->getSeqPat(mpResourceInfo->getAnim(), mTimeInterpolationRate);
        u0 = pSeqPat->U0;
        v0 = pSeqPat->V0;
        u1 = pSeqPat->U1;
        v1 = pSeqPat->V1;
    } else {
        MtFloat2 uv;
        if (pPrimModel->isTexScroll()) {
            uv = pPrimModel->interpolateTexScrollOffset(mTimeInterpolationRate);
        } else {
            uv = MtFloat2::Zero;
        }
        u0 = uv.x;
        u1 = uv.x + 1.0f;
        v0 = uv.y;
        v1 = uv.y + 1.0f;
    }
    u32 animFlag = pPrimModel->getAnim()->getAnimFlag();
    if ((animFlag & rEffectAnim::ANIM_FLAG_HFLIP) != 0) {
        f32 tmp = u0;
        u0 = u1;
        u1 = tmp;
    }
    if ((animFlag & rEffectAnim::ANIM_FLAG_VFLIP) != 0) {
        f32 tmp = v0;
        v0 = v1;
        v1 = tmp;
    }
    if ((animFlag & rEffectAnim::ANIM_FLAG_ROT) != 0) {
        pCoord[0].u = pCoord[1].u = u1;
        pCoord[0].v = pCoord[2].v = v0;
        pCoord[2].u = pCoord[3].u = u0;
        pCoord[1].v = pCoord[3].v = v1;
        return true;
    } else {
        pCoord[0].u = pCoord[2].u = u0;
        pCoord[0].v = pCoord[1].v = v0;
        pCoord[1].u = pCoord[3].u = u1;
        pCoord[2].v = pCoord[3].v = v1;
        return false;
    }
}

const MtDTI& cParticleGeneratorPrimModel::getDTI() const {
    return cParticleGeneratorPrimModel::DTI;
}

