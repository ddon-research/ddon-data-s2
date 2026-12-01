// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include "sObjCollision.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtSynchronize.h"
#include "cHitInfoAfter.h"
#include "cNetGameServer.h"
#include "cObjHitCache.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "cpObjCollision.h"
#include "../../generated/shared/nCatch.h"
#include "nDDOUtility.h"
#include "nEnemyID.h"
#include "../../generated/shared/nHuman.h"
#include "nObjCollision.h"
#include "rAdjustParam.h"
#include "rAttackParam.h"
#include "rCalcDamage.h"
#include "rCaughtDamageRateRefTbl.h"
#include "rCaughtDamageRateTbl.h"
#include "rCollNode.h"
#include "rDmVecWeightParam.h"
#include "rEmDamageDirInfo.h"
#include "rObjCollision.h"
#include "rPushRate.h"
#include "sArchiveManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sResource.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sObjCollision::getDTI() const {
    return sObjCollision::DTI;
}

void* sObjCollision::operator new(size_t sz, u32 align) {
    return sObjCollision::getAllocator()->memAlloc(sz, align, sObjCollision::DTI.getID());
}

sObjCollision::sObjCollision() {
    DDON_STUB("sObjCollision::sObjCollision")
    /* stub */
}

sObjCollision::~sObjCollision() {
    if (mpAttackParamManager != nullptr) {
        delete mpAttackParamManager;
        mpAttackParamManager = nullptr;
    }
    if (mpCollNodeManager != nullptr) {
        delete mpCollNodeManager;
        mpCollNodeManager = nullptr;
    }
    releaseResource();
    sObjCollision::mpInstance = nullptr;
}

void sObjCollision::move() {
    if (!mIsReady) {
        mIsReady = true;
    }
    cheatCheck();
}

void sObjCollision::setupBeforeUnitMove() {
    clearHitCache();
}

__attribute__((weak)) void sObjCollision::reset() {
}

__attribute__((weak)) void sObjCollision::cheatCheck() {
    // Approximate from the ELF
    mSendInterval = sMain::getInstance()->mDeltaTime + mSendInterval;
    if (450.0f > mSendInterval) {
    } else {
        if (mCntCheatHpAlter_PL != 0) {
            mCntCheatHpAlter_PL = 0;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(3));
        }
        if (mCntCheatHpAlter_EM != 0) {
            mCntCheatHpAlter_EM = 0;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(4));
        }
        if (mCntCheatHpZero_EM != 0) {
            mCntCheatHpZero_EM = 0;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(1));
        }
        if (mCntCheatDead_EM != 0) {
            mCntCheatDead_EM = 0;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(1));
        }
        if (mCntCheatHpAlter_Other != 0) {
            mCntCheatHpAlter_Other = 0;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(4));
        }
        if (mCntCheatInvFlag_PL != 0) {
            mCntCheatInvFlag_PL = 0;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(11));
        }
        if (mCntCheatInvFlag_EM != 0) {
            mCntCheatInvFlag_EM = 0;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(12));
        }
        if (mCntCheatInvFlagGold_PL != 0) {
            mCntCheatInvFlagGold_PL = 0;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(13));
        }
        if (mCntCheatInvFlag_Other != 0) {
            mCntCheatInvFlag_Other = 0;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(14));
        }
        if (mCntCheatDamageBig != 0) {
            mCntCheatDamageBig = 0;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reportCheat(static_cast<u8>(2));
        }
        mSendInterval = 0.0f;
    }
}

u16 sObjCollision::createUID() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mUID = static_cast<unsigned short>(mUID + 1);
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return mUID;
}

__attribute__((weak)) cObjHitCache* sObjCollision::allocObjHitTempCache(nObjCollision::HIT_CACHE_HANDLE& handle) {
    DDON_STUB("sObjCollision::allocObjHitTempCache")
    return nullptr;
}

__attribute__((weak)) cObjHitCache* sObjCollision::getObjHitTempCache(const nObjCollision::HIT_CACHE_HANDLE handle) {
    DDON_STUB("sObjCollision::getObjHitTempCache")
    return nullptr;
}

__attribute__((weak)) void sObjCollision::clearHitCache() {
    DDON_STUB("sObjCollision::clearHitCache")
    /* stub */
}

__attribute__((weak)) void sObjCollision::registResFromObjCol(rObjCollision* pObjCollision) {
    DDON_STUB("sObjCollision::registResFromObjCol")
    /* stub */
}

__attribute__((weak)) void sObjCollision::releaseResFromObjCol(rObjCollision* pObjCollision) {
    DDON_STUB("sObjCollision::releaseResFromObjCol")
    /* stub */
}

__attribute__((weak)) void sObjCollision::releaseResFromObjColPath(MT_CTSTR objColPath) {
    DDON_STUB("sObjCollision::releaseResFromObjColPath")
    /* stub */
}

__attribute__((weak)) rAttackParam* sObjCollision::findAttackParamTable(u64 uID) const {
    DDON_STUB("sObjCollision::findAttackParamTable")
    return nullptr;
}

__attribute__((weak)) void sObjCollision::registAttackParamTable(rAttackParam* pTable, bool isUseResID) {
    DDON_STUB("sObjCollision::registAttackParamTable")
    /* stub */
}

__attribute__((weak)) void sObjCollision::releaseAttackParamTable(rAttackParam* pTable) {
    DDON_STUB("sObjCollision::releaseAttackParamTable")
    /* stub */
}

__attribute__((weak)) const cCollNode* sObjCollision::findCollNode(u64 uID, s32 index) const {
    DDON_STUB("sObjCollision::findCollNode")
    return nullptr;
}

u64 sObjCollision::makeParamUID(u32 tableUID, u32 index) const {
    // Approximate from the ELF
    return static_cast<u64>((tableUID * 0u) | index);
}

u32 sObjCollision::extractTableUID(u64 paramUID) const {
    // Approximate from the ELF
    return static_cast<u32>(paramUID >> 32);
}

u32 sObjCollision::extractParamIndex(u64 paramUID) const {
    return static_cast<unsigned int>(paramUID);
}

bool sObjCollision::isDamageApply(uDDOModel* pAttacker, uDDOModel* pDefender, cHitInfoAfter* pHitInfo) const {
    // Approximate from the ELF
    if ((pDefender != nullptr) && pDefender->isMaster()) {
        if (!pHitInfo->mIsReceiveInfo) {
            if (sObjCollision::getInstance()->getCalcMode(pAttacker, pDefender, nObjCollision::KIND_CALC_DMAGE) != nObjCollision::MODE_LOCAL_ACT) {
                return false;
            }
        }
        return true;
    }
    if (!pHitInfo->mIsReceiveInfo) {
        if (sObjCollision::getInstance()->getCalcMode(pAttacker, pDefender, nObjCollision::KIND_CALC_DMAGE) != nObjCollision::MODE_LOCAL_ACT) {
        }
    }
    return false;
}

__attribute__((weak)) nObjCollision::CALC_DAMADE_MODE sObjCollision::getCalcMode(uDDOModel* pAttacker, uDDOModel* pDefender, nObjCollision::CALC_DAMADE_KIND kind) {
    DDON_STUB("sObjCollision::getCalcMode")
    return {};
}

__attribute__((weak)) const cCalcDamageLvAdj* sObjCollision::getLvAdjData(uDDOModel* pAttcker, uDDOModel* pDefender) const {
    DDON_STUB("sObjCollision::getLvAdjData")
    return nullptr;
}

const cDmJobAdjParam* sObjCollision::getDmJobAdjParam(nHuman::JOB_ENUM jobID) {
    // Approximate from the ELF
    cDmJobAdjParam* v2_0;
    if (mpJobAdjRes == nullptr) {
        v2_0 = nullptr;
    } else {
        u32 dataNum = mpJobAdjRes->getDataNum();
        if (dataNum == 0) {
            v2_0 = nullptr;
        } else {
            for (unsigned int i0_2 = 0;;) {
                cDmJobAdjParam* t0 = mpJobAdjRes->getData(i0_2);
                if (t0 != nullptr) {
                    if (t0->mJobType == static_cast<unsigned int>(jobID)) {
                        v2_0 = t0;
                        break;
                    }
                }
                if ((i0_2 + 1u) < dataNum) {
                    i0_2 += 1u;
                } else {
                    v2_0 = nullptr;
                    break;
                }
            }
        }
    }
    return v2_0;
}

const cDmJobPawnAdjParam* sObjCollision::getDmJobPawnAdjParam(nHuman::JOB_ENUM jobID) {
    // Approximate from the ELF
    cDmJobPawnAdjParam* v2_0;
    if (mpJobPawnAdjParamRes == nullptr) {
        v2_0 = nullptr;
    } else {
        u32 dataNum = mpJobPawnAdjParamRes->getDataNum();
        if (dataNum == 0) {
            v2_0 = nullptr;
        } else {
            for (unsigned int i0_2 = 0;;) {
                cDmJobPawnAdjParam* t0 = mpJobPawnAdjParamRes->getData(i0_2);
                if (t0 != nullptr) {
                    if (t0->mJobType == static_cast<unsigned int>(jobID)) {
                        v2_0 = t0;
                        break;
                    }
                }
                if ((i0_2 + 1u) < dataNum) {
                    i0_2 += 1u;
                } else {
                    v2_0 = nullptr;
                    break;
                }
            }
        }
    }
    return v2_0;
}

const cDmLvPawnAdjParam* sObjCollision::getDmLvPawnAdjParam(u32 keyLv) {
    // Approximate from the ELF
    cDmLvPawnAdjParam* v2_0;
    if (mpLvPawnAdjParamRes == nullptr) {
        v2_0 = nullptr;
    } else {
        u32 dataNum = mpLvPawnAdjParamRes->getDataNum();
        if (dataNum == 0) {
            v2_0 = nullptr;
        } else {
            for (unsigned int i0_2 = 0;;) {
                cDmLvPawnAdjParam* t0 = mpLvPawnAdjParamRes->getData(i0_2);
                if (t0 != nullptr) {
                    if (t0->mKeyLv == keyLv) {
                        v2_0 = t0;
                        break;
                    }
                }
                if ((i0_2 + 1u) < dataNum) {
                    i0_2 += 1u;
                } else {
                    v2_0 = nullptr;
                    break;
                }
            }
        }
    }
    return v2_0;
}

const cDamageSaveEmLvParam* sObjCollision::getDamageSaveEmLvParam(u32 keyLv) {
    // Approximate from the ELF
    cDamageSaveEmLvParam* v2_0;
    if (mpDamageSaveEmLvParam == nullptr) {
        v2_0 = nullptr;
    } else {
        u32 dataNum = mpDamageSaveEmLvParam->getDataNum();
        if (dataNum == 0) {
            v2_0 = nullptr;
        } else {
            cDamageSaveEmLvParam* t0 = mpDamageSaveEmLvParam->getData(0u);
            if (t0 == nullptr) {
                v2_0 = nullptr;
            } else {
                if (keyLv < t0->mKeyLv) {
                    v2_0 = nullptr;
                } else {
                    for (unsigned int i0_2 = 0;;) {
                        cDamageSaveEmLvParam* t1 = mpDamageSaveEmLvParam->getData(i0_2);
                        if (t1 != nullptr) {
                            if (keyLv >= t1->mKeyLv) {
                                v2_0 = t1;
                                break;
                            }
                        }
                        if ((i0_2 + 1u) < dataNum) {
                            i0_2 += 1u;
                        } else {
                            v2_0 = nullptr;
                            break;
                        }
                    }
                }
            }
        }
    }
    return v2_0;
}

const cBlowSaveEmLvParam* sObjCollision::getBlowSaveEmLvParam(u32 keyLv) {
    // Approximate from the ELF
    cBlowSaveEmLvParam* v2_0;
    if (mpBlowSaveEmLvParam == nullptr) {
        v2_0 = nullptr;
    } else {
        u32 dataNum = mpBlowSaveEmLvParam->getDataNum();
        if (dataNum == 0) {
            v2_0 = nullptr;
        } else {
            cBlowSaveEmLvParam* t0 = mpBlowSaveEmLvParam->getData(0u);
            if (t0 == nullptr) {
                v2_0 = nullptr;
            } else {
                if (keyLv < t0->mKeyLv) {
                    v2_0 = nullptr;
                } else {
                    for (unsigned int i0_2 = 0;;) {
                        cBlowSaveEmLvParam* t1 = mpBlowSaveEmLvParam->getData(i0_2);
                        if (t1 != nullptr) {
                            if (keyLv >= t1->mKeyLv) {
                                v2_0 = t1;
                                break;
                            }
                        }
                        if ((i0_2 + 1u) < dataNum) {
                            i0_2 += 1u;
                        } else {
                            v2_0 = nullptr;
                            break;
                        }
                    }
                }
            }
        }
    }
    return v2_0;
}

const cDamageSpecialAdj* sObjCollision::getDamageSpecialAdj(nObjCollision::DAMAGE_SPECIAL_ADJ adjType) {
    // Approximate from the ELF
    if (mpDamageSpecialAdj != nullptr) {
        if (static_cast<unsigned int>(adjType) < mpDamageSpecialAdj->getDataNum()) {
            return mpDamageSpecialAdj->getData(static_cast<u32>(adjType));
        }
    }
    return nullptr;
}

const cShrinkBlowValue* sObjCollision::getShBlValue(nObjCollision::SHRINK_BLOW_TYPE type, u32 Lv) {
    // Approximate from the ELF
    cShrinkBlowValue* v2_0;
    if (mpShBlValue == nullptr) {
        v2_0 = nullptr;
    } else {
        u32 dataNum = mpShBlValue->getDataNum();
        if (dataNum == 0) {
            v2_0 = nullptr;
        } else {
            for (unsigned int i0_2 = 0;;) {
                cShrinkBlowValue* t0 = mpShBlValue->getData(i0_2);
                if (t0 != nullptr) {
                    if (t0->mDamageType == static_cast<unsigned int>(type)) {
                        if (t0->mLv == Lv) {
                            v2_0 = t0;
                            break;
                        }
                    }
                }
                if ((i0_2 + 1u) < dataNum) {
                    i0_2 += 1u;
                } else {
                    v2_0 = nullptr;
                    break;
                }
            }
        }
    }
    return v2_0;
}

__attribute__((weak)) const cEmDamageDirInfo* sObjCollision::getEmDamageDirShrinkInfo(nEnemy::EM_CLASS_TYPE emType, u32 shrinkType, bool isAir) {
    DDON_STUB("sObjCollision::getEmDamageDirShrinkInfo")
    return nullptr;
}

__attribute__((weak)) const cEmDamageDirInfo* sObjCollision::getEmDamageDirBlowInfo(nEnemy::EM_CLASS_TYPE emType, u32 blowType, bool isAir) {
    DDON_STUB("sObjCollision::getEmDamageDirBlowInfo")
    return nullptr;
}

__attribute__((weak)) const cEmDamageDirInfo* sObjCollision::getEmDamageDirStormInfo(nEnemy::EM_CLASS_TYPE emType, bool isAir) {
    DDON_STUB("sObjCollision::getEmDamageDirStormInfo")
    return nullptr;
}

const cDmVecWeightParam* sObjCollision::getDmVecWeightParam(f32 weight) {
    // Approximate from the ELF
    cDmVecWeightParam* v2_8;
    if (mpDmVecWeightParam == nullptr) {
        v2_8 = nullptr;
    } else {
        u32 dataNum = mpDmVecWeightParam->getDataNum();
        if (dataNum == 0) {
            v2_8 = nullptr;
        } else {
            unsigned int i0_3 = 0;
            cDmVecWeightParam* v0_10 = nullptr;
            cDmVecWeightParam* v1_0;
            for (;;) {
                cDmVecWeightParam* t0 = mpDmVecWeightParam->getData(i0_3);
                if (t0 != nullptr) {
                    if (weight > t0->mWeight) {
                        v1_0 = t0;
                    } else {
                        v2_8 = v0_10;
                        break;
                    }
                } else {
                    v1_0 = v0_10;
                }
                if ((i0_3 + 1u) < dataNum) {
                    i0_3 += 1u;
                    v0_10 = v1_0;
                } else {
                    v2_8 = v1_0;
                    break;
                }
            }
        }
    }
    return v2_8;
}

f32 sObjCollision::getSystemParam(sObjCollision::SYS_PARAM_TYPE type) const {
    if (mpSystemParamRes != nullptr) {
        const cAdjustParam* pData = mpSystemParamRes->getData(static_cast<u32>(type));
        if (pData != nullptr) {
            return pData->mParam;
        } else {
            return 0.0f;
        }
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getPawnConstantParam(sObjCollision::PAWN_CONSTANT_PARAM type) const {
    if (mpPawnConstantParamRes != nullptr) {
        const cAdjustParam* pData = mpPawnConstantParamRes->getData(static_cast<u32>(type));
        if (pData != nullptr) {
            return pData->mParam;
        } else {
            return 0.0f;
        }
    } else {
        return 0.0f;
    }
}

__attribute__((weak)) nObjCollision::SHRINK_BLOW_TYPE sObjCollision::getShrinkBlowTypeShrink(u32 shrinkType, bool isAir) const {
    DDON_STUB("sObjCollision::getShrinkBlowTypeShrink")
    return {};
}

__attribute__((weak)) nObjCollision::SHRINK_BLOW_TYPE sObjCollision::getShrinkBlowTypeBlow(u32 blowType, bool isAir) const {
    DDON_STUB("sObjCollision::getShrinkBlowTypeBlow")
    return {};
}

__attribute__((weak)) nObjCollision::SHRINK_BLOW_TYPE sObjCollision::getShrinkBlowTypeWind(bool isAir) const {
    DDON_STUB("sObjCollision::getShrinkBlowTypeWind")
    return {};
}

__attribute__((weak)) f32 sObjCollision::getCaughtDamageRate(nCatch::CATCH_TYPE type) const {
    DDON_STUB("sObjCollision::getCaughtDamageRate")
    return {};
}

void sObjCollision::createResource() {
    // Approximate from the ELF
    rCalcDamageLvAdj* pLvRes = static_cast<rCalcDamageLvAdj*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_DM_LV_ADJ", 1u, false));
    if (pLvRes != nullptr) {
        if (mpDmLvAdjRes != pLvRes) {
            if (mpDmLvAdjRes != nullptr) {
                mpDmLvAdjRes->release();
                mpDmLvAdjRes = nullptr;
            }
            mpDmLvAdjRes = pLvRes;
            pLvRes->addRef();
        }
        pLvRes->release();
    }
    rCalcDamageAtdmAdj* pAtdmResHM = static_cast<rCalcDamageAtdmAdj*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_DM_ATDM_ADJ", 1u, false));
    if (pAtdmResHM != nullptr) {
        if (mpDmAtdmAdjResHM != pAtdmResHM) {
            if (mpDmAtdmAdjResHM != nullptr) {
                mpDmAtdmAdjResHM->release();
                mpDmAtdmAdjResHM = nullptr;
            }
            mpDmAtdmAdjResHM = pAtdmResHM;
            pAtdmResHM->addRef();
        }
        pAtdmResHM->release();
    }
    rCalcDamageAtdmAdj* pAtdmResEM = static_cast<rCalcDamageAtdmAdj*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_DM_ATDM_ADJ_EM", 1u, false));
    if (pAtdmResEM != nullptr) {
        if (mpDmAtdmAdjResEM != pAtdmResEM) {
            if (mpDmAtdmAdjResEM != nullptr) {
                mpDmAtdmAdjResEM->release();
                mpDmAtdmAdjResEM = nullptr;
            }
            mpDmAtdmAdjResEM = pAtdmResEM;
            pAtdmResEM->addRef();
        }
        pAtdmResEM->release();
    }
    rCalcDamageAtdmAdjRate* pAtdmRateRes = static_cast<rCalcDamageAtdmAdjRate*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_DM_ATDM_ADJ_RATE", 1u, false));
    if (pAtdmRateRes != nullptr) {
        if (mpDmAtdmAdjRateRes != pAtdmRateRes) {
            if (mpDmAtdmAdjRateRes != nullptr) {
                mpDmAtdmAdjRateRes->release();
                mpDmAtdmAdjRateRes = nullptr;
            }
            mpDmAtdmAdjRateRes = pAtdmRateRes;
            pAtdmRateRes->addRef();
        }
        pAtdmRateRes->release();
    }
    rShrinkBlowValue* pShBlRes = static_cast<rShrinkBlowValue*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_SHBL_VALUE", 1u, false));
    if (pShBlRes != nullptr) {
        if (mpShBlValue != pShBlRes) {
            if (mpShBlValue != nullptr) {
                mpShBlValue->release();
                mpShBlValue = nullptr;
            }
            mpShBlValue = pShBlRes;
            pShBlRes->addRef();
        }
        pShBlRes->release();
    }
    rDmJobAdjParam* pJobRes = static_cast<rDmJobAdjParam*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_DM_JOB_ADJ", 1u, false));
    if (pJobRes != nullptr) {
        if (mpJobAdjRes != pJobRes) {
            if (mpJobAdjRes != nullptr) {
                mpJobAdjRes->release();
                mpJobAdjRes = nullptr;
            }
            mpJobAdjRes = pJobRes;
            pJobRes->addRef();
        }
        pJobRes->release();
    }
    rEmDamageDirInfo* pEmDamageDirInfoRes = static_cast<rEmDamageDirInfo*>(sArchiveManager::getInstance()->createRes("em_common", "RES_ID_EM_DA_DIR_INFO", 1u, false));
    if (pEmDamageDirInfoRes != nullptr) {
        if (mpEmDamageDirInfo != pEmDamageDirInfoRes) {
            if (mpEmDamageDirInfo != nullptr) {
                mpEmDamageDirInfo->release();
                mpEmDamageDirInfo = nullptr;
            }
            mpEmDamageDirInfo = pEmDamageDirInfoRes;
            pEmDamageDirInfoRes->addRef();
        }
        pEmDamageDirInfoRes->release();
    }
    rDmVecWeightParam* pDmVecWeightParamRes = static_cast<rDmVecWeightParam*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_DM_WEIGHT_PARAM", 1u, false));
    if (pDmVecWeightParamRes != nullptr) {
        if (mpDmVecWeightParam != pDmVecWeightParamRes) {
            if (mpDmVecWeightParam != nullptr) {
                mpDmVecWeightParam->release();
                mpDmVecWeightParam = nullptr;
            }
            mpDmVecWeightParam = pDmVecWeightParamRes;
            pDmVecWeightParamRes->addRef();
        }
        pDmVecWeightParamRes->release();
    }
    rAdjLimitParam* pAdjLimitParamRes = static_cast<rAdjLimitParam*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_DM_ADJ_LIMIT", 1u, false));
    if (pAdjLimitParamRes != nullptr) {
        if (mpAdjLimitParamRes != pAdjLimitParamRes) {
            if (mpAdjLimitParamRes != nullptr) {
                mpAdjLimitParamRes->release();
                mpAdjLimitParamRes = nullptr;
            }
            mpAdjLimitParamRes = pAdjLimitParamRes;
            pAdjLimitParamRes->addRef();
            if (mpAdjLimitParamRes->getDataNum() != 0) {
                mpAdjLimitParamData = mpAdjLimitParamRes->getData(0u);
            }
        }
        pAdjLimitParamRes->release();
    }
    rDmJobPawnAdjParam* pDmJobPawnAdjParam = static_cast<rDmJobPawnAdjParam*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_DMJOBPAWNADJ_DJA_PAWN", 1u, false));
    if (pDmJobPawnAdjParam != nullptr) {
        if (mpJobPawnAdjParamRes != pDmJobPawnAdjParam) {
            if (mpJobPawnAdjParamRes != nullptr) {
                mpJobPawnAdjParamRes->release();
                mpJobPawnAdjParamRes = nullptr;
            }
            mpJobPawnAdjParamRes = pDmJobPawnAdjParam;
            pDmJobPawnAdjParam->addRef();
        }
        pDmJobPawnAdjParam->release();
    }
    rDmLvPawnAdjParam* pDmLvPawnAdjParam = static_cast<rDmLvPawnAdjParam*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_DMLVPAWNADJ_CDL_PAWN", 1u, false));
    if (pDmLvPawnAdjParam != nullptr) {
        if (mpLvPawnAdjParamRes != pDmLvPawnAdjParam) {
            if (mpLvPawnAdjParamRes != nullptr) {
                mpLvPawnAdjParamRes->release();
                mpLvPawnAdjParamRes = nullptr;
            }
            mpLvPawnAdjParamRes = pDmLvPawnAdjParam;
            pDmLvPawnAdjParam->addRef();
        }
        pDmLvPawnAdjParam->release();
    }
    rDamageSaveEmLvParam* pDamageSaveEmLvParam = static_cast<rDamageSaveEmLvParam*>(sArchiveManager::getInstance()->createRes("em_common", "RES_ID_DAMAGESAVEEM_DAMAGE_SAVE", 1u, false));
    if (pDamageSaveEmLvParam != nullptr) {
        if (mpDamageSaveEmLvParam != pDamageSaveEmLvParam) {
            if (mpDamageSaveEmLvParam != nullptr) {
                mpDamageSaveEmLvParam->release();
                mpDamageSaveEmLvParam = nullptr;
            }
            mpDamageSaveEmLvParam = pDamageSaveEmLvParam;
            pDamageSaveEmLvParam->addRef();
        }
        pDamageSaveEmLvParam->release();
    }
    rBlowSaveEmLvParam* pBlowSaveEmLvParam = static_cast<rBlowSaveEmLvParam*>(sArchiveManager::getInstance()->createRes("em_common", "RES_ID_BLOWDAMAGESAVE_BLOW_SAVE", 1u, false));
    if (pBlowSaveEmLvParam != nullptr) {
        if (mpBlowSaveEmLvParam != pBlowSaveEmLvParam) {
            if (mpBlowSaveEmLvParam != nullptr) {
                mpBlowSaveEmLvParam->release();
                mpBlowSaveEmLvParam = nullptr;
            }
            mpBlowSaveEmLvParam = pBlowSaveEmLvParam;
            pBlowSaveEmLvParam->addRef();
        }
        pBlowSaveEmLvParam->release();
    }
    rDamageSpecialAdj* pDamageSpecialAdj = static_cast<rDamageSpecialAdj*>(sArchiveManager::getInstance()->createRes("em_common", "RES_ID_DAMAGESPADJ_DAMAGE_SPADJ", 1u, false));
    if (pDamageSpecialAdj != nullptr) {
        if (mpDamageSpecialAdj != pDamageSpecialAdj) {
            if (mpDamageSpecialAdj != nullptr) {
                mpDamageSpecialAdj->release();
                mpDamageSpecialAdj = nullptr;
            }
            mpDamageSpecialAdj = pDamageSpecialAdj;
            pDamageSpecialAdj->addRef();
        }
        pDamageSpecialAdj->release();
    }
    rAdjustParam* pSysRes = static_cast<rAdjustParam*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_CALC_DM_PARAM", 1u, false));
    if (pSysRes != nullptr) {
        if (mpSystemParamRes != pSysRes) {
            if (mpSystemParamRes != nullptr) {
                mpSystemParamRes->release();
                mpSystemParamRes = nullptr;
            }
            mpSystemParamRes = pSysRes;
            pSysRes->addRef();
        }
        pSysRes->release();
    }
    rAdjustParam* pPawnRes = static_cast<rAdjustParam*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_DMPAWNADJ_AJP", 1u, false));
    if (pPawnRes != nullptr) {
        if (mpPawnConstantParamRes != pPawnRes) {
            if (mpPawnConstantParamRes != nullptr) {
                mpPawnConstantParamRes->release();
                mpPawnConstantParamRes = nullptr;
            }
            mpPawnConstantParamRes = pPawnRes;
            pPawnRes->addRef();
        }
        pPawnRes->release();
    }
    rCaughtDamageRateRefTbl* pCDRRT = static_cast<rCaughtDamageRateRefTbl*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_CAUGHTDAMAGERATEREFTBL_CDRR", 1u, false));
    if (pCDRRT != nullptr) {
        if (mpCaughtDamageRateRefTbl != pCDRRT) {
            if (mpCaughtDamageRateRefTbl != nullptr) {
                mpCaughtDamageRateRefTbl->release();
                mpCaughtDamageRateRefTbl = nullptr;
            }
            mpCaughtDamageRateRefTbl = pCDRRT;
            pCDRRT->addRef();
        }
        pCDRRT->release();
    }
    rCaughtDamageRateTbl* pCDRT = static_cast<rCaughtDamageRateTbl*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_CAUGHTDAMAGERATETBL_CDRT", 1u, false));
    if (pCDRT != nullptr) {
        if (mpCaughtDamageRateTbl != pCDRT) {
            if (mpCaughtDamageRateTbl != nullptr) {
                mpCaughtDamageRateTbl->release();
                mpCaughtDamageRateTbl = nullptr;
            }
            mpCaughtDamageRateTbl = pCDRT;
            pCDRT->addRef();
        }
        pCDRT->release();
    }
    cResource* v54_3 = sArchiveManager::getInstance()->createRes("collision_common", "RES_ID_MOVE_MOVE_PUSH_RATE", 1u, false);
    if (v54_3 != nullptr) {
        if (mpPushRateMoveMove != nullptr) {
            mpPushRateMoveMove->release();
            mpPushRateMoveMove = nullptr;
        }
        mpPushRateMoveMove = static_cast<rPushRate*>(v54_3);
        v54_3->addRef();
        v54_3->release();
    }
    cResource* v56_3 = sArchiveManager::getInstance()->createRes("collision_common", "RES_ID_STOP_MOVE_PUSH_RATE", 1u, false);
    if (v56_3 != nullptr) {
        if (mpPushRateStopMove != nullptr) {
            mpPushRateStopMove->release();
            mpPushRateStopMove = nullptr;
        }
        mpPushRateStopMove = static_cast<rPushRate*>(v56_3);
        v56_3->addRef();
        v56_3->release();
    }
    cResource* v58_3 = sArchiveManager::getInstance()->createRes("collision_common", "RES_ID_FIX_PUSH_RATE", 1u, false);
    if (v58_3 != nullptr) {
        if (mpPushRateFix != nullptr) {
            mpPushRateFix->release();
            mpPushRateFix = nullptr;
        }
        mpPushRateFix = static_cast<rPushRate*>(v58_3);
        v58_3->addRef();
        v58_3->release();
    }
    rErosionShakeConvert* pErosoinShakeConvert = static_cast<rErosionShakeConvert*>(sArchiveManager::getInstance()->createRes("em_common", "RES_ID_EROSION_SHAKE_CONVERT", 1u, false));
    if (pErosoinShakeConvert == nullptr) {
        return;
    }
    if (pErosoinShakeConvert != mpErosionShakeConvert) {
        if (mpErosionShakeConvert != nullptr) {
            mpErosionShakeConvert->release();
            mpErosionShakeConvert = nullptr;
        }
        mpErosionShakeConvert = pErosoinShakeConvert;
        pErosoinShakeConvert->addRef();
    }
    pErosoinShakeConvert->release();
}

__attribute__((weak)) void sObjCollision::releaseResource() {
    // Approximate from the ELF
    if (mpDmLvAdjRes != nullptr) {
        mpDmLvAdjRes->release();
        mpDmLvAdjRes = nullptr;
    }
    if (mpDmAtdmAdjResHM != nullptr) {
        mpDmAtdmAdjResHM->release();
        mpDmAtdmAdjResHM = nullptr;
    }
    if (mpDmAtdmAdjResEM != nullptr) {
        mpDmAtdmAdjResEM->release();
        mpDmAtdmAdjResEM = nullptr;
    }
    if (mpDmAtdmAdjRateRes != nullptr) {
        mpDmAtdmAdjRateRes->release();
        mpDmAtdmAdjRateRes = nullptr;
    }
    if (mpShBlValue != nullptr) {
        mpShBlValue->release();
        mpShBlValue = nullptr;
    }
    if (mpJobAdjRes != nullptr) {
        mpJobAdjRes->release();
        mpJobAdjRes = nullptr;
    }
    if (mpEmDamageDirInfo != nullptr) {
        mpEmDamageDirInfo->release();
        mpEmDamageDirInfo = nullptr;
    }
    if (mpDmVecWeightParam != nullptr) {
        mpDmVecWeightParam->release();
        mpDmVecWeightParam = nullptr;
    }
    if (mpAdjLimitParamRes != nullptr) {
        mpAdjLimitParamRes->release();
        mpAdjLimitParamRes = nullptr;
    }
    if (mpJobPawnAdjParamRes != nullptr) {
        mpJobPawnAdjParamRes->release();
        mpJobPawnAdjParamRes = nullptr;
    }
    if (mpLvPawnAdjParamRes != nullptr) {
        mpLvPawnAdjParamRes->release();
        mpLvPawnAdjParamRes = nullptr;
    }
    if (mpDamageSaveEmLvParam != nullptr) {
        mpDamageSaveEmLvParam->release();
        mpDamageSaveEmLvParam = nullptr;
    }
    if (mpBlowSaveEmLvParam != nullptr) {
        mpBlowSaveEmLvParam->release();
        mpBlowSaveEmLvParam = nullptr;
    }
    if (mpDamageSpecialAdj != nullptr) {
        mpDamageSpecialAdj->release();
        mpDamageSpecialAdj = nullptr;
    }
    if (mpSystemParamRes != nullptr) {
        mpSystemParamRes->release();
        mpSystemParamRes = nullptr;
    }
    if (mpPawnConstantParamRes != nullptr) {
        mpPawnConstantParamRes->release();
        mpPawnConstantParamRes = nullptr;
    }
    if (mpPushRateMoveMove != nullptr) {
        mpPushRateMoveMove->release();
        mpPushRateMoveMove = nullptr;
    }
    if (mpPushRateStopMove != nullptr) {
        mpPushRateStopMove->release();
        mpPushRateStopMove = nullptr;
    }
    if (mpPushRateFix != nullptr) {
        mpPushRateFix->release();
        mpPushRateFix = nullptr;
    }
    if (mpCaughtDamageRateRefTbl != nullptr) {
        mpCaughtDamageRateRefTbl->release();
        mpCaughtDamageRateRefTbl = nullptr;
    }
    if (mpCaughtDamageRateTbl != nullptr) {
        mpCaughtDamageRateTbl->release();
        mpCaughtDamageRateTbl = nullptr;
    }
    if (mpErosionShakeConvert != nullptr) {
        mpErosionShakeConvert->release();
        mpErosionShakeConvert = nullptr;
    }
}

f32 sObjCollision::getGuardAtkAdjMax(nObjCollision::GUARD_ATTACK_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mGuardAtkAdjMax[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getGuardAtkAdjMin(nObjCollision::GUARD_ATTACK_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mGuardAtkAdjMin[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getGuardDefAdjMax(nObjCollision::GUARD_DEFENCE_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mGuardDefAdjMax[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getGuardDefAdjMin(nObjCollision::GUARD_DEFENCE_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mGuardDefAdjMin[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getStaminaDamageAdjMax(nObjCollision::STAMINA_DAMAGE_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mStaminaDamageAdjMax[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getStaminaDamageAdjMin(nObjCollision::STAMINA_DAMAGE_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mStaminaDamageAdjMin[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getHpDamageAtkAdjMax(nObjCollision::HP_DAMAGE_ATTACK_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mHpDamageAtkAdjMax[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getHpDamageAtkAdjMin(nObjCollision::HP_DAMAGE_ATTACK_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mHpDamageAtkAdjMin[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getHpDamageDefAdjMax(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mHpDamageDefAdjMax[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getHpDamageDefAdjMin(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mHpDamageDefAdjMin[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getShrinkAtkAdjMax(nObjCollision::SHRINK_ATTACK_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mShrinkAtkAdjMax[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getShrinkAtkAdjMin(nObjCollision::SHRINK_ATTACK_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mShrinkAtkAdjMin[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getShrinkDefAdjMax(nObjCollision::SHRINK_DEFENCE_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mShrinkDefAdjMax[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getShrinkDefAdjMin(nObjCollision::SHRINK_DEFENCE_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mShrinkDefAdjMin[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getBlowAtkAdjMax(nObjCollision::BLOW_ATTACK_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mBlowAtkAdjMax[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getBlowAtkAdjMin(nObjCollision::BLOW_ATTACK_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mBlowAtkAdjMin[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getBlowDefAdjMax(nObjCollision::BLOW_DEFENCE_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mBlowDefAdjMax[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getBlowDefAdjMin(nObjCollision::BLOW_DEFENCE_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mBlowDefAdjMin[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getShakeAtkAdjMax(nObjCollision::SHAKE_ATTACK_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mShakeAtkAdjMax[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getShakeAtkAdjMin(nObjCollision::SHAKE_ATTACK_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mShakeAtkAdjMin[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getShakeDefAdjMax(nObjCollision::SHAKE_DEFENCE_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mShakeDefAdjMax[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getShakeDefAdjMin(nObjCollision::SHAKE_DEFENCE_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mShakeDefAdjMin[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getDownAtkAdjMax(nObjCollision::DOWN_ATTACK_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mDownAtkAdjMax[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getDownAtkAdjMin(nObjCollision::DOWN_ATTACK_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mDownAtkAdjMin[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getDownDefAdjMax(nObjCollision::DOWN_DEFENCE_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mDownDefAdjMax[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getDownDefAdjMin(nObjCollision::DOWN_DEFENCE_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mDownDefAdjMin[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getOcdAtkAdjMax(nObjCollision::OCD_ATTACK_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mOcdAtkAdjMax[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getOcdAtkAdjMin(nObjCollision::OCD_ATTACK_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mOcdAtkAdjMin[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getOcdDefAdjMax(nObjCollision::OCD_DEFENCE_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mOcdDefAdjMax[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getOcdDefAdjMin(nObjCollision::OCD_DEFENCE_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mOcdDefAdjMin[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getHpHealAtkAdjMax(nObjCollision::HP_HEAL_ATTACK_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mHpHealAtkAdjMax[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getHpHealAtkAdjMin(nObjCollision::HP_HEAL_ATTACK_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mHpHealAtkAdjMin[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getHpHealDefAdjMax(nObjCollision::HP_HEAL_DEFENCE_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mHpHealDefAdjMax[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getHpHealDefAdjMin(nObjCollision::HP_HEAL_DEFENCE_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mHpHealDefAdjMin[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getStaminaHealAtkAdjMax(nObjCollision::STAMINA_HEAL_ATTACK_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mStaminaHealAtkAdjMax[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getStaminaHealAtkAdjMin(nObjCollision::STAMINA_HEAL_ATTACK_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mStaminaHealAtkAdjMin[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getStaminaHealDefAdjMax(nObjCollision::STAMINA_HEAL_DEFENCE_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mStaminaHealDefAdjMax[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getStaminaHealDefAdjMin(nObjCollision::STAMINA_HEAL_DEFENCE_ADJ_TYPE type) const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mStaminaHealDefAdjMin[type];
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getHolyAbsorpMax() const {
    if (mpAdjLimitParamData != nullptr) {
        return static_cast<float>(mpAdjLimitParamData->mHolyAbsorpMax);
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getHolyAbsorpMin() const {
    // Approximate from the ELF
    if (mpAdjLimitParamData != nullptr) {
        if (1.1920929e-7f > static_cast<float>(mpAdjLimitParamData->mHolyAbsorpMin)) {
            return 0.0f;
        } else {
            return static_cast<float>(mpAdjLimitParamData->mHolyAbsorpMin);
        }
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getHpDamageMax() const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mDamageMax;
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getHpDamageMin() const {
    if (mpAdjLimitParamData != nullptr) {
        return mpAdjLimitParamData->mDamageMin;
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::findErosionCoreAddTime(f32 shakesRate) const {
    // Approximate from the ELF
    f32 v3_9;
    if (mpErosionShakeConvert == nullptr) {
        v3_9 = 0.0f;
    } else {
        u32 dataNum = mpErosionShakeConvert->getDataNum();
        if (dataNum != 0) {
            unsigned int i0_3 = 0;
            cErosionShakeConvert* v1_0;
            for (;;) {
                v1_0 = mpErosionShakeConvert->getData(i0_3);
                if (v1_0 != nullptr) {
                    if (shakesRate > v1_0->mKeyShakesRate) {
                    } else {
                        break;
                    }
                }
                if ((i0_3 + 1u) < dataNum) {
                    i0_3 += 1u;
                } else {
                    if (v1_0 == nullptr) {
                        v3_9 = 0.0f;
                        return v3_9;
                    } else {
                        break;
                    }
                }
            }
            v3_9 = v1_0->getAddCoreTime();
        } else {
            v3_9 = 0.0f;
        }
    }
    return v3_9;
}

void sObjCollision::addModelList(cModelList& ModelList, uDDOModel* pModel) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    ModelList.add_unsafe(pModel);
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sObjCollision::removeModelList(cModelList& ModelList, uDDOModel* pModel) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    ModelList.remove_unsafe(pModel);
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

bool sObjCollision::findModelList(cModelList& ModelList, uDDOModel* pModel) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        bool t0 = ModelList.find_unsafe(pModel);
        if (mThreadSafe || (cSystem::mJobSafe)) {
            int t1 = scePthreadMutexUnlock(&mCS.mCSection);
            if (t1 != 0) {
                abort();
            }
            return t0;
        } else {
            return t0;
        }
    } else {
        bool t0 = ModelList.find_unsafe(pModel);
        if (mThreadSafe || (cSystem::mJobSafe)) {
            int t1 = scePthreadMutexUnlock(&mCS.mCSection);
            if (t1 != 0) {
                abort();
            }
            return t0;
        } else {
            return t0;
        }
    }
}

bool sObjCollision::isEmptyModelList(cModelList& ModelList) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        bool t0 = ModelList.isEmpty_unsafe();
        if (mThreadSafe || (cSystem::mJobSafe)) {
            int t1 = scePthreadMutexUnlock(&mCS.mCSection);
            if (t1 != 0) {
                abort();
            }
            return t0;
        } else {
            return t0;
        }
    } else {
        bool t0 = ModelList.isEmpty_unsafe();
        if (mThreadSafe || (cSystem::mJobSafe)) {
            int t1 = scePthreadMutexUnlock(&mCS.mCSection);
            if (t1 != 0) {
                abort();
            }
            return t0;
        } else {
            return t0;
        }
    }
}

void sObjCollision::clearModelList(cModelList& ModelList) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    ModelList.clear_unsafe();
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

inline sObjCollision::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sObjCollision::MyDTI sObjCollision::DTI("sObjCollision", &::cSystem::DTI, 0x84128ul, 0u, 0u);

sObjCollision* sObjCollision::mpInstance;

__attribute__((weak)) MtObject* sObjCollision::MyDTI::newInstance() const {
    DDON_STUB("sObjCollision::MyDTI::newInstance")
    return nullptr;
}

template MtTypedArray<sObjCollision::cParamInfo<rAttackParam> >::~MtTypedArray();

template MtTypedArray<sObjCollision::cParamInfo<rCollNode> >::~MtTypedArray();

