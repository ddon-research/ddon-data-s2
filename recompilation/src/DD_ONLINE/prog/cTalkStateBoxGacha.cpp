// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateBoxGacha.h"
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

inline cTalkStateBoxGacha::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateBoxGacha::MyDTI cTalkStateBoxGacha::DTI("cTalkStateBoxGacha", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStateBoxGacha::MyDTI::newInstance() const {
    return new (16u) cTalkStateBoxGacha;
}

void* cTalkStateBoxGacha::operator new(size_t sz, u32 align) {
    return cTalkStateBoxGacha::getAllocator()->memAlloc(sz, align, cTalkStateBoxGacha::DTI.getID());
}

nTalk::TALK_STATE cTalkStateBoxGacha::getState() const {
    return nTalk::TALK_STATE_BOX_GACHA;
}

void cTalkStateBoxGacha::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateBoxGacha::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateBoxGacha::update() {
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

cTalkStateBoxGacha::cTalkStateBoxGacha() {
    mIsInit = false;
}

cTalkStateBoxGacha::~cTalkStateBoxGacha() {
}

void cTalkStateBoxGacha::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStateBoxGacha::getDTI() const {
    return cTalkStateBoxGacha::DTI;
}

