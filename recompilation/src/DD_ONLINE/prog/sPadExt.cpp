// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "sPadExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "sInputManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sPad.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sPadExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sPadExt::MyDTI sPadExt::DTI("sPadExt", &::sPad::DTI, 5632ul, 0u, 0u);

inline sPadExt::cPadInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sPadExt::cPadInfo::MyDTI sPadExt::cPadInfo::DTI("sPadExt::cPadInfo", &::MtObject::DTI, 776ul, 0u, 0u);

MtObject* sPadExt::MyDTI::newInstance() const {
    return new (16u) sPadExt;
}

void* sPadExt::operator new(size_t sz, u32 align) {
    return sPadExt::getAllocator()->memAlloc(sz, align, sPadExt::DTI.getID());
}

MtObject* sPadExt::cPadInfo::MyDTI::newInstance() const {
    return new (16u) sPadExt::cPadInfo;
}

sPadExt::sPadExt() : sPad(0u) {
    mPrevTimer = 0;
    mDeltaTime = 0;
    mPadInfo[0].mPadId = 0;
    mPadInfo[0].mIsEnable = false;
    mGamePadId = 0;
    mIsIgnore = false;
    mIgnoreTimer = 0;
    mPadInfo[0].mIsVibEnable = true;
    mPad[0].Info.Input_attr = mPad[0].Info.Input_attr & 0xFFFFFFFDu;
    mPad[1].Info.Input_attr = mPad[1].Info.Input_attr & 0xFFFFFFFDu;
    mPad[2].Info.Input_attr = mPad[2].Info.Input_attr & 0xFFFFFFFDu;
    mPad[3].Info.Input_attr = mPad[3].Info.Input_attr & 0xFFFFFFFDu;
    mIsRemotePlay = false;
    mIsAutoRunButtonHold = false;
    mOldActive = false;
    mIsEnableActiveWindow = false;
    mIsEnableWindowPadNo = false;
    mIsEnableReplaceDC = false;
}

void sPadExt::setGamePad(u32 id) {
    mPadInfo[0].mPadId = id;
    mPadInfo[0].mIsEnable = false;
    mGamePadId = static_cast<s32>(id);
}

void sPadExt::setVibrationEnable(bool flag) {
    for (s32 i = 0; i < 1; i++) {
        mPadInfo[i].setVibrationEnable(flag);
    }
    if (flag) {
        setVibOnAll();
    } else {
        setVibOffAll();
    }
}

sPadExt::~sPadExt() {
}

void sPadExt::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "GamePadId", reinterpret_cast<MT_MFUNC>(&::sPadExt::getGamePadId), reinterpret_cast<MT_MFUNC>(&::sPadExt::setGamePad), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mIsIgnore", &mIsIgnore, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIgnoreTimer", &mIgnoreTimer, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDeltaTime", &mDeltaTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPadInfo", static_cast<MtObject*>(&mPadInfo[0]), 32u, 1u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsEnableReplaceDC", &mIsEnableReplaceDC, 0u, 0u);
    this->sPad::createProperty(s);
}

static auto ddon_emit_0x01ac8a20 __attribute__((used)) = &sPadExt::getGamePadId;

void sPadExt::reset() {
}

void sPadExt::move() {
    updateDeltaTime();
    if (!mOldActive) {
        setVibOnAll();
    }
    sPad::move();
    updateIgnore();
    mOldActive = true;
    for (u32 i = 0; i < 1; i++) {
        mPadInfo[i].update();
        mPadInfo[i].updateVibration(mDeltaTime);
    }
    mIsRemotePlay = sPad::isRemotePlay(0);
    if (mIsAutoRunButtonHold) {
        cPadInfo* p_pad = &mPadInfo[GAME_PAD];
        if (!(p_pad->getBtnInfoOn() & 0x400)) {
            mIsAutoRunButtonHold = false;
        }
    }
}

void sPadExt::cPadInfo::stopVibration() {
    initVibration();
    if (mPadEnableId == INVALID_PAD_ID) {
        return;
    }
    sPad::getInstance()->getPad(mPadEnableId).stopVib();
}

void sPadExt::cPadInfo::clear(bool flag) {
    if (!flag) {
        mPadEnableId = 0xFFFF;
    }
    mRepTimer = 0.0f;
    mAclTimer = 0.0f;
    mBtn.acl = 0;
    mBtn.rel = 0;
    mBtn.rep = 0;
    mBtn.on = 0;
    mBtn.trg = 0;
    mSensor.z = 0.0f;
    mSensor.g = 0.0f;
    mSensor.x = 0.0f;
    mSensor.y = 0.0f;
    mPress.L3 = 0.0f;
    mPress.R3 = 0.0f;
    mPress.R2 = 0.0f;
    mPress.Select = 0.0f;
    mPress.L2 = 0.0f;
    mPress.R1 = 0.0f;
    mPress.Rleft = 0.0f;
    mPress.L1 = 0.0f;
    mPress.Rright = 0.0f;
    mPress.Rdown = 0.0f;
    mPress.Lleft = 0.0f;
    mPress.Rup = 0.0f;
    mPress.Lright = 0.0f;
    mPress.Ldown = 0.0f;
    mAnlg[1].y = 0.0f;
    mPress.Lup = 0.0f;
    mAnlg[0].y = 0.0f;
    mAnlg[1].x = 0.0f;
    mBtnUDRL.acl = 0;
    mAnlg[0].x = 0.0f;
    mBtnUDRL.rel = 0;
    mBtnUDRL.rep = 0;
    mBtnUDRL.on = 0;
    mBtnUDRL.trg = 0;
}

void sPadExt::cPadInfo::update() {
    static const u32 udrlBtnTbl[4][3] = {
        { sPad::Lup, sPad::ALup, sPad::Ldown },
        { sPad::Ldown, sPad::ALdown, sPad::Lup },
        { sPad::Lright, sPad::ALright, sPad::Lleft },
        { sPad::Lleft, sPad::ALleft, sPad::Lright },
    };
    u32 padId = mPadId;
    if (mPadSetting[UI_DECIDE] != static_cast<sPadExt*>(sPad::getInstance())->getDecideButton()) {
        mPadSetting[UI_DECIDE] = static_cast<sPadExt*>(sPad::getInstance())->getDecideButton();
    }
    if (mPadSetting[UI_CANCEL] != static_cast<sPadExt*>(sPad::getInstance())->getCancelButton()) {
        mPadSetting[UI_CANCEL] = static_cast<sPadExt*>(sPad::getInstance())->getCancelButton();
    }
    if (static_cast<sPadExt*>(sPad::getInstance())->isIgnore() || static_cast<sPadExt*>(sPad::getInstance())->mIgnoreTimer > 0) {
        clear(false);
        return;
    }
    if (!sPad::getInstance()->isPhysical(padId) || static_cast<sPadExt*>(sPad::getInstance())->mPad[padId].Info.Kind == sPad::KIND_NONE) {
        setEnable(false);
        clear(false);
        return;
    }
    sPad::Pad& pad = static_cast<sPadExt*>(sPad::getInstance())->mPad[padId];
    if (mPadEnableId != padId) {
        initVibration();
        mPadEnableId = padId;
    }
    setEnable(true);
    mIsFake = false;
    mBtn.old = mBtn.on;
    mBtn.on = pad.getOn();
    mBtn.trg = pad.getTrigger();
    mBtn.rel = pad.getRelease();
    mBtn.rep = 0;
    mBtn.acl = 0;
    if (mBtn.trg || mBtn.rel) {
        mBtn.rep = mBtn.on & mBtn.trg;
        mBtn.acl = mBtn.on & mBtn.trg;
        mRepTimer = 12.0f;
        mAclTimer = 42.0f;
    } else if (mBtn.on) {
        mRepTimer -= sMain::getInstance()->getDeltaTime();
        if (mRepTimer <= 0.0f) {
            mBtn.rep = mBtn.on;
            mBtn.acl = mBtn.on;
            mRepTimer = 3.0f;
        }
        mAclTimer -= sMain::getInstance()->getDeltaTime();
        if (mAclTimer <= 0.0f) {
            mBtn.acl = mBtn.on;
            mAclTimer = 1.0f;
        }
    }
    u32 btnOn = mBtn.on;
    if (btnOn & (sPad::Lup | sPad::Lright | sPad::Ldown | sPad::Lleft)) {
        btnOn &= ~(sPad::ALup | sPad::ALright | sPad::ALdown | sPad::ALleft);
    }
    mBtnUDRL.on = 0;
    mBtnUDRL.trg = 0;
    mBtnUDRL.rel = 0;
    mBtnUDRL.rep = 0;
    mBtnUDRL.acl = 0;
    for (s32 i = 0; i < 4; i++) {
        if (btnOn & udrlBtnTbl[i][0]) {
            mBtnUDRL.on |= udrlBtnTbl[i][0];
            if (mBtn.trg & udrlBtnTbl[i][0]) {
                mBtnUDRL.trg |= udrlBtnTbl[i][0];
            }
            if (mBtn.rep & udrlBtnTbl[i][0]) {
                mBtnUDRL.rep |= udrlBtnTbl[i][0];
            }
            if (mBtn.acl & udrlBtnTbl[i][0]) {
                mBtnUDRL.acl |= udrlBtnTbl[i][0];
            }
        } else if (btnOn & udrlBtnTbl[i][1]) {
            mBtnUDRL.on |= udrlBtnTbl[i][0];
            if (mBtn.trg & udrlBtnTbl[i][1]) {
                mBtnUDRL.trg |= udrlBtnTbl[i][0];
            }
            if (mBtn.rep & udrlBtnTbl[i][1]) {
                mBtnUDRL.rep |= udrlBtnTbl[i][0];
            }
            if (mBtn.acl & udrlBtnTbl[i][1]) {
                mBtnUDRL.acl |= udrlBtnTbl[i][0];
            }
        } else if (mBtn.rel & (udrlBtnTbl[i][0] | udrlBtnTbl[i][1])) {
            mBtnUDRL.rel |= udrlBtnTbl[i][0];
        }
    }
    mAnlg[LEFT].x = static_cast<f32>(pad.Data.Lx) / 32767.0f;
    mAnlg[LEFT].y = static_cast<f32>(pad.Data.Ly) / 32767.0f;
    mAnlg[RIGHT].x = static_cast<f32>(pad.Data.Rx) / 32767.0f;
    mAnlg[RIGHT].y = static_cast<f32>(pad.Data.Ry) / 32767.0f;
    mPress.L2 = static_cast<f32>(pad.getTriggerL()) / 255.0f;
    mPress.R2 = static_cast<f32>(pad.getTriggerR()) / 255.0f;
    mPress.Lup = ((mBtn.on & sPad::Lup) == 0) ? 0.0f : 1.0f;
    mPress.Lright = ((mBtn.on & sPad::Lright) == 0) ? 0.0f : 1.0f;
    mPress.Ldown = ((mBtn.on & sPad::Ldown) == 0) ? 0.0f : 1.0f;
    mPress.Lleft = ((mBtn.on & sPad::Lleft) == 0) ? 0.0f : 1.0f;
    mPress.Rup = ((mBtn.on & sPad::Rup) == 0) ? 0.0f : 1.0f;
    mPress.Rright = ((mBtn.on & sPad::Rright) == 0) ? 0.0f : 1.0f;
    mPress.Rdown = ((mBtn.on & sPad::Rdown) == 0) ? 0.0f : 1.0f;
    mPress.Rleft = ((mBtn.on & sPad::Rleft) == 0) ? 0.0f : 1.0f;
    mPress.L1 = ((mBtn.on & sPad::LB) == 0) ? 0.0f : 1.0f;
    mPress.R1 = ((mBtn.on & sPad::RB) == 0) ? 0.0f : 1.0f;
    mPress.Select = ((mBtn.on & sPad::Select) == 0) ? 0.0f : 1.0f;
    mPress.L3 = ((mBtn.on & sPad::LS) == 0) ? 0.0f : 1.0f;
    mPress.R3 = ((mBtn.on & sPad::RS) == 0) ? 0.0f : 1.0f;
    mSensor.x = 0.0f;
    mSensor.y = 0.0f;
    mSensor.z = 0.0f;
    mSensor.g = 0.0f;
}

u32 sPadExt::cPadInfo::getBtnInfoOn() const {
    if (!sInputManager::getInstance()->isDisableInputGame()) {
        return mBtn.on;
    } else {
        return 0;
    }
}

void sPadExt::initRepeat() {
    mSysRepeadStDefault = static_cast<unsigned int>(static_cast<long>(12000.0f / sMain::getInstance()->getFps()));
    mSysRepeadNxDefault = static_cast<unsigned int>(static_cast<long>(3000.0f / sMain::getInstance()->getFps()));
    setRepeat(0u, static_cast<unsigned int>(static_cast<long>(12000.0f / sMain::getInstance()->getFps())), static_cast<unsigned int>(static_cast<long>(3000.0f / sMain::getInstance()->getFps())));
    setRepeat(1u, mSysRepeadStDefault, mSysRepeadNxDefault);
    setRepeat(2u, mSysRepeadStDefault, mSysRepeadNxDefault);
    setRepeat(3u, mSysRepeadStDefault, mSysRepeadNxDefault);
}

void sPadExt::onAutoRunButtonHold() {
    if (sInputManager::getInstance()->getInputMode() != 0) {
        return;
    }
    mIsAutoRunButtonHold = true;
}

sPadExt::cPadInfo::~cPadInfo() {
}

void sPadExt::cPadInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mPadId", &mPadId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPadEnableId", &mPadEnableId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsEnable", &mIsEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsVibEnable", &mIsVibEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRepTimer", &mRepTimer, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAclTimer", &mAclTimer, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBtn.on", &mBtn.on, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBtn.trg", &mBtn.trg, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBtn.rel", &mBtn.rel, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBtn.rep", &mBtn.rep, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBtn.acl", &mBtn.acl, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBtnUDRL.on", &mBtnUDRL.on, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBtnUDRL.trg", &mBtnUDRL.trg, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBtnUDRL.rel", &mBtnUDRL.rel, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBtnUDRL.rep", &mBtnUDRL.rep, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBtnUDRL.acl", &mBtnUDRL.acl, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAnlg[LEFT].x", &mAnlg[0].x, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAnlg[LEFT].y", &mAnlg[0].y, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAnlg[RIGHT].x", &mAnlg[1].x, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAnlg[RIGHT].y", &mAnlg[1].y, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPress.Lup", &mPress.Lup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPress.Lright", &mPress.Lright, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPress.Ldown", &mPress.Ldown, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPress.Lleft", &mPress.Lleft, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPress.Rup", &mPress.Rup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPress.Rright", &mPress.Rright, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPress.Rdown", &mPress.Rdown, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPress.Rleft", &mPress.Rleft, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPress.L1", &mPress.L1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPress.L2", &mPress.L2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPress.R1", &mPress.R1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPress.R2", &mPress.R2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPress.Select", &mPress.Select, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPress.L3", &mPress.L3, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPress.R3", &mPress.R3, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSensor.x", &mSensor.x, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSensor.y", &mSensor.y, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSensor.z", &mSensor.z, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSensor.g", &mSensor.g, 0u, 0u);
}

u32 sPadExt::cPadInfo::getPadSetting(sPadExt::PAD_BTN_TYPE button) {
    if (button <= 56) {
        return mPadSetting[button];
    } else {
        return 63;
    }
}

u32 sPadExt::cPadInfo::getBtnInfoTrg() const {
    if (!sInputManager::getInstance()->isDisableInputGame()) {
        return mBtn.trg;
    } else {
        return 0;
    }
}

f32 sPadExt::cPadInfo::getAnlgInfoLx() const {
    if (!sInputManager::getInstance()->isDisableInputGame()) {
        return mAnlg[0].x;
    } else {
        return 0.0f;
    }
}

f32 sPadExt::cPadInfo::getAnlgInfoLy() const {
    if (!sInputManager::getInstance()->isDisableInputGame()) {
        return mAnlg[0].y;
    } else {
        return 0.0f;
    }
}

f32 sPadExt::cPadInfo::getAnlgInfoRx() const {
    if (!sInputManager::getInstance()->isDisableInputGame()) {
        return mAnlg[1].x;
    } else {
        return 0.0f;
    }
}

f32 sPadExt::cPadInfo::getAnlgInfoRy() const {
    if (!sInputManager::getInstance()->isDisableInputGame()) {
        return mAnlg[1].y;
    } else {
        return 0.0f;
    }
}

bool sPadExt::isTrgCheck(sPadExt::PAD_BTN_TYPE button, u32 pad_id) {
    if (button < PAD_BTN_TYPE_MAX) {
        if (sInputManager::getInstance()->isDisableInputGame()) {
            return false;
        }
        if (sInputManager::getInstance()->isDisableInputGameByPauseMenu()) {
            switch (button) {
                case STG_JUMP:
                case STG_ATTACK_0:
                case STG_ATTACK_1:
                case STG_ATTACK_2:
                case STG_ATTACK_3:
                case STG_TOUCH:
                case STG_MAIN_WEP:
                case STG_SUB_WEP:
                case STG_LOCK_ON:
                case STG_LIFT:
                case STG_THROWING:
                case STG_THROWING_AWAY:
                case STG_CAM_RESET:
                case STG_STAT_CHANGE:
                case STG_SHOT:
                case STG_CHG_MODE:
                case STG_ORDER_CMC_UP:
                case STG_ORDER_CMC_DOWN:
                case STG_ORDER_CMC_LEFT:
                case STG_ORDER_CMC_RIGHT:
                    return false;
                default:
                    break;
            }
        }
        return mPadInfo[GAME_PAD].checkPadSys(button, PAD_TRG);
    }
    if (sInputManager::getInstance()->isDisableInputGame()) {
        return false;
    }
    return mPadInfo[GAME_PAD].checkPadUDRLSys(button, PAD_TRG);
}

bool sPadExt::isOnCheck(sPadExt::PAD_BTN_TYPE button, u32 pad_id) {
    if (button < PAD_BTN_TYPE_MAX) {
        if (sInputManager::getInstance()->isDisableInputGame()) {
            return false;
        }
        if (sInputManager::getInstance()->isDisableInputGameByPauseMenu()) {
            switch (button) {
                case STG_JUMP:
                case STG_ATTACK_0:
                case STG_ATTACK_1:
                case STG_ATTACK_2:
                case STG_ATTACK_3:
                case STG_TOUCH:
                case STG_MAIN_WEP:
                case STG_SUB_WEP:
                case STG_LOCK_ON:
                case STG_LIFT:
                case STG_THROWING:
                case STG_THROWING_AWAY:
                case STG_CAM_RESET:
                case STG_STAT_CHANGE:
                case STG_SHOT:
                case STG_CHG_MODE:
                case STG_ORDER_CMC_UP:
                case STG_ORDER_CMC_DOWN:
                case STG_ORDER_CMC_LEFT:
                case STG_ORDER_CMC_RIGHT:
                    return false;
                default:
                    break;
            }
        }
        return mPadInfo[GAME_PAD].checkPadSys(button, PAD_ON);
    }
    if (sInputManager::getInstance()->isDisableInputGame()) {
        return false;
    }
    return mPadInfo[GAME_PAD].checkPadUDRLSys(button, PAD_ON);
}

const MtDTI& sPadExt::getDTI() const {
    return sPadExt::DTI;
}

void sPadExt::clearInputData() {
    mPad[0].initData();
    mPad[0].initVib();
    mPad[1].initData();
    mPad[1].initVib();
    mPad[2].initData();
    mPad[2].initVib();
    mPad[3].initData();
    mPad[3].initVib();
    mPadInfo[0].mRepTimer = 0.0f;
    mPadInfo[0].mAclTimer = 0.0f;
    mPadInfo[0].mBtn.acl = 0;
    mPadInfo[0].mBtn.rel = 0;
    mPadInfo[0].mBtn.rep = 0;
    mPadInfo[0].mBtn.on = 0;
    mPadInfo[0].mBtn.trg = 0;
    mPadInfo[0].mSensor.z = 0.0f;
    mPadInfo[0].mSensor.g = 0.0f;
    mPadInfo[0].mSensor.x = 0.0f;
    mPadInfo[0].mSensor.y = 0.0f;
    mPadInfo[0].mPress.L3 = 0.0f;
    mPadInfo[0].mPress.R3 = 0.0f;
    mPadInfo[0].mPress.R2 = 0.0f;
    mPadInfo[0].mPress.Select = 0.0f;
    mPadInfo[0].mPress.L2 = 0.0f;
    mPadInfo[0].mPress.R1 = 0.0f;
    mPadInfo[0].mPress.Rleft = 0.0f;
    mPadInfo[0].mPress.L1 = 0.0f;
    mPadInfo[0].mPress.Rright = 0.0f;
    mPadInfo[0].mPress.Rdown = 0.0f;
    mPadInfo[0].mPress.Lleft = 0.0f;
    mPadInfo[0].mPress.Rup = 0.0f;
    mPadInfo[0].mPress.Lright = 0.0f;
    mPadInfo[0].mPress.Ldown = 0.0f;
    mPadInfo[0].mAnlg[1].y = 0.0f;
    mPadInfo[0].mPress.Lup = 0.0f;
    mPadInfo[0].mAnlg[0].y = 0.0f;
    mPadInfo[0].mAnlg[1].x = 0.0f;
    mPadInfo[0].mBtnUDRL.acl = 0;
    mPadInfo[0].mAnlg[0].x = 0.0f;
    mPadInfo[0].mBtnUDRL.rel = 0;
    mPadInfo[0].mBtnUDRL.rep = 0;
    mPadInfo[0].mBtnUDRL.on = 0;
    mPadInfo[0].mBtnUDRL.trg = 0;
}

u32 sPadExt::getDecideButton() const {
    if (mIsEnableReplaceDC) {
        return mCancelButton;
    } else {
        return mDecideButton;
    }
}

u32 sPadExt::getCancelButton() const {
    if (mIsEnableReplaceDC) {
        return mDecideButton;
    } else {
        return mCancelButton;
    }
}

const MtDTI& sPadExt::cPadInfo::getDTI() const {
    return sPadExt::cPadInfo::DTI;
}

