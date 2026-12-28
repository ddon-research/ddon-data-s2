// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStatePawnExpeditionReward.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "cTalkMsgData.h"
#include "cTalkState.h"
#include "../../XFramework/cUnit.h"
#include "cpTalk.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "sChat.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "sSetManager.h"
#include "sTalkManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "uDDOModel.h"
#include "uGUIPawnExpeditionResult.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkStatePawnExpeditionReward::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStatePawnExpeditionReward::MyDTI cTalkStatePawnExpeditionReward::DTI("cTalkStatePawnExpeditionReward", &::cTalkState::DTI, 32ul, 0u, 0u);

MtObject* cTalkStatePawnExpeditionReward::MyDTI::newInstance() const {
    return new (16u) cTalkStatePawnExpeditionReward;
}

void* cTalkStatePawnExpeditionReward::operator new(size_t sz, u32 align) {
    return cTalkStatePawnExpeditionReward::getAllocator()->memAlloc(sz, align, cTalkStatePawnExpeditionReward::DTI.getID());
}

nTalk::TALK_STATE cTalkStatePawnExpeditionReward::getState() const {
    return nTalk::TALK_STATE_PAWN_EXPEDITION_REWARD;
}

void cTalkStatePawnExpeditionReward::initialize() {
    this->cTalkState::initialize();
}

void cTalkStatePawnExpeditionReward::finalize() {
    if (mpGUIPawnExpeditionResult != nullptr) {
        mpGUIPawnExpeditionResult->kill();
        mpGUIPawnExpeditionResult = nullptr;
    }
    this->cTalkState::finalize();
}

void cTalkStatePawnExpeditionReward::update() {
    this->cTalkState::update();
    switch (getRno0()) {
        case 0:
        {
            routineCreate();
            break;
        }
        case 1:
        {
            routineCheck();
            break;
        }
        case 2:
        {
            static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionGetSallyReward();
            setRno0(static_cast<u8>(3), static_cast<u8>(0));
            break;
        }
        case 3:
        {
            if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[560] != sNetworkExt::NET_STAT_ERROR) {
                if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[560] == sNetworkExt::NET_STAT_SUCCESS) {
                    setRno0(static_cast<u8>(1), static_cast<u8>(0));
                }
            } else {
                setRno0(static_cast<u8>(12), static_cast<u8>(0));
            }
            break;
        }
        case 4:
        {
            routineTalkResult();
            break;
        }
        case 5:
        {
            routineTalkSpot();
            break;
        }
        case 6:
        {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                if (mpGUIPawnExpeditionResult != nullptr) {
                    if (mpGUIPawnExpeditionResult->mResult == uGUIBase::RESULT_EXIT) {
                        mpGUIPawnExpeditionResult->kill();
                        mpGUIPawnExpeditionResult = nullptr;
                        setRno0(static_cast<u8>(7), static_cast<u8>(0));
                    }
                } else {
                    setRno0(static_cast<u8>(7), static_cast<u8>(0));
                }
            }
            break;
        }
        case 7:
        {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                if ((sTalkManager::mpInstance)->sTalkManager::isEndGUISingleton()) {
                    sTalkManager::getInstance()->deleteGUISingleton();
                    static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionRewardDrop();
                    setRno0(static_cast<u8>(8), static_cast<u8>(0));
                }
            }
            break;
        }
        case 8:
        {
            if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[550] == sNetworkExt::NET_STAT_ERROR) {
                setRno0(static_cast<u8>(12), static_cast<u8>(0));
            } else {
                if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[550] == sNetworkExt::NET_STAT_SUCCESS) {
                    showGoldenSalliedMsg();
                    setRno0(static_cast<u8>(9), static_cast<u8>(0));
                }
            }
            break;
        }
        case 9:
        {
            if (!createWindowText(76u)) {
                setRno0(static_cast<u8>(12), static_cast<u8>(0));
                setRno0(static_cast<u8>(11), static_cast<u8>(0));
            } else {
                setRno0(static_cast<u8>(11), static_cast<u8>(0));
            }
            break;
        }
        case 10:
        {
            if (!createWindowText(73u)) {
                setRno0(static_cast<u8>(12), static_cast<u8>(0));
                setRno0(static_cast<u8>(11), static_cast<u8>(0));
            } else {
                setRno0(static_cast<u8>(11), static_cast<u8>(0));
            }
            break;
        }
        case 11:
        {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                talkEnd();
            }
            break;
        }
        case 12:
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

void cTalkStatePawnExpeditionReward::routineCreate() {
    mpMsgData = nullptr;
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp == nullptr) {
        talkEnd();
        return;
    }
    uControl* pCtrl = sTalkManager::getInstance()->getTalkTarget()->getCtrl();
    if (pCtrl != nullptr && pCtrl->getCtrlType() == 16) {
        if (static_cast<uControlNpc*>(pCtrl)->getUnitType() == 18 || static_cast<uControlNpc*>(pCtrl)->getUnitType() == 19) {
            mpMsgData = sNpcManager::getInstance()->getPawnTalkMsgData(sTalkManager::getInstance()->getTalkTarget());
        }
    }
    setRno0(R0_REQ_RESULT, 0);
}

void cTalkStatePawnExpeditionReward::routineCheck() {
    sItemManager::cItemBag* t0 = (sItemManager::mpInstance)->sItemManager::setLinkItem(nCharacterData::ITEM_BAG_TYPE_PL);
    if (t0 != nullptr) {
        if (t0->getMaterialItemEmptySlotNum() > 5u) {
            if ((sSetManager::mpInstance)->sSetManager::isPawnExpeditionOmSet()) {
                setRno0(static_cast<u8>(9), static_cast<u8>(0));
            } else {
                setRno0(static_cast<u8>(4), static_cast<u8>(0));
            }
        } else {
            setRno0(static_cast<u8>(10), static_cast<u8>(0));
        }
    } else {
        setRno0(static_cast<u8>(10), static_cast<u8>(0));
    }
}

void cTalkStatePawnExpeditionReward::routineTalkResult() {
    nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t0 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
    if (t0 != nullptr) {
        if (t0->m_BattleResult.m_unEnemyNum != 0) {
            if (!createWindowText(74u)) {
                setRno0(static_cast<u8>(12), static_cast<u8>(0));
                nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t1 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
                if (t1 != nullptr) {
                    if (t1->m_ucSearchSpotType == 2) {
                        setRno0(static_cast<u8>(5), static_cast<u8>(0));
                    } else {
                        showHotSpotItemMsg();
                        setRno0(static_cast<u8>(7), static_cast<u8>(0));
                    }
                } else {
                    showHotSpotItemMsg();
                    setRno0(static_cast<u8>(7), static_cast<u8>(0));
                }
            } else {
                nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t1 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
                if (t1 != nullptr) {
                    if (t1->m_ucSearchSpotType == 2) {
                        setRno0(static_cast<u8>(5), static_cast<u8>(0));
                    } else {
                        showHotSpotItemMsg();
                        setRno0(static_cast<u8>(7), static_cast<u8>(0));
                    }
                } else {
                    showHotSpotItemMsg();
                    setRno0(static_cast<u8>(7), static_cast<u8>(0));
                }
            }
        } else {
            if (!createWindowText(78u)) {
                setRno0(static_cast<u8>(12), static_cast<u8>(0));
                nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t1 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
                if (t1 != nullptr) {
                    if (t1->m_ucSearchSpotType == 2) {
                        setRno0(static_cast<u8>(5), static_cast<u8>(0));
                    } else {
                        showHotSpotItemMsg();
                        setRno0(static_cast<u8>(7), static_cast<u8>(0));
                    }
                } else {
                    showHotSpotItemMsg();
                    setRno0(static_cast<u8>(7), static_cast<u8>(0));
                }
            } else {
                nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t1 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
                if (t1 != nullptr) {
                    if (t1->m_ucSearchSpotType == 2) {
                        setRno0(static_cast<u8>(5), static_cast<u8>(0));
                    } else {
                        showHotSpotItemMsg();
                        setRno0(static_cast<u8>(7), static_cast<u8>(0));
                    }
                } else {
                    showHotSpotItemMsg();
                    setRno0(static_cast<u8>(7), static_cast<u8>(0));
                }
            }
        }
    } else {
        if (!createWindowText(78u)) {
            setRno0(static_cast<u8>(12), static_cast<u8>(0));
            nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t1 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
            if (t1 != nullptr) {
                if (t1->m_ucSearchSpotType == 2) {
                    setRno0(static_cast<u8>(5), static_cast<u8>(0));
                } else {
                    showHotSpotItemMsg();
                    setRno0(static_cast<u8>(7), static_cast<u8>(0));
                }
            } else {
                showHotSpotItemMsg();
                setRno0(static_cast<u8>(7), static_cast<u8>(0));
            }
        } else {
            nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t1 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
            if (t1 != nullptr) {
                if (t1->m_ucSearchSpotType == 2) {
                    setRno0(static_cast<u8>(5), static_cast<u8>(0));
                } else {
                    showHotSpotItemMsg();
                    setRno0(static_cast<u8>(7), static_cast<u8>(0));
                }
            } else {
                showHotSpotItemMsg();
                setRno0(static_cast<u8>(7), static_cast<u8>(0));
            }
        }
    }
}

void cTalkStatePawnExpeditionReward::routineTalkSpot() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
        return;
    }
    if (!createWindowText(75u)) {
        setRno0(static_cast<u8>(12), static_cast<u8>(0));
        nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t0 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
        if (t0 != nullptr) {
            const u32 salliedSpotId = t0->m_SallySpotInfo.m_unSpotId;
            if (salliedSpotId != 0) {
                uGUIPawnExpeditionResult* t1 = new (16u) uGUIPawnExpeditionResult;
                mpGUIPawnExpeditionResult = t1;
                t1->mSpotId = salliedSpotId;
                sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t1), sUnitExt::GPT_UI_SUB);
                setRno0(static_cast<u8>(6), static_cast<u8>(0));
            } else {
                setRno0(static_cast<u8>(6), static_cast<u8>(0));
            }
        } else {
            setRno0(static_cast<u8>(6), static_cast<u8>(0));
        }
    } else {
        nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t0 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
        if (t0 != nullptr) {
            const u32 salliedSpotId = t0->m_SallySpotInfo.m_unSpotId;
            if (salliedSpotId != 0) {
                uGUIPawnExpeditionResult* t1 = new (16u) uGUIPawnExpeditionResult;
                mpGUIPawnExpeditionResult = t1;
                t1->mSpotId = salliedSpotId;
                sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t1), sUnitExt::GPT_UI_SUB);
                setRno0(static_cast<u8>(6), static_cast<u8>(0));
            } else {
                setRno0(static_cast<u8>(6), static_cast<u8>(0));
            }
        } else {
            setRno0(static_cast<u8>(6), static_cast<u8>(0));
        }
    }
}

void cTalkStatePawnExpeditionReward::updateUnitPtr() {
    this->cTalkState::updateUnitPtr();
    if (mpGUIPawnExpeditionResult == nullptr) {
        return;
    }
    if (mpGUIPawnExpeditionResult->isEnable()) {
        return;
    }
    mpGUIPawnExpeditionResult = nullptr;
}

bool cTalkStatePawnExpeditionReward::createWindowText(u32 groupType) {
    if (mpMsgData != nullptr) {
        cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
        if (pTalkCp != nullptr) {
            mpMsgData->setDispGrpNoFromGrpType(groupType, false, true);
            sTalkManager::getInstance()->clearSelectData();
            static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
            sGUI* t0 = sGUI::getInstance();
            MtString::STRING* t1 = pTalkCp->mName.value;
            static_cast<sGUIExt*>(t0)->setNpcWindowInfo(pTalkCp->mName.ptr(), sTalkManager::getInstance()->getNpcSex(), 0u, false);
            sTalkManager::getInstance()->setNpcWindowText(*mpMsgData);
            switch (groupType - 73u) {
                case 0:
                {
                    static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowMAWText(0u, 6, -1);
                    return true;
                }
                case 1:
                {
                    sGUI* t2 = sGUI::getInstance();
                    nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t3 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
                    if (t3 != nullptr) {
                        if (t3->m_SallySpotInfo.m_unSpotId != 0) {
                            static_cast<sGUIExt*>(t2)->setNpcWindowMAWText(0u, cGUIUtility::GetSpotName(static_cast<s32>(t3->m_SallySpotInfo.m_unSpotId)), -1);
                            sGUI* t4 = sGUI::getInstance();
                            nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t5 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
                            if (t5 != nullptr) {
                                if (t5->m_BattleResult.m_unEnemyId != 0) {
                                    static_cast<sGUIExt*>(t4)->setNpcWindowMAWText(1u, static_cast<sGUIExt*>(sGUI::getInstance())->getEnemyNameFromGroupId(t5->m_BattleResult.m_unEnemyId), -1);
                                    sGUI* t6 = sGUI::getInstance();
                                    nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t7 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
                                    if (t7 != nullptr) {
                                        static_cast<sGUIExt*>(t6)->setNpcWindowMAWText(2u, static_cast<s32>(t7->m_BattleResult.m_unEnemyNum), -1);
                                        return true;
                                    } else {
                                        static_cast<sGUIExt*>(t6)->setNpcWindowMAWText(2u, 0, -1);
                                        return true;
                                    }
                                } else {
                                    static_cast<sGUIExt*>(t4)->setNpcWindowMAWText(1u, "", -1);
                                    sGUI* t6 = sGUI::getInstance();
                                    nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t7 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
                                    if (t7 != nullptr) {
                                        static_cast<sGUIExt*>(t6)->setNpcWindowMAWText(2u, static_cast<s32>(t7->m_BattleResult.m_unEnemyNum), -1);
                                        return true;
                                    } else {
                                        static_cast<sGUIExt*>(t6)->setNpcWindowMAWText(2u, 0, -1);
                                        return true;
                                    }
                                }
                            } else {
                                static_cast<sGUIExt*>(t4)->setNpcWindowMAWText(1u, "", -1);
                                sGUI* t6 = sGUI::getInstance();
                                nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t7 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
                                if (t7 != nullptr) {
                                    static_cast<sGUIExt*>(t6)->setNpcWindowMAWText(2u, static_cast<s32>(t7->m_BattleResult.m_unEnemyNum), -1);
                                    return true;
                                } else {
                                    static_cast<sGUIExt*>(t6)->setNpcWindowMAWText(2u, 0, -1);
                                    return true;
                                }
                            }
                        } else {
                            static_cast<sGUIExt*>(t2)->setNpcWindowMAWText(0u, "", -1);
                            sGUI* t4 = sGUI::getInstance();
                            nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t5 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
                            if (t5 != nullptr) {
                                if (t5->m_BattleResult.m_unEnemyId != 0) {
                                    static_cast<sGUIExt*>(t4)->setNpcWindowMAWText(1u, static_cast<sGUIExt*>(sGUI::getInstance())->getEnemyNameFromGroupId(t5->m_BattleResult.m_unEnemyId), -1);
                                    sGUI* t6 = sGUI::getInstance();
                                    nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t7 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
                                    if (t7 != nullptr) {
                                        static_cast<sGUIExt*>(t6)->setNpcWindowMAWText(2u, static_cast<s32>(t7->m_BattleResult.m_unEnemyNum), -1);
                                        return true;
                                    } else {
                                        static_cast<sGUIExt*>(t6)->setNpcWindowMAWText(2u, 0, -1);
                                        return true;
                                    }
                                } else {
                                    static_cast<sGUIExt*>(t4)->setNpcWindowMAWText(1u, "", -1);
                                    sGUI* t6 = sGUI::getInstance();
                                    nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t7 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
                                    if (t7 != nullptr) {
                                        static_cast<sGUIExt*>(t6)->setNpcWindowMAWText(2u, static_cast<s32>(t7->m_BattleResult.m_unEnemyNum), -1);
                                        return true;
                                    } else {
                                        static_cast<sGUIExt*>(t6)->setNpcWindowMAWText(2u, 0, -1);
                                        return true;
                                    }
                                }
                            } else {
                                static_cast<sGUIExt*>(t4)->setNpcWindowMAWText(1u, "", -1);
                                sGUI* t6 = sGUI::getInstance();
                                nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t7 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
                                if (t7 != nullptr) {
                                    static_cast<sGUIExt*>(t6)->setNpcWindowMAWText(2u, static_cast<s32>(t7->m_BattleResult.m_unEnemyNum), -1);
                                    return true;
                                } else {
                                    static_cast<sGUIExt*>(t6)->setNpcWindowMAWText(2u, 0, -1);
                                    return true;
                                }
                            }
                        }
                    } else {
                        static_cast<sGUIExt*>(t2)->setNpcWindowMAWText(0u, "", -1);
                        sGUI* t4 = sGUI::getInstance();
                        nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t5 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
                        if (t5 != nullptr) {
                            if (t5->m_BattleResult.m_unEnemyId != 0) {
                                static_cast<sGUIExt*>(t4)->setNpcWindowMAWText(1u, static_cast<sGUIExt*>(sGUI::getInstance())->getEnemyNameFromGroupId(t5->m_BattleResult.m_unEnemyId), -1);
                                sGUI* t6 = sGUI::getInstance();
                                nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t7 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
                                if (t7 != nullptr) {
                                    static_cast<sGUIExt*>(t6)->setNpcWindowMAWText(2u, static_cast<s32>(t7->m_BattleResult.m_unEnemyNum), -1);
                                    return true;
                                } else {
                                    static_cast<sGUIExt*>(t6)->setNpcWindowMAWText(2u, 0, -1);
                                    return true;
                                }
                            } else {
                                static_cast<sGUIExt*>(t4)->setNpcWindowMAWText(1u, "", -1);
                                sGUI* t6 = sGUI::getInstance();
                                nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t7 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
                                if (t7 != nullptr) {
                                    static_cast<sGUIExt*>(t6)->setNpcWindowMAWText(2u, static_cast<s32>(t7->m_BattleResult.m_unEnemyNum), -1);
                                    return true;
                                } else {
                                    static_cast<sGUIExt*>(t6)->setNpcWindowMAWText(2u, 0, -1);
                                    return true;
                                }
                            }
                        } else {
                            static_cast<sGUIExt*>(t4)->setNpcWindowMAWText(1u, "", -1);
                            sGUI* t6 = sGUI::getInstance();
                            nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t7 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
                            if (t7 != nullptr) {
                                static_cast<sGUIExt*>(t6)->setNpcWindowMAWText(2u, static_cast<s32>(t7->m_BattleResult.m_unEnemyNum), -1);
                                return true;
                            } else {
                                static_cast<sGUIExt*>(t6)->setNpcWindowMAWText(2u, 0, -1);
                                return true;
                            }
                        }
                    }
                    break;
                }
                case 2:
                {
                    sGUI* t8 = sGUI::getInstance();
                    nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t9 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
                    if (t9 != nullptr) {
                        if (t9->m_SallySpotInfo.m_unSpotId != 0) {
                            static_cast<sGUIExt*>(t8)->setNpcWindowMAWText(0u, cGUIUtility::GetSpotName(static_cast<s32>(t9->m_SallySpotInfo.m_unSpotId)), -1);
                            return true;
                        } else {
                            static_cast<sGUIExt*>(t8)->setNpcWindowMAWText(0u, "", -1);
                            return true;
                        }
                    } else {
                        static_cast<sGUIExt*>(t8)->setNpcWindowMAWText(0u, "", -1);
                        return true;
                    }
                    break;
                }
                case 5:
                {
                    sGUI* t10 = sGUI::getInstance();
                    nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t11 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
                    if (t11 != nullptr) {
                        if (t11->m_SallySpotInfo.m_unSpotId != 0) {
                            static_cast<sGUIExt*>(t10)->setNpcWindowMAWText(0u, cGUIUtility::GetSpotName(static_cast<s32>(t11->m_SallySpotInfo.m_unSpotId)), -1);
                            return true;
                        } else {
                            static_cast<sGUIExt*>(t10)->setNpcWindowMAWText(0u, "", -1);
                            return true;
                        }
                    } else {
                        static_cast<sGUIExt*>(t10)->setNpcWindowMAWText(0u, "", -1);
                        return true;
                    }
                    break;
                }
                default:
                {
                    return true;
                }
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

void cTalkStatePawnExpeditionReward::showHotSpotItemMsg() {
    nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t0 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
    if (t0 != nullptr) {
        if (t0->m_ucSearchSpotType != 3) {
            nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t1 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
            if (t1 != nullptr) {
                if (t1->m_ucSearchSpotType == 2) {
                    MT_CTSTR pMessage = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 260u);
                    if (pMessage != nullptr) {
                        if ("" != pMessage) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(pMessage, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                            sChat::getInstance()->addMessage(pMessage, 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                        }
                    }
                }
            }
        } else {
            MT_CTSTR pMessage = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 260u);
            if (pMessage != nullptr) {
                if ("" != pMessage) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(pMessage, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                    sChat::getInstance()->addMessage(pMessage, 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                }
            }
        }
    } else {
        nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* t1 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getPawnExpeditionSallyRewardPacket();
        if (t1 != nullptr) {
            if (t1->m_ucSearchSpotType == 2) {
                MT_CTSTR pMessage = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 260u);
                if (pMessage != nullptr) {
                    if ("" != pMessage) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(pMessage, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                        sChat::getInstance()->addMessage(pMessage, 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                    }
                }
            }
        }
    }
}

void cTalkStatePawnExpeditionReward::showGoldenSalliedMsg() {
    nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* pPacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPawnExpeditionSallyRewardPacket();
    if (pPacket == nullptr) {
        return;
    }
    if (!pPacket->IsGoldenSally()) {
        return;
    }
    MT_CTSTR pMessage = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 256u);
    if (pMessage == nullptr) {
        return;
    }
    if ("" == pMessage) {
        return;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(pMessage, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
    sChat::getInstance()->addMessage(pMessage, 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
}

cTalkStatePawnExpeditionReward::cTalkStatePawnExpeditionReward() {
    mpGUIPawnExpeditionResult = nullptr;
    mpMsgData = nullptr;
}

cTalkStatePawnExpeditionReward::~cTalkStatePawnExpeditionReward() {
}

void cTalkStatePawnExpeditionReward::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStatePawnExpeditionReward::getDTI() const {
    return cTalkStatePawnExpeditionReward::DTI;
}

