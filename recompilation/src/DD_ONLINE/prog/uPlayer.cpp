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

inline uPlayer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uPlayer::MyDTI uPlayer::DTI("uPlayer", &::uHuman::DTI, 14208ul, 0u, 0u);

MtObject* uPlayer::MyDTI::newInstance() const {
    return new (16u) uPlayer;
}

uPlayer::~uPlayer() {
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

void uPlayer::update() {
    if (!isMaster()) {
        return;
    }
    if (isDead()) {
        return;
    }
    bool isStone = getOcdCtrlPtr()->isOcdActive(0x100a) || getOcdCtrlPtr()->isOcdActive(0x100b);
    f32 nowHelth = getHpRoot();
    bool isDispFilter = false;
    if (mpContextPlayerInfo == nullptr || mpContextPlayerInfo->checkDying()) {
        if (!isStone) {
            cCharacterData* pData = sGame::getInstance()->getCharData();
            isDispFilter = pData->getOptionData().mIsDyingFilterDisp;
            if (!mIsDying) {
                if (isDispFilter) {
                    rEffectProvider* pEpv = static_cast<sEffectExt*>(sEffect::getInstance())->getCommonEPV(0);
                    mpDyingEfcHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setE2DEffect(pEpv, 1, 6, this);
                }
                static_cast<sSoundExt*>(sSound::getInstance())->requestSe(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 90, reinterpret_cast<uintptr>(this), this, -1, 0, nullptr, nullptr);
            } else if (!isDispFilter) {
                if (mpDyingEfcHandle != nullptr) {
                    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpDyingEfcHandle, 1);
                    mpDyingEfcHandle = nullptr;
                }
            }
            if (isDispFilter && mpDyingEfcHandle == nullptr) {
                rEffectProvider* pEpv = static_cast<sEffectExt*>(sEffect::getInstance())->getCommonEPV(0);
                mpDyingEfcHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setE2DEffect(pEpv, 1, 6, this);
            }
            mIsDying = true;
            return;
        }
        if (!mIsDying) {
            return;
        }
    } else if (isStone || !mIsDying) {
        mIsDying = false;
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpDyingEfcHandle, 1);
    mpDyingEfcHandle = nullptr;
    mIsDying = false;
}

void uPlayer::before() {
    mIsTargetIconOff = false;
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

const MtVector3 uPlayer::getDefaultTargetPos() {
    uModel::Joint* t0 = getJointFromNo(3u);
    if (t0 != nullptr) {
        return t0->getWorldPos();
    }
    return getTargetPos();
}

const MtDTI& uPlayer::getDTI() const {
    return uPlayer::DTI;
}

