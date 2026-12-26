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

const MtDTI& cpSafePos::getDTI() const {
    return cpSafePos::DTI;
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

void cpSafePos::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

__attribute__((weak)) void cpSafePos::setup() {
    DDON_STUB("cpSafePos::setup")
    /* stub */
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

void cpSafePos::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    for (u32 i = 0u; i < 60u; ++i) {
        this->mPosHistory[i] += offset;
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

__attribute__((weak)) bool cpSafePos::checkSafePos() {
    DDON_STUB("cpSafePos::checkSafePos")
    return {};
}

__attribute__((weak)) void cpSafePos::forceUpdateSafePos(const MtVector3& pos) {
    DDON_STUB("cpSafePos::forceUpdateSafePos")
    /* stub */
}

__attribute__((weak)) void cpSafePos::requestSafePosSetLand() {
    DDON_STUB("cpSafePos::requestSafePosSetLand")
    /* stub */
}

inline cpSafePos::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpSafePos::MyDTI cpSafePos::DTI("cpSafePos", &::cpComponent::DTI, 1072ul, 0u, 0u);

MtObject* cpSafePos::MyDTI::newInstance() const {
    return new (16u) cpSafePos;
}

