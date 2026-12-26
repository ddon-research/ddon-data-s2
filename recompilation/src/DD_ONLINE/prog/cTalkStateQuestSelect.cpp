// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cTalkStateQuestSelect.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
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
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sQuestManagerExt.h"
#include "sTalkManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
bool sortTalkData(const nQuest::SCHEDULE_ID* pDataA, const nQuest::SCHEDULE_ID* pDataB, u32 param);

const MtDTI& cTalkStateQuestSelect::getDTI() const {
    return cTalkStateQuestSelect::DTI;
}

void* cTalkStateQuestSelect::operator new(size_t sz, u32 align) {
    return cTalkStateQuestSelect::getAllocator()->memAlloc(sz, align, cTalkStateQuestSelect::DTI.getID());
}

nTalk::TALK_STATE cTalkStateQuestSelect::getState() const {
    return nTalk::TALK_STATE_QUEST_SELECT;
}

nQuest::SCHEDULE_ID cTalkStateQuestSelect::getSelectScheduleId() const {
    return mSelectScheduleId;
}

void cTalkStateQuestSelect::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateQuestSelect::finalize() {
    this->cTalkState::finalize();
    if (mTalkScheduleIdList.mLength != 0) {
        u32 v0_0 = mTalkScheduleIdList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mTalkScheduleIdList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mTalkScheduleIdList.mpArray[i0_3];
                v1_0 = mTalkScheduleIdList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mTalkScheduleIdList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mTalkScheduleIdList.mpArray));
    }
    mTalkScheduleIdList.mpArray = nullptr;
    mTalkScheduleIdList.mBufsiz = 0;
    mTalkScheduleIdList.mLength = 0;
}

void cTalkStateQuestSelect::update() {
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
        routineEnd();
    }
}

__attribute__((weak)) void cTalkStateQuestSelect::routineCreate() {
    DDON_STUB("cTalkStateQuestSelect::routineCreate")
    /* stub */
}

__attribute__((weak)) void cTalkStateQuestSelect::routineDisp() {
    DDON_STUB("cTalkStateQuestSelect::routineDisp")
    /* stub */
}

__attribute__((weak)) void cTalkStateQuestSelect::routineEnd() {
    DDON_STUB("cTalkStateQuestSelect::routineEnd")
    /* stub */
}

__attribute__((weak)) void cTalkStateQuestSelect::callbackAddQuestTalk(const cQuestTask* pTask, const nQuest::cTalkData* pTalkData) {
    DDON_STUB("cTalkStateQuestSelect::callbackAddQuestTalk")
    /* stub */
}

cTalkStateQuestSelect::cTalkStateQuestSelect() {
}

cTalkStateQuestSelect::~cTalkStateQuestSelect() {
    if (mTalkScheduleIdList.mLength != 0) {
        u32 v0_0 = mTalkScheduleIdList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mTalkScheduleIdList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mTalkScheduleIdList.mpArray[i0_3];
                v1_0 = mTalkScheduleIdList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mTalkScheduleIdList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mTalkScheduleIdList.mpArray));
    }
    mTalkScheduleIdList.mpArray = nullptr;
    mTalkScheduleIdList.mBufsiz = 0;
    mTalkScheduleIdList.mLength = 0;
}

void cTalkStateQuestSelect::createProperty(MtPropertyList& s) {
}

inline cTalkStateQuestSelect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateQuestSelect::MyDTI cTalkStateQuestSelect::DTI("cTalkStateQuestSelect", &::cTalkState::DTI, 64ul, 0u, 0u);

MtObject* cTalkStateQuestSelect::MyDTI::newInstance() const {
    return new (16u) cTalkStateQuestSelect;
}

__attribute__((weak)) bool sortTalkData(const nQuest::SCHEDULE_ID* pDataA, const nQuest::SCHEDULE_ID* pDataB, u32 param) {
    DDON_STUB("sortTalkData")
    return {};
}

template MtTypedArray<nQuest::SCHEDULE_ID>::~MtTypedArray();

