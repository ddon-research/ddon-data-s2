// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateGreeting.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cCycleQuestSubCategoryManager.h"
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
#include "sNpcManager.h"
#include "sQuestManagerExt.h"
#include "sTalkManager.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nNpc {
extern const u32 FuncSearchTbl[61] = {
    39,
    17,
    15,
    13,
    3,
    4,
    5,
    6,
    8,
    9,
    7,
    14,
    18,
    19,
    20,
    21,
    10,
    11,
    22,
    12,
    16,
    36,
    24,
    40,
    37,
    43,
    44,
    45,
    42,
    46,
    50,
    47,
    48,
    51,
    53,
    54,
    55,
    56,
    57,
    58,
    59,
    60,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
};
}

const MtDTI& cTalkStateGreeting::getDTI() const {
    return cTalkStateGreeting::DTI;
}

void* cTalkStateGreeting::operator new(size_t sz, u32 align) {
    return cTalkStateGreeting::getAllocator()->memAlloc(sz, align, cTalkStateGreeting::DTI.getID());
}

nTalk::TALK_STATE cTalkStateGreeting::getState() const {
    return nTalk::TALK_STATE_GREETING;
}

void cTalkStateGreeting::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateGreeting::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateGreeting::update() {
    this->cTalkState::update();
    u8 t0 = getRno0();
    if (t0 != 2) {
        if (t0 == 1) {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                setRno0(static_cast<u8>(2), static_cast<u8>(0));
            }
        } else {
            if (t0 == 0) {
                routineCreate();
            }
        }
    } else {
        sTalkManager* t1 = sTalkManager::mpInstance;
        const nTalk::cSelectData* t2 = t1->getSelectData(static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowChoiceSelectedPos(-1));
        if (t2 != nullptr) {
            setNextState(static_cast<nTalk::TALK_STATE>(t2->getParam0()));
        } else {
            talkEnd();
        }
    }
}

__attribute__((weak)) void cTalkStateGreeting::routineCreate() {
    DDON_STUB("cTalkStateGreeting::routineCreate")
    /* stub */
}

__attribute__((weak)) void cTalkStateGreeting::createTalkSelect_PrioNormal() {
    DDON_STUB("cTalkStateGreeting::createTalkSelect_PrioNormal")
    /* stub */
}

__attribute__((weak)) void cTalkStateGreeting::createTalkSelect_PrioLow() {
    DDON_STUB("cTalkStateGreeting::createTalkSelect_PrioLow")
    /* stub */
}

cTalkStateGreeting::cTalkStateGreeting() {
}

cTalkStateGreeting::~cTalkStateGreeting() {
}

void cTalkStateGreeting::createProperty(MtPropertyList& s) {
}

inline cTalkStateGreeting::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateGreeting::MyDTI cTalkStateGreeting::DTI("cTalkStateGreeting", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStateGreeting::MyDTI::newInstance() const {
    return new (16u) cTalkStateGreeting;
}

