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

const MtDTI& cShlParamJob06CS14::getDTI() const {
    return cShlParamJob06CS14::DTI;
}

inline void cShlParamJob06CS14::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamJob06CS14::DTI)->memFree(p_addr);
}

MtDTI& cShlParamJob06CS14::getShlDTI() const {
    return uShlJob06CS14::DTI;
}

void cShlParamJob06CS14::createProperty(MtPropertyList& proplist) {
    this->cShlParamBase::createProperty(proplist);
}

void cShlParamJob06CS14::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
}

MtObject* cShlParamJob06CS14::MyDTI::newInstance() const {
    return new (16u) cShlParamJob06CS14;
}

const MtDTI& uShlJob06CS14::getDTI() const {
    return uShlJob06CS14::DTI;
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
    // Approximate from the ELF
    this->uShlBase::updateSub();
    uDDOModel* t0 = mpOwner;
    if (t0 != nullptr) {
        if (t0->mIsHuman) {
            if (t0->getActMgrPtr() != nullptr) {
                u32 ActNo = t0->getActMgrPtr()->getActionNo();
                if (ActNo != 4164) {
                    if (ActNo == 4163) {
                        if (mChargeEfcHnd == nullptr) {
                            mChargeEfcHnd = reqAnchorEffect(mPos, 3);
                        }
                        if (mFirstEfcHnd != nullptr) {
                            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mFirstEfcHnd, 1u);
                            mFirstEfcHnd = nullptr;
                        }
                        if (mShotAfterEfcHnd != nullptr) {
                            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mShotAfterEfcHnd, 1u);
                            mShotAfterEfcHnd = nullptr;
                        }
                        if (mChargeShotEfcHnd != nullptr) {
                            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeShotEfcHnd, 1u);
                            mChargeShotEfcHnd = nullptr;
                        }
                        mAlreadyShot = true;
                    } else {
                        if (ActNo != 4158) {
                            if (mpOwner != nullptr) {
                                if (t0->mIsHuman) {
                                    if (mShotAfterEfcHnd == nullptr) {
                                        if (mAlreadyShot) {
                                            mShotAfterEfcHnd = reqAnchorEffect(mPos, 1);
                                            if (mFirstEfcHnd != nullptr) {
                                                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mFirstEfcHnd, 1u);
                                                mFirstEfcHnd = nullptr;
                                            }
                                            if (mChargeEfcHnd != nullptr) {
                                                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeEfcHnd, 1u);
                                                mChargeEfcHnd = nullptr;
                                            }
                                            if (mChargeShotEfcHnd != nullptr) {
                                                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeShotEfcHnd, 1u);
                                                mChargeShotEfcHnd = nullptr;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else {
                    if (!mAlreadyShot) {
                        if (mShotAfterEfcHnd == nullptr) {
                            mShotAfterEfcHnd = reqAnchorEffect(mPos, 1);
                            if (mFirstEfcHnd != nullptr) {
                                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mFirstEfcHnd, 1u);
                                mFirstEfcHnd = nullptr;
                            }
                            if (mChargeEfcHnd != nullptr) {
                                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeEfcHnd, 1u);
                                mChargeEfcHnd = nullptr;
                            }
                            if (mChargeShotEfcHnd != nullptr) {
                                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeShotEfcHnd, 1u);
                                mChargeShotEfcHnd = nullptr;
                            }
                        } else {
                            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mShotAfterEfcHnd, 1u);
                            mShotAfterEfcHnd = nullptr;
                            mShotAfterEfcHnd = reqAnchorEffect(mPos, 1);
                            if (mFirstEfcHnd == nullptr) {
                                if (mChargeEfcHnd != nullptr) {
                                    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeEfcHnd, 1u);
                                    mChargeEfcHnd = nullptr;
                                }
                                if (mChargeShotEfcHnd != nullptr) {
                                    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeShotEfcHnd, 1u);
                                    mChargeShotEfcHnd = nullptr;
                                }
                            } else {
                                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mFirstEfcHnd, 1u);
                                mFirstEfcHnd = nullptr;
                                if (mChargeEfcHnd == nullptr) {
                                    if (mChargeShotEfcHnd != nullptr) {
                                        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeShotEfcHnd, 1u);
                                        mChargeShotEfcHnd = nullptr;
                                    }
                                } else {
                                    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeEfcHnd, 1u);
                                    mChargeEfcHnd = nullptr;
                                    if (mChargeShotEfcHnd != nullptr) {
                                        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeShotEfcHnd, 1u);
                                        mChargeShotEfcHnd = nullptr;
                                    }
                                }
                            }
                        }
                        mAlreadyShot = true;
                    } else {
                        if (mShotAfterEfcHnd == nullptr) {
                            mShotAfterEfcHnd = reqAnchorEffect(mPos, 1);
                        }
                        if (mFirstEfcHnd != nullptr) {
                            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mFirstEfcHnd, 1u);
                            mFirstEfcHnd = nullptr;
                        }
                        if (mChargeEfcHnd != nullptr) {
                            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeEfcHnd, 1u);
                            mChargeEfcHnd = nullptr;
                        }
                        if (mChargeShotEfcHnd != nullptr) {
                            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeShotEfcHnd, 1u);
                            mChargeShotEfcHnd = nullptr;
                        }
                    }
                }
            } else {
                if (t0->mIsHuman) {
                    if (mShotAfterEfcHnd == nullptr) {
                        if (mAlreadyShot) {
                            mShotAfterEfcHnd = reqAnchorEffect(mPos, 1);
                            if (mFirstEfcHnd != nullptr) {
                                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mFirstEfcHnd, 1u);
                                mFirstEfcHnd = nullptr;
                            }
                            if (mChargeEfcHnd != nullptr) {
                                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeEfcHnd, 1u);
                                mChargeEfcHnd = nullptr;
                            }
                            if (mChargeShotEfcHnd != nullptr) {
                                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeShotEfcHnd, 1u);
                                mChargeShotEfcHnd = nullptr;
                            }
                        }
                    }
                }
            }
        } else {
            if (t0->mIsHuman) {
                if (mShotAfterEfcHnd == nullptr) {
                    if (mAlreadyShot) {
                        mShotAfterEfcHnd = reqAnchorEffect(mPos, 1);
                        if (mFirstEfcHnd != nullptr) {
                            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mFirstEfcHnd, 1u);
                            mFirstEfcHnd = nullptr;
                        }
                        if (mChargeEfcHnd != nullptr) {
                            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeEfcHnd, 1u);
                            mChargeEfcHnd = nullptr;
                        }
                        if (mChargeShotEfcHnd != nullptr) {
                            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mChargeShotEfcHnd, 1u);
                            mChargeShotEfcHnd = nullptr;
                        }
                    }
                }
            }
        }
    }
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

MtObject* uShlJob06CS14::MyDTI::newInstance() const {
    return new (16u) uShlJob06CS14;
}

inline uShlJob06CS14::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlJob06CS14::MyDTI uShlJob06CS14::DTI("uShlJob06CS14", &::uShlBase::DTI, 10976ul, 0u, 0u);

inline cShlParamJob06CS14::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamJob06CS14::MyDTI cShlParamJob06CS14::DTI("cShlParamJob06CS14", &::cShlParamBase::DTI, 352ul, 0u, 0u);

