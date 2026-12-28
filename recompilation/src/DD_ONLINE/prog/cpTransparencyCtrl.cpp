// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include <ymath.h>
#include "cpTransparencyCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cDelegate.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sEventManager.h"
#include "../../XFramework/sMain.h"
#include "sPlayerManager.h"
#include "sWorkRate.h"
#include "../../XFramework/uBaseModel.h"
#include "uCameraGame.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpTransparencyCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpTransparencyCtrl::MyDTI cpTransparencyCtrl::DTI("cpTransparencyCtrl", &::cpComponent::DTI, 128ul, 0u, 0u);

MtObject* cpTransparencyCtrl::MyDTI::newInstance() const {
    return new (16u) cpTransparencyCtrl;
}

void* cpTransparencyCtrl::operator new(size_t sz, u32 align) {
    return cpTransparencyCtrl::getAllocator()->memAlloc(sz, align, cpTransparencyCtrl::DTI.getID());
}

cpTransparencyCtrl::cpTransparencyCtrl() {
    mBaseTrp = 1.0f;
    mStartTrp = 0.1f;
    mEndTrp = 1.0f;
    mIsClimbEnemy = false;
    mIsActive = false;
    mWaitTimer = 0.0f;
    mCamFadeStart = 0.0f;
    mCamFadeEnd = 0.0f;
    mCamFadeRno = 0;
    mCamFadeTimer = 0.0f;
    mSpeed = 0.01f;
    mpModel = nullptr;
}

cpTransparencyCtrl::~cpTransparencyCtrl() {
}

void cpTransparencyCtrl::setup() {
    this->cpComponent::setup();
    if (mpOwner != nullptr) {
        if (mpOwner->isKindOf(uDDOModel::DTI)) {
            uDDOModel* pModel = static_cast<uDDOModel*>(mpOwner);
            if (pModel != nullptr) {
                pModel->before.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpTransparencyCtrl::before, "");
                pModel->update.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpTransparencyCtrl::update, "");
            }
        }
    }
    if (mpModel == nullptr) {
        return;
    }
    if (!mpModel->mIsHuman) {
        return;
    }
    if (mpModel->mIsPlayer) {
        if (mpModel->isMaster()) {
            if (mCamFadeRno == 0) {
                mCamFadeRno = 1;
            }
            mCamFadeStart = 90.0f;
            mCamFadeEnd = 80.0f;
        } else {
            if (mCamFadeRno == 0) {
                mCamFadeRno = 1;
            }
            mCamFadeStart = 100.0f;
            mCamFadeEnd = 90.0f;
        }
    } else {
        if (mCamFadeRno == 0) {
            mCamFadeRno = 1;
        }
        mCamFadeStart = 100.0f;
        mCamFadeEnd = 90.0f;
    }
}

void cpTransparencyCtrl::before() {
}

void cpTransparencyCtrl::update() {
    if (mpModel != nullptr) {
        if (mIsActive) {
            f32 t0 = mBaseTrp;
            f32 t1 = mSpeed;
            f32 t2 = sWorkRate::getInstance()->calc(3u);
            if (mSpeed > 0.0f) {
                if ((t0 + (t1 * t2)) >= mEndTrp) {
                    mIsActive = false;
                    mBaseTrp = mEndTrp;
                } else {
                    mBaseTrp = t0 + (t1 * t2);
                }
            } else {
                if (mEndTrp >= (t0 + (t1 * t2))) {
                    mIsActive = false;
                    mBaseTrp = mEndTrp;
                } else {
                    mBaseTrp = t0 + (t1 * t2);
                }
            }
            mpModel->mTransparency = mBaseTrp;
        }
        mIsClimbEnemy = false;
        if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
            if (sPlayerManager::getInstance()->getMyPlayer()->mEnemyClimbInfo.mpModel == mpOwner) {
                if ((sPlayerManager::getInstance()->getMyPlayer()->mObjStatus & 32ul) != 0) {
                    if (checkFadeBellyVector()) {
                        mIsClimbEnemy = true;
                    }
                }
            }
        }
        f32 t3 = mBaseTrp;
        f32 t4 = getCameraRate();
        mpModel->mTransparency = t3 * t4;
        mIsClimbEnemy = false;
    }
}

void cpTransparencyCtrl::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

void cpTransparencyCtrl::createProperty(MtPropertyList& s) {
    this->cpComponent::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mIsActive", &mIsActive, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "初期値", &mStartTrp, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "最終値", &mEndTrp, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "変化速度", &mSpeed, 0u, 0u);
}

void cpTransparencyCtrl::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

bool cpTransparencyCtrl::checkFadeBellyVector() {
    bool fade = false;
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl) {
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
        if (pCamera) {
            MtMatrix plMat = pPl->getWorldMatrix(0);
            MtMatrix camMat = pCamera->getViewMat().inverseFast();
            MtVector3 plAng = nDDOMath::getMatrixAngle(plMat, uCoord::ORDER_ZXY);
            MtVector3 camAng = nDDOMath::getMatrixAngle(camMat, uCoord::ORDER_ZXY);
            MtVector3 ang;
            ang.x = nDDOMath::getDifference(plAng.x, camAng.x);
            ang.y = nDDOMath::getDifference(plAng.y, camAng.y);
            ang.z = nDDOMath::getDifference(plAng.z, camAng.z);
            f32 radius = 75.0f;
            if (fabs(ang.x) < 1.30899704f && fabs(ang.y) < 1.30899704f && fabs(ang.z) < 1.30899704f) {
                return true;
            }
            uDDOModel* pTarget = pPl->getEnemyClimbInfo()->mpModel;
            if (pTarget) {
                for (u32 i = 0; i < pTarget->getJointNum(); i++) {
                    uModel::Joint* pJnt = pTarget->getJointFromIndex(i);
                    MtVector3 vec = pJnt->getWorldPos() - pCamera->getCameraPos();
                    f32 dist = vec.length();
                    if (dist < 250.0f) {
                        return true;
                    }
                }
            }
        }
    }
    return fade;
}

f32 cpTransparencyCtrl::getCameraRate() {
    if (sEventManager::getInstance()->mRno0 != 0) {
        return 1.0f;
    }
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl == nullptr) {
        return 1.0f;
    }
    f32 cameraRate = 1.0f;
    f32 rateMin = 0.0f;
    f32 start = mCamFadeStart;
    f32 end = mCamFadeEnd;
    if (mpModel->isEnemy() || mpModel->isHumanEnemy()) {
        if (mIsClimbEnemy && mCamFadeRno == RNO_CAM_FADE_NOTHING) {
            mCamFadeRno = RNO_CAM_EM_FADE_START_WAIT;
            mWaitTimer = 0.0f;
        }
    } else if (mpModel->isHuman() && pPl->isBowAim()) {
        if (pPl == mpModel) {
            rateMin = 0.14f;
            start = 300.0f;
            end = 290.0f;
        } else {
            uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
            MtVector3 camPos = pCamera->getCameraPos();
            MtVector3 tarPos = pCamera->getTargetPos();
            MtVector3 vec = camPos - MtVector3(mpModel->getWorldMatrix(1).m[3]);
            f32 targetDist = vec.lengthSq();
            if (targetDist < 1000000.0f) {
                MtVector3 cameraVec = tarPos - camPos;
                cameraVec.setLength(1000.0f);
                MtVector3 checkPos = camPos + cameraVec;
                vec = MtVector3(mpModel->getWorldMatrix(1).m[3]) - checkPos;
                f32 lenSq = vec.lengthSq();
                if (lenSq > 1.1920929e-07f) {
                    cameraVec = camPos - checkPos;
                    vec = vec.normalize();
                    cameraVec = cameraVec.normalize();
                    f32 dot = vec.innerProduct(cameraVec);
                    f32 checkDot = cos(0.279252708f);
                    if (dot > checkDot) {
                        f32 rateMax = 1.0f - checkDot;
                        f32 rate = 1.0f - dot;
                        if (rateMax > 1.1920929e-07f) {
                            rate /= rateMax;
                            if (rate <= 0.06f) { rate = 0.14f; }
                            else { rate = (rate - 0.06f) / 0.94f + 0.14f; }
                        } else { rate = 1.0f; }
                        f32 distRate = lenSq / 1000000.0f;
                        cameraRate = MtMath::lerp(rate, 1.0f, distRate);
                        f32 maxDist = 250000.0f;
                        f32 minDist = 90000.0f;
                        if (targetDist < minDist) { cameraRate = 0.0f; }
                        else if (targetDist < maxDist) {
                            f32 rate = (targetDist - minDist) / (maxDist - minDist);
                            cameraRate *= rate;
                        }
                    }
                }
            }
        }
    }
    f32 fadeFrame = sMain::getInstance()->getFps() * 0.168f;
    f32 emFadeFrame = sMain::getInstance()->getFps() * 0.333f;
    switch (mCamFadeRno) {
    case RNO_CAM_FADE_FADEOUT_WAIT: {
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
        MtVector3 v0 = pCamera->getCameraPos();
        MtVector3 v1 = mpModel->getWorldPos();
        MtVector3 neck = mpModel->getWorldMatrix(4).m[3];
        if (v0.y > v1.y && v0.y < neck.y + 60.0f) {
            v0.y = 0.0f;
            v1.y = 0.0f;
            f32 dist0 = (v0 - v1).lengthSq();
            if (dist0 < end * end) { mCamFadeRno = RNO_CAM_FADE_FADEOUT; mCamFadeTimer = 0.0f; }
        }
        break;
    }
    case RNO_CAM_FADE_FADEOUT:
        mCamFadeTimer += sMain::getInstance()->getDeltaTime();
        if (mCamFadeTimer >= fadeFrame) { mCamFadeTimer = fadeFrame; mCamFadeRno = RNO_CAM_FADE_FADEIN_WAIT; }
        cameraRate *= 1.0f - mCamFadeTimer / fadeFrame;
        break;
    case RNO_CAM_FADE_FADEIN_WAIT: {
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
        MtVector3 v0 = pCamera->getCameraPos();
        MtVector3 v1 = mpModel->getWorldPos();
        MtVector3 neck = mpModel->getWorldMatrix(4).m[3];
        cameraRate = 0.0f;
        if (v0.y < v1.y || v0.y > neck.y + 70.0f) { mCamFadeRno = RNO_CAM_FADE_FADEIN; mCamFadeTimer = 0.0f; }
        else {
            v0.y = 0.0f;
            v1.y = 0.0f;
            f32 dist0 = (v0 - v1).lengthSq();
            if (dist0 > start * start) { mCamFadeRno = RNO_CAM_FADE_FADEIN; mCamFadeTimer = 0.0f; }
        }
        break;
    }
    case RNO_CAM_FADE_FADEIN:
        mCamFadeTimer += sMain::getInstance()->getDeltaTime();
        if (mCamFadeTimer >= fadeFrame) { mCamFadeTimer = fadeFrame; mCamFadeRno = RNO_CAM_FADE_FADEOUT_WAIT; }
        cameraRate *= mCamFadeTimer / fadeFrame;
        break;
    case RNO_CAM_EM_FADE_START_WAIT:
        if (mIsClimbEnemy) {
            mWaitTimer += sMain::getInstance()->getDeltaTime();
            f32 wait = 0.2f;
            if (mWaitTimer > sMain::getInstance()->getFps() * wait) { mCamFadeRno = RNO_CAM_EM_FADE_FADEOUT; mCamFadeTimer = 0.0f; }
        } else { mCamFadeRno = RNO_CAM_FADE_NOTHING; }
        break;
    case RNO_CAM_EM_FADE_FADEOUT: {
        f32 rate = 0.6f;
        mCamFadeTimer += sMain::getInstance()->getDeltaTime();
        if (mCamFadeTimer >= emFadeFrame) { mCamFadeTimer = emFadeFrame; mWaitTimer = 0.0f; mCamFadeRno = RNO_CAM_EM_FADE_FADEIN_WAIT; }
        cameraRate *= 1.0f - rate * (mCamFadeTimer / emFadeFrame);
        break;
    }
    case RNO_CAM_EM_FADE_FADEIN_WAIT: {
        f32 rate = 0.6f;
        cameraRate *= 1.0f - rate * (mCamFadeTimer / emFadeFrame);
        if (!mIsClimbEnemy) {
            f32 wait = 0.1f;
            mWaitTimer += sMain::getInstance()->getDeltaTime();
            if (mWaitTimer > sMain::getInstance()->getFps() * wait) { mCamFadeRno = RNO_CAM_EM_FADE_FADEIN; }
        } else { mWaitTimer = 0.0f; }
        break;
    }
    case RNO_CAM_EM_FADE_FADEIN: {
        f32 rate = 0.6f;
        mCamFadeTimer -= sMain::getInstance()->getDeltaTime();
        if (mCamFadeTimer < 0.0f) { mCamFadeTimer = 0.0f; mCamFadeRno = RNO_CAM_FADE_NOTHING; }
        cameraRate *= 1.0f - rate * (mCamFadeTimer / emFadeFrame);
        break;
    }
    }
    return cameraRate < rateMin ? rateMin : cameraRate;
}

void cpTransparencyCtrl::startChangeTrp(f32 initTrp, f32 endTrp, f32 frame) {
    if (mpModel == nullptr) {
        return;
    }
    if (0.0f > initTrp) {
    } else {
        if (initTrp > 1.0f) {
        } else {
            if (0.0f > endTrp) {
            } else {
                if (endTrp > 1.0f) {
                } else {
                    if (1.1920929e-7f > frame) {
                    } else {
                        mIsActive = true;
                        mStartTrp = initTrp;
                        mEndTrp = endTrp;
                        mSpeed = (endTrp - initTrp) / frame;
                        if (1e-5f > __builtin_fabsf((endTrp - initTrp) / frame)) {
                            mIsActive = false;
                            mBaseTrp = mEndTrp;
                        } else {
                            mBaseTrp = mStartTrp;
                        }
                        mpModel->mTransparency = mBaseTrp;
                    }
                }
            }
        }
    }
}

void cpTransparencyCtrl::startChangeTrp(f32 endTrp, f32 frame) {
    if (mpModel == nullptr) {
        return;
    }
    f32 tmpTrp = mBaseTrp;
    startChangeTrp(tmpTrp, endTrp, frame);
}

const MtDTI& cpTransparencyCtrl::getDTI() const {
    return cpTransparencyCtrl::DTI;
}

