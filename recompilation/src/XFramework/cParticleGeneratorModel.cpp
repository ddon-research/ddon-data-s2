// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorModel.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "cDraw.h"
#include "cEffect.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "cParticleManager.h"
#include "cPrim.h"
#include "nDrawMaterial.h"
#include "nEffect.h"
#include "rEffectAnim.h"
#include "rEffectList.h"
#include "rModel.h"
#include "sEffect.h"
#include "sPrimitive.h"
#include "sUnit.h"
#include "uBaseModel.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cParticleGeneratorModel::getDTI() const {
    return cParticleGeneratorModel::DTI;
}

void* cParticleGeneratorModel::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorModel::DTI)->memAlloc(sz, align, cParticleGeneratorModel::DTI.mID);
}

cParticleGeneratorModel::cParticleGeneratorModel() {
}

cParticleGeneratorModel::~cParticleGeneratorModel() {
}

__attribute__((weak)) bool cParticleGeneratorModel::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    DDON_STUB("cParticleGeneratorModel::constructParam")
    return {};
}

__attribute__((weak)) void cParticleGeneratorModel::initParam() {
    DDON_STUB("cParticleGeneratorModel::initParam")
    /* stub */
}

bool cParticleGeneratorModel::allocMemory() {
    // Approximate from the ELF
    if ((mSynchroUnitFlag & 1u) == 0) {
        rModel* pModel = mpResourceInfo->mpModel;
        u32 materialNum = pModel->mMaterialNum;
        if (materialNum != 0) {
            for (unsigned int i0_3 = 0;;) {
                if (!(sEffect::mpInstance)->isValidMaterial(pModel->getMaterial(i0_3))) {
                    return false;
                } else {
                    if ((i0_3 + 1u) < materialNum) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
    return initParticleMoveParam(0u);
}

void cParticleGeneratorModel::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

void cParticleGeneratorModel::updateConst() {
    this->cParticleGenerator::updateConst();
    updateConstParticleMatrixLoop();
}

__attribute__((weak)) void cParticleGeneratorModel::update() {
    DDON_STUB("cParticleGeneratorModel::update")
    /* stub */
}

void cParticleGeneratorModel::draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    if (mDrawType == 30) {
        drawParticleCullingModelLoop(pDraw, Transparency);
    } else {
        if (mDrawType == 5) {
            drawParticleModelLoop(pDraw, Transparency);
        }
    }
}

__attribute__((weak)) bool cParticleGeneratorModel::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorModel::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorModel::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorModel::moveParticleLoop")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorModel::moveParticleModel(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorModel::moveParticleModel")
    return {};
}

__attribute__((weak)) void cParticleGeneratorModel::moveParticleModelCullingLoop() {
    DDON_STUB("cParticleGeneratorModel::moveParticleModelCullingLoop")
    /* stub */
}

__attribute__((weak)) uSynchroModel* cParticleGeneratorModel::getSynchroModel(cModelParticle* pModel) {
    DDON_STUB("cParticleGeneratorModel::getSynchroModel")
    return nullptr;
}

__attribute__((weak)) void cParticleGeneratorModel::initParticleAnimParam(cModelParticle* pModel) {
    DDON_STUB("cParticleGeneratorModel::initParticleAnimParam")
    /* stub */
}

__attribute__((weak)) bool cParticleGeneratorModel::moveParticleAnim(cModelParticle* pModel) {
    DDON_STUB("cParticleGeneratorModel::moveParticleAnim")
    return {};
}

__attribute__((weak)) void cParticleGeneratorModel::initParticleModelTexScroll(cModelParticle* pModel) {
    DDON_STUB("cParticleGeneratorModel::initParticleModelTexScroll")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorModel::moveParticleModelTexScroll(cModelParticle* pModel) {
    DDON_STUB("cParticleGeneratorModel::moveParticleModelTexScroll")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorModel::drawParticleModelLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorModel::drawParticleModelLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorModel::drawParticleCullingModelLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorModel::drawParticleCullingModelLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorModel::setModelEnv(cDraw* pDraw, cPrim* pPrim) {
    DDON_STUB("cParticleGeneratorModel::setModelEnv")
    /* stub */
}

inline cParticleGeneratorModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorModel::MyDTI cParticleGeneratorModel::DTI("cParticleGeneratorModel", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorModel::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorModel;
}

