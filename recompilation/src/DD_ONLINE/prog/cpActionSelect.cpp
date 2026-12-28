// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cpActionSelect.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cDelegate.h"
#include "../../XFramework/cUnit.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
#include "cpEnemyThink.h"
#include "cpKeyCommand.h"
#include "cpSlave.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpActionSelect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpActionSelect::MyDTI cpActionSelect::DTI("cpActionSelect", &::cpComponent::DTI, 360ul, 0u, 0u);

MtObject* cpActionSelect::MyDTI::newInstance() const {
    return new (16u) cpActionSelect;
}

void* cpActionSelect::operator new(size_t sz, u32 align) {
    return cpActionSelect::getAllocator()->memAlloc(sz, align, cpActionSelect::DTI.getID());
}

cpActionSelect::cpActionSelect() {
    mId = 0;
    mpModel = nullptr;
    mpSlave = nullptr;
    mpEnemy = nullptr;
    mpKeyCommand = nullptr;
}

__attribute__((noinline)) cpActionSelect::~cpActionSelect() {
    DDON_STUB("cpActionSelect::~cpActionSelect")
    /* stub */
}

void cpActionSelect::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

void cpActionSelect::setup() {
    this->cpComponent::setup();
}

void cpActionSelect::setupComponentPtr() {
    mpKeyCommand = static_cast<cpKeyCommand*>(find(cpKeyCommand::DTI, true, true));
    mpEnemy = static_cast<cpEnemyThink*>(find(cpEnemyThink::DTI, true, true));
    mpSlave = static_cast<cpSlave*>(find(cpSlave::DTI, true, true));
}

void cpActionSelect::move() {
}

void cpActionSelect::kill() {
}

void cpActionSelect::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

u32 cpActionSelect::getDamageAction() {
    u32 ActNo = -1;
    for (u32 i = 0; i < callbackGetDamageAction.mArrayLength; i++) {
        MtObject* pObj = callbackGetDamageAction.getObjectAt(i);
        if (pObj != nullptr && pObj->isKindOf(cpComponent::DTI)) {
            cpComponent* pComp = static_cast<cpComponent*>(pObj);
            if (pComp->isActive()) {
                ActNo = callbackGetDamageAction.executeAt(i);
                break;
            }
        }
    }
    return ActNo;
}

u32 cpActionSelect::getCatchAction() {
    u32 ActNo = 0xffffffff;
    for (u32 i = 0; i < callbackGetCatchAction.mArrayLength; ++i) {
        MtObject* pObj = callbackGetCatchAction.getObjectAt(i);
        if (pObj != nullptr && pObj->isKindOf(cpComponent::DTI)) {
            cpComponent* pComp = static_cast<cpComponent*>(pObj);
            if (pComp->isActive()) {
                return callbackGetCatchAction.executeAt(i);
            }
        }
    }
    return ActNo;
}

u32 cpActionSelect::getTouchAction() {
    u32 ActNo = -1;
    for (u32 i = 0; i < callbackGetTouchAction.mArrayLength; i++) {
        MtObject* pObj = callbackGetTouchAction.getObjectAt(i);
        if (pObj != nullptr && pObj->isKindOf(cpComponent::DTI)) {
            cpComponent* pComp = static_cast<cpComponent*>(pObj);
            if (pComp->isActive()) {
                ActNo = callbackGetTouchAction.executeAt(i);
                break;
            }
        }
    }
    return ActNo;
}

u32 cpActionSelect::getEndAction() {
    u32 ActNo = -1;
    for (u32 i = 0; i < callbackGetEndAction.mArrayLength; i++) {
        MtObject* pObj = callbackGetEndAction.getObjectAt(i);
        if (pObj != nullptr && pObj->isKindOf(cpComponent::DTI)) {
            cpComponent* pComp = static_cast<cpComponent*>(pObj);
            if (pComp->isActive()) {
                ActNo = callbackGetEndAction.executeAt(i);
                break;
            }
        }
    }
    return ActNo;
}

u32 cpActionSelect::getRequestAction() {
    u32 ActNo = -1;
    for (u32 i = 0; i < callbackGetRequestAction.mArrayLength; i++) {
        MtObject* pObj = callbackGetRequestAction.getObjectAt(i);
        if (pObj != nullptr && pObj->isKindOf(cpComponent::DTI)) {
            cpComponent* pComp = static_cast<cpComponent*>(pObj);
            if (pComp->isActive()) {
                ActNo = callbackGetRequestAction.executeAt(i);
                break;
            }
        }
    }
    return ActNo;
}

u32 cpActionSelect::getAutoAction() {
    u32 ActNo = -1;
    for (u32 i = 0; i < callbackGetAutoAction.mArrayLength; i++) {
        MtObject* pObj = callbackGetAutoAction.getObjectAt(i);
        if (pObj != nullptr && pObj->isKindOf(cpComponent::DTI)) {
            cpComponent* pComp = static_cast<cpComponent*>(pObj);
            if (pComp->isActive()) {
                ActNo = callbackGetAutoAction.executeAt(i);
                break;
            }
        }
    }
    return ActNo;
}

void cpActionSelect::clearLocalRequestAction() {
    u32 i = 0;
    if (callbackGetAction.mArrayLength != 0) {
        do {
            if (i < callbackGetAutoAction.mArrayLength) {
                if (callbackGetAutoAction.mpArray[i].mpThis != nullptr) {
                    if (callbackGetAutoAction.mpArray[i].mpFunc != static_cast<unsigned int(MtObject::*)()>(0)) {
                        static_cast<cpActionRequest*>(callbackGetAutoAction.mpArray[i].mpThis)->clearReqestActionAll();
                    }
                }
            }
            i += 1u;
        } while (i < callbackGetAction.mArrayLength);
    }
}

void cpActionSelect::clearReserveAction() {
    for (u32 i = 0; i < callbackClearReserveAct.length(); i++) {
        MtObject* pObj = callbackClearReserveAct.getObjectAt(i);
        if (pObj != nullptr && pObj->isKindOf(cpComponent::DTI)) {
            cpComponent* pComp = static_cast<cpComponent*>(pObj);
            if (pComp->isActive()) {
                cDelegateBase::cNodeT<void (MtObject::*)()>* pNode = callbackClearReserveAct.getNodeAt(i);
                if (pNode != nullptr) {
                    (pNode->mpThis->*pNode->mpFunc)();
                }
            }
        }
    }
}

u32 cpActionSelect::getAction() {
    u32 ActNo = -1;
    for (u32 i = 0; i < callbackGetAction.mArrayLength; i++) {
        MtObject* pObj = callbackGetAction.getObjectAt(i);
        if (pObj != nullptr && pObj->isKindOf(cpComponent::DTI)) {
            cpComponent* pComp = static_cast<cpComponent*>(pObj);
            if (pComp->isActive()) {
                ActNo = callbackGetAction.executeAt(i);
                break;
            }
        }
    }
    return ActNo;
}

f32 cpActionSelect::getMoveSpeed() {
    if (mpKeyCommand != nullptr) {
        return mpKeyCommand->getMoveSpeed();
    } else {
        return 1.0f;
    }
}

u32 cpActionSelect::getMoveType() {
    if (mpKeyCommand != nullptr) {
        return mpKeyCommand->getMoveType();
    } else {
        return 0;
    }
}

f32 cpActionSelect::getAngleY() {
    if (mpKeyCommand != nullptr) {
        if (mpKeyCommand->isActive()) {
            return mpKeyCommand->getAngleY();
        }
    }
    if (mpSlave != nullptr) {
        if (mpSlave->isActive()) {
            return mpSlave->getMoveTargetAngle();
        }
    }
    return mpModel->getFinalAngleY();
}

f32 cpActionSelect::getAngleYActBegin(u32 actNo) {
    if (mpKeyCommand != nullptr) {
        if (mpKeyCommand->isActive()) {
            return mpKeyCommand->getAngleYActBegin(actNo);
        }
    }
    if (mpEnemy != nullptr) {
        if (mpEnemy->mActive) {
            MtVector3 frame40(mpModel->getAngle());
            return frame40.y;
        }
    }
    return mpModel->getFinalAngleY();
}

f32 cpActionSelect::getMoveLvLX() {
    if (mpKeyCommand != nullptr) {
        return mpKeyCommand->getMoveLvLX();
    } else {
        return 0.0f;
    }
}

const MtDTI& cpActionSelect::getDTI() const {
    return cpActionSelect::DTI;
}

