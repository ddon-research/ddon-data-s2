// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateOrbPlPowerUp2.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cEfcHandle.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "cTalkState.h"
#include "cpComponent.h"
#include "cpKeyCommand.h"
#include "cpTalk.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "rArchiveListArray.h"
#include "rEffectProvider.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/rTexture.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sResource.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sTalkManager.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uFilter.h"
#include "uGUIJobOrbTree.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cTalkStateOrbPlPowerUp2::getDTI() const {
    return cTalkStateOrbPlPowerUp2::DTI;
}

void* cTalkStateOrbPlPowerUp2::operator new(size_t sz, u32 align) {
    return cTalkStateOrbPlPowerUp2::getAllocator()->memAlloc(sz, align, cTalkStateOrbPlPowerUp2::DTI.getID());
}

nTalk::TALK_STATE cTalkStateOrbPlPowerUp2::getState() const {
    return nTalk::TALK_STATE_ORB_PL_POWER_UP2;
}

void cTalkStateOrbPlPowerUp2::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateOrbPlPowerUp2::finalize() {
    this->cTalkState::finalize();
    if (mpPowerUpEfcHandle[0] != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpPowerUpEfcHandle[0], 2u);
        mpPowerUpEfcHandle[0] = nullptr;
    }
    if (mpPowerUpEfcHandle[1] != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpPowerUpEfcHandle[1], 2u);
        mpPowerUpEfcHandle[1] = nullptr;
    }
    if (mpPowerUpEfcHandle[2] != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpPowerUpEfcHandle[2], 2u);
        mpPowerUpEfcHandle[2] = nullptr;
    }
    if (mpSoundRes != nullptr) {
        mpSoundRes->release();
        mpSoundRes = nullptr;
    }
    if (mpPowerUpEfcPvd != nullptr) {
        mpPowerUpEfcPvd->release();
        mpPowerUpEfcPvd = nullptr;
    }
    if (mpWhiteFilter == nullptr) {
        return;
    }
    mpWhiteFilter->kill();
    mpWhiteFilter = nullptr;
}

void cTalkStateOrbPlPowerUp2::update() {
    this->cTalkState::update();
    switch (getRno0()) {
        case 0:
        {
            if ((sTalkManager::mpInstance)->sTalkManager::getTalkTarget() != nullptr) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
                    setRno0(static_cast<u8>(1), static_cast<u8>(0));
                } else {
                    talkEnd();
                }
            } else {
                talkEnd();
            }
            break;
        }
        case 1:
        {
            routineEffectStart();
            break;
        }
        case 2:
        {
            routineEffectMove();
            break;
        }
        case 3:
        {
            mPowerUpEfcTimer = (sMain::mpInstance)->mDeltaTime + mPowerUpEfcTimer;
            if (mPowerUpEfcTimer > (sMain::mpInstance)->mFps) {
                setRno0(static_cast<u8>(4), static_cast<u8>(0));
                if ((sArea::mpInstance)->mpArea[2] != nullptr) {
                    static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->requestCameraEvt(28u, static_cast<const uDDOModel*>(nullptr));
                }
            } else {
                if ((sArea::mpInstance)->mpArea[2] != nullptr) {
                    static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->requestCameraEvt(28u, static_cast<const uDDOModel*>(nullptr));
                }
            }
            break;
        }
        case 4:
        {
            (sTalkManager::mpInstance)->sTalkManager::createGUISingleton(static_cast<const MtDTI*>(&uGUIJobOrbTree::DTI));
            if ((sArea::mpInstance)->mpArea[2] != nullptr) {
                static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->requestCameraEvt(28u, static_cast<const uDDOModel*>(nullptr));
                setRno0(static_cast<u8>(5), static_cast<u8>(0));
            } else {
                setRno0(static_cast<u8>(5), static_cast<u8>(0));
            }
            break;
        }
        case 5:
        {
            routineMain();
            break;
        }
        case 6:
        {
            routineFade();
            break;
        }
        case 7:
        {
            routineFadeWait();
            break;
        }
        case 8:
        {
            routineFadeWait();
            break;
        }
        case 9:
        {
            if (mpPowerUpEfcHandle[2] == nullptr) {
                setRno0(static_cast<u8>(11), static_cast<u8>(0));
            }
            break;
        }
        case 10:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::mpInstance)->isDispErrorDialog()) {
                talkEnd();
            }
            break;
        }
        case 11:
        {
            routineExit();
            break;
        }
        default:
        {
            break;
        }
    }
}

void cTalkStateOrbPlPowerUp2::updateUnitPtr() {
    if (mpPowerUpEfcHandle[2] == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpPowerUpEfcHandle[2])) {
        return;
    }
    mpPowerUpEfcHandle[2]->mpOwner = nullptr;
    mpPowerUpEfcHandle[2] = nullptr;
}

__attribute__((weak)) void cTalkStateOrbPlPowerUp2::routineEffectStart() {
    DDON_STUB("cTalkStateOrbPlPowerUp2::routineEffectStart")
    /* stub */
}

void cTalkStateOrbPlPowerUp2::routineEffectMove() {
    // Approximate from the ELF
    mPowerUpEfcTimer = sMain::getInstance()->mDeltaTime + mPowerUpEfcTimer;
    if (mPowerUpEfcTimer > sMain::getInstance()->mFps) {
        sEffectExt::EfcParam efcParam;
        sEffect* t0 = sEffect::getInstance();
        rEffectProvider* t1 = mpPowerUpEfcPvd;
        mpPowerUpEfcHandle[0] = static_cast<sEffectExt*>(t0)->setEffect(t1, 0, 0, efcParam, sTalkManager::getInstance()->getTalkTarget());
        mPowerUpEfcTimer = 0.0f;
        setRno0(static_cast<u8>(3), static_cast<u8>(0));
        if ((sArea::mpInstance)->mpArea[2] != nullptr) {
            static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->requestCameraEvt(28u, static_cast<const uDDOModel*>(nullptr));
        }
    } else {
        if ((sArea::mpInstance)->mpArea[2] != nullptr) {
            static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->requestCameraEvt(28u, static_cast<const uDDOModel*>(nullptr));
        }
    }
}

__attribute__((weak)) void cTalkStateOrbPlPowerUp2::routineMain() {
    DDON_STUB("cTalkStateOrbPlPowerUp2::routineMain")
    /* stub */
}

__attribute__((weak)) void cTalkStateOrbPlPowerUp2::routineFade() {
    DDON_STUB("cTalkStateOrbPlPowerUp2::routineFade")
    /* stub */
}

__attribute__((weak)) void cTalkStateOrbPlPowerUp2::routineFadeWait() {
    DDON_STUB("cTalkStateOrbPlPowerUp2::routineFadeWait")
    /* stub */
}

void cTalkStateOrbPlPowerUp2::routineExit() {
    sTalkManager::getInstance()->clearSelectMember();
    if (mpPowerUpEfcPvd != nullptr) {
        mpPowerUpEfcPvd->release();
        mpPowerUpEfcPvd = nullptr;
    }
    if (mpWhiteFilter != nullptr) {
        mpWhiteFilter->kill();
        mpWhiteFilter = nullptr;
    }
    if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
        if (sPlayerManager::getInstance()->getMyPlayer()->mpKeyCommand != nullptr) {
            if (sPlayerManager::getInstance()->getMyPlayer()->mpKeyCommand->isActive()) {
                sPlayerManager::getInstance()->getMyPlayer()->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_SYS);
            }
        }
    }
    if (mpSoundRes != nullptr) {
        mpSoundRes->release();
        mpSoundRes = nullptr;
    }
    talkEnd();
}

cTalkStateOrbPlPowerUp2::cTalkStateOrbPlPowerUp2() {
    mPowerUpEfcTimer = 0.0f;
    mFadeTimer = 0.0f;
    mpWhiteFilter = nullptr;
    mpSoundRes = nullptr;
    mpPowerUpEfcHandle[2] = nullptr;
    mpPowerUpEfcHandle[1] = nullptr;
    mpPowerUpEfcHandle[0] = nullptr;
    mpPowerUpEfcPvd = nullptr;
}

cTalkStateOrbPlPowerUp2::~cTalkStateOrbPlPowerUp2() {
    if (mpPowerUpEfcHandle[0] != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpPowerUpEfcHandle[0], 2u);
        mpPowerUpEfcHandle[0] = nullptr;
    }
    if (mpPowerUpEfcHandle[1] != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpPowerUpEfcHandle[1], 2u);
        mpPowerUpEfcHandle[1] = nullptr;
    }
    if (mpPowerUpEfcHandle[2] != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpPowerUpEfcHandle[2], 2u);
        mpPowerUpEfcHandle[2] = nullptr;
    }
    if (mpSoundRes != nullptr) {
        mpSoundRes->release();
        mpSoundRes = nullptr;
    }
    if (mpPowerUpEfcPvd != nullptr) {
        mpPowerUpEfcPvd->release();
        mpPowerUpEfcPvd = nullptr;
    }
    if (mpWhiteFilter == nullptr) {
        return;
    }
    mpWhiteFilter->kill();
    mpWhiteFilter = nullptr;
}

void cTalkStateOrbPlPowerUp2::createProperty(MtPropertyList& s) {
}

inline cTalkStateOrbPlPowerUp2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateOrbPlPowerUp2::MyDTI cTalkStateOrbPlPowerUp2::DTI("cTalkStateOrbPlPowerUp2", &::cTalkState::DTI, 72ul, 0u, 0u);

MtObject* cTalkStateOrbPlPowerUp2::MyDTI::newInstance() const {
    return new (16u) cTalkStateOrbPlPowerUp2;
}

