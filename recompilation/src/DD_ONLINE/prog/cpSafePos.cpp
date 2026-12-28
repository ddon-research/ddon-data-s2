// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpSafePos.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cContextInterface.h"
#include "cDelegate.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpRootComponent.h"
#include "cpScrCollision.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rCollisionHeightField.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "sOmManager.h"
#include "sWorldOffset.h"
#include "uControl.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpSafePos::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpSafePos::MyDTI cpSafePos::DTI("cpSafePos", &::cpComponent::DTI, 1072ul, 0u, 0u);

MtObject* cpSafePos::MyDTI::newInstance() const {
    return new (16u) cpSafePos;
}

void* cpSafePos::operator new(size_t sz, u32 align) {
    return cpSafePos::getAllocator()->memAlloc(sz, align, cpSafePos::DTI.getID());
}

cpSafePos::cpSafePos() {
    initPos(MtVector3::Zero);
    mIsNowSafePos = false;
    clearLoopCount();
}

cpSafePos::~cpSafePos() {
}

void cpSafePos::setup() {
    cpComponent::setup();
    mpModel = static_cast<uDDOModel*>(getOwner());
    if (mpModel != nullptr) {
        initPos(mpModel->getPos());
    }
    cpRootComponent* pRootComponent = static_cast<cpRootComponent*>(getRootComponent());
    if (pRootComponent != nullptr) {
        pRootComponent->compMoveAfter.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &cpSafePos::compMoveAfter, "");
    }
}

void cpSafePos::compMoveAfter() {
    if (checkSafePos()) {
        mIsNowSafePos = true;
        if (mpModel->isObjStatus(1024)) {
            MtVector3 wpos = mpModel->getWorldPos();
            f32 LenSq = (mPosHistory[0] - wpos).lengthSq();
            if (LenSq >= 10000.0f) {
                for (s32 i = 59; i > 0; i--) {
                    mPosHistory[i] = mPosHistory[i - 1];
                }
                mPosHistory[0] = wpos;
                if (mpModel->isMaster()) {
                    cContextInterface context = mpModel->getContextInterface();
                    context.setLastSafePos(mPosHistory[0]);
                }
            }
            clearLoopCount();
        }
    } else {
        mIsNowSafePos = false;
    }
    if (mInfiLoopCheckCount >= 4) {
        MtVector3 tmp = mPosHistory[0];
        for (u32 i = 0; i < 59; i++) {
            mPosHistory[i] = mPosHistory[i + 1];
        }
        mPosHistory[59] = tmp;
        clearLoopCount();
    }
    if (sOmManager::getInstance()->isMoveFloorNow()) {
        if (mpModel->mIsPlayer || mpModel->mIsPawn) {
            MtVector3 startPos = MtVector3::Zero;
            MtVector3 ang = MtVector3::Zero;
            static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStartPosAng(0, startPos, ang, cContextInterface::getMemberIndex(mpModel->getContextInst()));
            initPos(startPos);
        } else if (mpModel->getCtrl() != nullptr) {
            initPos(mpModel->getCtrl()->getSetPos());
        }
    }
}

void cpSafePos::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

bool cpSafePos::checkSafePos() {
    if (!sOmManager::getInstance()->isMoveFloorNow()) {
    if (!mpModel->isHugebleSafePos()) {
        return false;
    }
    if (sOmManager::getInstance()->isInAtkOm(sWorldOffset::getInstance()->getRealPos(mpModel->getWorldPos()), 300.0f)) {
        return false;
    }
    if (mpModel->getScrCollisionPtr() && !mpModel->getScrCollisionPtr()->isHitLand()) {
        return false;
    }
    cGroundAttrInfo* pGroundInfo = mpModel->getGroundInfoScr();
    if (!pGroundInfo || !pGroundInfo->isEnable() || !(pGroundInfo->mHitFlag & sCollision::HIT_GROUND)) {
        return false;
    }
    sCollision::TriangleInfo* pTri = &pGroundInfo->mTriangle;
    if (pTri->getHitTargetOwner() && !(pTri->getHitTargetOwner()->getDTI() == uDDOModel::DTI)) {
        return false;
    }
    uDDOModel* pModel = static_cast<uDDOModel*>(pTri->getHitTargetOwner());
    if (pModel && pModel->mIsOmModel) {
        return false;
    }
    cGroundAttrInfo* pWaterInfo = mpModel->getGroundInfoWaterDepth();
    if (!pWaterInfo || !pWaterInfo->isEnable()) {
        return false;
    }
    if (pWaterInfo->mHitFlag && (pWaterInfo->mTriangle.getAttribute() & 0x4000000)) {
        return false;
    }
    if (!(pTri->getUserAttribute(0) & 3)) {
        return true;
    }
    }
    return false;
}

void cpSafePos::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    for (u32 i = 0u; i < 60u; ++i) {
        this->mPosHistory[i] += offset;
    }
}

void cpSafePos::forceUpdateSafePos(const MtVector3& pos) {
    updateSafePos(pos);
}

void cpSafePos::requestSafePosSetLand() {
    MtVector3 tmp = mPosHistory[0];
    MtLineSegment ls;
    ls.p0 = tmp;
    ls.p1 = tmp;
    tmp.y += 1000.0f;
    ls.p1.y = tmp.y;
    sCollision::Param param(0x7fffffff, 0x3fffffff, nullptr, 0, 10, nullptr, true, 1, 0, true);
    param.setCollisionTarget(1, 0x20070101, 1, true);
    sCollision::TriangleInfo tri;
    if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(ls, false, &tri, param)) {
        tmp.y = tri.hit_pos.y;
    }
    ls.p0 = tmp;
    ls.p1 = tmp;
    ls.p1.y -= 3000.0f;
    sCollision::TriangleInfo tri2;
    if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(ls, false, &tri2, param)) {
        updateSafePos(tri2.hit_pos);
    }
}

const MtDTI& cpSafePos::getDTI() const {
    return cpSafePos::DTI;
}

void cpSafePos::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

