// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <system_error>
#include <ymath.h>
#include "cHumanActBow.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "cActList.h"
#include "cAction.h"
#include "cCamInterporate.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cEfcHandle.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "cHitGeom.h"
#include "cHitNode.h"
#include "cHumanAction.h"
#include "cJumpParamCtrl.h"
#include "cStaminaCtrl.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpChargeCtrl.h"
#include "cpEffectProvider.h"
#include "cpEffectStatusManager.h"
#include "cpEquip.h"
#include "cpInput.h"
#include "cpJob03.h"
#include "cpJob08.h"
#include "cpKeepAtkAdjust.h"
#include "cpKeyCommand.h"
#include "cpLockOn.h"
#include "cpLockOnTargetManager.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpRotateCtrl.h"
#include "cpScrCollision.h"
#include "cpSequenceCtrl.h"
#include "cpShlShotCtrl.h"
#include "cpSlave.h"
#include "ctl_storageArray.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanBow.h"
#include "nHumanMsg.h"
#include "../../XFramework/nMotion.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "rObjCollision.h"
#include "rShlParamList.h"
#include "../../XFramework/rSoundRequest.h"
#include "sAIPawnSys.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "sLockOnManager.h"
#include "sPlayerManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "sWorkRate.h"
#include "uAimCheck.h"
#include "../../XFramework/uCamera.h"
#include "uCameraBase.h"
#include "uCameraGame.h"
#include "../../XFramework/uCoord.h"
#include "uCorePointSearch.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uHumanEnemy.h"
#include "../../XFramework/uModel.h"
#include "uShlArrowRainCtrl.h"
#include "uShlBase.h"
#include "uShlDividedCalled.h"
#include "uShlGenerator.h"
#include "uShlMgcArrow.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nHumanBow {
extern const nHumanBow::stBowActParamIndex shortbowActParamIndexTbl[32] = {
    {0, -1, static_cast<nHumanBow::SKILL_USE_LV>(0)},
    {1, -2, static_cast<nHumanBow::SKILL_USE_LV>(0)},
    {2, -3, static_cast<nHumanBow::SKILL_USE_LV>(0)},
    {2, -4, static_cast<nHumanBow::SKILL_USE_LV>(0)},
    {4, 1, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {5, 2, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {6, 3, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {7, 4, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {8, 5, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {9, 6, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {10, 7, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {11, 8, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {12, 9, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {13, 10, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {14, 11, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {15, 12, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {16, 13, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {17, 14, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {18, 1, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {19, 2, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {20, 3, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {21, 4, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {22, 5, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {23, 6, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {24, 7, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {25, 8, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {26, 9, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {27, 10, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {28, 11, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {29, 12, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {30, 13, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {31, 14, static_cast<nHumanBow::SKILL_USE_LV>(2)},
};
}

namespace nHumanBow {
extern const nHumanBow::stBowActParamIndex magicbowActParamIndexTbl[32] = {
    {0, -1, static_cast<nHumanBow::SKILL_USE_LV>(0)},
    {1, -2, static_cast<nHumanBow::SKILL_USE_LV>(0)},
    {2, -3, static_cast<nHumanBow::SKILL_USE_LV>(0)},
    {3, -4, static_cast<nHumanBow::SKILL_USE_LV>(0)},
    {4, 1, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {5, 2, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {6, 3, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {7, 4, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {8, 5, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {9, 6, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {10, 7, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {11, 8, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {12, 9, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {13, 10, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {14, 11, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {15, 12, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {16, 13, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {17, 14, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {18, 1, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {19, 2, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {20, 3, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {21, 4, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {22, 5, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {23, 6, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {24, 7, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {25, 8, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {26, 9, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {27, 10, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {28, 11, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {29, 12, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {30, 13, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {31, 14, static_cast<nHumanBow::SKILL_USE_LV>(2)},
};
}

namespace nHumanBow {
u32 job03NoArrowWait = 1104;
}

namespace nHumanBow {
u32 job03NoArrowWalkMotNo[4] = {
    1106,
    1107,
    1108,
    1108,
};
}

namespace nHumanBow {
u32 job03NoArrowRunMotNo[4] = {
    1110,
    1111,
    1112,
    1112,
};
}

MtObject* cPlActWpnBowBase::MyDTI::newInstance() const {
    return new (16u) cPlActWpnBowBase;
}

void cPlActWpnBowBase::init() {
    cHumanActBase::init();
    mIsFirstFrame = true;
    mIsFirstRecv = false;
    mIsMgcBowJustOffset = false;
    mIsAimWall = false;
    mAimPos = MtVector3::Zero;
    if (!mpHuman->isMaster()) {
        MtVector3 vecZ = mpHuman->getWorldMatrix(-1).m[2].normalizeFast();
        mAimPos = mpHuman->getWorldPos() + vecZ * 3000.0f;
        mAimPos.y += 100.0f;
    }
    mNetPosLengthSq = 0.0f;
    mSkillTime = 0.0f;
    mpHuman->getActionRequestPtr()->setFallAction(-1);
    mpHuman->getActionRequestPtr()->setLandAction(-1);
    if (!mpHuman->isMaster()) {
        mpHuman->getSlavePtr()->setMoveMaxSpeed(30.0f);
        mpHuman->getSlavePtr()->setMoveMinSpeed(5.0f);
    }
    mpHuman->setIsBowAim(true);
}

void cPlActWpnBowBase::move() {
    cHumanActBase::move();
    if (!mpHuman->isMaster()) {
        MtVector3 netPos = mpHuman->mContextInterface.getNetPos();
        mNetPosLengthSq = nDDOMath::getLengthSqXZ(netPos, mpHuman->getWorldPos());
    }
    mSkillTime += mpHuman->getDeltaTime();
}

void cPlActWpnBowBase::final() {
    this->cHumanActBase::final();
    mpHuman->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->setMotionBlendRate(1u, 0.0f);
    mpHuman->mIsBowAim = false;
}

MtObject* cPlActWpnBow::MyDTI::newInstance() const {
    return new (16u) cPlActWpnBow;
}

const nHumanBow::cBowActParam* cPlActWpnBow::searchBowActParam(s32 actIndex) {
    const nHumanBow::stBowActParamIndex* pTbl;
    u32 tblNum = 0;
    u32 job = mpHuman->getJob();
    switch (job) {
    default:
        endAction();
        return nullptr;
    case nHuman::JOB_ID_03:
        pTbl = ::nHumanBow::shortbowActParamIndexTbl;
        tblNum = 32;
        switch (actIndex) {
        case -1:
            return sPlayerManager::getInstance()->getBowActParam(static_cast<nHumanBow::BOW_ACT_KIND>(mpParam->getParam0()), 0);
        case -2:
            return sPlayerManager::getInstance()->getBowActParam(static_cast<nHumanBow::BOW_ACT_KIND>(mpParam->getParam0()), 1);
        case -3:
            return sPlayerManager::getInstance()->getBowActParam(static_cast<nHumanBow::BOW_ACT_KIND>(mpParam->getParam0()), 2);
        case -4:
            return sPlayerManager::getInstance()->getBowActParam(static_cast<nHumanBow::BOW_ACT_KIND>(mpParam->getParam0()), 3);
        }
        break;
    case nHuman::JOB_ID_08:
        pTbl = ::nHumanBow::magicbowActParamIndexTbl;
        tblNum = 32;
        switch (actIndex) {
        case -1:
            return sPlayerManager::getInstance()->getBowActParam(static_cast<nHumanBow::BOW_ACT_KIND>(mpParam->getParam0()), 0);
        case -2:
            return sPlayerManager::getInstance()->getBowActParam(static_cast<nHumanBow::BOW_ACT_KIND>(mpParam->getParam0()), 1);
        case -3:
            return sPlayerManager::getInstance()->getBowActParam(static_cast<nHumanBow::BOW_ACT_KIND>(mpParam->getParam0()), 2);
        case -4:
            return sPlayerManager::getInstance()->getBowActParam(static_cast<nHumanBow::BOW_ACT_KIND>(mpParam->getParam0()), 3);
        }
        break;
    }
    s32 lv = mpHuman->getCustomSkillLv(static_cast<nHuman::CUSTOM_SKILL_ENUM>(actIndex));
    nHumanBow::SKILL_USE_LV useLv = nHumanBow::SKILL_USE_LV_NO_SKILL;
    if (lv < nHuman::HM_SKILL_LV_06) {
        useLv = nHumanBow::SKILL_USE_LV_1;
    } else {
        useLv = nHumanBow::SKILL_USE_LV_2;
    }
    for (u32 i = 1; i < tblNum; i++) {
        if (pTbl[i].actId == actIndex && pTbl[i].useLv == useLv) {
            return sPlayerManager::getInstance()->getBowActParam(static_cast<nHumanBow::BOW_ACT_KIND>(mpParam->getParam0()), pTbl[i].paramIndex);
        }
    }
    return mpNmlActParam;
}

__attribute__((weak)) void cPlActWpnBow::init() {
    DDON_STUB("cPlActWpnBow::init")
    /* stub */
}

void cPlActWpnBow::setupSkillChange(bool isChAction, bool isNoEffect) {
    endCharge();
    if (!isNoEffect) {
        if (getActParam()->seType == nHumanBow::cBowActParam::SE_SKILL) {
            requestSkillSE(getActParam()->seNoSkillEnd, mpHuman->getWorldPos());
        } else {
            requestCmnSE(getActParam()->seNoSkillEnd, mpHuman->getWorldPos());
        }
        switch (getActParam()->seType) {
        case nHumanBow::cBowActParam::SE_SKILL:
            requestSkillSE(getActParam()->seNoChargeEnd, mpHuman, 2);
            break;
        case nHumanBow::cBowActParam::SE_CMN:
            requestCmnSE(getActParam()->seNoChargeEnd, mpHuman, 2);
            break;
        default:
            break;
        }
        requestScopeSeEnd();
    }
    switch (mSelectedSkillType) {
    default:
    switch (mSelectedSkillType) {
    case SKILL_TYPE_NORMAL_2:
        mpActParam = mpNml2ActParam;
        break;
    case SKILL_TYPE_NORMAL_CHANGE:
        mpActParam = mpNmlActParam;
        if (mpHuman->getJob() == nHuman::JOB_ID_03) {
            if (mpHuman->mpJob03->isJustShot()) {
                mpActParam = searchBowActParam(-2);
            }
        }
        break;
    case SKILL_TYPE_SHIJIMA:
        mpActParam = mpShijimaParam;
        break;
    default:
        mpActParam = mCSActParamPtrs[mSelectedSkillType];
        break;
    }
        if (!isNoEffect && mpHuman->isMyPlayer()) {
            if (getActParam()->seType == nHumanBow::cBowActParam::SE_SKILL) {
                requestSkillSE(getActParam()->seNoSkillBgn, mpHuman->getWorldPos());
            } else {
                requestCmnSE(getActParam()->seNoSkillBgn, mpHuman->getWorldPos());
            }
        }
        mprEpvSkill = nullptr;
        if (getActParam()->customId != nHuman::CUSTOM_SKILL_ID_ERROR && getActParam()->customId != nHuman::CUSTOM_SKILL_ID_NONE && getActParam()->customId <= nHuman::CUSTOM_SKILL_ID_20) {
            mprEpvSkill = mpHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(mpHuman->getCustomEffectEpvIndex(static_cast<nHuman::CUSTOM_SKILL_ENUM>(getActParam()->customId))));
        }
        if (mprEpvSkill == nullptr) {
            mprEpvSkill = mprEpvCmn;
        }
        if (mpHuman->isMaster() && mpAimCheck != nullptr) {
            if (getActParam()->shootType == nHumanBow::cBowActParam::SHOOT_BOW) {
                mpAimCheck->initAim(uAimCheck::AIM_CAMERA, MtVector3(0.0f, 0.0f, 300.0f), MtVector3(0.0f, 0.0f, getActParam()->checkLength), 1.0f, -1, 0);
            }
            if (getActParam()->shootType == nHumanBow::cBowActParam::SHOOT_FALL) {
                f32 radius = getActParam()->fallCircleRadius;
                mpAimCheck->initAim(uAimCheck::AIM_FALL_SHOT, MtVector3(0.0f, 0.0f, 0.0f), MtVector3(MtVector3::AxisZ), radius, -1, 0);
            }
        }
        break;
    case SKILL_TYPE_NONE:
        mpActParam = mpNmlActParam;
        if (mpHuman->getJob() == nHuman::JOB_ID_03) {
            if (mpHuman->mpJob03->isJustShot()) {
                mpActParam = searchBowActParam(-2);
            }
        }
        mprEpvSkill = nullptr;
        break;
    }
    if (getActParam() == nullptr) {
        return;
    }
    if (getActParam()->isChangeMot) {
        if (isChAction) {
            setUpAction(UP_ACT_CHANGE);
            mIsUpActEnd = false;
            mUpRoutine2 = 0;
        }
    }
    initCharge();
    clearReserve();
    if (!isNoEffect && mpHuman->isMyPlayer()) {
        if (mpEfcHandleFilter != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleFilter, 2);
            mpEfcHandleFilter = nullptr;
        }
        if (getActParam()->epvNoFilter >= 0) {
            mpEfcHandleFilter = setEffect(mprEpvSkill, getActParam()->epvIndexSkill, getActParam()->epvNoFilter, MtVector3::Zero, 1.0f);
        } else if (getActParam()->cmnCSFilter == nHumanBow::cBowActParam::CS_FILTER_EFCT_0) {
            mpEfcHandleFilter = setEffect(mprEpvCmn, 0, 0, MtVector3::Zero, 1.0f);
        }
    }
    if (mpHuman->isMaster() && mpAimCheck != nullptr) {
        if (getActParam()->shootType == nHumanBow::cBowActParam::SHOOT_BOW) {
            mpAimCheck->initAim(uAimCheck::AIM_CAMERA, MtVector3(0.0f, 0.0f, 300.0f), MtVector3(0.0f, 0.0f, getActParam()->checkLength), 1.0f, -1, 0);
        } else if (getActParam()->shootType == nHumanBow::cBowActParam::SHOOT_FALL) {
            f32 radius = getActParam()->fallCircleRadius;
            mpAimCheck->initAim(uAimCheck::AIM_FALL_SHOT, MtVector3(0.0f, 0.0f, 0.0f), MtVector3(0.0f, 0.0f, 0.0f), radius, -1, 1);
        }
    }
    mCameraType = 0;
    mSkillTime = 0.0f;
    evSkillChanged();
}

void cPlActWpnBow::moveShijimScopeFilter() {
    if (!mpHuman->isMyPlayer()) {
        return;
    }
    if (getActParam()->epvNoScope >= 0) {
        bool isEnable = false;
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
        if (pCamera != nullptr) {
            u32 shijimaCamNo = getActParam()->cameraNoA;
            if (shijimaCamNo == pCamera->getCamImp()->getParam()->mCameraParamListIndex) {
                isEnable = true;
            } else {
                shijimaCamNo = getActParam()->cameraNoB;
                isEnable = shijimaCamNo == pCamera->getCamImp()->getParam()->mCameraParamListIndex;
            }
        }
        if (mpHuman->getJob() == nHuman::JOB_ID_03) {
            if (mpHuman->mpJob03->mArrowNum_Gi == 0) {
                isEnable = false;
            }
        }
        if (pCamera != nullptr &&
            ((mpHuman->getJob() == nHuman::JOB_ID_03 && mSelectedSkillType == SKILL_TYPE_SHIJIMA) ||
             (mpHuman->getJob() == nHuman::JOB_ID_08 && getActParam()->customId == 11))) {
            bool isSame = false;
            s32 nowCameraNo = pCamera->getCamImp()->getParam()->mCameraParamListIndex;
            if (nowCameraNo == getActParam()->cameraNoA) {
                isSame = true;
            }
            if (nowCameraNo == getActParam()->cameraNoB) {
                isSame = true;
            }
            if (nowCameraNo == getActParam()->cameraShotA) {
                isSame = true;
            }
            if (nowCameraNo == getActParam()->cameraShotB) {
                isSame = true;
            }
            if (nowCameraNo == getActParam()->cameraNoCharge) {
                isSame = true;
            }
            if (nowCameraNo == getActParam()->camShotEndFrame) {
                isSame = true;
            }
            if (!isSame) {
                isEnable = false;
            }
        }
        if (isEnable) {
            switch (mUpActNo) {
                case UP_ACT_BGN:
                case UP_ACT_SHOT: {
                    bool ck = false;
                    bool isNoCheck = false;
                    if (mpHuman->getJob() == nHuman::JOB_ID_03 && mSelectedSkillType == SKILL_TYPE_SHIJIMA) {
                        if (mUpActNo == UP_ACT_SHOT) {
                            isNoCheck = true;
                        }
                    }
                    if (mpHuman->getJob() == nHuman::JOB_ID_08 && getActParam()->customId == 11) {
                        if (mUpActNo == UP_ACT_SHOT) {
                            isNoCheck = true;
                        }
                    }
                    if (isNoCheck) {
                        ck = true;
                    } else {
                        uModel::Motion* pMot = &mpHuman->mMotion[1];
                        u32 seq = pMot->mSequence[1];
                        if ((seq & 2) != 0) {
                            ck = true;
                        }
                    }
                    if (!ck) {
                        break;
                    }
                }
                case UP_ACT_WAIT:
                case UP_ACT_CHANGE:
                    if (!mIsShijimaEff) {
                        mIsShijimaEff = true;
                        requestScopeSeBgn();
                        u32 epvCtrlIndex;
                        u32 effIndex;
                        if ((getActParam()->efOption & 0x10) != 0) {
                            epvCtrlIndex = 1;
                            effIndex = getActParam()->epvIndex;
                        } else {
                            epvCtrlIndex = mpHuman->getCustomEffectEpvIndex(static_cast<nHuman::CUSTOM_SKILL_ENUM>(getActParam()->customId));
                            effIndex = getActParam()->epvIndexSkill;
                        }
                        nHumanActUtility::reqSetSynchronizeEffect(mpHuman, epvCtrlIndex, 0x1000000000000ul, 2, effIndex, getActParam()->epvNoScope, -1, MtVector3::Zero);
                    }
                    mpHuman->mpEffectStatusManager->onSyncFlag(0x1000000000000ul);
                    return;
                default:
                    return;
            }
        }
        requestScopeSeEnd();
    }
    mIsShijimaEff = false;
}

void cPlActWpnBow::requestScopeSeBgn() {
    uHuman* t0 = mpHuman;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->uDDOModel::mIsPlayer) {
        return;
    }
    const s16 t1 = getActParam()->seNoScopeBgn;
    if (getActParam()->seType != nHumanBow::cBowActParam::SE_SKILL) {
        if (t1 > -1) {
            rSoundRequest* t2 = mpHuman->getCommonShlSe();
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t2, t1, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
        }
    } else {
        if (t1 > -1) {
            rSoundRequest* t3 = mpHuman->getCstmShlSe(static_cast<nHuman::CUSTOM_SKILL_ENUM>(getActParam()->customId));
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, t1, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
        }
    }
}

void cPlActWpnBow::requestScopeSeEnd() {
    uHuman* t0 = mpHuman;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->uDDOModel::mIsPlayer) {
        return;
    }
    const s16 t1 = getActParam()->seNoScopeEnd;
    if (getActParam()->seType != nHumanBow::cBowActParam::SE_SKILL) {
        if (t1 > -1) {
            rSoundRequest* t2 = mpHuman->getCommonShlSe();
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t2, t1, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
        }
    } else {
        if (t1 > -1) {
            rSoundRequest* t3 = mpHuman->getCstmShlSe(static_cast<nHuman::CUSTOM_SKILL_ENUM>(getActParam()->customId));
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, t1, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
        }
    }
}

__attribute__((weak)) void cPlActWpnBow::move() {
    DDON_STUB("cPlActWpnBow::move")
    /* stub */
}

void cPlActWpnBow::calcTargetPos() {
    if (mpHuman->isMyPlayer()) {
        uCamera* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
        MtVector3 vec = pCamera->getTargetPos() - pCamera->getCameraPos();
        if (mpAimCheck && (mpAimCheck->mAimFlag > 0 || mpAimCheck->getAimType() == uAimCheck::AIM_FALL_SHOT)) {
          if (mpAimCheck->getAimType() != uAimCheck::AIM_FALL_SHOT) {
            f32 length = (mpAimCheck->mAimPos - pCamera->getCameraPos()).length();
            vec.setLength(length);
            vec += pCamera->getCameraPos();
            mAimPos = vec;
            mIsAimWall = true;
          } else {
            mAimPos = mpHuman->mpJob03->getShotUpShotPos();
          }
        } else {
            vec.setLength(getActParam()->checkLength);
            sCollision::TriangleInfo info;
            MtLineSegment ls;
            sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
            MtVector3 ofs0;
            uWeapon* pWpn = nullptr;
            if (mpHuman->mpEquip) {
                pWpn = mpHuman->mpEquip->getWeapon(cpEquip::WEAPON_MAIN);
            }
            f32 len;
            if (pWpn) {
                len = (pCamera->getCameraPos() - MtVector3(pWpn->getWorldMatrix(0).m[3])).length();
            } else {
                len = (pCamera->getCameraPos() - mpHuman->getWorldPos()).length();
            }
            ofs0 = vec;
            ofs0.setLength(len);
            ls.p0 = pCamera->getCameraPos() + ofs0;
            ls.p1 = pCamera->getCameraPos() + vec;
            param.setCollisionTarget(2, 0x20000101, 1, true);
            if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(ls, false, &info, param)) {
                mIsAimWall = true;
                mAimPos = info.hit_pos;
            } else {
                mIsAimWall = true;
                mAimPos = pCamera->getCameraPos() + vec;
            }
        }
        mpHuman->setBowNetAimPos(mAimPos);
    } else if (mpHuman->isPlayer() && mIsFirstRecv) {
        mAimPos = mpHuman->getBowNetAimPos();
        mAimPos = mInterCmcAimPos.interporateRot(mAimPos, mpHuman->getWorldPos(), mpHuman->getDeltaTime());
    } else if (mpHuman->isPawn() || mpHuman->isNpc() || mpHuman->isHumanEnemy()) {
        if (mpHuman->isMaster() || mIsFirstRecv) {
            mAimPos = mpHuman->getBowNetAimPos();
        }
    }
}

void cPlActWpnBow::checkLow() {
    mIsLowUpdate = false;
    if (mIsLowActReq) {
        setLowAction(mLowActReqNo);
        mIsLowActReq = false;
    }
    if (!mpHuman->isMaster() && mpHuman->isBowLowActUpdate()) {
        mIsFirstRecv = true;
        nHumanBow::stNetData data = mpHuman->popBowLowNetData();
        mBowNetBitLow = data.getBowNetBit();
        if (mBowNetBitLow & 1) {
            mJumpType = JUMP_TYPE_V;
        } else {
            mJumpType = JUMP_TYPE_F;
        }
        setLowAction(static_cast<LOW_ACT_NO>(data.mActNo));
    }
    for (u32 i = 0; i < LOW_CHECK_NUM; i++) {
        if (!mpHuman->isMaster() && !lowCheckTbl[i].isCheckSlave) {
            continue;
        }
        bool isCheck = false;
        if (lowActTbl[mLowActNo].checkActBit & (1 << i)) {
            isCheck = true;
        } else if (lowActTbl[mLowActNo].cancelActBit & (1 << i)) {
            uModel::Motion* pMot = &mpHuman->mMotion[MOT_BASE];
            u32 seq = pMot->getSequence(1);
            if (lowCheckTbl[i].cancelSeq == 0xffff) {
                isCheck = true;
            } else if (seq & (1 << lowCheckTbl[i].cancelSeq)) {
                isCheck = true;
            }
        }
        if (mIsEndMotion) {
            isCheck = false;
        }
        if (isCheck) {
            if ((this->*lowCheckTbl[i].pCheckFunc)()) {
                setLowAction(lowCheckTbl[i].actNo);
                break;
            }
        }
    }
}

void cPlActWpnBow::checkUp() {
    moveCharge();
    mIsUpUpdate = false;
    if (mIsUpActReq) {
        setUpAction(mUpActReqNo);
        mIsUpActReq = false;
    }
    if (!mpHuman->isMaster() && mpHuman->isBowUpActUpdate()) {
        mIsFirstRecv = true;
        nHumanBow::stNetData data = mpHuman->popBowUpNetData();
        setUpAction(static_cast<UP_ACT_NO>(data.mActNo));
        mBowNetBit = data.mBowNetBit;
        mSlaveShotNum = data.mShlShotNum;
        if (mpHuman->getJob() == nHuman::JOB_ID_03) {
            mpHuman->mpJob03->setArrowNum(data.mArrowNum);
        }
        if (data.mActNo == UP_ACT_CHANGE) {
            s8 skillType = static_cast<s8>(data.mSkillType);
            if (mSelectedSkillType != skillType) {
                mSelectedSkillType = static_cast<SKILL_TYPE>(skillType);
                if (skillType != -1) {
                    setupSkillChange(true, false);
                } else {
                    setupSkillChange(false, false);
                }
            }
        }
    }
    for (u32 i = 0; i < UP_CHECK_NUM; i++) {
        if (!mpHuman->isMaster() && !upCheckTbl[i].isCheckSlave) {
            continue;
        }
        bool isCheck = false;
        if (upActTbl[mUpActNo].checkActBit & (1 << i)) {
            isCheck = true;
        } else if (upActTbl[mUpActNo].cancelActBit & (1 << i)) {
            uModel::Motion* pMot = mpHuman->getMotion(MOT_BASE);
            u32 seq = pMot->getSequence(1);
            if (upCheckTbl[i].cancelSeq == 0xffff || (seq & (1 << upCheckTbl[i].cancelSeq))) {
                isCheck = true;
            }
        }
        if (isCheck && (this->*upCheckTbl[i].pCheckFunc)()) {
            setUpAction(upCheckTbl[i].actNo);
            break;
        }
    }
}

__attribute__((weak)) void cPlActWpnBow::moveUp() {
    DDON_STUB("cPlActWpnBow::moveUp")
    /* stub */
}

void cPlActWpnBow::dispAimSight() {
    if (mpHuman->isMaster() && !getActParam()->isDispAimSight) {
        mpHuman->mpJob03->requestMoveSpline();
        checkJob03CS05Scale();
    }
    if (mpHuman->isMyPlayer()) {
        f32 accurate = mIdealAccurate;
        if (mpHuman->getJob() == nHuman::JOB_ID_03) {
            s32 level;
            s32 param;
            if (mLowActNo != LOW_ACT_WAIT && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0027, level, param, 0)) {
                accurate *= static_cast<f32>(param) / 100.0f;
            }
        }
        mInterAccurate.interporate(accurate, mpHuman->getDeltaTime());
        if (mUpActNo != UP_ACT_END) {
            if (mDispAimSightDelay <= 0.0f) {
                if (getActParam()->isDispAimSight) {
                    mpHuman->setIsDispAimSight(true);
                }
            } else {
                mDispAimSightDelay -= mpHuman->getDeltaTime();
            }
        }
    }
}

void cPlActWpnBow::initLow_Wait() {
    mpHuman->mVelocity.x = MtVector3::Zero.x;
    mpHuman->mVelocity.y = MtVector3::Zero.y;
    mpHuman->mVelocity.z = MtVector3::Zero.z;
    mpHuman->mVelocity.pad_ = 0.0f;
    mpHuman->mAcceleration.x = MtVector3::Zero.x;
    mpHuman->mAcceleration.y = MtVector3::Zero.y;
    mpHuman->mAcceleration.z = MtVector3::Zero.z;
    mpHuman->mAcceleration.pad_ = 0.0f;
    if (!mpHuman->isMaster()) {
        mpHuman->getSlavePtr()->setInterpolateType(7u);
    }
}

void cPlActWpnBow::moveLow_Wait() {
    mIdealAccurate = getActParam()->accurateWait;
    setLowerWaitMotion();
    explosionReload(MOT_TYPE());
    if (!getActParam()->isVJump) {
        if (getActParam()->isMovingJump) {
            mpHuman->mIsBowJumpEnable = true;
        }
    } else {
        mpHuman->mIsBowJumpEnable = true;
    }
}

void cPlActWpnBow::initLow_Walk() {
    if (!mpHuman->isMaster()) {
        mpHuman->getSlavePtr()->setInterpolateType(7u);
    }
}

void cPlActWpnBow::moveLow_Walk() {
    setLowerMotion(&getActParam()->motWalk_Low[0], 10.0f, false, false);
    mIdealAccurate = getActParam()->accurateWalk;
    if (!getActParam()->isVJump) {
        if (getActParam()->isMovingJump) {
            mpHuman->mIsBowJumpEnable = true;
        }
    } else {
        mpHuman->mIsBowJumpEnable = true;
    }
}

void cPlActWpnBow::initLow_Run() {
    if (!mpHuman->isMaster()) {
        mpHuman->getSlavePtr()->setInterpolateType(7u);
    }
}

void cPlActWpnBow::moveLow_Run() {
    setLowerMotion(&getActParam()->motRun_Low[0], 10.0f, false, false);
    mIdealAccurate = getActParam()->accurateRun;
    if (!getActParam()->isVJump) {
        if (getActParam()->isMovingJump) {
            mpHuman->mIsBowJumpEnable = true;
        }
    } else {
        mpHuman->mIsBowJumpEnable = true;
    }
}

void cPlActWpnBow::initLow_Turn() {
    if (mTurnType == TURN_LEFT) {
        setMotion(MOT_BASE, getActParam()->motTurnL, true, 0, 10.0f, 0.0f, 1.0f);
    } else {
        setMotion(MOT_BASE, getActParam()->motTurnR, true, 0, 10.0f, 0.0f, 1.0f);
    }
    mTurnFrame = mpHuman->getMotionFrame(MOT_BASE);
    mTurnNow = mpHuman->getAngle().y;
    if (!mpHuman->isMaster()) {
        mpHuman->getSlavePtr()->setInterpolateType(7);
    }
}

__attribute__((weak)) void cPlActWpnBow::moveLow_Turn() {
    DDON_STUB("cPlActWpnBow::moveLow_Turn")
    /* stub */
}

void cPlActWpnBow::initLow_JumpBgn() {
    mIdealAccurate = getActParam()->accurateJump;
    mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(getActParam()->motJumpBgn[mJumpType] | 1024), true, 0u, 10.0f, 0.0f, 1.0f);
    mpHuman->getSlavePtr()->setInterpolateType(2u);
}

void cPlActWpnBow::moveLow_JumpBgn() {
    if (!mpHuman->checkSeqCntMotionEnd(0u)) {
        return;
    }
    mIsLowActReq = true;
    mLowActReqNo = LOW_ACT_JUMP;
}

void cPlActWpnBow::initLow_Jump() {
    mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(getActParam()->motJumpNow[mJumpType] | 1024), true, 0u, 10.0f, 0.0f, 1.0f);
    mMoveRadian = mJumpInitMoveRad;
    mIsCheckLand = true;
    if (mJumpType == JUMP_TYPE_V) {
        mJumpParamCtrl.initializeY(mpHuman, 0u, 11u);
    } else {
        mJumpParamCtrl.initializeMoveRad(mpHuman, 0u, 11u);
    }
}

void cPlActWpnBow::moveLow_Jump() {
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    if (mUpActNo != UP_ACT_END) {
        return;
    }
    if (0.0f >= mpHuman->mVelocity.y) {
        mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(getActParam()->motFall | 1024), false, 0u, 10.0f, 0.0f, 1.0f);
    }
}

void cPlActWpnBow::initLow_Fall() {
    f32 accy = mpHuman->getComAdjustParam(0u);
    mpHuman->mAcceleration.x = 0.0f;
    mpHuman->mAcceleration.y = accy;
    mpHuman->mAcceleration.z = 0.0f;
    mpHuman->mAcceleration.pad_ = 0.0f;
    mIsCheckLand = true;
    mIdealAccurate = getActParam()->accurateFall;
    if (mUpActNo != UP_ACT_BGN) {
        mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(getActParam()->motFall | 1024), false, 0u, 10.0f, 0.0f, 1.0f);
    } else {
        mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(getActParam()->motJumpNow[1] | 1024), true, 0u, 10.0f, 5.0f, 1.0f);
    }
    if (!mpHuman->isMaster()) {
        mpHuman->getSlavePtr()->setInterpolateType(4u);
    }
}

void cPlActWpnBow::moveLow_Fall() {
}

void cPlActWpnBow::initLow_Land() {
    f32 t0 = getMoveSpeed();
    MtVector3 frame56(nDDOMath::calcVelocityXZ(t0, mMoveRadian));
    mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(getActParam()->motJumpEnd[mJumpType] | 1024), true, 0u, 10.0f, 0.0f, 1.0f);
    mpHuman->mVelocity.x = MtVector3::Zero.x;
    mpHuman->mVelocity.y = MtVector3::Zero.y;
    mpHuman->mVelocity.z = MtVector3::Zero.z;
    mpHuman->mVelocity.pad_ = 0.0f;
    mpHuman->mAcceleration.x = MtVector3::Zero.x;
    mpHuman->mAcceleration.y = MtVector3::Zero.y;
    mpHuman->mAcceleration.z = MtVector3::Zero.z;
    mpHuman->mAcceleration.pad_ = 0.0f;
    mIdealAccurate = getActParam()->accurateRun;
    if (!mpHuman->isMaster()) {
        mpHuman->getSlavePtr()->setInterpolateType(7u);
    }
    if (!mpHuman->isMaster()) {
        return;
    }
    if (mpHuman->getContextPlayerInfo() == nullptr) {
        return;
    }
    if (0.0f >= mpHuman->getContextPlayerInfo()->mBaseInfo.mStamina_pri) {
        mpHuman->getActionRequestPtr()->mRequestActionReq = 28;
    }
}

void cPlActWpnBow::moveLow_Land() {
    if (getActParam()->isMovingShot || (mpHuman->mMotion[1].mSequence[1] & 1) != 0) {
        MtVector3 vel;
        vel = nDDOMath::calcVelocityXZ(getMoveSpeed(), mMoveRadian);
        mpHuman->setVelocity(vel);
    }
    if (mpHuman->checkSeqCntMotionEnd(0)) {
        setLowActEnd();
    }
}

void cPlActWpnBow::finalLow_Land() {
}

bool cPlActWpnBow::checkLow_Fall() {
    if ((static_cast<unsigned int>(mLowActNo - 5) > 1) && !mpHuman->getScrCollisionPtr()->isHitLand()) {
        return true;
    }
    return false;
}

bool cPlActWpnBow::checkLow_Jump() {
    if (!getActParam()->isVJump && !getActParam()->isMovingJump) {
        return false;
    }
    if (!getActParam()->isAirShot) {
        if (mUpActNo == UP_ACT_SHOT) {
            return false;
        }
    }
    if (!getActParam()->isShootingJump) {
        if (mUpActNo == UP_ACT_SHOT) {
            if (!isOnMotSeq(MOT_BLEND1, 3)) {
                return false;
            }
        }
    }
    if (!mpHuman->getInputPtr()->mBtnInfo.trg.jump) {
        return false;
    }
    if (mpHuman->getInputPtr()->mMoveInfo.type == 0) {
        if (getActParam()->isVJump) {
            mJumpType = JUMP_TYPE_V;
        }
    } else {
        if (getActParam()->isMovingJump) {
            mJumpType = JUMP_TYPE_F;
        } else {
            mJumpType = JUMP_TYPE_V;
        }
    }
    return true;
}

bool cPlActWpnBow::checkLow_Walk() {
    if (!canMove()) {
        return false;
    }
    if (!getActParam()->isWalk) {
        return false;
    }
    u32 moveType = mpHuman->getInputPtr()->mMoveInfo.type;
    if (getActParam()->isRun) {
        if (mpHuman->isMaster()) {
            if (moveType != 1) {
                return false;
            }
        } else {
            if (mNetPosLengthSq > 22500.0f || mNetPosLengthSq < 400.0f) {
                return false;
            }
        }
    } else {
        if (mpHuman->isMaster()) {
            if (moveType == 0) {
                return false;
            }
        } else {
            if (mNetPosLengthSq < 2500.0f) {
                return false;
            }
        }
    }
    return true;
}

bool cPlActWpnBow::checkLow_Run() {
    if (!canMove()) {
        return false;
    }
    if (!getActParam()->isRun) {
        return false;
    }
    if (mpHuman->isMaster()) {
        u32 moveType = mpHuman->getInputPtr()->mMoveInfo.type;
        if (moveType != 2) {
            return false;
        }
    } else {
        MtVector3 netPos = mpHuman->getContextInterface().getNetPos();
        MtVector3 pos = mpHuman->getWorldPos();
        if ((netPos - pos).lengthSq() <= 22500.0f) {
            return false;
        }
    }
    return true;
}

bool cPlActWpnBow::checkLow_Wait() {
    if (mLowActNo == LOW_ACT_WALK || mLowActNo == LOW_ACT_RUN) {
        if (mpHuman->isMaster()) {
            if (canMove() && mpHuman->getInputPtr()->mMoveInfo.type != 0) {
                return false;
            }
        } else {
            if (canMove() && mNetPosLengthSq >= 400.0f) {
                return false;
            }
        }
        return true;
    }
    return isLowActEnd();
}

bool cPlActWpnBow::checkLow_Turn() {
    uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
    f32 angle;
    if (mpHuman->isMyPlayer()) {
        angle = pCamera->getAngleY();
    } else {
        MtVector3 vec(mpHuman->mCnsBowUpper.mDir);
        angle = nDDOMath::clampRadian(atan2f(vec.x, vec.z));
    }
    const f32 dif = nDDOMath::getRadianDifference(mpHuman->getAngle().y, angle);
    if (dif >= 0.0f) {
        if (__builtin_fabsf(dif) > 0.654498518f) {
            mTurnType = static_cast<TURN_TYPE>(1);
            return true;
        }
    } else {
        if (__builtin_fabsf(dif) > 0.785398245f) {
            mTurnType = static_cast<TURN_TYPE>(0);
            return true;
        }
    }
    return false;
}

bool cPlActWpnBow::checkLow_Land() {
    if (mIsCheckLand) {
        return mpHuman->getScrCollisionPtr()->isHitLand();
    } else {
        return false;
    }
}

void cPlActWpnBow::setLowAction(cPlActWpnBow::LOW_ACT_NO actNo) {
    struct Local {
        static inline nHumanBow::stNetData getNetDataLow(const cPlActWpnBow* self) {
            nHumanBow::stNetData data;
            data.setType(nHumanBow::stNetData::TYPE_LOW);
            data.setActNo(self->getLowActNo());
            data.setBowNetBit(self->mBowNetBitLow);
            if (self->mpHuman->getJob() == nHuman::JOB_ID_03) {
                data.mArrowNum = self->mpHuman->mpJob03->getArrowNum();
            }
            data.mIsFirstFrame = self->mIsFirstFrame;
            return data;
        }
    };
    if (lowActTbl[mLowActNo].pFinalFunc != nullptr) {
        (this->*lowActTbl[mLowActNo].pFinalFunc)();
    }
    mLowActNoOld2 = mLowActNoOld;
    mLowActNoOld = mLowActNo;
    mLowActNo = actNo;
    mIsLowUpdate = true;
    mIsLowActEnd = false;
    mIsCheckLand = false;
    mBowNetBitLow = 0;
    if (actNo == LOW_ACT_JUMP_BGN) {
        if (mJumpType == JUMP_TYPE_V) {
            mBowNetBitLow = 1;
        }
        if (mpHuman->isMaster()) {
            mpHuman->pushBowLowNetData(Local::getNetDataLow(this));
        }
    }
}

void cPlActWpnBow::setLowerWaitMotion() {
    if (mIsEndMotion) {
        return;
    }
    bool isForceSet = false;
    if (mIsLowerMotReset) {
        mIsLowerMotReset = false;
        isForceSet = true;
    }
    switch (mUpActNo) {
    case UP_ACT_BGN: {
        f32 frm = mpHuman->mMotion[1].getFrame();
        f32 nextMax;
        nMotion::MOTION_INFO* pMi = mpHuman->getMotionInfo(getActParam()->motBgn_Low | 1024);
        if (pMi != nullptr) {
            nextMax = static_cast<f32>(pMi->frame_num - 1);
            if (frm >= nextMax) {
                frm = 0.0f;
            }
        }
        if (!mIsUpActEnd) {
            setMotion(0, getActParam()->motBgn_Low, isForceSet, 0, 10.0f, frm, 1.0f);
        }
        return;
    }
    case UP_ACT_SHOT: {
        u32 motNo_up;
        bool isJob03Cs12 = mpHuman->getJob() == nHuman::JOB_ID_03 && getActParam()->customId == nHuman::CUSTOM_SKILL_ID_12;
        motNo_up = getActParam()->motWaitShot_Up;
        f32 frm = getMotionFrame(1, motNo_up);
        u32 motNo_low = mIsFinishShot ? getActParam()->motFinishShot_Low : getActParam()->motWaitShot_Low;
        if (isJob03Cs12) {
            if (mIsMissShot) {
                motNo_low = 1165;
            }
        }
        setMotion(0, motNo_low, isForceSet, 0, 10.0f, frm, 1.0f);
        return;
    }
    case UP_ACT_CHANGE: {
        f32 frm = getMotionFrame(1, getActParam()->motChange_UpWait);
        setMotion(0, getActParam()->motChange_Low, isForceSet, 0, 10.0f, frm, 1.0f);
        return;
    }
    case UP_ACT_END: {
        f32 frm = getMotionFrame(1, getActParam()->motEnd_Up);
        setMotion(0, getActParam()->motEnd_Low, isForceSet, 0, 10.0f, frm, 1.0f);
        return;
    }
    default:
        break;
    }
    setMotion(0, getActParam()->motWait_Low, isForceSet, 0, 10.0f, 0.0f, 1.0f);
}

void cPlActWpnBow::explosionReload(MOT_TYPE type) {
    if (mUpActNo == UP_ACT_SHOT) {
        if (getActParam()->isFastExplosionReload) {
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) == 1) {
                f32 motSpeed = mpHuman->getJobAdjustParam(27);
                if (mpHuman->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_02) > nHuman::HM_SKILL_LV_NONE) {
                    motSpeed = mpHuman->getJobAdjustParam(28);
                }
                mpHuman->setMotionSpeed(MOT_BLEND1, motSpeed);
            } else {
                mpHuman->setMotionSpeed(MOT_BLEND1, 1.0f);
            }
        }
    }
}

__attribute__((weak)) void cPlActWpnBow::setLowerMotion(const u8* motTbl, f32 hokan, bool forcible, bool baseSet) {
    DDON_STUB("cPlActWpnBow::setLowerMotion")
    /* stub */
}

f32 cPlActWpnBow::getMoveSpeed() {
    f32 moveSpd = 0.0f;
    u32 mode = 0;
    if (!mpHuman->isMaster()) {
        return moveSpd;
    }
    if (getLowActNo() == LOW_ACT_RUN) {
        if (getActParam()->isRun) {
            mode = 2;
        } else if (getActParam()->isWalk) {
            mode = 1;
        }
        moveSpd = mpHuman->getInputPtr()->mMoveInfo.speed;
    } else if (getLowActNo() == LOW_ACT_WALK) {
        if (getActParam()->isWalk) {
            mode = 1;
        } else if (getActParam()->isRun) {
            mode = 2;
        }
        moveSpd = mpHuman->getInputPtr()->mMoveInfo.speed;
    }
    if (mLowActNo == LOW_ACT_LAND) {
        if (mpHuman->isMaster()) {
            if (getActParam()->isRun) {
                if (mpHuman->getInputPtr()->mMoveInfo.type == 1) {
                    mode = 1;
                } else if (mpHuman->getInputPtr()->mMoveInfo.type == 2) {
                    mode = 2;
                } else {
                    return 0.0f;
                }
            } else if (getActParam()->isWalk) {
                if (mpHuman->getInputPtr()->mMoveInfo.type != 0) {
                    mode = 1;
                } else {
                    return 0.0f;
                }
            } else {
                return 0.0f;
            }
        } else {
            if (mNetPosLengthSq < 20.0f) {
                return 0.0f;
            } else if (mNetPosLengthSq >= 20.0f && mNetPosLengthSq < 150.0f) {
                mode = 1;
            } else if (mNetPosLengthSq >= 150.0f) {
                mode = 2;
            }
        }
        moveSpd = mpHuman->getInputPtr()->mMoveInfo.speed;
    }
    if (!mpHuman->isMaster()) {
        moveSpd = 1.0f;
    }
    if (mpHuman->getJob() == nHuman::JOB_ID_03 || mpHuman->getJob() == nHuman::JOB_ID_08) {
        if (static_cast<sAreaExt*>(sArea::getInstance())->isField()) {
            if (mode == 1) {
                return moveSpd * mpHuman->getJobAdjustParam(1);
            }
            return moveSpd * mpHuman->getJobAdjustParam(3);
        } else if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
            if (mode == 1) {
                return moveSpd * mpHuman->getJobAdjustParam(2);
            }
            return moveSpd * mpHuman->getJobAdjustParam(4);
        }
        if (mode == 1) {
            return moveSpd * mpHuman->getJobAdjustParam(1);
        }
        return moveSpd * mpHuman->getJobAdjustParam(3);
    }
    return 10.0f;
}

bool cPlActWpnBow::canBowActEnd() {
    if (mUpActNo == UP_ACT_BGN) {
        return false;
    }
    if (mUpActNo == UP_ACT_SHOT) {
        if ((mpHuman->mMotion[1].mSequence[0] & 0x4000000) == 0) {
            return false;
        }
    } else if (mUpActNo == UP_ACT_END) {
        return false;
    }
    return (mpHuman->getInputPtr()->mBtnInfo.on.raw & 8) == 0;
}

void cPlActWpnBow::initUp_Bgn() {
}

void cPlActWpnBow::moveUp_Bgn() {
    if (mpHuman->getJob() == nHuman::JOB_ID_03 && mpHuman->mpJob03->getArrowNum() == 0) {
        u32 motNo = ::nHumanBow::job03NoArrowWait;
        if (mLowActNo != LOW_ACT_WAIT) {
            if (mpHuman->getInputPtr()->mMoveInfo.type == 2) {
                motNo = ::nHumanBow::job03NoArrowRunMotNo[mMoveDir];
            } else if (mpHuman->getInputPtr()->mMoveInfo.type == 1) {
                motNo = ::nHumanBow::job03NoArrowWalkMotNo[mMoveDir];
            }
        }
        f32 frame = mpHuman->getMotionFrame(MOT_BLEND1);
        f32 hokan = 10.0f;
        setUpperMotion(motNo, motNo, motNo, hokan, false, frame, 1.0f, false);
    }
    if (mpHuman->getJob() == nHuman::JOB_ID_03 && mpHuman->getMotionNo(MOT_BLEND1) == ::nHumanBow::job03NoArrowWait && mpHuman->isMotionNextEnd(MOT_BASE)) {
        setUpActEnd();
    }
    if (mIsCustomBegin && mMoveUpBgnTimer >= 12.0f) {
        setUpActEnd();
    }
    if (mpHuman->isMotionNextEnd(MOT_BLEND1)) {
        setUpActEnd();
    }
    if (mpHuman->isMyPlayer() && mMoveUpBgnTimer == 0.0f) {
        if (mpAimCheck && mpAimCheck->getAimType() == uAimCheck::AIM_FALL_SHOT) {
            uCamera* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
            if (pCamera) {
                MtVector3 vec = pCamera->getTargetPos() - pCamera->getCameraPos();
                vec.setLength(getActParam()->checkLength);
                MtVector3 aimPos = pCamera->getCameraPos() + vec;
                mpHuman->setBowNetAimPos(aimPos);
            }
        }
    }
    mMoveUpBgnTimer += mpHuman->getDeltaTime();
}

void cPlActWpnBow::initUp_Wait() {
    if (mpHuman->isMaster() && getActParam()->isCoreSearch) {
        // workaround
        mpCoreSearch = static_cast<uCorePointSearch*>(sUnitManager::newDDOModel(uCorePointSearch::DTI, nullptr).mpUnit);
        if (mpCoreSearch != nullptr) {
            mpCoreSearch->setOwner(mpHuman);
            sUnit::getInstance()->addBottom(LINE_13, mpCoreSearch, sUnitExt::GPT_SHELL1);
            uCorePointSearch::cCoreSearchInfo info;
            info.mprColRes = mpHuman->getObjCollisionPtr()->getResource(1);
            info.mIndex = getActParam()->coreSearchNodeNo;
            info.mRadius = getActParam()->coreSearchRadius;
            info.mOffset0 = MtVector3(0.0f, 0.0f, 500.0f);
            info.mOffset1 = MtVector3(0.0f, 0.0f, getActParam()->checkLength);
            mpCoreSearch->initCoreSearch(info);
        }
    }
    if (mpHuman->getJob() == nHuman::JOB_ID_03 && getActParam()->customId == 11) {
        mJob03Cs11ShotNum = 0;
        mJob03Cs11ShotAddMotSpeed = 0.0f;
        if (mpEfcSpecial != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcSpecial, 4);
            mpEfcSpecial = nullptr;
        }
    }
}

void cPlActWpnBow::moveUp_Wait() {
    mpHuman->mIsBowAimUpWait = true;
    setUpperWaitMotion();
}

void cPlActWpnBow::finalUp_Wait() {
    if (mpCoreSearch == nullptr) {
        return;
    }
    mpCoreSearch->kill();
    mpCoreSearch = nullptr;
}

void cPlActWpnBow::initUp_Reload() {
    setUpperShotMotion(false, true, nullptr);
    endCharge();
    if (getActParam()->isShotRetNml) {
        if (getActParam()->seType == nHumanBow::cBowActParam::SE_SKILL) {
            requestSkillSE(getActParam()->seNoSkillEnd, mpHuman->getWorldPos());
        } else {
            requestCmnSE(getActParam()->seNoSkillEnd, mpHuman->getWorldPos());
        }
    }
    requestScopeSeEnd();
    mpHuman->getActionRequestPtr()->requestAction(8200);
    if (!getActParam()->isShotRetNml) {
        if (mpHuman->mpJob03 != nullptr) {
            switch (mSelectedSkillType) {
                case SKILL_TYPE_0:
                case SKILL_TYPE_1:
                case SKILL_TYPE_2:
                case SKILL_TYPE_3:
                    mpHuman->mpJob03->setReserveCustomSkill(mSelectedSkillType);
                    break;
                default:
                    break;
            }
        }
    }
}

void cPlActWpnBow::moveUp_Reload() {
}

void cPlActWpnBow::initUp_CustomSkill() {
    if (mpHuman->getJob() == nHuman::JOB_ID_03) {
        if (mRsvSkillType != SKILL_TYPE_NONE) {
            u32 actNo = 0;
            switch (getCustomSkillId(mRsvSkillType)) {
                case nHuman::CUSTOM_SKILL_ID_07:
                    actNo = nHuman::ACT_JOB03_CUSTOM07;
                    break;
                case nHuman::CUSTOM_SKILL_ID_09:
                    if (mpHuman->isMyPlayer()) {
                        if (mpHuman->getInputPtr()->mMoveInfo.type != 0) {
                            mpHuman->setFinalDir(mpHuman->getInputPtr()->mMoveInfo.dir, FLT_MAX);
                        }
                    }
                    actNo = nHuman::ACT_JOB03_CUSTOM09_NO_TURN;
                    break;
                case nHuman::CUSTOM_SKILL_ID_13:
                    actNo = nHuman::ACT_JOB03_CUSTOM13;
                    break;
                case nHuman::CUSTOM_SKILL_ID_14:
                    actNo = nHuman::ACT_JOB03_CUSTOM14;
                    break;
            }
            if (actNo != 0) {
                mpHuman->getActionRequestPtr()->requestAction(actNo);
            }
            if (mpHuman->mpJob03 != nullptr) {
                switch (mSelectedSkillType) {
                    case SKILL_TYPE_0:
                    case SKILL_TYPE_1:
                    case SKILL_TYPE_2:
                    case SKILL_TYPE_3:
                        mpHuman->mpJob03->setReserveCustomSkill(mSelectedSkillType);
                        break;
                }
                if (mUpActNoOld == UP_ACT_SHOT && getActParam()->isShotRetNml) {
                    mpHuman->mpJob03->setReserveCustomSkill(SKILL_TYPE_NONE);
                }
            }
        }
    } else if (mpHuman->getJob() == nHuman::JOB_ID_08) {
        mpHuman->getActionRequestPtr()->requestAction(0x100b);
    }
}

void cPlActWpnBow::moveUp_CustomSkill() {
}

void cPlActWpnBow::initUp_Shot() {
    mIsMissShot = false;
    isShotBgnCharge = false;
    mpActParamTemp = getActParam();
    mIsLowerMotReset = true;
    setShlLevel();
    if (mpHuman->getJob() == nHuman::JOB_ID_03 && getActParam()->customId == nHuman::CUSTOM_SKILL_ID_12) {
        if (!isChargeComp()) {
            mIsMissShot = true;
        }
    }
    setUpperShotMotion(false, true, nullptr);
    shlSetReq();
    if (getActParam()->isShotRetNml) {
        if (getActParam()->seType == nHumanBow::cBowActParam::SE_SKILL) {
            requestSkillSE(getActParam()->seNoSkillEnd, mpHuman->getWorldPos());
        } else {
            requestCmnSE(getActParam()->seNoSkillEnd, mpHuman->getWorldPos());
        }
    }
    if ((getActParam()->isWalk || getActParam()->isRun) && !getActParam()->isMovingShot) {
        MtVector3 cameraVec(0.0f, 0.0f, 1.0f);
        if (mpHuman->isMyPlayer()) {
            uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
            if (static_cast<sCameraExt*>(sCamera::getInstance())->isPlayerTargetCamera() && (pCamera->isPlTarCamOldCamera() || !pCamera->isInter())) {
                cameraVec = pCamera->getTargetPos() - pCamera->getCameraPos();
            } else if (!pCamera->isPlTarCamOldCamera() && pCamera->isInter()) {
                f32 rate = pCamera->getInterRate();
                if (rate > 0.85f) {
                    rate = (rate - 0.85f) / 0.15f;
                    cameraVec = (pCamera->getTargetPos() - pCamera->getCameraPos()).normalize();
                    cameraVec = MtVector3::lerp(mpHuman->mCnsBowUpper.mDir, cameraVec, rate);
                    if (cameraVec.lengthSq() <= 0.001f) {
                        cameraVec = mpHuman->mCnsBowUpper.mDir;
                    }
                } else {
                    cameraVec = mpHuman->mCnsBowUpper.mDir;
                }
            } else {
                cameraVec = mpHuman->mCnsBowUpper.mDir;
            }
        } else {
            cameraVec = mAimPos - MtVector3(mpHuman->getWorldMatrix(3).m[3]);
        }
        cameraVec = cameraVec.normalizeFast();
        if (cameraVec.lengthSq() <= 0.001f) {
            cameraVec = mpHuman->mCnsBowUpper.mDir;
        }
        MtQuaternion quat;
        f32 rot = nDDOMath::getAngleFromVector(cameraVec);
        mpHuman->mpRotateCtrl->setFinalAngleY(rot, -1.0f);
    }
    initUp_ShotSub();
    endCharge();
    if (mpEfcKamaeHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcKamaeHandle, 4);
        mpEfcKamaeHandle = nullptr;
    }
    stopMgcBowKamaeSe();
}

__attribute__((weak)) void cPlActWpnBow::moveUp_Shot() {
    DDON_STUB("cPlActWpnBow::moveUp_Shot")
    /* stub */
}

void cPlActWpnBow::finalUp_Shot() {
    mIsFinishShot = false;
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 3) {
        return;
    }
    if (getActParam()->customId == 2) {
        mpHuman->getObjCollisionPtr()->killNode(1u, 34u);
    } else {
        mpHuman->getObjCollisionPtr()->killNode(1u, 31u);
    }
}

void cPlActWpnBow::initup_Change() {
    if (getActParam()->customId != 0) {
        mpHuman->setCstmMotionSe(static_cast<nHuman::CUSTOM_SKILL_ENUM>(getActParam()->customId));
    }
    if (mpEfcKamaeHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcKamaeHandle, 4);
        mpEfcKamaeHandle = nullptr;
    }
    if (mpEfcSpecial != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcSpecial, 4);
        mpEfcSpecial = nullptr;
    }
    stopMgcBowKamaeSe();
    mJob03Cs11ShotNum = 0;
    mJob03Cs11ShotAddMotSpeed = 0.0f;
    if (mpHuman->isMyPlayer()) {
        uCamera* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
        if (pCamera != nullptr) {
            MtVector3 vec = pCamera->getTargetPos() - pCamera->getCameraPos();
            vec.setLength(getActParam()->checkLength);
            MtVector3 aimPos = pCamera->getCameraPos() + vec;
            mpHuman->setBowNetAimPos(aimPos);
        }
    }
    shlSetEnd();
}

void cPlActWpnBow::moveUp_Change() {
    if (mUpRoutine2 != 0) {
        if (mUpRoutine2 == 1) {
            if (mpHuman->mMotion[1].mFrame > getActParam()->chargeBgnFrameChange) {
                initChargeEfct();
                mUpRoutine2 = 2;
            }
        } else {
            if (mUpRoutine2 != 2) {
                return;
            }
        }
    } else {
        const nHumanBow::cBowActParam* v2_0 = getActParam();
        mpActParamTemp = v2_0;
        const u8* v2_1;
        if (mLowActNo != LOW_ACT_WAIT) {
            v2_1 = &v2_0->motChange_Up[mMoveDir];
        } else {
            v2_1 = &v2_0->motChange_UpWait;
        }
        f32 v3_2 = v2_0->changeSpeed;
        const u8* v3_1;
        if (!mIsFinishShot) {
            v3_1 = v2_1;
        } else {
            v3_1 = &v2_0->motFinishShot_Up;
        }
        mpHuman->setDDOMotion(MOT_BLEND1, static_cast<u32>((*v3_1) | 1024), true, 0u, 3.0f, 0.0f, v3_2);
        mIsLowerMotReset = true;
        mUpRoutine2 = 1;
        return;
    }
    setUpperChangeMotion(true, false);
    if (mpHuman->mMotion[1].isMotionNextEnd()) {
        mIsUpActEnd = true;
    }
}

void cPlActWpnBow::initUp_End() {
    evEnd();
    if (mpEfcHandleCharge != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleCharge, 2);
        mpEfcHandleCharge = nullptr;
    }
    if (mpEfcHandleChargeSkill != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleChargeSkill, 2);
        mpEfcHandleChargeSkill = nullptr;
    }
    if (mpEfcHandleLandMark != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleLandMark, 4);
        mpEfcHandleLandMark = nullptr;
    }
    if (mpEfcHandleFilter != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleFilter, 2);
        mpEfcHandleFilter = nullptr;
    }
    if (mpEfcKamaeHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcKamaeHandle, 4);
        mpEfcKamaeHandle = nullptr;
    }
    if (mpEfcSpecial != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcSpecial, 4);
        mpEfcSpecial = nullptr;
    }
    stopMgcBowKamaeSe();
    if (getActParam()->seType == nHumanBow::cBowActParam::SE_SKILL) {
        requestSkillSE(getActParam()->seNoSkillEnd, mpHuman->getWorldPos());
    } else {
        requestCmnSE(getActParam()->seNoSkillEnd, mpHuman->getWorldPos());
    }
    requestScopeSeEnd();
    if (mpHuman->getJob() == nHuman::JOB_ID_03 && getActParam()->customId == 12) {
        mIsEndMotion = true;
        mEndMotUp = getActParam()->motEnd_Up;
        mEndMotLow = getActParam()->motEnd_Low;
    }
    mSelectedSkillType = SKILL_TYPE_NONE;
    setupSkillChange(false, false);
    mIsFallEnd = true;
    if (mpHuman->isObjStatusOld(0x10000)) {
        mpHuman->setDDOMotion(MOT_BLEND1, 0x301, false, 0, 10.0f, 0.0f, 1.0f);
    }
    endCharge();
    mUpActNo = UP_ACT_END;
    clearReserve();
}

void cPlActWpnBow::moveUp_End() {
    if (mIsEndMotion) {
        if (this->cAction::mRno0 == 1) {
            if ((mpHuman->mMotion[0].mSequence[1] & 1u) != 0) {
                endActionNoSend();
            }
            if (isActionMotionEnd(MOT_BASE)) {
                endActionNoSend();
            }
        } else {
            if (this->cAction::mRno0 == 0) {
                mpHuman->setDDOMotion(MOT_BASE, mEndMotLow | 1024u, true, 0u, -1.0f, 0.0f, 1.0f);
                mpHuman->setDDOMotion(MOT_BLEND1, mEndMotUp | 1024u, true, 0u, -1.0f, 0.0f, 1.0f);
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
        }
    } else {
        if ((mpHuman->mObjStatusOld & 1ul) != 0) {
            if (static_cast<unsigned int>(mLowActNo) <= 3) {
                endActionNoSend();
            }
        } else {
            if (mIsFallEnd) {
                if (0.0f > mpHuman->mVelocity.y) {
                    mpHuman->getActionRequestPtr()->mFallAction = 25;
                    mpHuman->getActionRequestPtr()->mFallActionReq = 25;
                }
            }
        }
    }
}

bool cPlActWpnBow::checkUp_End() {
    if (mpAimCheck == nullptr && mpHuman->isMaster()) {
        return true;
    }
    switch (mUpActNo) {
    case UP_ACT_BGN:
    case UP_ACT_SHOT:
    case UP_ACT_CHANGE: {
        uModel::Motion* pMot = &mpHuman->mMotion[1];
        u32 seq = pMot->mSequence[1];
        if ((seq & 0x80) == 0) {
            return false;
        }
        break;
    }
    default:
        break;
    }
    if (mpHuman->isMyPlayer()) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->mIsEnableMenuUI) {
            return true;
        }
    }
    if (mIsShotRsv) {
        return false;
    }
    if (mRsvSkillType != SKILL_TYPE_NONE) {
        return false;
    }
    switch (mSelectedSkillType) {
    case SKILL_TYPE_NONE:
    case SKILL_TYPE_0:
    case SKILL_TYPE_1:
    case SKILL_TYPE_2:
    case SKILL_TYPE_3:
    case SKILL_TYPE_SHIJIMA:
        if (mpHuman->getInputPtr()->mBtnInfo.on.mainWeapon || mpHuman->getInputPtr()->mBtnInfo.on.subWeapon) {
            return false;
        }
        break;
    case SKILL_TYPE_NORMAL_2:
        if (mpHuman->getInputPtr()->mBtnInfo.on.mainWeapon) {
            return false;
        }
        break;
    default:
        if (mpHuman->getInputPtr()->mBtnInfo.on.subWeapon) {
            return false;
        }
        if (mpHuman->getJob() == nHuman::JOB_ID_03 && mpHuman->mpJob03->mArrowNum_Gi == 0 && mpHuman->getInputPtr()->mBtnInfo.on.mainWeapon) {
            return false;
        }
        break;
    }
    return true;
}

bool cPlActWpnBow::checkUp_Reload() {
    uHuman* t1 = mpHuman;
    if (t1->getContextPlayerInfo() == nullptr) {
        return false;
    }
    if (t1->getContextPlayerInfo()->mCurrentJob_pri != nHuman::JOB_ID_03) {
        return false;
    }
    if (t1->isMaster() && t1->mIsPlayer) {
        if (*reinterpret_cast<const bool*>(reinterpret_cast<const char*>(sGUI::getInstance()) + 0x2244)) {
            return false;
        }
    }
    if (mLowActNo == LOW_ACT_JUMP || mLowActNo == LOW_ACT_FALL) {
        return false;
    }
    do {
        if (mUpActNo == UP_ACT_SHOT) {
            if (mpHuman->getContextPlayerInfo() != nullptr) {
                if (mpHuman->getContextPlayerInfo()->mBaseInfo.mStamina_pri <= 0.0f) {
                    return false;
                }
            }
            if (getActParam()->isShotRetNml) {
                break;
            }
        }
        if (mChargeLv < getActParam()->usableLv) {
            return false;
        }
    } while (false);
    bool ck = true;
    if (mUpActNo == UP_ACT_BGN || mUpActNo == UP_ACT_SHOT) {
        uModel::Motion* pMot = &mpHuman->mMotion[MOT_BLEND1];
        u32 seq = *reinterpret_cast<const u32*>(reinterpret_cast<const char*>(pMot) + 0x144);
        if ((seq & 0x400u) != 0) {
            if ((mpHuman->getInputPtr()->mBtnInfo.trg.special0 | mpHuman->getInputPtr()->mBtnInfo.trg.special1) != 0) {
                mIsReloadRsv = true;
            }
        }
        ck = (seq & 0x200u) != 0;
    }
    if (!ck) {
        return false;
    }
    if ((mpHuman->getInputPtr()->mBtnInfo.trg.special0 | mpHuman->getInputPtr()->mBtnInfo.trg.special1) != 0 || mIsReloadRsv) {
        mIsReloadRsv = false;
        return true;
    }
    return false;
}

__attribute__((weak)) bool cPlActWpnBow::checkUp_CustomSkill() {
    DDON_STUB("cPlActWpnBow::checkUp_CustomSkill")
    return {};
}

bool cPlActWpnBow::checkUp_Change() {
    if (mpHuman->isMyPlayer()) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableMenuUI()) {
            return false;
        }
    }
    if (mpHuman->getJob() == nHuman::JOB_ID_03 && mpHuman->mpJob03->mArrowNum_Gi == 0) {
        return false;
    }
    if (!reserveSkillChange(false)) {
        return false;
    }
    if (mpHuman->getJob() == nHuman::JOB_ID_03) {
        switch (getCustomSkillId(mRsvSkillType)) {
        case nHuman::CUSTOM_SKILL_ID_07:
        case nHuman::CUSTOM_SKILL_ID_09:
        case nHuman::CUSTOM_SKILL_ID_13:
        case nHuman::CUSTOM_SKILL_ID_14:
            mRsvSkillType = SKILL_TYPE_NONE;
            return false;
        default:
            break;
        }
    }
    if (mUpActNo == UP_ACT_SHOT && getActParam()->isShotRetNml) {
        mSelectedSkillType = mRsvSkillType;
    } else if (mRsvSkillType == mSelectedSkillType) {
        mSelectedSkillType = SKILL_TYPE_NONE;
    } else {
        mSelectedSkillType = mRsvSkillType;
    }
    const nHumanBow::cBowActParam* pBowParam;
    if (mSelectedSkillType == SKILL_TYPE_NORMAL_2) {
        pBowParam = mpNml2ActParam;
    } else if (mSelectedSkillType == SKILL_TYPE_NORMAL_CHANGE) {
        pBowParam = mpNmlActParam;
    } else if (mSelectedSkillType == SKILL_TYPE_SHIJIMA) {
        pBowParam = mpShijimaParam;
    } else {
        pBowParam = mCSActParamPtrs[mSelectedSkillType];
    }
    if (pBowParam && pBowParam->isNoAir) {
        bool isNoAir = mpHuman->isObjStatusOld(2);
        if (mLowActNo == LOW_ACT_JUMP_BGN || mLowActNo == LOW_ACT_JUMP || mLowActNo == LOW_ACT_FALL) {
            isNoAir = true;
        }
        if (isNoAir) {
            mRsvSkillType = SKILL_TYPE_NONE;
            mSelectedSkillType = SKILL_TYPE_NONE;
            return false;
        }
    }
    setupSkillChange(true, false);
    return true;
}

bool cPlActWpnBow::checkUp_Shot() {
    if (mpHuman->isMyPlayer() && static_cast<sGUIExt*>(sGUI::getInstance())->mIsEnableMenuUI) {
        return false;
    }
    if (mIsFinishShot) {
        return false;
    }
    if (!getActParam()->isAirShot) {
        if (mLowActNo == LOW_ACT_JUMP || mLowActNo == LOW_ACT_FALL) {
            return false;
        }
    }
    if (mUpActNo == UP_ACT_SHOT && mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->getStamina() <= 0.0f) {
        return false;
    }
    if (!(mUpActNo == UP_ACT_SHOT && canShot()) && mChargeLv < mpActParam->usableLv) {
        return false;
    }
    if (mpHuman->getJob() == nHuman::JOB_ID_03 && mpHuman->isMaster() && mpHuman->mpJob03->mArrowNum_Gi == 0) {
        if (mpHuman->isMyPlayer() && isTriShootButton()) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), 105, mpHuman, mpHuman, -1);
        }
        return false;
    }
    if (mUpActNo == UP_ACT_BGN || mUpActNo == UP_ACT_WAIT || mUpActNo == UP_ACT_SHOT || mUpActNo == UP_ACT_CHANGE) {
        bool ck = false;
        if (mUpActNo != UP_ACT_WAIT) {
            uModel::Motion* pMot = &mpHuman->mMotion[1];
            u32 seq = pMot->getSequence(1);
            if (seq & 4) {
                if (isTriShootButton()) {
                    mIsShotRsv = true;
                }
            }
            if (seq & 2) {
                ck = true;
            }
        } else {
            ck = true;
        }
        if (ck) {
            if (isTriShootButton() || mIsShotRsv) {
                bool isCs12 = (mpHuman->getJob() == nHuman::JOB_ID_08 && getActParam()->customId == 12);
                if (mpHuman->mIsPlayer || mpHuman->isPawnCanShot() || isCs12) {
                    bool isEnable = true;
                    if (getActParam()->shootType == nHumanBow::cBowActParam::SHOOT_FALL && mpHuman->getJob() == nHuman::JOB_ID_03) {
                        isEnable = mpHuman->mpJob03->isEnableUpShot();
                    }
                    if (!isEnable) {
                        return false;
                    }
                    mIsShotRsv = false;
                    if (getActParam()->isShotRetNml && mUpActNo == UP_ACT_SHOT) {
                        mSelectedSkillType = SKILL_TYPE_NONE;
                        setupSkillChange(false, false);
                    }
                    mTimer = getActParam()->shotWait;
                    return true;
                }
                mIsShotRsv = false;
            }
            mpHuman->setIsPawnCanShot(true);
        }
        if (mpAimCheck != nullptr) {
            mpAimCheck->setActive(true);
        }
    } else {
        if (mpAimCheck != nullptr) {
            mpAimCheck->setActive(false);
        }
    }
    return false;
}

bool cPlActWpnBow::checkUp_Wait() {
    return mIsUpActEnd;
}

void cPlActWpnBow::moveCharge() {
    if (mIsChargeReset) {
        mpHuman->getChargeCtrlPtr()->chargeReset();
        mChargeLv = 0;
        mIsChargeReset = false;
    }
    if (!canCharge()) {
        return;
    }
    if (getActParam()->maxChargeLv == 0) {
        return;
    }
    if (!isChargeComp()) {
        if (mChargeLv < mpHuman->getChargeCtrlPtr()->getNowChargeLevel()) {
            mChargeLv++;
            setChargeCompEfct();
            if (getActParam()->efOption & 1) {
                if (mChargeLv == getActParam()->maxChargeLv) {
                    if (mpEfcHandleCharge != nullptr) {
                        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleCharge, 2);
                        mpEfcHandleCharge = nullptr;
                    }
                    if (mpEfcHandleChargeSkill != nullptr) {
                        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleChargeSkill, 2);
                        mpEfcHandleChargeSkill = nullptr;
                    }
                }
            }
            switch (getActParam()->seType) {
                case nHumanBow::cBowActParam::SE_SKILL:
                    if (mChargeLv != 0 && mChargeLv <= 5) {
                        requestSkillSE(getActParam()->seNoChargeCmp[mChargeLv - 1], mpHuman, 2);
                    }
                    break;
                case nHumanBow::cBowActParam::SE_CMN:
                    requestCmnSE(getActParam()->seNoChargeCmp[0], mpHuman, 2);
                    break;
            }
        }
    }
}

cPlActWpnBow::SKILL_TYPE cPlActWpnBow::getTrgForceCancelCustomSkillType() {
    if (mpHuman->getJob() != nHuman::JOB_ID_03) {
        return SKILL_TYPE_NONE;
    }
    SKILL_TYPE type = SKILL_TYPE_NONE;
    nHuman::CUSTOM_SKILL_PALLET skillPalletNo = nHuman::CUSTOM_SKILL_PALLET_NONE;
    bool isRightPallet = false;
    bool isFind = mpHuman->getCustomSkillPalletFromSkillID(nHuman::CUSTOM_SKILL_ID_09, skillPalletNo, isRightPallet);
    if (isFind) {
        SKILL_TYPE cs09Type = SKILL_TYPE_NONE;
        if (isRightPallet) {
            if (skillPalletNo == nHuman::CUSTOM_SKILL_PALLET_1) {
                cs09Type = SKILL_TYPE_0;
            } else {
                cs09Type = SKILL_TYPE_1;
            }
        } else {
            if (skillPalletNo == nHuman::CUSTOM_SKILL_PALLET_1) {
                cs09Type = SKILL_TYPE_2;
            } else {
                cs09Type = SKILL_TYPE_3;
            }
        }
        switch (cs09Type) {
        case SKILL_TYPE_0:
            if (mpHuman->getInputPtr()->mBtnInfo.trg.customSkill0) {
                type = SKILL_TYPE_0;
            }
            break;
        case SKILL_TYPE_1:
            if (mpHuman->getInputPtr()->mBtnInfo.trg.customSkill1) {
                type = SKILL_TYPE_1;
            }
            break;
        case SKILL_TYPE_2:
            if (mpHuman->getInputPtr()->mBtnInfo.trg.customSkill2) {
                type = SKILL_TYPE_2;
            }
            break;
        case SKILL_TYPE_3:
            if (mpHuman->getInputPtr()->mBtnInfo.trg.customSkill3) {
                type = SKILL_TYPE_3;
            }
            break;
        default:
            break;
        }
    }
    return type;
}

bool cPlActWpnBow::reserveSkillChange(bool forceCheck) {
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->isStaminaEmpty()) {
        return false;
    }
    if (mUpActNo == UP_ACT_WAIT) {
        if (mRsvSkillType != SKILL_TYPE_NONE) {
            return true;
        }
        SKILL_TYPE type = getReserveSkillType();
        if (static_cast<u32>(type) <= SKILL_CUSTOM_END) {
            if (mpHuman->getOcdCtrlPtr()->isOcdActive(0x1007)) {
                return false;
            }
        }
        mRsvSkillType = type;
        mRsvBtnInfo = mpHuman->getInputPtr()->mBtnInfo.trg;
        if (type != SKILL_TYPE_NONE) {
            return true;
        }
    }
    if (mRsvSkillType == SKILL_TYPE_NONE || forceCheck) {
        SKILL_TYPE type = getReserveSkillType();
        switch (type) {
            case SKILL_TYPE_NONE:
                break;
            case SKILL_TYPE_0:
            case SKILL_TYPE_1:
            case SKILL_TYPE_2:
            case SKILL_TYPE_3:
                if (mpHuman->getOcdCtrlPtr()->isOcdActive(0x1007)) {
                    return false;
                }
                if (isOnMotSeq(MOT_BLEND1, 6)) {
                    mRsvSkillType = type;
                    mRsvBtnInfo = mpHuman->getInputPtr()->mBtnInfo.trg;
                } else if (isOnMotSeq(MOT_BLEND1, 5)) {
                    mRsvSkillType = type;
                    mRsvBtnInfo = mpHuman->getInputPtr()->mBtnInfo.trg;
                    return true;
                }
                if (mpHuman->getJob() == nHuman::JOB_ID_03 && getCustomSkillId(type) == nHuman::CUSTOM_SKILL_ID_09 && !mpHuman->isObjStatusOld(2)) {
                    mRsvSkillType = type;
                    mRsvBtnInfo = mpHuman->getInputPtr()->mBtnInfo.trg;
                }
                break;
            case SKILL_TYPE_SHIJIMA:
                if (isOnMotSeq(MOT_BLEND1, 6)) {
                    mRsvSkillType = type;
                    mRsvBtnInfo = mpHuman->getInputPtr()->mBtnInfo.trg;
                } else if (isOnMotSeq(MOT_BLEND1, 5)) {
                    mRsvSkillType = type;
                    mRsvBtnInfo = mpHuman->getInputPtr()->mBtnInfo.trg;
                    return true;
                }
                break;
            default:
                if (isOnMotSeq(MOT_BLEND1, 8)) {
                    mRsvSkillType = type;
                    mRsvBtnInfo = mpHuman->getInputPtr()->mBtnInfo.trg;
                }
                break;
        }
    }
    if (mRsvSkillType != SKILL_TYPE_NONE) {
        if (static_cast<u32>(mRsvSkillType) <= SKILL_CUSTOM_END) {
            if (mpHuman->getOcdCtrlPtr()->isOcdActive(0x1007)) {
                return false;
            }
            if (isOnMotSeq(MOT_BLEND1, 5)) {
                return true;
            }
            if (mpHuman->getJob() == nHuman::JOB_ID_03 && getCustomSkillId(mRsvSkillType) == nHuman::CUSTOM_SKILL_ID_09 && !mpHuman->isObjStatusOld(2)) {
                return true;
            }
        } else if (isOnMotSeq(MOT_BLEND1, 7)) {
            return true;
        }
    } else {
        mRsvSkillType = getReserveSkillType();
        mRsvBtnInfo = mpHuman->getInputPtr()->mBtnInfo.trg;
    }
    return false;
}

void cPlActWpnBow::initCharge() {
    endCharge();
    if (mpHuman->getJob() == nHuman::JOB_ID_03 && mpHuman->mpJob03->mArrowNum_Gi == 0) {
        return;
    }
    if (getActParam()->maxChargeLv != 0 && mpHuman->getChargeCtrlPtr() != nullptr) {
        mpHuman->getChargeCtrlPtr()->setupChargeStart(getActParam()->maxChargeLv, true, 2);
        for (u32 i = 0; i < getActParam()->maxChargeLv; i++) {
            f32 charge_time = getActParam()->chargeFrames[i];
            mpHuman->getChargeCtrlPtr()->setChargeParm(i, charge_time, 1.0f, getActParam()->chargeJustFrames[i]);
        }
        if (mpHuman->getJob() == nHuman::JOB_ID_08 && getActParam()->customId == nHuman::CUSTOM_SKILL_ID_12) {
            u32 lv = mpHuman->getCustomSkillLv(nHuman::CUSTOM_SKILL_ID_12);
            f32 chantTime = mpHuman->getJobAdjustParam(lv + 0x18);
            mpHuman->getChargeCtrlPtr()->setChargeParm(0, chantTime, 1.0f, 7.0f);
        }
        if (mpHuman->isMaster()) {
            mpHuman->getChargeCtrlPtr()->requestChargeStart();
        }
    }
    initChargeEfct();
}

cEfcHandle* cPlActWpnBow::setEffect(rEffectProvider* prEpv, s32 index, s32 no, const MtVector3& pos, f32 scale) {
    if (no < 0) {
        return nullptr;
    }
    sEffectExt::EfcParam param;
    param.setPos(pos);
    param.setScale(scale);
    param.setMaterialFlag(getElementMaterialFlag());
    return static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(prEpv, index, no, param, mpHuman);
}

void cPlActWpnBow::setChargeCompEfct() {
    uDDOModel* pParent = mpHuman;
    if (getActParam()->efOption & 2) {
        if (pParent->mpEquip != nullptr) {
            pParent = pParent->mpEquip->getWeapon(0);
        } else {
            pParent = nullptr;
        }
        if (mChargeLv == 1) {
            setEffect(mprEpvCmn, getActParam()->epvIndex, getActParam()->epvNoChargeComp, pParent);
        }
    }
    if (mChargeLv != 0 && mChargeLv <= 5) {
        setEffect(mprEpvSkill, getActParam()->epvIndexSkill, getActParam()->epvNoChargeCompCs[mChargeLv - 1], pParent);
    }
}

void cPlActWpnBow::requestBowCamera() {
    s32 no = -1;
    if (mUpActNo == UP_ACT_SHOT) {
        switch (getCameraPresetNo()) {
        case 2:
            no = getActParam()->cameraShotA;
            break;
        case 3:
            no = getActParam()->cameraShotB;
            break;
        }
    }
    if (no == -1) {
        if (mChargeLv >= getActParam()->maxChargeLv && getActParam()->cameraNoCharge >= 0) {
            no = getActParam()->cameraNoCharge;
        } else {
            no = getBowCameraNo();
        }
        if (mSkillTime <= 65.0f && mpHuman->getJob() == nHuman::JOB_ID_03 && getActParam()->customId == 12) {
            no = 119;
        }
    }
    if (no < 0) {
        no = getActParam()->cameraNoA;
    }
    if (sGame::getInstance()->getCharData()->getOptionData().mCamRangeBow != 0 && no > 90) {
        no -= 50;
    }
    static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(no, mpModel, false);
}

__attribute__((weak)) void cPlActWpnBow::shlSetMove() {
    DDON_STUB("cPlActWpnBow::shlSetMove")
    /* stub */
}

void cPlActWpnBow::setUpperWaitMotion() {
    f32 frame = mpHuman->getMotionFrame(0);
    f32 hokan = 10.0f;
    if (mpHuman->getJob() == nHuman::JOB_ID_03 && mpHuman->mpJob03->mArrowNum_Gi == 0) {
        u32 motNo = ::nHumanBow::job03NoArrowWait;
        if (mLowActNo != LOW_ACT_WAIT) {
            if (mpHuman->getInputPtr()->mMoveInfo.type == 1) {
                motNo = ::nHumanBow::job03NoArrowWalkMotNo[mMoveDir];
            } else if (mpHuman->getInputPtr()->mMoveInfo.type == 2) {
                motNo = ::nHumanBow::job03NoArrowRunMotNo[mMoveDir];
            }
        }
        setUpperMotion(motNo, motNo, motNo, hokan, false, frame, 1.0f, false);
        return;
    }
    switch (mLowActNo) {
    case LOW_ACT_WAIT:
        setUpperMotion(getActParam()->motWait_Up, 0, 0, hokan, false, frame, 1.0f, false);
        break;
    case LOW_ACT_WALK:
        setUpperMotion(getActParam()->motWalk_Up[mMoveDir], 0, 0, hokan, false, frame, 1.0f, false);
        mpHuman->setMotionSpeed(MOT_BLEND1, getMoveMotionSpeed());
        break;
    case LOW_ACT_RUN:
        setUpperMotion(getActParam()->motRun_Up[mMoveDir], 0, 0, hokan, false, frame, 1.0f, false);
        mpHuman->setMotionSpeed(MOT_BLEND1, getMoveMotionSpeed());
        break;
    case LOW_ACT_JUMP:
        if (mJumpType == JUMP_TYPE_F) {
            if (mMoveType == 0) {
                setUpperMotion(getActParam()->motWalk_Up[mMoveDir], 0, 0, hokan, false, frame, 1.0f, false);
            } else {
                setUpperMotion(getActParam()->motRun_Up[mMoveDir], 0, 0, hokan, false, frame, 1.0f, false);
            }
        } else {
            setUpperMotion(getActParam()->motWait_Up, 0, 0, hokan, false, 0.0f, 1.0f, false);
        }
        break;
    default:
        break;
    }
}

__attribute__((weak)) void cPlActWpnBow::setUpperShotMotion(bool isFrameContinue, bool forcible, const nHumanBow::cBowActParam* pActParam) {
    DDON_STUB("cPlActWpnBow::setUpperShotMotion")
    /* stub */
}

void cPlActWpnBow::shlSetReq() {
    mShlSetRoutine = SHL_SET_NOW;
    mShlSetFrame = 0.0f;
    mShlSetNum = 0;
    setShotEfct();
    s16 shotSe = getActParam()->seNoShot;
    if (shotSe >= 0) {
        if (!mpHuman->isMyPlayer() && (getActParam()->seOption & 0x20) == 0) {
            shotSe += 500;
        }
        if (getActParam()->seType == nHumanBow::cBowActParam::SE_SKILL) {
            requestSkillSE(shotSe, mpModel->mpEquip->getWeapon(0), 0);
        } else if (getActParam()->seType == nHumanBow::cBowActParam::SE_CMN) {
            requestCmnSE(shotSe, mpModel->mpEquip->getWeapon(0), 0);
        }
    }
    u32 customId = getActParam()->customId;
    u32 lv = 0;
    if (customId - 1 < 20) {
        lv = mpHuman->getCustomSkillLv(static_cast<nHuman::CUSTOM_SKILL_ENUM>(customId));
    }
    mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_JOB, getActParam()->staminaId, lv, false);
    if (mpHuman->getChargeCtrlPtr() != nullptr) {
        if (mChargeLv != 0) {
            mpHuman->getChargeCtrlPtr()->setIsJust(mpHuman->getChargeCtrlPtr()->cheackJust());
            if (mpHuman->getChargeCtrlPtr()->cheackJust()) {
                mpHuman->requestJustEffect();
                if (mpHuman->getContextPlayerInfo() != nullptr) {
                    s32 ab_lv;
                    s32 ab_param;
                    if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0)) {
                        if (getActParam()->customId != 0) {
                            f32 ab_value = static_cast<f32>(ab_param) / 100.0f;
                            mpHuman->getStaminaCtrl().setExtDecreaseRate(mpHuman->getStaminaCtrl().getExtDecreaseRate() * ab_value);
                        } else {
                            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0)) {
                                mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_CMN, 0x17, ab_lv, false);
                            }
                        }
                    }
                }
            }
        } else {
            mpHuman->getChargeCtrlPtr()->setIsJust(false);
        }
    }
}

__attribute__((weak)) void cPlActWpnBow::initUp_ShotSub() {
    DDON_STUB("cPlActWpnBow::initUp_ShotSub")
    /* stub */
}

cEfcHandle* cPlActWpnBow::setEffect(rEffectProvider* prEpv, s32 index, s32 no, uDDOModel* pParent) {
    if (no < 0) {
        return nullptr;
    }
    sEffectExt::EfcParam param;
    param.setParent(pParent, -1);
    param.setMaterialFlag(getElementMaterialFlag());
    return static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(prEpv, index, no, param, mpHuman);
}

void cPlActWpnBow::setUpperChangeMotion(bool isFrameContinue, bool forcible) {
    u32 motNoUp = getActParam()->motChange_UpWait;
    if (mLowActNo != LOW_ACT_WAIT) {
        motNoUp = getActParam()->motChange_Up[mMoveDir];
    }
    f32 hokan = 3.0f;
    f32 frameUp = 0.0f;
    if (isFrameContinue) {
        frameUp = getMotionFrame(MOT_BLEND1, motNoUp);
        hokan = 5.0f;
    }
    setUpperMotion(motNoUp, motNoUp, motNoUp, hokan, forcible, frameUp, getActParam()->changeSpeed, false);
}

void cPlActWpnBow::initChargeEfct() {
    if (mpEfcHandleCharge != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleCharge, sEffectExt::EFC_END_TYPE_KILL);
        mpEfcHandleCharge = nullptr;
    }
    if (mpEfcHandleChargeSkill != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleChargeSkill, sEffectExt::EFC_END_TYPE_KILL);
        mpEfcHandleChargeSkill = nullptr;
    }
    if ((getActParam()->efOption & nHumanBow::cBowActParam::EO_CHARGE_EF_WPN) != 0) {
        if (getActParam()->epvNoCharge >= 0) {
            mpEfcHandleCharge = setEffect(mprEpvCmn, getActParam()->epvIndex, getActParam()->epvNoCharge);
        } else if (getActParam()->epvNoChargeStart >= 0) {
            mpEfcHandleChargeSkill = setEffect(mprEpvSkill, getActParam()->epvIndexSkill, getActParam()->epvNoChargeStart);
        }
    } else {
        if (getActParam()->epvNoCharge >= 0) {
            mpEfcHandleCharge = setEffect(mprEpvCmn, getActParam()->epvIndex, getActParam()->epvNoCharge, mpHuman);
        } else if (getActParam()->epvNoChargeStart >= 0) {
            mpEfcHandleChargeSkill = setEffect(mprEpvSkill, getActParam()->epvIndexSkill, getActParam()->epvNoChargeStart, mpHuman);
        }
    }
    switch (getActParam()->seType) {
    case nHumanBow::cBowActParam::SE_SKILL: {
        s32 t1 = getActParam()->seNoChargeBgn;
        if (t1 >= 0) {
            rSoundRequest* t2 = mpHuman->getCstmShlSe(static_cast<nHuman::CUSTOM_SKILL_ENUM>(getActParam()->customId));
            static_cast<sSoundExt*>(sSound::mpInstance)->requestSeEx(t2, t1, mpHuman, mpHuman, 2);
        }
        break;
    }
    case nHumanBow::cBowActParam::SE_CMN: {
        s32 t3 = getActParam()->seNoChargeBgn;
        if (t3 >= 0) {
            rSoundRequest* t4 = mpHuman->getCommonShlSe();
            static_cast<sSoundExt*>(sSound::mpInstance)->requestSeEx(t4, t3, mpHuman, mpHuman, 2);
        }
        break;
    }
    }
}

void cPlActWpnBow::setShotEfct() {
    u32 isPlConst = getActParam()->efOption & nHumanBow::cBowActParam::EO_CMN_SHOT_CONST_PL;
    if (mChargeLv == 0 && getActParam()->epvNoShot >= 0) {
        if (isPlConst) {
            setEffect(mprEpvSkill, getActParam()->epvIndexSkill, getActParam()->epvNoShot, mpHuman);
        } else {
            setEffect(mprEpvSkill, getActParam()->epvIndexSkill, getActParam()->epvNoShot);
        }
    }
    
    if (mChargeLv != 0 && mChargeLv <= nHumanBow::cBowActParam::CHARGE_LV_NUM) {
        bool isJust = getActParam()->epvNoJustShot >= 0 && (mpHuman->isMaster()
            ? mpHuman->getChargeCtrlPtr()->cheackJust()
            : (mBowNetBit & nHumanBow::stNetData::BOW_BIT_CHARGE_JUST) != 0);
        if (!isJust) {
            if (getActParam()->epvNoChargeShotCs[mChargeLv - 1u] >= 0) {
                if (isPlConst) {
                    setEffect(mprEpvSkill, getActParam()->epvIndexSkill, getActParam()->epvNoChargeShotCs[mChargeLv - 1u], mpHuman);
                } else {
                    setEffect(mprEpvSkill, getActParam()->epvIndexSkill, getActParam()->epvNoChargeShotCs[mChargeLv - 1u]);
                }
            }
        } else {
            if (isPlConst) {
                setEffect(mprEpvSkill, getActParam()->epvIndexSkill, getActParam()->epvNoJustShot, mpHuman);
            } else {
                setEffect(mprEpvSkill, getActParam()->epvIndexSkill, getActParam()->epvNoJustShot);
            }
        }
    }
}

__attribute__((weak)) void cPlActWpnBow::setShl(s32 group, s32 no, f32 degX, f32 degY, f32 wait) {
    DDON_STUB("cPlActWpnBow::setShl")
    /* stub */
}

cPlActWpnBow::SKILL_TYPE cPlActWpnBow::getReserveSkillType() {
    SKILL_TYPE type = SKILL_TYPE_NONE;
    if (mSelectedSkillType == SKILL_TYPE_SHIJIMA) {
        bool isTrg;
        if (sInputManager::getInstance()->getInputMode() == 0) {
            isTrg = mpHuman->getInputPtr()->mBtnInfo.trg.camReset;
        } else {
            isTrg = mpHuman->getInputPtr()->mBtnInfo.trg.chgMode;
        }
        if (isTrg) {
            if (mpHuman->getInputPtr()->mBtnInfo.on.subWeapon) {
                return SKILL_TYPE_NORMAL_CHANGE;
            }
            if (mpHuman->getInputPtr()->mBtnInfo.on.mainWeapon) {
                return SKILL_TYPE_NORMAL_2;
            }
        }
    }
    if (mpHuman->getJob() == nHuman::JOB_ID_03) {
        type = getTrgForceCancelCustomSkillType();
        if (type != SKILL_TYPE_NONE) {
            return type;
        }
    }
    cpInput* pInput = mpHuman->getInputPtr();
    if (pInput->mBtnInfo.trg.customSkill0) {
        if (getCustomSkillId(SKILL_TYPE_0) != nHuman::CUSTOM_SKILL_ID_NONE) {
            type = SKILL_TYPE_0;
        }
    }
    if (pInput->mBtnInfo.trg.customSkill1 && type == SKILL_TYPE_NONE) {
        if (getCustomSkillId(SKILL_TYPE_1) != nHuman::CUSTOM_SKILL_ID_NONE) {
            type = SKILL_TYPE_1;
        }
    }
    if (pInput->mBtnInfo.trg.customSkill2 && type == SKILL_TYPE_NONE) {
        if (getCustomSkillId(SKILL_TYPE_2) != nHuman::CUSTOM_SKILL_ID_NONE) {
            type = SKILL_TYPE_2;
        }
    }
    if (pInput->mBtnInfo.trg.customSkill3 && type == SKILL_TYPE_NONE) {
        if (getCustomSkillId(SKILL_TYPE_3) != nHuman::CUSTOM_SKILL_ID_NONE) {
            type = SKILL_TYPE_3;
        }
    }
    if (mpHuman->getJob() == nHuman::JOB_ID_03) {
        if (mpHuman->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_03) != nHuman::HM_SKILL_LV_NONE && type == SKILL_TYPE_NONE) {
            bool isTrg;
            if (sInputManager::getInstance()->getInputMode() == 0) {
                isTrg = mpHuman->getInputPtr()->mBtnInfo.trg.camReset;
            } else {
                isTrg = mpHuman->getInputPtr()->mBtnInfo.trg.chgMode;
            }
            if (isTrg && mpHuman->isObjStatusOld(1)) {
                type = SKILL_TYPE_SHIJIMA;
            }
        }
    }
    if (type == SKILL_TYPE_NONE) {
        if (mSelectedSkillType > SKILL_CUSTOM_END || mSelectedSkillType == SKILL_TYPE_NONE) {
            if (sInputManager::getInstance()->getInputMode() == 0) {
                if (mpHuman->getInputPtr()->mBtnInfo.on.subWeapon && mpHuman->getInputPtr()->mBtnInfo.trg.mainWeapon) {
                    type = SKILL_TYPE_NORMAL_2;
                } else if (mpHuman->getInputPtr()->mBtnInfo.on.mainWeapon && mpHuman->getInputPtr()->mBtnInfo.trg.subWeapon) {
                    type = SKILL_TYPE_NORMAL_CHANGE;
                }
            } else {
                if (mpHuman->getInputPtr()->mBtnInfo.trg.mainWeapon) {
                    type = SKILL_TYPE_NORMAL_2;
                } else if (mSelectedSkillType != SKILL_TYPE_NONE && mpHuman->getInputPtr()->mBtnInfo.trg.subWeapon) {
                    type = SKILL_TYPE_NORMAL_CHANGE;
                }
            }
        }
    }
    switch (type) {
        case SKILL_TYPE_0:
        case SKILL_TYPE_1:
            if (mpHuman->getCustomSkillPalletR(static_cast<nHuman::CUSTOM_SKILL_PALLET>(type), nHuman::CSUTOM_SKILL_GROUP_CURRENT) == nHuman::CUSTOM_SKILL_ID_NONE) {
                type = SKILL_TYPE_NONE;
            }
            break;
        case SKILL_TYPE_2:
        case SKILL_TYPE_3:
            if (mpHuman->getCustomSkillPalletL(static_cast<nHuman::CUSTOM_SKILL_PALLET>(type - 2), nHuman::CSUTOM_SKILL_GROUP_CURRENT) == nHuman::CUSTOM_SKILL_ID_NONE) {
                type = SKILL_TYPE_NONE;
            }
            break;
        default:
            break;
    }
    if (type <= SKILL_CUSTOM_END && type != SKILL_TYPE_NONE) {
        if (mpNmlActParam == mCSActParamPtrs[type]) {
            type = SKILL_TYPE_NONE;
        }
    }
    if (mUpActNo != UP_ACT_SHOT || !getActParam()->isShotRetNml) {
        if (type == mSelectedSkillType) {
            type = SKILL_TYPE_NONE;
        }
    }
    return type;
}

cEfcHandle* cPlActWpnBow::setEffect(rEffectProvider* prEpv, s32 index, s32 no) {
    if (no < 0) {
        return nullptr;
    }
    uWeapon* pWpn = nullptr;
    if (mpHuman != nullptr && mpHuman->mpEquip != nullptr) {
        pWpn = mpHuman->mpEquip->getWeapon(0);
    }
    if (pWpn == nullptr) {
        return nullptr;
    }
    sEffectExt::EfcParam param;
    param.setParent(pWpn, 1);
    param.setMaterialFlag(getElementMaterialFlag());
    return static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(prEpv, index, no, param, mpHuman);
}

f32 cPlActWpnBow::getChargeFrame() const {
    return getActParam()->chargeFrames[mChargeLv];
}

void cPlActWpnBow::final() {
    mpHuman->resetCstmMotionSe();
    if (mpAimCheck != nullptr) {
        mpAimCheck->kill();
        mpAimCheck = nullptr;
    }
    mpHuman->mpJob03->setAimCheckUnit(nullptr);
    if (mpEfcKamaeHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcKamaeHandle, 4);
        mpEfcKamaeHandle = nullptr;
    }
    if (mpEfcHandleLandMark != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleLandMark, 4);
        mpEfcHandleLandMark = nullptr;
    }
    if (mpEfcHandleFilter != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleFilter, 2);
        mpEfcHandleFilter = nullptr;
    }
    if (mpEfcSpecial != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcSpecial, 4);
        mpEfcSpecial = nullptr;
    }
    stopMgcBowKamaeSe();
    if (getActParam()->seType == nHumanBow::cBowActParam::SE_SKILL) {
        requestSkillSE(getActParam()->seNoSkillEnd, mpHuman->getWorldPos());
    } else {
        requestCmnSE(getActParam()->seNoSkillEnd, mpHuman->getWorldPos());
    }
    switch (getActParam()->seType) {
        case nHumanBow::cBowActParam::SE_SKILL:
            requestSkillSE(getActParam()->seNoChargeEnd, mpHuman, 2);
            break;
        case nHumanBow::cBowActParam::SE_CMN:
            requestCmnSE(getActParam()->seNoChargeEnd, mpHuman, 2);
            break;
        default:
            break;
    }
    if (mpHuman->getJob() == nHuman::JOB_ID_03) {
        if (getActParam()->customId == 2) {
            mpHuman->getObjCollisionPtr()->killNode(1, 34);
        } else {
            mpHuman->getObjCollisionPtr()->killNode(1, 31);
        }
    }
    requestScopeSeEnd();
    endCharge();
    mpHuman->setBowUpperEnable(false);
    mpHuman->popBowUpNetData();
    mpHuman->popBowLowNetData();
    mpHuman->popBowPeriodNetData();
    mpHuman->setIsPawnCanShot(false);
    mpHuman->setBowCustomId(255);
    if (mpCoreSearch != nullptr) {
        mpCoreSearch->kill();
        mpCoreSearch = nullptr;
    }
    cPlActWpnBowBase::final();
}

void cPlActWpnBow::updateEfcHandle() {
    if (mpEfcHandleCharge != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcHandleCharge)) {
            mpEfcHandleCharge->mpOwner = nullptr;
            mpEfcHandleCharge = nullptr;
        }
    }
    if (mpEfcHandleChargeSkill != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcHandleChargeSkill)) {
            mpEfcHandleChargeSkill->mpOwner = nullptr;
            mpEfcHandleChargeSkill = nullptr;
        }
    }
    if (mpEfcHandleLandMark != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcHandleLandMark)) {
            mpEfcHandleLandMark->mpOwner = nullptr;
            mpEfcHandleLandMark = nullptr;
        }
    }
    if (mpEfcHandleFilter != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcHandleFilter)) {
            mpEfcHandleFilter->mpOwner = nullptr;
            mpEfcHandleFilter = nullptr;
        }
    }
    if (mpEfcKamaeHandle != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcKamaeHandle)) {
            mpEfcKamaeHandle->mpOwner = nullptr;
            mpEfcKamaeHandle = nullptr;
        }
    }
    if (mpEfcSpecial != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcSpecial)) {
            mpEfcSpecial->mpOwner = nullptr;
            mpEfcSpecial = nullptr;
        }
    }
}

void cPlActWpnBow::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    uHuman* t0 = mpHuman;
    const MtVector3& t1 = t0->getBowNetAimPos();
    const f32 t2 = t1.x;
    const f32 t3 = t1.y;
    const f32 t4 = offset.x;
    const f32 t5 = offset.y;
    const f32 t6 = t1.z;
    const f32 t7 = offset.z;
    MtVector3 frame56;
    frame56.x = t2 + t4;
    frame56.y = t3 + t5;
    frame56.z = t6 + t7;
    frame56.pad_ = 0.0f;
    t0->setBowNetAimPos(frame56);
}

void cPlActWpnBow::calcShootVec(MtVector3& vec, f32 degX, f32 degY) {
    MtMatrix shootMat;
    if (nDDOMath::calcRotateVectorZY(shootMat, vec, MtVector3::AxisY, MtVector3::AxisX, MtVector3::Zero)) {
        MtMatrix mat;
        mat.setRotateX(degX * 0.0174532942f);
        mat.mulRotateY(degY * 0.0174532942f);
        shootMat = mat * shootMat;
    
        if (mpHuman->isPlayer()) {
            f32 ac = getAccurate() * mBlurreAcc;
            f32 acX = nDDOMath::random(-ac, ac);
            f32 acZ = nDDOMath::random(-180.0f, 180.0f);
            mat.setRotateX(acX * 0.0174532942f);
            mat.mulRotateZ(acZ * 0.0174532942f);
            shootMat = mat * shootMat;
        }
    
        vec = shootMat.m[2];
    }
}

u32 cPlActWpnBow::getShlElement() {
    return 0;
}

void cPlActWpnBow::setShlSubAfter(uShlBase* pShl) {
    if (pShl != nullptr) {
        const MtDTI& t0 = pShl->getDTI();
        MT_CTSTR v0_1 = uShlArrowRainCtrl::DTI.mName;
        const MtDTI* v0_0 = &t0;
        const MtDTI* v1_0;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    const MtDTI& t1 = pShl->getDTI();
                    MT_CTSTR v1_1 = uShlGenerator::DTI.mName;
                    v1_0 = &t1;
                    for (;;) {
                        if (v1_1 != v1_0->mName) {
                            if (v1_0->mpParent != nullptr) {
                                v1_0 = v1_0->mpParent;
                            } else {
                                goto loop_22a2ca_end;
                            }
                        } else {
                            uShlGenerator* pShlGen = static_cast<uShlGenerator*>(pShl);
                            pShlGen->mShlSetLimit = mUseArrowNum;
                            goto loop_22a2ca_end;
                        }
                    }
                    break;
                }
            } else {
                uShlArrowRainCtrl* pArrowRainCtrl = static_cast<uShlArrowRainCtrl*>(pShl);
                pArrowRainCtrl->mUseArrowNum = mUseArrowNum;
                break;
            }
        }
        loop_22a2ca_end:;
        if (getActParam()->customId == 11) {
            const MtDTI& t2 = pShl->getDTI();
            MT_CTSTR v3_1 = uShlDividedCalled::DTI.mName;
            for (const MtDTI* v3_0 = &t2;;) {
                if (v3_1 != v3_0->mName) {
                    if (v3_0->mpParent != nullptr) {
                        v3_0 = v3_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    uShlDividedCalled* pShlDiv = static_cast<uShlDividedCalled*>(pShl);
                    pShlDiv->mDivideValue = static_cast<u32>(mBowNetBit & 240);
                    return;
                }
            }
        }
    }
}

void cPlActWpnBow::checkJob03CS05Scale() {
    if (getActParam()->isFallCircle) {
        if (getActParam()->isArrowNumScale) {
            rShlParamList* prShl = mpHuman->getShlParamList();
            const nHumanBow::cShootCtrlParam* pShotInfo = static_cast<const nHumanBow::cShootCtrlParam*>(getActParam()->shootCtrlList[0]);
            if (prShl != nullptr && pShotInfo != nullptr) {
                const cShlParamBase* pShlParam = prShl->getParam(pShotInfo->shlGroup, pShotInfo->shlNo);
                if (pShlParam != nullptr) {
                    const cShlParamArrowRainCtrl* pRainParam = static_cast<const cShlParamArrowRainCtrl*>(pShlParam);
                    u32 nowArrowNum = mpHuman->mpJob03->getArrowNum();
                    f32 rate = 1.0f;
                    for (u32 i = 0; i < pRainParam->shlList.length(); i++) {
                        const cShlParamArrowRainCtrl::cShootCtrlParamArrowRainCtrl* pParam = static_cast<const cShlParamArrowRainCtrl::cShootCtrlParamArrowRainCtrl*>(pRainParam->shlList[i]);
                        if (nowArrowNum < pParam->getUnderArrowNum()) {
                            break;
                        }
                        rate = pParam->getRadiusRate();
                    }
                    if (mpAimCheck != nullptr) {
                        mpAimCheck->setRadiusRate(rate);
                    }
                    mpHuman->mpJob03->setCs05Eff(true, rate);
                }
            }
        } else {
            f32 rate = getActParam()->fallCircleRadius / nHumanBow::cBowActParam::CIRCLE_DEFAULT_RADIUS;
            mpHuman->mpJob03->setCs05Eff(true, rate);
        }
    } else {
        mpHuman->mpJob03->setCs05Eff(false, 1.0f);
    }
}

void cPlActWpnBow::checkCriticalRange() {
    if (!mpHuman->isMyPlayer()) {
        return;
    }
    f32 length = 0.0f;
    f32 criFar = getActParam()->criticalDisFar - 50.0f;
    s32 level;
    s32 param;
    if (mpHuman->getContextPlayerInfo() && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0037, level, param, 0)) {
        criFar += param;
    }
    if (getActParam()->isDispAimSight && mpAimCheck && mpAimCheck->mAimFlag > 0 && mpHuman->mpEquip) {
        uDDOModel* pWep = mpHuman->mpEquip->getWeapon(0);
        MtVector3 tag = mpAimCheck->mAimPos;
        MtVector3 pos = mpHuman->getWorldPos();
        if (pWep) {
            pos = pWep->getJointFromNo(0)->getWorldPos();
        } else {
            uModel::Joint* pjnt = mpHuman->getJointFromNo(12);
            if (pjnt) {
                pos = pjnt->getWorldPos();
            }
        }
        length = (tag - pos).length();
    }
    if (mpHuman->getJob() == nHuman::JOB_ID_03) {
        mpHuman->mpJob03->setCriticalRangeData(length, getActParam()->criticalDisNear + 50.0f, criFar);
    }
}

MtObject* cPlActWpnMagicBow::MyDTI::newInstance() const {
    return new (16u) cPlActWpnMagicBow;
}

void cPlActWpnMagicBow::init() {
    cPlActWpnBow::init();
    this->mIsMagicInit = false;
    this->mpLockOnTarget = nullptr;
    this->mpHuman->getLockOnTargetMgrPtr()->init(this->getActParam()->lockOnNum, false, nGUIAim::TARGET_MARKER_TYPE_MAGIC_BOW, this->getActParam()->lockOnType);
    this->mpHuman->getLockOnTargetMgrPtr()->setEffectiveDist(this->getActParam()->checkLength);
    this->mLockOnTimer[0] = 0.0f;
    this->mLockOnTimer[1] = 0.0f;
    this->mLockOnWaitFrame = 0.0f;
    this->mLockOnStep = 0;
    this->mMaxChargeTimer = 0.0f;
    this->mGoodRangeTime = 0.0f;
    this->mMgcBowChargeLv = nHumanBow::MGC_BOW_CHARGE_0;
    this->mCriRangeType = CRI_RANGE_NEAR;
    this->mIsMgcBowJustOffset = false;
    this->mIsUpdateEfc = false;
    this->mpEfcKamaeHandle = nullptr;
    this->mLockOnTime[0] = this->getActParam()->mgcCharge1;
    this->mLockOnTime[1] = this->getActParam()->mgcCharge2;
    if ((this->getActParam()->abilityFlag & nHumanBow::cBowActParam::ABILITY_FLAG_NO369) != 0) {
        s32 ab_lv;
        s32 ab_param;
        if (this->mpHuman->getContextPlayerInfo() != nullptr && this->mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0369, ab_lv, ab_param, 0)) {
            this->mLockOnTime[0] -= static_cast<f32>(ab_param);
            this->mLockOnTime[1] -= static_cast<f32>(ab_param);
            if (this->mLockOnTime[0] < 1.0f) {
                this->mLockOnTime[0] = 1.0f;
            }
            if (this->mLockOnTime[1] < 1.0f) {
                this->mLockOnTime[1] = 1.0f;
            }
        }
    }
    this->mpHuman->mpJob08->setIsLockChargeMax(false);
    this->mpHuman->mpJob08->setLockOnCharge1Max(this->mLockOnTime[0]);
    this->mpHuman->mpJob08->setLockOnCharge2Max(this->mLockOnTime[1]);
    this->mpHuman->mpJob08->setLockOnChrgeTime(0.0f);
    this->mpHuman->mpJob08->setLockOnRange(0);
    this->mpHuman->mpJob08->setIsLockOnJust(false);
    this->mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BLEND1, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    this->mDispAimSightDelay = this->mpHuman->getJobAdjustParam(0x25);
}

void cPlActWpnMagicBow::updatePtr() {
}

void cPlActWpnMagicBow::move() {
    cPlActWpnBow::move();
    if (isUpActUpdate()) {
        mIsUpdateEfc = false;
    }
    if (mpEfcKamaeHandle == nullptr) {
        if (mUpActNo == UP_ACT_WAIT) {
            requestKamaeEffect();
            requestMgcBowKamaeSe();
        } else if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            requestKamaeEffect();
            requestMgcBowKamaeSe();
        }
    }
}

void cPlActWpnBow::requestMgcBowKamaeSe() {
    static_cast<sSoundExt*>(sSound::mpInstance)->requestSeEx(static_cast<sSoundExt*>(sSound::mpInstance)->getMagicResource(), 500u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
    if (getActParam()->customId != 0) {
        switch (static_cast<unsigned int>(getActParam()->castType - 1)) {
            case 0:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 501u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                break;
            }
            case 1:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 511u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                break;
            }
            case 2:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 521u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                break;
            }
            case 3:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 531u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                break;
            }
            case 4:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 541u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                break;
            }
            case 5:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 551u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                break;
            }
            default:
            {
                break;
            }
        }
    } else {
        switch (static_cast<unsigned int>(getActParam()->castType - 1)) {
            case 0:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 501u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                if (mpHuman->getOcdCtrlPtr()->isOcdActive(8193u)) {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 601u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                } else {
                    if (mpHuman->getOcdCtrlPtr()->isOcdActive(8194u)) {
                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 602u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                    } else {
                        if (mpHuman->getOcdCtrlPtr()->isOcdActive(8195u)) {
                            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 603u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                        } else {
                            if (mpHuman->getOcdCtrlPtr()->isOcdActive(8196u)) {
                                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 604u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                            } else {
                                if (mpHuman->getOcdCtrlPtr()->isOcdActive(8197u)) {
                                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 605u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                                }
                            }
                        }
                    }
                }
                break;
            }
            case 1:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 511u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                break;
            }
            case 2:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 521u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                break;
            }
            case 3:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 531u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                break;
            }
            case 4:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 541u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                break;
            }
            case 5:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 551u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                break;
            }
            default:
            {
                break;
            }
        }
    }
}

void cPlActWpnMagicBow::final() {
    this->cPlActWpnBow::final();
    mpHuman->getLockOnTargetMgrPtr()->endAll();
    mpHuman->mpJob08->mIsLockChargeFinish = false;
}

bool cPlActWpnMagicBow::canSetShl() {
    if (!cPlActWpnBow::canSetShl()) {
        return false;
    }
    if (!mpHuman->isMaster() && getActParam()->isNetWorkShl) {
        u8 receiveNum = mSlaveShotNum;
        return mShlSetNum < receiveNum;
    }
    if (mpHuman->getLockOnTargetMgrPtr()->getLockNum() == 0) {
        if (getActParam()->lockOnFlag & nHumanBow::cBowActParam::LOCKON_NO_LOCK_SHOT_ONE) {
            if (mShlSetNum == 0) {
                return true;
            }
        }
    }
    if (getActParam()->lockOnFlag & nHumanBow::cBowActParam::LOCKON_SHL_SET_SL_NUM) {
        if (mShlSetNum >= mpHuman->getLockOnTargetMgrPtr()->mMaxNum) {
            return false;
        }
        if (mpHuman->getLockOnTargetMgrPtr()->getPtr(mShlSetNum) == nullptr) {
            return false;
        }
    }
    return true;
}

bool cPlActWpnBow::canSetShl() {
    return mUpActNo != UP_ACT_END;
}

void cPlActWpnMagicBow::setShlSub(uShlBase* pShl, const MtVector3& shootVec, cpShlShotCtrl::cShlShotReqInfo& shotInfo) {
    MtVector3 vec(shootVec);
    u32 targetIndex = mShlSetNum;
    if (getActParam()->lockOnFlag & nHumanBow::cBowActParam::LOCKON_PL_CMC) {
        if (targetIndex < mpHuman->getLockOnTargetMgrPtr()->getMax() && mpHuman->getLockOnTargetMgrPtr()->getPtr(targetIndex) != nullptr) {
            const cpLockOn::cLockOnTarget* pLock = mpHuman->getLockOnTargetMgrPtr()->getPtr(targetIndex);
            shotInfo.mTargetUId = pLock->getDDOModelOwner()->getUnitParam();
            shotInfo.mLockOnIndex = pLock->mObjectID;
            mpHuman->getLockOnTargetMgrPtr()->end(targetIndex);
        }
    } else {
        if (targetIndex < mpHuman->getLockOnTargetMgrPtr()->getMax() && mpHuman->getLockOnTargetMgrPtr()->getPtr(targetIndex) != nullptr) {
            const cpLockOn::cLockOnTarget* pLock = mpHuman->getLockOnTargetMgrPtr()->getPtr(targetIndex);
            shotInfo.mTargetUId = pLock->getDDOModelOwner()->getUnitParam();
            shotInfo.mLockOnIndex = pLock->mObjectID;
            mpHuman->getLockOnTargetMgrPtr()->end(targetIndex);
        } else if (mpLockOnTarget == nullptr || (getActParam()->lockOnFlag & nHumanBow::cBowActParam::LOCKON_NO_NUM_OVER)) {
            vec.setLength(10000.0f);
            shotInfo.mTargetPos = shotInfo.mPos + vec;
        }
    }
}

void cPlActWpnMagicBow::setShlSubAfter(uShlBase* pShl) {
    if (pShl == nullptr) {
        return;
    }
    if (pShl->getDTI() == uShlMgcArrow::DTI) {
        uShlMgcArrow* pMgcArrow = static_cast<uShlMgcArrow*>(pShl);
        pMgcArrow->setMgcChargeLv(mMgcBowChargeLv);
    }
    if (pShl->getShlId() == nShlBase::SHL_ID_JOB08_CS09) {
        f32 extendTime = 0.0f;
        u32 lv = mpHuman->getCustomSkillLvJob(nHuman::JOB_ID_08, nHuman::CUSTOM_SKILL_ID_09);
        if (lv != 0 && lv < 10) {
            u32 index = lv + 14;
            extendTime = mpHuman->getJobAdjustParam(index);
        }
        pShl->addExtendDieTime(extendTime);
    }
}

void cPlActWpnMagicBow::moveUpSub() {
    updateLockOn();
}

__attribute__((weak)) void cPlActWpnMagicBow::updateLockOn() {
    DDON_STUB("cPlActWpnMagicBow::updateLockOn")
    /* stub */
}

void cPlActWpnMagicBow::evEnd() {
    mpHuman->getLockOnTargetMgrPtr()->endAll();
}

void cPlActWpnMagicBow::evSkillChanged() {
    mpLockOnTarget = nullptr;
    mpHuman->getLockOnTargetMgrPtr()->endAll();
    mpHuman->getLockOnTargetMgrPtr()->setMaxLockOnNum(getActParam()->lockOnNum);
    mpHuman->getLockOnTargetMgrPtr()->setEffectiveDist(getActParam()->checkLength);
    mpHuman->getLockOnTargetMgrPtr()->setLockOnType(getActParam()->lockOnType);
    mpHuman->mpJob08->setIsLockChargeMax(false);
    
    mLockOnTime[0] = getActParam()->mgcCharge1;
    mLockOnTime[1] = getActParam()->mgcCharge2;
    
    if (getActParam()->abilityFlag & nHumanBow::cBowActParam::ABILITY_FLAG_NO369) {
        s32 ab_lv;
        s32 ab_param;
        if (mpHuman->getContextPlayerInfo() &&
            mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0369, ab_lv, ab_param, 0)) {
            mLockOnTime[0] -= ab_param;
            mLockOnTime[1] -= ab_param;
            if (mLockOnTime[0] < 1.0f) {
                mLockOnTime[0] = 1.0f;
            }
            if (mLockOnTime[1] < 1.0f) {
                mLockOnTime[1] = 1.0f;
            }
        }
    }
    
    mpHuman->mpJob08->setLockOnCharge1Max(mLockOnTime[0]);
    mpHuman->mpJob08->setLockOnCharge2Max(mLockOnTime[1]);
    mpHuman->mpJob08->setLockOnChrgeTime(0.0f);
    mpHuman->mpJob08->setLockOnRange(0);
    mpHuman->mpJob08->setIsLockOnJust(false);
    
    mLockOnStep = 0;
    mLockOnTimer[0] = 0.0f;
    mLockOnTimer[1] = 0.0f;
    mGoodRangeTime = 0.0f;
}

void cPlActWpnMagicBow::evShlSetEnd() {
    mpLockOnTarget = nullptr;
}

void cPlActWpnMagicBow::initUp_ShotSub() {
    if (mpHuman->isMaster()) {
        mpHuman->resetAtkAdjust();
    }
    
    mpHuman->addHealHate(getActParam()->addHealHate);
    
    if (mpHuman->isMyPlayer()) {
        if ((getActParam()->lockOnFlag & nHumanBow::cBowActParam::LOCKON_PL_CMC) == 0) {
            if (mGoodRangeTime > 90.0f) {
                nDDOUtility::requestOnTutorialFlg(0x44);
            }
            if (mLockOnStep == 2) {
                nDDOUtility::requestOnTutorialFlg(0x62);
            }
        }
    }
    
    mBowNetBit = 0;
    mGoodRangeTime = 0.0f;
    mIsMgcBowJustOffset = false;
    
    if (mpHuman->isMaster()) {
        mBowNetBit &= nHumanBow::stNetData::MGC_BOW_BIT_MGC_CHARGE;
        if (mpHuman->getChargeCtrlPtr()->mNowChargeLevel == 1) {
            mBowNetBit |= nHumanBow::stNetData::MGC_BOW_BIT_MGC_CHARGE;
        }
    
        switch (mLockOnStep) {
        case 0:
            mMgcBowChargeLv = nHumanBow::MGC_BOW_CHARGE_0;
            mBowNetBit |= nHumanBow::stNetData::MGC_BOW_BIT_CHARGE_0;
            break;
        case 1:
            mMgcBowChargeLv = nHumanBow::MGC_BOW_CHARGE_1;
            mBowNetBit |= nHumanBow::stNetData::MGC_BOW_BIT_CHARGE_1;
            break;
        case 2:
            mMgcBowChargeLv = nHumanBow::MGC_BOW_CHARGE_2;
            mBowNetBit |= nHumanBow::stNetData::MGC_BOW_BIT_CHARGE_2;
            if (getActParam()->mgcChargeJustFrame >= mMaxChargeTimer) {
                mIsMgcBowJustOffset = true;
                mBowNetBit |= nHumanBow::stNetData::MGC_BOW_BIT_CHARGE_JUST;
                mMgcBowChargeLv = nHumanBow::MGC_BOW_CHARGE_JUST;
                mpHuman->requestJustEffect();
                if (mpHuman->isMyPlayer()) {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(
                        mpHuman->mpMotionSe->getRequest(3), 0xc8, mpHuman, mpHuman, -1);
                }
                if (mpHuman->getContextPlayerInfo() != nullptr) {
                    s32 ab_lv;
                    s32 ab_param;
                    if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0)) {
                        if (getActParam()->customId != 0) {
                            f32 ab_value = static_cast<f32>(ab_param) / 100.0f;
                            mpHuman->getStaminaCtrl().setExtDecreaseRate(
                                mpHuman->getStaminaCtrl().getExtDecreaseRate() * ab_value);
                        } else {
                            if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0382, ab_lv, ab_param, 0)) {
                                mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_CMN, 0x17, ab_lv, false);
                            }
                        }
                    }
                }
            }
            break;
        }
    
        if ((getActParam()->abilityFlag & nHumanBow::cBowActParam::ABILITY_FLAG_NO374) != 0) {
            mBowNetBit |= nHumanBow::stNetData::MGC_BOW_BIT_ABI_374;
        }
        if ((getActParam()->abilityFlag & nHumanBow::cBowActParam::ABILITY_FLAG_NO375) != 0) {
            mBowNetBit |= nHumanBow::stNetData::MGC_BOW_BIT_ABI_375;
        }
        if (getActParam()->isOcdAdjust) {
            mBowNetBit |= nHumanBow::stNetData::MGC_BOW_BIT_OCD_ADJUST;
        }
        if (!getActParam()->mgcNoUseDamageAdjust) {
            mpHuman->mpJob08->lockOnDamageAdjust(mBowNetBit);
        }
    
        mMaxChargeTimer = 0.0f;
        mLockOnStep = 0;
        mpHuman->mpJob08->setIsLockChargeMax(false);
        for (u32 i = 0; i < 2; i++) {
            mLockOnTimer[i] = 0.0f;
        }
    
        static_cast<sGUIExt*>(sGUI::getInstance())->onMagicBowShot();
    } else {
        mMgcBowChargeLv = mpHuman->mpJob08->getSlaveLockOnStep();
    }
}

f32 cPlActWpnMagicBow::getAccurateAdd() {
    return 0.0f;
}

f32 cPlActWpnMagicBow::getChargeFrame() const {
    return getActParam()->chargeFrames[mChargeLv];
}

void cPlActWpnMagicBow::checkCriticalRange() {
    if (!mpHuman->isMyPlayer()) {
        return;
    }
    if (mpHuman->mpEquip == nullptr) {
        return;
    }
    uWeapon* pWep = mpHuman->mpEquip->getWeapon(0);
    if (pWep == nullptr) {
        return;
    }
    u32 nearNum = 0;
    u32 farNum = 0;
    u32 justNum = 0;
    u32 lockNum = mpHuman->getLockOnTargetMgrPtr()->getLockNum();
    if (lockNum == 0) {
        return;
    }
    for (u32 i = 0; i < mpHuman->getLockOnTargetMgrPtr()->getMax(); i++) {
        const cpLockOn::cLockOnTarget* plock = mpHuman->getLockOnTargetMgrPtr()->getPtr(i);
        if (plock != nullptr) {
            f32 length = (plock->mPos - pWep->getJointFromNo(0)->getWorldPos()).length();
            if (length < getActParam()->criticalDisNear) {
                nearNum++;
            } else if (length > getActParam()->criticalDisFar) {
                farNum++;
            } else {
                justNum++;
            }
        }
    }
    u32 sabun = lockNum % 2;
    u32 criMajority = lockNum / 2 + sabun;
    if (justNum >= criMajority) {
        mCriRangeType = CRI_RANGE_JUST;
    } else if (nearNum >= criMajority) {
        mCriRangeType = CRI_RANGE_NEAR;
    } else if (farNum >= criMajority) {
        mCriRangeType = CRI_RANGE_FAR;
    }
    mpHuman->mpJob08->setLockOnRange(mCriRangeType);
    if (mCriRangeType == CRI_RANGE_JUST) {
        mGoodRangeTime += mpHuman->getDeltaTime();
    }
}

u32 cPlActWpnMagicBow::getShlElement() {
    return 0;
}

const MtDTI& cPlActWpnBowBase::getDTI() const {
    return cPlActWpnBowBase::DTI;
}

const MtDTI& cPlActWpnBow::getDTI() const {
    return cPlActWpnBow::DTI;
}

f32 cPlActWpnBow::getAccurateAdd() {
    return 0.0f;
}

const MtDTI& cPlActWpnMagicBow::getDTI() const {
    return cPlActWpnMagicBow::DTI;
}

inline cPlActWpnBowBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPlActWpnBowBase::MyDTI cPlActWpnBowBase::DTI("cPlActWpnBowBase", &::cHumanActBase::DTI, 128ul, 0u, 0u);

inline cPlActWpnBow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPlActWpnBow::MyDTI cPlActWpnBow::DTI("cPlActWpnBow", &::cPlActWpnBowBase::DTI, 720ul, 0u, 0u);

inline cPlActWpnMagicBow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPlActWpnMagicBow::MyDTI cPlActWpnMagicBow::DTI("cPlActWpnMagicBow", &::cPlActWpnBow::DTI, 768ul, 0u, 0u);

