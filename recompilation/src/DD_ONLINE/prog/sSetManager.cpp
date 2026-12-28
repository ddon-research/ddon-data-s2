// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <sce_atomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sSetManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "Protocol/PacketData/Stage.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cAreaHit.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cGameDataCache.h"
#include "cLayoutSet.h"
#include "cLayoutSetEnemy.h"
#include "cLayoutSetGeneralPoint.h"
#include "cLayoutSetNpc.h"
#include "cLayoutSetOm.h"
#include "cNetBase.h"
#include "cNetGameServer.h"
#include "cOmComponent.h"
#include "cOmControl.h"
#include "cQuestUnitManager.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpHpDamageCtrl.h"
#include "cpHugeble.h"
#include "cpLayout.h"
#include "cpOmDropItem.h"
#include "cpOmGather.h"
#include "cpRootComponent.h"
#include "ctl_localArray.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../generated/shared/nStageSetUtility.h"
#include "../../XFramework/rGUIMessage.h"
#include "rLayout.h"
#include "rLayoutGroupParam.h"
#include "rLayoutPreset.h"
#include "rNamedParam.h"
#include "rQuestList.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sClanKyoten.h"
#include "../../XFramework/sCollision.h"
#include "sContextManager.h"
#include "sControlManager.h"
#include "sEnemyManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sUnitManager.h"
#include "sWorkRate.h"
#include "sWorldOffset.h"
#include "../../XFramework/uBaseModel.h"
#include "uControl.h"
#include "uControlEnemy.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uOmModel.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

sSetManager* sSetManager::mpInstance;

MtObject* sSetManager::MyDTI::newInstance() const {
    return new (16u) sSetManager;
}

void* sSetManager::operator new(size_t sz, u32 align) {
    return sSetManager::getAllocator()->memAlloc(sz, align, sSetManager::DTI.getID());
}

sSetManager::~sSetManager() {
    sSetManager::mpInstance = nullptr;
    mEmLotMgr.kill();
    mNpcLotMgr.kill();
    mQOmLotMgr.kill();
    if (mpLotPreset != nullptr) {
        mpLotPreset->release();
        mpLotPreset = nullptr;
    }
    if (mpNamedParam != nullptr) {
        mpNamedParam->release();
        mpNamedParam = nullptr;
    }
    if (mpNetRpc != nullptr) {
        delete mpNetRpc;
        mpNetRpc = nullptr;
    }
    if (mCreateContextInfo.mLength != 0) {
        u32 v0_0 = mCreateContextInfo.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mCreateContextInfo.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mCreateContextInfo.mpArray[i0_3];
                v1_0 = mCreateContextInfo.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mCreateContextInfo.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCreateContextInfo.mpArray));
    }
    mCreateContextInfo.mpArray = nullptr;
    mCreateContextInfo.mBufsiz = 0;
    mCreateContextInfo.mLength = 0;
    if (mRequestCreateContextInfo.mLength != 0) {
        u32 v3_0 = mRequestCreateContextInfo.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mRequestCreateContextInfo.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mRequestCreateContextInfo.mpArray[i3_3];
                v4_0 = mRequestCreateContextInfo.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mRequestCreateContextInfo.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mRequestCreateContextInfo.mpArray));
    }
    mRequestCreateContextInfo.mpArray = nullptr;
    mRequestCreateContextInfo.mBufsiz = 0;
    mRequestCreateContextInfo.mLength = 0;
    clearQuestList();
    clearPawnExpeditionAllRewardDrop();
}

void sSetManager::clearQuestList() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    if (mQuestUnitMgr.mLength == 0) {
        if (mQuestUnitMgr.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mQuestUnitMgr.mpArray));
        }
        mQuestUnitMgr.mpArray = nullptr;
        mQuestUnitMgr.mBufsiz = 0;
        mQuestUnitMgr.mLength = 0;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        return;
    } else {
        u32 v0_0 = mQuestUnitMgr.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mQuestUnitMgr.getBuffer()[static_cast<int>(i0_3)] == nullptr) {
                v1_0 = v0_0;
            } else {
                static_cast<cQuestUnitManager*>(mQuestUnitMgr.getBuffer()[static_cast<int>(i0_3)])->release();
                v1_0 = mQuestUnitMgr.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
        if (v1_0 == 0) {
            if (mQuestUnitMgr.mpArray != nullptr) {
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mQuestUnitMgr.mpArray));
            }
            mQuestUnitMgr.mpArray = nullptr;
            mQuestUnitMgr.mBufsiz = 0;
            mQuestUnitMgr.mLength = 0;
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                    return;
                }
            }
            return;
        } else {
            u32 v3_0 = v1_0;
            unsigned int i3_3 = 0;
            u32 v4_0;
            for (;;) {
                if (mQuestUnitMgr.mpArray[i3_3] == nullptr) {
                    v4_0 = v3_0;
                } else {
                    delete mQuestUnitMgr.mpArray[i3_3];
                    v4_0 = mQuestUnitMgr.mLength;
                }
                if ((i3_3 + 1u) < v4_0) {
                    v3_0 = v4_0;
                    i3_3 += 1u;
                } else {
                    break;
                }
            }
            if (mQuestUnitMgr.mpArray != nullptr) {
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mQuestUnitMgr.mpArray));
            }
            mQuestUnitMgr.mpArray = nullptr;
            mQuestUnitMgr.mBufsiz = 0;
            mQuestUnitMgr.mLength = 0;
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                    return;
                }
            }
            return;
        }
    }
}

void sSetManager::clearPawnExpeditionAllRewardDrop() {
    mPawnExpeditionUnitIdToBoxIdAry[0] = 0x1869F;
    sOmManager::getInstance()->releaseOmCtrl(mPawnExpeditionOmControlAry[0]);
    mPawnExpeditionOmControlAry[0] = nullptr;
    mPawnExpeditionUnitIdToBoxIdAry[1] = 0x1869F;
    sOmManager::getInstance()->releaseOmCtrl(mPawnExpeditionOmControlAry[1]);
    mPawnExpeditionOmControlAry[1] = nullptr;
    mPawnExpeditionUnitIdToBoxIdAry[2] = 0x1869F;
    sOmManager::getInstance()->releaseOmCtrl(mPawnExpeditionOmControlAry[2]);
    mPawnExpeditionOmControlAry[2] = nullptr;
    mPawnExpeditionUnitIdToBoxIdAry[3] = 0x1869F;
    sOmManager::getInstance()->releaseOmCtrl(mPawnExpeditionOmControlAry[3]);
    mPawnExpeditionOmControlAry[3] = nullptr;
    mPawnExpeditionUnitIdToBoxIdAry[4] = 0x1869F;
    sOmManager::getInstance()->releaseOmCtrl(mPawnExpeditionOmControlAry[4]);
    mPawnExpeditionOmControlAry[4] = nullptr;
    mPawnExpeditionUnitIdToBoxIdAry[5] = 0x1869F;
    sOmManager::getInstance()->releaseOmCtrl(mPawnExpeditionOmControlAry[5]);
    mPawnExpeditionOmControlAry[5] = nullptr;
    mPawnExpeditionUnitIdToBoxIdAry[6] = 0x1869F;
    sOmManager::getInstance()->releaseOmCtrl(mPawnExpeditionOmControlAry[6]);
    mPawnExpeditionOmControlAry[6] = nullptr;
    mPawnExpeditionUnitIdToBoxIdAry[7] = 0x1869F;
    sOmManager::getInstance()->releaseOmCtrl(mPawnExpeditionOmControlAry[7]);
    mPawnExpeditionOmControlAry[7] = nullptr;
    mPawnExpeditionUnitIdToBoxIdAry[8] = 0x1869F;
    sOmManager::getInstance()->releaseOmCtrl(mPawnExpeditionOmControlAry[8]);
    mPawnExpeditionOmControlAry[8] = nullptr;
    mPawnExpeditionUnitIdToBoxIdAry[9] = 0x1869F;
    sOmManager::getInstance()->releaseOmCtrl(mPawnExpeditionOmControlAry[9]);
    mPawnExpeditionOmControlAry[9] = nullptr;
    mPawnExpeditionNoOfBoxes = 0;
    mIsPawnExpeditionOmSet = false;
}

void sSetManager::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mIsSetup", &mIsSetup, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "分割無効ユニットはSBC無くてもセットか", &mIsSetPersistentEvenIfNoSbc, 0u, 0u);
}

MtUI* sSetManager::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sSetManager::setup() {
}

void sSetManager::init() {
}

void sSetManager::createSet(s32 stageNo) {
    if (mIsSetup) {
        return;
    }
    mIsSetup = true;
    clearMgrData(mEmGroupDataCur);
    requestSetWaitOff();
    
    if (!mEmLotMgr.isSetupGroup()) {
        releaseEmSetData();
        mEmLotMgr.setupGroupParam(stageNo, rLayout::TYPE_ENEMY);
    }
    updateGroup(rLayout::TYPE_ENEMY, true);
    updateGroupPrio(rLayout::TYPE_ENEMY);
    createSplitUnitSet(rLayout::TYPE_ENEMY, 0, 0, false);
    
    if (!mNpcLotMgr.isSetupGroup()) {
        releaseNpcSetData();
        mNpcLotMgr.setupGroupParam(stageNo, rLayout::TYPE_NPC);
    }
    updateGroup(rLayout::TYPE_NPC, true);
    createSplitUnitSet(rLayout::TYPE_NPC, 0, 0, false);
    
    if (!mGpLotMgr.isSetupGroup()) {
        releaseGpSetData();
        mGpLotMgr.setupGroupParam(stageNo, rLayout::TYPE_TARGET);
    }
    updateGroup(rLayout::TYPE_TARGET, true);
    createSplitUnitSet(rLayout::TYPE_TARGET, 0, 0, false);
    
    mIsSetRequestEmLot = false;
    clearPawnExpeditionAllRewardDrop();
}

void sSetManager::updateGroupPrio(rLayout::TYPE lotType) {
    ++mGroupPrioUpdateCnt;
    MtArray& ar = getGroupList(lotType);
    cGroupParam* pTopGroup[3] = {nullptr, nullptr, nullptr};
    if (sPlayerManager::getInstance() != nullptr) {
        uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
        if (pPl != nullptr) {
            cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
            for (u32 i = 0; i < 3; ++i) {
                s32 areaNo = cContextInterface::getEncountArea(pContext, i);
                if (areaNo >= 0 && areaNo < ar.length()) {
                    cGroupParam* pGP = static_cast<cGroupParam*>(ar[areaNo]);
                    pTopGroup[i] = pGP;
                }
            }
        }
    }
    for (u32 i = 0; i < 3; ++i) {
        if (updateTopPrioGroup(pTopGroup[i], i, static_cast<nLayout::GROUP_CLASS>(i))) {
            mIsSetRequestEmLot = true;
        }
    }
}

void sSetManager::createSplitUnitSet(rLayout::TYPE lotType, u32 x, u32 z, bool isForceBlockLoad) {
    if (!isLoadAreaUse(lotType)) {
        return;
    }
    
    MtArray& ar = getGroupList(lotType);
    if (ar.length() == 0) {
        return;
    }
    for (u32 i = 0; i < ar.length(); i++) {
        cGroupParam* p = static_cast<cGroupParam*>(ar[i]);
        const u32 groupNo = p->getGroup();
        if (static_cast<sAreaExt*>(sArea::getInstance())->isPartsStage() && groupNo >= 256) {
            if (p->mIsParts) {
                continue;
            }
        }
        if (lotType == rLayout::TYPE_PLAN || lotType == rLayout::TYPE_NPC) {
            if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() == 210) {
                switch (groupNo) {
                case 50:
                    if (!sClanKyoten::getInstance()->mbOpenLot[4] && !mDebugClanUnlockClanFlagFlag) {
                        continue;
                    }
                    break;
                case 51:
                    if (!sClanKyoten::getInstance()->mbOpenLot[1] && !mDebugClanUnlockFirstFloorFlag) {
                        continue;
                    }
                    break;
                case 52:
                    if (!sClanKyoten::getInstance()->mbOpenLot[3] && !mDebugClanUnlockSecondFloorFlag) {
                        continue;
                    }
                    break;
                case 53:
                    if (!sClanKyoten::getInstance()->mbOpenLot[2] && !mDebugClanUnlockAkazunomaFlag) {
                        continue;
                    }
                    break;
                default:
                    break;
                }
            }
        }
        if (p->searchLayoutID(x, z) != nullptr) {
            createLotSub(lotType, x, z, p, isForceBlockLoad, false);
        }
    }
}

void sSetManager::createSetScr(s32 stageNo) {
    if (mIsSetup) {
        return;
    }
    requestSetWaitOff();
    // workaround
    if (!*reinterpret_cast<const bool*>(reinterpret_cast<const u8*>(&mQOmLotMgr) + 0x50)) {
        releaseOmSetData();
        mQOmLotMgr.setupGroupParam(stageNo, rLayout::TYPE_PLAN);
    }
    updateGroup(rLayout::TYPE_PLAN, true);
    createSplitUnitSet(rLayout::TYPE_PLAN, 0, 0, false);
    if (!*reinterpret_cast<const bool*>(reinterpret_cast<const u8*>(&mScrLotMgr) + 0x50)) {
        releaseScrSetData();
        mScrLotMgr.setupGroupParam(stageNo, rLayout::TYPE_SCR);
    }
    updateGroup(rLayout::TYPE_SCR, true);
    createSplitUnitSet(rLayout::TYPE_SCR, 0, 0, false);
}

__attribute__((weak)) cLayoutSet* sSetManager::createLotSub(rLayout::TYPE lotType, u32 x, u32 z, cGroupParam* pGP, bool isForceBlockLoad, bool isNoSetUnit) {
    DDON_STUB("sSetManager::createLotSub")
    return nullptr;
}

__attribute__((weak)) void sSetManager::releaseSplitUnitSet(rLayout::TYPE lotType, u32 x, u32 z) {
    DDON_STUB("sSetManager::releaseSplitUnitSet")
    /* stub */
}

void sSetManager::createSplitPartsSet(rLayout::TYPE lotType, u32 pd, u32 gr_ofs, u32 area, u32 z, bool isForceBlockLoad) {
    MtArray& ar = getGroupList(lotType);
    for (u32 i = 0; i < ar.length(); i++) {
        cGroupParam* p = static_cast<cGroupParam*>(ar[i]);
        if (static_cast<sAreaExt*>(sArea::getInstance())->isPartsStage()) {
            if (!p->isParts()) {
                continue;
            }
        }
        if (p->getGroup() >= gr_ofs && p->getGroup() < gr_ofs + 10) {
            createLotPartsSub(lotType, pd, gr_ofs, area, z, p, isForceBlockLoad, false);
        }
    }
}

__attribute__((weak)) void sSetManager::createLotPartsSub(rLayout::TYPE lotType, u32 pd, u32 gr_ofs, u32 area, u32 z, cGroupParam* pGP, bool isForceBlockLoad, bool isNoSetUnit) {
    DDON_STUB("sSetManager::createLotPartsSub")
    /* stub */
}

void sSetManager::releaseSplitPartsSet(rLayout::TYPE lotType, u32 z) {
    nLayout::stSplitID splitID;
    splitID.mSplitZ = z;
    if (mThreadSafe || cSystem::mJobSafe) {
        mCS.lock();
    }
    switch (lotType) {
    case rLayout::TYPE_SCR:
        mScrLotMgr.erasePartsLot(splitID);
        break;
    case rLayout::TYPE_PLAN:
        mQOmLotMgr.erasePartsLot(splitID);
        break;
    case rLayout::TYPE_ENEMY:
        mEmLotMgr.erasePartsLot(splitID);
        break;
    case rLayout::TYPE_NPC:
        mNpcLotMgr.erasePartsLot(splitID);
        break;
    case rLayout::TYPE_TARGET:
        mGpLotMgr.erasePartsLot(splitID);
        break;
    default:
        break;
    }
    if (mThreadSafe || cSystem::mJobSafe) {
        mCS.unlock();
    }
}

__attribute__((weak)) void sSetManager::move() {
    DDON_STUB("sSetManager::move")
    /* stub */
}

void sSetManager::execParallelUpdateGroupEm_AH(uintptr interlock) {
    parallelUpdateGroup(rLayout::TYPE_ENEMY, interlock, true);
}

void sSetManager::execParallelUpdateGroupOm_AH(uintptr interlock) {
    parallelUpdateGroup(rLayout::TYPE_PLAN, interlock, true);
}

void sSetManager::execParallelUpdateGroupNpc_AH(uintptr interlock) {
    parallelUpdateGroup(rLayout::TYPE_NPC, interlock, true);
}

void sSetManager::execParallelUpdateGroupScr_AH(uintptr interlock) {
    parallelUpdateGroup(rLayout::TYPE_SCR, interlock, true);
}

void sSetManager::execParallelUpdateGroupEm(uintptr interlock) {
    parallelUpdateGroup(rLayout::TYPE_ENEMY, interlock, false);
}

void sSetManager::execParallelUpdateGroupOm(uintptr interlock) {
    parallelUpdateGroup(rLayout::TYPE_PLAN, interlock, false);
}

void sSetManager::execParallelUpdateGroupNpc(uintptr interlock) {
    parallelUpdateGroup(rLayout::TYPE_NPC, interlock, false);
}

void sSetManager::execParallelUpdateGroupScr(uintptr interlock) {
    parallelUpdateGroup(rLayout::TYPE_SCR, interlock, false);
}

static auto ddon_emit_0x01acbe90 __attribute__((used)) = &sSetManager::cUnitData::setPrio;

void sSetManager::moveEnemy() {
    if (mEmLotMgr.isUseGroupList()) {
        uintptr data[2];
        data[0] = reinterpret_cast<uintptr>(&mEmLotMgr);
        *reinterpret_cast<u32*>(&data[1]) = mEmLotMgr.getLength();
        for (u32 i = 0; i < sMain::getInstance()->getJobThreadNum(); i++) {
            sMain::getInstance()->addJob(this, reinterpret_cast<MT_MFUNC64>(&sSetManager::execParallelAreaHitSet<sSetManager::cLotMgr<cLayoutSetEnemy> >), reinterpret_cast<u64>(&data));
        }
        sMain::getInstance()->executeJob(sMain::JOB_DYNAMICPTR);
    }
    if (!isLoadAreaUse(rLayout::TYPE_ENEMY)) {
        mEmLotMgr.update(true);
    } else {
        mEmLotMgr.update(false);
    }
}

void sSetManager::clear() {
    mIsSetup = false;
    mIsSetRequestEmLot = false;
    mGroupPrioUpdateWait = 0.0f;
    mGroupPrioUpdateCnt = 0;
    for (u32 i = 0; i < 3; i++) {
        mpTopPrioGroup[i] = nullptr;
    }
    releaseEmSetData();
    releaseNpcSetData();
    releaseOmSetData();
    releaseScrSetData();
    releaseGpSetData();
    emptyUnitData(mUnitDataEnemy, UNIT_NUM_ENEMY);
    for (u32 i = 0; i < MANAGE_DATA_NUM_CUR; i++) {
        mEmGroupDataCur[i].clear();
    }
    mEnemyDie.deleteAll(true);
    mIsSetWaitOffRequest = false;
    clearQuestList();
    clearPawnExpeditionAllRewardDrop();
}

void sSetManager::reset() {
    mIsSetup = false;
    mIsSetRequestEmLot = false;
    mpTopPrioGroup[2] = nullptr;
    mpTopPrioGroup[1] = nullptr;
    mpTopPrioGroup[0] = nullptr;
    mEmLotMgr.kill();
    mNpcLotMgr.kill();
    mQOmLotMgr.kill();
    mScrLotMgr.kill();
    mGpLotMgr.kill();
    for (unsigned int i0_0 = 0;;) {
        mUnitDataEnemy[i0_0].mpUnit = nullptr;
        mUnitDataEnemy[i0_0].mpGroupParam = nullptr;
        mUnitDataEnemy[i0_0].mState = UNIT_STATE_EMPTY;
        if (i0_0 != 19) {
            i0_0 = i0_0 + 1u;
        } else {
            break;
        }
    }
    mIsSetWaitOffRequest = false;
    clearQuestList();
    clearPawnExpeditionAllRewardDrop();
}

const sSetManager::cEnemyDie* sSetManager::addEnemyDie(const nLayout::stLayoutID& layoutID, s32 setNo, u32 enemyId, MtVector3& pos) {
    const cEnemyDie* p_die = nullptr;
    for (u32 i = 0; i < mEnemyDie.length(); i++) {
        cEnemyDie* tmp = mEnemyDie[i];
        if (tmp != nullptr && tmp->mLayoutId == layoutID && tmp->mSetNo == setNo) {
            p_die = tmp;
        }
    }
    if (p_die != nullptr) {
        return p_die;
    }
    cEnemyDie* p_new = new (16u) cEnemyDie();
    if (p_new != nullptr) {
        p_new->setLayoutId(layoutID);
        p_new->setSetNo(setNo);
        p_new->setEnemyId(enemyId);
        p_new->mPos = pos;
        lock();
        mEnemyDie.add(p_new);
        unlock();
    }
    return p_new;
}

void sSetManager::final() {
    mIsSetup = false;
    mIsSetRequestEmLot = false;
    mpTopPrioGroup[2] = nullptr;
    mpTopPrioGroup[1] = nullptr;
    mpTopPrioGroup[0] = nullptr;
    mEmLotMgr.kill();
    mNpcLotMgr.kill();
    mQOmLotMgr.kill();
    for (unsigned int i0_0 = 0;;) {
        mUnitDataEnemy[i0_0].mpUnit = nullptr;
        mUnitDataEnemy[i0_0].mpGroupParam = nullptr;
        mUnitDataEnemy[i0_0].mState = UNIT_STATE_EMPTY;
        if (i0_0 != 19) {
            i0_0 = i0_0 + 1u;
        } else {
            break;
        }
    }
    mIsSetWaitOffRequest = false;
    clearPawnExpeditionAllRewardDrop();
}

bool sSetManager::isKilledEnemy(u32 group, u32 id) const {
    u32 t0 = nLayout::createUniqueID(nLayout::U_ENEMY, group, id, 0u, sGame::getInstance()->getStageNo());
    return sContextManager::getInstance()->isDeadEnemy(t0);
}

bool sSetManager::isKilledEnemyGroup(u32 group) {
    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 936)) != 0) {
        unsigned int i0 = 0;
        do {
            cGroupParam* pGP = reinterpret_cast<cGroupParam*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 952)) + (static_cast<long>(static_cast<int>(i0)) * 8)) + 0));
            if ((pGP->mDataCommon & 511u) == group) {
                if (pGP != nullptr) {
                    if (!mEmGroupDataCur.elems[(group <= 511u) ? group : 0u].isEmpty()) {
                        return pGP->isDestroy();
                    }
                }
                return false;
            }
            i0 += 1u;
        } while (i0 < (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 936)));
    }
    return false;
}

sSetManager::REG_RESULT sSetManager::registerEmData(const nLayout::stLayoutID& layoutID, const nLayout::stSplitID& splitID, u32 id, sSetManager::stEmRegisterData omRegister, u32 prio, u32& unitID, const MtVector3& pos, const cGroupParam* pGroupParam) {
    lock();
    if (omRegister.mType != cOmGroupData::TYPE_NO_MANAGE) {
        cOmGroupData& data = mEmGroupDataCur[layoutID.mGroup];
        if (data.isEmpty()) {
            data.setType(omRegister.mType);
            if (omRegister.mType == cOmGroupData::TYPE_LOT) {
                data.setLotFlag(omRegister.mLotFlag);
            }
            if (prio == nLayout::UNIT_PRIO_HIGH) {
                data.setPrio(1);
            } else {
                data.setPrio(0);
            }
        }
    }
    s32 emptyIndex = -1;
    for (s32 i = 0; i < UNIT_NUM_ENEMY; i++) {
        if (mUnitDataEnemy[i].mState == UNIT_STATE_EMPTY) {
            if (emptyIndex == -1) {
                emptyIndex = i;
            }
        } else {
            if (mUnitDataEnemy[i].mReserveID.mReserveID == nLayout::stReserveID(layoutID.mGroup, id).mReserveID) {
                unlock();
                return REG_FAILED;
            }
        }
    }
    if (emptyIndex != -1) {
        unitID = emptyIndex;
        mUnitDataEnemy[emptyIndex].reserve(prio, layoutID, id, pGroupParam);
    } else {
        for (u32 i = 0; i < UNIT_NUM_ENEMY; i++) {
            if (mUnitDataEnemy[i].isDelete()) {
                unitID = i;
                mUnitDataEnemy[i].reserve(prio, layoutID, id, pGroupParam);
                unlock();
                return REG_RESERVE;
            }
        }
        unlock();
        return REG_FAILED;
    }
    unlock();
    return REG_SUCCESS;
}

__attribute__((weak)) void sSetManager::notifyEmKilled(nLayout::stLayoutID layoutID, s32 setNo, uControl* pObj, u32 enemyId) {
    DDON_STUB("sSetManager::notifyEmKilled")
    /* stub */
}

bool sSetManager::setKilledMgrData(sSetManager::ManageDataArrayCur& ar, const nLayout::stLayoutID& layoutID, s32 setNo, cGroupParam* pGp) {
    if (!mIsSetup || setNo < 0 || pGp == nullptr) {
        return false;
    }
    cOmGroupData& data = ar[layoutID.mGroup];
    lock();
    if (data.isEmpty()) {
        u32 stageSeq = static_cast<sAreaExt*>(sArea::getInstance())->convertStageIndex(layoutID.mArea);
        data.setStageSeq(stageSeq);
        data.setGroup(layoutID.mGroup);
    }
    unlock();
    return true;
}

void sSetManager::checkDropItemPos(uControlEnemy* pCtrl, MtVector3& em_pos) const {
    if (!pCtrl) {
        return;
    }
    const cGroupParam* pGP = pCtrl->getGroupParam();
    if (!pGP) {
        return;
    }
    MtLineSegment sg;
    sCollision::TriangleInfo tri;
    sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
    MtVector3 pos(em_pos);
    MtVector3 ofs_pos = sWorldOffset::getInstance()->getOffsetPos(em_pos);
    MtVector3 safe_pos = sWorldOffset::getInstance()->getRealPos(pCtrl->getSetPos());
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl) {
        if (pGP->isKillAreaInside(sWorldOffset::getInstance()->getRealPos(pPl->getSafePos()))) {
            safe_pos = sWorldOffset::getInstance()->getRealPos(pPl->getSafePos());
        }
    }
    bool ground_chk = true;
    if (pGP->isKillAreaInside(em_pos)) {
        if (pPl && pPl->mpHugeble->checkHugeble(ofs_pos)) {
            pos = safe_pos;
        } else {
            sg.p0 = ofs_pos;
            sg.p1 = ofs_pos;
            sg.p0.y += 100.0f;
            sg.p1.y += -5000.0f;
            param.setCollisionTarget(sCollision::TYPE_00, 0x20070000, 1, true);
            u32 hit = sCollision::getInstance()->findIntersection(sg, false, &tri, param);
            if (hit & (sCollision::HIT_GROUND | sCollision::HIT_SLOPE)) {
                pos = sWorldOffset::getInstance()->getRealPos(tri.hit_pos);
                if (sOmManager::getInstance()->isInAtkOm(pos, 500.0f)) {
                    pos = safe_pos;
                } else {
                    ground_chk = false;
                }
            } else {
                pos = safe_pos;
            }
        }
    } else {
        pos = safe_pos;
    }
    if (ground_chk) {
        sg.p0 = sWorldOffset::getInstance()->getOffsetPos(pos);
        sg.p1 = sg.p0;
        sg.p0.y += 100.0f;
        sg.p1.y += -5000.0f;
        param.setCollisionTarget(sCollision::TYPE_00, 0x20070000, 1, true);
        u32 hit = sCollision::getInstance()->findIntersection(sg, false, &tri, param);
        if (hit & (sCollision::HIT_GROUND | sCollision::HIT_SLOPE)) {
            pos = sWorldOffset::getInstance()->getRealPos(tri.hit_pos);
        }
    }
    em_pos = pos;
}

void sSetManager::notifyEmKilledRcv(nLayout::stLayoutID layoutID, s32 setNo, u32 enemyId) {
    sQuestManagerExt::getInstance()->killedEnemy(layoutID.mArea, enemyId);
    if (uEnemy::isAnimal(static_cast<nEnemy::ENEMY_ID>(enemyId))) {
        cContextInstance* pConInst = sContextManager::getInstance()->getContextEnemyAlive(layoutID, setNo);
        if (pConInst != nullptr) {
            u32 uid = cContextInterface::getUniqueId(pConInst, nullptr);
            uDDOModel* pModel = static_cast<uDDOModel*>(getLayoutUnit(uid));
            if (pModel != nullptr && pModel->isMaster() && pModel->getHpDamageCtrlPtr() != nullptr) {
                pModel->getHpDamageCtrlPtr()->setRequestDie(true);
                pModel->getHpDamageCtrlPtr()->requestCallBackDie(nullptr);
            }
            cContextInterface::setHp(pConInst, nullptr, 0, 0);
            cContextInterface::setIsDead(pConInst, nullptr, true, 0);
        }
    }
    const u32 stageNo = static_cast<sAreaExt*>(sArea::getInstance())->isStage() ? static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() : 0;
    if (stageNo == layoutID.mArea) {
        cGroupParam* pGP = getGroupParam(mEmLotMgr, layoutID.mGroup);
        if (pGP != nullptr) {
            setKilledMgrData(mEmGroupDataCur, layoutID, setNo, pGP);
        }
    }
    callbackEmKilled(layoutID, setNo, enemyId);
}

uBaseModel* sSetManager::getLayoutUnit(u32 uid) {
    if (uid == 0) {
        return nullptr;
    }
    uBaseModel* punit = nullptr;
    sUnitManager* pSys = nullptr;
    switch (nLayout::getUniqueIDKind(uid)) {
    case nLayout::U_PL:
        pSys = sPlayerManager::getInstance();
        break;
    case nLayout::U_ENEMY:
        pSys = sEnemyManager::getInstance();
        break;
    case nLayout::U_OM:
    case nLayout::U_OM_SCR:
        pSys = sOmManager::getInstance();
        break;
    case nLayout::U_NPC:
        pSys = sNpcManager::getInstance();
        break;
    case nLayout::U_QUEST:
        return getLayoutUnitQuest(uid);
    default:
        break;
    }
    if (pSys != nullptr) {
        punit = pSys->getLayoutUnit(uid);
    }
    return punit;
}

bool sSetManager::isEnemyKillAreaInside(u32 group) {
    // workaround
    MtArray& ar = *reinterpret_cast<MtArray*>(reinterpret_cast<u8*>(&mEmLotMgr) + 0x30);
    for (u32 i = 0; i < ar.length(); i++) {
        cGroupParam* pGP = static_cast<cGroupParam*>(ar[i]);
        if (pGP->getGroup() == group) {
            return pGP->mAlivePriority != 0;
        }
    }
    return false;
}

bool sSetManager::isEnemyLifeAreaInside(u32 group) {
    MtVector3 plPos;
    if (sPlayerManager::getInstance()->getMyPlayer() == nullptr) {
        cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
        plPos = cContextInterface::getNetPos(pContext, nullptr);
    } else {
        plPos = sWorldOffset::getInstance()->getRealPos(sPlayerManager::getInstance()->getMyPlayer()->getWorldPos());
    }
    MtArray& ar = mEmLotMgr.getGroupList();
    for (u32 n = 0; n < ar.length(); n++) {
        cGroupParam* pGP = static_cast<cGroupParam*>(ar[n]);
        if (pGP->getGroup() == group) {
            const cGroupParam::cLifeArea* pLifeArea = pGP->getLifeArea(0);
            if (pLifeArea != nullptr) {
                for (u32 i = 0; i < pLifeArea->getNodeNum(); i++) {
                    const AreaHitShape* pAHS = pLifeArea->getNode(i);
                    if (pAHS != nullptr && pAHS->hitCheck(plPos)) {
                        return true;
                    }
                }
            }
            return false;
        }
    }
    return false;
}

__attribute__((weak)) void sSetManager::addPartsGroup(cGroupParam* pParam, rLayout::TYPE lotType) {
    DDON_STUB("sSetManager::addPartsGroup")
    /* stub */
}

MtObject* sSetManager::cOmGroupData::MyDTI::newInstance() const {
    return new (16u) sSetManager::cOmGroupData;
}

void sSetManager::cOmGroupData::createProperty(MtPropertyList& s) {
}

MtUI* sSetManager::cOmGroupData::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* sSetManager::cEnemyDie::MyDTI::newInstance() const {
    return new (16u) sSetManager::cEnemyDie;
}

__attribute__((weak)) MtObject* sSetManager::cUnitData::MyDTI::newInstance() const {
    DDON_STUB("sSetManager::cUnitData::MyDTI::newInstance")
    return nullptr;
}

void sSetManager::cUnitData::createProperty(MtPropertyList& s) {
    s << MtProperty(this, "mpUnit", reinterpret_cast<MtObject**>(&mpUnit), MtProperty::ATTR_READONLY, 0);
    s << MtProperty(this, "mState", reinterpret_cast<s32*>(&mState), 0, 0);
    s << MtProperty(this, MtProperty::TYPE_U32, "mPrio", reinterpret_cast<MT_MFUNC>(&cUnitData::getPrio), reinterpret_cast<MT_MFUNC>(&cUnitData::setPrio), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "Group", reinterpret_cast<MT_MFUNC>(&cUnitData::getReserveIDGroup), nullptr, MtProperty::ATTR_DYNAMIC | MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_READONLY, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "ID", reinterpret_cast<MT_MFUNC>(&cUnitData::getReserveIDID), nullptr, MtProperty::ATTR_DYNAMIC | MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_READONLY, nullptr, nullptr);
    s << MtProperty(this, "mpGroupParam", reinterpret_cast<MtObject**>(const_cast<cGroupParam**>(&mpGroupParam)), MtProperty::ATTR_READONLY, 0);
}

u32 sSetManager::cUnitData::getPrio() const {
    return mPrio;
}

static auto ddon_emit_0x01acdb90 __attribute__((used)) = &sSetManager::cUnitData::getReserveIDGroup;

static auto ddon_emit_0x01acdba0 __attribute__((used)) = &sSetManager::cUnitData::getReserveIDID;

MtUI* sSetManager::cUnitData::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void sSetManager::cUnitData::set(cUnit* pUnit, u32 prio) {
    mpUnit = pUnit;
    mState = sSetManager::UNIT_STATE_MOVE;
    mPrio = prio;
}

void sSetManager::cUnitData::reserveCancel(const nLayout::stLayoutID& layoutID, u32 id) {
    if (mReserveID.mReserveID != ((id * 0x10000u) | ((layoutID.mLayoutID >> 10) & 0xFFFFu))) {
        return;
    }
    if (mState != sSetManager::UNIT_STATE_RESERVE) {
        return;
    }
    mpUnit = nullptr;
    mpGroupParam = nullptr;
    mState = sSetManager::UNIT_STATE_EMPTY;
}

uDDOModel* sSetManager::createCharacterInstance(uControl* pCtrl) {
    if (pCtrl != nullptr) {
        uDDOModel* pMod = createUnit(pCtrl->mCtrlType, pCtrl->getUniqueId(), pCtrl->getUnitId());
        if (pMod != nullptr) {
            pCtrl->connectModel(pMod);
            if (pCtrl->mCtrlType != 16) {
                if (pCtrl->mCtrlType == 32) {
                    if (!cContextInterface::getMasterChangeFlag(pCtrl->mContextInterface.mpContextInstance)) {
                        pMod->setMaster(true);
                    }
                }
            } else {
                if (!cContextInterface::getMasterChangeFlag(pCtrl->mContextInterface.mpContextInstance)) {
                    pMod->setMaster(true);
                }
            }
            return pMod;
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

uDDOModel* sSetManager::createUnit(u32 ctrlType, u32 uid, u32 unit_id) {
    uDDOModel* pMod = nullptr;
    switch (ctrlType) {
    case 0:
        pMod = static_cast<uDDOModel*>(sPlayerManager::getInstance()->createUnit(uid, unit_id, false).mpUnit);
        break;
    case 8:
        pMod = static_cast<uDDOModel*>(sPlayerManager::getInstance()->createUnit(uid, unit_id, true).mpUnit);
        break;
    case 16:
        pMod = static_cast<uDDOModel*>(sNpcManager::getInstance()->createUnit(uid, unit_id, false, false).mpUnit);
        if (pMod == nullptr) {
            return nullptr;
        }
        pMod->setMaster(false);
        break;
    case 32:
        pMod = static_cast<uDDOModel*>(sEnemyManager::getInstance()->createUnit(uid, unit_id).mpUnit);
        if (pMod == nullptr) {
            return nullptr;
        }
        pMod->setMaster(false);
        break;
    }
    return pMod;
}

uControl* sSetManager::createControlInstance(u32 ctrlType, u32 uid, u32 unit_id) {
    return sControlManager::getInstance()->createControl(static_cast<unsigned char>(ctrlType), 0u, uid, unit_id, static_cast<cContextInstance*>(nullptr));
}

void sSetManager::loadCmnResource() {
    releaseCmnResource();
    mpLotPreset = static_cast<rLayoutPreset*>(sArchiveManager::getInstance()->createRes(rLayoutPreset::DTI, "param\\preset", 1, false));
    mpNamedParam = static_cast<rNamedParam*>(sArchiveManager::getInstance()->createRes(rNamedParam::DTI, "param\\named_param", 1, false));
    rGUIMessage* const r_msg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgNamedEnemy();
    if (mpNamedParam != nullptr && r_msg != nullptr) {
        u32 max = 0;
        for (u32 i = 0; i < mpNamedParam->getDataNum(); i++) {
            cNamedParam* param = mpNamedParam->getData(i);
            if (param != nullptr && max < param->getID()) {
                max = param->getID();
            }
        }
        if (max != 0) {
            max = (max + 3) & ~3u;
            mpNamed_ID2Idx = static_cast<stNamedIndex*>(getAllocator()->memAlloc(sizeof(stNamedIndex) * max, 16));
            mNamed_ID2IdxMax = max;
            for (u32 i = 0; i < max; i++) {
                mpNamed_ID2Idx[i].param_idx = -1;
                mpNamed_ID2Idx[i].msg_idx = 0;
            }
            for (u32 i = 0; i < mpNamedParam->getDataNum(); i++) {
                cNamedParam* param = mpNamedParam->getData(i);
                if (param != nullptr) {
                    MtStringEx<256> named_msg_name;
                    named_msg_name.format("namedparam_%d", param->getID());
                    const rGUIMessage::INDEX* const r_msg_index = r_msg->getIndex(named_msg_name);
                    if (r_msg_index != nullptr) {
                        mpNamed_ID2Idx[param->getID()].msg_idx = static_cast<s16>(r_msg_index->index);
                    }
                    mpNamed_ID2Idx[param->getID()].param_idx = static_cast<s16>(i);
                }
            }
        }
    }
}

void sSetManager::releaseCmnResource() {
    if (mpLotPreset != nullptr) {
        mpLotPreset->release();
        mpLotPreset = nullptr;
    }
    if (mpNamedParam != nullptr) {
        mpNamedParam->release();
        mpNamedParam = nullptr;
    }
    if (mpNamed_ID2Idx == nullptr) {
        return;
    }
    MtMemoryAllocator::getAllocator(sSetManager::DTI)->memFree(static_cast<void*>(mpNamed_ID2Idx));
    mpNamed_ID2Idx = nullptr;
    mNamed_ID2IdxMax = 0;
}

cNamedParam* sSetManager::getNamedData(u32 namedId) {
    cNamedParam* param = nullptr;
    if (namedId <= mNamed_ID2IdxMax) {
        s16 index = mpNamed_ID2Idx[namedId].param_idx;
        if (index >= 0 && index < mpNamedParam->getDataNum()) {
            param = mpNamedParam->getData(index);
        }
    }
    return param;
}

bool sSetManager::getNamedMessage(u32 namedId, u32& mesType, u32& mesId) {
    if (mpNamedParam == nullptr) {
        return false;
    }
    if (mpNamed_ID2Idx == nullptr) {
        return false;
    }
    if (namedId <= cNamedParam::NAMED_ID_NONE || namedId > mNamed_ID2IdxMax) {
        mesType = cNamedParam::NAMED_TYPE_NONE;
        mesId = 0;
        return false;
    }
    s16 t1 = mpNamed_ID2Idx[namedId].param_idx;
    if (t1 >= 0 && static_cast<u32>(t1) < mpNamedParam->getDataNum()) {
        cNamedParam* param = mpNamedParam->getData(static_cast<u32>(t1));
        if (param != nullptr) {
            mesType = param->getType();
        }
    }
    mesId = mpNamed_ID2Idx[namedId].msg_idx;
    return true;
}

s32 sSetManager::getEmNameMsgId(u32 enemyId) {
    return sEnemyManager::getInstance()->getMsgIndexFromEnemyId(enemyId);
}

u32 sSetManager::getEncountAreaNo(const MtVector3& pos, s32* buff, u32 buff_size) {
    MtVector3 realpos = sWorldOffset::getInstance()->getRealPos(pos);
    u32 num = 0;
    MtArray& ar = mEmLotMgr.getGroupList();
    for (u32 i = 0; i < ar.length() && num < buff_size; i++) {
        cGroupParam* p = static_cast<cGroupParam*>(ar[i]);
        if (p != nullptr && p->isValidGroup() && p->isKillAreaInside(realpos)) {
            buff[num] = p->getGroup();
            num++;
        }
    }
    return num;
}

void sSetManager::setReleaseMaster(u32 uniqueId) {
}

void sSetManager::sendThrowMaster(u32 uniqueId, s32 index) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqMasterThrow(uniqueId, index);
    cContextInterface::setMasterIndex(sContextManager::getInstance()->getContextInstFromUniqueId(uniqueId), -1);
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

MtObject* sSetManager::CreateContextParam::MyDTI::newInstance() const {
    return new (16u) sSetManager::CreateContextParam;
}

void sSetManager::addRequestCreateContextInfo(u32 Id, u32 UniqueId, s32 EncountArea) {
    CreateContextParam* pParam = new (16u) CreateContextParam;
    pParam->Id = Id;
    pParam->UniqueId = UniqueId;
    pParam->StageNo = sGame::getInstance()->getStageNo();
    pParam->EncountArea = EncountArea;
    mRequestCreateContextInfo.add(pParam);
}

void sSetManager::sendRequestCreateContext() {
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*mRequestCreateContextInfo.getBuffer()) + 8);
    unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*mRequestCreateContextInfo.getBuffer()) + 12);
    unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*mRequestCreateContextInfo.getBuffer()) + 16);
    unsigned int t3 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*mRequestCreateContextInfo.getBuffer()) + 20);
    cNetGameServer* t4 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    if (t4->reqGetSetContext(t0, t1, static_cast<s32>(t2), static_cast<s32>(t3), static_cast<sAreaExt*>(sArea::getInstance())->isLobby())) {
        sContextManager::getInstance()->createContextInstance(t0, t1, static_cast<s32>(t2), static_cast<s32>(t3));
    }
    if (mRequestCreateContextInfo.mLength != 0) {
        u32 v0_0 = mRequestCreateContextInfo.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mRequestCreateContextInfo.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mRequestCreateContextInfo.mpArray[i0_3];
                v1_0 = mRequestCreateContextInfo.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mRequestCreateContextInfo.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mRequestCreateContextInfo.mpArray));
    }
    mRequestCreateContextInfo.mpArray = nullptr;
    mRequestCreateContextInfo.mBufsiz = 0;
    mRequestCreateContextInfo.mLength = 0;
}

void sSetManager::setEnemySetList(CDataStageLayoutID SLID, const u32 subGroupId, const u32 seed, const u32 questId, const LayoutEnemyDataVec& list) {
    u32 group = SLID.m_unGroupID;
    cGroupParam* pGP = getGroupParam(mEmLotMgr, group);
    if (pGP != nullptr) {
        pGP->setEnemySetList(subGroupId, SLID.m_ucLayerNo, seed, questId, list);
    }
}

void sSetManager::resetEnemySetList(CDataStageLayoutID SLID) {
    u32 group = SLID.m_unGroupID;
    cGroupParam* pGP = getGroupParam(mEmLotMgr, group);
    if (pGP != nullptr) {
        pGP->resetEnemySetList(cGroupParam::SET_RESET_TIMER);
    }
}

void sSetManager::repopEnemySet(CDataStageLayoutID SLID, const CLayoutEnemyData data, u32 wait_sec) {
    u32 group = SLID.m_unGroupID;
    cGroupParam* pGP = getGroupParam(mEmLotMgr, group);
    if (pGP == nullptr) {
        return;
    }
    if (!pGP->isSetupList()) {
        return;
    }
    if (!pGP->isRequestList()) {
        return;
    }
    pGP->repopEnemySet(data, wait_sec);
}

void sSetManager::setOmSetList(CDataStageLayoutID SLID, const LayoutItemDataVec& list) {
    u32 group = SLID.m_unGroupID;
    cGroupParam* pGP = getGroupParam(mQOmLotMgr, group);
    if (pGP != nullptr) {
        pGP->setOmSetList(list);
    }
}

void sSetManager::setIsDieStageBossFlag(CDataStageLayoutID SLID) {
    unsigned int v0_5 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 936);
    if (v0_5 != 0) {
        u32 group = SLID.m_unGroupID;
        unsigned long v0_2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 952);
        for (unsigned int i0_3 = 0;;) {
            cGroupParam* pGP = reinterpret_cast<cGroupParam*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_2 + (static_cast<long>(static_cast<int>(i0_3)) * 8)) + 0));
            if ((pGP->mDataCommon & 511u) != group) {
                if ((i0_3 + 1u) < v0_5) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            } else {
                if (pGP != nullptr) {
                    pGP->mIsDieStageBoss = true;
                }
                return;
            }
        }
    }
}

void sSetManager::setGatheringItemList(CDataStageLayoutID SLID, const u32 posId, const GatheringItemElementVec& list, bool isUseItemBreak) {
    u32 t0 = nLayout::createUniqueID(nLayout::U_OM, SLID.m_unGroupID, posId, sGame::getInstance()->getStageNo());
    cOmControl* t1 = sOmManager::getInstance()->getOmCtrl(t0);
    if (t1 != nullptr) {
        t1->mbCalledItemBreak = true;
        t1->mbItemBreak = isUseItemBreak;
        uBaseModel* pMod = t1->getUnit();
        if (pMod != nullptr) {
            const MtDTI& t3 = pMod->getDTI();
            MT_CTSTR v0_1 = uOmModel::DTI.mName;
            for (const MtDTI* v0_0 = &t3;;) {
                if (v0_1 == v0_0->mName) {
                    uOmModel* pOm = static_cast<uOmModel*>(pMod);
                    if (pOm->mOmComp.isOnFlag(1u)) {
                        if (pOm->mComponentMgr.mpRootComponent != nullptr) {
                            cpComponent* t4 = pOm->mComponentMgr.mpRootComponent->find(cpOmGather::DTI, true, true);
                            if (t4 != nullptr) {
                                cpOmGather* pCp = static_cast<cpOmGather*>(t4);
                                pCp->mGatherItem.cGatherItemList::setItemGetList(list);
                            }
                        }
                    } else {
                        if (pOm->mOmComp.isOnFlag(0x80000u)) {
                            if (pOm->mComponentMgr.mpRootComponent != nullptr) {
                                cpComponent* t4 = pOm->mComponentMgr.mpRootComponent->find(cpOmMine::DTI, true, true);
                                if (t4 != nullptr) {
                                    cpOmGather* pCp = static_cast<cpOmGather*>(t4);
                                    pCp->mGatherItem.cGatherItemList::setItemGetList(list);
                                }
                            }
                        } else {
                            if (pOm->mOmComp.isOnFlag(0x100000u)) {
                                if (pOm->mComponentMgr.mpRootComponent != nullptr) {
                                    cpComponent* t4 = pOm->mComponentMgr.mpRootComponent->find(cpOmFell::DTI, true, true);
                                    if (t4 != nullptr) {
                                        cpOmGather* pCp = static_cast<cpOmGather*>(t4);
                                        pCp->mGatherItem.cGatherItemList::setItemGetList(list);
                                    }
                                }
                            } else {
                                if (pOm->mOmComp.isOnFlag(0x200000u)) {
                                    if (pOm->mComponentMgr.mpRootComponent != nullptr) {
                                        cpComponent* t4 = pOm->mComponentMgr.mpRootComponent->find(cpOmOnDesk::DTI, true, true);
                                        if (t4 != nullptr) {
                                            cpOmGather* pCp = static_cast<cpOmGather*>(t4);
                                            pCp->mGatherItem.cGatherItemList::setItemGetList(list);
                                        }
                                    }
                                } else {
                                    if (pOm->mOmComp.isOnFlag(4u)) {
                                        if (pOm->mComponentMgr.mpRootComponent != nullptr) {
                                            cpComponent* t4 = pOm->mComponentMgr.mpRootComponent->find(cpOmTreasureBox::DTI, true, true);
                                            if (t4 != nullptr) {
                                                cpOmGather* pCp = static_cast<cpOmGather*>(t4);
                                                pCp->mGatherItem.cGatherItemList::setItemGetList(list);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    return;
                } else {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

void sSetManager::setGatherItemStatus(const u32 groupId, const u32 posId, u32 status) {
    cGroupParam* pGP = getGroupParam(mQOmLotMgr, groupId);
    if (pGP != nullptr) {
        cGroupParam::OmSetInfo* pInfo = pGP->getOmSetInfo(posId);
        if (pInfo != nullptr) {
            pInfo->mStatus = status;
        }
    }
}

void sSetManager::setDropItemSetList(CDataStageLayoutID SLID, const DropItemSetInfoVec& list) {
    u32 group = SLID.m_unGroupID;
    cGroupParam* pGP = getGroupParam(mEmLotMgr, group);
    if (pGP != nullptr) {
        pGP->setDropItemSetList(list);
    }
}

void sSetManager::popDropItemSetList(CDataStageLayoutID SLID, const u32 posId, const u8 mdlType, const f64 posX, const f32 posY, const f64 posZ) {
    u32 group = SLID.m_unGroupID;
    cGroupParam* pGP = getGroupParam(mEmLotMgr, group);
    if (pGP == nullptr) {
        return;
    }
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl == nullptr) {
        return;
    }
    MtVector3 realPos = sWorldOffset::getInstance()->getRealPos(pPl->getWorldPos());
    if (!pGP->isKillAreaInside(realPos)) {
        return;
    }
    MtVector3 pos(static_cast<f32>(posX), posY, static_cast<f32>(posZ));
    pGP->addDropItemSetInfo(posId, mdlType, pos, 0);
}

void sSetManager::setDropItemList(CDataStageLayoutID SLID, const u32 posId, const GatheringItemElementVec& list) {
    u32 group = SLID.m_unGroupID;
    u32 uniqueId = nLayout::createUniqueID(nLayout::U_ENEMY, group, posId, sGame::getInstance()->getStageNo());
    cGroupParam* pGP = getGroupParam(mEmLotMgr, group);
    if (pGP == nullptr) {
        return;
    }
    lock();
    cOmControl* pCtrl = nullptr;
    for (u32 i = 0; i < pGP->getDropItemNum(); i++) {
        cGroupParam::DropItemInfo* pDrop = static_cast<cGroupParam::DropItemInfo*>(pGP->mDropItemList[i]);
        if (pDrop != nullptr && pDrop->mDropId == uniqueId) {
            pCtrl = pDrop->mpOmControl;
            break;
        }
    }
    unlock();
    if (pCtrl == nullptr) {
        return;
    }
    uBaseModel* pMod = pCtrl->getUnit();
    if (pMod == nullptr) {
        return;
    }
    if (pMod->isKindOf(uOmModel::DTI)) {
        uOmModel* pOm = static_cast<uOmModel*>(pMod);
        if (pOm->mOmComp.isOnFlag(8)) {
            cpOmDropItem* pCp = pOm->getComponent<cpOmDropItem>();
            if (pCp != nullptr) {
                pCp->setItemGetList(list);
            }
        }
    }
}

void sSetManager::setDropItemStatus(const u32 groupId, const u32 posId, u32 status) {
    cGroupParam* pGP = getGroupParam(mEmLotMgr, groupId);
    if (pGP != nullptr) {
        cGroupParam::DropItemInfo* pInfo = pGP->getDropItemSetInfo(posId);
        if (pInfo != nullptr) {
            pInfo->mStatus = status;
        }
    }
}

void sSetManager::requestGatherAgain(CDataStageLayoutID SLID, const u32 posId) {
    u32 t0 = nLayout::createUniqueID(nLayout::U_OM, SLID.m_unGroupID, posId, sGame::getInstance()->getStageNo());
    cOmControl* t1 = sOmManager::getInstance()->getOmCtrl(t0);
    if (t1 != nullptr) {
        uBaseModel* pMod = t1->getUnit();
        if (pMod != nullptr) {
            const MtDTI& t3 = pMod->getDTI();
            MT_CTSTR v0_1 = uOmModel::DTI.mName;
            for (const MtDTI* v0_0 = &t3;;) {
                if (v0_1 == v0_0->mName) {
                    uOmModel* pOm = static_cast<uOmModel*>(pMod);
                    if (pOm->mOmComp.isOnFlag(0x380005u)) {
                        if (pOm->mComponentMgr.mpRootComponent != nullptr) {
                            cpComponent* t4 = pOm->mComponentMgr.mpRootComponent->find(cpOmGather::DTI, true, true);
                            if (t4 != nullptr) {
                                static_cast<cpOmGather*>(t4)->requestGatherAgain();
                            }
                        }
                    }
                    return;
                } else {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

void sSetManager::requestSubGroupSetList(u32 groupId, u32 subGroupId) {
    if (groupId > 511) {
        return;
    }
    if (subGroupId < 1 || subGroupId > 30) {
        return;
    }
    if (!mEmLotMgr.isUseGroupList()) {
        return;
    }
    for (u32 i = 0; i < mEmLotMgr.getLength(); i++) {
        cLayoutSetEnemy* pLot = mEmLotMgr.getLotFromIndex(i);
        if (pLot != nullptr && pLot->getGroup() == groupId) {
            u32 bit = 1u << subGroupId;
            pLot->setSubGroupBit(bit);
        }
    }
}

void sSetManager::appearEnemySubGroup(CDataStageLayoutID SLID, u32 subGroupId) {
    u32 stageNo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->convertIdToStageNo(SLID.m_unStageID);
    if (static_cast<s32>(stageNo) != sGame::getInstance()->mStageNo) {
        return;
    }
    if (subGroupId == 0) {
        return;
    }
    if (!mEmLotMgr.isUseGroupList()) {
        return;
    }
    u32 group = SLID.m_unGroupID;
    u32 bit = 0;
    for (u32 i = 0; i < mEmLotMgr.getLength(); i++) {
        cLayoutSetEnemy* pLot = mEmLotMgr.getLotFromIndex(i);
        if (pLot != nullptr) {
            if (pLot->getGroup() == group) {
                bit = 1u << (subGroupId - 1);
                pLot->setAppearBit(bit);
            }
        }
    }
}

void sSetManager::destroyEnemySetList(CDataStageLayoutID SLID) {
    u32 group = SLID.m_unGroupID;
    cGroupParam* pGP = getGroupParam(mEmLotMgr, group);
    if (pGP != nullptr) {
        pGP->destroyEnemySetList();
    }
}

void sSetManager::setGatherEnemyList(CDataStageLayoutID GatheringLayoutId, const u32 GatheringPosId, CDataStageLayoutID EnemyLayoutId, const u32 EnemyPosId) {
    u32 group = EnemyLayoutId.m_unGroupID;
    cGroupParam* pGP = getGroupParam(mEmLotMgr, group);
    if (pGP != nullptr) {
        pGP->setGatherEnemyList(EnemyPosId, GatheringLayoutId, GatheringPosId);
    }
}

u32 sSetManager::getPawnExpeditionBoxId(const u32 groupId, const u32 posId) {
    if (groupId != 77) {
        return 0x1869F;
    }
    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 1416)) == 0) {
        return 0x1869F;
    }
    unsigned int i1 = 0;
    do {
        cGroupParam* pPawnDropGrp = reinterpret_cast<cGroupParam*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 1432)) + (static_cast<long>(static_cast<int>(i1)) * 8)) + 0));
        if ((pPawnDropGrp->mDataCommon & 511u) == 77) {
            if (pPawnDropGrp != nullptr) {
                if (posId < mPawnExpeditionNoOfBoxes) {
                    return mPawnExpeditionUnitIdToBoxIdAry[posId];
                }
            }
            return 0x1869F;
        }
        i1 += 1u;
    } while (i1 < (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 1416)));
    return 0x1869F;
}

void sSetManager::createPawnExpeditionRewardDrop(const u32 pawnRewardBoxId, const u8 mdlType) {
    const s32 stageNo = sGame::getInstance()->getStageNo();
    if (stageNo != 30 && stageNo != 210) { return; }
    cGroupParam* pPawnDropGrp = getGroupParam(mGpLotMgr, PAWN_EXPEDITION_GEN_POINT_GROUP);
    if (pPawnDropGrp == nullptr) { return; }
    for (u32 boxIdx = 0; boxIdx < mPawnExpeditionNoOfBoxes; boxIdx++) {
        if (mPawnExpeditionUnitIdToBoxIdAry[boxIdx] == pawnRewardBoxId) { return; }
    }
    const u32 unitIdOfCreatedDrop = mPawnExpeditionNoOfBoxes;
    cLayoutSet* pPawnDropLot = mGpLotMgr.getLot(stageNo, PAWN_EXPEDITION_GEN_POINT_GROUP);
    if (pPawnDropLot == nullptr) { return; }
    rLayout* pPawnDropLayout = pPawnDropLot->mpRsrc;
    if (pPawnDropLayout == nullptr) { return; }
    if (pPawnDropLayout->getSetInfoNum() > PAWN_EXPEDITION_MAX_REWARDS) { return; }
    if (unitIdOfCreatedDrop >= pPawnDropLayout->getSetInfoNum()) { return; }
    rLayout::SetInfo* pSetInfo = pPawnDropLayout->getSetInfo(unitIdOfCreatedDrop);
    if (pSetInfo == nullptr) { return; }
    MtVector3 setPos = pSetInfo->getSetPos();
    createPawnExpeditionRewardDropOm(setPos, pawnRewardBoxId, unitIdOfCreatedDrop, mdlType);
}

cOmControl* sSetManager::createPawnExpeditionRewardDropOm(const MtVector3& pos, const u32 pawnRewardBoxId, const u32 unitIdOfCreatedDrop, const u8 mdlType) {
    mPawnExpeditionNoOfBoxes++;
    mPawnExpeditionUnitIdToBoxIdAry[unitIdOfCreatedDrop] = pawnRewardBoxId;
    
    cOmControl* pCtrl = nullptr;
    if (mdlType == 1) {
        pCtrl = sOmManager::getInstance()->createOmCtrl(601004, false, 0, -1);
        if (pCtrl == nullptr) {
            return nullptr;
        }
        pCtrl->mLot.mOmID = 601004;
        pCtrl->mLot.mScale = MtVector3(1.1f, 1.1f, 1.1f);
    } else if (mdlType == 0) {
        pCtrl = sOmManager::getInstance()->createOmCtrl(601003, false, 0, -1);
        if (pCtrl == nullptr) {
            return nullptr;
        }
        pCtrl->mLot.mOmID = 601003;
        pCtrl->mLot.mScale = MtVector3::One;
    } else {
        return nullptr;
    }
    
    MtVector3 dropPos;
    MtLineSegment sg;
    sCollision::TriangleInfo tri;
    sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, sCollision::TYPE_DEFAULT, sCollision::MODE_AUTO, true);
    
    sg.p0 = sWorldOffset::getInstance()->getOffsetPos(pos);
    sg.p1 = sg.p0;
    sg.p0.y += 100.0f;
    sg.p1.y += -5000.0f;
    param.setCollisionTarget(sCollision::HIT_TARGET_ID_MOVE, 0x20070000, 1, true);
    
    u32 hit = sCollision::getInstance()->findIntersection(sg, false, &tri, param);
    if (hit & (sCollision::HIT_GROUND | sCollision::HIT_SLOPE)) {
        dropPos = sWorldOffset::getInstance()->getRealPos(tri.hit_pos);
    }
    
    pCtrl->mLot.mPos = pos;
    pCtrl->mLot.mLayoutId = nLayout::stLayoutID(static_cast<u32>(sGame::getInstance()->getStageNo()), 77);
    pCtrl->mLot.mSetNo = getGroupUnitIdFromPawnExpeditionBoxId(pawnRewardBoxId);
    pCtrl->mLot.mUniqueId = nLayout::createUniqueID(nLayout::U_NONE, 77, pCtrl->mLot.mSetNo, sGame::getInstance()->getStageNo());
    
    if (pCtrl->mLot.mSetNo == 99999) {
        return nullptr;
    }
    
    pCtrl->initLot();
    mPawnExpeditionOmControlAry[unitIdOfCreatedDrop] = pCtrl;
    mIsPawnExpeditionOmSet = true;
    return pCtrl;
}

void sSetManager::clearPawnExpeditionAllRewardDropExcept(const u32 pawnRewardBoxId) {
    for (u32 i = 0; i < 10; i++) {
        if (mPawnExpeditionUnitIdToBoxIdAry[i] != pawnRewardBoxId) {
            mPawnExpeditionUnitIdToBoxIdAry[i] = 99999;
            sOmManager::getInstance()->releaseOmCtrl(mPawnExpeditionOmControlAry[i]);
            mPawnExpeditionOmControlAry[i] = nullptr;
        }
    }
    mPawnExpeditionNoOfBoxes = 1;
}

void sSetManager::setPawnExpeditionRewardDropItemList(const u32 pawnRewardBoxId, const GatheringItemElementVec& itemList) {
    unsigned int v0_0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 1416);
    if (v0_0 != 0) {
        unsigned long v0_1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 1432);
        unsigned int i0_2 = 0;
        unsigned int i2_1;
        unsigned int v3_5;
        for (;;) {
            cGroupParam* pPawnDropGrp = reinterpret_cast<cGroupParam*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_1 + (static_cast<long>(static_cast<int>(i0_2)) * 8)) + 0));
            if ((pPawnDropGrp->mDataCommon & 511u) != 77) {
                if ((i0_2 + 1u) < v0_0) {
                    i0_2 += 1u;
                } else {
                    return;
                }
            } else {
                if (pPawnDropGrp == nullptr) {
                    return;
                } else {
                    u32 v2_0 = mPawnExpeditionNoOfBoxes;
                    if (v2_0 == 0) {
                        v3_5 = 0x1869F;
                    } else {
                        i2_1 = 0;
                        for (;;) {
                            if (mPawnExpeditionUnitIdToBoxIdAry[i2_1] != pawnRewardBoxId) {
                                if ((i2_1 + 1u) < v2_0) {
                                    i2_1 = i2_1 + 1u;
                                } else {
                                    v3_5 = 0x1869F;
                                    goto loop_846d30_end;
                                }
                            } else {
                                v3_5 = i2_1;
                                goto loop_846d30_end;
                            }
                        }
                    }
                    break;
                }
            }
        }
        loop_846d30_end:;
        nLayout::createUniqueID(nLayout::U_NONE, 77u, v3_5, sGame::getInstance()->getStageNo());
        if (v3_5 < mPawnExpeditionNoOfBoxes) {
            if (mPawnExpeditionOmControlAry[v3_5] != nullptr) {
                uBaseModel* pMod = mPawnExpeditionOmControlAry[v3_5]->cOmControl::getUnit();
                if (pMod != nullptr) {
                    const MtDTI& t1 = pMod->getDTI();
                    MT_CTSTR v4_1 = uOmModel::DTI.mName;
                    for (const MtDTI* v4_0 = &t1;;) {
                        if (v4_1 == v4_0->mName) {
                            uOmModel* pOm = static_cast<uOmModel*>(pMod);
                            if (pOm->mComponentMgr.mpRootComponent != nullptr) {
                                cpComponent* t2 = pOm->mComponentMgr.mpRootComponent->find(cpOmPawnDrop::DTI, true, true);
                                if (t2 != nullptr) {
                                    cpOmPawnDrop* pCp = static_cast<cpOmPawnDrop*>(t2);
                                    pCp->mGatherItem.setItemGetList(itemList);
                                }
                            }
                            return;
                        } else {
                            if (v4_0->mpParent != nullptr) {
                                v4_0 = v4_0->mpParent;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
}

bool sSetManager::isPawnExpeditionOmSet() const {
    return mIsPawnExpeditionOmSet;
}

void sSetManager::initQuestList() {
    const u32 questNum = sQuestManagerExt::getInstance()->getQuestListSetNum();
    if (questNum != 0) {
        for (unsigned int i0_3 = 0;;) {
            u32 t0 = sQuestManagerExt::getInstance()->getQuestListSetQuestId(i0_3);
            if (t0 != nQuest::INVALID_QUEST_ID.nQuest::QUEST_ID::operator unsigned int()) {
                addQuestList(t0);
            }
            if (questNum != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void sSetManager::addQuestList(u32 questId) {
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isStage() || sGame::getInstance()->mStageNo < 0) {
        return;
    }
    lock();
    for (u32 i = 0; i < mQuestUnitMgr.length(); i++) {
        cQuestUnitManager* p = mQuestUnitMgr[i];
        if (p != nullptr && p->mQuestId == questId) {
            unlock();
            return;
        }
    }
    unlock();
    MT_CHAR path[1024];
    u32 mode = 129;
    snprintf(path, sizeof(path), "quest\\%08d\\q%08d_st%04d", questId, questId, sGame::getInstance()->getStageNo());
    rQuestList* pRes = static_cast<rQuestList*>(sArchiveManager::getInstance()->createRes(rQuestList::DTI, path, mode, false));
    if (pRes != nullptr) {
        cQuestUnitManager* p = new (16u) cQuestUnitManager();
        if (p != nullptr) {
            p->init(questId, sGame::getInstance()->getStageNo(), pRes);
            lock();
            mQuestUnitMgr.add(p);
            unlock();
        }
        pRes->release();
    }
}

void sSetManager::delQuestList(u32 questId) {
    lock();
    for (u32 i = 0; i < mQuestUnitMgr.length(); i++) {
        if (mQuestUnitMgr[i] == nullptr) {
            continue;
        }
        cQuestUnitManager* p = mQuestUnitMgr[i];
        if (p->mQuestId == questId && sGame::getInstance()->getStageNo() == p->mStageNo) {
            p->release();
            mQuestUnitMgr.erase(p);
            break;
        }
    }
    unlock();
}

const MtDTI& sSetManager::cOmGroupData::getDTI() const {
    return sSetManager::cOmGroupData::DTI;
}

const MtDTI& sSetManager::cUnitData::getDTI() const {
    return sSetManager::cUnitData::DTI;
}

const MtDTI& sSetManager::getDTI() const {
    return sSetManager::DTI;
}

const MtDTI& sSetManager::CreateContextParam::getDTI() const {
    return sSetManager::CreateContextParam::DTI;
}

const MtDTI& sSetManager::cEnemyDie::getDTI() const {
    return sSetManager::cEnemyDie::DTI;
}

inline sSetManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSetManager::MyDTI sSetManager::DTI("sSetManager", &::cSystem::DTI, 10392ul, 0u, 0u);

inline sSetManager::cOmGroupData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSetManager::cOmGroupData::MyDTI sSetManager::cOmGroupData::DTI("sSetManager::cOmGroupData", &::MtObject::DTI, 16ul, 0u, 0u);

inline sSetManager::cEnemyDie::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSetManager::cEnemyDie::MyDTI sSetManager::cEnemyDie::DTI("sSetManager::cEnemyDie", &::MtObject::DTI, 48ul, 0u, 0u);

inline sSetManager::cUnitData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSetManager::cUnitData::MyDTI sSetManager::cUnitData::DTI("sSetManager::cUnitData", &::MtObject::DTI, 40ul, 0u, 0u);

inline sSetManager::CreateContextParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSetManager::CreateContextParam::MyDTI sSetManager::CreateContextParam::DTI("sSetManager::CreateContextParam", &::MtObject::DTI, 24ul, 0u, 0u);

template MtTypedArray<cQuestUnitManager>::~MtTypedArray();

template MtTypedArray<sSetManager::CreateContextParam>::~MtTypedArray();

template MtTypedArray<sSetManager::cEnemyDie>::~MtTypedArray();

template MtTypedArray<rLayoutGroupParamList>::~MtTypedArray();

template MtTypedArray<cLayoutSet>::~MtTypedArray();

template const MtDTI& sSetManager::cLotMgr<cLayoutSetGeneralPoint>::getDTI() const;

template const MtDTI& sSetManager::cLotMgr<cLayoutSetOm>::getDTI() const;

template const MtDTI& sSetManager::cLotMgr<cLayoutSetNpc>::getDTI() const;

template const MtDTI& sSetManager::cLotMgr<cLayoutSetEnemy>::getDTI() const;

template <typename Type>
void sSetManager::cLotMgr<Type>::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mArray", static_cast<MtObject*>(&this->mArray), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mprGroupParamList", reinterpret_cast<MtObject* *>(&this->mprGroupParamList), 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mGroupList", static_cast<MtObject*>(&this->mGroupList), 0u, 0u);
}

template void sSetManager::cLotMgr<cLayoutSetGeneralPoint>::createProperty(MtPropertyList&);

template void sSetManager::cLotMgr<cLayoutSetOm>::createProperty(MtPropertyList&);

template void sSetManager::cLotMgr<cLayoutSetNpc>::createProperty(MtPropertyList&);

template void sSetManager::cLotMgr<cLayoutSetEnemy>::createProperty(MtPropertyList&);

template sSetManager::cLotMgr<cLayoutSetGeneralPoint>::~cLotMgr();

template sSetManager::cLotMgr<cLayoutSetOm>::~cLotMgr();

template sSetManager::cLotMgr<cLayoutSetNpc>::~cLotMgr();

template sSetManager::cLotMgr<cLayoutSetEnemy>::~cLotMgr();

template void sSetManager::cLotMgr<cLayoutSetEnemy>::erasePartsLot(const nLayout::stSplitID&);

template void sSetManager::cLotMgr<cLayoutSetNpc>::erasePartsLot(const nLayout::stSplitID&);

template void sSetManager::cLotMgr<cLayoutSetOm>::erasePartsLot(const nLayout::stSplitID&);

template void sSetManager::cLotMgr<cLayoutSetGeneralPoint>::erasePartsLot(const nLayout::stSplitID&);

template <typename Type>
void sSetManager::cLotMgr<Type>::execSimultaneousUpdate(uintptr id, uintptr data_address) {
    volatile DataPackSimultaneous* pdata = reinterpret_cast<volatile DataPackSimultaneous*>(data_address);
    auto& typeArray = *pdata->mpArray;
    // workaround
    s32 Arbitrator = ::sceAtomicIncrement32(&pdata->Arbitrator);
    if (Arbitrator == 0) {
        u32 i = 0;
        while (i < mArray.length()) {
            Type* pLot = static_cast<Type*>(mArray[i]);
            if (!pLot->isValid()) {
                pLot->kill();
                mArray.erase(i);
                continue;
            }
            typeArray[i] = pLot;
            ::sceAtomicIncrement32(&pdata->interlock);
            i++;
        }
        pdata->Mediation = true;
    }
    s32 idx = ::sceAtomicIncrement32(&pdata->synchronize);
    while (!pdata->Mediation || pdata->interlock > idx) {
        if (pdata->interlock > idx) {
            typeArray[idx]->update();
            idx = ::sceAtomicIncrement32(&pdata->synchronize);
        }
    }
}

template void sSetManager::cLotMgr<cLayoutSetGeneralPoint>::execSimultaneousUpdate(long unsigned int, long unsigned int);

template void sSetManager::cLotMgr<cLayoutSetOm>::execSimultaneousUpdate(long unsigned int, long unsigned int);

template void sSetManager::cLotMgr<cLayoutSetNpc>::execSimultaneousUpdate(long unsigned int, long unsigned int);

template void sSetManager::cLotMgr<cLayoutSetEnemy>::execSimultaneousUpdate(long unsigned int, long unsigned int);

template <typename Type>
void sSetManager::cLotMgr<Type>::kill() {
    for (u32 i = 0; i < mArray.length(); i++) {
        mArray[i]->kill();
    }
    mArray.deleteAll(true);
    for (u32 i = 0; i < mGroupList.length(); i++) {
        cGroupParam* pParam = mGroupList[i];
        if (pParam != nullptr) {
            pParam->clearWork();
        }
    }
    if (mprGroupParamList != nullptr) {
        mprGroupParamList->release();
        mprGroupParamList = nullptr;
    }
    mGroupList.clear(true);
    mIsSetupGroup = false;
    for (u32 i = 0; i < mGroupParamArray.length(); i++) {
        if (mGroupParamArray[i] != nullptr) {
            mGroupParamArray[i]->release();
            mGroupParamArray[i] = nullptr;
        }
    }
    mGroupParamArray.deleteAll(true);
}

template void sSetManager::cLotMgr<cLayoutSetEnemy>::kill();

template void sSetManager::cLotMgr<cLayoutSetNpc>::kill();

template void sSetManager::cLotMgr<cLayoutSetOm>::kill();

template void sSetManager::cLotMgr<cLayoutSetGeneralPoint>::kill();

template <typename Type>
void sSetManager::cLotMgr<Type>::setupGroupParam(s32 stageNo, rLayout::TYPE lotType) {
    u32 mode = 129;
    clearGroupList();
    bool load_flag = !(static_cast<sAreaExt*>(sArea::getInstance())->isStage() && static_cast<aStage*>(sArea::getInstance()->getArea(2))->isRandStage());
    if (load_flag) {
        if (mprGroupParamList != nullptr) {
            mprGroupParamList->release();
            mprGroupParamList = nullptr;
        }
        const MtString pathString = nStageSetUtility::getResPath_LayoutGroupParamList(stageNo, lotType, nStageSetUtility::PATH_FOR_RESOURCE_CREATE);
        MT_CTSTR path = pathString.ptr();
        mprGroupParamList = static_cast<rLayoutGroupParamList*>(sArchiveManager::getInstance()->createRes(rLayoutGroupParamList::DTI, path, mode, false));
        addGroupList(mprGroupParamList, lotType);
    }
    mIsSetupGroup = true;
}

template void sSetManager::cLotMgr<cLayoutSetEnemy>::setupGroupParam(int, rLayout::TYPE);

template void sSetManager::cLotMgr<cLayoutSetNpc>::setupGroupParam(int, rLayout::TYPE);

template void sSetManager::cLotMgr<cLayoutSetGeneralPoint>::setupGroupParam(int, rLayout::TYPE);

template void sSetManager::cLotMgr<cLayoutSetOm>::setupGroupParam(int, rLayout::TYPE);

template <typename Type>
void sSetManager::cLotMgr<Type>::update(bool load_flag) {
    if (mArray.length() != 0) {
        DataPackSimultaneous data;
        DataPackSimultaneous* pdata = &data;
        const size_t data_size = 24;
        memset(pdata, 0, data_size);
        const u32 array_length = mArray.length() + sMain::getInstance()->getJobThreadNum();
        const size_t size = 8;
        localArray<cLot*, 2048, 16384> typeArray(_localArrayContainer(alloca(size * array_length), size * array_length));
        typeArray.fill(0);
        pdata->mpArray = &typeArray;
        for (u32 i = 0; i < sMain::getInstance()->getJobThreadNum(); i++) {
            sMain::getInstance()->addJob(this, static_cast<MT_MFUNC64X2>(&cLotMgr::execSimultaneousUpdate), reinterpret_cast<uintptr>(pdata));
        }
        sMain::getInstance()->executeJob(sMain::JOB_DYNAMICIDPTR);
    }
    if (load_flag) {
        if (sPlayerManager::getInstance() != nullptr && sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
            MtVector3 pos = sWorldOffset::getInstance()->getRealPos(sPlayerManager::getInstance()->getMyPlayer()->getWorldPos());
            for (u32 i = 0; i < mGroupList.length(); i++) {
                cGroupParam* pParam = mGroupList[i];
                if (pParam != nullptr) {
                    const bool inLoadArea = pParam->isLoadAreaInside(pos);
                    const u32 groupNo = pParam->getGroup();
                    if (!pParam->getIsLoadLotRes() && inLoadArea) {
                        const cLayoutSet* createdLot = sSetManager::getInstance()->createLotSub(rLayout::TYPE_ENEMY, 0, 0, pParam, false, false);
                        if (createdLot != nullptr && createdLot->getResource() != nullptr) {
                            pParam->setIsLoadLotRes(true);
                            if (!pParam->isRequestList()) {
                                CDataStageLayoutID SLID = nLayout::createStageLayoutId(sGame::getInstance()->getStageNo(), pParam->getLayer(), groupNo);
                                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getEnemySetList(SLID, 0)) {
                                    pParam->setRequestList(true);
                                }
                            }
                        }
                    } else if (pParam->getIsLoadLotRes() && !inLoadArea) {
                        pParam->setIsLoadLotRes(false);
                        nLayout::stLayoutID layoutID(sGame::getInstance()->getStageNo(), groupNo);
                        eraseLot(layoutID);
                    }
                }
            }
        }
    }
}

template void sSetManager::cLotMgr<cLayoutSetEnemy>::update(bool);

template void sSetManager::cLotMgr<cLayoutSetNpc>::update(bool);

template void sSetManager::cLotMgr<cLayoutSetOm>::update(bool);

template void sSetManager::cLotMgr<cLayoutSetGeneralPoint>::update(bool);

template <typename Type>
void sSetManager::cLotMgr<Type>::updatePtr() {
    u32 i = 0;
    while (i < mArray.length()) {
        Type* pLot = static_cast<Type*>(mArray[i]);
        if (!pLot->isValid()) {
            pLot->kill();
            mArray.erase(i);
            continue;
        }
        pLot->updateUnitPtrArray(false);
        i++;
    }
}

template void sSetManager::cLotMgr<cLayoutSetEnemy>::updatePtr();

template void sSetManager::cLotMgr<cLayoutSetOm>::updatePtr();

template void sSetManager::cLotMgr<cLayoutSetNpc>::updatePtr();

template void sSetManager::cLotMgr<cLayoutSetGeneralPoint>::updatePtr();

template <typename Type>
MtObject* sSetManager::cLotMgr<Type>::MyDTI::newInstance() const {
    return new (16u) cLotMgr;
}

template MtObject* sSetManager::cLotMgr<cLayoutSetEnemy>::MyDTI::newInstance() const;

template MtObject* sSetManager::cLotMgr<cLayoutSetNpc>::MyDTI::newInstance() const;

template MtObject* sSetManager::cLotMgr<cLayoutSetOm>::MyDTI::newInstance() const;

template MtObject* sSetManager::cLotMgr<cLayoutSetGeneralPoint>::MyDTI::newInstance() const;

template <typename Mgr>
void sSetManager::execParallelAreaHitSet(uintptr info) {
    DataPackageObject<Mgr>* info_address;
    info_address = reinterpret_cast<DataPackageObject<Mgr>*>(info);
    Mgr* mgr = info_address->mgr;
    s32* interlock_address = &info_address->interlock;
    cGroupParam* pGP;
    for (;;) {
        // workaround
        s32 idx = ::sceAtomicDecrement32(interlock_address) - 1;
        if (idx < 0) {
            break;
        }
        cLayoutSet* pLot = mgr->getLotFromIndex(idx);
        pGP = getGroupParam(*mgr, pLot->getGroup());
        if (pGP != nullptr) {
            if (pGP->isSetAreaHit()) {
                pLot->setAreaHitBit(pGP->getDetectedAreaHit());
            }
        }
    }
}

template void sSetManager::execParallelAreaHitSet<sSetManager::cLotMgr<cLayoutSetGeneralPoint> >(long unsigned int);

template void sSetManager::execParallelAreaHitSet<sSetManager::cLotMgr<cLayoutSetOm> >(long unsigned int);

template void sSetManager::execParallelAreaHitSet<sSetManager::cLotMgr<cLayoutSetNpc> >(long unsigned int);

template void sSetManager::execParallelAreaHitSet<sSetManager::cLotMgr<cLayoutSetEnemy> >(long unsigned int);

