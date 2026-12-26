// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpAltitudeFallCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "cCharParamEnemy.h"
#include "cContextPlayerInfo.h"
#include "cDelegate.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
#include "cpScrCollision.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpAltitudeFallCtrl::getDTI() const {
    return cpAltitudeFallCtrl::DTI;
}

void* cpAltitudeFallCtrl::operator new(size_t sz, u32 align) {
    return cpAltitudeFallCtrl::getAllocator()->memAlloc(sz, align, cpAltitudeFallCtrl::DTI.getID());
}

cpAltitudeFallCtrl::cpAltitudeFallCtrl() {
    mIsSearching = false;
    mIsFallPath = false;
    mHighestPointY = 0.0f;
    mIsAir = false;
    mIsAltitudeFall = false;
    mFallDistance = 0.0f;
    mLastFallDistance = 0.0f;
    mDamageHeight = -1500.0f;
    mRequestInitFlg = false;
    mpModel = nullptr;
}

cpAltitudeFallCtrl::~cpAltitudeFallCtrl() {
    DDON_STUB("cpAltitudeFallCtrl::~cpAltitudeFallCtrl")
    /* stub */
}

void cpAltitudeFallCtrl::setup() {
    cpComponent::setup();
    mpModel = static_cast<uDDOModel*>(mpOwner->cast(uDDOModel::DTI));
    if (mpModel == nullptr) {
        return;
    }
    mpModel->after.add(static_cast<MtObject*>(this), &cpAltitudeFallCtrl::after, "");
    f32 height = -1000.0f;
    mDamageHeight = height;
}

void cpAltitudeFallCtrl::updatePtr() {
    this->cpComponent::updatePtr();
}

__attribute__((weak)) void cpAltitudeFallCtrl::after() {
    DDON_STUB("cpAltitudeFallCtrl::after")
    /* stub */
}

void cpAltitudeFallCtrl::setCharParamEnemy(cCharParamEnemy* pParam) {
    if (pParam != nullptr) {
        mDamageHeight = -pParam->mFallDamageCheckHeight;
    } else {
        mDamageHeight = -1000.0f;
    }
}

__attribute__((weak)) void cpAltitudeFallCtrl::callbackHitLand() {
    DDON_STUB("cpAltitudeFallCtrl::callbackHitLand")
    /* stub */
}

void cpAltitudeFallCtrl::callbackFall() {
    // Approximate from the ELF
    mIsFallPath = true;
    mIsAir = true;
    uDDOModel* t0 = mpModel;
    uCoord* t1 = t0->mpParent;
    if (t1 != nullptr) {
        mHighestPointY = t0->getWorldPos().y;
    } else {
        f32 t3 = t0->mPos.x;
        f32 t4 = t0->mPos.y;
        f32 t5 = t0->mPos.z;
        mHighestPointY = t4;
    }
}

inline cpAltitudeFallCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpAltitudeFallCtrl::MyDTI cpAltitudeFallCtrl::DTI("cpAltitudeFallCtrl", &::cpComponent::DTI, 168ul, 0u, 0u);

MtObject* cpAltitudeFallCtrl::MyDTI::newInstance() const {
    return new (16u) cpAltitudeFallCtrl;
}

