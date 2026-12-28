// Reconstructed from the game's DWARF debug information.
#include <new>
#include <float.h>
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

inline uCorePointSearch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCorePointSearch::MyDTI uCorePointSearch::DTI("uCorePointSearch", &::uDDOModel::DTI, 9392ul, 0u, 0u);

inline uCorePointSearch::cCoreSearchInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCorePointSearch::cCoreSearchInfo::MyDTI uCorePointSearch::cCoreSearchInfo::DTI("uCorePointSearch::cCoreSearchInfo", &::MtObject::DTI, 64ul, 0u, 0u);

MtObject* uCorePointSearch::MyDTI::newInstance() const {
    return new (16u) uCorePointSearch;
}

MtObject* uCorePointSearch::cCoreSearchInfo::MyDTI::newInstance() const {
    return new (16u) uCorePointSearch::cCoreSearchInfo;
}

void uCorePointSearch::cCoreSearchInfo::operator delete(void* p_addr) {
    uCorePointSearch::cCoreSearchInfo::getAllocator()->memFree(p_addr);
}

uCorePointSearch::~uCorePointSearch() {
}

__attribute__((weak)) void uCorePointSearch::createComponent() {
    DDON_STUB("uCorePointSearch::createComponent")
    /* stub */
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

void uCorePointSearch::setup() {
    this->uDDOModel::setup();
    getObjCollisionPtr()->mHitGroup = 0;
    this->uDDOModel::update.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::uCorePointSearch::update, "");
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

void uCorePointSearch::update() {
    if (mpNode == nullptr || mpOwnerHm == nullptr) {
        return;
    }
    if (!mpOwnerHm->isMyPlayer() && !mpOwnerHm->isMyPawn()) {
        return;
    }
    if (sCamera::getInstance() == nullptr || static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera() == nullptr) {
        return;
    }
    MtMatrix mat;
    MtVector3 vec;
    if (mpOwnerHm->isMyPlayer()) {
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
        mPos = pCamera->getCameraPos();
        vec = pCamera->getTargetPos() - pCamera->getCameraPos();
    } else {
        vec = mpOwnerHm->getBowNetAimPos() - MtVector3(mpOwnerHm->getWorldMatrix(12).m[3]);
        f32 len = vec.length();
        if (len >= FLT_EPSILON) {
            vec = vec.normalize();
        } else {
            vec = MtVector3::AxisZ;
        }
        MtVector3 tmp_pos(mpOwnerHm->getWorldMatrix(12).m[3]);
        mPos = tmp_pos - vec * 500.0f;
    }
    if (!nDDOMath::calcRotateVectorZY(mat, vec, MtVector3::AxisY, MtVector3::AxisX, MtVector3::Zero)) {
        mat.identity();
    }
    mQuat.setRotationMatrix(mat);
    MtCapsule cap;
    cap.p0 = mOffset0;
    cap.p1 = mOffset1;
    cap.r = mRadius;
    MtVector3 pos = mPos;
    MtMatrix mat2;
    mat2.setRotateQuaternion(mQuat);
    mat2.m[3].x = pos.x;
    mat2.m[3].y = pos.y;
    mat2.m[3].z = pos.z;
    cap.p0 = cap.p0.transformCoord(mat2);
    cap.p1 = cap.p1.transformCoord(mat2);
    mpNode->setCapsule(0, cap);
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

const MtDTI& uCorePointSearch::getDTI() const {
    return uCorePointSearch::DTI;
}

const MtDTI& uCorePointSearch::cCoreSearchInfo::getDTI() const {
    return uCorePointSearch::cCoreSearchInfo::DTI;
}

