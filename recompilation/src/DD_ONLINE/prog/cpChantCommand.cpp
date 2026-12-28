// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpChantCommand.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtRandom.h"
#include "cContextPlayerInfo.h"
#include "cEfcHandle.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpChargeCtrl.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpInput.h"
#include "cpMotionSe.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "rMagicCommand.h"
#include "rMagicCommandWord.h"
#include "sAIPawnSys.h"
#include "sArchiveManager.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sInputManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uCameraGame.h"
#include "uDDOModel.h"
#include "../../XFramework/uEffect2D.h"
#include "uEffect2DExt.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpChantCommand::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpChantCommand::MyDTI cpChantCommand::DTI("cpChantCommand", &::cpComponent::DTI, 504ul, 0u, 0u);

MtObject* cpChantCommand::MyDTI::newInstance() const {
    return new (16u) cpChantCommand;
}

void* cpChantCommand::operator new(size_t sz, u32 align) {
    return cpChantCommand::getAllocator()->memAlloc(sz, align, cpChantCommand::DTI.getID());
}

cpChantCommand::cpChantCommand() {
    mpChargeCtrl = nullptr;
    mpInput = nullptr;
    mpModel = nullptr;
    mIsEnd = false;
    mIsWordSuccess = false;
    mIsPointSuccess = false;
    mIsCheckCommand = false;
    mIsBeginCommand = false;
    mIsEndAfterCanMoveCamera = true;
    mIsChantMode = true;
    mSuccessWait = 0.0f;
    mStartWait = 0.0f;
    mFailedWait = 0.0f;
    mChantSuccessCnt_Gi = 0;
    mOldChantSuccessCnt_Gi = 0;
    mMagicWordsNum = 0;
    mPawnChantCmdTime = 0.0f;
    mPawnChantSpeed = 0;
    mPawnChantInterval = 0.0f;
    mpChantBeginEfcHandle = nullptr;
    mpChantFilterEfcHandle = nullptr;
    mprMagicCommandList = nullptr;
    mprMagicWords = nullptr;
    for (u32 i = 0; i < 32; i++) {
        mCommandPointList[i] = -1.0f;
    }
    for (u32 i = 0; i < 32; i++) {
        mMagicWordList[i] = -1;
    }
    mOldInputAngle = -1.0f;
    mVeryOldInputAngle = -1.0f;
    mCraftyCount = 0.0f;
    mReqCommandPoseFlg = false;
    mChantAddSpeed = 0.0f;
    mChantDifficulty = 0;
    mWordsLoopNum = 0;
    mNowWord = 0;
    mCommandPointNum = 0;
    mChantType = 0;
    mCommandNum = 0;
    mCommandNowPos = 0;
    mFailRecoverTimer = 0.0f;
    mFailTimer = 0.0f;
    mSpelingLockTiemr = 0.0f;
    mIsCrafty = false;
    mIsReqReset = false;
}

cpChantCommand::~cpChantCommand() {
}

void cpChantCommand::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

void cpChantCommand::setup() {
    this->cpComponent::setup();
    mpModel = static_cast<uDDOModel*>(getOwner());
    mpInput = static_cast<uDDOModel*>(getOwner())->getInputPtr();
    mpChargeCtrl = static_cast<uDDOModel*>(getOwner())->getChargeCtrlPtr();
}

void cpChantCommand::kill() {
    if (mprMagicWords != nullptr) {
        mprMagicWords->release();
        mprMagicWords = nullptr;
    }
    if (mprMagicCommandList == nullptr) {
        return;
    }
    mprMagicCommandList->release();
    mprMagicCommandList = nullptr;
}

void cpChantCommand::updateEfcHandle() {
    if (mpChantFilterEfcHandle != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpChantFilterEfcHandle)) {
            mpChantFilterEfcHandle->mpOwner = nullptr;
            mpChantFilterEfcHandle = nullptr;
        }
    }
    if (mpChantBeginEfcHandle == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpChantBeginEfcHandle)) {
        return;
    }
    mpChantBeginEfcHandle->mpOwner = nullptr;
    mpChantBeginEfcHandle = nullptr;
}

bool cpChantCommand::checkBegin() {
    if (!mpModel->isMaster()) {
        return false;
    }
    if (mIsBeginCommand) {
        return false;
    }
    bool isbegin = false;
    bool isUi = true;
    if (mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        isUi = pHm->checkEnableMenuUIAct();
    }
    if (isUi) {
        if (sInputManager::getInstance()->getInputMode() != 0) {
            if (mpInput->mBtnInfo.trg.chgMode) {
                setIsBeginCommand(true);
                isbegin = true;
            }
        } else if (sInputManager::getInstance()->getInputMode() == 0) {
            if (mpModel->getInputPtr()->mBtnInfo.trg.camReset) {
                setIsBeginCommand(true);
                isbegin = true;
            }
        }
    }
    if (isbegin) {
        if (mpModel->isHuman()) {
            uHuman* pHu = static_cast<uHuman*>(mpModel);
            if (pHu->getJob() == nHuman::JOB_ID_06) {
                if (pHu->isMyPlayer()) {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpModel->mpMotionSe->getRequest(3), 104, mpModel, mpModel, -1);
                    if (mpChantBeginEfcHandle == nullptr) {
                        rEffectProvider* pResource = mpModel->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
                        mpChantBeginEfcHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setE2DEffect(pResource, 4, 1, mpModel);
                        setBeginCommandEffectPos(mpChantBeginEfcHandle);
                    }
                    if (mpChantFilterEfcHandle == nullptr) {
                        rEffectProvider* pResource2 = mpModel->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
                        mpChantFilterEfcHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setE2DEffect(pResource2, 4, 2, mpModel);
                    }
                }
            }
        }
    }
    return isbegin;
}

void cpChantCommand::setBeginCommandEffectPos(cEfcHandle* phand) {
    MtTypedArray<uEffect2DExt> tempArray;
    static_cast<sEffectExt*>(sEffect::getInstance())->getEffect2D(phand, &tempArray);
    if (tempArray.size() != 0) {
        f32 scaleRate = cGUIUtility::getScaleForDefaultResolution(1.0f);
        const MtSizeF screen_size = MtSizeF(sRender::getInstance()->getScreenSize());
        const MtSizeF default_size(1280.0f, 720.0f);
        f32 xsabun = default_size.w / screen_size.w;
        f32 ysabun = default_size.h / screen_size.h;
        const MtFloat2 screen_middle(screen_size.w * 0.5f, scaleRate * 140.0f + screen_size.h * 0.5f);
        for (u32 i = 0; i < tempArray.size(); i++) {
            tempArray.at(i)->setScreenPos(MtFloat2(xsabun * (screen_middle.x / scaleRate / ysabun), screen_middle.y / scaleRate));
            tempArray.at(i)->setEffectScale(scaleRate * ysabun);
        }
    }
}

void cpChantCommand::move() {
    if (!mActive) {
        return;
    }
    if (mpModel == nullptr) {
        return;
    }
    if (mpInput == nullptr) {
        return;
    }
    if (mpChargeCtrl == nullptr) {
        return;
    }
    if (!mIsCheckCommand) {
        mIsChantMode = false;
        return;
    }
    if (mpModel->isPawn()) {
        pawnMove();
        return;
    }
    bool isOneTime = false;
    if (!mIsBeginCommand) {
        if (!checkBegin()) {
            return;
        }
        isOneTime = true;
    }
    mIsWordSuccess = false;
    mIsPointSuccess = false;
    if (mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (!pHm->checkEnableMenuUIAct()) {
            return;
        }
    }
        if (isOneTime == false) {
        if (sInputManager::getInstance()->getInputMode() != 0) {
            if (mpInput->mBtnInfo.trg.chgMode) {
                mIsChantMode = !mIsChantMode;
                if (mpModel->isMyPlayer()) {
                    if (mIsChantMode) {
                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpModel->mpMotionSe->getRequest(3), 104, mpModel, mpModel, -1);
                        if (mpChantBeginEfcHandle == nullptr) {
                            rEffectProvider* pResource = mpModel->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
                            mpChantBeginEfcHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setE2DEffect(pResource, 4, 1, mpModel);
                            setBeginCommandEffectPos(mpChantBeginEfcHandle);
                        }
                        if (mpChantFilterEfcHandle == nullptr) {
                            rEffectProvider* pResource2 = mpModel->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
                            mpChantFilterEfcHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setE2DEffect(pResource2, 4, 2, mpModel);
                        }
                    } else {
                        if (mpChantFilterEfcHandle != nullptr) {
                            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpChantFilterEfcHandle, 1);
                            mpChantFilterEfcHandle = nullptr;
                        }
                    }
                }
            }
        } else if (sInputManager::getInstance()->getInputMode() == 0) {
            if (mpModel->isMaster()) {
                if (mpModel->getInputPtr()->mBtnInfo.trg.camReset) {
                    mIsChantMode = !mIsChantMode;
                    if (mpModel->isMyPlayer()) {
                        if (mIsChantMode) {
                            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpModel->mpMotionSe->getRequest(3), 104, mpModel, mpModel, -1);
                            if (mpChantBeginEfcHandle == nullptr) {
                                rEffectProvider* pResource = mpModel->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
                                mpChantBeginEfcHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setE2DEffect(pResource, 4, 1, mpModel);
                                setBeginCommandEffectPos(mpChantBeginEfcHandle);
                            }
                            if (mpChantFilterEfcHandle == nullptr) {
                                rEffectProvider* pResource2 = mpModel->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
                                mpChantFilterEfcHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setE2DEffect(pResource2, 4, 2, mpModel);
                            }
                        } else {
                            if (mpChantFilterEfcHandle != nullptr) {
                                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpChantFilterEfcHandle, 1);
                                mpChantFilterEfcHandle = nullptr;
                            }
                        }
                    }
                }
                if (mpModel->isMyPlayer() && isChantMode()) {
                    uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
                    mIsEndAfterCanMoveCamera = false;
                    if (pCamera != nullptr) {
                        pCamera->setNoCtrl();
                    }
                }
            }
        } else {
            mIsChantMode = true;
        }
    }
    if (mpModel->isHuman()) {
        uHuman* pHu = static_cast<uHuman*>(mpModel);
        u32 nowAct = pHu->getActMgrPtr()->getActionNo();
        if (nowAct == nHuman::ACT_JOB_06_BACKSTEP_NEXT) {
            return;
        }
    }
    if (mIsEnd) {
        return;
    }
    if (mStartWait > 0.0f) {
        mStartWait -= mpModel->getDeltaTime();
        return;
    }
    if (mSuccessWait > 0.0f) {
        mSuccessWait -= mpModel->getDeltaTime();
        return;
    }
    bool bNext = false;
    bool bSucce = false;
    if (!mIsChantMode) {
        mIsCrafty = false;
        mCraftyCount = 0.0f;
        return;
    }
    if (checkPointJudge(getPoint(mNowWord, mCommandNowPos))) {
        mCommandNowPos++;
        bSucce = true;
        if (mpModel->isMyPlayer()) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpModel->mpMotionSe->getRequest(3), 101, mpModel, mpModel, -1);
        }
        if (mCommandNowPos >= getPointNum()) {
            mNowWord++;
            mCommandNowPos = 0;
            u32 giCnt = getChantSuccessCnt();
            setChantSuccessCnt(giCnt + 1);
            if (mpModel->isMyPlayer()) {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpModel->mpMotionSe->getRequest(3), 102, mpModel, mpModel, -1);
                nDDOUtility::requestOnTutorialFlg(88);
            }
            s32 level;
            s32 param;
            if (mpModel->isHuman()) {
                uHuman* pHu = static_cast<uHuman*>(mpModel);
                if (pHu->getContextPlayerInfo() != nullptr && pHu->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0127, level, param, 0)) {
                    pHu->requestStaminaUpdate(nHuman::STMN_BANK_CMN, 18, level, false);
                }
            }
            if (mNowWord >= mMagicWordsNum) {
                mIsEnd = true;
                if (mpChargeCtrl != nullptr) {
                    mpChargeCtrl->requestChargeMaxSoon();
                }
            }
            bNext = true;
        }
    }
    if (bSucce) {
        mIsPointSuccess = true;
        mSuccessWait = 1.0f;
    }
    if (bNext) {
        mIsWordSuccess = true;
    }
}

void cpChantCommand::pawnMove() {
    // Approximate from the ELF
    uDDOModel* t0 = mpModel;
    if (!t0->mIsPawn) {
        return;
    }
    if (mIsEnd) {
        if (mpChantFilterEfcHandle != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpChantFilterEfcHandle, 1u);
            mpChantFilterEfcHandle = nullptr;
        }
        if (mpChantBeginEfcHandle != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpChantBeginEfcHandle, 2u);
            mpChantBeginEfcHandle = nullptr;
        }
        mOldChantSuccessCnt_Gi = getChantSuccessCnt();
        mChantSuccessCnt_Gi = 0;
        mIsCheckCommand = false;
        mIsBeginCommand = false;
        mReqCommandPoseFlg = false;
        mNowWord = 0;
        mCommandPointNum = 0;
        mMagicWordsNum = 0;
        mWordsLoopNum = 0;
        mCommandNowPos = 0;
        mChantType = 0;
        mCommandNum = 0;
        mOldInputAngle = -1.0f;
        mVeryOldInputAngle = -1.0f;
        mCraftyCount = 0.0f;
        mCommandPointList[4] = -1.0f;
        mCommandPointList[5] = -1.0f;
        mCommandPointList[6] = -1.0f;
        mCommandPointList[7] = -1.0f;
        mCommandPointList[0] = -1.0f;
        mCommandPointList[1] = -1.0f;
        mCommandPointList[2] = -1.0f;
        mCommandPointList[3] = -1.0f;
        mCommandPointList[12] = -1.0f;
        mCommandPointList[13] = -1.0f;
        mCommandPointList[14] = -1.0f;
        mCommandPointList[15] = -1.0f;
        mCommandPointList[8] = -1.0f;
        mCommandPointList[9] = -1.0f;
        mCommandPointList[10] = -1.0f;
        mCommandPointList[11] = -1.0f;
        mCommandPointList[20] = -1.0f;
        mCommandPointList[21] = -1.0f;
        mCommandPointList[22] = -1.0f;
        mCommandPointList[23] = -1.0f;
        mCommandPointList[16] = -1.0f;
        mCommandPointList[17] = -1.0f;
        mCommandPointList[18] = -1.0f;
        mCommandPointList[19] = -1.0f;
        mCommandPointList[28] = -1.0f;
        mCommandPointList[29] = -1.0f;
        mCommandPointList[30] = -1.0f;
        mCommandPointList[31] = -1.0f;
        mCommandPointList[24] = -1.0f;
        mCommandPointList[25] = -1.0f;
        mCommandPointList[26] = -1.0f;
        mCommandPointList[27] = -1.0f;
        mMagicWordList[30] = -1;
        mMagicWordList[31] = -1;
        mMagicWordList[28] = -1;
        mMagicWordList[29] = -1;
        mMagicWordList[26] = -1;
        mMagicWordList[27] = -1;
        mMagicWordList[24] = -1;
        mMagicWordList[25] = -1;
        mMagicWordList[22] = -1;
        mMagicWordList[23] = -1;
        mMagicWordList[20] = -1;
        mMagicWordList[21] = -1;
        mMagicWordList[18] = -1;
        mMagicWordList[19] = -1;
        mMagicWordList[16] = -1;
        mMagicWordList[17] = -1;
        mMagicWordList[14] = -1;
        mMagicWordList[15] = -1;
        mMagicWordList[12] = -1;
        mMagicWordList[13] = -1;
        mMagicWordList[10] = -1;
        mMagicWordList[11] = -1;
        mMagicWordList[8] = -1;
        mMagicWordList[9] = -1;
        mMagicWordList[6] = -1;
        mMagicWordList[7] = -1;
        mMagicWordList[4] = -1;
        mMagicWordList[5] = -1;
        mMagicWordList[2] = -1;
        mMagicWordList[3] = -1;
        mMagicWordList[0] = -1;
        mMagicWordList[1] = -1;
    } else {
        mPawnChantCmdTime = t0->getDeltaTime() + mPawnChantCmdTime;
        if (mPawnChantCmdTime >= mPawnChantInterval) {
            mPawnChantCmdTime = 0.0f;
            mChantSuccessCnt_Gi = mChantSuccessCnt_Gi + 1u;
            if (t0->mIsHuman) {
                uHuman* pHu = static_cast<uHuman*>(t0);
                if (pHu->getContextPlayerInfo() != nullptr) {
                    s32 level;
                    s32 param;
                    if (pHu->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0127, level, param, 0u)) {
                        pHu->requestStaminaUpdate(nHuman::STMN_BANK_CMN, 18u, static_cast<u32>(level), false);
                    }
                }
            }
            mNowWord = mNowWord + 1;
            if (mNowWord >= mMagicWordsNum) {
                mIsEnd = true;
                if (mpChargeCtrl != nullptr) {
                    mpChargeCtrl->requestChargeMaxSoon();
                }
            }
            pawnChantDifficultySelect();
            calcPawnChantInterval();
        }
    }
}

bool cpChantCommand::checkPointJudge(f32 degree) {
    uHuman* pHu = static_cast<uHuman*>(mpModel);
    if (!mpModel->isHuman()) {
        return false;
    }
    if (mIsEnd) {
        return false;
    }
    if (!pHu->checkEnableMenuUIAct()) {
        return false;
    }
    f32 margin = 0.0f;
    f32 framemax = 0.0f;
    if (mpModel->isHuman()) {
        uHuman* pHu = static_cast<uHuman*>(mpModel);
        margin = pHu->getJobAdjustParam(11);
        s32 level;
        s32 param;
        if (mpModel->isHuman()) {
            uHuman* pHu = static_cast<uHuman*>(mpModel);
            if (pHu->getContextPlayerInfo() != nullptr) {
                if (pHu->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0128, level, param, 0u)) {
                    margin += static_cast<f32>(param);
                }
            }
        }
        if (sInputManager::getInstance()->getInputMode() != 0) {
            framemax = pHu->getJobAdjustParam(23);
        } else {
            framemax = pHu->getJobAdjustParam(12);
        }
    }
    MtVector2 li1;
    li1.x = mpInput->mChantInfo.mvX;
    li1.y = mpInput->mChantInfo.mvY;
    f32 InputRad = nDDOMath::calcXZAngle(MtVector3(0.0f, 0.0f, 0.0f), MtVector3(li1.x, 0.0f, li1.y));
    MtVector3 leverPut(li1.x, 0.0f, li1.y);
    f32 speed = leverPut.length();
    if (speed > 1.0f) {
        speed = 1.0f;
    }
    if (speed <= 0.0f) {
        speed = 0.0f;
    }
    f32 limitLeverPut;
    if (sInputManager::getInstance()->getInputMode() != 0) {
        limitLeverPut = static_cast<uHuman*>(mpModel)->getJobAdjustParam(22);
    } else {
        limitLeverPut = static_cast<uHuman*>(mpModel)->getJobAdjustParam(20);
    }
    bool isTimeOut = false;
    bool isLeverShort = false;
    if (sInputManager::getInstance()->getInputMode() != 0) {
        if (limitLeverPut > mpInput->mChantInfo.length) {
            isLeverShort = true;
        } else {
            mFailTimer = 0.0f;
        }
    } else {
        if (limitLeverPut >= speed) {
            isLeverShort = true;
        } else {
            mFailTimer = 0.0f;
        }
    }
    if (isLeverShort) {
        mFailTimer += sMain::getInstance()->getDeltaTime();
        if (mFailTimer >= 1.5f) {
            mCraftyCount = 0.0f;
        }
    }
    if (sInputManager::getInstance()->getInputMode() != 0) {
        if (mFailRecoverTimer < 0.0f) {
            if (mIsCrafty) {
                mCraftyCount = 0.0f;
                isTimeOut = true;
            }
        } else {
            mFailRecoverTimer -= sMain::getInstance()->getDeltaTime();
        }
    }
    f32 dig = 30.0f;
    if (mpModel->isHuman()) {
        if (sInputManager::getInstance()->getInputMode() != 0) {
            dig = static_cast<uHuman*>(mpModel)->getJobAdjustParam(21);
        } else {
            dig = static_cast<uHuman*>(mpModel)->getJobAdjustParam(19);
        }
        dig = dig * 3.14159274f / 180.0f * sMain::getInstance()->getDeltaTime();
    }
    if (mOldInputAngle != -1.0f && mVeryOldInputAngle != -1.0f) {
        f32 checkAngle01 = nDDOMath::getRadianDifference(InputRad, mOldInputAngle) * sMain::getInstance()->getDeltaTime();
        f32 checkAngle02 = nDDOMath::getRadianDifference(mOldInputAngle, mVeryOldInputAngle) * sMain::getInstance()->getDeltaTime();
        if ((checkAngle01 > dig && checkAngle02 > dig) || (checkAngle01 < -dig && checkAngle02 < -dig)) {
            mCraftyCount += sMain::getInstance()->getDeltaTime();
        }
    }
    mVeryOldInputAngle = mOldInputAngle;
    mOldInputAngle = InputRad;
    if (mCraftyCount >= framemax) {
        if (!mIsCrafty) {
            if (sInputManager::getInstance()->getInputMode() != 0) {
                f32 time = static_cast<uHuman*>(mpModel)->getJobAdjustParam(24);
                mFailRecoverTimer = time;
            }
        }
        mIsCrafty = true;
        return false;
    }
    if (sInputManager::getInstance()->getInputMode() != 0) {
        if (mIsCrafty && isTimeOut == false) {
            mIsReqReset = true;
        }
    }
    mIsCrafty = false;
    if (sInputManager::getInstance()->getInputMode() != 0) {
        if (mpInput->mChantInfo.length < 0.95f) {
            return false;
        }
    } else {
        if (mpInput->mChantInfo.length < 0.6f) {
            return false;
        }
    }
    f32 tdegree = degree;
    f32 trad = tdegree * 3.14159274f / 180.0f;
    f32 tmaxdegree = tdegree + margin;
    f32 tmaxrad = tmaxdegree * 3.14159274f / 180.0f;
    f32 t2 = MtMath::absf(nDDOMath::getRadianDifference(trad, InputRad));
    f32 t3 = MtMath::absf(nDDOMath::getRadianDifference(trad, tmaxrad));
    if (t2 < t3) {
        if (sInputManager::getInstance()->getInputMode() != 0) {
            mIsReqReset = true;
        }
        return true;
    }
    return false;
}

f32 cpChantCommand::getPoint(s32 wordIndex, s32 pos) {
    s16 leng = 0;
    mCommandPointNum = 0;
    const cMagicCommandList* comlis = mprMagicCommandList->getMagicCommandList(mMagicWordList[wordIndex]);
    switch (getNowDifficult()) {
    case CHANT_COMMAND_EASY:
        if (comlis->getParamEasy(pos) != nullptr) {
            return comlis->getParamEasy(pos)->getDegree();
        }
        break;
    case CHANT_COMMAND_NORMAL:
        if (comlis->getParamNormal(pos) != nullptr) {
            return comlis->getParamNormal(pos)->getDegree();
        }
        break;
    case CHANT_COMMAND_HARD:
        if (comlis->getParamHard(pos) != nullptr) {
            return comlis->getParamHard(pos)->getDegree();
        }
        break;
    }
    return 0.0f;
}

s32 cpChantCommand::getPointNum() {
    u32 cnt = 0;
    const cMagicCommandList* comlis = mprMagicCommandList->getMagicCommandList(mMagicWordList[mNowWord]);
    if (comlis != nullptr) {
        switch (getNowDifficult()) {
        case 0:
            cnt = comlis->mMagicCommandListEasy.size();
            break;
        case 1:
            cnt = comlis->mMagicCommandListNormal.size();
            break;
        case 2:
            cnt = comlis->mMagicCommandListHard.size();
            break;
        default:
            break;
        }
    }
    return cnt;
}

void cpChantCommand::endCheckCommand() {
    if (mpChantFilterEfcHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpChantFilterEfcHandle, 1);
        mpChantFilterEfcHandle = nullptr;
    }
    if (mpChantBeginEfcHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpChantBeginEfcHandle, 2);
        mpChantBeginEfcHandle = nullptr;
    }
    setOldChantSuccessCnt(getChantSuccessCnt());
    setChantSuccessCnt(0);
    mCommandNowPos = 0;
    mChantType = 0;
    mCommandNum = 0;
    mIsCheckCommand = false;
    mIsBeginCommand = false;
    mReqCommandPoseFlg = false;
    mNowWord = 0;
    mCommandPointNum = 0;
    mMagicWordsNum = 0;
    mWordsLoopNum = 0;
    mOldInputAngle = -1.0f;
    mVeryOldInputAngle = -1.0f;
    mCraftyCount = 0.0f;
    for (u32 i = 0; i < CHANT_POINT_MAX; i++) {
        mCommandPointList[i] = -1.0f;
    }
    for (u32 i = 0; i < CHANT_STEP_MAX; i++) {
        mMagicWordList[i] = -1;
    }
}

void cpChantCommand::pawnChantDifficultySelect() {
    mPawnChantSpeed = 0;
    mPawnChantInterval = 30.0f;
    mPawnChantCmdTime = 0.0f;
    uHuman* pHm = static_cast<uHuman*>(mpModel);
    u32 lv = pHm->getLv();
    u32 slow;
    u32 usually;
    u32 fast;
    if (lv <= 10) {
        fast = static_cast<u32>(sAIPawnSys::getInstance()->getPawnPrmF32("CHANT_CMD_FAST_RATE_1_10", 0.0f));
        usually = fast + static_cast<u32>(sAIPawnSys::getInstance()->getPawnPrmF32("CHANT_CMD_USUALLY_RATE_1_10", 0.0f));
        slow = usually + static_cast<u32>(sAIPawnSys::getInstance()->getPawnPrmF32("CHANT_CMD_SLOW_RATE_1_10", 0.0f));
    } else if (lv >= 11 && lv <= 20) {
        fast = static_cast<u32>(sAIPawnSys::getInstance()->getPawnPrmF32("CHANT_CMD_FAST_RATE_11_20", 0.0f));
        usually = fast + static_cast<u32>(sAIPawnSys::getInstance()->getPawnPrmF32("CHANT_CMD_USUALLY_RATE_11_20", 0.0f));
        slow = usually + static_cast<u32>(sAIPawnSys::getInstance()->getPawnPrmF32("CHANT_CMD_SLOW_RATE_11_20", 0.0f));
    } else if (lv >= 21 && lv <= 30) {
        fast = static_cast<u32>(sAIPawnSys::getInstance()->getPawnPrmF32("CHANT_CMD_FAST_RATE_21_30", 0.0f));
        usually = fast + static_cast<u32>(sAIPawnSys::getInstance()->getPawnPrmF32("CHANT_CMD_USUALLY_RATE_21_30", 0.0f));
        slow = usually + static_cast<u32>(sAIPawnSys::getInstance()->getPawnPrmF32("CHANT_CMD_SLOW_RATE_21_30", 0.0f));
    } else {
        fast = static_cast<u32>(sAIPawnSys::getInstance()->getPawnPrmF32("CHANT_CMD_FAST_RATE_31_XX", 0.0f));
        usually = fast + static_cast<u32>(sAIPawnSys::getInstance()->getPawnPrmF32("CHANT_CMD_USUALLY_RATE_31_XX", 0.0f));
        slow = usually + static_cast<u32>(sAIPawnSys::getInstance()->getPawnPrmF32("CHANT_CMD_SLOW_RATE_31_XX", 0.0f));
    }
    if (slow != 100) {
        fast = 30;
        usually = 70;
        slow = 100;
    }
    u32 rnd = MtRandom::instance.randomU32() % 100 + 1;
    if (rnd <= fast) {
        mPawnChantSpeed = 0;
    } else if (rnd <= usually) {
        mPawnChantSpeed = 1;
    } else {
        mPawnChantSpeed = 2;
    }
}

void cpChantCommand::calcPawnChantInterval() {
    switch (mPawnChantSpeed) {
    case 0:
        switch (getNowDifficult()) {
        case 0:
            mPawnChantInterval = sAIPawnSys::getInstance()->getPawnPrmF32("CHANT_CMD_EASY_FAST", 0.0f);
            break;
        case 1:
            mPawnChantInterval = sAIPawnSys::getInstance()->getPawnPrmF32("CAHNT_CMD_NORMAL_FAST", 0.0f);
            break;
        case 2:
            mPawnChantInterval = sAIPawnSys::getInstance()->getPawnPrmF32("CHANT_CMD_HARD_FAST", 0.0f);
            break;
        }
        break;
    case 1:
        switch (getNowDifficult()) {
        case 0:
            mPawnChantInterval = sAIPawnSys::getInstance()->getPawnPrmF32("CHANT_CMD_EASY_USUALLY", 0.0f);
            break;
        case 1:
            mPawnChantInterval = sAIPawnSys::getInstance()->getPawnPrmF32("CAHNT_CMD_NORMAL_USUALLY", 0.0f);
            break;
        case 2:
            mPawnChantInterval = sAIPawnSys::getInstance()->getPawnPrmF32("CHANT_CMD_HARD_USUALLY", 0.0f);
            break;
        }
        break;
    case 2:
        switch (getNowDifficult()) {
        case 0:
            mPawnChantInterval = sAIPawnSys::getInstance()->getPawnPrmF32("CHANT_CMD_EASY_SLOW", 0.0f);
            break;
        case 1:
            mPawnChantInterval = sAIPawnSys::getInstance()->getPawnPrmF32("CAHNT_CMD_NORMAL_SLOW", 0.0f);
            break;
        case 2:
            mPawnChantInterval = sAIPawnSys::getInstance()->getPawnPrmF32("CHANT_CMD_HARD_SLOW", 0.0f);
            break;
        }
        break;
    }
}

void cpChantCommand::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

void cpChantCommand::requestChantCommand(const u32 difficulty, u32 MagicNo) {
    mIsCheckCommand = true;
    mIsEnd = false;
    mReqCommandPoseFlg = false;
    mIsBeginCommand = false;
    mIsEndAfterCanMoveCamera = true;
    mChantType = difficulty;
    setChantSuccessCnt(0);
    mStartWait = 5.0f;
    if (!mpModel->isPawn()) {
        mWordsLoopNum = 0;
        const cMagicCommandWord* magicWords = getWords(MagicNo);
        u16 count = 0;
        for (s16 i = 0; i < 32; i++) {
            count++;
            if (magicWords->mWord[i] == 0) {
                break;
            }
        }
        mMagicWordsNum = count - 1;
        for (s16 i = 0; i < 32; i++) {
            mMagicWordList[i] = magicWords->mWord[i];
        }
        mCommandNowPos = 0;
        mNowWord = 0;
    } else {
        const cMagicCommandWord* magicWords = getWords(MagicNo);
        u16 count = 0;
        for (s16 i = 0; i < 32; i++) {
            count++;
            if (magicWords->mWord[i] == 0) {
                break;
            }
        }
        mMagicWordsNum = count - 1;
        pawnChantDifficultySelect();
        calcPawnChantInterval();
    }
    if (mpModel->isMyPlayer()) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpModel->mpMotionSe->getRequest(3), 100, mpModel, mpModel, -1);
    }
}

f32 cpChantCommand::getBounusAtkRate() {
    f32 rate = 0.0f;
    u32 successCntOld = getOldChantSuccessCnt();
    if (successCntOld != 0) {
        f32 lv5 = 0.0f;
        f32 lv10 = 0.0f;
        f32 lv20 = 0.0f;
        f32 afterUp = 0.0f;
        if (mpModel->isHuman()) {
            uHuman* pHu = static_cast<uHuman*>(mpModel);
            lv5 = pHu->getJobAdjustParam(13);
            lv10 = pHu->getJobAdjustParam(14);
            lv20 = pHu->getJobAdjustParam(15);
            afterUp = pHu->getJobAdjustParam(16);
            lv20 = lv20 - lv10;
            lv10 = lv10 - lv5;
            lv5 = lv5 - 1.0f;
        }
        if (successCntOld <= 5) {
            rate = static_cast<f32>(successCntOld) * (lv5 / 5.0f);
        } else if (successCntOld <= 10) {
            rate = lv5 + static_cast<f32>(successCntOld - 5) * (lv10 / 5.0f);
        } else if (successCntOld <= 20) {
            rate = lv5 + (lv10 + static_cast<f32>(successCntOld - 10) * (lv20 / 5.0f));
        } else {
            rate = lv5 + (lv10 + (lv20 + static_cast<f32>(successCntOld - 10) * afterUp));
        }
    }
    return rate;
}

f32 cpChantCommand::getBounusAtkRateForGui() {
    u32 successCnt = this->mChantSuccessCnt_Gi;
    f32 rate = 0.0f;
    if (successCnt == 0) {
        return rate;
    }
    uHuman* pHu = static_cast<uHuman*>(this->mpModel);
    f32 lv5 = 0.0f;
    f32 lv10 = 0.0f;
    f32 lv20 = 0.0f;
    f32 afterUp = 0.0f;
    if (this->mpModel->isHuman()) {
        lv5 = pHu->getJobAdjustParam(13);
        lv10 = pHu->getJobAdjustParam(14);
        lv20 = pHu->getJobAdjustParam(15);
        afterUp = pHu->getJobAdjustParam(16);
        lv20 -= lv10;
        lv10 -= lv5;
        lv5 -= 1;
    }
    if (successCnt <= 5) {
        rate = (lv5 / 5.0f) * successCnt;
    } else if (successCnt <= 10) {
        rate = (lv10 / 5.0f) * (successCnt - 5) + lv5;
    } else if (successCnt <= 15) {
        rate = (lv20 / 5.0f) * (successCnt - 10) + lv10 + lv5;
    } else {
        rate = afterUp * (successCnt - 15) + lv20 + lv10 + lv5;
    }
    return rate;
}

void cpChantCommand::setChantData() {
    if (mprMagicWords != nullptr) {
        mprMagicWords->release();
        mprMagicWords = nullptr;
    }
    if (mprMagicCommandList != nullptr) {
        mprMagicCommandList->release();
        mprMagicCommandList = nullptr;
        cResource* t0 = sArchiveManager::getInstance()->createRes("job06", "RES_ID_MAGICWORD_MCW", 1u, false);
        if (t0 != nullptr) {
            mprMagicWords = static_cast<rMagicCommandWord*>(t0);
            t0->addRef();
            t0->release();
            cResource* t1 = sArchiveManager::getInstance()->createRes("job06", "RES_ID_CHANTCOMMAND_MGCC", 1u, false);
            if (t1 != nullptr) {
                mprMagicCommandList = static_cast<rMagicCommandList*>(t1);
                t1->addRef();
                t1->release();
            }
        } else {
            cResource* t1 = sArchiveManager::getInstance()->createRes("job06", "RES_ID_CHANTCOMMAND_MGCC", 1u, false);
            if (t1 != nullptr) {
                mprMagicCommandList = static_cast<rMagicCommandList*>(t1);
                t1->addRef();
                t1->release();
            }
        }
    } else {
        cResource* t0 = sArchiveManager::getInstance()->createRes("job06", "RES_ID_MAGICWORD_MCW", 1u, false);
        if (t0 != nullptr) {
            mprMagicWords = static_cast<rMagicCommandWord*>(t0);
            t0->addRef();
            t0->release();
            cResource* t1 = sArchiveManager::getInstance()->createRes("job06", "RES_ID_CHANTCOMMAND_MGCC", 1u, false);
            if (t1 != nullptr) {
                mprMagicCommandList = static_cast<rMagicCommandList*>(t1);
                t1->addRef();
                t1->release();
            }
        } else {
            cResource* t1 = sArchiveManager::getInstance()->createRes("job06", "RES_ID_CHANTCOMMAND_MGCC", 1u, false);
            if (t1 != nullptr) {
                mprMagicCommandList = static_cast<rMagicCommandList*>(t1);
                t1->addRef();
                t1->release();
            }
        }
    }
}

void cpChantCommand::successCut(f32 bairitu) {
    if (mpModel == nullptr) {
        return;
    }
    u32 successCnt = getChantSuccessCnt();
    if (mpModel->mIsPlayer) {
        if (successCnt != 0) {
            if (mMagicWordsNum != 0) {
                s32 t0 = mWordsLoopNum;
                mWordsLoopNum = static_cast<int>(bairitu * static_cast<float>(mNowWord + (mMagicWordsNum * t0))) / mMagicWordsNum;
                mNowWord = static_cast<int>(bairitu * static_cast<float>(mNowWord + (mMagicWordsNum * t0))) % mMagicWordsNum;
                mChantSuccessCnt_Gi = static_cast<u32>(static_cast<int>(bairitu * static_cast<float>(successCnt)));
                mCommandNowPos = 0;
            }
        }
    } else {
        if (mpModel->mIsPawn) {
            if (successCnt != 0) {
                mChantSuccessCnt_Gi = static_cast<u32>(static_cast<int>(bairitu * static_cast<float>(successCnt)));
                mCommandNowPos = 0;
            }
        }
    }
}

s32 cpChantCommand::getNowWord() {
    if (mprMagicWords != nullptr) {
        return mMagicWordList[mNowWord];
    } else {
        return 0;
    }
}

void cpChantCommand::clearReqReset() {
    mSpelingLockTiemr = sMain::getInstance()->mDeltaTime + mSpelingLockTiemr;
    if (mpModel == nullptr) {
        return;
    }
    if (!mpModel->mIsHuman) {
        return;
    }
    const f32 Limit = static_cast<uHuman*>(mpModel)->getJobAdjustParam(40u);
    if (0.0f >= Limit) {
        mIsReqReset = false;
        mSpelingLockTiemr = 0.0f;
    } else {
        if (mSpelingLockTiemr > Limit) {
            mIsReqReset = false;
            mSpelingLockTiemr = 0.0f;
        }
    }
}

const MtDTI& cpChantCommand::getDTI() const {
    return cpChantCommand::DTI;
}

template MtTypedArray<uEffect2DExt>::~MtTypedArray();

