// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "sPad.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cSystem.h"
#include "../generated/shared/pad.h"
#include "sApp.h"
#include "sMain.h"
#include "sRender.h"
#include "sUserManager.h"
#include "sVibration.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using __int32_t = int;
using int32_t = __int32_t;
extern "C" int scePadGetControllerInformation(int32_t, ScePadControllerInformation*);
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int scePadSetVibration(int32_t, const ScePadVibrationParam*);

sPad* sPad::mpInstance;

MtObject* sPad::Pad::MyDTI::newInstance() const {
    return new (16u) Pad;
}

sPad::Pad::~Pad() {
    close();
}

MtUI* sPad::Pad::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void sPad::Pad::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "detect", static_cast<MT_MFUNC>(&::sPad::Pad::detect), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Be_flag", &Info.Be_flag, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Rno", &Info.Rno, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Pad_no", &Info.Pad_no, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Kind", &Info.Kind, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Socket_no", &Info.Socket_no, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Ability", &Info.Ability, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Input_attr", &Info.Input_attr, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "connectType", &Info.connectionType, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Analog_free", &Free.Analog_free, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Analog_cross_free", &Free.Analog_cross_free, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Trigger_free", &Free.Trigger_free, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Press_free", &Free.Press_free, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "On", &Data.On, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Old", &Data.Old, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Trg", &Data.Trg, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Rel", &Data.Rel, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Chg", &Data.Chg, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Rep", &Data.Rep, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Rx", &Data.Rx, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Ry", &Data.Ry, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Rz/RT", &Data.Rz, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Lx", &Data.Lx, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Ly", &Data.Ly, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Lz/LT", &Data.Lz, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "L2", &Data.analogButton.x, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "R2", &Data.analogButton.y, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "SensorAcceleration", &Data.acceleration, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "SensorAngularVelocity", &Data.angularVelocity, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "SensorOrientation", &Data.orientation, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "TouchData[0]", &Data.touch[0], 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "TouchData[1]", &Data.touch[1], 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U16, "RepeatStartTime", reinterpret_cast<MT_MFUNC>(&::sPad::Pad::getRepeatStart), reinterpret_cast<MT_MFUNC>(&::sPad::Pad::setRepeatStart), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U16, "RepeatTime", reinterpret_cast<MT_MFUNC>(&::sPad::Pad::getRepeatTime), reinterpret_cast<MT_MFUNC>(&::sPad::Pad::setRepeatTime), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "VibLow", static_cast<MT_MFUNC>(&::sPad::Pad::vibLow), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "VibHigh", static_cast<MT_MFUNC>(&::sPad::Pad::vibHigh), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "VibStop", static_cast<MT_MFUNC>(&::sPad::Pad::stopVib), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVibTime", &mVibTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVibStartValue", &mVibStartValue, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVibEndValue", &mVibEndValue, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTriggerVibLow", &mTriggerVibLow, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTriggerVibHigh", &mTriggerVibHigh, 0u, 0u);
}

void sPad::Pad::detect() {
    (sPad::mpInstance)->sPad::open(Info.Pad_no, 8u);
}

u16 sPad::Pad::getRepeatStart() const {
    return Repeat.Start;
}

void sPad::Pad::setRepeatStart(u16 n) {
    u16 t = Repeat.Start - Repeat.Next2;
    Repeat.Start = n;
    Repeat.Next2 = n - ((t < n) ? t : 0);
}

u16 sPad::Pad::getRepeatTime() const {
    return static_cast<unsigned short>(Repeat.Start + (Repeat.Next2 * 0xFFFF));
}

void sPad::Pad::setRepeatTime(u16 n) {
    Repeat.Next2 = static_cast<unsigned short>(Repeat.Start + (((n < Repeat.Start) ? n : static_cast<u16>(0)) * 0xFFFF));
}

void sPad::Pad::vibLow() {
    setVibList(&Vib.List_low[0], mVibStartValue, mVibEndValue, mVibTime);
    mTriggerVibLow = false;
}

void sPad::Pad::vibHigh() {
    setVibList(&Vib.List_high[0], mVibStartValue, mVibEndValue, mVibTime);
    mTriggerVibHigh = false;
}

void sPad::Pad::stopVib() {
    mRequestVib = 1;
}

void sPad::Pad::setVibList(sPad::PAD_VIB_LIST* pList_top, u16 start_value, u16 end_value, u16 time) {
    s32 start = start_value << 8;
    s32 end = end_value << 8;
    if (time == 0) {
        return;
    }
    s32 msec = (f32)time * 1000.0f / sMain::getInstance()->mFps;
    s32 add = (end - start) / msec;
    sPad::PAD_VIB_LIST* pList = pList_top;
    for (s32 i = 0; i < 8; i++) {
        if (pList->Be_flag == 0) {
            pList->Be_flag = 1;
            pList->Value = start;
            pList->MilliSec = msec;
            pList->Add = add;
            return;
        }
        pList++;
    }
    s32 minv = msec;
    s32 min_no = -1;
    pList = pList_top;
    for (s32 i = 0; i < 8; i++) {
        if (pList->MilliSec < minv) {
            minv = pList->MilliSec;
            min_no = i;
        }
        pList++;
    }
    if (min_no == -1) {
        return;
    }
    pList = &pList_top[min_no];
    pList->Be_flag = 1;
    pList->Value = start;
    pList->MilliSec = msec;
    pList->Add = add;
}

void sPad::Pad::initData() {
    memset(&Data, 0, 144ul);
}

void sPad::Pad::initVib() {
    memset(static_cast<void*>(&Vib), 0, 268ul);
}

bool sPad::open(u32 pad_no, u32 input_attr) {
    if (pad_no >= 4) {
        return false;
    }
    Pad* pPadWk = &mPad[pad_no];
    if (pPadWk->Info.Kind != KIND_NONE) {
        pPadWk->close();
    }
    u32 backup_padno = pPadWk->Info.Pad_no;
    pPadWk->Info.Pad_no = pad_no;
    u32 backup_index = pPadWk->Info.Socket_no;
    pPadWk->Info.Socket_no = pad_no;
    if (sUserManager::getInstance()->isPadConnected(pad_no)) {
        pPadWk->Info.Ability = ABILITY_ANALOG | ABILITY_VIB | ABILITY_FFB | ABILITY_WIRELESS | ABILITY_VOICE | ABILITY_SENSOR | ABILITY_TOUCHPANEL;
        pPadWk->Info.Kind = KIND_PS4PAD;
        pPadWk->Info.Rno = 1;
    }
    if (pPadWk->Info.Kind != KIND_NONE) {
        pPadWk->Info.Be_flag = 1;
        pPadWk->Info.Input_attr = input_attr;
        pPadWk->Info.Pad_no = pad_no;
        pPadWk->initData();
        setRepeat(pad_no, mSysRepeadStDefault, mSysRepeadNxDefault);
        pPadWk->initVib();
        return true;
    }
    pPadWk->Info.Input_attr = input_attr;
    pPadWk->Info.Be_flag = (input_attr & INPUT_ATTR_AUTO_DETECT) != 0;
    pPadWk->Info.Socket_no = backup_index;
    pPadWk->Info.Pad_no = backup_padno;
    return false;
}

MtObject* sPad::MyDTI::newInstance() const {
    u32 t0;
    // workaround
    return new (MtMemoryAllocator::getAllocator(sPad::DTI)->memAlloc(sizeof(sPad), 16u, sPad::DTI.getID())) sPad(t0);
}

sPad::sPad(u32 PlatformAttribute) {
        sPad::mpInstance = this;
        mActive = true;
        for (s32 i = 0; i < 4; i++) {
            mPad[i].Info.Pad_no = i;
        }
        mPrevTimer = 0;
        mDeltaTime = 0;
        mSysRepeadStDefault = 240;
        mSysRepeadNxDefault = 24;
    bool isCross = sApp::getInstance()->getEnterButtonAssign() == sApp::ENTER_BUTTON_ASSIGN_CROSS;
        mDecideButton = isCross ? DECIDE_Xbutton : DECIDE_Obutton;
        mCancelButton = isCross ? CANCEL_Obutton : CANCEL_Xbutton;
        for (s32 i = 0; i < 4; i++) {
            open(i, 8);
        }
        for (s32 i = 0; i < 4; i++) {
            openSpecPad(i, 8);
        }
        openTVRemoteControl(8);
}

bool sPad::openSpecPad(u32 pad_no, u32 input_attr) {
    if (pad_no >= 4) {
        return false;
    }
    u32 iWk = pad_no;
    Pad* pPadWk = &mPadSpec[iWk];
    if (pPadWk->Info.Kind != KIND_NONE) {
        pPadWk->close();
    }
    u32 backup_padno = pPadWk->Info.Pad_no;
    pPadWk->Info.Pad_no = iWk;
    u32 backup_index = pPadWk->Info.Socket_no;
    pPadWk->Info.Socket_no = iWk;
    if (initPS4PadSpec(pPadWk)) {
        pPadWk->Info.Rno = RNO_READ;
    }
    if (pPadWk->Info.Kind != KIND_NONE) {
        pPadWk->Info.Be_flag = 1;
        pPadWk->Info.Input_attr = input_attr;
        pPadWk->Info.Pad_no = iWk;
        pPadWk->initData();
        setRepeat(iWk);
        pPadWk->initVib();
        return true;
    }
    pPadWk->Info.Input_attr = input_attr;
    if (input_attr & INPUT_ATTR_AUTO_DETECT) {
        pPadWk->Info.Be_flag = 1;
    } else {
        pPadWk->Info.Be_flag = 0;
    }
    pPadWk->Info.Socket_no = backup_index;
    pPadWk->Info.Pad_no = backup_padno;
    return false;
}

bool sPad::openTVRemoteControl(u32 input_attr) {
    sPad::Pad* pPadWk = &mPadSysRemoteControl;
    if (pPadWk->Info.Kind != KIND_NONE) {
        pPadWk->close();
    }
    if (isPadConnected(0, PAD_SYS_REMOTE)) {
        pPadWk->Info.Socket_no = 0;
        pPadWk->Info.Kind = KIND_PS4PAD;
        pPadWk->Info.Rno = 1;
        pPadWk->Info.Ability = ABILITY_WIRELESS;
        pPadWk->Info.Be_flag = 1;
        pPadWk->Info.Input_attr = input_attr;
        pPadWk->Info.Pad_no = 0;
        pPadWk->initData();
        return true;
    }
    pPadWk->Info.Socket_no = 0;
    pPadWk->Info.Pad_no = 0;
    pPadWk->Info.Input_attr = input_attr;
    if (input_attr & INPUT_ATTR_AUTO_DETECT) {
        pPadWk->Info.Be_flag = 1;
    } else {
        pPadWk->Info.Be_flag = 0;
    }
    return false;
}

__attribute__((noinline)) sPad::~sPad() {
    DDON_STUB("sPad::~sPad")
    /* stub */
}

__attribute__((weak)) void sPad::move() {
    DDON_STUB("sPad::move")
    /* stub */
}

__attribute__((weak)) bool sPad::Pad::readPad() {
    DDON_STUB("sPad::Pad::readPad")
    return {};
}

void sPad::moveVib(sPad::Pad* pPadWk, u32 PadNo) {
    if ((pPadWk->Info.Ability & ABILITY_VIB) == 0) {
        return;
    }
    const u32 handle = sUserManager::getInstance()->getPadHandler(pPadWk->Info.Socket_no);
    PAD_VIB* pVib = &pPadWk->Vib;
    if (pPadWk->mRequestVib == Pad::REQUEST_STOP) {
        pPadWk->clearVibList();
        pVib->Vib_result = 0;
        pVib->Vib_retry_flag = 0;
        if (pPadWk->Info.Ability & ABILITY_VIB) {
            ScePadVibrationParam param;
            param.largeMotor = 0;
            param.smallMotor = 0;
            ::scePadSetVibration(handle, &param);
        }
        pPadWk->mRequestVib = Pad::REQUEST_NONE;
        return;
    }
    pPadWk->mRequestVib = Pad::REQUEST_NONE;
    if (pVib->Vib_set_timer != 0) {
        pVib->Vib_set_timer--;
        return;
    }
    pVib->Vib_set_timer = 0;
    const PAD_INFO* pInfo = &pPadWk->Info;
    if (pInfo->Input_attr & INPUT_ATTR_VIB_OFF) {
        return;
    }
    u32 calc_data[2];
    calc_data[0] = calcVibList(pVib->List_high);
    calc_data[1] = calcVibList(pVib->List_low);
    if (sVibration::getInstance() != nullptr && sVibration::getInstance()->isPadVibration(PadNo)) {
        calc_data[0] = sVibration::getInstance()->getPadHighVibration(PadNo, calc_data[0]);
        calc_data[1] = sVibration::getInstance()->getPadLowVibration(PadNo, calc_data[1]);
    }
    u32 vib_set_flag = 0;
    if (pVib->Vib_result == 0) {
        if (calc_data[0] != 0 || calc_data[1] != 0) {
            pVib->Vib_result = 1;
            vib_set_flag = 1;
        } else {
            pVib->Vib_result = 0;
            pVib->Vib_zero_count++;
            if (pVib->Vib_zero_count > 120) {
                pVib->Vib_zero_count = 0;
                calc_data[0] = 0;
                calc_data[1] = 0;
                vib_set_flag = 1;
            }
        }
    } else {
        if (calc_data[0] != 0 || calc_data[1] != 0) {
            pVib->Vib_result = 1;
        } else {
            pVib->Vib_result = 0;
        }
        vib_set_flag = 1;
    }
    if (pVib->Vib_retry_flag != 0) {
        pVib->Vib_retry_flag = 0;
    } else if (vib_set_flag == 0) {
        return;
    }
    pVib->Vib_data[0] = calc_data[0];
    pVib->Vib_data[1] = calc_data[1];
    ScePadVibrationParam param;
    param.largeMotor = calc_data[0];
    param.smallMotor = calc_data[1];
    if (pPadWk->Info.Ability & ABILITY_VIB) {
        const s32 ret = ::scePadSetVibration(handle, &param);
        if (ret != 0) {
            pVib->Vib_retry_flag = 1;
            pVib->Vib_set_timer = 2;
        }
    }
    pVib->Vib_zero_count = 0;
}

__attribute__((weak)) void sPad::cnvPS4Pad(sPad::Pad* pPadWk, ScePadData* read_data) {
    DDON_STUB("sPad::cnvPS4Pad")
    /* stub */
}

void sPad::setRepeat(u32 no, u32 start_time, u32 next_time) {
    mPad[no].Repeat.Start = static_cast<unsigned short>(start_time);
    mPad[no].Repeat.Next2 = static_cast<unsigned short>(start_time + (((start_time < next_time) ? start_time : next_time) * 0xFFFFu));
    mPad[no].Repeat.Timer[20] = 0;
    mPad[no].Repeat.Timer[21] = 0;
    mPad[no].Repeat.Timer[22] = 0;
    mPad[no].Repeat.Timer[23] = 0;
    mPad[no].Repeat.Timer[16] = 0;
    mPad[no].Repeat.Timer[17] = 0;
    mPad[no].Repeat.Timer[18] = 0;
    mPad[no].Repeat.Timer[19] = 0;
    mPad[no].Repeat.Timer[12] = 0;
    mPad[no].Repeat.Timer[13] = 0;
    mPad[no].Repeat.Timer[14] = 0;
    mPad[no].Repeat.Timer[15] = 0;
    mPad[no].Repeat.Timer[8] = 0;
    mPad[no].Repeat.Timer[9] = 0;
    mPad[no].Repeat.Timer[10] = 0;
    mPad[no].Repeat.Timer[11] = 0;
    mPad[no].Repeat.Timer[4] = 0;
    mPad[no].Repeat.Timer[5] = 0;
    mPad[no].Repeat.Timer[6] = 0;
    mPad[no].Repeat.Timer[7] = 0;
    mPad[no].Repeat.Timer[0] = 0;
    mPad[no].Repeat.Timer[1] = 0;
    mPad[no].Repeat.Timer[2] = 0;
    mPad[no].Repeat.Timer[3] = 0;
}

bool sPad::isRemotePlay(u32 user_no) {
    if (user_no <= 3u) {
        u8 t0 = mPad[user_no].Info.Be_flag;
        if (t0 != 0) {
            u8 t1 = mPad[user_no].Info.Kind;
            if (t1 != 0) {
                sUserManager* t2 = sUserManager::mpInstance;
                u32 t3 = mPad[user_no].Info.Socket_no;
                s32 handle = t2->getPadHandler(static_cast<s32>(t3));
                ScePadControllerInformation pInfo;
                s32 ret = scePadGetControllerInformation(handle, &pInfo);
                if (ret > -1) {
                    uint8_t t6 = pInfo.connectionType;
                    mPad[user_no].Info.connectionType = t6;
                    return static_cast<unsigned char>(t6 + 255) <= 1;
                }
            }
        }
    }
    return false;
}

MtUI* sPad::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sPad::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mDecideButton", &mDecideButton, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCancelButton", &mCancelButton, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSysRepeadStDefault", &mSysRepeadStDefault, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSysRepeadNxDefault", &mSysRepeadNxDefault, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPad", static_cast<MtObject*>(&mPad[0]), 288u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mPadSpec", static_cast<MtObject*>(&mPadSpec[0]), 288u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mActive", &mActive, 2u, 0u);
}

const MtDTI& sPad::Pad::getDTI() const {
    return sPad::Pad::DTI;
}

const MtDTI& sPad::getDTI() const {
    return sPad::DTI;
}

void sPad::clearInputData() {
    memset(&mPad[0].Data, 0, 144ul);
    memset(static_cast<void*>(&mPad[0].Vib), 0, 268ul);
    memset(&mPad[1].Data, 0, 144ul);
    memset(static_cast<void*>(&mPad[1].Vib), 0, 268ul);
    memset(&mPad[2].Data, 0, 144ul);
    memset(static_cast<void*>(&mPad[2].Vib), 0, 268ul);
    memset(&mPad[3].Data, 0, 144ul);
    memset(static_cast<void*>(&mPad[3].Vib), 0, 268ul);
}

inline sPad::Pad::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sPad::Pad::MyDTI sPad::Pad::DTI("sPad::Pad", &::MtObject::DTI, 528ul, 0u, 0u);

inline sPad::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sPad::MyDTI sPad::DTI("sPad", &::cSystem::DTI, 4816ul, 0u, 0u);

inline u32 sPad::calcVibList(sPad::PAD_VIB_LIST* pList_top) {
    s32 max = 0;
    for (u32 i = 0; i < 8; i++, pList_top++) {
        if (pList_top->Be_flag != 0) {
            pList_top->MilliSec -= mDeltaTime;
            if (pList_top->MilliSec <= 0) {
                pList_top->Be_flag = 0;
                pList_top->MilliSec = 0;
            }
            pList_top->Value += pList_top->Add * mDeltaTime;
            if (max < pList_top->Value) {
                max = pList_top->Value;
            }
        }
    }
    return max >> 8;
}

inline bool sPad::initPS4PadSpec(sPad::Pad* pPadWk) {
    // unproven
    if (sUserManager::getInstance()->isPadSpecConnected(pPadWk->Info.Socket_no)) {
        pPadWk->Info.Ability = ABILITY_ANALOG | ABILITY_VIB | ABILITY_FFB | ABILITY_WIRELESS | ABILITY_SENSOR;
        pPadWk->Info.Kind = KIND_PS4PAD;
        return true;
    }
    return false;
}

inline bool sPad::isPadConnected(s32 user_no, sPad::PAD_PORT_TYPE type) {
    // unproven
    // workaround
    extern int elf_scePadGetControllerInformation(int32_t, ScePadControllerInformation*) __asm__("scePadGetControllerInformation");
    s32 handle = -1;
    switch (type) {
        case PAD_USER_STD:
            handle = sUserManager::getInstance()->getPadHandler(user_no);
            break;
        case PAD_USER_SPE:
            handle = sUserManager::getInstance()->getPadSpecHandler(user_no);
            break;
        case PAD_SYS_REMOTE:
            handle = sUserManager::getInstance()->getPadRemoteHandler();
            break;
    }
    ScePadControllerInformation info;
    if (elf_scePadGetControllerInformation(handle, &info) != 0) {
        return false;
    }
    return info.connected;
}

inline sPad::Pad::Pad() {
    clearPad();
    initData();
    Free.Analog_free = 0x3fff;
    Free.Analog_cross_free = 0x56;
    Free.Press_free = 8;
    Free.Trigger_free = 0x80;
    mTriggerVibLow = false;
    mTriggerVibHigh = false;
    mVibStartValue = 0x7fff;
    mVibEndValue = 0xffff;
    mVibTime = 60;
    mRequestVib = REQUEST_NONE;
}

inline void sPad::Pad::clearPad() {
    // unproven
    memset(&Info, 0, sizeof(Info));
    memset(&Free, 0, sizeof(Free));
    memset(&Repeat, 0, sizeof(Repeat));
    initVib();
}

inline void sPad::Pad::clearVibList() {
    PAD_VIB_LIST* pList = Vib.List_low;
    for (u32 i = 0; i < 8; i++, pList++) {
        pList->Be_flag = 0;
        pList->Timer = 0;
        pList->MilliSec = 0;
        pList->Value = 0;
        pList->Add = 0;
    }
    pList = Vib.List_high;
    for (u32 i = 0; i < 8; i++, pList++) {
        pList->Be_flag = 0;
        pList->Timer = 0;
        pList->MilliSec = 0;
        pList->Value = 0;
        pList->Add = 0;
    }
}

inline void sPad::Pad::close() {
    Info.Ability = 0;
    Info.connectionType = -1;
    immediateStopVib(false);
    Info.Rno = 0;
    Info.Kind = KIND_NONE;
    initData();
    initVib();
}

inline void sPad::Pad::immediateStopVib(bool bclearVibList) {
    // unproven
    // workaround
    extern int elf_scePadSetVibration(int32_t, const ScePadVibrationParam*) __asm__("scePadSetVibration");
    if (bclearVibList) {
        clearVibList();
    }
    ScePadVibrationParam param;
    param.largeMotor = 0;
    param.smallMotor = 0;
    elf_scePadSetVibration(sUserManager::getInstance()->getPadHandler(Info.Socket_no), &param);
    mRequestVib = REQUEST_NONE;
}

inline void* sPad::Pad::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::sPad::Pad::DTI)->memAlloc(sz, align, ::sPad::Pad::DTI.::MtDTI::getID());
}

