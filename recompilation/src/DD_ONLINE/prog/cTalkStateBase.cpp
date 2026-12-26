// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateBase.h"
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
#include "sNpcManager.h"
#include "sTalkManager.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cTalkStateBase::getDTI() const {
    return cTalkStateBase::DTI;
}

void* cTalkStateBase::operator new(size_t sz, u32 align) {
    return cTalkStateBase::getAllocator()->memAlloc(sz, align, cTalkStateBase::DTI.getID());
}

nTalk::TALK_STATE cTalkStateBase::getState() const {
    return nTalk::TALK_STATE_BASE;
}

void cTalkStateBase::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateBase::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateBase::update() {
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
        talkEnd();
    }
}

void cTalkStateBase::routineCreate() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp == nullptr) {
        talkEnd();
        return;
    }
    cTalkMsgData* pMsgData = sNpcManager::getInstance()->getPawnTalkMsgData(sTalkManager::getInstance()->getTalkTarget());
    if (pMsgData == nullptr) {
        pMsgData = &pTalkCp->getTalkMsgData();
    }
    s32 situationIdx = pTalkCp->getSituationTalkIdx();
    u32 msgGrpType = 0;
    uControl* pCtrl = sTalkManager::getInstance()->getTalkTarget()->getCtrl();
    if (pCtrl != nullptr && pCtrl->getCtrlType() == 16) {
        switch (static_cast<uControlNpc*>(pCtrl)->getUnitType()) {
            case 6:
                msgGrpType = 25;
                break;
            case 10:
                msgGrpType = 26;
                break;
            case 11:
            case 12:
            case 13:
                msgGrpType = 29;
                break;
            default:
                break;
        }
    }
    if (situationIdx != -1 && !pTalkCp->isTalkedSituationTalk()) {
        pMsgData->setDispGrpSerialNo(situationIdx);
        pTalkCp->onTalkedSituationTalk();
    } else {
        pMsgData->setDispGrpNoFromGrpType(msgGrpType, true, true);
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
    static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowInfo(pTalkCp->getName(), sTalkManager::getInstance()->getNpcSex(), 0, false);
    sTalkManager::getInstance()->setNpcWindowText(*pMsgData);
    setRno0(1, 0);
}

cTalkStateBase::cTalkStateBase() {
}

cTalkStateBase::~cTalkStateBase() {
}

void cTalkStateBase::createProperty(MtPropertyList& s) {
}

inline cTalkStateBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateBase::MyDTI cTalkStateBase::DTI("cTalkStateBase", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStateBase::MyDTI::newInstance() const {
    return new (16u) cTalkStateBase;
}

