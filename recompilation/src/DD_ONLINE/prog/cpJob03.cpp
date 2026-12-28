// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "cpJob03.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "cBlowShrinkDmInfo.h"
#include "cCameraGameTps.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cEfcHandle.h"
#include "cEquipData.h"
#include "cHitInfoAfter.h"
#include "cHumanActBow.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpEquip.h"
#include "cpInput.h"
#include "cpJobBase.h"
#include "cpKeepAtkAdjust.h"
#include "cpKeyCommand.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpSequenceCtrl.h"
#include "cpVibration.h"
#include "nCharacterData.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nKeyCommand.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "rEffectProvider.h"
#include "../../XFramework/rModel.h"
#include "../../XFramework/rMotionList.h"
#include "../../XFramework/rSoundRequest.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sInputManager.h"
#include "sItemManager.h"
#include "sPlayerManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "uAimCheck.h"
#include "../../XFramework/uBaseModel.h"
#include "uCameraGame.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uJobEquip.h"
#include "../../XFramework/uModel.h"
#include "uShlArrow.h"
#include "uShlBase.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nKeyCommand::stKeyCommand Job03BaseActCommand[12] = {
    {8200, 4294967295, 27, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8200, 4294967295, 28, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8194, 4294967295, 4, 2, 0, 1, 0, 1, 2, 2, 0, 0, 255, false},
    {8195, 4294967295, 5, 2, 0, 1, 0, 1, 2, 2, 0, 0, 255, false},
    {8194, 4294967295, 4, 2, 0, 2, 0, 1, 2, 2, 0, 0, 255, false},
    {8195, 4294967295, 5, 2, 0, 2, 0, 1, 2, 2, 0, 0, 255, false},
    {8202, 4294967295, 2, 1, 0, 1, 0, 1, 2, 1, 74, 0, 255, false},
    {8203, 4294967295, 2, 1, 0, 2, 0, 1, 2, 1, 74, 0, 255, false},
    {8196, 4294967295, 1, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8198, 4294967295, 1, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8204, 4294967295, 1, 1, 0, 32, 0, 1, 2, 1, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job03CustomSkillCommand[11] = {
    {4102, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 7, false},
    {4104, 4294967295, 3, 1, 0, 1, 0, 7, 8, 0, 0, 0, 9, false},
    {4109, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 73, 0, 13, false},
    {0, 4112, 33, 1, 0, 1, 0, 9, 10, 0, 0, 0, 14, false},
    {0, 4114, 33, 1, 0, 1, 0, 9, 10, 0, 0, 0, 14, false},
    {0, 4115, 33, 1, 0, 1, 0, 9, 10, 0, 0, 0, 14, false},
    {0, 4117, 33, 1, 0, 1, 0, 9, 10, 0, 0, 0, 14, false},
    {38, 4123, 33, 1, 0, 32, 0, 9, 10, 0, 0, 0, 14, false},
    {4112, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 73, 0, 14, false},
    {4123, 4294967295, 3, 1, 0, 32, 0, 5, 6, 0, 73, 0, 14, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommandForFunction Job03FuncCommandTbl[1] = {
    {-1, 0, 0, static_cast<nKeyCommand::KEY_CMD_FUNC_SP>(4294967295), 255},
};

inline cpJob03::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob03::MyDTI cpJob03::DTI("cpJob03", &::cpJobBase::DTI, 832ul, 0u, 0u);

inline cpJob03::uLineCtrlUnit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob03::uLineCtrlUnit::MyDTI cpJob03::uLineCtrlUnit::DTI("cpJob03::uLineCtrlUnit", &::uDDOModel::DTI, 9504ul, 0u, 0u);

MtObject* cpJob03::MyDTI::newInstance() const {
    return new (16u) cpJob03;
}

void* cpJob03::operator new(size_t sz, u32 align) {
    return cpJob03::getAllocator()->memAlloc(sz, align, cpJob03::DTI.getID());
}

MtObject* cpJob03::uLineCtrlUnit::MyDTI::newInstance() const {
    return new (16u) cpJob03::uLineCtrlUnit;
}

cpJob03::cpJob03() {
    mJustReloadTime = 0.0f;
    mActiveReloadTime = 0.0f;
    mActiveReloadLast = 0.0f;
    mReloadTime = 0.0f;
    mReloadTimeMax = 0.0f;
    mShotArrowType = 0;
    mReloadType = RELOAD_TYPE_NONE;
    mArrowEquipType = 0;
    mArrowType = 0;
    mArrowNum_Gi = 0;
    mArrowNumMax_Gi = 0;
    mpArrowMod = nullptr;
    mRangeMax = 0.0f;
    mRangeNow = 0.0f;
    mRangeMin = 0.0f;
    mRangeDefault = 0.0f;
    mRangeSpeed = 0.0f;
    mRangePawn = 1000.0f;
    mShotUpVecXZ = MtVector3::Zero;
    mCs05EffRate = 1.0f;
    mIsArrowNoneEff = false;
    mIsReloadCheck = false;
    mIsReloadEnd = false;
    mIsJustShot = false;
    mIsMoveSpline = false;
    mIsLandHit = false;
    mIsCs05Eff = false;
    mIsHitFallHit = false;
    mMoveSplineWait = false;
    mpEfcBakuretsu = nullptr;
    mpAimCheck = nullptr;
    mpShlCommonSe = nullptr;
    memset(&mpCstmSkillShlSeList, 0, sizeof(mpCstmSkillShlSeList));
    mpCs05EfcUnit = nullptr;
    mpLandHitEfcUnit = nullptr;
    mpLandEfcUnit = nullptr;
    mBlurreAcc = 0.0f;
    mBlurreRad = 0.0f;
    mCriticalFar = 0.0f;
    mAccurate = 0.0f;
    mTargetLength = 0.0f;
    mCriticalNear = 0.0f;
    mShotUpTopPos = MtVector3::Zero;
    mShotUpUnderPos = MtVector3::Zero;
    mShotUpBasePos = MtVector3::Zero;
    mShotUpTargetPos = MtVector3::Zero;
    mShotUpShotPos = MtVector3::Zero;
    mShotUpVecXZ = MtVector3::AxisZ;
    mReserveCustomSkill = cPlActWpnBow::SKILL_TYPE_NONE;
    mIsUpShotCalcEnd = false;
    mCS14BowStance = false;
    clearCS14RendaInfo();
    mCS14BeforeChargeLv = 0xffffffffu;
    mChangeReason = REASON_NONE;
}

void cpJob03::clearCS14RendaInfo() {
    mCS14StartRenda = false;
    mCS14StartTurn = false;
    mCS14RendaLv = 0;
    mCS14RendaCount = 0;
    mCS14RendaRemainTime = 0.0f;
}

cpJob03::~cpJob03() {
    if (mpLandEfcUnit != nullptr) {
        sUnit::getInstance()->remove(static_cast<cUnit*>(mpLandEfcUnit));
        if (mpLandEfcUnit != nullptr) {
            delete mpLandEfcUnit;
            mpLandEfcUnit = nullptr;
        }
    }
    if (mpLandHitEfcUnit != nullptr) {
        sUnit::getInstance()->remove(static_cast<cUnit*>(mpLandHitEfcUnit));
        if (mpLandHitEfcUnit != nullptr) {
            delete mpLandHitEfcUnit;
            mpLandHitEfcUnit = nullptr;
        }
    }
    if (mpCs05EfcUnit != nullptr) {
        sUnit::getInstance()->remove(static_cast<cUnit*>(mpCs05EfcUnit));
        if (mpCs05EfcUnit != nullptr) {
            delete mpCs05EfcUnit;
            mpCs05EfcUnit = nullptr;
        }
    }
    if (mpCstmSkillShlSeList.elems[0] != nullptr) {
        mpCstmSkillShlSeList.elems[0]->cResource::release();
        mpCstmSkillShlSeList.elems[0] = nullptr;
    }
    if (mpCstmSkillShlSeList.elems[1] != nullptr) {
        mpCstmSkillShlSeList.elems[1]->cResource::release();
        mpCstmSkillShlSeList.elems[1] = nullptr;
    }
    if (mpCstmSkillShlSeList.elems[2] != nullptr) {
        mpCstmSkillShlSeList.elems[2]->cResource::release();
        mpCstmSkillShlSeList.elems[2] = nullptr;
    }
    if (mpCstmSkillShlSeList.elems[3] != nullptr) {
        mpCstmSkillShlSeList.elems[3]->cResource::release();
        mpCstmSkillShlSeList.elems[3] = nullptr;
    }
    if (mpShlCommonSe != nullptr) {
        mpShlCommonSe->release();
        mpShlCommonSe = nullptr;
    }
}

void cpJob03::updatePtr() {
    this->cpJobBase::updatePtr();
    if (mpLandEfcUnit != nullptr) {
        if (!mpLandEfcUnit->isEnable()) {
            mpLandEfcUnit = nullptr;
        }
    }
    if (mpLandHitEfcUnit != nullptr) {
        if (!mpLandHitEfcUnit->isEnable()) {
            mpLandHitEfcUnit = nullptr;
        }
    }
    if (mpCs05EfcUnit != nullptr) {
        if (!mpCs05EfcUnit->isEnable()) {
            mpCs05EfcUnit = nullptr;
        }
    }
    if (mpAimCheck != nullptr) {
        if (!mpAimCheck->isEnable()) {
            mpAimCheck = nullptr;
        }
    }
    if (mpArrowMod != nullptr) {
        if (!mpArrowMod->isEnable()) {
            mpArrowMod = nullptr;
        }
    }
}

void cpJob03::updateEfcHandle() {
    uLineCtrlUnit* t1 = mpLandEfcUnit;
    cEfcHandle** t2;
    
    if (t1 != nullptr) {
        t2 = reinterpret_cast<cEfcHandle**>(reinterpret_cast<char*>(t1) + 0x2510);
        if (*t2 != nullptr &&
            static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(*t2)) {
            *reinterpret_cast<void**>(reinterpret_cast<char*>(*t2) + 0x60) = nullptr;
            *t2 = nullptr;
        }
    }
    
    t1 = mpLandHitEfcUnit;
    if (t1 != nullptr) {
        t2 = reinterpret_cast<cEfcHandle**>(reinterpret_cast<char*>(t1) + 0x2510);
        if (*t2 != nullptr &&
            static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(*t2)) {
            *reinterpret_cast<void**>(reinterpret_cast<char*>(*t2) + 0x60) = nullptr;
            *t2 = nullptr;
        }
    }
    
    t1 = mpCs05EfcUnit;
    if (t1 != nullptr) {
        t2 = reinterpret_cast<cEfcHandle**>(reinterpret_cast<char*>(t1) + 0x2510);
        if (*t2 != nullptr &&
            static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(*t2)) {
            *reinterpret_cast<void**>(reinterpret_cast<char*>(*t2) + 0x60) = nullptr;
            *t2 = nullptr;
        }
    }
    
    if (mpEfcBakuretsu != nullptr &&
        static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcBakuretsu)) {
        *reinterpret_cast<void**>(reinterpret_cast<char*>(mpEfcBakuretsu) + 0x60) = nullptr;
        mpEfcBakuretsu = nullptr;
    }
}

void cpJob03::kill() {
    if (mpCstmSkillShlSeList.elems[0] != nullptr) {
        mpCstmSkillShlSeList.elems[0]->cResource::release();
        mpCstmSkillShlSeList.elems[0] = nullptr;
    }
    if (mpCstmSkillShlSeList.elems[1] != nullptr) {
        mpCstmSkillShlSeList.elems[1]->cResource::release();
        mpCstmSkillShlSeList.elems[1] = nullptr;
    }
    if (mpCstmSkillShlSeList.elems[2] != nullptr) {
        mpCstmSkillShlSeList.elems[2]->cResource::release();
        mpCstmSkillShlSeList.elems[2] = nullptr;
    }
    if (mpCstmSkillShlSeList.elems[3] != nullptr) {
        mpCstmSkillShlSeList.elems[3]->cResource::release();
        mpCstmSkillShlSeList.elems[3] = nullptr;
    }
    if (mpShlCommonSe != nullptr) {
        mpShlCommonSe->release();
        mpShlCommonSe = nullptr;
    }
    if (mpArrowMod != nullptr) {
        mpArrowMod->kill();
        mpArrowMod = nullptr;
    }
    if (mpLandEfcUnit != nullptr) {
        mpLandEfcUnit->kill();
    }
    if (mpLandHitEfcUnit != nullptr) {
        mpLandHitEfcUnit->kill();
    }
    if (mpCs05EfcUnit != nullptr) {
        mpCs05EfcUnit->kill();
    }
    if (mpEfcBakuretsu != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcBakuretsu, 4u);
        mpEfcBakuretsu = nullptr;
    }
    if (mpHuman != nullptr) {
        sSound* t0 = sSound::getInstance();
        static_cast<sSoundExt*>(t0)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 111u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpArrowMod), -1);
        return;
    }
}

void cpJob03::setup() {
    this->cpJobBase::setup();
}

void cpJob03::reset() {
    this->cpJobBase::reset();
    if (mpArrowMod != nullptr) {
        sUnit::getInstance()->remove(static_cast<cUnit*>(mpArrowMod));
        if (mpArrowMod != nullptr) {
            delete mpArrowMod;
            mpArrowMod = nullptr;
        }
    }
    if (mpLandEfcUnit != nullptr) {
        mpLandEfcUnit->kill();
        mpLandEfcUnit = nullptr;
    }
    if (mpLandHitEfcUnit != nullptr) {
        mpLandHitEfcUnit->kill();
        mpLandHitEfcUnit = nullptr;
    }
    if (mpCs05EfcUnit != nullptr) {
        mpCs05EfcUnit->kill();
        mpCs05EfcUnit = nullptr;
    }
    if (mpShlCommonSe == nullptr) {
        return;
    }
    mpShlCommonSe->release();
    mpShlCommonSe = nullptr;
}

void cpJob03::before() {
    this->cpJobBase::before();
    reloadMove();
    mChangeReason = REASON_NONE;
    if (!sPlayerManager::getInstance()->isItemSeal(mpHuman)) {
        return;
    }
    mArrowEquipType = 0;
    mChangeReason = REASON_RESET;
}

void cpJob03::reloadMove() {
    if (!mpHuman->isMaster() || !mIsReloadCheck) {
        return;
    }
    if (mReloadType == RELOAD_TYPE_NONE) {
        bool padReload = false;
        if (sInputManager::getInstance()->getInputMode() == 0) {
            padReload = mpHuman->getInputPtr()->mBtnInfo.trg.touch;
        }
        if (mpHuman->checkEnableMenuUIAct() && (mpHuman->getInputPtr()->mBtnInfo.trg.special0 || mpHuman->getInputPtr()->mBtnInfo.trg.special1 || padReload)) {
            if (isActiveReloadTime()) {
                if (mpHuman->isMyPlayer()) {
                    nDDOUtility::requestOnTutorialFlg(60);
                }
                s32 level, dummy;
                if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0031, level, dummy, 0)) {
                    mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_JOB, 9, level, false);
                }
                rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
                sEffectExt::EfcParam param;
                param.setParent(mpHuman, -1);
                static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 4, 2, param, mpHuman);
                if (isJustReloadTime()) {
                    mReloadType = RELOAD_TYPE_JUST;
                    setIsJustShot(true);
                    mpHuman->requestOutline(sEffectExt::OUTLINE_CS_JUSTRELOAD);
                    if (mpHuman->isMyPlayer()) {
                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), 101, mpHuman, mpHuman, -1);
                    }
                } else {
                    mReloadType = RELOAD_TYPE_ACTIVE;
                    uWeapon* pWpn = mpHuman->mpEquip->getWeapon(cpEquip::WEAPON_MAIN);
                    if (pWpn != nullptr) {
                        pWpn->requestOutline(sEffectExt::OUTLINE_CS_JUSTRELOAD);
                    }
                    pWpn = mpHuman->mpEquip->getWeapon(cpEquip::WEAPON_MAIN2);
                    if (pWpn != nullptr) {
                        pWpn->requestOutline(sEffectExt::OUTLINE_CS_JUSTRELOAD);
                    }
                    if (mpHuman->isMyPlayer()) {
                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), 100, mpHuman, mpHuman, -1);
                    }
                }
            } else {
                mReloadType = RELOAD_TYPE_FAILED;
                mReloadTimeMax += mpHuman->getJobAdjustParam(10);
                if (mpHuman->isMyPlayer()) {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), 102, mpHuman, mpHuman, -1);
                }
            }
        }
    }
    mReloadTime += mpHuman->getDeltaTime();
    switch (mReloadType) {
    case RELOAD_TYPE_NONE:
    case RELOAD_TYPE_FAILED:
        if (mReloadTime >= mReloadTimeMax) {
            mIsReloadEnd = true;
        }
        break;
    case RELOAD_TYPE_NORMAL:
    case RELOAD_TYPE_ACTIVE:
    case RELOAD_TYPE_JUST:
        mIsReloadEnd = true;
        break;
    }
    if (mIsReloadEnd) {
        reloadEnd();
    }
}

void cpJob03::callbackUpdateAfter() {
    if (sArea::getInstance() != nullptr && static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
        uDDOModel* pBow = mpHuman->mpEquip->getWeapon(cpEquip::WEAPON_MAIN);
        if (pBow != nullptr && pBow->isEnable()) {
            uModel::Motion* pMot = mpHuman->getMotion(MOT_BLEND1);
            u32 motNo = pMot->getMotionNo();
            if (motNo != 0xFFFF) {
                u32 bank = motNo & 0xFF00;
                if (bank == 0x400) {
                    pBow->setDDOMotion(motNo & 0xFF, false, 0, -1.0f, 0.0f, 1.0f);
                    pBow->setMotionSpeed(MOT_BASE, pMot->getSpeed());
                    pBow->setMotionFrame(MOT_BASE, pMot->getFrame());
                }
            } else {
                bool mot_set = false;
                uModel::Motion* pTmpMot = mpHuman->getMotion(MOT_BASE);
                u32 tmpMotNo = pTmpMot->getMotionNo();
                if (tmpMotNo != 0xFFFF) {
                    u32 bank = tmpMotNo & 0xFF00;
                    if (bank == 0x400) {
                        pBow->setDDOMotion(tmpMotNo & 0xFF, false, 0, -1.0f, 0.0f, 1.0f);
                        pBow->setMotionSpeed(MOT_BASE, pTmpMot->getSpeed());
                        pBow->setMotionFrame(MOT_BASE, pTmpMot->getFrame());
                        mot_set = true;
                    }
                }
                if (!mot_set) {
                    pBow->setDDOMotion(0xFFFF, false, 0, -1.0f, 0.0f, 1.0f);
                }
            }
            if (pBow->getMotionList(0) == nullptr) {
                cResource* pRes = sArchiveManager::getInstance()->createRes("job03", "RES_ID_M0003_BOW_LMT", 1, false);
                if (pRes != nullptr) {
                    pBow->setMotionList(static_cast<rMotionList*>(pRes), 0);
                    pRes->release();
                }
            }
        }
    }
    if (mCS14BowStance) {
        if (mpArrowMod != nullptr && mpHuman->getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_HUMAN_EXPLOSIVE_ARROW)) {
            if (mpArrowMod->isDraw() && mpEfcBakuretsu == nullptr) {
                u32 index = mpHuman->getCustomEffectEpvIndex(nHuman::CUSTOM_SKILL_ID_07);
                rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(index));
                sEffectExt::EfcParam param;
                param.setParent(mpArrowMod, -1);
                mpEfcBakuretsu = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 1, 0, param, mpHuman);
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), 110, mpHuman, mpArrowMod, -1);
            }
        }
    } else {
        if (mpArrowMod != nullptr && mpHuman->getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_HUMAN_EXPLOSIVE_ARROW) && mpHuman->isBowAimUpWait()) {
            if (mpArrowMod->isDraw() && mpEfcBakuretsu == nullptr) {
                u32 index = mpHuman->getCustomEffectEpvIndex(nHuman::CUSTOM_SKILL_ID_07);
                rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(index));
                sEffectExt::EfcParam param;
                param.setParent(mpArrowMod, -1);
                mpEfcBakuretsu = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 1, 0, param, mpHuman);
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), 110, mpHuman, mpArrowMod, -1);
            } else if (!mpArrowMod->isDraw() && mpEfcBakuretsu != nullptr) {
                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcBakuretsu, 4);
                mpEfcBakuretsu = nullptr;
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), 111, mpHuman, mpArrowMod, -1);
            }
        } else {
            if (mpEfcBakuretsu != nullptr) {
                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcBakuretsu, 4);
                mpEfcBakuretsu = nullptr;
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), 111, mpHuman, mpArrowMod, -1);
            }
        }
        if (mpEfcBakuretsu != nullptr) {
            if (!mpHuman->isBowAim()) {
                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcBakuretsu, 4);
                mpEfcBakuretsu = nullptr;
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), 111, mpHuman, mpArrowMod, -1);
            }
        }
    }
    if (mpHuman->getOcdCtrl()->isOcdActive(nObjCondition::OCD_HUMAN_EXPLOSIVE_ARROW)) {
        bool isRightPallet = false;
        nHuman::CUSTOM_SKILL_PALLET skillPalletNo = nHuman::CUSTOM_SKILL_PALLET_NONE;
        if (!mpHuman->getCustomSkillPalletFromSkillID(nHuman::CUSTOM_SKILL_ID_07, skillPalletNo, isRightPallet)) {
            mpHuman->getOcdCtrl()->reqOcdCure(nObjCondition::OCD_HUMAN_EXPLOSIVE_ARROW);
        }
    }
}

void cpJob03::after() {
    cpJobBase::after();
    mIsLandHit = false;
    calcShotSpline();
    bool isArrowDraw = false;
    if (mArrowNum_Gi != 0 || mpHuman->isObjStatus(0x20)) {
        if (mpHuman->isBowAim()) {
            u32 seq = mpHuman->getSequenceCtrlPtr()->getSequence(1, MOT_BLEND1);
            if ((seq & 0x40000) == 0) {
                isArrowDraw = true;
            }
        } else {
            uModel::Motion* pMot = &mpHuman->mMotion[MOT_BASE];
            u32 motNo = pMot->getMotionNo();
            u32 bank = motNo & 0xff00;
            if (bank == 0x300 || bank == 0x400) {
                u32 seq;
                if (mpHuman->getMotionNo(MOT_BLEND1) != 0xffff) {
                    seq = mpHuman->getSequenceCtrlPtr()->getSequence(1, MOT_BLEND1);
                } else {
                    seq = mpHuman->getSequenceCtrlPtr()->getSequence(1, MOT_BASE);
                }
                if ((seq & 0x40000) == 0) {
                    isArrowDraw = true;
                }
            }
        }
    }
    if (mpArrowMod != nullptr) {
        if (isArrowDraw) {
            mpArrowMod->setDraw(true);
        } else {
            mpArrowMod->setDraw(false);
        }
    }
}

__attribute__((weak)) void cpJob03::calcShotSpline() {
    DDON_STUB("cpJob03::calcShotSpline")
    /* stub */
}

void cpJob03::callbackCreateShl(uShlBase* pShl) {
    if (pShl != nullptr) {
        if (pShl->getDTI() == uShlArrow::DTI) {
            uShlArrow* pArrow = static_cast<uShlArrow*>(pShl);
            pArrow->setArrowType(static_cast<nWeapon::ARROW_TYPE>(mShotArrowType));
            const cShlParamArrow* pParam = pArrow->getShlParam();
            bool useModel = true;
            if (pParam != nullptr) {
                useModel = pParam->useModel;
            }
            if (mpArrowMod != nullptr && useModel) {
                pShl->setModel(mpArrowMod->getModel());
            }
        }
    }
}

void cpJob03::makeOcdAttackInfo(cHitInfoAfter* pHitInfo) {
}

void cpJob03::callbackDamageAfter_make(cHitInfoAfter* pHitInfo) {
    u32 actNo = mpHuman->mGuardComponent.mpActMgr->getActionNo();
    if (actNo != 4104 && actNo != 4105) {
        return;
    }
    u32 lv = mpHuman->getCustomSkillLv(nHuman::CUSTOM_SKILL_ID_09);
    if (lv == 0) {
        return;
    }
    u32 adjustIndex = lv + 28;
    f32 rate = mpHuman->getJobAdjustParam(adjustIndex) - 1.0f;
    pHitInfo->mBlowShrinkDmInfo.addShrinkDefenceAdj(static_cast<nObjCollision::SHRINK_DEFENCE_ADJ_TYPE>(0), rate);
    pHitInfo->mBlowShrinkDmInfo.addBlowDefenceAdj(static_cast<nObjCollision::BLOW_DEFENCE_ADJ_TYPE>(0), rate);
}

void cpJob03::callbackAttack(cHitInfo* pHitInfo) {
    uDDOModel* t0 = pHitInfo->mpAtkModel;
    if (t0 == nullptr) {
        return;
    }
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->mIsPlayer) {
        return;
    }
    if (pHitInfo->getAttackParam() == nullptr) {
        return;
    }
    if (pHitInfo->getAttackParam()->mAttackID != 11) {
        return;
    }
    nDDOUtility::requestOnTutorialFlg(14);
}

void cpJob03::shotArrow(u32 num) {
    if (mpHuman->uDDOModel::mIsHumanEnemy) {
        return;
    }
    if (getArrowNum() >= num) {
        mArrowNum_Gi = getArrowNum() - num;
    }
}

void cpJob03::reloadBegin() {
    setIsJustShot(false);
    mIsReloadCheck = true;
    mIsReloadEnd = false;
    mReloadType = 0;
    mReloadTime = 0.0f;
    mReloadTimeMax = mpHuman->getJobAdjustParam(6);
    mActiveReloadTime = mpHuman->getJobAdjustParam(7);
    mActiveReloadLast = mpHuman->getJobAdjustParam(8);
    mJustReloadTime = mpHuman->getJobAdjustParam(9);
    s32 level;
    s32 param;
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0030, level, param, 0)) {
        mActiveReloadLast += static_cast<f32>(param);
    }
    level = 0;
    param = 0;
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0033, level, param, 0)) {
        mJustReloadTime += static_cast<f32>(param);
    }
}

void cpJob03::setIsJustShot(bool flag) {
    mIsJustShot = flag;
    if (flag) {
        cContextInterface::setSJobWork0(mpHuman->mContextInterface.mpContextInstance, 1);
    } else {
        cContextInterface::setSJobWork0(mpHuman->mContextInterface.mpContextInstance, 0);
    }
}

void cpJob03::reloadEnd() {
    mReloadTime = 0.0f;
    mIsReloadCheck = false;
    u32 arrowNum = getArrowNumMax();
    if (mReloadType == 3) {
        arrowNum += 2;
    }
    s32 level = 0;
    s32 param = 0;
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0029, level, param, 0)) {
        arrowNum += param;
    }
    setArrowNum(arrowNum);
}

void cpJob03::changeArrowType() {
    if (sPlayerManager::getInstance()->isItemSeal(mpHuman)) {
        mChangeReason = REASON_REJECT;
    } else {
        uHuman* t0 = mpHuman;
        if (t0->isMaster()) {
            if (t0->uDDOModel::mIsPlayer) {
                sSound* t1 = sSound::getInstance();
                rSoundRequest* t2 = mpHuman->mpMotionSe->getRequest(3u);
                static_cast<sSoundExt*>(t1)->requestSeEx(t2, 103u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
                mArrowEquipType = ((mArrowEquipType + 1u) <= 2u) ? (mArrowEquipType + 1u) : 0u;
                mChangeReason = REASON_NORMAL;
                getArrowType(0u);
            } else {
                mArrowEquipType = ((mArrowEquipType + 1u) <= 2u) ? (mArrowEquipType + 1u) : 0u;
                mChangeReason = REASON_NORMAL;
                getArrowType(0u);
            }
        } else {
            mArrowEquipType = ((mArrowEquipType + 1u) <= 2u) ? (mArrowEquipType + 1u) : 0u;
            mChangeReason = REASON_NORMAL;
            getArrowType(0u);
        }
    }
}

u32 cpJob03::getArrowType(u32 uId) {
    if (uId == 0) {
        switch (mArrowEquipType) {
        case 1:
            uId = mpHuman->getContextInterface().getContextEquip().getEquip(17, 0, true);
            break;
        case 2:
            uId = mpHuman->getContextInterface().getContextEquip().getEquip(18, 0, true);
            break;
        }
    }
    if (mpHuman->isMaster()) {
        return convArrowTypeFromId(uId);
    }
    return 0;
}

u32 cpJob03::getArrowId(u32 arrowType) {
    switch (arrowType - 1u) {
        case 0:
        {
            return 9858;
        }
        case 1:
        {
            return 9859;
        }
        case 2:
        {
            return 9860;
        }
        case 3:
        {
            return 9861;
        }
        case 4:
        {
            return 9862;
        }
        default:
        {
            return 0;
        }
    }
}

u32 cpJob03::convArrowTypeFromId(u32 id) {
    switch (id - 9858u) {
        case 0:
        {
            return 1;
        }
        case 1:
        {
            return 2;
        }
        case 2:
        {
            return 3;
        }
        case 3:
        {
            return 4;
        }
        case 4:
        {
            return 5;
        }
        default:
        {
            return 0;
        }
    }
}

__attribute__((weak)) void cpJob03::setupJobData() {
    DDON_STUB("cpJob03::setupJobData")
    /* stub */
}

void cpJob03::setupCustomData(u32 csId, u32 index) {
    MT_CHAR tagId[64];
    snprintf(tagId, 64ul, "job03_cs%02d", static_cast<int>(csId));
    MT_CHAR shlId[64];
    snprintf(shlId, 64ul, "RES_ID_SHL_JOB_03_CS_%02d_SRQR", static_cast<int>(csId));
    if (mpCstmSkillShlSeList.elems[(index <= 3u) ? index : 0u] != nullptr) {
        mpCstmSkillShlSeList.elems[(index <= 3u) ? index : 0u]->cResource::release();
        mpCstmSkillShlSeList.elems[(index <= 3u) ? index : 0u] = nullptr;
        cResource* pRes = sArchiveManager::getInstance()->createRes(tagId, shlId, 1u, false);
        if (pRes != nullptr) {
            mpCstmSkillShlSeList.elems[(index <= 3u) ? index : 0u] = static_cast<rSoundRequest*>(pRes);
            pRes->addRef();
            pRes->release();
        }
    } else {
        cResource* pRes = sArchiveManager::getInstance()->createRes(tagId, shlId, 1u, false);
        if (pRes != nullptr) {
            mpCstmSkillShlSeList.elems[(index <= 3u) ? index : 0u] = static_cast<rSoundRequest*>(pRes);
            pRes->addRef();
            pRes->release();
        }
    }
}

void cpJob03::setKeepAdjustSpecialArrow(u32 arrowType) {
    f32 addValue = 50.0f;
    switch (arrowType) {
    case nWeapon::ARROW_TYPE_POISON:
        addValue = mpHuman->getJobAdjustParam(62);
        break;
    case nWeapon::ARROW_TYPE_OIL:
        addValue = mpHuman->getJobAdjustParam(63);
        break;
    case nWeapon::ARROW_TYPE_SLEEP:
        addValue = mpHuman->getJobAdjustParam(64);
        break;
    case nWeapon::ARROW_TYPE_SILENT:
        addValue = mpHuman->getJobAdjustParam(65);
        break;
    case nWeapon::ARROW_TYPE_SLOW:
        addValue = mpHuman->getJobAdjustParam(66);
        break;
    default:
        break;
    }
    s32 level;
    s32 param;
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0032, level, param, 0)) {
        addValue *= static_cast<f32>(param) / 100.0f;
    }
    switch (arrowType) {
    case nWeapon::ARROW_TYPE_POISON:
        mpHuman->getKeepAtkAdjustPtr()->setOcdAdjust(addValue, 2);
        break;
    case nWeapon::ARROW_TYPE_OIL:
        mpHuman->getKeepAtkAdjustPtr()->setOcdAdjust(addValue, 3);
        break;
    case nWeapon::ARROW_TYPE_SLEEP:
        mpHuman->getKeepAtkAdjustPtr()->setOcdAdjust(addValue, 4);
        break;
    case nWeapon::ARROW_TYPE_SILENT:
        mpHuman->getKeepAtkAdjustPtr()->setOcdAdjust(addValue, 5);
        break;
    case nWeapon::ARROW_TYPE_SLOW:
        mpHuman->getKeepAtkAdjustPtr()->setOcdAdjust(addValue, 6);
        break;
    default:
        break;
    }
}

void cpJob03::calcTargetLine(const MtVector3& base, MtVector3& target) {
    MtVector3 top, under;
    sCollision::Param Param(0x7FFFFFFF, 0x3FFFFFFF, nullptr, 0, 10, nullptr, true, 1, 0, true);
    Param.setCollisionTarget(2, 0x20000101, 1, true);
    sCollision::TriangleInfo HitInfo;
    MtLineSegment sg;
    sg.p0 = base;
    sg.p1 = target;
    if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &HitInfo, Param)) {
        MtVector3 vec = (target - base).normalizeFast();
        target = HitInfo.hit_pos - vec * 50.0f;
        mRangeNow = (HitInfo.hit_pos - base).length();
    }
    mShotUpBasePos = mShotUpTopPos = mShotUpUnderPos = target;
    sg.p0 = sg.p1 = mShotUpBasePos;
    sg.p1.y -= mpHuman->getJobAdjustParam(21);
    mShotUpTargetPos = sg.p1;
    if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &HitInfo, Param)) {
        mShotUpTargetPos = HitInfo.hit_pos;
        mIsLandHit = true;
    }
    sg.p0 = sg.p1 = mShotUpTargetPos;
    sg.p0.y += 10.0f;
    sg.p1.y += mpHuman->getJobAdjustParam(20);
    mShotUpShotPos = sg.p1;
    if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &HitInfo, Param)) {
        mShotUpShotPos = HitInfo.hit_pos;
    } else {
        MtVector3 tmp = sg.p0;
        sg.p0 = sg.p1;
        sg.p1 = tmp;
        if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &HitInfo, Param)) {
            mShotUpShotPos = HitInfo.hit_pos;
            mShotUpShotPos.y += -30.0f;
        } else {
            mShotUpShotPos = sg.p0;
        }
    }
    if (mpHuman->isMyPlayer()) {
        mShotUpTopPos.y += 1000.0f;
        mShotUpUnderPos.y -= 1000.0f;
    }
}

void cpJob03::uLineCtrlUnit::kill() {
    this->uDDOModel::kill();
    if (mpEfcHandle == nullptr) {
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandle, 4u);
    mpEfcHandle = nullptr;
}

void cpJob03::uLineCtrlUnit::updateMatrix() {
    if (!mIsCalcUpdateWorldMatrix) {
        return;
    }
    updateLocalMatrix();
    updateWorldMatrix();
}

void cpJob03::callbackEquipJob(nCharacterData::EQUIP_SLOT_TYPE category) {
    if (category == nCharacterData::EQUIP_SLOT_WEP_MAIN) {
        u32 arrowNumMax = mpHuman->getContextInterface().getContextEquip().getArrowNum();
        if (arrowNumMax == 0) {
            arrowNumMax = 15;
        }
        setArrowNumMax(arrowNumMax);
        u32 max = arrowNumMax;
        s32 level = 0;
        s32 param = 0;
        if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0029, level, param, 0)) {
            max += param;
        }
        if (isJustShot()) {
            max += 2;
        }
        u32 arrowNum = getArrowNum();
        if (arrowNum > max) {
            arrowNum = max;
        }
        if (sArea::getInstance() != nullptr && !static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
            if (arrowNum < max) {
                arrowNum = max;
            }
        }
        setArrowNum(arrowNum);
    }
}

void cpJob03::callbackOcdSeal() {
    mpHuman->getOcdCtrlPtr()->reqOcdCure(12292u);
}

void cpJob03::setupJobDataSafeArea() {
    if (mpHuman->getContextInterface().getSJobWork0() != 0) {
        setIsJustShot(true);
    }
    u32 arrowNumMax = mpHuman->getContextInterface().getContextEquip().getArrowNum();
    if (arrowNumMax == 0) {
        arrowNumMax = 15;
    }
    u32 arrowNum = arrowNumMax;
    s32 level = 0;
    s32 param = 0;
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0029, level, param, 0)) {
        arrowNum += param;
    }
    if (isJustShot()) {
        arrowNum += 2;
    }
    setArrowNum(arrowNum);
}

void cpJob03::makeShlDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    u32 adjUid = pHitInfo->mCommonInfo.mAtkAdjustUniqueId;
    pHitInfo->mHpDamageInfo.addDamageAttackAdj(nObjCollision::HP_DAMAGE_ATTACK_ADJ_ABILITY, mpHuman->getKeepAtkAdjustPtr()->getAtkRate(adjUid));
    if (pHitInfo->mCommonInfo.mpAttackParam != nullptr && pHitInfo->mCommonInfo.mpAttackParam->mWork2 == 12) {
        if (pHitInfo->mCommonInfo.mpDfdModel != nullptr) {
            f32 rate = pHitInfo->mCommonInfo.mpDfdModel->getHpRate(0);
            f32 adj;
            if (rate > mpHuman->getJobAdjustParam(57)) {
                adj = mpHuman->getJobAdjustParam(61);
            } else if (rate < mpHuman->getJobAdjustParam(58)) {
                adj = mpHuman->getJobAdjustParam(59);
            } else {
                adj = mpHuman->getJobAdjustParam(60);
            }
            pHitInfo->mHpDamageInfo.addDamageAttackAdj(nObjCollision::HP_DAMAGE_ATTACK_ADJ_ABILITY, adj);
        }
    }
    if (pHitInfo->mCommonInfo.mpAttackParam != nullptr && pHitInfo->mCommonInfo.mpAttackParam->mWork2 == 14) {
        f32 ajustRate = 1.0f;
        switch (mCS14BeforeChargeLv) {
            case 1:
                ajustRate = mpHuman->getJobAdjustParam(67);
                break;
            case 2:
                ajustRate = mpHuman->getJobAdjustParam(68);
                break;
            case 3:
                ajustRate = mpHuman->getJobAdjustParam(69);
                break;
            case 4:
                ajustRate = mpHuman->getJobAdjustParam(70);
                break;
        }
        pHitInfo->mCommonInfo.mpAttackParam->mPhysAttackRate *= ajustRate;
        pHitInfo->mBlowShrinkDmInfo.addShrinkAttackAdj(nObjCollision::SHRINK_ATTACK_ADJ_ABILITY, ajustRate - 1.0f);
        pHitInfo->mBlowShrinkDmInfo.addDownAttackAdj(nObjCollision::DOWN_ATTACK_ADJ_ABILITY, ajustRate - 1.0f);
        pHitInfo->mBlowShrinkDmInfo.addShakeAttackAdj(nObjCollision::SHAKE_ATTACK_ADJ_ABILITY, ajustRate - 1.0f);
    }
}

void cpJob03::useSpecialArrow(u32 useNum) {
    if (mpHuman == nullptr) {
        return;
    }
    if (!mpHuman->isMaster()) {
        return;
    }
    u32 arrowType = getArrowType(0);
    if (arrowType == 0) {
        return;
    }
    u32 arrowId = getArrowId(arrowType);
    if (arrowId == 0) {
        return;
    }
    if (mpHuman->isMyPlayer() && mpHuman->mpItemBag != nullptr) {
        u32 uShortNum = 0;
        if (getArrowNum() < useNum) {
            useNum = getArrowNum();
        }
        s32 ticket = sItemManager::getInstance()->createUseItemList(mpHuman->mpItemBag, arrowId, useNum, &uShortNum, false);
        if (ticket >= 0) {
            mpHuman->mpItemBag->useItemsReq<sItemManager>(ticket, &sItemManager::callbackItemResult, mpHuman);
        } else {
            setShotArrowType(0);
            return;
        }
    }
    setKeepAdjustSpecialArrow(arrowType);
    setShotArrowType(arrowType);
}

void cpJob03::updateCS14RendaInfo(bool renda_start, bool turn_start, u32 lv, u32 count, f32 timer) {
    mCS14StartRenda = renda_start;
    mCS14StartTurn = turn_start;
    mCS14RendaLv = lv;
    mCS14RendaCount = count;
    mCS14RendaRemainTime = timer;
}

void cpJob03::callbackCSChange() {
    mpHuman->getOcdCtrlPtr()->reqOcdCure(12292u);
}

const MtDTI& cpJob03::uLineCtrlUnit::getDTI() const {
    return cpJob03::uLineCtrlUnit::DTI;
}

const MtDTI& cpJob03::getDTI() const {
    return cpJob03::DTI;
}

template nDDOUtility::cRNSplineBase::stSplineData* nDDOUtility::cRNSpline<8>::getNodePtr();

template void nDDOUtility::cRNSpline<8>::addNode(const MtVector3&);

template nDDOUtility::cRNSpline<8>::~cRNSpline();

template sItemManager::stRequest* sItemManager::cItemBag::useItemsReq<sItemManager>(unsigned int, void(sItemManager::*)(void*), void*);

