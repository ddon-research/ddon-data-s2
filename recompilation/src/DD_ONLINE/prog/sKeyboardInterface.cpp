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

extern "C" int sceImeDialogInit(const SceImeDialogParam*, const SceImeParamExtended*);
extern "C" int sceImeDialogTerm();

inline sKeyboardInterface::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sKeyboardInterface::MyDTI sKeyboardInterface::DTI("sKeyboardInterface", &::cSystem::DTI, 18744ul, 0u, 0u);

sKeyboardInterface* sKeyboardInterface::mpInstance;

MtObject* sKeyboardInterface::MyDTI::newInstance() const {
    return new (16u) sKeyboardInterface;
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

int sKeyboardInterface::KeyboardFilter(const SceImeKeycode* srcKeycode, uint16_t* outKeycode, uint32_t* outStatus, void* reserved) {
    int result;
    sKeyboardInterface *const instance = sKeyboardInterface::getInstance();
    if (instance) {
        result = cInputTextKeyboardHook::OnKeyEvent(instance->mKeyboardHook, srcKeycode, outKeycode, outStatus) ? 0 : -1;
    } else {
        result = -1;
    }
    return result;
}

void sKeyboardInterface::reset() {
}

__attribute__((weak)) void sKeyboardInterface::move() {
    DDON_STUB("sKeyboardInterface::move")
    /* stub */
}

bool sKeyboardInterface::open() {
    bool is_open = false;
    sKeyboard::getInstance()->clearKeyState();
    if (mIsOpenByPad) {
        static const SceImeType sce_ime_types[] = {
            SCE_IME_TYPE_NUMBER,
            SCE_IME_TYPE_BASIC_LATIN,
            SCE_IME_TYPE_DEFAULT,
        };
        SceImeType sce_ime_type = (mKeyboardType >= 0 && mKeyboardType < sizeof(sce_ime_types) / sizeof(sce_ime_types[0])) ? sce_ime_types[mKeyboardType] : SCE_IME_TYPE_NUMBER;
        uint32_t sce_ime_option = 0x00000002 | 0x00000040;
        if ((mOption & OPTION_PASSWORD) && sce_ime_type == SCE_IME_TYPE_DEFAULT) {
            sce_ime_option |= 0x00000004;
            sce_ime_type = SCE_IME_TYPE_BASIC_LATIN;
        }
        nUnicode::Copy(mResultText, mDefaultText, 0x3ff);
        mDialogParam.type = sce_ime_type;
        mDialogParam.option = sce_ime_option;
        mDialogParam.maxTextLength = mMaxCharacterCount;
        s32 res = ::sceImeDialogInit(&mDialogParam, &mParamExtended);
        is_open = res == 0;
    } else {
        if (sInputText::GetInstance() != nullptr) {
            static const sInputText::MODE input_text_modes[] = {
                sInputText::MODE_NUMBER,
                sInputText::MODE_ASCII,
                sInputText::MODE_JAPANESE,
            };
            const sInputText::MODE input_text_mode = (mKeyboardType >= 0 && mKeyboardType < sizeof(input_text_modes) / sizeof(input_text_modes[0])) ? input_text_modes[mKeyboardType] : sInputText::MODE_NUMBER;
            const bool is_ime_on = input_text_mode == sInputText::MODE_JAPANESE;
            const bool is_password = (mOption & OPTION_PASSWORD) != 0;
            is_open = sInputText::GetInstance()->startInput(mDefaultText, mMaxCharacterCount, input_text_mode, is_ime_on, is_password, mKeyboardHook);
        }
    }
    if (is_open) {
        if (sGUI::getInstance() != nullptr) {
            static_cast<sGUIExt*>(sGUI::getInstance())->setInputState(true);
        }
        sKeyboard::getInstance()->setActive(false);
        sKeyboard::getInstance()->clearKeyState();
        mResult = RESULT_NONE;
        return true;
    }
    mResult = RESULT_CANCEL;
    return false;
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
    bool is_close = false;
    const MODE mode = mMode;
    const REQUEST request = mRequest;
    switch (mode) {
    case MODE_CLOSE:
    case MODE_CANCELED:
        break;
    case MODE_IDLE:
        switch (request) {
        case REQ_OPEN_TO_KEYBOARD:
        case REQ_OPEN_TO_PAD:
            mRequest = REQ_NONE;
            break;
        default:
            break;
        }
        break;
    default:
        switch (request) {
        case REQ_FORCE_CLOSE:
        case REQ_FORCE_CANCEL:
            break;
        default:
            mRequest = isCancel ? REQ_FORCE_CANCEL : REQ_FORCE_CLOSE;
            break;
        }
        is_close = true;
        break;
    }
    return is_close;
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

const MtDTI& sKeyboardInterface::getDTI() const {
    return sKeyboardInterface::DTI;
}

