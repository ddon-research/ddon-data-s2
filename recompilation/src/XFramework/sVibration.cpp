// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include "sVibration.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cResource.h"
#include "cSystem.h"
#include "rVibration.h"
#include "sCamera.h"
#include "sMain.h"
#include "uCamera.h"
#include "uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sVibration::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sVibration::MyDTI sVibration::DTI("sVibration", &::cSystem::DTI, 2288ul, 0u, 0u);

sVibration* sVibration::mpInstance;

MtObject* sVibration::MyDTI::newInstance() const {
    return new (16u) sVibration;
}

sVibration::sVibration() {
    mpInstance = this;
    for (u32 ctr = 0; ctr < PAD_VIB_NUM; ctr++) {
        mPadViewportNo[ctr] = 0;
    }
    initVibRequestParam();
    mPadVibrationEnable = mCameraVibrationEnable = true;
    mpVibration = nullptr;
    mPrevTimer = 0;
    mDeltaTime = 0;
    mDeltaTimeScale = 1.0f;
    reset();
    rVibration::usage();
}

sVibration::~sVibration() {
    mpInstance = nullptr;
    if (mpVibration != nullptr) {
        mpVibration->release();
        mpVibration = nullptr;
    }
}

sVibration::CameraVibration::~CameraVibration() {
}

sVibration::PadVibration::~PadVibration() {
}

void sVibration::reset() {
    if (mpVibration != nullptr) {
        mpVibration->release();
        mpVibration = nullptr;
    }
    for (u32 ctr = 0; ctr < VIB_CONTROL_NUM; ctr++) {
        if (mVibControl[ctr].mpVibration != nullptr) {
            mVibControl[ctr].mpVibration->release();
            mVibControl[ctr].mpVibration = nullptr;
        }
        mVibControl[ctr].mEnableFlag = 0;
    }
    mVibrationId = 0;
    clearVibParam();
}

void sVibration::move() {
    u64 timer = getTimer();
    if (mPrevTimer == 0) {
        mDeltaTime = 0;
    } else {
        mDeltaTime = timer - mPrevTimer;
    }
    mDeltaTime = mDeltaTime * mDeltaTimeScale;
    mPrevTimer = timer;
    u32 camVibPriority = 0;
    u32 padVibPriority = 0;
    for (u32 vctr = 0; vctr < VIB_CONTROL_NUM; vctr++) {
        VibControl* pVibControl = &mVibControl[vctr];
        if (pVibControl->isEnable()) {
            if (pVibControl->move(mDeltaTime)) {
                u32 curPriority = pVibControl->getPadVibPriority();
                if (padVibPriority < curPriority) {
                    padVibPriority = curPriority;
                }
                curPriority = pVibControl->getCamVibPriority();
                if (camVibPriority < curPriority) {
                    camVibPriority = curPriority;
                }
            }
        }
    }
    clearVibParam();
    for (u32 vctr = 0; vctr < VIB_CONTROL_NUM; vctr++) {
        VibControl* pVibControl = &mVibControl[vctr];
        if (pVibControl->isPadVibEnable() && pVibControl->getPriority() == padVibPriority) {
            u32 vibFlag = pVibControl->getPadVibFlag();
            for (u32 pctr = 0; pctr < PAD_VIB_NUM; pctr++) {
                if ((vibFlag & (1ull << pctr)) != 0) {
                    mPadVibration[pctr].update(pVibControl, pctr);
                }
            }
        }
        if (pVibControl->isCamVibEnable() && pVibControl->getPriority() == camVibPriority) {
            u32 vibFlag = pVibControl->getCamVibFlag();
            for (u32 pctr = 0; pctr < CAM_VIB_NUM; pctr++) {
                if ((vibFlag & (1ull << pctr)) != 0) {
                    mCameraVibration[pctr].update(pVibControl, pctr);
                }
            }
        }
    }
}

bool sVibration::VibControl::move(u32 DeltaTime) {
    if (!sMain::getInstance()->isPause()) {
        u32 deltaTime = static_cast<u32>(static_cast<f32>(DeltaTime) * (mpVibration->getBaseFps() / sMain::getInstance()->getFps()));
        f32 rate = 1.0f;
        if (mFinishRno == VIB_RNO_MOVE) {
            mFinishTimer += deltaTime;
            if (mFinishTimer >= mFinishTime) {
                kill();
                return false;
            }
            rate = static_cast<f32>(mFinishTime - mFinishTimer) / static_cast<f32>(mFinishTime);
        }
        rVibration::VIB_INDEX* pIndex = mpVibration->getVIBIndex(mListNo);
        if (mEnableFlag & ENABLE_FLAG_PADVIB) {
            if (mPadHighVibRno == VIB_RNO_KILL && mPadLowVibRno == VIB_RNO_KILL) {
                mEnableFlag &= ~ENABLE_FLAG_PADVIB;
            } else if (pIndex != nullptr) {
                switch (pIndex->PadVibType) {
                case rVibration::VIB_TYPE_SINGLE:
                    movePadVibSingle(rate);
                    break;
                }
            }
        }
        if (mEnableFlag & ENABLE_FLAG_CAMVIB) {
            if (mCamVibRno == VIB_RNO_KILL) {
                mEnableFlag &= ~ENABLE_FLAG_CAMVIB;
            } else if (pIndex != nullptr) {
                switch (pIndex->CamVibType) {
                case rVibration::VIB_TYPE_SINGLE:
                    moveCamVibSingle(rate);
                    break;
                }
            }
        }
        if (mEnableFlag == 0) {
            kill();
            return false;
        }
        mVibTimer += deltaTime;
    }
    updateFadeParam();
    return true;
}

void sVibration::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPadVibrationEnable", &mPadVibrationEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCameraVibrationEnable", &mCameraVibrationEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpVibration", "resource", reinterpret_cast<MT_MFUNC>(&::sVibration::getVibration), reinterpret_cast<MT_MFUNC>(&::sVibration::setVibration), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mVibrationId", &mVibrationId, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mPadVibrationNum", reinterpret_cast<MT_MFUNC>(&::sVibration::getPadVibrationNum), reinterpret_cast<MT_MFUNC>(&::sVibration::setDummyU32), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mCameraVibrationNum", reinterpret_cast<MT_MFUNC>(&::sVibration::getCameraVibrationNum), reinterpret_cast<MT_MFUNC>(&::sVibration::setDummyU32), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mDeltaTime", &mDeltaTime, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDeltaTimeScale", &mDeltaTimeScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mPadViewportNo", reinterpret_cast<MT_MFUNC>(&::sVibration::getPadViewportNo), reinterpret_cast<MT_MFUNC>(&::sVibration::setPadViewportNo), 160u, reinterpret_cast<MT_MFUNC>(&::sVibration::getPadNum), reinterpret_cast<MT_MFUNC>(&::sVibration::setDummyU32));
    s << MtProperty(static_cast<MtObject*>(this), "mVibReqType", &mVibReqType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVibListNo", &mVibListNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVibPriority", &mVibPriority, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVibPad", &mVibPad, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVibCamera", &mVibCamera, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVibPos", &mVibPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpVibUnit", reinterpret_cast<MtObject* *>(&mpVibUnit), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVibUnitParentNo", &mVibUnitParentNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVibFinishTime", &mVibFinishTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Request", static_cast<MT_MFUNC>(&::sVibration::doRequest), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Stop", static_cast<MT_MFUNC>(&::sVibration::stopVibAll), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Finish", static_cast<MT_MFUNC>(&::sVibration::doFinish), 0u);
}

static auto ddon_emit_0x01ba9540 __attribute__((used)) = &sVibration::getVibration;

void sVibration::setVibration(rVibration* pVibration) {
    if (mpVibration != nullptr) {
        mpVibration->release();
        mpVibration = nullptr;
    }
    mpVibration = pVibration;
    if (pVibration == nullptr) {
        return;
    }
    pVibration->addRef();
}

u32 sVibration::getPadVibrationNum() const {
    return static_cast<unsigned int>(((((((static_cast<unsigned long>((*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 158)) & 1) + static_cast<unsigned long>((*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 350)) & 1)) + static_cast<unsigned long>((*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 542)) & 1)) + static_cast<unsigned long>((*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 734)) & 1)) + static_cast<unsigned long>((*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 926)) & 1)) + static_cast<unsigned long>((*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 1118)) & 1)) + static_cast<unsigned long>((*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 1310)) & 1)) + static_cast<unsigned long>((*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 1502)) & 1));
}

void sVibration::setDummyU32(u32) {
}

u32 sVibration::getCameraVibrationNum() const {
    return (((((((((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 156)) >> 17) & 1u) + (((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 348)) >> 17) & 1u)) + (((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 540)) >> 17) & 1u)) + (((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 732)) >> 17) & 1u)) + (((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 924)) >> 17) & 1u)) + (((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 1116)) >> 17) & 1u)) + (((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 1308)) >> 17) & 1u)) + (((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 1500)) >> 17) & 1u);
}

static auto ddon_emit_0x01ba9560 __attribute__((used)) = &sVibration::getPadViewportNo;

void sVibration::setPadViewportNo(u32 ViewportNo, u32 No) {
    if (ViewportNo <= 7u) {
        mPadViewportNo[No] = ViewportNo;
    } else {
        if (mPadViewportNo[No] != 0) {
            mPadViewportNo[No] = 0;
        } else {
            mPadViewportNo[No] = 7;
        }
    }
}

static auto ddon_emit_0x01ba9570 __attribute__((used)) = &sVibration::getPadNum;

void sVibration::doRequest() {
    if (mpVibration == nullptr) {
        return;
    }
    switch (mVibReqType) {
    case VIB_REQ_TYPE_DEFAULT:
        reqVib(mVibListNo, mVibPriority, VibFlag(mVibPad, mVibCamera), nullptr);
        break;
    case VIB_REQ_TYPE_POS:
        reqVib(mVibListNo, mVibPriority, mVibPos, VibFlag(mVibPad, mVibCamera), nullptr);
        break;
    case VIB_REQ_TYPE_UNIT:
        reqVib(mVibListNo, mVibPriority, mpVibUnit, mVibUnitParentNo, VibFlag(mVibPad, mVibCamera), nullptr);
        break;
    }
}

void sVibration::stopVibAll() {
    for (unsigned int i0_3 = 0;;) {
        if ((mVibControl[i0_3].mEnableFlag & 255u) != 0) {
            if (mVibControl[i0_3].mpVibration != nullptr) {
                mVibControl[i0_3].mpVibration->release();
                mVibControl[i0_3].mpVibration = nullptr;
            }
            mVibControl[i0_3].mEnableFlag = 0;
        }
        if (i0_3 != 7) {
            i0_3 = i0_3 + 1u;
        } else {
            break;
        }
    }
}

void sVibration::doFinish() {
    finishVibAll(mVibFinishTime);
}

MtUI* sVibration::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

s32 sVibration::reqVib(u32 ListNo, u32 Priority, sVibration::VibFlag Flag, rVibration* pExtVibration) {
    s32 id = -1;
    lock();
    VibControl* pVibControl = openVibControl(ListNo, Priority, Flag, pExtVibration);
    if (pVibControl != nullptr) {
        id = pVibControl->getVibrationId();
    }
    unlock();
    return id;
}

s32 sVibration::reqVib(u32 ListNo, u32 Priority, const MtVector3& VibPos, sVibration::VibFlag Flag, rVibration* pExtVibration) {
    s32 id = -1;
    lock();
    VibControl* pVibControl = openVibControl(ListNo, Priority, Flag, pExtVibration);
    if (pVibControl != nullptr) {
        id = pVibControl->setFadeParam(VibPos);
    }
    unlock();
    return id;
}

s32 sVibration::reqVib(u32 ListNo, u32 Priority, uCoord* pVibUnit, s32 VibUnitParentNo, sVibration::VibFlag Flag, rVibration* pExtVibration) {
    s32 id = -1;
    lock();
    VibControl* pVibControl = openVibControl(ListNo, Priority, Flag, pExtVibration);
    if (pVibControl != nullptr) {
        id = pVibControl->setFadeParam(pVibUnit, VibUnitParentNo);
    }
    unlock();
    return id;
}

s32 sVibration::reqVib(u32 ListNo, u32 Priority, const MtVector3& ViewPos, uCoord* pVibUnit, s32 VibUnitParentNo, sVibration::VibFlag Flag, rVibration* pExtVibration) {
    s32 id = -1;
    lock();
    VibControl* pVibControl = openVibControl(ListNo, Priority, Flag, pExtVibration);
    if (pVibControl != nullptr) {
        id = pVibControl->setFadeParam(ViewPos, pVibUnit, VibUnitParentNo);
    }
    unlock();
    return id;
}

void sVibration::finishVibAll(f32 Time) {
    for (u32 ctr = 0; ctr < VIB_CONTROL_NUM; ctr++) {
        if (mVibControl[ctr].isEnable()) {
            mVibControl[ctr].finish(Time);
        }
    }
}

void sVibration::stopVib(s32 Id) {
    if (Id > -1) {
        for (unsigned int i0_0 = 0; i0_0 <= 7u; i0_0 = i0_0 + 1u) {
            if ((mVibControl[i0_0].mEnableFlag & 255u) != 0) {
                if (mVibControl[i0_0].mVibrationId == static_cast<unsigned int>(Id)) {
                    if (mVibControl[i0_0].mpVibration != nullptr) {
                        mVibControl[i0_0].mpVibration->release();
                        mVibControl[i0_0].mpVibration = nullptr;
                    }
                    mVibControl[i0_0].mEnableFlag = 0;
                    return;
                }
            }
        }
    }
}

u32 sVibration::getPadHighVibration(u32 PadNo, u32 VibValue) const {
    return (VibValue < static_cast<unsigned int>(static_cast<long>(mPadVibration[PadNo].mHighVibRate * 65535.0f))) ? static_cast<unsigned int>(static_cast<long>(mPadVibration[PadNo].mHighVibRate * 65535.0f)) : VibValue;
}

u32 sVibration::getPadLowVibration(u32 PadNo, u32 VibValue) const {
    return (VibValue < static_cast<unsigned int>(static_cast<long>(mPadVibration[PadNo].mLowVibRate * 65535.0f))) ? static_cast<unsigned int>(static_cast<long>(mPadVibration[PadNo].mLowVibRate * 65535.0f)) : VibValue;
}

MtMatrix sVibration::getCameraVibrationViewMatrix(u32 ViewportNo, uCamera* pCamera) const {
    MtMatrix vmat = pCamera->getViewMat().inverseFast();
    MtVector3 camPos = mCameraVibration[ViewportNo].mVibVec.transformNormal(vmat) + pCamera->mWorldCameraPos;
    MtVector3 tgtPos = mCameraVibration[ViewportNo].mVibTargetVec.transformNormal(vmat) + pCamera->mWorldTargetPos;
    vmat.setLookAtRH(camPos, tgtPos, pCamera->mCameraUp);
    return vmat;
}

u32 sVibration::getDefaultVibPad() const {
    return 1;
}

u32 sVibration::getDefaultVibCamera() const {
    return 1;
}

u64 sVibration::getTimer() const {
    return (sMain::mpInstance)->mTimer;
}

void sVibration::VibControl::start(rVibration* pVibration, u32 ListNo, u32 Priority, sVibration::VibFlag Flag, u32 VibrationId) {
    if (mpVibration != nullptr) {
        mpVibration->release();
        mpVibration = nullptr;
    }
    mpVibration = pVibration;
    pVibration->addRef();
    mListNo = ListNo;
    mPriority = Priority;
    mVibrationId = VibrationId;
    rVibration::VIB_INDEX* pIndex = mpVibration->getVIBIndex(ListNo);
    mEnableFlag = 0;
    if (pIndex != nullptr) {
        if (pIndex->PadVibType == rVibration::VIB_TYPE_NONE) {
            mPadVibFlag = 0;
            mPadHighVibRno = VIB_RNO_KILL;
            mPadLowVibRno = VIB_RNO_KILL;
        } else {
            mEnableFlag |= ENABLE_FLAG_PADVIB;
            mPadVibFlag = Flag.mFlag & 0xFF;
            mPadHighVibRno = VIB_RNO_MOVE;
            mPadLowVibRno = VIB_RNO_MOVE;
        }
        if (pIndex->CamVibType == rVibration::VIB_TYPE_NONE) {
            mCamVibFlag = 0;
            mCamVibRno = VIB_RNO_KILL;
        } else {
            mEnableFlag |= ENABLE_FLAG_CAMVIB;
            mCamVibFlag = (Flag.mFlag >> 16) & 0xFF;
            mCamVibRno = VIB_RNO_MOVE;
        }
    } else {
        mPadVibFlag = 0;
        mPadHighVibRno = VIB_RNO_KILL;
        mPadLowVibRno = VIB_RNO_KILL;
        mCamVibFlag = 0;
        mCamVibRno = VIB_RNO_KILL;
    }
    mVibTimer = 0;
    mFinishTime = 0;
    mFinishTimer = 0;
    mFinishRno = VIB_RNO_WAIT;
    for (u32 ctr = 0; ctr < sVibration::PAD_VIB_NUM; ++ctr) {
        mPadVibFadeRate[ctr] = 1.0f;
    }
    for (u32 ctr = 0; ctr < sVibration::CAM_VIB_NUM; ++ctr) {
        mCamVibFadeRate[ctr] = 1.0f;
    }
    mPadHighVibRate = 0.0f;
    mPadLowVibRate = 0.0f;
    mCamVibTargetScale = 0.0f;
    mCamVibVec = MtVector3::Zero;
    mViewFadeType = sVibration::FADE_TYPE_NONE;
    mVibFadeType = sVibration::FADE_TYPE_NONE;
    mViewPos = mVibPos = MtVector3::Zero;
    mpViewUnit = mpVibUnit = nullptr;
    mViewUnitParentNo = mVibUnitParentNo = -1;
}

sVibration::VibControl::~VibControl() {
    if (mpVibration == nullptr) {
        return;
    }
    mpVibration->release();
    mpVibration = nullptr;
}

void sVibration::VibControl::movePadVibSingle(f32 Rate) {
    rVibration::VIB_PAD_SINGLE* pPadVibParam = static_cast<rVibration::VIB_PAD_SINGLE*>(mpVibration->getPadVibParam(mListNo));
    if (mPadHighVibRno == VIB_RNO_MOVE) {
        if (pPadVibParam != nullptr && pPadVibParam->HighVibTime != 0) {
            if (mVibTimer < pPadVibParam->HighVibTime) {
                f32 rate = static_cast<f32>(mVibTimer) / static_cast<f32>(pPadVibParam->HighVibTime);
                mPadHighVibRate = ((1.0f - rate) * pPadVibParam->HighVibStartRate + rate * pPadVibParam->HighVibEndRate) * Rate;
            } else {
                mPadHighVibRate = pPadVibParam->HighVibEndRate * Rate;
                mPadHighVibRno = VIB_RNO_KILL;
            }
        } else {
            mPadHighVibRno = VIB_RNO_KILL;
        }
    }
    if (mPadLowVibRno == VIB_RNO_MOVE) {
        if (pPadVibParam != nullptr && pPadVibParam->LowVibTime != 0) {
            if (mVibTimer < pPadVibParam->LowVibTime) {
                f32 rate = static_cast<f32>(mVibTimer) / static_cast<f32>(pPadVibParam->LowVibTime);
                mPadLowVibRate = ((1.0f - rate) * pPadVibParam->LowVibStartRate + rate * pPadVibParam->LowVibEndRate) * Rate;
            } else {
                mPadLowVibRate = pPadVibParam->LowVibEndRate * Rate;
                mPadLowVibRno = VIB_RNO_KILL;
            }
        } else {
            mPadLowVibRno = VIB_RNO_KILL;
        }
    }
}

void sVibration::VibControl::moveCamVibSingle(f32 Rate) {
    rVibration::VIB_CAM_SINGLE* pCamVibParam = static_cast<rVibration::VIB_CAM_SINGLE*>(mpVibration->getCamVibParam(mListNo));
    switch (mCamVibRno) {
    case VIB_RNO_MOVE:
        if (pCamVibParam != nullptr && mVibTimer < pCamVibParam->VibTime) {
            MtVector3 vibVec = MtVector3(pCamVibParam->VibVec) * (MtMath::sinT(static_cast<f32>(mVibTimer) * 6.28318548f / static_cast<f32>(pCamVibParam->VibCycle)) * Rate);
            if (mVibTimer > pCamVibParam->VibTime - pCamVibParam->VibAttenuateTime) {
                vibVec *= static_cast<f32>(pCamVibParam->VibTime - mVibTimer) / static_cast<f32>(pCamVibParam->VibAttenuateTime);
            }
            mCamVibVec = vibVec;
        } else {
            mCamVibVec = MtVector3::Zero;
            mCamVibRno = VIB_RNO_KILL;
        }
        if (pCamVibParam != nullptr) {
            mCamVibTargetScale = pCamVibParam->VibTargetScale;
        }
        break;
    }
}

void sVibration::VibControl::updateFadeParam() {
    if (mViewFadeType == FADE_TYPE_NONE) {
        return;
    }
    MtVector3 viewPos = MtVector3::Zero;
    bool viewPosFlag = false;
    switch (mViewFadeType) {
    case FADE_TYPE_UNIT:
        if (mpViewUnit != nullptr && mpViewUnit->isEnable()) {
            mViewPos = MtVector3(mpViewUnit->getWorldMatrix(mViewUnitParentNo).m[3]);
        } else {
            mViewFadeType = FADE_TYPE_POS;
        }
        viewPos = mViewPos;
        viewPosFlag = true;
        break;
    case FADE_TYPE_POS:
        viewPos = mViewPos;
        viewPosFlag = true;
        break;
    }
    if (mVibFadeType == FADE_TYPE_UNIT) {
        if (mpVibUnit != nullptr && mpVibUnit->isEnable()) {
            mVibPos = MtVector3(mpVibUnit->getWorldMatrix(mVibUnitParentNo).m[3]);
        } else {
            mVibFadeType = FADE_TYPE_POS;
        }
    }
    rVibration::VIB_INDEX* pIndex = mpVibration->getVIBIndex(mListNo);
    if (isPadVibEnable()) {
        for (u32 ctr = 0; ctr < PAD_VIB_NUM; ctr++) {
            if ((mPadVibFlag & (1ull << ctr)) != 0) {
                rVibration::VIB_COMMON* pPadVibParam = mpVibration->getPadVibParam(pIndex);
                if (pPadVibParam != nullptr && (pPadVibParam->VibOptionFlag & 0x80000000u) != 0) {
                    if (!viewPosFlag) {
                        viewPos = getViewportPos(sVibration::getInstance()->getPadViewportNo(ctr));
                    }
                    f32 dist = (viewPos - mVibPos).length();
                    if (dist <= pPadVibParam->VibFadeStartDist) {
                        mPadVibFadeRate[ctr] = 1.0f;
                    } else if (dist >= pPadVibParam->VibFadeEndDist) {
                        mPadVibFadeRate[ctr] = 0.0f;
                    } else {
                        mPadVibFadeRate[ctr] = (pPadVibParam->VibFadeEndDist - dist) / (pPadVibParam->VibFadeEndDist - pPadVibParam->VibFadeStartDist);
                    }
                }
            }
        }
    }
    if (isCamVibEnable()) {
        for (u32 ctr = 0; ctr < CAM_VIB_NUM; ctr++) {
            if ((mCamVibFlag & (1ull << ctr)) != 0) {
                rVibration::VIB_COMMON* pCamVibParam = mpVibration->getCamVibParam(pIndex);
                if (pCamVibParam != nullptr && (pCamVibParam->VibOptionFlag & 0x80000000u) != 0) {
                    if (!viewPosFlag) {
                        viewPos = getViewportPos(ctr);
                    }
                    f32 dist = (viewPos - mVibPos).length();
                    if (dist <= pCamVibParam->VibFadeStartDist) {
                        mCamVibFadeRate[ctr] = 1.0f;
                    } else if (dist >= pCamVibParam->VibFadeEndDist) {
                        mCamVibFadeRate[ctr] = 0.0f;
                    } else {
                        mCamVibFadeRate[ctr] = (pCamVibParam->VibFadeEndDist - dist) / (pCamVibParam->VibFadeEndDist - pCamVibParam->VibFadeStartDist);
                    }
                }
            }
        }
    }
}

const MtDTI& sVibration::getDTI() const {
    return sVibration::DTI;
}

inline void sVibration::initVibRequestParam() {
    // unproven
    mVibReqType = VIB_REQ_TYPE_DEFAULT;
    mVibPad = getDefaultVibPad();
    mVibCamera = getDefaultVibCamera();
    mVibListNo = 0;
    mVibPriority = 0;
    mVibPos = MtVector3::Zero;
    mpVibUnit = nullptr;
    mVibUnitParentNo = -1;
    mVibFinishTime = 1.0f;
}

inline sVibration::VibControl* sVibration::openVibControl(u32 ListNo, u32 Priority, sVibration::VibFlag Flag, rVibration* pExtVibration) {
    rVibration* pVibration = pExtVibration != nullptr ? pExtVibration : mpVibration;
    if (pVibration == nullptr) {
        return nullptr;
    }
    rVibration::VIB_INDEX* pIndex = pVibration->getVIBIndex(ListNo);
    if (pIndex == nullptr) {
        return nullptr;
    }
    if (pIndex->PadVibType == rVibration::VIB_TYPE_NONE && pIndex->CamVibType == rVibration::VIB_TYPE_NONE) {
        return nullptr;
    }
    for (u32 ctr = 0; ctr < VIB_CONTROL_NUM; ctr++) {
        if (!mVibControl[ctr].isEnable()) {
            mVibControl[ctr].start(pVibration, ListNo, Priority, Flag, mVibrationId);
            mVibrationId = (mVibrationId + 1) & 0x7fffffff;
            return &mVibControl[ctr];
        }
    }
    return nullptr;
}

inline sVibration::VibControl::VibControl() {
    // unproven
    mpVibration = nullptr;
    mListNo = 0;
    mPriority = 0;
    mVibrationId = 0;
    mPadVibFlag = 0;
    mCamVibFlag = 0;
    mEnableFlag = 0;
}

inline MtVector3 sVibration::VibControl::getViewportPos(u32 No) const {
    uCamera* pCamera = sCamera::getInstance()->getViewport(static_cast<sCamera::VIEWPORT_NO>(No))->getCamera();
    if (pCamera != nullptr) {
        return pCamera->getWorldPosFast();
    }
    return mViewPos;
}

inline void sVibration::VibControl::kill() {
    if (mpVibration != nullptr) {
        mpVibration->release();
        mpVibration = nullptr;
    }
    mEnableFlag = 0;
}

inline s32 sVibration::VibControl::setFadeParam(const MtVector3& VibPos) {
    mViewFadeType = FADE_TYPE_VIEWPORT;
    mVibPos = VibPos;
    mVibFadeType = FADE_TYPE_POS;
    updateFadeParam();
    return mVibrationId;
}

inline s32 sVibration::VibControl::setFadeParam(uCoord* pVibUnit, s32 VibUnitParentNo) {
    if (pVibUnit == nullptr || !pVibUnit->isEnable()) {
        kill();
        return -1;
    }
    mViewFadeType = FADE_TYPE_VIEWPORT;
    mpVibUnit = pVibUnit;
    mVibUnitParentNo = VibUnitParentNo;
    mVibFadeType = FADE_TYPE_UNIT;
    updateFadeParam();
    return mVibrationId;
}

inline s32 sVibration::VibControl::setFadeParam(const MtVector3& ViewPos, uCoord* pVibUnit, s32 VibUnitParentNo) {
    if (pVibUnit != nullptr && pVibUnit->isEnable()) {
        mViewPos = ViewPos;
        mViewFadeType = FADE_TYPE_POS;
        mpVibUnit = pVibUnit;
        mVibUnitParentNo = VibUnitParentNo;
        mVibFadeType = FADE_TYPE_UNIT;
        updateFadeParam();
        return mVibrationId;
    } else {
        kill();
        return -1;
    }
}

