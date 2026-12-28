// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include <ymath.h>
#include "cCameraGamePhoto.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtEaseCurve.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtString.h"
#include "cpCharacterEdit.h"
#include "../../generated/shared/nCameraGame.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "sInputManager.h"
#include "../../XFramework/sKeyboard.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sMouse.h"
#include "sMouseExt.h"
#include "../../XFramework/sPad.h"
#include "sPadExt.h"
#include "sPlayerManager.h"
#include "../../XFramework/uCamera.h"
#include "uCameraBase.h"
#include "uCameraGame.h"
#include "../../XFramework/uCoord.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cCamExParamPhoto::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cCamExParamPhoto::DTI)->memFree(p_addr);
}

MtObject* cCamImpPhoto::MyDTI::newInstance() const {
    return new (16u) cCamImpPhoto;
}

MtObject* cCamExParamPhoto::MyDTI::newInstance() const {
    return new (16u) cCamExParamPhoto;
}

void* cCamExParamPhoto::operator new(size_t sz, u32 align) {
    return cCamExParamPhoto::getAllocator()->memAlloc(sz, align, cCamExParamPhoto::DTI.getID());
}

cCamImpPhoto::~cCamImpPhoto() {
}

void cCamImpPhoto::initSub(MtVector3& cameraPos, MtVector3& targetPos, f32& angX, f32& angY) {
    f32 j0;
    f32 j1;
    f32 j2;
    mpParamPhoto = static_cast<const cCamExParamPhoto*>(getParam());
    const f32 t0 = getParam()->mDistance;
    mPhotoDistance = t0;
    mPhotoDistanceOld = mPhotoDistance;
    f32 t1 = cameraPos.x;
    f32 t2 = cameraPos.y;
    f32 t3 = cameraPos.z;
    if (1.1920929e-7f > ((((t1 - targetPos.x) * (t1 - targetPos.x)) + ((t2 - targetPos.y) * (t2 - targetPos.y))) + ((t3 - targetPos.z) * (t3 - targetPos.z)))) {
        nCameraGame::calcCameraPos(cameraPos, targetPos, angX, angY, t0);
        f32 t4 = cameraPos.x;
        f32 t5 = cameraPos.y;
        f32 t6 = cameraPos.z;
        j0 = t4;
        j1 = t5;
        j2 = t6;
    } else {
        j0 = t1;
        j1 = t2;
        j2 = t3;
    }
    mInitAngX = angX;
    mInitAngY = angY;
    mAngYOld = angY;
    mAngXOld = angX;
    mCamPosOld.x = j0;
    mCamPosOld.y = j1;
    mCamPosOld.z = j2;
    mCamPosOld.pad_ = 0.0f;
    mTarPosOld.x = targetPos.x;
    mTarPosOld.y = targetPos.y;
    mTarPosOld.z = targetPos.z;
    mTarPosOld.pad_ = 0.0f;
    f32 t7 = static_cast<sCameraExt*>(sCamera::getInstance())->getCameraOffsetX();
    mPhotoOffsetXOld = t7;
    mPhotoOffsetX = mPhotoOffsetXOld;
    mPhotoOffsetYOld = 0.0f;
    mPhotoOffsetY = 0.0f;
    moveSub(cameraPos, targetPos, angX, angY);
    nCameraGame::CAMERA_TYPE t8 = mpC->getOldCameraType();
    const f32 t9 = mpParamPhoto->mInterCamRate;
    const f32 t10 = mpParamPhoto->mMarginAdjPow;
    mIsInterporate = true;
    if (static_cast<unsigned int>(t8) <= 1) {
        mpC->initInterSpring(t9, t10);
    } else {
        mpC->initInterParam(t9, t10);
    }
}

void cCamImpPhoto::ctrlSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
    mPhotoMoveType = PHOTO_MOVE_TYPE_NORMAL;
    mAngYOld = angY;
    mAngXOld = angX;
    bool isCtrl = true;
    if ((mpParamPhoto->mCtrlOption & 1) != 0) {
        isCtrl = false;
    }
    if (isCtrl) {
        if (static_cast<sCameraExt*>(sCamera::getInstance())->isPhotoMode()) {
            ctrlPhoto(idealCam);
            cameraCtrl(true);
            if (angX > mpParamPhoto->mAngLimitXMax * 0.0174532942f) {
                angX = mpParamPhoto->mAngLimitXMax * 0.0174532942f;
            }
            if (angX < mpParamPhoto->mAngLimitXMin * 0.0174532942f) {
                angX = mpParamPhoto->mAngLimitXMin * 0.0174532942f;
            }
            return;
        } else {
            bool isReset = false;
            if (sInputManager::getInstance()->getInputMode() != 1) {
                if ((static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getBtnInfoTrg() & 4u) != 0) {
                    isReset = true;
                }
            } else {
                if (sInputManager::getInstance()->getCustomKeyTrigger(nKeyCustom::KEY_CUSTOM_CAMERA_RESET, 0) != 0) {
                    isReset = true;
                }
            }
            if (isReset) {
                mpC->behindPlayer(mResetAngX, mResetAngY);
            }
            f32 aX, aY;
            uCameraBase::calcAngle(aX, aY, mpC->getCameraPos(), mpC->getTargetPos());
            cameraCtrl(true);
        }
    }
    if (angX > mpParamPhoto->mAngLimitXMax * 0.0174532942f) {
        angX = mpParamPhoto->mAngLimitXMax * 0.0174532942f;
    }
    if (angX < mpParamPhoto->mAngLimitXMin * 0.0174532942f) {
        angX = mpParamPhoto->mAngLimitXMin * 0.0174532942f;
    }
}

__attribute__((weak)) void cCamImpPhoto::ctrlPhoto(MtVector3& camPos) {
    DDON_STUB("cCamImpPhoto::ctrlPhoto")
    /* stub */
}

__attribute__((weak)) void cCamImpPhoto::moveSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
    DDON_STUB("cCamImpPhoto::moveSub")
    /* stub */
}

void cCamImpPhoto::interporateSub(MtVector3& cameraPos, MtVector3& targetPos) {
}

void cCamImpPhoto::adjustSub(MtVector3& cameraPos, MtVector3& targetPos, MtVector3& idealCam, MtVector3& idealTar) {
    f32 t0 = cameraPos.x;
    f32 t1 = cameraPos.y;
    f32 t2 = cameraPos.z;
    if (mPhotoDistance > __builtin_sqrtf((((t0 - mPhotoTargetPos.x) * (t0 - mPhotoTargetPos.x)) + ((t1 - mPhotoTargetPos.y) * (t1 - mPhotoTargetPos.y))) + ((t2 - mPhotoTargetPos.z) * (t2 - mPhotoTargetPos.z)))) {
        mPhotoDistance = __builtin_sqrtf((((t0 - mPhotoTargetPos.x) * (t0 - mPhotoTargetPos.x)) + ((t1 - mPhotoTargetPos.y) * (t1 - mPhotoTargetPos.y))) + ((t2 - mPhotoTargetPos.z) * (t2 - mPhotoTargetPos.z)));
        if (40.0f > mPhotoDistance) {
            mPhotoDistance = 40.0f;
        }
    }
    mCamPosOld.x = t0;
    mCamPosOld.y = t1;
    mCamPosOld.z = t2;
    mCamPosOld.pad_ = 0.0f;
    mTarPosOld.x = targetPos.x;
    mTarPosOld.y = targetPos.y;
    mTarPosOld.z = targetPos.z;
    mTarPosOld.pad_ = 0.0f;
}

void cCamImpPhoto::finalSub() {
    if (mIsKeepAngle) {
        return;
    }
    mpC->mAngX = mInitAngX;
}

void cCamImpPhoto::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
}

const MtDTI& cCamImpPhoto::getDTI() const {
    return cCamImpPhoto::DTI;
}

nCameraGame::CAMERA_TYPE cCamImpPhoto::getType() const {
    return nCameraGame::TYPE_PHOTO;
}

void cCamExParamPhoto::createProperty(MtPropertyList& s) {
    createPropertyCommon(s);
    createPropertyCameraTarget(s);
    createPropertyCoord(s);
    createPropertyInterporate(s);
    createPropertyCtrl(s);
    createPropertyChangeInterporate(s);
    createPropertyAdjust(s);
    createPropertyEx(s);
}

const MtDTI& cCamExParamPhoto::getDTI() const {
    return cCamExParamPhoto::DTI;
}

cCamImpBase* cCamExParamPhoto::createCamImpInstance(uCameraGame* pCamera) const {
    cCamImpPhoto* t1 = new (16) cCamImpPhoto();
    constexpr size_t t2 = 0x20;
    constexpr size_t t3 = 0x8;
    // workaround
    *reinterpret_cast<const cCamExParam**>(reinterpret_cast<u8*>(t1) + t2) = this;
    *reinterpret_cast<uCameraGame**>(reinterpret_cast<u8*>(t1) + t3) = pCamera;
    return t1;
}

void cCamExParamPhoto::copy(const cCamExParam* pParam) {
    this->cCamExParam::copy(pParam);
}

inline cCamImpPhoto::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamImpPhoto::MyDTI cCamImpPhoto::DTI("cCamImpPhoto", &::cCamImpBase::DTI, 320ul, 0u, 0u);

inline cCamExParamPhoto::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamExParamPhoto::MyDTI cCamExParamPhoto::DTI("cCamExParamPhoto", &::cCamExParam::DTI, 480ul, 0u, 0u);

