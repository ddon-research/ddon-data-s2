// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <float.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sObjCollision.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nObjCollision.h"
#include "../../generated/shared/nSound.constants.h"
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

inline sObjCollision::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sObjCollision::MyDTI sObjCollision::DTI("sObjCollision", &::cSystem::DTI, 0x84128ul, 0u, 0u);

sObjCollision* sObjCollision::mpInstance;

MtObject* sObjCollision::MyDTI::newInstance() const {
    return new (16u) sObjCollision;
}

void* sObjCollision::operator new(size_t sz, u32 align) {
    return sObjCollision::getAllocator()->memAlloc(sz, align, sObjCollision::DTI.getID());
}

sObjCollision::sObjCollision() {
    mpInstance = this;
    mUID = 0;
    mpAttackParamManager = new (16u) cParamInfoManager<rAttackParam>();
    mpCollNodeManager = new (16u) cParamInfoManager<rCollNode>();
    mIsReady = false;
    mpPushRateMoveMove = nullptr;
    mpPushRateStopMove = nullptr;
    mpPushRateFix = nullptr;
    mpDmLvAdjRes = nullptr;
    mpDmAtdmAdjResHM = nullptr;
    mpDmAtdmAdjResEM = nullptr;
    mpDmAtdmAdjRateRes = nullptr;
    mpShBlValue = nullptr;
    mpJobAdjRes = nullptr;
    mpEmDamageDirInfo = nullptr;
    mpDmVecWeightParam = nullptr;
    mpAdjLimitParamRes = nullptr;
    mpJobPawnAdjParamRes = nullptr;
    mpLvPawnAdjParamRes = nullptr;
    mpDamageSaveEmLvParam = nullptr;
    mpBlowSaveEmLvParam = nullptr;
    mpDamageSpecialAdj = nullptr;
    mpAdjLimitParamData = nullptr;
    mpSystemParamRes = nullptr;
    mpPawnConstantParamRes = nullptr;
    mpCaughtDamageRateRefTbl = nullptr;
    mpCaughtDamageRateTbl = nullptr;
    mpErosionShakeConvert = nullptr;
    clearHitCache();
    setThreadSafe(true);
    setCntCheatHpAlter_PL(0);
    setCntCheatHpAlter_EM(0);
    setCntCheatHpZero_EM(0);
    setCntCheatDead_EM(0);
    setCntCheatHpAlter_Other(0);
    setCntCheatInvFlag_PL(0);
    setCntCheatInvFlag_EM(0);
    setCntCheatInvFlagGold_PL(0);
    setCntCheatInvFlag_Other(0);
    setCntCheatDamageBig(0);
    mSendInterval = 0.0f;
}

void sObjCollision::clearHitCache() {
    for (u32 i = 0; i < 6; ++i) {
        for (u32 j = 0; j < 1024; ++j) {
            mHitCacheTempArray[i][j].clear();
        }
    }
    
    mCacheNum.fill(0);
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

void sObjCollision::releaseResource() {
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

void sObjCollision::reset() {
}

u16 sObjCollision::createUID() {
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

void sObjCollision::createResource() {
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

void sObjCollision::move() {
    if (!mIsReady) {
        mIsReady = true;
    }
    cheatCheck();
}

void sObjCollision::cheatCheck() {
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

void sObjCollision::setupBeforeUnitMove() {
    clearHitCache();
}

cObjHitCache* sObjCollision::allocObjHitTempCache(nObjCollision::HIT_CACHE_HANDLE& handle) {
    handle = 0xffffffffu;
    u32 thread_index = sMain::getInstance()->getJobThreadIndex();
    u16 cacheIndex = mCacheNum[thread_index]++;
    if (cacheIndex < 1024) {
        handle = (thread_index << 16) | cacheIndex;
        return &mHitCacheTempArray[thread_index][cacheIndex];
    }
    return nullptr;
}

cObjHitCache* sObjCollision::getObjHitTempCache(const nObjCollision::HIT_CACHE_HANDLE handle) {
    u32 thread_index = handle >> 16;
    u16 cacheIndex = static_cast<u16>(handle);
    return &this->mHitCacheTempArray[thread_index][cacheIndex];
}

u64 sObjCollision::makeParamUID(u32 tableUID, u32 index) const {
    u64 uID = (static_cast<u64>(tableUID) << 32) | index;
    return uID;
}

u32 sObjCollision::extractTableUID(u64 paramUID) const {
    return static_cast<u32>(paramUID >> 32);
}

u32 sObjCollision::extractParamIndex(u64 paramUID) const {
    return static_cast<unsigned int>(paramUID);
}

void sObjCollision::registResFromObjCol(rObjCollision* pObjCollision) {
    if (pObjCollision == nullptr) {
        return;
    }
    u32 pathID = getPathID(pObjCollision);
    u64 t1 = pathID;
    if (pObjCollision->mpAttackParam != nullptr) {
        pObjCollision->mpAttackParam->mUParam64[0] = t1;
        registAttackParamTable(pObjCollision->mpAttackParam, false);
    }
    if (pObjCollision->mpCollNode != nullptr) {
        pObjCollision->mpCollNode->mUParam64[0] = t1;
        registCollNodeTable(pObjCollision->mpCollNode, false);
    }
}

void sObjCollision::registAttackParamTable(rAttackParam* pTable, bool isUseResID) {
    if (mpAttackParamManager == nullptr || pTable == nullptr) {
        return;
    }
    if (pTable->getDataNum() == 0) {
        return;
    }
    u64 uID;
    {
        s32 Num = pTable->getDataNum();
        for (s32 i = 0; i < Num; ++i) {
            cAttackParam* pAtk = pTable->getData(i);
            if (pAtk != nullptr) {
                pAtk->mIndex = i;
            }
        }
    }
    if (isUseResID) {
        u32 pathID = getPathID(pTable);
        uID = pathID;
        pTable->mUParam64[0] = uID;
    } else {
        uID = pTable->mUParam64[0];
    }
    mpAttackParamManager->registParam(pTable, uID);
}

void sObjCollision::releaseResFromObjCol(rObjCollision* pObjCollision) {
    if (pObjCollision == nullptr) {
        return;
    }
    rAttackParam* t0 = pObjCollision->mpAttackParam;
    if (t0 != nullptr) {
        if (mpAttackParamManager != nullptr) {
            if (t0->getDataNum() != 0) {
                mpAttackParamManager->releaseParam(t0->mUParam64[0]);
                rCollNode* t1 = pObjCollision->mpCollNode;
                if (t1 != nullptr) {
                    if (mpCollNodeManager != nullptr) {
                        if (t1->getDataNum() != 0) {
                            mpCollNodeManager->releaseParam(t1->mUParam64[0]);
                        }
                    }
                }
            } else {
                rCollNode* t1 = pObjCollision->mpCollNode;
                if (t1 != nullptr) {
                    if (mpCollNodeManager != nullptr) {
                        if (t1->getDataNum() != 0) {
                            mpCollNodeManager->releaseParam(t1->mUParam64[0]);
                        }
                    }
                }
            }
        } else {
            rCollNode* t1 = pObjCollision->mpCollNode;
            if (t1 != nullptr) {
                if (mpCollNodeManager != nullptr) {
                    if (t1->getDataNum() != 0) {
                        mpCollNodeManager->releaseParam(t1->mUParam64[0]);
                    }
                }
            }
        }
    } else {
        rCollNode* t1 = pObjCollision->mpCollNode;
        if (t1 != nullptr) {
            if (mpCollNodeManager != nullptr) {
                if (t1->getDataNum() != 0) {
                    mpCollNodeManager->releaseParam(t1->mUParam64[0]);
                }
            }
        }
    }
}

void sObjCollision::releaseAttackParamTable(rAttackParam* pTable) {
    if (pTable == nullptr) {
        return;
    }
    if (mpAttackParamManager == nullptr) {
        return;
    }
    if (pTable->getDataNum() == 0) {
        return;
    }
    mpAttackParamManager->releaseParam(pTable->mUParam64[0]);
}

void sObjCollision::releaseResFromObjColPath(MT_CTSTR objColPath) {
    u32 pathID = makePathID(objColPath);
    u64 uID = pathID;
    if (mpAttackParamManager != nullptr) {
        mpAttackParamManager->releaseParam(uID);
    }
    if (mpCollNodeManager != nullptr) {
        mpCollNodeManager->releaseParam(uID);
    }
}

bool sObjCollision::isDamageApply(uDDOModel* pAttacker, uDDOModel* pDefender, cHitInfoAfter* pHitInfo) const {
        bool isApply = true;
    if (pDefender == nullptr || !pDefender->isMaster()) {
        isApply = false;
    }
        if (!pHitInfo->mIsReceiveInfo) {
            nObjCollision::CALC_DAMADE_MODE calcMode = sObjCollision::getInstance()->getCalcMode(pAttacker, pDefender, nObjCollision::KIND_CALC_DMAGE);
            if (calcMode != nObjCollision::MODE_LOCAL_ACT) {
                isApply = false;
            }
        }
        return isApply;
}

__attribute__((weak)) nObjCollision::CALC_DAMADE_MODE sObjCollision::getCalcMode(uDDOModel* pAttacker, uDDOModel* pDefender, nObjCollision::CALC_DAMADE_KIND kind) {
    DDON_STUB("sObjCollision::getCalcMode")
    return {};
}

const cShrinkBlowValue* sObjCollision::getShBlValue(nObjCollision::SHRINK_BLOW_TYPE type, u32 Lv) {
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

const cEmDamageDirInfo* sObjCollision::getEmDamageDirShrinkInfo(nEnemy::EM_CLASS_TYPE emType, u32 shrinkType, bool isAir) {
    nObjCollision::SHRINK_BLOW_TYPE shblType = getShrinkBlowTypeShrink(shrinkType, isAir);
    return getEmDamageDirInfo(emType, shblType);
}

nObjCollision::SHRINK_BLOW_TYPE sObjCollision::getShrinkBlowTypeShrink(u32 shrinkType, bool isAir) const {
    u32 shblType = nObjCollision::SHRINK_BLOW_TYPE_NON;
    switch (shrinkType) {
    case 1:
        shblType = nObjCollision::SHRINK_BLOW_TYPE_SHRINK_S;
        break;
    case 2:
        shblType = nObjCollision::SHRINK_BLOW_TYPE_SHRINK_L;
        break;
    default:
        return nObjCollision::SHRINK_BLOW_TYPE_NON;
    }
    if (isAir) {
        shblType |= nObjCollision::SHTINK_BLOW_AIR_MASK;
    }
    return static_cast<nObjCollision::SHRINK_BLOW_TYPE>(shblType);
}

const cEmDamageDirInfo* sObjCollision::getEmDamageDirBlowInfo(nEnemy::EM_CLASS_TYPE emType, u32 blowType, bool isAir) {
    unsigned int i0_2;
    u32 v0_9;
    unsigned int v0_10;
    cEmDamageDirInfo* v2_0;
    if ((blowType - 1u) <= 3u) {
        unsigned int t0 = [](unsigned int x) -> unsigned int { switch (x) { case 0u: return 2; case 1u: return 3; case 2u: return 4; case 3u: return 5; default: return 2; } }(blowType - 1u);
        rEmDamageDirInfo* t1 = mpEmDamageDirInfo;
        if (t1 == nullptr) {
            v2_0 = nullptr;
            return v2_0;
        } else {
            v0_9 = t1->getDataNum();
            if (v0_9 == 0) {
                v2_0 = nullptr;
                return v2_0;
            } else {
                i0_2 = 0;
                v0_10 = !isAir ? t0 : (t0 | 256u);
            }
        }
    } else {
        rEmDamageDirInfo* t1 = mpEmDamageDirInfo;
        if (t1 == nullptr) {
            v2_0 = nullptr;
            return v2_0;
        } else {
            v0_9 = t1->getDataNum();
            if (v0_9 == 0) {
                v2_0 = nullptr;
                return v2_0;
            } else {
                i0_2 = 0;
                v0_10 = 263;
            }
        }
    }
    for (;;) {
        rEmDamageDirInfo* t3 = mpEmDamageDirInfo;
        cEmDamageDirInfo* t4 = t3->getData(i0_2);
        if (t4 != nullptr) {
            if (t4->mEmCategory == static_cast<unsigned int>(emType)) {
                if (t4->mDmReactionType == v0_10) {
                    v2_0 = t4;
                    break;
                }
            }
        }
        if ((i0_2 + 1u) < v0_9) {
            i0_2 += 1u;
        } else {
            v2_0 = nullptr;
            break;
        }
    }
    return v2_0;
}

nObjCollision::SHRINK_BLOW_TYPE sObjCollision::getShrinkBlowTypeBlow(u32 blowType, bool isAir) const {
    if ((blowType - 1u) <= 3u) {
        return static_cast<nObjCollision::SHRINK_BLOW_TYPE>(!isAir ? [](unsigned int x) -> unsigned int { switch (x) { case 0u: return 2; case 1u: return 3; case 2u: return 4; case 3u: return 5; default: return 2; } }(blowType - 1u) : ([](unsigned int x) -> unsigned int { switch (x) { case 0u: return 2; case 1u: return 3; case 2u: return 4; case 3u: return 5; default: return 2; } }(blowType - 1u) | 256u));
    } else {
        return nObjCollision::SHRINK_BLOW_TYPE_NON;
    }
}

const cEmDamageDirInfo* sObjCollision::getEmDamageDirStormInfo(nEnemy::EM_CLASS_TYPE emType, bool isAir) {
    nObjCollision::SHRINK_BLOW_TYPE type = getShrinkBlowTypeWind(isAir);
    return getEmDamageDirInfo(emType, type);
}

nObjCollision::SHRINK_BLOW_TYPE sObjCollision::getShrinkBlowTypeWind(bool isAir) const {
    return !isAir ? nObjCollision::SHRINK_BLOW_TYPE_BLOW_WIND : nObjCollision::SHRINK_BLOW_TYPE_BLOW_WIND_AIR;
}

const cCalcDamageLvAdj* sObjCollision::getLvAdjData(uDDOModel* pAttcker, uDDOModel* pDefender) const {
    if (pAttcker == nullptr || pDefender == nullptr) {
        return nullptr;
    }
    rCalcDamageLvAdj* pRes = getDmLvAdjRes();
    if (pRes == nullptr) {
        return nullptr;
    }
    u32 dataNum = pRes->getDataNum();
    if (dataNum == 0) {
        return nullptr;
    }
    s32 diff = pAttcker->getLv() - pDefender->getLv();
    for (u32 i = 0; i < dataNum; ++i) {
        const cCalcDamageLvAdj* pData = pRes->getData(i);
        if (pData != nullptr) {
            if (diff <= pData->mLvDiff) {
                return pData;
            }
        }
    }
    const cCalcDamageLvAdj* pData = pRes->getData(dataNum - 1);
    return pData;
}

const cDmVecWeightParam* sObjCollision::getDmVecWeightParam(f32 weight) {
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

f32 sObjCollision::getHolyAbsorpMax() const {
    if (mpAdjLimitParamData != nullptr) {
        return static_cast<float>(mpAdjLimitParamData->mHolyAbsorpMax);
    } else {
        return 0.0f;
    }
}

f32 sObjCollision::getHolyAbsorpMin() const {
    if (mpAdjLimitParamData == nullptr) {
        return 0.0f;
    }
    if (static_cast<f32>(static_cast<s32>(mpAdjLimitParamData->mHolyAbsorpMin)) < FLT_EPSILON) {
        return 0.0f;
    }
    return static_cast<f32>(mpAdjLimitParamData->mHolyAbsorpMin);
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

const cDmJobAdjParam* sObjCollision::getDmJobAdjParam(nHuman::JOB_ENUM jobID) {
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
    if (mpDamageSpecialAdj != nullptr) {
        if (static_cast<unsigned int>(adjType) < mpDamageSpecialAdj->getDataNum()) {
            return mpDamageSpecialAdj->getData(static_cast<u32>(adjType));
        }
    }
    return nullptr;
}

f32 sObjCollision::findErosionCoreAddTime(f32 shakesRate) const {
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

f32 sObjCollision::getCaughtDamageRate(nCatch::CATCH_TYPE type) const {
    if (type < mpCaughtDamageRateRefTbl->getDataNum()) {
        const cCaughtDamageRateReference* pRefData = mpCaughtDamageRateRefTbl->getData(type);
        if (pRefData != nullptr && pRefData->mReferenceIndex < mpCaughtDamageRateTbl->getDataNum()) {
            const cCaughtDamageRate* pDmRate = mpCaughtDamageRateTbl->getData(pRefData->mReferenceIndex);
            if (pDmRate != nullptr) {
                return pDmRate->mDamageRate;
            }
        }
    }
    return 1.0f;
}

rAttackParam* sObjCollision::findAttackParamTable(u64 uID) const {
    if (mpAttackParamManager == nullptr) {
        return nullptr;
    }
    return mpAttackParamManager->findParam(uID);
}

const cCollNode* sObjCollision::findCollNode(u64 uID, s32 index) const {
    if (mpCollNodeManager == nullptr) {
        return nullptr;
    }
    rCollNode* pParamTable = mpCollNodeManager->findParam(uID);
    if (pParamTable == nullptr) {
        return nullptr;
    }
    cCollNode* pParam = pParamTable->getData(index);
    return pParam;
}

void sObjCollision::addModelList(cModelList& ModelList, uDDOModel* pModel) {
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

const MtDTI& sObjCollision::getDTI() const {
    return sObjCollision::DTI;
}

template MtTypedArray<sObjCollision::cParamInfo<rCollNode> >::~MtTypedArray();

template MtTypedArray<sObjCollision::cParamInfo<rAttackParam> >::~MtTypedArray();

template const MtDTI& sObjCollision::cParamInfo<rCollNode>::getDTI() const;

template const MtDTI& sObjCollision::cParamInfo<rAttackParam>::getDTI() const;

template <typename T>
void sObjCollision::cParamInfo<T>::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "registNum", &this->registNum, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mUID", &this->mUID, 0u, 0u);
}

template void sObjCollision::cParamInfo<rCollNode>::createProperty(MtPropertyList&);

template void sObjCollision::cParamInfo<rAttackParam>::createProperty(MtPropertyList&);

template <typename T>
sObjCollision::cParamInfo<T>::~cParamInfo() {
    if (this->mpParam == nullptr) {
        return;
    }
    this->mpParam->::cResource::release();
    this->mpParam = nullptr;
}

template sObjCollision::cParamInfo<rCollNode>::~cParamInfo();

template sObjCollision::cParamInfo<rAttackParam>::~cParamInfo();

template <typename T>
MtObject* sObjCollision::cParamInfo<T>::MyDTI::newInstance() const {
    return new (16u) ::sObjCollision::cParamInfo<T>;
}

template MtObject* sObjCollision::cParamInfo<rAttackParam>::MyDTI::newInstance() const;

template MtObject* sObjCollision::cParamInfo<rCollNode>::MyDTI::newInstance() const;

template const MtDTI& sObjCollision::cParamInfoManager<rCollNode>::getDTI() const;

template const MtDTI& sObjCollision::cParamInfoManager<rAttackParam>::getDTI() const;

template <typename rParamType>
sObjCollision::cParamInfoManager<rParamType>::~cParamInfoManager() {
}

template sObjCollision::cParamInfoManager<rCollNode>::~cParamInfoManager();

template sObjCollision::cParamInfoManager<rAttackParam>::~cParamInfoManager();

template <typename rParamType>
void sObjCollision::cParamInfoManager<rParamType>::registParam(rParamType* pParam, u64 uID) {
    if (pParam == nullptr) {
        return;
    }
    sObjCollision::getInstance()->lock();
    s32 index = findParamStoredIndex(uID);
    cParamInfo<rParamType>* pInfo = nullptr;
    if (index == INVALID_INDEX) {
        pInfo = new (16u) cParamInfo<rParamType>(pParam, uID);
        if (pInfo != nullptr) {
            pInfo->addCount();
            mTableInfoArray.add(pInfo);
        }
    } else {
        pInfo = mTableInfoArray.at(index);
        if (pInfo != nullptr) {
            pInfo->addCount();
        }
    }
    sObjCollision::getInstance()->unlock();
}

template void sObjCollision::cParamInfoManager<rAttackParam>::registParam(rAttackParam*, long unsigned int);

template void sObjCollision::cParamInfoManager<rCollNode>::registParam(rCollNode*, long unsigned int);

template <typename rParamType>
void sObjCollision::cParamInfoManager<rParamType>::releaseParam(u64 id) {
    sObjCollision::getInstance()->lock();
    s32 index = findParamStoredIndex(id);
    if (index == INVALID_INDEX) {
        sObjCollision::getInstance()->unlock();
        return;
    }
    cParamInfo<rParamType>* pInfo = mTableInfoArray.at(index);
    if (pInfo == nullptr) {
        sObjCollision::getInstance()->unlock();
        return;
    }
    pInfo->subCount();
    if (pInfo->getCount() == 0) {
        mTableInfoArray.erase(index);
    }
    sObjCollision::getInstance()->unlock();
}

template void sObjCollision::cParamInfoManager<rAttackParam>::releaseParam(long unsigned int);

template void sObjCollision::cParamInfoManager<rCollNode>::releaseParam(long unsigned int);

template <typename rParamType>
MtObject* sObjCollision::cParamInfoManager<rParamType>::MyDTI::newInstance() const {
    return new (16u) cParamInfoManager;
}

template MtObject* sObjCollision::cParamInfoManager<rAttackParam>::MyDTI::newInstance() const;

template MtObject* sObjCollision::cParamInfoManager<rCollNode>::MyDTI::newInstance() const;

