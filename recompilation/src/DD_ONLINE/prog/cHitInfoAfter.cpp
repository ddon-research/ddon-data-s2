// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cHitInfoAfter.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cBlowShrinkDmInfo.h"
#include "cChildRegionStatus.h"
#include "cDamageMsg.h"
#include "cHitInfoAfterLocal.h"
#include "cOcdDamageInfo.h"
#include "cParentRegionStatus.h"
#include "cpHpDamageCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "nObjCollision.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "rCalcDamage.h"
#include "rCollGeom.h"
#include "rCollNode.h"
#include "sObjCollision.h"
#include "sSetManager.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cHitInfoAfter::MyDTI::newInstance() const {
    return new (16u) cHitInfoAfter;
}

void cHitInfoAfter::operator delete(void* p_addr) {
    cHitInfoAfter::getAllocator()->memFree(p_addr);
}

MtObject* cHitInfoAfterCommon::MyDTI::newInstance() const {
    return new (16u) cHitInfoAfterCommon;
}

MtObject* cHpDamageInfo::MyDTI::newInstance() const {
    return new (16u) cHpDamageInfo;
}

MtObject* cHealedInfo::MyDTI::newInstance() const {
    return new (16u) cHealedInfo;
}

cHitInfoAfterCommon::~cHitInfoAfterCommon() {
    if (mpAttackParam == nullptr) {
        return;
    }
    delete mpAttackParam;
    mpAttackParam = nullptr;
}

uDDOModel* cHitInfoAfterCommon::getAttckerPtr() const {
    if (mIsAttackerShl) {
        return mpShlOwnerModel;
    } else {
        return mpAtkModel;
    }
}

void cHitInfoAfterCommon::makeInfoFromDmMsg(const cDamageMsg* pDmMsg, uDDOModel* pReceiver) {
    u32 atkUID = pDmMsg->getAttackerUID();
    if (nLayout::getUniqueIDKind(atkUID) != nLayout::U_SHL) {
        mpAtkModel = static_cast<uDDOModel*>(sSetManager::getInstance()->getLayoutUnit(atkUID));
    }
    mpDfdModel = pReceiver;
    mDamageDir = pDmMsg->mData.mDamageDir;
    mAtkAdjustUniqueId = pDmMsg->getAtkAdjustUniqueId();
    mAttackAttr = pDmMsg->getAttackAttr();
    u64 atkParamUID = pDmMsg->getAttackParamUID();
    u32 attackTableUID = sObjCollision::getInstance()->extractTableUID(atkParamUID);
    u32 attackParamIndex = sObjCollision::getInstance()->extractParamIndex(atkParamUID);
    mpAttackParamTable = sObjCollision::getInstance()->findAttackParamTable(attackTableUID);
    if (mpAttackParamTable != nullptr) {
        const cAttackParam* pAttackParam = mpAttackParamTable->getData(attackParamIndex);
        if (pAttackParam != nullptr) {
            mpAttackParam->copy(*pAttackParam);
            mpAttackParamOrg = pAttackParam;
        }
    }
    u64 dfdNodeUID = pDmMsg->getDfdNodeUID();
    u32 dfdNodeTableUID = sObjCollision::getInstance()->extractTableUID(dfdNodeUID);
    u32 dfdNodeIndex = sObjCollision::getInstance()->extractParamIndex(dfdNodeUID);
    u32 NodeIndex = dfdNodeIndex >> 16;
    u32 GeomIndex = dfdNodeIndex & 0xffff;
    const cCollNode* pNode = sObjCollision::getInstance()->findCollNode(dfdNodeTableUID, NodeIndex);
    const cCollGeom* pGeom = nullptr;
    if (pNode != nullptr && pNode->mpCollGeom != nullptr) {
        pGeom = pNode->mpCollGeom->getData(GeomIndex);
    }
    mpDfdCollNode = pNode;
    mpDfdCollGeom = pGeom;
    u32 regionNoC = 0;
    if (pGeom != nullptr) {
        regionNoC = pGeom->mRegionNo;
    }
    cChildRegionStatus* pRegionC = nullptr;
    if (mpDfdModel != nullptr && mpDfdModel->getHpDamageCtrlPtr() != nullptr) {
        pRegionC = mpDfdModel->getHpDamageCtrlPtr()->findChildRegionFromNo(regionNoC);
        mpChildRegion = pRegionC;
    }
    if (mpChildRegion != nullptr) {
        for (u32 i = 0; i < 2; ++i) {
            u32 regionNoP = mpChildRegion->mParentNo[i];
            cParentRegionStatus* pRegionP = nullptr;
            if (mpDfdModel != nullptr && mpDfdModel->getHpDamageCtrlPtr() != nullptr) {
                pRegionP = mpDfdModel->getHpDamageCtrlPtr()->findParentRegionFromNo(regionNoP);
            }
            mpParentRegion[i] = pRegionP;
        }
    }
    if (nLayout::getUniqueIDKind(atkUID) == nLayout::U_SHL) {
        mIsAttackerShl = true;
        u32 shlOwnerUID = pDmMsg->getShlOwnerUID();
        uDDOModel* pOwner = static_cast<uDDOModel*>(sSetManager::getInstance()->getLayoutUnit(shlOwnerUID));
        mpShlOwnerModel = pOwner;
    }
    mpLvAdjData = sObjCollision::getInstance()->getLvAdjData(getAttckerPtr(), mpDfdModel);
}

f32 cHitInfoAfterCommon::getLvAdj(nObjCollision::LV_ADJ_TYPE type) const {
    if (mpLvAdjData != nullptr) {
        return mpLvAdjData->mLvAdj[type];
    } else {
        return 1.0f;
    }
}

void cHpDamageInfo::addDamageAttackAdj(nObjCollision::HP_DAMAGE_ATTACK_ADJ_TYPE type, f32 Adj) {
    mDamageAttackAdj[type] = mDamageAttackAdj[type] + Adj;
}

void cHpDamageInfo::addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_TYPE type, f32 Adj) {
    mDamageDefenceAdj[type] = mDamageDefenceAdj[type] + Adj;
}

cHitInfoAfter::cHitInfoAfter() {
    setHitInfoType(nObjCollision::HIT_INFO_TYPE_NORMAL);
    mResultBounusType = nObjCollision::RESULT_BONOUS_NONE;
    mIsReceiveInfo = false;
}

void cHitInfoAfter::setHitInfoType(nObjCollision::HIT_INFO_TYPE type) {
    mHitInfoType = type;
    if (type == nObjCollision::HIT_INFO_TYPE_SHRINK_BOUNUS) {
        mIsHpDamage = false;
        mIsShrinkBlow = false;
        mIsShake = true;
        mIsStromQuake = false;
        mIsFlick = false;
        mIsOcd = false;
        mIsVisualEffect = false;
    } else {
        if (type == nObjCollision::HIT_INFO_TYPE_NORMAL) {
            mIsVisualEffect = true;
            mIsFlick = true;
            mIsOcd = true;
            mIsHpDamage = true;
            mIsShrinkBlow = true;
            mIsShake = true;
            mIsStromQuake = true;
        }
    }
}

void cHitInfoAfter::makeInfoFromDmMsg(const cDamageMsg* pDmMsg, uDDOModel* pReceiver) {
    if (pDmMsg == nullptr) {
        return;
    }
    mIsReceiveInfo = pDmMsg->isReceiveInfo();
    mCommonInfo.makeInfoFromDmMsg(pDmMsg, pReceiver);
    mHpDamageInfo.getInfoFromCM(mCommonInfo);
    mOcdDamageInfo.getInfoFromCM(mCommonInfo);
    if (!mIsReceiveInfo) {
        mLocalInfo.copy(pDmMsg->mLocalInfo);
    }
}

bool cHitInfoAfter::checkAttackParamFlag(u64 flag) const {
    if (mCommonInfo.mpAttackParam != nullptr) {
        return (flag & mCommonInfo.mpAttackParam->mFlag3) != 0;
    } else {
        return false;
    }
}

bool cHitInfoAfter::checkAttackParamAngleFlag(u32 flag) const {
    if (mCommonInfo.mpAttackParam != nullptr) {
        return (flag & mCommonInfo.mpAttackParam->mDamageFlag) != 0;
    } else {
        return false;
    }
}

bool cHitInfoAfter::checkAttackParamGuard(nObjCollision::GUARD_ANGLE_TYPE type) const {
    if (mCommonInfo.mpAttackParam != nullptr) {
        return mCommonInfo.mpAttackParam->mGuardAngle == static_cast<unsigned int>(type);
    } else {
        return false;
    }
}

bool cHitInfoAfter::checkAttackParamAttackId(u32 attackId) const {
    if (mCommonInfo.mpAttackParam != nullptr) {
        return mCommonInfo.mpAttackParam->mAttackID == attackId;
    } else {
        return false;
    }
}

bool cHitInfoAfter::isWeakRegionDamage() const {
    if (mCommonInfo.mpAttackParam != nullptr) {
        if (mCommonInfo.mpChildRegion != nullptr) {
            if (mCommonInfo.mpChildRegion->mAttackReactionType[mCommonInfo.mpAttackParam->mAttackType2] != 0) {
                return mCommonInfo.mpChildRegion->mIsElementWeakRegion[mOcdDamageInfo.mElementResultType];
            } else {
                return true;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

void cHitInfoAfter::setResultBounusType(nObjCollision::RESULT_BONOUS_TYPE type) {
    mResultBounusType = type;
}

f32 cHpDamageInfo::calcAttackAdjWithType() const {
    f32 attackAdj = 0.0f;
    for (u32 i = 0; i < nObjCollision::HP_DAMAGE_ATTACK_ADJ_COMMON_NUM; i++) {
        f32 adj = getDamageAttackAdj(static_cast<nObjCollision::HP_DAMAGE_ATTACK_ADJ_TYPE>(i));
        f32 max = sObjCollision::getInstance()->getHpDamageAtkAdjMax(static_cast<nObjCollision::HP_DAMAGE_ATTACK_ADJ_TYPE>(i));
        f32 min = sObjCollision::getInstance()->getHpDamageAtkAdjMin(static_cast<nObjCollision::HP_DAMAGE_ATTACK_ADJ_TYPE>(i));
        if (adj > max) {
            adj = max;
        }
        if (adj < min) {
            adj = min;
        }
        attackAdj += adj;
    }
    {
        nObjCollision::HP_DAMAGE_ATTACK_ADJ_TYPE PHYS_MAG_TYPE = !mIsPhysDamage ? nObjCollision::HP_DAMAGE_ATTACK_ADJ_MAGIC : nObjCollision::HP_DAMAGE_ATTACK_ADJ_PHYS;
        f32 adj = getDamageAttackAdj(PHYS_MAG_TYPE);
        f32 max = sObjCollision::getInstance()->getHpDamageAtkAdjMax(PHYS_MAG_TYPE);
        f32 min = sObjCollision::getInstance()->getHpDamageAtkAdjMin(PHYS_MAG_TYPE);
        if (adj > max) {
            adj = max;
        }
        if (adj < min) {
            adj = min;
        }
        attackAdj += adj;
    }
    f32 max = sObjCollision::getInstance()->getHpDamageAtkAdjMax(nObjCollision::HP_DAMAGE_ATTACK_ADJ_SUM);
    f32 min = sObjCollision::getInstance()->getHpDamageAtkAdjMin(nObjCollision::HP_DAMAGE_ATTACK_ADJ_SUM);
    if (attackAdj > max) {
        attackAdj = max;
    }
    if (attackAdj < min) {
        attackAdj = min;
    }
    attackAdj += 1.0f;
    if (attackAdj < 1.1920929e-07f) {
        attackAdj = 0.0f;
    }
    return attackAdj;
}

f32 cHpDamageInfo::calcDefenceAdjWithType() const {
    f32 defenceAdj = 0.0f;
    for (u32 i = 0; i < nObjCollision::HP_DAMAGE_DEFENCE_ADJ_COMMON_NUM; i++) {
        f32 adj = getDamageDefenceAdj(static_cast<nObjCollision::HP_DAMAGE_DEFENCE_ADJ_TYPE>(i));
        f32 max = sObjCollision::getInstance()->getHpDamageDefAdjMax(static_cast<nObjCollision::HP_DAMAGE_DEFENCE_ADJ_TYPE>(i));
        f32 min = sObjCollision::getInstance()->getHpDamageDefAdjMin(static_cast<nObjCollision::HP_DAMAGE_DEFENCE_ADJ_TYPE>(i));
        if (adj > max) {
            adj = max;
        }
        if (adj < min) {
            adj = min;
        }
        defenceAdj += adj;
    }
    {
        nObjCollision::HP_DAMAGE_DEFENCE_ADJ_TYPE PHYS_MAG_TYPE = !mIsPhysDamage ? nObjCollision::HP_DAMAGE_DEFENCE_ADJ_MAGIC : nObjCollision::HP_DAMAGE_DEFENCE_ADJ_PHYS;
        f32 adj = getDamageDefenceAdj(PHYS_MAG_TYPE);
        f32 max = sObjCollision::getInstance()->getHpDamageDefAdjMax(PHYS_MAG_TYPE);
        f32 min = sObjCollision::getInstance()->getHpDamageDefAdjMin(PHYS_MAG_TYPE);
        if (adj > max) {
            adj = max;
        }
        if (adj < min) {
            adj = min;
        }
        defenceAdj += adj;
    }
    f32 max = sObjCollision::getInstance()->getHpDamageDefAdjMax(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_SUM);
    f32 min = sObjCollision::getInstance()->getHpDamageDefAdjMin(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_SUM);
    if (defenceAdj > max) {
        defenceAdj = max;
    }
    if (defenceAdj < min) {
        defenceAdj = min;
    }
    defenceAdj += 1.0f;
    if (defenceAdj < 1.1920929e-07f) {
        defenceAdj = 0.0f;
    }
    return defenceAdj;
}

const MtDTI& cHitInfoAfterCommon::getDTI() const {
    return cHitInfoAfterCommon::DTI;
}

const MtDTI& cHitInfoAfter::getDTI() const {
    return cHitInfoAfter::DTI;
}

const MtDTI& cHealedInfo::getDTI() const {
    return cHealedInfo::DTI;
}

const MtDTI& cHpDamageInfo::getDTI() const {
    return cHpDamageInfo::DTI;
}

inline cHitInfoAfter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHitInfoAfter::MyDTI cHitInfoAfter::DTI("cHitInfoAfter", &::MtObject::DTI, 2464ul, 0u, 0u);

inline cHitInfoAfterCommon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHitInfoAfterCommon::MyDTI cHitInfoAfterCommon::DTI("cHitInfoAfterCommon", &::MtObject::DTI, 160ul, 0u, 0u);

inline cHpDamageInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHpDamageInfo::MyDTI cHpDamageInfo::DTI("cHpDamageInfo", &::MtObject::DTI, 152ul, 0u, 0u);

inline cHealedInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHealedInfo::MyDTI cHealedInfo::DTI("cHealedInfo", &::MtObject::DTI, 96ul, 0u, 0u);

