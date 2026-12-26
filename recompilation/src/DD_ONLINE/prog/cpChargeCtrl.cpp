// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpChargeCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cpComponent.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sMain.h"
#include "uDDOModel.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpChargeCtrl::getDTI() const {
    return cpChargeCtrl::DTI;
}

void* cpChargeCtrl::operator new(size_t sz, u32 align) {
    return cpChargeCtrl::getAllocator()->memAlloc(sz, align, cpChargeCtrl::DTI.getID());
}

cpChargeCtrl::cpChargeCtrl() : mJustTimeMax() {
    mIsCharging = false;
    mNowChargeLevel = 0;
    mCharge_Gi[4] = 0.0f;
    mCharge_Gi[2] = 0.0f;
    mCharge_Gi[3] = 0.0f;
    mCharge_Gi[0] = 0.0f;
    mCharge_Gi[1] = 0.0f;
    mChargeSpeed_Gi[3] = 0.0f;
    mChargeSpeed_Gi[4] = 0.0f;
    mChargeSpeed_Gi[1] = 0.0f;
    mChargeSpeed_Gi[2] = 0.0f;
    mChargeMax_Gi[4] = 0.0f;
    mChargeSpeed_Gi[0] = 0.0f;
    mChargeMax_Gi[2] = 0.0f;
    mChargeMax_Gi[3] = 0.0f;
    mChargeMax_Gi[0] = 0.0f;
    mChargeMax_Gi[1] = 0.0f;
    mMaxChargeLevel = 1;
    mChargeType = 0;
    mMgcShortChargeHosei = 1.0f;
    mPysShortChargeHosei = 1.0f;
    mIsEnableGage = true;
    mIsPoseCharge = false;
    mpModel = nullptr;
    mIsGoingNextLevel = false;
    mIsJust = false;
    mJustCheck = 7.0f;
}

cpChargeCtrl::~cpChargeCtrl() {
}

void cpChargeCtrl::setup() {
    this->cpComponent::setup();
    mpModel = static_cast<uDDOModel*>(getOwner());
}

void cpChargeCtrl::updatePtr() {
    this->cpComponent::updatePtr();
}

void cpChargeCtrl::update(f32 deltaTime) {
    mIsGoingNextLevel = false;
    if (mIsCharging && !mIsPoseCharge) {
        if (mNowChargeLevel < mMaxChargeLevel) {
            f32 rate = 1.0f;
            if (mpModel->isHuman()) {
                uHuman* t0 = static_cast<uHuman*>(mpModel);
                if ((t0->getJob() == nHuman::JOB_ID_06 || mIsEnableGage) && t0->isHittingShortCharge()) {
                    rate = mChargeType == 1 ? mMgcShortChargeHosei : mPysShortChargeHosei;
                }
            }
            mCharge_Gi[mNowChargeLevel] = mCharge_Gi[mNowChargeLevel] + rate * (deltaTime * mChargeSpeed_Gi[mNowChargeLevel]);
        }
        f32 charge = mCharge_Gi[mNowChargeLevel];
        f32 chargeMax = mChargeMax_Gi[mNowChargeLevel];
        if (charge > chargeMax) {
            if (mNowChargeLevel < mMaxChargeLevel) {
                mNowChargeLevel++;
                mJustCheck = 0.0f;
                mIsGoingNextLevel = true;
                uDDOModel* pDDOModel = static_cast<uDDOModel*>(mpOwner->cast(uDDOModel::DTI));
                if (pDDOModel != nullptr) {
                    pDDOModel->requestOutline(mIsEnableGage ? 12 : 29);
                }
            } else {
                mCharge_Gi[mNowChargeLevel] = chargeMax;
            }
        }
        mJustCheck += sMain::getInstance()->getDeltaTime();
    }
}

void cpChargeCtrl::endCharge() {
    init();
}

void cpChargeCtrl::setupChargeStart(u8 maxLevel, bool flg, u8 uChgType) {
    mIsGoingNextLevel = false;
    mIsCharging = false;
    mCharge_Gi[4] = 0.0f;
    mCharge_Gi[2] = 0.0f;
    mCharge_Gi[3] = 0.0f;
    mCharge_Gi[0] = 0.0f;
    mCharge_Gi[1] = 0.0f;
    mChargeSpeed_Gi[3] = 0.0f;
    mChargeSpeed_Gi[4] = 0.0f;
    mChargeSpeed_Gi[1] = 0.0f;
    mChargeSpeed_Gi[2] = 0.0f;
    mChargeMax_Gi[4] = 0.0f;
    mChargeSpeed_Gi[0] = 0.0f;
    mChargeMax_Gi[2] = 0.0f;
    mChargeMax_Gi[3] = 0.0f;
    mChargeMax_Gi[0] = 0.0f;
    mChargeMax_Gi[1] = 0.0f;
    mJustTimeMax.elems[4] = 0.0f;
    mJustTimeMax.elems[2] = 0.0f;
    mJustTimeMax.elems[3] = 0.0f;
    mJustTimeMax.elems[0] = 0.0f;
    mJustTimeMax.elems[1] = 0.0f;
    mMgcShortChargeHosei = 1.0f;
    mPysShortChargeHosei = 1.0f;
    mJustCheck = 7.0f;
    mNowChargeLevel = 0;
    mMaxChargeLevel = maxLevel;
    mChargeType = uChgType;
    mIsPoseCharge = false;
    mIsEnableGage = flg;
    uDDOModel* t0 = mpModel;
    if (t0->isMaster()) {
        if (!t0->mIsPlayer) {
            uDDOModel* t1 = mpModel;
            if (t1->isMaster()) {
                if (t1->mIsPawn) {
                    uHuman* pHm = static_cast<uHuman*>(mpModel);
                    pHm->mCheckCheatChageNow_Gi = 0.0f;
                    pHm->checkCalcCharge();
                }
            }
        } else {
            uHuman* pHm = static_cast<uHuman*>(mpModel);
            pHm->mCheckCheatChageNow_Gi = 0.0f;
            pHm->checkCalcCharge();
        }
    } else {
        uDDOModel* t1 = mpModel;
        if (t1->isMaster()) {
            if (t1->mIsPawn) {
                uHuman* pHm = static_cast<uHuman*>(mpModel);
                pHm->mCheckCheatChageNow_Gi = 0.0f;
                pHm->checkCalcCharge();
            }
        }
    }
}

void cpChargeCtrl::setChargeParm(u8 level, f32 chargeMax, f32 chargeSpeed, f32 justTimeMax) {
    mChargeMax_Gi[level] = chargeMax;
    mChargeSpeed_Gi[level] = chargeSpeed;
    mJustTimeMax.elems[(level <= 4) ? level : static_cast<u8>(0)] = justTimeMax;
}

void cpChargeCtrl::requestChargeStart() {
    mIsCharging = true;
}

void cpChargeCtrl::requestChargeMaxSoon() {
    if (!mIsCharging) {
        return;
    }
    mCharge_Gi[mNowChargeLevel] = mChargeMax_Gi[mNowChargeLevel];
}

f32 cpChargeCtrl::getChargeSpeedHosei() {
    uHuman* pHm = static_cast<uHuman*>(mpModel);
    if (pHm->isHuman() && (pHm->getJob() == 6 || mIsEnableGage) && pHm->isHittingShortCharge()) {
        if (mChargeType == 1) {
            return mMgcShortChargeHosei;
        }
        return mPysShortChargeHosei;
    }
    return 1.0f;
}

bool cpChargeCtrl::cheackJust() {
    if (mNowChargeLevel != 0) {
        if (mJustTimeMax.elems[(static_cast<unsigned int>(mNowChargeLevel - 1) <= 4) ? static_cast<unsigned int>(mNowChargeLevel - 1) : 0u] > mJustCheck) {
            return true;
        }
    }
    return false;
}

f32 cpChargeCtrl::getMinJustTime() {
    f32 nokori = mChargeMax_Gi[mNowChargeLevel] - mCharge_Gi[mNowChargeLevel];
    if (nokori > 0.0f) {
        f32 ret = nokori / mChargeSpeed_Gi[mNowChargeLevel] - mJustTimeMax.elems[mNowChargeLevel < 5 ? mNowChargeLevel : 0u];
        if (ret <= 0.0f) {
            ret = 0.0f;
        }
        return ret;
    }
    return 0.0f;
}

f32 cpChargeCtrl::getMaxJustTime() {
    if ((mChargeMax_Gi[mNowChargeLevel] - mCharge_Gi[mNowChargeLevel]) > 0.0f) {
        return (mChargeMax_Gi[mNowChargeLevel] - mCharge_Gi[mNowChargeLevel]) / mChargeSpeed_Gi[mNowChargeLevel];
    } else {
        return 0.0f;
    }
}

void cpChargeCtrl::chargeCut(f32 bairitu) {
    float t0 = mCharge_Gi[mNowChargeLevel];
    f32 chargeMax = mChargeMax_Gi[mNowChargeLevel];
    mCharge_Gi[mNowChargeLevel] = t0 * bairitu;
    if ((t0 * bairitu) > chargeMax) {
        mCharge_Gi[mNowChargeLevel] = chargeMax;
    }
}

inline cpChargeCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpChargeCtrl::MyDTI cpChargeCtrl::DTI("cpChargeCtrl", &::cpComponent::DTI, 200ul, 0u, 0u);

MtObject* cpChargeCtrl::MyDTI::newInstance() const {
    return new (16u) cpChargeCtrl;
}

