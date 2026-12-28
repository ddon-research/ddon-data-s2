// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlJob04CS14.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cEfcHandle.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uShlBase.h"
#include "uShlCustomSpline.h"
#include "uShlSpline.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uShlJob04CS14::MyDTI::newInstance() const {
    return new (16u) uShlJob04CS14;
}

MtObject* cShlParamJob04CS14::MyDTI::newInstance() const {
    return new (16u) cShlParamJob04CS14;
}

void uShlJob04CS14::setup() {
    this->uShlSpline::setup();
    if (mFirstEfcHnd == nullptr) {
        mFirstEfcHnd = reqBlastOptionEffect(mPos, 0);
    }
    if (mShotAfterEfcHnd != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mShotAfterEfcHnd, 1u);
        mShotAfterEfcHnd = nullptr;
    }
    mAlreadyShot = false;
    mIsNeedShotClear = false;
}

void uShlJob04CS14::updateSub() {
    uShlCustomSpline::updateSub();
    u32 ActNo = 0;
    if (mpOwner != nullptr && mpOwner->isHuman()) {
        uHuman* pHu = static_cast<uHuman*>(mpOwner);
        if (pHu->getActMgrPtr() != nullptr) {
            ActNo = pHu->getActMgrPtr()->getActionNo();
        }
    }
    switch (ActNo) {
        case nHuman::ACT_JOB_04_BASE_S_LV1:
        case nHuman::ACT_JOB_04_BASE_S_LV2:
        case nHuman::ACT_JOB_04_BASE_S_LV3:
        case nHuman::ACT_JOB_04_BASE_AIR_S:
            if (!mAlreadyShot) {
                reqBlastOptionEfType(BLAST_OPTION_SHOT_AFTER);
                mAlreadyShot = true;
                mIsNeedShotClear = false;
            } else if (mIsNeedShotClear) {
                if (mShotAfterEfcHnd != nullptr) {
                    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mShotAfterEfcHnd, sEffectExt::EFC_END_TYPE_FINISH);
                    mShotAfterEfcHnd = nullptr;
                }
                reqBlastOptionEfType(BLAST_OPTION_SHOT_AFTER);
                mIsNeedShotClear = false;
            }
            break;
        case nHuman::ACT_JOB_04_BASE_PRE_S:
        case nHuman::ACT_JOB_04_BASE_AIR_PRE_S:
            mIsNeedShotClear = true;
            break;
        default:
            break;
    }
}

void uShlJob04CS14::movePos() {
    if (!mIsGoal) {
        f32 maxDistance = mSpline.getMaxDistance();
        if (maxDistance == 0.0f) {
            requestKill();
            return;
        }
        f32 rate = mDistance / maxDistance;
        if (rate >= 1.0f) {
            if ((getShlParam()->shlOptionSpline & 0x10) != 0) {
                mDistance -= maxDistance;
                if (mDistance < 0.0f) {
                    mDistance = 0.0f;
                }
                rate = mDistance / maxDistance;
            } else {
                rate = 1.0f;
                mIsGoal = true;
            }
        }
        MtVector3 pos = mSpline.getPosition(rate);
        if ((getShlParam()->shlOptionSpline & 0x100) != 0 && mpOwner != nullptr) {
            MtVector3 nowTargetPos = mpOwner->getWorldMatrix(-1).m[3];
            nowTargetPos = pos.transform(mpOwner->getWorldMatrix(-1));
            MtVector3 nowPos = getWorldPos();
            if (!mIsFirst) {
                f32 addrate = 1.0f;
                if (getShlParam()->mhokan != 0.0f) {
                    addrate = 1.0f / getShlParam()->mhokan;
                }
                MtVector3 temp = (nowTargetPos - nowPos) * addrate;
                if (temp.length() > 1.1920929e-07f) {
                    nowPos += temp;
                }
            } else {
                nowPos = nowTargetPos;
                mIsFirst = false;
            }
            setPos(nowPos);
        } else {
            setPos(pos);
        }
    } else {
        f32 endTime = getShlParam()->followTime;
        if (mEndTimer < endTime) {
            if (mMoveVelocity.length() > 0.001f) {
                MtVector3 moveVec = mMoveVelocity.normalizeFast();
                MtVector3 pos = mPos;
                pos += moveVec * (mSpeedZ * getDeltaTime());
                setPos(pos);
            }
        } else {
            requestKill();
        }
        mEndTimer += getDeltaTime();
    }
    mSpeedZ += mSpeedAccel * getDeltaTime();
    if (mSpeedZ > mSpeedMax) {
        mSpeedZ = mSpeedMax;
    }
    mDistance += mSpeedZ * getDeltaTime();
    if (mpOwner != nullptr) {
        setAngle(mpOwner->getWorldMatrix(0));
    }
}

cEfcHandle* uShlJob04CS14::reqBlastOptionEffect(const MtVector3& pos, s32 no) {
    if (mprEpv == nullptr) {
        return nullptr;
    }
    if (mpOwner != nullptr && !mpOwner->mIsPlayer &&
        (getShlParamBase()->efOption & cShlParamBase::EO_PL_ONLY) != 0) {
        return nullptr;
    }
    
    sEffectExt::EfcParam param;
    if ((getShlParamBase()->efOption & cShlParamBase::EO_SHL_CONST) != 0) {
        param.setParent(getEfctParent(), -1);
    } else {
        param.setPos(pos);
    }
    uDDOModel* pOrigin = this;
    if ((getShlParamBase()->efOption & cShlParamBase::EO_ORIGIN_ONER) != 0) {
        pOrigin = mpOwner;
    }
    param.setMaterialFlag(mMaterialFlag);
    return static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(mprEpv, 0, no, param, pOrigin);
}

void uShlJob04CS14::kill() {
    this->uShlBase::kill();
    if (mFirstEfcHnd != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mFirstEfcHnd, 1u);
        mFirstEfcHnd = nullptr;
    }
    if (mShotAfterEfcHnd == nullptr) {
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mShotAfterEfcHnd, 1u);
    mShotAfterEfcHnd = nullptr;
}

void uShlJob04CS14::updateEfcHandle() {
    this->uShlBase::updateEfcHandle();
    if (mFirstEfcHnd != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mFirstEfcHnd)) {
            mFirstEfcHnd->mpOwner = nullptr;
            mFirstEfcHnd = nullptr;
        }
    }
    if (mShotAfterEfcHnd == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mShotAfterEfcHnd)) {
        return;
    }
    mShotAfterEfcHnd->mpOwner = nullptr;
    mShotAfterEfcHnd = nullptr;
}

const MtDTI& uShlJob04CS14::getDTI() const {
    return uShlJob04CS14::DTI;
}

void cShlParamJob04CS14::createProperty(MtPropertyList& proplist) {
    this->cShlParamCustomSpline::createProperty(proplist);
}

const MtDTI& cShlParamJob04CS14::getDTI() const {
    return cShlParamJob04CS14::DTI;
}

MtDTI& cShlParamJob04CS14::getShlDTI() const {
    return uShlJob04CS14::DTI;
}

void cShlParamJob04CS14::copy(const cShlParamBase* pParamBase) {
    cShlParamSpline::copy(pParamBase);
    const cShlParamJob04CS14* pParam = static_cast<const cShlParamJob04CS14*>(pParamBase);
    for (s8 i = 0; i < 10; i++) {
        mCustomTime[i] = pParam->mCustomTime[i];
    }
    mMyCustomSkillId = pParam->mMyCustomSkillId;
}

inline uShlJob04CS14::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlJob04CS14::MyDTI uShlJob04CS14::DTI("uShlJob04CS14", &::uShlCustomSpline::DTI, 11488ul, 0u, 0u);

inline cShlParamJob04CS14::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamJob04CS14::MyDTI cShlParamJob04CS14::DTI("cShlParamJob04CS14", &::cShlParamCustomSpline::DTI, 560ul, 0u, 0u);

