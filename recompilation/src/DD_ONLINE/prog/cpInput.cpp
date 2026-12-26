// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include <ymath.h>
#include "cpInput.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nKeyCustom.h"
#include "../../generated/shared/nSound.constants.h"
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
    mMoveInfo.type = MV_NONE;
    mMoveInfo.angle = 0.0f;
    mMoveInfo.dir = MtVector3::Zero;
    mMoveInfo.speed = 0.0f;
    mMoveInfo.camera_dir = MtVector3::Zero;
    mMoveInfo.lvLX = 0.0f;
    mMoveInfo.lvLY = 0.0f;
    mMoveInfo.lvRX = 0.0f;
    mMoveInfo.lvRY = 0.0f;
    mChantInfo.mvX = 0.0f;
    mChantInfo.mvY = 0.0f;
    mChantInfo.length = 0.0f;
    mUsePad = true;
    mUseKeybord = true;
    mBtnInfo.trg.raw = 0u;
    mBtnInfo.on.raw = 0u;
    mBtnInfo.rel.raw = 0u;
    mBtnInfo.old.raw = 0u;
    mBtnInfo.tgl.raw = 0u;
    mToggleSetting.raw = 0u;
    mToggleSeesaw[0] = mToggleSeesaw[1] = -1;
    mpModel = nullptr;
    mKeyCmdStack.fill(KCD_NONE);
    mOldKeyCmd = KCD_NONE;
    mForcus = 0u;
    mCheckStartIndex = 0u;
}

cpInput::~cpInput() {
    // Approximate from the ELF
}

void cpInput::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

void cpInput::setup() {
    this->cpComponent::setup();
    mpModel = static_cast<uDDOModel*>(getOwner());
    cpInputPad* t0 = new (16u) cpInputPad;
    if (t0 != nullptr) {
        t0->setParent(static_cast<cpComponent*>(this));
        t0->setOwner(getOwner());
        t0->setActive(mUsePad);
    }
    cpInputKeyboard* t3 = new (16u) cpInputKeyboard;
    if (t3 != nullptr) {
        t3->setParent(static_cast<cpComponent*>(this));
        t3->setOwner(getOwner());
    }
    if (mpOwner != nullptr) {
        if (mpOwner->isKindOf(uDDOModel::DTI)) {
            uDDOModel* pModel = static_cast<uDDOModel*>(mpOwner);
            if (pModel != nullptr) {
                pModel->updateInput.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpInput::updateInput, "");
            }
        }
    }
    mOldKeyCmd = KCD_NONE;
    mKeyCmdStack.elems[14] = KCD_NONE;
    mKeyCmdStack.elems[15] = KCD_NONE;
    mKeyCmdStack.elems[12] = KCD_NONE;
    mKeyCmdStack.elems[13] = KCD_NONE;
    mKeyCmdStack.elems[10] = KCD_NONE;
    mKeyCmdStack.elems[11] = KCD_NONE;
    mKeyCmdStack.elems[8] = KCD_NONE;
    mKeyCmdStack.elems[9] = KCD_NONE;
    mKeyCmdStack.elems[6] = KCD_NONE;
    mKeyCmdStack.elems[7] = KCD_NONE;
    mKeyCmdStack.elems[4] = KCD_NONE;
    mKeyCmdStack.elems[5] = KCD_NONE;
    mKeyCmdStack.elems[2] = KCD_NONE;
    mKeyCmdStack.elems[3] = KCD_NONE;
    mKeyCmdStack.elems[0] = KCD_NONE;
    mKeyCmdStack.elems[1] = KCD_NONE;
    mForcus = 0;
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

cpInput::STICK_ANGLE_TYPE cpInput::getLeftStickAngle() const {
    STICK_ANGLE_TYPE retAngle = LV_NONE;
    if (mMoveInfo.type != 0) {
        MtVector3 vec(mMoveInfo.lvLX, 0.0f, mMoveInfo.lvLY);
        vec = vec.normalize();
        f32 stickAngle = nDDOMath::getAngleFromVector(vec);
        const f32 front = 0.785398245f;
        const f32 back = 2.35619473f;
        if (fabsf(stickAngle) <= front) {
            retAngle = LV_UP;
        } else if (fabsf(stickAngle) >= back) {
            retAngle = LV_DOWN;
        } else if (stickAngle > 0.0f) {
            retAngle = LV_RIGHT;
        } else {
            retAngle = LV_LEFT;
        }
    }
    return retAngle;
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

void cpInput::endRendaCheck() {
    *reinterpret_cast<bool*>(reinterpret_cast<char*>(&mRendaInfo) + 0x0) = false;
    *reinterpret_cast<f32*>(reinterpret_cast<char*>(&mRendaInfo) + 0x4) = 0.0f;
    *reinterpret_cast<f32*>(reinterpret_cast<char*>(&mRendaInfo) + 0x8) = 0.0f;
    *reinterpret_cast<f32*>(reinterpret_cast<char*>(&mRendaInfo) + 0xc) = 1.0f;
    *reinterpret_cast<cpInput::cRendaInfo::DECISION_TYPE*>(reinterpret_cast<char*>(&mRendaInfo) + 0x20) = cpInput::cRendaInfo::DEC_NONE;
    *reinterpret_cast<u64*>(reinterpret_cast<char*>(&mRendaInfo) + 0x18) = 0;
    *reinterpret_cast<u32*>(reinterpret_cast<char*>(&mRendaInfo) + 0x10) = 0;
    *reinterpret_cast<u32*>(reinterpret_cast<char*>(&mRendaInfo) + 0x14) = 0;
}

void cpInput::resetPadOnTrg() {
    mBtnInfo.on.raw = 0;
    mBtnInfo.trg.raw = 0;
}

void cpInput::initLeverGacha(s32 count) {
    if (mpModel != nullptr && mpModel->isHuman() && mpModel->isMaster()) {
        s32 level;
        s32 param;
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm->mpContextPlayerInfo != nullptr && pHm->mpContextPlayerInfo->checkAbility(nAbility::ABILITY_0016, level, param, 0)) {
            s32 num = static_cast<s32>(static_cast<f32>(count) * (static_cast<f32>(param) / 100.0f));
            count = num > 0 ? num : 1;
        }
    }
    mLeverGacha.initLeverGacha(count);
}

bool cpInput::checkLeverGacha() {
    return mLeverGacha.checkLeverGacha(*this, mpModel);
}

bool cpInput::isLeverGachaSuccess() {
    return mLeverGacha.mResult;
}

bool cpInput::checkCommandList(const cpInput::KEY_CMD_DEF* pCheckCmdList) {
    bool result = false;
    if (pCheckCmdList == nullptr) {
        return false;
    }
    while (mKeyCmdStack[mCheckStartIndex] == KCD_NONE) {
        mCheckStartIndex++;
        mCheckStartIndex &= ~16;
        if (mCheckStartIndex == mForcus) {
            return false;
        }
    }
    u32 checkIndex = 0;
    u32 stackIndex = mCheckStartIndex;
    while (pCheckCmdList[checkIndex] != KCD_END) {
        if (stackIndex == mForcus) {
            result = false;
            break;
        }
        if (pCheckCmdList[checkIndex] != mKeyCmdStack[stackIndex]) {
            result = false;
            checkIndex = 0;
            while (pCheckCmdList[checkIndex] != mKeyCmdStack[stackIndex]) {
                stackIndex++;
                stackIndex &= ~16;
                if (stackIndex == mForcus) {
                    break;
                }
            }
        } else {
            result = true;
            stackIndex++;
            checkIndex++;
            stackIndex &= ~16;
        }
    }
    if (result) {
        return true;
    }
    return false;
}

void cpInput::startupCheckCommand() {
    mCheckStartIndex = mForcus + ((mForcus <= 1u) ? 14u : 0xFFFFFFFEu);
}

void cpInput::setupToggleSetting() {
    nHuman::JOB_ENUM jobId = nHuman::JOB_ID_NONE;
    if (mpModel != nullptr && mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        jobId = pHm->getJob();
    }
    
    mToggleSetting.attack1 = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_ATTACK1);
    mToggleSetting.attack2 = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_ATTACK2);
    if (jobId == nHuman::JOB_ID_03 || jobId == nHuman::JOB_ID_08) {
        mToggleSetting.mainWeapon = true;
        mToggleSetting.subWeapon = true;
    } else {
        mToggleSetting.mainWeapon = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_MAIN_WEAPON);
        mToggleSetting.subWeapon = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_SUB_WEAPON);
    }
    mToggleSetting.customSkill0 = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_CS_SKILL1);
    mToggleSetting.customSkill1 = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_CS_SKILL2);
    mToggleSetting.customSkill2 = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_CS_SKILL3);
    mToggleSetting.customSkill3 = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_CS_SKILL4);
    mToggleSetting.special0 = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_NML_SKILL1);
    mToggleSetting.special1 = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_NML_SKILL2);
    mToggleSetting.special2 = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_NML_SKILL3);
    mToggleSetting.special3 = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_NML_SKILL4);
    mToggleSetting.touch = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_TOUCH);
    mToggleSetting.jump = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_JUMP);
    mToggleSetting.lift = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_TOUCH);
    mToggleSetting.holdWpn = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_WEP_STANCE);
    mToggleSetting.shoot = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_SHOOT);
    mToggleSetting.shootUp = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_SHOOT);
    mToggleSetting.chgMode = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_CHG_MODE);
    mToggleSetting.escape = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_AVOID);
    mToggleSetting.keyUp = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_KEY_UP);
    mToggleSetting.keyRight = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_KEY_RIGHT);
    mToggleSetting.keyDown = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_KEY_DOWN);
    mToggleSetting.keyLeft = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_KEY_LEFT);
    mToggleSetting.camReset = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_CAMERA_RESET);
    mToggleSetting.holdBow = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_HOLD_BOW);
    mToggleSetting.autoRun = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_AUTO_RUN);
    mToggleSetting.catapult = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_CATAPULT);
    mToggleSetting.catapultCancel = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_CATAPULT_CANCEL);
    mToggleSetting.actCancel = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_JUMP);
    mToggleSetting.climbJolt = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_CLIMB_JOLT);
    mToggleSetting.lockMode = sInputManager::getInstance()->isCustomKeyToggleSetting(nKeyCustom::KEY_CUSTOM_LOCK_MODE);
    
    mToggleSeesaw[0] = sInputManager::getInstance()->getToggleSeesawKeyIndex(0);
    mToggleSeesaw[1] = sInputManager::getInstance()->getToggleSeesawKeyIndex(1);
}

__attribute__((weak)) void cpInput::updateBtnInfoToggle(nKeyCustom::KB_CUSTOM kb) {
    DDON_STUB("cpInput::updateBtnInfoToggle")
    /* stub */
}

void cpInput::clearBowTggle() {
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 144) = (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 144)) & 0xBFFFFFF3u;
}

inline cpInput::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpInput::MyDTI cpInput::DTI("cpInput", &::cpComponent::DTI, 512ul, 0u, 0u);

MtObject* cpInput::MyDTI::newInstance() const {
    return new (16u) cpInput;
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

