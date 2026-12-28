// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpHumanWarpCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cDelegate.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
#include "cpSafePos.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sPlayerManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpHumanWarpCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpHumanWarpCtrl::MyDTI cpHumanWarpCtrl::DTI("cpHumanWarpCtrl", &::cpComponent::DTI, 128ul, 0u, 0u);

MtObject* cpHumanWarpCtrl::MyDTI::newInstance() const {
    return new (16u) cpHumanWarpCtrl;
}

void* cpHumanWarpCtrl::operator new(size_t sz, u32 align) {
    return cpHumanWarpCtrl::getAllocator()->memAlloc(sz, align, cpHumanWarpCtrl::DTI.getID());
}

cpHumanWarpCtrl::cpHumanWarpCtrl() {
    const f32 t0 = MtVector3::Zero.y;
    const f32 t1 = MtVector3::Zero.z;
    mHumanWarpInfo.elems[0].mWarpWorldPos.x = MtVector3::Zero.x;
    mHumanWarpInfo.elems[0].mWarpWorldPos.y = t0;
    mHumanWarpInfo.elems[0].mWarpWorldPos.z = t1;
    mHumanWarpInfo.elems[0].mWarpWorldPos.pad_ = 0.0f;
    mHumanWarpInfo.elems[0].mWarpAngle = 0.0f;
    mHumanWarpInfo.elems[0].mWarpRno = 0;
    mpHuman = nullptr;
}

void cpHumanWarpCtrl::updatePtr() {
    this->cpComponent::updatePtr();
}

void cpHumanWarpCtrl::setOwner(MtObject* pOwner) {
    cpComponent::setOwner(pOwner);
    mpHuman = static_cast<uHuman*>(pOwner->cast(uHuman::DTI));
}

void cpHumanWarpCtrl::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
}

void cpHumanWarpCtrl::kill() {
}

void cpHumanWarpCtrl::setup() {
    this->cpComponent::setup();
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->uDDOModel::before.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpHumanWarpCtrl::before, "");
    mpHuman->uDDOModel::update.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpHumanWarpCtrl::update, "");
    mpHuman->uDDOModel::after.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpHumanWarpCtrl::after, "");
}

void cpHumanWarpCtrl::before() {
    beforeSubOneWayOm();
}

void cpHumanWarpCtrl::update() {
}

void cpHumanWarpCtrl::after() {
}

void cpHumanWarpCtrl::beforeSubOneWayOm() {
    if (!mpHuman->isMaster()) {
        return;
    }
    stHumanWarpInfo& info = mHumanWarpInfo[WARP_TYPE_ONE_WAY_OM];
    if (mpHuman->isPlayer()) {
        switch (info.mWarpRno) {
        case WARP_RNO_ONEWAY_OM_START:
            info.mWarpRno = WARP_RNO_ONEWAY_OM_MOVE;
            break;
        case WARP_RNO_ONEWAY_OM_MOVE:
            mpHuman->requestVanishEffect(false);
            mpHuman->getActionRequestPtr()->requestAction(1);
            mpHuman->resetPos(sWorldOffset::getInstance()->getOffsetPos(info.mWarpWorldPos));
            mpHuman->setAngle(info.mWarpAngle);
            if (mpHuman->mpSafePos != nullptr) {
                mpHuman->mpSafePos->forceUpdateSafePos(sWorldOffset::getInstance()->getOffsetPos(info.mWarpWorldPos));
            }
            info.mWarpRno = WARP_RNO_ONEWAY_OM_AFTER_MOVE;
            break;
        case WARP_RNO_ONEWAY_OM_AFTER_MOVE:
            mpHuman->requestVanishEffect(false);
            if (mpHuman->isMyPlayer()) {
                static_cast<sCameraExt*>(sCamera::getInstance())->resetGameCamera();
            }
            info.reset();
            break;
        default:
            break;
        }
    } else if (mpHuman->isPawn()) {
        switch (info.mWarpRno) {
        case WARP_RNO_ONEWAY_OM_START:
            info.mWarpRno = WARP_RNO_ONEWAY_OM_MOVE;
            break;
        case WARP_RNO_ONEWAY_OM_MOVE: {
            uHuman* pMaster = sPlayerManager::getInstance()->getMyPlayer();
            const cpHumanWarpCtrl* pCtrl = pMaster->getHumanWarpCtrl();
            if (pCtrl == nullptr) {
                info.reset();
                break;
            }
            bool isEndAction = false;
            if (pCtrl->mHumanWarpInfo[WARP_TYPE_ONE_WAY_OM].mWarpRno != WARP_RNO_COMMON_NONE) {
                break;
            }
            mpHuman->requestVanishEffect(false);
            mpHuman->resetPos(sWorldOffset::getInstance()->getOffsetPos(info.mWarpWorldPos));
            mpHuman->setAngle(info.mWarpAngle);
            isEndAction = mpHuman->isEventEndWaitSet();
            if (isEndAction) {
                mpHuman->getActionRequestPtr()->requestAction(1);
            }
            if (mpHuman->mpSafePos != nullptr) {
                mpHuman->mpSafePos->forceUpdateSafePos(sWorldOffset::getInstance()->getOffsetPos(info.mWarpWorldPos));
            }
            info.mWarpRno = WARP_RNO_ONEWAY_OM_AFTER_MOVE;
            break;
        }
        case WARP_RNO_ONEWAY_OM_AFTER_MOVE:
            mpHuman->requestVanishEffect(false);
            info.reset();
            break;
        default:
            break;
        }
    }
}

void cpHumanWarpCtrl::requestOneWayWarp(const MtVector3& worldPos, const f32 angle) {
    mHumanWarpInfo.elems[0].mWarpRno = 1;
    mHumanWarpInfo.elems[0].mWarpWorldPos = worldPos;
    mHumanWarpInfo.elems[0].mWarpAngle = angle;
}

const MtDTI& cpHumanWarpCtrl::getDTI() const {
    return cpHumanWarpCtrl::DTI;
}

