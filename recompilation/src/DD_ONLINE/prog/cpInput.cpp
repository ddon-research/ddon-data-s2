// Reconstructed from the game's DWARF debug information.
#include <new>
#include <ymath.h>
#include "cpInput.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cContextPlayerInfo.h"
#include "cDelegate.h"
#include "cKeyCustom.h"
#include "cLeverGacha.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpInputKeyboard.h"
#include "cpInputPad.h"
#include "cpSequenceCtrl.h"
#include "cpStateManager.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nKeyCustom.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sGUI.h"
#include "sGame.h"
#include "sInputManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "uDDOModel.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpInput::getDTI() const {
    return cpInput::DTI;
}

void* cpInput::operator new(size_t sz, u32 align) {
    return cpInput::getAllocator()->memAlloc(sz, align, cpInput::DTI.getID());
}

cpInput::cpInput() {
    DDON_STUB("cpInput::cpInput")
    /* stub */
}

cpInput::~cpInput() {
    // Approximate from the ELF
}

void cpInput::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

__attribute__((weak)) void cpInput::setup() {
    DDON_STUB("cpInput::setup")
    /* stub */
}

void cpInput::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

__attribute__((weak)) void cpInput::updateInput() {
    DDON_STUB("cpInput::updateInput")
    /* stub */
}

__attribute__((weak)) cpInput::STICK_ANGLE_TYPE cpInput::getLeftStickAngle() const {
    DDON_STUB("cpInput::getLeftStickAngle")
    return {};
}

cpInput::STICK_ANGLE_TYPE cpInput::getLeftStickRelativeAngle() const {
    if (mMoveInfo.type != 0) {
        if (0.78539824f >= __builtin_fabsf(mMoveInfo.relativeAngle)) {
            return LV_UP;
        } else {
            if (__builtin_fabsf(mMoveInfo.relativeAngle) >= 2.3561947f) {
                return LV_DOWN;
            } else {
                return static_cast<STICK_ANGLE_TYPE>(!(mMoveInfo.relativeAngle > 0.0f) ? 3 : 4);
            }
        }
    } else {
        return LV_NONE;
    }
}

cpInput::STICK_ANGLE_TYPE cpInput::getLeftStickRelativeAngleFB() const {
    if (mMoveInfo.type != 0) {
        return static_cast<STICK_ANGLE_TYPE>(!(_FSin(mMoveInfo.relativeAngle, 1u, 0) >= 0.0f) ? 2 : 1);
    } else {
        return LV_NONE;
    }
}

__attribute__((weak)) void cpInput::startRendaCheck(f32 TimeLimit, u32 MaxCount, cpInput::unBtnInfo btnInfo, f32 TimerSpeed) {
    DDON_STUB("cpInput::startRendaCheck")
    /* stub */
}

__attribute__((weak)) void cpInput::restartRendaCheck(f32 TimeLimit, u32 now_count, u32 MaxCount, cpInput::unBtnInfo btnInfo, f32 TimerSpeed) {
    DDON_STUB("cpInput::restartRendaCheck")
    /* stub */
}

__attribute__((weak)) void cpInput::endRendaCheck() {
    *reinterpret_cast<bool*>(reinterpret_cast<char*>(&mRendaInfo) + 0x0) = false;
    *reinterpret_cast<f32*>(reinterpret_cast<char*>(&mRendaInfo) + 0x4) = 0.0f;
    *reinterpret_cast<f32*>(reinterpret_cast<char*>(&mRendaInfo) + 0x8) = 0.0f;
    *reinterpret_cast<f32*>(reinterpret_cast<char*>(&mRendaInfo) + 0xc) = 1.0f;
    *reinterpret_cast<cpInput::cRendaInfo::DECISION_TYPE*>(reinterpret_cast<char*>(&mRendaInfo) + 0x20) = cpInput::cRendaInfo::DEC_NONE;
    *reinterpret_cast<u64*>(reinterpret_cast<char*>(&mRendaInfo) + 0x18) = 0;
    *reinterpret_cast<u32*>(reinterpret_cast<char*>(&mRendaInfo) + 0x10) = 0;
    *reinterpret_cast<u32*>(reinterpret_cast<char*>(&mRendaInfo) + 0x14) = 0;
}

__attribute__((weak)) void cpInput::resetPadOnTrg() {
    mBtnInfo.on.raw = 0;
    mBtnInfo.trg.raw = 0;
}

__attribute__((weak)) void cpInput::initLeverGacha(s32 count) {
    DDON_STUB("cpInput::initLeverGacha")
    /* stub */
}

bool cpInput::checkLeverGacha() {
    return mLeverGacha.checkLeverGacha(*this, mpModel);
}

bool cpInput::isLeverGachaSuccess() {
    return mLeverGacha.mResult;
}

__attribute__((weak)) bool cpInput::checkCommandList(const cpInput::KEY_CMD_DEF* pCheckCmdList) {
    DDON_STUB("cpInput::checkCommandList")
    return {};
}

void cpInput::startupCheckCommand() {
    mCheckStartIndex = mForcus + ((mForcus <= 1u) ? 14u : 0xFFFFFFFEu);
}

__attribute__((weak)) void cpInput::setupToggleSetting() {
    DDON_STUB("cpInput::setupToggleSetting")
    /* stub */
}

__attribute__((weak)) void cpInput::updateBtnInfoToggle(nKeyCustom::KB_CUSTOM kb) {
    DDON_STUB("cpInput::updateBtnInfoToggle")
    /* stub */
}

void cpInput::clearBowTggle() {
    // Approximate from the ELF
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 144) = (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 144)) & 0xBFFFFFF3u;
}

inline cpInput::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpInput::MyDTI cpInput::DTI("cpInput", &::cpComponent::DTI, 512ul, 0u, 0u);

__attribute__((weak)) MtObject* cpInput::MyDTI::newInstance() const {
    DDON_STUB("cpInput::MyDTI::newInstance")
    return nullptr;
}

bool cpInput::cRendaInfo::isSuccess() const {
    return mDecisionType == DEC_SUCCESS;
}

bool cpInput::cRendaInfo::isFailed() const {
    return mDecisionType == DEC_FAILED;
}

u32 cpInput::cRendaInfo::getNowRendaCount() const {
    return mCount;
}

