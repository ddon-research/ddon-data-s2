// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateHistory.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cTalkState.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sTalkManager.h"
#include "uGUIQuestHistory.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cTalkStateHistory::getDTI() const {
    return cTalkStateHistory::DTI;
}

void* cTalkStateHistory::operator new(size_t sz, u32 align) {
    return cTalkStateHistory::getAllocator()->memAlloc(sz, align, cTalkStateHistory::DTI.getID());
}

nTalk::TALK_STATE cTalkStateHistory::getState() const {
    return nTalk::TALK_STATE_HISTORY;
}

void cTalkStateHistory::initialize() {
    this->cTalkState::initialize();
    static_cast<sGUIExt*>(sGUI::getInstance())->finishNpcWindow();
}

void cTalkStateHistory::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateHistory::update() {
    this->cTalkState::update();
    u8 t0 = getRno0();
    if (t0 != 2) {
        if (t0 == 1) {
            if ((sTalkManager::mpInstance)->sTalkManager::isEndGUISingleton()) {
                sTalkManager::getInstance()->deleteGUISingleton();
                setRno0(static_cast<u8>(2), static_cast<u8>(0));
            }
        } else {
            if (t0 == 0) {
                if ((sTalkManager::mpInstance)->sTalkManager::getTalkTarget() != nullptr) {
                    sTalkManager::getInstance()->createGUISingleton(static_cast<const MtDTI*>(&uGUIQuestHistory::DTI));
                    setRno0(static_cast<u8>(1), static_cast<u8>(0));
                } else {
                    talkEnd();
                }
            }
        }
    } else {
        talkEnd();
    }
}

cTalkStateHistory::cTalkStateHistory() {
}

cTalkStateHistory::~cTalkStateHistory() {
}

void cTalkStateHistory::createProperty(MtPropertyList& s) {
}

inline cTalkStateHistory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateHistory::MyDTI cTalkStateHistory::DTI("cTalkStateHistory", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStateHistory::MyDTI::newInstance() const {
    return new (16u) cTalkStateHistory;
}

