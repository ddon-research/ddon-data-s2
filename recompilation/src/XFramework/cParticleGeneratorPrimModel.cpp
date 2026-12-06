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

const MtDTI& cParticleGeneratorPrimModel::getDTI() const {
    return cParticleGeneratorPrimModel::DTI;
}

void* cParticleGeneratorPrimModel::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorPrimModel::DTI)->memAlloc(sz, align, cParticleGeneratorPrimModel::DTI.mID);
}

cParticleGeneratorPrimModel::cParticleGeneratorPrimModel() {
}

cParticleGeneratorPrimModel::~cParticleGeneratorPrimModel() {
}

bool cParticleGeneratorPrimModel::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    // Approximate from the ELF
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 576)) != 0) {
            return constructParticleMapping(368u, 32u);
        } else {
            return constructParticleMapping(368u, 0u);
        }
    } else {
        return false;
    }
}

__attribute__((weak)) void cParticleGeneratorPrimModel::initParam() {
    DDON_STUB("cParticleGeneratorPrimModel::initParam")
    /* stub */
}

__attribute__((weak)) bool cParticleGeneratorPrimModel::allocMemory() {
    DDON_STUB("cParticleGeneratorPrimModel::allocMemory")
    return {};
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

__attribute__((weak)) bool cParticleGeneratorPrimModel::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorPrimModel::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorPrimModel::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorPrimModel::moveParticleLoop")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorPrimModel::moveParticlePrimModel(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorPrimModel::moveParticlePrimModel")
    return {};
}

__attribute__((weak)) void cParticleGeneratorPrimModel::moveParticlePrimModelCullingLoop() {
    DDON_STUB("cParticleGeneratorPrimModel::moveParticlePrimModelCullingLoop")
    /* stub */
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

__attribute__((weak)) void cParticleGeneratorPrimModel::drawPrimModelRing(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam) {
    DDON_STUB("cParticleGeneratorPrimModel::drawPrimModelRing")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawPrimModelRingAttenuate(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam, const MtVector3& CameraPos) {
    DDON_STUB("cParticleGeneratorPrimModel::drawPrimModelRingAttenuate")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawPrimModelTexRing(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam) {
    DDON_STUB("cParticleGeneratorPrimModel::drawPrimModelTexRing")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawPrimModelTexRingAttenuate(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam, const MtVector3& CameraPos) {
    DDON_STUB("cParticleGeneratorPrimModel::drawPrimModelTexRingAttenuate")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawPrimModelSphere(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam) {
    DDON_STUB("cParticleGeneratorPrimModel::drawPrimModelSphere")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawPrimModelSphereAttenuate(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam, const MtVector3& CameraPos) {
    DDON_STUB("cParticleGeneratorPrimModel::drawPrimModelSphereAttenuate")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawPrimModelTexSphere(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam) {
    DDON_STUB("cParticleGeneratorPrimModel::drawPrimModelTexSphere")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawPrimModelTexSphereAttenuate(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam, const MtVector3& CameraPos) {
    DDON_STUB("cParticleGeneratorPrimModel::drawPrimModelTexSphereAttenuate")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawPrimModelTexSphereXZ(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam) {
    DDON_STUB("cParticleGeneratorPrimModel::drawPrimModelTexSphereXZ")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPrimModel::drawPrimModelTexSphereXZAttenuate(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam, const MtVector3& CameraPos) {
    DDON_STUB("cParticleGeneratorPrimModel::drawPrimModelTexSphereXZAttenuate")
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

__attribute__((weak)) bool cParticleGeneratorPrimModel::setPrimModelVertexPattern(cPrimModel* pPrimModel, nPrim::TexCoord* pCoord) {
    DDON_STUB("cParticleGeneratorPrimModel::setPrimModelVertexPattern")
    return {};
}

inline cParticleGeneratorPrimModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorPrimModel::MyDTI cParticleGeneratorPrimModel::DTI("cParticleGeneratorPrimModel", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorPrimModel::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorPrimModel;
}

