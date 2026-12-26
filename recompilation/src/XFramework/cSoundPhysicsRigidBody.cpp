// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cSoundPhysicsRigidBody.h"
#include "cResource.h"
#include "../generated/shared/nSound.constants.h"
#include "rSoundPhysicsRigidBody.h"
#include "rSoundRequest.h"
#include "sSound.h"
#include "uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void cSoundPhysicsRigidBody::getSeRequestParam(rSoundPhysicsRigidBody::SOUND_PHYSICAL_TYPE type, s8 matNo, f32 param, rSoundRequest* * pRes, u32* reqNo) {
    DDON_STUB("cSoundPhysicsRigidBody::getSeRequestParam")
    /* stub */
}

cSoundPhysicsRigidBody::cSoundPhysicsRigidBody() {
    mRequestCallbackArgument = nullptr;
    mRequestCallbackFunction = nullptr;
    mpRes = nullptr;
}

cSoundPhysicsRigidBody::~cSoundPhysicsRigidBody() {
    if (mpRes == nullptr) {
        return;
    }
    mpRes->release();
    mpRes = nullptr;
}

void cSoundPhysicsRigidBody::setResource(rSoundPhysicsRigidBody* pRes) {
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

void cSoundPhysicsRigidBody::setRequestCallback(void* function, void* argument) {
    mRequestCallbackFunction = function;
    mRequestCallbackArgument = argument;
}

void cSoundPhysicsRigidBody::requestSe(rSoundPhysicsRigidBody::SOUND_PHYSICAL_TYPE type, s8 materialNo, f32 physics_param, uCoord* pCoord, s32 jointNo, uintptr id) {
    if (mpRes && pCoord && materialNo <= 63 && materialNo >= -1) {
        rSoundRequest* pResource = nullptr;
        u32 reqNo = 0;
        s8 matNo = -1;
        if (materialNo != -1) {
            matNo = mpRes->getMaterialNoConvTbl(materialNo);
        }
        getSeRequestParam(type, matNo, physics_param, &pResource, &reqNo);
        if (pResource) {
            switch (type) {
                case rSoundPhysicsRigidBody::SLIDE:
                case rSoundPhysicsRigidBody::ROLL:
                    sSound::mpInstance->requestSe(pResource, reqNo, id, pCoord, jointNo, reinterpret_cast<sSound::CALLBACK_FUNC>(mRequestCallbackFunction), mRequestCallbackArgument);
                    break;
                case rSoundPhysicsRigidBody::FIRST:
                case rSoundPhysicsRigidBody::FINISH:
                case rSoundPhysicsRigidBody::PHYSICS:
                    sSound::mpInstance->requestSe(pResource, reqNo, id, MtVector3(pCoord->getWorldMatrix(jointNo).m[3]), reinterpret_cast<sSound::CALLBACK_FUNC>(mRequestCallbackFunction), mRequestCallbackArgument);
                    break;
            }
        }
    }
}

