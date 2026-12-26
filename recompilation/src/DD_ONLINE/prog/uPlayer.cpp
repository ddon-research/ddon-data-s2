// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uPlayer.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cCharacterData.h"
#include "cComponentManager.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cDelegate.h"
#include "cEfcHandle.h"
#include "cPlayerLoadManager.h"
#include "cpComponent.h"
#include "cpContentsPlayer.h"
#include "cpInput.h"
#include "cpKeyCommand.h"
#include "cpLockOnTargetManager.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpRotateCtrl.h"
#include "cpScrCollision.h"
#include "cpVibration.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rEffectProvider.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sGame.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uControl.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uPlayer::getDTI() const {
    return uPlayer::DTI;
}

uPlayer::~uPlayer() {
}

void uPlayer::setup() {
    this->uHuman::setup();
    this->uDDOModel::update.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::uPlayer::update, "");
    this->uDDOModel::before.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::uPlayer::before, "");
    if (isMaster()) {
        mpKeyCommand->setActive(true);
        getInputPtr()->setActive(true);
    }
    if (!isMaster()) {
        if (getInputPtr() != nullptr) {
            getInputPtr()->setActive(false);
        }
    }
    if (getScrCollisionPtr() != nullptr) {
        getScrCollisionPtr()->mFilter = 0x20070101;
    }
    if (getLockOnTargetMgrPtr() != nullptr) {
        getLockOnTargetMgrPtr()->setActive(true);
    }
    if (mpRotateCtrl != nullptr) {
        mpRotateCtrl->mDisableReset = true;
    }
    if (getObjCollisionPtr() != nullptr) {
        getObjCollisionPtr()->mHitGroup = 0;
        getObjCollisionPtr()->mPushGroup = 4;
    }
    cpVibration* t0 = mpVibration;
    if (t0 != nullptr) {
        ARC_TAGID t1 = rArchiveListArray::convTagId("game_common");
        t0->setVibrationByArc(t1, static_cast<s32>(rArchiveListArray::convSearchId("RES_ID_PL_COMMON_VIB")), 0u);
        if (isMaster()) {
            if (this->uDDOModel::mIsPlayer) {
                mpVibration->mIsSeqCtrl = true;
                mpVibration->mpSeqCtrlModel = static_cast<uModel*>(this);
            }
        }
    }
    getScrCollisionPtr()->mIsLandCastConvex = true;
    getScrCollisionPtr()->mCastConvexSphereRadius = 17.0f;
    setupActPreInit();
}

void uPlayer::createComponent() {
    uHuman::createComponent();
    cpVibration* pVib = new (16u) cpVibration;
    if (pVib != nullptr) {
        pVib->setParent(getRootComponent());
        pVib->setOwner(this);
        pVib->setOwnerModel(this);
    }
    if (::sQuestManagerExt::getInstance()->isCycleContentsPlayNow() || ::sQuestManagerExt::getInstance()->isEndContentsPlayNow()) {
        cpComponent* pComp = new (16u) cpContentsPlayer;
        if (pComp != nullptr) {
            pComp->setParent(getRootComponent());
            pComp->setOwner(this);
        }
    }
}

void uPlayer::setupComponentPtr() {
    this->uHuman::setupComponentPtr();
}

void uPlayer::before() {
    mIsTargetIconOff = false;
}

__attribute__((weak)) void uPlayer::update() {
    DDON_STUB("uPlayer::update")
    /* stub */
}

void uPlayer::kill() {
    if (getCtrl() != nullptr) {
        if (getCtrl()->mpContextInst != nullptr) {
            cPlayerLoadManager& loadMgr = cContextInterface::getPlayerLoadMgr(getCtrl()->mContextInterface.mpContextInstance);
            loadMgr.returnTicket();
            loadMgr.mPlayerLoadStatus = 0;
            this->uHuman::kill();
        } else {
            this->uHuman::kill();
        }
    } else {
        this->uHuman::kill();
    }
}

const MtVector3 uPlayer::getDefaultTargetPos() {
    uModel::Joint* t0 = getJointFromNo(3u);
    if (t0 != nullptr) {
        return t0->getWorldPos();
    }
    return getTargetPos();
}

void uPlayer::updateEfcHandle() {
    this->uHuman::updateEfcHandle();
    if (mpDyingEfcHandle == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpDyingEfcHandle)) {
        return;
    }
    mpDyingEfcHandle->mpOwner = nullptr;
    mpDyingEfcHandle = nullptr;
}

inline uPlayer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uPlayer::MyDTI uPlayer::DTI("uPlayer", &::uHuman::DTI, 14208ul, 0u, 0u);

MtObject* uPlayer::MyDTI::newInstance() const {
    return new (16u) uPlayer;
}

