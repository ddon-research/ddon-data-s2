// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateSpecial.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cTalkMsgData.h"
#include "cTalkState.h"
#include "cpTalk.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sQuestManagerExt.h"
#include "sTalkManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cTalkStateSpecial::getDTI() const {
    return cTalkStateSpecial::DTI;
}

void* cTalkStateSpecial::operator new(size_t sz, u32 align) {
    return cTalkStateSpecial::getAllocator()->memAlloc(sz, align, cTalkStateSpecial::DTI.getID());
}

nTalk::TALK_STATE cTalkStateSpecial::getState() const {
    return nTalk::TALK_STATE_SPECIAL;
}

void cTalkStateSpecial::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateSpecial::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateSpecial::update() {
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
        (sQuestManagerExt::mpInstance)->sQuestManagerExt::notifyEndTalkSpecial();
        talkEnd();
    }
}

void cTalkStateSpecial::routineCreate() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp != nullptr) {
        static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
        sGUI* t0 = sGUI::getInstance();
        MtString::STRING* t1 = pTalkCp->mName.value;
        static_cast<sGUIExt*>(t0)->setNpcWindowInfo(pTalkCp->mName.ptr(), sTalkManager::getInstance()->getNpcSex(), 0u, false);
        cTalkMsgData& MsgData = pTalkCp->getTalkMsgData();
        MsgData.setDispGrpNoFromGrpType(3u, true, true);
        sTalkManager::getInstance()->setNpcWindowText(MsgData);
        setRno0(static_cast<u8>(1), static_cast<u8>(0));
    } else {
        talkEnd();
    }
}

cTalkStateSpecial::cTalkStateSpecial() {
}

cTalkStateSpecial::~cTalkStateSpecial() {
}

void cTalkStateSpecial::createProperty(MtPropertyList& s) {
}

inline cTalkStateSpecial::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateSpecial::MyDTI cTalkStateSpecial::DTI("cTalkStateSpecial", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStateSpecial::MyDTI::newInstance() const {
    return new (16u) cTalkStateSpecial;
}

