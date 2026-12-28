// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cParticleGeneratorPolygon.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeomOBB.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "cDraw.h"
#include "cEffect.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "cParticleManager.h"
#include "cPrim.h"
#include "nEffect.h"
#include "nPrim.h"
#include "rCollisionHeightField.h"
#include "rEffectAnim.h"
#include "rEffectList.h"
#include "rTexture.h"
#include "sCollision.h"
#include "sEffect.h"
#include "sMain.h"
#include "sPrimitive.h"
#include "sUnit.h"
#include "uAdhesion.h"
#include "uBaseEffect.h"
#include "uEffect.h"
#include "uSynchroEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using f32 = float;
using u32 = unsigned int;
namespace nEffect { f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, f32 Rate); }
using u32 = unsigned int;
namespace nEffect { void calcFixViewInvMat(MtMatrix* pViewInvMat, u32 BillboardType); }
using u32 = unsigned int;
namespace nEffect { MtColor calcKeyframeColor(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32 Rate); }
using u32 = unsigned int;
namespace nEffect { void calcLookAtViewMat(MtMatrix* pViewInvMat, const MtVector3& Pos, const MtVector3& Up, u32 BillboardType); }
namespace nEffect { MtMatrix getViewInverseMat(cDraw* pDraw); }
namespace nEffect { MtVector4 getViewInversePos(cDraw* pDraw); }
using u32 = unsigned int;
namespace nEffect { MtVector3 calcKeyframeVector3(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, const MtFloat3& Rate, u32* pStatus); }

MtObject* cParticleGeneratorPolygon::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorPolygon;
}

void* cParticleGeneratorPolygon::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorPolygon::DTI)->memAlloc(sz, align, cParticleGeneratorPolygon::DTI.mID);
}

cParticleGeneratorPolygon::cParticleGeneratorPolygon() {
}

cParticleGeneratorPolygon::~cParticleGeneratorPolygon() {
}

bool cParticleGeneratorPolygon::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        rEffectList::EFL_PARTICLE_POLYGON* pPolygonParam = static_cast<rEffectList::EFL_PARTICLE_POLYGON*>(mpParticleParam);
        if (pPolygonParam->TexScrollParamOffset != 0) {
            return constructParticleMapping(288u, 32u);
        } else {
            return constructParticleMapping(288u, 0u);
        }
    } else {
        return false;
    }
}

void cParticleGeneratorPolygon::initParam() {
    cParticleGenerator::initParam();
    rEffectList::EFL_PARTICLE_POLYGON* pPolygonParam = static_cast<rEffectList::EFL_PARTICLE_POLYGON*>(mpParticleParam);
    mParticleRotOrder = pPolygonParam->RotOrder;
    mParticleRotAxisType = pPolygonParam->RotAxisType;
    mParticleDirAxisType = pPolygonParam->DirAxisType;
    if (mParticleDirAxisType != 6) {
        mParticleFlagBase |= cParticle::PTCL_FLAG_DEPEND_DIR;
    }
    mDrawType = initCullingParam() ? DRAW_TYPE_CULLING_POLYGON : DRAW_TYPE_POLYGON;
    initColor(static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->ColorFlag, static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->Color);
}

void cParticleGeneratorPolygon::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

void cParticleGeneratorPolygon::updateConst() {
    this->cParticleGenerator::updateConst();
    updateConstParticleMatrixLoop();
}

void cParticleGeneratorPolygon::draw(cDraw* pDraw, s32 Transparency, u8*) {
    if (mDrawType == 27) {
        drawParticleCullingPolygonLoop(pDraw, Transparency);
    } else {
        if (mDrawType == 2) {
            drawParticlePolygonLoop(pDraw, Transparency);
        }
    }
}

void cParticleGeneratorPolygon::drawParticlePolygonLoop(cDraw* pDraw, s32 Transparency) {
    cPrim* pPrim = sPrimitive::getInstance()->getCPrim(pDraw, static_cast<nDraw::PASS_TYPE>(mDrawPass), mpOwner);
    s32 otDepth = setPrimEnv(pDraw, pPrim);
    u32 skipMask = getLODSkipMask(pDraw);
    setTexture(pPrim);
    f32 inpRate = mTimeInterpolationRate;
    s32 intInpRate = mIntTimeInterpolationRate;
    s32 zOfs = mpParticleParam->Zofs;
    bool lightingFlag = isLighting();
    cPolygonDrawParam drawParam(mpResourceInfo, static_cast<rEffectList::EFL_PARTICLE_POLYGON*>(mpParticleParam));
    cPolygon* pPolygon = static_cast<cPolygon*>(mpMoveTopParticle->skip(skipMask));
    cParticle* pNext;
    MtMatrix mat;
    MtVector3 pos;
    nPrim::Vertex vertex[4];
    if (drawParam.mBillboardType == 0) {
        if (drawParam.mDivideNum == 0) {
            while (pPolygon != nullptr) {
                pNext = pPolygon->prefetchNext2(skipMask);
                drawParam.mColor = pPolygon->interpolateColor(intInpRate);
                const s32 t0 = (drawParam.mColor.a * Transparency) >> 8;
                drawParam.mColor.a = t0;
                if (static_cast<u8>(t0) != 0) {
                    mat = calcParticleMatrix(pPolygon->getFlag(), pPolygon->interpolateRot(inpRate), pPolygon->interpolateDir(inpRate), pPolygon->interpolateScale(inpRate));
                    mat.setPos(pPolygon->interpolatePos(inpRate));
                    setPolygonVertex(pPolygon, vertex, mat, drawParam);
                    pPrim->drawPolyFT4(vertex[0], vertex[1], vertex[2], vertex[3], pPolygon->getMaterial(), zOfs, otDepth, pPolygon->getVolumeBlendRate(), lightingFlag);
                }
                pPolygon = static_cast<cPolygon*>(pNext);
            }
        } else {
            MtVector4 viewPos = ::nEffect::getViewInversePos(pDraw);
            while (pPolygon != nullptr) {
                pNext = pPolygon->prefetchNext2(skipMask);
                drawParam.mColor = pPolygon->interpolateColor(intInpRate);
                const s32 t0 = (drawParam.mColor.a * Transparency) >> 8;
                drawParam.mColor.a = t0;
                if (static_cast<u8>(t0) != 0) {
                    mat = calcParticleMatrix(pPolygon->getFlag(), pPolygon->interpolateRot(inpRate), pPolygon->interpolateDir(inpRate), pPolygon->interpolateScale(inpRate));
                    mat.setPos(pPolygon->interpolatePos(inpRate));
                    setPolygonVertex(pPolygon, vertex, mat, drawParam);
                    if (drawParam.mDivideDist == 0 || drawParam.mDivideDist > static_cast<u32>((viewPos - mat.m[3]).length())) {
                        drawDividePolygon(pPrim, pPolygon, vertex, zOfs, otDepth, drawParam.mDivideNum);
                    } else {
                        pPrim->drawPolyFT4(vertex[0], vertex[1], vertex[2], vertex[3], pPolygon->getMaterial(), zOfs, otDepth, pPolygon->getVolumeBlendRate(), lightingFlag);
                    }
                }
                pPolygon = static_cast<cPolygon*>(pNext);
            }
        }
    } else {
        MtMatrix viewInvMat = ::nEffect::getViewInverseMat(pDraw);
        MtVector3 up = viewInvMat.m[1].normalize();
        ::nEffect::calcFixViewInvMat(&viewInvMat, drawParam.mBillboardType);
        if (drawParam.mDivideNum == 0) {
            while (pPolygon != nullptr) {
                pNext = pPolygon->prefetchNext2(skipMask);
                drawParam.mColor = pPolygon->interpolateColor(intInpRate);
                const s32 t0 = (drawParam.mColor.a * Transparency) >> 8;
                drawParam.mColor.a = t0;
                if (static_cast<u8>(t0) != 0) {
                    mat = calcParticleMatrix(pPolygon->getFlag(), pPolygon->interpolateRot(inpRate), pPolygon->interpolateDir(inpRate), pPolygon->interpolateScale(inpRate));
                    if (drawParam.mBillboardLookAt) {
                        pos = pPolygon->interpolatePos(inpRate);
                        ::nEffect::calcLookAtViewMat(&viewInvMat, pos, up, drawParam.mBillboardType);
                        mat *= viewInvMat;
                        _mm_storeu_ps(&mat.m[3].x, _mm_setr_ps(pos.x, pos.y, pos.z, 1.0f));
                    } else {
                        if (drawParam.mBillboardOrder) {
                            mat = viewInvMat * mat;
                        } else {
                            mat *= viewInvMat;
                        }
                        mat.setPos(pPolygon->interpolatePos(inpRate));
                    }
                    setPolygonVertex(pPolygon, vertex, mat, drawParam);
                    pPrim->drawPolyFT4(vertex[0], vertex[1], vertex[2], vertex[3], pPolygon->getMaterial(), zOfs, otDepth, pPolygon->getVolumeBlendRate(), lightingFlag);
                }
                pPolygon = static_cast<cPolygon*>(pNext);
            }
        } else {
            MtVector4 viewPos = ::nEffect::getViewInversePos(pDraw);
            while (pPolygon != nullptr) {
                pNext = pPolygon->prefetchNext2(skipMask);
                drawParam.mColor = pPolygon->interpolateColor(intInpRate);
                const s32 t0 = (drawParam.mColor.a * Transparency) >> 8;
                drawParam.mColor.a = t0;
                if (static_cast<u8>(t0) != 0) {
                    mat = calcParticleMatrix(pPolygon->getFlag(), pPolygon->interpolateRot(inpRate), pPolygon->interpolateDir(inpRate), pPolygon->interpolateScale(inpRate));
                    if (drawParam.mBillboardLookAt) {
                        pos = pPolygon->interpolatePos(inpRate);
                        ::nEffect::calcLookAtViewMat(&viewInvMat, pos, up, drawParam.mBillboardType);
                        mat *= viewInvMat;
                        _mm_storeu_ps(&mat.m[3].x, _mm_setr_ps(pos.x, pos.y, pos.z, 1.0f));
                    } else {
                        if (drawParam.mBillboardOrder) {
                            mat = viewInvMat * mat;
                        } else {
                            mat *= viewInvMat;
                        }
                        mat.setPos(pPolygon->interpolatePos(inpRate));
                    }
                    setPolygonVertex(pPolygon, vertex, mat, drawParam);
                    if (drawParam.mDivideDist == 0 || drawParam.mDivideDist > static_cast<u32>((viewPos - mat.m[3]).length())) {
                        drawDividePolygon(pPrim, pPolygon, vertex, zOfs, otDepth, drawParam.mDivideNum);
                    } else {
                        pPrim->drawPolyFT4(vertex[0], vertex[1], vertex[2], vertex[3], pPolygon->getMaterial(), zOfs, otDepth, pPolygon->getVolumeBlendRate(), lightingFlag);
                    }
                }
                pPolygon = static_cast<cPolygon*>(pNext);
            }
        }
    }
}

__attribute__((weak)) void cParticleGeneratorPolygon::drawParticleCullingPolygonLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorPolygon::drawParticleCullingPolygonLoop")
    /* stub */
}

__attribute__((weak)) bool cParticleGeneratorPolygon::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorPolygon::initParticle")
    return {};
}

bool cParticleGeneratorPolygon::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch3();
        if (moveParticlePolygon(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
    if (getColorCorrectType() != 0) {
        for (cPolygon* pPolygon = static_cast<cPolygon*>(mpMoveTopParticle); pPolygon != nullptr; pPolygon = static_cast<cPolygon*>(pPolygon->getNext())) {
            mpOwner->correctColorIntensity(this, pPolygon->getCurColorPtr(), 1, pPolygon->getCurIntIntensityPtr());
        }
    }
    if (mParticleCullingOffset != 0 && mpMoveTopParticle != nullptr) {
        moveParticlePolygonCullingLoop();
    }
    return true;
}

bool cParticleGeneratorPolygon::moveParticlePolygon(cParticle* pParticle) {
    cPolygon* pPolygon = static_cast<cPolygon*>(pParticle);
    u32 particleFlag = pParticle->getFlag();
    if (pParticle->isAnimEnable()) {
        if (!moveParticleAnim(pParticle, pPolygon->getAnim(), pPolygon->getPatNoKeyframeRate())) {
            return false;
        }
        pPolygon->updatePatNoRate();
    } else if (pPolygon->isTexScroll()) {
        moveParticleTexScroll(pParticle, static_cast<rEffectList::EFL_PARTICLE_POLYGON*>(mpParticleParam)->getTexScrollParam(), pPolygon->getTexScrollWorkOffset());
    }
    moveParticleIntensity(pParticle);
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->getKeyframeColorParam();
        pPolygon->setSrcColor(::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pPolygon->getSrcColorKeyframeRate()));
    }
    if ((particleFlag & cParticle::PTCL_FLAG_UPDATE_LIFE) != 0) {
        pPolygon->setCurColor(calcLifeColor(pPolygon->getSrcColor(), getParticleLifeCommon(pParticle)->mLifeRate));
    } else {
        pPolygon->updateCurColor();
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_SCALE) != 0) {
        if (!moveParticleScale(pParticle, 0.0f)) {
            return false;
        }
        pParticle->addFlag(cParticle::PTCL_FLAG_UPDATE_SIZE);
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_ROT) != 0) {
        moveParticleRot(pPolygon, static_cast<rEffectList::EFL_PARTICLE_POLYGON*>(mpParticleParam)->KeyframeRotParamOffset, static_cast<rEffectList::EFL_PARTICLE_POLYGON*>(mpParticleParam)->RotAddCoef);
        pParticle->addFlag(cParticle::PTCL_FLAG_UPDATE_SIZE);
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_WIDTH) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_POLYGON*>(mpParticleParam)->getKeyframeWidthParam();
        f32 size = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pPolygon->getWidthAdd());
        if (size < 0.0f) {
            size = 0.0f;
        }
        pPolygon->setCurWidth(size);
        pParticle->addFlag(cParticle::PTCL_FLAG_UPDATE_SIZE);
    } else if ((pParticle->getStatus() & cParticle::PTCL_STATUS_CALC_WIDTH) != 0) {
        f32 size = pPolygon->getNextWidth();
        if (size <= 0.0f) {
            return false;
        }
        pPolygon->setCurWidth(size);
        pParticle->addFlag(cParticle::PTCL_FLAG_UPDATE_SIZE);
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_HEIGHT) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_POLYGON*>(mpParticleParam)->getKeyframeHeightParam();
        f32 size = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pPolygon->getHeightAdd());
        if (size < 0.0f) {
            size = 0.0f;
        }
        pPolygon->setCurHeight(size);
        pParticle->addFlag(cParticle::PTCL_FLAG_UPDATE_SIZE);
    } else if ((pParticle->getStatus() & cParticle::PTCL_STATUS_CALC_HEIGHT) != 0) {
        f32 size = pPolygon->getNextHeight();
        if (size <= 0.0f) {
            return false;
        }
        pPolygon->setCurHeight(size);
        pParticle->addFlag(cParticle::PTCL_FLAG_UPDATE_SIZE);
    }
    pPolygon->setCurDir(getParticleMoveCommon(pParticle)->mCurDir.normalize());
    if (isConstUpdate()) {
        pPolygon->setOldDir(pPolygon->getCurDir());
        pParticle->addFlag(cParticle::PTCL_FLAG_UPDATE_SIZE);
    }
    return true;
}

void cParticleGeneratorPolygon::moveParticlePolygonCullingLoop() {
    cPolygon* pPolygon = static_cast<cPolygon*>(mpMoveTopParticle);
    while (pPolygon != nullptr) {
        pPolygon->prefetch3();
        MtMatrix wmat = calcParticleMatrix(pPolygon->getFlag(), pPolygon->getCurRot(), pPolygon->getCurDir(), pPolygon->getCurScale());
        getParticleCulling(pPolygon)->move(pPolygon->getCurDataIndex(), wmat);
        pPolygon = static_cast<cPolygon*>(pPolygon->getNext());
    }
}

__attribute__((weak)) void cParticleGeneratorPolygon::setPolygonVertex(cPolygon* pPolygon, nPrim::Vertex* pVertex, const MtMatrix& Wmat, const cPolygonDrawParam& DrawParam) {
    DDON_STUB("cParticleGeneratorPolygon::setPolygonVertex")
    /* stub */
}

void cParticleGeneratorPolygon::drawDividePolygon(cPrim* pPrim, cPolygon* pPolygon, nPrim::Vertex* pVertex, s32 Zofs, s32 OtDepth, u32 DivideNum) {
    nPrim::Material material = pPolygon->getMaterial();
    bool lightingFlag = isLighting();
    u32 vbRate = pPolygon->getVolumeBlendRate();
    u32 drawNum = DivideNum + 1;
    f32 orgU0, orgV0, orgU1, orgV1, u0, v0, u1, v1, divCoef, ofsU, ofsV;
    u0 = orgU0 = pVertex[0].tex_coord.u;
    v0 = orgV0 = pVertex[0].tex_coord.v;
    orgU1 = pVertex[1].tex_coord.u;
    orgV1 = pVertex[2].tex_coord.v;
    divCoef = 1.0f / drawNum;
    ofsU = (orgU1 - orgU0) * divCoef;
    ofsV = (orgV1 - orgV0) * divCoef;
    
    MtVector3 orgPos[4], pos[4], ofs01, ofs23, ofs02, ofs13;
    orgPos[0] = MtVector3(pVertex[0].pos);
    orgPos[1] = MtVector3(pVertex[1].pos);
    orgPos[2] = MtVector3(pVertex[2].pos);
    orgPos[3] = MtVector3(pVertex[3].pos);
    
    nPrim::Vertex vertex[4];
        vertex[0].col = vertex[1].col = vertex[2].col = vertex[3].col = pVertex->col;
    vertex[0].hdr_intensity = vertex[1].hdr_intensity = vertex[2].hdr_intensity = vertex[3].hdr_intensity = pVertex->hdr_intensity;
    vertex[0].normal = pVertex->normal;
    vertex[0].tangent = pVertex->tangent;
    vertex[0].binormal = pVertex->binormal;
    
    pos[0] = orgPos[0];
    pos[2] = orgPos[2];
    ofs01 = (orgPos[1] - orgPos[0]) * divCoef;
    ofs23 = (orgPos[3] - orgPos[2]) * divCoef;
    
    u32 uctr, vctr;
    for (uctr = 0; uctr < drawNum; uctr++) {
        if (uctr < DivideNum) {
            u1 = u0 + ofsU;
            pos[1] = pos[0] + ofs01;
            pos[3] = pos[2] + ofs23;
        } else {
            u1 = orgU1;
            pos[1] = orgPos[1];
            pos[3] = orgPos[3];
        }
        vertex[0].tex_coord.u = vertex[2].tex_coord.u = u0;
        vertex[1].tex_coord.u = vertex[3].tex_coord.u = u1;
    
        v0 = orgV0;
        vertex[0].pos = pos[0];
        vertex[1].pos = MtFloat3(pos[1]);
        ofs02 = (pos[2] - pos[0]) * divCoef;
        ofs13 = (pos[3] - pos[1]) * divCoef;
    
        for (vctr = 0; vctr < drawNum; vctr++) {
            if (vctr < DivideNum) {
                v1 = v0 + ofsV;
                vertex[2].pos = MtFloat3(pos[0] + ofs02 * (vctr + 1));
                vertex[3].pos = MtFloat3(pos[1] + ofs13 * (vctr + 1));
            } else {
                v1 = orgV1;
                                vertex[2].pos = MtFloat3(pos[2]);
                vertex[3].pos = MtFloat3(pos[3]);
            }
            vertex[0].tex_coord.v = vertex[1].tex_coord.v = v0;
            vertex[2].tex_coord.v = vertex[3].tex_coord.v = v1;
    
            pPrim->drawPolyFT4(vertex[0], vertex[1], vertex[2], vertex[3], material, Zofs, OtDepth, vbRate, lightingFlag);
    
            vertex[0].pos = vertex[2].pos;
            vertex[1].pos = vertex[3].pos;
            v0 = v1;
        }
    
        pos[0] = pos[1];
        pos[2] = pos[3];
        u0 = u1;
    }
}

MtObject* cParticleGeneratorClothPolygon::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorClothPolygon;
}

void* cParticleGeneratorClothPolygon::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorClothPolygon::DTI)->memAlloc(sz, align, cParticleGeneratorClothPolygon::DTI.mID);
}

cParticleGeneratorClothPolygon::cParticleGeneratorClothPolygon() {
}

cParticleGeneratorClothPolygon::~cParticleGeneratorClothPolygon() {
}

bool cParticleGeneratorClothPolygon::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (!cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return false;
    }
    rEffectList::EFL_PARTICLE_CLOTH_POLYGON* pClothPolygonParam = static_cast<rEffectList::EFL_PARTICLE_CLOTH_POLYGON*>(mpParticleParam);
    u32 size = (224 + (pClothPolygonParam->ChainVertexNum * 64 + 16) * pClothPolygonParam->ChainNum + (pClothPolygonParam->ChainVertexNum + pClothPolygonParam->ChainNum) * 4 + 15) & ~15u;
    return constructParticleMapping(288, size);
}

void cParticleGeneratorClothPolygon::initParam() {
    cParticleGenerator::initParam();
    rEffectList::EFL_PARTICLE_CLOTH_POLYGON* pClothPolygonParam = static_cast<rEffectList::EFL_PARTICLE_CLOTH_POLYGON*>(mpParticleParam);
    mParticleRotOrder = pClothPolygonParam->RotOrder;
    mParticleRotAxisType = pClothPolygonParam->RotAxisType;
    mParticleDirAxisType = pClothPolygonParam->DirAxisType;
    if (mParticleDirAxisType != 6) {
        mParticleFlagBase |= cParticle::PTCL_FLAG_DEPEND_DIR;
    }
    mDrawType = initCullingParam() ? DRAW_TYPE_CULLING_CLOTH_POLYGON : DRAW_TYPE_CLOTH_POLYGON;
    initColor(static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->ColorFlag, static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->Color);
}

bool cParticleGeneratorClothPolygon::allocMemory() {
    rEffectList::EFL_PARTICLE_CLOTH_POLYGON* pClothPolygonParam = static_cast<rEffectList::EFL_PARTICLE_CLOTH_POLYGON*>(mpParticleParam);
    if (mpOwner->updateDrawBuffSize((((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pClothPolygonParam) + 416)) >> 15) & 0x1FEu) - 1u) * pClothPolygonParam->ChainVertexNum) * 32u)) {
        return initParticleMoveParam(0u);
    } else {
        return false;
    }
}

void cParticleGeneratorClothPolygon::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    for (cPolygon* pPolygon = static_cast<cPolygon*>(mpMoveTopParticle); pPolygon != nullptr; pPolygon = static_cast<cPolygon*>(pPolygon->getNext())) {
        pPolygon->applyWorldOffset(Offset);
        cEffectClothPolygon* pClothPolygon = reinterpret_cast<cEffectClothPolygon*>(reinterpret_cast<u8*>(pPolygon) + mParticleSize + pPolygon->getClothPolygonOffset());
        pClothPolygon->applyClothPolygonWorldOffset(Offset);
    }
}

void cParticleGeneratorClothPolygon::draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    if (mDrawType == 42) {
        drawParticleCullingClothPolygonLoop(pDraw, Transparency, pDrawBuff);
    } else {
        if (mDrawType == 18) {
            drawParticleClothPolygonLoop(pDraw, Transparency, pDrawBuff);
        }
    }
}

void cParticleGeneratorClothPolygon::drawParticleClothPolygonLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    if (pDrawBuff == nullptr) {
        return;
    }
    MtVector3* pPosBuff = reinterpret_cast<MtVector3*>(pDrawBuff);
    cPrim* pPrim = sPrimitive::getInstance()->getCPrim(pDraw, static_cast<nDraw::PASS_TYPE>(mDrawPass), mpOwner);
    s32 otDepth = setPrimEnv(pDraw, pPrim);
    u32 skipMask = getLODSkipMask(pDraw);
    setTexture(pPrim);
    f32 inpRate = mTimeInterpolationRate;
    s32 intInpRate = mIntTimeInterpolationRate;
    cClothPolygonDrawParam drawParam(mpResourceInfo, otDepth, mpParticleParam->Zofs, inpRate, intInpRate, (mPrimAttribute & nPrim::Material::ATTR_LIGHTING) != 0);
    cPolygon* pPolygon = static_cast<cPolygon*>(mpMoveTopParticle->skip(skipMask));
    cParticle* pNext;
    MtMatrix mat;
    while (pPolygon != nullptr) {
        pNext = pPolygon->prefetchNext2(skipMask);
        drawParam.mColor = pPolygon->interpolateColor(intInpRate);
        const s32 t0 = (drawParam.mColor.a * Transparency) >> 8;
        drawParam.mColor.a = t0;
        if (static_cast<u8>(t0) != 0) {
            mat = calcParticleMatrix(pPolygon->getFlag(), pPolygon->interpolateRot(inpRate), pPolygon->interpolateDir(inpRate), pPolygon->interpolateScale(inpRate));
            mat.setPos(pPolygon->interpolatePos(inpRate));
            setClothPolygonVertex(pPolygon, pPosBuff, mat);
            pPolygon->drawClothPolygon(pPrim, pPosBuff, pPolygon->getSeqPat(mpResourceInfo->mpAnim, inpRate), drawParam);
        }
        pPolygon = static_cast<cPolygon*>(pNext);
    }
}

__attribute__((weak)) void cParticleGeneratorClothPolygon::drawParticleCullingClothPolygonLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorClothPolygon::drawParticleCullingClothPolygonLoop")
    /* stub */
}

__attribute__((weak)) bool cParticleGeneratorClothPolygon::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorClothPolygon::initParticle")
    return {};
}

void cParticleGeneratorClothPolygon::calcClothPolygonVec(MtVector3* pVecArray, const MtMatrix& Wmat, f32 Width, f32 FoldDist) {
    MtVector3 vec[3];
    switch (mParticleRotAxisType) {
    case 0:
        vec[0] = MtVector3(0.0f, -Width, 0.0f);
        vec[1] = MtVector3(0.0f, Width, 0.0f);
        vec[2] = MtVector3(1.0f, 0.0f, 0.0f);
        break;
    case 1:
        vec[0] = MtVector3(0.0f, Width, 0.0f);
        vec[1] = MtVector3(0.0f, -Width, 0.0f);
        vec[2] = MtVector3(-1.0f, 0.0f, 0.0f);
        break;
    case 2:
        vec[0] = MtVector3(Width, 0.0f, 0.0f);
        vec[1] = MtVector3(-Width, 0.0f, 0.0f);
        vec[2] = MtVector3(0.0f, 1.0f, 0.0f);
        break;
    case 3:
        vec[0] = MtVector3(-Width, 0.0f, 0.0f);
        vec[1] = MtVector3(Width, 0.0f, 0.0f);
        vec[2] = MtVector3(0.0f, -1.0f, 0.0f);
        break;
    case 4:
    case 6:
        vec[0] = MtVector3(-Width, 0.0f, 0.0f);
        vec[1] = MtVector3(Width, 0.0f, 0.0f);
        vec[2] = MtVector3(0.0f, 0.0f, 1.0f);
        break;
    case 5:
        vec[0] = MtVector3(Width, 0.0f, 0.0f);
        vec[1] = MtVector3(-Width, 0.0f, 0.0f);
        vec[2] = MtVector3(0.0f, 0.0f, -1.0f);
        break;
    default:
        vec[0] = MtVector3::Zero;
        vec[1] = MtVector3::Zero;
        vec[2] = MtVector3::Zero;
        break;
    }
    pVecArray[0] = vec[0].transformNormal(Wmat);
    pVecArray[1] = vec[1].transformNormal(Wmat);
    pVecArray[2] = vec[2].transformNormal(Wmat);
    pVecArray[3] = pVecArray[2] * FoldDist;
}

bool cParticleGeneratorClothPolygon::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch4();
        if (moveParticleClothPolygon(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
    if (getColorCorrectType() != 0) {
        for (cPolygon* pPolygon = static_cast<cPolygon*>(mpMoveTopParticle); pPolygon != nullptr; pPolygon = static_cast<cPolygon*>(pPolygon->getNext())) {
            mpOwner->correctColorIntensity(this, pPolygon->getCurColorPtr(), 1, pPolygon->getCurIntIntensityPtr());
        }
    }
    if (mParticleCullingOffset != 0 && mpMoveTopParticle != nullptr) {
        moveParticlePolygonCullingLoop();
    }
    return true;
}

__attribute__((weak)) bool cParticleGeneratorClothPolygon::moveParticleClothPolygon(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorClothPolygon::moveParticleClothPolygon")
    return {};
}

__attribute__((weak)) void cParticleGeneratorClothPolygon::setClothPolygonVertex(cPolygon* pPolygon, MtVector3* pPosBuff, const MtMatrix& Wmat) {
    DDON_STUB("cParticleGeneratorClothPolygon::setClothPolygonVertex")
    /* stub */
}

MtObject* cParticleGeneratorAdhesion::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorAdhesion;
}

void* cParticleGeneratorAdhesion::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorAdhesion::DTI)->memAlloc(sz, align, cParticleGeneratorAdhesion::DTI.mID);
}

cParticleGeneratorAdhesion::cParticleGeneratorAdhesion() {
}

cParticleGeneratorAdhesion::~cParticleGeneratorAdhesion() {
}

void cParticleGeneratorAdhesion::initParam() {
    cParticleGenerator::initParam();
    rEffectList::EFL_PARTICLE_ADHESION* pAdhesionParam = static_cast<rEffectList::EFL_PARTICLE_ADHESION*>(mpParticleParam);
    mParticleRotOrder = pAdhesionParam->RotOrder;
    mParticleRotAxisType = pAdhesionParam->RotAxisType;
    mParticleDirAxisType = pAdhesionParam->DirAxisType;
    if (mParticleDirAxisType != 6) {
        mParticleFlagBase |= cParticle::PTCL_FLAG_DEPEND_DIR;
    }
    mDrawType = DRAW_TYPE_ADHESION;
    mAdhesionDivideMax = sEffect::getInstance()->getAdhesionDivideMax();
    initColor(static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->ColorFlag, static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->Color);
}

__attribute__((weak)) void cParticleGeneratorAdhesion::update() {
    DDON_STUB("cParticleGeneratorAdhesion::update")
    /* stub */
}

uSynchroAdhesion* cParticleGeneratorAdhesion::getSynchroAdhesion(cPolygon* pPolygon) {
    if (pPolygon->updateSynchroEnable()) {
        return static_cast<uSynchroAdhesion*>(pPolygon->getSynchroUnit());
    }
    if (mSynchroUnitLimitFlag != 0) {
        if (sEffect::getInstance()->isCreateAdhesion() == 0) {
            return nullptr;
        }
    }
    uSynchroAdhesion* pSynchroAdhesion = new (16u) uSynchroAdhesion(mpOwner, mSynchroUnitLimitFlag);
    if (pSynchroAdhesion != nullptr) {
        if ((mpOwner->getStatus() & uBaseEffect::STATUS_EVENT) != 0) {
            sUnit::getInstance()->addBottom(sEffect::getInstance()->getEffectAdhesionEventMoveLine(), pSynchroAdhesion, mpOwner);
        } else {
            sUnit::getInstance()->addBottom(sEffect::getInstance()->getEffectAdhesionMoveLine(), pSynchroAdhesion, mpOwner);
        }
        pSynchroAdhesion->setLightGroup(mLightGroupFlag);
        pPolygon->setSynchroUnit(pSynchroAdhesion);
        return pSynchroAdhesion;
    }
    return nullptr;
}

void cParticleGeneratorAdhesion::draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
}

bool cParticleGeneratorAdhesion::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    if (!cParticleGeneratorPolygon::initParticle(pParticle, Param)) {
        return false;
    }
    cPolygon* pPolygon = static_cast<cPolygon*>(pParticle);
    pPolygon->initAdhesion();
    pPolygon->setAdhesionSizeUpdate();
    if ((static_cast<rEffectList::EFL_PARTICLE_ADHESION*>(mpParticleParam)->AdhesionOptionFlag & rEffectList::ADHESION_OPTION_FLAG_ALWAYS_UPDATE) != 0) {
        pPolygon->setAlwaysAdhesionUpdate();
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_CALC_ROT) != 0) {
        MtVector3 rotAdd = pPolygon->getRotAdd();
        if (rotAdd.x != 0.0f || rotAdd.y != 0.0f || rotAdd.z != 0.0f) {
            pPolygon->setAlwaysAdhesionUpdate();
        }
    }
    return pParticle->isEnable();
}

bool cParticleGeneratorAdhesion::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch3();
        if (moveParticleAdhesion(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
    if (getColorCorrectType() != 0) {
        for (cPolygon* pPolygon = static_cast<cPolygon*>(mpMoveTopParticle); pPolygon != nullptr; pPolygon = static_cast<cPolygon*>(pPolygon->getNext())) {
            mpOwner->correctColorIntensity(this, pPolygon->getCurColorPtr(), 1, pPolygon->getCurIntIntensityPtr());
        }
    }
    if (mParticleCullingOffset != 0 && mpMoveTopParticle != nullptr) {
        moveParticlePolygonCullingLoop();
    }
    return true;
}

MtObject* cParticleGeneratorAxisPolygon::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorAxisPolygon;
}

void* cParticleGeneratorAxisPolygon::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorAxisPolygon::DTI)->memAlloc(sz, align, cParticleGeneratorAxisPolygon::DTI.mID);
}

cParticleGeneratorAxisPolygon::cParticleGeneratorAxisPolygon() {
}

cParticleGeneratorAxisPolygon::~cParticleGeneratorAxisPolygon() {
}

bool cParticleGeneratorAxisPolygon::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        rEffectList::EFL_PARTICLE_AXIS_POLYGON* pAxisPolygonParam = static_cast<rEffectList::EFL_PARTICLE_AXIS_POLYGON*>(mpParticleParam);
        if (pAxisPolygonParam->TexScrollParamOffset != 0) {
            return constructParticleMapping(336u, 32u);
        } else {
            return constructParticleMapping(336u, 0u);
        }
    } else {
        return false;
    }
}

void cParticleGeneratorAxisPolygon::initParam() {
    cParticleGenerator::initParam();
    rEffectList::EFL_PARTICLE_AXIS_POLYGON* pAxisPolygonParam = static_cast<rEffectList::EFL_PARTICLE_AXIS_POLYGON*>(mpParticleParam);
    mParticleRotOrder = pAxisPolygonParam->RotOrder;
    mParticleRotAxisType = pAxisPolygonParam->RotAxisType;
    mParticleDirAxisType = pAxisPolygonParam->DirAxisType;
    if (mParticleDirAxisType != 6) {
        mParticleFlagBase |= cParticle::PTCL_FLAG_DEPEND_DIR;
    }
    mDrawType = initCullingParam() ? DRAW_TYPE_CULLING_AXIS_POLYGON : DRAW_TYPE_AXIS_POLYGON;
    initColor(static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->ColorFlag, static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->Color);
}

void cParticleGeneratorAxisPolygon::draw(cDraw* pDraw, s32 Transparency, u8*) {
    if (mDrawType == 35) {
        drawParticleCullingAxisPolygonLoop(pDraw, Transparency);
    } else {
        if (mDrawType == 11) {
            drawParticleAxisPolygonLoop(pDraw, Transparency);
        }
    }
}

void cParticleGeneratorAxisPolygon::drawParticleAxisPolygonLoop(cDraw* pDraw, s32 Transparency) {
    cPrim* pPrim = sPrimitive::getInstance()->getCPrim(pDraw, static_cast<nDraw::PASS_TYPE>(mDrawPass), mpOwner);
    s32 otDepth = setPrimEnv(pDraw, pPrim);
    u32 skipMask = getLODSkipMask(pDraw);
    setTexture(pPrim);
    f32 inpRate = mTimeInterpolationRate;
    s32 intInpRate = mIntTimeInterpolationRate;
    s32 zOfs = mpParticleParam->Zofs;
    bool lightingFlag = isLighting();
    cPolygonDrawParam drawParam(mpResourceInfo, static_cast<rEffectList::EFL_PARTICLE_POLYGON*>(mpParticleParam));
    cAxisPolygon* pAxisPolygon = static_cast<cAxisPolygon*>(mpMoveTopParticle->skip(skipMask));
    cParticle* pNext;
    MtMatrix mat;
    MtVector3 pos;
    nPrim::Vertex vertex[4];
    if (drawParam.mBillboardType == 0) {
        if (drawParam.mDivideNum == 0) {
            while (pAxisPolygon != nullptr) {
                pNext = pAxisPolygon->prefetchNext2(skipMask);
                drawParam.mColor = pAxisPolygon->interpolateColor(intInpRate);
                const s32 t0 = (drawParam.mColor.a * Transparency) >> 8;
                drawParam.mColor.a = t0;
                if (static_cast<u8>(t0) != 0) {
                    mat = calcParticleMatrix(pAxisPolygon->getFlag(), pAxisPolygon->interpolateRot(inpRate), pAxisPolygon->interpolateDir(inpRate), pAxisPolygon->interpolateModelScale(inpRate));
                    mat.setPos(pAxisPolygon->interpolatePos(inpRate));
                    setPolygonVertex(pAxisPolygon, vertex, mat, drawParam);
                    pPrim->drawPolyFT4(vertex[0], vertex[1], vertex[2], vertex[3], pAxisPolygon->getMaterial(), zOfs, otDepth, pAxisPolygon->getVolumeBlendRate(), lightingFlag);
                }
                pAxisPolygon = static_cast<cAxisPolygon*>(pNext);
            }
        } else {
            MtVector4 viewPos = ::nEffect::getViewInversePos(pDraw);
            while (pAxisPolygon != nullptr) {
                pNext = pAxisPolygon->prefetchNext2(skipMask);
                drawParam.mColor = pAxisPolygon->interpolateColor(intInpRate);
                const s32 t0 = (drawParam.mColor.a * Transparency) >> 8;
                drawParam.mColor.a = t0;
                if (static_cast<u8>(t0) != 0) {
                    mat = calcParticleMatrix(pAxisPolygon->getFlag(), pAxisPolygon->interpolateRot(inpRate), pAxisPolygon->interpolateDir(inpRate), pAxisPolygon->interpolateModelScale(inpRate));
                    mat.setPos(pAxisPolygon->interpolatePos(inpRate));
                    setPolygonVertex(pAxisPolygon, vertex, mat, drawParam);
                    if (drawParam.mDivideDist == 0 || drawParam.mDivideDist > static_cast<u32>((viewPos - mat.m[3]).length())) {
                        drawDividePolygon(pPrim, pAxisPolygon, vertex, zOfs, otDepth, drawParam.mDivideNum);
                    } else {
                        pPrim->drawPolyFT4(vertex[0], vertex[1], vertex[2], vertex[3], pAxisPolygon->getMaterial(), zOfs, otDepth, pAxisPolygon->getVolumeBlendRate(), lightingFlag);
                    }
                }
                pAxisPolygon = static_cast<cAxisPolygon*>(pNext);
            }
        }
    } else {
        MtMatrix viewInvMat = ::nEffect::getViewInverseMat(pDraw);
        MtVector3 up = viewInvMat.m[1].normalize();
        ::nEffect::calcFixViewInvMat(&viewInvMat, drawParam.mBillboardType);
        if (drawParam.mDivideNum == 0) {
            while (pAxisPolygon != nullptr) {
                pNext = pAxisPolygon->prefetchNext2(skipMask);
                drawParam.mColor = pAxisPolygon->interpolateColor(intInpRate);
                const s32 t0 = (drawParam.mColor.a * Transparency) >> 8;
                drawParam.mColor.a = t0;
                if (static_cast<u8>(t0) != 0) {
                    mat = calcParticleMatrix(pAxisPolygon->getFlag(), pAxisPolygon->interpolateRot(inpRate), pAxisPolygon->interpolateDir(inpRate), pAxisPolygon->interpolateModelScale(inpRate));
                    if (drawParam.mBillboardLookAt) {
                        pos = pAxisPolygon->interpolatePos(inpRate);
                        ::nEffect::calcLookAtViewMat(&viewInvMat, pos, up, drawParam.mBillboardType);
                        mat *= viewInvMat;
                        _mm_storeu_ps(&mat.m[3].x, _mm_setr_ps(pos.x, pos.y, pos.z, 1.0f));
                    } else {
                        if (drawParam.mBillboardOrder) {
                            mat = viewInvMat * mat;
                        } else {
                            mat *= viewInvMat;
                        }
                        mat.setPos(pAxisPolygon->interpolatePos(inpRate));
                    }
                    setPolygonVertex(pAxisPolygon, vertex, mat, drawParam);
                    pPrim->drawPolyFT4(vertex[0], vertex[1], vertex[2], vertex[3], pAxisPolygon->getMaterial(), zOfs, otDepth, pAxisPolygon->getVolumeBlendRate(), lightingFlag);
                }
                pAxisPolygon = static_cast<cAxisPolygon*>(pNext);
            }
        } else {
            MtVector4 viewPos = ::nEffect::getViewInversePos(pDraw);
            while (pAxisPolygon != nullptr) {
                pNext = pAxisPolygon->prefetchNext2(skipMask);
                drawParam.mColor = pAxisPolygon->interpolateColor(intInpRate);
                const s32 t0 = (drawParam.mColor.a * Transparency) >> 8;
                drawParam.mColor.a = t0;
                if (static_cast<u8>(t0) != 0) {
                    mat = calcParticleMatrix(pAxisPolygon->getFlag(), pAxisPolygon->interpolateRot(inpRate), pAxisPolygon->interpolateDir(inpRate), pAxisPolygon->interpolateModelScale(inpRate));
                    if (drawParam.mBillboardLookAt) {
                        pos = pAxisPolygon->interpolatePos(inpRate);
                        ::nEffect::calcLookAtViewMat(&viewInvMat, pos, up, drawParam.mBillboardType);
                        mat *= viewInvMat;
                        _mm_storeu_ps(&mat.m[3].x, _mm_setr_ps(pos.x, pos.y, pos.z, 1.0f));
                    } else {
                        if (drawParam.mBillboardOrder) {
                            mat = viewInvMat * mat;
                        } else {
                            mat *= viewInvMat;
                        }
                        mat.setPos(pAxisPolygon->interpolatePos(inpRate));
                    }
                    setPolygonVertex(pAxisPolygon, vertex, mat, drawParam);
                    if (drawParam.mDivideDist == 0 || drawParam.mDivideDist > static_cast<u32>((viewPos - mat.m[3]).length())) {
                        drawDividePolygon(pPrim, pAxisPolygon, vertex, zOfs, otDepth, drawParam.mDivideNum);
                    } else {
                        pPrim->drawPolyFT4(vertex[0], vertex[1], vertex[2], vertex[3], pAxisPolygon->getMaterial(), zOfs, otDepth, pAxisPolygon->getVolumeBlendRate(), lightingFlag);
                    }
                }
                pAxisPolygon = static_cast<cAxisPolygon*>(pNext);
            }
        }
    }
}

__attribute__((weak)) void cParticleGeneratorAxisPolygon::drawParticleCullingAxisPolygonLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorAxisPolygon::drawParticleCullingAxisPolygonLoop")
    /* stub */
}

bool cParticleGeneratorAxisPolygon::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    if (!cParticleGeneratorPolygon::initParticle(pParticle, Param)) {
        return false;
    }
    rEffectList::EFL_PARTICLE_AXIS_POLYGON* pAxisPolygonParam = static_cast<rEffectList::EFL_PARTICLE_AXIS_POLYGON*>(mpParticleParam);
    cAxisPolygon* pAxisPolygon = static_cast<cAxisPolygon*>(pParticle);
    MtVector3 modelScale, modelScaleAdd;
    initParticleModelScale(pParticle, modelScale, modelScaleAdd, pAxisPolygonParam->ModelScale, pAxisPolygonParam->ModelScaleAdd, pAxisPolygonParam->KeyframeModelScaleParamOffset);
    pAxisPolygon->initModelScale(modelScale, modelScaleAdd);
    return pParticle->isEnable();
}

bool cParticleGeneratorAxisPolygon::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch4();
        if (moveParticleAxisPolygon(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
    if (getColorCorrectType() != 0) {
        // workaround
        for (cPolygon* pAxisPolygon = static_cast<cPolygon*>(mpMoveTopParticle); pAxisPolygon != nullptr; pAxisPolygon = static_cast<cPolygon*>(pAxisPolygon->getNext())) {
            mpOwner->correctColorIntensity(this, pAxisPolygon->getCurColorPtr(), 1, pAxisPolygon->getCurIntIntensityPtr());
        }
    }
    if (mParticleCullingOffset != 0 && mpMoveTopParticle != nullptr) {
        moveParticlePolygonCullingLoop();
    }
    return true;
}

bool cParticleGeneratorAxisPolygon::moveParticleAxisPolygon(cParticle* pParticle) {
    if (!moveParticlePolygon(pParticle)) {
        return false;
    }
    cAxisPolygon* pAxisPolygon = static_cast<cAxisPolygon*>(pParticle);
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_MODEL_SCALE) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_AXIS_POLYGON*>(mpParticleParam)->getKeyframeModelScaleParam();
        pAxisPolygon->setCurModelScale(::nEffect::calcKeyframeVector3(pIndex, getKeyframeTimer(pIndex, pParticle), pAxisPolygon->getModelScaleKeyframeRate(), nullptr));
    } else {
        pAxisPolygon->updateModelScale();
    }
    return true;
}

MtObject* cParticleGeneratorLitePolygon::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorLitePolygon;
}

void* cParticleGeneratorLitePolygon::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorLitePolygon::DTI)->memAlloc(sz, align, cParticleGeneratorLitePolygon::DTI.mID);
}

cParticleGeneratorLitePolygon::cParticleGeneratorLitePolygon() {
}

cParticleGeneratorLitePolygon::~cParticleGeneratorLitePolygon() {
}

bool cParticleGeneratorLitePolygon::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return constructParticleMapping(288u, 0u);
    } else {
        return false;
    }
}

void cParticleGeneratorLitePolygon::initParam() {
    cParticleGenerator::initParam();
    rEffectList::EFL_PARTICLE_POLYGON* pPolygonParam = static_cast<rEffectList::EFL_PARTICLE_POLYGON*>(mpParticleParam);
    mParticleRotOrder = pPolygonParam->RotOrder;
    mParticleRotAxisType = pPolygonParam->RotAxisType;
    mParticleDirAxisType = pPolygonParam->DirAxisType;
    if (mParticleDirAxisType != 6) {
        mParticleFlagBase |= cParticle::PTCL_FLAG_DEPEND_DIR;
    }
    mDrawType = DRAW_TYPE_POLYGON;
    initColor(static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->ColorFlag, static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->Color);
    mLiteParticleFlag = 1;
}

void cParticleGeneratorLitePolygon::draw(cDraw* pDraw, s32 Transparency, u8*) {
    cPrim* pPrim = sPrimitive::getInstance()->getCPrim(pDraw, static_cast<nDraw::PASS_TYPE>(mDrawPass), mpOwner);
    s32 otDepth = setPrimEnv(pDraw, pPrim);
    u32 skipMask = getLODSkipMask(pDraw);
    setTexture(pPrim);
    f32 inpRate = mTimeInterpolationRate;
    s32 intInpRate = mIntTimeInterpolationRate;
    s32 zOfs = mpParticleParam->Zofs;
    bool lightingFlag = isLighting();
    cPolygonDrawParam drawParam(mpResourceInfo, static_cast<rEffectList::EFL_PARTICLE_POLYGON*>(mpParticleParam));
    cPolygon* pPolygon = static_cast<cPolygon*>(mpMoveTopParticle->skip(skipMask));
    cParticle* pNext;
    MtMatrix mat;
    nPrim::Vertex vertex[4];
    while (pPolygon != nullptr) {
        pNext = pPolygon->prefetchNext2(skipMask);
        drawParam.mColor = pPolygon->interpolateColor(intInpRate);
        const s32 t0 = (drawParam.mColor.a * Transparency) >> 8;
        drawParam.mColor.a = t0;
        if (static_cast<u8>(t0) != 0) {
            mat = calcParticleMatrix(pPolygon->getFlag(), pPolygon->interpolateRot(inpRate), pPolygon->interpolateDir(inpRate), pPolygon->interpolateScale(inpRate));
            mat.setPos(pPolygon->interpolatePos(inpRate));
            setPolygonVertex(pPolygon, vertex, mat, drawParam);
            pPrim->drawPolyFT4(vertex[0], vertex[1], vertex[2], vertex[3], pPolygon->getMaterial(), zOfs, otDepth, pPolygon->getVolumeBlendRate(), lightingFlag);
        }
        pPolygon = static_cast<cPolygon*>(pNext);
    }
}

bool cParticleGeneratorLitePolygon::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    if (!cParticleGenerator::initParticle(pParticle, Param)) {
        return false;
    }
    rEffectList::EFL_PARTICLE_POLYGON* pPolygonParam = static_cast<rEffectList::EFL_PARTICLE_POLYGON*>(mpParticleParam);
    cPolygon* pPolygon = static_cast<cPolygon*>(pParticle);
    cParticleAnimParam animParam;
    initParticleAnimParam(pPolygon, animParam);
    pPolygon->initAnim(mpResourceInfo->getAnim(), animParam);
    pPolygon->initMaterial(pPolygonParam->BlendState, animParam.mAnimFlag, mPrimAttribute);
    initParticleIntensity(pPolygon);
    MtColor color = calcSrcColor();
    pPolygon->initSrcColor(color);
    pPolygon->initColor(calcLifeColor(color, Param.mLifeRate));
    initParticleScale(pPolygon, 0.0f);
    initParticleRot(pPolygon, pPolygonParam->Rot, pPolygonParam->RotAdd, pPolygonParam->KeyframeRotParamOffset);
    pPolygon->initWidth(MtMath::mTrandomF[++mParticleRandCtr & 0xfff] * pPolygonParam->Width.r + pPolygonParam->Width.s, 0.0f);
    pPolygon->initHeight(MtMath::mTrandomF[++mParticleRandCtr & 0xfff] * pPolygonParam->Height.r + pPolygonParam->Height.s, 0.0f);
    pPolygon->initDir(getParticleMoveCommon(pPolygon)->mCurDir.normalize());
    if (mColorCorrectType != 0) {
        MtColor color = pPolygon->getCurColor();
        u32 intensity = pPolygon->getCurIntIntensity();
        mpOwner->correctColorIntensity(this, &color, 1, &intensity);
        pPolygon->initColor(color);
        pPolygon->initIntIntensity(intensity);
    }
    setVolumeBlendRate(pPolygon);
    return pPolygon->isEnable();
}

bool cParticleGeneratorLitePolygon::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch3();
        if (moveParticleLitePolygon(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
    if (getColorCorrectType() != 0) {
        for (cPolygon* pPolygon = static_cast<cPolygon*>(mpMoveTopParticle); pPolygon != nullptr; pPolygon = static_cast<cPolygon*>(pPolygon->getNext())) {
            mpOwner->correctColorIntensity(this, pPolygon->getCurColorPtr(), 1, pPolygon->getCurIntIntensityPtr());
        }
    }
    return true;
}

bool cParticleGeneratorLitePolygon::moveParticleLitePolygon(cParticle* pParticle) {
    cPolygon* pPolygon = static_cast<cPolygon*>(pParticle);
    u32 particleFlag = pParticle->getFlag();
    if (pParticle->isAnimEnable()) {
        if (!moveParticleAnim(pParticle, pPolygon->getAnim(), pPolygon->getPatNoKeyframeRate())) {
            return false;
        }
        pPolygon->updatePatNoRate();
    }
    moveParticleIntensity(pParticle);
    if ((particleFlag & cParticle::PTCL_FLAG_UPDATE_LIFE) != 0) {
        pPolygon->setCurColor(calcLifeColor(pPolygon->getSrcColor(), getParticleLifeCommon(pParticle)->mLifeRate));
    } else {
        pPolygon->updateCurColor();
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_SCALE) != 0) {
        if (!moveParticleScale(pParticle, 0.0f)) {
            return false;
        }
        pParticle->addFlag(cParticle::PTCL_FLAG_UPDATE_SIZE);
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_ROT) != 0) {
        moveParticleRot(pPolygon, static_cast<rEffectList::EFL_PARTICLE_POLYGON*>(mpParticleParam)->KeyframeRotParamOffset, static_cast<rEffectList::EFL_PARTICLE_POLYGON*>(mpParticleParam)->RotAddCoef);
        pParticle->addFlag(cParticle::PTCL_FLAG_UPDATE_SIZE);
    }
    pPolygon->setCurDir(getParticleMoveCommon(pParticle)->mCurDir.normalize());
    if (isConstUpdate()) {
        pPolygon->setOldDir(pPolygon->getCurDir());
        pParticle->addFlag(cParticle::PTCL_FLAG_UPDATE_SIZE);
    }
    return true;
}

const MtDTI& cParticleGeneratorPolygon::getDTI() const {
    return cParticleGeneratorPolygon::DTI;
}

const MtDTI& cParticleGeneratorClothPolygon::getDTI() const {
    return cParticleGeneratorClothPolygon::DTI;
}

const MtDTI& cParticleGeneratorAdhesion::getDTI() const {
    return cParticleGeneratorAdhesion::DTI;
}

const MtDTI& cParticleGeneratorAxisPolygon::getDTI() const {
    return cParticleGeneratorAxisPolygon::DTI;
}

const MtDTI& cParticleGeneratorLitePolygon::getDTI() const {
    return cParticleGeneratorLitePolygon::DTI;
}

inline cParticleGeneratorPolygon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorPolygon::MyDTI cParticleGeneratorPolygon::DTI("cParticleGeneratorPolygon", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

inline cParticleGeneratorClothPolygon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorClothPolygon::MyDTI cParticleGeneratorClothPolygon::DTI("cParticleGeneratorClothPolygon", &::cParticleGeneratorPolygon::DTI, 560ul, 0u, 0u);

inline cParticleGeneratorAdhesion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorAdhesion::MyDTI cParticleGeneratorAdhesion::DTI("cParticleGeneratorAdhesion", &::cParticleGeneratorPolygon::DTI, 560ul, 0u, 0u);

inline cParticleGeneratorAxisPolygon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorAxisPolygon::MyDTI cParticleGeneratorAxisPolygon::DTI("cParticleGeneratorAxisPolygon", &::cParticleGeneratorPolygon::DTI, 560ul, 0u, 0u);

inline cParticleGeneratorLitePolygon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorLitePolygon::MyDTI cParticleGeneratorLitePolygon::DTI("cParticleGeneratorLitePolygon", &::cParticleGeneratorPolygon::DTI, 560ul, 0u, 0u);

inline bool cParticleGeneratorAdhesion::moveParticleAdhesion(cParticle* pParticle) {
    if (!moveParticlePolygon(pParticle)) {
        return false;
    }
    if (pParticle->getFlag() & cParticle::PTCL_FLAG_UPDATE_SIZE) {
        static_cast<cPolygon*>(pParticle)->setAdhesionSizeUpdate();
    }
    return true;
}

