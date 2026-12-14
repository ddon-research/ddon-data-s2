// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cSoundPhysicsSoftBody.h"
#include "cResource.h"
#include "rSoundPhysicsSoftBody.h"
#include "rSoundRequest.h"
#include "sSound.h"
#include "uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cSoundPhysicsSoftBody::cSoundPhysicsSoftBody() {
    mpRes = nullptr;
}

cSoundPhysicsSoftBody::~cSoundPhysicsSoftBody() {
    if (mpRes == nullptr) {
        return;
    }
    mpRes->release();
    mpRes = nullptr;
}

void cSoundPhysicsSoftBody::setResource(rSoundPhysicsSoftBody* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpRes != nullptr) {
        mpRes->release();
        mpRes = nullptr;
    }
    mpRes = pRes;
    pRes->addRef();
}

__attribute__((weak)) void cSoundPhysicsSoftBody::requestSe(u32 id, f32 physics_param, uCoord* pCoord, s32 jointNo, uintptr thisId) {
    DDON_STUB("cSoundPhysicsSoftBody::requestSe")
    /* stub */
}

