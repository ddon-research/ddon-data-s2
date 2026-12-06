// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "cpKeyCommand.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "cContextPlayerInfo.h"
#include "cDelegate.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "cHumanAction.h"
#include "cStateHuman.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionSelect.h"
#include "cpChargeCtrl.h"
#include "cpComponent.h"
#include "cpInput.h"
#include "cpJob01.h"
#include "cpJob02.h"
#include "cpJob04.h"
#include "cpJob05.h"
#include "cpJob06.h"
#include "cpJob07.h"
#include "cpJob09.h"
#include "cpLockOn.h"
#include "cpOcdCtrl.h"
#include "cpStateManager.h"
#include "cpThinkBase.h"
#include "cpjob10.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "nKeyCommand.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sInputManager.h"
#include "../../XFramework/sKeyboard.h"
#include "sLockOnManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sPadExt.h"
#include "sPlayerManager.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nKeyCommand::stKeyCommand NoActiveCommand[2] = {
    {0, 4294967295, 0, 0, 0, 1, 8192, 0, 65535, 1, 150, 0, 255, true},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

const MtDTI& cpKeyCommand::getDTI() const {
    return cpKeyCommand::DTI;
}

void* cpKeyCommand::operator new(size_t sz, u32 align) {
    return cpKeyCommand::getAllocator()->memAlloc(sz, align, cpKeyCommand::DTI.getID());
}

cpKeyCommand::cpKeyCommand() {
    DDON_STUB("cpKeyCommand::cpKeyCommand")
    /* stub */
}

__attribute__((noinline)) cpKeyCommand::~cpKeyCommand() {
    DDON_STUB("cpKeyCommand::~cpKeyCommand")
    /* stub */
}

void cpKeyCommand::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

__attribute__((weak)) void cpKeyCommand::setup() {
    DDON_STUB("cpKeyCommand::setup")
    /* stub */
}

void cpKeyCommand::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

void cpKeyCommand::move() {
    mIsCanceled = false;
}

__attribute__((weak)) u32 cpKeyCommand::callbackGetAction() {
        this->mCtrlFlag = 0;
        u32 ActNo = this->checkCommand();
        if (ActNo != 0xffffffffu) {
            this->callbackGetQuat(ActNo);
        }
        this->mCtrlFlag = 0;
        return ActNo;
}

__attribute__((weak)) MtQuaternion cpKeyCommand::callbackGetQuat(u32 actNo) {
    DDON_STUB("cpKeyCommand::callbackGetQuat")
    __builtin_unreachable();
}

void cpKeyCommand::callbackUpdate() {
    // Approximate from the ELF
    if (mpModel == nullptr) {
        return;
    }
    cpActionManager* pCpActMgr = mpModel->getActMgrPtr();
    if (pCpActMgr == nullptr) {
        return;
    }
    u32 ActNo = pCpActMgr->getActionNo();
    const cActParam* pActParam = pCpActMgr->getActParam(ActNo);
    if (pActParam != nullptr) {
        if (pActParam->getTurnType() == 0) {
            mKeyCommandFinalQuat.x = mpModel->mQuat.x;
            mKeyCommandFinalQuat.y = mpModel->mQuat.y;
            mKeyCommandFinalQuat.z = mpModel->mQuat.z;
            mKeyCommandFinalQuat.w = mpModel->mQuat.w;
        } else {
            if (pActParam->getTurnType() == 1) {
                if (mpModel->getInputPtr()->mMoveInfo.speed > 0.2f) {
                    MtQuaternion frame56(nDDOMath::calcQuaternionFromRotationY(mpModel->getInputPtr()->mMoveInfo.angle));
                    mKeyCommandFinalQuat.x = frame56.x;
                    mKeyCommandFinalQuat.y = frame56.y;
                    mKeyCommandFinalQuat.z = frame56.z;
                    mKeyCommandFinalQuat.w = frame56.w;
                } else {
                    mKeyCommandFinalQuat.x = mpModel->mQuat.x;
                    mKeyCommandFinalQuat.y = mpModel->mQuat.y;
                    mKeyCommandFinalQuat.z = mpModel->mQuat.z;
                    mKeyCommandFinalQuat.w = mpModel->mQuat.w;
                }
            }
        }
    } else {
        mKeyCommandFinalQuat.x = mpModel->mQuat.x;
        mKeyCommandFinalQuat.y = mpModel->mQuat.y;
        mKeyCommandFinalQuat.z = mpModel->mQuat.z;
        mKeyCommandFinalQuat.w = mpModel->mQuat.w;
    }
}

__attribute__((weak)) void cpKeyCommand::callbackClearReserveAct() {
    DDON_STUB("cpKeyCommand::callbackClearReserveAct")
    /* stub */
}

void cpKeyCommand::setCommandTbl(s32 bank, nKeyCommand::stKeyCommand* pTbl) {
    mpCommandTbl[bank] = pTbl;
}

__attribute__((weak)) bool cpKeyCommand::checkCustomHoldOFF(s32 CustomSkillID, bool check_lr) {
    DDON_STUB("cpKeyCommand::checkCustomHoldOFF")
    return {};
}

__attribute__((weak)) bool cpKeyCommand::checkCustomContinueTrg(s32 CustomSkillID) {
    DDON_STUB("cpKeyCommand::checkCustomContinueTrg")
    return {};
}

s32 cpKeyCommand::getLeftStickRelativeAngleFB() const {
    return static_cast<s32>(mpInput->getLeftStickRelativeAngleFB());
}

void cpKeyCommand::setActiveCheckCommand(bool flag, cpKeyCommand::ACT_CHECK_CMD_PRI prio) {
    if (prio >= mActCheckCmdPriority) {
        mIsActiveCheckCommand = flag;
        if (flag) {
            mActCheckCmdPriority = CHECK_CMD_PRI_NONE;
        } else {
            mActCheckCmdPriority = prio;
        }
    }
}

__attribute__((weak)) s32 cpKeyCommand::checkKeyCommandFunction() {
    DDON_STUB("cpKeyCommand::checkKeyCommandFunction")
    return {};
}

__attribute__((weak)) f32 cpKeyCommand::getAngleY() {
    DDON_STUB("cpKeyCommand::getAngleY")
    return {};
}

__attribute__((weak)) f32 cpKeyCommand::getAngleYActBegin(u32 actNo) {
    DDON_STUB("cpKeyCommand::getAngleYActBegin")
    return {};
}

f32 cpKeyCommand::getMoveSpeed() {
    if (getCpInput() != nullptr) {
        if (getCpInput()->mActive) {
            return getCpInput()->mMoveInfo.speed;
        }
    }
    return this->cpThinkBase::getMoveSpeed();
}

u32 cpKeyCommand::getMoveType() {
    if (getCpInput() != nullptr) {
        if (getCpInput()->mActive) {
            return static_cast<u32>(getCpInput()->mMoveInfo.type);
        }
    }
    return this->cpThinkBase::getMoveType();
}

f32 cpKeyCommand::getMoveLvLX() {
    if (getCpInput() != nullptr) {
        if (getCpInput()->mActive) {
            return getCpInput()->mMoveInfo.lvLX;
        }
    }
    return this->cpThinkBase::getMoveLvLX();
}

__attribute__((weak)) bool cpKeyCommand::checkCommandForActPltAN(u32 uActNoSearch, sPadExt::PAD_BTN_TYPE* pBtn) {
    DDON_STUB("cpKeyCommand::checkCommandForActPltAN")
    return {};
}

__attribute__((weak)) bool cpKeyCommand::checkCommandForActPltCS(bool bMainWeapon, nHuman::CUSTOM_SKILL_PALLET csplt, sPadExt::PAD_BTN_TYPE* pBtn, u32 actNo) {
    DDON_STUB("cpKeyCommand::checkCommandForActPltCS")
    return {};
}

__attribute__((weak)) bool cpKeyCommand::checkCommandForActPltEX(u32 funcType, sPadExt::PAD_BTN_TYPE* pBtn) {
    DDON_STUB("cpKeyCommand::checkCommandForActPltEX")
    return {};
}

__attribute__((weak)) u32 cpKeyCommand::checkCommand() {
    DDON_STUB("cpKeyCommand::checkCommand")
    return {};
}

__attribute__((weak)) bool cpKeyCommand::checkCommandTblSub(nKeyCommand::stKeyCommand* pTbl, u32& ActNo, bool check_break) {
    DDON_STUB("cpKeyCommand::checkCommandTblSub")
    return {};
}

__attribute__((weak)) bool cpKeyCommand::checkCondition(nKeyCommand::stKeyCommand* pTbl) {
    DDON_STUB("cpKeyCommand::checkCondition")
    return {};
}

__attribute__((weak)) s32 cpKeyCommand::checkCommandTbl(nKeyCommand::stKeyCommandForFunction* pTbl) {
    DDON_STUB("cpKeyCommand::checkCommandTbl")
    return {};
}

__attribute__((weak)) bool cpKeyCommand::checkButtonTypeSub(u32 PressType, u32 InputType, s32 CustomSkillID) {
    DDON_STUB("cpKeyCommand::checkButtonTypeSub")
    return {};
}

__attribute__((weak)) bool cpKeyCommand::getActPltButtonType(u32 inputType, sPadExt::PAD_BTN_TYPE* pBtn) {
    DDON_STUB("cpKeyCommand::getActPltButtonType")
    return {};
}

__attribute__((weak)) void cpKeyCommand::turnAndLockOn(u32 ActNo, f32 limitAngle) {
    DDON_STUB("cpKeyCommand::turnAndLockOn")
    /* stub */
}

__attribute__((weak)) void cpKeyCommand::turnAndLockOn2() {
    DDON_STUB("cpKeyCommand::turnAndLockOn2")
    /* stub */
}

__attribute__((weak)) bool cpKeyCommand::checkKeyCommandFunctionActPallet(nHuman::FUNC_TBL_NO func, sPadExt::PAD_BTN_TYPE* pBtn, u32 num) {
    DDON_STUB("cpKeyCommand::checkKeyCommandFunctionActPallet")
    return {};
}

inline cpKeyCommand::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpKeyCommand::MyDTI cpKeyCommand::DTI("cpKeyCommand", &::cpThinkBase::DTI, 688ul, 0u, 0u);

__attribute__((weak)) MtObject* cpKeyCommand::MyDTI::newInstance() const {
    DDON_STUB("cpKeyCommand::MyDTI::newInstance")
    return nullptr;
}

