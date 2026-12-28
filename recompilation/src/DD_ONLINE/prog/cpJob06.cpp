// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpJob06.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cAction.h"
#include "cContextPlayerInfo.h"
#include "cEfcHandle.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "cHitInfoAfter.h"
#include "cHumanActId.h"
#include "cJob06Action.h"
#include "cNetGameServer.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpChantCommand.h"
#include "cpChargeCtrl.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpInput.h"
#include "cpJobBase.h"
#include "cpKeyCommand.h"
#include "cpObjCollision.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "nKeyCommand.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "rEffectProvider.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sShlManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nKeyCommand::stKeyCommand Job06BaseActCommand[13] = {
    {8192, 4294967295, 1, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8192, 4294967295, 1, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8198, 4294967295, 2, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8198, 4294967295, 2, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8206, 11, 10, 1, 0, 2, 0, 3, 4, 0, 89, 0, 255, false},
    {8207, 4294967295, 10, 1, 0, 2, 0, 3, 4, 0, 89, 0, 255, false},
    {25, 8206, 10, 4, 0, 2, 0, 3, 65535, 0, 0, 0, 255, true},
    {25, 8207, 10, 4, 0, 2, 0, 3, 65535, 0, 0, 0, 255, true},
    {8208, 4294967295, 14, 1, 0, 1, 0, 7, 8, 0, 48, 0, 255, false},
    {8205, 8202, 10, 1, 0, 32, 0, 3, 4, 0, 0, 0, 255, false},
    {8203, 8202, 1, 5, 0, 32, 0, 65535, 65535, 0, 30, 0, 255, true},
    {8202, 4294967295, 1, 1, 0, 32, 0, 1, 2, 1, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job06CustomSkillCommand[56] = {
    {4096, 4294967295, 3, 1, 0, 1, 256, 5, 6, 2, 0, 0, 1, false},
    {4098, 4096, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 5, 1, true},
    {4098, 4097, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 5, 1, true},
    {4100, 4099, 0, 7, 0, 1, 0, 9, 10, 0, 32, 0, 1, false},
    {4102, 4294967295, 3, 1, 0, 1, 0, 5, 6, 2, 0, 0, 2, false},
    {4104, 4102, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 0, 2, true},
    {4104, 4103, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 0, 2, true},
    {4106, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 3, false},
    {4108, 4106, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 0, 3, true},
    {4108, 4107, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 0, 3, true},
    {4110, 4294967295, 3, 1, 0, 1, 256, 5, 6, 2, 0, 0, 4, false},
    {4112, 4110, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 0, 4, true},
    {4112, 4111, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 0, 4, true},
    {4114, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 5, false},
    {4116, 4114, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 0, 5, true},
    {4116, 4115, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 0, 5, true},
    {4118, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 6, false},
    {4120, 4118, 3, 6, 0, 1, 0, 65535, 65535, 2, 30, 0, 6, false},
    {4120, 4119, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 0, 6, true},
    {4122, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 7, false},
    {4124, 4122, 3, 1, 0, 1, 0, 65535, 65535, 2, 30, 0, 7, false},
    {4124, 4123, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 0, 7, true},
    {4124, 4122, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 0, 7, true},
    {4126, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 8, false},
    {4128, 4126, 3, 6, 0, 1, 0, 65535, 65535, 2, 30, 0, 8, false},
    {4128, 4127, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 0, 8, true},
    {4128, 4126, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 0, 8, true},
    {4130, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 9, false},
    {4132, 4130, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 0, 9, true},
    {4132, 4131, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 0, 9, true},
    {4134, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 10, false},
    {4136, 4134, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 0, 10, true},
    {4136, 4135, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 0, 10, true},
    {4138, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 11, false},
    {4140, 4138, 3, 6, 0, 1, 0, 65535, 65535, 2, 30, 0, 11, false},
    {4140, 4139, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 0, 11, true},
    {4142, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 12, false},
    {4144, 4143, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 0, 12, true},
    {4145, 4144, 3, 6, 0, 0, 0, 9, 65535, 2, 102, 0, 12, true},
    {4147, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 103, 0, 13, false},
    {4149, 4147, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 0, 13, true},
    {4149, 4148, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 0, 13, true},
    {4151, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 104, 0, 13, false},
    {4155, 4151, 3, 6, 0, 1, 0, 9, 10, 2, 105, 0, 13, true},
    {4155, 4151, 1, 4, 0, 1, 0, 9, 10, 2, 106, 0, 13, true},
    {4294967295, 4151, 13, 1, 0, 0, 0, 3, 4, 4, 0, 0, 13, false},
    {4294967295, 4151, 10, 1, 0, 1, 0, 3, 4, 4, 0, 0, 13, false},
    {4158, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 108, 0, 14, false},
    {4160, 4158, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 0, 14, true},
    {4160, 4159, 3, 6, 0, 0, 0, 65535, 65535, 2, 30, 0, 14, true},
    {4162, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 109, 0, 14, false},
    {4163, 4162, 0, 0, 0, 1, 0, 16, 65535, 0, 0, 0, 14, false},
    {4166, 4163, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 14, false},
    {4165, 4162, 13, 1, 0, 1, 0, 9, 10, 0, 0, 0, 14, false},
    {4165, 4163, 13, 1, 0, 1, 0, 9, 10, 0, 0, 0, 14, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommandForFunction Job06FuncCommandTbl[1] = {
    {-1, 0, 0, static_cast<nKeyCommand::KEY_CMD_FUNC_SP>(4294967295), 255},
};

inline cpJob06::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob06::MyDTI cpJob06::DTI("cpJob06", &::cpJobBase::DTI, 272ul, 0u, 0u);

MtObject* cpJob06::MyDTI::newInstance() const {
    return new (16u) cpJob06;
}

void* cpJob06::operator new(size_t sz, u32 align) {
    return cpJob06::getAllocator()->memAlloc(sz, align, cpJob06::DTI.getID());
}

cpJob06::~cpJob06() {
    if (mpAimEfcUnit != nullptr) {
        sUnit::getInstance()->remove(static_cast<cUnit*>(mpAimEfcUnit));
        if (mpAimEfcUnit != nullptr) {
            delete mpAimEfcUnit;
            mpAimEfcUnit = nullptr;
        }
    }
    if (mpEfcCS12Unit != nullptr) {
        sUnit::getInstance()->remove(static_cast<cUnit*>(mpEfcCS12Unit));
        if (mpEfcCS12Unit != nullptr) {
            delete mpEfcCS12Unit;
            mpEfcCS12Unit = nullptr;
        }
    }
    if (mpEfcCS14Unit == nullptr) {
        return;
    }
    sUnit::getInstance()->remove(static_cast<cUnit*>(mpEfcCS14Unit));
    if (mpEfcCS14Unit == nullptr) {
        return;
    }
    delete mpEfcCS14Unit;
    mpEfcCS14Unit = nullptr;
}

void cpJob06::updatePtr() {
    this->cpJobBase::updatePtr();
    if (mpAimEfcUnit != nullptr) {
        if (!mpAimEfcUnit->isEnable()) {
            mpAimEfcUnit = nullptr;
        }
    }
    if (mpEfcCS12Unit != nullptr) {
        if (!mpEfcCS12Unit->isEnable()) {
            mpEfcCS12Unit = nullptr;
        }
    }
    if (mpEfcCS14Unit == nullptr) {
        return;
    }
    if (mpEfcCS14Unit->isEnable()) {
        return;
    }
    mpEfcCS14Unit = nullptr;
}

void cpJob06::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mCS12Pos.x = offset.x + mCS12Pos.x;
    mCS12Pos.y = offset.y + mCS12Pos.y;
    mCS12Pos.z = offset.z + mCS12Pos.z;
}

void cpJob06::updateEfcHandle() {
    if (mpEfcHandle == nullptr) {
        if (!mIsCS12Effect) {
            if (mIsCS14AnchorEffect) {
                if (mEfcCS14AnchorHnd != nullptr) {
                    if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mEfcCS14AnchorHnd)) {
                        mEfcCS14AnchorHnd->mpOwner = nullptr;
                        mEfcCS14AnchorHnd = nullptr;
                    }
                }
            }
        } else {
            if (mEfcCS12Hnd == nullptr) {
                if (mIsCS14AnchorEffect) {
                    if (mEfcCS14AnchorHnd != nullptr) {
                        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mEfcCS14AnchorHnd)) {
                            mEfcCS14AnchorHnd->mpOwner = nullptr;
                            mEfcCS14AnchorHnd = nullptr;
                        }
                    }
                }
            } else {
                if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mEfcCS12Hnd)) {
                    if (mIsCS14AnchorEffect) {
                        if (mEfcCS14AnchorHnd != nullptr) {
                            if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mEfcCS14AnchorHnd)) {
                                mEfcCS14AnchorHnd->mpOwner = nullptr;
                                mEfcCS14AnchorHnd = nullptr;
                            }
                        }
                    }
                } else {
                    mEfcCS12Hnd->mpOwner = nullptr;
                    mEfcCS12Hnd = nullptr;
                    if (mIsCS14AnchorEffect) {
                        if (mEfcCS14AnchorHnd != nullptr) {
                            if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mEfcCS14AnchorHnd)) {
                                mEfcCS14AnchorHnd->mpOwner = nullptr;
                                mEfcCS14AnchorHnd = nullptr;
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcHandle)) {
            mpEfcHandle->mpOwner = nullptr;
            mpEfcHandle = nullptr;
        }
        if (mIsCS12Effect) {
            if (mEfcCS12Hnd != nullptr) {
                if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mEfcCS12Hnd)) {
                    mEfcCS12Hnd->mpOwner = nullptr;
                    mEfcCS12Hnd = nullptr;
                }
            }
        }
        if (mIsCS14AnchorEffect) {
            if (mEfcCS14AnchorHnd != nullptr) {
                if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mEfcCS14AnchorHnd)) {
                    mEfcCS14AnchorHnd->mpOwner = nullptr;
                    mEfcCS14AnchorHnd = nullptr;
                }
            }
        }
    }
    if (mEfcCS14Hnd != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mEfcCS14Hnd)) {
            mEfcCS14Hnd->mpOwner = nullptr;
            mEfcCS14Hnd = nullptr;
        }
    }
}

void cpJob06::setup() {
    this->cpJobBase::setup();
}

void cpJob06::kill() {
    if (mpAimEfcUnit != nullptr) {
        mpAimEfcUnit->kill();
    }
    if (mEfcCS12Hnd != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mEfcCS12Hnd, 1u);
        mEfcCS12Hnd = nullptr;
    }
    if (mpEfcCS12Unit != nullptr) {
        mpEfcCS12Unit->kill();
        mpEfcCS12Unit = nullptr;
    }
    mIsCS12Effect = false;
    if (mBeforeMagicTarget.mRefIdx > -1) {
        mBeforeMagicTarget.mpPtr = nullptr;
    }
}

void cpJob06::killCS12Effect() {
    if (mEfcCS12Hnd != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mEfcCS12Hnd, 1u);
        mEfcCS12Hnd = nullptr;
    }
    if (mpEfcCS12Unit != nullptr) {
        mpEfcCS12Unit->kill();
        mpEfcCS12Unit = nullptr;
    }
    mIsCS12Effect = false;
}

void cpJob06::reset() {
    this->cpJobBase::reset();
    if (mpHuman->mpChantCommand != nullptr) {
        mpHuman->mpChantCommand->setActive(false);
    }
    if (mpAimEfcUnit == nullptr) {
        return;
    }
    mpAimEfcUnit->kill();
    mpAimEfcUnit = nullptr;
}

__attribute__((weak)) void cpJob06::setupJobData() {
    DDON_STUB("cpJob06::setupJobData")
    /* stub */
}

bool cpJob06::isCanShotMagicShot(bool level) {
    cpChargeCtrl* pChargeCtrl = mpHuman->getChargeCtrlPtr();
    if (pChargeCtrl->mNowChargeLevel != pChargeCtrl->mMaxChargeLevel) {
        return false;
    }
    nHuman::HM_SKILL_LV SkillLv = mpHuman->getNormalSkillLv(cHumanActId::getNormalSkillId(nHuman::ACT_JOB, mpHuman->getJob()));
    return level != (SkillLv == nHuman::HM_SKILL_LV_NONE);
}

bool cpJob06::isCanChantBackStep() {
    s32 level;
    s32 param;
    if (mpHuman->getActMgrPtr() != nullptr) {
        if (mpHuman->getActMgrPtr()->getActionNo() != 4144) {
            if (mpHuman->checkSkillLevel(8208, nHuman::HM_SKILL_LV_01)) {
                if ((mpHuman->getContextPlayerInfo() != nullptr) && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0129, level, param, 0u)) {
                    return true;
                }
            }
        }
    } else {
        if (mpHuman->checkSkillLevel(8208, nHuman::HM_SKILL_LV_01)) {
            if ((mpHuman->getContextPlayerInfo() != nullptr) && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0129, level, param, 0u)) {
                return true;
            }
        }
    }
    return false;
}

bool cpJob06::isCanChantCancel() {
    if (mpHuman->getActMgrPtr() != nullptr) {
        if (mpHuman->getActMgrPtr()->getActionNo() == 4144) {
            return false;
        }
    }
    return true;
}

bool cpJob06::isCanFloating() {
    uHuman* t0 = mpHuman;
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 13376)) != 0) {
        nHuman::GROW_NORMAL_SKILL_ENUM t1 = cHumanActId::getNormalSkillId(8206u, static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 13376)) + 40)));
        unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 13376);
        if (t2 != 0) {
            if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)) + 255) > 9) {
                return false;
            } else {
                u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)));
                u32 t4 = nHuman::getNormalSkillIdArrayIndex(t1);
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t2 + (static_cast<unsigned long>(t3) * 40)) + (static_cast<unsigned long>(t4) * 4)) + 3176)) != 0) {
                    return mCanFloating;
                } else {
                    return false;
                }
            }
        } else {
            return false;
        }
    } else {
        nHuman::GROW_NORMAL_SKILL_ENUM t1 = cHumanActId::getNormalSkillId(8206u, nHuman::JOB_ID_NONE);
        unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 13376);
        if (t2 != 0) {
            if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)) + 255) > 9) {
                return false;
            } else {
                u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)));
                u32 t4 = nHuman::getNormalSkillIdArrayIndex(t1);
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t2 + (static_cast<unsigned long>(t3) * 40)) + (static_cast<unsigned long>(t4) * 4)) + 3176)) != 0) {
                    return mCanFloating;
                } else {
                    return false;
                }
            }
        } else {
            return false;
        }
    }
}

__attribute__((weak)) void cpJob06::updateAimEffect(u32 elem, const MtVector3& pos) {
    DDON_STUB("cpJob06::updateAimEffect")
    /* stub */
}

void cpJob06::killAimEffect() {
    if (mpEfcHandle == nullptr) {
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandle, 4u);
    mpEfcHandle = nullptr;
}

void cpJob06::setDir(const MtVector3& dir) {
    if (mpAimEfcUnit != nullptr && mpEfcHandle != nullptr) {
        MtMatrix tmat = MtMatrix::Identity;
        bool isCalc = nDDOMath::calcRotateVectorYZ(tmat, dir, MtVector3::AxisX, MtVector3::AxisZ, MtVector3::Zero);
        if (!isCalc) {
            tmat = MtMatrix::Identity;
        }
    
        MtQuaternion tquat = mpAimEfcUnit->mQuat;
        tquat.setRotationMatrix(tmat);
        mpAimEfcUnit->mQuat = tquat;
    }
}

void cpJob06::before() {
    this->cpJobBase::before();
    if (mClearFloating) {
        mCanFloating = true;
        mAirChantCount = 0;
        mClearFloating = false;
    }
    checkCheatMgcBigDamage();
}

void cpJob06::checkCheatMgcBigDamage() {
    if (!mpHuman->isMaster()) {
        return;
    }
    if (0.0f >= mCheckInterval) {
        f32 t0 = mpHuman->mpChantCommand->getBounusAtkRate();
        if (t0 >= 2.0f) {
            mCheckInterval = 1800.0f;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(16));
        } else {
            f32 t1 = mpHuman->mpChantCommand->getBounusAtkRateForGui();
            if (t1 >= 2.0f) {
                mCheckInterval = 1800.0f;
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(16));
            }
        }
    } else {
        mCheckInterval = mCheckInterval - sMain::getInstance()->mDeltaTime;
    }
}

void cpJob06::update() {
    this->cpJobBase::update();
    if (!mpHuman->isObjStatus(2)) {
        mCanFloating = true;
        mAirChantCount = 0;
    }
    u32 nowAct = mpHuman->getActMgrPtr()->getActionNo();
    if (nowAct == 0x200e) {
        mAirChantCount = 0;
    }
    if (mIsCS12Effect) {
        updateCS12Effect();
    }
    if (isExistAnchor()) {
        cContextPlayerInfo* pInfo = mpHuman->getContextPlayerInfo();
        if (pInfo != nullptr) {
            if (pInfo->getStamina() <= 0.0f || !isCS14Range()) {
                mpHuman->addShlDeleteBit(2);
            }
        }
    }
    MtTypedArray<uShlBase> shl_array;
    sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB06_CS13_OBJ_HIT, &shl_array, mpHuman);
    if (shl_array.length() != 0) {
        for (u32 i = 0; i < shl_array.length(); i++) {
            if (shl_array.at(i)->getOwner() != nullptr && mpHuman->getUnitParam() == shl_array.at(i)->getOwner()->getUnitParam()) {
                if (mReqKillCS13LandEffect) {
                    mpHuman->addShlDeleteBit(8);
                    mReqKillCS13LandEffect = false;
                }
            }
        }
    }
}

void cpJob06::updateCS12Effect() {
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    if ((mpHuman->getActMgrPtr()->getActionNo() - 4142u) <= 4u) {
        if (mpEfcCS12Unit != nullptr) {
            mpEfcCS12Unit->updateLocalMatrix();
            mpEfcCS12Unit->updateWorldMatrix();
        }
        if (mEfcCS12Hnd != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->epvSetTimer(mEfcCS12Hnd, static_cast<u32>(mCS12Timer));
        }
    } else {
        if (mEfcCS12Hnd != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mEfcCS12Hnd, 1u);
            mEfcCS12Hnd = nullptr;
        }
        if (mpEfcCS12Unit != nullptr) {
            mpEfcCS12Unit->kill();
            mpEfcCS12Unit = nullptr;
        }
        mIsCS12Effect = false;
    }
}

bool cpJob06::isExistAnchor() {
    MtTypedArray<uShlBase> shl_array;
    sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB06_CS14, &shl_array, mpHuman);
    if (shl_array.length() != 0) {
        for (u32 i = 0; i < shl_array.length(); i++) {
            if (shl_array.at(i)->getOwner() != nullptr && mpHuman->getUnitParam() == shl_array.at(i)->getOwner()->getUnitParam()) {
                return true;
            }
        }
    }
    return false;
}

bool cpJob06::isCS14Range() {
    uDDOModel* mod = getCS14Anchor();
    const f32 maxran = mpHuman->getJobAdjustParam(25u);
    if (mod != nullptr) {
        if (maxran > __builtin_sqrtf((((mod->getWorldPos().x - mpHuman->getWorldPos().x) * (mod->getWorldPos().x - mpHuman->getWorldPos().x)) + ((mod->getWorldPos().y - mpHuman->getWorldPos().y) * (mod->getWorldPos().y - mpHuman->getWorldPos().y))) + ((mod->getWorldPos().z - mpHuman->getWorldPos().z) * (mod->getWorldPos().z - mpHuman->getWorldPos().z)))) {
            return true;
        }
    }
    return false;
}

void cpJob06::after() {
    this->cpJobBase::after();
}

void cpJob06::callbackHitLand() {
    mClearFloating = true;
}

void cpJob06::makeDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    uDDOModel* pAttacker = pHitInfo->mCommonInfo.getAttckerPtr();
    if (pAttacker == nullptr) {
        return;
    }
    if (pHitInfo->mCommonInfo.mpAttackParam->mAttackID != 71) {
        return;
    }
    f32 t0 = pAttacker->getMgcRate(pHitInfo->mCommonInfo.mAtkAdjustUniqueId);
    pHitInfo->mCommonInfo.mpAttackParam->mMgcAttackRate = pHitInfo->mCommonInfo.mpAttackParam->mMgcAttackRate * (1.0f + t0);
}

void cpJob06::makeShlDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    uDDOModel* pAttacker = pHitInfo->mCommonInfo.getAttckerPtr();
    if (pAttacker == nullptr) {
        return;
    }
    f32 t0 = pAttacker->getMgcRate(pHitInfo->mCommonInfo.mAtkAdjustUniqueId);
    pHitInfo->mCommonInfo.mpAttackParam->mMgcAttackRate = pHitInfo->mCommonInfo.mpAttackParam->mMgcAttackRate * (1.0f + t0);
    if (pHitInfo->mCommonInfo.mpAttackParam->mAttackID != 61) {
        return;
    }
    f32 height = static_cast<sCollisionExt*>(sCollision::getInstance())->checkHeight(pHitInfo->mLocalInfo.mHitPos, 1u, 0x20070000u, 5000.0f);
    if (height > 400.0f) {
        mReqKillCS13LandEffect = true;
    }
}

void cpJob06::callbackAttack(cHitInfo* pHitInfo) {
}

bool cpJob06::checkSkillLevel(s32 ActNo, nHuman::HM_SKILL_LV skillLv) const {
    if (mpHuman != nullptr) {
        nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(static_cast<u32>(ActNo), nHuman::JOB_ID_06);
        unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
        if (t0 != 0) {
            if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) <= 9) {
                u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                u32 t2 = nHuman::getNormalSkillIdArrayIndex(skillID);
                nHuman::HM_SKILL_LV SkillLv = static_cast<nHuman::HM_SKILL_LV>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 40)) + (static_cast<unsigned long>(t2) * 4)) + 3176));
                return static_cast<int>(SkillLv) >= static_cast<int>(skillLv);
            }
        }
        return static_cast<int>(skillLv) <= 0;
    } else {
        return false;
    }
}

void cpJob06::shlHitCountTutorialFlg(s32 id) {
    uHuman* t0 = mpHuman;
    if (!t0->isMaster()) {
        return;
    }
    if (t0->uDDOModel::mIsPlayer) {
        if (id != 7) {
            if (id == 16) {
                s32 t1 = tutorialSkillCount02;
                tutorialSkillCount02 = t1 + 1;
                if (t1 > 1) {
                    nDDOUtility::requestOnTutorialFlg(28);
                }
            } else {
                if (id == 15) {
                    s32 t2 = tutorialSkillCount01;
                    tutorialSkillCount01 = t2 + 1;
                    if (t2 > 1) {
                        nDDOUtility::requestOnTutorialFlg(26);
                    }
                }
            }
        } else {
            nDDOUtility::requestOnTutorialFlg(50);
        }
    }
}

void cpJob06::requestCS12Effect(const MtVector3& pos) {
    if (mpEfcCS12Unit == nullptr) {
        estUnitType<uDDOModel, void> t1 = sUnitManager::newDDOModel(uDDOModel::DTI, nullptr);
        mpEfcCS12Unit = *reinterpret_cast<uDDOModel**>(&t1);
        if (mpEfcCS12Unit != nullptr) {
            sUnit* t2 = sUnit::getInstance();
            t2->addBottom(static_cast<MOVE_LINE>(t2->getNextMoveLineId(mpHuman->getMoveLine())), mpEfcCS12Unit, sUnitExt::GPT_PLAYER_SUB1);
        }
    }
    if (mpEfcCS12Unit != nullptr) {
        mpEfcCS12Unit->setPos(pos);
        rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(
            mpHuman->getCustomEffectEpvIndex(static_cast<nHuman::CUSTOM_SKILL_ENUM>(12))));
        sEffectExt::EfcParam param;
        param.setParent(mpEfcCS12Unit, -1);
        if (mEfcCS12Hnd == nullptr) {
            if (mpHuman->isMyPlayer()) {
                mEfcCS12Hnd = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 0, 0, param, mpEfcCS12Unit);
            } else {
                mEfcCS12Hnd = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 0, 6, param, mpEfcCS12Unit);
            }
        }
    }
    mIsCS12Effect = true;
    mCS12Timer = 50;
}

void cpJob06::setCS12EffectSize(s32 val) {
    mCS12Timer = val;
}

void cpJob06::setCS12EffectScale(f32 val) {
    if (mEfcCS12Hnd == nullptr) {
        return;
    }
    MtVector3 frame40;
    frame40.x = val;
    frame40.y = val;
    frame40.z = val;
    frame40.pad_ = 0.0f;
    static_cast<sEffectExt*>(sEffect::getInstance())->epvSetScale(mEfcCS12Hnd, frame40);
}

void cpJob06::setCS12EffectPos(const MtVector3& pos) {
    if (mpEfcCS12Unit != nullptr) {
        mpEfcCS12Unit->mPos.x = pos.x;
        mpEfcCS12Unit->mPos.y = pos.y;
        mpEfcCS12Unit->mPos.z = pos.z;
        mpEfcCS12Unit->mPos.pad_ = 0.0f;
    }
    mCS12Pos.x = pos.x;
    mCS12Pos.y = pos.y;
    mCS12Pos.z = pos.z;
    mCS12Pos.pad_ = 0.0f;
}

const MtVector3& cpJob06::getCS12EffectPos() {
    return mCS12Pos;
}

s32 cpJob06::getCS12SizeLevel(s32 size, bool isLv2) {
    if (isLv2) {
        if (size <= 89) {
            if (size > 7) {
                if (size <= 59) {
                    if (size <= 43) {
                        if (size <= 31) {
                            return (size <= 19) ? 1 : 2;
                        } else {
                            return 3;
                        }
                    } else {
                        return 4;
                    }
                } else {
                    return 5;
                }
            } else {
                return 0;
            }
        } else {
            return 6;
        }
    } else {
        if (size <= 59) {
            if (size <= 43) {
                if (size <= 31) {
                    return (size <= 19) ? 1 : 2;
                } else {
                    return 3;
                }
            } else {
                return 4;
            }
        } else {
            return 5;
        }
    }
}

void cpJob06::pawnControlCS12(const MtVector3& target_pos) {
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    const u32 nowAct = mpHuman->getActMgrPtr()->getActionNo();
    if (nowAct != 4144) {
        return;
    }
    f32 len = (mCS12Pos - target_pos).length();
    s32 size = 1;
    if (len > 0.0f) {
        size = static_cast<s32>(len / 20.0f);
    }
    if (size > 75) {
        size = 100;
    } else if (size > 50) {
        size = 75;
    } else if (size > 38) {
        size = 50;
    } else if (size > 25) {
        size = 38;
    } else if (size > 13) {
        size = 25;
    } else if (size > 8) {
        size = 13;
    } else {
        size = 1;
    }
    if (mpHuman->getCustomSkillLv(nHuman::CUSTOM_SKILL_ID_12) <= nHuman::HM_SKILL_LV_05) {
        if (size >= 75) {
            size = 75;
        } else if (size < 13) {
            size = 13;
        }
    }
    if (MtMath::absf(static_cast<f32>(mCS12Timer - size)) > 1.0f) {
        cJob06ProminentSphereControlSphere* act = static_cast<cJob06ProminentSphereControlSphere*>(mpHuman->getActMgrPtr()->getAction());
        if (act != nullptr) {
            act->setTimer(size);
        }
    }
}

void cpJob06::callChainLight() {
    getCS14Anchor();
    if (mpEfcCS14Unit == nullptr) {
        estUnitType<uDDOModel, void> unit = sUnitManager::newDDOModel(uDDOModel::DTI, nullptr);
        mpEfcCS14Unit = *reinterpret_cast<uDDOModel**>(&unit);
        if (mpEfcCS14Unit == nullptr) {
            return;
        }
        sUnit* pUnit = sUnit::getInstance();
        pUnit->addBottom(static_cast<MOVE_LINE>(pUnit->getNextMoveLineId(mpHuman->getMoveLine())), mpEfcCS14Unit, sUnitExt::GPT_PLAYER_SUB1);
        if (mpEfcCS14Unit == nullptr) {
            return;
        }
    }
    
    const uModel::Joint* pJnt = mpHuman->mJointTable[8] != 255 ? &mpHuman->mJoint[mpHuman->mJointTable[8]] : nullptr;
    if (pJnt != nullptr) {
        mpEfcCS14Unit->mPos = MtVector3(pJnt->mTrans.x + 0.0f, pJnt->mTrans.y + 50.0f, pJnt->mTrans.z + 0.0f);
    }
    rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(
        mpHuman->getCustomEffectEpvIndex(static_cast<nHuman::CUSTOM_SKILL_ENUM>(14))));
    sEffectExt::EfcParam param;
    param.setParent(mpEfcCS14Unit, -1);
    if (mEfcCS14Hnd == nullptr) {
        mEfcCS14Hnd = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 0, 5, param, mpEfcCS14Unit);
        mIsCS14Effect = true;
    }
}

uDDOModel* cpJob06::getCS14Anchor() {
    MtTypedArray<uShlBase> shl_array;
    sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB06_CS14, &shl_array, mpHuman);
    if (shl_array.length() != 0) {
        for (u32 i = 0; i < shl_array.length(); i++) {
            if (shl_array.at(i)->getOwner() != nullptr && mpHuman->getUnitParam() == shl_array.at(i)->getOwner()->getUnitParam()) {
                return shl_array.at(i);
            }
        }
    }
    return nullptr;
}

void cpJob06::updateChainLight() {
    MtVector3 tPos = mpHuman->getPos();
    uDDOModel* mod = getCS14Anchor();
    if (mod != nullptr) {
        tPos = mod->getWorldPos();
        if (mpEfcCS14Unit != nullptr) {
            tPos -= mpEfcCS14Unit->getPos();
        }
        static_cast<sEffectExt*>(sEffect::getInstance())->setSubPositionAllGene(mEfcCS14Hnd, tPos);
    }
    if (mpEfcCS14Unit != nullptr) {
        uModel::Joint* pJnt = mpHuman->getJointFromNo(nHuman::JOINT_RIGHT_HAND);
        if (pJnt != nullptr) {
            mpEfcCS14Unit->setPos(pJnt->getWorldPos() + MtVector3(0.0f, 50.0f, 0.0f));
        }
        mpEfcCS14Unit->updateLocalMatrix();
        mpEfcCS14Unit->updateWorldMatrix();
        if (mod != nullptr) {
            f32 an = nDDOMath::calcXZAngle(mpEfcCS14Unit->getPos(), mod->getPos());
            mpEfcCS14Unit->setAngle(an);
            f32 an2 = nDDOMath::calcYZAngle(mpEfcCS14Unit->getPos(), mod->getPos());
            mpEfcCS14Unit->setAngle(MtVector3(an2, an, 0.0f));
        }
    }
}

void cpJob06::finishChainLight() {
    if (mEfcCS14Hnd != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mEfcCS14Hnd, 1u);
        mIsCS14Effect = false;
        mEfcCS14Hnd = nullptr;
    }
    if (mpEfcCS14Unit == nullptr) {
        return;
    }
    mpEfcCS14Unit->kill();
    mpEfcCS14Unit = nullptr;
}

void cpJob06::callAnchorLightning(u32 level) {
    uDDOModel* mod = getCS14Anchor();
    if (mod == nullptr) {
        return;
    }
    cpEffectProvider* t0 = mpHuman->mpEffectProvider;
    t0->getResource(static_cast<cpEffectProvider::EPV_TYPE>(mpHuman->getCustomEffectEpvIndex(nHuman::CUSTOM_SKILL_ID_14)));
    if (mEfcCS14AnchorHnd != nullptr) {
        return;
    }
    mIsCS14AnchorEffect = true;
}

void cpJob06::finishAnchorLightning() {
    if (mEfcCS14AnchorHnd == nullptr) {
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mEfcCS14AnchorHnd, 1u);
    mEfcCS14AnchorHnd = nullptr;
    mIsCS14AnchorEffect = false;
}

void cpJob06::killCS14Shl() {
    mpHuman->mShlDeleteBit = mpHuman->mShlDeleteBit | 2u;
}

void cpJob06::initCS14Timer(u32 lavel) {
    switch (lavel) {
        case 0:
        {
            mCS14UseTime = 1500.0f;
            break;
        }
        case 1:
        {
            mCS14UseTime = mpHuman->getJobAdjustParam(26u);
            break;
        }
        case 2:
        {
            mCS14UseTime = mpHuman->getJobAdjustParam(27u);
            break;
        }
        case 3:
        {
            mCS14UseTime = mpHuman->getJobAdjustParam(28u);
            break;
        }
        case 4:
        {
            mCS14UseTime = mpHuman->getJobAdjustParam(29u);
            break;
        }
        case 5:
        {
            mCS14UseTime = mpHuman->getJobAdjustParam(30u);
            break;
        }
        case 6:
        {
            mCS14UseTime = mpHuman->getJobAdjustParam(31u);
            break;
        }
        case 7:
        {
            mCS14UseTime = mpHuman->getJobAdjustParam(32u);
            break;
        }
        case 8:
        {
            mCS14UseTime = mpHuman->getJobAdjustParam(33u);
            break;
        }
        case 9:
        {
            mCS14UseTime = mpHuman->getJobAdjustParam(34u);
            break;
        }
        case 10:
        {
            mCS14UseTime = mpHuman->getJobAdjustParam(35u);
            break;
        }
        default:
        {
            mCS14UseTime = 1500.0f;
            break;
        }
    }
}

void cpJob06::decreaseCS14Timer() {
    mCS14UseTime = mCS14UseTime - mpHuman->mDeltaTime;
}

f32 cpJob06::getCS14Timer() {
    return mCS14UseTime;
}

bool cpJob06::isExistIceBarrett() {
    MtTypedArray<uShlBase> shl_array;
    sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB06_CS13, &shl_array, mpHuman);
    if (shl_array.length() != 0) {
        for (u32 i = 0; i < shl_array.length(); i++) {
            if (shl_array.at(i)->getOwner() != nullptr && mpHuman->getUnitParam() == shl_array.at(i)->getOwner()->getUnitParam()) {
                return true;
            }
        }
    }
    return false;
}

void cpJob06::getIceBarrettPos(MtVector3* ret) {
    *ret = mpHuman->getWorldPos();
    MtTypedArray<uShlBase> shl_array;
    sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB06_CS13, &shl_array, mpHuman);
    if (shl_array.length() != 0) {
        for (u32 i = 0; i < shl_array.length(); i++) {
            if (shl_array.at(i)->getOwner() != nullptr && mpHuman->getUnitParam() == shl_array.at(i)->getOwner()->getUnitParam()) {
                *ret = shl_array.at(i)->getWorldPos();
            }
        }
    }
}

void cpJob06::killIceBarrett() {
    mpHuman->mShlDeleteBit = mpHuman->mShlDeleteBit | 4u;
}

void cpJob06::resetIceRemainingBullets(bool isLv2) {
    if (isLv2) {
        mIceRemainingBullets = static_cast<unsigned int>(static_cast<long>(mpHuman->getJobAdjustParam(37u)));
    } else {
        mIceRemainingBullets = static_cast<unsigned int>(static_cast<long>(mpHuman->getJobAdjustParam(36u)));
    }
}

void cpJob06::decreaseIceRemainingBullets(bool isAll) {
    if (isAll) {
        mIceRemainingBullets = 0;
    } else {
        if (mIceRemainingBullets != 0) {
            mIceRemainingBullets = mIceRemainingBullets - 3u;
        }
    }
}

bool cpJob06::isCanDispTargetMark() {
    if (mpHuman != nullptr) {
        if (mpHuman->getActMgrPtr() != nullptr) {
            u32 nowAct = mpHuman->getActMgrPtr()->getActionNo();
            if (nowAct == 4151) {
                cAction* t0 = mpHuman->getActMgrPtr()->getAction();
                if (t0 != nullptr) {
                    cJob06IceSpearMode* pAct = static_cast<cJob06IceSpearMode*>(t0);
                    if (pAct->mIsLockonTargetNow) {
                        return false;
                    } else {
                        return true;
                    }
                } else {
                    return false;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool cpJob06::getIsCanShotIceShot() {
    if ((mpHuman->getInputPtr()->mBtnInfo.on.padTrigger & 1ul) != 0) {
        return false;
    } else {
        return mIsCanShotIceShot;
    }
}

const MtDTI& cpJob06::getDTI() const {
    return cpJob06::DTI;
}

