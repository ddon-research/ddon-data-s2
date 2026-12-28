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

void cSoundPhysicsRigidBody::getSeRequestParam(rSoundPhysicsRigidBody::SOUND_PHYSICAL_TYPE type, s8 matNo, f32 param, rSoundRequest* * pRes, u32* reqNo) {
    s32 index = 0;
    
    if (mpRes == nullptr || pRes == nullptr || reqNo == nullptr) {
        return;
    }
    
    switch (type) {
    case rSoundPhysicsRigidBody::FIRST:
        if (mpRes->getSoundFirstDataArray().length() != 0) {
            if (mpRes->getIsUsingMaterialNo(rSoundPhysicsRigidBody::FIRST)) {
                index = mpRes->getIndexTable(rSoundPhysicsRigidBody::FIRST, matNo);
            }
            if (index != -1) {
                rSoundPhysicsRigidBody::cSoundFirstRequestData* pElement = mpRes->getSoundFirstDataArray()[index];
                if (pElement != nullptr) {
                    *pRes = pElement->getSoundRequest();
                    *reqNo = pElement->getReqNo();
                }
            }
        }
        break;
    
    case rSoundPhysicsRigidBody::FINISH:
        if (mpRes->getSoundFinishDataArray().length() != 0) {
            if (mpRes->getIsUsingMaterialNo(rSoundPhysicsRigidBody::FINISH)) {
                index = mpRes->getIndexTable(rSoundPhysicsRigidBody::FINISH, matNo);
            }
            if (index != -1) {
                rSoundPhysicsRigidBody::cSoundFinishRequestData* pElement = mpRes->getSoundFinishDataArray()[index];
                if (pElement != nullptr) {
                    *pRes = pElement->getSoundRequest();
                    *reqNo = pElement->getReqNo();
                }
            }
        }
        break;
    
    case rSoundPhysicsRigidBody::SLIDE:
        if (mpRes->getSoundSlideDataArray().length() != 0) {
            if (mpRes->getIsUsingMaterialNo(rSoundPhysicsRigidBody::SLIDE)) {
                index = mpRes->getIndexTable(rSoundPhysicsRigidBody::SLIDE, matNo);
                if (index != -1) {
                    for (u32 i = index; i < mpRes->getSoundSlideDataArray().length(); i++) {
                        rSoundPhysicsRigidBody::cSoundSlideRequestData* pElement = mpRes->getSoundSlideDataArray()[i];
                        if (pElement == nullptr) {
                            break;
                        }
                        if (pElement->getMaterialNo() != matNo) {
                            break;
                        }
                        if (param >= pElement->getSpeed()) {
                            *pRes = pElement->getSoundRequest();
                            *reqNo = pElement->getReqNo();
                            break;
                        }
                    }
                }
            } else {
                rSoundPhysicsRigidBody::cSoundSlideRequestData* pLastElement = mpRes->getSoundSlideDataArray()[mpRes->getSoundSlideDataArray().length() - 1];
                for (u32 i = 0; i < mpRes->getSoundSlideDataArray().length(); i++) {
                    rSoundPhysicsRigidBody::cSoundSlideRequestData* pElement = mpRes->getSoundSlideDataArray()[i];
                    if (pElement == nullptr) {
                        break;
                    }
                    if (param >= pElement->getSpeed()) {
                        if (pElement->getSpeed() != pLastElement->getSpeed()) {
                            *pRes = pElement->getSoundRequest();
                            *reqNo = pElement->getReqNo();
                        }
                        break;
                    }
                }
            }
        }
        break;
    
    case rSoundPhysicsRigidBody::ROLL:
        if (mpRes->getSoundRollDataArray().length() != 0) {
            if (mpRes->getIsUsingMaterialNo(rSoundPhysicsRigidBody::ROLL)) {
                index = mpRes->getIndexTable(rSoundPhysicsRigidBody::ROLL, matNo);
                if (index != -1) {
                    for (u32 i = index; i < mpRes->getSoundRollDataArray().length(); i++) {
                        rSoundPhysicsRigidBody::cSoundRollRequestData* pElement = mpRes->getSoundRollDataArray()[i];
                        if (pElement == nullptr) {
                            break;
                        }
                        if (pElement->getMaterialNo() != matNo) {
                            break;
                        }
                        if (param >= pElement->getRevolution()) {
                            *pRes = pElement->getSoundRequest();
                            *reqNo = pElement->getReqNo();
                            break;
                        }
                    }
                }
            } else {
                rSoundPhysicsRigidBody::cSoundRollRequestData* pLastElement = mpRes->getSoundRollDataArray()[mpRes->getSoundRollDataArray().length() - 1];
                for (u32 i = 0; i < mpRes->getSoundSlideDataArray().length(); i++) {
                    rSoundPhysicsRigidBody::cSoundRollRequestData* pElement = mpRes->getSoundRollDataArray()[i];
                    if (pElement == nullptr) {
                        break;
                    }
                    if (param >= pElement->getRevolution()) {
                        if (pElement->getRevolution() != pLastElement->getRevolution()) {
                            *pRes = pElement->getSoundRequest();
                            *reqNo = pElement->getReqNo();
                        }
                        break;
                    }
                }
            }
        }
        break;
    
    case rSoundPhysicsRigidBody::PHYSICS:
        if (mpRes->getSoundPhysicsDataArray().length() != 0) {
            if (mpRes->getIsUsingMaterialNo(rSoundPhysicsRigidBody::PHYSICS)) {
                index = mpRes->getIndexTable(rSoundPhysicsRigidBody::PHYSICS, matNo);
                if (index != -1) {
                    for (u32 i = index; i < mpRes->getSoundPhysicsDataArray().length(); i++) {
                        rSoundPhysicsRigidBody::cSoundPhysicsRequestData* pElement = mpRes->getSoundPhysicsDataArray()[i];
                        if (pElement == nullptr) {
                            break;
                        }
                        if (pElement->getMaterialNo() != matNo) {
                            break;
                        }
                        if (param >= pElement->getForce()) {
                            *pRes = pElement->getSoundRequest();
                            *reqNo = pElement->getReqNo();
                            break;
                        }
                    }
                }
            } else {
                for (u32 i = 0; i < mpRes->getSoundPhysicsDataArray().length(); i++) {
                    rSoundPhysicsRigidBody::cSoundPhysicsRequestData* pElement = mpRes->getSoundPhysicsDataArray()[i];
                    if (pElement == nullptr) {
                        break;
                    }
                    if (param >= pElement->getForce()) {
                        *pRes = pElement->getSoundRequest();
                        *reqNo = pElement->getReqNo();
                        break;
                    }
                }
            }
        }
        break;
    }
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

