// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include <ymath.h>
#include "cCameraGameTps.h"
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
#include "../../XFramework/cUnit.h"
#include "cpCharacterEdit.h"
#include "../../generated/shared/nCameraGame.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "../../XFramework/sMain.h"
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

inline void cCamExParamTps::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cCamExParamTps::DTI)->memFree(p_addr);
}

inline cCamExParamTps::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamExParamTps::MyDTI cCamExParamTps::DTI("cCamExParamTps", &::cCamExParam::DTI, 496ul, 0u, 0u);

inline void cCamExParamTps2::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cCamExParamTps2::DTI)->memFree(p_addr);
}

inline cCamExParamTps2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamExParamTps2::MyDTI cCamExParamTps2::DTI("cCamExParamTps2", &::cCamExParamTps::DTI, 496ul, 0u, 0u);

inline cCamImpTps::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamImpTps::MyDTI cCamImpTps::DTI("cCamImpTps", &::cCamImpBase::DTI, 264ul, 0u, 0u);

alignas(4) unsigned char cCamImpTps_maxSpeedCurveX_bytes[64] __asm__("_ZN10cCamImpTps14maxSpeedCurveXE") = {0x00, 0x00, 0x00, 0x00, 0x44, 0x6f, 0x89, 0x3e, 0xa6, 0x64, 0x25, 0x3f, 0x89, 0x0b, 0x5c, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xd2, 0x3a, 0x5a, 0x3e, 0x55, 0x32, 0x04, 0x3f, 0x2a, 0x8d, 0x54, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f};

alignas(4) unsigned char cCamImpTps_maxSpeedCurveY_bytes[64] __asm__("_ZN10cCamImpTps14maxSpeedCurveYE") = {0x00, 0x00, 0x00, 0x00, 0x6a, 0x50, 0x04, 0x3e, 0xa3, 0x1f, 0xfd, 0x3e, 0xa1, 0xda, 0x54, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xbc, 0xcd, 0xfb, 0x3d, 0xd2, 0x3a, 0xda, 0x3e, 0xb1, 0xa3, 0x4d, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f};

MtObject* cCamExParamTps::MyDTI::newInstance() const {
    return new (16u) cCamExParamTps;
}

void* cCamExParamTps::operator new(size_t sz, u32 align) {
    return cCamExParamTps::getAllocator()->memAlloc(sz, align, cCamExParamTps::DTI.getID());
}

MtObject* cCamExParamTps2::MyDTI::newInstance() const {
    return new (16u) cCamExParamTps2;
}

void* cCamExParamTps2::operator new(size_t sz, u32 align) {
    return cCamExParamTps2::getAllocator()->memAlloc(sz, align, cCamExParamTps2::DTI.getID());
}

MtObject* cCamImpTps::MyDTI::newInstance() const {
    return new (16u) cCamImpTps;
}

cCamImpTps::~cCamImpTps() {
}

void cCamImpTps::createProperty(MtPropertyList& s) {
}

void cCamImpTps::initSub(MtVector3& cameraPos, MtVector3& targetPos, f32& angX, f32& angY) {
    mpParamTps = static_cast<const cCamExParamTps*>(getParam());
    mIsLargeCamera = static_cast<aStage*>(sArea::getInstance()->getArea(2))->isLargeCamera();
    if (mpParamTps->mIsResetAngle || mpParamTps->mIsResetAngleDetail) {
        const uCoord* pTarget = getCameraTarget();
        if (pTarget != nullptr) {
            angY = pTarget->getAngle().y + 3.14159265f;
        } else {
            angY = 3.14159265f;
        }
        if (mpParamTps->mIsResetAngleDetail) {
            angY += mpParamTps->mResetDetailAngY * 0.01745329424f;
        }
        angY = nDDOMath::clampRadian(angY);
        angX = -7.5f * 0.01745329424f;
        if (mpParamTps->mIsResetAngleDetail) {
            angX += mpParamTps->mResetDetailAngX * 0.01745329424f;
        }
        angX = nDDOMath::clampRadian(angX);
    }
    mInitAngY = angY;
    mpC->setRotSpeedSclX(mpParamTps->ctrlSpeed * 0.42f);
    mpC->setRotSpeedSclY(mpParamTps->ctrlSpeed * 0.42f);
    moveSub(cameraPos, targetPos, angX, angY);
    if (mpC->getOldCameraType() == nCameraGame::TYPE_NML || mpC->getOldCameraType() == nCameraGame::TYPE_TPS) {
        initInterSpring(mpParamTps->mInterCamRate, mpParamTps->mMarginAdjPow);
    } else {
        initInterParam(mpParamTps->mInterCamRate, mpParamTps->mMarginAdjPow);
    }
    mMaxSpeedFrameX = 0.0f;
    mMaxSpeedFrameY = 0.0f;
    mIsResetAngle = mpParamTps->mIsResetAngle;
    mIsResetAngleDetail = mpParamTps->mIsResetAngleDetail;
    mResetDetailAngX = mpParamTps->mResetDetailAngX;
    mResetDetailAngY = mpParamTps->mResetDetailAngY;
}

void cCamImpTps::ctrlSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
    if ((mpParamTps->mIsResetAngle || mpParamTps->mIsResetAngleDetail) && !mFirstInter) {
        if (mpC->isInter()) {
            return;
        }
        mFirstInter = true;
    }
    if (fabs(mpC->getCtrlXValue()) > 0.7f) {
        f32 rate = mMaxSpeedFrameX / 18.0f;
        rate = rate < 1.0f ? rate : 1.0f;
        f32 scl = maxSpeedCurveX.getValue(rate) * 1.2f + 1.0f;
        mpC->setRotSpeedSclX(scl * 0.42f * mpParamTps->ctrlSpeed);
        mMaxSpeedFrameX += sWorkRate::getInstance()->calc(1);
    } else {
        mpC->setRotSpeedSclX(mpParamTps->ctrlSpeed * 0.42f);
        mMaxSpeedFrameX = 0.0f;
    }
    if (fabs(mpC->getCtrlYValue()) > 0.7f) {
        f32 rate = mMaxSpeedFrameY / 28.0f;
        rate = rate < 1.0f ? rate : 1.0f;
        f32 scl = maxSpeedCurveY.getValue(rate) * 1.2f + 1.0f;
        mpC->setRotSpeedSclY(scl * 0.42f * mpParamTps->ctrlSpeed);
        mMaxSpeedFrameY += sWorkRate::getInstance()->calc(1);
    } else {
        mpC->setRotSpeedSclY(mpParamTps->ctrlSpeed * 0.42f);
        mMaxSpeedFrameY = 0.0f;
    }
    if (static_cast<sCameraExt*>(sCamera::getInstance())->getRecoilFrameX() > 0.0f) {
        mRecoilFrameX = 0.0f;
        mRecoilFrameMaxX = static_cast<sCameraExt*>(sCamera::getInstance())->getRecoilFrameX();
        mRecoilScaleX = static_cast<sCameraExt*>(sCamera::getInstance())->getRecoilScaleX();
        mIsRecoilMoveX = true;
    }
    if (static_cast<sCameraExt*>(sCamera::getInstance())->getRecoilFrameY() > 0.0f) {
        mRecoilFrameY = 0.0f;
        mRecoilFrameMaxY = static_cast<sCameraExt*>(sCamera::getInstance())->getRecoilFrameY();
        mRecoilScaleY = static_cast<sCameraExt*>(sCamera::getInstance())->getRecoilScaleY();
        mIsRecoilMoveY = true;
    }
    if (!(mpParamTps->mCtrlOption & 1)) {
        if (!sPlayerManager::getInstance()->getMyPlayer()->isBowAim() && !sPlayerManager::getInstance()->getMyPlayer()->isObjStatus(256)) {
            if (checkCameraReset()) {
                mpC->behindPlayer(mResetAngX, mResetAngY);
            }
        }
        cameraCtrl(!static_cast<sCameraExt*>(sCamera::getInstance())->isCtrlLStick());
    }
    cCamImpTps* t0;
    t0->recoilMove(angX, mRecoilValueX, mIsRecoilMoveX, mRecoilScaleX, mRecoilFrameX, mRecoilFrameMaxX);
    t0->recoilMove(angY, mRecoilValueY, mIsRecoilMoveY, mRecoilScaleY, mRecoilFrameY, mRecoilFrameMaxY);
    if (angX > mpParamTps->mAngLimitXMax * 0.01745329424f) {
        angX = mpParamTps->mAngLimitXMax * 0.01745329424f;
    }
    if (angX < mpParamTps->mAngLimitXMin * 0.01745329424f) {
        angX = mpParamTps->mAngLimitXMin * 0.01745329424f;
    }
    if (mpParamTps->isFollowAngle) {
        const uCoord* pTarget = getCameraTarget();
        f32 initY = 0.0f;
        if (pTarget != nullptr) {
            initY = pTarget->getAngle().y;
        }
        mInitAngY = nDDOMath::clampRadian(initY + 3.14159265f);
    }
    if (mpParamTps->isUseLimit) {
        MtVector3 nowVec;
        MtMatrix mat;
        mat.setRotateY(angY);
        f32 limit = mpParamTps->limitDeg * 0.01745329424f;
        f32 nowAngY = angY - mInitAngY;
        if (nowAngY > 3.14159265f) {
            nowAngY -= 6.2831853f;
        } else if (nowAngY < -3.14159265f) {
            nowAngY += 6.2831853f;
        }
        if (nowAngY < -limit) {
            angY = nDDOMath::clampRadian(mInitAngY - limit);
        } else if (nowAngY > limit) {
            angY = nDDOMath::clampRadian(mInitAngY + limit);
        }
    }
}

void cCamImpTps::recoilMove(f32& ang, f32& value, bool& isMove, f32& scale, f32& frame, f32 frameMax) {
    if (isMove) {
        ang = nDDOMath::clampRadian(ang - value);
        if (frameMax > FLT_EPSILON) {
            f32 rate = frame / frameMax;
            rate = rate < 1.0f ? rate : 1.0f;
            f32 deltaTime;
            uHuman* pPl = sPlayerManager::getInstance()->getMyPlayer();
            if (pPl != nullptr) {
                deltaTime = pPl->getDeltaTime();
            } else {
                deltaTime = sMain::getInstance()->getDeltaTime();
            }
            value = nDDOMath::clampRadian(deltaTime * ((static_cast<sCameraExt*>(sCamera::getInstance())->getRecoilCurve().getValue(rate) - 0.5f) * scale * 0.0174532942f));
            ang = nDDOMath::clampRadian(ang + value);
            if (frame < frameMax) {
                frame += deltaTime;
                return;
            }
        }
        isMove = false;
        value = 0.0f;
    }
}

void cCamImpTps::moveSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
    idealTar = getCameraTargetPos();
    f32 height = mpParamTps->mHeight;
    if (mpParamTps->mCameraTarget == nCameraGame::TARGET_TYPE_PLAYER) {
        if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
            f32 scale = 0.0f;
            if (!mpParamTps->isNoHeightCorrect) {
                cpCharacterEdit* pEdit = sPlayerManager::getInstance()->getMyPlayer()->mpCharacterEdit;
                if (pEdit != nullptr) {
                    scale = pEdit->getHeightScale();
                    scale = scale * 180.0f - 180.0f;
                }
            }
            height += scale;
        }
    }
    idealTar.y += height;
    const uCoord* pModel = getCameraTarget();
    if (pModel != nullptr) {
        if (mpParamTps->mOffsetZ > 0.0f || mpParamTps->mOffsetZ < 0.0f) {
            MtVector3 vec = pModel->getWorldPos() - idealCam;
            MtMatrix mat;
            MtVector3 vecUp2 = MtVector3(pModel->getWorldMatrix(-1).m[2]);
            if (nDDOMath::calcRotateVectorYZ(mat, MtVector3::AxisY, vec, vecUp2, MtVector3::Zero)) {
                vec = -mat.m[2];
                vec *= mpParamTps->mOffsetZ;
                idealTar += vec;
            }
        }
    }
    MtMatrix mat;
    mat.setRotateX(angX);
    mat.mulRotateY(angY);
    mat.m[0].setLength(mpParamTps->mOffsetX);
    idealTar += MtVector3(mat.m[0]);
    if (static_cast<sCameraExt*>(sCamera::getInstance())->isBehindPlayer()) {
        mpC->behindPlayer(mResetAngX, mResetAngY);
        static_cast<sCameraExt*>(sCamera::getInstance())->resetBehindPlayer();
    }
    if (!mpC->isAngInterEnd()) {
        nCameraGame::calcCameraPos(idealCam, idealTar, angX, angY, getDistance());
        angX = mResetAngX;
        angY = mResetAngY;
    } else {
        nCameraGame::calcCameraPos(idealCam, idealTar, angX, angY, getDistance());
    }
    uHuman* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl != nullptr) {
        if (pPl->isObjStatus(0x8030)) {
            sCollision::Param param(0x7FFFFFFF, 0x3FFFFFFF, nullptr, 0, 10, nullptr, true, 1, 0, true);
            param.setCollisionTarget(1, 0x20872020, 1, true);
            MtSphere sph(MtVector3::Zero, 80.0f);
            sCollision::TriangleInfo CollisionResult;
            sCollision::getInstance()->adjustPosition_mv(idealCam, mpC->getCameraPosOld(), sph, param);
        }
    }
}

void cCamImpTps::interporateSub(MtVector3& cameraPos, MtVector3& targetPos) {
}

void cCamImpTps::adjustSub(MtVector3& cameraPos, MtVector3& targetPos, MtVector3& idealCam, MtVector3& idealTar) {
    mpC->dodgeScroll();
}

void cCamImpTps::finalSub() {
    f32 angX;
    f32 angY;
    if (!mIsResetAngle) {
        if (mIsResetAngleDetail) {
            uCameraBase::calcAngle(angX, angY, mpC->mCameraPos, mpC->mTargetPos);
            mpC->mAngX = angX;
            mpC->mAngY = angY;
        }
    } else {
        uCameraBase::calcAngle(angX, angY, mpC->mCameraPos, mpC->mTargetPos);
        mpC->mAngX = angX;
        mpC->mAngY = angY;
    }
}

const MtDTI& cCamImpTps::getDTI() const {
    return cCamImpTps::DTI;
}

nCameraGame::CAMERA_TYPE cCamImpTps::getType() const {
    return nCameraGame::TYPE_TPS;
}

void cCamExParamTps2::createProperty(MtPropertyList& s) {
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
    s << MtProperty(static_cast<MtObject*>(this), "ctrlSpeed", &ctrlSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isUseLimit", &isUseLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "limitDeg", &limitDeg, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isFollowAngle", &isFollowAngle, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isNoHeightCorrect", &isNoHeightCorrect, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnableLargeCorrect", &mEnableLargeCorrect, 0u, 0u);
}

const MtDTI& cCamExParamTps2::getDTI() const {
    return cCamExParamTps2::DTI;
}

cCamImpBase* cCamExParamTps2::createCamImpInstance(uCameraGame* pCamera) const {
    cCamImpTps* t1 = new (16) cCamImpTps();
    constexpr size_t t2 = 0x20;
    constexpr size_t t3 = 0x8;
    // workaround
    *reinterpret_cast<const cCamExParam**>(reinterpret_cast<u8*>(t1) + t2) = this;
    *reinterpret_cast<uCameraGame**>(reinterpret_cast<u8*>(t1) + t3) = pCamera;
    return t1;
}

void cCamExParamTps2::copy(const cCamExParam* pParam) {
    cCamExParamTps::copy(pParam);
}

void cCamExParamTps::copy(const cCamExParam* pParam) {
    this->cCamExParam::copy(pParam);
    const cCamExParamTps* pParamTps = static_cast<const cCamExParamTps*>(pParam);
    mIsResetAngle = pParamTps->mIsResetAngle;
    mIsResetAngleDetail = pParamTps->mIsResetAngleDetail;
    mResetDetailAngX = pParamTps->mResetDetailAngX;
    mResetDetailAngY = pParamTps->mResetDetailAngY;
    ctrlSpeed = pParamTps->ctrlSpeed;
    isUseLimit = pParamTps->isUseLimit;
    limitDeg = pParamTps->limitDeg;
    isFollowAngle = pParamTps->isFollowAngle;
    isNoHeightCorrect = pParamTps->isNoHeightCorrect;
    mEnableLargeCorrect = pParamTps->mEnableLargeCorrect;
}

void cCamExParamTps::createProperty(MtPropertyList& s) {
    createPropertyCommon(s);
    createPropertyCameraTarget(s);
    createPropertyCoord(s);
    createPropertyInterporate(s);
    createPropertyCtrl(s);
    createPropertyChangeInterporate(s);
    createPropertyAdjust(s);
    createPropertyEx(s);
    s << MtProperty(static_cast<MtObject*>(this), "mIsResetAngle", &mIsResetAngle, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ctrlSpeed", &ctrlSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isUseLimit", &isUseLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "limitDeg", &limitDeg, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isFollowAngle", &isFollowAngle, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isNoHeightCorrect", &isNoHeightCorrect, 0u, 0u);
}

const MtDTI& cCamExParamTps::getDTI() const {
    return cCamExParamTps::DTI;
}

cCamImpBase* cCamExParamTps::createCamImpInstance(uCameraGame* pCamera) const {
    cCamImpBase* pImp = new (16) cCamImpTps();
    constexpr size_t t1 = 0x20;
    constexpr size_t t2 = 0x8;
    // workaround
    *reinterpret_cast<const cCamExParam**>(reinterpret_cast<u8*>(pImp) + t1) = this;
    *reinterpret_cast<uCameraGame**>(reinterpret_cast<u8*>(pImp) + t2) = pCamera;
    return pImp;
}

