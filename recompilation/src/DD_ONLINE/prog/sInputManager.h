#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cKeyCustom.h"
#include "../../XFramework/cSystem.h"
#include "../../generated/shared/nHuman.h"
#include "../../generated/shared/nKeyCustom.h"
#include "../../XFramework/sKeyboard.h"
#include "../../XFramework/sMouse.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtDataWriter;
class MtObject;
class MtPropertyList;
class MtString;
class MtVector2;
class MtVector3;
class aLobby;
class aStage;
class cArcLoaderBase;
class cControl;
class cFSMCamEv;
class cKeyCustomManager;
class cMenuBase;
namespace nMenuKeyConfig { class CategoryListItems; }
namespace nMenuKeyConfig { class KeyListItems; }
class rKeyCustomParam;
class sEventManager;
class sGUIExt;
class uGUIBase;
class uGUICharacterEdit;
class uGUICredit;
class uGUIMap;

// Declarations
class sInputManager;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using TICKET = cArcLoaderBase*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class sInputManager : public cSystem
{
    friend class aLobby;
    friend class aStage;
    friend class cControl;
    friend class cFSMCamEv;
    friend class cMenuBase;
    friend class nMenuKeyConfig::CategoryListItems;
    friend class nMenuKeyConfig::KeyListItems;
    friend class sEventManager;
    friend class sGUIExt;
    friend class uGUIBase;
    friend class uGUICharacterEdit;
    friend class uGUICredit;
    friend class uGUIMap;
public:
    class MyDTI;
    struct header;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct header
    {
    public:
        u32 magic;  // offset: 0x0
        u32 version;  // offset: 0x4
        u16 settingNum;  // offset: 0x8
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    sInputManager();
    virtual ~sInputManager();
    static sInputManager* getInstance();
    virtual void reset();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void loadResource();
    void releaseResource();
protected:
    void init();
    void main();
public:
    u32 getInputMode();
    void setInputMode(u32 mode);
private:
    bool checkDisableInputGame(nKeyCustom::KB_CUSTOM kb);
public:
    void setDisableInputGame(bool Disable);
    bool isDisableInputGame() const;
    void setDisableInputGameByPauseMenu(bool Disable);
    bool isDisableInputGameByPauseMenu() const;
    bool isConnectPad();
    bool isConnectKeyboard();
    bool isConnectMouse();
    u32 getPadId();
    bool isValidPad();
    bool isValidKeyboard();
    bool isValidMouse();
    void setJobId(nHuman::JOB_ENUM job);
    bool isChatMode();
private:
    u32 isCtrlKeyOn(nKeyCustom::KB_CUSTOM kb);
    u32 isShiftKeyOn(nKeyCustom::KB_CUSTOM kb);
    u32 isAltKeyOn(nKeyCustom::KB_CUSTOM kb);
    u32 isLBKeyOn(nKeyCustom::KB_CUSTOM kb, u32 padId);
    u32 isLTKeyOn(nKeyCustom::KB_CUSTOM kb, u32 padId);
    u32 isLSKeyOn(nKeyCustom::KB_CUSTOM kb, u32 padId);
    u32 isRBKeyOn(nKeyCustom::KB_CUSTOM kb, u32 padId);
    u32 isRTKeyOn(nKeyCustom::KB_CUSTOM kb, u32 padId);
    u32 isRSKeyOn(nKeyCustom::KB_CUSTOM kb, u32 padId);
    bool checkModifierKeyKbm(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode);
    bool checkModifierKeyPad(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode, u32 padId);
    bool checkModifierKeyPad2(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode, u32 padId);
public:
    bool isCustomKeyToggleSetting(nKeyCustom::KB_CUSTOM kb);
    s32 getToggleSeesawKeyIndex(u32 no);
    void setChangeHoldBowKey(u32 key);
    const MtString& getCustomSettingName(u32 no) const;
    bool getCustomKeySetting(nKeyCustom::KB_CUSTOM kb, u32& key, u32& modifier);
    void getCustomPadSetting(nKeyCustom::KB_CUSTOM kb, u32& pad, u32& modifier);
    void getCustomPadSetting2(nKeyCustom::KB_CUSTOM kb, u32& pad, u32& modifier);
    u32 getCustomKeyOn(nKeyCustom::KB_CUSTOM kb, u32 padId);
    u32 getCustomKeyOld(nKeyCustom::KB_CUSTOM, u32);
    u32 getCustomKeyTrigger(nKeyCustom::KB_CUSTOM kb, u32 padId);
    u32 getCustomKeyRelease(nKeyCustom::KB_CUSTOM kb, u32 padId);
    u32 getCustomKeyChange(nKeyCustom::KB_CUSTOM, u32);
    u32 getCustomKeyRepeat(nKeyCustom::KB_CUSTOM kb, u32 padId);
    u32 getDefaultKeyOn(nKeyCustom::KB_CUSTOM, u32);
    u32 getDefaultKeyOld(nKeyCustom::KB_CUSTOM, u32);
    u32 getDefaultKeyTrigger(nKeyCustom::KB_CUSTOM kb, u32 padId);
    u32 getDefaultKeyRelease(nKeyCustom::KB_CUSTOM, u32);
    u32 getDefaultKeyChange(nKeyCustom::KB_CUSTOM, u32);
    u32 getDefaultKeyRepeat(nKeyCustom::KB_CUSTOM, u32);
    u32 getSystemKeyOn(nKeyCustom::KB_CUSTOM, u32);
    u32 getSystemKeyOld(nKeyCustom::KB_CUSTOM, u32);
    u32 getSystemKeyTrigger(nKeyCustom::KB_CUSTOM kb, u32 padId);
    u32 getSystemKeyRelease(nKeyCustom::KB_CUSTOM, u32);
    u32 getSystemKeyChange(nKeyCustom::KB_CUSTOM, u32);
    u32 getSystemKeyRepeat(nKeyCustom::KB_CUSTOM kb, u32 padId);
    MT_CTSTR getCustomKeyTagParam(nKeyCustom::KB_CUSTOM keyCustom) const;
    nKeyCustom::KB_CUSTOM getCustomKeyIdFromTagParam(MT_CTSTR tagParam) const;
    u32 getCustomKeySkillTrigger(nKeyCustom::KB_CUSTOM kb);
    u32 getCustomKeySkillOn(nKeyCustom::KB_CUSTOM kb);
    u32 getCustomKeySkillDerive(nKeyCustom::KB_CUSTOM kb, nKeyCustom::GET_TYPE type, u32 padId);
    f32 getAnlgInfoLx() const;
    f32 getAnlgInfoLy() const;
    f32 getAnlgInfoRx() const;
    f32 getAnlgInfoRy() const;
    f32 getPressInfoR2() const;
    f32 getPressInfoL2() const;
    s32 getMouseAxisX();
    s32 getMouseAxisY();
    s32 getMouseAxisZ();
    bool getMouseTrgLeft();
    bool getMouseTrgRight();
    MtVector3 getMousePos();
    MtVector2 getMouseMove();
    void clearCustomKeyToggle();
    void clearMouseWheelSeesawSwitchIndex();
    void changeMouseWheelSeesawSwitchIndex();
    void writeData(MtDataWriter& w, u32 SaveVersion);
    void readData(MtDataReader& r, u32 CurrentVersion, u32 LoadVersion);
    void editApply(cKeyCustomManager& cmn, u32 categoryNo);
    void editCancel(cKeyCustomManager& cmn, u32 categoryNo);
    bool editCompare(cKeyCustomManager& cmn, u32 categoryNo, bool isCheckName);
    void editDefault(cKeyCustomManager& cmn);
    void editCancel(cKeyCustomManager& cmn, u32 categoryNo, nKeyCustom::KB_CUSTOM kb);
    void editDefault(cKeyCustomManager& cmn, nKeyCustom::KB_CUSTOM kb);
    bool editCompare(cKeyCustomManager& cmn, u32 categoryNo, nKeyCustom::KB_CUSTOM kb);
    bool editCompareDefault(cKeyCustomManager& cmn, nKeyCustom::KB_CUSTOM kb);
    void setSoloExcludeModifierKey(cKeyCustomManager& tmp);
private:
    void checkDetectInputDevice();
public:
    bool isCtrl(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode);
    bool isShift(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode);
    bool isAlt(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode);
    bool isTab(nKeyCustom::KB_CUSTOM, nKeyCustom::MODE_TYPE);
    bool isToggleSetting(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode);
    bool isToggleOn(nKeyCustom::KB_CUSTOM, nKeyCustom::MODE_TYPE);
    bool isToggleOff(nKeyCustom::KB_CUSTOM, nKeyCustom::MODE_TYPE);
    bool isSoloExcludeModifierKey(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode);
    bool isKeySettingEmpty(nKeyCustom::KB_CUSTOM kb);
    bool isPadSettingEmpty(nKeyCustom::KB_CUSTOM);
    bool isValidKey(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode);
    sKeyboard::KB_TYPE getCustomKey(nKeyCustom::KB_CUSTOM kb);
    sKeyboard::KB_TYPE getDefaultKey(nKeyCustom::KB_CUSTOM kb);
    bool isValidBtn(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode);
    sMouse::BUTTON getCustomBtn(nKeyCustom::KB_CUSTOM kb);
    sMouse::BUTTON getDefaultBtn(nKeyCustom::KB_CUSTOM kb);
    bool isLB(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode);
    bool isLT(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode);
    bool isLS(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode);
    bool isRB(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode);
    bool isRT(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode);
    bool isRS(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode);
    bool isLB2(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode);
    bool isLT2(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode);
    bool isLS2(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode);
    bool isRB2(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode);
    bool isRT2(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode);
    bool isRS2(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode);
    bool isKbmBothMode(nKeyCustom::KB_CUSTOM kb);
    bool isPadBothMode(nKeyCustom::KB_CUSTOM kb);
    bool isKbmNoChange(nKeyCustom::KB_CUSTOM kb);
    bool isPadNoChange(nKeyCustom::KB_CUSTOM);
    bool isKbmNoBlank(nKeyCustom::KB_CUSTOM);
    bool isPadNoBlank(nKeyCustom::KB_CUSTOM);
    bool isKbmNo2Blank(nKeyCustom::KB_CUSTOM);
    bool isValidPad(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode);
    u32 getCustomPad(nKeyCustom::KB_CUSTOM kb);
    u32 getDefaultPad(nKeyCustom::KB_CUSTOM kb);
    bool isValidPad2(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode);
    u32 getCustomPad2(nKeyCustom::KB_CUSTOM kb);
    u32 getDefaultPad2(nKeyCustom::KB_CUSTOM kb);
    nKeyCustom::OVERLAP_GROUP getOverlapGroup(nKeyCustom::KB_CUSTOM kb);
    bool isOverlap(nKeyCustom::KB_CUSTOM, nKeyCustom::MODE_TYPE);
    bool isKbmAnyTrigger();
    bool isKbmAnyRelease();
    bool isPadAnyTrigger();
    bool isPadAnyRelease();
private:
    void setKbmInputData(cKeyCustomManager& tmp, u32 categoryNo, u32 index);
    void setPadInputData(cKeyCustomManager& tmp, u32 categoryNo, u32 index);
    void setKbmBlank(cKeyCustomManager& tmp, u32 categoryNo, u32 index);
    void setKbmRestore(cKeyCustomManager& tmp, u32 categoryNo, u32 index);
    void setKbmDefault(cKeyCustomManager& tmp, u32 categoryNo, u32 index);
    void setPadBlank(cKeyCustomManager& tmp, u32 categoryNo, u32 index);
    void setPadRestore(cKeyCustomManager& tmp, u32 categoryNo, u32 index);
    void setPadDefault(cKeyCustomManager& tmp, u32 categoryNo, u32 index);
    u32 getKeyCommon(nKeyCustom::KB_CUSTOM kb, nKeyCustom::GET_TYPE type, nKeyCustom::MODE_TYPE mode, u32 padId);
    rKeyCustomParam* getResourceCommonPresetKey();
    rKeyCustomParam* getResourceJobPresetKey(s32);
    void setPreset(u32);
private:
    u8 mRno0;  // offset: 0x11
    u8 mRno1;  // offset: 0x12
    u8 mRno2;  // offset: 0x13
    u8 mRno3;  // offset: 0x14
    bool mIsChatMode;  // offset: 0x15
    bool mArcLoadFinish;  // offset: 0x16
    bool mNoInputDevice;  // offset: 0x17
    f32 mNoDeviceTimer;  // offset: 0x18
    s32 mInputMode;  // offset: 0x1c
    s32 mInputModeOld;  // offset: 0x20
    s32 mCustomJobId;  // offset: 0x24
    sKeyboard::TYPE mKeyboardCurrentType;  // offset: 0x28
    sMouse::TYPE mMouseCurrentType;  // offset: 0x2c
    MtVector3 mMousePos;  // offset: 0x30
    MtVector2 mMouseMove;  // offset: 0x40
    header mHeader;  // offset: 0x48
    u16 mCategoryNo;  // offset: 0x54
    cKeyCustomManager mCommonKeyCustomManager[3];  // offset: 0x58
    cKeyCustomManager mCommonKeyDefaultManager;  // offset: 0xe8
    bool mToggle[130];  // offset: 0x118
    s32 mMouseWheelSeesawSwitchIndex[2];  // offset: 0x19c
    u32 mChangeHoldBowKey;  // offset: 0x1a4
    TICKET mArcTicketPresetKey;  // offset: 0x1a8
    rKeyCustomParam* mprCommonPresetKey;  // offset: 0x1b0
    rKeyCustomParam* mprJobPresetKey[10];  // offset: 0x1b8
    bool mDisableInputGame;  // offset: 0x208
    bool mDisableInputGameByPauseMenu;  // offset: 0x209
public:
    static MyDTI DTI;
    static const u32 MAGIC = 5063499;
private:
    static sInputManager* mpInstance;
};

inline void* sInputManager::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline sInputManager* sInputManager::getInstance() {
    return ::sInputManager::mpInstance;
}

inline void sInputManager::setChangeHoldBowKey(u32 key) {
    this->mChangeHoldBowKey = 4096;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "sGUIExt.h"
#include "sMouseExt.h"

#include <string.h>
inline void sInputManager::changeMouseWheelSeesawSwitchIndex() {
    s32 wheelForwardIndex = -1;
    s32 wheelBackwardIndex = -1;
    for (s32 i = 0; i < nKeyCustom::KEY_CUSTOM_MAX; i++) {
        nKeyCustom::KB_CUSTOM kb = static_cast<nKeyCustom::KB_CUSTOM>(i);
        nKeyCustom::MODE_TYPE mode = nKeyCustom::MODE_CUSTOM;
        if (isToggleSetting(kb, mode) && mCommonKeyCustomManager[mCategoryNo].mCustomArray.at(kb)->mSt.mValidBtn) {
            u32 btn = mCommonKeyCustomManager[mCategoryNo].mCustomArray.at(kb)->mSt.mBtn;
            if (btn == 0x1000) {
                wheelForwardIndex = i;
            }
            if (btn == 0x2000) {
                wheelBackwardIndex = i;
            }
        }
    }
    mMouseWheelSeesawSwitchIndex[0] = wheelForwardIndex;
    mMouseWheelSeesawSwitchIndex[1] = wheelBackwardIndex;
}

inline bool sInputManager::checkDisableInputGame(nKeyCustom::KB_CUSTOM kb) {
    if (mDisableInputGame) {
        return true;
    }
    if (isDisableInputGameByPauseMenu()) {
        nKeyCustom::OVERLAP_GROUP grp = getOverlapGroup(kb);
        if (grp != nKeyCustom::OVERLAP_GRP_1 && grp != nKeyCustom::OVERLAP_GRP_3 && grp != nKeyCustom::OVERLAP_GRP_5 && grp != nKeyCustom::OVERLAP_GRP_6) {
            return true;
        }
    }
    return false;
}

inline void sInputManager::clearCustomKeyToggle() {
    memset(mToggle, 0, sizeof(mToggle));
}

inline void sInputManager::clearMouseWheelSeesawSwitchIndex() {
    memset(mMouseWheelSeesawSwitchIndex, -1, sizeof(mMouseWheelSeesawSwitchIndex));
}

inline sMouse::BUTTON sInputManager::getCustomBtn(nKeyCustom::KB_CUSTOM kb) {
    return mCommonKeyCustomManager[mCategoryNo].getBtn(kb);
}

inline sKeyboard::KB_TYPE sInputManager::getCustomKey(nKeyCustom::KB_CUSTOM kb) {
    return mCommonKeyCustomManager[mCategoryNo].getKey(kb);
}

inline u32 sInputManager::getCustomKeyOn(nKeyCustom::KB_CUSTOM kb, u32 padId) {
    return getKeyCommon(kb, nKeyCustom::GET_ON, nKeyCustom::MODE_CUSTOM, padId);
}

inline u32 sInputManager::getCustomKeyRelease(nKeyCustom::KB_CUSTOM kb, u32 padId) {
    return getKeyCommon(kb, nKeyCustom::GET_REL, nKeyCustom::MODE_CUSTOM, padId);
}

inline u32 sInputManager::getCustomKeyTrigger(nKeyCustom::KB_CUSTOM kb, u32 padId) {
    return getKeyCommon(kb, nKeyCustom::GET_TRG, nKeyCustom::MODE_CUSTOM, padId);
}

inline MtVector2 sInputManager::getMouseMove() {
    return mMouseMove;
}

inline nKeyCustom::OVERLAP_GROUP sInputManager::getOverlapGroup(nKeyCustom::KB_CUSTOM kb) {
    return mCommonKeyDefaultManager.getOverlapGroup(kb);
}

inline u32 sInputManager::getSystemKeyRepeat(nKeyCustom::KB_CUSTOM kb, u32 padId) {
    return getKeyCommon(kb, nKeyCustom::GET_REP, nKeyCustom::MODE_SYSTEM, padId);
}

inline u32 sInputManager::getSystemKeyTrigger(nKeyCustom::KB_CUSTOM kb, u32 padId) {
    return getKeyCommon(kb, nKeyCustom::GET_TRG, nKeyCustom::MODE_SYSTEM, padId);
}

inline s32 sInputManager::getToggleSeesawKeyIndex(u32 no) {
    return mMouseWheelSeesawSwitchIndex[no];
}

inline bool sInputManager::isAlt(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode) {
    if (mode != nKeyCustom::MODE_CUSTOM) { return mCommonKeyDefaultManager.isAlt(kb); }
    return mCommonKeyCustomManager[mCategoryNo].isAlt(kb);
}

inline u32 sInputManager::isAltKeyOn(nKeyCustom::KB_CUSTOM kb) {
    if (checkDisableInputGame(kb)) {
        return 0;
    }
    return isChatMode() ? 0 : sKeyboard::getInstance()->getOn(sKeyboard::KB_MENU, mKeyboardCurrentType);
}

inline bool sInputManager::isChatMode() {
    return static_cast<sGUIExt*>(sGUI::getInstance())->isChatInput();
}

inline bool sInputManager::isConnectKeyboard() {
    return static_cast<sKeyboardExt*>(sKeyboard::getInstance())->isConnect() || sKeyboard::getInstance()->isSystemIntercepted();
}

inline bool sInputManager::isConnectMouse() {
    return static_cast<sMouseExt*>(sMouse::getInstance())->isConnect() || sMouse::getInstance()->isSystemIntercepted();
}

inline bool sInputManager::isConnectPad() {
    for (s32 i = 0; i < 4; i++) {
        if (sPad::getInstance()->isPhysical(i) && sPad::getInstance()->mPad[i].Info.Kind) {
            return true;
        }
    }
    return false;
}

inline bool sInputManager::isCtrl(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode) {
    if (mode != nKeyCustom::MODE_CUSTOM) { return mCommonKeyDefaultManager.isCtrl(kb); }
    return mCommonKeyCustomManager[mCategoryNo].isCtrl(kb);
}

inline u32 sInputManager::isCtrlKeyOn(nKeyCustom::KB_CUSTOM kb) {
    if (checkDisableInputGame(kb)) {
        return 0;
    }
    return isChatMode() ? 0 : sKeyboard::getInstance()->getOn(sKeyboard::KB_CONTROL, mKeyboardCurrentType);
}

inline bool sInputManager::isCustomKeyToggleSetting(nKeyCustom::KB_CUSTOM kb) {
    return isToggleSetting(kb, nKeyCustom::MODE_CUSTOM);
}

inline bool sInputManager::isKbmBothMode(nKeyCustom::KB_CUSTOM kb) {
    return mCommonKeyDefaultManager.isKbmBothMode(kb);
}

inline bool sInputManager::isKbmNoChange(nKeyCustom::KB_CUSTOM kb) {
    return mCommonKeyDefaultManager.isKbmNoChange(kb);
}

inline bool sInputManager::isKeySettingEmpty(nKeyCustom::KB_CUSTOM kb) {
    return !isValidKey(kb, nKeyCustom::MODE_CUSTOM) && !isValidBtn(kb, nKeyCustom::MODE_CUSTOM);
}

inline bool sInputManager::isShift(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode) {
    if (mode != nKeyCustom::MODE_CUSTOM) { return mCommonKeyDefaultManager.isShift(kb); }
    return mCommonKeyCustomManager[mCategoryNo].isShift(kb);
}

inline u32 sInputManager::isShiftKeyOn(nKeyCustom::KB_CUSTOM kb) {
    if (checkDisableInputGame(kb)) {
        return 0;
    }
    return isChatMode() ? 0 : sKeyboard::getInstance()->getOn(sKeyboard::KB_SHIFT, mKeyboardCurrentType);
}

inline bool sInputManager::isToggleSetting(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode) {
    if (mode != nKeyCustom::MODE_CUSTOM) {
        return mCommonKeyDefaultManager.isToggleSetting(kb);
    }
    return mCommonKeyCustomManager[mCategoryNo].isToggleSetting(kb);
}

inline bool sInputManager::isValidBtn(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode) {
    if (mode != nKeyCustom::MODE_CUSTOM) {
        return mCommonKeyDefaultManager.isValidBtn(kb);
    }
    return mCommonKeyCustomManager[mCategoryNo].isValidBtn(kb);
}

inline bool sInputManager::isValidKey(nKeyCustom::KB_CUSTOM kb, nKeyCustom::MODE_TYPE mode) {
    if (mode != nKeyCustom::MODE_CUSTOM) {
        return mCommonKeyDefaultManager.isValidKey(kb);
    }
    return mCommonKeyCustomManager[mCategoryNo].isValidKey(kb);
}

inline bool sInputManager::isValidKeyboard() {
    return getInputMode() == 1 || getInputMode() == 2;
}

inline void sInputManager::main() {
    checkDetectInputDevice();
    MtPoint pos = sMouse::getInstance()->getPosition(mMouseCurrentType);
    MtVector3 mousePos(static_cast<f32>(pos.x), static_cast<f32>(pos.y), 0.0f);
    mMouseMove = MtVector2(static_cast<f32>(sMouse::getInstance()->mState[mMouseCurrentType].ax), static_cast<f32>(sMouse::getInstance()->mState[mMouseCurrentType].ay));
    mMousePos = mousePos;
    mInputModeOld = mInputMode;
}

inline void sInputManager::setSoloExcludeModifierKey(cKeyCustomManager& tmp) {
    // unproven
    tmp.setSoloExcludeModifierKey();
}

inline MtAllocator* sInputManager::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::sInputManager::DTI);
}

inline void sInputManager::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sInputManager::DTI)->memFree(p_addr);
}
