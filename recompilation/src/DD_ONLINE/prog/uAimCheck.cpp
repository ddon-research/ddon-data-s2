// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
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
#include "cpJob03.h"
#include "cpObjCollision.h"
#include "cpWorkRate.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rObjCollision.h"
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

inline uAimCheck::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAimCheck::MyDTI uAimCheck::DTI("uAimCheck", &::uDDOModel::DTI, 9472ul, 0u, 0u);

MtObject* uAimCheck::MyDTI::newInstance() const {
    return new (16u) uAimCheck;
}

uAimCheck::~uAimCheck() {
}

__attribute__((weak)) void uAimCheck::createComponent() {
    DDON_STUB("uAimCheck::createComponent")
    /* stub */
}

void uAimCheck::setup() {
    this->uDDOModel::setup();
    this->uDDOModel::update.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::uAimCheck::update, "");
    getObjCollisionPtr()->mHitGroup = 0;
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

void uAimCheck::setCollision() {
    if (mpNode != nullptr) {
        if (mAimType == AIM_CAMERA) {
            MtCapsule cap;
            cap.p0 = mAimOfs0;
            cap.p1 = mAimOfs1;
            cap.r = mAimRad * mRadiusRate;
            uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
            MtVector3 pos(mPos);
            if (pCamera != nullptr) {
                pos = pCamera->getCameraPos();
            }
            MtMatrix mat;
            mat.setRotateQuaternion(mQuat);
            mat.setPos(pos);
            cap.p0 = cap.p0.transformCoord(mat);
            cap.p1 = cap.p1.transformCoord(mat);
            mpNode->setCapsule(0, cap);
        } else if (mAimType == AIM_FALL_SHOT) {
            MtCapsule cap;
            cap.p0 = mpOwner->mpJob03->getShotUpShotPos();
            cap.p1 = mpOwner->mpJob03->getShotUpTargetPos();
            cap.r = mAimRad * mRadiusRate;
            mpNode->setCapsule(0, cap);
        }
    }
    mHitCnt = 0;
    mPrioDot = -1.0f;
}

void uAimCheck::callbackAttackTest(cHitInfo* pHitInfo) {
    uDDOModel::callbackAttackTest(pHitInfo);
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->mpDfdModel == nullptr) {
        return;
    }
    u32 attr = mFilter;
    if (attr != 0) {
        const uDDOModel* pObj = pHitInfo->mpDfdModel;
        if (attr & FILTER_CHARACTER_BASE) {
            if (!pObj->isCharacter()) {
                return;
            }
        }
    }
    const uDDOModel* pObj = pHitInfo->mpDfdModel;
    if (pObj != nullptr && pObj->isShlBase()) {
        const uShlBase* pShl = static_cast<const uShlBase*>(pObj);
        if (pShl->getShlId() == nShlBase::SHL_ID_JOB03_NML2_HIBANA) {
            return;
        }
    }
    uCameraGame* pCamera = static_cast<sCameraExt*>(sCameraExt::getInstance())->getPlayerCamera();
    MtVector3 cameraPos(mPos);
    if (pCamera != nullptr) {
        cameraPos = pCamera->getCameraPos();
    }
    MtVector3 vec = pHitInfo->mHitPos - cameraPos;
    f32 dot = vec.normalize().innerProduct(mAimVec);
    bool isUpdate = false;
    f32 length = (cameraPos - pHitInfo->mHitPos).length();
    if (mHitCnt == 0) {
        isUpdate = true;
    } else if (length < mAimLength) {
        isUpdate = true;
    }
    if (isUpdate) {
        mAimLength = length;
        mPrioDot = dot;
        mAimPos = pHitInfo->mHitPos;
        mpTarget = pHitInfo->mpDfdModel;
        mAimFlag = 2;
    }
    mHitCnt++;
}

void uAimCheck::initAim(uAimCheck::AIM_TYPE type, const MtVector3& ofs0, const MtVector3& ofs1, f32 rad, s32 joint, u32 filter) {
    mAimType = type;
    mAimOfs0 = ofs0;
    mAimOfs1 = ofs1;
    mAimRad = rad;
    mJoint = joint;
    mFilter = filter;
    mRadiusRate = 1.0f;
    MtCapsule cap1;
    cap1.p0 = MtVector3::Zero;
    cap1.p1 = MtVector3::AxisZ;
    cap1.r = rad;
    if (mpNode != nullptr) {
        if (mpOwner != nullptr && mpOwner->getObjCollisionPtr() != nullptr) {
            mpOwner->getObjCollisionPtr()->killNode(mpNode);
            mpNode = nullptr;
        }
    }
    cResource* pRes = sArchiveManager::getInstance()->createRes("Human", "RES_ID_HM_PROG_COL", 1u, false);
    if (pRes != nullptr) {
        getObjCollisionPtr()->setResource(static_cast<rObjCollision*>(pRes), 0);
        pRes->release();
    }
    mpNode = getObjCollisionPtr()->createNodeFromIndex(0, 11, false, 0xffffffffu);
    if (mpNode != nullptr) {
        mpNode->setCapsule(0, cap1);
    }
}

const MtDTI& uAimCheck::getDTI() const {
    return uAimCheck::DTI;
}

