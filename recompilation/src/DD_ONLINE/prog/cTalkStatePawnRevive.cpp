// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStatePawnRevive.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cMenuBase.h"
#include "cTalkMsgData.h"
#include "cTalkState.h"
#include "cpTalk.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "sNpcManager.h"
#include "sTalkManager.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uNpc.h"
#include "uStageRevivalPawn.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkStatePawnRevive::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStatePawnRevive::MyDTI cTalkStatePawnRevive::DTI("cTalkStatePawnRevive", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStatePawnRevive::MyDTI::newInstance() const {
    return new (16u) cTalkStatePawnRevive;
}

void* cTalkStatePawnRevive::operator new(size_t sz, u32 align) {
    return cTalkStatePawnRevive::getAllocator()->memAlloc(sz, align, cTalkStatePawnRevive::DTI.getID());
}

nTalk::TALK_STATE cTalkStatePawnRevive::getState() const {
    return nTalk::TALK_STATE_PAWN_REVIVE;
}

void cTalkStatePawnRevive::initialize() {
    this->cTalkState::initialize();
}

void cTalkStatePawnRevive::finalize() {
    this->cTalkState::finalize();
}

void cTalkStatePawnRevive::update() {
    this->cTalkState::update();
    switch (getRno0()) {
        case 0:
        {
            routineCreate();
            break;
        }
        case 1:
        {
            routineDisp();
            break;
        }
        case 2:
        {
            routinePay();
            break;
        }
        case 3:
        {
            talkEnd();
            break;
        }
        case 4:
        {
            if (static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->getStageRevivalPawn() != nullptr) {
                if (static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->getStageRevivalPawn()->isReviveFinish()) {
                    talkEnd();
                }
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void cTalkStatePawnRevive::routineCreate() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp != nullptr) {
        sNpcManager* t0 = sNpcManager::getInstance();
        cTalkMsgData* pMsgData = t0->getPawnTalkMsgData(sTalkManager::getInstance()->getTalkTarget());
        if (pMsgData != nullptr) {
            static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
            sGUI* t1 = sGUI::getInstance();
            MtString::STRING* t2 = pTalkCp->mName.value;
            static_cast<sGUIExt*>(t1)->setNpcWindowInfo(pTalkCp->mName.ptr(), sTalkManager::getInstance()->getNpcSex(), 0u, false);
            uStageRevivalPawn* pPawn = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageRevivalPawn();
            if (pPawn != nullptr) {
                u32 t3 = pPawn->mRevivalNpcId.NpcId;
                if (t3 == static_cast<unsigned int>(sTalkManager::getInstance()->getNpcId())) {
                    pMsgData->setDispGrpNoFromGrpType(27u, false, true);
                } else {
                    pMsgData->setDispGrpNoFromGrpType(55u, false, true);
                }
                sTalkManager::getInstance()->setNpcWindowText(*pMsgData);
                setRno0(static_cast<u8>(1), static_cast<u8>(0));
            } else {
                pMsgData->setDispGrpNoFromGrpType(55u, false, true);
                sTalkManager::getInstance()->setNpcWindowText(*pMsgData);
                setRno0(static_cast<u8>(1), static_cast<u8>(0));
            }
        } else {
            talkEnd();
        }
    } else {
        talkEnd();
    }
}

void cTalkStatePawnRevive::routineDisp() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
        return;
    }
    uStageRevivalPawn* pPawn = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageRevivalPawn();
    if (pPawn != nullptr) {
        u32 t0 = pPawn->mRevivalNpcId.NpcId;
        if (t0 == static_cast<unsigned int>(sTalkManager::getInstance()->getNpcId())) {
            pPawn->mReqRevivalNpcId.NpcId = static_cast<u32>(sTalkManager::getInstance()->getNpcId());
            setRno0(static_cast<u8>(4), static_cast<u8>(0));
        } else {
            sMenu::getInstance()->mPawnRevive.initPawnRevive(2);
            setRno0(static_cast<u8>(2), static_cast<u8>(0));
        }
    } else {
        sMenu::getInstance()->mPawnRevive.initPawnRevive(2);
        setRno0(static_cast<u8>(2), static_cast<u8>(0));
    }
}

void cTalkStatePawnRevive::routinePay() {
    uNpc* pNpc = static_cast<uNpc*>(sTalkManager::getInstance()->getTalkTarget());
    if (pNpc != nullptr) {
        s32 retReviveType;
        u32 ret = sMenu::getInstance()->mPawnRevive.movePawnRevive(static_cast<uHuman*>(pNpc), retReviveType);
        if (ret == 3) {
            setRno0(static_cast<u8>(3), static_cast<u8>(0));
        } else {
            if (ret == 1) {
                uStageRevivalPawn* pPawn = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageRevivalPawn();
                if (pPawn != nullptr) {
                    pPawn->mReqRevivalNpcId.NpcId = static_cast<u32>(sTalkManager::getInstance()->getNpcId());
                }
                setRno0(static_cast<u8>(4), static_cast<u8>(0));
            }
        }
    } else {
        talkEnd();
    }
}

cTalkStatePawnRevive::cTalkStatePawnRevive() {
}

cTalkStatePawnRevive::~cTalkStatePawnRevive() {
}

void cTalkStatePawnRevive::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStatePawnRevive::getDTI() const {
    return cTalkStatePawnRevive::DTI;
}

