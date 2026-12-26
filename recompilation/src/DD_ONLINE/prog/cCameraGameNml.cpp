// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include <ymath.h>
#include "cCameraGameNml.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtEaseCurve.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cCamInterporate.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "cpCharacterEdit.h"
#include "cpKeyCommand.h"
#include "../../generated/shared/nCameraGame.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "sGame.h"
#include "sInputManager.h"
#include "sPlayerManager.h"
#include "sWorkRate.h"
#include "uCameraBase.h"
#include "uCameraGame.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cCamExParamNml::getDTI() const {
    return cCamExParamNml::DTI;
}

void* cCamExParamNml::operator new(size_t sz, u32 align) {
    return cCamExParamNml::getAllocator()->memAlloc(sz, align, cCamExParamNml::DTI.getID());
}

inline void cCamExParamNml::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cCamExParamNml::DTI)->memFree(p_addr);
}

void cCamExParamNml::createProperty(MtPropertyList& s) {
    createPropertyCommon(s);
    createPropertyCameraTarget(s);
    createPropertyCoord(s);
    createPropertyInterporate(s);
    createPropertyCtrl(s);
    createPropertyChangeInterporate(s);
    createPropertyAdjust(s);
    createPropertyEx(s);
    s << MtProperty(static_cast<MtObject*>(this), "mIsResetAngle", &mIsResetAngle, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsTargetFlipX", &mIsTargetFlipX, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsTargetOwner", &mIsTargetOwner, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDisableLargeCorrect", &mDisableLargeCorrect, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveVecRate", &mMoveVecRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveVecInterRate", &mMoveVecInterRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveVecCtrlStopFrame", &mMoveVecCtrlStopFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveVecRateV", &mMoveVecRateV, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveVecInterRateV", &mMoveVecInterRateV, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveVecCtrlStopFrameV", &mMoveVecCtrlStopFrameV, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveVecVOffset", &mMoveVecVOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveVecVOffsetTwn", &mMoveVecVOffsetTwn, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveVecVOffsetDgn", &mMoveVecVOffsetDgn, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveVecVScaleUp", &mMoveVecVScaleUp, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveVecVScaleDown", &mMoveVecVScaleDown, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCtrlSpeedRateX", &mCtrlSpeedRateX, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetMarginRateH", &mTargetMarginRateH, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetMarginRateV", &mTargetMarginRateV, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetOffsetH", &mTargetOffsetH, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetOffsetV", &mTargetOffsetV, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetInterRateX", &mTargetInterRateX, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetInterRateY", &mTargetInterRateY, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRotateXOffsetUp", &mRotateXOffsetUp, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRotateXOffsetUpY", &mRotateXOffsetUpY, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRotateXOffsetDown", &mRotateXOffsetDown, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRotateXOffsetDownY", &mRotateXOffsetDownY, 0u, 0u);
}

void cCamExParamNml::copy(const cCamExParam* pParam) {
    this->cCamExParam::copy(pParam);
    const cCamExParamNml* pParamNml = static_cast<const cCamExParamNml*>(pParam);
    mIsResetAngle = pParamNml->mIsResetAngle;
    mIsResetAngleDetail = pParamNml->mIsResetAngleDetail;
    mResetDetailAngX = pParamNml->mResetDetailAngX;
    mResetDetailAngY = pParamNml->mResetDetailAngY;
    mIsTargetFlipX = pParamNml->mIsTargetFlipX;
    mIsTargetOwner = pParamNml->mIsTargetOwner;
    mDisableLargeCorrect = pParamNml->mDisableLargeCorrect;
    mMoveVecRate = pParamNml->mMoveVecRate;
    mMoveVecInterRate = pParamNml->mMoveVecInterRate;
    mMoveVecCtrlStopFrame = pParamNml->mMoveVecCtrlStopFrame;
    mMoveVecRateV = pParamNml->mMoveVecRateV;
    mMoveVecCtrlStopFrameV = pParamNml->mMoveVecCtrlStopFrameV;
    mMoveVecVOffset = pParamNml->mMoveVecVOffset;
    mMoveVecVOffsetTwn = pParamNml->mMoveVecVOffsetTwn;
    mMoveVecVOffsetDgn = pParamNml->mMoveVecVOffsetDgn;
    mMoveVecVScaleUp = pParamNml->mMoveVecVScaleUp;
    mMoveVecVScaleDown = pParamNml->mMoveVecVScaleDown;
    mCtrlSpeedRateX = pParamNml->mCtrlSpeedRateX;
    mTargetMarginRateH = pParamNml->mTargetMarginRateH;
    mTargetMarginRateV = pParamNml->mTargetMarginRateV;
    mTargetOffsetH = pParamNml->mTargetOffsetH;
    mTargetOffsetV = pParamNml->mTargetOffsetV;
    mTargetInterRateX = pParamNml->mTargetInterRateX;
    mTargetInterRateY = pParamNml->mTargetInterRateY;
    mRotateXOffsetUp = pParamNml->mRotateXOffsetUp;
    mRotateXOffsetUpY = pParamNml->mRotateXOffsetUpY;
    mRotateXOffsetDown = pParamNml->mRotateXOffsetDown;
    mRotateXOffsetDownY = pParamNml->mRotateXOffsetDownY;
}

cCamImpBase* cCamExParamNml::createCamImpInstance(uCameraGame* pCamera) const {
    cCamImpBase* pImp = new (16u) cCamImpNml;
    pImp->setParam(this);
    pImp->setUp(pCamera);
    return pImp;
}

MtObject* cCamExParamNml::MyDTI::newInstance() const {
    return new (16u) cCamExParamNml;
}

const MtDTI& cCamExParamNml2::getDTI() const {
    return cCamExParamNml2::DTI;
}

void* cCamExParamNml2::operator new(size_t sz, u32 align) {
    return cCamExParamNml2::getAllocator()->memAlloc(sz, align, cCamExParamNml2::DTI.getID());
}

inline void cCamExParamNml2::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cCamExParamNml2::DTI)->memFree(p_addr);
}

void cCamExParamNml2::createProperty(MtPropertyList& s) {
    createPropertyCommon(s);
    createPropertyCameraTarget(s);
    createPropertyCoord(s);
    createPropertyInterporate(s);
    createPropertyCtrl(s);
    createPropertyChangeInterporate(s);
    createPropertyAdjust(s);
    createPropertyEx(s);
    s << MtProperty(static_cast<MtObject*>(this), "mIsResetAngle", &mIsResetAngle, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsResetAngleDetail", &mIsResetAngleDetail, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mResetDetailAngX", &mResetDetailAngX, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mResetDetailAngY", &mResetDetailAngY, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsTargetFlipX", &mIsTargetFlipX, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsTargetOwner", &mIsTargetOwner, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDisableLargeCorrect", &mDisableLargeCorrect, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveVecRate", &mMoveVecRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveVecInterRate", &mMoveVecInterRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveVecCtrlStopFrame", &mMoveVecCtrlStopFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveVecRateV", &mMoveVecRateV, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveVecInterRateV", &mMoveVecInterRateV, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveVecCtrlStopFrameV", &mMoveVecCtrlStopFrameV, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveVecVOffset", &mMoveVecVOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveVecVOffsetTwn", &mMoveVecVOffsetTwn, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveVecVOffsetDgn", &mMoveVecVOffsetDgn, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveVecVScaleUp", &mMoveVecVScaleUp, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveVecVScaleDown", &mMoveVecVScaleDown, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCtrlSpeedRateX", &mCtrlSpeedRateX, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetMarginRateH", &mTargetMarginRateH, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetMarginRateV", &mTargetMarginRateV, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetOffsetH", &mTargetOffsetH, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetOffsetV", &mTargetOffsetV, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetInterRateX", &mTargetInterRateX, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetInterRateY", &mTargetInterRateY, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRotateXOffsetUp", &mRotateXOffsetUp, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRotateXOffsetUpY", &mRotateXOffsetUpY, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRotateXOffsetDown", &mRotateXOffsetDown, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRotateXOffsetDownY", &mRotateXOffsetDownY, 0u, 0u);
}

void cCamExParamNml2::copy(const cCamExParam* pParam) {
    cCamExParamNml::copy(pParam);
}

cCamImpBase* cCamExParamNml2::createCamImpInstance(uCameraGame* pCamera) const {
    cCamImpBase* pImp = new (16u) cCamImpNml;
    pImp->setParam(this);
    pImp->setUp(pCamera);
    return pImp;
}

MtObject* cCamExParamNml2::MyDTI::newInstance() const {
    return new (16u) cCamExParamNml2;
}

const MtDTI& cCamImpNml::getDTI() const {
    return cCamImpNml::DTI;
}

void* cCamImpNml::operator new(size_t sz, u32 align) {
    return cCamImpNml::getAllocator()->memAlloc(sz, align, cCamImpNml::DTI.getID());
}

cCamImpNml::cCamImpNml() : mpParamNml(nullptr), mResetAngX(0.0f), mResetAngY(0.0f), mInitAngX(0.0f), mInitAngY(0.0f), mIsLargeCamera(false), mIsFlipX(false), mMoveVecStopFrameH(0.0f), mMoveVecStopFrameV(0.0f) {
}

cCamImpNml::~cCamImpNml() {
    return;
}

void cCamImpNml::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    camOld.x = offset.x + camOld.x;
    camOld.y = offset.y + camOld.y;
    camOld.z = offset.z + camOld.z;
}

void cCamImpNml::initSub(MtVector3& cameraPos, MtVector3& targetPos, f32& angX, f32& angY) {
    mpParamNml = static_cast<const cCamExParamNml*>(getParam());
    if (mpParamNml->mIsTargetOwner) {
        if (mpC) {
            mpC->lookTarget(mResetAngX, mResetAngY);
        }
    }
    if (mpParamNml->mIsResetAngle || mpParamNml->mIsResetAngleDetail) {
        const uCoord* pTarget = getCameraTarget();
        if (pTarget) {
            angY = pTarget->getAngle().y + 3.14159274f;
            if (mpParamNml->mIsResetAngleDetail) {
                angY += mpParamNml->mResetDetailAngY * 0.0174532942f;
            }
            angY = nDDOMath::clampRadian(angY);
            angX = -7.5f * 0.0174532942f;
            if (mpParamNml->mIsResetAngleDetail) {
                angX += mpParamNml->mResetDetailAngX * 0.0174532942f;
            }
            angX = nDDOMath::clampRadian(angX);
        }
    }
    if (mpC) {
        mpC->setRotSpeedSclX(mpParamNml->mCtrlSpeedRateX);
    }
    mInterMoveVecRateH.initialize(0.0f, 0.0f, mpParamNml->mMoveVecInterRate);
    mMoveVecStopFrameH = 0.0f;
    mInterMoveVecRateV.initialize(0.0f, 0.0f, mpParamNml->mMoveVecInterRateV);
    mMoveVecStopFrameV = 0.0f;
    mIsLargeCamera = static_cast<aStage*>(sArea::getInstance()->getArea(2))->isLargeCamera();
    camOld = mpC->getIdealPosCam();
    mWallPushVecInter.initialize(MtVector3::Zero, MtVector3::Zero, 0.1f);
    mWallPushDistInter.initialize(0.0f, 0.0f, 0.25f);
    if ((cameraPos - targetPos).lengthSq() < 1.1920929e-07f) {
        nCameraGame::calcCameraPos(cameraPos, targetPos, angX, angY, getDistance());
    }
    mInterLockX.initialize(angX, 0.0f, mpParamNml->mTargetInterRateX * 0.1f);
    mInterLockY.initialize(angY, 0.0f, mpParamNml->mTargetInterRateY * 0.1f);
    mPlOfsInter.initialize(MtVector3::Zero, MtVector3::Zero, 0.25f);
    mInitAngX = angX;
    mInitAngY = angY;
    if (mpParamNml->mCameraTarget == nCameraGame::TARGET_TYPE_PLAYER && mpParamNml->mIsTargetFlipX) {
        uHuman* pPl = sPlayerManager::getInstance()->getMyPlayer();
        if (pPl) {
            const cGeneralPointPtr& gp = pPl->mpKeyCommand->getAttackLockOnTarget();
            const cGeneralPoint* pGp = gp.get();
            if (pGp) {
                MtVector3 cameraVecX = MtVector3::AxisY.outerProduct((cameraPos - targetPos).normalize());
                if (cameraVecX.lengthSq() > 1.1920929e-07f) {
                    MtVector3 vec = (pGp->mPos - cameraPos).normalize();
                    if (cameraVecX.innerProduct(vec) < 0.0f) {
                        mIsFlipX = true;
                    }
                }
            }
        }
    }
    moveSub(cameraPos, targetPos, angX, angY);
    if (mpC->getOldCameraType() == nCameraGame::TYPE_NML || mpC->getOldCameraType() == nCameraGame::TYPE_TPS) {
        initInterSpring(mpParamNml->mInterCamRate, mpParamNml->mMarginAdjPow);
    } else {
        initInterParam(mpParamNml->mInterCamRate, mpParamNml->mMarginAdjPow);
    }
}

void cCamImpNml::ctrlSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
    const cCamExParamNml* v1_0;
    if ((mpParamNml->mCtrlOption & 1u) != 0) {
        v1_0 = mpParamNml;
    } else {
        if (checkCameraReset()) {
            mpC->behindPlayer(mResetAngX, mResetAngY);
        }
        f32 aX;
        f32 aY;
        uCameraBase::calcAngle(aX, aY, mpC->mCameraPos, mpC->mTargetPos);
        cameraCtrl(!static_cast<sCameraExt*>(sCamera::getInstance())->mIsCtrlLStick);
        v1_0 = mpParamNml;
    }
    const f32 t0 = v1_0->mAngLimitXMax;
    float t1 = 0.017453294f;
    f32 v2_8;
    if ((angX) > (t0 * t1)) {
        angX = t0 * t1;
        v2_8 = t0 * t1;
    } else {
        v2_8 = angX;
    }
    if ((v1_0->mAngLimitXMin * 0.017453294f) > v2_8) {
        angX = v1_0->mAngLimitXMin * 0.017453294f;
    }
}

__attribute__((weak)) void cCamImpNml::moveSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
    DDON_STUB("cCamImpNml::moveSub")
    /* stub */
}

void cCamImpNml::interporateSub(MtVector3& cameraPos, MtVector3& targetPos) {
}

void cCamImpNml::adjustSub(MtVector3& cameraPos, MtVector3& targetPos, MtVector3& idealCam, MtVector3& idealTar) {
    mpC->dodgeScroll();
}

void cCamImpNml::finalSub() {
    if (mIsKeepAngle) {
        return;
    }
    mpC->mAngX = mInitAngX;
}

nCameraGame::CAMERA_TYPE cCamImpNml::getType() const {
    return nCameraGame::TYPE_NML;
}

MtObject* cCamImpNml::MyDTI::newInstance() const {
    return new (16u) cCamImpNml;
}

inline cCamImpNml::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamImpNml::MyDTI cCamImpNml::DTI("cCamImpNml", &::cCamImpBase::DTI, 496ul, 0u, 0u);

inline cCamExParamNml::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamExParamNml::MyDTI cCamExParamNml::DTI("cCamExParamNml", &::cCamExParam::DTI, 576ul, 0u, 0u);

inline cCamExParamNml2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamExParamNml2::MyDTI cCamExParamNml2::DTI("cCamExParamNml2", &::cCamExParamNml::DTI, 576ul, 0u, 0u);

