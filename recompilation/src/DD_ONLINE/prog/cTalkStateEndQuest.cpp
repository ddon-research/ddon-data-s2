// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateEndQuest.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Quest.h"
#include "Protocol/UserSession/S2C.h"
#include "cEndContentsManager.h"
#include "cGUIContentsExecutor.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cQuestManagerBase.h"
#include "cTalkMsgData.h"
#include "cTalkState.h"
#include "cpTalk.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNet.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "sTalkManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cTalkStateEndQuest::getDTI() const {
    return cTalkStateEndQuest::DTI;
}

void* cTalkStateEndQuest::operator new(size_t sz, u32 align) {
    return cTalkStateEndQuest::getAllocator()->memAlloc(sz, align, cTalkStateEndQuest::DTI.getID());
}

nTalk::TALK_STATE cTalkStateEndQuest::getState() const {
    return nTalk::TALK_STATE_END_QUEST;
}

void cTalkStateEndQuest::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateEndQuest::finalize() {
    this->cTalkState::finalize();
    if (mpGUIContentsExecutor == nullptr) {
        return;
    }
    delete mpGUIContentsExecutor;
    mpGUIContentsExecutor = nullptr;
}

void cTalkStateEndQuest::update() {
    this->cTalkState::update();
    u8 t0 = getRno0();
    switch (t0) {
        case 0:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::mpInstance)->getSessionManager()->isPartyLarge(true)) {
                if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isEntryBoardItem()) {
                    setRno0(static_cast<u8>(1), static_cast<u8>(0));
                    if (sTalkManager::getInstance()->isTalkExited()) {
                        if (mpGUIContentsExecutor != nullptr) {
                            delete mpGUIContentsExecutor;
                            mpGUIContentsExecutor = nullptr;
                        }
                    }
                } else {
                    u32 t2 = sQuestManagerExt::getInstance()->getContentEntryNpcId();
                    if (t2 != 0) {
                        if (t2 != static_cast<unsigned int>(sTalkManager::getInstance()->getNpcId())) {
                            setRno0(static_cast<u8>(14), static_cast<u8>(0));
                            if (sTalkManager::getInstance()->isTalkExited()) {
                                if (mpGUIContentsExecutor != nullptr) {
                                    delete mpGUIContentsExecutor;
                                    mpGUIContentsExecutor = nullptr;
                                }
                            }
                        } else {
                            setRno0(static_cast<u8>(1), static_cast<u8>(0));
                            if (sTalkManager::getInstance()->isTalkExited()) {
                                if (mpGUIContentsExecutor != nullptr) {
                                    delete mpGUIContentsExecutor;
                                    mpGUIContentsExecutor = nullptr;
                                }
                            }
                        }
                    } else {
                        setRno0(static_cast<u8>(1), static_cast<u8>(0));
                        if (sTalkManager::getInstance()->isTalkExited()) {
                            if (mpGUIContentsExecutor != nullptr) {
                                delete mpGUIContentsExecutor;
                                mpGUIContentsExecutor = nullptr;
                            }
                        }
                    }
                }
            } else {
                u32 t2 = sQuestManagerExt::getInstance()->getContentEntryNpcId();
                if (t2 != 0) {
                    if (t2 != static_cast<unsigned int>(sTalkManager::getInstance()->getNpcId())) {
                        setRno0(static_cast<u8>(14), static_cast<u8>(0));
                        if (sTalkManager::getInstance()->isTalkExited()) {
                            if (mpGUIContentsExecutor != nullptr) {
                                delete mpGUIContentsExecutor;
                                mpGUIContentsExecutor = nullptr;
                            }
                        }
                    } else {
                        setRno0(static_cast<u8>(1), static_cast<u8>(0));
                        if (sTalkManager::getInstance()->isTalkExited()) {
                            if (mpGUIContentsExecutor != nullptr) {
                                delete mpGUIContentsExecutor;
                                mpGUIContentsExecutor = nullptr;
                            }
                        }
                    }
                } else {
                    setRno0(static_cast<u8>(1), static_cast<u8>(0));
                    if (sTalkManager::getInstance()->isTalkExited()) {
                        if (mpGUIContentsExecutor != nullptr) {
                            delete mpGUIContentsExecutor;
                            mpGUIContentsExecutor = nullptr;
                        }
                    }
                }
            }
            break;
        }
        case 1:
        {
            routineGetInfo();
            if (sTalkManager::getInstance()->isTalkExited()) {
                if (mpGUIContentsExecutor != nullptr) {
                    delete mpGUIContentsExecutor;
                    mpGUIContentsExecutor = nullptr;
                }
            }
            break;
        }
        case 2:
        {
            if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[202] == sNetworkExt::NET_STAT_ERROR) {
                setRno0(static_cast<u8>(12), static_cast<u8>(0));
                if (sTalkManager::getInstance()->isTalkExited()) {
                    if (mpGUIContentsExecutor != nullptr) {
                        delete mpGUIContentsExecutor;
                        mpGUIContentsExecutor = nullptr;
                    }
                }
            } else {
                if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[202] != sNetworkExt::NET_STAT_SUCCESS) {
                    if (sTalkManager::getInstance()->isTalkExited()) {
                        if (mpGUIContentsExecutor != nullptr) {
                            delete mpGUIContentsExecutor;
                            mpGUIContentsExecutor = nullptr;
                        }
                    }
                } else {
                    sQuestManagerExt* t3 = sQuestManagerExt::getInstance();
                    t3->registEndContents(static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getEndContentsGroupPacket()->m_EndContentsGroup);
                    setRno0(static_cast<u8>(3), static_cast<u8>(0));
                    if (sTalkManager::getInstance()->isTalkExited()) {
                        if (mpGUIContentsExecutor != nullptr) {
                            delete mpGUIContentsExecutor;
                            mpGUIContentsExecutor = nullptr;
                        }
                    }
                }
            }
            break;
        }
        case 3:
        {
            routineLoadWait();
            if (sTalkManager::getInstance()->isTalkExited()) {
                if (mpGUIContentsExecutor != nullptr) {
                    delete mpGUIContentsExecutor;
                    mpGUIContentsExecutor = nullptr;
                }
            }
            break;
        }
        case 4:
        {
            routineCreate();
            if (sTalkManager::getInstance()->isTalkExited()) {
                if (mpGUIContentsExecutor != nullptr) {
                    delete mpGUIContentsExecutor;
                    mpGUIContentsExecutor = nullptr;
                }
            }
            break;
        }
        case 5:
        {
            routineDisp();
            if (sTalkManager::getInstance()->isTalkExited()) {
                if (mpGUIContentsExecutor != nullptr) {
                    delete mpGUIContentsExecutor;
                    mpGUIContentsExecutor = nullptr;
                }
            }
            break;
        }
        case 6:
        {
            routineWaitEntry();
            if (sTalkManager::getInstance()->isTalkExited()) {
                if (mpGUIContentsExecutor != nullptr) {
                    delete mpGUIContentsExecutor;
                    mpGUIContentsExecutor = nullptr;
                }
            }
            break;
        }
        case 7:
        {
            routineSynchroLeader();
            if (sTalkManager::getInstance()->isTalkExited()) {
                if (mpGUIContentsExecutor != nullptr) {
                    delete mpGUIContentsExecutor;
                    mpGUIContentsExecutor = nullptr;
                }
            }
            break;
        }
        case 8:
        {
            routineSynchroLeaderWait();
            if (sTalkManager::getInstance()->isTalkExited()) {
                if (mpGUIContentsExecutor != nullptr) {
                    delete mpGUIContentsExecutor;
                    mpGUIContentsExecutor = nullptr;
                }
            }
            break;
        }
        case 9:
        {
            routineSynchro();
            if (sTalkManager::getInstance()->isTalkExited()) {
                if (mpGUIContentsExecutor != nullptr) {
                    delete mpGUIContentsExecutor;
                    mpGUIContentsExecutor = nullptr;
                }
            }
            break;
        }
        case 10:
        {
            cNetGameServer* t4 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer();
            if (t4->isPlayEntry(-1)) {
                t4->entryCancelPlay();
                setRno0(static_cast<u8>(11), static_cast<u8>(0));
                if (sTalkManager::getInstance()->isTalkExited()) {
                    if (mpGUIContentsExecutor != nullptr) {
                        delete mpGUIContentsExecutor;
                        mpGUIContentsExecutor = nullptr;
                    }
                }
            } else {
                setRno0(static_cast<u8>(13), static_cast<u8>(0));
                if (sTalkManager::getInstance()->isTalkExited()) {
                    if (mpGUIContentsExecutor != nullptr) {
                        delete mpGUIContentsExecutor;
                        mpGUIContentsExecutor = nullptr;
                    }
                }
            }
            break;
        }
        case 11:
        {
            if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[45] != sNetworkExt::NET_STAT_ERROR) {
                if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[45] == sNetworkExt::NET_STAT_SUCCESS) {
                    setRno0(static_cast<u8>(13), static_cast<u8>(0));
                    if (sTalkManager::getInstance()->isTalkExited()) {
                        if (mpGUIContentsExecutor != nullptr) {
                            delete mpGUIContentsExecutor;
                            mpGUIContentsExecutor = nullptr;
                        }
                    }
                } else {
                    if (sTalkManager::getInstance()->isTalkExited()) {
                        if (mpGUIContentsExecutor != nullptr) {
                            delete mpGUIContentsExecutor;
                            mpGUIContentsExecutor = nullptr;
                        }
                    }
                }
            } else {
                setRno0(static_cast<u8>(12), static_cast<u8>(0));
                if (sTalkManager::getInstance()->isTalkExited()) {
                    if (mpGUIContentsExecutor != nullptr) {
                        delete mpGUIContentsExecutor;
                        mpGUIContentsExecutor = nullptr;
                    }
                }
            }
            break;
        }
        case 12:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::mpInstance)->isEntryBoardItem()) {
                if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->isDispErrorDialog()) {
                    if (sTalkManager::getInstance()->isTalkExited()) {
                        if (mpGUIContentsExecutor != nullptr) {
                            delete mpGUIContentsExecutor;
                            mpGUIContentsExecutor = nullptr;
                        }
                    }
                } else {
                    setRno0(static_cast<u8>(13), static_cast<u8>(0));
                    if (sTalkManager::getInstance()->isTalkExited()) {
                        if (mpGUIContentsExecutor != nullptr) {
                            delete mpGUIContentsExecutor;
                            mpGUIContentsExecutor = nullptr;
                        }
                    }
                }
            } else {
                setRno0(static_cast<u8>(10), static_cast<u8>(0));
                if (sTalkManager::getInstance()->isTalkExited()) {
                    if (mpGUIContentsExecutor != nullptr) {
                        delete mpGUIContentsExecutor;
                        mpGUIContentsExecutor = nullptr;
                    }
                }
            }
            break;
        }
        case 13:
        {
            if (mpGUIContentsExecutor == nullptr) {
                cpTalk* t5 = sTalkManager::getInstance()->getTalkComponent();
                if (t5 == nullptr) {
                    talkEnd();
                    if (sTalkManager::getInstance()->isTalkExited()) {
                        if (mpGUIContentsExecutor != nullptr) {
                            delete mpGUIContentsExecutor;
                            mpGUIContentsExecutor = nullptr;
                        }
                    }
                } else {
                    sQuestManagerExt::getInstance()->setEntryCycleContentCategory(static_cast<u32>(t5->getNpcId()));
                    talkEnd();
                    if (sTalkManager::getInstance()->isTalkExited()) {
                        if (mpGUIContentsExecutor != nullptr) {
                            delete mpGUIContentsExecutor;
                            mpGUIContentsExecutor = nullptr;
                        }
                    }
                }
            } else {
                delete mpGUIContentsExecutor;
                mpGUIContentsExecutor = nullptr;
                cpTalk* t5 = sTalkManager::getInstance()->getTalkComponent();
                if (t5 == nullptr) {
                    talkEnd();
                    if (sTalkManager::getInstance()->isTalkExited()) {
                        if (mpGUIContentsExecutor != nullptr) {
                            delete mpGUIContentsExecutor;
                            mpGUIContentsExecutor = nullptr;
                        }
                    }
                } else {
                    sQuestManagerExt::getInstance()->setEntryCycleContentCategory(static_cast<u32>(t5->getNpcId()));
                    talkEnd();
                    if (sTalkManager::getInstance()->isTalkExited()) {
                        if (mpGUIContentsExecutor != nullptr) {
                            delete mpGUIContentsExecutor;
                            mpGUIContentsExecutor = nullptr;
                        }
                    }
                }
            }
            break;
        }
        case 14:
        {
            routineDisableInit();
            if (sTalkManager::getInstance()->isTalkExited()) {
                if (mpGUIContentsExecutor != nullptr) {
                    delete mpGUIContentsExecutor;
                    mpGUIContentsExecutor = nullptr;
                }
            }
            break;
        }
        case 15:
        {
            if (!static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                if (sTalkManager::getInstance()->isTalkExited()) {
                    if (mpGUIContentsExecutor != nullptr) {
                        delete mpGUIContentsExecutor;
                        mpGUIContentsExecutor = nullptr;
                    }
                }
            } else {
                talkEnd();
                if (sTalkManager::getInstance()->isTalkExited()) {
                    if (mpGUIContentsExecutor != nullptr) {
                        delete mpGUIContentsExecutor;
                        mpGUIContentsExecutor = nullptr;
                    }
                }
            }
            break;
        }
        default:
        {
            if (sTalkManager::getInstance()->isTalkExited()) {
                if (mpGUIContentsExecutor != nullptr) {
                    delete mpGUIContentsExecutor;
                    mpGUIContentsExecutor = nullptr;
                }
            }
            break;
        }
    }
}

void cTalkStateEndQuest::updateUnitPtr() {
    if (mpGUIContentsExecutor == nullptr) {
        return;
    }
    mpGUIContentsExecutor->updateUnitPtr();
}

void cTalkStateEndQuest::routineGetInfo() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp != nullptr) {
        cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
        sQuestManagerExt* t1 = sQuestManagerExt::getInstance();
        if (t0->getEndContentsGroup(t1->getEndContentsGroupNo(static_cast<u32>(sTalkManager::getInstance()->getNpcId())))) {
            setRno0(static_cast<u8>(2), static_cast<u8>(0));
        } else {
            talkEnd();
        }
    } else {
        talkEnd();
    }
}

__attribute__((weak)) void cTalkStateEndQuest::routineLoadWait() {
    DDON_STUB("cTalkStateEndQuest::routineLoadWait")
    /* stub */
}

__attribute__((weak)) void cTalkStateEndQuest::routineCreate() {
    DDON_STUB("cTalkStateEndQuest::routineCreate")
    /* stub */
}

void cTalkStateEndQuest::routineDisp() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
        return;
    }
    if (mpGUIContentsExecutor != nullptr) {
        mpGUIContentsExecutor->update();
        if (mpGUIContentsExecutor->isEntry()) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->entryPlay();
            setRno0(static_cast<u8>(6), static_cast<u8>(0));
        } else {
            if (mpGUIContentsExecutor->mProc == cGUIContentsExecutor::PR_EXIT_CANCEL) {
                setRno0(static_cast<u8>(13), static_cast<u8>(0));
            }
        }
    } else {
        setRno0(static_cast<u8>(13), static_cast<u8>(0));
    }
}

void cTalkStateEndQuest::routineWaitEntry() {
    if (mpGUIContentsExecutor != nullptr) {
        mpGUIContentsExecutor->update();
        if (mpGUIContentsExecutor->mProc == cGUIContentsExecutor::PR_EXIT_CANCEL) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->entryCancelPlay();
            setRno0(static_cast<u8>(13), static_cast<u8>(0));
        } else {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[44] == sNetworkExt::NET_STAT_ERROR) {
                setRno0(static_cast<u8>(12), static_cast<u8>(0));
            } else {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[44] == sNetworkExt::NET_STAT_SUCCESS) {
                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLeader()) {
                        setRno0(static_cast<u8>(7), static_cast<u8>(0));
                    } else {
                        setRno0(static_cast<u8>(9), static_cast<u8>(0));
                    }
                }
            }
        }
    } else {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[44] == sNetworkExt::NET_STAT_ERROR) {
            setRno0(static_cast<u8>(12), static_cast<u8>(0));
        } else {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[44] == sNetworkExt::NET_STAT_SUCCESS) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLeader()) {
                    setRno0(static_cast<u8>(7), static_cast<u8>(0));
                } else {
                    setRno0(static_cast<u8>(9), static_cast<u8>(0));
                }
            }
        }
    }
}

void cTalkStateEndQuest::routineSynchroLeader() {
    // Approximate from the ELF
    if (mpGUIContentsExecutor != nullptr) {
        mpGUIContentsExecutor->update();
    }
    s32 minMember = static_cast<sNetworkExt*>(sNetwork::getInstance())->mMyBoardInfo.memberNumMin;
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true)) {
        sNetwork* v0_6 = sNetwork::getInstance();
        cNetGameServer* v0_2 = static_cast<sNetworkExt*>(v0_6)->getGameServer();
        u32 v0_1 = v0_2->mPartyMemberInfoVec.mLength;
        unsigned int v2_4;
        if (v0_1 == 0) {
            v2_4 = 0;
        } else {
            MtObject* * v0_5 = v0_2->mPartyMemberInfoVec.mpArray;
            unsigned int i0_0 = 0;
            unsigned int i0_4 = 0;
            unsigned int v1_1;
            for (;;) {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_5[static_cast<int>(i0_0)]) + 125)) == 0) {
                    if (v0_5[static_cast<int>(i0_0)] == nullptr) {
                        v1_1 = i0_4;
                    } else {
                        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_5[static_cast<int>(i0_0)]) + 120)) > 3) {
                            v1_1 = i0_4;
                        } else {
                            if (((12ul >> static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_5[static_cast<int>(i0_0)]) + 120)) & 15)) & 1ul) == 0) {
                                v1_1 = i0_4;
                            } else {
                                v1_1 = i0_4 + 1u;
                            }
                        }
                    }
                } else {
                    v1_1 = i0_4 + 1u;
                }
                if (v0_1 != (i0_0 + 1u)) {
                    i0_0 += 1u;
                    i0_4 = v1_1;
                } else {
                    v2_4 = v1_1;
                    break;
                }
            }
        }
        if (static_cast<int>(v2_4) >= minMember) {
            unsigned int v5_3;
            if (v0_1 == 0) {
                v5_3 = 0;
            } else {
                MtObject* * v3_2 = v0_2->mPartyMemberInfoVec.mpArray;
                unsigned int i3_0 = 0;
                unsigned int i3_3 = 0;
                unsigned int v4_0;
                for (;;) {
                    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v3_2[static_cast<int>(i3_0)]) + 125)) == 0) {
                        if (v3_2[static_cast<int>(i3_0)] == nullptr) {
                            v4_0 = i3_3;
                        } else {
                            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v3_2[static_cast<int>(i3_0)]) + 120)) > 3) {
                                v4_0 = i3_3;
                            } else {
                                if (((12ul >> static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v3_2[static_cast<int>(i3_0)]) + 120)) & 15)) & 1ul) == 0) {
                                    v4_0 = i3_3;
                                } else {
                                    v4_0 = i3_3 + 1u;
                                }
                            }
                        }
                    } else {
                        v4_0 = i3_3 + 1u;
                    }
                    if (v0_1 != (i3_0 + 1u)) {
                        i3_0 += 1u;
                        i3_3 = v4_0;
                    } else {
                        v5_3 = v4_0;
                        break;
                    }
                }
            }
            if (v5_3 == static_cast<unsigned int>(static_cast<sNetworkExt*>(v0_6)->getSessionManager()->getGameSessionMemberNum(true))) {
                cQuestManagerBase* t0 = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS);
                if (static_cast<cEndContentsManager*>(t0)->getScheduleId() != 0) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mPlayStartQuestScheduleId = static_cast<cEndContentsManager*>(t0)->getScheduleId();
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->startGameSessionRequest(0u);
                    setRno0(static_cast<u8>(8), static_cast<u8>(0));
                } else {
                    setRno0(static_cast<u8>(13), static_cast<u8>(0));
                }
                return;
            }
        }
    }
    if (mpGUIContentsExecutor != nullptr) {
        if (mpGUIContentsExecutor->mProc == cGUIContentsExecutor::PR_EXIT_CANCEL) {
            setRno0(static_cast<u8>(10), static_cast<u8>(0));
        }
    }
}

__attribute__((weak)) void cTalkStateEndQuest::routineSynchroLeaderWait() {
    DDON_STUB("cTalkStateEndQuest::routineSynchroLeaderWait")
    /* stub */
}

void cTalkStateEndQuest::routineSynchro() {
    if (mpGUIContentsExecutor != nullptr) {
        mpGUIContentsExecutor->update();
        if (mpGUIContentsExecutor->mProc != cGUIContentsExecutor::PR_EXIT_CANCEL) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isEntryLeader()) {
                sGUI* t0 = sGUI::getInstance();
                static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t0)->getMsgCommonDialog(), 275u), 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                setRno0(static_cast<u8>(10), static_cast<u8>(0));
            }
        } else {
            setRno0(static_cast<u8>(10), static_cast<u8>(0));
        }
    } else {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isEntryLeader()) {
            sGUI* t0 = sGUI::getInstance();
            static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t0)->getMsgCommonDialog(), 275u), 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
            setRno0(static_cast<u8>(10), static_cast<u8>(0));
        }
    }
}

void cTalkStateEndQuest::routineDisableInit() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp != nullptr) {
        cTalkMsgData& MsgData = pTalkCp->getTalkMsgData();
        MsgData.setDispGrpNoFromGrpType(61u, false, true);
        sTalkManager::getInstance()->clearSelectData();
        static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
        sGUI* t0 = sGUI::getInstance();
        MtString::STRING* t1 = pTalkCp->mName.value;
        static_cast<sGUIExt*>(t0)->setNpcWindowInfo(pTalkCp->mName.ptr(), sTalkManager::getInstance()->getNpcSex(), 0u, false);
        sTalkManager::getInstance()->setNpcWindowText(MsgData);
        setRno0(static_cast<u8>(15), static_cast<u8>(0));
    } else {
        talkEnd();
    }
}

cTalkStateEndQuest::cTalkStateEndQuest() {
    mpGUIContentsExecutor = nullptr;
}

cTalkStateEndQuest::~cTalkStateEndQuest() {
    if (mpGUIContentsExecutor == nullptr) {
        return;
    }
    delete mpGUIContentsExecutor;
    mpGUIContentsExecutor = nullptr;
}

void cTalkStateEndQuest::createProperty(MtPropertyList& s) {
}

inline cTalkStateEndQuest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateEndQuest::MyDTI cTalkStateEndQuest::DTI("cTalkStateEndQuest", &::cTalkState::DTI, 24ul, 0u, 0u);

MtObject* cTalkStateEndQuest::MyDTI::newInstance() const {
    return new (16u) cTalkStateEndQuest;
}

