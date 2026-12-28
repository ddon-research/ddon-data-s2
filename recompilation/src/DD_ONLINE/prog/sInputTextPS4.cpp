// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "sInputTextPS4.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nInputText.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sIME.h"
#include "sIMEPS4.h"
#include "sInputText.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sInputTextPS4::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sInputTextPS4::MyDTI sInputTextPS4::DTI("sInputTextPS4", &::sInputText::DTI, 65200ul, 0u, 0u);

MtObject* sInputTextPS4::MyDTI::newInstance() const {
    return new (16u) sInputTextPS4;
}

void* sInputTextPS4::operator new(size_t sz, u32 align) {
    return sInputTextPS4::getAllocator()->memAlloc(sz, align, sInputTextPS4::DTI.getID());
}

sInputTextPS4::sInputTextPS4() {
    sInputText::mpInstance = static_cast<sInputText*>(this);
}

sInputTextPS4::~sInputTextPS4() {
}

void sInputTextPS4::createProperty(MtPropertyList& s) {
    this->sInputText::createProperty(s);
}

MtUI* sInputTextPS4::createUI(MtProperty& prop) {
    return this->sInputText::createUI(prop);
}

void sInputTextPS4::move() {
    if (mContext.mState != STATE_NONE) {
        if (sIME::getInstance()->isActive()) {
            updateImeInput();
        }
        updateCaret();
        mContextBackup.copy(mContext);
        MtRectF rect = static_cast<sGUIExt*>(sGUI::getInstance())->applyInputTextContext(mContextBackup);
        if (isCandidateEnable()) {
            const bool is_char_input = static_cast<sGUIExt*>(sGUI::getInstance())->isChatInput();
            if (is_char_input) {
                rect = static_cast<sGUIExt*>(sGUI::getInstance())->getChatFormSize();
            }
            static_cast<sGUIExt*>(sGUI::getInstance())->applyCandidateList(mContextBackup.mCandidateList, rect, is_char_input);
        }
    }
}

void sInputTextPS4::updateImeInput() {
    const nIME::InputEvent& input_event = sIME::getInstance()->getInputEvent();
    const nIME::INPUT_EVENT_ID input_event_id = input_event.getId();
    if (input_event_id == nIME::INPUT_EVENT_ID_CONFIRMED) {
        mContext.mInputString.insert(sIME::getInstance()->getConfirmString());
        mContext.mInputString.cut(mCharCountMax);
        sIME::getInstance()->clearConfirmString();
        mContext.clearComp();
        processKeyEnter();
    } else if (input_event_id == nIME::INPUT_EVENT_ID_PUSHED_ESCAPE) {
        processKeyEscape();
    } else {
        if (input_event_id == nIME::INPUT_EVENT_ID_PUSHED_IME_OFF) {
            mContext.mIsImeOn = false;
            setState(STATE_COMPOSITION, false);
        } else if (input_event_id == nIME::INPUT_EVENT_ID_PUSHED_IME_ON) {
            mContext.mIsImeOn = true;
            setState(STATE_COMPOSITION, true);
        }
        if (input_event.isMoveCaret()) {
            resetCaret();
        }
        mContext.mConvertInfo.mString.copy(sIME::getInstance()->getInputString());
        mContext.mConvertInfo.mInputInfo = static_cast<const nIMEPS4::InputInfo&>(sIME::getInstance()->refInputInfo());
    }
    nIMEPS4::CandidateDispInfo& candidate_disp_info_ps4 = mContext.mCandidateList.mCandidateDispInfo;
    const nIME::CandidateDispInfo& candidate_disp_info = sIME::getInstance()->refCandidateDispInfo();
    const u32 candidate_list_num = candidate_disp_info.getListNum();
    const bool is_disp_candidate = candidate_list_num != 0;
    if (is_disp_candidate) {
        candidate_disp_info_ps4 = static_cast<const nIMEPS4::CandidateDispInfo&>(candidate_disp_info);
    } else {
        candidate_disp_info_ps4.clear();
    }
    setState(STATE_CANDIDATE, is_disp_candidate);
}

bool sInputTextPS4::startInput(MT_CWSTR initText, u32 maxCharacterCount, sInputText::MODE mode, bool isImeOn, bool isPassword, cInputTextKeyboardHook* keyboardHook) {
    if (sIME::getInstance()->start(initText, keyboardHook)) {
        if (this->sInputText::startInput(static_cast<MT_CWSTR>(nullptr), maxCharacterCount, mode, true, isPassword, keyboardHook)) {
            mContext.mIsImeAvailable = true;
            mContext.mIsImeOn = true;
            mContext.mState = mContext.mState | 8u;
            return true;
        }
    }
    return false;
}

void sInputTextPS4::endInput() {
    if (sIME::getInstance()->isActive()) {
        sIME::getInstance()->end();
    }
    this->sInputText::endInput();
}

void sInputTextPS4::completeComposition() {
    if (sIME::getInstance()->isActive()) {
        sIME::getInstance()->confirm();
        mContext.mInputString.insert(sIME::getInstance()->getConfirmString());
        mContext.mInputString.cut(mCharCountMax);
        sIME::getInstance()->end();
    }
    mContext.clearComp();
    mContext.mState = (mContext.mState & 0xFFFFFFF5u) | 2u;
}

void sInputTextPS4::cancelComposition() {
    if (sIME::getInstance()->isActive()) {
        sIME::getInstance()->cancel();
        sIME::getInstance()->end();
    }
    mContext.clearComp();
    mContext.mState = (mContext.mState & 0xFFFFFFF3u) | 4u;
}

const MtDTI& sInputTextPS4::getDTI() const {
    return sInputTextPS4::DTI;
}

