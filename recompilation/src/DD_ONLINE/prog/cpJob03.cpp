// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <stdio.h>
#include <string.h>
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
#include "nHumanMsg.h"
#include "nKeyCommand.h"
#include "rAttackParam.h"
#include "rEffectProvider.h"
#include "../../XFramework/rModel.h"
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

const MtDTI& cpJob03::getDTI() const {
    return cpJob03::DTI;
}

void* cpJob03::operator new(size_t sz, u32 align) {
    return cpJob03::getAllocator()->memAlloc(sz, align, cpJob03::DTI.getID());
}

cpJob03::cpJob03() {
    DDON_STUB("cpJob03::cpJob03")
    /* stub */
}

__attribute__((noinline)) cpJob03::~cpJob03() {
    // Approximate from the ELF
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

void cpJob03::setup() {
    this->cpJobBase::setup();
}

void cpJob03::kill() {
    // Approximate from the ELF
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

__attribute__((weak)) void cpJob03::callbackUpdateAfter() {
    DDON_STUB("cpJob03::callbackUpdateAfter")
    /* stub */
}

__attribute__((weak)) void cpJob03::after() {
    DDON_STUB("cpJob03::after")
    /* stub */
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

__attribute__((weak)) void cpJob03::updateEfcHandle() {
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

__attribute__((weak)) void cpJob03::setupJobData() {
    DDON_STUB("cpJob03::setupJobData")
    /* stub */
}

__attribute__((weak)) void cpJob03::setupJobDataSafeArea() {
    DDON_STUB("cpJob03::setupJobDataSafeArea")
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

__attribute__((weak)) void cpJob03::callbackCreateShl(uShlBase* pShl) {
    DDON_STUB("cpJob03::callbackCreateShl")
    /* stub */
}

__attribute__((weak)) void cpJob03::makeOcdAttackInfo(cHitInfoAfter* pHitInfo) {
}

void cpJob03::callbackAttack(cHitInfo* pHitInfo) {
    // Approximate from the ELF
    uDDOModel* t0 = pHitInfo->mpAtkModel;
    if (t0 == nullptr) {
        return;
    }
    if (!t0->isMaster()) {
        return;
    }
    if ((t0->mUnitId & 8u) == 0) {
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

__attribute__((weak)) void cpJob03::callbackDamageAfter_make(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpJob03::callbackDamageAfter_make")
    /* stub */
}

__attribute__((weak)) void cpJob03::makeShlDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpJob03::makeShlDamageAttackInfo")
    /* stub */
}

__attribute__((weak)) void cpJob03::callbackEquipJob(nCharacterData::EQUIP_SLOT_TYPE category) {
    DDON_STUB("cpJob03::callbackEquipJob")
    /* stub */
}

void cpJob03::callbackOcdSeal() {
    mpHuman->getOcdCtrlPtr()->reqOcdCure(12292u);
}

void cpJob03::shotArrow(u32 num) {
    if ((mpHuman->uDDOModel::mUnitId & 1024u) != 0) {
        return;
    }
    if (getArrowNum() >= num) {
        mArrowNum_Gi = getArrowNum() - num;
    }
}

__attribute__((weak)) void cpJob03::reloadBegin() {
    DDON_STUB("cpJob03::reloadBegin")
    /* stub */
}

__attribute__((weak)) void cpJob03::reloadMove() {
    DDON_STUB("cpJob03::reloadMove")
    /* stub */
}

__attribute__((weak)) void cpJob03::reloadEnd() {
    DDON_STUB("cpJob03::reloadEnd")
    /* stub */
}

void cpJob03::setIsJustShot(bool flag) {
    mIsJustShot = flag;
    if (flag) {
        cContextInterface::setSJobWork0(mpHuman->mContextInterface.mpContextInstance, 1);
    } else {
        cContextInterface::setSJobWork0(mpHuman->mContextInterface.mpContextInstance, 0);
    }
}

void cpJob03::changeArrowType() {
    if (sPlayerManager::getInstance()->isItemSeal(mpHuman)) {
        mChangeReason = REASON_REJECT;
    } else {
        uHuman* t0 = mpHuman;
        if (t0->isMaster()) {
            if ((t0->uDDOModel::mUnitId & 8u) != 0) {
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

__attribute__((weak)) u32 cpJob03::getArrowType(u32 uId) {
    DDON_STUB("cpJob03::getArrowType")
    return {};
}

__attribute__((weak)) void cpJob03::setKeepAdjustSpecialArrow(u32 arrowType) {
    DDON_STUB("cpJob03::setKeepAdjustSpecialArrow")
    /* stub */
}

__attribute__((weak)) u32 cpJob03::convArrowTypeFromId(u32 id) {
    DDON_STUB("cpJob03::convArrowTypeFromId")
    return {};
}

__attribute__((weak)) u32 cpJob03::getArrowId(u32 arrowType) {
    DDON_STUB("cpJob03::getArrowId")
    return {};
}

__attribute__((weak)) void cpJob03::useSpecialArrow(u32 useNum) {
    DDON_STUB("cpJob03::useSpecialArrow")
    /* stub */
}

void cpJob03::clearCS14RendaInfo() {
    mCS14StartRenda = false;
    mCS14StartTurn = false;
    mCS14RendaLv = 0;
    mCS14RendaCount = 0;
    mCS14RendaRemainTime = 0.0f;
}

void cpJob03::updateCS14RendaInfo(bool renda_start, bool turn_start, u32 lv, u32 count, f32 timer) {
    mCS14StartRenda = renda_start;
    mCS14StartTurn = turn_start;
    mCS14RendaLv = lv;
    mCS14RendaCount = count;
    mCS14RendaRemainTime = timer;
}

__attribute__((weak)) void cpJob03::calcShotSpline() {
    DDON_STUB("cpJob03::calcShotSpline")
    /* stub */
}

__attribute__((weak)) void cpJob03::calcTargetLine(const MtVector3& base, MtVector3& target) {
    DDON_STUB("cpJob03::calcTargetLine")
    /* stub */
}

void cpJob03::callbackCSChange() {
    mpHuman->getOcdCtrlPtr()->reqOcdCure(12292u);
}

inline cpJob03::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob03::MyDTI cpJob03::DTI("cpJob03", &::cpJobBase::DTI, 832ul, 0u, 0u);

__attribute__((weak)) MtObject* cpJob03::MyDTI::newInstance() const {
    DDON_STUB("cpJob03::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cpJob03::uLineCtrlUnit::getDTI() const {
    return cpJob03::uLineCtrlUnit::DTI;
}

cpJob03::uLineCtrlUnit::~uLineCtrlUnit() {
    DDON_STUB("cpJob03::uLineCtrlUnit::~uLineCtrlUnit")
    /* stub */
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

inline cpJob03::uLineCtrlUnit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob03::uLineCtrlUnit::MyDTI cpJob03::uLineCtrlUnit::DTI("cpJob03::uLineCtrlUnit", &::uDDOModel::DTI, 9504ul, 0u, 0u);

__attribute__((weak)) MtObject* cpJob03::uLineCtrlUnit::MyDTI::newInstance() const {
    DDON_STUB("cpJob03::uLineCtrlUnit::MyDTI::newInstance")
    return nullptr;
}

template nDDOUtility::cRNSplineBase::stSplineData* nDDOUtility::cRNSpline<8>::getNodePtr();

template nDDOUtility::cRNSpline<8>::~cRNSpline();

