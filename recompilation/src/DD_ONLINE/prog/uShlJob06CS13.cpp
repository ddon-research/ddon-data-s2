// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlJob06CS13.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cContextPlayerInfo.h"
#include "cEfcHandle.h"
#include "cHumanActId.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpChargeCtrl.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uShlBase.h"
#include "uShlCustomSpline.h"
#include "uShlSpline.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uShlJob06CS13::MyDTI::newInstance() const {
    return new (16u) uShlJob06CS13;
}

MtObject* cShlParamJob06CS13::MyDTI::newInstance() const {
    return new (16u) cShlParamJob06CS13;
}

void uShlJob06CS13::setup() {
    this->uShlSpline::setup();
    if (mFirstEfcHnd == nullptr) {
        mFirstEfcHnd = reqBarrettEffect(mPos, 0);
    }
    if (mShotAfterEfcHnd != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mShotAfterEfcHnd, 1u);
        mShotAfterEfcHnd = nullptr;
    }
    if (mChargeEfcHnd != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeEfcHnd, 1u);
        mChargeEfcHnd = nullptr;
    }
    if (mChargeShotEfcHnd == nullptr) {
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeShotEfcHnd, 1u);
    mChargeShotEfcHnd = nullptr;
}

void uShlJob06CS13::reqIceBarrettEfType(uShlJob06CS13::ICE_BARRETT_TYPE type) {
    switch (static_cast<unsigned int>(type - 1)) {
        case 0:
        {
            if (mFirstEfcHnd != nullptr) {
                goto region_cea5ba;
            } else {
                mFirstEfcHnd = reqBarrettEffect(mPos, 0);
                goto region_cea5ba;
            }
            break;
        }
        case 1:
        {
            if (mShotAfterEfcHnd != nullptr) {
                goto region_cea589;
            } else {
                mShotAfterEfcHnd = reqBarrettEffect(mPos, 1);
                goto region_cea589;
            }
            break;
        }
        case 2:
        {
            if (mChargeEfcHnd != nullptr) {
                goto region_cea589;
            } else {
                mChargeEfcHnd = reqBarrettEffect(mPos, 3);
                goto region_cea589;
            }
            break;
        }
        case 3:
        {
            if (mChargeShotEfcHnd != nullptr) {
                goto region_cea589;
            } else {
                if (mIsChargeShot) {
                    goto region_cea589;
                } else {
                    mChargeShotEfcHnd = reqBarrettEffect(mPos, 4);
                    mIsChargeShot = true;
                    goto region_cea589;
                }
            }
            break;
        }
        default:
        {
            if (mShotAfterEfcHnd == nullptr) {
                mShotAfterEfcHnd = reqBarrettEffect(mPos, 1);
            }
            break;
        }
    }
    if (type == ICE_BARRETT_FIRST) {
        goto region_cea5ba;
    }
    region_cea589:;
    if (mFirstEfcHnd != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mFirstEfcHnd, 1u);
        mFirstEfcHnd = nullptr;
    }
    if (type == ICE_BARRETT_SHOT_AFTER) {
        goto region_cea5eb;
    }
    region_cea5ba:;
    if (mShotAfterEfcHnd != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mShotAfterEfcHnd, 1u);
        mShotAfterEfcHnd = nullptr;
    }
    if (type == ICE_BARRETT_CHARGE) {
        goto region_cea61c;
    }
    region_cea5eb:;
    if (mChargeEfcHnd != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeEfcHnd, 1u);
        mChargeEfcHnd = nullptr;
    }
    if (type == ICE_BARRETT_CHARGE_SHOT) {
        return;
    }
    region_cea61c:;
    if (mChargeShotEfcHnd != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeShotEfcHnd, 1u);
        mChargeShotEfcHnd = nullptr;
    }
}

void uShlJob06CS13::updateSub() {
    uShlCustomSpline::updateSub();
    
    u32 ActNo = 0xffffffff;
    if (mpOwner != nullptr && mpOwner->isHuman()) {
        uHuman* pHu = static_cast<uHuman*>(mpOwner);
        if (pHu->getActMgrPtr() != nullptr) {
            ActNo = pHu->getActMgrPtr()->getActionNo();
        }
    }
    
    switch (mReqType) {
    case ICE_BARRETT_SHOT_AFTER:
        reqIceBarrettEfType(ICE_BARRETT_SHOT_AFTER);
        break;
    case ICE_BARRETT_CHARGE_SHOT:
        reqIceBarrettEfType(ICE_BARRETT_CHARGE_SHOT);
        break;
    default:
        break;
    }
    mReqType = ICE_BARRETT_TYPE_NONE;
    
    switch (ActNo) {
    case nHuman::ACT_JOB06_CUSTOM13_SPEAR_POSE:
        if (mpOwner != nullptr && mpOwner->isHuman()) {
            uHuman* pHu = static_cast<uHuman*>(mpOwner);
            if (pHu->getMotionNo(MOT_BLEND1) == nHuman::MOT_JOB06_ICE_SPEAR_SHOT_TOP) {
                if (mAlreadyShot) {
                    reqIceBarrettEfType(ICE_BARRETT_SHOT_AFTER);
                    mReqType = ICE_BARRETT_SHOT_AFTER;
                } else {
                    if (mShotAfterEfcHnd != nullptr) {
                        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mShotAfterEfcHnd, 1u);
                        mShotAfterEfcHnd = nullptr;
                    }
                    mReqType = ICE_BARRETT_SHOT_AFTER;
                    mAlreadyShot = true;
                }
            } else {
                if (pHu->getChargeCtrlPtr()->isCharging() && !pHu->getChargeCtrlPtr()->isChargeComplete()) {
                    if (mChargeEfcHnd == nullptr) {
                        mChargeEfcHnd = reqBarrettEffect(mPos, 3);
                    }
                } else {
                    if (mChargeEfcHnd != nullptr) {
                        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeEfcHnd, 1u);
                        mChargeEfcHnd = nullptr;
                    }
                }
                mAlreadyShot = false;
            }
        }
        break;
    case nHuman::ACT_JOB06_CUSTOM13_SPEAR_CHARGE_SHOT_PRE:
    case nHuman::ACT_JOB06_CUSTOM13_SPEAR_CHARGE_SHOT:
        mReqType = ICE_BARRETT_CHARGE_SHOT;
        break;
    default:
        if (mChargeEfcHnd != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeEfcHnd, 1u);
            mChargeEfcHnd = nullptr;
        }
        if (mChargeShotEfcHnd != nullptr || (mFirstEfcHnd == nullptr && mShotAfterEfcHnd == nullptr && mEndEfcHnd == nullptr)) {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeShotEfcHnd, 1u);
            mChargeShotEfcHnd = nullptr;
            mFirstEfcHnd = reqBarrettEffect(mPos, 0);
            mIsChargeShot = false;
        }
        break;
    }
}

cEfcHandle* uShlJob06CS13::reqBarrettEffect(const MtVector3& pos, s32 no) {
    if (mprEpv == nullptr) {
        return nullptr;
    }
    if (mpOwner != nullptr && !mpOwner->mIsPlayer && (getShlParam()->efOption & cShlParamBase::EO_PL_ONLY) != 0) {
        return nullptr;
    }
    sEffectExt::EfcParam param;
    if ((getShlParam()->efOption & cShlParamBase::EO_SHL_CONST) != 0) {
        param.setParent(getEfctParent(), -1);
    } else {
        param.setPos(pos);
    }
    uDDOModel* pOrigin = this;
    if ((getShlParam()->efOption & cShlParamBase::EO_ORIGIN_ONER) != 0) {
        pOrigin = mpOwner;
    }
    param.setMaterialFlag(mMaterialFlag);
    u32 index = 0;
    if (mpOwner != nullptr && mpOwner->isHuman()) {
        uHuman* pHu = static_cast<uHuman*>(mpOwner);
        if (pHu->getJob() == nHuman::JOB_ID_06) {
            nHuman::CUSTOM_SKILL_ENUM id = cHumanActId::getCustomSkillId(nHuman::ACT_JOB06_CUSTOM13, nHuman::JOB_ID_06);
            nHuman::HM_SKILL_LV lv = pHu->getCustomSkillLv(id);
            index = lv > nHuman::HM_SKILL_LV_05 ? 1 : 0;
        }
    }
    return static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(getEpvResource(), index, no, param, pOrigin);
}

void uShlJob06CS13::movePos() {
    if (!mIsGoal) {
        f32 maxDistance = mSpline.getMaxDistance();
        if (maxDistance == 0.0f) {
            requestKill();
            return;
        }
        f32 rate = mDistance / maxDistance;
        if (rate >= 1.0f) {
            if (getShlParam()->shlOptionSpline & cShlParamSpline::SO_SHL_SPLINE_LOOP) {
                mDistance -= maxDistance;
                if (mDistance < 0.0f) {
                    mDistance = 0.0f;
                }
                rate = mDistance / maxDistance;
            } else {
                mIsGoal = true;
                rate = 1.0f;
            }
        }
        MtVector3 pos = mSpline.getPosition(rate);
        if ((getShlParam()->shlOptionSpline & cShlParamSpline::SO_SHL_FOLLOW_ME) && mpOwner) {
            MtVector3 nowTargetPos = pos.transform(mpOwner->getWorldMatrix(-1));
            uModel::Joint* pJoint = mpOwner->getJointFromNo(0);
            if (pJoint) {
                nowTargetPos = pos.transform(pJoint->mWmat);
            }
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
    if (mpOwner) {
        setAngle(mpOwner->getWorldMatrix(0));
    }
}

void uShlJob06CS13::kill() {
    if (mChargeShotEfcHnd == nullptr) {
        if (!mIsChargeShot) {
            reqFinishEfct();
        }
    }
    this->uShlBase::kill();
    if (mFirstEfcHnd != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mFirstEfcHnd, 1u);
        mFirstEfcHnd = nullptr;
    }
    if (mShotAfterEfcHnd != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mShotAfterEfcHnd, 1u);
        mShotAfterEfcHnd = nullptr;
    }
    if (mChargeEfcHnd != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeEfcHnd, 1u);
        mChargeEfcHnd = nullptr;
    }
    if (mChargeShotEfcHnd == nullptr) {
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeShotEfcHnd, 1u);
    mChargeShotEfcHnd = nullptr;
}

void uShlJob06CS13::reqFinishEfct() {
    if (mprEpv == nullptr) {
        return;
    }
    if (mpOwner != nullptr && !mpOwner->mIsPlayer && (getShlParam()->efOption & cShlParamBase::EO_PL_ONLY) != 0) {
        return;
    }
    sEffectExt::EfcParam param;
    if ((getShlParam()->efOption & cShlParamBase::EO_SHL_CONST) != 0) {
        param.setParent(getEfctParent(), -1);
    } else {
        param.setPos(mPos);
    }
    uDDOModel* pOrigin = this;
    if ((getShlParam()->efOption & cShlParamBase::EO_ORIGIN_ONER) != 0) {
        pOrigin = mpOwner;
    }
    param.setMaterialFlag(mMaterialFlag);
    u32 index = 0;
    if (mpOwner != nullptr && mpOwner->isHuman()) {
        uHuman* pHu = static_cast<uHuman*>(mpOwner);
        if (pHu->getJob() == nHuman::JOB_ID_06) {
            nHuman::CUSTOM_SKILL_ENUM id = cHumanActId::getCustomSkillId(nHuman::ACT_JOB06_CUSTOM13, nHuman::JOB_ID_06);
            nHuman::HM_SKILL_LV lv = pHu->getCustomSkillLv(id);
            index = lv > nHuman::HM_SKILL_LV_05 ? 1 : 0;
        }
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(getEpvResource(), index, 2, param, pOrigin);
    mIsEffectFinish = true;
}

void uShlJob06CS13::updateEfcHandle() {
    this->uShlBase::updateEfcHandle();
    if (mFirstEfcHnd == nullptr) {
        if (mShotAfterEfcHnd == nullptr) {
            if (mChargeEfcHnd == nullptr) {
                if (mChargeShotEfcHnd != nullptr) {
                    if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mChargeShotEfcHnd)) {
                        mChargeShotEfcHnd->mpOwner = nullptr;
                        mChargeShotEfcHnd = nullptr;
                    }
                }
            } else {
                if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mChargeEfcHnd)) {
                    if (mChargeShotEfcHnd != nullptr) {
                        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mChargeShotEfcHnd)) {
                            mChargeShotEfcHnd->mpOwner = nullptr;
                            mChargeShotEfcHnd = nullptr;
                        }
                    }
                } else {
                    mChargeEfcHnd->mpOwner = nullptr;
                    mChargeEfcHnd = nullptr;
                    if (mChargeShotEfcHnd != nullptr) {
                        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mChargeShotEfcHnd)) {
                            mChargeShotEfcHnd->mpOwner = nullptr;
                            mChargeShotEfcHnd = nullptr;
                        }
                    }
                }
            }
        } else {
            if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mShotAfterEfcHnd)) {
                if (mChargeEfcHnd == nullptr) {
                    if (mChargeShotEfcHnd != nullptr) {
                        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mChargeShotEfcHnd)) {
                            mChargeShotEfcHnd->mpOwner = nullptr;
                            mChargeShotEfcHnd = nullptr;
                        }
                    }
                } else {
                    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mChargeEfcHnd)) {
                        if (mChargeShotEfcHnd != nullptr) {
                            if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mChargeShotEfcHnd)) {
                                mChargeShotEfcHnd->mpOwner = nullptr;
                                mChargeShotEfcHnd = nullptr;
                            }
                        }
                    } else {
                        mChargeEfcHnd->mpOwner = nullptr;
                        mChargeEfcHnd = nullptr;
                        if (mChargeShotEfcHnd != nullptr) {
                            if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mChargeShotEfcHnd)) {
                                mChargeShotEfcHnd->mpOwner = nullptr;
                                mChargeShotEfcHnd = nullptr;
                            }
                        }
                    }
                }
            } else {
                mShotAfterEfcHnd->mpOwner = nullptr;
                mShotAfterEfcHnd = nullptr;
                if (mChargeEfcHnd != nullptr) {
                    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mChargeEfcHnd)) {
                        if (mChargeShotEfcHnd != nullptr) {
                            if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mChargeShotEfcHnd)) {
                                mChargeShotEfcHnd->mpOwner = nullptr;
                                mChargeShotEfcHnd = nullptr;
                            }
                        }
                    } else {
                        mChargeEfcHnd->mpOwner = nullptr;
                        mChargeEfcHnd = nullptr;
                        if (mChargeShotEfcHnd != nullptr) {
                            if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mChargeShotEfcHnd)) {
                                mChargeShotEfcHnd->mpOwner = nullptr;
                                mChargeShotEfcHnd = nullptr;
                            }
                        }
                    }
                } else {
                    if (mChargeShotEfcHnd != nullptr) {
                        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mChargeShotEfcHnd)) {
                            mChargeShotEfcHnd->mpOwner = nullptr;
                            mChargeShotEfcHnd = nullptr;
                        }
                    }
                }
            }
        }
    } else {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mFirstEfcHnd)) {
            mFirstEfcHnd->mpOwner = nullptr;
            mFirstEfcHnd = nullptr;
        }
        if (mShotAfterEfcHnd == nullptr) {
            if (mChargeEfcHnd == nullptr) {
                if (mChargeShotEfcHnd != nullptr) {
                    if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mChargeShotEfcHnd)) {
                        mChargeShotEfcHnd->mpOwner = nullptr;
                        mChargeShotEfcHnd = nullptr;
                    }
                }
            } else {
                if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mChargeEfcHnd)) {
                    if (mChargeShotEfcHnd != nullptr) {
                        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mChargeShotEfcHnd)) {
                            mChargeShotEfcHnd->mpOwner = nullptr;
                            mChargeShotEfcHnd = nullptr;
                        }
                    }
                } else {
                    mChargeEfcHnd->mpOwner = nullptr;
                    mChargeEfcHnd = nullptr;
                    if (mChargeShotEfcHnd != nullptr) {
                        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mChargeShotEfcHnd)) {
                            mChargeShotEfcHnd->mpOwner = nullptr;
                            mChargeShotEfcHnd = nullptr;
                        }
                    }
                }
            }
        } else {
            if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mShotAfterEfcHnd)) {
                mShotAfterEfcHnd->mpOwner = nullptr;
                mShotAfterEfcHnd = nullptr;
            }
            if (mChargeEfcHnd != nullptr) {
                if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mChargeEfcHnd)) {
                    mChargeEfcHnd->mpOwner = nullptr;
                    mChargeEfcHnd = nullptr;
                }
            }
            if (mChargeShotEfcHnd != nullptr) {
                if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mChargeShotEfcHnd)) {
                    mChargeShotEfcHnd->mpOwner = nullptr;
                    mChargeShotEfcHnd = nullptr;
                }
            }
        }
    }
    if (mEndEfcHnd != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mEndEfcHnd)) {
            mEndEfcHnd->mpOwner = nullptr;
            mEndEfcHnd = nullptr;
        }
    }
}

const MtDTI& uShlJob06CS13::getDTI() const {
    return uShlJob06CS13::DTI;
}

void cShlParamJob06CS13::createProperty(MtPropertyList& proplist) {
    this->cShlParamCustomSpline::createProperty(proplist);
}

const MtDTI& cShlParamJob06CS13::getDTI() const {
    return cShlParamJob06CS13::DTI;
}

MtDTI& cShlParamJob06CS13::getShlDTI() const {
    return uShlJob06CS13::DTI;
}

void cShlParamJob06CS13::copy(const cShlParamBase* pParamBase) {
    cShlParamSpline::copy(pParamBase);
    const cShlParamJob06CS13* pParam = static_cast<const cShlParamJob06CS13*>(pParamBase);
    for (s8 i = 0; i < 10; i++) {
        mCustomTime[i] = pParam->mCustomTime[i];
    }
    mMyCustomSkillId = pParam->mMyCustomSkillId;
}

inline uShlJob06CS13::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlJob06CS13::MyDTI uShlJob06CS13::DTI("uShlJob06CS13", &::uShlCustomSpline::DTI, 11520ul, 0u, 0u);

inline cShlParamJob06CS13::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamJob06CS13::MyDTI cShlParamJob06CS13::DTI("cShlParamJob06CS13", &::cShlParamCustomSpline::DTI, 560ul, 0u, 0u);

