// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include "cpPawnThink.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtRandom.h"
#include "aStage.h"
#include "cAIGrid.h"
#include "../../XFramework/cAIObject.h"
#include "cAITargetInfo.h"
#include "../../XFramework/cArea.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cDelegate.h"
#include "cEvaluation.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "cGuardInfo.h"
#include "cHitGeom.h"
#include "cHitNode.h"
#include "cPawnActInterface.h"
#include "../../XFramework/cResource.h"
#include "cThinkMgr.h"
#include "../../XFramework/cUnit.h"
#include "cpAIPawnEmChecker.h"
#include "cpAISensor.h"
#include "cpActionManager.h"
#include "cpComponent.h"
#include "cpHugeble.h"
#include "cpInput.h"
#include "cpJob05.h"
#include "cpJob09.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpPathFinding.h"
#include "cpRootComponent.h"
#include "cpScrCollision.h"
#include "cpStateManager.h"
#include "cpjob10.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "nEnemyID.h"
#include "nHumanMsg.h"
#include "nPawn.h"
#include "rAIPawnActNoSwitch.h"
#include "rAIPawnOrder.h"
#include "rCollNode.h"
#include "rEvaluationTable.h"
#include "../../XFramework/rGUIMessage.h"
#include "rMsgSet.h"
#include "rPawnAI.h"
#include "rPriorityThink.h"
#include "../../XFramework/rSoundStreamRequest.h"
#include "res_ptr.h"
#include "rkThinkData.h"
#include "sAIPawnNotice.h"
#include "sAIPawnSys.h"
#include "sAIPawnTalkMgr.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "sContextManager.h"
#include "sEnemyManager.h"
#include "sGame.h"
#include "sGeneralPoint.h"
#include "../../XFramework/sMain.h"
#include "sNpcManager.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sShlManager.h"
#include "sSoundManager.h"
#include "sUnitManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCamera.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "uHumanEnemy.h"
#include "../../XFramework/uModel.h"
#include "uNpc.h"
#include "uPlayer.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

u32 npcAvoidThinkTblMax[10] = {
    11,
    3,
    3,
    2,
    1,
    3,
    1,
    2,
    1,
    1,
};

const MtDTI& cpPawnThink::getDTI() const {
    return cpPawnThink::DTI;
}

void* cpPawnThink::operator new(size_t sz, u32 align) {
    return cpPawnThink::getAllocator()->memAlloc(sz, align, cpPawnThink::DTI.getID());
}

cpPawnThink::cpPawnThink() {
    DDON_STUB("cpPawnThink::cpPawnThink")
    /* stub */
}

__attribute__((noinline)) cpPawnThink::~cpPawnThink() {
    DDON_STUB("cpPawnThink::~cpPawnThink")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::setup() {
    DDON_STUB("cpPawnThink::setup")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::move() {
    DDON_STUB("cpPawnThink::move")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::compMoveAfter() {
    DDON_STUB("cpPawnThink::compMoveAfter")
    /* stub */
}

void cpPawnThink::updatePtr() {
    // Approximate from the ELF
    this->cpComponent::updatePtr();
    mPartyList.updatePtr();
    mEnemyList.updatePtr();
    mAnimalList.updatePtr();
    mOmList.updatePtr();
    mcThink.mTargetMgr.updatePtr();
    mcEvaluation.updatePtr();
    if (mpAIPawnOrderTarget != nullptr) {
        if (!mpAIPawnOrderTarget->isEnable()) {
            mpAIPawnOrderTarget = nullptr;
        }
    }
    if (mpAIPawnOrderTargetReq != nullptr) {
        if (!mpAIPawnOrderTargetReq->isEnable()) {
            mpAIPawnOrderTargetReq = nullptr;
        }
    }
    if (mpThinkMgrTarget != nullptr) {
        if (!mpThinkMgrTarget->isEnable()) {
            mpThinkMgrTarget = nullptr;
        }
    }
    if (mpAttackTestHitUnit != nullptr) {
        if (!mpAttackTestHitUnit->isEnable()) {
            mpAttackTestHitUnit = nullptr;
        }
    }
    if (mpAttackTestHitUnitReq != nullptr) {
        if (!mpAttackTestHitUnitReq->isEnable()) {
            mpAttackTestHitUnitReq = nullptr;
        }
    }
    if (mpNpc != nullptr) {
        if (!mpNpc->isEnable()) {
            mpNpc = nullptr;
        }
    }
    if (mpActInterDisableMgr != nullptr) {
        mpActInterDisableMgr->updatePtr();
        return;
    }
}

void cpPawnThink::kill() {
    sAIPawnSys::getInstance()->releaseAIPawnRotateNo(&mAIPawnRotateNo);
}

void cpPawnThink::setActive(bool active) {
    mActive = active;
}

__attribute__((weak)) void cpPawnThink::setModePawn() {
    DDON_STUB("cpPawnThink::setModePawn")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::setModeHumanEnemy(rkThinkData* pThink) {
    DDON_STUB("cpPawnThink::setModeHumanEnemy")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::setModePartyNpc(rkThinkData* pThink, u32 thinkID) {
    DDON_STUB("cpPawnThink::setModePartyNpc")
    /* stub */
}

void cpPawnThink::setModeOff() {
    if (mpOmBreakHitNode == nullptr) {
        return;
    }
    mpOmBreakHitNode->mKillReq = true;
    mpOmBreakHitNode = nullptr;
}

__attribute__((weak)) void cpPawnThink::updatePartyListForEnemy() {
    DDON_STUB("cpPawnThink::updatePartyListForEnemy")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::updateEnemyListTargetForPlayer() {
    DDON_STUB("cpPawnThink::updateEnemyListTargetForPlayer")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::updateEnemyListTargetForEnemyEnv() {
    DDON_STUB("cpPawnThink::updateEnemyListTargetForEnemyEnv")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::updateEnemyListTargetForEnemyNoEnv() {
    DDON_STUB("cpPawnThink::updateEnemyListTargetForEnemyNoEnv")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::updateAnimalList() {
    DDON_STUB("cpPawnThink::updateAnimalList")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::updateOmList() {
    DDON_STUB("cpPawnThink::updateOmList")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::updateBattleStatusThinkMode() {
    DDON_STUB("cpPawnThink::updateBattleStatusThinkMode")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::updateNoticeGrid() {
    DDON_STUB("cpPawnThink::updateNoticeGrid")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::updateGridDisableTrace() {
    DDON_STUB("cpPawnThink::updateGridDisableTrace")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::updateDangerGrid() {
    DDON_STUB("cpPawnThink::updateDangerGrid")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::updateHealingArrowGrid() {
    DDON_STUB("cpPawnThink::updateHealingArrowGrid")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::updateStateCounter() {
    DDON_STUB("cpPawnThink::updateStateCounter")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::updateNoMove() {
    DDON_STUB("cpPawnThink::updateNoMove")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::updateNoFollow() {
    DDON_STUB("cpPawnThink::updateNoFollow")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::calcFollowArea(MtVector3* pDstRealPos, f32* pDstAngle, cPawnEnableArea* pDstEnableArea, cPawnEnableArea* pDstTargetArea, u32 type) {
    DDON_STUB("cpPawnThink::calcFollowArea")
    /* stub */
}

__attribute__((weak)) bool cpPawnThink::isEnableEnemyListTarget(cAITargetInfo* pTarget, void* pParam) {
    DDON_STUB("cpPawnThink::isEnableEnemyListTarget")
    return {};
}

__attribute__((weak)) f32 cpPawnThink::getNpcEnemyEvaFunc(cAITargetInfo* pTarget, cAITargetInfoArray* pArray, f32 deltaTime, void* pParam) {
    DDON_STUB("cpPawnThink::getNpcEnemyEvaFunc")
    return {};
}

u32 cpPawnThink::getPrioThinkGurdCount() const {
    return mGuardCnt;
}

const cAITargetInfoArray& cpPawnThink::getPrioThinkPartyList() const {
    return mPartyList;
}

bool cpPawnThink::isPrioThinkChantCancel() const {
    return mChatCancelTimer > 0.0f;
}

const cGeneralPoint* cpPawnThink::getTargetGeneralPoint(u32 index) {
    return mActInter.mActInterIO.getTargetGeneralPoint(index);
}

void cpPawnThink::addResActInterTable(rPawnAIAction* pRes) {
    // Approximate from the ELF
    if (pRes == nullptr) {
        return;
    }
    u32 t0 = mActInterTable.mLength;
    u32 t1 = mActInterTable.mBufsiz;
    if (t0 < t1) {
        mActInterTable.mLength = t0 + 1u;
        mActInterTable.mpArray[t0] = static_cast<MtObject*>(pRes);
        pRes->addRef();
    } else {
        void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
        memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
        memcpy(t2, static_cast<const void*>(mActInterTable.mpArray), static_cast<size_t>(mActInterTable.mLength) * 8);
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mActInterTable.mpArray));
        mActInterTable.mpArray = static_cast<MtObject* *>(t2);
        mActInterTable.mBufsiz = t1 + 32u;
        u32 t3 = mActInterTable.mLength;
        mActInterTable.mLength = t3 + 1u;
        mActInterTable.mpArray[t3] = static_cast<MtObject*>(pRes);
        pRes->addRef();
    }
}

__attribute__((weak)) void cpPawnThink::reqActInterIDEmActNo(u32 emActNo, u32 targetUID, const MtVector3& ofsPos, REQ_ACTINTER_PRIO prio, const cpPawnThink::cReqActInterParam& param) {
    DDON_STUB("cpPawnThink::reqActInterIDEmActNo")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::moveActInterfaceResult() {
    DDON_STUB("cpPawnThink::moveActInterfaceResult")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::moveActInterfaceThink() {
    DDON_STUB("cpPawnThink::moveActInterfaceThink")
    /* stub */
}

__attribute__((weak)) bool cpPawnThink::moveActInterfaceSubSameActReq() {
    DDON_STUB("cpPawnThink::moveActInterfaceSubSameActReq")
    return {};
}

__attribute__((weak)) void cpPawnThink::updateEnableActInterface() {
    DDON_STUB("cpPawnThink::updateEnableActInterface")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::copyActInterInFromReqInterParam(cPawnActInterIn& dst, const cpPawnThink::cReqActInterParam& src) {
    DDON_STUB("cpPawnThink::copyActInterInFromReqInterParam")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::movePrioThink() {
    DDON_STUB("cpPawnThink::movePrioThink")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::movePrioThinkArrowChange(uCharacter* pOwner) {
    DDON_STUB("cpPawnThink::movePrioThinkArrowChange")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::movePrioThinkMedalChange(uCharacter* pOwner) {
    DDON_STUB("cpPawnThink::movePrioThinkMedalChange")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::movePrioThinkSpiritSupCoolDown(uCharacter* pOwner) {
    DDON_STUB("cpPawnThink::movePrioThinkSpiritSupCoolDown")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::movePrioThinkErosionRescue(uCharacter* pOwner) {
    DDON_STUB("cpPawnThink::movePrioThinkErosionRescue")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::movePrioThinkSub(rPriorityThink* pRes, uCharacter* pOwner) {
    DDON_STUB("cpPawnThink::movePrioThinkSub")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::moveThinkMgr() {
    DDON_STUB("cpPawnThink::moveThinkMgr")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::moveThinkMgrTargetListHmEm() {
    DDON_STUB("cpPawnThink::moveThinkMgrTargetListHmEm")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::moveThinkMgrTargetListNpc() {
    DDON_STUB("cpPawnThink::moveThinkMgrTargetListNpc")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::moveThinkMgrThinkMode() {
    DDON_STUB("cpPawnThink::moveThinkMgrThinkMode")
    /* stub */
}

__attribute__((weak)) bool cpPawnThink::isUpdateThinkMgr(uDDOModel& owner) {
    DDON_STUB("cpPawnThink::isUpdateThinkMgr")
    return {};
}

__attribute__((weak)) bool cpPawnThink::isCharacterBadCondition(uCharacter* pChar) {
    DDON_STUB("cpPawnThink::isCharacterBadCondition")
    return {};
}

__attribute__((weak)) bool cpPawnThink::setTargetThinkMgr(const kTHINKDATA& tbl, MtObject* pMtObj, cThinkMgrName::cThinkMgr* pThinkMgr, u32 targetDataIdx) {
    DDON_STUB("cpPawnThink::setTargetThinkMgr")
    return {};
}

bool cpPawnThink::sortFuncCharacterHp(const uCharacter* pA, const uCharacter* pB, u32) {
    HP_DATATYPE t0 = cContextInterface::getHp(pA->mContextInterface.mpContextInstance, pA->mContextInterface.mpContextCharacter, 0u);
    HP_DATATYPE t1 = cContextInterface::getHp(pB->mContextInterface.mpContextInstance, pB->mContextInterface.mpContextCharacter, 0u);
    return t1 < t0;
}

void cpPawnThink::addAIPawnActNoSwitchRes(rAIPawnActNoSwitch* pRes) {
    // Approximate from the ELF
    if (pRes == nullptr) {
        return;
    }
    u32 t0 = mAIPawnActNoSwitchArray.mLength;
    u32 t1 = mAIPawnActNoSwitchArray.mBufsiz;
    if (t0 < t1) {
        mAIPawnActNoSwitchArray.mLength = t0 + 1u;
        mAIPawnActNoSwitchArray.mpArray[t0] = static_cast<MtObject*>(pRes);
        pRes->addRef();
    } else {
        void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
        memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
        memcpy(t2, static_cast<const void*>(mAIPawnActNoSwitchArray.mpArray), static_cast<size_t>(mAIPawnActNoSwitchArray.mLength) * 8);
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAIPawnActNoSwitchArray.mpArray));
        mAIPawnActNoSwitchArray.mpArray = static_cast<MtObject* *>(t2);
        mAIPawnActNoSwitchArray.mBufsiz = t1 + 32u;
        u32 t3 = mAIPawnActNoSwitchArray.mLength;
        mAIPawnActNoSwitchArray.mLength = t3 + 1u;
        mAIPawnActNoSwitchArray.mpArray[t3] = static_cast<MtObject*>(pRes);
        pRes->addRef();
    }
}

uDDOModel* cpPawnThink::getThinkMgrNewTarget() {
    return mpThinkMgrTarget;
}

__attribute__((weak)) void cpPawnThink::movePawnOrder() {
    DDON_STUB("cpPawnThink::movePawnOrder")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::reqPawnOrder(const cAIPawnOrderGroupArray& src) {
    mAIPawnOrderArrayReq = src;
}

void cpPawnThink::reqPawnOrderTarget(uDDOModel* pTarget) {
    mpAIPawnOrderTargetReq = pTarget;
}

__attribute__((weak)) bool cpPawnThink::isPawnOrderEnd(u32 orderId, f32 count) {
    DDON_STUB("cpPawnThink::isPawnOrderEnd")
    return {};
}

__attribute__((weak)) bool cpPawnThink::isPawnOrderFailed(u32 orderId, uDDOModel* pTarget) {
    DDON_STUB("cpPawnThink::isPawnOrderFailed")
    return {};
}

__attribute__((weak)) bool cpPawnThink::isPawnOrderResetAction(u32 orderId, uDDOModel* pTarget) {
    DDON_STUB("cpPawnThink::isPawnOrderResetAction")
    return {};
}

__attribute__((weak)) bool cpPawnThink::isPawnOrderTargetOn(MtTypedArray<cPawnAIAction>& act, cAIPawnOrderParam* pOrder) {
    DDON_STUB("cpPawnThink::isPawnOrderTargetOn")
    return {};
}

__attribute__((weak)) bool cpPawnThink::isPawnOrderTargetCure(MtTypedArray<cPawnAIAction>& act) {
    DDON_STUB("cpPawnThink::isPawnOrderTargetCure")
    return {};
}

__attribute__((weak)) bool cpPawnThink::isPawnOrderTargetEnchant(MtTypedArray<cPawnAIAction>& act) {
    DDON_STUB("cpPawnThink::isPawnOrderTargetEnchant")
    return {};
}

__attribute__((weak)) bool cpPawnThink::isPawnOrderTargetPowerUp(MtTypedArray<cPawnAIAction>& act) {
    DDON_STUB("cpPawnThink::isPawnOrderTargetPowerUp")
    return {};
}

__attribute__((weak)) bool cpPawnThink::isPawnOrderTargetPowerDn(MtTypedArray<cPawnAIAction>& act) {
    DDON_STUB("cpPawnThink::isPawnOrderTargetPowerDn")
    return {};
}

__attribute__((weak)) bool cpPawnThink::isPawnOrderTargetPowerDnOcd(MtTypedArray<cPawnAIAction>& act, const cAIPawnActionGroupFlag& targetActGroup) {
    DDON_STUB("cpPawnThink::isPawnOrderTargetPowerDnOcd")
    return {};
}

__attribute__((weak)) bool cpPawnThink::isPawnOrderTargetIsAnger() {
    DDON_STUB("cpPawnThink::isPawnOrderTargetIsAnger")
    return {};
}

__attribute__((weak)) uDDOModel* cpPawnThink::calcPawnOrderSmallTarget(cAITargetInfoArray* emList) {
    DDON_STUB("cpPawnThink::calcPawnOrderSmallTarget")
    return nullptr;
}

__attribute__((weak)) uDDOModel* cpPawnThink::calcPawnOrderLargeTarget(cAITargetInfoArray* emList) {
    DDON_STUB("cpPawnThink::calcPawnOrderLargeTarget")
    return nullptr;
}

__attribute__((weak)) uDDOModel* cpPawnThink::calcPawnOrderLandTarget(cAITargetInfoArray* emList) {
    DDON_STUB("cpPawnThink::calcPawnOrderLandTarget")
    return nullptr;
}

__attribute__((weak)) uDDOModel* cpPawnThink::calcPawnOrderFlyTarget(cAITargetInfoArray* emList) {
    DDON_STUB("cpPawnThink::calcPawnOrderFlyTarget")
    return nullptr;
}

__attribute__((weak)) uDDOModel* cpPawnThink::calcPawnSpEmTarget(cAITargetInfoArray* emList) {
    DDON_STUB("cpPawnThink::calcPawnSpEmTarget")
    return nullptr;
}

__attribute__((weak)) void cpPawnThink::updateWarp() {
    DDON_STUB("cpPawnThink::updateWarp")
    /* stub */
}

__attribute__((weak)) bool cpPawnThink::isEnableStageFollowWarp() {
    DDON_STUB("cpPawnThink::isEnableStageFollowWarp")
    return {};
}

void cpPawnThink::callbackChangeActionPawnThink(cpActionManager* pAct) {
    if (!isActive()) {
        return;
    }
    mActChgCount = mActChgCount + 1;
}

__attribute__((weak)) void cpPawnThink::callbackCheckPawnThink(cHitInfo* pHitInfo) {
}

void cpPawnThink::callbackAttackTestPawnThink(cHitInfo* pHitInfo) {
    if (!isActive()) {
        return;
    }
    if (pHitInfo->mpAtkNode == nullptr) {
        return;
    }
    if (pHitInfo->mpAtkNode->getCollNode() == nullptr) {
        return;
    }
    if (pHitInfo->mpAtkNode->getCollNode()->mNodeID != 11) {
        return;
    }
    if (pHitInfo->mpDfdModel == nullptr) {
        return;
    }
    if (pHitInfo->mpDfdModel->isEnable()) {
        mpAttackTestHitUnitReq = pHitInfo->mpDfdModel;
    }
}

void cpPawnThink::callbackGuardPawnThink(cHitInfo* pHitInfo) {
    if (!isActive()) {
        return;
    }
    mGuardCnt = mGuardCnt + 1u;
    mGuardCntResetTimer = 60.0f;
}

void cpPawnThink::callbackGuardPawnThink_calc(cHitInfo* pHitInfo) {
    // Approximate from the ELF
    if (!isActive()) {
        return;
    }
    MtObject* t0 = getOwner();
    if (t0 == nullptr) {
        return;
    }
    if (static_cast<uDDOModel*>(t0)->isCharacter()) {
        cGuardInfo* p_guard_info = pHitInfo->mpGuardInfo;
        if (p_guard_info != nullptr) {
            if (mDoJustGuardTimer > 0.0f) {
                p_guard_info->mIsJustGuardSuccess = true;
                if (cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 8104))) == 1) {
                    cpActionManager* p_act_mgr = static_cast<uDDOModel*>(t0)->getActMgrPtr();
                    if (p_act_mgr != nullptr) {
                        u32 old_act_no = p_act_mgr->getActionNoOld();
                        if (old_act_no == 4108) {
                            p_guard_info->mIsJustGuardSuccess = false;
                        }
                        if (mDoNormalGuardTimer > 0.0f) {
                            p_guard_info->mIsJustGuardSuccess = false;
                        }
                    } else {
                        if (mDoNormalGuardTimer > 0.0f) {
                            p_guard_info->mIsJustGuardSuccess = false;
                        }
                    }
                } else {
                    if (mDoNormalGuardTimer > 0.0f) {
                        p_guard_info->mIsJustGuardSuccess = false;
                    }
                }
            } else {
                if (p_guard_info->mIsJustGuardSuccess) {
                    if (cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 8104))) == 1) {
                        cpActionManager* p_act_mgr = static_cast<uDDOModel*>(t0)->getActMgrPtr();
                        if (p_act_mgr != nullptr) {
                            u32 old_act_no = p_act_mgr->getActionNoOld();
                            if (old_act_no == 4108) {
                                p_guard_info->mIsJustGuardSuccess = false;
                            }
                            if (mDoNormalGuardTimer > 0.0f) {
                                p_guard_info->mIsJustGuardSuccess = false;
                            }
                        } else {
                            if (mDoNormalGuardTimer > 0.0f) {
                                p_guard_info->mIsJustGuardSuccess = false;
                            }
                        }
                    } else {
                        if (mDoNormalGuardTimer > 0.0f) {
                            p_guard_info->mIsJustGuardSuccess = false;
                        }
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void cpPawnThink::requestPawnTalk(u32 situation) {
    DDON_STUB("cpPawnThink::requestPawnTalk")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::updatePawnTalk() {
    DDON_STUB("cpPawnThink::updatePawnTalk")
    /* stub */
}

__attribute__((weak)) f32 cpPawnThink::getMsgWaitTime() {
    DDON_STUB("cpPawnThink::getMsgWaitTime")
    return {};
}

void cpPawnThink::reqPawnTalkSituationReqRescue() {
    mPawnTalkSituationRescueReqTimer = 60.0f;
}

void cpPawnThink::reqPawnTalkSituationReqLvUp() {
    mPawnTalkSituationLvUpReqWaitTimer = 15.0f;
}

void cpPawnThink::reqPawnTalkSituationItemUse(u32 type) {
    mPawnTalkSituationRescueItemUseTimer = 60.0f;
    mPawnTalkSituationRescueItemUseReqType = type;
}

__attribute__((weak)) void cpPawnThink::updatePawnTalkSituationFindParty() {
    DDON_STUB("cpPawnThink::updatePawnTalkSituationFindParty")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::updatePawnTalkSituationEnemy() {
    DDON_STUB("cpPawnThink::updatePawnTalkSituationEnemy")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::updatePawnTalkSituationWait() {
    DDON_STUB("cpPawnThink::updatePawnTalkSituationWait")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::updatePawnTalkSituationPinch() {
    DDON_STUB("cpPawnThink::updatePawnTalkSituationPinch")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::updatePawnTalkSituationQuest() {
    DDON_STUB("cpPawnThink::updatePawnTalkSituationQuest")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::updatePawnTalkSituationRescue() {
    DDON_STUB("cpPawnThink::updatePawnTalkSituationRescue")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::endPawnTalkSituationFindParty() {
    DDON_STUB("cpPawnThink::endPawnTalkSituationFindParty")
    /* stub */
}

__attribute__((weak)) bool cpPawnThink::checkUpdatePawnTalkSituationPinchL() {
    DDON_STUB("cpPawnThink::checkUpdatePawnTalkSituationPinchL")
    return {};
}

__attribute__((weak)) bool cpPawnThink::isPawnTalkSituation(u32 situation) {
    DDON_STUB("cpPawnThink::isPawnTalkSituation")
    return {};
}

__attribute__((weak)) bool cpPawnThink::isPawnTalkSituationHelp() {
    DDON_STUB("cpPawnThink::isPawnTalkSituationHelp")
    return {};
}

__attribute__((weak)) bool cpPawnThink::isPawnTalkSituationRageEnemy() {
    DDON_STUB("cpPawnThink::isPawnTalkSituationRageEnemy")
    return {};
}

__attribute__((weak)) bool cpPawnThink::isPawnTalkSituationTireEnemy() {
    DDON_STUB("cpPawnThink::isPawnTalkSituationTireEnemy")
    return {};
}

__attribute__((weak)) bool cpPawnThink::isPawnTalkSituationDownEnemy() {
    DDON_STUB("cpPawnThink::isPawnTalkSituationDownEnemy")
    return {};
}

f32 cpPawnThink::getGacha() {
    return mGachaRate;
}

__attribute__((weak)) uCharacter* cpPawnThink::getMasterUnitChr() {
    DDON_STUB("cpPawnThink::getMasterUnitChr")
    return nullptr;
}

__attribute__((weak)) bool cpPawnThink::isPawnJob10EnableSupCoolDown() {
    DDON_STUB("cpPawnThink::isPawnJob10EnableSupCoolDown")
    return {};
}

__attribute__((weak)) void cpPawnThink::moveEscapeThink() {
    DDON_STUB("cpPawnThink::moveEscapeThink")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::updateEscape(uHuman& master) {
    DDON_STUB("cpPawnThink::updateEscape")
    /* stub */
}

__attribute__((weak)) f32 cpPawnThink::getTargetNearDist(uDDOModel& target, uDDOModel& owner) {
    DDON_STUB("cpPawnThink::getTargetNearDist")
    return {};
}

inline cpPawnThink::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpPawnThink::MyDTI cpPawnThink::DTI("cpPawnThink", &::cpComponent::DTI, 22016ul, 0u, 0u);

__attribute__((weak)) MtObject* cpPawnThink::MyDTI::newInstance() const {
    return new (16u) cpPawnThink;
}

template MtTypedArray<cPawnAIAction>::~MtTypedArray();

template MtTypedArray<rAIPawnActNoSwitch>::~MtTypedArray();

template MtTypedArray<rPawnAIAction>::~MtTypedArray();

template MtTypedArray<uCharacter>::~MtTypedArray();

