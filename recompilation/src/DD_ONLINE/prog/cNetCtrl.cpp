// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cNetCtrl.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtStream.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cNetBase.h"
#include "cNetMsgBase.h"
#include "cNetMsgCtrl.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNetMsgData.h"
#include "../../XFramework/nNetworkCoder.h"
#include "../../generated/shared/nSound.constants.h"
#include "sContextManager.h"
#include "../../XFramework/sMain.h"
#include "uControl.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nNetBase::cNetCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetBase::cNetCtrl::MyDTI nNetBase::cNetCtrl::DTI("cNetCtrl", &::nNetBase::cNetBase::DTI, 136ul, 0x30000000u, 0u);

MtObject* nNetBase::cNetCtrl::MyDTI::newInstance() const {
    return new (16u) ::nNetBase::cNetCtrl;
}

nNetBase::cNetCtrl::~cNetCtrl() {
}

void nNetBase::cNetCtrl::sendNetMessage(u32 netMsgId) {
    nNetMsg::cNetMsgCtrlBase* pMsg = static_cast<nNetMsg::cNetMsgCtrlBase*>(nNetMsg::cNetMsgBase::createNetMsg(netMsgId, this));
    if (pMsg != nullptr) {
        pMsg->setAdr(getAdr());
        pMsg->setCharacterId(getCharacterId());
        uControl* pCtrl = getOwner();
        if (pCtrl != nullptr && pCtrl->isEnable()) {
            u8 buffer[1024];
            MtMemoryStream stream(buffer, sizeof(buffer), MtMemoryStream::MODE_WRITE);
            nNetwork::Coder cod(stream);
            RPC_ID rpcId = getRpcId();
            nNetMsgData::Head::stMsgHead head;
            head.mSessionId = pMsg->getSessionInstanceIndex();
            head.mRpcId = rpcId;
            head.mMsgIdFull = netMsgId;
            head.mSearchId = 0;
            cContextInstHm* pContext = sContextManager::getInstance()->getContextPlayerRPCID(rpcId);
            if (pContext != nullptr) {
                if (cContextInterface::getHumanType(pContext) == cContextInstHm::HM_TYPE_PAWN) {
                    head.mSearchId = cContextInterface::getPawnId(pContext);
                }
            }
            nNetMsgData::Head::serialize(&head, cod);
            pMsg->setStream(stream);
            if (!pMsg->sendMessage(*pCtrl)) {
                delete pMsg;
                pMsg = nullptr;
                return;
            }
            if (pMsg->getMsgId() < nNetMsgData::nCtrl::NET_MSG_ID_PERIODIC_TOP || pMsg->getMsgId() >= nNetMsgData::nCtrl::NET_MSG_ID_PERIODIC_BOTTOM) {
                setLastSendMsgId(pMsg->getMsgId());
            }
            u32 IncludePacket = nNetMsgData::createIncludePacketCtrl(pMsg->getMsgId());
            if ((IncludePacket & 0x1027) != 0) {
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

void nNetBase::cNetCtrl::sendNetAction(nNetMsgData::nCtrl::NET_MSG_ID msgId, nNetMsg::MSG_PRIO prio, nNetMsg::MSG_ADR adr, u32 characterId) {
    uControl* pCtrl = getOwner();
    if (pCtrl != nullptr && pCtrl->isEnable()) {
        u8 netType = 0;
        u32 netMsgId = (64u << 24) + (1u << 16) + (netType << 8) + static_cast<u8>(msgId);
        setGITK(netMsgId);
        setPrio(prio);
        setAdr(adr);
        setCharacterId(characterId);
        sendNetMessage(netMsgId);
    }
}

void nNetBase::cNetCtrl::receiveNetMessage(nNetMsg::cNetMsgBase& call, s32 characterId) {
    uControl* pCtrl = getOwner();
    if (pCtrl != nullptr) {
        unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pCtrl) + 16);
        if (((t1 & 7u) - 1u) <= 1u) {
            call.mCharacterId = static_cast<u32>(characterId);
            unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&call) + 0);
            nNetMsg::cNetMsgCtrlBase* pMsg = static_cast<nNetMsg::cNetMsgCtrlBase*>(&call);
            bool t3 = pMsg->receiveMessage(*pCtrl);
        }
    }
    u8 t5 = call.getMsgId();
    if (static_cast<unsigned char>(t5 + 235) > 8) {
        mLastRecvMsgId = t5;
    }
}

const MtDTI& nNetBase::cNetCtrl::getDTI() const {
    return nNetBase::cNetCtrl::DTI;
}

uControl* nNetBase::cNetCtrl::getOwner() const {
    return mpOwner;
}

void nNetBase::cNetCtrl::setOwner(uControl* pOwner) {
    mpOwner = pOwner;
}

