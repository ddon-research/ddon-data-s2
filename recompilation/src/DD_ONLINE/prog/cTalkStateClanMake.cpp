// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateClanMake.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cGUIClanExecutor.h"
#include "cTalkState.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkStateClanMake::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateClanMake::MyDTI cTalkStateClanMake::DTI("cTalkStateClanMake", &::cTalkState::DTI, 24ul, 0u, 0u);

MtObject* cTalkStateClanMake::MyDTI::newInstance() const {
    return new (16u) cTalkStateClanMake;
}

void* cTalkStateClanMake::operator new(size_t sz, u32 align) {
    return cTalkStateClanMake::getAllocator()->memAlloc(sz, align, cTalkStateClanMake::DTI.getID());
}

nTalk::TALK_STATE cTalkStateClanMake::getState() const {
    return nTalk::TALK_STATE_CLAN_MAKE;
}

void cTalkStateClanMake::initialize() {
    this->cTalkState::initialize();
    static_cast<sGUIExt*>(sGUI::getInstance())->finishNpcWindow();
}

void cTalkStateClanMake::finalize() {
    this->cTalkState::finalize();
    if (mpGUIClanExecutor == nullptr) {
        return;
    }
    delete mpGUIClanExecutor;
    mpGUIClanExecutor = nullptr;
}

void cTalkStateClanMake::update() {
    this->cTalkState::update();
    u8 t0 = getRno0();
    if (t0 != 2) {
        if (t0 == 1) {
            if (mpGUIClanExecutor != nullptr) {
                mpGUIClanExecutor->update();
                if (mpGUIClanExecutor->isEnd()) {
                    setRno0(static_cast<u8>(2), static_cast<u8>(0));
                }
            } else {
                setRno0(static_cast<u8>(2), static_cast<u8>(0));
            }
        } else {
            if (t0 == 0) {
                if (mpGUIClanExecutor != nullptr) {
                    delete mpGUIClanExecutor;
                    mpGUIClanExecutor = nullptr;
                    cGUIClanExecutor* t2 = new (16u) cGUIClanExecutor;
                    if ((mpGUIClanExecutor = t2) != nullptr) {
                        t2->start(0u);
                    }
                    setRno0(static_cast<u8>(1), static_cast<u8>(0));
                } else {
                    cGUIClanExecutor* t2 = new (16u) cGUIClanExecutor;
                    if ((mpGUIClanExecutor = t2) != nullptr) {
                        t2->start(0u);
                    }
                    setRno0(static_cast<u8>(1), static_cast<u8>(0));
                }
            }
        }
    } else {
        if (mpGUIClanExecutor != nullptr) {
            delete mpGUIClanExecutor;
            mpGUIClanExecutor = nullptr;
        }
        talkEnd();
    }
}

void cTalkStateClanMake::updateUnitPtr() {
    if (mpGUIClanExecutor == nullptr) {
        return;
    }
    mpGUIClanExecutor->updateUnitPtr();
}

cTalkStateClanMake::cTalkStateClanMake() {
    mpGUIClanExecutor = nullptr;
}

cTalkStateClanMake::~cTalkStateClanMake() {
    if (mpGUIClanExecutor == nullptr) {
        return;
    }
    delete mpGUIClanExecutor;
    mpGUIClanExecutor = nullptr;
}

void cTalkStateClanMake::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStateClanMake::getDTI() const {
    return cTalkStateClanMake::DTI;
}

