// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "uCameraGame.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtEaseCurve.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "aStage.h"
#include "cCamInterporate.h"
#include "cCameraGameAnim.h"
#include "cCameraGameLock.h"
#include "cCameraGameMot.h"
#include "cCameraGameNml.h"
#include "cCameraGamePhoto.h"
#include "cCameraGameTemplate.h"
#include "cCameraGameTps.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "cpHugeble.h"
#include "cpStateManager.h"
#include "../../generated/shared/nCameraGame.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "../../generated/shared/nSound.constants.h"
#include "rCameraParamList.h"
#include "../../XFramework/rCollisionHeightField.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "sEnemyManager.h"
#include "sEventManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sMouse.h"
#include "sMouseExt.h"
#include "sNpcManager.h"
#include "sOmManager.h"
#include "../../XFramework/sPad.h"
#include "sPadExt.h"
#include "sPlayerManager.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "sWorkRate.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCamera.h"
#include "uCameraBase.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "../../XFramework/uFilter.h"
#include "uGUIGaugeArts.h"
#include "uGUIGaugeArtsV01_03.h"
#include "uGUIGaugeSorcery.h"
#include "../../XFramework/uModel.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cCamExParamSdr::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cCamExParamSdr::DTI)->memFree(p_addr);
}

inline void cCamExParamTarget::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cCamExParamTarget::DTI)->memFree(p_addr);
}

MtObject* uCameraGame::MyDTI::newInstance() const {
    return new (16u) uCameraGame;
}

void* uCameraGame::operator new(size_t sz, u32 align) {
    return uCameraGame::getAllocator()->memAlloc(sz, align, uCameraGame::DTI.getID());
}

uCameraGame::uCameraGame() {
    mpCameraReqOwner = nullptr;
    mpImple = nullptr;
    mpImpNml = nullptr;
    mpParamNml = nullptr;
    mpRequestParam = nullptr;
    mpRequestOwner = nullptr;
    mpRequestResourceOwner = nullptr;
    mpImpEx = nullptr;
    mbSleep = false;
    mPresetNo = static_cast<sCameraExt*>(sCamera::getInstance())->mDefaultPreset;
    mInvalidPresetInter = false;
    mpDOFFilter = nullptr;
    mpMotionBlurFilter = nullptr;
    mChMode = CHANGE_LINER;
    mResetAngX = 0.0f;
    mResetAngY = 0.0f;
    mIsNoCtrlReq = false;
    mIsResetReq = false;
    mIsUseOldAdjustFlag = false;
    mOldAdjustFlag = 0;
    mOldAdjustType = 0;
    mOldAdjustHeight = 0.0f;
    mpTemplateParam = nullptr;
    mDOFFiltterNearBlurLimit = 0.0f;
    mDOFFiltterFarBlurLimit = 0.0f;
    mDOFFiltterNear = 0.0f;
    mDOFFiltterFar = 0.0f;
    mDOFFiltterFocal = 0.0f;
    mChangeCameraTimer = 0.0f;
    mStatusChangeCamera = 0;
    mViewportNo = sCamera::VIEWPORT_0;
    mOldCameraType = nCameraGame::TYPE_NML;
    mIsPlTarCamOldCamera = true;
    mId = 0;
    mFovType = FOV_V;
    mAngX = 0.0f;
    mAngY = 3.1415927f;
    mIsRevX = false;
    mIsRevY = false;
    mRotSpeed = 6.4f;
    mRotSpeedSclX = 1.0f;
    mRotSpeedSclY = 1.0f;
    mIsCtrlX = false;
    mIsCtrlY = false;
    mIsMoveCam = false;
    mCtrlXValue = 0.0f;
    mCtrlYValue = 0.0f;
    mIsFallinstantdeathOld = false;
    mIsCancelCamRevise = false;
    mCamLength = -1.0f;
    resetPhotoParam();
}

uCameraGame::~uCameraGame() {
    resetDOFFilterParam();
    if (mpImple != nullptr) {
        mpImple->final(true);
    }
    if (mpImpNml != nullptr) {
        delete mpImpNml;
        mpImpNml = nullptr;
    }
    if (mpImpEx != nullptr) {
        delete mpImpEx;
        mpImpEx = nullptr;
    }
    if (mpParamNml != nullptr) {
        delete mpParamNml;
        mpParamNml = nullptr;
    }
}

void uCameraGame::resetDOFFilterParam() {
    if (mpDOFFilter != nullptr) {
        uDOFFilter* pFilter = nullptr;
        s32 num = sUnit::getInstance()->getUnitNum(LINE_3);
        cUnit* punit = sUnit::getInstance()->getTopUnit(LINE_3);
        if (punit != nullptr) {
            for (s32 i = 0; i < num; i++) {
                if (punit->isEnable() && punit->isKindOf(uDOFFilter::DTI)) {
                    pFilter = static_cast<uDOFFilter*>(punit);
                    break;
                }
                punit = punit->getNextUnit();
            }
            if (mpDOFFilter == pFilter) {
                mpDOFFilter->setNearBlurLimit(mDOFFiltterNearBlurLimit);
                mpDOFFilter->setFarBlurLimit(mDOFFiltterFarBlurLimit);
                mpDOFFilter->setNear(mDOFFiltterNear);
                mpDOFFilter->setFar(mDOFFiltterFar);
                mpDOFFilter->setFocal(mDOFFiltterFocal);
                MtPropertyList s;
                mpDOFFilter->createProperty(s);
                MtProperty* prop = s.find("mGradateColor");
                if (prop != nullptr) {
                    prop->setVector3(mDOFFiltterGradateColor);
                }
            } else {
                mpDOFFilter = nullptr;
            }
        } else {
            mpDOFFilter = nullptr;
        }
    }
}

void cCamImpBase::final(bool isInterporate) {
    if (!mIsFinalEnd) {
        if (isInterporate) {
            if (mEndInterFrame > 0.0f) {
                mpC->mInterPreset.initialize(mpC->mCameraPosOld, mpC->mTargetPosOld, mpC->mRoll, mpC->mFov, mpC->mLastPlPos, mEndInterCurve, mEndInterFrame, mEndInterType, mEndFrameType);
            }
        }
        if (!mIsKeepAngle) {
            if (mQuakeNo <= -1) {
                finalSub();
                mpC->resetDOFFilterParam();
                uCameraGame* t2 = mpC;
                t2->mOldCameraType = getType();
            } else {
                static_cast<sCameraExt*>(sCamera::getInstance())->cancelQuake(static_cast<u32>(mQuakeNo), 7ul);
                finalSub();
                mpC->resetDOFFilterParam();
                uCameraGame* t2 = mpC;
                t2->mOldCameraType = getType();
            }
        } else {
            if (sPlayerManager::getInstance() == nullptr) {
                if (mQuakeNo <= -1) {
                    finalSub();
                    mpC->resetDOFFilterParam();
                    uCameraGame* t2 = mpC;
                    t2->mOldCameraType = getType();
                } else {
                    static_cast<sCameraExt*>(sCamera::getInstance())->cancelQuake(static_cast<u32>(mQuakeNo), 7ul);
                    finalSub();
                    mpC->resetDOFFilterParam();
                    uCameraGame* t2 = mpC;
                    t2->mOldCameraType = getType();
                }
            } else {
                if (sPlayerManager::getInstance()->getMyPlayer() == nullptr) {
                    if (mQuakeNo <= -1) {
                        finalSub();
                        mpC->resetDOFFilterParam();
                        uCameraGame* t2 = mpC;
                        t2->mOldCameraType = getType();
                    } else {
                        static_cast<sCameraExt*>(sCamera::getInstance())->cancelQuake(static_cast<u32>(mQuakeNo), 7ul);
                        finalSub();
                        mpC->resetDOFFilterParam();
                        uCameraGame* t2 = mpC;
                        t2->mOldCameraType = getType();
                    }
                } else {
                    if (mKeepAngleType != 4) {
                        if (mKeepAngleType != 3) {
                            if (mQuakeNo <= -1) {
                                finalSub();
                                mpC->resetDOFFilterParam();
                                uCameraGame* t2 = mpC;
                                t2->mOldCameraType = getType();
                            } else {
                                static_cast<sCameraExt*>(sCamera::getInstance())->cancelQuake(static_cast<u32>(mQuakeNo), 7ul);
                                finalSub();
                                mpC->resetDOFFilterParam();
                                uCameraGame* t2 = mpC;
                                t2->mOldCameraType = getType();
                            }
                        } else {
                            uCameraGame* t1 = mpC;
                            MtVector3 frame56(sPlayerManager::getInstance()->getMyPlayer()->getAngle());
                            t1->mAngY = frame56.y + 3.1415927f;
                            mpC->mAngX = -0.13089971f;
                            if (mQuakeNo <= -1) {
                                finalSub();
                                mpC->resetDOFFilterParam();
                                uCameraGame* t2 = mpC;
                                t2->mOldCameraType = getType();
                            } else {
                                static_cast<sCameraExt*>(sCamera::getInstance())->cancelQuake(static_cast<u32>(mQuakeNo), 7ul);
                                finalSub();
                                mpC->resetDOFFilterParam();
                                uCameraGame* t2 = mpC;
                                t2->mOldCameraType = getType();
                            }
                        }
                    } else {
                        mpC->mAngX = -0.13089971f;
                        if (mQuakeNo <= -1) {
                            finalSub();
                            mpC->resetDOFFilterParam();
                            uCameraGame* t2 = mpC;
                            t2->mOldCameraType = getType();
                        } else {
                            static_cast<sCameraExt*>(sCamera::getInstance())->cancelQuake(static_cast<u32>(mQuakeNo), 7ul);
                            finalSub();
                            mpC->resetDOFFilterParam();
                            uCameraGame* t2 = mpC;
                            t2->mOldCameraType = getType();
                        }
                    }
                }
            }
        }
        mpC->mIsPlTarCamOldCamera = mCameraTarget == nCameraGame::TARGET_TYPE_PLAYER;
        mpC->mPhotoAddHeight = 0.0f;
        mpC->mPhotoAddOffsetX = 0.0f;
        mpC->mPhotoAddFov = 0.0f;
        mIsFinalEnd = true;
    }
}

void uCameraGame::createProperty(MtPropertyList& s) {
    this->uCameraBase::createProperty(s);
}

MtMatrix uCameraGame::getViewMat() {
    MtMatrix vm;
    vm.setLookAtRH(mCameraPos, mTargetPos, mCameraUp);
    return vm;
}

MtMatrix uCameraGame::getProjMat() {
    MtMatrix pj;
    pj.setPerspectiveFovRH(mNearPlane, mFarPlane, mFov * 0.017453294f, mAspect);
    if (mFovType != FOV_V) {
        f32 t0 = mAspect;
        pj.m[0].x = pj.m[0].x / (1.0f / t0);
        pj.m[1].y = t0 * pj.m[1].y;
        return pj;
    } else {
        return pj;
    }
}

__attribute__((weak)) void uCameraGame::init() {
    DDON_STUB("uCameraGame::init")
    /* stub */
}

void cCamImpBase::init(const uDDOModel* pOwner, MtVector3& cameraPos, MtVector3& targetPos, f32& angX, f32& angY, bool isInterporate) {
    mpOwner = const_cast<uDDOModel*>(pOwner);
    if (isInterporate) {
        const nCameraGame::cTemplateParam* pTempParam = mpC->getTemplateParam();
        if (pTempParam != nullptr && pTempParam->mIsUseCustomInter) {
            if (pTempParam->mInterFrame > 0.0f) {
                mpC->setInterporate(pTempParam->mInterCurve, pTempParam->mInterFrame, pTempParam->mInterType, pTempParam->mInterFrameType);
            } else {
                mpC->endInterporate();
            }
        } else if (mpParam->mStartInterFrame > 0.0f) {
            mpC->setInterporate(mpParam->mStartInterCurve, mpParam->mStartInterFrame, mpParam->mStartInterType, mpParam->mStartFrameType);
        } else {
            mpC->endInterporate();
        }
    }
    mIsActEnd = false;
    mIsFinal = false;
    mIsInterporate = false;
    mIsEndWithAnm = true;
    mpC->setRotSpeedSclX(1.0f);
    mpC->setRotSpeedSclY(1.0f);
    initSub(cameraPos, targetPos, angX, angY);
    mCameraFrame = 0.0f;
    if (mpParam->mQuakeNo >= 0) {
        static_cast<sCameraExt*>(sCamera::getInstance())->setQuakePos(mpParam->mQuakeNo, 7, mpC->getCameraPos());
    }
    mPriority = mpParam->mPriority;
    mEndInterFrame = mpParam->mEndInterFrame;
    mEndInterType = mpParam->mEndInterType;
    mEndFrameType = mpParam->mEndFrameType;
    mEndInterCurve = mpParam->mEndInterCurve;
    mQuakeNo = mpParam->mQuakeNo;
    mSysFlag = mpParam->mSysFlag;
    mDofFilterFlag = mpParam->mDofFilterFlag;
    mScrAdjustFlag = mpParam->mScrAdjustFlag;
    mScrAdjustType = mpParam->mScrAdjustType;
    mScrAdjustHeight = mpParam->mScrAdjustHeight;
    mIsKeepAngle = mpParam->mIsKeepAngle;
    mKeepAngleType = mpParam->mKeepAngleType;
    mCameraTarget = mpParam->mCameraTarget;
    mCut = 0;
    mAdjustCnt = 0;
    static_cast<sCameraExt*>(sCamera::getInstance())->resetBehindPlayer();
}

void uCameraGame::initDOFFilterParam() {
    if (mpDOFFilter == nullptr) {
        s32 num = sUnit::getInstance()->getUnitNum(LINE_3);
        cUnit* punit = sUnit::getInstance()->getTopUnit(LINE_3);
        if (punit != nullptr) {
            for (s32 i = 0; i < num; i++) {
                if (punit->isEnable() && punit->isKindOf(uDOFFilter::DTI)) {
                    mpDOFFilter = static_cast<uDOFFilter*>(punit);
                    break;
                }
                punit = punit->getNextUnit();
            }
            if (mpDOFFilter != nullptr) {
                mDOFFiltterNearBlurLimit = mpDOFFilter->getNearBlurLimit();
                mDOFFiltterFarBlurLimit = mpDOFFilter->getFarBlurLimit();
                mDOFFiltterNear = mpDOFFilter->getNear();
                mDOFFiltterFar = mpDOFFilter->getFar();
                mDOFFiltterFocal = mpDOFFilter->getFocal();
                MtPropertyList s;
                mpDOFFilter->createProperty(s);
                MtProperty* prop = s.find("mGradateColor");
                if (prop != nullptr) {
                    mDOFFiltterGradateColor = prop->getVector3();
                }
            }
        }
    }
}

void uCameraGame::updatePtr() {
    if (mpCameraReqOwner != nullptr) {
        if (!mpCameraReqOwner->isEnable()) {
            mpCameraReqOwner = nullptr;
        }
    }
    if (mpRequestOwner != nullptr) {
        if (!mpRequestOwner->isEnable()) {
            mpRequestOwner = nullptr;
        }
    }
    if (mpDOFFilter != nullptr) {
        if (!mpDOFFilter->isEnable()) {
            mpDOFFilter = nullptr;
        }
    }
    if (mpMotionBlurFilter != nullptr) {
        if (!mpMotionBlurFilter->isEnable()) {
            mpMotionBlurFilter = nullptr;
        }
    }
    if (mpImple != nullptr) {
        if (mpImple->mpOwner != nullptr) {
            if (!mpImple->mpOwner->isEnable()) {
                mpImple->mpOwner = nullptr;
            }
        }
    }
    if (mpImpEx != nullptr) {
        if (mpImpEx->mpOwner != nullptr) {
            if (!mpImpEx->mpOwner->isEnable()) {
                mpImpEx->mpOwner = nullptr;
            }
        }
    }
}

__attribute__((weak)) void uCameraGame::copy(const uCameraGame* pParam) {
    DDON_STUB("uCameraGame::copy")
    /* stub */
}

void uCameraGame::move() {
    if (!mbInitial) {
        init();
    }
}

__attribute__((weak)) void uCameraGame::moveAfter() {
    DDON_STUB("uCameraGame::moveAfter")
    /* stub */
}

__attribute__((weak)) void uCameraGame::update(const f32 deltaTime, const f32 deltaSec) {
    DDON_STUB("uCameraGame::update")
    /* stub */
}

void uCameraGame::resetPos() {
    const cCamExParam* param = nullptr;
    if (mPresetNo != 0) {
        param = static_cast<sCameraExt*>(sCamera::getInstance())->getCameraParamCmnAct(mPresetNo - 1);
    }
    if (param == nullptr) {
        param = mpParamNml = new (16u) cCamExParamNml();
        mPresetNo = 0;
    }
    mpImpNml->setParam(param);
    if (mpImple != mpImpNml) {
        mpImple->final(false);
        mpImple = mpImpNml;
    }
    mAngY = 3.1415927f;
    mAngX = -0.13089971f;
    if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
        mAngY += sPlayerManager::getInstance()->getMyPlayer()->getAngle().y;
        mpImple->init(sPlayerManager::getInstance()->getMyPlayer(), mIdealPosCam, mIdealPosTar, mAngX, mAngY, false);
        mLastPlPos = sPlayerManager::getInstance()->getMyPlayer()->getWorldPos();
    }
    forceAdjust();
    mInterPreset.end();
    mpRequestParam = nullptr;
}

void uCameraGame::updateChangeCamera() {
    if (sPlayerManager::getInstance()->getMyPlayer() == nullptr) {
        return;
    }
    if (static_cast<sCameraExt*>(sCamera::getInstance())->gcfCk(sCameraExt::GCF_NO_CTRL_UI)) {
        return;
    }
    if (sPlayerManager::getInstance()->getMyPlayer()->isBowAim() || sPlayerManager::getInstance()->getMyPlayer()->isObjStatus(0x100)) {
        return;
    }
    if (mPresetNo == PRESET_NONE) {
        return;
    }
    u32 newPreset = mPresetNo;
    switch (sInputManager::getInstance()->getInputMode()) {
    case 0:
        switch (mStatusChangeCamera) {
        case 0:
            if (static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getBtnInfoOn() & 4) {
                mChangeCameraTimer = 0.0f;
                ++mStatusChangeCamera;
            }
            break;
        case 1:
            mChangeCameraTimer += sMain::getInstance()->getDeltaTime();
            if (mChangeCameraTimer > sMain::getInstance()->getFps() * 0.5f) {
                mStatusChangeCamera = 10;
            } else if (!(static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getBtnInfoOn() & 4)) {
                ++mStatusChangeCamera;
            }
            break;
        case 2:
            mChangeCameraTimer += sMain::getInstance()->getDeltaTime();
            if (mChangeCameraTimer > sMain::getInstance()->getFps() * 0.5f) {
                mStatusChangeCamera = 10;
            } else if (static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getBtnInfoOn() & 4) {
                if (!static_cast<sGUIExt*>(sGUI::getInstance())->isGUITmpFlag(sGUIExt::GUITMP_FLAG_CAMERA_ZRESET_OFF)) {
                    ++newPreset;
                    if (newPreset == DEF_CAM_NUM) {
                        newPreset = PRESET_1;
                    }
                    mStatusChangeCamera = 10;
                }
            }
            break;
        case 10:
            if (!(static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getBtnInfoOn() & 4)) {
                mStatusChangeCamera = 0;
            }
            break;
        }
        break;
    case 1:
        if (!sInputManager::getInstance()->isDisableInputGame() && !sInputManager::getInstance()->isDisableInputGameByPauseMenu()) {
            if (!static_cast<sGUIExt*>(sGUI::getInstance())->isEnableMenuUI()) {
                if ((static_cast<sMouseExt*>(sMouse::getInstance())->getTrigger(sMouse::TYPE_DEFAULT) & sMouseExt::BUTTON_EX_WF)
                    && !static_cast<sGUIExt*>(sGUI::getInstance())->isGUITmpFlag(sGUIExt::GUITMP_FLAG_CAMERA_ZRESET_OFF)) {
                    newPreset = PRESET_1;
                } else if (static_cast<sMouseExt*>(sMouse::getInstance())->getTrigger(sMouse::TYPE_DEFAULT) & sMouseExt::BUTTON_EX_WB) {
                    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isGUITmpFlag(sGUIExt::GUITMP_FLAG_CAMERA_ZRESET_OFF)) {
                        newPreset = PRESET_2;
                    }
                }
            }
        }
        break;
    }
    if (mPresetNo != newPreset) {
        const cCamExParam* pParam = static_cast<sCameraExt*>(sCamera::getInstance())->getCameraParamCmnAct(newPreset - 1);
        if (pParam != nullptr) {
            mPresetNo = newPreset;
            static_cast<sCameraExt*>(sCamera::getInstance())->setDefaultPreset(newPreset);
            mpImpNml->setParam(pParam);
            if (mpImple == mpImpNml) {
                setOldCameraType(nCameraGame::TYPE_NML);
                mpImple->init(sPlayerManager::getInstance()->getMyPlayer(), mCameraPos, mTargetPos, mAngX, mAngY, true);
                setInvalidPresetInter();
            }
        }
    }
}

void cCamImpBase::ctrl(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
    if (!mpOwner) {
        mIsActEnd = true;
        return;
    }
    switch (mpParam->mCameraTarget) {
    case nCameraGame::TARGET_TYPE_WORLD:
        break;
    case nCameraGame::TARGET_TYPE_TEMP_A: {
        const nCameraGame::cTemplateParam* pParam = mpC->getTemplateParam();
        if (!pParam) {
            mIsActEnd = true;
        } else if (pParam->mTargetTypeA == nCameraGame::TEMP_TYPE_UNIT) {
            if (!pParam->getTempTargetA()) {
                mIsActEnd = true;
            }
        }
        break;
    }
    case nCameraGame::TARGET_TYPE_TEMP_B: {
        const nCameraGame::cTemplateParam* pParam = mpC->getTemplateParam();
        if (!pParam) {
            mIsActEnd = true;
        } else if (pParam->mTargetTypeB == nCameraGame::TEMP_TYPE_UNIT) {
            if (!pParam->getTempTargetB()) {
                mIsActEnd = true;
            }
        }
        break;
    }
    default:
        if (!getCameraTarget()) {
            mIsActEnd = true;
        }
        break;
    }
    if (!mIsActEnd) {
        ctrlSub(idealCam, idealTar, angX, angY);
    }
}

void cCamImpBase::move(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
    if (mpOwner == nullptr) {
        mIsActEnd = true;
        return;
    }
    mCameraFrame += getCameraWorkRate();
    if (mpParam->mEnableFrame > 0.0f && mCameraFrame >= mpParam->mEnableFrame) {
        mIsActEnd = true;
        return;
    }
    if (mIsActEnd) {
        return;
    }
    if ((mpParam->mDofFilterFlag & cCamExParam::DOF_NEAR) != 0) {
        mpC->setDOFFilterNear(mpParam->mDOFFilterNear);
    }
    if ((mpParam->mDofFilterFlag & cCamExParam::DOF_NEAR_BLUR_LIMIT) != 0) {
        mpC->setDOFFilterNearBlurLimit(mpParam->mDOFFilterNearBlurLimit);
    }
    if ((mpParam->mDofFilterFlag & cCamExParam::DOF_FAR_BLUR_LIMIT) != 0) {
        mpC->setDOFFilterFarBlurLimit(mpParam->mDOFFilterFarBlurLimit);
    }
    if ((mpParam->mDofFilterFlag & cCamExParam::DOF_FAR) != 0) {
        mpC->setDOFFilterFar(mpParam->mDOFFilterFar);
    }
    if ((mpParam->mDofFilterFlag & cCamExParam::DOF_FOCAL) != 0) {
        mpC->setDOFFilterFocal(mpParam->mDOFFilterFocal);
    }
    if ((mpParam->mDofFilterFlag & cCamExParam::DOF_GRADATE_COLOR) != 0) {
        mpC->setDOFFilterGradateColor(mpParam->mDOFFilterGradateColor);
    }
    if (getType() != nCameraGame::TYPE_SDR) {
        mpC->setRoll(mpParam->mRoll);
        f32 fov = mpParam->mFov;
        fov += mpC->mPhotoAddFov;
        mpC->setFov(fov);
    }
    moveSub(idealCam, idealTar, angX, angY);
    if (mpParam->mIsKeepAngle && getType() != nCameraGame::TYPE_NML && getType() != nCameraGame::TYPE_PHOTO) {
        if (getType() != nCameraGame::TYPE_TPS || mpC->isAngInterEnd()) {
            switch (mpParam->mKeepAngleType) {
            case cCamExParam::KEEP_ANGLE_PL2LOOK:
                if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
                    uCameraBase::calcAngle(angX, angY, MtVector3(sPlayerManager::getInstance()->getMyPlayer()->getWorldMatrix(4).m[3]), idealTar);
                }
                break;
            case cCamExParam::KEEP_ANGLE_PL2POS:
                if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
                    uCameraBase::calcAngle(angX, angY, MtVector3(sPlayerManager::getInstance()->getMyPlayer()->getWorldMatrix(4).m[3]), mpParam->mKeepTargetPos);
                }
                break;
            case cCamExParam::KEEP_ANGLE_NOW_CAM:
            case cCamExParam::KEEP_ANGLE_RESET_X:
                uCameraBase::calcAngle(angX, angY, idealCam, idealTar);
                break;
            }
        }
    }
    MtVector3 cameraUp(MtVector3::AxisY);
    MtVector3 up;
    if (uCameraBase::calcCameraUp(idealCam, idealTar, mpParam->mRoll * 0.0174532942f, up)) {
        cameraUp = up;
    }
    mpC->setCameraUp(cameraUp);
}

f32 uCameraGame::getCameraWorkRate() const {
    if (mpImple != nullptr) {
        if ((mpImple->getParam()->mSysFlag & 2u) != 0) {
            const uCoord* pCoord = mpImple->getCameraTarget();
            if (pCoord != nullptr) {
                return pCoord->getDeltaTime();
            } else {
                return sWorkRate::getInstance()->calc(1u);
            }
        } else {
            return sWorkRate::getInstance()->calc(1u);
        }
    } else {
        return sWorkRate::getInstance()->calc(1u);
    }
}

void cCamImpBase::interporate(MtVector3& cameraPos, MtVector3& targetPos) {
    if (mIsInterporate) {
        mpC->exeInterporate();
    }
    interporateSub(cameraPos, targetPos);
}

__attribute__((weak)) void cCamInterPreset::interporate(MtVector3& cameraPos, MtVector3& targetPos, f32& roll, f32& fov, const MtVector3& playerPos, f32 time) {
    DDON_STUB("cCamInterPreset::interporate")
    /* stub */
}

__attribute__((weak)) void cCamImpBase::adjust(MtVector3& cameraPos, MtVector3& targetPos, MtVector3& idealCam, MtVector3& idealTar) {
    DDON_STUB("cCamImpBase::adjust")
    /* stub */
}

__attribute__((weak)) void uCameraGame::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    DDON_STUB("uCameraGame::applyWorldOffset")
    /* stub */
}

void uCameraGame::kill() {
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    if (((t0 >> 8) & 32u) != 0) {
        cCamExParamNml* t1 = mpParamNml;
        if (t1 == nullptr) {
            uMotionBlurFilter* t3 = mpMotionBlurFilter;
            if (t3 == nullptr) {
                sCamera* t5 = sCamera::getInstance();
                sCamera::VIEWPORT_NO t6 = mViewportNo;
                bool t7 = t5->mThreadSafe;
                bool t8 = cSystem::mJobSafe;
                if (t7 || t8) {
                    int t9 = scePthreadMutexLock(&t5->mCS.mCSection);
                    if (t9 != 0) {
                        abort();
                    }
                    bool t11 = t5->mThreadSafe;
                    t5->mViewport[t6].mpCamera = nullptr;
                    bool t12 = cSystem::mJobSafe;
                    if (t11 || t12) {
                        int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                        if (t13 != 0) {
                            abort();
                        }
                    }
                } else {
                    t5->mViewport[t6].mpCamera = nullptr;
                    bool t12 = cSystem::mJobSafe;
                    if (t7 || t12) {
                        int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                        if (t13 != 0) {
                            abort();
                        }
                    }
                }
            } else {
                t3->kill();
                mpMotionBlurFilter = nullptr;
                sCamera* t5 = sCamera::getInstance();
                sCamera::VIEWPORT_NO t6 = mViewportNo;
                bool t7 = t5->mThreadSafe;
                bool t8 = cSystem::mJobSafe;
                if (t7 || t8) {
                    int t9 = scePthreadMutexLock(&t5->mCS.mCSection);
                    if (t9 != 0) {
                        abort();
                    }
                    bool t11 = t5->mThreadSafe;
                    t5->mViewport[t6].mpCamera = nullptr;
                    bool t12 = cSystem::mJobSafe;
                    if (t11 || t12) {
                        int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                        if (t13 != 0) {
                            abort();
                        }
                    }
                } else {
                    t5->mViewport[t6].mpCamera = nullptr;
                    bool t12 = cSystem::mJobSafe;
                    if (t7 || t12) {
                        int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                        if (t13 != 0) {
                            abort();
                        }
                    }
                }
            }
        } else {
            delete t1;
            mpParamNml = nullptr;
            uMotionBlurFilter* t3 = mpMotionBlurFilter;
            if (t3 == nullptr) {
                sCamera* t5 = sCamera::getInstance();
                sCamera::VIEWPORT_NO t6 = mViewportNo;
                bool t7 = t5->mThreadSafe;
                bool t8 = cSystem::mJobSafe;
                if (t7 || t8) {
                    int t9 = scePthreadMutexLock(&t5->mCS.mCSection);
                    if (t9 != 0) {
                        abort();
                    }
                    bool t11 = t5->mThreadSafe;
                    t5->mViewport[t6].mpCamera = nullptr;
                    bool t12 = cSystem::mJobSafe;
                    if (t11 || t12) {
                        int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                        if (t13 != 0) {
                            abort();
                        }
                    }
                } else {
                    t5->mViewport[t6].mpCamera = nullptr;
                    bool t12 = cSystem::mJobSafe;
                    if (t7 || t12) {
                        int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                        if (t13 != 0) {
                            abort();
                        }
                    }
                }
            } else {
                t3->kill();
                mpMotionBlurFilter = nullptr;
                sCamera* t5 = sCamera::getInstance();
                sCamera::VIEWPORT_NO t6 = mViewportNo;
                bool t7 = t5->mThreadSafe;
                bool t8 = cSystem::mJobSafe;
                if (t7 || t8) {
                    int t9 = scePthreadMutexLock(&t5->mCS.mCSection);
                    if (t9 != 0) {
                        abort();
                    }
                    bool t11 = t5->mThreadSafe;
                    t5->mViewport[t6].mpCamera = nullptr;
                    bool t12 = cSystem::mJobSafe;
                    if (t11 || t12) {
                        int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                        if (t13 != 0) {
                            abort();
                        }
                    }
                } else {
                    t5->mViewport[t6].mpCamera = nullptr;
                    bool t12 = cSystem::mJobSafe;
                    if (t7 || t12) {
                        int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                        if (t13 != 0) {
                            abort();
                        }
                    }
                }
            }
        }
    } else {
        if ((mBeFlag - 1u) > 1u) {
            cCamExParamNml* t1 = mpParamNml;
            if (t1 == nullptr) {
                uMotionBlurFilter* t3 = mpMotionBlurFilter;
                if (t3 == nullptr) {
                    sCamera* t5 = sCamera::getInstance();
                    sCamera::VIEWPORT_NO t6 = mViewportNo;
                    bool t7 = t5->mThreadSafe;
                    bool t8 = cSystem::mJobSafe;
                    if (t7 || t8) {
                        int t9 = scePthreadMutexLock(&t5->mCS.mCSection);
                        if (t9 != 0) {
                            abort();
                        }
                        bool t11 = t5->mThreadSafe;
                        t5->mViewport[t6].mpCamera = nullptr;
                        bool t12 = cSystem::mJobSafe;
                        if (t11 || t12) {
                            int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                            if (t13 != 0) {
                                abort();
                            }
                        }
                    } else {
                        t5->mViewport[t6].mpCamera = nullptr;
                        bool t12 = cSystem::mJobSafe;
                        if (t7 || t12) {
                            int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                            if (t13 != 0) {
                                abort();
                            }
                        }
                    }
                } else {
                    t3->kill();
                    mpMotionBlurFilter = nullptr;
                    sCamera* t5 = sCamera::getInstance();
                    sCamera::VIEWPORT_NO t6 = mViewportNo;
                    bool t7 = t5->mThreadSafe;
                    bool t8 = cSystem::mJobSafe;
                    if (t7 || t8) {
                        int t9 = scePthreadMutexLock(&t5->mCS.mCSection);
                        if (t9 != 0) {
                            abort();
                        }
                        bool t11 = t5->mThreadSafe;
                        t5->mViewport[t6].mpCamera = nullptr;
                        bool t12 = cSystem::mJobSafe;
                        if (t11 || t12) {
                            int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                            if (t13 != 0) {
                                abort();
                            }
                        }
                    } else {
                        t5->mViewport[t6].mpCamera = nullptr;
                        bool t12 = cSystem::mJobSafe;
                        if (t7 || t12) {
                            int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                            if (t13 != 0) {
                                abort();
                            }
                        }
                    }
                }
            } else {
                delete t1;
                mpParamNml = nullptr;
                uMotionBlurFilter* t3 = mpMotionBlurFilter;
                if (t3 == nullptr) {
                    sCamera* t5 = sCamera::getInstance();
                    sCamera::VIEWPORT_NO t6 = mViewportNo;
                    bool t7 = t5->mThreadSafe;
                    bool t8 = cSystem::mJobSafe;
                    if (t7 || t8) {
                        int t9 = scePthreadMutexLock(&t5->mCS.mCSection);
                        if (t9 != 0) {
                            abort();
                        }
                        bool t11 = t5->mThreadSafe;
                        t5->mViewport[t6].mpCamera = nullptr;
                        bool t12 = cSystem::mJobSafe;
                        if (t11 || t12) {
                            int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                            if (t13 != 0) {
                                abort();
                            }
                        }
                    } else {
                        t5->mViewport[t6].mpCamera = nullptr;
                        bool t12 = cSystem::mJobSafe;
                        if (t7 || t12) {
                            int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                            if (t13 != 0) {
                                abort();
                            }
                        }
                    }
                } else {
                    t3->kill();
                    mpMotionBlurFilter = nullptr;
                    sCamera* t5 = sCamera::getInstance();
                    sCamera::VIEWPORT_NO t6 = mViewportNo;
                    bool t7 = t5->mThreadSafe;
                    bool t8 = cSystem::mJobSafe;
                    if (t7 || t8) {
                        int t9 = scePthreadMutexLock(&t5->mCS.mCSection);
                        if (t9 != 0) {
                            abort();
                        }
                        bool t11 = t5->mThreadSafe;
                        t5->mViewport[t6].mpCamera = nullptr;
                        bool t12 = cSystem::mJobSafe;
                        if (t11 || t12) {
                            int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                            if (t13 != 0) {
                                abort();
                            }
                        }
                    } else {
                        t5->mViewport[t6].mpCamera = nullptr;
                        bool t12 = cSystem::mJobSafe;
                        if (t7 || t12) {
                            int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                            if (t13 != 0) {
                                abort();
                            }
                        }
                    }
                }
            }
        } else {
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = (t0 & 0xFFFFFFF8u) | 3u;
            cCamExParamNml* t1 = mpParamNml;
            if (t1 == nullptr) {
                uMotionBlurFilter* t3 = mpMotionBlurFilter;
                if (t3 == nullptr) {
                    sCamera* t5 = sCamera::getInstance();
                    sCamera::VIEWPORT_NO t6 = mViewportNo;
                    bool t7 = t5->mThreadSafe;
                    bool t8 = cSystem::mJobSafe;
                    if (t7 || t8) {
                        int t9 = scePthreadMutexLock(&t5->mCS.mCSection);
                        if (t9 != 0) {
                            abort();
                        }
                        bool t11 = t5->mThreadSafe;
                        t5->mViewport[t6].mpCamera = nullptr;
                        bool t12 = cSystem::mJobSafe;
                        if (t11 || t12) {
                            int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                            if (t13 != 0) {
                                abort();
                            }
                        }
                    } else {
                        t5->mViewport[t6].mpCamera = nullptr;
                        bool t12 = cSystem::mJobSafe;
                        if (t7 || t12) {
                            int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                            if (t13 != 0) {
                                abort();
                            }
                        }
                    }
                } else {
                    t3->kill();
                    mpMotionBlurFilter = nullptr;
                    sCamera* t5 = sCamera::getInstance();
                    sCamera::VIEWPORT_NO t6 = mViewportNo;
                    bool t7 = t5->mThreadSafe;
                    bool t8 = cSystem::mJobSafe;
                    if (t7 || t8) {
                        int t9 = scePthreadMutexLock(&t5->mCS.mCSection);
                        if (t9 != 0) {
                            abort();
                        }
                        bool t11 = t5->mThreadSafe;
                        t5->mViewport[t6].mpCamera = nullptr;
                        bool t12 = cSystem::mJobSafe;
                        if (t11 || t12) {
                            int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                            if (t13 != 0) {
                                abort();
                            }
                        }
                    } else {
                        t5->mViewport[t6].mpCamera = nullptr;
                        bool t12 = cSystem::mJobSafe;
                        if (t7 || t12) {
                            int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                            if (t13 != 0) {
                                abort();
                            }
                        }
                    }
                }
            } else {
                delete t1;
                mpParamNml = nullptr;
                uMotionBlurFilter* t3 = mpMotionBlurFilter;
                if (t3 == nullptr) {
                    sCamera* t5 = sCamera::getInstance();
                    sCamera::VIEWPORT_NO t6 = mViewportNo;
                    bool t7 = t5->mThreadSafe;
                    bool t8 = cSystem::mJobSafe;
                    if (t7 || t8) {
                        int t9 = scePthreadMutexLock(&t5->mCS.mCSection);
                        if (t9 != 0) {
                            abort();
                        }
                        bool t11 = t5->mThreadSafe;
                        t5->mViewport[t6].mpCamera = nullptr;
                        bool t12 = cSystem::mJobSafe;
                        if (t11 || t12) {
                            int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                            if (t13 != 0) {
                                abort();
                            }
                        }
                    } else {
                        t5->mViewport[t6].mpCamera = nullptr;
                        bool t12 = cSystem::mJobSafe;
                        if (t7 || t12) {
                            int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                            if (t13 != 0) {
                                abort();
                            }
                        }
                    }
                } else {
                    t3->kill();
                    mpMotionBlurFilter = nullptr;
                    sCamera* t5 = sCamera::getInstance();
                    sCamera::VIEWPORT_NO t6 = mViewportNo;
                    bool t7 = t5->mThreadSafe;
                    bool t8 = cSystem::mJobSafe;
                    if (t7 || t8) {
                        int t9 = scePthreadMutexLock(&t5->mCS.mCSection);
                        if (t9 != 0) {
                            abort();
                        }
                        bool t11 = t5->mThreadSafe;
                        t5->mViewport[t6].mpCamera = nullptr;
                        bool t12 = cSystem::mJobSafe;
                        if (t11 || t12) {
                            int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                            if (t13 != 0) {
                                abort();
                            }
                        }
                    } else {
                        t5->mViewport[t6].mpCamera = nullptr;
                        bool t12 = cSystem::mJobSafe;
                        if (t7 || t12) {
                            int t13 = scePthreadMutexUnlock(&t5->mCS.mCSection);
                            if (t13 != 0) {
                                abort();
                            }
                        }
                    }
                }
            }
        }
    }
}

void uCameraGame::killMotionBlurFilter() {
    if (mpMotionBlurFilter == nullptr) {
        return;
    }
    mpMotionBlurFilter->kill();
    mpMotionBlurFilter = nullptr;
}

void uCameraGame::addPhotoFov(f32 fov) {
    mPhotoAddFov = mPhotoAddFov + fov;
    if (-38.0f > mPhotoAddFov) {
        mPhotoAddFov = -38.0f;
    } else {
        if (mPhotoAddFov > 20.0f) {
            mPhotoAddFov = 20.0f;
        }
    }
}

void cCamInterPreset::initialize(const MtVector3& cameraPos, const MtVector3& targetPos, f32 roll, f32 fov, const MtVector3& playerPos, const MtHermiteCurve& curve, f32 time, cCamInterPreset::INTER_TYPE type, cCamInterPreset::FRAME_TYPE fType) {
    mFType = fType;
    mInitializeCnt = 0;
    mTimer = 0.0f;
    mTimeMax = time;
    mInterCurve = curve;
    mInterType = type;
    mInitRoll = roll;
    mInitFov = fov;
    mInitDist = (cameraPos - targetPos).length();
    mInitCameraPos = cameraPos;
    mInitTargetPos = targetPos;
    if (type == INTER_TYPE_PL_LINER || type == INTER_TYPE_PL_ROTATE) {
        MtVector3 tar = targetPos - playerPos;
        mInitTargetOffset = tar;
        if (type == INTER_TYPE_PL_ROTATE) {
            f32 angX, angY;
            uCameraBase::calcAngle(angX, angY, cameraPos, targetPos);
            mInitAngX = angX;
            mInitAngY = angY;
        }
    } else {
        f32 angX, angY;
        uCameraBase::calcAngle(angX, angY, cameraPos, targetPos);
        mInitAngX = angX;
        mInitAngY = angY;
    }
}

bool uCameraGame::isAnmEnd() const {
    return mpImple->isAnmEnd();
}

s32 uCameraGame::getCut() const {
    if (mpImple != nullptr) {
        return mpImple->getCut();
    } else {
        return 0;
    }
}

void uCameraGame::camCtrl(bool isRStick) {
    if (sInputManager::getInstance()->getInputMode() != 1) {
        if (isRStick) {
            mCtrlXValue = static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getAnlgInfoRy();
            mCtrlYValue = static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getAnlgInfoRx();
        } else {
            mCtrlXValue = static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getAnlgInfoLy();
            mCtrlYValue = static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getAnlgInfoLx();
        }
    } else {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableMenuUI() && (!static_cast<sCameraExt*>(sCamera::getInstance())->isPhotoMode() || static_cast<sCameraExt*>(sCamera::getInstance())->isPhotoModeException())) {
            mCtrlXValue = 0.0f;
            mCtrlYValue = 0.0f;
        } else {
            mCtrlXValue = 0.0f;
            mCtrlYValue = 0.0f;
            s32 axis_x = 0;
            s32 axis_y = 0;
            if (!sInputManager::getInstance()->isDisableInputGame() && !sInputManager::getInstance()->isDisableInputGameByPauseMenu()) {
                axis_x = sMouse::getInstance()->getAxisX(static_cast<sMouseExt*>(sMouse::getInstance())->getCurrentType());
                axis_y = sMouse::getInstance()->getAxisY(static_cast<sMouseExt*>(sMouse::getInstance())->getCurrentType());
            }
            uGUIGaugeSorcery* pGaugeSorcery = static_cast<sGUIExt*>(sGUI::getInstance())->getGaugeSorcery();
            if (pGaugeSorcery != nullptr && pGaugeSorcery->getGaugeMouseInputMode()) {
                axis_x = 0;
                axis_y = 0;
            }
            uGUIGaugeArtsV01_03* pGaugeArtsV01_03 = static_cast<sGUIExt*>(sGUI::getInstance())->getGaugeArtsV01_03();
            if (pGaugeArtsV01_03 != nullptr && pGaugeArtsV01_03->getGaugeMouseInputMode()) {
                axis_x = 0;
                axis_y = 0;
            }
            uGUIGaugeArts* pGaugeArts = static_cast<sGUIExt*>(sGUI::getInstance())->getGaugeArts();
            if (pGaugeArts != nullptr && pGaugeArts->getGaugeMouseInputMode()) {
                axis_x = 0;
                axis_y = 0;
            }
            mCtrlXValue = -axis_y;
            mCtrlYValue = axis_x;
            f32 rate = mRotSpeed / 5.12f;
            mCtrlXValue *= rate;
            mCtrlYValue *= rate;
        }
    }
    if (sInputManager::getInstance()->getInputMode() == 1) {
        mIsCtrlX = nCameraGame::addAnlgAngleMouse(mAngX, mCtrlXValue, mIsRevX);
        mIsCtrlY = nCameraGame::addAnlgAngleMouse(mAngY, mCtrlYValue, !mIsRevY);
    } else {
        mIsCtrlX = nCameraGame::addAnlgAngleHermite(mAngX, mCtrlXValue, mRotSpeed * mRotSpeedSclX, mIsRevX, sWorkRate::getInstance()->calc(1), mpImple->getParam()->mCtrlCurve);
        mIsCtrlY = nCameraGame::addAnlgAngleHermite(mAngY, mCtrlYValue, mRotSpeed * mRotSpeedSclY, !mIsRevY, sWorkRate::getInstance()->calc(1), mpImple->getParam()->mCtrlCurve);
    }
}

void uCameraGame::initInterParam(f32 camSpring, f32 tarSpring) {
    f32 angX, angY;
    uCameraBase::calcAngle(angX, angY, mCameraPos, mTargetPos);
    mInterCamAng.initialize(MtVector3(angX, angY, 0.0f), MtVector3::Zero, camSpring);
    mInterCamDist.initialize((mCameraPos - mTargetPos).length(), 0.0f, camSpring);
    mInterRange.initialize(mTargetPos, MtVector3::Zero, tarSpring);
}

void uCameraGame::initInterSpring(f32 camSpring, f32 tarSpring) {
    mInterCamAng.mSpring = camSpring;
    mInterCamDist.mSpring = camSpring;
    mInterRange.mSpring = tarSpring;
}

void uCameraGame::exeInterporate() {
    auto calcCameraPos = [](MtVector3& out, const MtVector3& center, f32 angX, f32 angY, f32 dist) {
        MtMatrix mat;
        mat.setRotateX(angX);
        mat.mulRotateY(angY);
        mat.m[2].setLength(dist);
        out = center + mat.m[2];
    };
    if (mInvalidPresetInter && mInterPreset.isEnd()) {
        mInvalidPresetInter = false;
    }
    if (!mInvalidPresetInter && mInterRange.mSpring < 1.0f && sInputManager::getInstance()->getInputMode() == 0) {
        mTargetPos = mInterRange.interporateTransform(mIdealPosTar, getViewMat(), mpImple->mpParam->mMargin, sWorkRate::getInstance()->calc(1));
    } else {
        mTargetPos = mIdealPosTar;
        mInterRange.setNow(mIdealPosTar);
    }
    MtVector3 ang3;
    calcAngle(ang3.x, ang3.y, mIdealPosCam, mIdealPosTar);
    ang3.z = 0.0f;
    if (mInterCamAng.mSpring < 1.0f && sInputManager::getInstance()->getInputMode() == 0) {
        ang3 = mInterCamAng.interporate(MtVector3(ang3.x, ang3.y, 0.0f), sWorkRate::getInstance()->calc(1));
    } else {
        mInterCamAng.setNow(ang3);
    }
    calcCameraPos(mCameraPos, mTargetPos, ang3.x, ang3.y, (mIdealPosCam - mIdealPosTar).length());
}

void uCameraGame::behindPlayer(f32& angX, f32& angY) {
    if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
        f32 ang = 0.0f;
        MtVector3 vec = (mTargetPos - mCameraPos).normalize();
        ang = vec.innerProduct(MtVector3(sPlayerManager::getInstance()->getMyPlayer()->getWorldMatrix(-1).m[2]));
        ang = (1.1f - ang) * 20.0f;
        mInterAng.initializeTime(MtVector3(mAngX, mAngY, 0.0f), MtVector3::Zero, 0.25f, ang, 0.01f);
        angY = nDDOMath::clampRadian(sPlayerManager::getInstance()->getMyPlayer()->getAngle().y + 3.14159274f);
        angX = -0.13089971f;
    }
}

void uCameraGame::lookTarget(f32& angX, f32& angY) {
    if (uPlayer* pPlayer = sPlayerManager::getInstance()->getMyPlayer()) {
        f32 ang = 0.0f;
        MtVector3 vec = (mTargetPos - mCameraPos).normalize();
        ang = vec.innerProduct(pPlayer->getWorldMatrix(-1).m[2]);
        ang = (1.1f - ang) * 20.0f;
        mInterAng.initializeTime(MtVector3(mAngX, mAngY, 0.0f), MtVector3::Zero, 0.25f, ang, 0.01f);
        uCameraBase::calcAngle(angX, angY, mTargetPos, mpCameraReqOwner->getPos());
        angY = nDDOMath::clampRadian(angY);
        angX = -0.13089971244335175f;
    }
}

bool uCameraGame::isStageCamera(u32 no) const {
    aStage* pStage = static_cast<sAreaExt*>(sArea::getInstance())->getCurrentStage();
    if (pStage != nullptr) {
        const cCamExParam* t0 = pStage->getCameraParamFld(no);
        if (mpImple->mpParam != t0) {
            const cCamExParam* t1 = pStage->getCameraParamEvt(no);
            if (mpImple->mpParam != t1) {
                return false;
            } else {
                return true;
            }
        } else {
            return true;
        }
    } else {
        return false;
    }
}

bool uCameraGame::isEventCamera(u32 no) const {
    if (sEventManager::getInstance() != nullptr) {
        const cCamExParam* t0 = sEventManager::getInstance()->getEventCameraParam(no);
        if (mpImple->mpParam != t0) {
            return false;
        } else {
            return true;
        }
    } else {
        return false;
    }
}

void uCameraGame::dodgeScroll() {
}

const uCoord* cCamImpBase::getCameraTarget() const {
    const uCoord* pTarget = nullptr;
    switch (mpParam->mCameraTarget) {
    case nCameraGame::TARGET_TYPE_REQ_OWNER:
        if (mpC != nullptr) {
            pTarget = mpC->getCameraReqOwner();
        }
        break;
    case nCameraGame::TARGET_TYPE_SET_OM:
    {
        u32 uniqueId = nLayout::createUniqueID(nLayout::U_OM, mpParam->mGroup, mpParam->mId, sGame::getInstance()->getStageNo());
        pTarget = sOmManager::getInstance()->getLayoutUnit(uniqueId);
        break;
    }
    case nCameraGame::TARGET_TYPE_SET_EM:
    {
        nLayout::stLayoutID layoutID(sGame::getInstance()->getStageNo(), mpParam->mGroup);
        pTarget = sEnemyManager::getInstance()->getLayoutUnit(layoutID, mpParam->mId);
        break;
    }
    case nCameraGame::TARGET_TYPE_SET_NPC:
    {
        nLayout::stLayoutID layoutID(sGame::getInstance()->getStageNo(), mpParam->mGroup);
        pTarget = sNpcManager::getInstance()->getLayoutUnit(layoutID, mpParam->mId);
        break;
    }
    case nCameraGame::TARGET_TYPE_TEMP_A:
        if (mpC != nullptr) {
            const nCameraGame::cTemplateParam* pTempParam = mpC->getTemplateParam();
            if (pTempParam != nullptr) {
                pTarget = pTempParam->getTempTargetA();
            }
        }
        break;
    case nCameraGame::TARGET_TYPE_TEMP_B:
        if (mpC != nullptr) {
            const nCameraGame::cTemplateParam* pTempParam = mpC->getTemplateParam();
            if (pTempParam != nullptr) {
                pTarget = pTempParam->getTempTargetB();
            }
        }
        break;
    case nCameraGame::TARGET_TYPE_WORLD:
        break;
    default:
        pTarget = sPlayerManager::getInstance()->getMyPlayer();
        break;
    }
    return pTarget;
}

bool uCameraGame::requestExCamera(const cCamExParam* pParam, const uDDOModel* pResourceOwner, const uDDOModel* pOwner, bool isForceSet) {
    if (pResourceOwner != nullptr) {
        if (pResourceOwner->isEnable()) {
            if (pOwner != nullptr) {
                if (pOwner->isEnable()) {
                    if (!isForceSet && !canChangeExCamera(pParam, pOwner)) {
                        return false;
                    }
                    mpRequestParam = pParam;
                    mpRequestOwner = pOwner;
                    mpRequestResourceOwner = pResourceOwner;
                    return true;
                } else {
                    return false;
                }
            } else {
                if (!isForceSet && !canChangeExCamera(pParam, pOwner)) {
                    return false;
                }
                mpRequestParam = pParam;
                mpRequestOwner = pOwner;
                mpRequestResourceOwner = pResourceOwner;
                return true;
            }
        } else {
            return false;
        }
    } else {
        if (pOwner != nullptr) {
            if (pOwner->isEnable()) {
                if (!isForceSet && !canChangeExCamera(pParam, pOwner)) {
                    return false;
                }
                mpRequestParam = pParam;
                mpRequestOwner = pOwner;
                mpRequestResourceOwner = pResourceOwner;
                return true;
            } else {
                return false;
            }
        } else {
            if (!isForceSet && !canChangeExCamera(pParam, pOwner)) {
                return false;
            }
            mpRequestParam = pParam;
            mpRequestOwner = pOwner;
            mpRequestResourceOwner = pResourceOwner;
            return true;
        }
    }
}

bool uCameraGame::canChangeExCamera(const cCamExParam* pParam, const uDDOModel* pOwner) const {
    if (pParam == nullptr) {
        return false;
    }
    if (mpImple == nullptr) {
        return false;
    }
    if (mpImple->mpParam != pParam) {
        if (pParam->mRequestGroup >= 0 && pParam->mRequestGroup < REQ_HISTORY_NO_GROUP) {
            if (mReqHistory[pParam->mRequestGroup].thisid != 0) {
                return false;
            }
        }
        for (u32 i = 0; i < REQ_HISTORY_NUM; i++) {
            if (mReqHistory[i].thisid == reinterpret_cast<uintptr>(pParam)) {
                return false;
            }
        }
    }
    const uBaseModel* pTarget = nullptr;
    if (pParam->mCameraTarget == nCameraGame::TARGET_TYPE_REQ_OWNER) {
        pTarget = pOwner;
    } else {
        pTarget = cCamImpBase::getCameraTarget(this, pParam, pParam->mCameraTarget, pParam->mGroup, pParam->mId);
    }
    if (pParam->mCameraTarget != nCameraGame::TARGET_TYPE_WORLD && pTarget == nullptr) {
        return false;
    }
    const uBaseModel* pLockTarget = nullptr;
    if (pParam->mType == nCameraGame::TYPE_LOCK) {
        const cCamExParamLock* pParamLock = static_cast<const cCamExParamLock*>(pParam);
        if (pParamLock->mTargetType == nCameraGame::TARGET_TYPE_REQ_OWNER) {
            pLockTarget = pOwner;
        } else {
            pLockTarget = cCamImpBase::getCameraTarget(this, pParam, pParamLock->mTargetType, pParamLock->mTargetGroup, pParamLock->mTargetId);
        }
        if (pParamLock->mTargetType != nCameraGame::TARGET_TYPE_WORLD && pLockTarget == nullptr) {
            return false;
        }
    }
    if (mpRequestParam != nullptr) {
        if (pParam->mPriority <= mpRequestParam->mPriority) {
            return false;
        }
    }
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl != nullptr) {
        if (pParam->mConditionFlag & 1) {
            if (pTarget == nullptr) {
                return false;
            }
            if (pParam->mConditionPlDist * pParam->mConditionPlDist < (pPl->getWorldPos() - pTarget->getWorldPos()).lengthSq()) {
                return false;
            }
        }
        if (pParam->mConditionFlag & 2) {
            if (pOwner == nullptr) {
                return false;
            }
            sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
            param.setCollisionTarget(1, sCollisionExt::SCR_TARGET_FILTER_CAMERA, 1, true);
            MtLineSegment sg;
            if (pParam->mType == nCameraGame::TYPE_LOCK && pLockTarget != nullptr) {
                sg.p0 = pLockTarget->getWorldPos();
            } else {
                sg.p0 = pTarget->getWorldPos();
            }
            sg.p1 = pPl->getWorldPos();
            sg.p0.y += 100.0f;
            sg.p1.y += 100.0f;
            if (sCollision::getInstance()->isIntersect(sg, param)) {
                return false;
            }
        }
    }
    if (pParam->mConditionFlag & 4) {
        if (pTarget == nullptr) {
            return false;
        }
        if (pParam->mConditionCamDist * pParam->mConditionCamDist < (mCameraPos - pTarget->getWorldPos()).lengthSq()) {
            return false;
        }
    }
    if (pParam->mConditionFlag & 8) {
        if (pTarget == nullptr) {
            return false;
        }
        sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
        param.setCollisionTarget(1, sCollisionExt::SCR_TARGET_FILTER_CAMERA, 1, true);
        MtLineSegment sg;
        if (pParam->mType == nCameraGame::TYPE_LOCK && pLockTarget != nullptr) {
            sg.p0 = pLockTarget->getWorldPos();
        } else {
            sg.p0 = pTarget->getWorldPos();
        }
        sg.p1 = mCameraPos;
        sg.p0.y += 100.0f;
        if (sCollision::getInstance()->isIntersect(sg, param)) {
            return false;
        }
    }
    return true;
}

const uBaseModel* cCamImpBase::getCameraTarget(const uCameraGame* pCam, const cCamExParam* pParam, nCameraGame::TARGET_TYPE type, u32 group, u32 id) {
    const uBaseModel* pTarget;
    switch (type) {
    case nCameraGame::TARGET_TYPE_REQ_OWNER:
        pTarget = pCam->getCameraReqOwner();
        break;
    case nCameraGame::TARGET_TYPE_SET_OM: {
        u32 uniqueId = nLayout::createUniqueID(nLayout::U_OM, group, id, sGame::getInstance()->getStageNo());
        pTarget = sOmManager::getInstance()->getLayoutUnit(uniqueId);
        break;
    }
    case nCameraGame::TARGET_TYPE_SET_EM: {
        nLayout::stLayoutID layoutID(sGame::getInstance()->getStageNo(), group);
        pTarget = sEnemyManager::getInstance()->getLayoutUnit(layoutID, id);
        break;
    }
    case nCameraGame::TARGET_TYPE_SET_NPC: {
        nLayout::stLayoutID layoutID(sGame::getInstance()->getStageNo(), group);
        pTarget = sNpcManager::getInstance()->getLayoutUnit(layoutID, id);
        break;
    }
    default:
        pTarget = sPlayerManager::getInstance()->getMyPlayer();
        break;
    }
    return pTarget;
}

void uCameraGame::setDOFFilterNear(f32 val) {
    if (mpDOFFilter == nullptr) {
        return;
    }
    if (mpDOFFilter->isEnable()) {
        mpDOFFilter->setNear(val);
    }
}

void uCameraGame::setDOFFilterNearBlurLimit(f32 nearBlurLimit) {
    if (mpDOFFilter == nullptr) {
        return;
    }
    if (mpDOFFilter->isEnable()) {
        mpDOFFilter->mNearBlurLimit = nearBlurLimit;
    }
}

void uCameraGame::setDOFFilterFarBlurLimit(f32 farBlurLimit) {
    if (mpDOFFilter == nullptr) {
        return;
    }
    if (mpDOFFilter->isEnable()) {
        mpDOFFilter->mFarBlurLimit = farBlurLimit;
    }
}

void uCameraGame::setDOFFilterFar(f32 val) {
    if (mpDOFFilter == nullptr) {
        return;
    }
    if (mpDOFFilter->isEnable()) {
        mpDOFFilter->setFar(val);
    }
}

void uCameraGame::setDOFFilterFocal(f32 focal) {
    if (mpDOFFilter == nullptr) {
        return;
    }
    if (mpDOFFilter->isEnable()) {
        mpDOFFilter->setFocal(focal);
    }
}

void uCameraGame::createMotionBlurFilter() {
    if (mpMotionBlurFilter == nullptr) {
        mpMotionBlurFilter = new (16) uMotionBlurFilter;
        if (mpMotionBlurFilter != nullptr) {
            sUnit::getInstance()->addBottom(LINE_3, mpMotionBlurFilter, sUnitExt::GPT_FILTER);
        }
    }
}

nCameraGame::CAMERA_TYPE uCameraGame::getCamType() const {
    return mpImple->getType();
}

nCameraGame::TARGET_TYPE uCameraGame::getCameraTargetType() const {
    return mpImple->getParam()->mCameraTarget;
}

MtVector3 uCameraGame::getPushVec() const {
    return mPushVecInter.mNow;
}

MtObject* cCamImpBase::MyDTI::newInstance() const {
    return nullptr;
}

cCamImpBase::cCamImpBase() {
    mIsInterporate = false;
    mIsActEnd = false;
    mIsFinal = false;
    mpOwner = nullptr;
    mpC = nullptr;
    mIsEndWithAnm = true;
    mpParam = nullptr;
    mIsFinalEnd = false;
    mCameraFrame = 0.0f;
    mIsWallAdjust = false;
    mAdjustCnt = 0;
    mPriority = 1;
    mEndInterFrame = 0.0f;
    mEndInterType = cCamInterPreset::INTER_TYPE_PL_LINER;
    mEndFrameType = cCamInterPreset::FRAME_NORMAL;
    mQuakeNo = -1;
    mSysFlag = 0;
    mDofFilterFlag = 0;
    mScrAdjustType = 0;
    mScrAdjustFlag = 255;
    mScrAdjustHeight = 0.0f;
    mIsKeepAngle = true;
    mKeepAngleType = 0;
    mCameraTarget = nCameraGame::TARGET_TYPE_PLAYER;
    mCut = 0;
}

cCamImpBase::~cCamImpBase() {
}

void cCamImpBase::createProperty(MtPropertyList& s) {
    s << MtProperty(this, "mpParam", reinterpret_cast<MtObject**>(const_cast<cCamExParam**>(&mpParam)), 0u, 0u);
    s << MtProperty(this, "mIsInterporate", &mIsInterporate, 0u, 0u);
}

MtVector3 cCamImpBase::getCameraTargetPos() const {
    const uCoord* pTarget = this->getCameraTarget();
    if (pTarget != nullptr) {
        if (this->mpParam->mTargetJoint != -1) {
            return MtVector3(pTarget->getWorldMatrix(this->mpParam->mTargetJoint).m[3]);
        }
        return pTarget->getWorldPos();
    }
    return MtVector3(MtVector3::Zero);
}

void cCamImpBase::calcTargetPos(uCameraGame* pCam, nCameraGame::TARGET_TYPE targetType, MtVector3& pos, const MtVector3& ofs, s32 joint, u32 group, u32 id, u32 sysFlag) {
    switch (targetType) {
    case nCameraGame::TARGET_TYPE_REQ_OWNER:
        if (pCam->getCameraReqOwner() != nullptr) {
            uDDOModel* pTarget = const_cast<uDDOModel*>(pCam->getCameraReqOwner());
                        if ((sysFlag & 4) != 0) {
                pos = MtVector3(pTarget->getWorldMatrix(joint).m[3]) + ofs;
            } else {
                MtVector3 t0;
                if ((sysFlag & 0x80) != 0) {
                    t0 = ofs.transformNormal(pTarget->getWorldMatrix(joint));
                } else {
                    t0 = ofs.transformNormal(pTarget->getWorldMatrix(-1));
                }
                pos = t0;
                pos += MtVector3(pTarget->getWorldMatrix(joint).m[3]);
            }
        }
        break;
    case nCameraGame::TARGET_TYPE_SET_OM: {
        u32 uniqueId = nLayout::createUniqueID(nLayout::U_OM, group, id, sGame::getInstance()->getStageNo());
        uBaseModel* pTarget = sOmManager::getInstance()->getLayoutUnit(uniqueId);
        if (pTarget != nullptr) {
            if ((sysFlag & 4) != 0) {
                pos = MtVector3(pTarget->getWorldMatrix(joint).m[3]) + ofs;
            } else {
                pos = ofs.transform(pTarget->getWorldMatrix(0));
            }
        }
        break;
    }
    case nCameraGame::TARGET_TYPE_SET_EM: {
        nLayout::stLayoutID layoutID(sGame::getInstance()->getStageNo(), group);
        uBaseModel* pTarget = sEnemyManager::getInstance()->getLayoutUnit(layoutID, id);
        if (pTarget != nullptr) {
            if ((sysFlag & 4) != 0) {
                pos = MtVector3(pTarget->getWorldMatrix(joint).m[3]) + ofs;
            } else {
                pos = ofs.transform(pTarget->getWorldMatrix(0));
            }
        }
        break;
    }
    case nCameraGame::TARGET_TYPE_SET_NPC: {
        nLayout::stLayoutID layoutID(sGame::getInstance()->getStageNo(), group);
        uBaseModel* pTarget = sNpcManager::getInstance()->getLayoutUnit(layoutID, id);
        if (pTarget != nullptr) {
            pos = MtVector3(pTarget->getWorldMatrix(joint).m[3]) + ofs;
        }
        break;
    }
    case nCameraGame::TARGET_TYPE_WORLD:
        pos = ofs;
        break;
    default:
        if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
            pos = sPlayerManager::getInstance()->getMyPlayer()->getWorldPos();
        } else {
            pos = MtVector3::Zero;
        }
        break;
    }
}

f32 cCamImpBase::adjustAddPlayerHeight(f32 addHeight) {
    if (0.0f > addHeight) {
        return 0.4f * addHeight;
    } else {
        return 0.8f * addHeight;
    }
}

f32 cCamImpBase::adjustAddPlayerDistance(f32 addHeight) {
    if (0.0f > addHeight) {
        return 0.8f * addHeight;
    } else {
        return 1.2f * addHeight;
    }
}

void cCamImpBase::setEndInterporate(const cCamExParam* pParam) {
    mEndInterCurve = pParam->mEndInterCurve;
    mEndInterFrame = pParam->mEndInterFrame;
    mEndInterType = pParam->mEndInterType;
    mEndFrameType = pParam->mEndFrameType;
}

void cCamImpBase::cameraCtrl(bool isRStick) {
    if ((mpParam->mCtrlOption & 1u) != 0) {
        return;
    }
    if (static_cast<sCameraExt*>(sCamera::getInstance())->mGcf.check(3)) {
        return;
    }
    mpC->camCtrl(isRStick);
}

bool cCamImpBase::checkCameraReset() const {
    bool isReset = false;
    
    if (sInputManager::getInstance()->getInputMode() != 1) {
        if (static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getBtnInfoTrg() & 4u) {
            if (!static_cast<sGUIExt*>(sGUI::getInstance())->mGUITmpFlag.check(1)
                && !static_cast<sCameraExt*>(sCamera::getInstance())->mGcf.check(3)) {
                isReset = true;
            }
        }
    } else {
        if (sInputManager::getInstance()->getCustomKeyTrigger(nKeyCustom::KEY_CUSTOM_CAMERA_RESET, 0)) {
            if (!static_cast<sGUIExt*>(sGUI::getInstance())->mGUITmpFlag.check(1)) {
                isReset = !static_cast<sCameraExt*>(sCamera::getInstance())->mGcf.check(3)
                    && !static_cast<sGUIExt*>(sGUI::getInstance())->mIsEnableMenuUI;
            }
        }
    }
    
    return isReset;
}

MtObject* cCamImpSdr::MyDTI::newInstance() const {
    return new (16u) cCamImpSdr;
}

cCamImpSdr::~cCamImpSdr() {
    if (mpImple == nullptr) {
        return;
    }
    delete mpImple;
    mpImple = nullptr;
}

void cCamImpSdr::createProperty(MtPropertyList& s) {
}

void cCamImpSdr::initSub(MtVector3& cameraPos, MtVector3& targetPos, f32& angX, f32& angY) {
    mpParamSdr = static_cast<const cCamExParamSdr*>(getParam());
    mIndex = 0;
    mExtendFrame = 0.0f;
    mFrame = 0.0f;
    mpImple = nullptr;
    if (mpParamSdr->getSdrParamNum() != 0) {
        const cCamExParam* param = getExParam(0);
        if (param != nullptr) {
            mpImple = param->createCamImpInstance(mpC);
            mpImple->init(mpOwner, cameraPos, targetPos, angX, angY, true);
            mpImple->setEndInterporate(mpParamSdr);
            moveSub(cameraPos, targetPos, angX, angY);
            return;
        }
    }
    mIsActEnd = true;
}

void cCamImpSdr::ctrlSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
    if (mIsFinal) {
        return;
    }
    if (mpImple == nullptr) {
        return;
    }
    const cCamExParamSdr::cSdrParam* pSdrParam = mpParamSdr->getSdrParam(mIndex);
    if (mpImple->isAnmEnd()) {
        if (mpParamSdr->getSdrParamNum() <= mIndex + 1) {
            mIsFinal = true;
            return;
        }
    }
    bool isEnd = false;
    if ((pSdrParam->mChFlag & cCamExParamSdr::cSdrParam::CH_ANIM_END) && mpImple->isActEnd()) {
        if (!static_cast<sCameraExt*>(sCamera::getInstance())->gcfCk(sCameraExt::GCF_PAUSE)) {
            mExtendFrame += sWorkRate::getInstance()->calc(1);
        }
        if (mExtendFrame >= static_cast<sCameraExt*>(sCamera::getInstance())->getExtendAnimationTime()) {
            isEnd = true;
        }
    }
    if (pSdrParam->mChFlag & cCamExParamSdr::cSdrParam::CH_TIME) {
        if (mFrame >= pSdrParam->mFrame + static_cast<sCameraExt*>(sCamera::getInstance())->getExtendAnimationTime()) {
            isEnd = true;
        }
    }
    if ((pSdrParam->mChFlag & cCamExParamSdr::cSdrParam::CH_NEXT) && static_cast<sCameraExt*>(sCamera::getInstance())->gcfCk(sCameraExt::GCF_NEXT)) {
        static_cast<sCameraExt*>(sCamera::getInstance())->gcfOff(sCameraExt::GCF_NEXT);
        isEnd = true;
    }
    if (isEnd) {
    mIndex++;
    if (mIndex < mpParamSdr->getSdrParamNum()) {
        mpImple->final(true);
        if (mpImple != nullptr) {
            delete mpImple;
            mpImple = nullptr;
        }
        const cCamExParam* param = getExParam(mIndex);
        if (param == nullptr) {
            mIsActEnd = true;
            return;
        }
        mpImple = param->createCamImpInstance(mpC);
        MtVector3 cameraPos(mpC->getCameraPos());
        MtVector3 targetPos(mpC->getTargetPos());
        mpImple->init(mpOwner, cameraPos, targetPos, angX, angY, true);
        mpImple->setEndInterporate(mpParamSdr);
        mpC->setCameraPos(cameraPos);
        mpC->setTargetPos(targetPos);
        mFrame = 0.0f;
        mExtendFrame = 0.0f;
        static_cast<sCameraExt*>(sCamera::getInstance())->setExtendAnimationTime(0.0f);
    } else {
        mIsFinal = true;
        if (mpImple->isEndWithAnm()) {
            mpImple->final(true);
            if (mpImple != nullptr) {
                delete mpImple;
                mpImple = nullptr;
            }
            mIsActEnd = true;
            return;
        }
    }
    }
    mpImple->ctrl(idealCam, idealTar, angX, angY);
}

void cCamImpSdr::moveSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
    if (mpImple != nullptr) {
        mpImple->move(idealCam, idealTar, angX, angY);
        mCut = mpImple->getCut();
    }
    mFrame += mpC->getCameraWorkRate();
}

void cCamImpSdr::interporateSub(MtVector3& cameraPos, MtVector3& targetPos) {
    cCamImpBase* t0 = mpImple;
    if (t0 == nullptr) {
        return;
    }
    if (t0->mIsInterporate) {
        t0->mpC->exeInterporate();
    }
    t0->interporateSub(cameraPos, targetPos);
}

void cCamImpSdr::adjustSub(MtVector3& cameraPos, MtVector3& targetPos, MtVector3& idealCam, MtVector3& idealTar) {
    if (mpImple == nullptr) {
        return;
    }
    mpImple->adjust(cameraPos, targetPos, idealCam, idealTar);
}

void cCamImpSdr::finalSub() {
    if (mpImple == nullptr) {
        return;
    }
    mpImple->final(true);
    if (mpImple == nullptr) {
        return;
    }
    delete mpImple;
    mpImple = nullptr;
}

MtObject* cCamImpTarget::MyDTI::newInstance() const {
    return new (16u) cCamImpTarget;
}

cCamImpTarget::~cCamImpTarget() {
    return;
}

void cCamImpTarget::initSub(MtVector3& cameraPos, MtVector3& targetPos, f32& angX, f32& angY) {
    mpParamTar = static_cast<const cCamExParamTarget*>(getParam());
    moveSub(cameraPos, targetPos, angX, angY);
    const f32 t0 = mpParamTar->mMarginAdjPow;
    mInterTarget.mNow.x = targetPos.x;
    mInterTarget.mNow.y = targetPos.y;
    mInterTarget.mNow.z = targetPos.z;
    mInterTarget.mNow.pad_ = 0.0f;
    mInterTarget.mVelocity.x = MtVector3::Zero.x;
    mInterTarget.mVelocity.y = MtVector3::Zero.y;
    mInterTarget.mVelocity.z = MtVector3::Zero.z;
    mInterTarget.mVelocity.pad_ = 0.0f;
    mInterTarget.mSpring = t0;
    f32 angleX;
    f32 angleY;
    uCameraBase::calcAngle(angleX, angleY, cameraPos, targetPos);
    const f32 t1 = mpParamTar->mInterCamRate;
    mInterCamAngX.mNow = angleX;
    mInterCamAngX.mVelocity = 0.0f;
    mInterCamAngX.mSpring = t1;
    mInterCamAngY.mNow = angleY;
    mInterCamAngY.mVelocity = 0.0f;
    mInterCamAngY.mSpring = mInterCamAngX.mSpring;
    mInterCamDist.mNow = __builtin_sqrtf((((cameraPos.x - targetPos.x) * (cameraPos.x - targetPos.x)) + ((cameraPos.y - targetPos.y) * (cameraPos.y - targetPos.y))) + ((cameraPos.z - targetPos.z) * (cameraPos.z - targetPos.z)));
    mInterCamDist.mVelocity = 0.0f;
    mInterCamDist.mSpring = mInterCamAngY.mSpring;
    const f32 t2 = mpParamTar->mMoveDirLookRate;
    mInterMoveVec.mNow.x = MtVector3::Zero.x;
    mInterMoveVec.mNow.y = MtVector3::Zero.y;
    mInterMoveVec.mNow.z = MtVector3::Zero.z;
    mInterMoveVec.mNow.pad_ = 0.0f;
    mInterMoveVec.mVelocity.x = MtVector3::Zero.x;
    mInterMoveVec.mVelocity.y = MtVector3::Zero.y;
    mInterMoveVec.mVelocity.z = MtVector3::Zero.z;
    mInterMoveVec.mVelocity.pad_ = 0.0f;
    mInterMoveVec.mSpring = t2;
}

void cCamImpTarget::ctrlSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
    if ((mpParamTar->mCtrlOption & cCamExParam::CO_CANT_CTRL) != 0) {
        return;
    }
    f32 x = static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getAnlgInfoRx();
    f32 y = static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getAnlgInfoRy();
    nCameraGame::addAnlgAngleHermite(mCtrlX, y, mpC->getRotationSpeed() * mpC->getRotSpeedSclX(), mpC->isCtrlRevX(), sWorkRate::getInstance()->calc(sWorkRate::WRB_GLOBAL), mpParamTar->mCtrlCurve);
    nCameraGame::addAnlgAngleHermite(mCtrlY, x, mpC->getRotationSpeed() * mpC->getRotSpeedSclY(), !mpC->isCtrlRevY(), sWorkRate::getInstance()->calc(sWorkRate::WRB_GLOBAL), mpParamTar->mCtrlCurve);
}

void cCamImpTarget::moveSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
    mLastTargetPos.x = idealTar.x;
    mLastTargetPos.y = idealTar.y;
    mLastTargetPos.z = idealTar.z;
    mLastTargetPos.pad_ = 0.0f;
    cCamImpBase::calcTargetPos(mpC, mpParamTar->mTargetType, idealTar, mpParamTar->mTargetOffset, mpParamTar->mTargetJoint, mpParamTar->mTargetGroup, mpParamTar->mTargetId, mpParamTar->mSysFlag);
    f32 t0 = idealTar.y;
    f32 t1 = idealTar.z;
    mMoveDirLookVec.x = idealTar.x - mLastTargetPos.x;
    mMoveDirLookVec.y = t0 - mLastTargetPos.y;
    mMoveDirLookVec.z = t1 - mLastTargetPos.z;
    mMoveDirLookVec.pad_ = 0.0f;
    if ((mpParamTar->mSysFlag & 128u) != 0) {
        cCamImpBase::calcTargetPos(mpC, mpParamTar->mCameraTarget, idealCam, mpParamTar->mCameraOffset, mpParamTar->mTargetJoint, mpParamTar->mGroup, mpParamTar->mId, mpParamTar->mSysFlag);
    } else {
        cCamImpBase::calcTargetPos(mpC, mpParamTar->mCameraTarget, idealCam, mpParamTar->mCameraOffset, 0, mpParamTar->mGroup, mpParamTar->mId, mpParamTar->mSysFlag);
    }
    if (mCtrlX > 0.52359885f) {
        mCtrlX = 0.52359885f;
    } else {
        if (-0.17453295f > mCtrlX) {
            mCtrlX = -0.17453295f;
        }
    }
    if (mCtrlY > 0.78539824f) {
        mCtrlY = 0.78539824f;
    } else {
        if (-0.78539824f > mCtrlY) {
            mCtrlY = -0.78539824f;
        }
    }
}

void cCamImpTarget::interporateSub(MtVector3& cameraPos, MtVector3& targetPos) {
    auto getCameraWorkRate = [](const uCameraGame* pCamera) {
        if (pCamera->getCamImp() != nullptr && (pCamera->getCamImp()->getParam()->mSysFlag & cCamExParam::SYS_OWNER_WORK_RATE) != 0) {
            const uCoord* pCoord = pCamera->getCamImp()->getCameraTarget();
            if (pCoord != nullptr) {
                return pCoord->getDeltaTime();
            }
        }
        return sWorkRate::getInstance()->calc(1);
    };
    auto calcCameraPos = [](MtVector3& out, const MtVector3& center, f32 angX, f32 angY, f32 dist) {
        MtMatrix mat;
        mat.setRotateX(angX);
        mat.mulRotateY(angY);
        mat.m[2].setLength(dist);
        out = center + mat.m[2];
    };
    MtVector3 newIdealTar = mpC->getIdealPosTar() + mInterMoveVec.interporate(mMoveDirLookVec * mpParamTar->mMoveDirLookScale, getCameraWorkRate(mpC));
    targetPos = mInterTarget.interporateTransform(newIdealTar, mpC->getViewMat(), mpParamTar->mTargetMargin, getCameraWorkRate(mpC));
    f32 angleX, angleY;
    uCameraBase::calcAngle(angleX, angleY, mpC->getIdealPosCam(), mpC->getIdealPosTar());
    angleX = nDDOMath::clampRadian(angleX + mCtrlX);
    angleY = nDDOMath::clampRadian(angleY + mCtrlY);
    angleX = mInterCamAngX.interporateRangeAng(angleX, mpParamTar->mMargin.x * 0.017453294f, getCameraWorkRate(mpC));
    angleY = mInterCamAngY.interporateRangeAng(angleY, mpParamTar->mMargin.y * 0.017453294f, getCameraWorkRate(mpC));
    angleX = nDDOMath::clampRadian(angleX + mCtrlX);
    angleY = nDDOMath::clampRadian(angleY + mCtrlY);
    f32 dist = (mpC->getIdealPosCam() - mpC->getIdealPosTar()).length();
    dist = mInterCamDist.interporateRange(dist, mpParamTar->mMargin.z, getCameraWorkRate(mpC));
    calcCameraPos(cameraPos, targetPos, angleX, angleY, dist);
}

void cCamImpTarget::adjustSub(MtVector3& cameraPos, MtVector3& targetPos, MtVector3& idealCam, MtVector3& idealTar) {
}

void cCamImpTarget::finalSub() {
}

void cCamImpTarget::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mLastTargetPos.x = offset.x + mLastTargetPos.x;
    mLastTargetPos.y = offset.y + mLastTargetPos.y;
    mLastTargetPos.z = offset.z + mLastTargetPos.z;
}

MtObject* cCamExParam::MyDTI::newInstance() const {
    return nullptr;
}

__attribute__((weak)) cCamExParam* cCamExParam::createParamInstanceFromType() {
    DDON_STUB("cCamExParam::createParamInstanceFromType")
    return nullptr;
}

MtObject* cCamExParamTarget::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cCamExParamTarget::DTI)->memAlloc(sizeof(cCamExParamTarget), 16u, cCamExParamTarget::DTI.getID())) cCamExParamTarget;
}

MtObject* cCamExParamSdr::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cCamExParamSdr::DTI)->memAlloc(sizeof(cCamExParamSdr), 16u, cCamExParamSdr::DTI.getID())) cCamExParamSdr;
}

void cCamExParamSdr::copy(const cCamExParam* pParam) {
    cCamExParam::copy(pParam);
    const cCamExParamSdr* pParamSdr = static_cast<const cCamExParamSdr*>(pParam);
    mSdrParamArray.deleteAll(true);
    for (u32 i = 0; i < pParamSdr->mSdrParamArray.length(); i++) {
        const cSdrParam* pInfo = static_cast<const cSdrParam*>(pParamSdr->mSdrParamArray[i]);
        cSdrParam* pNew = new (16) cSdrParam;
        *pNew = *pInfo;
        mSdrParamArray.add(pNew);
    }
}

void cCamExParam::copy(const cCamExParam* pParam) {
    mType = pParam->mType;
    mComment = pParam->mComment;
    mRelVer = pParam->mRelVer;
    mPriority = pParam->mPriority;
    mConditionFlag = pParam->mConditionFlag;
    mConditionPlDist = pParam->mConditionPlDist;
    mConditionCamDist = pParam->mConditionCamDist;
    mQuakeNo = pParam->mQuakeNo;
    mIsWaitCameraEnd = pParam->mIsWaitCameraEnd;
    mEnableFrame = pParam->mEnableFrame;
    mCantReqFrame = pParam->mCantReqFrame;
    mRequestGroup = pParam->mRequestGroup;
    mCantReqGroupBit = pParam->mCantReqGroupBit;
    mCangReqFrameGroup = pParam->mCangReqFrameGroup;
    mCameraTarget = pParam->mCameraTarget;
    mGroup = pParam->mGroup;
    mId = pParam->mId;
    mTargetJoint = pParam->mTargetJoint;
    mDistance = pParam->mDistance;
    mHeight = pParam->mHeight;
    mOffsetX = pParam->mOffsetX;
    mOffsetZ = pParam->mOffsetZ;
    mFov = pParam->mFov;
    mRoll = pParam->mRoll;
    mCtrlOption = pParam->mCtrlOption;
    mAngLimitXMin = pParam->mAngLimitXMin;
    mAngLimitXMax = pParam->mAngLimitXMax;
    mCtrlCurve = pParam->mCtrlCurve;
    mInterCamRate = pParam->mInterCamRate;
    mMargin = pParam->mMargin;
    mMarginAdjPow = pParam->mMarginAdjPow;
    mStartInterType = pParam->mStartInterType;
    mStartFrameType = pParam->mStartFrameType;
    mStartInterCurve = pParam->mStartInterCurve;
    mStartInterFrame = pParam->mStartInterFrame;
    mEndInterType = pParam->mEndInterType;
    mEndFrameType = pParam->mEndFrameType;
    mEndInterCurve = pParam->mEndInterCurve;
    mEndInterFrame = pParam->mEndInterFrame;
    mDofFilterFlag = pParam->mDofFilterFlag;
    mDOFFilterNearBlurLimit = pParam->mDOFFilterNearBlurLimit;
    mDOFFilterFarBlurLimit = pParam->mDOFFilterFarBlurLimit;
    mDOFFilterNear = pParam->mDOFFilterNear;
    mDOFFilterFar = pParam->mDOFFilterFar;
    mDOFFilterFocal = pParam->mDOFFilterFocal;
    mDOFFilterGradateColor = pParam->mDOFFilterGradateColor;
    mScrAdjustType = pParam->mScrAdjustType;
    mScrAdjustFlag = pParam->mScrAdjustFlag;
    mScrAdjustHeight = pParam->mScrAdjustHeight;
    mIsKeepAngle = pParam->mIsKeepAngle;
    mKeepAngleType = pParam->mKeepAngleType;
    mprCameraParamList = pParam->mprCameraParamList;
    mCameraParamListIndex = pParam->mCameraParamListIndex;
    mKeepTargetPos = pParam->mKeepTargetPos;
    mSysFlag = pParam->mSysFlag;
}

MtObject* cCamExParamSdr::cSdrParam::MyDTI::newInstance() const {
    return new (16u) cCamExParamSdr::cSdrParam;
}

MtObject* nCameraGame::cTemplateParam::MyDTI::newInstance() const {
    return new (16u) ::nCameraGame::cTemplateParam;
}

void* nCameraGame::cTemplateParam::operator new(size_t sz, u32 align) {
    return ::nCameraGame::cTemplateParam::getAllocator()->memAlloc(sz, align, ::nCameraGame::cTemplateParam::DTI.getID());
}

void nCameraGame::cTemplateParam::operator delete(void* p_addr) {
    ::nCameraGame::cTemplateParam::getAllocator()->memFree(p_addr);
}

const uCoord* nCameraGame::cTemplateParam::getTempTarget(nCameraGame::cTemplateParam::UNIT_TYPE type, u32 group, u32 id) const {
    const uCoord* pCoord = nullptr;
    nLayout::stLayoutID layoutID(sGame::getInstance()->getStageNo(), group);
    switch (type) {
    case UNIT_TYPE_OM: {
        u32 uniqueId = nLayout::createUniqueID(nLayout::U_OM, group, id, sGame::getInstance()->getStageNo());
        pCoord = sOmManager::getInstance()->getLayoutUnit(uniqueId);
        break;
    }
    case UNIT_TYPE_NPC:
        pCoord = sNpcManager::getInstance()->getLayoutUnit(layoutID, id);
        break;
    case UNIT_TYPE_EM:
        pCoord = sEnemyManager::getInstance()->getLayoutUnit(layoutID, id);
        break;
    }
    return pCoord;
}

void cCamExParam::createProperty(MtPropertyList& s) {
    createPropertyCommon(s);
    createPropertyCameraTarget(s);
    createPropertyCoord(s);
    createPropertyInterporate(s);
    createPropertyCtrl(s);
    createPropertyChangeInterporate(s);
    createPropertyAdjust(s);
    createPropertyEx(s);
}

const MtDTI& cCamExParam::getDTI() const {
    return cCamExParam::DTI;
}

void cCamExParamSdr::createProperty(MtPropertyList& s) {
    createPropertyCommon(s);
    createPropertyCameraTarget(s);
    createPropertyCoord(s);
    createPropertyInterporate(s);
    createPropertyCtrl(s);
    createPropertyChangeInterporate(s);
    createPropertyAdjust(s);
    createPropertyEx(s);
    s << MtProperty(static_cast<MtObject*>(this), "mSdrParamArray", static_cast<MtObject*>(&mSdrParamArray), 0u, 0u);
}

const MtDTI& cCamExParamSdr::getDTI() const {
    return cCamExParamSdr::DTI;
}

cCamImpBase* cCamExParamSdr::createCamImpInstance(uCameraGame* pCamera) const {
    cCamImpBase* pImp = new (16u) cCamImpSdr;
    // workaround
    *reinterpret_cast<const cCamExParam**>(reinterpret_cast<u8*>(pImp) + 0x20) = this;
    *reinterpret_cast<uCameraGame**>(reinterpret_cast<u8*>(pImp) + 0x8) = pCamera;
    return pImp;
}

const MtDTI& uCameraGame::getDTI() const {
    return uCameraGame::DTI;
}

const MtDTI& cCamImpBase::getDTI() const {
    return cCamImpBase::DTI;
}

const MtDTI& cCamImpSdr::getDTI() const {
    return cCamImpSdr::DTI;
}

nCameraGame::CAMERA_TYPE cCamImpSdr::getType() const {
    return nCameraGame::TYPE_SDR;
}

const MtDTI& cCamImpTarget::getDTI() const {
    return cCamImpTarget::DTI;
}

nCameraGame::CAMERA_TYPE cCamImpTarget::getType() const {
    return nCameraGame::TYPE_TARGET;
}

void cCamExParam::createPropertyCommon(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mType", reinterpret_cast<s32*>(&mType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mComment", &mComment, 8192u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPriority", &mPriority, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRelVer", &mRelVer, 8192u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mConditionFlag", &mConditionFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mConditionPlDist", &mConditionPlDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mConditionCamDist", &mConditionCamDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuakeNo", &mQuakeNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsWaitCameraEnd", &mIsWaitCameraEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnableFrame", &mEnableFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCantReqFrame", &mCantReqFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRequestGroup", &mRequestGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCantReqGroupBit", &mCantReqGroupBit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCangReqFrameGroup", &mCangReqFrameGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsKeepAngle", &mIsKeepAngle, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mKeepAngleType", reinterpret_cast<s32*>(&mKeepAngleType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mKeepTargetPos", &mKeepTargetPos, 0u, 0u);
}

void cCamExParam::createPropertyCameraTarget(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mCameraTarget", reinterpret_cast<s32*>(&mCameraTarget), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroup", &mGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mId", &mId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetJoint", &mTargetJoint, 0u, 0u);
}

void cCamExParam::createPropertyCoord(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mDistance", &mDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeight", &mHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOffsetX", &mOffsetX, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOffsetZ", &mOffsetZ, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFov", &mFov, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRoll", &mRoll, 0u, 0u);
}

void cCamExParam::createPropertyInterporate(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mInterCamRate", &mInterCamRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMargin", &mMargin, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMarginAdjPow", &mMarginAdjPow, 0u, 0u);
}

void cCamExParam::createPropertyCtrl(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mCtrlOption", &mCtrlOption, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAngLimitXMin", &mAngLimitXMin, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAngLimitXMax", &mAngLimitXMax, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCtrlCurve", &mCtrlCurve, 0u, 0u);
}

void cCamExParam::createPropertyChangeInterporate(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mStartInterType", reinterpret_cast<s32*>(&mStartInterType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStartFrameType", reinterpret_cast<s32*>(&mStartFrameType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStartInterFrame", &mStartInterFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStartInterCurve", &mStartInterCurve, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEndInterType", reinterpret_cast<s32*>(&mEndInterType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEndFrameType", reinterpret_cast<s32*>(&mEndFrameType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEndInterFrame", &mEndInterFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEndInterCurve", &mEndInterCurve, 0u, 0u);
}

void cCamExParam::createPropertyAdjust(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mScrAdjustType", reinterpret_cast<s32*>(&mScrAdjustType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScrAdjustFlag", &mScrAdjustFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScrAdjustHeight", &mScrAdjustHeight, 0u, 0u);
}

void cCamExParam::createPropertyEx(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mDofFilterFlag", &mDofFilterFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDOFFilterNearBlurLimit", &mDOFFilterNearBlurLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDOFFilterFarBlurLimit", &mDOFFilterFarBlurLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDOFFilterNear", &mDOFFilterNear, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDOFFilterFar", &mDOFFilterFar, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDOFFilterFocal", &mDOFFilterFocal, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDOFFilterGradateColor", &mDOFFilterGradateColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSysFlag", &mSysFlag, 0u, 0u);
}

void nCameraGame::cTemplateParam::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mIndex", &mIndex, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mChFlag", reinterpret_cast<s32*>(&mChFlag), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mFrame", &mFrame, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mTargetTypeA", reinterpret_cast<s32*>(&mTargetTypeA), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mUnitTypeA", reinterpret_cast<s32*>(&mUnitTypeA), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mTargetGroup_A", &mTargetGroup_A, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mTargetID_A", &mTargetID_A, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mOffsetA", &mOffsetA, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mTargetTypeB", reinterpret_cast<s32*>(&mTargetTypeB), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mUnitTypeB", reinterpret_cast<s32*>(&mUnitTypeB), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mTargetGroup_B", &mTargetGroup_B, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mTargetID_B", &mTargetID_B, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mOffsetB", &mOffsetB, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mAnimSpeed", &mAnimSpeed, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mAnimStartFrame", &mAnimStartFrame, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mAnimDistScale", &mAnimDistScale, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mIsUseCustomInter", &mIsUseCustomInter, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mInterType", reinterpret_cast<s32*>(&mInterType), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mInterFrameType", reinterpret_cast<s32*>(&mInterFrameType), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mInterFrame", &mInterFrame, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mInterCurve", &mInterCurve, 0u, 0u);
}

const MtDTI& nCameraGame::cTemplateParam::getDTI() const {
    return nCameraGame::cTemplateParam::DTI;
}

void cCamExParamSdr::cSdrParam::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mIndex", &mIndex, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFrame", &mFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mChFlag", &mChFlag, 0u, 0u);
}

const MtDTI& cCamExParamSdr::cSdrParam::getDTI() const {
    return cCamExParamSdr::cSdrParam::DTI;
}

void cCamExParamTarget::createProperty(MtPropertyList& s) {
    createPropertyCommon(s);
    createPropertyCameraTarget(s);
    createPropertyCoord(s);
    createPropertyInterporate(s);
    createPropertyCtrl(s);
    createPropertyChangeInterporate(s);
    createPropertyAdjust(s);
    createPropertyEx(s);
    s << MtProperty(static_cast<MtObject*>(this), "mCameraOffset", &mCameraOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetType", reinterpret_cast<s32*>(&mTargetType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetGroup", &mTargetGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetId", &mTargetId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetJoint", &mTargetJoint, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetOffset", &mTargetOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetMargin", &mTargetMargin, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveDirLookScale", &mMoveDirLookScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveDirLookRate", &mMoveDirLookRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOptionFlag", &mOptionFlag, 0u, 0u);
}

const MtDTI& cCamExParamTarget::getDTI() const {
    return cCamExParamTarget::DTI;
}

cCamImpBase* cCamExParamTarget::createCamImpInstance(uCameraGame* pCamera) const {
    cCamImpBase* pImp = new (16u) cCamImpTarget;
    pImp->setParam(this);
    pImp->setUp(pCamera);
    return pImp;
}

void cCamExParamTarget::copy(const cCamExParam* pParam) {
    this->cCamExParam::copy(pParam);
    const cCamExParamTarget* pParamTar = static_cast<const cCamExParamTarget*>(pParam);
    mCameraOffset = pParamTar->mCameraOffset;
    mTargetType = pParamTar->mTargetType;
    mTargetGroup = pParamTar->mTargetGroup;
    mTargetId = pParamTar->mTargetId;
    mTargetJoint = pParamTar->mTargetJoint;
    mTargetOffset = pParamTar->mTargetOffset;
    mTargetMargin = pParamTar->mTargetMargin;
    mMoveDirLookScale = pParamTar->mMoveDirLookScale;
    mMoveDirLookRate = pParamTar->mMoveDirLookRate;
    mOptionFlag = pParamTar->mOptionFlag;
}

inline uCameraGame::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCameraGame::MyDTI uCameraGame::DTI("uCameraGame", &::uCameraBase::DTI, 4320ul, 0u, 0u);

inline cCamImpBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamImpBase::MyDTI cCamImpBase::DTI("cCamImpBase", &::MtObject::DTI, 176ul, 0u, 1u);

inline cCamImpSdr::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamImpSdr::MyDTI cCamImpSdr::DTI("cCamImpSdr", &::cCamImpBase::DTI, 208ul, 0u, 0u);

inline cCamImpTarget::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamImpTarget::MyDTI cCamImpTarget::DTI("cCamImpTarget", &::cCamImpBase::DTI, 448ul, 0u, 0u);

inline cCamExParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamExParam::MyDTI cCamExParam::DTI("cCamExParam", &::MtObject::DTI, 480ul, 0u, 1u);

inline cCamExParamTarget::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamExParamTarget::MyDTI cCamExParamTarget::DTI("cCamExParamTarget", &::cCamExParam::DTI, 560ul, 0u, 0u);

inline cCamExParamSdr::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamExParamSdr::MyDTI cCamExParamSdr::DTI("cCamExParamSdr", &::cCamExParam::DTI, 512ul, 0u, 0u);

inline cCamExParamSdr::cSdrParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamExParamSdr::cSdrParam::MyDTI cCamExParamSdr::cSdrParam::DTI("cCamExParamSdr::cSdrParam", &::MtObject::DTI, 24ul, 0u, 0u);

inline nCameraGame::cTemplateParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCameraGame::cTemplateParam::MyDTI nCameraGame::cTemplateParam::DTI("nCameraGame::cTemplateParam", &::MtObject::DTI, 304ul, 0u, 0u);

