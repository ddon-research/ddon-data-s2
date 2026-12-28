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

inline cpAltitudeFallCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpAltitudeFallCtrl::MyDTI cpAltitudeFallCtrl::DTI("cpAltitudeFallCtrl", &::cpComponent::DTI, 168ul, 0u, 0u);

MtObject* cpAltitudeFallCtrl::MyDTI::newInstance() const {
    return new (16u) cpAltitudeFallCtrl;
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

void cpAltitudeFallCtrl::after() {
    if (mIsSearching) {
        return;
    }
    if (!mIsAir) {
        if (mpModel->isObjStatus(2)) {
            mIsAir = true;
            mHighestPointY = getPos().y;
        }
        return;
    }
    if (!mIsFallPath) {
        if (!mpModel->isObjStatus(2) || mRequestInitFlg) {
            init();
            return;
        }
    } else {
        mIsFallPath = false;
    }
    if (mHighestPointY < getPos().y) {
        mHighestPointY = getPos().y;
    }
    if (mpModel->isObjStatus(0x1800)) {
        mHighestPointY = mpModel->getPos().y;
    }
    mFallDistance = getPos().y - mHighestPointY;
    if (!mIsAltitudeFall) {
        f32 damageHeight = getDamageHeightWithAbility();
        bool isActiveAltitudeFall = true;
        if (isActiveAltitudeFall && damageHeight >= mFallDistance) {
            mIsAltitudeFall = true;
            callbackAltitudeFall();
        }
    }
}

void cpAltitudeFallCtrl::setCharParamEnemy(cCharParamEnemy* pParam) {
    if (pParam != nullptr) {
        mDamageHeight = -pParam->mFallDamageCheckHeight;
    } else {
        mDamageHeight = -1000.0f;
    }
}

void cpAltitudeFallCtrl::updatePtr() {
    this->cpComponent::updatePtr();
}

void cpAltitudeFallCtrl::callbackHitLand() {
    bool invalid_land_action = false;
    if (mpModel->getActionRequestPtr() != nullptr) {
        invalid_land_action = (mpModel->getActionRequestPtr()->getLandAction() == static_cast<u32>(-1));
    }
    
    if (mpModel->isObjStatus(2) && mpModel->isObjStatusOld(2)) {
        sCollision::Param Param(0x7fffffff, 0x3fffffff, nullptr, 0, 10, nullptr, true, 1, 0, true);
        Param.setCollisionTarget(1, 0x20070101, 1, true);
        sCollision::TriangleInfo HitInfo;
        MtLineSegment sg;
        if (mpModel->getScrCollisionPtr() != nullptr) {
            sg.p1 = mpModel->getScrCollisionPtr()->getAdustPos();
        } else {
            sg.p1 = getPos();
        }
        sg.p0 = sg.p1;
        sg.p1.y += -500.0f;
        if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &HitInfo, Param)) {
            mFallDistance = HitInfo.hit_pos.y - mHighestPointY;
            if (mFallDistance <= getDamageHeightWithAbility() && !invalid_land_action) {
                mIsAltitudeFall = true;
            }
        }
    }
    
    if (mIsAltitudeFall) {
        callbackAltitudeFallLand();
    }
    
    if (!invalid_land_action) {
        mRequestInitFlg = true;
    }
    mLastFallDistance = mFallDistance;
}

void cpAltitudeFallCtrl::callbackFall() {
    mIsFallPath = true;
    mIsAir = true;
    mHighestPointY = getPos().y;
}

const MtDTI& cpAltitudeFallCtrl::getDTI() const {
    return cpAltitudeFallCtrl::DTI;
}

