// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateTraningRoom.h"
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
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cTalkStateTraningRoom::getDTI() const {
    return cTalkStateTraningRoom::DTI;
}

void* cTalkStateTraningRoom::operator new(size_t sz, u32 align) {
    return cTalkStateTraningRoom::getAllocator()->memAlloc(sz, align, cTalkStateTraningRoom::DTI.getID());
}

nTalk::TALK_STATE cTalkStateTraningRoom::getState() const {
    return nTalk::TALK_STATE_BASE;
}

void cTalkStateTraningRoom::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateTraningRoom::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateTraningRoom::update() {
    this->cTalkState::update();
    u8 t0 = getRno0();
    if (t0 != 2) {
        if (t0 == 1) {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                if (mIsInit) {
                    if (((sMenu::mpInstance)->mMenuTraining.cMenuTraining::moveMenuTraining() & -2) == 2) {
                        setRno0(static_cast<u8>(2), static_cast<u8>(0));
                    }
                } else {
                    (sMenu::mpInstance)->mMenuTraining.cMenuTraining::initMenuTraining(18u);
                    mIsInit = true;
                }
            }
        } else {
            if (t0 == 0) {
                setRno0(static_cast<u8>(1), static_cast<u8>(0));
            }
        }
    } else {
        talkEnd();
    }
}

cTalkStateTraningRoom::cTalkStateTraningRoom() {
    mIsInit = false;
}

cTalkStateTraningRoom::~cTalkStateTraningRoom() {
}

void cTalkStateTraningRoom::createProperty(MtPropertyList& s) {
}

inline cTalkStateTraningRoom::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateTraningRoom::MyDTI cTalkStateTraningRoom::DTI("cTalkStateTraningRoom", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStateTraningRoom::MyDTI::newInstance() const {
    return new (16u) cTalkStateTraningRoom;
}

