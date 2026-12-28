// Reconstructed from the game's DWARF debug information.
#include <new>
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "cpHpDamageCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cBlowShrinkDmInfo.h"
#include "cBlowShrinkInfo.h"
#include "cCharParamEnemy.h"
#include "cChildRegionStatus.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cDamageMsg.h"
#include "cDelegate.h"
#include "cGUIUtility.h"
#include "cGuardInfo.h"
#include "cHitInfoAfter.h"
#include "cHitInfoAfterLocal.h"
#include "cOcdBase.h"
#include "cParentRegionStatus.h"
#include "../../XFramework/cResource.h"
#include "cStaminaCtrl.h"
#include "../../XFramework/cUnit.h"
#include "cUnitDieInfo.h"
#include "cpComponent.h"
#include "cpErosionEnemy.h"
#include "cpInvincibleCtrl.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpRootComponent.h"
#include "../../generated/shared/nDDOGame.h"
#include "nDDOUtility.h"
#include "nEnemyID.h"
#include "../../generated/shared/nErosionEnemy.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nJobParam.h"
#include "nObjCollision.h"
#include "nOcdMsg.h"
#include "nRegionStatus.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "rCalcDamage.h"
#include "rCollGeom.h"
#include "rCollNode.h"
#include "rRegionBreakInfo.h"
#include "rRegionStatusParam.h"
#include "rSoundHitInfo.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sMain.h"
#include "sObjCollision.h"
#include "sQuestManagerExt.h"
#include "sSetManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sWorkRate.h"
#include "uCharacter.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uOmModel.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cpHpDamageCtrl::MyDTI::newInstance() const {
    return new (16u) cpHpDamageCtrl;
}

void* cpHpDamageCtrl::operator new(size_t sz, u32 align) {
    return cpHpDamageCtrl::getAllocator()->memAlloc(sz, align, cpHpDamageCtrl::DTI.getID());
}

MtObject* cDamageSeInfo::MyDTI::newInstance() const {
    return new (16u) cDamageSeInfo;
}

MtObject* cDamageEffInfo::MyDTI::newInstance() const {
    return new (16u) cDamageEffInfo;
}

cpHpDamageCtrl::cpHpDamageCtrl() {
    mHpWorkNum = 0;
    mpModel = nullptr;
    mIsRequestDie = false;
    mCompleteCallbackHpZero = false;
    mParentRegionStatusArray.clear(true);
    mChildRegionStatusArray.clear(true);
    mpParentRegionRes = nullptr;
    mpChildRegionRes = nullptr;
    resetDamageCheatCheckWork();
    mDamageCheatCheckSpan = 30.0f;
    mDamageCheat_Threshold = 50000;
    mLastDamageTime = 0.0f;
    setResultBounusPriority(nObjCollision::RESULT_BONOUS_PRIORITY_NONE);
}

__attribute__((noinline)) cpHpDamageCtrl::~cpHpDamageCtrl() {
    DDON_STUB("cpHpDamageCtrl::~cpHpDamageCtrl")
    /* stub */
}

void cpHpDamageCtrl::setup() {
    this->cpComponent::setup();
    if (mpOwner != nullptr) {
        if (mpOwner->isKindOf(uDDOModel::DTI)) {
            uDDOModel* pModel = static_cast<uDDOModel*>(mpOwner);
            if (pModel != nullptr) {
                pModel->before.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpHpDamageCtrl::before, "");
                pModel->update.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpHpDamageCtrl::update, "");
            }
        }
    }
    cpRootComponent* pRootComponent = static_cast<cpRootComponent*>(getRootComponent());
    if (pRootComponent == nullptr) {
        return;
    }
    pRootComponent->compMoveAfter.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpHpDamageCtrl::compMoveAfter, "");
    pRootComponent->compSync.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpHpDamageCtrl::compSync, "");
}

void cpHpDamageCtrl::before() {
    mLastDamageTime = sMain::getInstance()->mDeltaTime + mLastDamageTime;
    uDDOModel* v0_10 = mpModel;
    cheatCheckHpDeadFlag();
    if (mpModel != nullptr) {
        if (mpModel->isMaster()) {
            f32 t0 = sWorkRate::getInstance()->calc(3u);
            mDamageCheatCheckTimer = mDamageCheatCheckTimer + t0;
            if (mDamageCheatCheckSpan > mDamageCheatCheckTimer) {
            } else {
                if (mDamageCheat_Threshold < getDamageCheatCheckSum()) {
                    sObjCollision::getInstance()->mCntCheatDamageBig = sObjCollision::getInstance()->mCntCheatDamageBig + 1u;
                }
                mDamageCheatCheckSum = 0;
                mDamageCheatCheckTimer = 0.0f;
            }
        }
    }
    if (mpModel->isMaster()) {
        if (mpModel != nullptr) {
            if (mpModel->mIsEnemy) {
                if (static_cast<uEnemy*>(mpModel)->isSwitchShakeToDown()) {
                    cContextInterface::setShakeEndurance(v0_10->mContextInterface.mpContextInstance, v0_10->mContextInterface.mpContextCharacter, mDownInfo.mEndurance);
                } else {
                    cContextInterface::setShakeEndurance(v0_10->mContextInterface.mpContextInstance, v0_10->mContextInterface.mpContextCharacter, mShakeInfo.mEndurance);
                }
            } else {
                cContextInterface::setShakeEndurance(v0_10->mContextInterface.mpContextInstance, v0_10->mContextInterface.mpContextCharacter, mShakeInfo.mEndurance);
            }
        } else {
            cContextInterface::setShakeEndurance(v0_10->mContextInterface.mpContextInstance, v0_10->mContextInterface.mpContextCharacter, mShakeInfo.mEndurance);
        }
        cContextInterface::setRageShrinkEndurance(v0_10->mContextInterface.mpContextInstance, v0_10->mContextInterface.mpContextCharacter, mRageShrinkInfo.mEndurance);
    } else {
        unsigned int i0_11 = 0;
        unsigned int i1_2;
        for (;;) {
            u32 v1_0 = mParentRegionStatusArray.mLength;
            if (v1_0 != 0) {
                MtObject* * v1_1 = mParentRegionStatusArray.mpArray;
                i1_2 = 0;
                for (;;) {
                    MtObject* t1 = v1_1[i1_2];
                    if (t1 != nullptr) {
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t1) + 8)) == i0_11) {
                            static_cast<cParentRegionStatus*>(t1)->setHp(cContextInterface::getHp(v0_10->mContextInterface.mpContextInstance, v0_10->mContextInterface.mpContextCharacter, i0_11));
                            break;
                        }
                    }
                    if ((i1_2 + 1u) < v1_0) {
                        i1_2 = i1_2 + 1u;
                    } else {
                        break;
                    }
                }
            }
            if ((i0_11 + 1u) != 10) {
                i0_11 += 1u;
            } else {
                break;
            }
        }
        if (mpModel != nullptr) {
            if (mpModel->mIsEnemy) {
                bool t2 = static_cast<uEnemy*>(mpModel)->isSwitchShakeToDown();
                f32 t3 = cContextInterface::getShakeEndurance(v0_10->mContextInterface.mpContextInstance, v0_10->mContextInterface.mpContextCharacter);
                if (t2) {
                    mDownInfo.mEndurance = t3;
                } else {
                    mShakeInfo.mEndurance = t3;
                }
            } else {
                mShakeInfo.mEndurance = cContextInterface::getShakeEndurance(v0_10->mContextInterface.mpContextInstance, v0_10->mContextInterface.mpContextCharacter);
            }
        } else {
            mShakeInfo.mEndurance = cContextInterface::getShakeEndurance(v0_10->mContextInterface.mpContextInstance, v0_10->mContextInterface.mpContextCharacter);
        }
        mRageShrinkInfo.mEndurance = cContextInterface::getRageShrinkEndurance(v0_10->mContextInterface.mpContextInstance, v0_10->mContextInterface.mpContextCharacter);
    }
    u32 length = mParentRegionStatusArray.mLength;
    if (length != 0) {
        for (unsigned int i6_3 = 0;;) {
            if (mParentRegionStatusArray.getBuffer()[static_cast<int>(i6_3)] != nullptr) {
                static_cast<cParentRegionStatus*>(mParentRegionStatusArray.getBuffer()[static_cast<int>(i6_3)])->applyRegionBreakInfo();
            }
            if (length != (i6_3 + 1u)) {
                i6_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mReactionRestraint[0].mIsReactionRestraint) {
        if (mpModel->getInvincibleCtrlPtr() != nullptr) {
            mpModel->getInvincibleCtrlPtr()->addInvType(nObjCollision::INV_TYPE_REACTION_RESTRAINT);
        }
        f32 t4 = sWorkRate::getInstance()->calc(3u);
        mReactionRestraint[0].mReactionRestraintFrame = mReactionRestraint[0].mReactionRestraintFrame - t4;
        if (0.0f >= mReactionRestraint[0].mReactionRestraintFrame) {
            mReactionRestraint[0].mIsReactionRestraint = false;
            mReactionRestraint[0].mReactionRestraintFrame = 0.0f;
            mReactionRestraint[0].mReactionRestraintFrameMax = 0.0f;
        }
    }
    if (mReactionRestraint[1].mIsReactionRestraint) {
        if (mpModel->getInvincibleCtrlPtr() != nullptr) {
            mpModel->getInvincibleCtrlPtr()->addInvType(nObjCollision::INV_TYPE_REACTION_RESTRAINT_BLOW);
        }
        f32 t5 = sWorkRate::getInstance()->calc(3u);
        mReactionRestraint[1].mReactionRestraintFrame = mReactionRestraint[1].mReactionRestraintFrame - t5;
        if (0.0f >= mReactionRestraint[1].mReactionRestraintFrame) {
            mReactionRestraint[1].mIsReactionRestraint = false;
            mReactionRestraint[1].mReactionRestraintFrame = 0.0f;
            mReactionRestraint[1].mReactionRestraintFrameMax = 0.0f;
        }
    }
}

void cpHpDamageCtrl::update() {
    u32 v0_0;
    unsigned int i0_3;
    f32 f0;
    if (mpModel != nullptr) {
        f32 t0 = mpModel->getDeltaTime();
        mShakeInfo.update(t0);
        mDownInfo.update(t0);
        mRageShrinkInfo.update(t0);
        if (mParentRegionStatusArray.mLength != 0) {
            f0 = t0;
            v0_0 = mParentRegionStatusArray.mLength;
            i0_3 = 0;
        } else {
            goto region_4825f3;
        }
    } else {
        mShakeInfo.update(1.0f);
        mDownInfo.update(1.0f);
        mRageShrinkInfo.update(1.0f);
        if (mParentRegionStatusArray.mLength != 0) {
            f0 = 1.0f;
            v0_0 = mParentRegionStatusArray.mLength;
            i0_3 = 0;
        } else {
            goto region_4825f3;
        }
    }
    u32 v1_0;
    for (;;) {
        if (mParentRegionStatusArray.mpArray[i0_3] == nullptr) {
            v1_0 = v0_0;
        } else {
            static_cast<cParentRegionStatus*>(mParentRegionStatusArray.mpArray[i0_3])->update(f0);
            v1_0 = mParentRegionStatusArray.mLength;
        }
        if ((i0_3 + 1u) < v1_0) {
            v0_0 = v1_0;
            i0_3 += 1u;
        } else {
            break;
        }
    }
    region_4825f3:;
    if (mChildRegionStatusArray.mLength != 0) {
        u32 v3_0 = mChildRegionStatusArray.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mChildRegionStatusArray.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                static_cast<cChildRegionStatus*>(mChildRegionStatusArray.mpArray[i3_3])->update();
                v4_0 = mChildRegionStatusArray.mLength;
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

void cpHpDamageCtrl::compMoveAfter() {
    cParentRegionStatus* pMainRegion = findParentRegionFromNo(0);
    if (pMainRegion != nullptr) {
        if (mCompleteCallbackHpZero == false) {
            if (pMainRegion->getHp() == 0) {
                mCompleteCallbackHpZero = true;
                callbackHpZero();
            }
        } else {
            if (pMainRegion->getHp() != 0) {
                mCompleteCallbackHpZero = false;
            }
        }
    }
}

void cpHpDamageCtrl::compSync() {
    checkHolyAbsorpReq();
    checkSoulAbsorpReq();
}

void cpHpDamageCtrl::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

void cpHpDamageCtrl::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel != nullptr) {
        if (!mpModel->isEnable()) {
            mpModel = nullptr;
        }
    }
    if (mParentRegionStatusArray.mLength == 0) {
        return;
    }
    u32 i = 0;
    do {
        if (mParentRegionStatusArray.mpArray[i] != nullptr) {
            static_cast<cParentRegionStatus*>(mParentRegionStatusArray.mpArray[i])->updatePtr();
        }
        i += 1u;
    } while (i < mParentRegionStatusArray.mLength);
}

void cpHpDamageCtrl::move() {
    cParentRegionStatus* pRegion;
    f32 hp;
    
    if (this->mpModel->isMaster()) {
        pRegion = this->findParentRegionFromNo(0);
        if (pRegion != nullptr) {
            if (!pRegion->isDead()) {
                hp = static_cast<f32>(pRegion->getHp());
                if (hp <= 0.0f) {
                    this->mIsRequestDie = true;
                }
            }
        }
    }
}

cParentRegionStatus* cpHpDamageCtrl::findParentRegionFromNo(u32 no) const {
    if (mParentRegionStatusArray.mLength != 0) {
        u32 i = 0;
        do {
            cParentRegionStatus* pRegion = static_cast<cParentRegionStatus*>(mParentRegionStatusArray.mpArray[i]);
            if (pRegion != nullptr) {
                if (pRegion->mNo == no) {
                    return pRegion;
                }
            }
            i += 1u;
        } while (i < mParentRegionStatusArray.mLength);
    }
    return nullptr;
}

void cpHpDamageCtrl::cheatCheckHpDeadFlag() {
    if (mpModel == nullptr || !mpModel->isMaster()) {
        return;
    }
    if (isDead(0) != isDeadCheatCheck(0)) {
        if (mpModel->isEnemy()) {
            u32 num = sObjCollision::getInstance()->getCntCheatDead_EM();
            sObjCollision::getInstance()->setCntCheatDead_EM(num + 1);
        }
    }
    u32 regionPNum = getParentRegionNum();
    for (u32 i = 0; i < regionPNum; i++) {
        HP_DATATYPE hp = getHp(i);
        HP_DATATYPE hpCheck = getHpCheatCheck(i);
        if (hp > hpCheck) {
            if (mpModel->isPlayer() || mpModel->isPawn() || mpModel->isNpc()) {
                u32 num = sObjCollision::getInstance()->getCntCheatHpAlter_PL();
                sObjCollision::getInstance()->setCntCheatHpAlter_PL(num + 1);
            } else {
                u32 num = sObjCollision::getInstance()->getCntCheatHpAlter_Other();
                sObjCollision::getInstance()->setCntCheatHpAlter_Other(num + 1);
            }
        } else if (hp < hpCheck) {
            if (mpModel->isEnemy() || mpModel->isHumanEnemy()) {
                if (hp == 0) {
                    u32 num = sObjCollision::getInstance()->getCntCheatHpZero_EM();
                    sObjCollision::getInstance()->setCntCheatHpZero_EM(num + 1);
                } else {
                    u32 num = sObjCollision::getInstance()->getCntCheatHpAlter_EM();
                    sObjCollision::getInstance()->setCntCheatHpAlter_EM(num + 1);
                }
            } else {
                u32 num = sObjCollision::getInstance()->getCntCheatHpAlter_Other();
                sObjCollision::getInstance()->setCntCheatHpAlter_Other(num + 1);
            }
        }
    }
    for (u32 i = 0; i < regionPNum; i++) {
        HP_DATATYPE hpMax = getHpMax(i);
        HP_DATATYPE hpMaxCheck = getHpMaxCheatCheck(i);
        if (hpMax > hpMaxCheck) {
            if (mpModel->isPlayer() || mpModel->isPawn() || mpModel->isNpc()) {
                u32 num = sObjCollision::getInstance()->getCntCheatHpAlter_PL();
                sObjCollision::getInstance()->setCntCheatHpAlter_PL(num + 1);
            } else {
                u32 num = sObjCollision::getInstance()->getCntCheatHpAlter_Other();
                sObjCollision::getInstance()->setCntCheatHpAlter_Other(num + 1);
            }
        } else if (hpMax < hpMaxCheck) {
            if (mpModel->isEnemy() || mpModel->isHumanEnemy()) {
                if (hpMax == 0) {
                    u32 num = sObjCollision::getInstance()->getCntCheatHpZero_EM();
                    sObjCollision::getInstance()->setCntCheatHpZero_EM(num + 1);
                } else {
                    u32 num = sObjCollision::getInstance()->getCntCheatHpAlter_EM();
                    sObjCollision::getInstance()->setCntCheatHpAlter_EM(num + 1);
                }
            } else {
                u32 num = sObjCollision::getInstance()->getCntCheatHpAlter_Other();
                sObjCollision::getInstance()->setCntCheatHpAlter_Other(num + 1);
            }
        }
    }
}

void cpHpDamageCtrl::checkHolyAbsorpReq() {
    for (u32 i = 0; i < 8; i++) {
        if (!mAbsorpReqArray[i].isSeted()) {
            continue;
        }
        const nObjCondition::stHolyAbsorpReqMsg& reqMsg = mAbsorpReqArray[i].getReqMsg();
        u16 healVal = reqMsg.getHealVal();
        u16 healMax = static_cast<u16>(sObjCollision::getInstance()->getHolyAbsorpMax());
        u16 healMin = static_cast<u16>(sObjCollision::getInstance()->getHolyAbsorpMin());
        if (healVal > healMax) {
            healVal = healMax;
        }
        if (healVal < healMin) {
            healVal = healMin;
        }
        uDDOModel* pModel = static_cast<uDDOModel*>(sSetManager::getInstance()->getLayoutUnit(reqMsg.getAtkUID()));
        if (pModel != nullptr) {
            pModel->healHp(healVal, false, 0);
        }
    }
    clearAbsorpReqArray();
}

void cpHpDamageCtrl::checkSoulAbsorpReq() {
    for (u32 i = 0; i < 8; i++) {
        if (!mSoulAbsorpReqArray[i].isSeted()) {
            continue;
        }
        const nObjCondition::stHolyAbsorpReqMsg& reqMsg = mSoulAbsorpReqArray[i].getReqMsg();
        u16 healVal = reqMsg.getHealVal();
        uDDOModel* pModel = static_cast<uDDOModel*>(sSetManager::getInstance()->getLayoutUnit(reqMsg.getAtkUID()));
        if (pModel != nullptr && pModel->isHuman()) {
            uHuman* pHuman = static_cast<uHuman*>(pModel);
            pHuman->getStaminaCtrl().requestExternalUpdate(healVal, nStamina::TYPE_REAL, nStamina::TYPE_RECOVERY, nStamina::TYPE_ONE_TIME, 9, cStaminaCtrl::PRIO_MIN);
        }
    }
    clearSoulAbsorpReqArray();
}

void cpHpDamageCtrl::checkCalcDamage() {
    executeCalcDamage();
    if (mpModel->isMaster()) {
        if (isRequestDie()) {
            requestCallBackDie(static_cast<cHitInfoAfter*>(nullptr));
        }
    }
    mpModel->clearDamageMsg();
}

void cpHpDamageCtrl::executeCalcDamage() {
    MtTypedArray<cDamageMsg>& damageArray = mpModel->getDamageMsgArray();
    for (u32 i = 0; i < damageArray.length(); i++) {
        const cDamageMsg* pDamageMsg = damageArray[i];
        if (pDamageMsg == nullptr) {
            continue;
        }
        cHitInfoAfter hitInfo;
        hitInfo.makeInfoFromDmMsg(pDamageMsg, mpModel);
        executeCalcDamageCore(hitInfo);
        if (hitInfo.mResultBounusType == nObjCollision::RESULT_BONOUS_RAGE_SHRINK_BOUNUS) {
            mShrinkBounusInfo.setInfo(pDamageMsg);
        }
    }
    if (mResultBounusPriority == nObjCollision::RESULT_BONOUS_PRIORITY_SHRINK) {
        executeBounusDamage();
    }
    mShrinkBounusInfo.clear();
    setResultBounusPriority(nObjCollision::RESULT_BONOUS_PRIORITY_NONE);
}

void cpHpDamageCtrl::requestCallBackDie(cHitInfoAfter* pHitInfo) {
    if (!mIsRequestDie) {
        return;
    }
    if (isDead()) {
        return;
    }
    if (mpModel == nullptr || !mpModel->isMaster()) {
        return;
    }
    cheatCheckCallbackDie();
    cParentRegionStatus* pMainRegion = findParentRegionFromNo(0);
    if (pMainRegion != nullptr) {
        pMainRegion->setHp(0);
        pMainRegion->setIsDead(true);
    }
    callbackAbilityEffect(pHitInfo);
    cUnitDieInfo dieInfo;
    dieInfo.setHitInfo(pHitInfo);
    callbackDie(dieInfo);
    mIsRequestDie = false;
}

void cpHpDamageCtrl::executeCalcDamageCore(cHitInfoAfter& hitInfo) {
    cpObjCollisionBase* pObjCollision = mpModel->getObjCollisionPtr();
    if (pObjCollision == nullptr) {
        return;
    }
    if (hitInfo.mCommonInfo.mpAttackParam == nullptr) {
        return;
    }
    if (hitInfo.mCommonInfo.mpDfdCollNode == nullptr) {
        return;
    }
    u32 AtkAttr = 0;
    u32 DfdAttr = 0;
    u32 colFlag = pObjCollision->getFlag();
    if (hitInfo.mCommonInfo.getAttckerPtr() != nullptr) {
        AtkAttr = hitInfo.mCommonInfo.mAttackAttr;
    }
    if (hitInfo.mCommonInfo.mpDfdModel != nullptr) {
        DfdAttr = hitInfo.mCommonInfo.mpDfdModel->replaceCollisionAttr(hitInfo.mCommonInfo.mpDfdCollNode->getAttr(), hitInfo.mCommonInfo.mpDfdCollNode);
    }
    if ((AtkAttr & 0x400) != 0 && (DfdAttr & 0x100) != 0 && (colFlag == 4) == false) {
        mpModel->callbackHealedAfter(&hitInfo);
    }
    if ((AtkAttr & 3) != 0 && (DfdAttr & 4) != 0 && (colFlag == 2) == false) {
        mpModel->callbackDamageAfter(&hitInfo);
    }
}

void cpHpDamageCtrl::registAbsorpReqMsg(const nObjCondition::stHolyAbsorpReqMsg& srcMsg) {
    for (u32 i = 0; i < mAbsorpReqArray.size(); i++) {
        if (mAbsorpReqArray[i].isSeted()) {
            continue;
        }
        mAbsorpReqArray[i].setReqMsg(srcMsg);
        break;
    }
}

void cpHpDamageCtrl::receiveAbsorpReqNetMsg(const nObjCondition::stHolyAbsorpReqMsg& srcMsg) {
    registAbsorpReqMsg(srcMsg);
}

void cpHpDamageCtrl::registSoulAbsorpReqMsg(const nObjCondition::stHolyAbsorpReqMsg& srcMsg) {
    for (u32 i = 0; i < mSoulAbsorpReqArray.size(); i++) {
        if (mSoulAbsorpReqArray[i].isSeted()) {
            continue;
        }
        mSoulAbsorpReqArray[i].setReqMsg(srcMsg);
        break;
    }
}

void cpHpDamageCtrl::receiveSoulAbsorpReqNetMsg(const nObjCondition::stHolyAbsorpReqMsg& srcMsg) {
    registSoulAbsorpReqMsg(srcMsg);
}

void cpHpDamageCtrl::playDamageSe(cHitInfoAfter* pHitInfo) {
    if (mpModel == nullptr || pHitInfo == nullptr) {
        return;
    }
    nObjCollision::UNIT_INV_THROUGH_TYPE invThroughType = nObjCollision::INV_THROUGH_TYPE_NONE;
    if (pHitInfo->checkAttackParamGuard(nObjCollision::GUARD_ANGLE_NO_GUARD)) {
        invThroughType = nObjCollision::INV_THROUGH_TYPE_NO_GUARD;
    }
    if (mpModel != nullptr && mpModel->isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_HIT_SE_EFF, invThroughType)) {
        return;
    }
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    const cChildRegionStatus* pRegion = pHitInfo->mCommonInfo.mpChildRegion;
    uDDOModel* pAttacker = pHitInfo->mCommonInfo.getAttckerPtr();
    uDDOModel* pDefender = pHitInfo->mCommonInfo.mpDfdModel;
    if (pAttackParam == nullptr || pRegion == nullptr || pAttacker == nullptr) {
        return;
    }
    cDamageSeInfo seInfo;
    seInfo.mpAttacker = pAttacker;
    seInfo.mpDefender = pDefender;
    seInfo.mAttackType = pAttackParam->mAttackType2;
    seInfo.mSurfaceType = pRegion->mSurface;
    if (pDefender->isAbnormalConditionActive(nObjCondition::OCD_BAD_FREEZE)) {
        seInfo.mSurfaceType = nRegionStatus::SURFACE_ICE;
    }
    if (pDefender->isEnemy() || pDefender->isHumanEnemy()) {
        if (pDefender->isAbnormalConditionActive(nObjCondition::OCD_BAD_STONE)) {
            seInfo.mSurfaceType = nRegionStatus::SURFACE_STONE;
        }
        if (pDefender->isAbnormalConditionActive(nObjCondition::OCD_BAD_GOLD)) {
            seInfo.mSurfaceType = nRegionStatus::SURFACE_GOLD;
        }
    }
    seInfo.mIsDownWeakRegion = pRegion->mIsDownWeakRegion;
    if (pAttackParam->mEffectAngle2 == 9) {
        seInfo.mIsThrust = true;
    }
    seInfo.mAttackReactionType = pHitInfo->mHpDamageInfo.mAttackReactionType;
    seInfo.mAttackLevel = pAttackParam->mSeSize2;
    seInfo.mIsNoDamage = pHitInfo->mHpDamageInfo.mIsRelustNoDamage;
    seInfo.mHitPos = pHitInfo->mLocalInfo.getHitPos();
    if (pHitInfo->mCommonInfo.mpDfdCollGeom != nullptr) {
        seInfo.mJointNo = pHitInfo->mCommonInfo.mpDfdCollGeom->mJnt0;
    }
    switch (pAttackParam->mWepCategory2) {
    case 1:
        seInfo.mWeaponCategory = 1;
        break;
    case 2:
        seInfo.mWeaponCategory = 2;
        break;
    }
    seInfo.mAttackerType = seInfo.getUnitType(pAttacker, pHitInfo->mCommonInfo.mIsAttackerShl);
    seInfo.mDefenderType = seInfo.getUnitType(pDefender, false);
    seInfo.mpAttackerOwner = seInfo.mpDefenderOwner = nullptr;
    if (pHitInfo->mCommonInfo.mIsAttackerShl) {
        seInfo.mAttackerBodySize = 1;
    } else {
        cContextInterface& pContext = pAttacker->getContextInterface();
        seInfo.mAttackerBodySize = pContext.getBodySize();
    }
    seInfo.mElementType = pHitInfo->mOcdDamageInfo.mElementResultType;
    seInfo.mSeType = pAttackParam->mSeType2;
    if (pAttackParam->mSeFlag2 & 1) {
        seInfo.mIsNonePhysSe = true;
    }
    if (pAttackParam->mSeFlag2 & 2) {
        seInfo.mIsNoneElementSe = true;
    }
    pAttacker->makeHitSeInfo_Attack(&seInfo);
    callDamageSe(&seInfo);
    if (seInfo.mAttackerType == cDamageSeInfo::TYPE_PLAYER_MYSELF || (seInfo.mAttackerType == cDamageSeInfo::TYPE_SHELL && pAttacker->isPlayer() && pAttacker->isMaster())) {
        if (!seInfo.mIsNonePhysSe) {
            callDamageAtkSe(&seInfo);
        }
    }
}

void cpHpDamageCtrl::callDamageSe(const cDamageSeInfo* pSeInfo) const {
    if (pSeInfo == nullptr || pSeInfo->mIsNonePhysSe) {
        return;
    }
    rSoundRequest* pRes = nullptr;
    rSoundHitInfo::cSoundHitInfo* pData = static_cast<sSoundExt*>(sSound::getInstance())->getHitSeTableResource(pSeInfo->mWeaponType, pSeInfo->mAttackType, pSeInfo->mAttackLevel, pSeInfo->mAttackReactionType, pSeInfo->mEnemyWeaponType, pSeInfo->mIsThrust);
    if (pData == nullptr) {
        return;
    }
    s32 reqNo = -1;
    s32 elementReqNo = -1;
    switch (pSeInfo->mElementType) {
    case nDDOGame::ELEMENT_TYPE_FIRE:
        elementReqNo = pData->getEtc00();
        break;
    case nDDOGame::ELEMENT_TYPE_ICE:
        elementReqNo = pData->getEtc00() + 1;
        break;
    case nDDOGame::ELEMENT_TYPE_THUNDER:
        elementReqNo = pData->getEtc00() + 2;
        break;
    case nDDOGame::ELEMENT_TYPE_HOLY:
        elementReqNo = pData->getEtc00() + 3;
        break;
    case nDDOGame::ELEMENT_TYPE_DARK:
        elementReqNo = pData->getEtc00() + 4;
        break;
    default:
        break;
    }
    switch (pSeInfo->mSurfaceType) {
    case 0:
        reqNo = pData->getWater();
        break;
    case 1:
        reqNo = pData->getBody();
        break;
    case 4:
        reqNo = pData->getStone();
        break;
    case 6:
        reqNo = pData->getSmoke();
        break;
    case 7:
        reqNo = pData->getAalche();
        break;
    case 3:
        reqNo = pData->getWood();
        break;
    case 2:
        reqNo = pData->getBone();
        break;
    case 5:
        reqNo = pData->getIron();
        break;
    case 10:
        reqNo = pData->getIce();
        break;
    case 8:
        reqNo = pData->getWeek1();
        break;
    case 9:
        reqNo = pData->getWeek2();
        break;
    case 11:
        reqNo = pData->getEtc03();
        break;
    default:
        break;
    }
    cpMotionSe* pCpMotSe = mpModel->mpMotionSe;
    if (pCpMotSe == nullptr) {
        return;
    }
    if (pSeInfo->mEnemyWeaponType != 0xffffffff) {
        pRes = pCpMotSe->getRequest(0);
        if (pRes != nullptr && pRes->getElement(reqNo) == nullptr) {
            pRes = static_cast<sSoundExt*>(sSound::getInstance())->getHitSeSrqResource(1);
        }
    } else {
        pRes = pCpMotSe->getRequest(0);
        if (pRes != nullptr && pRes->getElement(reqNo) == nullptr) {
            pRes = static_cast<sSoundExt*>(sSound::getInstance())->getHitSeSrqResource(pSeInfo->mSurfaceType);
        }
    }
    uDDOModel* pSeOwner = pSeInfo->mpAttacker;
    if (pSeInfo->mpDefender != nullptr && pSeInfo->mpDefender->isKindOf(uHuman::DTI)) {
        if (pSeInfo->mpDefender->isMyPlayer() || pSeInfo->mpDefender->isPawn() || !(pSeInfo->mpDefender->isNpc() || pSeInfo->mpDefender->isHumanEnemy())) {
            pSeOwner = pSeInfo->mpDefender;
        }
    }
    if (reqNo != -1) {
        if (pRes != nullptr) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, reqNo, pSeOwner, mpModel, pSeInfo->mJointNo);
        } else {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pCpMotSe->getRequest(0), reqNo, pSeOwner, mpModel, pSeInfo->mJointNo);
        }
    }
    if (elementReqNo != -1) {
        pRes = static_cast<sSoundExt*>(sSound::getInstance())->getHitEnchantResource();
        if (pRes != nullptr) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, elementReqNo, pSeOwner, mpModel, pSeInfo->mJointNo);
        }
    }
}

void cpHpDamageCtrl::playDamageEff(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr || pHitInfo->mCommonInfo.mpDfdModel == nullptr) {
        return;
    }
    if (mpModel != nullptr && mpModel->isDamageAttrActive(0x100000)) {
        return;
    }
    cDamageEffInfo effInfo;
    makeDamageEffectInfo(pHitInfo, &effInfo);
    static_cast<sEffectExt*>(sEffect::getInstance())->setDamageEffect(&effInfo);
}

void cpHpDamageCtrl::makeDamageEffectInfo(cHitInfoAfter* pHitInfo, cDamageEffInfo* pEffInfo) {
    if (pHitInfo == nullptr || pEffInfo == nullptr) {
        return;
    }
    
    uDDOModel* pAttacker = pHitInfo->mCommonInfo.getAttckerPtr();
    uDDOModel* pReceiver = pHitInfo->mCommonInfo.mpDfdModel;
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    const cChildRegionStatus* pRegionC = pHitInfo->mCommonInfo.mpChildRegion;
    
    u32 attackTypeEff = 0;
    s32 jointNo = 0;
    u32 surfaceType = 0;
    MtVector3 jointOffset;
    
    if (pReceiver == nullptr) {
        return;
    }
    
    if (pAttackParam != nullptr) {
        attackTypeEff = pAttackParam->mEffectType2;
        if (pHitInfo->checkAttackParamFlag(0x2000)) {
            pEffInfo->mIsArrow = true;
        }
    }
    
    if (pHitInfo->mCommonInfo.mpDfdCollGeom != nullptr) {
        jointNo = pHitInfo->mCommonInfo.mpDfdCollGeom->mJnt0;
    }
    
    MtVector3 worldPos(MtVector3::Zero);
    if (jointNo == -1) {
        worldPos = pReceiver->getWorldPos();
    } else {
        const uModel::Joint* pJoint = pReceiver->getJointFromNo(jointNo);
        if (pJoint != nullptr) {
            worldPos = pJoint->getWorldPos();
        }
    }
    
    jointOffset = pHitInfo->mLocalInfo.getHitPos() - worldPos;
    
    if (pRegionC != nullptr) {
        surfaceType = pHitInfo->mCommonInfo.mpChildRegion->mSurface;
        if (pReceiver->isAbnormalConditionActive(0x100d)) {
            surfaceType = 0xa;
        }
        if (pReceiver->isEnemy() || pReceiver->isHumanEnemy()) {
            if (pReceiver->isAbnormalConditionActive(0x100a)) {
                surfaceType = 4;
            }
            if (pReceiver->isAbnormalConditionActive(0x100b)) {
                surfaceType = 7;
            }
        }
        pEffInfo->mIsDownWeakRegion = pHitInfo->mCommonInfo.mpChildRegion->mIsDownWeakRegion;
        u32 physType = pAttackParam->mAttackType2;
        nDDOGame::ELEMENT_TYPE elementType = pHitInfo->mOcdDamageInfo.mElementResultType;
        pEffInfo->mDamageRatePhys = pRegionC->mAttackTolerance[physType];
        pEffInfo->mDamageRatemagic = pRegionC->mMagicTolerance[elementType];
    }
    
    pEffInfo->mpAttacker = pAttacker;
    pEffInfo->mpReceiver = pReceiver;
    pEffInfo->mPhysTypeEff = attackTypeEff;
    pEffInfo->mJointNo = jointNo;
    pEffInfo->mSurfaceType = surfaceType;
    pEffInfo->mHitPos = pHitInfo->mLocalInfo.getHitPos();
    pEffInfo->mHitNormal = pHitInfo->mCommonInfo.mDamageDir;
    pEffInfo->mOffsetFromJoint = jointOffset;
    pEffInfo->mElemntType = pHitInfo->mOcdDamageInfo.mElementResultType;
    
    if (pHitInfo->mCommonInfo.mpAttackParam != nullptr) {
        pEffInfo->mEffectAngle = pHitInfo->mCommonInfo.mpAttackParam->mEffectAngle2;
        pEffInfo->mEffectFlag = pHitInfo->mCommonInfo.mpAttackParam->mEffectFlag2;
    }
}

void cpHpDamageCtrl::dispDamageGUI(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr || mpModel == nullptr) {
        return;
    }
    if (pHitInfo->mCommonInfo.mpAttackParam == nullptr) {
        return;
    }
    const bool is_pl_yusaburi = (pHitInfo->mCommonInfo.mpAttackParam->mAttackID == 8);
    if (!is_pl_yusaburi) {
        if ((pHitInfo->mCommonInfo.mpAttackParam->mFlag3 & 0x8000ULL) != 0) {
            return;
        }
        nObjCollision::UNIT_INV_THROUGH_TYPE invThroughType = nObjCollision::INV_THROUGH_TYPE_NONE;
        if (pHitInfo->checkAttackParamGuard(nObjCollision::GUARD_ANGLE_NO_GUARD)) {
            invThroughType = nObjCollision::INV_THROUGH_TYPE_NO_GUARD;
        }
        if (mpModel != nullptr && mpModel->isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_DAMAGE_GUI, invThroughType)) {
            return;
        }
    }
    bool is_disp_damage_gui = false;
    uDDOModel* const damage_model = pHitInfo->mCommonInfo.mpDfdModel;
    const nGUIExt::DAMAGE_UI_MODEL_TYPE damage_model_type = cGUIUtility::GetDamageUiModelType(damage_model);
    uDDOModel* const attack_model = cGUIUtility::GetDamageUiAttackerModel(*pHitInfo);
    nGUIExt::DAMAGE_UI_MODEL_TYPE attack_model_type = cGUIUtility::GetDamageUiModelType(attack_model);
    if (attack_model_type == nGUIExt::DAMAGE_UI_MODEL_OTHER) {
        if (attack_model != nullptr && attack_model->isOmModel()) {
            uOmModel* const om = static_cast<uOmModel*>(attack_model);
            uPlayer* const attack_player = om->mpuAtkPL;
            if (attack_player != nullptr) {
                attack_model_type = attack_player->isMaster() ? nGUIExt::DAMAGE_UI_MODEL_ME : nGUIExt::DAMAGE_UI_MODEL_PARTY;
            }
        }
    }
    if (!is_pl_yusaburi) {
        switch (damage_model_type) {
        case nGUIExt::DAMAGE_UI_MODEL_ME:
            is_disp_damage_gui = true;
            break;
        case nGUIExt::DAMAGE_UI_MODEL_PARTY:
            is_disp_damage_gui = false;
            break;
        case nGUIExt::DAMAGE_UI_MODEL_ENEMY:
            switch (attack_model_type) {
            case nGUIExt::DAMAGE_UI_MODEL_ME:
                is_disp_damage_gui = true;
                break;
            case nGUIExt::DAMAGE_UI_MODEL_PARTY:
            case nGUIExt::DAMAGE_UI_MODEL_ENEMY:
            case nGUIExt::DAMAGE_UI_MODEL_OTHER:
            default:
                is_disp_damage_gui = false;
                break;
            }
            break;
        default:
            break;
        }
    }
    const f32 damage_gui = pHitInfo->mHpDamageInfo.mDamageGui;
    if (is_disp_damage_gui && damage_gui >= 0.0f) {
        u16 uDmgUIF = 0;
        nObjCollision::UNIT_INV_THROUGH_TYPE invThroughType = nObjCollision::INV_THROUGH_TYPE_NONE;
        if (pHitInfo->checkAttackParamGuard(nObjCollision::GUARD_ANGLE_NO_GUARD)) {
            invThroughType = nObjCollision::INV_THROUGH_TYPE_NO_GUARD;
        }
        if (damage_model != nullptr && damage_model->isDamageAttrActive_Through(nObjCollision::DAMAGE_INV_DAMAGE_UI, invThroughType)) {
            uDmgUIF |= 0x8;
        } else if (pHitInfo->isWeakRegionDamage()) {
            uDmgUIF |= 0x2;
        }
        switch (damage_model_type) {
        case nGUIExt::DAMAGE_UI_MODEL_PARTY:
            uDmgUIF |= 0x20;
            break;
        case nGUIExt::DAMAGE_UI_MODEL_ENEMY:
            uDmgUIF |= 0x1;
            break;
        default:
            break;
        }
        const MtVector3& HitPos = pHitInfo->mLocalInfo.getHitPos();
        static_cast<sGUIExt*>(sGUI::getInstance())->generateDamageUI(0, static_cast<s32>(damage_gui), 1.0f, uDmgUIF, &HitPos);
    }
    const bool is_my_player_attack = (attack_model_type == nGUIExt::DAMAGE_UI_MODEL_ME);
    if (mpModel->isCtrlEnemy() && mpModel->isEnemy()) {
        static_cast<sGUIExt*>(sGUI::getInstance())->attachGaugeEnemyBoss(static_cast<uCharacter*>(mpModel), !is_my_player_attack);
    }
    if (is_my_player_attack && mpModel->isCtrlEnemy() && (mpModel->isEnemy() || mpModel->isHumanEnemy())) {
        uCharacter* const character = static_cast<uCharacter*>(mpModel);
        if (character != nullptr) {
            character->startForceDispGaugeEnemy();
        }
    }
}

void cpHpDamageCtrl::callbackHealedAfter_make(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    uDDOModel* pAttacker = pHitInfo->mCommonInfo.getAttckerPtr();
    if (pAttacker == nullptr) {
        return;
    }
    uDDOModel* pDefender = pHitInfo->mCommonInfo.mpDfdModel;
    if (pDefender == nullptr) {
        return;
    }
    pHitInfo->mHealedInfo.mMagicBase = cContextInterface::getAttackBaseMagic(pAttacker->mContextInterface.mpContextInstance, pAttacker->mContextInterface.mpContextCharacter);
    pHitInfo->mHealedInfo.mMagicWep = cContextInterface::getAttackWepMagic(pAttacker->mContextInterface.mpContextInstance, pAttacker->mContextInterface.mpContextCharacter);
    pAttacker->makeHealedAttackInfo(pHitInfo);
    pDefender->makeHealedDefenceInfo(pHitInfo);
    if (pHitInfo->mCommonInfo.mIsAttackerShl) {
        pAttacker->makeBlowShrinkAttackInfoShl(&pHitInfo->mBlowShrinkDmInfo, pAttacker, pDefender, pHitInfo->mCommonInfo.mAtkAdjustUniqueId);
    } else {
        pAttacker->makeBlowShrinkAttackInfo(&pHitInfo->mBlowShrinkDmInfo, pAttacker, pDefender, pHitInfo->mCommonInfo.mAtkAdjustUniqueId);
    }
    makePawnHealAdj(pHitInfo);
}

void cpHpDamageCtrl::makePawnHealAdj(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    uDDOModel* pAttacker = pHitInfo->mCommonInfo.getAttckerPtr();
    if (pAttacker == nullptr) {
        return;
    }
    uDDOModel* pDefender = pHitInfo->mCommonInfo.mpDfdModel;
    if (pDefender == nullptr) {
        return;
    }
    if (pAttacker->mIsPawn) {
        uHuman* pHuman = static_cast<uHuman*>(pAttacker);
        if (pHuman->mpContextPlayerInfo != nullptr) {
            sObjCollision::getInstance()->getDmJobPawnAdjParam(static_cast<nHuman::JOB_ENUM>(pHuman->mpContextPlayerInfo->mCurrentJob_pri));
        } else {
            sObjCollision::getInstance()->getDmJobPawnAdjParam(nHuman::JOB_ID_NONE);
        }
        sObjCollision* t0 = sObjCollision::getInstance();
        const cDmLvPawnAdjParam* pDmLvPawnAdjParam = t0->getDmLvPawnAdjParam(pAttacker->getLv());
        f32 t1 = sObjCollision::getInstance()->getPawnConstantParam(sObjCollision::PAWN_CONSTANT_HP_HEAL);
        f32 healConstantWep = sObjCollision::getInstance()->getPawnConstantParam(sObjCollision::PAWN_CONSTANT_HP_HEAL_WEP);
        if (pDmLvPawnAdjParam != nullptr) {
            f32 lvAdjBase = pDmLvPawnAdjParam->mLvAdjRateBase;
            const f32 t2 = pDmLvPawnAdjParam->mLvAdjRateWep;
            pHitInfo->mHealedInfo.mPawnAdjMagicBase = lvAdjBase * t1;
            pHitInfo->mHealedInfo.mPawnAdjMagicWep = t2 * healConstantWep;
        } else {
            pHitInfo->mHealedInfo.mPawnAdjMagicBase = 0.0f * t1;
            pHitInfo->mHealedInfo.mPawnAdjMagicWep = 0.0f * healConstantWep;
        }
    }
    makePawnShrinkBlowAdj(pHitInfo->mBlowShrinkDmInfo, *pAttacker, *pDefender);
}

void cpHpDamageCtrl::callbackHealedAfter_calc(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    uDDOModel* pAttacker = pHitInfo->mCommonInfo.getAttckerPtr();
    uDDOModel* pDefender = pHitInfo->mCommonInfo.mpDfdModel;
    if (pAttacker == nullptr || pDefender == nullptr) {
        return;
    }
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    if (pAttackParam == nullptr) {
        return;
    }
    calcPrepareCommon(pHitInfo);
    f32 magicBase = pHitInfo->mHealedInfo.mMagicBase;
    f32 magicWep = pHitInfo->mBlowShrinkDmInfo.mBlowWep;
    magicBase += pHitInfo->mHealedInfo.mPawnAdjMagicBase;
    magicWep += pHitInfo->mHealedInfo.mPawnAdjMagicWep;
    const cDmJobAdjParam* pJobAdj = pHitInfo->mCommonInfo.mpAtkDmJobAdjParam;
    if (pJobAdj != nullptr) {
        magicBase += pJobAdj->mHealBaseMagicAdjAdd;
        magicBase *= pJobAdj->mHealBaseMagicAdjMulti;
        magicWep += pJobAdj->mHealWepMagicAdjAdd;
        magicWep *= pJobAdj->mHealWepMagicAdjMulti;
    }
    f32 magic = magicWep + magicBase;
    f32 hpHealBase = magic * pAttackParam->mHpUpRate;
    hpHealBase += pAttackParam->mHpUp;
    f32 hpAttackAdj = calcHpHealAttackAdj(pHitInfo);
    f32 hpDefenceAdj = calcHpHealDefenceAdj(pHitInfo);
    f32 hpHeal = hpHealBase * hpAttackAdj * hpDefenceAdj;
    f32 staminaHealBase = magic * pAttackParam->mStaminaUpRate;
    staminaHealBase += pAttackParam->mStaminaUp;
    f32 staminaAttackAdj = calcStaminaHealAttackAdj(pHitInfo);
    f32 staminaDefenceAdj = calcStaminaHealDefenceAdj(pHitInfo);
    f32 staminaHeal = staminaHealBase * staminaAttackAdj * staminaDefenceAdj;
    pHitInfo->mHealedInfo.mHpHealVal = hpHeal;
    pHitInfo->mHealedInfo.mStaminaHealVal = staminaHeal;
}

f32 cpHpDamageCtrl::calcHpHealAttackAdj(cHitInfoAfter* pHitInfo) {
    f32 hpAttackAdj = 0.0f;
    for (u32 i = 0; i < nObjCollision::HP_HEAL_ATTACK_ADJ_TYPE_NUM; i++) {
        f32 adj = pHitInfo->mHealedInfo.getHpHealAttackAdj((nObjCollision::HP_HEAL_ATTACK_ADJ_TYPE)i);
        f32 max = sObjCollision::getInstance()->getHpHealAtkAdjMax((nObjCollision::HP_HEAL_ATTACK_ADJ_TYPE)i);
        f32 min = sObjCollision::getInstance()->getHpHealAtkAdjMin((nObjCollision::HP_HEAL_ATTACK_ADJ_TYPE)i);
        if (adj > max) {
            adj = max;
        }
        if (adj < min) {
            adj = min;
        }
        hpAttackAdj += adj;
    }
    f32 max = sObjCollision::getInstance()->getHpHealAtkAdjMax(nObjCollision::HP_HEAL_ATTACK_ADJ_SUM);
    f32 min = sObjCollision::getInstance()->getHpHealAtkAdjMin(nObjCollision::HP_HEAL_ATTACK_ADJ_SUM);
    if (hpAttackAdj > max) {
        hpAttackAdj = max;
    }
    if (hpAttackAdj < min) {
        hpAttackAdj = min;
    }
    hpAttackAdj += 1.0f;
    if (hpAttackAdj < 1.1920929e-07f) {
        hpAttackAdj = 0.0f;
    }
    return hpAttackAdj;
}

f32 cpHpDamageCtrl::calcHpHealDefenceAdj(cHitInfoAfter* pHitInfo) {
    f32 hpDefenceAdj = 0.0f;
    for (u32 i = 0; i < nObjCollision::HP_HEAL_DEFENCE_ADJ_TYPE_NUM; i++) {
        f32 adj = pHitInfo->mHealedInfo.getHpHealDefenceAdj(static_cast<nObjCollision::HP_HEAL_DEFENCE_ADJ_TYPE>(i));
        f32 max = sObjCollision::getInstance()->getHpHealDefAdjMax(static_cast<nObjCollision::HP_HEAL_DEFENCE_ADJ_TYPE>(i));
        f32 min = sObjCollision::getInstance()->getHpHealDefAdjMin(static_cast<nObjCollision::HP_HEAL_DEFENCE_ADJ_TYPE>(i));
        if (adj > max) {
            adj = max;
        }
        if (adj < min) {
            adj = min;
        }
        hpDefenceAdj += adj;
    }
    f32 max = sObjCollision::getInstance()->getHpHealDefAdjMax(nObjCollision::HP_HEAL_DEFENCE_ADJ_SUM);
    f32 min = sObjCollision::getInstance()->getHpHealDefAdjMin(nObjCollision::HP_HEAL_DEFENCE_ADJ_SUM);
    if (hpDefenceAdj > max) {
        hpDefenceAdj = max;
    }
    if (hpDefenceAdj < min) {
        hpDefenceAdj = min;
    }
    hpDefenceAdj += 1.0f;
    if (hpDefenceAdj < FLT_EPSILON) {
        hpDefenceAdj = 0.0f;
    }
    return hpDefenceAdj;
}

f32 cpHpDamageCtrl::calcStaminaHealAttackAdj(cHitInfoAfter* pHitInfo) {
    f32 staminaAttackAdj = 0.0f;
    for (u32 i = 0; i < nObjCollision::STAMINA_HEAL_ATTACK_ADJ_TYPE_NUM; i++) {
        f32 adj = pHitInfo->mHealedInfo.getStaminaHealAttackAdj((nObjCollision::STAMINA_HEAL_ATTACK_ADJ_TYPE)i);
        f32 max = sObjCollision::getInstance()->getStaminaHealAtkAdjMax((nObjCollision::STAMINA_HEAL_ATTACK_ADJ_TYPE)i);
        f32 min = sObjCollision::getInstance()->getStaminaHealAtkAdjMin((nObjCollision::STAMINA_HEAL_ATTACK_ADJ_TYPE)i);
        if (adj > max) {
            adj = max;
        }
        if (adj < min) {
            adj = min;
        }
        staminaAttackAdj += adj;
    }
    f32 max = sObjCollision::getInstance()->getStaminaHealAtkAdjMax(nObjCollision::STAMINA_HEAL_ATTACK_ADJ_SUM);
    f32 min = sObjCollision::getInstance()->getStaminaHealAtkAdjMin(nObjCollision::STAMINA_HEAL_ATTACK_ADJ_SUM);
    if (staminaAttackAdj > max) {
        staminaAttackAdj = max;
    }
    if (staminaAttackAdj < min) {
        staminaAttackAdj = min;
    }
    staminaAttackAdj += 1.0f;
    if (staminaAttackAdj < 1.1920929e-07f) {
        staminaAttackAdj = 0.0f;
    }
    return staminaAttackAdj;
}

f32 cpHpDamageCtrl::calcStaminaHealDefenceAdj(cHitInfoAfter* pHitInfo) {
    f32 staminaDefenceAdj = 0.0f;
    for (u32 i = 0; i < nObjCollision::STAMINA_HEAL_DEFENCE_ADJ_TYPE_NUM; i++) {
        f32 adj = pHitInfo->mHealedInfo.getStaminaHealDefenceAdj((nObjCollision::STAMINA_HEAL_DEFENCE_ADJ_TYPE)i);
        f32 max = sObjCollision::getInstance()->getStaminaHealDefAdjMax((nObjCollision::STAMINA_HEAL_DEFENCE_ADJ_TYPE)i);
        f32 min = sObjCollision::getInstance()->getStaminaHealDefAdjMin((nObjCollision::STAMINA_HEAL_DEFENCE_ADJ_TYPE)i);
        if (adj > max) {
            adj = max;
        }
        if (adj < min) {
            adj = min;
        }
        staminaDefenceAdj += adj;
    }
    f32 max = sObjCollision::getInstance()->getStaminaHealDefAdjMax(nObjCollision::STAMINA_HEAL_DEFENCE_ADJ_SUM);
    f32 min = sObjCollision::getInstance()->getStaminaHealDefAdjMin(nObjCollision::STAMINA_HEAL_DEFENCE_ADJ_SUM);
    if (staminaDefenceAdj > max) {
        staminaDefenceAdj = max;
    }
    if (staminaDefenceAdj < min) {
        staminaDefenceAdj = min;
    }
    staminaDefenceAdj += 1.0f;
    if (staminaDefenceAdj < 1.1920929e-07f) {
        staminaDefenceAdj = 0.0f;
    }
    return staminaDefenceAdj;
}

void cpHpDamageCtrl::checkReplaceInfo(cHitInfoAfter& HitInfo) {
    if (HitInfo.mCommonInfo.mpAttackParam != nullptr) {
        if (HitInfo.mCommonInfo.mpAttackParam->mAttackID == 19) {
            u32 v0_0 = mParentRegionStatusArray.mLength;
            if (v0_0 != 0) {
                MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
                for (unsigned int i0_2 = 0;;) {
                    if (v0_1[i0_2] != nullptr) {
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 0) {
                            HitInfo.mCommonInfo.mpParentRegion[1] = static_cast<cParentRegionStatus*>(v0_1[i0_2]);
                            return;
                        }
                    }
                    if ((i0_2 + 1u) < v0_0) {
                        i0_2 = i0_2 + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

void cpHpDamageCtrl::callbackDamageAfter_make(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    uDDOModel* pAttacker = pHitInfo->mCommonInfo.getAttckerPtr();
    if (pAttacker == nullptr) {
        return;
    }
    uDDOModel* pDefender = pHitInfo->mCommonInfo.mpDfdModel;
    if (pDefender == nullptr) {
        return;
    }
    makeDamageAdj(pHitInfo);
    if (pHitInfo->mCommonInfo.mIsAttackerShl) {
        pAttacker->makeShlDamageAttackInfo(pHitInfo);
        pAttacker->makeBlowShrinkAttackInfoShl(&pHitInfo->mBlowShrinkDmInfo, pAttacker, pDefender, pHitInfo->mCommonInfo.mAtkAdjustUniqueId);
    } else {
        pAttacker->makeDamageAttackInfo(pHitInfo);
        pAttacker->makeBlowShrinkAttackInfo(&pHitInfo->mBlowShrinkDmInfo, pAttacker, pDefender, pHitInfo->mCommonInfo.mAtkAdjustUniqueId);
    }
    pDefender->makeDamageDefenceInfo(pHitInfo);
    pDefender->makeBlowShrinkDefenceInfo(pHitInfo);
    makePawnDamageAdj(pHitInfo);
}

void cpHpDamageCtrl::makeDamageAdj(cHitInfoAfter* pHitInfo) {
    uDDOModel* pAttacker = pHitInfo->mCommonInfo.getAttckerPtr();
    if (pAttacker == nullptr) {
        return;
    }
    uDDOModel* pDefender = pHitInfo->mCommonInfo.mpDfdModel;
    if (pDefender == nullptr) {
        return;
    }
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    if (pAttackParam == nullptr) {
        return;
    }
    const cChildRegionStatus* pRegion = pHitInfo->mCommonInfo.mpChildRegion;
    if (pRegion == nullptr) {
        return;
    }
    if ((pAttackParam->mClimbAttackFlag2 & 1) != 0) {
        if (pRegion->mIsClimbBonus) {
            pHitInfo->mHpDamageInfo.addDamageAttackAdj(nObjCollision::HP_DAMAGE_ATTACK_ADJ_STATUS, pAttackParam->mClimbBonusRate);
            pHitInfo->mBlowShrinkDmInfo.mShrinkAttackAdj[3] = pAttackParam->mClimbBonusRateShrink + pHitInfo->mBlowShrinkDmInfo.mShrinkAttackAdj[3];
            pHitInfo->mBlowShrinkDmInfo.mBlowAttackAdj[3] = pAttackParam->mClimbBonusRateBlow + pHitInfo->mBlowShrinkDmInfo.mBlowAttackAdj[3];
            pHitInfo->mBlowShrinkDmInfo.mShakeAttackAdj[3] = pAttackParam->mClimbBonusRateShake + pHitInfo->mBlowShrinkDmInfo.mShakeAttackAdj[3];
            pHitInfo->mBlowShrinkDmInfo.mDownAttackAdj[3] = pAttackParam->mClimbBonusRateDown + pHitInfo->mBlowShrinkDmInfo.mDownAttackAdj[3];
        }
    }
    if ((pAttackParam->mCatchFlag2 & 1) == 0) {
        return;
    }
    if (pDefender->getCatchType() == nCatch::CATCH_TYPE_NOTHING) {
        return;
    }
    sObjCollision* t0 = sObjCollision::getInstance();
    f32 dmRate = t0->getCaughtDamageRate(pDefender->getCatchType());
    pHitInfo->mHpDamageInfo.addDamageAttackAdj(nObjCollision::HP_DAMAGE_ATTACK_ADJ_STATUS, dmRate);
}

void cpHpDamageCtrl::makePawnDamageAdj(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    uDDOModel* pAttacker = pHitInfo->mCommonInfo.getAttckerPtr();
    uDDOModel* pDefender = pHitInfo->mCommonInfo.mpDfdModel;
    if (pAttacker == nullptr || pDefender == nullptr) {
        return;
    }
    bool isAttackOn = pAttacker->isPawn();
    bool isDefenceOn = pDefender->isPawn();
    cHpDamageInfo& hpDamageInfo = pHitInfo->mHpDamageInfo;
    cBlowShrinkDmInfo& blowShrinkDmInfo = pHitInfo->mBlowShrinkDmInfo;
    if (isAttackOn) {
        uHuman* pHuman = static_cast<uHuman*>(pAttacker);
        const cDmJobPawnAdjParam* pJobPawnAdjParam = sObjCollision::getInstance()->getDmJobPawnAdjParam(pHuman->getJob());
        const cDmLvPawnAdjParam* pDmLvPawnAdjParam = sObjCollision::getInstance()->getDmLvPawnAdjParam(pAttacker->getLv());
        f32 basePhysAdj = 0.0f;
        f32 baseMagicAdj = 0.0f;
        f32 lvAdjBase = 0.0f;
        f32 lvAdjWep = 0.0f;
        f32 atDmConstant = sObjCollision::getInstance()->getPawnConstantParam(sObjCollision::PAWN_CONSTANT_ATDMRATE);
        if (pJobPawnAdjParam != nullptr) {
            basePhysAdj = pJobPawnAdjParam->mBaseAttackAdj;
            baseMagicAdj = pJobPawnAdjParam->mBaseMagicAttackAdj;
        }
        if (pDmLvPawnAdjParam != nullptr) {
            lvAdjBase = pDmLvPawnAdjParam->mLvAdjRateBase;
            lvAdjWep = pDmLvPawnAdjParam->mLvAdjRateWep;
        }
        hpDamageInfo.mPawnAdjAttackBasePhys = basePhysAdj * lvAdjBase;
        hpDamageInfo.mPawnAdjAttackBaseMagic = baseMagicAdj * lvAdjBase;
        hpDamageInfo.mPawnAdjAtDfRate += atDmConstant * lvAdjWep;
        blowShrinkDmInfo.mpJobPawnAdjParam_AT = pJobPawnAdjParam;
        blowShrinkDmInfo.mpDmLvPawnAdjParam_AT = pDmLvPawnAdjParam;
    }
    if (isDefenceOn) {
        uHuman* pHuman = static_cast<uHuman*>(pDefender);
        const cDmLvPawnAdjParam* pDmLvPawnAdjParam = sObjCollision::getInstance()->getDmLvPawnAdjParam(pHuman->getLv());
        f32 damageCnstant = sObjCollision::getInstance()->getPawnConstantParam(sObjCollision::PAWN_CONSTANT_HPDAMAGE);
        f32 atDmConstant = sObjCollision::getInstance()->getPawnConstantParam(sObjCollision::PAWN_CONSTANT_ATDMRATE);
        f32 lvAdjWep = 0.0f;
        f32 hpMax = static_cast<f32>(pDefender->getHpMax(0));
        if (pDmLvPawnAdjParam != nullptr) {
            lvAdjWep = pDmLvPawnAdjParam->mLvAdjRateWep;
        }
        hpDamageInfo.mPawnAdjAtDfRate -= atDmConstant * lvAdjWep;
        f32 denominator = hpMax + (damageCnstant * lvAdjWep);
        if (denominator > FLT_EPSILON) {
            hpDamageInfo.mPawnAdjFinalDamage = hpMax / denominator;
        } else {
            hpDamageInfo.mPawnAdjFinalDamage = 1.0f;
        }
        blowShrinkDmInfo.mpDmLvPawnAdjParam_DF = pDmLvPawnAdjParam;
    }
    makePawnShrinkBlowAdj(blowShrinkDmInfo, *pAttacker, *pDefender);
}

void cpHpDamageCtrl::makePawnShrinkBlowAdj(cBlowShrinkDmInfo& blowShrinkInfo, const uDDOModel& attacker, const uDDOModel& defender) {
    bool isPawnDefender = defender.isPawn();
    if (attacker.isPawn()) {
        const cDmLvPawnAdjParam* pLv = blowShrinkInfo.mpDmLvPawnAdjParam_AT;
        f32 jobAdj = blowShrinkInfo.mpJobPawnAdjParam_AT != nullptr ? blowShrinkInfo.mpJobPawnAdjParam_AT->mBaseBlowShrinkAdj : 0.0f;
        f32 lvAdj = pLv != nullptr ? pLv->mLvAdjRateWep : 0.0f;
        blowShrinkInfo.mPawnAdjShrinkBlowAt = jobAdj * lvAdj;
    }
    if (isPawnDefender) {
        const cDmLvPawnAdjParam* pLv = blowShrinkInfo.mpDmLvPawnAdjParam_DF;
        defender.getShP(0u);
        f32 shp = defender.getShP(0u);
        defender.getBlP(0u);
        f32 blp = defender.getBlPMax(0u);
        f32 adj = static_cast<sObjCollision*>(sObjCollision::getInstance())->getPawnConstantParam(sObjCollision::PAWN_CONSTANT_ENDUEANCE) * (pLv != nullptr ? pLv->mLvAdjRateWep : 0.0f);
        f32 sumSh = shp + adj;
        blowShrinkInfo.mPawnAdjFinalDamageShrink = sumSh > 1.1920928955078125e-07f ? shp / sumSh : 1.0f;
        f32 sumBl = blp + adj;
        blowShrinkInfo.mPawnAdjFinalDamageBlow = sumBl > 1.1920928955078125e-07f ? blp / sumBl : 1.0f;
    }
}

void cpHpDamageCtrl::makePawnGuardAdj(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    uDDOModel* pAttacker = pHitInfo->getAttackerUnitPtr();
    uDDOModel* pDefender = pHitInfo->mpDfdModel;
    cGuardInfo* pGuardInfo = pHitInfo->mpGuardInfo;
    if (pAttacker == nullptr || pDefender == nullptr || pGuardInfo == nullptr) {
        return;
    }
    cBlowShrinkDmInfo* pBlowShrinkInfo = pGuardInfo->mpBlowShrinkInfo;
    if (pBlowShrinkInfo == nullptr) {
        return;
    }
    bool isAttackOn = pAttacker->isPawn();
    bool isDefenceOn = pDefender->isPawn();
    if (isAttackOn) {
        uHuman* pHuman = static_cast<uHuman*>(pAttacker);
        const cDmJobPawnAdjParam* pJobPawnAdjParam = sObjCollision::getInstance()->getDmJobPawnAdjParam(pHuman->getJob());
        const cDmLvPawnAdjParam* pDmLvPawnAdjParam = sObjCollision::getInstance()->getDmLvPawnAdjParam(pHuman->getLv());
        pBlowShrinkInfo->mpJobPawnAdjParam_AT = pJobPawnAdjParam;
        pBlowShrinkInfo->mpDmLvPawnAdjParam_AT = pDmLvPawnAdjParam;
    }
    if (isDefenceOn) {
        uHuman* pHuman = static_cast<uHuman*>(pDefender);
        const cDmLvPawnAdjParam* pDmLvPawnAdjParam = sObjCollision::getInstance()->getDmLvPawnAdjParam(pHuman->getLv());
        f32 guardConstant = sObjCollision::getInstance()->getPawnConstantParam(sObjCollision::PAWN_CONSTANT_GUARD);
        f32 staminaConstant = sObjCollision::getInstance()->getPawnConstantParam(sObjCollision::PAWN_CONSTANT_SUTAMINADAMAGE_GUARD);
        f32 lvAdjBase = 0.0f;
        f32 lvAdjWep = 0.0f;
        f32 staminaMax = 0.0f;
        cContextPlayerInfo* pContext = pHuman->getContextPlayerInfo();
        if (pDmLvPawnAdjParam != nullptr) {
            lvAdjBase = pDmLvPawnAdjParam->mLvAdjRateBase;
            lvAdjWep = pDmLvPawnAdjParam->mLvAdjRateWep;
        }
        pGuardInfo->mPawnAdjGuardDefenceBase = guardConstant * lvAdjBase;
        if (pContext != nullptr) {
            staminaMax = pContext->getFinalMaxStamina();
        }
        f32 denominator = staminaConstant * lvAdjWep + staminaMax;
        if (denominator > 1.1920929e-07f) {
            pGuardInfo->mPawnAdjStaminaDamage = staminaMax / denominator;
        }
        pBlowShrinkInfo->mpDmLvPawnAdjParam_DF = pDmLvPawnAdjParam;
    }
    makePawnShrinkBlowAdj(*pBlowShrinkInfo, *pAttacker, *pDefender);
}

void cpHpDamageCtrl::callbackDamageAfter_calc(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->isCalcHpDamage()) {
        calcDamage(pHitInfo);
    }
    if (pHitInfo->mCommonInfo.mpAtkModel != nullptr) {
        if (pHitInfo->mCommonInfo.mpAtkModel->mIsNpc) {
            if (pHitInfo->mCommonInfo.mpAtkModel->getCtrl() != nullptr) {
                if (static_cast<uControlNpc*>(pHitInfo->mCommonInfo.mpAtkModel->getCtrl())->mJobLv == 0) {
                    pHitInfo->mHpDamageInfo.mDamage = 0.0f;
                    pHitInfo->mHpDamageInfo.mDamageGui = 0.0f;
                }
            }
        }
    }
    if (pHitInfo->isCalcShrinkBlow()) {
        calcBlowShrink(pHitInfo);
    }
    if (!pHitInfo->isCalcShake()) {
        return;
    }
    calcShakeDamage(pHitInfo);
}

void cpHpDamageCtrl::calcDamage(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr || this->mpModel == nullptr || pHitInfo->mCommonInfo.mpDfdModel == nullptr) {
        return;
    }
    this->calcDamagePrepare(pHitInfo);
    f32 attackNor = this->calcFinalAttack(pHitInfo, false);
    f32 attackEch = this->calcFinalAttack(pHitInfo, true);
    f32 attackFinal = attackNor + attackEch;
    
    f32 attackAdj = this->calcHpDamageAttackAdj(pHitInfo);
    f32 defenceAdj = this->calcHpDamageDefenceAdj(pHitInfo);
    f32 pawnAdj = pHitInfo->mHpDamageInfo.mPawnAdjFinalDamage;
    
    f32 damage = attackFinal * attackAdj * defenceAdj * pawnAdj;
    
    pHitInfo->mHpDamageInfo.mNormalDamage = attackNor * attackAdj * defenceAdj * pawnAdj;
    pHitInfo->mHpDamageInfo.mEnchantDamage = attackEch * attackAdj * defenceAdj * pawnAdj;
    
    damage *= this->calcHpDamageFinalAdj(pHitInfo);
    
    f32 damageBottom = this->calcDamageBottom(pHitInfo);
    damage = damage < damageBottom ? damageBottom : damage;
    
    cHpDamageInfo& damageInfo = pHitInfo->mHpDamageInfo;
    const f32 damageMax = sObjCollision::getInstance()->getHpDamageMax();
    f32 damageMin = sObjCollision::getInstance()->getHpDamageMin();
    if (damageMin < 1.1920929e-07f) {
        damageMin = 0.0f;
    }
    
    if (damage <= damageMin) {
        damageInfo.mIsRelustNoDamage = true;
        damageInfo.mAttackReactionType = nObjCollision::REACTION_SHRINK;
        damage = damageMin;
    }
    damage = damageMax < damage ? damageMax : damage;
    
    damageInfo.mDamage = damage;
    damageInfo.mDamageGui = damage;
}

void cpHpDamageCtrl::calcBlowShrink(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr || mpModel == nullptr || pHitInfo->mCommonInfo.mpDfdModel == nullptr) {
        return;
    }
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    const cChildRegionStatus* pRegion = pHitInfo->mCommonInfo.mpChildRegion;
    const cParentRegionStatus* pParentRegion = pHitInfo->mCommonInfo.mpParentRegion[1];
    uDDOModel* pDefender = pHitInfo->mCommonInfo.mpDfdModel;
    if (pAttackParam == nullptr || pRegion == nullptr || pParentRegion == nullptr) {
        return;
    }
    cBlowShrinkDmInfo& BlowShrinkInfo = pHitInfo->mBlowShrinkDmInfo;
    f32 attackShrink = 0.0f;
    f32 attackBlow = 0.0f;
    f32 attackDown = 0.0f;
    f32 attackShrinkBlowSave = 0.0f;
    f32 attackRageShrink = 0.0f;
    bool isRageShrink_Shrink = true;
    attackShrinkBlowSave = BlowShrinkInfo.calcSaveShrinkBlowAttack(pHitInfo->mCommonInfo.mpAtkDmJobAdjParam, pDefender);
    attackShrink = BlowShrinkInfo.calcBaseShrinkAttack(pAttackParam);
    attackShrink -= attackShrinkBlowSave;
    if (attackShrink < 1.1920929e-07f) {
        attackShrink = 0.0f;
    }
    attackBlow = BlowShrinkInfo.calcBaseBlowAttack(pAttackParam);
    attackBlow -= attackShrinkBlowSave;
    if (attackBlow < 1.1920929e-07f) {
        attackBlow = 0.0f;
    }
    attackDown = BlowShrinkInfo.mDownBase + BlowShrinkInfo.mDownWep;
    attackDown *= pAttackParam->mDownRate;
    if (attackShrink > attackBlow) {
        attackRageShrink = attackShrink;
    } else {
        attackRageShrink = attackBlow;
        isRageShrink_Shrink = false;
    }
    f32 defenceShrink = 1.0f;
    f32 defenceBlow = 1.0f;
    f32 defenceDown = 1.0f;
    f32 defenceRageShrink = 1.0f;
    f32 defenceShrinkRate = 1.0f;
    f32 defenceBlowRate = 1.0f;
    f32 defenceDownRate = 1.0f;
    defenceShrink = pRegion->mShrinkAdj;
    defenceBlow = pRegion->mBlowAdj;
    defenceDown = pRegion->mDownAdj;
    defenceRageShrink = pRegion->mRageShrinkAdj;
    if (pHitInfo->mHpDamageInfo.mIsPhysDamage) {
        u32 physType = pAttackParam->mAttackType2;
        defenceShrinkRate = pRegion->mShrinkDamageRatePhys[physType];
        defenceBlowRate = pRegion->mBlowDamageRatePhys[physType];
        defenceDownRate = pRegion->mDownDamageRatePhys[physType];
    } else {
        nDDOGame::ELEMENT_TYPE elementType = pHitInfo->mOcdDamageInfo.mElementResultType;
        defenceShrinkRate = pRegion->mShrinkDamageRateMagic[elementType];
        defenceBlowRate = pRegion->mBlowDamageRateMagic[elementType];
        defenceDownRate = pRegion->mDownDamageRateMagic[elementType];
    }
    defenceShrink *= defenceShrinkRate;
    defenceBlow *= defenceBlowRate;
    defenceDown *= defenceDownRate;
    f32 adjLvShrink = pHitInfo->mCommonInfo.getLvAdj(nObjCollision::LV_ADJ_SHRINK);
    f32 adjLvBlow = pHitInfo->mCommonInfo.getLvAdj(nObjCollision::LV_ADJ_BLOW);
    f32 adjLvDown = pHitInfo->mCommonInfo.getLvAdj(nObjCollision::LV_ADJ_DOWN);
    f32 shrinkAttackAdj = calcShrinkAttackAdj(pHitInfo);
    f32 blowAttackAdj = calcBlowAttackAdj(pHitInfo);
    f32 downAttackAdj = calcDownAttackAdj(pHitInfo);
    f32 shrinkDefenceAdj = calcShrinkDefenceAdj(pHitInfo);
    f32 blowDefenceAdj = calcBlowDefenceAdj(pHitInfo);
    f32 downDefenceAdj = calcDownDefenceAdj(pHitInfo);
    f32 shakeChanceAdj = 1.0f;
    if (pAttackParam->mAttackID == 8) {
        if (isSwitchShakeToDown(pDefender)) {
            shakeChanceAdj = calcShakeChanceRate(static_cast<uEnemy*>(pDefender));
        }
    }
    f32 shrinkResultAdj = adjLvShrink * shrinkAttackAdj * shrinkDefenceAdj * BlowShrinkInfo.mPawnAdjFinalDamageShrink;
    f32 blowResultAdj = adjLvBlow * blowAttackAdj * blowDefenceAdj * BlowShrinkInfo.mPawnAdjFinalDamageBlow;
    f32 downResultAdj = adjLvDown * downAttackAdj * downDefenceAdj * shakeChanceAdj;
    f32 damageShrink = attackShrink * defenceShrink * shrinkResultAdj;
    f32 damageBlow = attackBlow * defenceBlow * blowResultAdj;
    f32 damageDown = attackDown * defenceDown * downResultAdj;
    if (!sQuestManagerExt::getInstance()->isEndContentsPlayNow() && !sQuestManagerExt::getInstance()->isCycleContentsPlayNow()) {
        if (mpModel->isHuman()) {
            uHuman* pHuman = static_cast<uHuman*>(mpModel);
            cContextPlayerInfo* pInfo = pHuman->getContextPlayerInfo();
            if (pInfo != nullptr) {
                if (pInfo->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_ENDURANCE_UP)) {
                    f32 param = pInfo->getChargeEffectParam0(nGpCourse::GP_COURSE_EFFECT_ENDURANCE_UP);
                    f32 finalShrinkAdj = pParentRegion->mShrinkInfo.mEnduranceMax / (pParentRegion->mShrinkInfo.mEnduranceMax + param);
                    f32 finalBlowAdj = pParentRegion->mBlowInfo.mEnduranceMax / (pParentRegion->mBlowInfo.mEnduranceMax + param);
                    damageShrink *= finalShrinkAdj;
                    damageBlow *= finalBlowAdj;
                }
            }
        }
    }
    f32 damageRageShrink = attackRageShrink * defenceRageShrink * (isRageShrink_Shrink ? shrinkResultAdj : blowResultAdj);
    if (pAttackParam->mAttackID == 62) {
        damageRageShrink *= 0.25f;
    }
    BlowShrinkInfo.mShrinkCutRate = defenceShrink;
    BlowShrinkInfo.mBlowCutRate = defenceBlow;
    BlowShrinkInfo.mDownCutRate = defenceDown;
    BlowShrinkInfo.mShrinkValue = damageShrink;
    BlowShrinkInfo.mBlowValue = damageBlow;
    BlowShrinkInfo.mDownValue = damageDown;
    BlowShrinkInfo.mRageShrinkRate = defenceRageShrink;
    BlowShrinkInfo.mRageShrinkValue = damageRageShrink;
    BlowShrinkInfo.mIsRageShrink_Shrink = isRageShrink_Shrink;
}

void cpHpDamageCtrl::calcShakeDamage(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    cBlowShrinkDmInfo& BlowShrinkInfo = pHitInfo->mBlowShrinkDmInfo;
    switch (pHitInfo->getHitInfoType()) {
        case nObjCollision::HIT_INFO_TYPE_NORMAL:
        {
            f32 shakeDamageNor = calcShakeDamageCore(pHitInfo, false);
            f32 shakeAttackAdj = calcShakeAttackAdj(pHitInfo);
            f32 shakeDefenceAdj = calcShakeDefenceAdj(pHitInfo);
            f32 damageShake = shakeDamageNor * shakeAttackAdj * shakeDefenceAdj;
            BlowShrinkInfo.mShakeValue = damageShake;
            break;
        }
        case nObjCollision::HIT_INFO_TYPE_SHRINK_BOUNUS:
        {
            bool isSwitchEndurance = isSwitchShakeToDown(pHitInfo->mCommonInfo.mpDfdModel);
            f32 damageShake = calcShrinkBounusDamage(pHitInfo, isSwitchEndurance);
            if (!isSwitchEndurance) {
                BlowShrinkInfo.mShakeValue = damageShake;
            } else {
                BlowShrinkInfo.mDownValue = damageShake;
            }
            break;
        }
    }
}

void cpHpDamageCtrl::calcDamagePrepare(cHitInfoAfter* pHitInfo) {
    uDDOModel* t1 = pHitInfo->mCommonInfo.getAttckerPtr();
    if (t1 && t1->isHuman()) {
        sObjCollision* t4 = sObjCollision::getInstance();
        const cContextPlayerInfo* t2 = static_cast<uHuman*>(t1)->getContextPlayerInfo();
        pHitInfo->mCommonInfo.mpAtkDmJobAdjParam = t4->getDmJobAdjParam(
            static_cast<nHuman::JOB_ENUM>(t2 ? t2->getJob() : 0xff));
    }
    
    pHitInfo->mHpDamageInfo.mLvAdj = pHitInfo->mCommonInfo.getLvAdj(nObjCollision::LV_ADJ_DAMAGE);
    pHitInfo->mHpDamageInfo.mAtDmAdjRatePhys = calcAtdmRate(pHitInfo, true);
    pHitInfo->mHpDamageInfo.mAtDmAdjRateMagic = calcAtdmRate(pHitInfo, false);
    
    const cDmJobAdjParam* pJobAdjData = pHitInfo->mCommonInfo.mpAtkDmJobAdjParam;
    if (pJobAdjData) {
        // workaround
        const char* t3 = reinterpret_cast<const char*>(pJobAdjData);
        pHitInfo->mHpDamageInfo.mJobAdjEnchantDamage = *reinterpret_cast<const f32*>(t3 + 0x18);
        pHitInfo->mHpDamageInfo.mJobActionRateAdj = *reinterpret_cast<const f32*>(t3 + 0xc);
        if (pHitInfo->mHpDamageInfo.mAtDmAdjRatePhys > *reinterpret_cast<const f32*>(t3 + 0x2c)) {
            pHitInfo->mHpDamageInfo.mAtDmAdjRatePhys = *reinterpret_cast<const f32*>(t3 + 0x2c);
        }
        if (pHitInfo->mHpDamageInfo.mAtDmAdjRateMagic > *reinterpret_cast<const f32*>(t3 + 0x30)) {
            pHitInfo->mHpDamageInfo.mAtDmAdjRateMagic = *reinterpret_cast<const f32*>(t3 + 0x30);
        }
    }
}

f32 cpHpDamageCtrl::calcFinalAttack(cHitInfoAfter* pHitInfo, bool isEnchant) const {
    if (isEnchant) {
        if (pHitInfo->mOcdDamageInfo.mEnchantResultType == nDDOGame::ELEMENT_TYPE_NONE) {
            return 0.0f;
        }
        if (pHitInfo->mOcdDamageInfo.mEnchantResultType != pHitInfo->mOcdDamageInfo.mElementResultType) {
            return 0.0f;
        }
    }
    const cChildRegionStatus* pRegion = pHitInfo->mCommonInfo.mpChildRegion;
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    if (pAttackParam == nullptr || pRegion == nullptr) {
        return 0.0f;
    }
    f32 visulal = sObjCollision::getInstance()->getSystemParam(sObjCollision::VISUAL_PARAM);
    cHpDamageInfo& damageInfo = pHitInfo->mHpDamageInfo;
    f32 attackBase = 0.0f;
    f32 attackBasePhys = 0.0f;
    f32 attackBaseMagic = 0.0f;
    f32 attackBasePawnAdjPhys = damageInfo.mPawnAdjAttackBasePhys;
    f32 attackBasePawnAdjMagic = damageInfo.mPawnAdjAttackBaseMagic;
    attackBasePhys = damageInfo.mAttackBasePhys + attackBasePawnAdjPhys;
    attackBasePhys *= damageInfo.mAtDmAdjRatePhys * damageInfo.mLvAdj;
    if (!isEnchant) {
        f32 actionRate = pAttackParam->mPhysAttackRate * damageInfo.mJobActionRateAdj;
        attackBasePhys *= actionRate;
        attackBasePhys += pAttackParam->mPhysAttack2;
    } else {
        f32 actionRate = pAttackParam->mPhysAttackRate * damageInfo.mJobActionRateAdj;
        attackBasePhys *= actionRate;
    }
    attackBaseMagic = damageInfo.mAttackBaseMagic + attackBasePawnAdjMagic;
    attackBaseMagic *= damageInfo.mAtDmAdjRateMagic * damageInfo.mLvAdj;
    if (!isEnchant) {
        f32 actionRate = pAttackParam->mMgcAttackRate * damageInfo.mJobActionRateAdj;
        attackBaseMagic *= actionRate;
        attackBaseMagic += pAttackParam->mMgcAttack2;
    } else {
        f32 actionRate = pAttackParam->mMgcAttackRate * damageInfo.mJobActionRateAdj;
        attackBaseMagic *= actionRate;
    }
    if (pHitInfo->mOcdDamageInfo.mIsElementNone) {
        attackBaseMagic = 0.0f;
    }
    attackBase = (attackBasePhys > attackBaseMagic) ? attackBasePhys : attackBaseMagic;
    if (!isEnchant) {
        damageInfo.mIsPhysDamage = attackBasePhys > attackBaseMagic;
    }
    attackBase *= visulal;
    if (isEnchant) {
        attackBase *= damageInfo.mJobAdjEnchantDamage;
    }
    f32 damageEmLvAdj = 1.0f;
    f32 damageVerAdj = 1.0f;
    uDDOModel* pDefender = pHitInfo->mCommonInfo.mpDfdModel;
    if (pDefender != nullptr) {
        if (pDefender->isEnemy()) {
            uEnemy* pEnemy = static_cast<uEnemy*>(pDefender);
            const cDamageSaveEmLvParam* pData = sObjCollision::getInstance()->getDamageSaveEmLvParam(pEnemy->getLv());
            if (pData != nullptr) {
                f32 term = pData->mSaveParamB * pEnemy->getLv() + pData->mSaveParamC;
                if (term >= 1.1920929e-07f) {
                    damageEmLvAdj = pData->mSaveParamA / term;
                }
            }
            const cCharParamEnemy* pEnemyParam = pEnemy->getCharaParamEnemyObj();
            if (pEnemyParam != nullptr) {
                nObjCollision::DAMAGE_SPECIAL_ADJ damageAdjType = static_cast<nObjCollision::DAMAGE_SPECIAL_ADJ>(pEnemyParam->mDamageSpecialAdjType);
                const cDamageSpecialAdj* pDamageSpecialAdj = sObjCollision::getInstance()->getDamageSpecialAdj(damageAdjType);
                if (pDamageSpecialAdj != nullptr) {
                    damageVerAdj = pDamageSpecialAdj->mDamageRate;
                }
            }
        }
    }
    if (damageEmLvAdj < 1.1920929e-07f) {
        damageEmLvAdj = 1.0f;
    }
    if (damageVerAdj < 1.1920929e-07f) {
        damageVerAdj = 1.0f;
    }
    attackBase *= damageEmLvAdj * damageVerAdj;
    f32 attackFinal = 0.0f;
    f32 attackFinalPhys = 0.0f;
    f32 attackFinalMagic = 0.0f;
    f32 adjPhysRegion = 0.0f;
    f32 adjMagicRegion = 0.0f;
    u32 physType = pAttackParam->mAttackType2;
    adjPhysRegion = pRegion->mAttackTolerance[physType];
    if (!pHitInfo->mOcdDamageInfo.mIsElementNone) {
        nDDOGame::ELEMENT_TYPE elementType = pHitInfo->mOcdDamageInfo.mElementResultType;
        adjMagicRegion = pRegion->mMagicTolerance[elementType];
    }
    if (isEnchant) {
        adjPhysRegion = 0.0f;
    }
    attackFinalPhys = attackBase * adjPhysRegion;
    attackFinalMagic = attackBase * adjMagicRegion;
    attackFinal = (attackFinalPhys > attackFinalMagic) ? attackFinalPhys : attackFinalMagic;
    if (isEnchant) {
        attackFinal *= damageInfo.mEnchantRate;
    }
    return attackFinal;
}

f32 cpHpDamageCtrl::calcAtdmRate(cHitInfoAfter* pHitInfo, bool isPhys) {
    uDDOModel* pDefender = pHitInfo->mCommonInfo.mpDfdModel;
    uDDOModel* pAttacker = pHitInfo->mCommonInfo.getAttckerPtr();
    if (pDefender == nullptr || pAttacker == nullptr) {
        return 1.0f;
    }
    
    const cHpDamageInfo& info = pHitInfo->mHpDamageInfo;
    
    f32 alpha = sObjCollision::getInstance()->getSystemParam(sObjCollision::ATDM_VALUE_ALPHA);
    f32 beta = sObjCollision::getInstance()->getSystemParam(sObjCollision::ATDM_VALUE_BETA);
    f32 gamma = sObjCollision::getInstance()->getSystemParam(sObjCollision::ATDM_VALUE_GAMMA);
    
    if (alpha < FLT_EPSILON || beta < FLT_EPSILON || gamma < FLT_EPSILON) {
        return 1.0f;
    }
    
    u32 LvAt = pAttacker->getLv();
    u32 LvDf = pDefender->getLv();
    
    f32 attack = 0.0f;
    f32 defence = 0.0f;
    
    if (isPhys) {
        attack = info.mAttackWeaponPhys;
        defence = info.mDefenceBasePhys + info.mDefenceWeaponPhys;
    } else {
        attack = info.mAttackWeaponMagic;
        defence = info.mDefenceBaseMagic + info.mDefenceWeaponMagic;
    }
    
    f32 pawnAdj = info.mPawnAdjAtDfRate;
    
    f32 termZ = (gamma + static_cast<f32>(LvAt)) / gamma;
    if (termZ < FLT_EPSILON) {
        return 1.0f;
    }
    
    f32 termY = (gamma + static_cast<f32>(LvDf)) / gamma;
    if (termY < FLT_EPSILON) {
        return 1.0f;
    }
    
    f32 termX = 0.0f;
    
    ATDF_CALC_TYPE calcType = selectAtdmCalcType(pAttacker, pDefender, LvAt, LvDf);
    switch (calcType) {
    case ATDM_CALC_NORMAL:
        termX = (attack / termY) - (defence / termZ);
        break;
    case ATDM_CALC_PL_SP_AT:
        termX = (attack / termY) - (defence / termY);
        break;
    case ATDM_CALC_PL_SP_DF:
        termX = (attack / termZ) - (defence / termZ);
        break;
    }
    
    termX = pawnAdj + termX;
    
    f32 rate = termX / beta;
    
    f32 powerMax = sObjCollision::getInstance()->getSystemParam(sObjCollision::ATDM_CALC_POWER_MAX);
    f32 powerMin = sObjCollision::getInstance()->getSystemParam(sObjCollision::ATDM_CALC_POWER_MIN);
    
    if (rate > powerMax) {
        rate = powerMax;
    } else if (rate < powerMin) {
        rate = powerMin;
    }
    
    f32 result = pow(alpha, rate);
    
    f32 max = sObjCollision::getInstance()->getSystemParam(sObjCollision::ATDM_VALUE_MAX);
    f32 min = sObjCollision::getInstance()->getSystemParam(sObjCollision::ATDM_VALUE_MIN);
    
    if (result > max) {
        result = max;
    } else if (result < min) {
        result = min;
    }
    
    return result;
}

f32 cpHpDamageCtrl::calcShrinkAttackAdj(cHitInfoAfter* pHitInfo) {
    f32 shrinkAttackAdj = 0.0f;
    uDDOModel* pAtkModel = pHitInfo->mCommonInfo.getAttckerPtr();
    if (pAtkModel != nullptr && (pAtkModel->isPlayer() || pAtkModel->isPawn())) {
        if (pAtkModel->getOcdCtrlPtr() != nullptr && pAtkModel->getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_SOFT_BODY)) {
            return 0.0f;
        }
    }
    for (u32 i = 0; i < nObjCollision::SHRINK_ATTACK_ADJ_TYPE_NUM; i++) {
        f32 adj = pHitInfo->mBlowShrinkDmInfo.getShrinkAttackAdj(static_cast<nObjCollision::SHRINK_ATTACK_ADJ_TYPE>(i));
        f32 max = sObjCollision::getInstance()->getShrinkAtkAdjMax(static_cast<nObjCollision::SHRINK_ATTACK_ADJ_TYPE>(i));
        f32 min = sObjCollision::getInstance()->getShrinkAtkAdjMin(static_cast<nObjCollision::SHRINK_ATTACK_ADJ_TYPE>(i));
        if (adj > max) {
            adj = max;
        }
        if (adj < min) {
            adj = min;
        }
        shrinkAttackAdj += adj;
    }
    f32 max = sObjCollision::getInstance()->getShrinkAtkAdjMax(nObjCollision::SHRINK_ATTACK_ADJ_SUM);
    f32 min = sObjCollision::getInstance()->getShrinkAtkAdjMin(nObjCollision::SHRINK_ATTACK_ADJ_SUM);
    if (shrinkAttackAdj > max) {
        shrinkAttackAdj = max;
    }
    if (shrinkAttackAdj < min) {
        shrinkAttackAdj = min;
    }
    shrinkAttackAdj += 1.0f;
    if (shrinkAttackAdj < 1.1920929e-07f) {
        shrinkAttackAdj = 0.0f;
    }
    return shrinkAttackAdj;
}

f32 cpHpDamageCtrl::calcBlowAttackAdj(cHitInfoAfter* pHitInfo) {
    f32 blowAttackAdj = 0.0f;
    uDDOModel* pAtkModel = pHitInfo->mCommonInfo.getAttckerPtr();
    if (pAtkModel != nullptr && (pAtkModel->isPlayer() || pAtkModel->isPawn())) {
        if (pAtkModel->getOcdCtrlPtr() != nullptr && pAtkModel->getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_SOFT_BODY)) {
            return 0.0f;
        }
    }
    for (u32 i = 0; i < nObjCollision::BLOW_ATTACK_ADJ_TYPE_NUM; i++) {
        f32 adj = pHitInfo->mBlowShrinkDmInfo.getBlowAttackAdj(static_cast<nObjCollision::BLOW_ATTACK_ADJ_TYPE>(i));
        f32 max = sObjCollision::getInstance()->getBlowAtkAdjMax(static_cast<nObjCollision::BLOW_ATTACK_ADJ_TYPE>(i));
        f32 min = sObjCollision::getInstance()->getBlowAtkAdjMin(static_cast<nObjCollision::BLOW_ATTACK_ADJ_TYPE>(i));
        if (adj > max) {
            adj = max;
        }
        if (adj < min) {
            adj = min;
        }
        blowAttackAdj += adj;
    }
    f32 max = sObjCollision::getInstance()->getBlowAtkAdjMax(nObjCollision::BLOW_ATTACK_ADJ_SUM);
    f32 min = sObjCollision::getInstance()->getBlowAtkAdjMin(nObjCollision::BLOW_ATTACK_ADJ_SUM);
    if (blowAttackAdj > max) {
        blowAttackAdj = max;
    }
    if (blowAttackAdj < min) {
        blowAttackAdj = min;
    }
    blowAttackAdj += 1.0f;
    if (blowAttackAdj < 1.1920929e-07f) {
        blowAttackAdj = 0.0f;
    }
    return blowAttackAdj;
}

f32 cpHpDamageCtrl::calcDownAttackAdj(cHitInfoAfter* pHitInfo) {
    f32 downAttackAdj = 0.0f;
    for (u32 i = 0; i < nObjCollision::DOWN_ATTACK_ADJ_TYPE_NUM; i++) {
        f32 adj = pHitInfo->mBlowShrinkDmInfo.getDownAttackAdj((nObjCollision::DOWN_ATTACK_ADJ_TYPE)i);
        f32 max = sObjCollision::getInstance()->getDownAtkAdjMax((nObjCollision::DOWN_ATTACK_ADJ_TYPE)i);
        f32 min = sObjCollision::getInstance()->getDownAtkAdjMin((nObjCollision::DOWN_ATTACK_ADJ_TYPE)i);
        if (adj > max) {
            adj = max;
        }
        if (adj < min) {
            adj = min;
        }
        downAttackAdj += adj;
    }
    f32 max = sObjCollision::getInstance()->getDownAtkAdjMax(nObjCollision::DOWN_ATTACK_ADJ_SUM);
    f32 min = sObjCollision::getInstance()->getDownAtkAdjMin(nObjCollision::DOWN_ATTACK_ADJ_SUM);
    if (downAttackAdj > max) {
        downAttackAdj = max;
    }
    if (downAttackAdj < min) {
        downAttackAdj = min;
    }
    downAttackAdj += 1.0f;
    if (downAttackAdj < 1.1920929e-07f) {
        downAttackAdj = 0.0f;
    }
    return downAttackAdj;
}

f32 cpHpDamageCtrl::calcShrinkDefenceAdj(cHitInfoAfter* pHitInfo) {
    f32 shrinkDefenceAdj = 0.0f;
    for (u32 i = 0; i < nObjCollision::SHRINK_DEFENCE_ADJ_TYPE_NUM; i++) {
        f32 adj = pHitInfo->mBlowShrinkDmInfo.getShrinkDefenceAdj((nObjCollision::SHRINK_DEFENCE_ADJ_TYPE)i);
        f32 max = sObjCollision::getInstance()->getShrinkDefAdjMax((nObjCollision::SHRINK_DEFENCE_ADJ_TYPE)i);
        f32 min = sObjCollision::getInstance()->getShrinkDefAdjMin((nObjCollision::SHRINK_DEFENCE_ADJ_TYPE)i);
        if (adj > max) {
            adj = max;
        }
        if (adj < min) {
            adj = min;
        }
        shrinkDefenceAdj += adj;
    }
    f32 max = sObjCollision::getInstance()->getShrinkDefAdjMax(nObjCollision::SHRINK_DEFENCE_ADJ_SUM);
    f32 min = sObjCollision::getInstance()->getShrinkDefAdjMin(nObjCollision::SHRINK_DEFENCE_ADJ_SUM);
    if (shrinkDefenceAdj > max) {
        shrinkDefenceAdj = max;
    }
    if (shrinkDefenceAdj < min) {
        shrinkDefenceAdj = min;
    }
    shrinkDefenceAdj += 1.0f;
    if (shrinkDefenceAdj < 1.1920929e-07f) {
        shrinkDefenceAdj = 0.0f;
    }
    return shrinkDefenceAdj;
}

f32 cpHpDamageCtrl::calcBlowDefenceAdj(cHitInfoAfter* pHitInfo) {
    f32 blowDefenceAdj = 0.0f;
    for (u32 i = 0; i < nObjCollision::BLOW_DEFENCE_ADJ_TYPE_NUM; i++) {
        f32 adj = pHitInfo->mBlowShrinkDmInfo.getBlowDefenceAdj((nObjCollision::BLOW_DEFENCE_ADJ_TYPE)i);
        f32 max = sObjCollision::getInstance()->getBlowDefAdjMax((nObjCollision::BLOW_DEFENCE_ADJ_TYPE)i);
        f32 min = sObjCollision::getInstance()->getBlowDefAdjMin((nObjCollision::BLOW_DEFENCE_ADJ_TYPE)i);
        if (adj > max) {
            adj = max;
        }
        if (adj < min) {
            adj = min;
        }
        blowDefenceAdj += adj;
    }
    f32 max = sObjCollision::getInstance()->getBlowDefAdjMax(nObjCollision::BLOW_DEFENCE_ADJ_SUM);
    f32 min = sObjCollision::getInstance()->getBlowDefAdjMin(nObjCollision::BLOW_DEFENCE_ADJ_SUM);
    if (blowDefenceAdj > max) {
        blowDefenceAdj = max;
    }
    if (blowDefenceAdj < min) {
        blowDefenceAdj = min;
    }
    blowDefenceAdj += 1.0f;
    if (blowDefenceAdj < 1.1920929e-07f) {
        blowDefenceAdj = 0.0f;
    }
    return blowDefenceAdj;
}

f32 cpHpDamageCtrl::calcDownDefenceAdj(cHitInfoAfter* pHitInfo) {
    f32 downDefenceAdj = 0.0f;
    for (u32 i = 0; i < nObjCollision::DOWN_DEFENCE_ADJ_TYPE_NUM; i++) {
        f32 adj = pHitInfo->mBlowShrinkDmInfo.getDownDefenceAdj(static_cast<nObjCollision::DOWN_DEFENCE_ADJ_TYPE>(i));
        f32 max = sObjCollision::getInstance()->getDownDefAdjMax(static_cast<nObjCollision::DOWN_DEFENCE_ADJ_TYPE>(i));
        f32 min = sObjCollision::getInstance()->getDownDefAdjMin(static_cast<nObjCollision::DOWN_DEFENCE_ADJ_TYPE>(i));
        if (adj > max) {
            adj = max;
        }
        if (adj < min) {
            adj = min;
        }
        downDefenceAdj += adj;
    }
    f32 max = sObjCollision::getInstance()->getDownDefAdjMax(nObjCollision::DOWN_DEFENCE_ADJ_SUM);
    f32 min = sObjCollision::getInstance()->getDownDefAdjMin(nObjCollision::DOWN_DEFENCE_ADJ_SUM);
    if (downDefenceAdj > max) {
        downDefenceAdj = max;
    }
    if (downDefenceAdj < min) {
        downDefenceAdj = min;
    }
    downDefenceAdj += 1.0f;
    if (downDefenceAdj < 1.1920929e-07f) {
        downDefenceAdj = 0.0f;
    }
    return downDefenceAdj;
}

f32 cpHpDamageCtrl::calcShakeDamageCore(cHitInfoAfter* pHitInfo, bool isEnchant) const {
    if (pHitInfo == nullptr) {
        return 0.0f;
    }
    if (isEnchant) {
        if (pHitInfo->mOcdDamageInfo.mEnchantResultType == nDDOGame::ELEMENT_TYPE_NONE) {
            return 0.0f;
        }
        if (pHitInfo->mOcdDamageInfo.mEnchantResultType != pHitInfo->mOcdDamageInfo.mElementResultType) {
            return 0.0f;
        }
    }
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    const cChildRegionStatus* pRegion = pHitInfo->mCommonInfo.mpChildRegion;
    uDDOModel* pDefender = pHitInfo->mCommonInfo.mpDfdModel;
    if (mpModel == nullptr || pDefender == nullptr || pAttackParam == nullptr || pRegion == nullptr) {
        return 0.0f;
    }
    cBlowShrinkDmInfo& BlowShrinkInfo = pHitInfo->mBlowShrinkDmInfo;
    f32 attackShake = BlowShrinkInfo.mShakeBase;
    if (!isEnchant) {
        attackShake *= pAttackParam->mShakesRate;
    }
    f32 baseDamage = 0.0f;
    f32 baseDamagePhys = 0.0f;
    f32 baseDamageMagic = 0.0f;
    f32 adjPhysRegion = 0.0f;
    f32 adjMagicRegion = 0.0f;
    if (pAttackParam->mAttackID == 8) {
        if (!isEnchant) {
            baseDamage = attackShake * pRegion->mShakeAdjShake;
        }
        if (pDefender->isEnemy()) {
            uEnemy* pEnemy = static_cast<uEnemy*>(pDefender);
            if (!pEnemy->isSwitchShakeToDown()) {
                f32 shakeAdj = calcShakeChanceRate(pEnemy);
                baseDamage *= shakeAdj;
            }
        }
    } else {
        u32 physType = pAttackParam->mAttackType2;
        adjPhysRegion = pRegion->mShakeAdjPhys[physType];
        baseDamagePhys = attackShake * adjPhysRegion;
        if (!pHitInfo->mOcdDamageInfo.mIsElementNone) {
            nDDOGame::ELEMENT_TYPE elementType = pHitInfo->mOcdDamageInfo.mElementResultType;
            adjMagicRegion = pRegion->mShakeAdjMagic[elementType];
        }
        baseDamageMagic = attackShake * adjMagicRegion;
        if (baseDamagePhys > baseDamageMagic) {
            baseDamage = baseDamagePhys;
            BlowShrinkInfo.mShakeCutRate = adjPhysRegion;
        } else {
            baseDamage = baseDamageMagic;
            BlowShrinkInfo.mShakeCutRate = adjMagicRegion;
        }
    }
    if (isEnchant) {
        baseDamage *= pHitInfo->mHpDamageInfo.mEnchantRate;
    }
    return baseDamage;
}

f32 cpHpDamageCtrl::calcShakeAttackAdj(cHitInfoAfter* pHitInfo) {
    f32 shakeAttackAdj = 0.0f;
    for (u32 i = 0; i < nObjCollision::SHAKE_ATTACK_ADJ_TYPE_NUM; i++) {
        f32 adj = pHitInfo->mBlowShrinkDmInfo.getShakeAttackAdj(static_cast<nObjCollision::SHAKE_ATTACK_ADJ_TYPE>(i));
        f32 max = sObjCollision::getInstance()->getShakeAtkAdjMax(static_cast<nObjCollision::SHAKE_ATTACK_ADJ_TYPE>(i));
        f32 min = sObjCollision::getInstance()->getShakeAtkAdjMin(static_cast<nObjCollision::SHAKE_ATTACK_ADJ_TYPE>(i));
        if (adj > max) {
            adj = max;
        }
        if (adj < min) {
            adj = min;
        }
        shakeAttackAdj += adj;
    }
    f32 max = sObjCollision::getInstance()->getShakeAtkAdjMax(nObjCollision::SHAKE_ATTACK_ADJ_SUM);
    f32 min = sObjCollision::getInstance()->getShakeAtkAdjMin(nObjCollision::SHAKE_ATTACK_ADJ_SUM);
    if (shakeAttackAdj > max) {
        shakeAttackAdj = max;
    }
    if (shakeAttackAdj < min) {
        shakeAttackAdj = min;
    }
    shakeAttackAdj += 1.0f;
    if (shakeAttackAdj < 1.1920929e-07f) {
        shakeAttackAdj = 0.0f;
    }
    return shakeAttackAdj;
}

f32 cpHpDamageCtrl::calcShakeDefenceAdj(cHitInfoAfter* pHitInfo) {
    f32 shakeDefenceAdj = 0.0f;
    for (u32 i = 0; i < nObjCollision::SHAKE_DEFENCE_ADJ_TYPE_NUM; i++) {
        f32 adj = pHitInfo->mBlowShrinkDmInfo.getShakeDefenceAdj(static_cast<nObjCollision::SHAKE_DEFENCE_ADJ_TYPE>(i));
        f32 max = sObjCollision::getInstance()->getShakeDefAdjMax(static_cast<nObjCollision::SHAKE_DEFENCE_ADJ_TYPE>(i));
        f32 min = sObjCollision::getInstance()->getShakeDefAdjMin(static_cast<nObjCollision::SHAKE_DEFENCE_ADJ_TYPE>(i));
        if (adj > max) {
            adj = max;
        }
        if (adj < min) {
            adj = min;
        }
        shakeDefenceAdj += adj;
    }
    f32 max = sObjCollision::getInstance()->getShakeDefAdjMax(nObjCollision::SHAKE_DEFENCE_ADJ_SUM);
    f32 min = sObjCollision::getInstance()->getShakeDefAdjMin(nObjCollision::SHAKE_DEFENCE_ADJ_SUM);
    if (shakeDefenceAdj > max) {
        shakeDefenceAdj = max;
    }
    if (shakeDefenceAdj < min) {
        shakeDefenceAdj = min;
    }
    shakeDefenceAdj += 1.0f;
    if (shakeDefenceAdj < 1.1920929e-07f) {
        shakeDefenceAdj = 0.0f;
    }
    return shakeDefenceAdj;
}

void cpHpDamageCtrl::callbackDamageAfter_apply(cHitInfoAfter* pHitInfo) {
    if (pHitInfo->isCalcHpDamage()) {
        applyDamageToHp(pHitInfo);
    }
    checkShrinkBlow(pHitInfo);
    if (!isRequestDie()) {
        return;
    }
    requestCallBackDie(pHitInfo);
}

void cpHpDamageCtrl::applyDamageToHp(cHitInfoAfter* pHitInfo) {
    if (pHitInfo != nullptr) {
        uDDOModel* t0 = pHitInfo->mCommonInfo.getAttckerPtr();
        if (sObjCollision::getInstance()->isDamageApply(t0, pHitInfo->mCommonInfo.mpDfdModel, pHitInfo)) {
            cParentRegionStatus* t2 = pHitInfo->mCommonInfo.mpParentRegion[0];
            if (t2 != nullptr) {
                t2->callbackDamageAfter(pHitInfo);
                if (!t2->isMainRegion()) {
                    if (t2->isDamageToMain()) {
                        u32 v0_0 = mParentRegionStatusArray.mLength;
                        if (v0_0 != 0) {
                            MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
                            for (unsigned int i0_2 = 0;;) {
                                if (v0_1[i0_2] != nullptr) {
                                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 0) {
                                        static_cast<cParentRegionStatus*>(v0_1[i0_2])->callbackDamageAfter(pHitInfo);
                                        return;
                                    }
                                }
                                if ((i0_2 + 1u) < v0_0) {
                                    i0_2 = i0_2 + 1u;
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                }
            } else {
                if (pHitInfo->mCommonInfo.mpDfdModel != nullptr) {
                    if (pHitInfo->mCommonInfo.mpDfdModel->mIsEnemy) {
                        MT_CHAR str[512];
                        sprintf(str, "敵のダメージ部位が登録されていないため、ダメージを反映できません。\n「ddoDoc/02_セクション/プログラマ/プログラマ向け資料/敵パラメータ不具合確認方法」の「ダメージ部位の設定確認」を参考に\nem%xの部位関連のリソースを確認して下さい。", nEnemy::emBaseInfoTbl[*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pHitInfo->mCommonInfo.mpDfdModel) + 10008)].id);
                    }
                }
            }
        }
    }
}

void cpHpDamageCtrl::checkShrinkBlow(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    cParentRegionStatus* pRegionP = pHitInfo->mCommonInfo.mpParentRegion[1];
    uDDOModel* pDefender = pHitInfo->mCommonInfo.mpDfdModel;
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    cBlowShrinkDmInfo& blowShrinkInfo = pHitInfo->mBlowShrinkDmInfo;
    if (pRegionP == nullptr || pDefender == nullptr || pAttackParam == nullptr) {
        return;
    }
    if (!pHitInfo->mIsReceiveInfo) {
        uDDOModel* pAttacker = pHitInfo->mCommonInfo.getAttckerPtr();
        nObjCollision::CALC_DAMADE_MODE calcMode = sObjCollision::getInstance()->getCalcMode(pAttacker, pDefender, nObjCollision::KIND_APPLY_ENDURANCE);
        if (calcMode == nObjCollision::MODE_LOCAL_NONE) {
            return;
        }
    }
    applyShrinkBlowDamage(pHitInfo, pRegionP, pDefender);
    nObjCollision::REACTION_TYPE reactionType = nObjCollision::REACTION_NONE;
    if (pAttackParam->mSPReactionType2 != 2) {
        if (pAttackParam->mSPReactionType2 != 1) {
            if (mDownInfo.mIsActive) {
                reactionType = nObjCollision::REACTION_DOWN;
                blowShrinkInfo.setBlowReason(nObjCollision::BLOW_REASON_ENDURANCE, nObjCollision::REACTION_DOWN);
            } else if (mShakeInfo.mIsActive) {
                reactionType = nObjCollision::REACTION_SHAKE;
                blowShrinkInfo.setBlowReason(nObjCollision::BLOW_REASON_ENDURANCE, nObjCollision::REACTION_SHAKE);
            } else if (mRageShrinkInfo.mIsActive) {
                reactionType = nObjCollision::REACTION_BLOW;
                blowShrinkInfo.setBlowReason(nObjCollision::BLOW_REASON_RAGE_SHRINK, nObjCollision::REACTION_BLOW);
            } else if (pRegionP->mBlowInfo.mIsActive && pAttackParam->mBlowType2 != 0) {
                reactionType = nObjCollision::REACTION_BLOW;
                if (blowShrinkInfo.mForceBlowType == nObjCollision::FORCE_REACTION_NONE) {
                    blowShrinkInfo.setBlowReason(nObjCollision::BLOW_REASON_ENDURANCE, nObjCollision::REACTION_BLOW);
                } else {
                    blowShrinkInfo.setBlowReason(nObjCollision::BLOW_REASON_FORCE, nObjCollision::REACTION_BLOW);
                }
            } else if (pRegionP->mShrinkInfo.mIsActive && pAttackParam->mShrinkType2 != 0) {
                reactionType = nObjCollision::REACTION_SHRINK;
                if (blowShrinkInfo.mForceShrinkType == nObjCollision::FORCE_REACTION_NONE) {
                    blowShrinkInfo.setBlowReason(nObjCollision::BLOW_REASON_ENDURANCE, nObjCollision::REACTION_SHRINK);
                } else {
                    blowShrinkInfo.setBlowReason(nObjCollision::BLOW_REASON_FORCE, nObjCollision::REACTION_SHRINK);
                }
            }
        } else {
            if (!pDefender->isDamageAttrActive(0x800000)) {
                reactionType = nObjCollision::REACTION_QUAKE;
            }
            if (mpModel->isHuman()) {
                uHuman* pHm = static_cast<uHuman*>(mpModel);
                s32 level, param;
                if (pHm->getContextPlayerInfo() != nullptr && pHm->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0198, level, param, 0)) {
                    reactionType = nObjCollision::REACTION_NONE;
                }
                if (pHm->getContextPlayerInfo() != nullptr && pHm->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0450, level, param, 0)) {
                    reactionType = nObjCollision::REACTION_NONE;
                }
            }
        }
    } else {
        if (!pDefender->isDamageAttrActive(0x800000)) {
            reactionType = nObjCollision::REACTION_STORM;
        }
        if (mpModel->isHuman()) {
            uHuman* pHm = static_cast<uHuman*>(mpModel);
            s32 level, param;
            if (pHm->getContextPlayerInfo() != nullptr && pHm->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0197, level, param, 0)) {
                reactionType = nObjCollision::REACTION_NONE;
            }
            if (pHm->getContextPlayerInfo() != nullptr && pHm->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0449, level, param, 0)) {
                reactionType = nObjCollision::REACTION_NONE;
            }
        }
    }
    if (mShakeInfo.mIsActive) {
        if (reactionType == nObjCollision::REACTION_SHAKE) {
            if (pDefender->isObjStatus(0x400000000ul)) {
                reactionType = nObjCollision::REACTION_DOWN;
            }
        }
    }
    switch (reactionType) {
        case nObjCollision::REACTION_NONE:
            if (pHitInfo->isCalcFlick()) {
                if (pDefender->isMaster() && !pHitInfo->mIsReceiveInfo) {
                    pDefender->callbackFlick(pHitInfo);
                }
            }
            break;
        case nObjCollision::REACTION_QUAKE:
            if (pDefender->isEnableQuake(pHitInfo)) {
                if (pDefender->isMaster()) {
                    pDefender->callbackQuake(pHitInfo);
                }
            } else {
                cAttackParam* pParam = pHitInfo->mCommonInfo.mpAttackParam;
                if (pParam != nullptr) {
                    pParam->mHitStopTime = 0.0f;
                }
            }
            break;
        case nObjCollision::REACTION_STORM:
            if (pDefender->isEnableStorm(pHitInfo)) {
                if (pDefender->isMaster()) {
                    pDefender->callbackStorm(pHitInfo);
                }
            } else {
                cAttackParam* pParam = pHitInfo->mCommonInfo.mpAttackParam;
                if (pParam != nullptr) {
                    pParam->mHitStopTime = 0.0f;
                }
            }
            break;
        case nObjCollision::REACTION_DOWN:
            if (pDefender->isMaster()) {
                if (pDefender->callbackDown(pHitInfo)) {
                    resetEndurance_ActDown();
                }
            }
            break;
        case nObjCollision::REACTION_BLOW:
            if (pDefender->isMaster()) {
                pDefender->callbackBlow(pHitInfo);
            }
            if (blowShrinkInfo.mBlowReason[nObjCollision::REACTION_BLOW] != nObjCollision::BLOW_REASON_RAGE_SHRINK) {
                resetEndurance_ActBlow();
            }
            break;
        case nObjCollision::REACTION_SHAKE:
            if (pDefender->isMaster()) {
                pDefender->callbackShake(pHitInfo);
            }
            break;
        case nObjCollision::REACTION_SHRINK:
            if (pDefender->isMaster()) {
                pDefender->callbackShrink(pHitInfo);
            }
            if (!pRegionP->mShrinkInfo.mIsTimerActive) {
                pRegionP->mShrinkInfo.mIsTimerActive = true;
                pRegionP->mShrinkInfo.mResetTimer = 0.0f;
            }
            break;
    }
}

void cpHpDamageCtrl::applyShrinkBlowDamage(cHitInfoAfter* pHitInfo, cParentRegionStatus* pRegionP, uDDOModel* pDefender) {
    pRegionP->mShrinkInfo.mIsActive = false;
    pRegionP->mBlowInfo.mIsActive = false;
    mDownInfo.mIsActive = false;
    mShakeInfo.mIsActive = false;
    mRageShrinkInfo.mIsActive = false;
    cBlowShrinkDmInfo& BlowShrinkDmInfo = pHitInfo->mBlowShrinkDmInfo;
    bool isCalcShrink = true;
    bool isCalcBlow = true;
    bool isCalcDown = true;
    bool isCalcShake = true;
    bool isCalcRageShrink = true;
    nObjCollision::UNIT_INV_THROUGH_TYPE invThroughType = nObjCollision::INV_THROUGH_TYPE_NONE;
    if (pHitInfo->checkAttackParamGuard(nObjCollision::GUARD_ANGLE_NO_GUARD)) {
        invThroughType = nObjCollision::INV_THROUGH_TYPE_NO_GUARD;
    }
    if (pHitInfo->mHpDamageInfo.mIsRelustNoDamage) {
        if (pHitInfo->checkAttackParamFlag(0x400)) {
            isCalcShrink = false;
        }
    }
    if (pDefender->getInvincibleCtrlPtr() != nullptr && pDefender->getInvincibleCtrlPtr()->isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_SHRINK_INV, invThroughType)) {
        isCalcShrink = false;
    }
    if (pHitInfo->mHpDamageInfo.mIsRelustNoDamage) {
        if (pHitInfo->checkAttackParamFlag(0x800)) {
            isCalcBlow = false;
        }
    }
    if (pDefender->isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_BLOW_INV, invThroughType)) {
        isCalcBlow = false;
    }
    if (pDefender->isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_DOWN_INV, invThroughType)) {
        isCalcDown = false;
    }
    if (pDefender->isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_SHAKE_INV, invThroughType)) {
        isCalcShake = false;
    }
    if (pHitInfo->checkAttackParamFlag(0x100)) {
        BlowShrinkDmInfo.setForceBlowType(nObjCollision::FORCE_REACTION_ATTACK_PARAM);
    }
    if (pHitInfo->checkAttackParamFlag(0x80)) {
        BlowShrinkDmInfo.setForceShrinkType(nObjCollision::FORCE_REACTION_ATTACK_PARAM);
    }
    bool isSwitch = isSwitchShakeToDown(pHitInfo->mCommonInfo.mpDfdModel);
    if (!pHitInfo->mIsShrinkBlow) {
        isCalcShrink = false;
        isCalcBlow = false;
        if (isSwitch) {
            isCalcShake = false;
        } else {
            isCalcDown = false;
        }
    }
    if (!pHitInfo->mIsShake) {
        if (isSwitch) {
            isCalcDown = false;
        } else {
            isCalcShake = false;
        }
    }
    if (BlowShrinkDmInfo.mIsRageShrink_Shrink) {
        isCalcRageShrink = isCalcShrink;
    } else {
        isCalcRageShrink = isCalcBlow;
    }
    if (mpModel->isEnemy()) {
        uEnemy* pEnemy = static_cast<uEnemy*>(mpModel);
        if (pEnemy->isActiveRageShrink()) {
            isCalcShrink = false;
            isCalcBlow = false;
        } else {
            isCalcRageShrink = false;
        }
    } else {
        isCalcRageShrink = false;
    }
    applyShrinkBlowDamage_Shrink(pHitInfo, pRegionP, pDefender, isCalcShrink);
    applyShrinkBlowDamage_Blow(pHitInfo, pRegionP, pDefender, isCalcBlow);
    applyShrinkBlowDamage_RageShrink(pHitInfo, pRegionP, pDefender, isCalcRageShrink);
    applyShrinkBlowDamage_Down(pHitInfo, pRegionP, pDefender, isCalcDown);
    applyShrinkBlowDamage_Shake(pHitInfo, pRegionP, pDefender, isCalcShake);
}

void cpHpDamageCtrl::applyShrinkBlowDamage_Down(cHitInfoAfter* pHitInfo, cParentRegionStatus* pRegionP, uDDOModel* pDefender, bool isCalc) {
    bool t0 = pHitInfo->checkAttackParamGuard(nObjCollision::GUARD_ANGLE_NO_GUARD);
    if (pHitInfo->mBlowShrinkDmInfo.getForceDownType() != nObjCollision::FORCE_REACTION_ATTACK_PARAM) {
        if (pHitInfo->mBlowShrinkDmInfo.getForceDownType() == nObjCollision::FORCE_REACTION_COMPONENT) {
            mDownInfo.updateEnduranceForceActive();
            if (pDefender->isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_DOWN_REACT, nObjCollision::INV_THROUGH_TYPE_REACT_COMP)) {
                mDownInfo.holdOneEndurance();
            }
        } else {
            if (isCalc) {
                mDownInfo.updateEndurance(pHitInfo->mBlowShrinkDmInfo.mDownValue);
                if (pHitInfo->mHitInfoType == nObjCollision::HIT_INFO_TYPE_SHRINK_BOUNUS) {
                    if (pHitInfo->mCommonInfo.mpDfdModel != nullptr) {
                        if (pHitInfo->mCommonInfo.mpDfdModel->mIsEnemy) {
                            if (static_cast<uEnemy*>(pHitInfo->mCommonInfo.mpDfdModel)->isSwitchShakeToDown()) {
                                mRageShrinkInfo.reset();
                            }
                        }
                    }
                }
                if (1.1920929e-7f >= pHitInfo->mBlowShrinkDmInfo.mDownCutRate) {
                    mDownInfo.holdOneEndurance();
                }
            } else {
                pHitInfo->mBlowShrinkDmInfo.mDownValue = 0.0f;
            }
            if (pDefender->isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_DOWN_REACT, static_cast<nObjCollision::UNIT_INV_THROUGH_TYPE>(t0))) {
                mDownInfo.holdOneEndurance();
            }
        }
    } else {
        mDownInfo.updateEnduranceForceActive();
        if (pDefender->isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_DOWN_REACT, static_cast<nObjCollision::UNIT_INV_THROUGH_TYPE>(t0))) {
            mDownInfo.holdOneEndurance();
        }
    }
}

void cpHpDamageCtrl::applyShrinkBlowDamage_Shake(cHitInfoAfter* pHitInfo, cParentRegionStatus* pRegionP, uDDOModel* pDefender, bool isCalc) {
    bool t0 = pHitInfo->checkAttackParamGuard(nObjCollision::GUARD_ANGLE_NO_GUARD);
    if (pHitInfo->mBlowShrinkDmInfo.getForceShakeType() != nObjCollision::FORCE_REACTION_ATTACK_PARAM) {
        if (pHitInfo->mBlowShrinkDmInfo.getForceShakeType() == nObjCollision::FORCE_REACTION_COMPONENT) {
            mShakeInfo.updateEnduranceForceActive();
            if (pDefender->isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_SHAKE_REACT, nObjCollision::INV_THROUGH_TYPE_REACT_COMP)) {
                mShakeInfo.holdOneEndurance();
            }
        } else {
            if (isCalc) {
                mShakeInfo.updateEndurance(pHitInfo->mBlowShrinkDmInfo.mShakeValue);
                if (pHitInfo->mHitInfoType == nObjCollision::HIT_INFO_TYPE_SHRINK_BOUNUS) {
                    if (pHitInfo->mCommonInfo.mpDfdModel != nullptr) {
                        if (pHitInfo->mCommonInfo.mpDfdModel->mIsEnemy) {
                            if (!static_cast<uEnemy*>(pHitInfo->mCommonInfo.mpDfdModel)->isSwitchShakeToDown()) {
                                mRageShrinkInfo.reset();
                            }
                        } else {
                            mRageShrinkInfo.reset();
                        }
                    } else {
                        mRageShrinkInfo.reset();
                    }
                }
                if (1.1920929e-7f >= pHitInfo->mBlowShrinkDmInfo.mShakeCutRate) {
                    mShakeInfo.holdOneEndurance();
                }
            } else {
                pHitInfo->mBlowShrinkDmInfo.mShakeValue = 0.0f;
            }
            if (pDefender->isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_SHAKE_REACT, static_cast<nObjCollision::UNIT_INV_THROUGH_TYPE>(t0))) {
                mShakeInfo.holdOneEndurance();
            }
        }
    } else {
        mShakeInfo.updateEnduranceForceActive();
        if (pDefender->isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_SHAKE_REACT, static_cast<nObjCollision::UNIT_INV_THROUGH_TYPE>(t0))) {
            mShakeInfo.holdOneEndurance();
        }
    }
}

void cpHpDamageCtrl::callbackGuard_make(cHitInfo* pHitInfo) {
    makePawnGuardAdj(pHitInfo);
}

bool cpHpDamageCtrl::isDead() {
    u32 v0_0 = mParentRegionStatusArray.mLength;
    bool v3_0;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 0) {
                    v3_0 = static_cast<cParentRegionStatus*>(v0_1[i0_2])->isDead();
                    return v3_0;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
        v3_0 = false;
    } else {
        v3_0 = false;
    }
    return v3_0;
}

void cpHpDamageCtrl::setRespawn(bool isRescue, u32 option) {
    cParentRegionStatus* pMainRegion = findParentRegionFromNo(0);
    if (pMainRegion == nullptr) {
        return;
    }
    HP_DATATYPE hp = pMainRegion->getHpMax();
    if (isRescue) {
        hp *= 0.5f;
    }
    if (option & 1) {
        if (mpModel->isHuman()) {
            uHuman* pHu = static_cast<uHuman*>(mpModel);
            cOcdStatusParam* pStatusParam = pHu->getOcdCtrlPtr()->getStatusParam(nObjCondition::OCD_GOOD_HIT_POINT);
            if (pStatusParam != nullptr && pHu->getContextPlayerInfo() != nullptr) {
                hp += (pHu->getContextPlayerInfo()->getMaxHP() + pHu->getContextPlayerInfo()->getBaseInfo().getGainHp()) * pStatusParam->getFreeParam0() * 0.5f;
            }
        }
    }
    pMainRegion->setHp(hp);
    pMainRegion->setIsDead(false);
}

void cpHpDamageCtrl::setDeadRecover(HP_DATATYPE hp) {
    HP_DATATYPE hpmax = mParentRegionStatusArray.mLength;
    if (hpmax != 0) {
        MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
        for (unsigned int i0_2 = 0;;) {
            MtObject* t0 = v0_1[i0_2];
            if (t0 != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 8)) == 0) {
                    HP_DATATYPE t1 = static_cast<cParentRegionStatus*>(t0)->getHpMax();
                    static_cast<cParentRegionStatus*>(t0)->setHp((t1 < hp) ? t1 : hp);
                    static_cast<cParentRegionStatus*>(t0)->setIsDead(false);
                    return;
                }
            }
            if ((i0_2 + 1u) < static_cast<unsigned int>(hpmax)) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
    }
}

void cpHpDamageCtrl::resetEndurance_ActShake() {
    mShakeInfo.reset();
    u32 i = 0;
    if (mParentRegionStatusArray.mLength != 0) {
        do {
            if (mParentRegionStatusArray.getBuffer()[static_cast<int>(i)] != nullptr) {
                static_cast<cParentRegionStatus*>(mParentRegionStatusArray.getBuffer()[static_cast<int>(i)])->mBlowInfo.reset();
                static_cast<cParentRegionStatus*>(mParentRegionStatusArray.getBuffer()[static_cast<int>(i)])->mShrinkInfo.reset();
            }
            i += 1u;
        } while (i < mParentRegionStatusArray.mLength);
    }
}

void cpHpDamageCtrl::resetEndurance_RageStart() {
    if (mpModel != nullptr) {
        if (mpModel->mIsEnemy) {
            if (static_cast<uEnemy*>(mpModel)->isSwitchShakeToDown()) {
                mDownInfo.reset();
            }
        }
    }
    mShakeInfo.reset();
    mRageShrinkInfo.reset();
}

void cpHpDamageCtrl::regionRegenerateAll() {
    u32 v0_9 = mParentRegionStatusArray.mLength;
    if (v0_9 != 0) {
        for (u32 i = 0;;) {
            MtObject* t0 = mParentRegionStatusArray.mpArray[i];
            if (t0 != nullptr) {
                if (mpModel->isMaster()) {
                    if (static_cast<cParentRegionStatus*>(t0)->isEnableRegenerate(true)) {
                        static_cast<cParentRegionStatus*>(t0)->regenerateMaster(static_cast<cParentRegionStatus*>(t0)->getHpMax());
                        static_cast<cParentRegionStatus*>(t0)->regenerateMasterSlave();
                    }
                } else {
                    if (static_cast<cParentRegionStatus*>(t0)->isEnableRegenerate(false)) {
                        static_cast<cParentRegionStatus*>(t0)->regenerateMasterSlave();
                    }
                }
            }
            if (v0_9 != (i + 1u)) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
}

void cpHpDamageCtrl::regionRegenerate(nRegionStatus::P_REGION_TYPE regionNo) {
    u32 num = mParentRegionStatusArray.mLength;
    if (num != 0) {
        MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
        for (u32 i = 0;;) {
            cParentRegionStatus* pRegion = static_cast<cParentRegionStatus*>(v0_1[i]);
            if (pRegion != nullptr) {
                if (pRegion->mNo == static_cast<unsigned int>(regionNo)) {
                    if (mpModel->isMaster()) {
                        if (pRegion->isEnableRegenerate(true)) {
                            pRegion->regenerateMaster(pRegion->getHpMax());
                            pRegion->regenerateMasterSlave();
                        }
                    } else {
                        if (pRegion->isEnableRegenerate(false)) {
                            pRegion->regenerateMasterSlave();
                        }
                    }
                    return;
                }
            }
            if ((i + 1u) < num) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
}

void cpHpDamageCtrl::regionErosionRegenerateCateAll() {
    u32 v0_9 = mParentRegionStatusArray.mLength;
    if (v0_9 != 0) {
        for (u32 i = 0;;) {
            MtObject* t0 = mParentRegionStatusArray.mpArray[i];
            if (t0 != nullptr) {
                cParentRegionStatus* pRegion = static_cast<cParentRegionStatus*>(t0);
                if (nErosionEnemy::isErosionRegion(pRegion->getRegionCategory())) {
                    if (mpModel->isMaster()) {
                        if (pRegion->isEnableRegenerate(true)) {
                            pRegion->regenerateMaster(pRegion->getHpMax());
                            pRegion->regenerateMasterSlave();
                        }
                    } else {
                        if (pRegion->isEnableRegenerate(false)) {
                            pRegion->regenerateMasterSlave();
                        }
                    }
                }
            }
            if (v0_9 != (i + 1u)) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
}

void cpHpDamageCtrl::regionErosionRegenerateCateInit() {
    if (mpModel->mIsEnemy) {
        cpErosionEnemy* pCpErosionEnemy = static_cast<uEnemy*>(mpModel)->getErosionEnemy();
        if (pCpErosionEnemy != nullptr) {
            if (pCpErosionEnemy->mErosionProgression == nErosionEnemy::EROSION_PROGRESSION_NONE) {
                nRegionStatus::P_REGION_TYPE t1 = pCpErosionEnemy->getInactiveRegionNo_PriorityHigh();
                if (t1 != nRegionStatus::P_REGION_INVALID) {
                    regionRegenerate(t1);
                    return;
                }
            } else {
                u32 v0_10 = mParentRegionStatusArray.mLength;
                if (v0_10 != 0) {
                    for (u32 i = 0;;) {
                        MtObject* t0 = mParentRegionStatusArray.mpArray[i];
                        if (t0 != nullptr) {
                            if (nErosionEnemy::isErosionRegion(static_cast<cParentRegionStatus*>(t0)->getRegionCategory())) {
                                if (pCpErosionEnemy->isErosionRegionActiveInit(static_cast<cParentRegionStatus*>(t0)->getRegionCategory())) {
                                    if (mpModel->isMaster()) {
                                        if (static_cast<cParentRegionStatus*>(t0)->isEnableRegenerate(true)) {
                                            static_cast<cParentRegionStatus*>(t0)->regenerateMaster(static_cast<cParentRegionStatus*>(t0)->getHpMax());
                                            static_cast<cParentRegionStatus*>(t0)->regenerateMasterSlave();
                                        }
                                    } else {
                                        if (static_cast<cParentRegionStatus*>(t0)->isEnableRegenerate(false)) {
                                            static_cast<cParentRegionStatus*>(t0)->regenerateMasterSlave();
                                        }
                                    }
                                }
                            }
                        }
                        if (v0_10 != (i + 1u)) {
                            i = i + 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
}

void cpHpDamageCtrl::regionErosionRegeneratePriority() {
    uEnemy* pEnemy = static_cast<uEnemy*>(mpModel);
    if (!pEnemy->uDDOModel::mIsEnemy) {
        return;
    }
    cpErosionEnemy* pCpErosionEnemy = pEnemy->getErosionEnemy();
    if (pCpErosionEnemy == nullptr) {
        return;
    }
    if (pCpErosionEnemy->isErosionRegionActiveNone()) {
        regionErosionRegenerateCateInit();
    } else {
        nRegionStatus::P_REGION_TYPE regionNo = pCpErosionEnemy->getInactiveRegionNo_PriorityHigh();
        if (regionNo != nRegionStatus::P_REGION_INVALID) {
            regionRegenerate(regionNo);
        }
    }
}

void cpHpDamageCtrl::setupRegionDie(nRegionStatus::P_REGION_CATEGORY category) {
    u32 v0_0 = mParentRegionStatusArray.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
        for (unsigned int i0_2 = 0;;) {
            cParentRegionStatus* pRegion = static_cast<cParentRegionStatus*>(v0_1[i0_2]);
            if (pRegion != nullptr) {
                if (pRegion->mRegionCategory == category) {
                    pRegion->setHp(0ul);
                    pRegion->setIsDead(true);
                    return;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
    }
}

cParentRegionStatus* cpHpDamageCtrl::findRegionFromCategory(nRegionStatus::P_REGION_CATEGORY category) const {
    if (mParentRegionStatusArray.mLength != 0) {
        u32 i = 0;
        do {
            cParentRegionStatus* pRegion = static_cast<cParentRegionStatus*>(mParentRegionStatusArray.mpArray[i]);
            if (pRegion != nullptr) {
                if (pRegion->mRegionCategory == category) {
                    return pRegion;
                }
            }
            i += 1u;
        } while (i < mParentRegionStatusArray.mLength);
    }
    return nullptr;
}

nRegionStatus::REGION_REGENERATE_PRIORITY cpHpDamageCtrl::getRegenerateProprity(nRegionStatus::P_REGION_TYPE type) const {
    if (mParentRegionStatusArray.mLength != 0) {
        unsigned int i2 = 0;
        do {
            if (mParentRegionStatusArray.mpArray[i2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mParentRegionStatusArray.mpArray[i2]) + 8)) == static_cast<unsigned int>(type)) {
                    return static_cast<cParentRegionStatus*>(mParentRegionStatusArray.mpArray[i2])->getRegenerateProprity();
                }
            }
            i2 += 1u;
        } while (i2 < mParentRegionStatusArray.mLength);
    }
    return nRegionStatus::REGION_REGENERATE_PRIORITY_LOW_LOW;
}

bool cpHpDamageCtrl::isDeadDying() const {
    return isDead() || isDying();
}

bool cpHpDamageCtrl::isDead(u32 index) const {
    const cParentRegionStatus* pRegion = findParentRegionFromNo(index);
    if (pRegion != nullptr) {
        return pRegion->isDead();
    }
    return false;
}

HP_DATATYPE cpHpDamageCtrl::getHpRoot() const {
    u32 v0_0 = mParentRegionStatusArray.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 0) {
                    return static_cast<cParentRegionStatus*>(v0_1[i0_2])->getHp();
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
    }
    return 0;
}

HP_DATATYPE cpHpDamageCtrl::getHpMaxRoot() const {
    u32 v0_0 = mParentRegionStatusArray.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 0) {
                    return static_cast<cParentRegionStatus*>(v0_1[i0_2])->getHpMax();
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
    }
    return 0;
}

HP_DATATYPE cpHpDamageCtrl::getHp(const u32 index) const {
    u32 v0_0 = mParentRegionStatusArray.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == index) {
                    return static_cast<cParentRegionStatus*>(v0_1[i0_2])->getHp();
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
    }
    return 0;
}

HP_DATATYPE cpHpDamageCtrl::getHpMax(const u32 index) const {
    u32 v0_0 = mParentRegionStatusArray.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == index) {
                    return static_cast<cParentRegionStatus*>(v0_1[i0_2])->getHpMax();
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
    }
    return 0;
}

void cpHpDamageCtrl::healHp(const HP_DATATYPE hp, const u32 index, bool isForce) {
    u32 v0_2 = mParentRegionStatusArray.mLength;
    if (v0_2 != 0) {
        MtObject* * v0_3 = mParentRegionStatusArray.mpArray;
        for (unsigned int i0_0 = 0;;) {
            if (v0_3[i0_0] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3[i0_0]) + 8)) == index) {
                    static_cast<cParentRegionStatus*>(v0_3[i0_0])->healHp(hp, isForce);
                    return;
                }
            }
            if ((i0_0 + 1u) < v0_2) {
                i0_0 = i0_0 + 1u;
            } else {
                break;
            }
        }
    }
}

void cpHpDamageCtrl::addDamage(HP_DATATYPE damage, bool isNoDeath, u32 index) {
    u32 v0_3 = mParentRegionStatusArray.mLength;
    if (v0_3 != 0) {
        MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
        for (unsigned int i0_0 = 0;;) {
            if (v0_1[i0_0] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_0]) + 8)) == index) {
                    static_cast<cParentRegionStatus*>(v0_1[i0_0])->addDamage(damage, isNoDeath, nObjCollision::INV_THROUGH_TYPE_NONE);
                    mLastDamageTime = 0.0f;
                    return;
                }
            }
            if ((i0_0 + 1u) < v0_3) {
                i0_0 = i0_0 + 1u;
            } else {
                break;
            }
        }
    }
}

void cpHpDamageCtrl::requestDie() {
    mIsRequestDie = true;
}

f32 cpHpDamageCtrl::getHpRate(u32 index) const {
    u32 v0_0 = mParentRegionStatusArray.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == index) {
                    return static_cast<cParentRegionStatus*>(v0_1[i0_2])->getHpRate();
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
    }
    return 0.0f;
}

cParentRegionStatus* cpHpDamageCtrl::getParentRegion(u32 index) const {
    if (index < mParentRegionStatusArray.mLength) {
        return static_cast<cParentRegionStatus*>(mParentRegionStatusArray.mpArray[index]);
    } else {
        return nullptr;
    }
}

cChildRegionStatus* cpHpDamageCtrl::getChildRegion(u32 index) const {
    if (index < mChildRegionStatusArray.mLength) {
        return static_cast<cChildRegionStatus*>(mChildRegionStatusArray.mpArray[index]);
    } else {
        return nullptr;
    }
}

cChildRegionStatus* cpHpDamageCtrl::findChildRegionFromNo(u32 no) const {
    if (mChildRegionStatusArray.mLength != 0) {
        u32 i = 0;
        do {
            cChildRegionStatus* pRegion = static_cast<cChildRegionStatus*>(mChildRegionStatusArray.mpArray[i]);
            if (pRegion != nullptr) {
                if (pRegion->mNo == no) {
                    return pRegion;
                }
            }
            i += 1u;
        } while (i < mChildRegionStatusArray.mLength);
    }
    return nullptr;
}

const cRegionBreakInfo* cpHpDamageCtrl::getRegionBreakInfo(nRegionStatus::P_REGION_TYPE regionNo) const {
    cParentRegionStatus* pRegion = findParentRegionFromNo(regionNo);
    if (pRegion != nullptr) {
        rRegionBreakInfo* pInfoRes = pRegion->mpRegionBreakInfo;
        if (pInfoRes != nullptr) {
            u32 dataNum = pInfoRes->getDataNum();
            if (dataNum != 0) {
                return pInfoRes->getData(0);
            }
        }
    }
    return nullptr;
}

void cpHpDamageCtrl::initParentRegion(rParentRegionStatusParam* pParentParamRes, bool initSet) {
    if (!pParentParamRes) {
        return;
    }
    mParentRegionStatusArray.deleteAll(true);
    u32 dataNum = pParentParamRes->getDataNum();
    for (u32 i = 0; i < dataNum; i++) {
        cParentRegionStatusParam* pData = pParentParamRes->getData(i);
        if (!pData) {
            continue;
        }
        cParentRegionStatus* pRegion = new (16u) cParentRegionStatus;
        if (pRegion) {
            pRegion->setModel(mpModel);
            pRegion->setOwnerClass(this);
            pRegion->setParamFromRes(pData, initSet);
            mParentRegionStatusArray.add(pRegion);
        }
        if (pData->mNo == 0) {
            mDownInfo.mEnduranceMax = pData->mDownPMax;
            mDownInfo.mEndurance = mDownInfo.mEnduranceMax;
            mDownInfo.mCureSpeed = pData->mDownPSpeed;
            mDownInfo.mResetTimerMax = pData->mShPResetTimerMax;
            mDownInfo.mResetTimer = mDownInfo.mResetTimerMax;
            mShakeInfo.mEnduranceMax = pData->mShakePMax;
            mShakeInfo.mEndurance = mShakeInfo.mEnduranceMax;
            mShakeInfo.mCureSpeed = pData->mShakePSpeed;
            mShakeInfo.mResetTimerMax = pData->mShakeResetTimerMax;
            mShakeInfo.mResetTimer = mShakeInfo.mResetTimerMax;
            mRageShrinkInfo.mEnduranceMax = pData->mRageShrinkMax;
            mRageShrinkInfo.mEndurance = mRageShrinkInfo.mEnduranceMax;
            mRageShrinkInfo.mCureSpeed = 0.0f;
            mRageShrinkInfo.mResetTimerMax = 0.0f;
            mRageShrinkInfo.mResetTimer = 0.0f;
        }
    }
    updateUseRegionBit();
}

void cpHpDamageCtrl::initChildRegion(rChildRegionStatusParam* pChildParamRes) {
    if (pChildParamRes != nullptr) {
        if (mChildRegionStatusArray.mLength != 0) {
            u32 v0_0 = mChildRegionStatusArray.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mChildRegionStatusArray.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete mChildRegionStatusArray.mpArray[i0_3];
                    v1_0 = mChildRegionStatusArray.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mChildRegionStatusArray.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mChildRegionStatusArray.mpArray));
        }
        mChildRegionStatusArray.mpArray = nullptr;
        mChildRegionStatusArray.mBufsiz = 0;
        mChildRegionStatusArray.mLength = 0;
        u32 dataNum = pChildParamRes->getDataNum();
        if (dataNum != 0) {
            for (unsigned int i3_3 = 0;;) {
                if (pChildParamRes->getData(i3_3) != nullptr) {
                    addChildRegion(pChildParamRes->getData(i3_3));
                }
                if (dataNum != (i3_3 + 1u)) {
                    i3_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

void cpHpDamageCtrl::addChildRegion(cChildRegionStatusParam* pRegionRes) {
    if (pRegionRes == nullptr) {
        return;
    }
    cChildRegionStatus* pRegion = new (16u) cChildRegionStatus();
    if (pRegion == nullptr) {
        return;
    }
    pRegion->setParamFromRes(pRegionRes);
    mChildRegionStatusArray.add(pRegion);
}

void cpHpDamageCtrl::setShP(f32 shrink, u32 regionNo) {
    cParentRegionStatus* pRegion = this->findParentRegionFromNo(regionNo);
    if (pRegion != nullptr) {
        pRegion->mShrinkInfo.mEndurance = shrink;
    }
}

void cpHpDamageCtrl::setShPMax(f32 shrinkMax, u32 regionNo) {
    cParentRegionStatus* pRegion = this->findParentRegionFromNo(regionNo);
    if (pRegion != nullptr) {
        pRegion->mShrinkInfo.mEnduranceMax = shrinkMax;
    }
}

f32 cpHpDamageCtrl::getShP(u32 regionNo) const {
    cParentRegionStatus* pRegion = this->findParentRegionFromNo(regionNo);
    return pRegion != nullptr ? pRegion->mShrinkInfo.mEndurance : 0.0f;
}

void cpHpDamageCtrl::setBlP(f32 blow, u32 regionNo) {
    cParentRegionStatus* pRegion = this->findParentRegionFromNo(regionNo);
    if (pRegion != nullptr) {
        pRegion->mBlowInfo.mEndurance = blow;
    }
}

void cpHpDamageCtrl::setBlPMax(f32 blowMax, u32 regionNo) {
    cParentRegionStatus* pRegion = this->findParentRegionFromNo(regionNo);
    if (pRegion != nullptr) {
        pRegion->mBlowInfo.mEnduranceMax = blowMax;
    }
}

f32 cpHpDamageCtrl::getBlP(u32 regionNo) const {
    cParentRegionStatus* pRegion = this->findParentRegionFromNo(regionNo);
    return pRegion != nullptr ? pRegion->mBlowInfo.mEndurance : 0.0f;
}

f32 cpHpDamageCtrl::getBlPMax(u32 regionNo) const {
    cParentRegionStatus* pRegion = this->findParentRegionFromNo(regionNo);
    return pRegion != nullptr ? pRegion->mBlowInfo.mEnduranceMax : 0.0f;
}

void cpHpDamageCtrl::setResParentRegion(rParentRegionStatusParam* pRes, bool initSet) {
    if (pRes == nullptr) {
        return;
    }
    if (mpParentRegionRes != nullptr) {
        mpParentRegionRes->release();
        mpParentRegionRes = nullptr;
    }
    mpParentRegionRes = pRes;
    pRes->addRef();
    initParentRegion(mpParentRegionRes, initSet);
}

void cpHpDamageCtrl::setResChildRegion(rChildRegionStatusParam* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpChildRegionRes != nullptr) {
        mpChildRegionRes->release();
        mpChildRegionRes = nullptr;
    }
    mpChildRegionRes = pRes;
    pRes->addRef();
    initChildRegion(mpChildRegionRes);
}

void cpHpDamageCtrl::addDamageCheatCheck(HP_DATATYPE damage) {
    if (mpModel == nullptr || !mpModel->isMaster()) {
        return;
    }
    if (static_cast<f32>(damage + 10) > sObjCollision::getInstance()->getHpDamageMax()) {
        u32 num = sObjCollision::getInstance()->getCntCheatDamageBig();
        sObjCollision::getInstance()->setCntCheatDamageBig(num + 1);
    }
    const HP_DATATYPE sum = mDamageCheatCheckSum + damage;
    setDamageCheatCheckSum(sum);
}

void cpHpDamageCtrl::startReactionRestraint(cpHpDamageCtrl::RESTRAINT_TYPE type, f32 frame) {
    mReactionRestraint[type].mIsReactionRestraint = true;
    mReactionRestraint[type].mReactionRestraintFrame = frame;
    mReactionRestraint[type].mReactionRestraintFrameMax = mReactionRestraint[type].mReactionRestraintFrame;
}

void cpHpDamageCtrl::setShrinkBounusInfo(cHitInfoAfter* pHitInfo) {
    mResultBounusPriority = nObjCollision::RESULT_BONOUS_PRIORITY_SHRINK;
    pHitInfo->setResultBounusType(nObjCollision::RESULT_BONOUS_RAGE_SHRINK_BOUNUS);
}

void cpHpDamageCtrl::cancelShrinkBounusInfo(cHitInfoAfter* pHitInfo, nObjCollision::RESULT_BONOUS_PRIORITY priority) {
    mResultBounusPriority = priority;
    pHitInfo->setResultBounusType(nObjCollision::RESULT_BONOUS_NONE);
}

const MtDTI& cpHpDamageCtrl::getDTI() const {
    return cpHpDamageCtrl::DTI;
}

const MtDTI& cDamageEffInfo::getDTI() const {
    return cDamageEffInfo::DTI;
}

const MtDTI& cDamageSeInfo::getDTI() const {
    return cDamageSeInfo::DTI;
}

inline cpHpDamageCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpHpDamageCtrl::MyDTI cpHpDamageCtrl::DTI("cpHpDamageCtrl", &::cpComponent::DTI, 728ul, 0u, 0u);

inline cDamageSeInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDamageSeInfo::MyDTI cDamageSeInfo::DTI("cDamageSeInfo", &::MtObject::DTI, 144ul, 0u, 0u);

inline cDamageEffInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDamageEffInfo::MyDTI cDamageEffInfo::DTI("cDamageEffInfo", &::MtObject::DTI, 112ul, 0u, 0u);

template MtTypedArray<cChildRegionStatus>::~MtTypedArray();

template MtTypedArray<cParentRegionStatus>::~MtTypedArray();

