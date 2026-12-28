// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIServerUIDialog.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/ServerUI.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sUnit.h"
#include "uGUIBase.h"
#include "uGUIServerUIBase.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIServerUIDialog::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIServerUIDialog::MyDTI uGUIServerUIDialog::DTI("uGUIServerUIDialog", &::uGUIServerUIBase::DTI, 2416ul, 0u, 0u);

MtObject* uGUIServerUIDialog::MyDTI::newInstance() const {
    return new(16) uGUIServerUIDialog(0);
}

void* uGUIServerUIDialog::operator new(size_t sz, u32 align) {
    return uGUIServerUIDialog::getAllocator()->memAlloc(sz, align, uGUIServerUIDialog::DTI.getID());
}

uGUIServerUIDialog::uGUIServerUIDialog(u32 mode) : uGUIServerUIBase(0u, false) {
    mMode = mode;
    mCancelPos = -1;
    mpDialog = nullptr;
    mBaseF = mBaseF | 80u;
    mEndType = 1;
}

uGUIServerUIDialog::~uGUIServerUIDialog() {
    if (mpDialog != nullptr) {
        mpDialog->mEndType = 0;
        mpDialog->end();
    }
    mpDialog = nullptr;
}

bool uGUIServerUIDialog::loadResource() {
    return true;
}

void uGUIServerUIDialog::setup() {
    if (!setupBase()) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(12u), true);
    setPlay(true);
    initDialog();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIServerUIDialog::updateInit);
}

void uGUIServerUIDialog::initDialog() {
    u32 errType = uGUISystemMsg::ERRTYPE_NONE;
    switch (mArgNum1) {
    case 1:
        errType = uGUISystemMsg::ERRTYPE_WARNING;
        break;
    case 2:
        errType = uGUISystemMsg::ERRTYPE_ERROR;
        break;
    default:
        break;
    }
    
    mpDialog = new (16u) uGUISystemMsg(errType, 0, false);
    if (mpDialog == nullptr) {
        end();
        setNextFunc(&uGUIServerUIDialog::updateExit);
        return;
    }
    
    mpDialog->setExitFunc(uGUISystemMsg::EXIT_FUNC_STOP);
    
    s32 def = 0;
    s32 can = -1;
    switch (mMode) {
    case MODE_DEFAULT:
        mpDialog->setMode(uGUISystemMsg::MODE_DEFAULT);
        mpDialog->setText(mTitleJP, -1);
        for (u32 i = 0; i < mElementList.length(); i++) {
            mpDialog->addPageInfo(mElementList[i]->m_wstrText1);
        }
        break;
    case MODE_SELECT:
        mpDialog->setMode(uGUISystemMsg::MODE_YON);
        if (mElementList.length() < 2) {
            end();
            setNextFunc(&uGUIServerUIDialog::updateExit);
            return;
        }
        mpDialog->setText(mTitleJP, -1);
        for (u32 i = 0; i < 2; i++) {
            mpDialog->addChoiceInfo(mElementList[i]->m_wstrText1, 0, nHuman::JOB_ID_NONE, -1, true);
            if (mElementList[i]->m_unArgNum1 != 0) {
                def = i;
            }
            if (mElementList[i]->m_unArgNum2 != 0) {
                can = i;
            }
        }
        mpDialog->setDefaultChoicePos(def, -1);
        mpDialog->setCancelChoicePos(can, -1);
        break;
    case MODE_LIST:
        mpDialog->setMode(uGUISystemMsg::MODE_LIST);
        if (mElementList.length() == 0) {
            end();
            setNextFunc(&uGUIServerUIDialog::updateExit);
            return;
        }
        mpDialog->setText(mTitleJP, -1);
        for (u32 i = 0; i < mElementList.length(); i++) {
            mpDialog->addChoiceInfo(mElementList[i]->m_wstrText1, 0, nHuman::JOB_ID_NONE, -1, true);
            if (mElementList[i]->m_unArgNum1 != 0) {
                def = i;
            }
            if (mElementList[i]->m_unArgNum2 != 0) {
                can = i;
            }
        }
        mpDialog->setDefaultChoicePos(def, -1);
        mpDialog->setCancelChoicePos(can, -1);
        break;
    default:
        break;
    }
    
    mCancelPos = can;
    sUnit::getInstance()->addBottom(
        static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())),
        mpDialog,
        getUnitGroup());
    mpDialog->setBasePointerPriority(getNextBasePointerPriority(), 0);
}

void uGUIServerUIDialog::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIServerUIDialog::updateWait);
}

void uGUIServerUIDialog::kill() {
    this->uGUIBase::kill();
}

void uGUIServerUIDialog::updateWait() {
    if (mpDialog == nullptr) {
        end();
        setNextFunc(&uGUIServerUIDialog::updateExit);
        return;
    }
    if (!mpDialog->isStop()) {
        return;
    }
    bool result = false;
    if (mpDialog->getChoicePos(-1) == mCancelPos) {
        result = requestCommand(3, 0, 0);
    } else {
        result = requestCommand(2, mpDialog->getChoicePos(-1), 0);
    }
    if (!result) {
        end();
    }
    setNextFunc(&uGUIServerUIDialog::updateExit);
}

void uGUIServerUIDialog::updateExit() {
    if (!isEnableServerUI()) {
        return;
    }
    mpDialog->restart();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIServerUIDialog::updateWait);
}

const MtDTI& uGUIServerUIDialog::getDTI() const {
    return uGUIServerUIDialog::DTI;
}

