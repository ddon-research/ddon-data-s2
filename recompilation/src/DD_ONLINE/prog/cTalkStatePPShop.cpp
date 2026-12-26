// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStatePPShop.h"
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
#include "uGUIPPShop.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cTalkStatePPShop::getDTI() const {
    return cTalkStatePPShop::DTI;
}

void* cTalkStatePPShop::operator new(size_t sz, u32 align) {
    return cTalkStatePPShop::getAllocator()->memAlloc(sz, align, cTalkStatePPShop::DTI.getID());
}

nTalk::TALK_STATE cTalkStatePPShop::getState() const {
    return nTalk::TALK_STATE_BASE;
}

void cTalkStatePPShop::initialize() {
    this->cTalkState::initialize();
}

void cTalkStatePPShop::finalize() {
    this->cTalkState::finalize();
}

void cTalkStatePPShop::update() {
    this->cTalkState::update();
    u8 t0 = getRno0();
    if (t0 != 2) {
        if (t0 == 1) {
            if ((sTalkManager::mpInstance)->sTalkManager::isEndGUISingleton()) {
                setRno0(static_cast<u8>(2), static_cast<u8>(0));
            }
        } else {
            if (t0 == 0) {
                (sTalkManager::mpInstance)->sTalkManager::createGUISingleton(static_cast<const MtDTI*>(&uGUIPPShop::DTI));
                static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::PLAYPOINT, sGUIExt::SHOPTITLE_TYPE::NODISP);
                setRno0(static_cast<u8>(1), static_cast<u8>(0));
            }
        }
    } else {
        (sTalkManager::mpInstance)->sTalkManager::deleteGUISingleton();
        static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
        talkEnd();
    }
}

cTalkStatePPShop::cTalkStatePPShop() {
}

cTalkStatePPShop::~cTalkStatePPShop() {
}

void cTalkStatePPShop::createProperty(MtPropertyList& s) {
}

inline cTalkStatePPShop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStatePPShop::MyDTI cTalkStatePPShop::DTI("cTalkStatePPShop", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStatePPShop::MyDTI::newInstance() const {
    return new (16u) cTalkStatePPShop;
}

