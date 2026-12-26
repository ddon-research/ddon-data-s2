// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateNewspaper.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cTalkState.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "sTalkManager.h"
#include "uGUINewspaper.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cTalkStateNewspaper::getDTI() const {
    return cTalkStateNewspaper::DTI;
}

void* cTalkStateNewspaper::operator new(size_t sz, u32 align) {
    return cTalkStateNewspaper::getAllocator()->memAlloc(sz, align, cTalkStateNewspaper::DTI.getID());
}

nTalk::TALK_STATE cTalkStateNewspaper::getState() const {
    return nTalk::TALK_STATE_NEWS_PAPER;
}

void cTalkStateNewspaper::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateNewspaper::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateNewspaper::update() {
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
                (sTalkManager::mpInstance)->sTalkManager::createGUISingleton(static_cast<const MtDTI*>(&uGUINewspaper::DTI));
                setRno0(static_cast<u8>(1), static_cast<u8>(0));
            }
        }
    } else {
        talkEnd();
    }
}

cTalkStateNewspaper::cTalkStateNewspaper() {
}

cTalkStateNewspaper::~cTalkStateNewspaper() {
}

void cTalkStateNewspaper::createProperty(MtPropertyList& s) {
}

inline cTalkStateNewspaper::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateNewspaper::MyDTI cTalkStateNewspaper::DTI("cTalkStateNewspaper", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStateNewspaper::MyDTI::newInstance() const {
    return new (16u) cTalkStateNewspaper;
}

