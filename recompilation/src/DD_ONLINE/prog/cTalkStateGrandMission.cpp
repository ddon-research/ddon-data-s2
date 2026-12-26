// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateGrandMission.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Quest.h"
#include "cCycleQuestSubCategoryManager.h"
#include "cGUIContentsExecutor.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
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

const MtDTI& cTalkStateGrandMission::getDTI() const {
    return cTalkStateGrandMission::DTI;
}

void* cTalkStateGrandMission::operator new(size_t sz, u32 align) {
    return cTalkStateGrandMission::getAllocator()->memAlloc(sz, align, cTalkStateGrandMission::DTI.getID());
}

nTalk::TALK_STATE cTalkStateGrandMission::getState() const {
    return nTalk::TALK_STATE_GRAND_MISSION;
}

void cTalkStateGrandMission::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateGrandMission::finalize() {
    this->cTalkState::finalize();
    if (mpGUIContentsExecutor == nullptr) {
        return;
    }
    delete mpGUIContentsExecutor;
    mpGUIContentsExecutor = nullptr;
}

void cTalkStateGrandMission::update() {
    this->cTalkState::update();
    u8 t0 = getRno0();
    switch (t0) {
        case 0:
        {
            routineInit();
            if (sTalkManager::getInstance()->isTalkExited()) {
                if (mpGUIContentsExecutor != nullptr) {
                    delete mpGUIContentsExecutor;
                    mpGUIContentsExecutor = nullptr;
                }
            }
            break;
        }
        case 1:
        {
            routineWait();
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
            if ((sQuestManagerExt::mpInstance)->sQuestManagerExt::isGetCycleContentsInfoList()) {
                setRno0(static_cast<u8>(3), static_cast<u8>(0));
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
            break;
        }
        case 3:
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
        case 4:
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
        case 5:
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
        case 6:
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
        case 7:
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
        case 8:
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
        case 9:
        {
            cNetGameServer* t2 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer();
            if (t2->isPlayEntry(-1)) {
                t2->entryCancelPlay();
                setRno0(static_cast<u8>(10), static_cast<u8>(0));
                if (sTalkManager::getInstance()->isTalkExited()) {
                    if (mpGUIContentsExecutor != nullptr) {
                        delete mpGUIContentsExecutor;
                        mpGUIContentsExecutor = nullptr;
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
        case 10:
        {
            if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[45] == sNetworkExt::NET_STAT_ERROR) {
                setRno0(static_cast<u8>(11), static_cast<u8>(0));
                if (sTalkManager::getInstance()->isTalkExited()) {
                    if (mpGUIContentsExecutor != nullptr) {
                        delete mpGUIContentsExecutor;
                        mpGUIContentsExecutor = nullptr;
                    }
                }
            } else {
                if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[45] == sNetworkExt::NET_STAT_SUCCESS) {
                    setRno0(static_cast<u8>(12), static_cast<u8>(0));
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
            }
            break;
        }
        case 11:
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
                    setRno0(static_cast<u8>(12), static_cast<u8>(0));
                    if (sTalkManager::getInstance()->isTalkExited()) {
                        if (mpGUIContentsExecutor != nullptr) {
                            delete mpGUIContentsExecutor;
                            mpGUIContentsExecutor = nullptr;
                        }
                    }
                }
            } else {
                setRno0(static_cast<u8>(9), static_cast<u8>(0));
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
            if (mpGUIContentsExecutor == nullptr) {
                cpTalk* t3 = sTalkManager::getInstance()->getTalkComponent();
                if (t3 == nullptr) {
                    talkEnd();
                    if (sTalkManager::getInstance()->isTalkExited()) {
                        if (mpGUIContentsExecutor != nullptr) {
                            delete mpGUIContentsExecutor;
                            mpGUIContentsExecutor = nullptr;
                        }
                    }
                } else {
                    sQuestManagerExt::getInstance()->setEntryCycleContentCategory(static_cast<u32>(t3->getNpcId()));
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
                cpTalk* t3 = sTalkManager::getInstance()->getTalkComponent();
                if (t3 == nullptr) {
                    talkEnd();
                    if (sTalkManager::getInstance()->isTalkExited()) {
                        if (mpGUIContentsExecutor != nullptr) {
                            delete mpGUIContentsExecutor;
                            mpGUIContentsExecutor = nullptr;
                        }
                    }
                } else {
                    sQuestManagerExt::getInstance()->setEntryCycleContentCategory(static_cast<u32>(t3->getNpcId()));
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
        case 13:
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
        case 14:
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

void cTalkStateGrandMission::updateUnitPtr() {
    if (mpGUIContentsExecutor == nullptr) {
        return;
    }
    mpGUIContentsExecutor->updateUnitPtr();
}

__attribute__((weak)) void cTalkStateGrandMission::routineInit() {
    DDON_STUB("cTalkStateGrandMission::routineInit")
    /* stub */
}

__attribute__((weak)) void cTalkStateGrandMission::routineWait() {
    DDON_STUB("cTalkStateGrandMission::routineWait")
    /* stub */
}

__attribute__((weak)) void cTalkStateGrandMission::routineCreate() {
    DDON_STUB("cTalkStateGrandMission::routineCreate")
    /* stub */
}

void cTalkStateGrandMission::routineDisp() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
        return;
    }
    if (mpGUIContentsExecutor != nullptr) {
        mpGUIContentsExecutor->update();
        if (mpGUIContentsExecutor->isEntry()) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->entryPlay();
            setRno0(static_cast<u8>(5), static_cast<u8>(0));
        } else {
            if (mpGUIContentsExecutor->mProc == cGUIContentsExecutor::PR_EXIT_CANCEL) {
                setRno0(static_cast<u8>(12), static_cast<u8>(0));
            }
        }
    } else {
        setRno0(static_cast<u8>(12), static_cast<u8>(0));
    }
}

void cTalkStateGrandMission::routineWaitEntry() {
    if (mpGUIContentsExecutor != nullptr) {
        mpGUIContentsExecutor->update();
        if (mpGUIContentsExecutor->mProc == cGUIContentsExecutor::PR_EXIT_CANCEL) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->entryCancelPlay();
            setRno0(static_cast<u8>(12), static_cast<u8>(0));
        } else {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[44] == sNetworkExt::NET_STAT_ERROR) {
                setRno0(static_cast<u8>(11), static_cast<u8>(0));
            } else {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[44] == sNetworkExt::NET_STAT_SUCCESS) {
                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLeader()) {
                        setRno0(static_cast<u8>(6), static_cast<u8>(0));
                    } else {
                        setRno0(static_cast<u8>(8), static_cast<u8>(0));
                    }
                }
            }
        }
    } else {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[44] == sNetworkExt::NET_STAT_ERROR) {
            setRno0(static_cast<u8>(11), static_cast<u8>(0));
        } else {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[44] == sNetworkExt::NET_STAT_SUCCESS) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLeader()) {
                    setRno0(static_cast<u8>(6), static_cast<u8>(0));
                } else {
                    setRno0(static_cast<u8>(8), static_cast<u8>(0));
                }
            }
        }
    }
}

__attribute__((weak)) void cTalkStateGrandMission::routineSynchroLeader() {
    DDON_STUB("cTalkStateGrandMission::routineSynchroLeader")
    /* stub */
}

__attribute__((weak)) void cTalkStateGrandMission::routineSynchroLeaderWait() {
    DDON_STUB("cTalkStateGrandMission::routineSynchroLeaderWait")
    /* stub */
}

void cTalkStateGrandMission::routineSynchro() {
    if (mpGUIContentsExecutor != nullptr) {
        mpGUIContentsExecutor->update();
        if (mpGUIContentsExecutor->mProc == cGUIContentsExecutor::PR_EXIT_CANCEL) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true)) {
                setRno0(static_cast<u8>(9), static_cast<u8>(0));
            } else {
                setRno0(static_cast<u8>(12), static_cast<u8>(0));
            }
        } else {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isEntryLeader()) {
                sGUI* t0 = sGUI::getInstance();
                static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t0)->getMsgCommonDialog(), 275u), 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                setRno0(static_cast<u8>(10), static_cast<u8>(0));
            }
        }
    } else {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isEntryLeader()) {
            sGUI* t0 = sGUI::getInstance();
            static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t0)->getMsgCommonDialog(), 275u), 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
            setRno0(static_cast<u8>(10), static_cast<u8>(0));
        }
    }
}

void cTalkStateGrandMission::routineDisableInit() {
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
        setRno0(static_cast<u8>(14), static_cast<u8>(0));
    } else {
        talkEnd();
    }
}

cTalkStateGrandMission::cTalkStateGrandMission() {
    mpGUIContentsExecutor = nullptr;
    mNpcId = 0;
}

cTalkStateGrandMission::~cTalkStateGrandMission() {
    if (mpGUIContentsExecutor == nullptr) {
        return;
    }
    delete mpGUIContentsExecutor;
    mpGUIContentsExecutor = nullptr;
}

void cTalkStateGrandMission::createProperty(MtPropertyList& s) {
}

inline cTalkStateGrandMission::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateGrandMission::MyDTI cTalkStateGrandMission::DTI("cTalkStateGrandMission", &::cTalkState::DTI, 32ul, 0u, 0u);

MtObject* cTalkStateGrandMission::MyDTI::newInstance() const {
    return new (16u) cTalkStateGrandMission;
}

