// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateAcceptReward.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Quest.h"
#include "Protocol/UserSession/S2C.h"
#include "cCycleQuestManagerBase.h"
#include "cNetGameServer.h"
#include "cTalkState.h"
#include "cpTalk.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "sTalkManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkStateAcceptReward::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateAcceptReward::MyDTI cTalkStateAcceptReward::DTI("cTalkStateAcceptReward", &::cTalkState::DTI, 24ul, 0u, 0u);

MtObject* cTalkStateAcceptReward::MyDTI::newInstance() const {
    return new (16u) cTalkStateAcceptReward;
}

void* cTalkStateAcceptReward::operator new(size_t sz, u32 align) {
    return cTalkStateAcceptReward::getAllocator()->memAlloc(sz, align, cTalkStateAcceptReward::DTI.getID());
}

nTalk::TALK_STATE cTalkStateAcceptReward::getState() const {
    return nTalk::TALK_STATE_ACCEPT_REWARD;
}

void cTalkStateAcceptReward::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateAcceptReward::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateAcceptReward::update() {
    cTalkState::update();
    switch (getRno0()) {
    case R0_CHECK:
        routineCheck();
        break;
    case R0_ACCEPT:
        routineAccept();
        break;
    case R0_MESSAGE_SUCCESS:
        routineMessageSuccess();
        break;
    case R0_GET_RESULT:
        routineGetResult();
        break;
    case R0_WAIT_RESULT:
        routineWaitResult();
        break;
    case R0_MESSAGE:
        routineMessage();
        break;
    case R0_EXIT:
        routineExit();
        break;
    case R0_ERROR:
        routineError();
        break;
    }
}

void cTalkStateAcceptReward::routineAccept() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_GET_CYCLE_CONTENTS_REWARD) == sNetworkExt::NET_STAT_ERROR) {
        setRno0(R0_ERROR, 0);
    } else if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_GET_CYCLE_CONTENTS_REWARD) == sNetworkExt::NET_STAT_SUCCESS) {
        cCycleQuestManagerBase* pMgr = sQuestManagerExt::getInstance()->getCycleContentsMgr(sTalkManager::getInstance()->getNpcId());
        if (pMgr == nullptr) {
            setRno0(R0_EXIT, 0);
            return;
        }
        nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_REWARD_RES* pPacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCycleContentsRewardPacket();
        if (pPacket->IsAddRewardBox()) {
            pMgr->setAcceptReward(true);
        } else {
            pMgr->setRewardNothing(true);
        }
        cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
        if (pTalkCp != nullptr) {
            if (pMgr->isAcceptReward()) {
                sTalkManager::getInstance()->requestMessageFromGroupType(47);
                setRno0(R0_MESSAGE_SUCCESS, 0);
            } else {
                if (isAcceptAbility()) {
                    sTalkManager::getInstance()->requestMessageFromGroupType(48);
                    setRno0(R0_GET_RESULT, 0);
                } else {
                    sTalkManager::getInstance()->requestMessageFromGroupType(66);
                    setRno0(R0_MESSAGE, 0);
                }
            }
        } else {
            setRno0(R0_EXIT, 0);
        }
    }
}

bool cTalkStateAcceptReward::createMessage() {
    if (mpGUISystemMsg) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    mpGUISystemMsg = new (16u) uGUISystemMsg(0, 0, false);
    if (!mpGUISystemMsg) {
        return false;
    }
    s32 page = 0;
    nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_REWARD_RES* pPacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCycleContentsRewardPacket();
    if (pPacket) {
        s32 rewardNum = pPacket->m_CycleContentsRewardList.length();
        for (s32 i = 0; i < rewardNum; i++) {
            CDataCycleContentsReward* pReward = pPacket->m_CycleContentsRewardList.at(i);
            s32 pointNum = pReward->m_RewardWalletPointList.length();
            s32 jobValNum = pReward->m_RewardJobValueList.length();
            s32 abilityNum = pReward->m_RewardAbilityList.length();
            s32 exp = 0;
            s32 orb = 0;
            s32 rim = 0;
            s32 gold = 0;
            for (s32 i = 0; i < pointNum; i++) {
                CDataRewardWalletPoint* pPoint = pReward->m_RewardWalletPointList.at(i);
                if (pPoint) {
                    switch (pPoint->m_ucType) {
                    case 1: gold += pPoint->m_unAddPoint; break;
                    case 2: rim += pPoint->m_unAddPoint; break;
                    case 3: orb += pPoint->m_unAddPoint; break;
                    }
                }
            }
            for (s32 i = 0; i < jobValNum; i++) {
                CDataRewardJobValue* pJobVal = pReward->m_RewardJobValueList.at(i);
                if (pJobVal) {
                    if (pJobVal->m_ucType == 1) {
                        exp += pJobVal->m_unAddPoint;
                    }
                }
            }
            if (gold || rim || orb || exp) {
                if (page) {
                    mpGUISystemMsg->addPageInfo("");
                }
                switch (pReward->m_ucType) {
                case 1:
                    mpGUISystemMsg->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x19b), page);
                    break;
                case 2:
                    mpGUISystemMsg->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x19d), page);
                    break;
                }
                mpGUISystemMsg->addText("\n", page);
                MtString str;
                if (gold) {
                    str.format("\n%d G%s", gold, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x19a));
                    mpGUISystemMsg->addText(str.ptr(), page);
                }
                if (rim) {
                    str.format("\n%d R%s", rim, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x19a));
                    mpGUISystemMsg->addText(str.ptr(), page);
                }
                if (orb) {
                    str.format("\n%d BO%s", orb, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x19a));
                    mpGUISystemMsg->addText(str.ptr(), page);
                }
                if (exp) {
                    str.format("\n%d XP%s", exp, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x19a));
                    mpGUISystemMsg->addText(str.ptr(), page);
                }
                page++;
            }
            if (abilityNum) {
                if (page) {
                    mpGUISystemMsg->addPageInfo("");
                }
                switch (pReward->m_ucType) {
                case 1:
                    mpGUISystemMsg->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x19c), page);
                    break;
                case 2:
                    mpGUISystemMsg->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x19e), page);
                    break;
                }
                mpGUISystemMsg->addText("\n", page);
                MtString str;
                for (s32 i = 0; i < abilityNum; i++) {
                    CDataRewardAbility* pAbility = pReward->m_RewardAbilityList.at(i);
                    if (pAbility) {
                        str.format("\n%s %s", static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityName(pAbility->m_unAbilityNo), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x19a));
                        mpGUISystemMsg->addText(str.ptr(), page);
                    }
                }
                page++;
            }
        }
    }
    mpGUISystemMsg->setSkipType(0);
    if (!page) {
        if (mpGUISystemMsg) {
            mpGUISystemMsg->kill();
            mpGUISystemMsg = nullptr;
        }
        return false;
    }
    sUnit::getInstance()->addBottom(LINE_18, mpGUISystemMsg, sUnitExt::GPT_UI_SUB);
    return true;
}

cTalkStateAcceptReward::cTalkStateAcceptReward() {
    mpGUISystemMsg = nullptr;
}

cTalkStateAcceptReward::~cTalkStateAcceptReward() {
    if (mpGUISystemMsg == nullptr) {
        return;
    }
    mpGUISystemMsg->kill();
    mpGUISystemMsg = nullptr;
}

void cTalkStateAcceptReward::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStateAcceptReward::getDTI() const {
    return cTalkStateAcceptReward::DTI;
}

