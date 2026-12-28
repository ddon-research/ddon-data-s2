// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uEm015720.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cDelegate.h"
#include "cEfcHandle.h"
#include "cHitInfoAfter.h"
#include "cState.h"
#include "cStateEm015720.h"
#include "cpActionManager.h"
#include "cpComponent.h"
#include "cpDDMrlMgr.h"
#include "cpEffectProvider.h"
#include "cpEffectStatusManager.h"
#include "cpEnemySbc.h"
#include "cpHpDamageCtrl.h"
#include "cpMotionSe.h"
#include "cpOcdCtrl.h"
#include "cpRootComponent.h"
#include "cpStateManager.h"
#include "cpStatusChange.h"
#include "../../generated/shared/nDDOGame.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rCollNode.h"
#include "rEffectProvider.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sMain.h"
#include "sObjCondition.h"
#include "sPlayerManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEm4LegL.h"
#include "uEnemy.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uEm015720::MyDTI::newInstance() const {
    return new (16u) uEm015720;
}

void uEm015720::createComponent() {
    uEm4LegL::createComponent();
    cpEnemySbc* pComp = new (16u) cpEnemySbc();
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
        pComp->setEnemySbcType(cpEnemySbc::SBC_TYPE_TARASUKU);
    }
    cpStateManager* pCompState = new (16u) cpStateManager();
    if (pCompState != nullptr) {
        pCompState->setParent(getRootComponent());
        pCompState->setOwner(this);
        pCompState->setName("StateEm015720");
    }
}

void uEm015720::setupComponentPtr() {
    this->uEnemy::setupComponentPtr();
    mpEnemySbc = static_cast<cpEnemySbc*>(mComponentMgr.getRootComponent()->find(cpEnemySbc::DTI, true, true));
    mpEm015720StateManager = static_cast<cpStateManager*>(mComponentMgr.getRootComponent()->find("StateEm015720", true));
}

void uEm015720::setupActionList() {
    // workaround
    enum {
        ACT_BANK_PERSONAL = 4,
    };
    // workaround
    extern const cActList Enemy015720ActionList[20] __asm__("_ZN18nEnemyAction01572021Enemy015720ActionListE");
    uEm4LegL::setupActionList();
    if (getActMgrPtr() != nullptr) {
        getActMgrPtr()->setActionList(ACT_BANK_PERSONAL, Enemy015720ActionList, nullptr);
    }
}

void uEm015720::callbackChanceDown() {
    this->uEnemy::callbackChanceDown();
    if (isAbnormalConditionActive(8193u)) {
        recoverAbnormalCondition(8193u);
    }
    if (isAbnormalConditionActive(8194u)) {
        recoverAbnormalCondition(8194u);
    }
    if (isAbnormalConditionActive(8195u)) {
        recoverAbnormalCondition(8195u);
    }
    if (isAbnormalConditionActive(8196u)) {
        recoverAbnormalCondition(8196u);
    }
    if (!isAbnormalConditionActive(8197u)) {
        return;
    }
    recoverAbnormalCondition(8197u);
}

void uEm015720::callbackRegionBreakMasterSlave(u32 regionNo) {
    this->uEnemy::callbackRegionBreakMasterSlave(regionNo);
    if (regionNo != 7) {
        return;
    }
    if (mpEnemySbc == nullptr) {
        return;
    }
    if (!mpEnemySbc->getIsSetSbc()) {
        return;
    }
    mpEnemySbc->setTarasukSBCPartsOff();
}

__attribute__((weak)) void uEm015720::setup() {
    DDON_STUB("uEm015720::setup")
    /* stub */
}

void uEm015720::updateEnchantType() {
    mEnchantTypeOld = mEnchantType;
    mEnchantType = -1;
    mElementTypeOld = mElementType;
    mElementType = nDDOGame::ELEMENT_TYPE_INIT;
    for (unsigned int i0_3 = 8193; i0_3 <= 8197u; i0_3 += 1u) {
        if (isAbnormalConditionActive(i0_3)) {
            mEnchantType = static_cast<s32>(i0_3);
            break;
        }
    }
    if (getActMgrPtr() != nullptr) {
        u32 t0 = getActMgrPtr()->getActionNo();
        if ((t0 - 4097u) <= 5u) {
            if (((49u >> ((t0 - 4097u) & 31u)) & 1u) == 0) {
                if (!isMoveFreeze()) {
                    if (!getOcdCtrlPtr()->isOcdActive(4099u)) {
                        mElementType = sObjCondition::getInstance()->convertOcdToElement(static_cast<u32>(mEnchantType));
                    }
                }
            }
        } else {
            if (!isMoveFreeze()) {
                if (!getOcdCtrlPtr()->isOcdActive(4099u)) {
                    mElementType = sObjCondition::getInstance()->convertOcdToElement(static_cast<u32>(mEnchantType));
                }
            }
        }
    } else {
        if (!isMoveFreeze()) {
            if (!getOcdCtrlPtr()->isOcdActive(4099u)) {
                mElementType = sObjCondition::getInstance()->convertOcdToElement(static_cast<u32>(mEnchantType));
            }
        }
    }
    if (mEnchantType != -1) {
        if (mEnchantType == mEnchantTypeOld) {
            mSameEnchantTime = sMain::getInstance()->mDeltaTime + mSameEnchantTime;
        } else {
            mSameEnchantTime = 0.0f;
        }
    } else {
        mSameEnchantTime = 0.0f;
    }
}

void uEm015720::updateCarapaceCol(bool isSetup) {
    cpStatusChange* pCpStatusChange = getStatusChangePtr();
    if (pCpStatusChange == nullptr) {
        return;
    }
    if (mElementType != nDDOGame::ELEMENT_TYPE_THUNDER) {
        if (mElementType == nDDOGame::ELEMENT_TYPE_ICE) {
            pCpStatusChange->changeCollisionBitProg(28u, false, !isSetup);
            pCpStatusChange->changeCollisionBitProg(29u, false, !isSetup);
            pCpStatusChange->changeCollisionBitProg(30u, true, !isSetup);
        } else {
            if (mElementType == nDDOGame::ELEMENT_TYPE_START_ELEMENT) {
                pCpStatusChange->changeCollisionBitProg(28u, false, !isSetup);
                pCpStatusChange->changeCollisionBitProg(29u, true, !isSetup);
            } else {
                pCpStatusChange->changeCollisionBitProg(28u, true, !isSetup);
                pCpStatusChange->changeCollisionBitProg(29u, false, !isSetup);
            }
            pCpStatusChange->changeCollisionBitProg(30u, false, !isSetup);
        }
        pCpStatusChange->changeCollisionBitProg(31u, false, !isSetup);
    } else {
        pCpStatusChange->changeCollisionBitProg(28u, false, !isSetup);
        pCpStatusChange->changeCollisionBitProg(29u, false, !isSetup);
        pCpStatusChange->changeCollisionBitProg(30u, false, !isSetup);
        pCpStatusChange->changeCollisionBitProg(31u, true, !isSetup);
    }
}

void uEm015720::callbackChangeAction(cpActionManager* pAct) {
    cpActionManager* p_act_mgr = getActMgrPtr();
    if (p_act_mgr == nullptr) {
        return;
    }
    u32 action = p_act_mgr->getRequestActionNo();
    bool isSbcAction = false;
    switch (action) {
    case 0x4001:
    case 0x4005:
    case 0x4009:
    case 0x400d:
        isSbcAction = true;
        break;
    }
    if (isSbcAction) {
        mpEm015720StateManager->setState(1);
    } else {
        mpEm015720StateManager->setState(0);
    }
}

void uEm015720::kill() {
    if (mCarapaceLoopStopSe != -1) {
        if (mpMotionSe != nullptr) {
            rSoundRequest* t0 = mpMotionSe->getRequest(0u);
            if (t0 != nullptr) {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSe(t0, static_cast<u32>(mCarapaceLoopStopSe), reinterpret_cast<uintptr>(this), static_cast<const uCoord*>(this), 73, 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
            }
            mCarapaceLoopStopSe = -1;
            if (mpEfcHandleCarapace != nullptr) {
                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleCarapace, 1u);
                mpEfcHandleCarapace = nullptr;
            }
            this->uEnemy::kill();
        } else {
            mCarapaceLoopStopSe = -1;
            if (mpEfcHandleCarapace != nullptr) {
                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleCarapace, 1u);
                mpEfcHandleCarapace = nullptr;
            }
            this->uEnemy::kill();
        }
    } else {
        if (mpEfcHandleCarapace != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleCarapace, 1u);
            mpEfcHandleCarapace = nullptr;
        }
        this->uEnemy::kill();
    }
}

void uEm015720::update() {
    uEm4LegL::update();
    mLegCtrl.update();
    updateEnchantType();
    updateCarapace();
    updateChanceDown();
    updateSBC();
}

void cEm015720LegCtrl::update() {
    updateSubHpStep(mEm015720LegInfoArray.elems[0]);
    if (mEm015720LegInfoArray.elems[0].stepNo != 0) {
        mpEnemy->mpDDMrlMgr->requestMaterialAnimationLevel(static_cast<u32>(mEm015720LegInfoArray.elems[0].mRegionNo - 1), mEm015720LegInfoArray.elems[0].stepNo - 1u);
    } else {
        mpEnemy->mpDDMrlMgr->requestMaterialAnimationLevel(static_cast<u32>(mEm015720LegInfoArray.elems[0].mRegionNo - 1), 0u);
    }
    updateSubHpStep(mEm015720LegInfoArray.elems[1]);
    if (mEm015720LegInfoArray.elems[1].stepNo != 0) {
        mpEnemy->mpDDMrlMgr->requestMaterialAnimationLevel(static_cast<u32>(mEm015720LegInfoArray.elems[1].mRegionNo - 1), mEm015720LegInfoArray.elems[1].stepNo - 1u);
    } else {
        mpEnemy->mpDDMrlMgr->requestMaterialAnimationLevel(static_cast<u32>(mEm015720LegInfoArray.elems[1].mRegionNo - 1), 0u);
    }
    updateSubHpStep(mEm015720LegInfoArray.elems[2]);
    if (mEm015720LegInfoArray.elems[2].stepNo != 0) {
        mpEnemy->mpDDMrlMgr->requestMaterialAnimationLevel(static_cast<u32>(mEm015720LegInfoArray.elems[2].mRegionNo - 1), mEm015720LegInfoArray.elems[2].stepNo - 1u);
    } else {
        mpEnemy->mpDDMrlMgr->requestMaterialAnimationLevel(static_cast<u32>(mEm015720LegInfoArray.elems[2].mRegionNo - 1), 0u);
    }
    updateSubHpStep(mEm015720LegInfoArray.elems[3]);
    if (mEm015720LegInfoArray.elems[3].stepNo != 0) {
        mpEnemy->mpDDMrlMgr->requestMaterialAnimationLevel(static_cast<u32>(mEm015720LegInfoArray.elems[3].mRegionNo - 1), mEm015720LegInfoArray.elems[3].stepNo - 1u);
    } else {
        mpEnemy->mpDDMrlMgr->requestMaterialAnimationLevel(static_cast<u32>(mEm015720LegInfoArray.elems[3].mRegionNo - 1), 0u);
    }
}

void uEm015720::updateCarapace() {
    if (this->mElementType == nDDOGame::ELEMENT_TYPE_INIT) {
        if (this->mpEfcHandleCarapace != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(this->mpEfcHandleCarapace, 1);
            this->mpEfcHandleCarapace = nullptr;
        }
        this->killCarapaceSe();
    } else if (this->mElementType != this->mElementTypeOld) {
        if (this->mpEffectProvider != nullptr) {
            if (this->mpEfcHandleCarapace != nullptr) {
                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(this->mpEfcHandleCarapace, 1);
                this->mpEfcHandleCarapace = nullptr;
            }
            rEffectProvider* pEffectProvider = this->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_ORIGINAL);
            if (pEffectProvider != nullptr) {
                s32 epvIndex = 10;
                s32 epvElement = this->mElementType - 2;
                sEffectExt::EfcParam param;
                param.setParent(this, -1);
                this->mpEfcHandleCarapace = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEffectProvider, epvIndex, epvElement, param, this);
            }
        }
        if (this->mpMotionSe != nullptr) {
            rSoundRequest* pSeRes = this->mpMotionSe->getRequest(0);
            if (pSeRes != nullptr) {
                if (this->mCarapaceLoopStopSe >= 0) {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(pSeRes, this->mCarapaceLoopStopSe, reinterpret_cast<uintptr>(this), this, 73, 0, nullptr, nullptr);
                }
                u32 index = 0x150;
                this->mCarapaceLoopStopSe = 0x151;
                if (this->getEnemyID() == 0x15721 || this->getEnemyID() == 0x80600) {
                    if (this->mElementType == nDDOGame::ELEMENT_TYPE_ICE) {
                        index = 0x27c;
                        this->mCarapaceLoopStopSe = 0x27d;
                    } else {
                        index = 0x2ae;
                        this->mCarapaceLoopStopSe = 0x2af;
                    }
                }
                static_cast<sSoundExt*>(sSound::getInstance())->requestSe(pSeRes, index, reinterpret_cast<uintptr>(this), this, 73, 0, nullptr, nullptr);
            }
        }
    }
    this->updateCarapaceCol(false);
}

void uEm015720::updateSBC() {
    unsigned int i0_3;
    if (mSbcRno == 2) {
        if (mpEnemySbc != nullptr) {
            if (!mpEnemySbc->isSbcActive(0u)) {
                if (mSBCCollisionWaitCount <= 4u) {
                    mSBCCollisionWaitCount = mSBCCollisionWaitCount + 1u;
                    return;
                } else {
                    mSbcRno = 0;
                    mSBCCollisionWaitCount = 0;
                    i0_3 = 0;
                }
            } else {
                return;
            }
        } else {
            if (mSBCCollisionWaitCount <= 4u) {
                mSBCCollisionWaitCount = mSBCCollisionWaitCount + 1u;
                return;
            } else {
                mSbcRno = 0;
                mSBCCollisionWaitCount = 0;
                i0_3 = 0;
            }
        }
    } else {
        if (mSbcRno == 1) {
            if (mpEnemySbc != nullptr) {
                if (mpEnemySbc->isSbcActive(0u)) {
                    if (mSBCCollisionWaitCount <= 4u) {
                        mSBCCollisionWaitCount = mSBCCollisionWaitCount + 1u;
                        return;
                    } else {
                        mSbcRno = 0;
                        mSBCCollisionWaitCount = 0;
                        i0_3 = 0;
                    }
                } else {
                    return;
                }
            } else {
                return;
            }
        } else {
            return;
        }
    }
    for (;;) {
        uHuman* t0 = sPlayerManager::getInstance()->getPlayerParty(static_cast<s32>(i0_3));
        if (t0 != nullptr) {
            if (!t0->isMaster()) {
                break;
            } else {
                t0->requestSafePosSetLand();
            }
        }
        if ((i0_3 + 1u) <= 7u) {
            i0_3 += 1u;
        } else {
            break;
        }
    }
}

void uEm015720::updatePtr() {
    this->uEnemy::updatePtr();
}

void uEm015720::updateEfcHandle() {
    this->uDDOModel::updateEfcHandle();
    if (mpEfcHandleCarapace == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcHandleCarapace)) {
        return;
    }
    mpEfcHandleCarapace->mpOwner = nullptr;
    mpEfcHandleCarapace = nullptr;
}

u32 uEm015720::subActSelectDmgChanceDown(cHitInfoAfter* pHitInfo) {
    // workaround
    enum {
        ACT_DEAD_COLLAPSE = 8246,
    };
    u32 ActNo = 0xffffffff;
    if (isDead()) {
        ActNo = ACT_DEAD_COLLAPSE;
    } else if (getEnemyID() == 0x15721 || getEnemyID() == 0x80600) {
        nDDOGame::ELEMENT_TYPE type = nDDOGame::ELEMENT_TYPE_NONE;
        cContextInstance* pCon = getContextInst();
        if (pCon != nullptr && isEnemy()) {
            type = static_cast<cContextInstEm*>(pCon)->mLastEnchantElementType;
        }
        if (type == nDDOGame::ELEMENT_TYPE_ICE) {
            ActNo = isObjStatus(0x2) ? 0x400b : 0x4008;
        } else {
            ActNo = isObjStatus(0x2) ? 0x4003 : 0x4000;
        }
    } else {
        ActNo = isObjStatus(0x2) ? 0x4003 : 0x4000;
    }
    return ActNo;
}

void uEm015720::setEnemySbc(bool flag) {
    if (mpEnemySbc != nullptr) {
        mpEnemySbc->setEnemySbc(flag);
    }
    if (flag) {
        if (isDead(7u)) {
            if (mpEnemySbc != nullptr) {
                if (mpEnemySbc->getIsSetSbc()) {
                    mpEnemySbc->setTarasukSBCPartsOff();
                }
            }
        }
    }
    mSbcRno = static_cast<u32>((flag <= false) ? 2 : 1);
    mSBCCollisionWaitCount = 0;
}

void uEm015720::setSbcPosAngle(MtVector3& pos, MtVector3& angle) {
    if (mpEnemySbc == nullptr) {
        return;
    }
    mpEnemySbc->setSbcPosAngle(pos, angle);
}

u32 uEm015720::replaceCollisionAttr(u32 attr, const cCollNode* pCollNode) {
    attr = uEm4LegL::replaceCollisionAttr(attr, pCollNode);
    if (isObjStatus(0x80000000) && (attr & 0x40)) {
        attr &= ~0x40u;
    }
    return attr;
}

void uEm015720::requestWeakPointEffect() {
    if (isDead()) {
        return;
    }
    bool callEff = !mCreatedWeakPointEffect;
    bool isBreak = getHpDamageCtrlPtr()->isDead(REGION_SCAR);
    if (isBreak && !mIsWeakPointBreak) {
        callEff = true;
    }
    if (callEff) {
        u64 syncBit = isBreak ? 0x400000 : 0x200000;
        sEffectExt::EFC_END_TYPE endType = sEffectExt::EFC_END_TYPE_FINISH;
        s32 epvIndex = 11;
        s32 epvElement = isBreak ? 1 : 0;
        sEffectExt::EfcParam param;
        param.setParent(this, -1);
        rEffectProvider* pEffectProvider = mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_ORIGINAL);
        if (pEffectProvider != nullptr && mpEffectStatusManager != nullptr) {
            mpEffectStatusManager->setSynchronizeEffect(syncBit, endType, pEffectProvider, epvIndex, epvElement, param, this);
            mpEffectStatusManager->onSyncFlag(syncBit);
        }
        mCreatedWeakPointEffect = true;
        mIsWeakPointBreak = isBreak;
    }
}

void uEm015720::requestChanceDownGroundEffect() {
    if (isDead()) {
        return;
    }
    if (!mCreatedGroundEffect) {
        u64 syncBit = 0x800000;
        sEffectExt::EFC_END_TYPE endType = sEffectExt::EFC_END_TYPE_FINISH;
        s32 epvIndex = 14;
        s32 epvElement = 0;
        sEffectExt::EfcParam param;
        param.setParent(this, -1);
        rEffectProvider* pEffectProvider = mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_ORIGINAL);
        if (pEffectProvider != nullptr && mpEffectStatusManager != nullptr) {
            mpEffectStatusManager->setSynchronizeEffect(syncBit, endType, pEffectProvider, epvIndex, epvElement, param, this);
            mpEffectStatusManager->onSyncFlag(syncBit);
        }
        mCreatedGroundEffect = true;
    }
}

bool uEm015720::isSbcOn() const {
    if (mpEnemySbc != nullptr) {
        return mpEnemySbc->getIsSetSbc();
    } else {
        return false;
    }
}

bool uEm015720::checkRegionStatusOriginal1() const {
    return isAbnormalConditionActive(8194u);
}

bool uEm015720::checkRegionStatusOriginal2() const {
    return isAbnormalConditionActive(8195u);
}

MtObject* cEm015720LegCtrl::MyDTI::newInstance() const {
    return new (16u) cEm015720LegCtrl;
}

void cEm015720LegCtrl::updateSubHpStep(cEm015720LegCtrl::cEm015720LegInfo& info) {
    struct stState {
        u32 stepNo;
        f32 hpRateMax;
        f32 hpRateMin;
        bool isDead;
        bool checkHp;
    };
    static const stState arr[4] = {
        {0, FLT_MAX, 1.0f, false, true},
        {1, 1.0f, 0.5f, false, true},
        {2, 0.5f, 0.0f, false, true},
        {3, -1.0f, -1.0f, true, false},
    };
    if (info.mRegionNo < 0) {
        return;
    }
    if (mpEnemy == nullptr) {
        return;
    }
    if (mpEnemy->mpDDMrlMgr == nullptr) {
        return;
    }
    cpHpDamageCtrl* pHpDamageCtrl = mpEnemy->getHpDamageCtrlPtr();
    if (pHpDamageCtrl == nullptr) {
        return;
    }
    u32 stepNo = 0xFFFFFFFF;
    u32 count = 4;
    for (u32 i = 0; i < count; i++) {
        bool isDead = pHpDamageCtrl->isDead(info.mRegionNo);
        if (isDead != arr[i].isDead) {
            continue;
        }
        if (arr[i].checkHp) {
            HP_DATATYPE hp = pHpDamageCtrl->getHp(info.mRegionNo);
            HP_DATATYPE hp_max = pHpDamageCtrl->getHpMax(info.mRegionNo);
            if (hp_max == 0) {
                continue;
            }
            f32 rate = static_cast<f32>(hp) / static_cast<f32>(hp_max);
            if (arr[i].hpRateMax > rate && rate >= arr[i].hpRateMin) {
                stepNo = arr[i].stepNo;
                break;
            }
        } else {
            stepNo = arr[i].stepNo;
            break;
        }
    }
    if (stepNo != 0xFFFFFFFF) {
        info.stepNo = stepNo;
    }
}

const MtDTI& uEm015720::getDTI() const {
    return uEm015720::DTI;
}

const MtDTI& cEm015720LegCtrl::getDTI() const {
    return cEm015720LegCtrl::DTI;
}

inline uEm015720::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEm015720::MyDTI uEm015720::DTI("uEm015720", &::uEm4LegL::DTI, 23856ul, 0u, 0u);

inline cEm015720LegCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEm015720LegCtrl::MyDTI cEm015720LegCtrl::DTI("cEm015720LegCtrl", &::MtObject::DTI, 48ul, 0u, 0u);

