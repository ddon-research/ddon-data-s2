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

const MtDTI& cTalkStateAcceptReward::getDTI() const {
    return cTalkStateAcceptReward::DTI;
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

__attribute__((weak)) void cTalkStateAcceptReward::update() {
    DDON_STUB("cTalkStateAcceptReward::update")
    /* stub */
}

__attribute__((weak)) void cTalkStateAcceptReward::routineAccept() {
    DDON_STUB("cTalkStateAcceptReward::routineAccept")
    /* stub */
}

__attribute__((weak)) bool cTalkStateAcceptReward::createMessage() {
    DDON_STUB("cTalkStateAcceptReward::createMessage")
    return {};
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

inline cTalkStateAcceptReward::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateAcceptReward::MyDTI cTalkStateAcceptReward::DTI("cTalkStateAcceptReward", &::cTalkState::DTI, 24ul, 0u, 0u);

MtObject* cTalkStateAcceptReward::MyDTI::newInstance() const {
    return new (16u) cTalkStateAcceptReward;
}

