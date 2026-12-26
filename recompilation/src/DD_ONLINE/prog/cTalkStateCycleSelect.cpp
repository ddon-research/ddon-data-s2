// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateCycleSelect.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cQuestTask.h"
#include "cTalkMsgData.h"
#include "cTalkState.h"
#include "cpTalk.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sQuestManagerExt.h"
#include "sTalkManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cTalkStateCycleSelect::getDTI() const {
    return cTalkStateCycleSelect::DTI;
}

void* cTalkStateCycleSelect::operator new(size_t sz, u32 align) {
    return cTalkStateCycleSelect::getAllocator()->memAlloc(sz, align, cTalkStateCycleSelect::DTI.getID());
}

nTalk::TALK_STATE cTalkStateCycleSelect::getState() const {
    return nTalk::TALK_STATE_CYCLE_SELECT;
}

nQuest::SCHEDULE_ID cTalkStateCycleSelect::getSelectScheduleId() const {
    return mSelectScheduleId;
}

void cTalkStateCycleSelect::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateCycleSelect::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateCycleSelect::update() {
    this->cTalkState::update();
    u8 t0 = getRno0();
    if (t0 != 2) {
        if (t0 == 1) {
            routineDisp();
        } else {
            if (t0 == 0) {
                routineCreate();
            }
        }
    } else {
        bool t1 = mSelectScheduleId.nQuest::SCHEDULE_ID::operator==(nQuest::INVALID_SCHEDULE_ID);
        if (t1) {
            talkEnd();
        } else {
            setNextState(nTalk::TALK_STATE_CYCLE);
        }
    }
}

__attribute__((weak)) void cTalkStateCycleSelect::routineCreate() {
    DDON_STUB("cTalkStateCycleSelect::routineCreate")
    /* stub */
}

__attribute__((weak)) void cTalkStateCycleSelect::routineDisp() {
    DDON_STUB("cTalkStateCycleSelect::routineDisp")
    /* stub */
}

__attribute__((weak)) void cTalkStateCycleSelect::callbackAddQuestTalk(const cQuestTask* pTask, const nQuest::cTalkData* pTalkData) {
    DDON_STUB("cTalkStateCycleSelect::callbackAddQuestTalk")
    /* stub */
}

cTalkStateCycleSelect::cTalkStateCycleSelect() : mSelectScheduleId(::nQuest::INVALID_SCHEDULE_ID) {
}

cTalkStateCycleSelect::~cTalkStateCycleSelect() {
}

void cTalkStateCycleSelect::createProperty(MtPropertyList& s) {
}

inline cTalkStateCycleSelect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateCycleSelect::MyDTI cTalkStateCycleSelect::DTI("cTalkStateCycleSelect", &::cTalkState::DTI, 32ul, 0u, 0u);

MtObject* cTalkStateCycleSelect::MyDTI::newInstance() const {
    return new (16u) cTalkStateCycleSelect;
}

