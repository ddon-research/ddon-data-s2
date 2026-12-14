// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cParticleGeneratorFilter.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "cDraw.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "cParticleManager.h"
#include "nEffect.h"
#include "rEffectList.h"
#include "rTexture.h"
#include "sEffect.h"
#include "sUnit.h"
#include "uEffect.h"
#include "uFilter.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cParticleGeneratorFilter::getDTI() const {
    return cParticleGeneratorFilter::DTI;
}

void* cParticleGeneratorFilter::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorFilter::DTI)->memAlloc(sz, align, cParticleGeneratorFilter::DTI.mID);
}

cParticleGeneratorFilter::cParticleGeneratorFilter() {
}

cParticleGeneratorFilter::~cParticleGeneratorFilter() {
}

bool cParticleGeneratorFilter::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return constructParticleMapping(208u, 0u);
    } else {
        return false;
    }
}

void cParticleGeneratorFilter::initParam() {
    this->cParticleGenerator::initParam();
    mDrawType = 52;
}

void cParticleGeneratorFilter::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

void cParticleGeneratorFilter::update() {
    // Approximate from the ELF
    if (((mpOwner->mBeFlag & 7u) == 2) && ((mpOwner->mUnitAttr & 18u) == 18)) {
        if (((sUnit::mpInstance)->mMoveLine[mpOwner->mMoveLine].mDraw & 1u) != 0) {
            if ((mStatus & 2u) != 0) {
                switch (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpParticleParam) + 64)) {
                    case 0:
                    {
                        updateParticleRadialBlurFilterLoop();
                        break;
                    }
                    case 1:
                    {
                        updateParticleColorCorrectFilterLoop();
                        break;
                    }
                    case 2:
                    {
                        updateParticleGodRaysFilterLoop();
                        break;
                    }
                    case 3:
                    {
                        updateParticleBloomFilterLoop();
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void cParticleGeneratorFilter::draw(cDraw* pDraw, s32, u8*) {
}

__attribute__((weak)) bool cParticleGeneratorFilter::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorFilter::initParticle")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorFilter::moveParticleLoop() {
    DDON_STUB("cParticleGeneratorFilter::moveParticleLoop")
    return {};
}

__attribute__((weak)) bool cParticleGeneratorFilter::moveParticleFilter(cParticle* pParticle) {
    DDON_STUB("cParticleGeneratorFilter::moveParticleFilter")
    return {};
}

__attribute__((weak)) void cParticleGeneratorFilter::updateParticleRadialBlurFilterLoop() {
    DDON_STUB("cParticleGeneratorFilter::updateParticleRadialBlurFilterLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorFilter::updateParticleColorCorrectFilterLoop() {
    DDON_STUB("cParticleGeneratorFilter::updateParticleColorCorrectFilterLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorFilter::updateParticleGodRaysFilterLoop() {
    DDON_STUB("cParticleGeneratorFilter::updateParticleGodRaysFilterLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorFilter::updateParticleBloomFilterLoop() {
    DDON_STUB("cParticleGeneratorFilter::updateParticleBloomFilterLoop")
    /* stub */
}

inline cParticleGeneratorFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorFilter::MyDTI cParticleGeneratorFilter::DTI("cParticleGeneratorFilter", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorFilter::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorFilter;
}

