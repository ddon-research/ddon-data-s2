// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uCorePointSearch.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "cComponentManager.h"
#include "cDelegate.h"
#include "cHitNode.h"
#include "cObjHitCache.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpObjCollision.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "uCameraGame.h"
#include "uDDOModel.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uCorePointSearch::getDTI() const {
    return uCorePointSearch::DTI;
}

uCorePointSearch::~uCorePointSearch() {
}

void uCorePointSearch::updatePtr() {
    this->uDDOModel::updatePtr();
    if (mpOwnerHm == nullptr) {
        return;
    }
    if (mpOwnerHm->isEnable()) {
        return;
    }
    mpOwnerHm = nullptr;
}

__attribute__((weak)) void uCorePointSearch::createComponent() {
    DDON_STUB("uCorePointSearch::createComponent")
    /* stub */
}

void uCorePointSearch::callbackAttack(cHitInfo* pHitInfo) {
    this->uDDOModel::callbackAttack(pHitInfo);
    if (mpOwnerHm == nullptr) {
        return;
    }
    mpOwnerHm->searchCorepoint(pHitInfo);
}

void uCorePointSearch::callbackAttackTest(cHitInfo* pHitInfo) {
    this->uDDOModel::callbackAttackTest(pHitInfo);
    if (mpOwnerHm == nullptr) {
        return;
    }
    mpOwnerHm->searchCorepoint(pHitInfo);
}

void uCorePointSearch::setup() {
    this->uDDOModel::setup();
    getObjCollisionPtr()->mHitGroup = 0;
    this->uDDOModel::update.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::uCorePointSearch::update, "");
}

__attribute__((weak)) void uCorePointSearch::update() {
    DDON_STUB("uCorePointSearch::update")
    /* stub */
}

void uCorePointSearch::kill() {
    this->uDDOModel::kill();
    if (getObjCollisionPtr() == nullptr) {
        return;
    }
    if (mpNode == nullptr) {
        return;
    }
    getObjCollisionPtr()->killNode(mpNode);
}

void uCorePointSearch::initCoreSearch(const uCorePointSearch::cCoreSearchInfo& info) {
    if (info.mprColRes == nullptr) {
        return;
    }
    getObjCollisionPtr()->setResource(info.mprColRes, 0u);
    if ((mpNode = getObjCollisionPtr()->createNodeFromIndex(0u, static_cast<s32>(info.mIndex), false, 0xFFFFFFFFu)) == nullptr) {
        return;
    }
    mRadius = info.mRadius;
    mOffset0.x = info.mOffset0.x;
    mOffset0.y = info.mOffset0.y;
    mOffset0.z = info.mOffset0.z;
    mOffset0.pad_ = 0.0f;
    mOffset1.x = info.mOffset1.x;
    mOffset1.y = info.mOffset1.y;
    mOffset1.z = info.mOffset1.z;
    mOffset1.pad_ = 0.0f;
}

inline uCorePointSearch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCorePointSearch::MyDTI uCorePointSearch::DTI("uCorePointSearch", &::uDDOModel::DTI, 9392ul, 0u, 0u);

MtObject* uCorePointSearch::MyDTI::newInstance() const {
    return new (16u) uCorePointSearch;
}

const MtDTI& uCorePointSearch::cCoreSearchInfo::getDTI() const {
    return uCorePointSearch::cCoreSearchInfo::DTI;
}

void uCorePointSearch::cCoreSearchInfo::operator delete(void* p_addr) {
    uCorePointSearch::cCoreSearchInfo::getAllocator()->memFree(p_addr);
}

inline uCorePointSearch::cCoreSearchInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCorePointSearch::cCoreSearchInfo::MyDTI uCorePointSearch::cCoreSearchInfo::DTI("uCorePointSearch::cCoreSearchInfo", &::MtObject::DTI, 64ul, 0u, 0u);

MtObject* uCorePointSearch::cCoreSearchInfo::MyDTI::newInstance() const {
    return new (16u) uCorePointSearch::cCoreSearchInfo;
}

