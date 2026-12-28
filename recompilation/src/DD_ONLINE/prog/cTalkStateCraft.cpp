// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateCraft.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cMenuBase.h"
#include "cTalkState.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "sQuestManagerExt.h"
#include "sTalkManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkStateCraft::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateCraft::MyDTI cTalkStateCraft::DTI("cTalkStateCraft", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStateCraft::MyDTI::newInstance() const {
    return new (16u) cTalkStateCraft;
}

void* cTalkStateCraft::operator new(size_t sz, u32 align) {
    return cTalkStateCraft::getAllocator()->memAlloc(sz, align, cTalkStateCraft::DTI.getID());
}

nTalk::TALK_STATE cTalkStateCraft::getState() const {
    return nTalk::TALK_STATE_CRAFT;
}

void cTalkStateCraft::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateCraft::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateCraft::update() {
    cTalkState::update();
    switch (getRno0()) {
    case R0_CHECK:
        routineCheck();
        break;
    case R0_CREATE:
        routineCreate();
        break;
    case R0_DISP:
        routineDisp();
        break;
    case R0_DISABLE_CREATE:
        routineDisableCreate();
        break;
    case R0_DISABLE_DISP:
        routineDisableDisp();
        break;
    case R0_END:
        routineEnd();
        break;
    }
}

cTalkStateCraft::cTalkStateCraft() {
}

cTalkStateCraft::~cTalkStateCraft() {
}

void cTalkStateCraft::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStateCraft::getDTI() const {
    return cTalkStateCraft::DTI;
}

