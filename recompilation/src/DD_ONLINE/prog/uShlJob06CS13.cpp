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

const MtDTI& cShlParamJob06CS13::getDTI() const {
    return cShlParamJob06CS13::DTI;
}

MtDTI& cShlParamJob06CS13::getShlDTI() const {
    return uShlJob06CS13::DTI;
}

void cShlParamJob06CS13::createProperty(MtPropertyList& proplist) {
    this->cShlParamCustomSpline::createProperty(proplist);
}

void cShlParamJob06CS13::copy(const cShlParamBase* pParamBase) {
    cShlParamSpline::copy(pParamBase);
    const cShlParamJob06CS13* pParam = static_cast<const cShlParamJob06CS13*>(pParamBase);
    for (s8 i = 0; i < 10; i++) {
        mCustomTime[i] = pParam->mCustomTime[i];
    }
    mMyCustomSkillId = pParam->mMyCustomSkillId;
}

MtObject* cShlParamJob06CS13::MyDTI::newInstance() const {
    return new (16u) cShlParamJob06CS13;
}

const MtDTI& uShlJob06CS13::getDTI() const {
    return uShlJob06CS13::DTI;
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

__attribute__((weak)) void uShlJob06CS13::updateSub() {
    DDON_STUB("uShlJob06CS13::updateSub")
    /* stub */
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

__attribute__((weak)) void uShlJob06CS13::movePos() {
    DDON_STUB("uShlJob06CS13::movePos")
    /* stub */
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

MtObject* uShlJob06CS13::MyDTI::newInstance() const {
    return new (16u) uShlJob06CS13;
}

inline uShlJob06CS13::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlJob06CS13::MyDTI uShlJob06CS13::DTI("uShlJob06CS13", &::uShlCustomSpline::DTI, 11520ul, 0u, 0u);

inline cShlParamJob06CS13::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamJob06CS13::MyDTI cShlParamJob06CS13::DTI("cShlParamJob06CS13", &::cShlParamCustomSpline::DTI, 560ul, 0u, 0u);

