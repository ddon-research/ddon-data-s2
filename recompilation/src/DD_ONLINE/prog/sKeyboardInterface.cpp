// Reconstructed from the game's DWARF debug information.
#include <new>
#include <libsysmodule.h>
#include <string.h>
#include <system_error>
#include "sKeyboardInterface.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cInputTextKeyboardHook.h"
#include "../../XFramework/cSystem.h"
#include "../../generated/shared/ime_dialog.h"
#include "../../generated/shared/ime_types.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nInputText.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../generated/shared/nUnicode.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sInputText.h"
#include "../../XFramework/sKeyboard.h"
#include "sKeyboardExt.h"
#include "../../XFramework/sUserManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern "C" int sceImeDialogTerm();

const MtDTI& sKeyboardInterface::getDTI() const {
    return sKeyboardInterface::DTI;
}

void* sKeyboardInterface::operator new(size_t sz, u32 align) {
    return sKeyboardInterface::getAllocator()->memAlloc(sz, align, sKeyboardInterface::DTI.getID());
}

sKeyboardInterface::sKeyboardInterface() {
    sKeyboardInterface::mpInstance = this;
    this->sKeyboardInterface::init();
    mKeyStateClearNum = 6;
}

sKeyboardInterface::~sKeyboardInterface() {
}

void sKeyboardInterface::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
}

__attribute__((weak)) void sKeyboardInterface::init() {
    mMode = MODE_IDLE;
    mRequest = REQ_NONE;
    mIsOpenByPad = false;
    memset(static_cast<void*>(&mKeyboardType), 0, 12292ul);
    mMaxCharacterCount = 1;
    memset(static_cast<void*>(&mOutputText_utf8[0]), 0, 6148ul);
    sceSysmoduleLoadModule(static_cast<uint16_t>(150));
    mDialogParam.reserved[8] = 0;
    mDialogParam.reserved[9] = 0;
    mDialogParam.reserved[10] = 0;
    mDialogParam.reserved[11] = 0;
    mDialogParam.reserved[12] = 0;
    mDialogParam.reserved[13] = 0;
    mDialogParam.reserved[14] = 0;
    mDialogParam.reserved[15] = 0;
    mDialogParam.reserved[0] = 0;
    mDialogParam.reserved[1] = 0;
    mDialogParam.reserved[2] = 0;
    mDialogParam.reserved[3] = 0;
    mDialogParam.reserved[4] = 0;
    mDialogParam.reserved[5] = 0;
    mDialogParam.reserved[6] = 0;
    mDialogParam.reserved[7] = 0;
    mDialogParam.title = nullptr;
    mDialogParam.placeholder = nullptr;
    mDialogParam.horizontalAlignment = SCE_IME_HALIGN_LEFT;
    mDialogParam.verticalAlignment = SCE_IME_VALIGN_TOP;
    mDialogParam.posx = 0.0f;
    mDialogParam.posy = 0.0f;
    mDialogParam.inputTextBuffer = nullptr;
    mDialogParam.option = 0;
    mDialogParam.maxTextLength = 0;
    mDialogParam.filter = nullptr;
    mDialogParam.enterLabel = SCE_IME_ENTER_LABEL_DEFAULT;
    mDialogParam.inputMethod = SCE_IME_INPUT_METHOD_DEFAULT;
    mDialogParam.supportedLanguages = 0;
    mDialogParam.userId = 0;
    mDialogParam.type = SCE_IME_TYPE_DEFAULT;
    mDialogParam.userId = -1;
    mDialogParam.userId = sUserManager::getInstance()->getInitialUserId();
    mDialogParam.option = 0;
    mDialogParam.supportedLanguages = 0;
    mDialogParam.type = SCE_IME_TYPE_BASIC_LATIN;
    mDialogParam.inputTextBuffer = &mResultText[0];
    mDialogParam.title = &mTitleText[0];
    mDialogParam.placeholder = nullptr;
    mDialogParam.maxTextLength = 1;
    mDialogParam.horizontalAlignment = SCE_IME_HALIGN_CENTER;
    mDialogParam.verticalAlignment = SCE_IME_VALIGN_BOTTOM;
    memset(static_cast<void*>(&mParamExtended), 0, 136ul);
    mParamExtended.option = 1024;
    mParamExtended.extKeyboardFilter = &::sKeyboardInterface::KeyboardFilter;
    mDialogParam.posx = 960.0f;
    mDialogParam.posy = 1000.0f;
    mOptionReq = 0;
    mKeyboardHook = nullptr;
    mKeyboardHookReq = nullptr;
    mResult = RESULT_NONE;
    mOption = 0;
}

__attribute__((weak)) void sKeyboardInterface::move() {
    DDON_STUB("sKeyboardInterface::move")
    /* stub */
}

void sKeyboardInterface::reset() {
}

bool sKeyboardInterface::requestOpen(u32 option, cInputTextKeyboardHook* keyboardHook) {
    if (mMode != MODE_IDLE) {
        return false;
    } else {
        mRequest = REQ_OPEN_TO_KEYBOARD;
        mOptionReq = option;
        mKeyboardHookReq = keyboardHook;
        return true;
    }
}

bool sKeyboardInterface::requestOpenPad(u32 option, cInputTextKeyboardHook* keyboardHook) {
    if (mMode != MODE_IDLE) {
        return false;
    } else {
        mRequest = REQ_OPEN_TO_PAD;
        mOptionReq = option;
        mKeyboardHookReq = keyboardHook;
        return true;
    }
}

bool sKeyboardInterface::requestClose(bool isCancel) {
    // Approximate from the ELF
    if (static_cast<unsigned int>(mMode - 2) <= 1) {
        return false;
    } else {
        if (mMode == MODE_IDLE) {
            if (static_cast<unsigned int>(mRequest - 1) <= 1) {
                mRequest = REQ_NONE;
            }
            return false;
        } else {
            if (static_cast<unsigned int>(mRequest - 3) > 1) {
                mRequest = static_cast<REQUEST>(isCancel + 3);
            }
            return true;
        }
    }
}

void sKeyboardInterface::setKeyboardSetting(sKeyboardInterface::KEYBOARD_TYPE keyboardType, MT_CTSTR titleText, MT_CTSTR defaultText, s32 maxCharacterCount) {
    mKeyboardType = keyboardType;
    nUnicode::ConvertUtf8toUcs16(&mTitleText[0], titleText, (static_cast<unsigned int>(maxCharacterCount) <= 1023) ? static_cast<unsigned int>(maxCharacterCount) : 1023u);
    nUnicode::ConvertUtf8toUcs16(&mDefaultText[0], defaultText, (static_cast<unsigned int>(maxCharacterCount) <= 1023) ? static_cast<unsigned int>(maxCharacterCount) : 1023u);
    mMaxCharacterCount = (static_cast<unsigned int>(maxCharacterCount) <= 1023) ? static_cast<unsigned int>(maxCharacterCount) : 1023u;
}

bool sKeyboardInterface::isBusy() const {
    return (mMode != MODE_IDLE) || (mRequest != REQ_NONE);
}

bool sKeyboardInterface::isRunning() const {
    return mMode == MODE_RUNNING;
}

bool sKeyboardInterface::isClosing() const {
    return ((static_cast<unsigned int>(mMode) & 0xFFFFFFFEu) == 2) || (static_cast<unsigned int>(mRequest - 3) <= 1);
}

bool sKeyboardInterface::isSoftwareKeyboard() const {
    return mIsOpenByPad;
}

__attribute__((weak)) bool sKeyboardInterface::open() {
    DDON_STUB("sKeyboardInterface::open")
    return {};
}

void sKeyboardInterface::close(bool isCancel) {
    if (mIsOpenByPad) {
        mOutputTextLength = nUnicode::ConvertUcs16toUtf8(&mOutputText_utf8[0], !isCancel ? (&mResultText[0]) : (&mDefaultText[0]), mMaxCharacterCount);
        sceImeDialogTerm();
        mIsOpenByPad = false;
    } else {
        if (sInputText::GetInstance() != nullptr) {
            sInputText::GetInstance()->endInput();
        } else {
            mOutputText_utf8[0] = 0;
            mOutputTextLength = 0;
        }
    }
    if (sGUI::getInstance() != nullptr) {
        static_cast<sGUIExt*>(sGUI::getInstance())->setInputState(false);
    }
    sKeyboard::getInstance()->mActive = true;
    sKeyboard::getInstance()->clearKeyState();
    static_cast<sKeyboardExt*>(sKeyboard::getInstance())->setKeyStateClearNum(mKeyStateClearNum);
    mResult = static_cast<RESULT>(isCancel + 1);
    mOption = 0;
    mKeyboardHook = nullptr;
}

__attribute__((weak)) int sKeyboardInterface::KeyboardFilter(const SceImeKeycode* srcKeycode, uint16_t* outKeycode, uint32_t* outStatus, void* reserved) {
    DDON_STUB("sKeyboardInterface::KeyboardFilter")
    return {};
}

inline sKeyboardInterface::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sKeyboardInterface::MyDTI sKeyboardInterface::DTI("sKeyboardInterface", &::cSystem::DTI, 18744ul, 0u, 0u);

sKeyboardInterface* sKeyboardInterface::mpInstance;

MtObject* sKeyboardInterface::MyDTI::newInstance() const {
    return new (16u) sKeyboardInterface;
}

