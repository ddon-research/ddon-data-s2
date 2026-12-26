// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uOfsMotionCamera.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cCamInterporate.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sPlayerManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uCamera.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uModel.h"
#include "../../XFramework/uMotionCamera.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uOfsMotionCamera::getDTI() const {
    return uOfsMotionCamera::DTI;
}

uOfsMotionCamera::uOfsMotionCamera() {
    mTargetOffset = MtVector3::Zero;
    mCameraOffset = MtVector3::Zero;
    mPlayerPos = MtVector3::Zero;
    mFrameSpeed = 0.0f;
    mOldFrame = 0.0f;
    mOption = 0u;
    mCutOld = 0u;
    mStartInterFrame = 0.0f;
    mEndInterFrame = 0.0f;
    mViewportNo = sCamera::VIEWPORT_0;
    mpOldCamera = sCamera::getInstance()->getCamera(sCamera::VIEWPORT_0);
    static_cast<sCameraExt*>(sCamera::getInstance())->setMotionCamera(this);
    mInterPower = 0.01f;
    mInterCam.initialize(mCameraPos, MtVector3::Zero, mInterPower);
    mInterTar.initialize(mTargetPos, MtVector3::Zero, mInterPower);
    mIsTargetReplace = false;
    mpEyeTarget = nullptr;
    mpLookTarget = nullptr;
    mpNewEyeTarget = nullptr;
    mpNewLookTarget = nullptr;
}

uOfsMotionCamera::~uOfsMotionCamera() {
    DDON_STUB("uOfsMotionCamera::~uOfsMotionCamera")
    /* stub */
}

void uOfsMotionCamera::setup() {
    this->cUnit::setup();
    if (sPlayerManager::getInstance() != nullptr) {
        if (sPlayerManager::getInstance()->mpMyPlayer != nullptr) {
            if (mStartInterFrame > 0.0f) {
                if (mpOldCamera != nullptr) {
                    mChInter.initializeAll(mpOldCamera->mCameraPos, mpOldCamera->mTargetPos, mpOldCamera->mCameraUp, mpOldCamera->getFov(), mStartInterFrame, 0.01f);
                    mPlayerPos = sPlayerManager::getInstance()->getMyPlayer()->getWorldPos();
                }
            }
        }
    }
    calcAdjustVector(mTargetOffset, 1u);
    calcAdjustVector(mCameraOffset, 2u);
}

void uOfsMotionCamera::createProperty(MtPropertyList& s) {
    this->uMotionCamera::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mAdjustParamList", static_cast<MtObject*>(&mAdjustParamList[0]), 32u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mOption", &mOption, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStartInterFrame", &mStartInterFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEndInterFrame", &mEndInterFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInterPower", &mInterPower, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsTargetReplace", &mIsTargetReplace, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpEyeTarget", reinterpret_cast<MtObject* *>(&mpEyeTarget), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpLookTarget", reinterpret_cast<MtObject* *>(&mpLookTarget), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpNewEyeTarget", reinterpret_cast<MtObject* *>(&mpNewEyeTarget), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpNewLookTarget", reinterpret_cast<MtObject* *>(&mpNewLookTarget), 0u, 0u);
}

MtUI* uOfsMotionCamera::createUI(MtProperty& prop) {
    return this->uMotionCamera::createUI(prop);
}

__attribute__((weak)) void uOfsMotionCamera::move() {
    DDON_STUB("uOfsMotionCamera::move")
    /* stub */
}

__attribute__((weak)) void uOfsMotionCamera::moveAfter() {
    DDON_STUB("uOfsMotionCamera::moveAfter")
    /* stub */
}

void uOfsMotionCamera::kill() {
    static_cast<sCameraExt*>(sCamera::getInstance())->cancelMotionCamera(mEndInterFrame);
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) != 0) {
        return;
    }
    if ((mBeFlag - 1u) <= 1u) {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
    }
}

__attribute__((weak)) void uOfsMotionCamera::calcAdjustVector(MtVector3& out, u32 flag) {
    DDON_STUB("uOfsMotionCamera::calcAdjustVector")
    /* stub */
}

inline uOfsMotionCamera::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uOfsMotionCamera::MyDTI uOfsMotionCamera::DTI("uOfsMotionCamera", &::uMotionCamera::DTI, 1648ul, 0u, 0u);

MtObject* uOfsMotionCamera::MyDTI::newInstance() const {
    return new (16u) uOfsMotionCamera;
}

const MtDTI& uOfsMotionCamera::cAdjustParam::getDTI() const {
    return uOfsMotionCamera::cAdjustParam::DTI;
}

uOfsMotionCamera::cAdjustParam::~cAdjustParam() {
}

void uOfsMotionCamera::cAdjustParam::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mAdjustTarget", &mAdjustTarget, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpTarget", reinterpret_cast<MT_MFUNC>(&::uOfsMotionCamera::cAdjustParam::getTargetMdl), reinterpret_cast<MT_MFUNC>(&::uOfsMotionCamera::cAdjustParam::setTargetMdl), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "mJointNo", reinterpret_cast<MT_MFUNC>(&::uOfsMotionCamera::cAdjustParam::getAdjustJointNo), reinterpret_cast<MT_MFUNC>(&::uOfsMotionCamera::cAdjustParam::setAdjustJointNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mAdjWeight", &mAdjWeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJointNum", &mJointNum, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "mJointNoList", reinterpret_cast<MT_MFUNC>(&::uOfsMotionCamera::cAdjustParam::getJointNoList), reinterpret_cast<MT_MFUNC>(&::uOfsMotionCamera::cAdjustParam::setJointNoList), 161u, reinterpret_cast<MT_MFUNC>(&::uOfsMotionCamera::cAdjustParam::getJointNoListCount), reinterpret_cast<MT_MFUNC>(&::uOfsMotionCamera::cAdjustParam::setJointNoListCount));
    s << MtProperty(static_cast<MtObject*>(this), "mOrgJointPos", &mOrgJointPos, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJointSubVec", &mJointSubVec, 1u, 0u);
}

MtUI* uOfsMotionCamera::cAdjustParam::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

__attribute__((weak)) void uOfsMotionCamera::cAdjustParam::calcAdjustVector() {
    DDON_STUB("uOfsMotionCamera::cAdjustParam::calcAdjustVector")
    /* stub */
}

static auto ddon_emit_0x01b09840 __attribute__((used)) = &uOfsMotionCamera::cAdjustParam::setTargetMdl;

static auto ddon_emit_0x01b09810 __attribute__((used)) = &uOfsMotionCamera::cAdjustParam::getTargetMdl;

static auto ddon_emit_0x01b09850 __attribute__((used)) = &uOfsMotionCamera::cAdjustParam::setAdjustJointNo;

static auto ddon_emit_0x01b09820 __attribute__((used)) = &uOfsMotionCamera::cAdjustParam::getAdjustJointNo;

s32 uOfsMotionCamera::cAdjustParam::getJointNoList(s32 no) {
    return mJointNoList[no];
}

void uOfsMotionCamera::cAdjustParam::setJointNoList(s32 no, s32 value) {
}

s32 uOfsMotionCamera::cAdjustParam::getJointNoListCount() {
    return mJointNum + 1;
}

void uOfsMotionCamera::cAdjustParam::setJointNoListCount(s32 no) {
}

inline uOfsMotionCamera::cAdjustParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uOfsMotionCamera::cAdjustParam::MyDTI uOfsMotionCamera::cAdjustParam::DTI("uOfsMotionCamera::cAdjustParam", &::MtObject::DTI, 160ul, 0u, 0u);

MtObject* uOfsMotionCamera::cAdjustParam::MyDTI::newInstance() const {
    return new (16u) uOfsMotionCamera::cAdjustParam;
}

