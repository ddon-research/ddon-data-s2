// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateRevivalRecover.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cNetGameServer.h"
#include "cTalkState.h"
#include "cpMotionSe.h"
#include "cpTalk.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "rEffectProvider.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sPlayerManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sTalkManager.h"
#include "../../XFramework/uCoord.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkStateRevivalRecover::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateRevivalRecover::MyDTI cTalkStateRevivalRecover::DTI("cTalkStateRevivalRecover", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStateRevivalRecover::MyDTI::newInstance() const {
    return new (16u) cTalkStateRevivalRecover;
}

void* cTalkStateRevivalRecover::operator new(size_t sz, u32 align) {
    return cTalkStateRevivalRecover::getAllocator()->memAlloc(sz, align, cTalkStateRevivalRecover::DTI.getID());
}

nTalk::TALK_STATE cTalkStateRevivalRecover::getState() const {
    return nTalk::TALK_STATE_REVIVAL_RECOVER;
}

void cTalkStateRevivalRecover::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateRevivalRecover::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateRevivalRecover::update() {
    this->cTalkState::update();
    switch (getRno0()) {
        case 0:
        {
            if ((sTalkManager::mpInstance)->sTalkManager::getTalkComponent() != nullptr) {
                static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::REVIVAL_RECOVER, sGUIExt::SHOPTITLE_TYPE::GOLD);
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqGetReviveChargeableTime();
                setRno0(static_cast<u8>(1), static_cast<u8>(0));
            } else {
                talkEnd();
            }
            break;
        }
        case 1:
        {
            routineTimeCheck();
            break;
        }
        case 2:
        {
            routineCharge();
            break;
        }
        case 3:
        {
            routineChargeWait();
            break;
        }
        case 4:
        {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                setRno0(static_cast<u8>(6), static_cast<u8>(0));
            }
            break;
        }
        case 5:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::mpInstance)->isDispErrorDialog()) {
                setRno0(static_cast<u8>(6), static_cast<u8>(0));
            }
            break;
        }
        case 6:
        {
            static_cast<sGUIExt*>(sGUI::mpInstance)->deleteShopTitle();
            talkEnd();
            break;
        }
        default:
        {
            break;
        }
    }
}

void cTalkStateRevivalRecover::routineTimeCheck() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[457] == sNetworkExt::NET_STAT_ERROR) {
        setRno0(static_cast<u8>(5), static_cast<u8>(0));
    } else {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[457] == sNetworkExt::NET_STAT_SUCCESS) {
            if (sTalkManager::getInstance()->getTalkComponent() != nullptr) {
                if (!sGame::getInstance()->mCanReviveStock) {
                    if (sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_INFINITE_REVIVE)) {
                        if (sGame::getInstance()->getReviveStock() == 3) {
                            sTalkManager::getInstance()->requestMessageFromGroupType(34u);
                            setRno0(static_cast<u8>(4), static_cast<u8>(0));
                        } else {
                            if (sGame::getInstance()->getReviveStock() != 0) {
                                sTalkManager::getInstance()->requestMessageFromGroupType(36u);
                            } else {
                                sTalkManager::getInstance()->requestMessageFromGroupType(33u);
                            }
                            setRno0(static_cast<u8>(2), static_cast<u8>(0));
                        }
                    } else {
                        sTalkManager::getInstance()->requestMessageFromGroupType(35u);
                        setRno0(static_cast<u8>(4), static_cast<u8>(0));
                    }
                } else {
                    if (sGame::getInstance()->getReviveStock() == 3) {
                        sTalkManager::getInstance()->requestMessageFromGroupType(34u);
                        setRno0(static_cast<u8>(4), static_cast<u8>(0));
                    } else {
                        if (sGame::getInstance()->getReviveStock() != 0) {
                            sTalkManager::getInstance()->requestMessageFromGroupType(36u);
                        } else {
                            sTalkManager::getInstance()->requestMessageFromGroupType(33u);
                        }
                        setRno0(static_cast<u8>(2), static_cast<u8>(0));
                    }
                }
            } else {
                setRno0(static_cast<u8>(6), static_cast<u8>(0));
            }
        }
    }
}

void cTalkStateRevivalRecover::routineCharge() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
        return;
    }
    if (sGame::getInstance()->getReviveStock() != 0) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowChoiceSelectedPos(-1) != 0) {
            setRno0(static_cast<u8>(6), static_cast<u8>(0));
        } else {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqChargeRevivePoint();
            setRno0(static_cast<u8>(3), static_cast<u8>(0));
        }
    } else {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqChargeRevivePoint();
        setRno0(static_cast<u8>(3), static_cast<u8>(0));
    }
}

__attribute__((weak)) void cTalkStateRevivalRecover::routineChargeWait() {
    DDON_STUB("cTalkStateRevivalRecover::routineChargeWait")
    /* stub */
}

cTalkStateRevivalRecover::cTalkStateRevivalRecover() {
}

cTalkStateRevivalRecover::~cTalkStateRevivalRecover() {
}

void cTalkStateRevivalRecover::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStateRevivalRecover::getDTI() const {
    return cTalkStateRevivalRecover::DTI;
}

