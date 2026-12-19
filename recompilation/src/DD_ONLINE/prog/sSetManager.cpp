// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
#include "ctl_localArray.h"
#include "nDDOUtility.h"
#include "nLayout.h"
#include "nQuest.h"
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

const MtDTI& sSetManager::getDTI() const {
    return sSetManager::DTI;
}

void* sSetManager::operator new(size_t sz, u32 align) {
    return sSetManager::getAllocator()->memAlloc(sz, align, sSetManager::DTI.getID());
}

__attribute__((noinline)) sSetManager::~sSetManager() {
    DDON_STUB("sSetManager::~sSetManager")
    /* stub */
}

void sSetManager::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mIsSetup", &mIsSetup, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "分割無効ユニットはSBC無くてもセットか", &mIsSetPersistentEvenIfNoSbc, 0u, 0u);
}

MtUI* sSetManager::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

__attribute__((weak)) void sSetManager::init() {
}

__attribute__((weak)) void sSetManager::setup() {
}

__attribute__((weak)) void sSetManager::move() {
    DDON_STUB("sSetManager::move")
    /* stub */
}

__attribute__((weak)) void sSetManager::clear() {
    DDON_STUB("sSetManager::clear")
    /* stub */
}

__attribute__((weak)) void sSetManager::reset() {
    DDON_STUB("sSetManager::reset")
    /* stub */
}

__attribute__((weak)) void sSetManager::final() {
    DDON_STUB("sSetManager::final")
    /* stub */
}

bool sSetManager::setKilledMgrData(sSetManager::ManageDataArrayCur& ar, const nLayout::stLayoutID& layoutID, s32 setNo, cGroupParam* pGp) {
    // Approximate from the ELF
    if (mIsSetup) {
        if (setNo > -1) {
            if (pGp != nullptr) {
                const u32 t0 = layoutID.mLayoutID;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
                if ((ar.elems[(t0 <= 0x7FFFFu) ? (t0 >> 10) : 0u].mGroupData & 511u) == 511) {
                    u32 stageSeq = static_cast<sAreaExt*>(sArea::getInstance())->convertStageIndex(static_cast<s32>(layoutID.mLayoutID & 1023u));
                    u32 t1 = ar.elems[(t0 <= 0x7FFFFu) ? (t0 >> 10) : 0u].mGroupData;
                    ar.elems[(t0 <= 0x7FFFFu) ? (t0 >> 10) : 0u].mGroupData = (t1 & 0xFFFFFE00u) | (stageSeq & 511u);
                    ar.elems[(t0 <= 0x7FFFFu) ? (t0 >> 10) : 0u].mGroupData = (((t1 & 0xFFFFFE00u) | (stageSeq & 511u)) & 0xFFFC01FFu) | ((layoutID.mLayoutID >> 1) & 0x3FE00u);
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                    return true;
                } else {
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                    return true;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

__attribute__((weak)) const sSetManager::cEnemyDie* sSetManager::addEnemyDie(const nLayout::stLayoutID& layoutID, s32 setNo, u32 enemyId, MtVector3& pos) {
    DDON_STUB("sSetManager::addEnemyDie")
    return nullptr;
}

__attribute__((weak)) void sSetManager::createSet(s32 stageNo) {
    DDON_STUB("sSetManager::createSet")
    /* stub */
}

__attribute__((weak)) void sSetManager::createSetScr(s32 stageNo) {
    DDON_STUB("sSetManager::createSetScr")
    /* stub */
}

__attribute__((weak)) cLayoutSet* sSetManager::createLotSub(rLayout::TYPE lotType, u32 x, u32 z, cGroupParam* pGP, bool isForceBlockLoad, bool isNoSetUnit) {
    DDON_STUB("sSetManager::createLotSub")
    return nullptr;
}

__attribute__((weak)) void sSetManager::createLotPartsSub(rLayout::TYPE lotType, u32 pd, u32 gr_ofs, u32 area, u32 z, cGroupParam* pGP, bool isForceBlockLoad, bool isNoSetUnit) {
    DDON_STUB("sSetManager::createLotPartsSub")
    /* stub */
}

__attribute__((weak)) void sSetManager::createSplitUnitSet(rLayout::TYPE lotType, u32 x, u32 z, bool isForceBlockLoad) {
    DDON_STUB("sSetManager::createSplitUnitSet")
    /* stub */
}

__attribute__((weak)) void sSetManager::releaseSplitUnitSet(rLayout::TYPE lotType, u32 x, u32 z) {
    DDON_STUB("sSetManager::releaseSplitUnitSet")
    /* stub */
}

__attribute__((weak)) void sSetManager::createSplitPartsSet(rLayout::TYPE lotType, u32 pd, u32 gr_ofs, u32 area, u32 z, bool isForceBlockLoad) {
    DDON_STUB("sSetManager::createSplitPartsSet")
    /* stub */
}

__attribute__((weak)) void sSetManager::releaseSplitPartsSet(rLayout::TYPE lotType, u32 z) {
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

bool sSetManager::isKilledEnemy(u32 group, u32 id) const {
    u32 t0 = nLayout::createUniqueID(nLayout::U_ENEMY, group, id, 0u, sGame::getInstance()->getStageNo());
    return sContextManager::getInstance()->isDeadEnemy(t0);
}

bool sSetManager::isKilledEnemyGroup(u32 group) {
    // Approximate from the ELF
    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 936)) != 0) {
        unsigned int i0 = 0;
        do {
            if (((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 952)) + (static_cast<long>(static_cast<int>(i0)) * 8)) + 0)) + 44)) & 511u) == group) {
                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 952)) + (static_cast<long>(static_cast<int>(i0)) * 8)) + 0)) != 0) {
                    if ((mEmGroupDataCur.elems[(group <= 511u) ? group : 0u].mGroupData & 511u) != 511) {
                        return (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 952)) + (static_cast<long>(static_cast<int>(i0)) * 8)) + 0)) + 788)) != 0;
                    }
                }
                return false;
            }
            i0 += 1u;
        } while (i0 < (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 936)));
    }
    return false;
}

__attribute__((weak)) void sSetManager::notifyEmKilled(nLayout::stLayoutID layoutID, s32 setNo, uControl* pObj, u32 enemyId) {
    DDON_STUB("sSetManager::notifyEmKilled")
    /* stub */
}

__attribute__((weak)) void sSetManager::notifyEmKilledRcv(nLayout::stLayoutID layoutID, s32 setNo, u32 enemyId) {
    DDON_STUB("sSetManager::notifyEmKilledRcv")
    /* stub */
}

__attribute__((weak)) void sSetManager::checkDropItemPos(uControlEnemy* pCtrl, MtVector3& em_pos) const {
    DDON_STUB("sSetManager::checkDropItemPos")
    /* stub */
}

__attribute__((weak)) sSetManager::REG_RESULT sSetManager::registerEmData(const nLayout::stLayoutID& layoutID, const nLayout::stSplitID& splitID, u32 id, sSetManager::stEmRegisterData omRegister, u32 prio, u32& unitID, const MtVector3& pos, const cGroupParam* pGroupParam) {
    DDON_STUB("sSetManager::registerEmData")
    return {};
}

__attribute__((weak)) bool sSetManager::isEnemyKillAreaInside(u32 group) {
    DDON_STUB("sSetManager::isEnemyKillAreaInside")
    return {};
}

__attribute__((weak)) bool sSetManager::isEnemyLifeAreaInside(u32 group) {
    DDON_STUB("sSetManager::isEnemyLifeAreaInside")
    return {};
}

__attribute__((weak)) void sSetManager::moveEnemy() {
    DDON_STUB("sSetManager::moveEnemy")
    /* stub */
}

__attribute__((weak)) void sSetManager::execParallelUpdateGroupEm_AH(uintptr interlock) {
    DDON_STUB("sSetManager::execParallelUpdateGroupEm_AH")
    /* stub */
}

__attribute__((weak)) void sSetManager::execParallelUpdateGroupOm_AH(uintptr interlock) {
    DDON_STUB("sSetManager::execParallelUpdateGroupOm_AH")
    /* stub */
}

__attribute__((weak)) void sSetManager::execParallelUpdateGroupScr_AH(uintptr interlock) {
    DDON_STUB("sSetManager::execParallelUpdateGroupScr_AH")
    /* stub */
}

__attribute__((weak)) void sSetManager::execParallelUpdateGroupNpc_AH(uintptr interlock) {
    DDON_STUB("sSetManager::execParallelUpdateGroupNpc_AH")
    /* stub */
}

__attribute__((weak)) void sSetManager::execParallelUpdateGroupEm(uintptr interlock) {
    DDON_STUB("sSetManager::execParallelUpdateGroupEm")
    /* stub */
}

__attribute__((weak)) void sSetManager::execParallelUpdateGroupOm(uintptr interlock) {
    DDON_STUB("sSetManager::execParallelUpdateGroupOm")
    /* stub */
}

__attribute__((weak)) void sSetManager::execParallelUpdateGroupScr(uintptr interlock) {
    DDON_STUB("sSetManager::execParallelUpdateGroupScr")
    /* stub */
}

__attribute__((weak)) void sSetManager::execParallelUpdateGroupNpc(uintptr interlock) {
    DDON_STUB("sSetManager::execParallelUpdateGroupNpc")
    /* stub */
}

__attribute__((weak)) void sSetManager::updateGroupPrio(rLayout::TYPE lotType) {
    DDON_STUB("sSetManager::updateGroupPrio")
    /* stub */
}

__attribute__((weak)) void sSetManager::addPartsGroup(cGroupParam* pParam, rLayout::TYPE lotType) {
    DDON_STUB("sSetManager::addPartsGroup")
    /* stub */
}

uControl* sSetManager::createControlInstance(u32 ctrlType, u32 uid, u32 unit_id) {
    return sControlManager::getInstance()->createControl(static_cast<unsigned char>(ctrlType), 0u, uid, unit_id, static_cast<cContextInstance*>(nullptr));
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

__attribute__((weak)) uBaseModel* sSetManager::getLayoutUnit(u32 uid) {
    DDON_STUB("sSetManager::getLayoutUnit")
    return nullptr;
}

__attribute__((weak)) void sSetManager::loadCmnResource() {
    DDON_STUB("sSetManager::loadCmnResource")
    /* stub */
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

__attribute__((weak)) bool sSetManager::getNamedMessage(u32 namedId, u32& mesType, u32& mesId) {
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

__attribute__((weak)) u32 sSetManager::getEncountAreaNo(const MtVector3& pos, s32* buff, u32 buff_size) {
    DDON_STUB("sSetManager::getEncountAreaNo")
    return {};
}

__attribute__((weak)) uDDOModel* sSetManager::createUnit(u32 ctrlType, u32 uid, u32 unit_id) {
    DDON_STUB("sSetManager::createUnit")
    return nullptr;
}

void sSetManager::sendThrowMaster(u32 uniqueId, s32 index) {
    // Approximate from the ELF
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

__attribute__((weak)) void sSetManager::setReleaseMaster(u32 uniqueId) {
}

__attribute__((weak)) void sSetManager::addRequestCreateContextInfo(u32 Id, u32 UniqueId, s32 EncountArea) {
    CreateContextParam* pParam = new (16u) CreateContextParam;
    pParam->Id = Id;
    pParam->UniqueId = UniqueId;
    pParam->StageNo = sGame::getInstance()->getStageNo();
    pParam->EncountArea = EncountArea;
    mRequestCreateContextInfo.add(pParam);
}

void sSetManager::sendRequestCreateContext() {
    // Approximate from the ELF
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

__attribute__((weak)) void sSetManager::setEnemySetList(CDataStageLayoutID SLID, const u32 subGroupId, const u32 seed, const u32 questId, const LayoutEnemyDataVec& list) {
    DDON_STUB("sSetManager::setEnemySetList")
    /* stub */
}

__attribute__((weak)) void sSetManager::resetEnemySetList(CDataStageLayoutID SLID) {
    DDON_STUB("sSetManager::resetEnemySetList")
    /* stub */
}

__attribute__((weak)) void sSetManager::repopEnemySet(CDataStageLayoutID SLID, const CLayoutEnemyData data, u32 wait_sec) {
    DDON_STUB("sSetManager::repopEnemySet")
    /* stub */
}

__attribute__((weak)) void sSetManager::setOmSetList(CDataStageLayoutID SLID, const LayoutItemDataVec& list) {
    DDON_STUB("sSetManager::setOmSetList")
    /* stub */
}

void sSetManager::setIsDieStageBossFlag(CDataStageLayoutID SLID) {
    // Approximate from the ELF
    unsigned int v0_5 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 936);
    if (v0_5 != 0) {
        u32 group = SLID.m_unGroupID;
        unsigned long v0_2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 952);
        for (unsigned int i0_3 = 0;;) {
            if (((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_2 + (static_cast<long>(static_cast<int>(i0_3)) * 8)) + 0)) + 44)) & 511u) != group) {
                if ((i0_3 + 1u) < v0_5) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            } else {
                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_2 + (static_cast<long>(static_cast<int>(i0_3)) * 8)) + 0)) != 0) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_2 + (static_cast<long>(static_cast<int>(i0_3)) * 8)) + 0)) + 300) = 1;
                }
                return;
            }
        }
    }
}

__attribute__((weak)) void sSetManager::setGatheringItemList(CDataStageLayoutID SLID, const u32 posId, const GatheringItemElementVec& list, bool isUseItemBreak) {
    DDON_STUB("sSetManager::setGatheringItemList")
    /* stub */
}

__attribute__((weak)) void sSetManager::setGatherItemStatus(const u32 groupId, const u32 posId, u32 status) {
    DDON_STUB("sSetManager::setGatherItemStatus")
    /* stub */
}

__attribute__((weak)) void sSetManager::setDropItemSetList(CDataStageLayoutID SLID, const DropItemSetInfoVec& list) {
    DDON_STUB("sSetManager::setDropItemSetList")
    /* stub */
}

__attribute__((weak)) void sSetManager::popDropItemSetList(CDataStageLayoutID SLID, const u32 posId, const u8 mdlType, const f64 posX, const f32 posY, const f64 posZ) {
    DDON_STUB("sSetManager::popDropItemSetList")
    /* stub */
}

__attribute__((weak)) void sSetManager::setDropItemList(CDataStageLayoutID SLID, const u32 posId, const GatheringItemElementVec& list) {
    DDON_STUB("sSetManager::setDropItemList")
    /* stub */
}

__attribute__((weak)) void sSetManager::setDropItemStatus(const u32 groupId, const u32 posId, u32 status) {
    DDON_STUB("sSetManager::setDropItemStatus")
    /* stub */
}

__attribute__((weak)) void sSetManager::requestGatherAgain(CDataStageLayoutID SLID, const u32 posId) {
    DDON_STUB("sSetManager::requestGatherAgain")
    /* stub */
}

void sSetManager::requestSubGroupSetList(u32 groupId, u32 subGroupId) {
    // Approximate from the ELF
    if (groupId <= 511u) {
        if ((subGroupId - 1u) <= 29u) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 936)) != 0) {
                unsigned int v0_4 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 896);
                if (v0_4 != 0) {
                    unsigned long v0_1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 912);
                    for (unsigned int i0_2 = 0;;) {
                        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_1 + (static_cast<long>(static_cast<int>(i0_2)) * 8)) + 0)) != 0) {
                            if (((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_1 + (static_cast<long>(static_cast<int>(i0_2)) * 8)) + 0)) + 96)) >> 10) == groupId) {
                                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_1 + (static_cast<long>(static_cast<int>(i0_2)) * 8)) + 0)) + 124) = static_cast<unsigned int>(static_cast<unsigned long>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_1 + (static_cast<long>(static_cast<int>(i0_2)) * 8)) + 0)) + 124)) | (1ul << static_cast<unsigned long>(static_cast<unsigned char>(subGroupId) & 31)));
                            }
                        }
                        if ((i0_2 + 1u) < v0_4) {
                            i0_2 += 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
}

void sSetManager::appearEnemySubGroup(CDataStageLayoutID SLID, u32 subGroupId) {
    // Approximate from the ELF
    u32 t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->convertIdToStageNo(SLID.m_unStageID);
    if (sGame::getInstance()->mStageNo == static_cast<int>(t0)) {
        if (subGroupId != 0) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 936)) != 0) {
                unsigned int v0_0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 896);
                if (v0_0 != 0) {
                    u32 group = SLID.m_unGroupID;
                    unsigned long v0_1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 912);
                    for (unsigned int i0_5 = 0;;) {
                        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_1 + (static_cast<long>(static_cast<int>(i0_5)) * 8)) + 0)) != 0) {
                            if (((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_1 + (static_cast<long>(static_cast<int>(i0_5)) * 8)) + 0)) + 96)) >> 10) == group) {
                                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_1 + (static_cast<long>(static_cast<int>(i0_5)) * 8)) + 0)) + 128) = static_cast<unsigned int>(static_cast<unsigned long>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_1 + (static_cast<long>(static_cast<int>(i0_5)) * 8)) + 0)) + 128)) | (1ul << static_cast<unsigned long>(static_cast<unsigned char>(subGroupId + 255u) & 31)));
                            }
                        }
                        if ((i0_5 + 1u) < v0_0) {
                            i0_5 += 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void sSetManager::destroyEnemySetList(CDataStageLayoutID SLID) {
    DDON_STUB("sSetManager::destroyEnemySetList")
    /* stub */
}

__attribute__((weak)) void sSetManager::setGatherEnemyList(CDataStageLayoutID GatheringLayoutId, const u32 GatheringPosId, CDataStageLayoutID EnemyLayoutId, const u32 EnemyPosId) {
    DDON_STUB("sSetManager::setGatherEnemyList")
    /* stub */
}

void sSetManager::initQuestList() {
    // Approximate from the ELF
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

void sSetManager::clearQuestList() {
    // Approximate from the ELF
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

__attribute__((weak)) void sSetManager::addQuestList(u32 questId) {
    DDON_STUB("sSetManager::addQuestList")
    /* stub */
}

void sSetManager::delQuestList(u32 questId) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    u32 v1_0 = mQuestUnitMgr.mLength;
    if (v1_0 != 0) {
        MtObject* * v1_1 = mQuestUnitMgr.getBuffer();
        sGame* v1_2 = sGame::getInstance();
        unsigned int i1_4 = 0;
        unsigned int i3_10;
        u32 v6_0;
        unsigned int v6_10;
        unsigned int v7_1;
        u32 v7_2;
        unsigned int v7_11;
        for (;;) {
            MtObject* v2_3 = v1_1[static_cast<int>(i1_4)];
            if (v2_3 != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v2_3) + 8)) == questId) {
                    if (v1_2->getStageNo() == static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v2_3) + 12))) {
                        static_cast<cQuestUnitManager*>(v2_3)->release();
                        u32 v2_0 = mQuestUnitMgr.mLength;
                        if (v2_0 != 0) {
                            MtObject* * v3_1 = mQuestUnitMgr.mpArray;
                            i3_10 = 0;
                            for (;;) {
                                if (v2_3 == v3_1[i3_10]) {
                                    if (!mQuestUnitMgr.mAutoDelete) {
                                        v6_0 = v2_0;
                                    } else {
                                        delete v2_3;
                                        v6_0 = mQuestUnitMgr.mLength;
                                    }
                                    v6_10 = i3_10 + 1u;
                                    if (v6_10 < v6_0) {
                                        v7_1 = v6_10;
                                        v7_2 = v6_0;
                                        v7_11 = i3_10;
                                        for (;;) {
                                            mQuestUnitMgr.mpArray[v7_11] = mQuestUnitMgr.mpArray[v7_1];
                                            if (v7_2 != (v7_1 + 1u)) {
                                                v7_11 = v7_1;
                                                v7_1 = v7_1 + 1u;
                                            } else {
                                                break;
                                            }
                                        }
                                    }
                                    mQuestUnitMgr.mLength = v6_0 - 1u;
                                    break;
                                } else {
                                    if ((i3_10 + 1u) < v2_0) {
                                        i3_10 = i3_10 + 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                        break;
                    }
                }
            }
            if ((i1_4 + 1u) < v1_0) {
                i1_4 += 1u;
            } else {
                break;
            }
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
        return;
    }
    abort();
}

__attribute__((weak)) u32 sSetManager::getPawnExpeditionBoxId(const u32 groupId, const u32 posId) {
    DDON_STUB("sSetManager::getPawnExpeditionBoxId")
    return {};
}

__attribute__((weak)) void sSetManager::createPawnExpeditionRewardDrop(const u32 pawnRewardBoxId, const u8 mdlType) {
    DDON_STUB("sSetManager::createPawnExpeditionRewardDrop")
    /* stub */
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

__attribute__((weak)) void sSetManager::clearPawnExpeditionAllRewardDropExcept(const u32 pawnRewardBoxId) {
    DDON_STUB("sSetManager::clearPawnExpeditionAllRewardDropExcept")
    /* stub */
}

__attribute__((weak)) void sSetManager::setPawnExpeditionRewardDropItemList(const u32 pawnRewardBoxId, const GatheringItemElementVec& itemList) {
    DDON_STUB("sSetManager::setPawnExpeditionRewardDropItemList")
    /* stub */
}

bool sSetManager::isPawnExpeditionOmSet() const {
    return mIsPawnExpeditionOmSet;
}

__attribute__((weak)) cOmControl* sSetManager::createPawnExpeditionRewardDropOm(const MtVector3& pos, const u32 pawnRewardBoxId, const u32 unitIdOfCreatedDrop, const u8 mdlType) {
    DDON_STUB("sSetManager::createPawnExpeditionRewardDropOm")
    return nullptr;
}

inline sSetManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSetManager::MyDTI sSetManager::DTI("sSetManager", &::cSystem::DTI, 10392ul, 0u, 0u);

sSetManager* sSetManager::mpInstance;

MtObject* sSetManager::MyDTI::newInstance() const {
    return new (16u) sSetManager;
}

const MtDTI& sSetManager::cUnitData::getDTI() const {
    return sSetManager::cUnitData::DTI;
}

__attribute__((weak)) void sSetManager::cUnitData::createProperty(MtPropertyList& s) {
    DDON_STUB("sSetManager::cUnitData::createProperty")
    /* stub */
}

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

u32 sSetManager::cUnitData::getPrio() const {
    return mPrio;
}

static auto ddon_emit_0x01acbe90 __attribute__((used)) = &sSetManager::cUnitData::setPrio;

u32 sSetManager::cUnitData::getReserveIDGroup() const {
    // Approximate from the ELF
    return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 24);
}

u32 sSetManager::cUnitData::getReserveIDID() const {
    // Approximate from the ELF
    return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 26);
}

inline sSetManager::cUnitData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSetManager::cUnitData::MyDTI sSetManager::cUnitData::DTI("sSetManager::cUnitData", &::MtObject::DTI, 40ul, 0u, 0u);

__attribute__((weak)) MtObject* sSetManager::cUnitData::MyDTI::newInstance() const {
    DDON_STUB("sSetManager::cUnitData::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sSetManager::cOmGroupData::getDTI() const {
    return sSetManager::cOmGroupData::DTI;
}

__attribute__((weak)) void sSetManager::cOmGroupData::createProperty(MtPropertyList& s) {
}

MtUI* sSetManager::cOmGroupData::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

inline sSetManager::cOmGroupData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSetManager::cOmGroupData::MyDTI sSetManager::cOmGroupData::DTI("sSetManager::cOmGroupData", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* sSetManager::cOmGroupData::MyDTI::newInstance() const {
    return new (16u) sSetManager::cOmGroupData;
}

const MtDTI& sSetManager::cEnemyDie::getDTI() const {
    return sSetManager::cEnemyDie::DTI;
}

inline sSetManager::cEnemyDie::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSetManager::cEnemyDie::MyDTI sSetManager::cEnemyDie::DTI("sSetManager::cEnemyDie", &::MtObject::DTI, 48ul, 0u, 0u);

__attribute__((weak)) MtObject* sSetManager::cEnemyDie::MyDTI::newInstance() const {
    DDON_STUB("sSetManager::cEnemyDie::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sSetManager::CreateContextParam::getDTI() const {
    return sSetManager::CreateContextParam::DTI;
}

inline sSetManager::CreateContextParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSetManager::CreateContextParam::MyDTI sSetManager::CreateContextParam::DTI("sSetManager::CreateContextParam", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* sSetManager::CreateContextParam::MyDTI::newInstance() const {
    return new (16u) sSetManager::CreateContextParam;
}

template MtTypedArray<cLayoutSet>::~MtTypedArray();

template MtTypedArray<cQuestUnitManager>::~MtTypedArray();

template MtTypedArray<rLayoutGroupParamList>::~MtTypedArray();

template MtTypedArray<sSetManager::CreateContextParam>::~MtTypedArray();

template MtTypedArray<sSetManager::cEnemyDie>::~MtTypedArray();

