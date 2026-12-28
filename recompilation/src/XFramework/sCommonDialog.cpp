// Reconstructed from the game's DWARF debug information.
#include <new>
#include <common_dialog.h>
#include <libsysmodule.h>
#include <string.h>
#include "sCommonDialog.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCharSet.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cSystem.h"
#include "../generated/shared/error_dialog.h"
#include "../generated/shared/ime_dialog.h"
#include "../generated/shared/message_dialog.h"
#include "sApp.h"
#include "sUserManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sCommonDialog::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCommonDialog::MyDTI sCommonDialog::DTI("sCommonDialog", &::cSystem::DTI, 4200ul, 0u, 0u);

sCommonDialog* sCommonDialog::mpInstance;

MtObject* sCommonDialog::MyDTI::newInstance() const {
    return new (16u) sCommonDialog;
}

void* sCommonDialog::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sCommonDialog::DTI)->memAlloc(sz, align, sCommonDialog::DTI.mID);
}

sCommonDialog::sCommonDialog() {
    mState = STATE_NONE;
    mListCount = 0;
    memset(mImeStr, 0, sizeof(mImeStr));
    mpIMEWork = nullptr;
    mpMsgOwner = nullptr;
    mMsgCallback = nullptr;
    mpImeOwner = nullptr;
    mImeCallback = nullptr;
    mpInstance = this;
    mDialogType = DIALOG_TYPE_UNKNOWN;
    sceCommonDialogInitialize();
    sceSysmoduleLoadModule(SCE_SYSMODULE_IME_DIALOG);
    sceSysmoduleLoadModule(SCE_SYSMODULE_MESSAGE_DIALOG);
    sceSysmoduleLoadModule(SCE_SYSMODULE_ERROR_DIALOG);
    s32 t1 = sApp::getInstance()->getLanguage();
    if (t1 != -1) {
        mLanguage = convertAppLanguage2CommonDialogLanguage(t1);
    }
    mpMsgDialogList = new (16u) CommonDialogData;
}

sCommonDialog::~sCommonDialog() {
    mpInstance = nullptr;
    sceSysmoduleUnloadModule(SCE_SYSMODULE_IME_DIALOG);
    sceSysmoduleUnloadModule(SCE_SYSMODULE_MESSAGE_DIALOG);
    sceSysmoduleUnloadModule(SCE_SYSMODULE_ERROR_DIALOG);
    clearMsgDialogList();
    if (mpMsgDialogList != nullptr) {
        delete mpMsgDialogList;
        mpMsgDialogList = nullptr;
    }
}

MtUI* sCommonDialog::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sCommonDialog::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mState", reinterpret_cast<s32*>(&mState), 1u, 0u);
}

void sCommonDialog::move() {
    if (mState == STATE_NONE) {
        createMessageDialog();
    }
    updateMessageDialog();
    updateImeDialog();
}

__attribute__((weak)) s32 sCommonDialog::updateMessageDialog() {
    DDON_STUB("sCommonDialog::updateMessageDialog")
    return {};
}

s32 sCommonDialog::updateImeDialog() {
    extern s32 imeDialogGetStatus() __asm__("sceImeDialogGetStatus");
    extern s32 imeDialogGetResult(SceImeDialogResult*) __asm__("sceImeDialogGetResult");
    extern s32 imeDialogTerm() __asm__("sceImeDialogTerm");
    s32 result = 0;
    if (mState != STATE_IME_DIALOG) {
        return result;
    }
    s32 CdStatus = imeDialogGetStatus();
    switch (CdStatus) {
    case 0:
    case 2:
        break;
    case 3: {
        SceImeDialogResult ImeResult;
        memset(&ImeResult, 0, sizeof(ImeResult));
        imeDialogGetResult(&ImeResult);
        if (mpImeOwner != nullptr && mImeCallback != nullptr) {
            MT_CHAR str[2048];
            MtCharset::convertUTF16toUTF8(mImeStr, sizeof(str), str, sizeof(str), false);
            (mpImeOwner->*mImeCallback)(IME_CALLBACK_TYPE_ERROR, str);
        }
        result = imeDialogTerm();
        finishCommonDialog();
        break;
    }
    default:
        result = -1;
        break;
    }
    return result;
}

sCommonDialog::STATE sCommonDialog::getState() const {
    return mState;
}

bool sCommonDialog::createUserMsgDialog(MT_CTSTR message, sCommonDialog::BUTTON_TYPE type, MtObject* owner, sCommonDialog::MSG_DIALOG_CALLBACK callback, u32 prio) {
    if (owner == nullptr || callback == nullptr) {
        return false;
    }
    s32 button_type;
    switch (type) {
    case BUTTON_TYPE_OK:
        button_type = 0;
        break;
    case BUTTON_TYPE_YESNO:
        button_type = 1;
        break;
    case BUTTON_TYPE_NONE:
        button_type = 2;
        break;
    case BUTTON_TYPE_WAIT:
        button_type = 5;
        break;
    case BUTTON_TYPE_WAIT_CANCEL:
        button_type = 6;
        break;
    default:
        return false;
    }
    UserMessageDialogData* pUserMsg = new (16u) UserMessageDialogData;
    pUserMsg->message = static_cast<MT_STR>(MtMemoryAllocator::getAllocator(DTI)->memAlloc(strlen(message), 16));
    memcpy(pUserMsg->message, message, strlen(message));
    pUserMsg->message[strlen(message)] = '\0';
    pUserMsg->type = button_type;
    pUserMsg->owner = owner;
    pUserMsg->callback = callback;
    pUserMsg->prio = prio;
    return addMsgDialogList(pUserMsg);
}

bool sCommonDialog::addMsgDialogList(sCommonDialog::CommonDialogData* data) {
    bool result = false;
    CommonDialogData* pData = mpMsgDialogList;
    for (s32 i = 0; i < MAX_LIST_NUM; i++) {
        if (pData->next == nullptr || data->prio > pData->next->prio) {
            data->next = pData->next;
            pData->next = data;
            mListCount++;
            result = true;
            break;
        }
        pData = pData->next;
    }
    if (mListCount > MAX_LIST_NUM) {
        pData = mpMsgDialogList;
        for (s32 i = 0; i < MAX_LIST_NUM; i++) {
            pData = pData->next;
        }
        CommonDialogData* tmp = pData->next;
        pData->next = nullptr;
        if (tmp->owner != nullptr && tmp->callback != nullptr) {
            (tmp->owner->*tmp->callback)(MSG_DIALOG_RESULT_ABORTED);
        }
        delete tmp;
        mListCount--;
    }
    return result;
}

bool sCommonDialog::createErrorMsgDialog(s32 errorcode) {
    bool res = initErrorMessageDialog(errorcode);
    if (res) {
        mMsgCallback = nullptr;
        mpMsgOwner = nullptr;
    }
    return res;
}

__attribute__((weak)) bool sCommonDialog::createMessageDialog() {
    DDON_STUB("sCommonDialog::createMessageDialog")
    return {};
}

const MtDTI& sCommonDialog::getDTI() const {
    return sCommonDialog::DTI;
}

inline void sCommonDialog::clearMsgDialogList() {
    CommonDialogData* t1 = mpMsgDialogList->next;
    while (t1 != nullptr) {
        CommonDialogData* t2 = t1->next;
        if (t1->owner != nullptr && t1->callback != nullptr) {
            (t1->owner->*t1->callback)(MSG_DIALOG_RESULT_ABORTED);
        }
        delete t1;
        mListCount--;
        t1 = t2;
    }
}

inline sCommonDialog::LANGUAGE sCommonDialog::convertAppLanguage2CommonDialogLanguage(s32 sys_lang) {
    switch (sys_lang) {
    case 0:
        return LANGUAGE_JAPANESE;
    case 1:
        return LANGUAGE_ENGLISH;
    case 2:
        return LANGUAGE_FRENCH;
    case 3:
        return LANGUAGE_SPANISH;
    case 4:
        return LANGUAGE_GERMAN;
    case 5:
        return LANGUAGE_ITALIAN;
    case 6:
        return LANGUAGE_DUTCH;
    case 7:
        return LANGUAGE_PORTUGUESE;
    case 8:
        return LANGUAGE_RUSSIAN;
    case 9:
        return LANGUAGE_KOREAN;
    case 10:
        return LANGUAGE_CHINESE_T;
    case 11:
        return LANGUAGE_CHINESE_S;
    case 12:
        return LANGUAGE_FINNISH;
    case 13:
        return LANGUAGE_SWEDISH;
    case 14:
        return LANGUAGE_DANISH;
    case 15:
        return LANGUAGE_NORWEGIAN;
    case 16:
        return LANGUAGE_POLISH;
    default:
        return LANGUAGE_UNDEFINED;
    }
}

inline void sCommonDialog::finishCommonDialog() {
    if (mState == STATE_NONE) {
        return;
    }
    if (mState == STATE_LIBIME) {
        if (mpIMEWork != nullptr) {
            MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(mpIMEWork);
            mpIMEWork = nullptr;
        }
    }
    mState = STATE_NONE;
}

inline bool sCommonDialog::initErrorMessageDialog(s32 errorcode) {
    extern s32 errorDialogInitialize() __asm__("sceErrorDialogInitialize");
    extern s32 errorDialogOpen(const SceErrorDialogParam*) __asm__("sceErrorDialogOpen");
    extern s32 errorDialogTerminate() __asm__("sceErrorDialogTerminate");
    if (mState != STATE_NONE) {
        return false;
    }
    mDialogType = DIALOG_TYPE_ERRORINFO;
    if (errorDialogInitialize() != 0) {
        return false;
    }
    SceErrorDialogParam t1;
    memset(&t1, 0, sizeof(t1));
    t1.size = sizeof(t1);
    t1.errorCode = errorcode;
    t1.userId = sUserManager::getInstance()->getInitialUserId();
    if (errorDialogOpen(&t1) != 0) {
        errorDialogTerminate();
        return false;
    }
    startCommonDialog(STATE_MESSAGE_DIALOG);
    return true;
}

inline void sCommonDialog::startCommonDialog(sCommonDialog::STATE newstate) {
    // unproven
    mState = newstate;
}

inline sCommonDialog::CommonDialogData::CommonDialogData() {
    mode = DIALOG_TYPE_UNKNOWN;
    owner = nullptr;
    callback = nullptr;
    next = nullptr;
}

inline void sCommonDialog::CommonDialogData::operator delete(void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::sCommonDialog::DTI)->memFree(p_addr);
}

inline void* sCommonDialog::CommonDialogData::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::sCommonDialog::DTI)->memAlloc(sz, align, ::sCommonDialog::DTI.::MtDTI::getID());
}

inline sCommonDialog::UserMessageDialogData::UserMessageDialogData() {
    mode = DIALOG_TYPE_USERMSG;
}

