// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sInputManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtDataWriter.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "cKeyCustom.h"
#include "cMenuBase.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "../../generated/shared/nKeyCustom.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../generated/shared/nUnicode.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUIMessage.h"
#include "rKeyCustomParam.h"
#include "sArchiveManager.h"
#include "sDDOMain.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sKeyboard.h"
#include "sKeyboardExt.h"
#include "../../XFramework/sMain.h"
#include "sMenu.h"
#include "../../XFramework/sMouse.h"
#include "sMouseExt.h"
#include "../../XFramework/sPad.h"
#include "sPadExt.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
extern const MT_CTSTR elf_tag_icon_params_24e2970[130] __asm__("_ZZNK13sInputManager20getCustomKeyTagParamEN10nKeyCustom9KB_CUSTOMEE15tag_icon_params") __attribute__((visibility("hidden")));

// Type aliases from DWARF
using MT_WCHAR = wchar_t;

static const MT_WCHAR DefaultUserNameFormat[8] = {
    12467,
    12531,
    12501,
    12451,
    12464,
    37,
    100,
    0,
};

inline sInputManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sInputManager::MyDTI sInputManager::DTI("sInputManager", &::cSystem::DTI, 528ul, 0u, 0u);

sInputManager* sInputManager::mpInstance;

MtObject* sInputManager::MyDTI::newInstance() const {
    return new (16u) sInputManager;
}

void* sInputManager::operator new(size_t sz, u32 align) {
    return sInputManager::getAllocator()->memAlloc(sz, align, sInputManager::DTI.getID());
}

sInputManager::sInputManager() {
    mpInstance = this;
    mRno0 = 0;
    mRno1 = 0;
    mRno2 = 0;
    mRno3 = 0;
    mCustomJobId = 1;
    mArcTicketPresetKey = sArchiveManager::INVALID_TICKET;
    mprCommonPresetKey = nullptr;
    for (u32 i = 0; i < 10; i++) {
        mprJobPresetKey[i] = nullptr;
    }
    mHeader.magic = 0x4d434bu;
    mHeader.version = 0x15u;
    mHeader.settingNum = 0;
    mCategoryNo = 0;
    clearCustomKeyToggle();
    clearMouseWheelSeesawSwitchIndex();
    mKeyboardCurrentType = sKeyboard::TYPE_DEFAULT;
    mMouseCurrentType = sMouse::TYPE_DEFAULT;
    mIsChatMode = false;
    mArcLoadFinish = false;
    mNoInputDevice = false;
    mNoDeviceTimer = 0.0f;
    mInputMode = 0;
    mInputModeOld = 0;
    mChangeHoldBowKey = 0;
    mDisableInputGame = false;
    mDisableInputGameByPauseMenu = false;
    reset();
}

sInputManager::~sInputManager() {
    releaseResource();
    sInputManager::mpInstance = nullptr;
}

void sInputManager::releaseResource() {
    if (mprCommonPresetKey != nullptr) {
        mprCommonPresetKey->release();
        mprCommonPresetKey = nullptr;
    }
    if (mprJobPresetKey[0] != nullptr) {
        mprJobPresetKey[0]->cResource::release();
        mprJobPresetKey[0] = nullptr;
    }
    if (mprJobPresetKey[1] != nullptr) {
        mprJobPresetKey[1]->cResource::release();
        mprJobPresetKey[1] = nullptr;
    }
    if (mprJobPresetKey[2] != nullptr) {
        mprJobPresetKey[2]->cResource::release();
        mprJobPresetKey[2] = nullptr;
    }
    if (mprJobPresetKey[3] != nullptr) {
        mprJobPresetKey[3]->cResource::release();
        mprJobPresetKey[3] = nullptr;
    }
    if (mprJobPresetKey[4] != nullptr) {
        mprJobPresetKey[4]->cResource::release();
        mprJobPresetKey[4] = nullptr;
    }
    if (mprJobPresetKey[5] != nullptr) {
        mprJobPresetKey[5]->cResource::release();
        mprJobPresetKey[5] = nullptr;
    }
    if (mprJobPresetKey[6] != nullptr) {
        mprJobPresetKey[6]->cResource::release();
        mprJobPresetKey[6] = nullptr;
    }
    if (mprJobPresetKey[7] != nullptr) {
        mprJobPresetKey[7]->cResource::release();
        mprJobPresetKey[7] = nullptr;
    }
    if (mprJobPresetKey[8] != nullptr) {
        mprJobPresetKey[8]->cResource::release();
        mprJobPresetKey[8] = nullptr;
    }
    if (mprJobPresetKey[9] != nullptr) {
        mprJobPresetKey[9]->cResource::release();
        mprJobPresetKey[9] = nullptr;
    }
}

void sInputManager::reset() {
    mDisableInputGame = false;
    mDisableInputGameByPauseMenu = false;
}

void sInputManager::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
}

void sInputManager::loadResource() {
    u32 tagId = rArchiveListArray::convTagId("key_custom");
    u32 searchId = rArchiveListArray::convSearchId("RES_ID_KEY_CUSTOM_KCP");
    mprCommonPresetKey = static_cast<rKeyCustomParam*>(sArchiveManager::getInstance()->createRes(tagId, searchId, 1u, false));
    mArcLoadFinish = true;
}

u32 sInputManager::getInputMode() {
    return static_cast<u32>(mInputMode);
}

void sInputManager::setInputMode(u32 mode) {
    mInputMode = static_cast<s32>(mode);
}

bool sInputManager::isDisableInputGame() const {
    return mDisableInputGame;
}

bool sInputManager::isDisableInputGameByPauseMenu() const {
    if (sMenu::getInstance() != nullptr) {
        if (!sMenu::getInstance()->checkMoveMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mMenuCraftMenu), false)) {
            if (!sMenu::getInstance()->checkMoveMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mPawnManageMenu), false)) {
                if (!sMenu::getInstance()->checkMoveMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mMyPawnList), false)) {
                    if (!sMenu::getInstance()->checkMoveMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mRentalPawnList), false)) {
                        if (!sMenu::getInstance()->checkMoveMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mPartyManager), false)) {
                            if (!sMenu::getInstance()->checkMoveMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mMenuAreaMaster), false)) {
                                return mDisableInputGameByPauseMenu;
                            }
                        }
                    }
                }
            }
        }
        return true;
    } else {
        return mDisableInputGameByPauseMenu;
    }
}

void sInputManager::setDisableInputGame(bool Disable) {
    this->mDisableInputGame = Disable;
    static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->clear(true);
}

void sInputManager::setDisableInputGameByPauseMenu(bool Disable) {
    mDisableInputGameByPauseMenu = Disable;
}

void sInputManager::move() {
    mKeyboardCurrentType = sKeyboard::getInstance()->getCurrentType();
    mMouseCurrentType = static_cast<sMouseExt*>(sMouse::getInstance())->getCurrentType();
    switch (mRno0) {
    case 0:
        init();
        break;
    case 1:
        main();
        break;
    }
}

void sInputManager::init() {
    switch (mRno1) {
    case 0:
        if (mArcLoadFinish) {
            mRno1++;
        }
        break;
    case 1:
        {
            char default_user_name_format_utf8[49];
            nUnicode::ConvertUcs16toUtf8(default_user_name_format_utf8, DefaultUserNameFormat, 12);
            mCommonKeyDefaultManager.setResourceKeyCustomParam(
                mprCommonPresetKey,
                nHuman::JOB_ID_NONE,
                nKeyCustom::KEY_CUSTOM_NOTHING,
                nKeyCustom::KEY_CUSTOM_END);
            setSoloExcludeModifierKey(mCommonKeyDefaultManager);
            for (u32 i = 0; i < 3; i++) {
                mCommonKeyCustomManager[i].mUserName.format(default_user_name_format_utf8, i + 1);
                mCommonKeyCustomManager[i].setResourceKeyCustomParam(
                    mprCommonPresetKey,
                    nHuman::JOB_ID_NONE,
                    nKeyCustom::KEY_CUSTOM_NOTHING,
                    nKeyCustom::KEY_CUSTOM_END);
                setSoloExcludeModifierKey(mCommonKeyCustomManager[i]);
            }
            changeMouseWheelSeesawSwitchIndex();
            mRno0++;
            mRno1 = 0;
        }
        break;
    }
}

void sInputManager::checkDetectInputDevice() {
    if (!sGUI::getInstance()) {
        return;
    }
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isSpUIF(4) && !sFlag::getInstance()->chkFlag_SystemFix(10)) {
        return;
    }
    if (static_cast<sDDOMain*>(sMain::getInstance())->mIsExecDynamicMenu) {
        return;
    }
    if (mNoInputDevice) {
        mNoDeviceTimer -= sMain::getInstance()->getDeltaTime();
        if (mNoDeviceTimer <= 0.0f) {
            mNoDeviceTimer = 150.0f;
            switch (mInputMode) {
            case 0:
                if (!isConnectPad()) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 309), 1, nullptr, nullptr, 0, 0, true);
                }
                break;
            case 2:
                if (!isConnectPad()) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 309), 1, nullptr, nullptr, 0, 0, true);
                }
            case 1:
                if (!isConnectKeyboard() || !isConnectMouse()) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 308), 1, nullptr, nullptr, 0, 0, true);
                }
                break;
            }
        }
        if (mInputMode == 0 && isConnectPad()) {
            mNoInputDevice = false;
            mNoDeviceTimer = 0.0f;
        }
        if (mInputMode == 1 && isConnectKeyboard() && isConnectMouse()) {
            mNoInputDevice = false;
            mNoDeviceTimer = 0.0f;
        }
    } else {
        switch (mInputMode) {
        case 0:
            if (!isConnectPad()) {
                mNoInputDevice = true;
                mNoDeviceTimer = 60.0f;
            }
            break;
        case 2:
            if (!isConnectPad()) {
                mNoInputDevice = true;
                mNoDeviceTimer = 60.0f;
            }
        case 1:
            if (!isConnectKeyboard() || !isConnectMouse()) {
                mNoInputDevice = true;
                mNoDeviceTimer = 60.0f;
            }
            break;
        }
    }
}

void sInputManager::setJobId(nHuman::JOB_ENUM job) {
    if (job >= nHuman::JOB_ID_TOP && job < nHuman::JOB_ID_END) {
        cStorageData::stOptionDataSystem& option_data_system = static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys;
        const u32 key_job_link_index = job - nHuman::JOB_ID_TOP;
        const u8 category_no = option_data_system.mKeyJobLinks[key_job_link_index];
        if (category_no < 3) {
            if (mCategoryNo != category_no) {
                mCategoryNo = category_no;
                const MT_CTSTR setting_name = mCommonKeyCustomManager[category_no].getUserName();
                const MT_CTSTR announce_format = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x1f0);
                MtStringEx<256> tmp;
                tmp.format(announce_format, setting_name);
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounceAnalyzeOff(tmp, 0);
                static_cast<sGUIExt*>(sGUI::getInstance())->updateFKeyPaletteGuide();
                static_cast<sGUIExt*>(sGUI::getInstance())->noticeUpdateButtonGuide();
            }
        }
    }
    clearCustomKeyToggle();
    changeMouseWheelSeesawSwitchIndex();
}

bool sInputManager::getCustomKeySetting(nKeyCustom::KB_CUSTOM kb, u32& key, u32& modifier) {
    bool is_mouse = false;
    modifier = 0;
    key = 0;
    nKeyCustom::MODE_TYPE mode = nKeyCustom::MODE_CUSTOM;
    if (isValidKey(kb, mode) || isValidBtn(kb, mode)) {
        if (isValidKey(kb, mode)) {
            key = getCustomKey(kb);
        } else if (isValidBtn(kb, mode)) {
            key = getCustomBtn(kb);
            is_mouse = true;
        }
        if (key) {
            if (isCtrl(kb, mode)) { modifier = sKeyboard::KB_CONTROL; }
            else if (isShift(kb, mode)) { modifier = sKeyboard::KB_SHIFT; }
            else if (isAlt(kb, mode)) { modifier = sKeyboard::KB_MENU; }
        }
    }
    return is_mouse;
}

__attribute__((weak)) void sInputManager::getCustomPadSetting(nKeyCustom::KB_CUSTOM kb, u32& pad, u32& modifier) {
    DDON_STUB("sInputManager::getCustomPadSetting")
    /* stub */
}

__attribute__((weak)) u32 sInputManager::getKeyCommon(nKeyCustom::KB_CUSTOM kb, nKeyCustom::GET_TYPE type, nKeyCustom::MODE_TYPE mode, u32 padId) {
    DDON_STUB("sInputManager::getKeyCommon")
    return {};
}

__attribute__((weak)) bool sInputManager::checkModifierKeyPad(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode, u32 padId) {
    DDON_STUB("sInputManager::checkModifierKeyPad")
    return {};
}

__attribute__((weak)) bool sInputManager::checkModifierKeyPad2(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode, u32 padId) {
    DDON_STUB("sInputManager::checkModifierKeyPad2")
    return {};
}

bool sInputManager::checkModifierKeyKbm(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode) {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isChatMenuUI()) {
        if (sInputManager::getInstance()->isValidKeyboard() || isKbmBothMode(kb)) {
            if (isCtrl(kb, mode) && !isCtrlKeyOn(kb)) { return false; }
            if (isShift(kb, mode) && !isShiftKeyOn(kb)) { return false; }
            if (isAlt(kb, mode) && !isAltKeyOn(kb)) { return false; }
            if (isSoloExcludeModifierKey(kb, mode)) { return false; }
        }
        return true;
    }
    const sKeyboard::KB_TYPE kb_type = getCustomKey(kb);
    if (kb_type != sKeyboard::KB_CONTROL) {
        if (isCtrl(kb, mode)) {
            if (!isCtrlKeyOn(kb)) { return false; }
        } else {
            if (isCtrlKeyOn(kb)) { return false; }
        }
    }
    if (kb_type != sKeyboard::KB_SHIFT) {
        if (isShift(kb, mode)) {
            if (!isShiftKeyOn(kb)) { return false; }
        } else {
            if (isShiftKeyOn(kb)) { return false; }
        }
    }
    if (kb_type != sKeyboard::KB_MENU) {
        if (isAlt(kb, mode)) {
            if (!isAltKeyOn(kb)) { return false; }
        } else {
            if (isAltKeyOn(kb)) { return false; }
        }
    }
    return true;
}

nKeyCustom::KB_CUSTOM sInputManager::getCustomKeyIdFromTagParam(MT_CTSTR tagParam) const {
    if (tagParam == nullptr) {
        return nKeyCustom::KEY_CUSTOM_NOTHING;
    }
    if ((*tagParam) == '\0') {
        return nKeyCustom::KEY_CUSTOM_NOTHING;
    }
    s32 id = 1;
    do {
        if (strcmp(elf_tag_icon_params_24e2970[id], tagParam) == 0) {
            return static_cast<nKeyCustom::KB_CUSTOM>(id);
        }
        id += 1;
    } while (id <= 129);
    return nKeyCustom::KEY_CUSTOM_NOTHING;
}

__attribute__((weak)) u32 sInputManager::getCustomKeySkillTrigger(nKeyCustom::KB_CUSTOM kb) {
    DDON_STUB("sInputManager::getCustomKeySkillTrigger")
    return {};
}

u32 sInputManager::getCustomKeySkillOn(nKeyCustom::KB_CUSTOM kb) {
    if (checkDisableInputGame(kb)) {
        return 0;
    }
    nKeyCustom::MODE_TYPE mode = nKeyCustom::MODE_CUSTOM;
    if (isCtrl(kb, mode)) {
        if (isChatMode()) {
            return 0;
        }
        if (isCtrlKeyOn(kb)) {
            return 1;
        }
    }
    if (isShift(kb, mode)) {
        if (isChatMode()) {
            return 0;
        }
        if (isShiftKeyOn(kb)) {
            return 1;
        }
    }
    if (isAlt(kb, mode)) {
        if (isChatMode()) {
            return 0;
        }
        if (isAltKeyOn(kb)) {
            return 1;
        }
    }
    if (isValidKey(kb, mode)) {
        if (isChatMode()) {
            return 0;
        }
        return sKeyboard::getInstance()->getOn(getCustomKey(kb), mKeyboardCurrentType);
    }
    if (isValidBtn(kb, mode)) {
        return (static_cast<sMouseExt*>(sMouse::getInstance())->getOn(mMouseCurrentType) & getCustomBtn(kb)) != 0;
    }
    return 0;
}

__attribute__((weak)) u32 sInputManager::getCustomKeySkillDerive(nKeyCustom::KB_CUSTOM kb, nKeyCustom::GET_TYPE type, u32 padId) {
    DDON_STUB("sInputManager::getCustomKeySkillDerive")
    return {};
}

bool sInputManager::isSoloExcludeModifierKey(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode) {
    if (mode != nKeyCustom::MODE_CUSTOM) {
        if (mCommonKeyDefaultManager.isSoloExcludeModifierKey(kb, nKeyCustom::EXCLUDE_CTRL) && isCtrlKeyOn(kb)) {
            return true;
        }
        if (mCommonKeyDefaultManager.isSoloExcludeModifierKey(kb, nKeyCustom::EXCLUDE_SHIFT) && isShiftKeyOn(kb)) {
            return true;
        }
        if (mCommonKeyDefaultManager.isSoloExcludeModifierKey(kb, nKeyCustom::EXCLUDE_ALT) && isAltKeyOn(kb)) {
            return true;
        }
    } else {
        if (mCommonKeyCustomManager[mCategoryNo].isSoloExcludeModifierKey(kb, nKeyCustom::EXCLUDE_CTRL) && isCtrlKeyOn(kb)) {
            return true;
        }
        if (mCommonKeyCustomManager[mCategoryNo].isSoloExcludeModifierKey(kb, nKeyCustom::EXCLUDE_SHIFT) && isShiftKeyOn(kb)) {
            return true;
        }
        if (mCommonKeyCustomManager[mCategoryNo].isSoloExcludeModifierKey(kb, nKeyCustom::EXCLUDE_ALT) && isAltKeyOn(kb)) {
            return true;
        }
    }
    return false;
}

void sInputManager::writeData(MtDataWriter& w, u32 SaveVersion) {
    if (SaveVersion > 0x1000004u) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        mHeader.magic = 0x4D434B;
        mHeader.version = 21;
        mHeader.settingNum = 3;
        if (w.mSeekPt >= w.mBufsiz) {
            w.flush();
        }
        w.mBuffer[w.mSeekPt] = 12;
        w.mSeekPt = w.mSeekPt + 1u;
        w.write(static_cast<const void*>(&mHeader), 12u);
        if (mHeader.settingNum == 0) {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                    return;
                }
            }
            return;
        }
    } else {
        return;
    }
    u32 i = 0;
    do {
        mCommonKeyCustomManager[i].dataWrite(static_cast<u8>(0xFF), w);
        i += 1u;
    } while (i < mHeader.settingNum);
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
}

void sInputManager::readData(MtDataReader& r, u32 CurrentVersion, u32 LoadVersion) {
    if (LoadVersion < 0x1000005) {
        return;
    }
    if (LoadVersion <= 0x1000011 && CurrentVersion > 0x1000011) {
        return;
    }
    if (LoadVersion <= 0x1000019 && CurrentVersion > 0x1000019) {
        return;
    }
    lock();
    u32 headerSize = r.readU8();
    r.read(&mHeader, headerSize);
    s32 dataVersion = 21 - mHeader.version;
    for (u32 i = 0; i < mHeader.settingNum; i++) {
        mCommonKeyCustomManager[i].dataRead(r, dataVersion);
        setSoloExcludeModifierKey(mCommonKeyCustomManager[i]);
    }
    mHeader.magic = 0x4d434b;
    mHeader.version = 21;
    unlock();
}

void sInputManager::editApply(cKeyCustomManager& cmn, u32 categoryNo) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mCommonKeyCustomManager[categoryNo] = cmn;
    static_cast<sGUIExt*>(sGUI::getInstance())->updateFKeyPaletteGuide();
    static_cast<sGUIExt*>(sGUI::getInstance())->noticeUpdateButtonGuide();
    mCommonKeyCustomManager[categoryNo].setSoloExcludeModifierKey();
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sInputManager::editCancel(cKeyCustomManager& cmn, u32 categoryNo) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    cmn = mCommonKeyCustomManager[categoryNo];
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

bool sInputManager::editCompare(cKeyCustomManager& cmn, u32 categoryNo, bool isCheckName) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        bool t0 = cmn.isEqual(mCommonKeyCustomManager[categoryNo], isCheckName);
        if (mThreadSafe || (cSystem::mJobSafe)) {
            int t1 = scePthreadMutexUnlock(&mCS.mCSection);
            if (t1 != 0) {
                abort();
            }
            return t0;
        } else {
            return t0;
        }
    } else {
        bool t0 = cmn.isEqual(mCommonKeyCustomManager[categoryNo], isCheckName);
        if (mThreadSafe || (cSystem::mJobSafe)) {
            int t1 = scePthreadMutexUnlock(&mCS.mCSection);
            if (t1 != 0) {
                abort();
            }
            return t0;
        } else {
            return t0;
        }
    }
}

void sInputManager::editDefault(cKeyCustomManager& cmn) {
    lock();
    MtString name(cmn.mUserName);
    cmn = mCommonKeyDefaultManager;
    cmn.setUserName(name);
    unlock();
}

void sInputManager::editCancel(cKeyCustomManager& cmn, u32 categoryNo, nKeyCustom::KB_CUSTOM kb) {
    lock();
    cKeyCustomManager& src_manager = mCommonKeyCustomManager[categoryNo];
    cKeyCustom* const src_data = src_manager.getData(kb);
    if (src_data != nullptr) {
        cKeyCustom* const dst_data = cmn.getData(kb);
        if (dst_data != nullptr) {
            *dst_data = *src_data;
        }
    }
    unlock();
}

void sInputManager::editDefault(cKeyCustomManager& cmn, nKeyCustom::KB_CUSTOM kb) {
    lock();
    cKeyCustom* const src_data = mCommonKeyDefaultManager.getData(kb);
    if (src_data != nullptr) {
        cKeyCustom* const dst_data = cmn.getData(kb);
        if (dst_data != nullptr) {
            *dst_data = *src_data;
        }
    }
    unlock();
}

bool sInputManager::editCompare(cKeyCustomManager& cmn, u32 categoryNo, nKeyCustom::KB_CUSTOM kb) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mCommonKeyCustomManager[categoryNo].mCustomArray.mpArray[kb] != nullptr) {
        if (cmn.mCustomArray.mpArray[kb] != nullptr) {
            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mCommonKeyCustomManager[categoryNo].mCustomArray.mpArray[kb]) + 8)) == static_cast<cKeyCustom*>(cmn.mCustomArray.mpArray[kb])->mSt.mJobId) {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mCommonKeyCustomManager[categoryNo].mCustomArray.mpArray[kb]) + 9)) == static_cast<cKeyCustom*>(cmn.mCustomArray.mpArray[kb])->mSt.mKbcIndex) {
                    if ((*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(mCommonKeyCustomManager[categoryNo].mCustomArray.mpArray[kb]) + 10)) == static_cast<cKeyCustom*>(cmn.mCustomArray.mpArray[kb])->mSt.mKbmFlag) {
                        if ((*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(mCommonKeyCustomManager[categoryNo].mCustomArray.mpArray[kb]) + 12)) == static_cast<cKeyCustom*>(cmn.mCustomArray.mpArray[kb])->mSt.mKey) {
                            if ((*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(mCommonKeyCustomManager[categoryNo].mCustomArray.mpArray[kb]) + 14)) == static_cast<cKeyCustom*>(cmn.mCustomArray.mpArray[kb])->mSt.mBtn) {
                                if ((*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(mCommonKeyCustomManager[categoryNo].mCustomArray.mpArray[kb]) + 16)) == static_cast<cKeyCustom*>(cmn.mCustomArray.mpArray[kb])->mSt.mPadFlag) {
                                    if (static_cast<cKeyCustom*>(cmn.mCustomArray.mpArray[kb])->mSt.mPad == (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mCommonKeyCustomManager[categoryNo].mCustomArray.mpArray[kb]) + 20))) {
                                        u32 t0 = static_cast<cKeyCustom*>(cmn.mCustomArray.mpArray[kb])->mSt.mPad2;
                                        unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mCommonKeyCustomManager[categoryNo].mCustomArray.mpArray[kb]) + 24);
                                        if (mThreadSafe || (cSystem::mJobSafe)) {
                                            int t2 = scePthreadMutexUnlock(&mCS.mCSection);
                                            if (t2 != 0) {
                                                abort();
                                            }
                                        }
                                        return t0 == t1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        int t2 = scePthreadMutexUnlock(&mCS.mCSection);
        if (t2 != 0) {
            abort();
        }
    }
    return false;
}

bool sInputManager::editCompareDefault(cKeyCustomManager& cmn, nKeyCustom::KB_CUSTOM kb) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mCommonKeyDefaultManager.mCustomArray.mpArray[kb] != nullptr) {
        if (cmn.mCustomArray.mpArray[kb] != nullptr) {
            if (static_cast<cKeyCustom*>(mCommonKeyDefaultManager.mCustomArray.mpArray[kb])->mSt.mJobId == static_cast<cKeyCustom*>(cmn.mCustomArray.mpArray[kb])->mSt.mJobId) {
                if (static_cast<cKeyCustom*>(mCommonKeyDefaultManager.mCustomArray.mpArray[kb])->mSt.mKbcIndex == static_cast<cKeyCustom*>(cmn.mCustomArray.mpArray[kb])->mSt.mKbcIndex) {
                    if (static_cast<cKeyCustom*>(mCommonKeyDefaultManager.mCustomArray.mpArray[kb])->mSt.mKbmFlag == static_cast<cKeyCustom*>(cmn.mCustomArray.mpArray[kb])->mSt.mKbmFlag) {
                        if (static_cast<cKeyCustom*>(mCommonKeyDefaultManager.mCustomArray.mpArray[kb])->mSt.mKey == static_cast<cKeyCustom*>(cmn.mCustomArray.mpArray[kb])->mSt.mKey) {
                            if (static_cast<cKeyCustom*>(mCommonKeyDefaultManager.mCustomArray.mpArray[kb])->mSt.mBtn == static_cast<cKeyCustom*>(cmn.mCustomArray.mpArray[kb])->mSt.mBtn) {
                                if (static_cast<cKeyCustom*>(mCommonKeyDefaultManager.mCustomArray.mpArray[kb])->mSt.mPadFlag == static_cast<cKeyCustom*>(cmn.mCustomArray.mpArray[kb])->mSt.mPadFlag) {
                                    if (static_cast<cKeyCustom*>(cmn.mCustomArray.mpArray[kb])->mSt.mPad == static_cast<cKeyCustom*>(mCommonKeyDefaultManager.mCustomArray.mpArray[kb])->mSt.mPad) {
                                        u32 t0 = static_cast<cKeyCustom*>(cmn.mCustomArray.mpArray[kb])->mSt.mPad2;
                                        u32 t1 = static_cast<cKeyCustom*>(mCommonKeyDefaultManager.mCustomArray.mpArray[kb])->mSt.mPad2;
                                        if (mThreadSafe || (cSystem::mJobSafe)) {
                                            int t2 = scePthreadMutexUnlock(&mCS.mCSection);
                                            if (t2 != 0) {
                                                abort();
                                            }
                                            return t0 == t1;
                                        } else {
                                            return t0 == t1;
                                        }
                                    } else {
                                        if (mThreadSafe || (cSystem::mJobSafe)) {
                                            int t2 = scePthreadMutexUnlock(&mCS.mCSection);
                                            if (t2 != 0) {
                                                abort();
                                            }
                                            return false;
                                        } else {
                                            return false;
                                        }
                                    }
                                } else {
                                    if (mThreadSafe || (cSystem::mJobSafe)) {
                                        int t2 = scePthreadMutexUnlock(&mCS.mCSection);
                                        if (t2 != 0) {
                                            abort();
                                        }
                                        return false;
                                    } else {
                                        return false;
                                    }
                                }
                            } else {
                                if (mThreadSafe || (cSystem::mJobSafe)) {
                                    int t2 = scePthreadMutexUnlock(&mCS.mCSection);
                                    if (t2 != 0) {
                                        abort();
                                    }
                                    return false;
                                } else {
                                    return false;
                                }
                            }
                        } else {
                            if (mThreadSafe || (cSystem::mJobSafe)) {
                                int t2 = scePthreadMutexUnlock(&mCS.mCSection);
                                if (t2 != 0) {
                                    abort();
                                }
                                return false;
                            } else {
                                return false;
                            }
                        }
                    } else {
                        if (mThreadSafe || (cSystem::mJobSafe)) {
                            int t2 = scePthreadMutexUnlock(&mCS.mCSection);
                            if (t2 != 0) {
                                abort();
                            }
                            return false;
                        } else {
                            return false;
                        }
                    }
                } else {
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        int t2 = scePthreadMutexUnlock(&mCS.mCSection);
                        if (t2 != 0) {
                            abort();
                        }
                        return false;
                    } else {
                        return false;
                    }
                }
            } else {
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    int t2 = scePthreadMutexUnlock(&mCS.mCSection);
                    if (t2 != 0) {
                        abort();
                    }
                    return false;
                } else {
                    return false;
                }
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                int t2 = scePthreadMutexUnlock(&mCS.mCSection);
                if (t2 != 0) {
                    abort();
                }
                return false;
            } else {
                return false;
            }
        }
    } else {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            int t2 = scePthreadMutexUnlock(&mCS.mCSection);
            if (t2 != 0) {
                abort();
            }
            return false;
        } else {
            return false;
        }
    }
}

const MtDTI& sInputManager::getDTI() const {
    return sInputManager::DTI;
}

