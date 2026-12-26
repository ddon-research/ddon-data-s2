// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <system_error>
#include "cTalkStateOrbPlPowerUp.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cEfcHandle.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "cTalkMsgData.h"
#include "cTalkState.h"
#include "cpComponent.h"
#include "cpKeyCommand.h"
#include "cpTalk.h"
#include "nCharacterData.h"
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
#include "sContextManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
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
#include "uGUIBase.h"
#include "uGUIDogmaOrb.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cTalkStateOrbPlPowerUp::getDTI() const {
    return cTalkStateOrbPlPowerUp::DTI;
}

void* cTalkStateOrbPlPowerUp::operator new(size_t sz, u32 align) {
    return cTalkStateOrbPlPowerUp::getAllocator()->memAlloc(sz, align, cTalkStateOrbPlPowerUp::DTI.getID());
}

nTalk::TALK_STATE cTalkStateOrbPlPowerUp::getState() const {
    return nTalk::TALK_STATE_ORB_PL_POWER_UP;
}

void cTalkStateOrbPlPowerUp::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateOrbPlPowerUp::finalize() {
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

void cTalkStateOrbPlPowerUp::update() {
    this->cTalkState::update();
    switch (getRno0()) {
        case 0:
        {
            if ((sTalkManager::mpInstance)->sTalkManager::getTalkTarget() != nullptr) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyPawnList();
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
            if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[61] != sNetworkExt::NET_STAT_REQ) {
                if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[61] == sNetworkExt::NET_STAT_ERROR) {
                    setRno0(static_cast<u8>(13), static_cast<u8>(0));
                } else {
                    setRno0(static_cast<u8>(2), static_cast<u8>(0));
                }
            }
            break;
        }
        case 2:
        {
            routineSelectInit();
            break;
        }
        case 3:
        {
            routineSelect();
            break;
        }
        case 4:
        {
            routineEffectStart();
            break;
        }
        case 5:
        {
            routineEffectMove();
            break;
        }
        case 6:
        {
            mPowerUpEfcTimer = (sMain::mpInstance)->mDeltaTime + mPowerUpEfcTimer;
            if (mPowerUpEfcTimer > (sMain::mpInstance)->mFps) {
                setRno0(static_cast<u8>(7), static_cast<u8>(0));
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
        case 7:
        {
            routineInit();
            break;
        }
        case 8:
        {
            routineMain();
            break;
        }
        case 9:
        {
            routineFade();
            break;
        }
        case 10:
        {
            routineFadeWait();
            break;
        }
        case 11:
        {
            routineFadeWait();
            break;
        }
        case 12:
        {
            if (mpPowerUpEfcHandle[2] == nullptr) {
                setRno0(static_cast<u8>(14), static_cast<u8>(0));
            }
            break;
        }
        case 13:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::mpInstance)->isDispErrorDialog()) {
                talkEnd();
            }
            break;
        }
        case 14:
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

void cTalkStateOrbPlPowerUp::updateUnitPtr() {
    if (mpPowerUpEfcHandle[2] == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpPowerUpEfcHandle[2])) {
        return;
    }
    mpPowerUpEfcHandle[2]->mpOwner = nullptr;
    mpPowerUpEfcHandle[2] = nullptr;
}

__attribute__((weak)) void cTalkStateOrbPlPowerUp::routineSelectInit() {
    DDON_STUB("cTalkStateOrbPlPowerUp::routineSelectInit")
    /* stub */
}

void cTalkStateOrbPlPowerUp::routineSelect() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
        return;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->finishNpcWindow();
    if (static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowChoiceSelectedPos(-1) > -1) {
        if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
            if (sPlayerManager::getInstance()->getMyPlayer()->mpKeyCommand != nullptr) {
                if (sPlayerManager::getInstance()->getMyPlayer()->mpKeyCommand->isActive()) {
                    sPlayerManager::getInstance()->getMyPlayer()->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_SYS);
                }
            }
        }
        setRno0(static_cast<u8>(4), static_cast<u8>(0));
    } else {
        sTalkManager::getInstance()->clearSelectMember();
        talkEnd();
    }
}

__attribute__((weak)) void cTalkStateOrbPlPowerUp::routineEffectStart() {
    DDON_STUB("cTalkStateOrbPlPowerUp::routineEffectStart")
    /* stub */
}

void cTalkStateOrbPlPowerUp::routineEffectMove() {
    // Approximate from the ELF
    mPowerUpEfcTimer = sMain::getInstance()->mDeltaTime + mPowerUpEfcTimer;
    if (mPowerUpEfcTimer > sMain::getInstance()->mFps) {
        sEffectExt::EfcParam efcParam;
        sEffect* t0 = sEffect::getInstance();
        rEffectProvider* t1 = mpPowerUpEfcPvd;
        mpPowerUpEfcHandle[0] = static_cast<sEffectExt*>(t0)->setEffect(t1, 0, 0, efcParam, sTalkManager::getInstance()->getTalkTarget());
        mPowerUpEfcTimer = 0.0f;
        setRno0(static_cast<u8>(6), static_cast<u8>(0));
        if ((sArea::mpInstance)->mpArea[2] != nullptr) {
            static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->requestCameraEvt(28u, static_cast<const uDDOModel*>(nullptr));
        }
    } else {
        if ((sArea::mpInstance)->mpArea[2] != nullptr) {
            static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->requestCameraEvt(28u, static_cast<const uDDOModel*>(nullptr));
        }
    }
}

void cTalkStateOrbPlPowerUp::routineInit() {
    s32 target = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowChoiceSelectedPos(-1);
    const nTalk::cSelectMember* pMember = sTalkManager::getInstance()->getSelectMember(target);
    if (pMember != nullptr) {
        uGUIBase* t0 = sTalkManager::getInstance()->createGUISingleton(static_cast<const MtDTI*>(&uGUIDogmaOrb::DTI));
        if (t0 != nullptr) {
            if (target != 0) {
                u32 t1 = pMember->getPawnId();
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 2745) = 0;
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 2748) = t1;
                if ((sArea::mpInstance)->mpArea[2] != nullptr) {
                    static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->requestCameraEvt(28u, static_cast<const uDDOModel*>(nullptr));
                }
                setRno0(static_cast<u8>(8), static_cast<u8>(0));
            } else {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 2745) = 1;
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 2748) = 0;
                if ((sArea::mpInstance)->mpArea[2] != nullptr) {
                    static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->requestCameraEvt(28u, static_cast<const uDDOModel*>(nullptr));
                }
                setRno0(static_cast<u8>(8), static_cast<u8>(0));
            }
        } else {
            if ((sArea::mpInstance)->mpArea[2] != nullptr) {
                static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->requestCameraEvt(28u, static_cast<const uDDOModel*>(nullptr));
            }
            setRno0(static_cast<u8>(8), static_cast<u8>(0));
        }
    } else {
        setRno0(static_cast<u8>(14), static_cast<u8>(0));
    }
}

__attribute__((weak)) void cTalkStateOrbPlPowerUp::routineMain() {
    DDON_STUB("cTalkStateOrbPlPowerUp::routineMain")
    /* stub */
}

__attribute__((weak)) void cTalkStateOrbPlPowerUp::routineFade() {
    DDON_STUB("cTalkStateOrbPlPowerUp::routineFade")
    /* stub */
}

__attribute__((weak)) void cTalkStateOrbPlPowerUp::routineFadeWait() {
    DDON_STUB("cTalkStateOrbPlPowerUp::routineFadeWait")
    /* stub */
}

void cTalkStateOrbPlPowerUp::routineExit() {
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

cTalkStateOrbPlPowerUp::cTalkStateOrbPlPowerUp() {
    mPowerUpEfcTimer = 0.0f;
    mFadeTimer = 0.0f;
    mpWhiteFilter = nullptr;
    mpSoundRes = nullptr;
    mpPowerUpEfcHandle[2] = nullptr;
    mpPowerUpEfcHandle[1] = nullptr;
    mpPowerUpEfcHandle[0] = nullptr;
    mpPowerUpEfcPvd = nullptr;
}

cTalkStateOrbPlPowerUp::~cTalkStateOrbPlPowerUp() {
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

void cTalkStateOrbPlPowerUp::createProperty(MtPropertyList& s) {
}

inline cTalkStateOrbPlPowerUp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateOrbPlPowerUp::MyDTI cTalkStateOrbPlPowerUp::DTI("cTalkStateOrbPlPowerUp", &::cTalkState::DTI, 72ul, 0u, 0u);

MtObject* cTalkStateOrbPlPowerUp::MyDTI::newInstance() const {
    return new (16u) cTalkStateOrbPlPowerUp;
}

