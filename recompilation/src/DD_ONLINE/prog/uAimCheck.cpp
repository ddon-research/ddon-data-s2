// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uAimCheck.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "cComponentManager.h"
#include "cDelegate.h"
#include "cHitNode.h"
#include "cObjHitCache.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpObjCollision.h"
#include "cpWorkRate.h"
#include "../../generated/shared/nDDOMath.h"
#include "sArchiveManager.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/uBaseModel.h"
#include "uCameraGame.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uAimCheck::getDTI() const {
    return uAimCheck::DTI;
}

uAimCheck::~uAimCheck() {
}

__attribute__((weak)) void uAimCheck::setup() {
    DDON_STUB("uAimCheck::setup")
    /* stub */
}

void uAimCheck::kill() {
    this->uDDOModel::kill();
    if (mpOwner == nullptr) {
        return;
    }
    if (mpOwner->getObjCollisionPtr() == nullptr) {
        return;
    }
    mpOwner->getObjCollisionPtr()->killNode(mpNode);
}

__attribute__((weak)) void uAimCheck::createComponent() {
    DDON_STUB("uAimCheck::createComponent")
    /* stub */
}

__attribute__((weak)) void uAimCheck::callbackAttackTest(cHitInfo* pHitInfo) {
    DDON_STUB("uAimCheck::callbackAttackTest")
    /* stub */
}

__attribute__((weak)) void uAimCheck::initAim(uAimCheck::AIM_TYPE type, const MtVector3& ofs0, const MtVector3& ofs1, f32 rad, s32 joint, u32 filter) {
    DDON_STUB("uAimCheck::initAim")
    /* stub */
}

void uAimCheck::updatePtr() {
    if (mpTarget == nullptr) {
        return;
    }
    if (mpTarget->isEnable()) {
        return;
    }
    mpTarget = nullptr;
}

__attribute__((weak)) void uAimCheck::update() {
    DDON_STUB("uAimCheck::update")
    /* stub */
}

__attribute__((weak)) void uAimCheck::setCollision() {
    DDON_STUB("uAimCheck::setCollision")
    /* stub */
}

inline uAimCheck::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAimCheck::MyDTI uAimCheck::DTI("uAimCheck", &::uDDOModel::DTI, 9472ul, 0u, 0u);

__attribute__((weak)) MtObject* uAimCheck::MyDTI::newInstance() const {
    DDON_STUB("uAimCheck::MyDTI::newInstance")
    return nullptr;
}

