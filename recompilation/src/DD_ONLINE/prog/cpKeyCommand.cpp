// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <system_error>
#include <ymath.h>
#include "cpKeyCommand.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "nKeyCommand.h"
#include "../../generated/shared/nSound.constants.h"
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

inline cpKeyCommand::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpKeyCommand::MyDTI cpKeyCommand::DTI("cpKeyCommand", &::cpThinkBase::DTI, 688ul, 0u, 0u);

MtObject* cpKeyCommand::MyDTI::newInstance() const {
    return new (16u) cpKeyCommand;
}

void* cpKeyCommand::operator new(size_t sz, u32 align) {
    return cpKeyCommand::getAllocator()->memAlloc(sz, align, cpKeyCommand::DTI.getID());
}

cpKeyCommand::cpKeyCommand() {
    mMotType = 0u;
    mSeqPage = 1u;
    mCtrlFlag = 0u;
    mKeyCommandFinalQuat = MtQuaternion::Identity;
    for (s32 i = 0; i < TBL_MAX; i++) {
        mpCommandTbl[i] = nullptr;
    }
    mpFuncCmdTbl.fill(nullptr);
    mIsCanceled = false;
    mBeforeCustomSkillID = 255;
    mBeforeCustumPallet = nHuman::CUSTOM_SKILL_PALLET_NONE;
    mTempCustumPallet = nHuman::CUSTOM_SKILL_PALLET_NONE;
    mBeforeCustomIsRight = true;
    mBeforeCustomPressType = 0u;
    mActCheckCmdPriority = CHECK_CMD_PRI_NONE;
    mIsActiveCheckCommand = true;
    mpModel = nullptr;
    mpInput = nullptr;
}

__attribute__((noinline)) cpKeyCommand::~cpKeyCommand() {
    DDON_STUB("cpKeyCommand::~cpKeyCommand")
    /* stub */
}

void cpKeyCommand::setup() {
    this->cpComponent::setup();
    mpModel = static_cast<uDDOModel*>(getOwner());
    mpInput = static_cast<cpInput*>(find(cpInput::DTI, true, true));
    if (mpOwner == nullptr) {
        return;
    }
    if (mpOwner->isKindOf(uDDOModel::DTI)) {
        uDDOModel* pModel = static_cast<uDDOModel*>(mpOwner);
        if (pModel != nullptr) {
            if (pModel->getActionSelectPtr() != nullptr) {
                pModel->getActionSelectPtr()->callbackGetAction.cDelegateCore<unsigned int, unsigned int (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpKeyCommand::callbackGetAction, "");
                pModel->getActionSelectPtr()->callbackUpdate.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpKeyCommand::callbackUpdate, "");
                pModel->getActionSelectPtr()->callbackClearReserveAct.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpKeyCommand::callbackClearReserveAct, "");
            }
        }
    }
}

u32 cpKeyCommand::callbackGetAction() {
        this->mCtrlFlag = 0;
        u32 ActNo = this->checkCommand();
        if (ActNo != 0xffffffffu) {
            this->callbackGetQuat(ActNo);
        }
        this->mCtrlFlag = 0;
        return ActNo;
}

void cpKeyCommand::callbackUpdate() {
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
            mKeyCommandFinalQuat = mpModel->mQuat;
        } else {
            if (pActParam->getTurnType() == 1) {
                if (mpModel->getInputPtr()->mMoveInfo.speed > 0.2f) {
                    MtQuaternion frame56(nDDOMath::calcQuaternionFromRotationY(mpModel->getInputPtr()->mMoveInfo.angle));
                    mKeyCommandFinalQuat = frame56;
                } else {
                    mKeyCommandFinalQuat = mpModel->mQuat;
                }
            }
        }
    } else {
        mKeyCommandFinalQuat = mpModel->mQuat;
    }
}

void cpKeyCommand::callbackClearReserveAct() {
    mReserveActNoSet.init();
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

__attribute__((weak)) u32 cpKeyCommand::checkCommand() {
    DDON_STUB("cpKeyCommand::checkCommand")
    return {};
}

MtQuaternion cpKeyCommand::callbackGetQuat(u32 actNo) {
    if (actNo != 0xFFFFFFFF && mpModel != nullptr) {
        cpActionManager* pCpActMgr = mpModel->getActMgrPtr();
        if (pCpActMgr != nullptr) {
            const cActParam* pActParam = pCpActMgr->getActParam(actNo);
            if (pActParam != nullptr) {
                switch (pActParam->getTurnType()) {
                case 7: {
                    uCharacter* pChar = static_cast<uCharacter*>(mpModel);
                    mKeyCommandFinalQuat = pChar->mDamageQuat;
                    break;
                }
                case 1:
                    if (mpModel->getInputPtr() != nullptr && mpModel->getInputPtr()->mMoveInfo.type != 0) {
                        mKeyCommandFinalQuat = nDDOMath::getQuatAngleY(mpModel->getInputPtr()->mMoveInfo.angle);
                    } else {
                        mKeyCommandFinalQuat = mpModel->mQuat;
                    }
                    break;
                case 2:
                    turnAndLockOn(actNo, -1.0f);
                    break;
                case 3:
                    turnAndLockOn(actNo, pActParam->getFParam3());
                    break;
                case 4:
                    turnAndLockOn2();
                    break;
                default:
                    mKeyCommandFinalQuat = mpModel->mQuat;
                    break;
                }
            }
        }
    }
    return mKeyCommandFinalQuat;
}

void cpKeyCommand::turnAndLockOn(u32 ActNo, f32 limitAngle) {
    f32 dist = 1000.0f;
    f32 range = 1.5707965f;
    uHuman* pHuman = static_cast<uHuman*>(mpModel);
    if (pHuman != nullptr) {
        dist = pHuman->getComAdjustParam(4);
        range = pHuman->getComAdjustParam(3) * 0.0174532942f;
    }
    cpLockOn::cLockOnTarget* pLock = sLockOnManager::getInstance()->searchLockOnTarget(mpModel, cpLockOn::MODE_DEFAULT, dist, range, 0, 0.0f, nullptr);
    if (pLock != nullptr) {
        MtMatrix mat;
        MtQuaternion q;
        MtVector3 dir = pLock->mPos - mpModel->getWorldPos();
        if (limitAngle > FLT_EPSILON) {
            checkLimitAngle(dir, mpModel->getWorldMatrix(-1).m[2], limitAngle);
        }
        nDDOMath::calcRotateVectorYZPos(mat, MtVector3::AxisY, dir, MtVector3::Zero);
        q.setRotationMatrix(mat);
        mKeyCommandFinalQuat = q;
        mAttackLockOnTarget = pLock;
    } else if (mpModel->getInputPtr()->mMoveInfo.speed < 0.2f) {
        cGeneralPoint* pGen = mAttackLockOnTarget.get();
        if (pGen != nullptr) {
            cpLockOn::cLockOnTarget* pLock = static_cast<cpLockOn::cLockOnTarget*>(pGen->cast(cpLockOn::cLockOnTarget::DTI));
            if (pLock != nullptr && pLock->isActive()) {
                MtMatrix mat;
                MtQuaternion q;
                MtVector3 dir = pLock->mPos - mpModel->getWorldPos();
                if (limitAngle > FLT_EPSILON) {
                    checkLimitAngle(dir, mpModel->getWorldMatrix(-1).m[2], limitAngle);
                }
                nDDOMath::calcRotateVectorYZPos(mat, MtVector3::AxisY, dir, MtVector3::Zero);
                q.setRotationMatrix(mat);
                mKeyCommandFinalQuat = q;
            }
        } else {
            cpLockOn::cLockOnTarget* pLock = sLockOnManager::getInstance()->searchLockOnTarget(mpModel, cpLockOn::MODE_NEAREST, dist, -1.0f, 0, 0.0f, nullptr);
            if (pLock != nullptr) {
                MtMatrix mat;
                MtQuaternion q;
                MtVector3 dir = pLock->mPos - mpModel->getWorldPos();
                if (limitAngle > FLT_EPSILON) {
                    checkLimitAngle(dir, mpModel->getWorldMatrix(-1).m[2], limitAngle);
                }
                nDDOMath::calcRotateVectorYZPos(mat, MtVector3::AxisY, dir, MtVector3::Zero);
                q.setRotationMatrix(mat);
                mKeyCommandFinalQuat = q;
                mAttackLockOnTarget = pLock;
            } else {
                mKeyCommandFinalQuat = pHuman->mQuat;
            }
        }
    } else {
        f32 moveAngel = mpModel->getInputPtr()->mMoveInfo.angle;
        if (limitAngle > FLT_EPSILON) {
            const MtVector3& curDir = mpModel->getWorldMatrix(-1).m[2];
            MtVector3 targetDir = mpModel->getInputPtr()->mMoveInfo.dir;
            checkLimitAngle(targetDir, curDir, limitAngle);
            moveAngel = nDDOMath::getAngleFromVector(targetDir);
        }
        mKeyCommandFinalQuat = nDDOMath::getQuatAngleY(moveAngel);
    }
}

void cpKeyCommand::turnAndLockOn2() {
    f32 dist, range;
    if (mpModel->isHuman()) {
        uHuman* pHuman = static_cast<uHuman*>(mpModel);
        dist = pHuman->getComAdjustParam(4);
        range = pHuman->getComAdjustParam(3) * 0.0174532942f;
    } else {
        dist = 1000.0f;
        range = 1.57079649f;
    }
    if (mpModel->getInputPtr()->mMoveInfo.type != 0) {
        cpLockOn::cLockOnTarget* pLock = sLockOnManager::getInstance()->searchLockOnTarget(mpModel, cpLockOn::MODE_DEFAULT, dist, range, 0, 0.0f, nullptr);
        if (pLock != nullptr) {
            MtMatrix mat;
            MtQuaternion q;
            MtVector3 dir = pLock->mPos - mpModel->getWorldPos();
            nDDOMath::calcRotateVectorYZPos(mat, MtVector3::AxisY, dir, MtVector3::Zero);
            q.setRotationMatrix(mat);
            mKeyCommandFinalQuat = q;
            mAttackLockOnTarget = pLock;
        } else {
            f32 moveAngel = mpModel->getInputPtr()->mMoveInfo.angle;
            mKeyCommandFinalQuat = nDDOMath::getQuatAngleY(moveAngel);
        }
    } else {
        mKeyCommandFinalQuat = mpModel->getQuat();
    }
}

void cpKeyCommand::setCommandTbl(s32 bank, nKeyCommand::stKeyCommand* pTbl) {
    mpCommandTbl[bank] = pTbl;
}

__attribute__((weak)) bool cpKeyCommand::checkCommandTblSub(nKeyCommand::stKeyCommand* pTbl, u32& ActNo, bool check_break) {
    DDON_STUB("cpKeyCommand::checkCommandTblSub")
    return {};
}

__attribute__((weak)) bool cpKeyCommand::checkCondition(nKeyCommand::stKeyCommand* pTbl) {
    DDON_STUB("cpKeyCommand::checkCondition")
    return {};
}

__attribute__((weak)) bool cpKeyCommand::checkButtonTypeSub(u32 PressType, u32 InputType, s32 CustomSkillID) {
    DDON_STUB("cpKeyCommand::checkButtonTypeSub")
    return {};
}

s32 cpKeyCommand::getLeftStickRelativeAngleFB() const {
    return static_cast<s32>(mpInput->getLeftStickRelativeAngleFB());
}

s32 cpKeyCommand::checkKeyCommandFunction() {
    s32 funcNo = -1;
    for (u32 i = 0; i < 8; i++) {
        nKeyCommand::stKeyCommandForFunction* pTbl = mpFuncCmdTbl[i];
        if (pTbl != nullptr) {
            while (pTbl->mFunctionNo != -1) {
                funcNo = checkCommandTbl(pTbl);
                if (funcNo != -1) {
                    return funcNo;
                }
                pTbl++;
            }
        }
    }
    return funcNo;
}

__attribute__((weak)) s32 cpKeyCommand::checkCommandTbl(nKeyCommand::stKeyCommandForFunction* pTbl) {
    DDON_STUB("cpKeyCommand::checkCommandTbl")
    return {};
}

__attribute__((weak)) bool cpKeyCommand::checkKeyCommandFunctionActPallet(nHuman::FUNC_TBL_NO func, sPadExt::PAD_BTN_TYPE* pBtn, u32 num) {
    DDON_STUB("cpKeyCommand::checkKeyCommandFunctionActPallet")
    return {};
}

bool cpKeyCommand::getActPltButtonType(u32 inputType, sPadExt::PAD_BTN_TYPE* pBtn) {
    switch (inputType - 1u) {
        case 0:
        {
            *pBtn = sPadExt::STG_ATTACK_0;
            return true;
        }
        case 1:
        {
            *pBtn = sPadExt::STG_ATTACK_1;
            return true;
        }
        case 3:
        {
            *pBtn = sPadExt::STG_SUB_WEP;
            return true;
        }
        case 4:
        {
            *pBtn = sPadExt::STG_MAIN_WEP;
            return true;
        }
        case 5:
        {
            *pBtn = sPadExt::STG_SUB_WEP;
            return true;
        }
        case 6:
        {
            *pBtn = sPadExt::STG_SUB_WEP;
            return true;
        }
        case 7:
        {
            *pBtn = sPadExt::STG_MAIN_WEP;
            return true;
        }
        case 9:
        {
            uHuman* pHuman = static_cast<uHuman*>(mpModel);
            if (pHuman != nullptr) {
                if (pHuman->mpContextPlayerInfo != nullptr) {
                    if (pHuman->mpContextPlayerInfo->mCurrentJob_pri == 7) {
                        if ((pHuman->getInputPtr()->mBtnInfo.on.raw & 12ul) != 0) {
                            return false;
                        } else {
                            *pBtn = sPadExt::STG_JUMP;
                            return true;
                        }
                    } else {
                        *pBtn = sPadExt::STG_JUMP;
                        return true;
                    }
                } else {
                    *pBtn = sPadExt::STG_JUMP;
                    return true;
                }
            } else {
                return false;
            }
            break;
        }
        case 10:
        {
            if (mpModel != nullptr) {
                if ((mpModel->getInputPtr()->mBtnInfo.on.subWeapon & 1ul) != 0) {
                    *pBtn = sPadExt::STG_SHOT;
                    return true;
                } else {
                    return false;
                }
            } else {
                return false;
            }
            break;
        }
        case 11:
        {
            if (mpModel != nullptr) {
                if ((mpModel->getInputPtr()->mBtnInfo.on.subWeapon & 1ul) != 0) {
                    *pBtn = sPadExt::STG_SHOT;
                    return true;
                } else {
                    return false;
                }
            } else {
                return false;
            }
            break;
        }
        case 12:
        {
            *pBtn = sPadExt::STG_LIFT;
            return true;
        }
        case 13:
        {
            if (mpModel != nullptr) {
                if ((mpModel->getInputPtr()->mBtnInfo.on.raw & 12ul) == 0) {
                    return false;
                } else {
                    *pBtn = sPadExt::STG_JUMP;
                    return true;
                }
            } else {
                return false;
            }
            break;
        }
        case 14:
        {
            if (mpModel != nullptr) {
                if ((mpModel->getInputPtr()->mBtnInfo.on.mainWeapon & 1ul) == 0) {
                    return false;
                } else {
                    *pBtn = sPadExt::STG_JUMP;
                    return true;
                }
            } else {
                return false;
            }
            break;
        }
        case 15:
        {
            if (mpModel != nullptr) {
                if ((mpModel->getInputPtr()->mBtnInfo.on.raw & 12ul) != 12) {
                    return false;
                } else {
                    *pBtn = sPadExt::STG_JUMP;
                    return true;
                }
            } else {
                return false;
            }
            break;
        }
        case 16:
        {
            *pBtn = sPadExt::STG_TOUCH;
            return true;
        }
        case 18:
        {
            *pBtn = sPadExt::STG_TOUCH;
            return true;
        }
        case 19:
        {
            if (mpModel != nullptr) {
                if ((mpModel->getInputPtr()->mBtnInfo.on.raw & 12ul) == 0) {
                    return false;
                } else {
                    *pBtn = sPadExt::STG_JUMP;
                    return true;
                }
            } else {
                return false;
            }
            break;
        }
        case 21:
        {
            if (mpModel != nullptr) {
                if (mpModel->getInputPtr() != nullptr) {
                    if ((mpModel->getInputPtr()->mBtnInfo.on.raw & 12ul) != 0) {
                        return false;
                    } else {
                        *pBtn = sPadExt::STG_JUMP;
                        return true;
                    }
                } else {
                    return false;
                }
            } else {
                return false;
            }
            break;
        }
        case 22:
        {
            *pBtn = static_cast<sPadExt::PAD_BTN_TYPE>(static_cast<unsigned int>(mpModel->getInputPtr()->mBtnInfo.on.subWeapon + 33ul));
            return true;
        }
        case 23:
        {
            if (mpModel != nullptr) {
                if ((mpModel->getInputPtr()->mBtnInfo.on.raw & 12ul) != 0) {
                    *pBtn = sPadExt::STG_LIFT;
                    return true;
                } else {
                    return false;
                }
            } else {
                return false;
            }
            break;
        }
        case 25:
        {
            if (mpModel != nullptr) {
                if ((mpModel->getInputPtr()->mBtnInfo.on.raw & 12ul) == 0) {
                    return false;
                } else {
                    *pBtn = sPadExt::STG_TOUCH;
                    return true;
                }
            } else {
                return false;
            }
            break;
        }
        case 26:
        {
            if ((mpModel->getInputPtr()->mBtnInfo.on.mainWeapon & 1ul) == 0) {
                return false;
            } else {
                *pBtn = sPadExt::STG_TOUCH;
                return true;
            }
            break;
        }
        case 27:
        {
            if ((mpModel->getInputPtr()->mBtnInfo.on.raw & 12ul) == 8) {
                *pBtn = sPadExt::STG_TOUCH;
                return true;
            } else {
                return false;
            }
            break;
        }
        case 30:
        {
            if ((mpModel->getInputPtr()->mBtnInfo.on.raw & 12ul) == 12) {
                *pBtn = sPadExt::STG_JUMP;
                return true;
            } else {
                return false;
            }
            break;
        }
        case 33:
        {
            *pBtn = sPadExt::STG_ATTACK_1;
            return true;
        }
        default:
        {
            return false;
        }
    }
}

bool cpKeyCommand::checkCustomHoldOFF(s32 CustomSkillID, bool check_lr) {
    if (mpModel == nullptr) {
        return false;
    }
    if (mBeforeCustomSkillID != CustomSkillID) {
        return false;
    }
    if (mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (!pHm->checkEnableMenuUIAct()) {
            return true;
        }
    }
    cpInput::unBtnInfo BtnInfo;
    BtnInfo = mpModel->getInputPtr()->mBtnInfo.on;
    if (sInputManager::getInstance()->getInputMode() != 0) {
        cpInput::unBtnInfo BeforeBtnInfo = mCstmBtnInfoTrg;
        switch (mBeforeCustomPressType) {
        case 2:
            BeforeBtnInfo = mCstmBtnInfoOn;
            break;
        case 3:
            BeforeBtnInfo = mCstmBtnInfoRel;
            break;
        case 4:
        case 5:
        case 6:
            BeforeBtnInfo = mCstmBtnInfoOff;
            break;
        }
        if (BeforeBtnInfo.csWait0 && BeforeBtnInfo.customSkill0) {
            if (BtnInfo.csWait0 == BeforeBtnInfo.csWait0 || BtnInfo.csWait3 == BeforeBtnInfo.csWait0) {
                return false;
            }
        }
        if (BeforeBtnInfo.csWait1 && BeforeBtnInfo.customSkill1) {
            if (BtnInfo.csWait1 == BeforeBtnInfo.csWait1 || BtnInfo.csWait2 == BeforeBtnInfo.csWait1) {
                return false;
            }
        }
        if (BeforeBtnInfo.csWait2 && BeforeBtnInfo.customSkill2) {
            if (BtnInfo.csWait1 == BeforeBtnInfo.csWait2 || BtnInfo.csWait2 == BeforeBtnInfo.csWait2) {
                return false;
            }
        }
        if (BeforeBtnInfo.csWait3 && BeforeBtnInfo.customSkill3) {
            if (BtnInfo.csWait0 == BeforeBtnInfo.csWait3 || BtnInfo.csWait3 == BeforeBtnInfo.csWait3) {
                return false;
            }
        }
        return true;
    } else {
        switch (mBeforeCustumPallet) {
        case nHuman::CUSTOM_SKILL_PALLET_NONE:
            return false;
        case nHuman::CUSTOM_SKILL_PALLET_1:
            if (!BtnInfo.attack1) {
                if (!check_lr || (!BtnInfo.mainWeapon && !BtnInfo.subWeapon)) {
                    return true;
                }
            }
            break;
        case nHuman::CUSTOM_SKILL_PALLET_2:
            if (!BtnInfo.attack2) {
                if (!check_lr || (!BtnInfo.mainWeapon && !BtnInfo.subWeapon)) {
                    return true;
                }
            }
            break;
        default:
            break;
        }
    }
    return false;
}

bool cpKeyCommand::checkCustomContinueTrg(s32 CustomSkillID) {
    if (mBeforeCustomSkillID != CustomSkillID) {
        return false;
    }
    cpInput::unBtnInfo BtnInfo;
    BtnInfo = mpModel->getInputPtr()->mBtnInfo.trg;
    if (sInputManager::getInstance()->getInputMode() != 0 && mpModel->isMyPlayer()) {
        if ((mCstmBtnInfoTrg.customSkill0 || mCstmBtnInfoTrg.csDerive0) && BtnInfo.csDerive0) {
            mCstmBtnInfoTrg.csDerive0 = 1;
            return true;
        }
        if ((mCstmBtnInfoTrg.customSkill1 || mCstmBtnInfoTrg.csDerive1) && BtnInfo.csDerive1) {
            mCstmBtnInfoTrg.csDerive1 = 1;
            return true;
        }
        if ((mCstmBtnInfoTrg.customSkill2 || mCstmBtnInfoTrg.csDerive2) && BtnInfo.csDerive2) {
            mCstmBtnInfoTrg.csDerive2 = 1;
            return true;
        }
        if ((mCstmBtnInfoTrg.customSkill3 || mCstmBtnInfoTrg.csDerive3) && BtnInfo.csDerive3) {
            mCstmBtnInfoTrg.csDerive3 = 1;
            return true;
        }
    } else {
        if (mCstmBtnInfoTrg.attack1 && BtnInfo.attack1) {
            return true;
        }
        if (mCstmBtnInfoTrg.attack2 && BtnInfo.attack2) {
            return true;
        }
    }
    return false;
}

f32 cpKeyCommand::getAngleY() {
    MtQuaternion q = callbackGetQuat(0xFFFFFFFFu);
    MtVector3 v;
    f32 rot;
    q = q.normalize();
    q.getRotationAxis(v, rot);
    if (v.y < 0.0f) {
        rot = -rot;
    }
    return rot;
}

f32 cpKeyCommand::getAngleYActBegin(u32 actNo) {
    MtQuaternion q = callbackGetQuat(actNo);
    MtVector3 v;
    f32 rot;
    q = q.normalize();
    q.getRotationAxis(v, rot);
    if (v.y < 0.0f) {
        rot = -rot;
    }
    return rot;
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

const MtDTI& cpKeyCommand::getDTI() const {
    return cpKeyCommand::DTI;
}

void cpKeyCommand::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

