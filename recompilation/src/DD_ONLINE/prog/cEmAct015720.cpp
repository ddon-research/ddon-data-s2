// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cEmAct015720.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "cAction.h"
#include "cEmActDamage.h"
#include "cEnemyAction.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpEffectProvider.h"
#include "cpHpDamageCtrl.h"
#include "cpOcdCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "uCharacter.h"
#include "uDDOModel.h"
#include "uEm015720.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cEmAct015720ToDown::MyDTI::newInstance() const {
    return new (16u) cEmAct015720ToDown;
}

void cEmAct015720ToDown::preInit() {
    this->cEmActToDown::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        if (mpModel->mIsEnemy) {
            mpModel->getHpDamageCtrlPtr()->regionRegenerate(nRegionStatus::P_REGION_4);
            mpModel->getHpDamageCtrlPtr()->regionRegenerate(nRegionStatus::P_REGION_3);
            mpModel->getHpDamageCtrlPtr()->regionRegenerate(nRegionStatus::P_REGION_6);
            mpModel->getHpDamageCtrlPtr()->regionRegenerate(nRegionStatus::P_REGION_5);
        }
    }
}

void cEmAct015720ToDown::init() {
    this->cEmActToDown::init();
    static_cast<uEm015720*>(mpModel)->requestWeakPointEffect();
    this->cAction::mRno0 = 0;
}

void cEmAct015720ToDown::move() {
    this->cEmActToDown::move();
    if (this->cAction::mRno0 != 0) {
        return;
    }
    f32 frame = mpModel->getMotionFrame(0u);
    if (frame >= 133.0f) {
        uEm015720* pEnemy = static_cast<uEm015720*>(mpModel);
        pEnemy->requestChanceDownGroundEffect();
        this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
    }
}

void cEmAct015720ToDown::final() {
    this->cEmActToDown::final();
}

MtObject* cEmAct015720ChanceDown::MyDTI::newInstance() const {
    return new (16u) cEmAct015720ChanceDown;
}

void cEmAct015720ChanceDown::init() {
    this->cEmActChanceDown::init();
}

void cEmAct015720ChanceDown::move() {
    this->cEmActChanceDown::move();
}

void cEmAct015720ChanceDown::final() {
    this->cEmActDown::final();
}

MtObject* cEmAct015720ChanceDownPreGetup::MyDTI::newInstance() const {
    return new (16u) cEmAct015720ChanceDownPreGetup;
}

void cEmAct015720ChanceDownPreGetup::preInit() {
    this->cEmActDamageBase::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    if (mpActMgr == nullptr) {
        return;
    }
    mpActMgr->checkPriority(nAction::PRIO_DMG_DOWN, static_cast<cHitInfoAfter*>(nullptr), false);
}

void cEmAct015720ChanceDownPreGetup::init() {
    this->cEmActDamageBase::init();
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setEndAction(mpParam->getNextAction());
        }
    }
    this->cAction::mRno0 = 0;
}

void cEmAct015720ChanceDownPreGetup::move() {
    cEmActDamageBase::move();
    mpModel->mObjStatus |= 0x80000000ull;
    bool is_sleep = mpEnemy->getOcdCtrl()->isOcdActive(0x1003u);
    if (is_sleep) {
        mpModel->mObjStatus |= 0x10000000ull;
    }
    bool isSleep = mpModel->isAbnormalConditionActive(0x1003u);
    bool isFaint = mpModel->isAbnormalConditionActive(0x1004u);
    bool isFreeze = mpEnemy->isMoveFreeze();
    if (isFreeze) {
        u32 num = mpModel->getBlendNum();
        for (u32 i = 0; i < num; i++) {
            mpModel->setMotionSpeed(i, 0.0f);
        }
    } else {
        u32 num = mpModel->getBlendNum();
        for (u32 i = 0; i < num; i++) {
            mpModel->setMotionSpeed(i, 1.0f);
        }
    }
    if (mRno0 == 0) {
        f32 frame = mpEnemy->getMotionFrame(MOT_BASE);
        if (!(132.0f > frame)) {
            sEffectExt::EfcParam param;
            param.setParent(mpEnemy, -1);
            if (mpEnemy->mpEffectProvider != nullptr && mpEnemy->getActMgrPtr() != nullptr) {
                s32 index = 9;
                s32 no = 45;
                if (mpEnemy->getEnemyID() == 0x15721u || mpEnemy->getEnemyID() == 0x80600u) {
                    u32 act_no = mpEnemy->getActMgrPtr()->getActionNo();
                    if (act_no == 0x4005u) {
                        no = 55;
                    } else {
                        no = 65;
                    }
                }
                rEffectProvider* pEffectProvider = mpEnemy->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_ORIGINAL);
                if (pEffectProvider != nullptr) {
                    static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEffectProvider, index, no, param, mpEnemy);
                }
            }
            mRno0++;
        }
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

void cEmAct015720ChanceDownPreGetup::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmAct015720ActDead::MyDTI::newInstance() const {
    return new (16u) cEmAct015720ActDead;
}

MtObject* cEmAct015720FallToDown::MyDTI::newInstance() const {
    return new (16u) cEmAct015720FallToDown;
}

void cEmAct015720FallToDown::preInit() {
    this->cEmActFallToDown::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        if (mpModel->mIsEnemy) {
            mpModel->getHpDamageCtrlPtr()->regionRegenerate(nRegionStatus::P_REGION_4);
            mpModel->getHpDamageCtrlPtr()->regionRegenerate(nRegionStatus::P_REGION_3);
            mpModel->getHpDamageCtrlPtr()->regionRegenerate(nRegionStatus::P_REGION_6);
            mpModel->getHpDamageCtrlPtr()->regionRegenerate(nRegionStatus::P_REGION_5);
        }
    }
}

MtObject* cEmAct015720CrushLandingToDown::MyDTI::newInstance() const {
    return new (16u) cEmAct015720CrushLandingToDown;
}

MtObject* cEmAct015720GetupFromChanceDown::MyDTI::newInstance() const {
    return new (16u) cEmAct015720GetupFromChanceDown;
}

void cEmAct015720GetupFromChanceDown::preInit() {
    this->cEmActGetupFromChanceDown::preInit();
}

void cEmAct015720GetupFromChanceDown::init() {
    cEmActGetup::init();
    sEffectExt::EfcParam param;
    param.setParent(mpEnemy, -1);
    if (mpEnemy->mpEffectProvider != nullptr) {
        s32 index = 9;
        s32 no = 46;
        if (mpEnemy->getEnemyID() == 0x15721 || mpEnemy->getEnemyID() == 0x80600) {
            u32 act_no = mpEnemy->getActMgrPtr()->getActionNo();
            if (act_no == 0x4006) {
                no = 56;
            } else {
                no = 66;
            }
        }
        rEffectProvider* pEffectProvider = mpEnemy->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_ORIGINAL);
        if (pEffectProvider != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEffectProvider, index, no, param, mpEnemy);
        }
    }
}

const MtDTI& cEmAct015720ToDown::getDTI() const {
    return cEmAct015720ToDown::DTI;
}

const MtDTI& cEmAct015720ChanceDown::getDTI() const {
    return cEmAct015720ChanceDown::DTI;
}

const MtDTI& cEmAct015720ChanceDownPreGetup::getDTI() const {
    return cEmAct015720ChanceDownPreGetup::DTI;
}

const MtDTI& cEmAct015720FallToDown::getDTI() const {
    return cEmAct015720FallToDown::DTI;
}

const MtDTI& cEmAct015720GetupFromChanceDown::getDTI() const {
    return cEmAct015720GetupFromChanceDown::DTI;
}

const MtDTI& cEmAct015720CrushLandingToDown::getDTI() const {
    return cEmAct015720CrushLandingToDown::DTI;
}

const MtDTI& cEmAct015720ActDead::getDTI() const {
    return cEmAct015720ActDead::DTI;
}

inline cEmAct015720ToDown::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmAct015720ToDown::MyDTI cEmAct015720ToDown::DTI("cEmAct015720ToDown", &::cEmActToDown::DTI, 112ul, 0u, 0u);

inline cEmAct015720ChanceDown::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmAct015720ChanceDown::MyDTI cEmAct015720ChanceDown::DTI("cEmAct015720ChanceDown", &::cEmActChanceDown::DTI, 112ul, 0u, 0u);

inline cEmAct015720ChanceDownPreGetup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmAct015720ChanceDownPreGetup::MyDTI cEmAct015720ChanceDownPreGetup::DTI("cEmAct015720ChanceDownPreGetup", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmAct015720ActDead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmAct015720ActDead::MyDTI cEmAct015720ActDead::DTI("cEmAct015720ActDead", &::cEmActDead::DTI, 112ul, 0u, 0u);

inline cEmAct015720FallToDown::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmAct015720FallToDown::MyDTI cEmAct015720FallToDown::DTI("cEmAct015720FallToDown", &::cEmActFallToDown::DTI, 112ul, 0u, 0u);

inline cEmAct015720CrushLandingToDown::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmAct015720CrushLandingToDown::MyDTI cEmAct015720CrushLandingToDown::DTI("cEmAct015720CrushLandingToDown", &::cEmActCrushLandingToDown::DTI, 112ul, 0u, 0u);

inline cEmAct015720GetupFromChanceDown::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmAct015720GetupFromChanceDown::MyDTI cEmAct015720GetupFromChanceDown::DTI("cEmAct015720GetupFromChanceDown", &::cEmActGetupFromChanceDown::DTI, 112ul, 0u, 0u);

