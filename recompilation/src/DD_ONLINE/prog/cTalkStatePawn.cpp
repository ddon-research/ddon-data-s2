// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStatePawn.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cTalkState.h"
#include "cpTalk.h"
#include "cpTalkPawn.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sPlayerManager.h"
#include "sTalkManager.h"
#include "uDDOModel.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

bool isEndPawnTalkWithPl(uDDOModel& pawn, uDDOModel& player);

inline cTalkStatePawn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStatePawn::MyDTI cTalkStatePawn::DTI("cTalkStatePawn", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStatePawn::MyDTI::newInstance() const {
    return new (16u) cTalkStatePawn;
}

void* cTalkStatePawn::operator new(size_t sz, u32 align) {
    return cTalkStatePawn::getAllocator()->memAlloc(sz, align, cTalkStatePawn::DTI.getID());
}

nTalk::TALK_STATE cTalkStatePawn::getState() const {
    return nTalk::TALK_STATE_PAWN;
}

void cTalkStatePawn::initialize() {
    this->cTalkState::initialize();
}

void cTalkStatePawn::finalize() {
    this->cTalkState::finalize();
}

void cTalkStatePawn::update() {
    this->cTalkState::update();
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp != nullptr) {
        uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
        if (pPl != nullptr) {
            if (sTalkManager::getInstance()->getTalkTarget() != nullptr) {
                if (!isEndPawnTalkWithPl(*sTalkManager::getInstance()->getTalkTarget(), *pPl)) {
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
                        talkEnd();
                    }
                } else {
                    talkEnd();
                }
            } else {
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
                    talkEnd();
                }
            }
        } else {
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
                talkEnd();
            }
        }
    } else {
        talkEnd();
    }
}

void cTalkStatePawn::routineCreate() {
    cpTalkPawn* pTalkCp = static_cast<cpTalkPawn*>(sTalkManager::getInstance()->getTalkComponent());
    if (pTalkCp != nullptr) {
        cTalkMsgData& t0 = pTalkCp->getTalkMsgData();
        static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
        static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowInfo(pTalkCp->mName.ptr(), pTalkCp->getSex(), 0u, false);
        sTalkManager::getInstance()->setNpcWindowText(t0);
        setRno0(static_cast<u8>(1), static_cast<u8>(0));
    } else {
        talkEnd();
    }
}

cTalkStatePawn::cTalkStatePawn() {
}

cTalkStatePawn::~cTalkStatePawn() {
}

void cTalkStatePawn::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStatePawn::getDTI() const {
    return cTalkStatePawn::DTI;
}

