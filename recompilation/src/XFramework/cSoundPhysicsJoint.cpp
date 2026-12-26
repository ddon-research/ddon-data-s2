// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cSoundPhysicsJoint.h"
#include "cResource.h"
#include "../generated/shared/nSound.constants.h"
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

void cSoundPhysicsJoint::requestSe(f32 physics_param, uCoord* pCoord, s32 jointNo, uintptr id) {
    if (mpRes && pCoord && jointNo != -1 && jointNo <= 499) {
        rSoundRequest* pResource = nullptr;
        u32 reqNo = 0;
        s32 index = -1;
        u32 jntNo = mpRes->getJointNoConvTbl(jointNo);
        u32 soundJointNo = jntNo;
        getSeRequestParam(jntNo, physics_param, &pResource, &reqNo, &index, &soundJointNo);
        if (pResource) {
            sSound::mpInstance->requestSe(pResource, reqNo, id, pCoord, soundJointNo, reinterpret_cast<sSound::CALLBACK_FUNC>(mRequestCallbackFunction), mRequestCallbackArgument);
        }
    }
}

inline void cSoundPhysicsJoint::getSeRequestParam(u32 jntNo, f32 param, rSoundRequest* * pRes, u32* reqNo, s32* index, u32* soundJointNo) {
    if (!mpRes || mpRes->getSoundJointDataArray().length() == 0) {
        return;
    }
    s32 tmpSoundJointNo = -1;
    *pRes = nullptr;
    *reqNo = 0;
    *index = mpRes->getIndexTable(jntNo);
    for (u32 i = *index; i < mpRes->getSoundJointDataArray().length(); i++) {
        rSoundPhysicsJoint::cSoundJointRequestData* pElement = mpRes->getSoundJointDataArray()[i];
        if (!pElement || pElement->getJointNo() != jntNo) {
            break;
        }
        if (param >= pElement->getSpeed()) {
            *pRes = pElement->getSoundRequest();
            *reqNo = pElement->getReqNo();
            tmpSoundJointNo = pElement->getSoundJointNo();
            break;
        }
    }
    if (tmpSoundJointNo == -1) {
        *soundJointNo = jntNo;
    } else {
        *soundJointNo = tmpSoundJointNo;
    }
}

