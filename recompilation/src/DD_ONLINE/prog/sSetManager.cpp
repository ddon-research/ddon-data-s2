// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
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

const MtDTI& sSetManager::getDTI() const {
    return sSetManager::DTI;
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

void sSetManager::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mIsSetup", &mIsSetup, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "分割無効ユニットはSBC無くてもセットか", &mIsSetPersistentEvenIfNoSbc, 0u, 0u);
}

MtUI* sSetManager::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sSetManager::init() {
}

void sSetManager::setup() {
}

__attribute__((weak)) void sSetManager::move() {
    DDON_STUB("sSetManager::move")
    /* stub */
}

__attribute__((weak)) void sSetManager::clear() {
    DDON_STUB("sSetManager::clear")
    /* stub */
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

__attribute__((weak)) void sSetManager::notifyEmKilled(nLayout::stLayoutID layoutID, s32 setNo, uControl* pObj, u32 enemyId) {
    DDON_STUB("sSetManager::notifyEmKilled")
    /* stub */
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

__attribute__((weak)) void sSetManager::checkDropItemPos(uControlEnemy* pCtrl, MtVector3& em_pos) const {
    DDON_STUB("sSetManager::checkDropItemPos")
    /* stub */
}

__attribute__((weak)) sSetManager::REG_RESULT sSetManager::registerEmData(const nLayout::stLayoutID& layoutID, const nLayout::stSplitID& splitID, u32 id, sSetManager::stEmRegisterData omRegister, u32 prio, u32& unitID, const MtVector3& pos, const cGroupParam* pGroupParam) {
    DDON_STUB("sSetManager::registerEmData")
    return {};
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

__attribute__((weak)) bool sSetManager::isEnemyLifeAreaInside(u32 group) {
    DDON_STUB("sSetManager::isEnemyLifeAreaInside")
    return {};
}

__attribute__((weak)) void sSetManager::moveEnemy() {
    DDON_STUB("sSetManager::moveEnemy")
    /* stub */
}

void sSetManager::execParallelUpdateGroupEm_AH(uintptr interlock) {
    parallelUpdateGroup(rLayout::TYPE_ENEMY, interlock, true);
}

void sSetManager::execParallelUpdateGroupOm_AH(uintptr interlock) {
    parallelUpdateGroup(rLayout::TYPE_PLAN, interlock, true);
}

void sSetManager::execParallelUpdateGroupScr_AH(uintptr interlock) {
    parallelUpdateGroup(rLayout::TYPE_SCR, interlock, true);
}

void sSetManager::execParallelUpdateGroupNpc_AH(uintptr interlock) {
    parallelUpdateGroup(rLayout::TYPE_NPC, interlock, true);
}

void sSetManager::execParallelUpdateGroupEm(uintptr interlock) {
    parallelUpdateGroup(rLayout::TYPE_ENEMY, interlock, false);
}

void sSetManager::execParallelUpdateGroupOm(uintptr interlock) {
    parallelUpdateGroup(rLayout::TYPE_PLAN, interlock, false);
}

void sSetManager::execParallelUpdateGroupScr(uintptr interlock) {
    parallelUpdateGroup(rLayout::TYPE_SCR, interlock, false);
}

void sSetManager::execParallelUpdateGroupNpc(uintptr interlock) {
    parallelUpdateGroup(rLayout::TYPE_NPC, interlock, false);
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

void sSetManager::setReleaseMaster(u32 uniqueId) {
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

__attribute__((weak)) void sSetManager::repopEnemySet(CDataStageLayoutID SLID, const CLayoutEnemyData data, u32 wait_sec) {
    DDON_STUB("sSetManager::repopEnemySet")
    /* stub */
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

__attribute__((weak)) void sSetManager::setDropItemList(CDataStageLayoutID SLID, const u32 posId, const GatheringItemElementVec& list) {
    DDON_STUB("sSetManager::setDropItemList")
    /* stub */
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
    // Approximate from the ELF
    if (groupId <= 511u) {
        if ((subGroupId - 1u) <= 29u) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 936)) != 0) {
                unsigned int v0_4 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 896);
                if (v0_4 != 0) {
                    unsigned long v0_1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 912);
                    for (unsigned int i0_2 = 0;;) {
                        cLayoutSetEnemy* pLot = reinterpret_cast<cLayoutSetEnemy*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_1 + (static_cast<long>(static_cast<int>(i0_2)) * 8)) + 0));
                        if (pLot != nullptr) {
                            if ((pLot->mLayoutID.mLayoutID >> 10) == groupId) {
                                pLot->mSubGroupBit = static_cast<unsigned int>(static_cast<unsigned long>(pLot->mSubGroupBit) | (1ul << static_cast<unsigned long>(static_cast<unsigned char>(subGroupId) & 31)));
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
                        cLayoutSetEnemy* pLot = reinterpret_cast<cLayoutSetEnemy*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_1 + (static_cast<long>(static_cast<int>(i0_5)) * 8)) + 0));
                        if (pLot != nullptr) {
                            if ((pLot->mLayoutID.mLayoutID >> 10) == group) {
                                pLot->mAppearBit = static_cast<unsigned int>(static_cast<unsigned long>(pLot->mAppearBit) | (1ul << static_cast<unsigned long>(static_cast<unsigned char>(subGroupId + 255u) & 31)));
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
                cQuestUnitManager* p = static_cast<cQuestUnitManager*>(v2_3);
                if (p->mQuestId == questId) {
                    if (v1_2->getStageNo() == p->mStageNo) {
                        p->release();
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

__attribute__((weak)) cOmControl* sSetManager::createPawnExpeditionRewardDropOm(const MtVector3& pos, const u32 pawnRewardBoxId, const u32 unitIdOfCreatedDrop, const u8 mdlType) {
    DDON_STUB("sSetManager::createPawnExpeditionRewardDropOm")
    return nullptr;
}

sSetManager* sSetManager::mpInstance;

MtObject* sSetManager::MyDTI::newInstance() const {
    return new (16u) sSetManager;
}

const MtDTI& sSetManager::cUnitData::getDTI() const {
    return sSetManager::cUnitData::DTI;
}

void sSetManager::cUnitData::createProperty(MtPropertyList& s) {
    s << MtProperty(this, "mpUnit", reinterpret_cast<MtObject**>(&mpUnit), MtProperty::ATTR_READONLY, 0);
    s << MtProperty(this, "mState", reinterpret_cast<s32*>(&mState), 0, 0);
    s << MtProperty(this, MtProperty::TYPE_U32, "mPrio", reinterpret_cast<MT_MFUNC>(&cUnitData::getPrio), reinterpret_cast<MT_MFUNC>(&cUnitData::setPrio), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "Group", reinterpret_cast<MT_MFUNC>(&cUnitData::getReserveIDGroup), nullptr, MtProperty::ATTR_DYNAMIC | MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_READONLY, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "ID", reinterpret_cast<MT_MFUNC>(&cUnitData::getReserveIDID), nullptr, MtProperty::ATTR_DYNAMIC | MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_READONLY, nullptr, nullptr);
    s << MtProperty(this, "mpGroupParam", reinterpret_cast<MtObject**>(const_cast<cGroupParam**>(&mpGroupParam)), MtProperty::ATTR_READONLY, 0);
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

static auto ddon_emit_0x01acdb90 __attribute__((used)) = &sSetManager::cUnitData::getReserveIDGroup;

static auto ddon_emit_0x01acdba0 __attribute__((used)) = &sSetManager::cUnitData::getReserveIDID;

__attribute__((weak)) MtObject* sSetManager::cUnitData::MyDTI::newInstance() const {
    DDON_STUB("sSetManager::cUnitData::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sSetManager::cOmGroupData::getDTI() const {
    return sSetManager::cOmGroupData::DTI;
}

void sSetManager::cOmGroupData::createProperty(MtPropertyList& s) {
}

MtUI* sSetManager::cOmGroupData::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* sSetManager::cOmGroupData::MyDTI::newInstance() const {
    return new (16u) sSetManager::cOmGroupData;
}

const MtDTI& sSetManager::cEnemyDie::getDTI() const {
    return sSetManager::cEnemyDie::DTI;
}

MtObject* sSetManager::cEnemyDie::MyDTI::newInstance() const {
    return new (16u) sSetManager::cEnemyDie;
}

const MtDTI& sSetManager::CreateContextParam::getDTI() const {
    return sSetManager::CreateContextParam::DTI;
}

MtObject* sSetManager::CreateContextParam::MyDTI::newInstance() const {
    return new (16u) sSetManager::CreateContextParam;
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

template MtTypedArray<cLayoutSet>::~MtTypedArray();

template MtTypedArray<cQuestUnitManager>::~MtTypedArray();

template MtTypedArray<rLayoutGroupParamList>::~MtTypedArray();

template MtTypedArray<sSetManager::CreateContextParam>::~MtTypedArray();

template MtTypedArray<sSetManager::cEnemyDie>::~MtTypedArray();

template const MtDTI& sSetManager::cLotMgr<cLayoutSetEnemy>::getDTI() const;

template const MtDTI& sSetManager::cLotMgr<cLayoutSetGeneralPoint>::getDTI() const;

template const MtDTI& sSetManager::cLotMgr<cLayoutSetNpc>::getDTI() const;

template const MtDTI& sSetManager::cLotMgr<cLayoutSetOm>::getDTI() const;

template <typename Type>
void sSetManager::cLotMgr<Type>::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mArray", static_cast<MtObject*>(&this->mArray), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mprGroupParamList", reinterpret_cast<MtObject* *>(&this->mprGroupParamList), 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mGroupList", static_cast<MtObject*>(&this->mGroupList), 0u, 0u);
}

template void sSetManager::cLotMgr<cLayoutSetEnemy>::createProperty(MtPropertyList&);

template void sSetManager::cLotMgr<cLayoutSetGeneralPoint>::createProperty(MtPropertyList&);

template void sSetManager::cLotMgr<cLayoutSetNpc>::createProperty(MtPropertyList&);

template void sSetManager::cLotMgr<cLayoutSetOm>::createProperty(MtPropertyList&);

template sSetManager::cLotMgr<cLayoutSetEnemy>::~cLotMgr();

template sSetManager::cLotMgr<cLayoutSetGeneralPoint>::~cLotMgr();

template sSetManager::cLotMgr<cLayoutSetNpc>::~cLotMgr();

template sSetManager::cLotMgr<cLayoutSetOm>::~cLotMgr();

template void sSetManager::cLotMgr<cLayoutSetEnemy>::erasePartsLot(const nLayout::stSplitID&);

template void sSetManager::cLotMgr<cLayoutSetGeneralPoint>::erasePartsLot(const nLayout::stSplitID&);

template void sSetManager::cLotMgr<cLayoutSetNpc>::erasePartsLot(const nLayout::stSplitID&);

template void sSetManager::cLotMgr<cLayoutSetOm>::erasePartsLot(const nLayout::stSplitID&);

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

template void sSetManager::cLotMgr<cLayoutSetEnemy>::execSimultaneousUpdate(long unsigned int, long unsigned int);

template void sSetManager::cLotMgr<cLayoutSetGeneralPoint>::execSimultaneousUpdate(long unsigned int, long unsigned int);

template void sSetManager::cLotMgr<cLayoutSetNpc>::execSimultaneousUpdate(long unsigned int, long unsigned int);

template void sSetManager::cLotMgr<cLayoutSetOm>::execSimultaneousUpdate(long unsigned int, long unsigned int);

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

template void sSetManager::cLotMgr<cLayoutSetGeneralPoint>::updatePtr();

template void sSetManager::cLotMgr<cLayoutSetNpc>::updatePtr();

template void sSetManager::cLotMgr<cLayoutSetOm>::updatePtr();

