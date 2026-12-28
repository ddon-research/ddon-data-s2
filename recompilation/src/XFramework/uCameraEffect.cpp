// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "uCameraEffect.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "cParticleManager.h"
#include "rEffectList.h"
#include "sCamera.h"
#include "uCamera.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uCameraEffect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCameraEffect::MyDTI uCameraEffect::DTI("uCameraEffect", &::uEffect::DTI, 608ul, 0u, 0u);

MtObject* uCameraEffect::MyDTI::newInstance() const {
    return new (16u) uCameraEffect;
}

void uCameraEffect::usage() {
}

uCameraEffect::~uCameraEffect() {
}

void uCameraEffect::moveAfter() {
    this->uEffect::moveAfter();
    if (!mRepeatFlag) {
        return;
    }
    if ((mStatus & 0x80000u) == 0) {
        repeatParticlePos();
    }
}

void uCameraEffect::repeatParticlePos() {
    for (cParticleManager* pManager = mpManager; pManager; pManager = pManager->getNext()) {
        if (pManager->isKindOf(cParticleGenerator::DTI)) {
            cParticleGenerator* pGenerator = static_cast<cParticleGenerator*>(pManager);
            if (pManager->getStatus() & cParticleManager::MAN_STATUS_MOVE) {
                MtMatrix wmat = pManager->getJoint()->calcScaleMatrix();
                MtMatrix invWmat = wmat.inverse();
                rEffectList::EFL_GENERATOR* pGeneratorParam = pManager->getGeneratorParam();
                MtVector3 range(pGeneratorParam->Range[0].s, pGeneratorParam->Range[1].s, pGeneratorParam->Range[2].s);
                MtVector3 dist = range * 2.0f;
                for (cParticle* pParticle = pGenerator->getMoveTopParticle(); pParticle; pParticle = pParticle->getNext()) {
                    MtVector3 pos = pParticle->getCurPos().transform(invWmat);
                    MtVector3 vec = MtVector3::Zero;
                    bool correctFlag = false;
                    if (pos.x < -range.x) { vec.x += dist.x; correctFlag = true; }
                    if (pos.x > range.x) { vec.x -= dist.x; correctFlag = true; }
                    if (pos.y < -range.y) { vec.y += dist.y; correctFlag = true; }
                    if (pos.y > range.y) { vec.y -= dist.y; correctFlag = true; }
                    if (pos.z < -range.z) { vec.z += dist.z; correctFlag = true; }
                    if (pos.z > range.z) { vec.z -= dist.z; correctFlag = true; }
                    if (correctFlag) {
                        pos += vec;
                        pParticle->setCurPos(pos.transform(wmat));
                        pos = pParticle->getOldPos().transform(invWmat);
                        pos += vec;
                        pParticle->setOldPos(pos.transform(wmat));
                    }
                }
            }
        }
    }
}

void uCameraEffect::draw(cDraw* pDraw) {
    this->uEffect::draw(pDraw);
}

void uCameraEffect::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mRepeatFlag", &mRepeatFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mYAngleFlag", &mYAngleFlag, 0u, 0u);
    this->uEffect::createProperty(s);
}

__attribute__((weak)) void uCameraEffect::updateWorldMatrix() {
    DDON_STUB("uCameraEffect::updateWorldMatrix")
    /* stub */
}

const MtDTI& uCameraEffect::getDTI() const {
    return uCameraEffect::DTI;
}

inline void* uCameraEffect::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uCameraEffect::DTI.::MtDTI::getID());
}

inline uCameraEffect::uCameraEffect() {
    mRepeatFlag = false;
    mYAngleFlag = false;
    setConstUpdateMode(true);
}

