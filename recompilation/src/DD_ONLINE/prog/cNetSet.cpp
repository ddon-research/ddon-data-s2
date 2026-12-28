// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cNetSet.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtStream.h"
#include "cNetBase.h"
#include "cNetMsgBase.h"
#include "cNetMsgSet.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNetMsgData.h"
#include "../../XFramework/nNetworkCoder.h"
#include "../../generated/shared/nSound.constants.h"
#include "sSetManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nNetBase::cNetSet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetBase::cNetSet::MyDTI nNetBase::cNetSet::DTI("cNetSet", &::nNetBase::cNetBase::DTI, 128ul, 0x33000000u, 0u);

MtObject* nNetBase::cNetSet::MyDTI::newInstance() const {
    return new (16u) ::nNetBase::cNetSet;
}

nNetBase::cNetSet::~cNetSet() {
}

void nNetBase::cNetSet::sendNetMessage(u32 netMsgId) {
    nNetMsg::cNetMsgSetBase* pMsg = static_cast<nNetMsg::cNetMsgSetBase*>(nNetMsg::cNetMsgBase::createNetMsg(netMsgId, this));
    if (pMsg != nullptr) {
        pMsg->setAdr(getAdr());
        pMsg->setCharacterId(getCharacterId());
        sSetManager* pSet = sSetManager::getInstance();
        if (pSet != nullptr) {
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
            if (!pMsg->sendMessage(*pSet)) {
                delete pMsg;
                pMsg = nullptr;
                return;
            }
            castMsgAddress(pMsg);
        }
        if (pMsg != nullptr) {
            delete pMsg;
            pMsg = nullptr;
        }
    }
}

void nNetBase::cNetSet::sendNetSet(nNetMsgData::nSetMgr::NET_MSG_ID_SET msgId, nNetMsg::MSG_PRIO prio, nNetMsg::MSG_ADR adr, u32 characterId) {
    u32 netMsgId = (67u << 24) + static_cast<u8>(msgId);
    setGITK(netMsgId);
    setPrio(prio);
    setAdr(adr);
    setCharacterId(characterId);
    sendNetMessage(netMsgId);
}

void nNetBase::cNetSet::receiveNetMessage(nNetMsg::cNetMsgBase& call, s32 characterId) {
    sSetManager* pSet = sSetManager::getInstance();
    if (pSet != nullptr) {
        nNetMsg::cNetMsgSetBase* pMsg = static_cast<nNetMsg::cNetMsgSetBase*>(&call);
        if (pMsg != nullptr) {
            if (pMsg->setCharacterId(characterId)) {
                pMsg->receiveMessage(*pSet);
            }
        }
    }
}

const MtDTI& nNetBase::cNetSet::getDTI() const {
    return nNetBase::cNetSet::DTI;
}

