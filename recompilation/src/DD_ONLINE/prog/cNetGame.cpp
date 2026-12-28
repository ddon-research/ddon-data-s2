// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cNetGame.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtStream.h"
#include "cNetBase.h"
#include "cNetMsgBase.h"
#include "cNetMsgGame.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNetMsgData.h"
#include "../../XFramework/nNetworkCoder.h"
#include "../../generated/shared/nSound.constants.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nNetBase::cNetGame::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetBase::cNetGame::MyDTI nNetBase::cNetGame::DTI("cNetGame", &::nNetBase::cNetBase::DTI, 128ul, 0x31000000u, 0u);

MtObject* nNetBase::cNetGame::MyDTI::newInstance() const {
    return new (16u) ::nNetBase::cNetGame;
}

nNetBase::cNetGame::~cNetGame() {
}

void nNetBase::cNetGame::sendNetMessage(u32 netMsgId) {
    nNetMsg::cNetMsgGameBase* pMsg = static_cast<nNetMsg::cNetMsgGameBase*>(nNetMsg::cNetMsgBase::createNetMsg(netMsgId, this));
    if (pMsg != nullptr) {
        pMsg->setAdr(getAdr());
        pMsg->setCharacterId(getCharacterId());
        sGame* pGame = sGame::getInstance();
        if (pGame != nullptr) {
            u8 buffer[1024];
            MtMemoryStream stream(buffer, sizeof(buffer), MtMemoryStream::MODE_WRITE);
            nNetwork::Coder cod(stream);
            RPC_ID rpcId = getRpcId();
            nNetMsgData::Head::stMsgHead head;
            head.mSessionId = pMsg->getSessionInstanceIndex();
            head.mRpcId = rpcId;
            head.mMsgIdFull = netMsgId;
            head.mSearchId = 0;
            nNetMsgData::Head::serialize(&head, cod);
            pMsg->setStream(stream);
            if (!pMsg->sendMessage(*pGame)) {
                delete pMsg;
                pMsg = nullptr;
                return;
            }
            if (mKind == nNetMsgData::nGame::NET_MSG_ID_GAME_PERIOD) {
                setLastSendFrame(sMain::getInstance()->getFrameTimer());
            }
            castMsgAddress(pMsg);
        }
        if (pMsg != nullptr) {
            delete pMsg;
            pMsg = nullptr;
        }
    }
}

void nNetBase::cNetGame::sendNetGame(nNetMsgData::nGame::NET_MSG_ID_GAME msgId, nNetMsg::MSG_PRIO prio, nNetMsg::MSG_ADR adr, u32 characterId) {
    u32 netMsgId = (65u << 24) + static_cast<u8>(msgId);
    setGITK(netMsgId);
    setPrio(prio);
    setAdr(adr);
    setCharacterId(characterId);
    sendNetMessage(netMsgId);
}

void nNetBase::cNetGame::sendNetGameEasy(nNetMsgData::nGame::NET_MSG_ID_GAME_EASY kind, u32 characterId) {
    u32 netMsgId = (65u << 24) + (1u << 16) + static_cast<u8>(kind);
    setGITK(netMsgId);
    setPrio(nNetMsg::MSG_PRIO_MAX);
    if (characterId != 0) {
        setAdr(nNetMsg::MSG_ADR_PEER);
    } else {
        setAdr(nNetMsg::MSG_ADR_OTHER);
    }
    setCharacterId(characterId);
    sendNetMessage(netMsgId);
}

void nNetBase::cNetGame::receiveNetMessage(nNetMsg::cNetMsgBase& call, s32 characterId) {
    sGame* pGame = sGame::getInstance();
    if (pGame != nullptr) {
        nNetMsg::cNetMsgGameBase* pMsg = static_cast<nNetMsg::cNetMsgGameBase*>(&call);
        if (pMsg != nullptr) {
            if (pMsg->setCharacterId(characterId)) {
                pMsg->receiveMessage(*pGame);
            }
        }
    }
}

const MtDTI& nNetBase::cNetGame::getDTI() const {
    return nNetBase::cNetGame::DTI;
}

