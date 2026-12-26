// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <system_error>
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nPawn.h"
#include "../../generated/shared/nSound.constants.h"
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

bool isAIPawnNoFollowOcd(uDDOModel& target);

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

__attribute__((noinline)) cpPawnThink::~cpPawnThink() {
    DDON_STUB("cpPawnThink::~cpPawnThink")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::setup() {
    DDON_STUB("cpPawnThink::setup")
    /* stub */
}

void cpPawnThink::move() {
    if (!mActive) {
        return;
    }
    uCharacter* p_owner = static_cast<uCharacter*>(mpOwner);
    if (!p_owner || !p_owner->mIsCharacter) {
        return;
    }
    mIsPawnRotateNoEnableFrame = sAIPawnSys::getInstance()->isAIPawnRotateEnable(mAIPawnRotateNo);
    if (mCtrlFlag.check(3)) {
        cHitNode* p_hit_node = mpOmBreakHitNode;
        if (!p_hit_node) {
            uCharacter* t0 = static_cast<uCharacter*>(mpOwner);
            if (t0 && t0->mIsCharacter && t0->getObjCollisionPtr()) {
                p_hit_node = t0->getObjCollisionPtr()->createNodeFromIndex(15, 12, false, 0xffffffff);
                mpOmBreakHitNode = p_hit_node;
            }
        }
        if (p_hit_node) {
            p_hit_node->mWmat = p_owner->getWorldMatrix(-1);
        }
    } else if (mpOmBreakHitNode) {
        mpOmBreakHitNode->mKillReq = true;
        mpOmBreakHitNode = nullptr;
    }
    moveActInterfaceResult();
}

__attribute__((weak)) void cpPawnThink::compMoveAfter() {
    DDON_STUB("cpPawnThink::compMoveAfter")
    /* stub */
}

void cpPawnThink::updatePtr() {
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

bool cpPawnThink::isEnableEnemyListTarget(cAITargetInfo* pTarget, void* pParam) {
    extern bool isAttackTargetCharacter(uDDOModel&, uDDOModel&);
    uDDOModel* p_owner = static_cast<uDDOModel*>(getOwner());
    if (p_owner == nullptr) {
        return false;
    }
    uDDOModel* p_target = pTarget->mpTargetUnit;
    if (p_target == nullptr) {
        return false;
    }
    return isAttackTargetCharacter(*p_owner, *p_target);
}

f32 cpPawnThink::getNpcEnemyEvaFunc(cAITargetInfo* pTarget, cAITargetInfoArray* pArray, f32 deltaTime, void* pParam) {
    uDDOModel* p_owner = static_cast<uDDOModel*>(getOwner());
    if (p_owner == nullptr) {
        return 0.0f;
    }
    uDDOModel* p_target = pTarget->mpTargetUnit;
    if (p_target == nullptr) {
        return 0.0f;
    }
    f32 len = nDDOMath::getLength(p_owner->getWorldPos(), p_target->getWorldPos());
    f32 eva = pArray->getMaxEvaluation() - len;
    return eva;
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

bool cpPawnThink::moveActInterfaceSubSameActReq() {
    // Approximate from the ELF
    bool b8_3;
    if (mNowActInterID == mReqActInterID) {
        for (unsigned int i0_0 = 0; i0_0 <= 3u; i0_0 = i0_0 + 1u) {
            if (mReqActInterInParam.mFreeParamF32.elems[i0_0] != mActInter.mActInterIO.mInParam.mFreeParamF32.elems[i0_0]) {
                b8_3 = false;
                return b8_3;
            }
        }
        if (mActInter.mActInterIO.mInParam.mTargetType == mReqActInterInParam.mTargetType) {
            u32 now_num = mActInter.mActInterIO.mInParam.mTargetNum;
            if (now_num == mReqActInterInParam.mTargetNum) {
                if (mActInter.mActInterIO.mInParam.mTargetType != 1) {
                    if (mActInter.mActInterIO.mInParam.mTargetType == 2) {
                        if (now_num != 0) {
                            for (unsigned int i2_0 = 0;;) {
                                if (mActInter.mActInterIO.mInParam.mTargetUID.elems[(i2_0 <= 3u) ? i2_0 : 0u] != mReqActInterInParam.mTargetUID.elems[(i2_0 <= 3u) ? i2_0 : 0u]) {
                                    b8_3 = false;
                                    return b8_3;
                                } else {
                                    if ((i2_0 + 1u) < now_num) {
                                        i2_0 = i2_0 + 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                            b8_3 = true;
                        } else {
                            b8_3 = true;
                        }
                    } else {
                        if ((mActInter.mActInterIO.mInParam.mTargetType == 3) && (now_num != 0)) {
                            for (unsigned int i4_0 = 0;;) {
                                if (mReqActInterInParam.mTargetGeneralPoint.elems[(i4_0 <= 3u) ? i4_0 : 0u].mpPtr != mActInter.mActInterIO.mInParam.mTargetGeneralPoint.elems[(i4_0 <= 3u) ? i4_0 : 0u].mpPtr) {
                                    b8_3 = false;
                                    return b8_3;
                                } else {
                                    if ((i4_0 + 1u) < now_num) {
                                        i4_0 = i4_0 + 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                            b8_3 = true;
                        } else {
                            b8_3 = true;
                        }
                    }
                } else {
                    if (now_num != 0) {
                        for (unsigned int i6_7 = 0;;) {
                            if (!nDDOMath::isInSide(mActInter.mActInterIO.mInParam.mTargetRealPos.elems[(i6_7 <= 3u) ? i6_7 : 0u], mReqActInterInParam.mTargetRealPos.elems[(i6_7 <= 3u) ? i6_7 : 0u], 10.0f, -1.0f)) {
                                b8_3 = false;
                                return b8_3;
                            } else {
                                if ((i6_7 + 1u) < now_num) {
                                    i6_7 = i6_7 + 1u;
                                } else {
                                    break;
                                }
                            }
                        }
                        b8_3 = true;
                    } else {
                        b8_3 = true;
                    }
                }
            } else {
                b8_3 = false;
            }
        } else {
            b8_3 = false;
        }
    } else {
        b8_3 = false;
    }
    return b8_3;
}

void cpPawnThink::updateEnableActInterface() {
    void updatePawnAIActComCheckFlag(cPawnAIActComCheckFlag&, uDDOModel*);
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return;
    }
    updatePawnAIActComCheckFlag(mPrioThinkActCheckFlag, p_owner);
    mActInterEnableArray.erase();
    cAIPawnActionGroupFlag disable_group;
    for (u32 i = 0; i < 3; i++) {
        u32 order_id = mAIPawnOrderArray[i];
        if (order_id != 0) {
            cAIPawnOrderParam* p_order = sAIPawnSys::getInstance()->getPawnOrderFormId(order_id);
        }
    }
    const u32 num = mActInterTable.length();
    for (u32 i = 0; i < num; i++) {
        rPawnAIAction* p_ai_act_res = mActInterTable[i];
        if (p_ai_act_res == nullptr) {
            continue;
        }
        const u32 act_num = p_ai_act_res->getDataNum();
        for (u32 act_no = 0; act_no < act_num; act_no++) {
            cPawnAIAction* p_ai_act = p_ai_act_res->getData(act_no);
            if (p_ai_act == nullptr) {
                continue;
            }
            if (p_ai_act->mGroup.checkOr(disable_group)) {
                continue;
            }
            if (!p_ai_act->isEnableActInterPre(*p_owner, mPrioThinkActCheckFlag)) {
                continue;
            }
            mActInterEnableArray.add(p_ai_act);
        }
    }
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

void cpPawnThink::movePrioThinkSpiritSupCoolDown(uCharacter* pOwner) {
    if (mThinkBattleStatus == 1) {
        u32 mode = cpJob10::BOOST_MODE_NORMAL;
        if (pOwner->isHuman()) {
            uHuman* pHu = static_cast<uHuman*>(pOwner);
            if (pHu->getJob() == nHuman::JOB_ID_10 && pHu->mpJob10 != nullptr) {
                mode = pHu->mpJob10->getBoostMode();
            }
        }
        if (mCommonActInterBreak.mComFlag.check(9)) {
            switch (mode) {
            case cpJob10::BOOST_MODE_NUKE:
                mSpiritStoneHealIntervalTimer = sAIPawnSys::getInstance()->getPawnPrmF32("JOB10_AT_BOOST_HEAL_COOLDOWN", 4500.0f);
                break;
            case cpJob10::BOOST_MODE_SUPPORT:
                mSpiritStoneHealIntervalTimer = sAIPawnSys::getInstance()->getPawnPrmF32("JOB10_SP_BOOST_HEAL_COOLDOWN", 900.0f);
                break;
            default:
                mSpiritStoneHealIntervalTimer = sAIPawnSys::getInstance()->getPawnPrmF32("JOB10_HEAL_COOLDOWN", 2700.0f);
                break;
            }
        }
        if (mCommonActInterBreak.mComFlag.check(10)) {
            switch (mode) {
            case cpJob10::BOOST_MODE_NUKE:
                mSpiritStoneSupIntervalTimer = 0.0f;
                break;
            case cpJob10::BOOST_MODE_SUPPORT:
                mSpiritStoneSupIntervalTimer = sAIPawnSys::getInstance()->getPawnPrmF32("JOB10_SP_BOOSR_SUP_COOLDOWN", 900.0f);
                break;
            default:
                mSpiritStoneSupIntervalTimer = sAIPawnSys::getInstance()->getPawnPrmF32("JOB10_SUP_COOLDOWN", 8100.0f);
                break;
            }
        }
        if (mSpiritStoneHealIntervalTimer > 0.0f) {
            mSpiritStoneHealIntervalTimer -= pOwner->getDeltaTime();
        }
        if (mSpiritStoneSupIntervalTimer > 0.0f) {
            mSpiritStoneSupIntervalTimer -= pOwner->getDeltaTime();
        }
    } else {
        mSpiritStoneHealIntervalTimer = 0.0f;
        mSpiritStoneSupIntervalTimer = 0.0f;
    }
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

void cpPawnThink::reqPawnOrder(const cAIPawnOrderGroupArray& src) {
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

bool cpPawnThink::isPawnOrderTargetOn(MtTypedArray<cPawnAIAction>& act, cAIPawnOrderParam* pOrder) {
    bool on_target = false;
    if (pOrder->isOrderFlag(0x2000000)) {
        on_target = isPawnOrderTargetPowerDnOcd(act, pOrder->mOrderAttrActGroup);
    } else {
    if (pOrder->isOrderFlag(0x480)) {
        if (pOrder->mOrderAttrActGroup.check(38)) {
            on_target = isPawnOrderTargetHeal();
        }
        if (!on_target && pOrder->mOrderAttrActGroup.check(39)) {
            on_target = isPawnOrderTargetCure(act);
        }
        if (!on_target && pOrder->mOrderAttrActGroup.check(43)) {
            on_target = isPawnOrderTargetEnchant(act);
        }
        if (!on_target && pOrder->mOrderAttrActGroup.check(41)) {
            on_target = isPawnOrderTargetPowerUp(act);
        }
        if (!on_target && pOrder->mOrderAttrActGroup.check(53)) {
            on_target = isPawnOrderTargetPowerUpForSelf(act);
        }
        if (!on_target && pOrder->mOrderAttrActGroup.check(42)) {
            on_target = isPawnOrderTargetPowerDn(act);
        }
    }
    if (pOrder->isOrderFlag(0x100)) {
        on_target = mEnemyList.length() != 0;
    }
    if (pOrder->isOrderFlag(0x200)) {
        on_target = true;
    }
    if (pOrder->isOrderFlag(0x40000)) {
        if (isPawnOrderTargetIsAnger()) {
            on_target = true;
        }
    }
    }
    return on_target;
}

__attribute__((weak)) bool cpPawnThink::isPawnOrderTargetCure(MtTypedArray<cPawnAIAction>& act) {
    DDON_STUB("cpPawnThink::isPawnOrderTargetCure")
    return {};
}

__attribute__((weak)) bool cpPawnThink::isPawnOrderTargetEnchant(MtTypedArray<cPawnAIAction>& act) {
    DDON_STUB("cpPawnThink::isPawnOrderTargetEnchant")
    return {};
}

bool cpPawnThink::isPawnOrderTargetPowerUp(MtTypedArray<cPawnAIAction>& act) {
    bool isAIPawnStateCheckOcdAnd(uCharacter&, const cAIPawnOcdArray&);
    cAIPawnOcdArray ocd;
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return false;
    }
    const u32 num = act.length();
    for (u32 i = 0; i < num; i++) {
        cPawnAIAction* p_act = act[i];
        if (p_act == nullptr) {
            continue;
        }
        if (!p_act->mGroup.checkOr(cAIPawnActionGroupFlag(41))) {
            continue;
        }
        p_act->getActInterOcd(*p_owner, ocd);
        const u32 num = mPartyList.length();
        for (u32 i = 0; i < num; i++) {
            uCharacter* p_char = mPartyList.getHitUnit<uCharacter>(i);
            if (p_char == nullptr) {
                continue;
            }
            if (!isAIPawnStateCheckOcdAnd(*p_char, ocd)) {
                return true;
            }
        }
    }
    return false;
}

bool cpPawnThink::isPawnOrderTargetPowerDn(MtTypedArray<cPawnAIAction>& act) {
    bool isAIPawnStateCheckOcdAnd(uCharacter&, const cAIPawnOcdArray&);
    cAIPawnOcdArray ocd;
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return false;
    }
    const u32 num = act.length();
    bool found = false;
    for (u32 i = 0; i < num; i++) {
        cPawnAIAction* p_act = act[i];
        if (p_act == nullptr) {
            continue;
        }
        if (!p_act->mGroup.checkOr(cAIPawnActionGroupFlag(42))) {
            continue;
        }
        p_act->getActInterOcd(*p_owner, ocd);
        uCharacter* p_ret = nullptr;
        const u32 num = mEnemyList.length();
        for (u32 i = 0; i < num; i++) {
            uCharacter* p_char = mEnemyList.getHitUnit<uCharacter>(i);
            if (p_char != nullptr) {
                p_ret = p_char;
                break;
            }
        }
        if (p_ret != nullptr) {
            if (!isAIPawnStateCheckOcdAnd(*p_ret, ocd)) {
                found = true;
            }
        }
    }
    return found;
}

__attribute__((weak)) bool cpPawnThink::isPawnOrderTargetPowerDnOcd(MtTypedArray<cPawnAIAction>& act, const cAIPawnActionGroupFlag& targetActGroup) {
    DDON_STUB("cpPawnThink::isPawnOrderTargetPowerDnOcd")
    return {};
}

bool cpPawnThink::isPawnOrderTargetIsAnger() {
    uCharacter* p_ret = nullptr;
    u32 num = mEnemyList.length();
    for (u32 i = 0; i < num; i++) {
        uCharacter* p_char = mEnemyList.getHitUnit<uCharacter>(i);
        if (p_char != nullptr) {
            p_ret = p_char;
            break;
        }
    }
    if (p_ret == nullptr) {
        return false;
    }
    if (!p_ret->isEnemy()) {
        return false;
    }
    uEnemy* p_em = static_cast<uEnemy*>(p_ret);
    const nEnemy::EM_BASIC_INFO& em_info = nEnemy::emBaseInfoTbl[static_cast<u32>(p_em->mEnemyResID)];
    if (em_info.hangType != nEnemy::HANG_TYPE_CLIMBED) {
        return false;
    }
    if (!p_em->isRageNow()) {
        return false;
    }
    extern bool isAIPawnTargetCanYusaburi(uEnemy&);
    return isAIPawnTargetCanYusaburi(*p_em);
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

bool cpPawnThink::isEnableStageFollowWarp() {
    uDDOModel* p_master = getMasterUnitChr();
    if (p_master == nullptr) {
        return false;
    }
    if (!p_master->isObjStatus(0x1)) {
        return false;
    }
    uDDOModel* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return false;
    }
    bool is_sbc = static_cast<aStage*>(sArea::getInstance()->getArea(2))->isSplitSbc(p_owner->getWorldPos());
    if (is_sbc) {
        if (!p_owner->isObjStatus(0x1)) {
            return false;
        }
    }
    f32 now_hp = p_owner->getHpRoot();
    if (now_hp <= 0.0f) {
        return false;
    }
    cContextInterface& context = p_owner->getContextInterface();
    u32 live_state = context.getStateLive();
    bool live_die = live_state >= cState::STATE_INJURED && live_state <= cState::STATE_LOST_END;
    if (live_die) {
        return false;
    }
    if (::isAIPawnNoFollowOcd(*p_owner)) {
        MtVector3 mst_pos = p_master->getWorldPos();
        MtVector3 own_pos = p_owner->getWorldPos();
        f32 len = nDDOMath::getLengthXZ(own_pos, mst_pos);
        if (len < 5000.0f) {
            return false;
        }
    }
    return true;
}

void cpPawnThink::callbackChangeActionPawnThink(cpActionManager* pAct) {
    if (!isActive()) {
        return;
    }
    mActChgCount = mActChgCount + 1;
}

void cpPawnThink::callbackCheckPawnThink(cHitInfo* pHitInfo) {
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
                uCharacter* p_owner = static_cast<uCharacter*>(t0);
                if (cContextInterface::getJob(p_owner->mContextInterface.mpContextInstance) == 1) {
                    cpActionManager* p_act_mgr = static_cast<uDDOModel*>(t0)->getActMgrPtr();
                    if (p_act_mgr != nullptr) {
                        u32 old_act_no = p_act_mgr->getActionNoOld();
                        if (old_act_no == 4108) {
                            p_guard_info->mIsJustGuardSuccess = false;
                        }
                    }
                }
                if (mDoNormalGuardTimer > 0.0f) {
                    p_guard_info->mIsJustGuardSuccess = false;
                }
            } else {
                if (p_guard_info->mIsJustGuardSuccess) {
                    uCharacter* p_owner = static_cast<uCharacter*>(t0);
                    if (cContextInterface::getJob(p_owner->mContextInterface.mpContextInstance) == 1) {
                        cpActionManager* p_act_mgr = static_cast<uDDOModel*>(t0)->getActMgrPtr();
                        if (p_act_mgr != nullptr) {
                            u32 old_act_no = p_act_mgr->getActionNoOld();
                            if (old_act_no == 4108) {
                                p_guard_info->mIsJustGuardSuccess = false;
                            }
                        }
                    }
                    if (mDoNormalGuardTimer > 0.0f) {
                        p_guard_info->mIsJustGuardSuccess = false;
                    }
                }
            }
        }
    }
}

void cpPawnThink::requestPawnTalk(u32 situation) {
    // Approximate from the ELF
    MtObject* t0 = getOwner();
    if (t0 == nullptr) {
        return;
    }
    if (static_cast<uDDOModel*>(t0)->isCharacter()) {
        if (situation == 13) {
            u32 t1 = MtRandom::instance.nrand();
            uCharacter* p_owner = static_cast<uCharacter*>(t0);
            cContextInterface::setPawnTalkSituationFlag(p_owner->mContextInterface.mpContextInstance, 13u, true);
            u32 msg_no = sAIPawnTalkMgr::getInstance()->lotAIPawnTalkWord(static_cast<uDDOModel*>(t0), ((t1 & 1u) * 2u) + 11u);
            if (msg_no != 0) {
                s32 pl_idx = sGame::getInstance()->getPlayerMemberIndex(static_cast<uHuman*>(t0));
                sAIPawnTalkMgr::getInstance()->reqPawnTalk(pl_idx, msg_no);
                mMsgCounter = getMsgWaitTime();
            }
            if (situation != 10) {
                if (situation != 6) {
                    if (situation == 1) {
                        mPawnTalkSituationFindPartyTimer = 0.0f;
                        endPawnTalkSituationFindParty();
                    }
                } else {
                    mPawnTalkSituationLvUpTimer = 0.0f;
                }
            } else {
                mPawnTalkSituationRescueTimer = 0.0f;
            }
        } else {
            uCharacter* p_owner = static_cast<uCharacter*>(t0);
            cContextInterface::setPawnTalkSituationFlag(p_owner->mContextInterface.mpContextInstance, situation, true);
            if (static_cast<int>(situation) <= 31) {
                if (situation == 18) {
                    cContextInterface::setPawnTalkSituationFlag(p_owner->mContextInterface.mpContextInstance, 17u, true);
                    u32 msg_no = sAIPawnTalkMgr::getInstance()->lotAIPawnTalkWord(static_cast<uDDOModel*>(t0), 18u);
                    if (msg_no != 0) {
                        s32 pl_idx = sGame::getInstance()->getPlayerMemberIndex(static_cast<uHuman*>(t0));
                        sAIPawnTalkMgr::getInstance()->reqPawnTalk(pl_idx, msg_no);
                        mMsgCounter = getMsgWaitTime();
                    }
                    if (situation != 10) {
                        if (situation != 6) {
                            if (situation == 1) {
                                mPawnTalkSituationFindPartyTimer = 0.0f;
                                endPawnTalkSituationFindParty();
                            }
                        } else {
                            mPawnTalkSituationLvUpTimer = 0.0f;
                        }
                    } else {
                        mPawnTalkSituationRescueTimer = 0.0f;
                    }
                } else {
                    if (situation != 19) {
                        u32 msg_no = sAIPawnTalkMgr::getInstance()->lotAIPawnTalkWord(static_cast<uDDOModel*>(t0), situation);
                        if (msg_no != 0) {
                            s32 pl_idx = sGame::getInstance()->getPlayerMemberIndex(static_cast<uHuman*>(t0));
                            sAIPawnTalkMgr::getInstance()->reqPawnTalk(pl_idx, msg_no);
                            mMsgCounter = getMsgWaitTime();
                        }
                        if (situation != 10) {
                            if (situation != 6) {
                                if (situation == 1) {
                                    mPawnTalkSituationFindPartyTimer = 0.0f;
                                    endPawnTalkSituationFindParty();
                                }
                            } else {
                                mPawnTalkSituationLvUpTimer = 0.0f;
                            }
                        } else {
                            mPawnTalkSituationRescueTimer = 0.0f;
                        }
                    } else {
                        cContextInterface::setPawnTalkSituationFlag(p_owner->mContextInterface.mpContextInstance, 18u, true);
                        cContextInterface::setPawnTalkSituationFlag(p_owner->mContextInterface.mpContextInstance, 17u, true);
                        u32 msg_no = sAIPawnTalkMgr::getInstance()->lotAIPawnTalkWord(static_cast<uDDOModel*>(t0), 19u);
                        if (msg_no != 0) {
                            s32 pl_idx = sGame::getInstance()->getPlayerMemberIndex(static_cast<uHuman*>(t0));
                            sAIPawnTalkMgr::getInstance()->reqPawnTalk(pl_idx, msg_no);
                            mMsgCounter = getMsgWaitTime();
                        }
                        if (situation != 10) {
                            if (situation != 6) {
                                if (situation == 1) {
                                    mPawnTalkSituationFindPartyTimer = 0.0f;
                                    endPawnTalkSituationFindParty();
                                }
                            } else {
                                mPawnTalkSituationLvUpTimer = 0.0f;
                            }
                        } else {
                            mPawnTalkSituationRescueTimer = 0.0f;
                        }
                    }
                }
            } else {
                switch (situation - 32u) {
                    case 0:
                    {
                        sAIPawnTalkMgr::getInstance()->mIsSituationInBaseArea = true;
                        u32 msg_no = sAIPawnTalkMgr::getInstance()->lotAIPawnTalkWord(static_cast<uDDOModel*>(t0), situation);
                        if (msg_no == 0) {
                            if (situation != 10) {
                                if (situation != 6) {
                                    if (situation == 1) {
                                        mPawnTalkSituationFindPartyTimer = 0.0f;
                                        endPawnTalkSituationFindParty();
                                    }
                                } else {
                                    mPawnTalkSituationLvUpTimer = 0.0f;
                                }
                            } else {
                                mPawnTalkSituationRescueTimer = 0.0f;
                            }
                        } else {
                            s32 pl_idx = sGame::getInstance()->getPlayerMemberIndex(static_cast<uHuman*>(t0));
                            sAIPawnTalkMgr::getInstance()->reqPawnTalk(pl_idx, msg_no);
                            mMsgCounter = getMsgWaitTime();
                            if (situation != 10) {
                                if (situation != 6) {
                                    if (situation == 1) {
                                        mPawnTalkSituationFindPartyTimer = 0.0f;
                                        endPawnTalkSituationFindParty();
                                    }
                                } else {
                                    mPawnTalkSituationLvUpTimer = 0.0f;
                                }
                            } else {
                                mPawnTalkSituationRescueTimer = 0.0f;
                            }
                        }
                        break;
                    }
                    case 1:
                    {
                        sAIPawnTalkMgr::getInstance()->mIsSituationInBaseArea = true;
                        u32 msg_no = sAIPawnTalkMgr::getInstance()->lotAIPawnTalkWord(static_cast<uDDOModel*>(t0), situation);
                        if (msg_no == 0) {
                            if (situation != 10) {
                                if (situation != 6) {
                                    if (situation == 1) {
                                        mPawnTalkSituationFindPartyTimer = 0.0f;
                                        endPawnTalkSituationFindParty();
                                    }
                                } else {
                                    mPawnTalkSituationLvUpTimer = 0.0f;
                                }
                            } else {
                                mPawnTalkSituationRescueTimer = 0.0f;
                            }
                        } else {
                            s32 pl_idx = sGame::getInstance()->getPlayerMemberIndex(static_cast<uHuman*>(t0));
                            sAIPawnTalkMgr::getInstance()->reqPawnTalk(pl_idx, msg_no);
                            mMsgCounter = getMsgWaitTime();
                            if (situation != 10) {
                                if (situation != 6) {
                                    if (situation == 1) {
                                        mPawnTalkSituationFindPartyTimer = 0.0f;
                                        endPawnTalkSituationFindParty();
                                    }
                                } else {
                                    mPawnTalkSituationLvUpTimer = 0.0f;
                                }
                            } else {
                                mPawnTalkSituationRescueTimer = 0.0f;
                            }
                        }
                        break;
                    }
                    case 4:
                    {
                        mPawnTalkSituationEmRage = true;
                        u32 msg_no = sAIPawnTalkMgr::getInstance()->lotAIPawnTalkWord(static_cast<uDDOModel*>(t0), 36u);
                        if (msg_no == 0) {
                            if (situation != 10) {
                                if (situation != 6) {
                                    if (situation == 1) {
                                        mPawnTalkSituationFindPartyTimer = 0.0f;
                                        endPawnTalkSituationFindParty();
                                    }
                                } else {
                                    mPawnTalkSituationLvUpTimer = 0.0f;
                                }
                            } else {
                                mPawnTalkSituationRescueTimer = 0.0f;
                            }
                        } else {
                            s32 pl_idx = sGame::getInstance()->getPlayerMemberIndex(static_cast<uHuman*>(t0));
                            sAIPawnTalkMgr::getInstance()->reqPawnTalk(pl_idx, msg_no);
                            mMsgCounter = getMsgWaitTime();
                            if (situation != 10) {
                                if (situation != 6) {
                                    if (situation == 1) {
                                        mPawnTalkSituationFindPartyTimer = 0.0f;
                                        endPawnTalkSituationFindParty();
                                    }
                                } else {
                                    mPawnTalkSituationLvUpTimer = 0.0f;
                                }
                            } else {
                                mPawnTalkSituationRescueTimer = 0.0f;
                            }
                        }
                        break;
                    }
                    case 5:
                    {
                        mPawnTalkSituationEmSwayd = true;
                        u32 msg_no = sAIPawnTalkMgr::getInstance()->lotAIPawnTalkWord(static_cast<uDDOModel*>(t0), 37u);
                        if (msg_no == 0) {
                            if (situation != 10) {
                                if (situation != 6) {
                                    if (situation == 1) {
                                        mPawnTalkSituationFindPartyTimer = 0.0f;
                                        endPawnTalkSituationFindParty();
                                    }
                                } else {
                                    mPawnTalkSituationLvUpTimer = 0.0f;
                                }
                            } else {
                                mPawnTalkSituationRescueTimer = 0.0f;
                            }
                        } else {
                            s32 pl_idx = sGame::getInstance()->getPlayerMemberIndex(static_cast<uHuman*>(t0));
                            sAIPawnTalkMgr::getInstance()->reqPawnTalk(pl_idx, msg_no);
                            mMsgCounter = getMsgWaitTime();
                            if (situation != 10) {
                                if (situation != 6) {
                                    if (situation == 1) {
                                        mPawnTalkSituationFindPartyTimer = 0.0f;
                                        endPawnTalkSituationFindParty();
                                    }
                                } else {
                                    mPawnTalkSituationLvUpTimer = 0.0f;
                                }
                            } else {
                                mPawnTalkSituationRescueTimer = 0.0f;
                            }
                        }
                        break;
                    }
                    case 6:
                    {
                        mPawnTalkSituationEmDown = true;
                        u32 msg_no = sAIPawnTalkMgr::getInstance()->lotAIPawnTalkWord(static_cast<uDDOModel*>(t0), 38u);
                        if (msg_no == 0) {
                            if (situation != 10) {
                                if (situation != 6) {
                                    if (situation == 1) {
                                        mPawnTalkSituationFindPartyTimer = 0.0f;
                                        endPawnTalkSituationFindParty();
                                    }
                                } else {
                                    mPawnTalkSituationLvUpTimer = 0.0f;
                                }
                            } else {
                                mPawnTalkSituationRescueTimer = 0.0f;
                            }
                        } else {
                            s32 pl_idx = sGame::getInstance()->getPlayerMemberIndex(static_cast<uHuman*>(t0));
                            sAIPawnTalkMgr::getInstance()->reqPawnTalk(pl_idx, msg_no);
                            mMsgCounter = getMsgWaitTime();
                            if (situation != 10) {
                                if (situation != 6) {
                                    if (situation == 1) {
                                        mPawnTalkSituationFindPartyTimer = 0.0f;
                                        endPawnTalkSituationFindParty();
                                    }
                                } else {
                                    mPawnTalkSituationLvUpTimer = 0.0f;
                                }
                            } else {
                                mPawnTalkSituationRescueTimer = 0.0f;
                            }
                        }
                        break;
                    }
                    case 13:
                    {
                        sAIPawnTalkMgr* t2 = sAIPawnTalkMgr::getInstance();
                        t2->mIsSituationTargetCore = false;
                        t2->mPawnTalknTargetCoreTimer = sAIPawnSys::getInstance()->getPawnPrmF32("TALK_CORE_INTERVAL", 17.453295f);
                        u32 msg_no = sAIPawnTalkMgr::getInstance()->lotAIPawnTalkWord(static_cast<uDDOModel*>(t0), 45u);
                        if (msg_no == 0) {
                            if (situation != 10) {
                                if (situation != 6) {
                                    if (situation == 1) {
                                        mPawnTalkSituationFindPartyTimer = 0.0f;
                                        endPawnTalkSituationFindParty();
                                    }
                                } else {
                                    mPawnTalkSituationLvUpTimer = 0.0f;
                                }
                            } else {
                                mPawnTalkSituationRescueTimer = 0.0f;
                            }
                        } else {
                            s32 pl_idx = sGame::getInstance()->getPlayerMemberIndex(static_cast<uHuman*>(t0));
                            sAIPawnTalkMgr::getInstance()->reqPawnTalk(pl_idx, msg_no);
                            mMsgCounter = getMsgWaitTime();
                            if (situation != 10) {
                                if (situation != 6) {
                                    if (situation == 1) {
                                        mPawnTalkSituationFindPartyTimer = 0.0f;
                                        endPawnTalkSituationFindParty();
                                    }
                                } else {
                                    mPawnTalkSituationLvUpTimer = 0.0f;
                                }
                            } else {
                                mPawnTalkSituationRescueTimer = 0.0f;
                            }
                        }
                        break;
                    }
                    default:
                    {
                        u32 msg_no = sAIPawnTalkMgr::getInstance()->lotAIPawnTalkWord(static_cast<uDDOModel*>(t0), situation);
                        if (msg_no == 0) {
                            if (situation != 10) {
                                if (situation != 6) {
                                    if (situation == 1) {
                                        mPawnTalkSituationFindPartyTimer = 0.0f;
                                        endPawnTalkSituationFindParty();
                                    }
                                } else {
                                    mPawnTalkSituationLvUpTimer = 0.0f;
                                }
                            } else {
                                mPawnTalkSituationRescueTimer = 0.0f;
                            }
                        } else {
                            s32 pl_idx = sGame::getInstance()->getPlayerMemberIndex(static_cast<uHuman*>(t0));
                            sAIPawnTalkMgr::getInstance()->reqPawnTalk(pl_idx, msg_no);
                            mMsgCounter = getMsgWaitTime();
                            if (situation != 10) {
                                if (situation != 6) {
                                    if (situation == 1) {
                                        mPawnTalkSituationFindPartyTimer = 0.0f;
                                        endPawnTalkSituationFindParty();
                                    }
                                } else {
                                    mPawnTalkSituationLvUpTimer = 0.0f;
                                }
                            } else {
                                mPawnTalkSituationRescueTimer = 0.0f;
                            }
                        }
                        break;
                    }
                }
            }
        }
    }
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

void cpPawnThink::updatePawnTalkSituationWait() {
    extern u32 getAIOwnerActionNo(uDDOModel& owner);
    uCharacter* pOwner = getOwnerUnitChr();
    if (pOwner == nullptr) {
        return;
    }
    getAIOwnerActionNo(*pOwner);
    if (!pOwner->isHuman()) {
        return;
    }
    uHuman* pHuman = static_cast<uHuman*>(pOwner);
    s32 orderNo = mActInter.mActInterIO.mAIRetActNoReq;
    if (pHuman->isFootWork() && orderNo == -1) {
        mPawnTalkSituationWaitCounter += pHuman->getDeltaTime();
        return;
    }
    mPawnTalkSituationWaitCounter = 0.0f;
    aStage* pStage = static_cast<sAreaExt*>(sArea::getInstance())->getCurrentStage();
    if (pStage != nullptr) {
        mPawnTalkSituationWaitFrame = sAIPawnTalkMgr::getInstance()->lotAIPawnTalkWaitFrame(pHuman, pStage->mStageType == 1 ? 7 : 8);
    }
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

bool cpPawnThink::checkUpdatePawnTalkSituationPinchL() {
    extern f32 getAIPawnHpRate(uCharacter&);
    extern bool isCurrentStageLobby();
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return false;
    }
    f32 rate = getAIPawnHpRate(*p_owner);
    if (rate <= 0.6f && !isCurrentStageLobby()) {
        return true;
    }
    cpOcdCtrl* p_ocd_ctrl = p_owner->getOcdCtrl();
    if (p_ocd_ctrl == nullptr) {
        return false;
    }
    if (p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_POISON)) {
        return true;
    }
    if (p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_SLOW)) {
        return true;
    }
    if (p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_SOFT_BODY)) {
        return true;
    }
    if (p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_OIL)) {
        return true;
    }
    if (p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_FIRE_DEF)) {
        return true;
    }
    if (p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_ICE_DEF)) {
        return true;
    }
    if (p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_ELECTRIC_DEF)) {
        return true;
    }
    if (p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_HOLY_DEF)) {
        return true;
    }
    if (p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_DARK_DEF)) {
        return true;
    }
    if (p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_PHYS_ATK)) {
        return true;
    }
    if (p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_PHYS_DEF)) {
        return true;
    }
    if (p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_MGC_ATK)) {
        return true;
    }
    if (p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_MGC_DEF)) {
        return true;
    }
    if (p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_WET)) {
        return true;
    }
    if (p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_SEAL)) {
        return true;
    }
    if (p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_BLIND)) {
        return true;
    }
    return false;
}

__attribute__((weak)) bool cpPawnThink::isPawnTalkSituation(u32 situation) {
    DDON_STUB("cpPawnThink::isPawnTalkSituation")
    return {};
}

bool cpPawnThink::isPawnTalkSituationHelp() {
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return false;
    }
    bool ret = false;
    cpOcdCtrl* p_ocd_ctrl = p_owner->getOcdCtrl();
    if (p_ocd_ctrl != nullptr) {
        if (p_ocd_ctrl->isOcdActive(4108) || p_ocd_ctrl->isOcdActive(4099) || p_ocd_ctrl->isOcdActive(4100) || p_ocd_ctrl->isOcdActive(4106) || p_ocd_ctrl->isOcdActive(4107)) {
            ret = true;
        } else {
            ret = p_ocd_ctrl->isOcdActive(4125);
        }
    }
    cpStateManager* p_stat = p_owner->getStateActionPtr();
    if (p_stat != nullptr) {
        ret = ret || p_stat->getStateNo() == 265;
    }
    return ret;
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

uCharacter* cpPawnThink::getMasterUnitChr() {
    uDDOModel* p_model = getMasterUnit();
    if (p_model == nullptr) {
        return nullptr;
    }
    if (!p_model->isCharacter()) {
        return nullptr;
    }
    uCharacter* p_chr = static_cast<uCharacter*>(p_model->cast(uCharacter::DTI));
    return p_chr;
}

bool cpPawnThink::isPawnJob10EnableSupCoolDown() {
    return !(mSpiritStoneSupIntervalTimer > 0.0f);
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

MtObject* cpPawnThink::MyDTI::newInstance() const {
    return new (16u) cpPawnThink;
}

template MtTypedArray<cPawnAIAction>::~MtTypedArray();

template MtTypedArray<rAIPawnActNoSwitch>::~MtTypedArray();

template MtTypedArray<rPawnAIAction>::~MtTypedArray();

template MtTypedArray<uCharacter>::~MtTypedArray();

