// Reconstructed from the game's DWARF debug information.
#include <new>
#include <float.h>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "cCameraGameAnim.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtEaseCurve.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cCamInterporate.h"
#include "cContextInterface.h"
#include "cEditParam.h"
#include "../../generated/shared/nCameraGame.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rCharacterEdit.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sContextManager.h"
#include "sEventManager.h"
#include "../../XFramework/sMain.h"
#include "sPlayerManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uCamera.h"
#include "uCameraBase.h"
#include "uCameraGame.h"
#include "../../XFramework/uCoord.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

template <>
cCamExParamLockCore<cCamExParamAnim>::MyDTI cCamExParamLockCore<cCamExParamAnim>::DTI;
inline void cCamExParamAnimTar::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cCamExParamAnimTar::DTI)->memFree(p_addr);
}

void* cCamExParamAnimTar::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(cCamExParamAnimTar::DTI)->memAlloc(sz, align, cCamExParamAnimTar::DTI.getID());
}

const MtDTI& cCamExParamAnimTar::getDTI() const {
    return cCamExParamAnimTar::DTI;
}

cCamExParamAnimTar::~cCamExParamAnimTar() {
}

void cCamExParamAnimTar::createProperty(MtPropertyList& s) {
    this->::cCamExParamLockCore<cCamExParamAnim>::createProperty(s);
}

inline cCamExParamAnimTar::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

template <>
inline cCamExParamLockCore<cCamExParamAnim>::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

template <>
MtObject* cCamExParamLockCore<cCamExParamAnim>::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* cCamExParamAnimTar::MyDTI::newInstance() const {
    return new (16u) cCamExParamAnimTar;
}

const MtDTI& cCamExParamAnim::getDTI() const {
    return cCamExParamAnim::DTI;
}

void* cCamExParamAnim::operator new(size_t sz, u32 align) {
    return cCamExParamAnim::getAllocator()->memAlloc(sz, align, cCamExParamAnim::DTI.getID());
}

inline void cCamExParamAnim::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cCamExParamAnim::DTI)->memFree(p_addr);
}

void cCamExParamAnim::createProperty(MtPropertyList& s) {
    createPropertyCommon(s);
    createPropertyCameraTarget(s);
    createPropertyCoord(s);
    createPropertyInterporate(s);
    createPropertyCtrl(s);
    createPropertyChangeInterporate(s);
    createPropertyAdjust(s);
    createPropertyEx(s);
    s << MtProperty(static_cast<MtObject*>(this), "mOptionFlag", &mOptionFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCameraInfoList", static_cast<MtObject*>(&mCameraInfoList), 0u, 0u);
}

cCamExParamAnim::cCamExParamAnim() {
    mOptionFlag = 1u;
    this->::cCamExParam::mType = static_cast<nCameraGame::CAMERA_TYPE>(7);
    mStartInterType = static_cast<cCamInterPreset::INTER_TYPE>(3);
    mEndInterType = static_cast<cCamInterPreset::INTER_TYPE>(3);
    mCameraInfoList.setAutoDelete(true);
    mScrAdjustFlag = 248u;
}

cCamImpBase* cCamExParamAnim::createCamImpInstance(uCameraGame* pCamera) const {
    // workaround
    cCamImpBase* pImp = new (::MtMemoryAllocator::getAllocator(::cCamImpAnim::DTI)->memAlloc(sizeof(cCamImpAnim), 16u, ::cCamImpAnim::DTI.getID())) cCamImpAnim();
    // workaround
    *reinterpret_cast<const cCamExParam**>(reinterpret_cast<char*>(pImp) + 0x20) = this;
    // workaround
    *reinterpret_cast<uCameraGame**>(reinterpret_cast<char*>(pImp) + 0x8) = pCamera;
    return pImp;
}

void cCamExParamAnim::copy(const cCamExParam* pParam) {
    cCamExParam::copy(pParam);
    const cCamExParamAnim* pParamAnim = static_cast<const cCamExParamAnim*>(pParam);
    mOptionFlag = pParamAnim->mOptionFlag;
    mCameraInfoList.deleteAll(true);
    for (u32 i = 0; i < pParamAnim->mCameraInfoList.length(); i++) {
        const cCameraSeqInfo* pInfo = static_cast<const cCameraSeqInfo*>(pParamAnim->mCameraInfoList[i]);
        cCameraSeqInfo* pNew = new (16) cCameraSeqInfo;
        *pNew = *pInfo;
        mCameraInfoList.add(pNew);
    }
}

inline cCamExParamAnim::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamExParamAnim::MyDTI cCamExParamAnim::DTI("cCamExParamAnim", &::cCamExParam::DTI, 512ul, 0u, 0u);

MtObject* cCamExParamAnim::MyDTI::newInstance() const {
    return new (16u) cCamExParamAnim;
}

const MtDTI& cCamExParamAnim2::getDTI() const {
    return cCamExParamAnim2::DTI;
}

void* cCamExParamAnim2::operator new(size_t sz, u32 align) {
    return cCamExParamAnim2::getAllocator()->memAlloc(sz, align, cCamExParamAnim2::DTI.getID());
}

inline void cCamExParamAnim2::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cCamExParamAnim2::DTI)->memFree(p_addr);
}

void cCamExParamAnim2::createProperty(MtPropertyList& s) {
    this->cCamExParamAnim::createProperty(s);
}

cCamImpBase* cCamExParamAnim2::createCamImpInstance(uCameraGame* pCamera) const {
    // workaround
    cCamImpBase* pImp = new (::MtMemoryAllocator::getAllocator(::cCamImpAnim::DTI)->memAlloc(sizeof(cCamImpAnim), 16u, ::cCamImpAnim::DTI.getID())) cCamImpAnim();
    // workaround
    *reinterpret_cast<const cCamExParam**>(reinterpret_cast<char*>(pImp) + 0x20) = this;
    // workaround
    *reinterpret_cast<uCameraGame**>(reinterpret_cast<char*>(pImp) + 0x8) = pCamera;
    return pImp;
}

void cCamExParamAnim2::copy(const cCamExParam* pParam) {
    cCamExParam::copy(pParam);
    const cCamExParamAnim2* pParamAnim = static_cast<const cCamExParamAnim2*>(pParam);
    mOptionFlag = pParamAnim->mOptionFlag;
    mCameraInfoList.deleteAll(true);
    for (u32 i = 0; i < pParamAnim->mCameraInfoList.length(); i++) {
        const cCameraSeqInfo2* pInfo = static_cast<const cCameraSeqInfo2*>(pParamAnim->mCameraInfoList[i]);
        cCameraSeqInfo2* pNew = new (16) cCameraSeqInfo2;
        *pNew = *pInfo;
        mCameraInfoList.add(pNew);
    }
}

inline cCamExParamAnim2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamExParamAnim2::MyDTI cCamExParamAnim2::DTI("cCamExParamAnim2", &::cCamExParamAnim::DTI, 512ul, 0u, 0u);

cCamExParamAnimTar::MyDTI cCamExParamAnimTar::DTI("cCamExParamAnimTar", &::cCamExParamLockCore<cCamExParamAnim>::DTI, 608ul, 0u, 0u);

template <>
cCamExParamLockCore<cCamExParamAnim>::MyDTI cCamExParamLockCore<cCamExParamAnim>::DTI("cCamExParamLockCore<cCamExParamAnim>", &::cCamExParamAnim::DTI, 608ul, 0u, 3u);

MtObject* cCamExParamAnim2::MyDTI::newInstance() const {
    return new (16u) cCamExParamAnim2;
}

cCamImpAnimTar::~cCamImpAnimTar() {
    return;
}

const MtDTI& cCamImpAnim::getDTI() const {
    return cCamImpAnim::DTI;
}

cCamImpAnim::cCamImpAnim() : mpParamAnim(nullptr), mpData(nullptr), mSeqNum(0), mTimer(0.0f), mIsFirstSet(false), mInitMat(MtMatrix::Identity), mInitJointMat(MtMatrix::Identity), mQuake(-1), mNearBlurLimit(-1.0f), mFarBlurLimit(1.0f), mNear(-1.0f), mFar(-1.0f), mFocal(-1.0f), mAimNearBlurLimit(-1.0f), mAimFarBlurLimit(1.0f), mAimNear(-1.0f), mAimFar(-1.0f), mAimFocal(-1.0f) {
    mAdjVecTar.y = 0.0f;
    mAdjVecTar.z = 0.0f;
    mAdjVecTar.x = 0.0f;
    mAdjVecCam.y = 0.0f;
    mAdjVecCam.z = 0.0f;
    mMotionBlur = false;
    mInvalidAdjust = false;
    mInvAdjCam = false;
    mInvAdjTar = false;
    mAdjVecCam.x = 0.0f;
}

cCamImpAnim::~cCamImpAnim() {
}

void cCamImpAnim::initSub(MtVector3& cameraPos, MtVector3& targetPos, f32& angX, f32& angY) {
    mpParamAnim = static_cast<const cCamExParamAnim*>(getParam());
    mpData = nullptr;
    mTimer = 0.0f;
    mSeqNum = 0;
    mIsFirstSet = false;
    const nCameraGame::cTemplateParam* pTempParam = mpC->getTemplateParam();
    if (getParam()->mCameraTarget == nCameraGame::TARGET_TYPE_TEMP_A || getParam()->mCameraTarget == nCameraGame::TARGET_TYPE_TEMP_B) {
        if (pTempParam == nullptr) {
            mIsActEnd = true;
            return;
        }
        mTimer = pTempParam->mAnimStartFrame / 30.0f;
    }
    updateInitMat(true);
    if (mpParamAnim->mCameraInfoList.length() > 0) {
        setAnimationData(mpParamAnim->mCameraInfoList);
    } else {
        mIsActEnd = true;
    }
    mpC->initInterParam(1.0f, 1.0f);
    uHuman* pPlayerBase = nullptr;
    if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->isEventBusy()) {
        pPlayerBase = sEventManager::getInstance()->getAdjustTarget();
    }
    if (pPlayerBase == nullptr) {
        pPlayerBase = sPlayerManager::getInstance()->getMyPlayer();
    }
    if (pPlayerBase != nullptr) {
        if (mpParamAnim->mOptionFlag & cCamExParamAnim::OP_PL_EDIT_ADJ_CAM) {
            calcHumanEditAdjustVec(pPlayerBase, mAdjVecCam);
        }
        if (mpParamAnim->mOptionFlag & cCamExParamAnim::OP_PL_EDIT_ADJ_TAR) {
            calcHumanEditAdjustVec(pPlayerBase, mAdjVecTar);
        }
    }
    if (mpParamAnim->mOptionFlag & cCamExParamAnim::OP_END_ANIMATION) {
        mIsEndWithAnm = true;
    } else {
        mIsEndWithAnm = false;
    }
}

void cCamImpAnim::ctrlSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
}

__attribute__((weak)) void cCamImpAnim::moveSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
    DDON_STUB("cCamImpAnim::moveSub")
    /* stub */
}

void cCamImpAnim::interporateSub(MtVector3& cameraPos, MtVector3& targetPos) {
    uCameraGame* t0 = mpC;
    cameraPos = t0->mIdealPosCam;
    targetPos = t0->mIdealPosTar;
}

void cCamImpAnim::adjustSub(MtVector3& cameraPos, MtVector3& targetPos, MtVector3& idealCam, MtVector3& idealTar) {
}

void cCamImpAnim::finalSub() {
    if (mQuake > -1) {
        mQuake = -1;
        static_cast<sCameraExt*>(sCamera::getInstance())->cancelQuakeTask(7ul);
    }
    mpC->killMotionBlurFilter();
}

nCameraGame::CAMERA_TYPE cCamImpAnim::getType() const {
    return nCameraGame::TYPE_ANIM;
}

void cCamImpAnim::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mInitMat.m[3] += MtVector4(offset, 0.0f);
}

void cCamImpAnim::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mTimer", &mTimer, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSeqNum", &mSeqNum, 0u, 0u);
}

uintptr cCamImpAnim::HermiteExport(u32 seqNum, const cCameraSeqInfo* seqList, u8* pAnimDatBuff) {
    const u8 CAM_PARAM_NUM = 8;
    u8* pBuff_top = pAnimDatBuff;
    CAM_ANIM_HDR* pHdr = reinterpret_cast<CAM_ANIM_HDR*>(pAnimDatBuff);
    f32* pKey_top;
    uintptr* pOfs;
    HERMITE_PARAM* pHermite;
    pHdr->mVersion = 0;
    pHdr->mAvailable = 0;
    pHdr->mTimeMax = (seqList + seqNum - 1)->mTime;
    pHdr->mParamNum = CAM_PARAM_NUM;
    pAnimDatBuff += sizeof(CAM_ANIM_HDR);
    pOfs = reinterpret_cast<uintptr*>(pAnimDatBuff);
    for (u32 i = 0; i < CAM_PARAM_NUM; i++) {
        pOfs[i] = 0;
    }
    pAnimDatBuff += sizeof(uintptr) * CAM_PARAM_NUM;
    for (u32 i = 0; i < CAM_PARAM_NUM; i++) {
        pOfs[i] = pAnimDatBuff - pBuff_top;
        f32 Val = 0.0f;
        f32 V_m = 0.0f;
        f32 V_p = 0.0f;
        MtVector3 Vec, Vec_m, Vec_p;
        *reinterpret_cast<u32*>(pAnimDatBuff) = seqNum;
        pAnimDatBuff += sizeof(u32);
        pKey_top = reinterpret_cast<f32*>(pAnimDatBuff);
        for (u32 k = 0; k < seqNum; k++) {
            *reinterpret_cast<f32*>(pAnimDatBuff) = seqList[k].mTime;
            pAnimDatBuff += sizeof(f32);
        }
        f32 maxFrm = 0.0f;
        for (u32 k = 0; k < seqNum - 1; k++) {
            if (pKey_top[k + 1] - pKey_top[k] > maxFrm) {
                maxFrm = pKey_top[k + 1] - pKey_top[k];
            }
        }
        for (u32 k = 0; k < seqNum; k++) {
            s32 k_p = k + 1;
            s32 k_m = k - 1;
            if (k_p > static_cast<s32>(seqNum - 1)) {
                k_p = seqNum - 1;
            }
            if (k_m < 0) {
                k_m = 0;
            }
            pHermite = reinterpret_cast<HERMITE_PARAM*>(pAnimDatBuff);
            pAnimDatBuff += sizeof(HERMITE_PARAM);
            switch (i) {
                case 0:
                    Vec = seqList[k].mCameraPos;
                    Vec_m = seqList[k_m].mCameraPos;
                    Vec_p = seqList[k_p].mCameraPos;
                    Val = Vec.x;
                    V_m = Vec_m.x;
                    V_p = Vec_p.x;
                    break;
                case 1:
                    Vec = seqList[k].mCameraPos;
                    Vec_m = seqList[k_m].mCameraPos;
                    Vec_p = seqList[k_p].mCameraPos;
                    Val = Vec.y;
                    V_m = Vec_m.y;
                    V_p = Vec_p.y;
                    break;
                case 2:
                    Vec = seqList[k].mCameraPos;
                    Vec_m = seqList[k_m].mCameraPos;
                    Vec_p = seqList[k_p].mCameraPos;
                    Val = Vec.z;
                    V_m = Vec_m.z;
                    V_p = Vec_p.z;
                    break;
                case 3:
                    Vec = seqList[k].mTargetPos;
                    Vec_m = seqList[k_m].mTargetPos;
                    Vec_p = seqList[k_p].mTargetPos;
                    Val = Vec.x;
                    V_m = Vec_m.x;
                    V_p = Vec_p.x;
                    break;
                case 4:
                    Vec = seqList[k].mTargetPos;
                    Vec_m = seqList[k_m].mTargetPos;
                    Vec_p = seqList[k_p].mTargetPos;
                    Val = Vec.y;
                    V_m = Vec_m.y;
                    V_p = Vec_p.y;
                    break;
                case 5:
                    Vec = seqList[k].mTargetPos;
                    Vec_m = seqList[k_m].mTargetPos;
                    Vec_p = seqList[k_p].mTargetPos;
                    Val = Vec.z;
                    V_m = Vec_m.z;
                    V_p = Vec_p.z;
                    break;
                case 6:
                    Val = seqList[k].mRoll;
                    V_m = seqList[k_m].mRoll;
                    V_p = seqList[k_p].mRoll;
                    break;
                case 7:
                    Val = seqList[k].mFov;
                    V_m = seqList[k_m].mFov;
                    V_p = seqList[k_p].mFov;
                    break;
            }
            pHermite->value = Val;
            pHermite->rate = seqList[k].mRate;
            f32 frm_l;
            f32 frm_r;
            f32 handle = 0.0f;
            MtVector3 Vec_r, Vec_r2;
            frm_l = pKey_top[k] - pKey_top[k_m];
            frm_r = pKey_top[k_p] - pKey_top[k];
            if (k == 0) {
                pHermite->handleL = 0.0f;
                pHermite->handleR = 0.0f;
            } else if (k == seqNum - 1) {
                pHermite->handleL = 0.0f;
                pHermite->handleR = 0.0f;
            } else {
                if (frm_l + frm_r <= FLT_EPSILON) {
                    handle = 0.0f;
                } else {
                    handle = (V_p - V_m) / (frm_l + frm_r);
                }
                pHermite->handleL = frm_l * handle;
                pHermite->handleR = frm_r * handle;
                if (seqList[k].mTime == seqList[k_m].mTime) {
                    pHermite->handleL = 0.0f;
                    pHermite->handleR = V_p - Val;
                }
                if (seqList[k].mTime == seqList[k_p].mTime) {
                    pHermite->handleL = Val - V_m;
                    pHermite->handleR = 0.0f;
                }
                if (k + 1 != seqNum) {
                    Vec_r = Vec_p - Vec_m;
                    Vec_r *= frm_r;
                    Vec_r *= 1.0f / (frm_l + frm_r);
                    Vec_r2 = Vec_p - Vec;
                    if (Vec_r.length() > Vec_r2.length()) {
                        f32 rate = Vec_r2.length() / Vec_r.length();
                        pHermite->handleR *= rate;
                        pHermite->handleL *= rate;
                    }
                }
            }
            if (frm_r > 0.0f) {
                pHermite->handleL *= maxFrm / frm_r;
                pHermite->handleR *= maxFrm / frm_r;
            }
            if (seqList[k].mType == CAMSEQ_TYPE_LINEAR) {
                pHermite->handleR = 0.0f;
            }
            if (k != 0 && seqList[k - 1].mType == CAMSEQ_TYPE_LINEAR) {
                pHermite->handleL = 0.0f;
            }
            if (seqList[k].mType == CAMSEQ_TYPE_FIXED) {
                pHermite->handleR = 0.0f;
            }
            if (k != 0 && seqList[k - 1].mType == CAMSEQ_TYPE_FIXED) {
                pHermite->handleL = 0.0f;
                pHermite->value = V_m;
            }
        }
    }
    return pAnimDatBuff - pBuff_top;
}

__attribute__((weak)) s32 cCamImpAnim::getAnimationParam(f32 time, cCameraSeqInfo& reInfo, f32& rate) {
    DDON_STUB("cCamImpAnim::getAnimationParam")
    return {};
}

f32 cCamImpAnim::adjustAddPlayerHeight(f32 addHeight) {
    return 0.8f * addHeight;
}

__attribute__((weak)) void cCamImpAnim::updateInitMat(bool isRotate) {
    DDON_STUB("cCamImpAnim::updateInitMat")
    /* stub */
}

inline cCamImpAnim::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamImpAnim::MyDTI cCamImpAnim::DTI("cCamImpAnim", &::cCamImpBase::DTI, 7616ul, 0u, 0u);

MtObject* cCamImpAnim::MyDTI::newInstance() const {
    return new (16u) cCamImpAnim;
}

const MtDTI& cCamImpAnimTar::getDTI() const {
    return cCamImpAnimTar::DTI;
}

void cCamImpAnimTar::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mInterLockPos.mNow.x = offset.x + mInterLockPos.mNow.x;
    mInterLockPos.mNow.y = offset.y + mInterLockPos.mNow.y;
    mInterLockPos.mNow.z = offset.z + mInterLockPos.mNow.z;
}

__attribute__((weak)) bool cCamImpAnimTar::calcAnimTarPos(MtVector3& lockonPos) {
    DDON_STUB("cCamImpAnimTar::calcAnimTarPos")
    return {};
}

__attribute__((weak)) void cCamImpAnimTar::initSub(MtVector3& cameraPos, MtVector3& targetPos, f32& angX, f32& angY) {
    DDON_STUB("cCamImpAnimTar::initSub")
    /* stub */
}

void cCamImpAnimTar::ctrlSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
}

__attribute__((weak)) void cCamImpAnimTar::moveSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
    DDON_STUB("cCamImpAnimTar::moveSub")
    /* stub */
}

void cCamImpAnimTar::interporateSub(MtVector3& cameraPos, MtVector3& targetPos) {
    uCameraGame* t0 = mpC;
    cameraPos = t0->mIdealPosCam;
    targetPos = t0->mIdealPosTar;
}

void cCamImpAnimTar::adjustSub(MtVector3& cameraPos, MtVector3& targetPos, MtVector3& idealCam, MtVector3& idealTar) {
    mpC->dodgeScroll();
}

void cCamImpAnimTar::finalSub() {
}

nCameraGame::CAMERA_TYPE cCamImpAnimTar::getType() const {
    return nCameraGame::TYPE_ANIM_T;
}

inline cCamImpAnimTar::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamImpAnimTar::MyDTI cCamImpAnimTar::DTI("cCamImpAnimTar", &::cCamImpAnim::DTI, 7744ul, 0u, 0u);

MtObject* cCamImpAnimTar::MyDTI::newInstance() const {
    return new (16u) cCamImpAnimTar;
}

