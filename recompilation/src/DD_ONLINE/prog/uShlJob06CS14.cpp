// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlJob06CS14.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cContextPlayerInfo.h"
#include "cEfcHandle.h"
#include "cHumanActId.h"
#include "cpActionManager.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cShlParamJob06CS14::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamJob06CS14::DTI)->memFree(p_addr);
}

MtObject* uShlJob06CS14::MyDTI::newInstance() const {
    return new (16u) uShlJob06CS14;
}

MtObject* cShlParamJob06CS14::MyDTI::newInstance() const {
    return new (16u) cShlParamJob06CS14;
}

void uShlJob06CS14::setup() {
    this->uShlBase::setup();
    if (mFirstEfcHnd == nullptr) {
        mFirstEfcHnd = reqAnchorEffect(mPos, 0);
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

void uShlJob06CS14::updateSub() {
    this->uShlBase::updateSub();
    if (mpOwner != nullptr && mpOwner->isHuman()) {
        uHuman* pHu = static_cast<uHuman*>(mpOwner);
        if (pHu->getActMgrPtr() != nullptr) {
            u32 ActNo = pHu->getActMgrPtr()->getActionNo();
            if (ActNo == nHuman::ACT_JOB06_CUSTOM14_FINISH_CHAIN) {
                if (mAlreadyShot) {
                    reqAnchorEfType(ANCHOR_ACTIVE_AFTER);
                } else {
                    if (mShotAfterEfcHnd != nullptr) {
                        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mShotAfterEfcHnd, 1u);
                        mShotAfterEfcHnd = nullptr;
                    }
                    reqAnchorEfType(ANCHOR_ACTIVE_AFTER);
                    mAlreadyShot = true;
                }
                return;
            } else if (ActNo == nHuman::ACT_JOB06_CUSTOM14_CHAIN_LOOP) {
                reqAnchorEfType(ANCHOR_ACTIVE);
                mAlreadyShot = true;
                return;
            } else if (ActNo == nHuman::ACT_JOB06_CUSTOM14) {
                return;
            }
        }
    }
    if (mpOwner != nullptr && mpOwner->isHuman()) {
        if (mShotAfterEfcHnd == nullptr && mAlreadyShot) {
            reqAnchorEfType(ANCHOR_ACTIVE_AFTER);
        }
    }
}

cEfcHandle* uShlJob06CS14::reqAnchorEffect(const MtVector3& pos, s32 no) {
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
    if (mpOwner != nullptr && mpOwner->mIsHuman) {
        uHuman* pHu = static_cast<uHuman*>(mpOwner);
        if (pHu->getJob() == static_cast<nHuman::JOB_ENUM>(6) && no == 3) {
            nHuman::CUSTOM_SKILL_ENUM id = cHumanActId::getCustomSkillId(4158u, static_cast<nHuman::JOB_ENUM>(6));
            nHuman::HM_SKILL_LV lv = pHu->getCustomSkillLv(id);
            no = lv > 5 ? 4 : 3;
        }
    }
    return static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(mprEpv, 0, no, param, pOrigin);
}

void uShlJob06CS14::kill() {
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

void uShlJob06CS14::reqFinishEfct() {
    if (mprEpv == nullptr) {
        return;
    }
    if (mpOwner != nullptr && !mpOwner->mIsPlayer &&
        (getShlParamBase()->efOption & cShlParamBase::EO_PL_ONLY) != 0) {
        return;
    }
    
    sEffectExt::EfcParam param;
    param.setParent(getEfctParent(), -1);
    uDDOModel* pOrigin = this;
    if ((getShlParamBase()->efOption & cShlParamBase::EO_ORIGIN_ONER) != 0) {
        pOrigin = mpOwner;
    }
    param.setMaterialFlag(mMaterialFlag);
    static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(mprEpv, 0, 2, param, pOrigin);
    mIsEffectFinish = true;
}

void uShlJob06CS14::updateEfcHandle() {
    this->uShlBase::updateEfcHandle();
    if (mFirstEfcHnd != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mFirstEfcHnd)) {
            mFirstEfcHnd->mpOwner = nullptr;
            mFirstEfcHnd = nullptr;
        }
    }
    if (mShotAfterEfcHnd != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mShotAfterEfcHnd)) {
            mShotAfterEfcHnd->mpOwner = nullptr;
            mShotAfterEfcHnd = nullptr;
        }
    }
    if (mChargeShotEfcHnd == nullptr) {
        return;
    }
    if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mChargeShotEfcHnd)) {
        mChargeShotEfcHnd->mpOwner = nullptr;
        mChargeShotEfcHnd = nullptr;
    } else {
        if (mChargeShotEfcHnd != nullptr) {
            if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mChargeShotEfcHnd)) {
                mChargeShotEfcHnd->mpOwner = nullptr;
                mChargeShotEfcHnd = nullptr;
            }
        }
    }
}

const MtDTI& uShlJob06CS14::getDTI() const {
    return uShlJob06CS14::DTI;
}

void cShlParamJob06CS14::createProperty(MtPropertyList& proplist) {
    this->cShlParamBase::createProperty(proplist);
}

const MtDTI& cShlParamJob06CS14::getDTI() const {
    return cShlParamJob06CS14::DTI;
}

MtDTI& cShlParamJob06CS14::getShlDTI() const {
    return uShlJob06CS14::DTI;
}

void cShlParamJob06CS14::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
}

inline uShlJob06CS14::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlJob06CS14::MyDTI uShlJob06CS14::DTI("uShlJob06CS14", &::uShlBase::DTI, 10976ul, 0u, 0u);

inline cShlParamJob06CS14::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamJob06CS14::MyDTI cShlParamJob06CS14::DTI("cShlParamJob06CS14", &::cShlParamBase::DTI, 352ul, 0u, 0u);

