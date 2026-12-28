// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateBazaar.h"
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

inline cTalkStateBazaar::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateBazaar::MyDTI cTalkStateBazaar::DTI("cTalkStateBazaar", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStateBazaar::MyDTI::newInstance() const {
    return new (16u) cTalkStateBazaar;
}

void* cTalkStateBazaar::operator new(size_t sz, u32 align) {
    return cTalkStateBazaar::getAllocator()->memAlloc(sz, align, cTalkStateBazaar::DTI.getID());
}

nTalk::TALK_STATE cTalkStateBazaar::getState() const {
    return nTalk::TALK_STATE_BAZAAR;
}

void cTalkStateBazaar::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateBazaar::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateBazaar::update() {
    this->cTalkState::update();
    u8 t0 = getRno0();
    if (t0 != 2) {
        if (t0 == 1) {
            if (((sMenu::mpInstance)->mMenuBazaarMenu.cMenuBazaarMenu::moveBazaarMenu() & -2) == 2) {
                setRno0(static_cast<u8>(2), static_cast<u8>(0));
            }
        } else {
            if (t0 == 0) {
                (sMenu::mpInstance)->mMenuBazaarMenu.cMenuBazaarMenu::initBazaarMenu();
                static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::BAZAAR, sGUIExt::SHOPTITLE_TYPE::GOLD);
                setRno0(static_cast<u8>(1), static_cast<u8>(0));
            }
        }
    } else {
        static_cast<sGUIExt*>(sGUI::mpInstance)->deleteShopTitle();
        talkEnd();
    }
}

cTalkStateBazaar::cTalkStateBazaar() {
}

cTalkStateBazaar::~cTalkStateBazaar() {
}

void cTalkStateBazaar::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStateBazaar::getDTI() const {
    return cTalkStateBazaar::DTI;
}

