// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cSoundPhysicsSoftBody.h"
#include "cResource.h"
#include "../generated/shared/nSound.constants.h"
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

void cSoundPhysicsSoftBody::requestSe(u32 id, f32 physics_param, uCoord* pCoord, s32 jointNo, uintptr thisId) {
    if (mpRes && pCoord && static_cast<s32>(id) <= 63) {
        rSoundRequest* pResource = nullptr;
        u32 reqNo = 0;
        s32 index = -1;
        u32 tmpId = mpRes->getIdConvTbl(id);
        if (mpRes->getSoundPhysicsDataArray().length() == 0) {
            return;
        }
        index = mpRes->getIndexTable(tmpId);
        for (u32 i = index; i < mpRes->getSoundPhysicsDataArray().length(); i++) {
            rSoundPhysicsSoftBody::cSoundPhysicsRequestData* pElement = mpRes->getSoundPhysicsDataArray()[i];
            if (!pElement || tmpId != pElement->getId()) {
                break;
            }
            if (physics_param >= pElement->getDistance()) {
                pResource = pElement->getSoundRequest();
                reqNo = pElement->getReqNo();
                break;
            }
        }
        if (pResource) {
            sSound::mpInstance->requestSe(pResource, reqNo, thisId, MtVector3(pCoord->getWorldMatrix(jointNo).m[3]), nullptr, nullptr);
        }
    }
}

