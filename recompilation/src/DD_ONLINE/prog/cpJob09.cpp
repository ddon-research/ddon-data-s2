// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "cpJob09.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "cActList.h"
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "nKeyCommand.h"
#include "nShlBase.h"
#include "nShlStick.h"
#include "../../generated/shared/nSound.constants.h"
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

namespace nHuman { extern const cActList HumanJob09BaseActList[27]; }
namespace nHuman { extern const cActList HumanJob09CustomActList[40]; }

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

cpJob09::cpJob09() : mGrazeTimer(0.0f), mGrazeEntryTimer(0.0f), mGrazeCount(0), mIsGrazeEntry(false), mIsGraze(false), mIsMoveExplosion(false), mExplosionInterval(0.0f), mSpAlchemyJustCount(0), mSpAlchemyCurrentLevel(0), mSpAlchemyEndLevel(0), mSpAlchemyInputStat(STAT_LAND), mIsSpAlchmy(false), mSpAlchemyInputType(SPAlCHEMY_INPUT_TYPE_ATTACK2), mCurrentMedalIndex(0), mAlchemyReleaseMedalId(0), mEnchantType(nDDOGame::ELEMENT_TYPE_START_ELEMENT), mEnchantTypeOld(nDDOGame::ELEMENT_TYPE_START_ELEMENT), mTmpEnchantType(nDDOGame::ELEMENT_TYPE_INIT), mElemChangeInterval(0.0f), mElemDecide(false), mGUIDispState(GS_NONE), mElementButton(EB_ATTACK1), mFlgMedalSwitchAnime(false), mMedalHudDispTimeForPad(0.0f), mMedalChangeInvalidTimer(0.0f), mFlgCurrentCreateCSShl(false), mCountAirAlchemyRelease(0), mCountSecondJump(0), mCountAirCS06(0) {
    mShlArray.clear(true);
    mCS03ShlArray.clear(true);
    mExplosionShlArray.clear(true);
    mCS03StoredTarget.clear(true);
    mJob09ShlInfo.clear(true);
    mJob09ShlInfo.setAutoDelete(true);
    mArrAlchemyEvaluationData.clear(true);
    mArrAlchemyEvaluationData.setAutoDelete(true);
    mpEfcHandle = nullptr;
    resetEffectCtrlData();
    mFinishIndexNoOld = -1;
    mFinishElementNoOld = -1;
    mAlchemyCoreOfsetOld = MtVector3::Zero;
    mConstJointOld = -1;
    mFinishTimer = -1.0f;
    mIsGoldBody = false;
    mGoldBodyStUseRate = 1.0f;
    mGoldShaderTime = 0.0f;
    mAlchemyCoreFinishSeOld = -1;
    mAlchemyCoreStopSeOld = -1;
    mAlchemyCoreFinishSe = -1;
    mAlchemyCoreLoopSe = -1;
    mAlchemyCoreStopSe = -1;
    resetBurstInfo();
    mpEfcHandleCS09 = nullptr;
    mpTutorialTargetEnemy = nullptr;
    mCountCS10 = 0;
    mTutorialCheckType = 0;
}

void cpJob09::setup() {
    this->cpJobBase::setup();
    cpRootComponent* pRootComponent = static_cast<cpRootComponent*>(getRootComponent());
    if (pRootComponent == nullptr) {
        return;
    }
    pRootComponent->compMoveAfter.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpJob09::compMoveAfter, "");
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

void cpJob09::after() {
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

void cpJob09::updatePtr() {
    cpJobBase::updatePtr();
    for (u32 i = 0; i < mShlArray.length(); i++) {
        uDDOModel* pMod = mShlArray.at(i);
        nDDOUtility::updateUnitPtr(&pMod);
        if (pMod == nullptr) {
            mShlArray.erase(i);
            i--;
        }
    }
    for (u32 i = 0; i < mCS03ShlArray.length(); i++) {
        uDDOModel* pMod = mCS03ShlArray.at(i);
        nDDOUtility::updateUnitPtr(&pMod);
        if (pMod == nullptr) {
            mCS03ShlArray.erase(i);
            i--;
        }
    }
    for (u32 i = 0; i < mExplosionShlArray.length(); i++) {
        uDDOModel* pMod = mExplosionShlArray.at(i);
        nDDOUtility::updateUnitPtr(&pMod);
        if (pMod == nullptr) {
            mExplosionShlArray.erase(i);
            i--;
        }
    }
    for (u32 i = 0; i < mCS03StoredTarget.length(); i++) {
        uDDOModel* pMod = mCS03StoredTarget.at(i);
        nDDOUtility::updateUnitPtr(&pMod);
        if (pMod == nullptr) {
            mCS03StoredTarget.erase(i);
            i--;
        }
    }
    for (u32 i = 0; i < mJob09ShlInfo.length(); i++) {
        cJob09ShlInfo* pInfo = mJob09ShlInfo.at(i);
        if (pInfo == nullptr) {
            mJob09ShlInfo.erase(i);
            i--;
            continue;
        }
        uDDOModel* pMod = pInfo->mpJob09Shl;
        nDDOUtility::updateUnitPtr(&pMod);
        if (pMod == nullptr) {
            mJob09ShlInfo.erase(i);
            i--;
        }
    }
    for (u32 i = 0; i < mArrAlchemyEvaluationData.length(); i++) {
        cAlchemyEvaluationData* pInfo = mArrAlchemyEvaluationData.at(i);
        if (pInfo == nullptr) {
            mArrAlchemyEvaluationData.erase(i);
            i--;
            continue;
        }
        uCharacter* pMod = pInfo->mpTarget;
        nDDOUtility::updateUnitPtr(&pMod);
        if (pMod == nullptr) {
            mArrAlchemyEvaluationData.erase(i);
            i--;
        }
    }
    nDDOUtility::updateUnitPtr(&mpTutorialTargetEnemy);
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

void cpJob09::setupJobData() {
    this->cpJobBase::setupJobData();
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->getActMgrPtr()->setActionList(1u, nHuman::HumanJob09CustomActList, static_cast<rActionParam*>(nullptr));
    mpHuman->getActMgrPtr()->setActionList(2u, nHuman::HumanJob09BaseActList, static_cast<rActionParam*>(nullptr));
    setJobMotion("job09", "RES_ID_M0009_CO_LMT", 768u);
    setJobMotion("job09", "RES_ID_M0009_AT_LMT", 1024u);
    setJobMotionParam("job09", "RES_ID_M0009_CO_MOTPARAM", 768u);
    setJobMotionParam("job09", "RES_ID_M0009_AT_MOTPARAM", 1024u);
    setJobParam("job09", "RES_ID_JOB09PARAM_AJP");
    setJumpParam("job09", "RES_ID_JOB09JMPPARAM_JMP");
    setCollision("job09", "RES_ID_JOB09_ATK_COL", 1u);
    setShlParam("job09", "RES_ID_JOB09_SHL");
    setEpvData("job09", "RES_ID_P_PL0009_EPV");
    setJobSe("job09", "RES_ID_JOB_09_SRQR");
    setStaminaParam("job09", "RES_ID_JOB09_SDT");
    if (mpHuman->mpKeyCommand != nullptr) {
        mpHuman->mpKeyCommand->setCommandTbl(1, Job09BaseActCommand);
        mpHuman->mpKeyCommand->setCommandTbl(0, Job09CustomSkillCommand);
        mpHuman->mpKeyCommand->mpFuncCmdTbl.elems[0] = Job09FuncCommandTbl;
    }
    if (!mpHuman->isMaster()) {
        return;
    }
    setCameraParam("job09", "RES_ID_PL09_CPL");
}

void cpJob09::callbackAttack(cHitInfo* pHitInfo) {
    addAlchemyValue(pHitInfo);
    storeCS03Target(pHitInfo);
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->uDDOModel::mIsPlayer) {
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

void cpJob09::makeOcdAttackInfoShl(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if ((pHitInfo->mCommonInfo.mpAttackParam->mFreeBit & 2) == 0) {
        return;
    }
    u32 medal_id = 0;
    const f32 value_obj = pHitInfo->mCommonInfo.mpAttackParam->mWork2;
    f32 value = 0.0f;
    nObjCondition::OCD_BAD_TYPE bad_type = nObjCondition::OCD_BAD_TYPE_INIT;
    medal_id = mAlchemyReleaseMedalId;
    if (medal_id == 0) {
        bad_type = nObjCondition::OCD_BAD_SLOW;
        if (mpHuman != nullptr) {
            value = mpHuman->getJobAdjustParam(12u);
        }
    } else {
        rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(medal_id);
        if (pItemParam == nullptr || pItemParam->mCategory != rItemList::CATEGORY_JOB_ITEM) {
            return;
        }
        rItemList::rParam::PARAM_KIND param = static_cast<rItemList::rParam::PARAM_KIND>(0);
        for (u32 i = 0; i < pItemParam->mParamNum; ++i) {
            rItemList::rParam* pParam = pItemParam->getItemParam(i);
            if (pParam != nullptr) {
                param = pParam->getKindType();
                value = pParam->mParam.mParam1;
                break;
            }
        }
        switch (param) {
        case rItemList::rParam::MEDAL_POISON:
            bad_type = nObjCondition::OCD_BAD_POISON;
            break;
        case rItemList::rParam::MEDAL_SLEEP:
            bad_type = nObjCondition::OCD_BAD_SLEEP;
            break;
        case rItemList::rParam::MEDAL_STAN:
            bad_type = nObjCondition::OCD_BAD_FAINT;
            break;
        case rItemList::rParam::MEDAL_FALLFIRE:
            bad_type = nObjCondition::OCD_BAD_FIRE_DEF;
            break;
        case rItemList::rParam::MEDAL_FALLICE:
            bad_type = nObjCondition::OCD_BAD_ICE_DEF;
            break;
        case rItemList::rParam::MEDAL_FALLTHUNDER:
            bad_type = nObjCondition::OCD_BAD_ELECTRIC_DEF;
            break;
        case rItemList::rParam::MEDAL_FALLSAINT:
            bad_type = nObjCondition::OCD_BAD_HOLY_DEF;
            break;
        case rItemList::rParam::MEDAL_FALLBLIND:
            bad_type = nObjCondition::OCD_BAD_DARK_DEF;
            break;
        case rItemList::rParam::MEDAL_SEAL:
            bad_type = nObjCondition::OCD_BAD_SEAL;
            break;
        case rItemList::rParam::MEDAL_STONE:
            bad_type = nObjCondition::OCD_BAD_STONE;
            break;
        case rItemList::rParam::MEDAL_GOLD:
            bad_type = nObjCondition::OCD_BAD_GOLD;
            break;
        default:
            return;
        }
    }
    cOcdDamageInfo::stDamageData* pOcd = pHitInfo->mOcdDamageInfo.getOcdDataFromUID(bad_type);
    if (pOcd != nullptr) {
        value = value_obj * value;
        if (pHitInfo->mCommonInfo.mpAttackParam->mAttackID != 22) {
            s32 level;
            s32 param;
            if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0202, level, param, 0u)) {
                const f32 abilityrate = static_cast<f32>(param) / 100.0f;
                value *= abilityrate;
            }
        }
        pOcd->mSkillAttack = value;
    }
}

void cpJob09::makeDamageAttackInfo(cHitInfoAfter* pHitInfo) {
}

void cpJob09::makeShlDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    makeDamageAttackInfoCS13(pHitInfo);
}

void cpJob09::resetSpAlchemyLevel() {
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

void cpJob09::checkJustInput() {
    if (!mIsSpAlchmy) {
        return;
    }
    if (mpHuman == nullptr) {
        return;
    }
    if (!mpHuman->isMaster()) {
        return;
    }
    if (mpHuman->getInputPtr() == nullptr) {
        return;
    }
    if (mpHuman->mpJob09 == nullptr) {
        return;
    }
    if (mSpAlchemyInputType != 0) {
        if ((mpHuman->getInputPtr()->mBtnInfo.trg.raw & 2ul) != 0) {
            if (!mpHuman->mMotion[0].isMotionNextEnd()) {
                if (mpHuman->uDDOModel::mIsPawn) {
                    if (mSpAlchemyInputStat != 1) {
                        mSpAlchemyJustCount = mSpAlchemyJustCount + 1u;
                    }
                    mSpAlchemyInputStat = 1;
                } else {
                    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) == 1) {
                        if (mSpAlchemyInputStat != 1) {
                            mSpAlchemyJustCount = mSpAlchemyJustCount + 1u;
                        }
                        mSpAlchemyInputStat = 1;
                    } else {
                        if (mSpAlchemyInputStat != 2) {
                            mSpAlchemyEndLevel = ((mSpAlchemyEndLevel - 1u) <= 3u) ? 3u : (mSpAlchemyEndLevel - 1u);
                        }
                        mSpAlchemyInputStat = 2;
                    }
                }
            }
        }
    } else {
        if ((mpHuman->getInputPtr()->mBtnInfo.trg.raw & 1ul) != 0) {
            if (!mpHuman->mMotion[0].isMotionNextEnd()) {
                if (mpHuman->uDDOModel::mIsPawn) {
                    if (mSpAlchemyInputStat != 1) {
                        mSpAlchemyJustCount = mSpAlchemyJustCount + 1u;
                    }
                    mSpAlchemyInputStat = 1;
                } else {
                    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) == 1) {
                        if (mSpAlchemyInputStat != 1) {
                            mSpAlchemyJustCount = mSpAlchemyJustCount + 1u;
                        }
                        mSpAlchemyInputStat = 1;
                    } else {
                        if (mSpAlchemyInputStat != 2) {
                            mSpAlchemyEndLevel = ((mSpAlchemyEndLevel - 1u) <= 3u) ? 3u : (mSpAlchemyEndLevel - 1u);
                        }
                        mSpAlchemyInputStat = 2;
                    }
                }
            }
        }
    }
}

bool cpJob09::continueSpAlchemy() {
    if (mIsSpAlchmy) {
        if (mSpAlchemyInputStat != 0) {
            return mSpAlchemyCurrentLevel < mSpAlchemyEndLevel;
        }
    }
    return false;
}

bool cpJob09::stopSpAlchemy() {
    if (!mIsSpAlchmy) {
        return false;
    }
    if (mpHuman == nullptr) {
        return false;
    }
    cpActionManager* t0 = mpHuman->getActMgrPtr();
    bool t1 = t0 != nullptr && t0->getActionNo() - 0x200d <= 3;
    if (t1) {
        if (!mpHuman->isMotionNextEnd(MOT_BASE)) {
            return false;
        }
    } else {
        u32 count = mpHuman->getSequenceCtrlPtr()->getSequenceCount(0);
        if (count != 3 && !mpHuman->isMotionNextEnd(MOT_BASE)) {
            return false;
        }
    }
    if (!mpHuman->checkEnableMenuUIAct()) {
        return true;
    }
    return mSpAlchemyInputStat == 0;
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
    changeMedalType(static_cast<const s32>(!sPlayerManager::getInstance()->isItemSeal(mpHuman) ? static_cast<unsigned int>(index) : 0u));
}

bool cpJob09::canEndureInClimb() {
    if ((mpHuman->getInputPtr()->mBtnInfo.on.subWeapon & 1ul) != 0) {
        return false;
    } else {
        return (mpHuman->getInputPtr()->mBtnInfo.trg.subWeapon & 1ul) == 0;
    }
}

bool cpJob09::canMedalChange(bool check_anime_end) const {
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

bool cpJob09::isAlchemyShlMaxValue() {
    u32 count1 = mShlArray.mLength;
    u32 count2 = mCS03ShlArray.mLength;
    if (count1 != 0) {
        MtObject* * v0_3 = mShlArray.mpArray;
        for (unsigned int i0_1 = 0;;) {
            uShlAlchemy* pAlc = static_cast<uShlAlchemy*>(v0_3[i0_1]);
            if (pAlc != nullptr) {
                if (pAlc->mAlchemyValue >= 1001.0f) {
                    return true;
                }
            }
            if ((i0_1 + 1u) < count1) {
                i0_1 = i0_1 + 1u;
            } else {
                break;
            }
        }
    }
    if (count2 != 0) {
        MtObject* * v3_2 = mCS03ShlArray.mpArray;
        for (unsigned int i3_1 = 0;;) {
            uShlAlchemy* pAlc = static_cast<uShlAlchemy*>(v3_2[i3_1]);
            if (pAlc != nullptr) {
                if (pAlc->mAlchemyValue >= 1001.0f) {
                    return true;
                }
            }
            if ((i3_1 + 1u) < count2) {
                i3_1 = i3_1 + 1u;
            } else {
                break;
            }
        }
    }
    return false;
}

__attribute__((weak)) void cpJob09::callbackCreateShlCS03(uShlAlchemyCS03* pShl) {
    DDON_STUB("cpJob09::callbackCreateShlCS03")
    /* stub */
}

void cpJob09::initElementChange() {
    mGUIDispState = GS_ELEMENT_CHANGE;
    mFlgMedalSwitchAnime = false;
    mTmpEnchantType = nDDOGame::ELEMENT_TYPE_INIT;
    mElemDecide = false;
    if ((mpHuman->getInputPtr()->mBtnInfo.trg.raw & 1ul) != 0) {
        mElementButton = EB_ATTACK1;
    } else {
        if ((mpHuman->getInputPtr()->mBtnInfo.trg.raw & 2ul) != 0) {
            mElementButton = EB_ATTACK2;
        }
    }
}

__attribute__((weak)) bool cpJob09::changeElement() {
    DDON_STUB("cpJob09::changeElement")
    return {};
}

nHuman::HM_SKILL_LV cpJob09::getElementLv() const {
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

nDDOGame::ELEMENT_TYPE cpJob09::getElementType() {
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

void cpJob09::setElementType(f32 angle) {
    // Approximate from the ELF
    if (mpHuman != nullptr) {
        unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
        if (t0 != 0) {
            if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) <= 9) {
                u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                u32 t3 = nHuman::getCustomSkillIdArrayIndex(nHuman::CUSTOM_SKILL_ID_05);
                nDDOGame::ELEMENT_TYPE t4 = mTmpEnchantType;
                if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t2) * 80)) + (static_cast<unsigned long>(t3) * 4)) + 2376)) > 5) {
                    if (angle > 0.6283186f) {
                        if (1.8849558f >= angle) {
                            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_THUNDER;
                            if (t4 != nDDOGame::ELEMENT_TYPE_THUNDER) {
                                sSound* t5 = sSound::getInstance();
                                static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                            }
                        } else {
                            if (angle > 1.8849558f) {
                                if (3.141593f >= angle) {
                                    mTmpEnchantType = nDDOGame::ELEMENT_TYPE_HOLY;
                                    if (t4 != nDDOGame::ELEMENT_TYPE_HOLY) {
                                        sSound* t5 = sSound::getInstance();
                                        static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                    }
                                } else {
                                    if (angle > -3.141593f) {
                                        if (-1.8849558f >= angle) {
                                            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_DARK;
                                            if (t4 != nDDOGame::ELEMENT_TYPE_DARK) {
                                                sSound* t5 = sSound::getInstance();
                                                static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                            }
                                        } else {
                                            if (angle > -1.8849558f) {
                                                if (-0.6283186f >= angle) {
                                                    mTmpEnchantType = nDDOGame::ELEMENT_TYPE_START_ELEMENT;
                                                    if (t4 != nDDOGame::ELEMENT_TYPE_START_ELEMENT) {
                                                        sSound* t5 = sSound::getInstance();
                                                        static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                                    }
                                                } else {
                                                    mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                                                    if (t4 != nDDOGame::ELEMENT_TYPE_ICE) {
                                                        sSound* t5 = sSound::getInstance();
                                                        static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                                    }
                                                }
                                            } else {
                                                mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                                                if (t4 != nDDOGame::ELEMENT_TYPE_ICE) {
                                                    sSound* t5 = sSound::getInstance();
                                                    static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                                }
                                            }
                                        }
                                    } else {
                                        if (angle > -1.8849558f) {
                                            if (-0.6283186f >= angle) {
                                                mTmpEnchantType = nDDOGame::ELEMENT_TYPE_START_ELEMENT;
                                                if (t4 != nDDOGame::ELEMENT_TYPE_START_ELEMENT) {
                                                    sSound* t5 = sSound::getInstance();
                                                    static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                                }
                                            } else {
                                                mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                                                if (t4 != nDDOGame::ELEMENT_TYPE_ICE) {
                                                    sSound* t5 = sSound::getInstance();
                                                    static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                                }
                                            }
                                        } else {
                                            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                                            if (t4 != nDDOGame::ELEMENT_TYPE_ICE) {
                                                sSound* t5 = sSound::getInstance();
                                                static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (angle > -3.141593f) {
                                    if (-1.8849558f >= angle) {
                                        mTmpEnchantType = nDDOGame::ELEMENT_TYPE_DARK;
                                        if (t4 != nDDOGame::ELEMENT_TYPE_DARK) {
                                            sSound* t5 = sSound::getInstance();
                                            static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                        }
                                    } else {
                                        if (angle > -1.8849558f) {
                                            if (-0.6283186f >= angle) {
                                                mTmpEnchantType = nDDOGame::ELEMENT_TYPE_START_ELEMENT;
                                                if (t4 != nDDOGame::ELEMENT_TYPE_START_ELEMENT) {
                                                    sSound* t5 = sSound::getInstance();
                                                    static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                                }
                                            } else {
                                                mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                                                if (t4 != nDDOGame::ELEMENT_TYPE_ICE) {
                                                    sSound* t5 = sSound::getInstance();
                                                    static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                                }
                                            }
                                        } else {
                                            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                                            if (t4 != nDDOGame::ELEMENT_TYPE_ICE) {
                                                sSound* t5 = sSound::getInstance();
                                                static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                            }
                                        }
                                    }
                                } else {
                                    if (angle > -1.8849558f) {
                                        if (-0.6283186f >= angle) {
                                            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_START_ELEMENT;
                                            if (t4 != nDDOGame::ELEMENT_TYPE_START_ELEMENT) {
                                                sSound* t5 = sSound::getInstance();
                                                static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                            }
                                        } else {
                                            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                                            if (t4 != nDDOGame::ELEMENT_TYPE_ICE) {
                                                sSound* t5 = sSound::getInstance();
                                                static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                            }
                                        }
                                    } else {
                                        mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                                        if (t4 != nDDOGame::ELEMENT_TYPE_ICE) {
                                            sSound* t5 = sSound::getInstance();
                                            static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        if (angle > 1.8849558f) {
                            if (3.141593f >= angle) {
                                mTmpEnchantType = nDDOGame::ELEMENT_TYPE_HOLY;
                                if (t4 != nDDOGame::ELEMENT_TYPE_HOLY) {
                                    sSound* t5 = sSound::getInstance();
                                    static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                }
                            } else {
                                if (angle > -3.141593f) {
                                    if (-1.8849558f >= angle) {
                                        mTmpEnchantType = nDDOGame::ELEMENT_TYPE_DARK;
                                        if (t4 != nDDOGame::ELEMENT_TYPE_DARK) {
                                            sSound* t5 = sSound::getInstance();
                                            static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                        }
                                    } else {
                                        if (angle > -1.8849558f) {
                                            if (-0.6283186f >= angle) {
                                                mTmpEnchantType = nDDOGame::ELEMENT_TYPE_START_ELEMENT;
                                                if (t4 != nDDOGame::ELEMENT_TYPE_START_ELEMENT) {
                                                    sSound* t5 = sSound::getInstance();
                                                    static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                                }
                                            } else {
                                                mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                                                if (t4 != nDDOGame::ELEMENT_TYPE_ICE) {
                                                    sSound* t5 = sSound::getInstance();
                                                    static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                                }
                                            }
                                        } else {
                                            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                                            if (t4 != nDDOGame::ELEMENT_TYPE_ICE) {
                                                sSound* t5 = sSound::getInstance();
                                                static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                            }
                                        }
                                    }
                                } else {
                                    if (angle > -1.8849558f) {
                                        if (-0.6283186f >= angle) {
                                            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_START_ELEMENT;
                                            if (t4 != nDDOGame::ELEMENT_TYPE_START_ELEMENT) {
                                                sSound* t5 = sSound::getInstance();
                                                static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                            }
                                        } else {
                                            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                                            if (t4 != nDDOGame::ELEMENT_TYPE_ICE) {
                                                sSound* t5 = sSound::getInstance();
                                                static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                            }
                                        }
                                    } else {
                                        mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                                        if (t4 != nDDOGame::ELEMENT_TYPE_ICE) {
                                            sSound* t5 = sSound::getInstance();
                                            static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                        }
                                    }
                                }
                            }
                        } else {
                            if (angle > -3.141593f) {
                                if (-1.8849558f >= angle) {
                                    mTmpEnchantType = nDDOGame::ELEMENT_TYPE_DARK;
                                    if (t4 != nDDOGame::ELEMENT_TYPE_DARK) {
                                        sSound* t5 = sSound::getInstance();
                                        static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                    }
                                } else {
                                    if (angle > -1.8849558f) {
                                        if (-0.6283186f >= angle) {
                                            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_START_ELEMENT;
                                            if (t4 != nDDOGame::ELEMENT_TYPE_START_ELEMENT) {
                                                sSound* t5 = sSound::getInstance();
                                                static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                            }
                                        } else {
                                            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                                            if (t4 != nDDOGame::ELEMENT_TYPE_ICE) {
                                                sSound* t5 = sSound::getInstance();
                                                static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                            }
                                        }
                                    } else {
                                        mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                                        if (t4 != nDDOGame::ELEMENT_TYPE_ICE) {
                                            sSound* t5 = sSound::getInstance();
                                            static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                        }
                                    }
                                }
                            } else {
                                if (angle > -1.8849558f) {
                                    if (-0.6283186f >= angle) {
                                        mTmpEnchantType = nDDOGame::ELEMENT_TYPE_START_ELEMENT;
                                        if (t4 != nDDOGame::ELEMENT_TYPE_START_ELEMENT) {
                                            sSound* t5 = sSound::getInstance();
                                            static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                        }
                                    } else {
                                        mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                                        if (t4 != nDDOGame::ELEMENT_TYPE_ICE) {
                                            sSound* t5 = sSound::getInstance();
                                            static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                        }
                                    }
                                } else {
                                    mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                                    if (t4 != nDDOGame::ELEMENT_TYPE_ICE) {
                                        sSound* t5 = sSound::getInstance();
                                        static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                    }
                                }
                            }
                        }
                    }
                } else {
                    if (angle > -1.8849558f) {
                        if (-0.6283186f >= angle) {
                            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_START_ELEMENT;
                            if (t4 != nDDOGame::ELEMENT_TYPE_START_ELEMENT) {
                                sSound* t5 = sSound::getInstance();
                                static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                            }
                        } else {
                            if (angle > -0.6283186f) {
                                if (0.6283186f >= angle) {
                                    mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                                    if (t4 != nDDOGame::ELEMENT_TYPE_ICE) {
                                        sSound* t5 = sSound::getInstance();
                                        static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                    }
                                } else {
                                    if (angle > 0.6283186f) {
                                        if (1.8849558f >= angle) {
                                            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_THUNDER;
                                            if (t4 != nDDOGame::ELEMENT_TYPE_THUNDER) {
                                                sSound* t5 = sSound::getInstance();
                                                static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (angle > 0.6283186f) {
                                    if (1.8849558f >= angle) {
                                        mTmpEnchantType = nDDOGame::ELEMENT_TYPE_THUNDER;
                                        if (t4 != nDDOGame::ELEMENT_TYPE_THUNDER) {
                                            sSound* t5 = sSound::getInstance();
                                            static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        if (angle > -0.6283186f) {
                            if (0.6283186f >= angle) {
                                mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                                if (t4 != nDDOGame::ELEMENT_TYPE_ICE) {
                                    sSound* t5 = sSound::getInstance();
                                    static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                }
                            } else {
                                if (angle > 0.6283186f) {
                                    if (1.8849558f >= angle) {
                                        mTmpEnchantType = nDDOGame::ELEMENT_TYPE_THUNDER;
                                        if (t4 != nDDOGame::ELEMENT_TYPE_THUNDER) {
                                            sSound* t5 = sSound::getInstance();
                                            static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                        }
                                    }
                                }
                            }
                        } else {
                            if (angle > 0.6283186f) {
                                if (1.8849558f >= angle) {
                                    mTmpEnchantType = nDDOGame::ELEMENT_TYPE_THUNDER;
                                    if (t4 != nDDOGame::ELEMENT_TYPE_THUNDER) {
                                        sSound* t5 = sSound::getInstance();
                                        static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                nDDOGame::ELEMENT_TYPE t1 = mTmpEnchantType;
                if (angle > -1.8849558f) {
                    if (-0.6283186f >= angle) {
                        mTmpEnchantType = nDDOGame::ELEMENT_TYPE_START_ELEMENT;
                        if (t1 != nDDOGame::ELEMENT_TYPE_START_ELEMENT) {
                            sSound* t5 = sSound::getInstance();
                            static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                        }
                    } else {
                        if (angle > -0.6283186f) {
                            if (0.6283186f >= angle) {
                                mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                                if (t1 != nDDOGame::ELEMENT_TYPE_ICE) {
                                    sSound* t5 = sSound::getInstance();
                                    static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                }
                            } else {
                                if (angle > 0.6283186f) {
                                    if (1.8849558f >= angle) {
                                        mTmpEnchantType = nDDOGame::ELEMENT_TYPE_THUNDER;
                                        if (t1 != nDDOGame::ELEMENT_TYPE_THUNDER) {
                                            sSound* t5 = sSound::getInstance();
                                            static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                        }
                                    }
                                }
                            }
                        } else {
                            if (angle > 0.6283186f) {
                                if (1.8849558f >= angle) {
                                    mTmpEnchantType = nDDOGame::ELEMENT_TYPE_THUNDER;
                                    if (t1 != nDDOGame::ELEMENT_TYPE_THUNDER) {
                                        sSound* t5 = sSound::getInstance();
                                        static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                    }
                                }
                            }
                        }
                    }
                } else {
                    if (angle > -0.6283186f) {
                        if (0.6283186f >= angle) {
                            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                            if (t1 != nDDOGame::ELEMENT_TYPE_ICE) {
                                sSound* t5 = sSound::getInstance();
                                static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                            }
                        } else {
                            if (angle > 0.6283186f) {
                                if (1.8849558f >= angle) {
                                    mTmpEnchantType = nDDOGame::ELEMENT_TYPE_THUNDER;
                                    if (t1 != nDDOGame::ELEMENT_TYPE_THUNDER) {
                                        sSound* t5 = sSound::getInstance();
                                        static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                    }
                                }
                            }
                        }
                    } else {
                        if (angle > 0.6283186f) {
                            if (1.8849558f >= angle) {
                                mTmpEnchantType = nDDOGame::ELEMENT_TYPE_THUNDER;
                                if (t1 != nDDOGame::ELEMENT_TYPE_THUNDER) {
                                    sSound* t5 = sSound::getInstance();
                                    static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                }
                            }
                        }
                    }
                }
            }
        } else {
            nDDOGame::ELEMENT_TYPE t1 = mTmpEnchantType;
            if (angle > -1.8849558f) {
                if (-0.6283186f >= angle) {
                    mTmpEnchantType = nDDOGame::ELEMENT_TYPE_START_ELEMENT;
                    if (t1 != nDDOGame::ELEMENT_TYPE_START_ELEMENT) {
                        sSound* t5 = sSound::getInstance();
                        static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                    }
                } else {
                    if (angle > -0.6283186f) {
                        if (0.6283186f >= angle) {
                            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                            if (t1 != nDDOGame::ELEMENT_TYPE_ICE) {
                                sSound* t5 = sSound::getInstance();
                                static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                            }
                        } else {
                            if (angle > 0.6283186f) {
                                if (1.8849558f >= angle) {
                                    mTmpEnchantType = nDDOGame::ELEMENT_TYPE_THUNDER;
                                    if (t1 != nDDOGame::ELEMENT_TYPE_THUNDER) {
                                        sSound* t5 = sSound::getInstance();
                                        static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                    }
                                }
                            }
                        }
                    } else {
                        if (angle > 0.6283186f) {
                            if (1.8849558f >= angle) {
                                mTmpEnchantType = nDDOGame::ELEMENT_TYPE_THUNDER;
                                if (t1 != nDDOGame::ELEMENT_TYPE_THUNDER) {
                                    sSound* t5 = sSound::getInstance();
                                    static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                }
                            }
                        }
                    }
                }
            } else {
                if (angle > -0.6283186f) {
                    if (0.6283186f >= angle) {
                        mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                        if (t1 != nDDOGame::ELEMENT_TYPE_ICE) {
                            sSound* t5 = sSound::getInstance();
                            static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                        }
                    } else {
                        if (angle > 0.6283186f) {
                            if (1.8849558f >= angle) {
                                mTmpEnchantType = nDDOGame::ELEMENT_TYPE_THUNDER;
                                if (t1 != nDDOGame::ELEMENT_TYPE_THUNDER) {
                                    sSound* t5 = sSound::getInstance();
                                    static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                }
                            }
                        }
                    }
                } else {
                    if (angle > 0.6283186f) {
                        if (1.8849558f >= angle) {
                            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_THUNDER;
                            if (t1 != nDDOGame::ELEMENT_TYPE_THUNDER) {
                                sSound* t5 = sSound::getInstance();
                                static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                            }
                        }
                    }
                }
            }
        }
    } else {
        nDDOGame::ELEMENT_TYPE t1 = mTmpEnchantType;
        if (angle > -1.8849558f) {
            if (-0.6283186f >= angle) {
                mTmpEnchantType = nDDOGame::ELEMENT_TYPE_START_ELEMENT;
                if (t1 != nDDOGame::ELEMENT_TYPE_START_ELEMENT) {
                    sSound* t5 = sSound::getInstance();
                    static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                }
            } else {
                if (angle > -0.6283186f) {
                    if (0.6283186f >= angle) {
                        mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                        if (t1 != nDDOGame::ELEMENT_TYPE_ICE) {
                            sSound* t5 = sSound::getInstance();
                            static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                        }
                    } else {
                        if (angle > 0.6283186f) {
                            if (1.8849558f >= angle) {
                                mTmpEnchantType = nDDOGame::ELEMENT_TYPE_THUNDER;
                                if (t1 != nDDOGame::ELEMENT_TYPE_THUNDER) {
                                    sSound* t5 = sSound::getInstance();
                                    static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                                }
                            }
                        }
                    }
                } else {
                    if (angle > 0.6283186f) {
                        if (1.8849558f >= angle) {
                            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_THUNDER;
                            if (t1 != nDDOGame::ELEMENT_TYPE_THUNDER) {
                                sSound* t5 = sSound::getInstance();
                                static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                            }
                        }
                    }
                }
            }
        } else {
            if (angle > -0.6283186f) {
                if (0.6283186f >= angle) {
                    mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
                    if (t1 != nDDOGame::ELEMENT_TYPE_ICE) {
                        sSound* t5 = sSound::getInstance();
                        static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                    }
                } else {
                    if (angle > 0.6283186f) {
                        if (1.8849558f >= angle) {
                            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_THUNDER;
                            if (t1 != nDDOGame::ELEMENT_TYPE_THUNDER) {
                                sSound* t5 = sSound::getInstance();
                                static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                            }
                        }
                    }
                }
            } else {
                if (angle > 0.6283186f) {
                    if (1.8849558f >= angle) {
                        mTmpEnchantType = nDDOGame::ELEMENT_TYPE_THUNDER;
                        if (t1 != nDDOGame::ELEMENT_TYPE_THUNDER) {
                            sSound* t5 = sSound::getInstance();
                            static_cast<sSoundExt*>(t5)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 226u, static_cast<MtObject*>(mpHuman));
                        }
                    }
                }
            }
        }
    }
}

bool cpJob09::dispMedalHud(bool start_check) const {
    if (start_check) {
        if ((mpHuman->getInputPtr()->mBtnInfo.trg.touch & 1ul) != 0) {
            if (mpHuman->checkEnableMenuUIAct()) {
                if (mpHuman->getActMgrPtr() != nullptr) {
                    if (mpHuman->getActMgrPtr()->getActionNo() == 391) {
                        return false;
                    }
                }
                return true;
            }
        }
    } else {
        if (sInputManager::getInstance()->getInputMode() != 0) {
            if (0.0f >= mMedalHudDispTimeForPad) {
            } else {
                if (mpHuman->checkEnableMenuUIAct()) {
                    if (mpHuman->getActMgrPtr() != nullptr) {
                        if (mpHuman->getActMgrPtr()->getActionNo() == 391) {
                            return false;
                        }
                    }
                    return true;
                }
            }
        } else {
            if ((mpHuman->getInputPtr()->mBtnInfo.on.subWeapon & 1ul) != 0) {
                if (mpHuman->checkEnableMenuUIAct()) {
                    if (mpHuman->getActMgrPtr() != nullptr) {
                        if (mpHuman->getActMgrPtr()->getActionNo() == 391) {
                            return false;
                        }
                    }
                    return true;
                }
            }
        }
    }
    return false;
}

bool cpJob09::getMedalEquipItemInfo(cpJob09::stMedalItemInfo& info, u32 medal_index) const {
    cGUIUtility::stJobItemEquipInfo job_item_equip_info;
    if (!cGUIUtility::GetJobItemEquipInfo(job_item_equip_info, mpHuman, static_cast<nCharacterData::ARROW_EQUIP>(medal_index))) {
        return false;
    }
    u32 joutai_icon_frame = 2;
    for (u32 i = 0; i < job_item_equip_info.param->getItemParamNum(); i++) {
        rItemList::rParam* pParam = job_item_equip_info.param->getItemParam(i);
        if (pParam == nullptr) {
            continue;
        }
        switch (static_cast<s32>(pParam->getKindType())) {
        case 113: joutai_icon_frame = 1; break;
        case 114: joutai_icon_frame = 3; break;
        case 115: joutai_icon_frame = 4; break;
        case 116: joutai_icon_frame = 8; break;
        case 117: joutai_icon_frame = 9; break;
        case 118: joutai_icon_frame = 10; break;
        case 119: joutai_icon_frame = 11; break;
        case 120: joutai_icon_frame = 12; break;
        case 121: joutai_icon_frame = 5; break;
        case 122: joutai_icon_frame = 6; break;
        case 123: joutai_icon_frame = 7; break;
        }
        break;
    }
    info.param = job_item_equip_info.param;
    info.num = job_item_equip_info.num;
    info.disp_num = job_item_equip_info.dispNum;
    info.joutai_icon_frame = joutai_icon_frame;
    return true;
}

void cpJob09::requestAlchemyEffect(s32 IndexNo, s32 ElementNo) {
    if (mpEfcHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandle, 1u);
        mpEfcHandle = nullptr;
    }
    if (mpHuman != nullptr) {
        sEffectExt::EfcParam param;
        param.setParent(mpHuman, mConstJoint);
        param.setPos(mAlchemyCoreOfset);
        rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
        if (pEpv != nullptr) {
            mpEfcHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, IndexNo, ElementNo, param, mpHuman);
        }
        mFinishTimer = -1.0f;
        mFinishIndexNoOld = mFinishIndexNo;
        mFinishElementNoOld = mFinishElementNo;
        mAlchemyCoreOfsetOld = mAlchemyCoreOfset;
        mConstJointOld = mConstJoint;
        if (mAlchemyCoreStopSeOld >= 0) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(
                mpHuman->mpMotionSe->getRequest(3u), mAlchemyCoreStopSeOld, mpHuman, mpHuman, 2);
            mAlchemyCoreStopSeOld = -1;
        }
        if (mAlchemyCoreLoopSe >= 0) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(
                mpHuman->mpMotionSe->getRequest(3u), mAlchemyCoreLoopSe, mpHuman, mpHuman, 2);
        }
        mAlchemyCoreStopSeOld = mAlchemyCoreStopSe;
        mAlchemyCoreFinishSeOld = mAlchemyCoreFinishSe;
    }
}

void cpJob09::requestAlchemyFinishEffect(s32 IndexNo, s32 ElementNo) {
    if (mpHuman != nullptr) {
        sEffectExt::EfcParam param;
        param.setParent(mpHuman, mConstJointOld);
        param.setPos(mAlchemyCoreOfsetOld);
        rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
        if (pEpv != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, IndexNo, ElementNo, param, mpHuman);
        }
        mFinishIndexNoOld = -1;
        mFinishElementNoOld = -1;
        if (mAlchemyCoreFinishSeOld >= 0) {
            const MtMatrix& mat = mpHuman->mWmat;
            MtVector3 pos(
                mAlchemyCoreOfsetOld.x * mat.m[0].x + mAlchemyCoreOfsetOld.y * mat.m[1].x + mAlchemyCoreOfsetOld.z * mat.m[2].x,
                mAlchemyCoreOfsetOld.x * mat.m[0].y + mAlchemyCoreOfsetOld.y * mat.m[1].y + mAlchemyCoreOfsetOld.z * mat.m[2].y,
                mAlchemyCoreOfsetOld.x * mat.m[0].z + mAlchemyCoreOfsetOld.y * mat.m[1].z + mAlchemyCoreOfsetOld.z * mat.m[2].z);
            pos += MtVector3(mpHuman->getWorldMatrix(mConstJointOld).m[3]);
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(
                mpHuman->mpMotionSe->getRequest(3u), mAlchemyCoreFinishSeOld, mpHuman, pos);
            mAlchemyCoreFinishSeOld = -1;
        }
    }
}

void cpJob09::updateAlchemyCoreEfcHandle() {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpEfcHandle == nullptr) {
        if (mpHuman->getSequenceCtrlPtr()->checkSequence(10, 2, MOT_BASE)) {
            requestAlchemyEffect(mAlchemyCoreIndexNo, mAlchemyCoreElementNo);
        }
    } else {
        bool do_finish = false;
        bool call_finish = false;
        u32 motion_no = mpHuman->getMotionNo(0);
        if ((motion_no & 0x400) == 0 && (motion_no & 0x300) != 0x300) {
            mFinishTimer = -1.0f;
            do_finish = true;
            call_finish = true;
        } else {
            if (mpHuman->getSequenceCtrlPtr()->checkSequence(11, 2, MOT_BASE)) {
                u16 work = mpHuman->getSequenceWork(2, 11, MOT_BASE);
                do_finish = true;
                call_finish = work == 1;
            } else if (!mpHuman->getSequenceCtrlPtr()->checkSequence(10, 2, MOT_BASE) && mFinishTimer <= 0.0f) {
                mFinishTimer = 30.0f;
            }
            if (mFinishTimer > 0.0f) {
                mFinishTimer -= mpHuman->getDeltaTime();
                if (mFinishTimer <= 0.0f) {
                    mFinishTimer = -1.0f;
                    do_finish = true;
                    call_finish = true;
                }
            }
        }
        if (do_finish) {
            finishAlchemyCoreEffec(call_finish);
        }
    }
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

void cpJob09::finishAlchemyCoreEffec(bool call_finish) {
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

void cpJob09::setAlchemyCoreSe(s32 index, s32 finish_index, s32 stop_index, bool old_set) {
    mAlchemyCoreLoopSe = index;
    mAlchemyCoreStopSe = stop_index;
    mAlchemyCoreFinishSe = finish_index;
    if (old_set) {
        if (mAlchemyCoreStopSeOld >= 0) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), mAlchemyCoreStopSeOld, mpHuman, mpHuman, 2);
            mAlchemyCoreStopSeOld = -1;
        }
        mAlchemyCoreStopSeOld = stop_index;
        mAlchemyCoreFinishSeOld = finish_index;
    }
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

bool cpJob09::checkIsEndGoldBody(bool pad_check) {
    if (mpHuman != nullptr) {
        if (mpHuman->isMaster()) {
            if (pad_check) {
                if (mpHuman->checkEnableMenuUIAct() && ((mpHuman->getInputPtr()->mBtnInfo.trg.jump & 1ul) != 0)) {
                    return true;
                }
            }
            if (mpHuman->getContextPlayerInfo() != nullptr) {
                if (0.0f >= mpHuman->getContextPlayerInfo()->mBaseInfo.mStamina_pri) {
                    return true;
                }
            }
        }
        return false;
    } else {
        return true;
    }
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

bool cpJob09::checkCndEnableGoldBody(bool no_check_seq) {
    if (mpHuman != nullptr && mpHuman->isCanCustomCancelAction()) {
        if (mpHuman->getActMgrPtr()->getActionNo() != nHuman::ACT_JOB09_CUSTOM08_END && !mpHuman->isObjStatus(0x200)) {
            nHuman::CUSTOM_SKILL_ENUM customSkillID = cHumanActId::getCustomSkillId(nHuman::ACT_JOB09_CUSTOM08, mpHuman->getJob());
            nHuman::HM_SKILL_LV skillLv = mpHuman->getCustomSkillLv(customSkillID);
            if (skillLv >= nHuman::HM_SKILL_LV_06) {
                return true;
            }
            if (no_check_seq) {
                return false;
            }
            if (!mpHuman->isObjStatus(0x1000008)) {
                return true;
            }
        }
    }
    return false;
}

__attribute__((weak)) void cpJob09::callBackDamageGoldBody(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpJob09::callBackDamageGoldBody")
    /* stub */
}

void cpJob09::addShl(uShlBase* pShl, cpJob09::JOB09_SHL_TYPE type) {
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

void cpJob09::updateAlchemyEvaluationSubWriteData(MtTypedArray<cpJob09::cAlchemyEvaluationData>& list, const uShlAlchemy& shl) {
    uDDOModel* pStickModel = shl.mStickObjCtrl.mpStickModel;
    if (pStickModel == nullptr || !pStickModel->isCharacter()) {
        return;
    }
    const cShlParamAlchemy* pParam = shl.getShlParam();
    if (pParam == nullptr) {
        return;
    }
    f32 hate = pParam->mAlchemyEvaRate * shl.mAlchemyValue + pParam->mAlchemyEvaMin;
    u32 length = list.length();
    uCharacter* pStickChar = static_cast<uCharacter*>(pStickModel);
    for (u32 i = 0; i < length; i++) {
        cpJob09::cAlchemyEvaluationData* pData = static_cast<cpJob09::cAlchemyEvaluationData*>(list.MtArray::operator[](i));
        if (pData != nullptr && pData->mpTarget == pStickChar) {
            pData->mEvaluation += hate;
            pData->mShlCount += 1.0f;
            return;
        }
    }
    cpJob09::cAlchemyEvaluationData* pNewData = new (16) cpJob09::cAlchemyEvaluationData();
    if (pNewData != nullptr) {
        pNewData->mpTarget = pStickChar;
        pNewData->mEvaluation = hate;
        pNewData->mShlCount = 1.0f;
        mArrAlchemyEvaluationData.add(pNewData);
    }
}

void cpJob09::requestStateBurst(uShlAlchemy* pShl, const MtVector3& hit_pos) {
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
    u32 v0_4 = mShlArray.mLength;
    if (v0_4 != 0) {
        MtObject* * v0_2 = mShlArray.mpArray;
        for (unsigned int i0_3 = 0;;) {
            uShlAlchemy* pTmp = static_cast<uShlAlchemy*>(v0_2[i0_3]);
            if (pTmp != nullptr) {
                if (pTmp->mStateBurst) {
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
            uShlAlchemy* pTmp = static_cast<uShlAlchemy*>(v3_2[i3_3]);
            if (pTmp != nullptr) {
                if (pTmp->mStateBurst) {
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
    for (u32 i = 0; i < mShlArray.length(); i++) {
        uShlAlchemy* pTmp = mShlArray.at(i);
        if (pTmp != nullptr) {
            pTmp->setStateBurst(false);
        }
    }
    for (u32 i = 0; i < mCS03ShlArray.length(); i++) {
        uShlAlchemy* pTmp = mCS03ShlArray.at(i);
        if (pTmp != nullptr) {
            pTmp->setStateBurst(false);
        }
    }
}

void cpJob09::requestStickInEffect(bool is_climb) {
    uShlAlchemy* pShl = nullptr;
    for (u32 i = 0; i < mShlArray.length(); i++) {
        uShlAlchemy* pTmp = mShlArray.at(i);
        if (pTmp != nullptr) {
            if (pTmp->getStateBurst()) {
                pShl = pTmp;
            }
        }
    }
    for (u32 i = 0; i < mCS03ShlArray.length(); i++) {
        uShlAlchemy* pTmp = mCS03ShlArray.at(i);
        if (pTmp != nullptr) {
            if (pTmp->getStateBurst()) {
                pShl = pTmp;
            }
        }
    }
    if (pShl == nullptr) {
        return;
    }
    uDDOModel* pModel = pShl->mStickObjCtrl.mpStickModel;
    if (pModel == nullptr) {
        return;
    }
    if (mpEfcHandleCS09 != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleCS09, 1u);
        mpEfcHandleCS09 = nullptr;
    }
    s32 joint = pShl->mStickObjCtrl.mJoint0;
    if (pModel->isEnemy()) {
        uEnemy* pEnemy = static_cast<uEnemy*>(pModel);
        nEnemy::ENEMY_BODY_SIZE size = pEnemy->getBodySize();
        if (size == nEnemy::SIZE_SMALL) {
            joint = -1;
        }
    }
    sEffectExt::EfcParam param;
    u32 index_no = 0;
    u32 ele_no = 2;
    u32 ele_no_param = is_climb ? 1 : 0;
    rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(
        static_cast<cpEffectProvider::EPV_TYPE>(mpHuman->getCustomEffectEpvIndex(nHuman::CUSTOM_SKILL_ID_09)));
    if (pEpv == nullptr) {
        return;
    }
    rEffectProvider::INFO_EFFECT* pEfcInfo = pEpv->getEffectInfo();
    rEffectProvider::EffectIndex* pEfcIndex = pEfcInfo->getEffectIndex(index_no);
    if (pEfcIndex == nullptr) {
        return;
    }
    u32 elementNo = ele_no_param;
    if (elementNo < pEfcIndex->getEffectElementNum()) {
        rEffectProvider::EffectElement* pEfcElement = pEfcIndex->getEffectElement(elementNo);
        if (pEfcElement != nullptr) {
            rEffectProvider::EffectParam* pEfcParam = pEfcElement->getEffectParam();
            param.setParent(pModel, joint);
            s32 jnt = nHuman::JOINT_LEFT_CONST;
            MtVector3 offset = pEfcParam->getPosition();
            MtVector3 offang = pEfcParam->getDirection() * 0.0174532942f;
            MtMatrix mat = mpHuman->getWorldMatrix(jnt);
            MtVector3 tmp = offset.transformNormal(mat);
            param.setLocalPos(pModel, joint, mat.pos() + tmp);
            MtVector3 off_set = param.mPosition;
            off_set.x *= nDDOMath::Sq(1.0f / pModel->mScale.x);
            off_set.y *= nDDOMath::Sq(1.0f / pModel->mScale.x);
            off_set.z *= nDDOMath::Sq(1.0f / pModel->mScale.x);
            param.setPos(off_set);
            MtMatrix offset_mat;
            offset_mat.setRotateZXY(offang);
            mat = offset_mat * mat;
            MtMatrix final_mat;
            final_mat = mat * pModel->getWorldMatrix(joint).inverseFast();
            MtVector3 vec = final_mat.eulerAngleZXY();
            vec.x *= 57.2957764f;
            vec.y *= 57.2957764f;
            vec.z *= 57.2957764f;
            param.setAngle(vec);
            mpEfcHandleCS09 = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, index_no, ele_no, param, mpHuman);
        }
    }
}

__attribute__((weak)) void cpJob09::finishStickInEffect(bool set_finish_effect, bool is_climb) {
    DDON_STUB("cpJob09::finishStickInEffect")
    /* stub */
}

uShlAlchemy* cpJob09::getBurstShl() const {
    u32 v0_1 = mShlArray.mLength;
    MtObject* v5_0;
    if (v0_1 != 0) {
        MtObject* * v0_2 = mShlArray.mpArray;
        for (unsigned int i0_3 = 0;;) {
            uShlAlchemy* pTmp = static_cast<uShlAlchemy*>(v0_2[i0_3]);
            if (pTmp != nullptr) {
                if (pTmp->mStateBurst) {
                    v5_0 = pTmp;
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
            uShlAlchemy* pTmp = static_cast<uShlAlchemy*>(v3_1[i3_2]);
            if (pTmp != nullptr) {
                if (pTmp->mStateBurst) {
                    v5_0 = pTmp;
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

uShlAlchemy* cpJob09::getPawnTargetBurstShl(const cGeneralPoint* pTarget) const {
    if (pTarget == nullptr) {
        return nullptr;
    }
    const uBaseModel* pModel = pTarget->getDDOModelOwner();
    if (pModel == nullptr) {
        return nullptr;
    }
    return getPawnTargetBurstShl(pModel);
}

uShlAlchemy* cpJob09::getPawnTargetBurstShl(const uBaseModel* pTarget) const {
    MtObject* v5_0;
    if (pTarget == nullptr) {
        v5_0 = nullptr;
    } else {
        u32 v0_3 = mShlArray.mLength;
        if (v0_3 != 0) {
            MtObject* * v0_2 = mShlArray.mpArray;
            for (unsigned int i0_1 = 0;;) {
                uShlAlchemy* pTmp = static_cast<uShlAlchemy*>(v0_2[i0_1]);
                if (pTmp != nullptr) {
                    if (pTmp->mAlchemyValue >= 1001.0f) {
                        if (pTarget == pTmp->mStickObjCtrl.mpStickModel) {
                            v5_0 = pTmp;
                            return static_cast<uShlAlchemy*>(v5_0);
                        }
                    }
                }
                if ((i0_1 + 1u) < v0_3) {
                    i0_1 = i0_1 + 1u;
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
                uShlAlchemy* pTmp = static_cast<uShlAlchemy*>(v3_1[i3_2]);
                if (pTmp != nullptr) {
                    if (pTmp->mAlchemyValue >= 1001.0f) {
                        if (pTarget == pTmp->mStickObjCtrl.mpStickModel) {
                            v5_0 = pTmp;
                            break;
                        }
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
    }
    return static_cast<uShlAlchemy*>(v5_0);
}

void cpJob09::requestStickInEffectSe(u32 se_no) {
    if (mpEfcHandleCS09 != nullptr) {
        MtTypedArray<uEffectExt> effectArray;
        static_cast<sEffectExt*>(sEffect::getInstance())->getEffect(mpEfcHandleCS09, &effectArray);
        if (effectArray.length() != 0u && effectArray[0u] != nullptr) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(2u), se_no, mpHuman, effectArray[0u], -1);
        }
    }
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

void cpJob09::updateGraze() {
    updateGrazeEntry();
    updateGrazeTimer();
    if (isGraze()) {
        mpHuman->requestOutline(31);
    }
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

void cpJob09::callBackDamageGraze(cHitInfoAfter* pHitInfo) {
    if (!canGraze(pHitInfo)) {
        return;
    }
    if (isGrazeEntry()) {
        startGraze();
        alignas(cpShlShotCtrl::cShlShotReqInfo) unsigned char t1[sizeof(cpShlShotCtrl::cShlShotReqInfo)];
        // workaround
        cpShlShotCtrl::cShlShotReqInfo& info = *new (t1) cpShlShotCtrl::cShlShotReqInfo;
            info.mShotGroup = 17;
        info.mShotIndex = 0;
        info.mPos = mpHuman->getWorldPos();
        mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
    
        rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
        sEffectExt::EfcParam param;
        rEffectProvider::EffectParam* pProParam = pEpv->getEffectInfo()->getEffectParam(5, 7);
        if (pProParam != nullptr) {
            param.setParent(mpHuman, pProParam->getJointNo());
        }
        static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 5, 7, param, mpHuman);
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 111u, mpHuman, mpHuman, -1);
        static_cast<sCameraExt*>(sCamera::getInstance())->setQuakePos(77u, 6ul, pHitInfo->mLocalInfo.getHitPos());
    } else {
        rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
        sEffectExt::EfcParam param;
        param.setPos(pHitInfo->mLocalInfo.getHitPos());
        static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 5, 8, param, mpHuman);
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(
            mpHuman->mpMotionSe->getRequest(3u), 112u, mpHuman, pHitInfo->mLocalInfo.getHitPos());
    }
}

nHuman::HM_SKILL_LV cpJob09::getFrightBoardLevel() const {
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
    addAlchemyValue(pHitInfo);
    storeCS03Target(pHitInfo);
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->uDDOModel::mIsPlayer) {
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

cEfcHandle* cpJob09::requestAreaEffect(u32 time, uDDOModel* pRequestUnit) {
    cEfcHandle* pEfcHandle = nullptr;
    if (mpHuman != nullptr) {
        sEffectExt::EfcParam param;
        param.setPos(pRequestUnit->getWorldPos());
        rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(1));
        if (pEpv != nullptr) {
            pEfcHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 8, 0, param, pRequestUnit);
            static_cast<sEffectExt*>(sEffect::getInstance())->epvSetTimer(pEfcHandle, time);
        }
    }
    return pEfcHandle;
}

void cpJob09::callbackCSChange() {
    for (u32 i = 0; i < mCS03ShlArray.length(); i++) {
        uShlAlchemyCS03* pTmp = static_cast<uShlAlchemyCS03*>(mCS03ShlArray.getBuffer()[i]);
        if (pTmp != nullptr) {
            changeCs03ToNml(*pTmp);
        }
    }
}

void cpJob09::callbackWarpInStage() {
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

f32 cpJob09::getSearchDistanceSq(const MtVector3& base_pos, const MtVector3& pos1, const MtVector3& pos2, const bool usePos2) {
    if (!usePos2) {
        return (base_pos - pos1).lengthSq();
    }
    MtVector3 HitCenterPos;
    MtVector3 n = (pos1 - pos2).normalizeFast();
    MtVector3 Dir = base_pos - pos1;
    f32 ip = n.innerProduct(Dir);
    if (ip >= 0.0f && (pos2 - pos1).length() > ip) {
        HitCenterPos = pos1 + n * ip;
    } else if (ip < 0.0f) {
        HitCenterPos = pos1;
    } else {
        HitCenterPos = pos2;
    }
    return (base_pos - HitCenterPos).lengthSq();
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

MtObject* cpJob09::MyDTI::newInstance() const {
    return new (16u) cpJob09;
}

const MtDTI& cpJob09::cAlchemyEvaluationData::getDTI() const {
    return cpJob09::cAlchemyEvaluationData::DTI;
}

MtObject* cpJob09::cAlchemyEvaluationData::MyDTI::newInstance() const {
    return new (16u) cpJob09::cAlchemyEvaluationData;
}

const MtDTI& cpJob09::cJob09ShlInfo::getDTI() const {
    return cpJob09::cJob09ShlInfo::DTI;
}

MtObject* cpJob09::cJob09ShlInfo::MyDTI::newInstance() const {
    return new (16u) cpJob09::cJob09ShlInfo;
}

inline cpJob09::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob09::MyDTI cpJob09::DTI("cpJob09", &::cpJobBase::DTI, 544ul, 0u, 0u);

inline cpJob09::cJob09ShlInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob09::cJob09ShlInfo::MyDTI cpJob09::cJob09ShlInfo::DTI("cpJob09::cJob09ShlInfo", &::MtObject::DTI, 24ul, 0u, 0u);

inline cpJob09::cAlchemyEvaluationData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob09::cAlchemyEvaluationData::MyDTI cpJob09::cAlchemyEvaluationData::DTI("cpJob09::cAlchemyEvaluationData", &::MtObject::DTI, 24ul, 0u, 0u);

template MtTypedArray<cpJob09::cAlchemyEvaluationData>::~MtTypedArray();

template MtTypedArray<cpJob09::cJob09ShlInfo>::~MtTypedArray();

template MtTypedArray<uEffectExt>::~MtTypedArray();

template MtTypedArray<uShlAlchemy>::~MtTypedArray();

template MtTypedArray<uShlAlchemyCS03>::~MtTypedArray();

