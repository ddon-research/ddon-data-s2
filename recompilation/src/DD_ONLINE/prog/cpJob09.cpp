// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <ymath.h>
#include "cpJob09.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "cBlowShrinkDmInfo.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cDelegate.h"
#include "cEfcHandle.h"
#include "cEquipData.h"
#include "cEvaluation.h"
#include "cGUIUtility.h"
#include "cGeneralPoint.h"
#include "cHitGeom.h"
#include "cHitInfoAfter.h"
#include "cHitInfoAfterLocal.h"
#include "cHitNode.h"
#include "cHumanActId.h"
#include "cKeyCustom.h"
#include "cOcdDamageInfo.h"
#include "cStaminaCtrl.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpComponent.h"
#include "cpDDMrlMgr.h"
#include "cpEffectProvider.h"
#include "cpInput.h"
#include "cpJobBase.h"
#include "cpKeyCommand.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpRootComponent.h"
#include "cpSequenceCtrl.h"
#include "cpShlShotCtrl.h"
#include "../../generated/shared/nDDOGame.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "nKeyCommand.h"
#include "nShlBase.h"
#include "nShlStick.h"
#include "rAttackParam.h"
#include "rEffectProvider.h"
#include "rEvaluationTable.h"
#include "rItemList.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sInputManager.h"
#include "sItemManager.h"
#include "../../XFramework/sMain.h"
#include "sPlayerManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEffectExt.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uShlAlchemy.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nKeyCommand::stKeyCommand Job09BaseActCommand[30] = {
    {4294967295, 4294967295, 28, 1, 0, 1, 0, 65535, 65535, 4, 0, 0, 255, false},
    {4294967295, 4294967295, 28, 1, 0, 2, 0, 65535, 65535, 4, 0, 0, 255, false},
    {8200, 4294967295, 14, 1, 4, 1, 0, 9, 10, 0, 145, 0, 255, false},
    {8199, 4294967295, 14, 1, 1, 1, 0, 9, 10, 0, 145, 0, 255, false},
    {8200, 4294967295, 14, 1, 4, 1, 0, 7, 8, 0, 146, 0, 255, false},
    {8199, 4294967295, 14, 1, 1, 1, 0, 7, 8, 0, 146, 0, 255, false},
    {8218, 4294967295, 10, 1, 0, 2, 0, 3, 4, 1, 47, 0, 255, false},
    {8212, 4294967295, 0, 0, 0, 32, 0, 65535, 65535, 0, 138, 0, 255, true},
    {8211, 4294967295, 0, 0, 0, 32, 0, 9, 10, 0, 137, 0, 255, false},
    {8210, 4294967295, 0, 1, 0, 32, 0, 9, 10, 0, 136, 0, 255, false},
    {8209, 4294967295, 1, 1, 0, 32, 0, 1, 2, 0, 0, 0, 255, false},
    {8208, 4294967295, 0, 0, 0, 2, 0, 65535, 65535, 0, 138, 0, 255, true},
    {8207, 4294967295, 0, 0, 0, 2, 0, 9, 10, 0, 137, 0, 255, false},
    {8206, 4294967295, 0, 1, 0, 2, 0, 9, 10, 0, 136, 0, 255, false},
    {8205, 4294967295, 2, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8204, 4294967295, 0, 0, 0, 1, 0, 65535, 65535, 0, 138, 0, 255, true},
    {8203, 4294967295, 0, 0, 0, 1, 0, 9, 10, 0, 137, 0, 255, false},
    {8202, 4294967295, 0, 1, 0, 1, 0, 9, 10, 0, 136, 0, 255, false},
    {8201, 4294967295, 2, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8195, 4294967295, 27, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8197, 4294967295, 27, 1, 0, 2, 0, 1, 2, 0, 141, 0, 255, false},
    {8194, 8193, 1, 1, 0, 1, 4294967296, 1, 2, 0, 0, 0, 255, false},
    {8217, 8216, 1, 1, 0, 1, 4294967296, 9, 10, 0, 57, 0, 255, false},
    {8216, 8215, 1, 1, 0, 1, 4294967296, 9, 10, 0, 57, 0, 255, false},
    {8215, 8192, 1, 1, 0, 1, 4294967296, 9, 10, 0, 57, 0, 255, false},
    {8193, 8192, 1, 1, 0, 1, 4294967296, 1, 2, 0, 0, 0, 255, false},
    {8192, 4294967295, 1, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8214, 4294967295, 1, 1, 4, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8213, 4294967295, 1, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job09CustomSkillCommand[24] = {
    {4096, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 1, false},
    {4098, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 2, false},
    {4099, 4294967295, 3, 1, 0, 2, 0, 5, 6, 0, 0, 0, 2, false},
    {4104, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 3, false},
    {4108, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 4, false},
    {4109, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 5, false},
    {4111, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 6, false},
    {4114, 4294967295, 3, 1, 0, 2, 0, 5, 6, 0, 144, 0, 6, false},
    {4116, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 7, false},
    {4117, 4294967295, 3, 1, 0, 1, 0, 65535, 65535, 0, 143, 0, 8, false},
    {4118, 4294967295, 3, 1, 0, 2, 0, 65535, 65535, 0, 143, 0, 8, false},
    {4117, 4294967295, 3, 1, 0, 1, 0, 7, 8, 0, 142, 0, 8, false},
    {4118, 4294967295, 3, 1, 0, 2, 0, 7, 8, 0, 142, 0, 8, false},
    {4117, 4120, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 8, false},
    {4122, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 9, false},
    {4127, 4128, 3, 1, 0, 32, 0, 5, 6, 1, 0, 0, 9, false},
    {4127, 4128, 3, 1, 0, 32, 0, 5, 6, 1, 0, 0, 9, false},
    {4127, 4130, 3, 1, 0, 32, 0, 5, 6, 1, 0, 0, 9, false},
    {4127, 36, 3, 1, 0, 32, 0, 5, 6, 1, 0, 0, 9, false},
    {4127, 37, 3, 1, 0, 32, 0, 5, 6, 1, 0, 0, 9, false},
    {4127, 4294967295, 3, 1, 0, 32, 0, 7, 8, 1, 171, 0, 9, false},
    {4131, 4294967295, 3, 1, 0, 1, 0, 7, 8, 0, 0, 0, 10, false},
    {4132, 4294967295, 3, 1, 0, 2, 0, 7, 8, 0, 148, 0, 10, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommandForFunction Job09FuncCommandTbl[1] = {
    {-1, 0, 0, static_cast<nKeyCommand::KEY_CMD_FUNC_SP>(4294967295), 255},
};

const MtDTI& cpJob09::getDTI() const {
    return cpJob09::DTI;
}

void* cpJob09::operator new(size_t sz, u32 align) {
    return cpJob09::getAllocator()->memAlloc(sz, align, cpJob09::DTI.getID());
}

cpJob09::cpJob09() {
    DDON_STUB("cpJob09::cpJob09")
    /* stub */
}

cpJob09::~cpJob09() {
    // Approximate from the ELF
}

__attribute__((weak)) void cpJob09::setup() {
    DDON_STUB("cpJob09::setup")
    /* stub */
}

void cpJob09::before() {
    this->cpJobBase::before();
    if ((mpHuman->mObjStatus & 2ul) == 0) {
        mCountAirCS06 = 0;
        mCountCS10 = 0;
        mCountAirAlchemyRelease = 0;
        mCountSecondJump = 0;
    }
    checkJustInput();
    mFlgCurrentCreateCSShl = false;
}

__attribute__((weak)) void cpJob09::update() {
    DDON_STUB("cpJob09::update")
    /* stub */
}

__attribute__((weak)) void cpJob09::after() {
    cpJobBase::after();
    
    if (mpHuman != nullptr) {
        cpActionManager* t1 = mpHuman->getActMgrPtr();
        if (t1 != nullptr) {
            SPAlCHEMY_INPUT_TYPE t2 = SPAlCHEMY_INPUT_TYPE_ATTACK2;
            switch (t1->getActionNo()) {
                case nHuman::ACT_JOB_09_CLIMB_SP_ALCHEMY_START:
                    t2 = SPAlCHEMY_INPUT_TYPE_ATTACK1;
                case nHuman::ACT_JOB_09_SP_ALCHEMY_START:
                case nHuman::ACT_JOB_09_AIR_SP_ALCHEMY_START:
                    // workaround
                    if (reinterpret_cast<const u8*>(mpHuman)[0x1345] & 0x4u) {
                        mIsSpAlchmy = true;
                        mSpAlchemyInputType = t2;
                    }
                    break;
            }
        }
    }
    
    if (mpHuman != nullptr && mIsGoldBody) {
        mpHuman->addInvType(static_cast<nObjCollision::UNIT_INV_TYPE>(12));
    }
    if (mpHuman != nullptr && mIsGraze) {
        mpHuman->addInvType(nObjCollision::INV_TYPE_GRAZE);
    }
    if (mpHuman != nullptr && isGrazeEntry()) {
        mpHuman->addInvType(static_cast<nObjCollision::UNIT_INV_TYPE>(21));
    }
}

__attribute__((weak)) void cpJob09::updatePtr() {
    DDON_STUB("cpJob09::updatePtr")
    /* stub */
}

void cpJob09::updateEfcHandle() {
    if (mpEfcHandle != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcHandle)) {
            mpEfcHandle->mpOwner = nullptr;
            mpEfcHandle = nullptr;
        }
    }
    if (mpEfcHandleCS09 == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcHandleCS09)) {
        return;
    }
    mpEfcHandleCS09->mpOwner = nullptr;
    mpEfcHandleCS09 = nullptr;
}

void cpJob09::kill() {
    finishAlchemyCoreEffec(true);
    if (mpEfcHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandle, 4u);
        mpEfcHandle = nullptr;
    }
    if (mpEfcHandleCS09 == nullptr) {
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleCS09, 4u);
    mpEfcHandleCS09 = nullptr;
}

__attribute__((weak)) void cpJob09::compMoveAfter() {
    DDON_STUB("cpJob09::compMoveAfter")
    /* stub */
}

__attribute__((weak)) void cpJob09::setupJobData() {
    DDON_STUB("cpJob09::setupJobData")
    /* stub */
}

void cpJob09::callbackAttack(cHitInfo* pHitInfo) {
    // Approximate from the ELF
    addAlchemyValue(pHitInfo);
    storeCS03Target(pHitInfo);
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    if (!t0->isMaster()) {
        return;
    }
    if ((t0->uDDOModel::mUnitId & 8u) == 0) {
        return;
    }
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    if ((mpHuman->getActMgrPtr()->getActionNo() - 8209u) <= 3u) {
        nDDOUtility::requestOnTutorialFlg(96);
    }
}

void cpJob09::callbackCreateShl(uShlBase* pShl) {
    // Approximate from the ELF
    bool t0 = mpHuman->isMaster();
    if (pShl == nullptr) {
        return;
    } else {
        if (!!t0) {
            return;
        } else {
            const MtDTI& t1 = pShl->getDTI();
            MT_CTSTR v0_1 = uShlAlchemy::DTI.mName;
            const MtDTI* v0_0 = &t1;
            const MtDTI* v2_0;
            for (;;) {
                if (v0_1 != v0_0->mName) {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        return;
                    }
                } else {
                    const MtDTI& t2 = pShl->getDTI();
                    MT_CTSTR v2_1 = uShlAlchemyCS03::DTI.mName;
                    v2_0 = &t2;
                    for (;;) {
                        if (v2_1 == v2_0->mName) {
                            return;
                        } else {
                            if (v2_0->mpParent != nullptr) {
                                v2_0 = v2_0->mpParent;
                            } else {
                                addAlchemyShl(static_cast<uShlAlchemy*>(pShl), false);
                                static_cast<uShlAlchemy*>(pShl)->addAlchemyValue(150.0f, true);
                                return;
                            }
                        }
                    }
                    break;
                }
            }
        }
    }
}

__attribute__((weak)) void cpJob09::makeOcdAttackInfoShl(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpJob09::makeOcdAttackInfoShl")
    /* stub */
}

__attribute__((weak)) void cpJob09::makeDamageAttackInfo(cHitInfoAfter* pHitInfo) {
}

void cpJob09::makeShlDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    makeDamageAttackInfoCS13(pHitInfo);
}

void cpJob09::resetSpAlchemyLevel() {
    // Approximate from the ELF
    mSpAlchemyJustCount = 0;
    nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(8201u, nHuman::JOB_ID_09);
    unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
    if (t0 != 0) {
        if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) <= 9) {
            u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
            if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 40)) + (static_cast<unsigned long>(nHuman::getNormalSkillIdArrayIndex(skillID)) * 4)) + 3176)) > 0) {
                mSpAlchemyCurrentLevel = 0;
                mSpAlchemyEndLevel = 9;
            } else {
                mSpAlchemyCurrentLevel = 0;
                mSpAlchemyEndLevel = 6;
            }
        } else {
            mSpAlchemyCurrentLevel = 0;
            mSpAlchemyEndLevel = 6;
        }
    } else {
        mSpAlchemyCurrentLevel = 0;
        mSpAlchemyEndLevel = 6;
    }
}

__attribute__((weak)) void cpJob09::checkJustInput() {
    DDON_STUB("cpJob09::checkJustInput")
    /* stub */
}

bool cpJob09::continueSpAlchemy() {
    if (mIsSpAlchmy) {
        if (mSpAlchemyInputStat != 0) {
            return mSpAlchemyCurrentLevel < mSpAlchemyEndLevel;
        }
    }
    return false;
}

__attribute__((weak)) bool cpJob09::stopSpAlchemy() {
    DDON_STUB("cpJob09::stopSpAlchemy")
    return {};
}

bool cpJob09::finishSpAlchemy() {
    if (mIsSpAlchmy) {
        if (mSpAlchemyInputStat != 0) {
            return mSpAlchemyCurrentLevel >= mSpAlchemyEndLevel;
        }
    }
    return false;
}

void cpJob09::getSpAlchemyCorePos(s32& joint, MtVector3& pos, const cpJob09::SP_ALCHEMY_STAT stat) {
    // Approximate from the ELF
    if (stat == STAT_CLIMB) {
        joint = 0;
        pos.x = 40.0f;
        pos.y = 50.0f;
        pos.z = 40.0f;
    } else {
        if (stat == STAT_AIR) {
            joint = 0;
            pos.x = 0.0f;
            pos.y = -30.0f;
        } else {
            joint = 0;
            pos.x = -20.0f;
            pos.y = 30.0f;
        }
        pos.z = 120.0f;
    }
    pos.pad_ = 0.0f;
}

u32 cpJob09::getCurrentMedalId(const u32 index) const {
    if (index == 2) {
        return cContextInterface::getContextEquip(mpHuman->mContextInterface.mpContextInstance).getEquip(static_cast<u8>(18), static_cast<u8>(0), true);
    } else {
        if (index == 1) {
            return cContextInterface::getContextEquip(mpHuman->mContextInterface.mpContextInstance).getEquip(static_cast<u8>(17), static_cast<u8>(0), true);
        } else {
            return 0;
        }
    }
}

__attribute__((weak)) void cpJob09::medalAlchem() {
    DDON_STUB("cpJob09::medalAlchem")
    /* stub */
}

void cpJob09::requestChangeMedal(s32 index) {
    // Approximate from the ELF
    changeMedalType(static_cast<const s32>(!sPlayerManager::getInstance()->isItemSeal(mpHuman) ? static_cast<unsigned int>(index) : 0u));
}

__attribute__((weak)) bool cpJob09::canEndureInClimb() {
        if (mpHuman->getInputPtr()->mBtnInfo.on.subWeapon) {
            return false;
        }
        return !mpHuman->getInputPtr()->mBtnInfo.trg.subWeapon;
}

bool cpJob09::canMedalChange(bool check_anime_end) const {
    // Approximate from the ELF
    if (mpHuman->checkEnableMenuUIAct()) {
        if (mpHuman->getActMgrPtr() != nullptr) {
            if (mpHuman->getActMgrPtr()->getActionNo() == 391) {
                return false;
            }
        }
        if (check_anime_end) {
            if (mMedalChangeInvalidTimer > 0.0f) {
                return false;
            } else {
                if (mFlgMedalSwitchAnime) {
                    return false;
                } else {
                    return true;
                }
            }
        } else {
            return true;
        }
    } else {
        return false;
    }
}

__attribute__((weak)) void cpJob09::updateMedalType() {
    DDON_STUB("cpJob09::updateMedalType")
    /* stub */
}

__attribute__((weak)) void cpJob09::changeMedalType(const s32 index) {
    DDON_STUB("cpJob09::changeMedalType")
    /* stub */
}

void cpJob09::updateCS03Shl() {
    // Approximate from the ELF
    if (mpHuman != nullptr) {
        if (mpHuman->isMaster()) {
            if (mpHuman != nullptr) {
                cContextInterface::subCustomWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter, static_cast<u16>(256));
            }
            if (mCS03ShlArray.mLength != 0) {
                u32 v0_0 = mCS03ShlArray.mLength;
                unsigned int i0_3 = 0;
                u32 v1_0;
                for (;;) {
                    if (mCS03ShlArray.mpArray[i0_3] == nullptr) {
                        v1_0 = v0_0;
                    } else {
                        if (!static_cast<uShlAlchemyCS03*>(mCS03ShlArray.mpArray[i0_3])->canDamageAlchemy()) {
                            v1_0 = v0_0;
                        } else {
                            if (static_cast<uShlAlchemyCS03*>(mCS03ShlArray.mpArray[i0_3])->mIsKillReq) {
                                v1_0 = v0_0;
                            } else {
                                if (static_cast<uShlAlchemyCS03*>(mCS03ShlArray.mpArray[i0_3])->mAlchemyValue >= 1001.0f) {
                                    if (mpHuman == nullptr) {
                                        v1_0 = v0_0;
                                    } else {
                                        cContextInterface::addCustomWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter, static_cast<u16>(256));
                                        v1_0 = mCS03ShlArray.mLength;
                                    }
                                } else {
                                    v1_0 = v0_0;
                                }
                            }
                        }
                    }
                    if ((i0_3 + 1u) < v1_0) {
                        v0_0 = v1_0;
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        } else {
            if (cContextInterface::isCustomWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter, static_cast<u16>(256))) {
                if (mCS03ShlArray.mLength != 0) {
                    u32 v3_0 = mCS03ShlArray.mLength;
                    unsigned int i3_3 = 0;
                    u32 v4_0;
                    for (;;) {
                        if (mCS03ShlArray.mpArray[i3_3] == nullptr) {
                            v4_0 = v3_0;
                        } else {
                            if (!static_cast<uShlAlchemyCS03*>(mCS03ShlArray.mpArray[i3_3])->canDamageAlchemy()) {
                                v4_0 = v3_0;
                            } else {
                                static_cast<uShlAlchemyCS03*>(mCS03ShlArray.mpArray[i3_3])->mAlchemyValue = 1001.0f;
                                static_cast<uShlAlchemy*>(mCS03ShlArray.mpArray[i3_3])->updateAlchemyModel(true);
                                v4_0 = mCS03ShlArray.mLength;
                            }
                        }
                        if ((i3_3 + 1u) < v4_0) {
                            v3_0 = v4_0;
                            i3_3 += 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
}

void cpJob09::setContextCS03ValueMax(bool flg) {
    if (mpHuman == nullptr) {
        return;
    }
    if (flg) {
        cContextInterface::addCustomWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter, static_cast<u16>(256));
    } else {
        cContextInterface::subCustomWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter, static_cast<u16>(256));
    }
}

__attribute__((weak)) bool cpJob09::isAlchemyShlMaxValue() {
    DDON_STUB("cpJob09::isAlchemyShlMaxValue")
    return {};
}

__attribute__((weak)) void cpJob09::callbackCreateShlCS03(uShlAlchemyCS03* pShl) {
    DDON_STUB("cpJob09::callbackCreateShlCS03")
    /* stub */
}

__attribute__((weak)) void cpJob09::initElementChange() {
    DDON_STUB("cpJob09::initElementChange")
    /* stub */
}

__attribute__((weak)) bool cpJob09::changeElement() {
    DDON_STUB("cpJob09::changeElement")
    return {};
}

nHuman::HM_SKILL_LV cpJob09::getElementLv() const {
    // Approximate from the ELF
    if (mpHuman != nullptr) {
        unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
        if (t0 != 0) {
            if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) <= 9) {
                u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                return static_cast<nHuman::HM_SKILL_LV>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 80)) + (static_cast<unsigned long>(nHuman::getCustomSkillIdArrayIndex(nHuman::CUSTOM_SKILL_ID_05)) * 4)) + 2376));
            }
        }
        return nHuman::HM_SKILL_LV_NONE;
    } else {
        return nHuman::HM_SKILL_LV_NONE;
    }
}

__attribute__((weak)) nDDOGame::ELEMENT_TYPE cpJob09::getElementType() {
    if (mpHuman != nullptr) {
        cContextInterface& Con = mpHuman->mContextInterface;
        if (!mpHuman->isMaster()) {
            u16 t1 = cContextInterface::getCustomWork(Con.mpContextInstance, Con.mpContextCharacter);
            switch (static_cast<u16>((t1 >> 9) & 7)) {
                case 0:
                    mEnchantType = nDDOGame::ELEMENT_TYPE_FIRE;
                    break;
                case 1:
                    mEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                    break;
                case 2:
                    mEnchantType = nDDOGame::ELEMENT_TYPE_THUNDER;
                    break;
                case 3:
                    mEnchantType = nDDOGame::ELEMENT_TYPE_HOLY;
                    break;
                case 4:
                    mEnchantType = nDDOGame::ELEMENT_TYPE_DARK;
                    break;
                default:
                    mEnchantType = nDDOGame::ELEMENT_TYPE_FIRE;
                    break;
            }
            mIsGraze = ((t1 >> 12) & 1) != 0;
        }
        return mEnchantType;
    }
    return nDDOGame::ELEMENT_TYPE_FIRE;
}

__attribute__((weak)) void cpJob09::setElementType(f32 angle) {
    DDON_STUB("cpJob09::setElementType")
    /* stub */
}

__attribute__((weak)) bool cpJob09::dispMedalHud(bool start_check) const {
    DDON_STUB("cpJob09::dispMedalHud")
    return {};
}

__attribute__((weak)) bool cpJob09::getMedalEquipItemInfo(cpJob09::stMedalItemInfo& info, u32 medal_index) const {
    DDON_STUB("cpJob09::getMedalEquipItemInfo")
    return {};
}

__attribute__((weak)) void cpJob09::requestAlchemyEffect(s32 IndexNo, s32 ElementNo) {
    DDON_STUB("cpJob09::requestAlchemyEffect")
    /* stub */
}

__attribute__((weak)) void cpJob09::requestAlchemyFinishEffect(s32 IndexNo, s32 ElementNo) {
    DDON_STUB("cpJob09::requestAlchemyFinishEffect")
    /* stub */
}

__attribute__((weak)) void cpJob09::updateAlchemyCoreEfcHandle() {
    DDON_STUB("cpJob09::updateAlchemyCoreEfcHandle")
    /* stub */
}

void cpJob09::setAlchemyCoreEffectData(s32 IndexNo, s32 ElementNo, u32 seq_no) {
    mSequenceNo = seq_no;
    mAlchemyCoreIndexNo = IndexNo;
    mAlchemyCoreElementNo = ElementNo;
}

void cpJob09::setAlchemyCoreEffectFinishData(s32 finish_index_no, s32 finish_element_no, u32 finish_seq, bool old_set) {
    mFinishSequenceNo = finish_seq;
    mFinishIndexNo = finish_index_no;
    mFinishElementNo = finish_element_no;
    if (!old_set) {
        return;
    }
    mFinishIndexNoOld = mFinishIndexNo;
    mFinishElementNoOld = mFinishElementNo;
}

void cpJob09::setAlchemyCoreEffectPosCtrlParam(s32 joint, MtVector3& ofset, bool old_set) {
    mAlchemyCoreOfset.x = ofset.x;
    mAlchemyCoreOfset.y = ofset.y;
    mAlchemyCoreOfset.z = ofset.z;
    mAlchemyCoreOfset.pad_ = 0.0f;
    mConstJoint = joint;
    if (!old_set) {
        return;
    }
    mAlchemyCoreOfsetOld.x = ofset.x;
    mAlchemyCoreOfsetOld.y = ofset.y;
    mAlchemyCoreOfsetOld.z = ofset.z;
    mAlchemyCoreOfsetOld.pad_ = 0.0f;
    mConstJointOld = mConstJoint;
}

void cpJob09::resetEffectCtrlData() {
    mFinishIndexNo = -1;
    mFinishElementNo = -1;
    mConstJoint = -1;
    mAlchemyCoreElementNo = -1;
    mFinishSequenceNo = 0xFFFFFFFF;
    mSequenceNo = 0xFFFFFFFF;
    mAlchemyCoreIndexNo = -1;
    mAlchemyCoreOfset = MtVector3::Zero;
}

__attribute__((weak)) void cpJob09::finishAlchemyCoreEffec(bool call_finish) {
    // Approximate from the ELF
    if (mpEfcHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandle, 1u);
        mpEfcHandle = nullptr;
    }
    if (call_finish) {
        requestAlchemyFinishEffect(mFinishIndexNoOld, mFinishElementNoOld);
    }
    if (mAlchemyCoreStopSeOld > -1) {
        sSound* t0 = sSound::getInstance();
        rSoundRequest* t1 = mpHuman->mpMotionSe->getRequest(3u);
        static_cast<sSoundExt*>(t0)->requestSeEx(t1, static_cast<u32>(mAlchemyCoreStopSeOld), static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 2);
        mAlchemyCoreStopSeOld = -1;
        mAlchemyCoreOfsetOld.x = MtVector3::Zero.x;
        mAlchemyCoreOfsetOld.y = MtVector3::Zero.y;
        mAlchemyCoreOfsetOld.z = MtVector3::Zero.z;
        mAlchemyCoreOfsetOld.pad_ = 0.0f;
        mConstJointOld = -1;
    } else {
        mAlchemyCoreOfsetOld.x = MtVector3::Zero.x;
        mAlchemyCoreOfsetOld.y = MtVector3::Zero.y;
        mAlchemyCoreOfsetOld.z = MtVector3::Zero.z;
        mAlchemyCoreOfsetOld.pad_ = 0.0f;
        mConstJointOld = -1;
    }
}

__attribute__((weak)) void cpJob09::setAlchemyCoreSe(s32 index, s32 finish_index, s32 stop_index, bool old_set) {
    DDON_STUB("cpJob09::setAlchemyCoreSe")
    /* stub */
}

void cpJob09::startGoldBody() {
    mIsGoldBody = true;
    mGoldBodyStUseRate = 1.0f;
    if (mpHuman->mpDDMrlMgr != nullptr) {
        mpHuman->mpDDMrlMgr->requestAilmentShader(6u, 500u);
    }
    mGoldShaderTime = 0.0f;
}

void cpJob09::endGoldBody() {
    mIsGoldBody = false;
    mGoldBodyStUseRate = 1.0f;
    mpHuman->mpDDMrlMgr->requestAilmentShader(0u, 500u);
    sSound* t0 = sSound::getInstance();
    rSoundRequest* t1 = mpHuman->mpMotionSe->getRequest(2u);
    static_cast<sSoundExt*>(t0)->requestSeEx(t1, 100u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 2);
}

__attribute__((weak)) bool cpJob09::checkIsEndGoldBody(bool pad_check) {
    DDON_STUB("cpJob09::checkIsEndGoldBody")
    return {};
}

void cpJob09::callbackDamageAfter_apply(cHitInfoAfter* pHitInfo) {
    if (mIsGoldBody) {
        callBackDamageGoldBody(pHitInfo);
    }
    if (!mIsGraze) {
        if (isGrazeEntry()) {
            callBackDamageGraze(pHitInfo);
        }
    } else {
        callBackDamageGraze(pHitInfo);
    }
}

__attribute__((weak)) bool cpJob09::checkCndEnableGoldBody(bool no_check_seq) {
    DDON_STUB("cpJob09::checkCndEnableGoldBody")
    return {};
}

__attribute__((weak)) void cpJob09::callBackDamageGoldBody(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpJob09::callBackDamageGoldBody")
    /* stub */
}

__attribute__((weak)) void cpJob09::addShl(uShlBase* pShl, cpJob09::JOB09_SHL_TYPE type) {
    if (pShl != nullptr && type != J09ST_UNDEFINED) {
        cJob09ShlInfo* pInfo = new(16) cJob09ShlInfo();
        if (pInfo != nullptr) {
            pInfo->mJob09ShlType = type;
            pInfo->mpJob09Shl = pShl;
            mJob09ShlInfo.add(pInfo);
        }
    }
}

void cpJob09::getJob09ShlArray(const cpJob09::JOB09_SHL_TYPE type, MtTypedArray<uShlBase>* pArray) {
    // Approximate from the ELF
    if (pArray != nullptr) {
        if (mJob09ShlInfo.mLength != 0) {
            JOB09_SHL_TYPE v0_3 = type;
            unsigned int i0_9 = 0;
            JOB09_SHL_TYPE v1_3;
            for (;;) {
                if (mJob09ShlInfo.mpArray[i0_9] == nullptr) {
                    v1_3 = v0_3;
                } else {
                    if (static_cast<cJob09ShlInfo*>(mJob09ShlInfo.mpArray[i0_9])->mJob09ShlType != v0_3) {
                        v1_3 = v0_3;
                    } else {
                        uShlBase* t0 = static_cast<cJob09ShlInfo*>(mJob09ShlInfo.mpArray[i0_9])->mpJob09Shl;
                        u32 t1 = pArray->mLength;
                        u32 t2 = pArray->mBufsiz;
                        if (t1 < t2) {
                            pArray->mLength = t1 + 1u;
                            pArray->mpArray[t1] = static_cast<MtObject*>(t0);
                        } else {
                            void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
                            memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
                            memcpy(t3, static_cast<const void*>(pArray->mpArray), static_cast<size_t>(pArray->mLength) * 8);
                            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(pArray->mpArray));
                            pArray->mpArray = static_cast<MtObject* *>(t3);
                            pArray->mBufsiz = t2 + 32u;
                            u32 t4 = pArray->mLength;
                            pArray->mLength = t4 + 1u;
                            pArray->mpArray[t4] = static_cast<MtObject*>(t0);
                        }
                        v1_3 = type;
                    }
                }
                if ((i0_9 + 1u) < mJob09ShlInfo.mLength) {
                    v0_3 = v1_3;
                    i0_9 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

__attribute__((weak)) void cpJob09::updateAlchemyEvaluationValue() {
    DDON_STUB("cpJob09::updateAlchemyEvaluationValue")
    /* stub */
}

__attribute__((weak)) void cpJob09::updateAlchemyEvaluationSubWriteData(MtTypedArray<cpJob09::cAlchemyEvaluationData>& list, const uShlAlchemy& shl) {
    DDON_STUB("cpJob09::updateAlchemyEvaluationSubWriteData")
    /* stub */
}

void cpJob09::requestStateBurst(uShlAlchemy* pShl, const MtVector3& hit_pos) {
    // Approximate from the ELF
    f32 v0_3 = pShl->getAlchemyValue();
    if (mBurstShlAlchemyValue > v0_3) {
    } else {
        if (mShlArray.mLength != 0) {
            u32 v0_0 = mShlArray.mLength;
            for (MtObject* * p0_1 = mShlArray.mpArray;;) {
                if ((*p0_1) != nullptr) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*p0_1) + 10956) = 0;
                }
                if ((v0_0 - 1u) != 0) {
                    v0_0 += 0xFFFFFFFFu;
                    p0_1 += 1;
                } else {
                    break;
                }
            }
        }
        if (mCS03ShlArray.mLength != 0) {
            u32 v3_0 = mCS03ShlArray.mLength;
            for (MtObject* * p3_1 = mCS03ShlArray.mpArray;;) {
                if ((*p3_1) != nullptr) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*p3_1) + 10956) = 0;
                }
                if ((v3_0 - 1u) != 0) {
                    v3_0 += 0xFFFFFFFFu;
                    p3_1 += 1;
                } else {
                    break;
                }
            }
        }
        mBurstShlAlchemyValue = v0_3;
        pShl->mStateBurst = true;
    }
}

bool cpJob09::isExistShlBurst() {
    // Approximate from the ELF
    u32 v0_4 = mShlArray.mLength;
    if (v0_4 != 0) {
        MtObject* * v0_2 = mShlArray.mpArray;
        for (unsigned int i0_3 = 0;;) {
            if (v0_2[i0_3] != nullptr) {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_2[i0_3]) + 10956)) != 0) {
                    return true;
                }
            }
            if ((i0_3 + 1u) < v0_4) {
                i0_3 = i0_3 + 1u;
            } else {
                break;
            }
        }
    }
    u32 v3_1 = mCS03ShlArray.mLength;
    if (v3_1 != 0) {
        MtObject* * v3_2 = mCS03ShlArray.mpArray;
        for (unsigned int i3_3 = 0;;) {
            if (v3_2[i3_3] != nullptr) {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v3_2[i3_3]) + 10956)) != 0) {
                    return true;
                }
            }
            if ((i3_3 + 1u) < v3_1) {
                i3_3 = i3_3 + 1u;
            } else {
                break;
            }
        }
    }
    return false;
}

void cpJob09::clearBurstShl() {
    // Approximate from the ELF
    u32 v0_0 = mShlArray.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mShlArray.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_1[i0_2]) + 10956) = 0;
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
    }
    u32 v3_0 = mCS03ShlArray.mLength;
    if (v3_0 != 0) {
        MtObject* * v3_1 = mCS03ShlArray.mpArray;
        for (unsigned int i3_2 = 0;;) {
            if (v3_1[i3_2] != nullptr) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v3_1[i3_2]) + 10956) = 0;
            }
            if ((i3_2 + 1u) < v3_0) {
                i3_2 = i3_2 + 1u;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) void cpJob09::requestStickInEffect(bool is_climb) {
    DDON_STUB("cpJob09::requestStickInEffect")
    /* stub */
}

__attribute__((weak)) void cpJob09::finishStickInEffect(bool set_finish_effect, bool is_climb) {
    DDON_STUB("cpJob09::finishStickInEffect")
    /* stub */
}

uShlAlchemy* cpJob09::getBurstShl() const {
    // Approximate from the ELF
    u32 v0_1 = mShlArray.mLength;
    MtObject* v5_0;
    if (v0_1 != 0) {
        MtObject* * v0_2 = mShlArray.mpArray;
        for (unsigned int i0_3 = 0;;) {
            if (v0_2[i0_3] != nullptr) {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_2[i0_3]) + 10956)) != 0) {
                    v5_0 = v0_2[i0_3];
                    return static_cast<uShlAlchemy*>(v5_0);
                }
            }
            if ((i0_3 + 1u) < v0_1) {
                i0_3 = i0_3 + 1u;
            } else {
                break;
            }
        }
    }
    u32 v3_0 = mCS03ShlArray.mLength;
    if (v3_0 == 0) {
        v5_0 = nullptr;
    } else {
        MtObject* * v3_1 = mCS03ShlArray.mpArray;
        for (unsigned int i3_2 = 0;;) {
            if (v3_1[i3_2] != nullptr) {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v3_1[i3_2]) + 10956)) != 0) {
                    v5_0 = v3_1[i3_2];
                    break;
                }
            }
            if ((i3_2 + 1u) < v3_0) {
                i3_2 = i3_2 + 1u;
            } else {
                v5_0 = nullptr;
                break;
            }
        }
    }
    return static_cast<uShlAlchemy*>(v5_0);
}

__attribute__((weak)) uShlAlchemy* cpJob09::getPawnTargetBurstShl(const cGeneralPoint* pTarget) const {
    DDON_STUB("cpJob09::getPawnTargetBurstShl")
    return nullptr;
}

__attribute__((weak)) uShlAlchemy* cpJob09::getPawnTargetBurstShl(const uBaseModel* pTarget) const {
    DDON_STUB("cpJob09::getPawnTargetBurstShl")
    return nullptr;
}

__attribute__((weak)) void cpJob09::requestStickInEffectSe(u32 se_no) {
    DDON_STUB("cpJob09::requestStickInEffectSe")
    /* stub */
}

__attribute__((weak)) void cpJob09::makeDamageAttackInfoCS13(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpJob09::makeDamageAttackInfoCS13")
    /* stub */
}

bool cpJob09::canGraze(cHitInfoAfter* pHitInfo) const {
    if (pHitInfo->mHpDamageInfo.mDamage > 0.0f) {
    } else {
        if (!pHitInfo->checkAttackParamGuard(nObjCollision::GUARD_ANGLE_NO_GUARD) && !pHitInfo->checkAttackParamAttackId(6u)) {
            return !pHitInfo->checkAttackParamAttackId(70u);
        }
    }
    return false;
}

__attribute__((weak)) void cpJob09::updateGraze() {
    DDON_STUB("cpJob09::updateGraze")
    /* stub */
}

void cpJob09::startGraze() {
    mpHuman->addInvType(nObjCollision::INV_TYPE_GRAZE);
    mIsGraze = true;
    if (mGrazeCount != 2) {
        if (mGrazeCount == 1) {
            f32 nextTimer = mpHuman->getJobAdjustParam(67u);
            if (nextTimer > mGrazeTimer) {
                mGrazeTimer = nextTimer;
            }
            mGrazeCount = mGrazeCount + 1u;
            mpHuman->requestOutline(19u);
        } else {
            if (mGrazeCount == 0) {
                f32 nextTimer = mpHuman->getJobAdjustParam(65u);
                if (nextTimer > mGrazeTimer) {
                    mGrazeTimer = nextTimer;
                }
                mGrazeCount = mGrazeCount + 1u;
                mpHuman->requestOutline(19u);
            } else {
                f32 nextTimer = mpHuman->getJobAdjustParam(69u);
                if (nextTimer > mGrazeTimer) {
                    mGrazeTimer = nextTimer;
                }
                mGrazeCount = mGrazeCount + 1u;
                mpHuman->requestOutline(19u);
            }
        }
    } else {
        f32 nextTimer = mpHuman->getJobAdjustParam(68u);
        if (nextTimer > mGrazeTimer) {
            mGrazeTimer = nextTimer;
        }
        mGrazeCount = mGrazeCount + 1u;
        mpHuman->requestOutline(19u);
    }
    mGrazeEntryTimer = 0.0f;
    mIsGrazeEntry = false;
}

__attribute__((weak)) void cpJob09::callBackDamageGraze(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpJob09::callBackDamageGraze")
    /* stub */
}

nHuman::HM_SKILL_LV cpJob09::getFrightBoardLevel() const {
    // Approximate from the ELF
    if (mpHuman != nullptr) {
        unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
        if (t0 != 0) {
            if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) <= 9) {
                u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                return static_cast<nHuman::HM_SKILL_LV>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 80)) + (static_cast<unsigned long>(nHuman::getCustomSkillIdArrayIndex(nHuman::CUSTOM_SKILL_ID_06)) * 4)) + 2376));
            }
        }
        return nHuman::HM_SKILL_LV_NONE;
    } else {
        return nHuman::HM_SKILL_LV_NONE;
    }
}

bool cpJob09::checkCndEnableDelayCombo() const {
    // Approximate from the ELF
    if (mpHuman != nullptr) {
        nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(8215u, nHuman::JOB_ID_09);
        unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
        if (t0 != 0) {
            if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) > 9) {
                return false;
            } else {
                u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                u32 t2 = nHuman::getNormalSkillIdArrayIndex(skillID);
                return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 40)) + (static_cast<unsigned long>(t2) * 4)) + 3176)) != 0;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool cpJob09::checkCndEnableSecondJump() const {
    // Approximate from the ELF
    if (mpHuman != nullptr) {
        if (mCountSecondJump != 0) {
            return false;
        } else {
            f32 t0 = mpHuman->getJobAdjustParam(25u);
            if (mpHuman->mGuardComponent.mpActMgr != nullptr) {
                u32 motion_no = mpHuman->getMotionNo(0u);
                u32 t1 = mpHuman->getActMgrPtr()->getActionNo();
                switch (t1 - 11u) {
                    case 0:
                    {
                        if ((motion_no & 0xFFFFFCFFu) != 11) {
                            nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(8218u, nHuman::JOB_ID_09);
                            unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
                            if (t2 != 0) {
                                if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)) + 255) > 9) {
                                    return false;
                                } else {
                                    u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)));
                                    u32 t4 = nHuman::getNormalSkillIdArrayIndex(skillID);
                                    return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t2 + (static_cast<unsigned long>(t3) * 40)) + (static_cast<unsigned long>(t4) * 4)) + 3176)) != 0;
                                }
                            } else {
                                return false;
                            }
                        } else {
                            if (t0 > mpHuman->getMotionFrame(0u)) {
                                return false;
                            } else {
                                nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(8218u, nHuman::JOB_ID_09);
                                unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
                                if (t2 != 0) {
                                    if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)) + 255) > 9) {
                                        return false;
                                    } else {
                                        u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)));
                                        u32 t4 = nHuman::getNormalSkillIdArrayIndex(skillID);
                                        return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t2 + (static_cast<unsigned long>(t3) * 40)) + (static_cast<unsigned long>(t4) * 4)) + 3176)) != 0;
                                    }
                                } else {
                                    return false;
                                }
                            }
                        }
                        break;
                    }
                    case 1:
                    {
                        if ((motion_no & 0xFFFFFCFFu) != 14) {
                            nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(8218u, nHuman::JOB_ID_09);
                            unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
                            if (t2 != 0) {
                                if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)) + 255) > 9) {
                                    return false;
                                } else {
                                    u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)));
                                    u32 t4 = nHuman::getNormalSkillIdArrayIndex(skillID);
                                    return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t2 + (static_cast<unsigned long>(t3) * 40)) + (static_cast<unsigned long>(t4) * 4)) + 3176)) != 0;
                                }
                            } else {
                                return false;
                            }
                        } else {
                            if (t0 > mpHuman->getMotionFrame(0u)) {
                                return false;
                            } else {
                                nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(8218u, nHuman::JOB_ID_09);
                                unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
                                if (t2 != 0) {
                                    if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)) + 255) > 9) {
                                        return false;
                                    } else {
                                        u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)));
                                        u32 t4 = nHuman::getNormalSkillIdArrayIndex(skillID);
                                        return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t2 + (static_cast<unsigned long>(t3) * 40)) + (static_cast<unsigned long>(t4) * 4)) + 3176)) != 0;
                                    }
                                } else {
                                    return false;
                                }
                            }
                        }
                        break;
                    }
                    case 6:
                    {
                        if (motion_no != 40) {
                            nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(8218u, nHuman::JOB_ID_09);
                            unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
                            if (t2 != 0) {
                                if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)) + 255) > 9) {
                                    return false;
                                } else {
                                    u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)));
                                    u32 t4 = nHuman::getNormalSkillIdArrayIndex(skillID);
                                    return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t2 + (static_cast<unsigned long>(t3) * 40)) + (static_cast<unsigned long>(t4) * 4)) + 3176)) != 0;
                                }
                            } else {
                                return false;
                            }
                        } else {
                            if (t0 > mpHuman->getMotionFrame(0u)) {
                                return false;
                            } else {
                                nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(8218u, nHuman::JOB_ID_09);
                                unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
                                if (t2 != 0) {
                                    if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)) + 255) > 9) {
                                        return false;
                                    } else {
                                        u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)));
                                        u32 t4 = nHuman::getNormalSkillIdArrayIndex(skillID);
                                        return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t2 + (static_cast<unsigned long>(t3) * 40)) + (static_cast<unsigned long>(t4) * 4)) + 3176)) != 0;
                                    }
                                } else {
                                    return false;
                                }
                            }
                        }
                        break;
                    }
                    case 9:
                    {
                        if (motion_no != 58) {
                            nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(8218u, nHuman::JOB_ID_09);
                            unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
                            if (t2 != 0) {
                                if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)) + 255) > 9) {
                                    return false;
                                } else {
                                    u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)));
                                    u32 t4 = nHuman::getNormalSkillIdArrayIndex(skillID);
                                    return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t2 + (static_cast<unsigned long>(t3) * 40)) + (static_cast<unsigned long>(t4) * 4)) + 3176)) != 0;
                                }
                            } else {
                                return false;
                            }
                        } else {
                            if (t0 > mpHuman->getMotionFrame(0u)) {
                                return false;
                            } else {
                                nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(8218u, nHuman::JOB_ID_09);
                                unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
                                if (t2 != 0) {
                                    if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)) + 255) > 9) {
                                        return false;
                                    } else {
                                        u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)));
                                        u32 t4 = nHuman::getNormalSkillIdArrayIndex(skillID);
                                        return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t2 + (static_cast<unsigned long>(t3) * 40)) + (static_cast<unsigned long>(t4) * 4)) + 3176)) != 0;
                                    }
                                } else {
                                    return false;
                                }
                            }
                        }
                        break;
                    }
                    case 10:
                    {
                        if (motion_no == 32) {
                            if (t0 > mpHuman->getMotionFrame(0u)) {
                                return false;
                            } else {
                                nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(8218u, nHuman::JOB_ID_09);
                                unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
                                if (t2 != 0) {
                                    if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)) + 255) > 9) {
                                        return false;
                                    } else {
                                        u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)));
                                        u32 t4 = nHuman::getNormalSkillIdArrayIndex(skillID);
                                        return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t2 + (static_cast<unsigned long>(t3) * 40)) + (static_cast<unsigned long>(t4) * 4)) + 3176)) != 0;
                                    }
                                } else {
                                    return false;
                                }
                            }
                        } else {
                            nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(8218u, nHuman::JOB_ID_09);
                            unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
                            if (t2 != 0) {
                                if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)) + 255) > 9) {
                                    return false;
                                } else {
                                    u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)));
                                    u32 t4 = nHuman::getNormalSkillIdArrayIndex(skillID);
                                    return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t2 + (static_cast<unsigned long>(t3) * 40)) + (static_cast<unsigned long>(t4) * 4)) + 3176)) != 0;
                                }
                            } else {
                                return false;
                            }
                        }
                        break;
                    }
                    default:
                    {
                        nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(8218u, nHuman::JOB_ID_09);
                        unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
                        if (t2 != 0) {
                            if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)) + 255) > 9) {
                                return false;
                            } else {
                                u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)));
                                u32 t4 = nHuman::getNormalSkillIdArrayIndex(skillID);
                                return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t2 + (static_cast<unsigned long>(t3) * 40)) + (static_cast<unsigned long>(t4) * 4)) + 3176)) != 0;
                            }
                        } else {
                            return false;
                        }
                        break;
                    }
                }
            } else {
                nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(8218u, nHuman::JOB_ID_09);
                unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
                if (t2 != 0) {
                    if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)) + 255) > 9) {
                        return false;
                    } else {
                        u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)));
                        u32 t4 = nHuman::getNormalSkillIdArrayIndex(skillID);
                        return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t2 + (static_cast<unsigned long>(t3) * 40)) + (static_cast<unsigned long>(t4) * 4)) + 3176)) != 0;
                    }
                } else {
                    return false;
                }
            }
        }
    } else {
        return false;
    }
}

bool cpJob09::checkCndEnableAirCS06() const {
    // Approximate from the ELF
    if (mpHuman != nullptr) {
        if (mCountAirCS06 != 0) {
            return false;
        } else {
            if (mpHuman->mJob09AirFrightBoardCount != 0) {
                return false;
            } else {
                if (mCountCS10 != 0) {
                    return false;
                } else {
                    unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
                    if (t0 != 0) {
                        if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) > 9) {
                            return false;
                        } else {
                            u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                            u32 t2 = nHuman::getCustomSkillIdArrayIndex(nHuman::CUSTOM_SKILL_ID_06);
                            return static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 80)) + (static_cast<unsigned long>(t2) * 4)) + 2376)) > 5;
                        }
                    } else {
                        return false;
                    }
                }
            }
        }
    } else {
        return false;
    }
}

bool cpJob09::checkCndEnableAirCS10() const {
    // Approximate from the ELF
    if (mpHuman != nullptr) {
        if (mCountCS10 != 0) {
            return false;
        } else {
            if (mCountAirCS06 != 0) {
                return false;
            } else {
                if (mpHuman->mJob09AirFrightBoardCount != 0) {
                    return false;
                } else {
                    unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
                    if (t0 != 0) {
                        if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) > 9) {
                            return false;
                        } else {
                            u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                            u32 t2 = nHuman::getCustomSkillIdArrayIndex(nHuman::CUSTOM_SKILL_ID_10);
                            return static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 80)) + (static_cast<unsigned long>(t2) * 4)) + 2376)) > 5;
                        }
                    } else {
                        return false;
                    }
                }
            }
        }
    } else {
        return false;
    }
}

void cpJob09::callbackAttackSubShellCommon(cHitInfo* pHitInfo) {
    // Approximate from the ELF
    addAlchemyValue(pHitInfo);
    storeCS03Target(pHitInfo);
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    if (!t0->isMaster()) {
        return;
    }
    if ((t0->uDDOModel::mUnitId & 8u) == 0) {
        return;
    }
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    if ((mpHuman->getActMgrPtr()->getActionNo() - 8209u) <= 3u) {
        nDDOUtility::requestOnTutorialFlg(96);
    }
}

__attribute__((weak)) cEfcHandle* cpJob09::requestAreaEffect(u32 time, uDDOModel* pRequestUnit) {
    DDON_STUB("cpJob09::requestAreaEffect")
    return nullptr;
}

__attribute__((weak)) void cpJob09::callbackCSChange() {
    DDON_STUB("cpJob09::callbackCSChange")
    /* stub */
}

void cpJob09::callbackWarpInStage() {
    // Approximate from the ELF
    u32 count1 = mShlArray.mLength;
    u32 count2 = mCS03ShlArray.mLength;
    if (count1 != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mShlArray.mpArray[i0_3] == nullptr) {
                break;
            } else {
                static_cast<uShlBase*>(mShlArray.mpArray[i0_3])->requestKill();
                if ((i0_3 + 1u) < count1) {
                    i0_3 = i0_3 + 1u;
                } else {
                    break;
                }
            }
        }
    }
    if (count2 != 0) {
        for (unsigned int i2_3 = 0;;) {
            if (mCS03ShlArray.mpArray[i2_3] == nullptr) {
                break;
            } else {
                static_cast<uShlBase*>(mCS03ShlArray.mpArray[i2_3])->requestKill();
                if ((i2_3 + 1u) < count2) {
                    i2_3 = i2_3 + 1u;
                } else {
                    break;
                }
            }
        }
    }
}

bool cpJob09::isCustom09Action() const {
    if (mpHuman != nullptr) {
        if (mpHuman->getActMgrPtr() != nullptr) {
            return (mpHuman->getActMgrPtr()->getActionNo() - 4127u) <= 3u;
        }
    }
    return false;
}

__attribute__((weak)) void cpJob09::storeCS03Target(const cHitInfo* pHitInfo) {
    DDON_STUB("cpJob09::storeCS03Target")
    /* stub */
}

__attribute__((weak)) void cpJob09::addAlchemyValue(cHitInfo* pHitInfo) {
    DDON_STUB("cpJob09::addAlchemyValue")
    /* stub */
}

__attribute__((weak)) void cpJob09::addAlchemyShl(uShlAlchemy* pShl, bool add_cs03) {
    DDON_STUB("cpJob09::addAlchemyShl")
    /* stub */
}

__attribute__((weak)) void cpJob09::changeCs03ToNml(uShlAlchemyCS03& shl) {
    DDON_STUB("cpJob09::changeCs03ToNml")
    /* stub */
}

__attribute__((weak)) uShlAlchemy* cpJob09::searchNearAlchemyShlEx(cHitInfo* pHitInfo, u32 uid, const MtVector3& pos, const f32 dis_add, const f32 dis_create) {
    DDON_STUB("cpJob09::searchNearAlchemyShlEx")
    return nullptr;
}

__attribute__((weak)) uShlAlchemy* cpJob09::searchNearAlchemyShlExCore(u32 uid, const MtVector3& pos, const MtVector3& pos2, const bool usePos2, const f32 dis_add, const f32 dis_create) {
    DDON_STUB("cpJob09::searchNearAlchemyShlExCore")
    return nullptr;
}

__attribute__((weak)) f32 cpJob09::getSearchDistanceSq(const MtVector3& base_pos, const MtVector3& pos1, const MtVector3& pos2, const bool usePos2) {
    DDON_STUB("cpJob09::getSearchDistanceSq")
    return {};
}

__attribute__((weak)) void cpJob09::entryExplosionShl() {
    DDON_STUB("cpJob09::entryExplosionShl")
    /* stub */
}

__attribute__((weak)) void cpJob09::entryExplosionShlCS09() {
    DDON_STUB("cpJob09::entryExplosionShlCS09")
    /* stub */
}

bool cpJob09::checkShlAlchemyValue(u32 value) const {
    if (mShlArray.mLength != 0) {
        u32 i = 0;
        do {
            if (static_cast<uShlAlchemy*>(mShlArray.mpArray[i])->getAlchemyValue() >= static_cast<float>(value)) {
                return true;
            }
            i += 1u;
        } while (i < mShlArray.mLength);
    }
    return false;
}

inline cpJob09::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob09::MyDTI cpJob09::DTI("cpJob09", &::cpJobBase::DTI, 544ul, 0u, 0u);

__attribute__((weak)) MtObject* cpJob09::MyDTI::newInstance() const {
    DDON_STUB("cpJob09::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cpJob09::cAlchemyEvaluationData::getDTI() const {
    return cpJob09::cAlchemyEvaluationData::DTI;
}

inline cpJob09::cAlchemyEvaluationData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob09::cAlchemyEvaluationData::MyDTI cpJob09::cAlchemyEvaluationData::DTI("cpJob09::cAlchemyEvaluationData", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* cpJob09::cAlchemyEvaluationData::MyDTI::newInstance() const {
    return new (16u) cpJob09::cAlchemyEvaluationData;
}

const MtDTI& cpJob09::cJob09ShlInfo::getDTI() const {
    return cpJob09::cJob09ShlInfo::DTI;
}

inline cpJob09::cJob09ShlInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob09::cJob09ShlInfo::MyDTI cpJob09::cJob09ShlInfo::DTI("cpJob09::cJob09ShlInfo", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* cpJob09::cJob09ShlInfo::MyDTI::newInstance() const {
    return new (16u) cpJob09::cJob09ShlInfo;
}

template MtTypedArray<cpJob09::cAlchemyEvaluationData>::~MtTypedArray();

template MtTypedArray<cpJob09::cJob09ShlInfo>::~MtTypedArray();

template MtTypedArray<uEffectExt>::~MtTypedArray();

template MtTypedArray<uShlAlchemy>::~MtTypedArray();

template MtTypedArray<uShlAlchemyCS03>::~MtTypedArray();

