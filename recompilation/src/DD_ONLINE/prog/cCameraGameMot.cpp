// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <system_error>
#include <ymath.h>
#include "cCameraGameMot.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtEaseCurve.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cCamInterporate.h"
#include "../../XFramework/cUnit.h"
#include "cpCharacterEdit.h"
#include "../../generated/shared/nCameraGame.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rCameraList.h"
#include "rCameraParamList.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sPlayerManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uCamera.h"
#include "uCameraBase.h"
#include "uCameraGame.h"
#include "../../XFramework/uCoord.h"
#include "uHuman.h"
#include "../../XFramework/uMotionCamera.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cCamExParamMot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cCamExParamMot::DTI)->memFree(p_addr);
}

inline cCamExParamMot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamExParamMot::MyDTI cCamExParamMot::DTI("cCamExParamMot", &::cCamExParam::DTI, 480ul, 0u, 0u);

inline cCamImpMot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamImpMot::MyDTI cCamImpMot::DTI("cCamImpMot", &::cCamImpBase::DTI, 704ul, 0u, 0u);

inline cCamImpMotTar::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamImpMotTar::MyDTI cCamImpMotTar::DTI("cCamImpMotTar", &::cCamImpMot::DTI, 832ul, 0u, 0u);

__attribute__((weak)) MtObject* cCamExParamMot::MyDTI::newInstance() const {
    DDON_STUB("cCamExParamMot::MyDTI::newInstance")
    return nullptr;
}

void* cCamExParamMot::operator new(size_t sz, u32 align) {
    return cCamExParamMot::getAllocator()->memAlloc(sz, align, cCamExParamMot::DTI.getID());
}

MtObject* cCamImpMot::MyDTI::newInstance() const {
    return new (16u) cCamImpMot;
}

cCamImpMot::~cCamImpMot() {
}

void cCamImpMot::initSub(MtVector3& cameraPos, MtVector3& targetPos, f32& angX, f32& angY) {
    mpParamMot = static_cast<const cCamExParamMot*>(getParam());
    updateInitMat(true);
    uHuman* pPlayerBase = sPlayerManager::getInstance()->getMyPlayer();
    if (pPlayerBase != nullptr) {
        if (mpParamMot->mOptionFlag & cCamExParamMot::OP_PL_EDIT_ADJ_CAM) {
            calcHumanEditAdjustVec(pPlayerBase, mAdjVecCam);
        }
        if (mpParamMot->mOptionFlag & cCamExParamMot::OP_PL_EDIT_ADJ_TAR) {
            calcHumanEditAdjustVec(pPlayerBase, mAdjVecTar);
        }
    }
    mMotCamera.setCameraList(mpParamMot->mprCameraParamList->getCameraListResource());
    mMotCamera.setCutNo(mpParamMot->mCutNo);
    mMotCamera.setFrame(mpParamMot->mStartFrame);
    moveSub(cameraPos, targetPos, angX, angY);
}

void cCamImpMot::updateInitMat(bool isRotate) {
        const uCoord* pTarget = getCameraTarget();
        if (pTarget != nullptr) {
            if (mpParamMot->mOptionFlag & cCamExParamMot::OP_CAM2TARGET_BASE) {
                if (isRotate) {
                    MtVector3 vec = mpC->getCameraPos() - pTarget->getWorldPos();
                    vec.y = 0.0f;
                    if (vec.lengthSq() <= FLT_EPSILON) {
                        vec = pTarget->getWorldMatrix(-1).m[2];
                    } else {
                        vec = vec.normalize();
                    }
                    if (!nDDOMath::calcRotateVectorZY(mInitMat, vec, MtVector3::AxisY, MtVector3::AxisX, pTarget->getWorldPos())) {
                        mInitMat = pTarget->getWorldMatrix(-1);
                    }
                } else {
                    mInitMat.m[3] = MtVector4(pTarget->getWorldPos(), 1.0f);
                }
            } else {
                if (isRotate) {
                    mInitMat = pTarget->getWorldMatrix(-1);
                } else {
                    mInitMat.m[3] = MtVector4(pTarget->getWorldPos(), 1.0f);
                }
            }
        } else {
            mInitMat = MtMatrix::Identity;
        }
}

void cCamImpMot::ctrlSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
}

void cCamImpMot::moveSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
        if (!static_cast<sCameraExt*>(sCamera::getInstance())->gcfCk(sCameraExt::GCF_PAUSE)) {
            f32 workRate = mpC->getCameraWorkRate();
            mMotCamera.setDeltaTime(workRate);
            mMotCamera.move();
        } else {
            static_cast<sCameraExt*>(sCamera::getInstance())->gcfOff(sCameraExt::GCF_PAUSE);
        }
        if (mpParamMot->mCameraTarget == nCameraGame::TARGET_TYPE_WORLD) {
            idealCam = mMotCamera.getCameraPos() + sWorldOffset::getInstance()->getWorldAbsoluteOffset();
            idealTar = mMotCamera.getTargetPos() + sWorldOffset::getInstance()->getWorldAbsoluteOffset();
        } else {
            idealCam = mMotCamera.getCameraPos();
            idealTar = mMotCamera.getTargetPos();
        }
        bool isStayInit = (mpParamMot->mOptionFlag & cCamExParamMot::OP_STAY_INIT) != 0;
        if (isStayInit) {
            if (mpC->isInter() && (mpParamMot->mOptionFlag & cCamExParamMot::OP_FOLLOW_INTER)) {
                updateInitMat(false);
            }
            MtVector3 cameraUp = MtVector3::AxisY;
            idealCam = idealCam.transform(mInitMat);
            idealTar = idealTar.transform(mInitMat);
            cameraUp = cameraUp.transform(mInitMat);
        } else {
            const uCoord* pTarget = getCameraTarget();
            MtVector3 cameraUp = MtVector3::AxisY;
            if (pTarget != nullptr) {
                idealCam = idealCam.transform(pTarget->getWorldMatrix(-1));
                idealTar = idealTar.transform(pTarget->getWorldMatrix(-1));
                cameraUp = cameraUp.transform(pTarget->getWorldMatrix(-1));
            }
        }
        idealCam += mAdjVecCam;
        idealTar += mAdjVecTar;
        mpC->setRoll(mMotCamera.getRoll());
        f32 fov = mMotCamera.getFov();
        if (mMotCamera.getCameraList() != nullptr) {
            const rCameraList::CAMERA_INFO* pCameraInfo = mMotCamera.getCameraList()->getCameraInfo(mpParamMot->mCutNo);
            if (pCameraInfo != nullptr && pCameraInfo->fovtype == 1) {
                fov = atan(tan(fov * 0.017453294f * 0.5f) * sCameraExt::CINESCO_SCREEN_RECT_V_RATIO) * 57.295776f * 2.0f;
            }
        }
        mpC->setFov(fov);
        if (mpParamMot->mOptionFlag & cCamExParamMot::OP_END_MOTION) {
            if (mMotCamera.getFrame() >= mMotCamera.getFrameMax() - 1.0f) {
                mIsActEnd = true;
            }
        }
}

void cCamImpMot::interporateSub(MtVector3& cameraPos, MtVector3& targetPos) {
    uCameraGame* t0 = mpC;
    cameraPos = t0->mIdealPosCam;
    targetPos = t0->mIdealPosTar;
}

void cCamImpMot::adjustSub(MtVector3& cameraPos, MtVector3& targetPos, MtVector3& idealCam, MtVector3& idealTar) {
    mpC->dodgeScroll();
}

void cCamImpMot::finalSub() {
}

void cCamImpMot::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mInitMat.m[3] += MtVector4(offset, 0.0f);
}

MtObject* cCamImpMotTar::MyDTI::newInstance() const {
    return new (16u) cCamImpMotTar;
}

cCamImpMotTar::~cCamImpMotTar() {
}

__attribute__((weak)) void cCamImpMotTar::initSub(MtVector3& cameraPos, MtVector3& targetPos, f32& angX, f32& angY) {
    DDON_STUB("cCamImpMotTar::initSub")
    /* stub */
}

void cCamImpMotTar::ctrlSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
}

__attribute__((weak)) void cCamImpMotTar::moveSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
    DDON_STUB("cCamImpMotTar::moveSub")
    /* stub */
}

void cCamImpMotTar::interporateSub(MtVector3& cameraPos, MtVector3& targetPos) {
    uCameraGame* t0 = mpC;
    cameraPos = t0->mIdealPosCam;
    targetPos = t0->mIdealPosTar;
}

void cCamImpMotTar::adjustSub(MtVector3& cameraPos, MtVector3& targetPos, MtVector3& idealCam, MtVector3& idealTar) {
    mpC->dodgeScroll();
}

void cCamImpMotTar::finalSub() {
}

void cCamImpMotTar::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mInterLockPos.mNow.x = offset.x + mInterLockPos.mNow.x;
    mInterLockPos.mNow.y = offset.y + mInterLockPos.mNow.y;
    mInterLockPos.mNow.z = offset.z + mInterLockPos.mNow.z;
}

void cCamExParamMot::copy(const cCamExParam* pParam) {
    this->cCamExParam::copy(pParam);
    const cCamExParamMot* pParamMot = static_cast<const cCamExParamMot*>(pParam);
    mCutNo = pParamMot->mCutNo;
    mStartFrame = pParamMot->mStartFrame;
    mOptionFlag = pParamMot->mOptionFlag;
}

void cCamExParamMot::createProperty(MtPropertyList& s) {
    createPropertyCommon(s);
    createPropertyCameraTarget(s);
    createPropertyCoord(s);
    createPropertyInterporate(s);
    createPropertyCtrl(s);
    createPropertyChangeInterporate(s);
    createPropertyAdjust(s);
    createPropertyEx(s);
    s << MtProperty(static_cast<MtObject*>(this), "mCutNo", &mCutNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStartFrame", &mStartFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOptionFlag", &mOptionFlag, 0u, 0u);
}

const MtDTI& cCamExParamMot::getDTI() const {
    return cCamExParamMot::DTI;
}

cCamImpBase* cCamExParamMot::createCamImpInstance(uCameraGame* pCamera) const {
    // workaround
    cCamImpBase* pImp = new (::MtMemoryAllocator::getAllocator(::cCamImpMot::DTI)->memAlloc(sizeof(cCamImpMot), 16u, ::cCamImpMot::DTI.getID())) cCamImpMot();
    // workaround
    *reinterpret_cast<const cCamExParam**>(reinterpret_cast<char*>(pImp) + 0x20) = this;
    // workaround
    *reinterpret_cast<uCameraGame**>(reinterpret_cast<char*>(pImp) + 0x8) = pCamera;
    return pImp;
}

const MtDTI& cCamImpMot::getDTI() const {
    return cCamImpMot::DTI;
}

nCameraGame::CAMERA_TYPE cCamImpMot::getType() const {
    return nCameraGame::TYPE_MOT;
}

const MtDTI& cCamImpMotTar::getDTI() const {
    return cCamImpMotTar::DTI;
}

nCameraGame::CAMERA_TYPE cCamImpMotTar::getType() const {
    return nCameraGame::TYPE_MOT_T;
}

