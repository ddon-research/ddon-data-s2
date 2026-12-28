// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateStampBonus.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "Protocol/UserSession/S2C.h"
#include "cNetGameServer.h"
#include "cTalkState.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sTalkManager.h"
#include "uGUIBase.h"
#include "uGUILoginBonus.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkStateStampBonus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateStampBonus::MyDTI cTalkStateStampBonus::DTI("cTalkStateStampBonus", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStateStampBonus::MyDTI::newInstance() const {
    return new (16u) cTalkStateStampBonus;
}

void* cTalkStateStampBonus::operator new(size_t sz, u32 align) {
    return cTalkStateStampBonus::getAllocator()->memAlloc(sz, align, cTalkStateStampBonus::DTI.getID());
}

nTalk::TALK_STATE cTalkStateStampBonus::getState() const {
    return nTalk::TALK_STATE_STAMP_BONUS;
}

void cTalkStateStampBonus::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateStampBonus::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateStampBonus::update() {
    this->cTalkState::update();
    u8 t0 = getRno0();
    switch (t0) {
        case 0:
        {
            static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->addStampBonusTotalNum();
            setRno0(static_cast<u8>(1), static_cast<u8>(0));
            break;
        }
        case 1:
        {
            if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[484] == sNetworkExt::NET_STAT_ERROR) {
                setRno0(static_cast<u8>(6), static_cast<u8>(0));
            } else {
                if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[484] == sNetworkExt::NET_STAT_SUCCESS) {
                    static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->checkStampBonus();
                    setRno0(static_cast<u8>(2), static_cast<u8>(0));
                }
            }
            break;
        }
        case 2:
        {
            routineWait();
            break;
        }
        case 3:
        {
            routineGetList();
            break;
        }
        case 4:
        {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                uGUIBase* t1 = sTalkManager::getInstance()->createGUISingleton(static_cast<const MtDTI*>(&uGUILoginBonus::DTI));
                if (t1 != nullptr) {
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t1) + 2368) = 1;
                    setRno0(static_cast<u8>(8), static_cast<u8>(0));
                } else {
                    (sTalkManager::mpInstance)->sTalkManager::deleteGUISingleton();
                    setRno0(static_cast<u8>(10), static_cast<u8>(0));
                }
            }
            break;
        }
        case 5:
        {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                uGUIBase* t2 = sTalkManager::getInstance()->createGUISingleton(static_cast<const MtDTI*>(&uGUILoginBonus::DTI));
                if (t2 != nullptr) {
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t2) + 2368) = 0;
                    setRno0(static_cast<u8>(9), static_cast<u8>(0));
                } else {
                    (sTalkManager::mpInstance)->sTalkManager::deleteGUISingleton();
                    setRno0(static_cast<u8>(10), static_cast<u8>(0));
                }
            }
            break;
        }
        case 6:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::mpInstance)->isDispErrorDialog()) {
                setRno0(static_cast<u8>(10), static_cast<u8>(0));
            }
            break;
        }
        case 7:
        {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                setRno0(static_cast<u8>(10), static_cast<u8>(0));
            }
            break;
        }
        case 8:
        {
            routineWaitSeqGUIEnd();
            break;
        }
        case 9:
        {
            if ((sTalkManager::mpInstance)->sTalkManager::isMoveGUISingleton()) {
                if (sTalkManager::getInstance()->isEndGUISingleton()) {
                    (sTalkManager::mpInstance)->sTalkManager::deleteGUISingleton();
                    setRno0(static_cast<u8>(10), static_cast<u8>(0));
                }
            }
            break;
        }
        case 10:
        {
            talkEnd();
            break;
        }
        default:
        {
            break;
        }
    }
}

void cTalkStateStampBonus::routineWait() {
    sNetwork* t0 = sNetwork::getInstance();
    cNetGameServer* t1 = static_cast<sNetworkExt*>(t0)->getGameServer();
    sNetworkExt::NET_STAT t2 = t1->mStatus[482];
    if (t2 == sNetworkExt::NET_STAT_ERROR) {
        setRno0(static_cast<u8>(6), static_cast<u8>(0));
    } else {
        if (t2 == sNetworkExt::NET_STAT_SUCCESS) {
            nUserSession::CPacket_S2C_STAMP_BONUS_CHECK_RES* t3 = t1->getStampBonusCheckPacket();
            u8 t5 = t3->m_ucisRecieveBonusDaily;
            if (t5 != 0) {
                sNetwork* t6 = sNetwork::getInstance();
                cNetGameServer* t7 = static_cast<sNetworkExt*>(t6)->getGameServer();
                nUserSession::CPacket_S2C_STAMP_BONUS_CHECK_RES* t8 = t7->getStampBonusCheckPacket();
                u8 t10 = t8->m_ucisRecieveBonusTotal;
                if (t10 != 0) {
                    sTalkManager* t11 = sTalkManager::getInstance();
                    cpTalk* pTalkCp = t11->getTalkComponent();
                    if (pTalkCp != nullptr) {
                        sTalkManager* t13 = sTalkManager::getInstance();
                        t13->requestMessageFromGroupType(40u);
                        setRno0(static_cast<u8>(7), static_cast<u8>(0));
                    } else {
                        setRno0(static_cast<u8>(10), static_cast<u8>(0));
                    }
                } else {
                    sNetwork* t15 = sNetwork::getInstance();
                    cNetGameServer* t16 = static_cast<sNetworkExt*>(t15)->getGameServer();
                    t16->getStampBonusList();
                    setRno0(static_cast<u8>(3), static_cast<u8>(0));
                }
            } else {
                sNetwork* t15 = sNetwork::getInstance();
                cNetGameServer* t16 = static_cast<sNetworkExt*>(t15)->getGameServer();
                t16->getStampBonusList();
                setRno0(static_cast<u8>(3), static_cast<u8>(0));
            }
        }
    }
}

void cTalkStateStampBonus::routineGetList() {
    sNetwork* t0 = sNetwork::getInstance();
    cNetGameServer* t1 = static_cast<sNetworkExt*>(t0)->getGameServer();
    sNetworkExt::NET_STAT t2 = t1->mStatus[481];
    if (t2 == sNetworkExt::NET_STAT_ERROR) {
        setRno0(static_cast<u8>(6), static_cast<u8>(0));
    } else {
        if (t2 == sNetworkExt::NET_STAT_SUCCESS) {
            nUserSession::CPacket_S2C_STAMP_BONUS_CHECK_RES* t3 = t1->getStampBonusCheckPacket();
            u8 t5 = t3->m_ucisRecieveBonusDaily;
            sTalkManager* t6 = sTalkManager::getInstance();
            if (t5 != 0) {
                t6->requestMessageFromGroupType(38u);
                setRno0(static_cast<u8>(5), static_cast<u8>(0));
            } else {
                t6->requestMessageFromGroupType(39u);
                setRno0(static_cast<u8>(4), static_cast<u8>(0));
            }
        }
    }
}

void cTalkStateStampBonus::routineWaitSeqGUIEnd() {
    if (!sTalkManager::getInstance()->isMoveGUISingleton()) {
        return;
    }
    if (!sTalkManager::getInstance()->isEndGUISingleton()) {
        return;
    }
    u8 t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStampBonusCheckPacket()->m_ucisRecieveBonusTotal;
    sTalkManager::getInstance()->deleteGUISingleton();
    if (t0 != 0) {
        setRno0(static_cast<u8>(10), static_cast<u8>(0));
    } else {
        sTalkManager::getInstance()->requestMessageFromGroupType(38u);
        setRno0(static_cast<u8>(5), static_cast<u8>(0));
    }
}

cTalkStateStampBonus::cTalkStateStampBonus() {
}

cTalkStateStampBonus::~cTalkStateStampBonus() {
}

void cTalkStateStampBonus::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStateStampBonus::getDTI() const {
    return cTalkStateStampBonus::DTI;
}

