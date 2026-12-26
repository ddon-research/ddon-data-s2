// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "sRemoteProcedureExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtStream.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cNetMsgBase.h"
#include "cNetMsgCtrl.h"
#include "cNetSessionManager.h"
#include "../../XFramework/cRemoteProcedure.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNetMsgData.h"
#include "../../XFramework/nNetworkCoder.h"
#include "../../generated/shared/nSound.constants.h"
#include "sContextManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sRemoteProcedure.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sRemoteProcedureExt::getDTI() const {
    return sRemoteProcedureExt::DTI;
}

void* sRemoteProcedureExt::operator new(size_t sz, u32 align) {
    return sRemoteProcedureExt::getAllocator()->memAlloc(sz, align, sRemoteProcedureExt::DTI.getID());
}

sRemoteProcedureExt::sRemoteProcedureExt() {
    this->sRemoteProcedureExt::init();
    makeCategory("PLAYER");
    makeCategory("CMC");
    makeCategory("NPC");
    makeCategory("ENEMY");
    makeCategory("OBJECT");
    setUserLocation(0xFFFFFC17u);
}

sRemoteProcedureExt::~sRemoteProcedureExt() {
}

void sRemoteProcedureExt::createProperty(MtPropertyList& s) {
    this->sRemoteProcedure::createProperty(s);
}

__attribute__((weak)) void sRemoteProcedureExt::init() {
    this->sRemoteProcedure::init();
    sNetwork::getInstance()->setReceiveCallback(7u, static_cast<MtObject*>(this), reinterpret_cast<sNetwork::RECEIVE_CALLBACK>(&::sRemoteProcedureExt::receiveNetwork));
    sNetwork::getInstance()->setReceiveCallback(8u, static_cast<MtObject*>(this), reinterpret_cast<sNetwork::RECEIVE_CALLBACK>(&::sRemoteProcedureExt::receiveNetwork));
    sNetwork::getInstance()->setReceiveCallback(9u, static_cast<MtObject*>(this), reinterpret_cast<sNetwork::RECEIVE_CALLBACK>(&::sRemoteProcedureExt::receiveNetwork));
    sNetwork::getInstance()->setReceiveCallback(10u, static_cast<MtObject*>(this), reinterpret_cast<sNetwork::RECEIVE_CALLBACK>(&::sRemoteProcedureExt::receiveNetwork));
    sNetwork::getInstance()->setReceiveCallback(11u, static_cast<MtObject*>(this), reinterpret_cast<sNetwork::RECEIVE_CALLBACK>(&::sRemoteProcedureExt::receiveNetwork));
}

void sRemoteProcedureExt::move() {
    this->sRemoteProcedure::move();
}

void sRemoteProcedureExt::sendNetwork(MtObject* pobj, s32 sendMemberType, u32 characterId, u32 protocol, u32 rpc_id) {
    if (pobj) {
        nNetMsg::cNetMsgBase* pRpc = static_cast<nNetMsg::cNetMsgBase*>(pobj);
        // workaround
        MtMemoryStream* pStream = *reinterpret_cast<MtMemoryStream**>(reinterpret_cast<u8*>(pRpc) + 0x10);
        if (pStream) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->sendRpc(
                // workaround
                static_cast<s32>(*reinterpret_cast<u32*>(reinterpret_cast<u8*>(pRpc) + 0x50)),
                static_cast<u8*>(pStream->getBuffer()), pStream->getPosition(),
                sendMemberType, characterId, protocol);
        }
    }
}

__attribute__((weak)) void sRemoteProcedureExt::receiveNetwork(s32 sessionId, u32 characterId, u8* data_ptr, u32 data_size) {
    DDON_STUB("sRemoteProcedureExt::receiveNetwork")
    /* stub */
}

inline sRemoteProcedureExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sRemoteProcedureExt::MyDTI sRemoteProcedureExt::DTI("sRemoteProcedureExt", &::sRemoteProcedure::DTI, 18544ul, 0u, 0u);

MtObject* sRemoteProcedureExt::MyDTI::newInstance() const {
    return new (16u) sRemoteProcedureExt;
}

