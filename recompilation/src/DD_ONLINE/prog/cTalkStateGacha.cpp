// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateGacha.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cMenuBase.h"
#include "cTalkState.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "sMenu.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cTalkStateGacha::getDTI() const {
    return cTalkStateGacha::DTI;
}

void* cTalkStateGacha::operator new(size_t sz, u32 align) {
    return cTalkStateGacha::getAllocator()->memAlloc(sz, align, cTalkStateGacha::DTI.getID());
}

nTalk::TALK_STATE cTalkStateGacha::getState() const {
    return nTalk::TALK_STATE_GACHA;
}

void cTalkStateGacha::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateGacha::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateGacha::update() {
    this->cTalkState::update();
    if (!mIsInit) {
        sMenu::getInstance()->mMenuTreasuresLot.initTreasuresLotMenu(1u, 18u);
        mIsInit = true;
    }
    if (sMenu::getInstance()->mMenuTreasuresLot.moveTreasuresLotMenu() != nMenu::MENU_RET_EXIT) {
        return;
    }
    talkEnd();
}

cTalkStateGacha::cTalkStateGacha() {
    mIsInit = false;
}

cTalkStateGacha::~cTalkStateGacha() {
}

void cTalkStateGacha::createProperty(MtPropertyList& s) {
}

inline cTalkStateGacha::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateGacha::MyDTI cTalkStateGacha::DTI("cTalkStateGacha", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStateGacha::MyDTI::newInstance() const {
    return new (16u) cTalkStateGacha;
}

