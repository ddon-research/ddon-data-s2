// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateStartFlow.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cQuestTask.h"
#include "cTalkMsgData.h"
#include "cTalkState.h"
#include "cpTalk.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "../../XFramework/rGUIMessage.h"
#include "sClanKyoten.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sNpcManager.h"
#include "sQuestManagerExt.h"
#include "sTalkManager.h"
#include "uControlNpc.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cTalkStateStartFlow::getDTI() const {
    return cTalkStateStartFlow::DTI;
}

void* cTalkStateStartFlow::operator new(size_t sz, u32 align) {
    return cTalkStateStartFlow::getAllocator()->memAlloc(sz, align, cTalkStateStartFlow::DTI.getID());
}

nTalk::TALK_STATE cTalkStateStartFlow::getState() const {
    return nTalk::TALK_STATE_START_FLOW;
}

nQuest::SCHEDULE_ID cTalkStateStartFlow::getScheduleId() const {
    return mScheduleId;
}

void cTalkStateStartFlow::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateStartFlow::finalize() {
    this->cTalkState::finalize();
}

__attribute__((weak)) void cTalkStateStartFlow::update() {
    DDON_STUB("cTalkStateStartFlow::update")
    /* stub */
}

cTalkStateStartFlow::cTalkStateStartFlow() : mScheduleId(::nQuest::INVALID_SCHEDULE_ID) {
}

cTalkStateStartFlow::~cTalkStateStartFlow() {
}

void cTalkStateStartFlow::createProperty(MtPropertyList& s) {
}

inline cTalkStateStartFlow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateStartFlow::MyDTI cTalkStateStartFlow::DTI("cTalkStateStartFlow", &::cTalkState::DTI, 32ul, 0u, 0u);

MtObject* cTalkStateStartFlow::MyDTI::newInstance() const {
    return new (16u) cTalkStateStartFlow;
}

