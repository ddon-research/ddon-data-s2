// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpWallMaria.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../XFramework/cResource.h"
#include "cpComponent.h"
#include "cpOcdCtrl.h"
#include "cpScrCollision.h"
#include "../../generated/shared/nDDOMath.h"
#include "rEmWeakSafe.h"
#include "../../XFramework/sCollision.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpWallMaria::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpWallMaria::MyDTI cpWallMaria::DTI("cpWallMaria", &::cpComponent::DTI, 192ul, 0u, 0u);

MtObject* cpWallMaria::MyDTI::newInstance() const {
    return new (16u) cpWallMaria;
}

void* cpWallMaria::operator new(size_t sz, u32 align) {
    return cpWallMaria::getAllocator()->memAlloc(sz, align, cpWallMaria::DTI.getID());
}

cpWallMaria::cpWallMaria() : mIsEnableWallMaria(false), mIsOldPosEnable(false), mParentJntNo(-1), mSafeJntNo(-1), mOldPos(MtVector3::Zero), mPushVel(MtVector3::Zero), mOffset(MtVector3::Zero), mpModel(nullptr), mpWeakSafe(nullptr) {
    mSphere = MtSphere(MtVector3::Zero, 1.0f);
    mSphereSafe = MtSphere(MtVector3::Zero, 1.0f);
}

void cpWallMaria::updatePtr() {
    this->cpComponent::updatePtr();
}

void cpWallMaria::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

void cpWallMaria::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mOldPos.x = offset.x + mOldPos.x;
    mOldPos.y = offset.y + mOldPos.y;
    mOldPos.z = offset.z + mOldPos.z;
}

void cpWallMaria::kill() {
    if (mpWeakSafe == nullptr) {
        return;
    }
    mpWeakSafe->release();
    mpWeakSafe = nullptr;
}

void cpWallMaria::setup() {
    this->cpComponent::setup();
    mSphereSafe.r = 5.0f;
}

void cpWallMaria::setResource(rEmWeakSafe* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpWeakSafe != nullptr) {
        mpWeakSafe->release();
        mpWeakSafe = nullptr;
    }
    mpWeakSafe = pRes;
    pRes->addRef();
    cEmWeakSafe* pSafe = pRes->getData(0);
    if (pSafe != nullptr) {
        mParentJntNo = pSafe->mParentJntNo;
        mSphere.r = pSafe->mKeepSphereRad;
        mOffset = pSafe->mOffset;
        mSafeJntNo = pSafe->mSafeJntNo;
    }
}

__attribute__((weak)) void cpWallMaria::after() {
    DDON_STUB("cpWallMaria::after")
    /* stub */
}

const MtDTI& cpWallMaria::getDTI() const {
    return cpWallMaria::DTI;
}

