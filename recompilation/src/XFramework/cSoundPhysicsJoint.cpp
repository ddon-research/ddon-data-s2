// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cSoundPhysicsJoint.h"
#include "cResource.h"
#include "rSoundPhysicsJoint.h"
#include "rSoundRequest.h"
#include "sSound.h"
#include "uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cSoundPhysicsJoint::cSoundPhysicsJoint() {
    mRequestCallbackArgument = nullptr;
    mRequestCallbackFunction = nullptr;
    mpRes = nullptr;
}

cSoundPhysicsJoint::~cSoundPhysicsJoint() {
    if (mpRes == nullptr) {
        return;
    }
    mpRes->release();
    mpRes = nullptr;
}

void cSoundPhysicsJoint::setResource(rSoundPhysicsJoint* pRes) {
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

void cSoundPhysicsJoint::setRequestCallback(void* function, void* argument) {
    mRequestCallbackFunction = function;
    mRequestCallbackArgument = argument;
}

__attribute__((weak)) void cSoundPhysicsJoint::requestSe(f32 physics_param, uCoord* pCoord, s32 jointNo, uintptr id) {
    DDON_STUB("cSoundPhysicsJoint::requestSe")
    /* stub */
}

