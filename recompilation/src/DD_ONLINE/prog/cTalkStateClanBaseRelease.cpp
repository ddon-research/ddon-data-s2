// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateClanBaseRelease.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cNetGameServer.h"
#include "cTalkMsgData.h"
#include "cTalkState.h"
#include "cpTalk.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "sTalkManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkStateClanBaseRelease::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateClanBaseRelease::MyDTI cTalkStateClanBaseRelease::DTI("cTalkStateClanBaseRelease", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStateClanBaseRelease::MyDTI::newInstance() const {
    return new (16u) cTalkStateClanBaseRelease;
}

void* cTalkStateClanBaseRelease::operator new(size_t sz, u32 align) {
    return cTalkStateClanBaseRelease::getAllocator()->memAlloc(sz, align, cTalkStateClanBaseRelease::DTI.getID());
}

nTalk::TALK_STATE cTalkStateClanBaseRelease::getState() const {
    return nTalk::TALK_STATE_BASE;
}

void cTalkStateClanBaseRelease::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateClanBaseRelease::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateClanBaseRelease::update() {
    this->cTalkState::update();
    switch (getRno0()) {
        case 0:
        {
            routineCreate();
            break;
        }
        case 1:
        {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                setRno0(static_cast<u8>(2), static_cast<u8>(0));
            }
            break;
        }
        case 2:
        {
            static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->reqClanBaseRelease();
            setRno0(static_cast<u8>(3), static_cast<u8>(0));
            break;
        }
        case 3:
        {
            if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[545] != sNetworkExt::NET_STAT_REQ) {
                if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[545] != sNetworkExt::NET_STAT_SUCCESS) {
                    if (!static_cast<sNetworkExt*>(sNetwork::mpInstance)->isDispErrorDialog()) {
                        setRno0(static_cast<u8>(4), static_cast<u8>(0));
                    }
                } else {
                    setRno0(static_cast<u8>(4), static_cast<u8>(0));
                }
            }
            break;
        }
        case 4:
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

void cTalkStateClanBaseRelease::routineCreate() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp != nullptr) {
        sNpcManager* t0 = sNpcManager::getInstance();
        cTalkMsgData* pMsgData = t0->getPawnTalkMsgData(sTalkManager::getInstance()->getTalkTarget());
        if (pMsgData == nullptr) {
            cTalkMsgData& t1 = pTalkCp->getTalkMsgData();
            t1.setDispGrpNoFromGrpType(77u, true, true);
            static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
            sGUI* t2 = sGUI::getInstance();
            MtString::STRING* t3 = pTalkCp->mName.value;
            static_cast<sGUIExt*>(t2)->setNpcWindowInfo(pTalkCp->mName.ptr(), sTalkManager::getInstance()->getNpcSex(), 0u, false);
            sTalkManager::getInstance()->setNpcWindowText(t1);
            setRno0(static_cast<u8>(1), static_cast<u8>(0));
        } else {
            pMsgData->setDispGrpNoFromGrpType(77u, true, true);
            static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
            sGUI* t2 = sGUI::getInstance();
            MtString::STRING* t3 = pTalkCp->mName.value;
            static_cast<sGUIExt*>(t2)->setNpcWindowInfo(pTalkCp->mName.ptr(), sTalkManager::getInstance()->getNpcSex(), 0u, false);
            sTalkManager::getInstance()->setNpcWindowText(*pMsgData);
            setRno0(static_cast<u8>(1), static_cast<u8>(0));
        }
    } else {
        talkEnd();
    }
}

cTalkStateClanBaseRelease::cTalkStateClanBaseRelease() {
}

cTalkStateClanBaseRelease::~cTalkStateClanBaseRelease() {
}

void cTalkStateClanBaseRelease::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStateClanBaseRelease::getDTI() const {
    return cTalkStateClanBaseRelease::DTI;
}

