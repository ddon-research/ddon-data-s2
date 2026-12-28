// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <system_error>
#include "cTalkStateBeautyParlor.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cContextInterface.h"
#include "cNetGameServer.h"
#include "cTalkMsgData.h"
#include "cTalkState.h"
#include "cpTalk.h"
#include "nCharacterData.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sTalkManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkStateBeautyParlor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateBeautyParlor::MyDTI cTalkStateBeautyParlor::DTI("cTalkStateBeautyParlor", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStateBeautyParlor::MyDTI::newInstance() const {
    return new (16u) cTalkStateBeautyParlor;
}

void* cTalkStateBeautyParlor::operator new(size_t sz, u32 align) {
    return cTalkStateBeautyParlor::getAllocator()->memAlloc(sz, align, cTalkStateBeautyParlor::DTI.getID());
}

nTalk::TALK_STATE cTalkStateBeautyParlor::getState() const {
    return nTalk::TALK_STATE_BEAUTY_PARLOR;
}

void cTalkStateBeautyParlor::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateBeautyParlor::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateBeautyParlor::update() {
    this->cTalkState::update();
    switch (getRno0()) {
        case 0:
        {
            if ((sTalkManager::mpInstance)->sTalkManager::getTalkTarget() != nullptr) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyPawnList();
                setRno0(static_cast<u8>(1), static_cast<u8>(0));
            } else {
                talkEnd();
            }
            break;
        }
        case 1:
        {
            if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[61] != sNetworkExt::NET_STAT_REQ) {
                if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[61] != sNetworkExt::NET_STAT_ERROR) {
                    static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getEditSalonInfoReq();
                    setRno0(static_cast<u8>(2), static_cast<u8>(0));
                } else {
                    setRno0(static_cast<u8>(7), static_cast<u8>(0));
                }
            }
            break;
        }
        case 2:
        {
            if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[231] != sNetworkExt::NET_STAT_REQ) {
                if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[231] == sNetworkExt::NET_STAT_ERROR) {
                    setRno0(static_cast<u8>(7), static_cast<u8>(0));
                } else {
                    setRno0(static_cast<u8>(3), static_cast<u8>(0));
                }
            }
            break;
        }
        case 3:
        {
            routineSelectInit();
            break;
        }
        case 4:
        {
            routineSelect();
            break;
        }
        case 5:
        {
            setRno0(static_cast<u8>(6), static_cast<u8>(0));
            break;
        }
        case 6:
        {
            setRno0(static_cast<u8>(8), static_cast<u8>(0));
            break;
        }
        case 7:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::mpInstance)->isDispErrorDialog()) {
                setRno0(static_cast<u8>(8), static_cast<u8>(0));
            }
            break;
        }
        case 8:
        {
            (sTalkManager::mpInstance)->sTalkManager::clearSelectMember();
            static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
            talkEnd();
            break;
        }
        default:
        {
            break;
        }
    }
}

void cTalkStateBeautyParlor::routineSelectInit() {
    cPawnListVec& list = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyPawnListRef();
    sTalkManager::getInstance()->clearSelectMember();
    sTalkManager::getInstance()->addSelectMember(0, cContextInterface::getName(sContextManager::getInstance()->getContextMyPlayer()), 0);
    for (u32 i = 0; i < list.length(); i++) {
        CHAR_NAME name;
        name.setFirstName(list.at(i)->m_wstrName);
        name.setLastName("");
        sTalkManager::getInstance()->addSelectMember(list.at(i)->m_unSlotNo, name, list.at(i)->m_nPawnId);
    }
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp == nullptr) {
        talkEnd();
        return;
    }
    cTalkMsgData& MsgData = pTalkCp->getTalkMsgData();
    MsgData.setDispGrpNoFromGrpType(58, false, true);
    static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
    static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowInfo(pTalkCp->getName(), sTalkManager::getInstance()->getNpcSex(), 0, false);
    sTalkManager::getInstance()->setNpcWindowText(MsgData);
    u32 uFinalPageIdx = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowFinalPageIdx();
    MT_CHAR str[512];
    for (u32 i = 0; i < sTalkManager::getInstance()->getSelectMemberNum(); i++) {
        const nTalk::cSelectMember* pMember = sTalkManager::getInstance()->getSelectMember(i);
        snprintf(str, sizeof(str), "%s %s", pMember->getName().getFirstName(), pMember->getName().getLastName());
        static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(str, 0, nHuman::JOB_ID_NONE, uFinalPageIdx, true);
        sTalkManager::getInstance()->addSelectData(i, i, 16);
    }
    setRno0(4, 0);
}

void cTalkStateBeautyParlor::routineSelect() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
        return;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->finishNpcWindow();
    s32 target = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowChoiceSelectedPos(-1);
    const nTalk::cSelectMember* pMember = sTalkManager::getInstance()->getSelectMember(target);
    if (pMember != nullptr) {
        sGame* t0 = sGame::getInstance();
        if (target != 0) {
            t0->jumpCharEdit(4u, 200u, 42u, pMember->getSlot());
        } else {
            t0->jumpCharEdit(3u, 200u, 42u, 1u);
        }
        setRno0(static_cast<u8>(5), static_cast<u8>(0));
    } else {
        talkEnd();
    }
}

cTalkStateBeautyParlor::cTalkStateBeautyParlor() {
}

cTalkStateBeautyParlor::~cTalkStateBeautyParlor() {
}

void cTalkStateBeautyParlor::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStateBeautyParlor::getDTI() const {
    return cTalkStateBeautyParlor::DTI;
}

