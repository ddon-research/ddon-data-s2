// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cNetTool.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtStream.h"
#include "cNetBase.h"
#include "cNetMsgBase.h"
#include "cNetMsgTool.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNetMsgData.h"
#include "../../XFramework/nNetworkCoder.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sToolBase.h"
#include "sToolExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nNetBase::cNetTool::getDTI() const {
    return nNetBase::cNetTool::DTI;
}

nNetBase::cNetTool::~cNetTool() {
}

void nNetBase::cNetTool::sendNetMessage(u32 netMsgId) {
    nNetMsg::cNetMsgToolBase* pMsg = static_cast<nNetMsg::cNetMsgToolBase*>(nNetMsg::cNetMsgBase::createNetMsg(netMsgId, this));
    if (pMsg != nullptr) {
        pMsg->setAdr(getAdr());
        pMsg->setCharacterId(getCharacterId());
        sToolExt* pTool = static_cast<sToolExt*>(sToolBase::getInstance());
        if (pTool != nullptr) {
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
            if (!pMsg->sendMessage(*pTool)) {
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

__attribute__((weak)) void nNetBase::cNetTool::receiveNetMessage(nNetMsg::cNetMsgBase& call, s32 characterId) {
    DDON_STUB("nNetBase::cNetTool::receiveNetMessage")
    /* stub */
}

void nNetBase::cNetTool::sendNetTool(nNetMsgData::nTool::NET_MSG_ID_TOOL msgId, nNetMsg::MSG_PRIO prio, nNetMsg::MSG_ADR adr, u32 characterId) {
    u32 netMsgId = (79u << 24) + static_cast<u8>(msgId);
    setGITK(netMsgId);
    setPrio(prio);
    setAdr(adr);
    setCharacterId(characterId);
    sendNetMessage(netMsgId);
}

void nNetBase::cNetTool::sendNetToolEasy(nNetMsgData::nTool::NET_MSG_ID_TOOL_EASY kind, u32 characterId) {
    // Approximate from the ELF
    mGroup = 79;
    mId = 1;
    mType = 0;
    mKind = static_cast<u8>(kind);
    mPrio = ::nNetMsg::MSG_PRIO_MAX;
    mAdr = static_cast<nNetMsg::MSG_ADR>(static_cast<unsigned long>(characterId != 0) | 2);
    mCharacterId = characterId;
    sendNetMessage(static_cast<u32>(static_cast<unsigned char>(kind) + 1325465600));
}

inline nNetBase::cNetTool::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetBase::cNetTool::MyDTI nNetBase::cNetTool::DTI("cNetTool", &::nNetBase::cNetBase::DTI, 128ul, 0x3F000000u, 0u);

MtObject* nNetBase::cNetTool::MyDTI::newInstance() const {
    return new (16u) ::nNetBase::cNetTool;
}

