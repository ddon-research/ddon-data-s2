// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorLightShaft.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "cDraw.h"
#include "cEffect.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "cParticleManager.h"
#include "cPrim.h"
#include "cResource.h"
#include "nEffect.h"
#include "nPrim.h"
#include "rEffectAnim.h"
#include "rEffectList.h"
#include "sEffect.h"
#include "sPrimitive.h"
#include "sUnit.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cParticleGeneratorLightShaft::getDTI() const {
    return cParticleGeneratorLightShaft::DTI;
}

void* cParticleGeneratorLightShaft::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorLightShaft::DTI)->memAlloc(sz, align, cParticleGeneratorLightShaft::DTI.mID);
}

cParticleGeneratorLightShaft::cParticleGeneratorLightShaft() {
}

cParticleGeneratorLightShaft::~cParticleGeneratorLightShaft() {
}

bool cParticleGeneratorLightShaft::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return constructParticleMapping(256u, 0u);
    } else {
        return false;
    }
}

__attribute__((weak)) void cParticleGeneratorLightShaft::initParam() {
    DDON_STUB("cParticleGeneratorLightShaft::initParam")
    /* stub */
}

void cParticleGeneratorLightShaft::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

void cParticleGeneratorLightShaft::updateConst() {
    this->cParticleGenerator::updateConst();
    updateConstParticleMatrixLoop();
}

__attribute__((weak)) void cParticleGeneratorLightShaft::update() {
    DDON_STUB("cParticleGeneratorLightShaft::update")
    /* stub */
}

void cParticleGeneratorLightShaft::draw(cDraw* pDraw, s32 Transparency, u8*) {
    if (mDrawType == 38) {
        drawParticleCullingLightShaftLoop(pDraw, Transparency);
    } else {
        if (mDrawType == 14) {
            drawParticleLightShaftLoop(pDraw, Transparency);
        }
    }
}

__attribute__((weak)) bool cParticleGeneratorLightShaft::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorLightShaft::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorLightShaft::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorLightShaft::moveParticleLoop")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorLightShaft::moveParticleLightShaft(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorLightShaft::moveParticleLightShaft")
    return {};
}

__attribute__((weak)) void cParticleGeneratorLightShaft::moveParticleLightShaftCullingLoop() {
    DDON_STUB("cParticleGeneratorLightShaft::moveParticleLightShaftCullingLoop")
    /* stub */
}

__attribute__((weak)) uSynchroLightShaft* cParticleGeneratorLightShaft::getSynchroLightShaft(cLightShaft* pLightShaft) {
    DDON_STUB("cParticleGeneratorLightShaft::getSynchroLightShaft")
    return nullptr;
}

__attribute__((weak)) void cParticleGeneratorLightShaft::drawParticleLightShaftLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorLightShaft::drawParticleLightShaftLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorLightShaft::drawParticleCullingLightShaftLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorLightShaft::drawParticleCullingLightShaftLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorLightShaft::drawLightShaft(cPrim* pPrim, cLightShaft* pLightShaft, const MtMatrix& Wmat, const nPrim::Rect& Rect, const cPrimDrawParam& DrawParam) {
    DDON_STUB("cParticleGeneratorLightShaft::drawLightShaft")
    /* stub */
}

inline cParticleGeneratorLightShaft::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorLightShaft::MyDTI cParticleGeneratorLightShaft::DTI("cParticleGeneratorLightShaft", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorLightShaft::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorLightShaft;
}

