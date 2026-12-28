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
#include "cEnemyThink.h"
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
#include "rAISensor.h"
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

bool isAIPawnAnimal(uDDOModel& target);
bool isAIPawnNoFollowOcd(uDDOModel& target);
bool isAttackTargetCharacter(uDDOModel& owner, uDDOModel& target);
using cAIPawnActionGroupFlag = nDDOUtility::cBitSet<128>;
bool setTargetEnemyWeakGroupFlg(cAITargetInfoArray& target_array, cAIPawnActionGroupFlag& flg);
bool isAttackChanceToTargetEnemy(const cPrioThkIO& io);
bool isAIPawnTalkSituationFindPartyCharTarget(uCharacter& owner, uCharacter& target);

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

inline cpPawnThink::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpPawnThink::MyDTI cpPawnThink::DTI("cpPawnThink", &::cpComponent::DTI, 22016ul, 0u, 0u);

MtObject* cpPawnThink::MyDTI::newInstance() const {
    return new (16u) cpPawnThink;
}

void* cpPawnThink::operator new(size_t sz, u32 align) {
    return cpPawnThink::getAllocator()->memAlloc(sz, align, cpPawnThink::DTI.getID());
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

__attribute__((noinline)) cpPawnThink::~cpPawnThink() {
    DDON_STUB("cpPawnThink::~cpPawnThink")
    /* stub */
}

void cpPawnThink::setup() {
    cpComponent::setup();
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return;
    }
    cpRootComponent* pRootComponent = static_cast<cpRootComponent*>(getRootComponent());
    if (pRootComponent != nullptr) {
        pRootComponent->compMoveAfter.add(this, &cpPawnThink::compMoveAfter, "");
    }
    cContextInterface& context = p_owner->getContextInterface();
    loadAISensor(*p_owner);
    rPawnAIAction* p_pawn_act = static_cast<rPawnAIAction*>(sArchiveManager::getInstance()->createRes("pawn", "RES_ID_PWACT_TBL", 1, false));
    addResActInterTable(p_pawn_act);
    if (p_pawn_act != nullptr) { p_pawn_act->release(); }
    rPriorityThink* p_prio_think = static_cast<rPriorityThink*>(sArchiveManager::getInstance()->createRes("pawn", "RES_ID_PRIOTHINK", 1, false));
    setResPrioThink(p_prio_think);
    if (p_prio_think != nullptr) { p_prio_think->release(); }
    mcThink.setMtObj(p_owner);
    mcThink.m_pUserChkFunc = &cEnemyThinkName::cEnemyThink::castUserFunc;
    mcThink.m_pUserFunc = &cEnemyThinkName::cEnemyThink::castUserFuncExec;
    mcThink.m_pTargetFunc = &cpPawnThink::setTargetThinkMgr;
    mcThink.setThinkTbl(0, true);
    mcThink.setResetThinkTbl(0);
    mcThink.setMainThinkTbl(0);
    mcEvaluation.setMyObject(p_owner);
    rAIPawnActNoSwitch* p_pasw = static_cast<rAIPawnActNoSwitch*>(sArchiveManager::getInstance()->createRes("pawn", "RES_ID_PWACSW00", 1, false));
    addAIPawnActNoSwitchRes(p_pasw);
    if (p_pasw != nullptr) { p_pasw->release(); }
    p_pasw = nullptr;
    switch (context.getJob()) {
    case 1: p_pasw = static_cast<rAIPawnActNoSwitch*>(sArchiveManager::getInstance()->createRes("pawn", "RES_ID_PWATSW01", 1, false)); break;
    case 2: p_pasw = static_cast<rAIPawnActNoSwitch*>(sArchiveManager::getInstance()->createRes("pawn", "RES_ID_PWATSW02", 1, false)); break;
    case 3: p_pasw = static_cast<rAIPawnActNoSwitch*>(sArchiveManager::getInstance()->createRes("pawn", "RES_ID_PWATSW03", 1, false)); break;
    case 4: p_pasw = static_cast<rAIPawnActNoSwitch*>(sArchiveManager::getInstance()->createRes("pawn", "RES_ID_PWATSW04", 1, false)); break;
    case 5: p_pasw = static_cast<rAIPawnActNoSwitch*>(sArchiveManager::getInstance()->createRes("pawn", "RES_ID_PWATSW05", 1, false)); break;
    case 6: p_pasw = static_cast<rAIPawnActNoSwitch*>(sArchiveManager::getInstance()->createRes("pawn", "RES_ID_PWATSW06", 1, false)); break;
    case 7: p_pasw = static_cast<rAIPawnActNoSwitch*>(sArchiveManager::getInstance()->createRes("pawn", "RES_ID_PWATSW07", 1, false)); break;
    case 8: p_pasw = static_cast<rAIPawnActNoSwitch*>(sArchiveManager::getInstance()->createRes("pawn", "RES_ID_PWATSW08", 1, false)); break;
    case 9: p_pasw = static_cast<rAIPawnActNoSwitch*>(sArchiveManager::getInstance()->createRes("pawn", "RES_ID_PWATSW09", 1, false)); break;
    case 10: p_pasw = static_cast<rAIPawnActNoSwitch*>(sArchiveManager::getInstance()->createRes("pawn", "RES_ID_PWATSW10", 1, false)); break;
    }
    addAIPawnActNoSwitchRes(p_pasw);
    if (p_pasw != nullptr) { p_pasw->release(); }
    mPawnTalkSituationWaitFrame = MtRandom::getInstance().randomF32() * 2.0f * 30.0f + 180.0f;
    cpActionManager* p_act_mgr = p_owner->getActMgrPtr();
    if (p_act_mgr != nullptr) {
        p_act_mgr->callbackChangeAction.add(this, &cpPawnThink::callbackChangeActionPawnThink, "");
    }
    mThinkStartRealPos = sWorldOffset::getInstance()->getRealPos(p_owner->getWorldPos());
}

__attribute__((weak)) void cpPawnThink::compMoveAfter() {
    DDON_STUB("cpPawnThink::compMoveAfter")
    /* stub */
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

bool cpPawnThink::setTargetThinkMgr(const kTHINKDATA& tbl, MtObject* pMtObj, cThinkMgrName::cThinkMgr* pThinkMgr, u32 targetDataIdx) {
    if (pMtObj == nullptr) {
        return false;
    }
    uDDOModel* p_owner = static_cast<uDDOModel*>(pMtObj->cast(uDDOModel::DTI));
    if (p_owner == nullptr) {
        return false;
    }
    cpPawnThink* p_pawn_think = p_owner->getPawnThinkPtr();
    if (p_pawn_think == nullptr) {
        return false;
    }
    if (targetDataIdx >= 23) {
        return false;
    }
    cThinkMgrName::cThinkMgrTargetData* p_target_data = pThinkMgr->mTargetMgr.getpTargetData(targetDataIdx);
    uDDOModel* p_dd_target = nullptr;
    MtObject* p_target = p_target_data->mpTargetChar;
    MtVector3 target_pos(p_target_data->mTargetPos);
    if (p_target != nullptr) {
        p_dd_target = static_cast<uDDOModel*>(p_target->cast(uDDOModel::DTI));
        if (p_dd_target != nullptr) {
            target_pos = p_dd_target->getWorldPos();
        }
    }
    p_pawn_think->mpThinkMgrTarget = p_dd_target;
    p_pawn_think->mThinkMgrTargetRealPos = sWorldOffset::getInstance()->getRealPos(target_pos);
    p_owner->setTarget(p_dd_target);
    return true;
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

void cpPawnThink::callbackChangeActionPawnThink(cpActionManager* pAct) {
    if (!isActive()) {
        return;
    }
    mActChgCount = mActChgCount + 1;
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

__attribute__((weak)) void cpPawnThink::moveActInterfaceResult() {
    DDON_STUB("cpPawnThink::moveActInterfaceResult")
    /* stub */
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

__attribute__((weak)) void cpPawnThink::updateEnemyListTargetForPlayer() {
    DDON_STUB("cpPawnThink::updateEnemyListTargetForPlayer")
    /* stub */
}

void cpPawnThink::updatePartyListForEnemy() {
    uDDOModel* p_owner = static_cast<uDDOModel*>(getOwner());
    if (p_owner == nullptr) {
        return;
    }
    mPartyList.moveAITargetInfoArray(p_owner->getDeltaTime());
    u32 num = sEnemyManager::getInstance()->getUnitNum();
    for (u32 i = 0; i < num; i++) {
        uDDOModel* p_em = sEnemyManager::getInstance()->getUnit<uDDOModel>(i);
        if (p_em == nullptr) {
            continue;
        }
        if (p_em->isDead()) {
            continue;
        }
        if (!p_em->isHumanEnemy()) {
            continue;
        }
        uHumanEnemy* pHmEm = static_cast<uHumanEnemy*>(p_em);
        if (pHmEm->getThinkMode() != 1) {
            return;
        }
        if (nDDOMath::isInSideXZ(p_owner->getWorldPos(), p_em->getWorldPos(), 3500.0f, -1.0f)) {
            mPartyList.addInfoUnit(p_em, 30.0f, 1000.0f, false);
        }
    }
}

void cpPawnThink::updateEnemyListTargetForEnemyEnv() {
    bool isAttackTargetCharacter(uDDOModel& owner, uDDOModel& target);
    uDDOModel* p_owner = static_cast<uDDOModel*>(getOwner());
    if (p_owner == nullptr) {
        return;
    }
    
    mEnemyList.moveAITargetInfoArray(p_owner->getDeltaTime());
    mcEvaluation.deleteCategory(cEvaluationName::cEvaluationPoint::CAT_ENEMY_SENSER);
    
    cpAISensor* p_sensor = p_owner->getAISensorPtr();
    if (p_sensor == nullptr) {
        return;
    }
    
    if (mThinkBattleStatus == 1) {
        p_sensor->setActiveGroupOnly(2);
    } else {
        p_sensor->setActiveGroupOnly(1);
    }
    
    cAISensorGetParam param;
    MtTypedArray<uDDOModel> enemys;
    param.setCategory(1);
    p_sensor->searchSensor(enemys, param);
    
    u32 senser_num = enemys.length();
    for (u32 i = 0; i < senser_num; i++) {
        uCharacter* p_chara = static_cast<uCharacter*>(enemys[i]);
        if (p_chara == nullptr) {
            continue;
        }
        if (!isAttackTargetCharacter(*p_owner, *p_chara)) {
            continue;
        }
        mcEvaluation.addEvaluation(
            p_chara,
            cEvaluationName::cEvaluationPoint::CAT_ENEMY_SENSER,
            1.0f,
            0.0f,
            true,
            true,
            0.0f,
            false);
    }
    
    for (u32 i = 0; i < cEvaluationName::cEvaluation::EVADATALIST_MAX; i++) {
        cEvaluationName::cEvaluationData& eva_data = mcEvaluation.mEvaList[i];
        if (eva_data.mpObject == nullptr) {
            continue;
        }
        if (!eva_data.mEnable) {
            continue;
        }
        u32 total_eva_pt = 0;
        for (u32 l = 0; l < cEvaluationName::cEvaluationData::POINTLIST_MAX; l++) {
            cEvaluationName::cEvaluationPoint& eva_pt = eva_data.mEvaPointList[l];
            if (!eva_pt.mEnable) {
                continue;
            }
            total_eva_pt += eva_pt.mAddValue;
            total_eva_pt += eva_data.mNeverAddValue;
        }
        if (total_eva_pt > 0) {
            mEnemyList.addInfoUnit(eva_data.mpObject, 300.0f, 1000.0f, false);
        }
    }
}

void cpPawnThink::updateEnemyListTargetForEnemyNoEnv() {
    extern bool isAttackTargetCharacter(uDDOModel& owner, uDDOModel& target);
    uDDOModel* p_owner = static_cast<uDDOModel*>(getOwner());
    if (p_owner == nullptr) {
        return;
    }
    mEnemyList.moveAITargetInfoArray(p_owner->getDeltaTime());
    cpAISensor* p_sensor = p_owner->getAISensorPtr();
    if (p_sensor == nullptr) {
        return;
    }
    if (mThinkBattleStatus == 1) {
        p_sensor->setActiveGroupOnly(2);
    } else {
        p_sensor->setActiveGroupOnly(1);
    }
    cAISensorGetParam param;
    MtTypedArray<uDDOModel> enemys;
    param.setCategory(1);
    p_sensor->searchSensor(enemys, param);
    u32 senser_num = enemys.length();
    for (u32 i = 0; i < senser_num; i++) {
        uCharacter* p_chara = static_cast<uCharacter*>(enemys[i]);
        if (p_chara == nullptr) {
            continue;
        }
        if (!isAttackTargetCharacter(*p_owner, *p_chara)) {
            continue;
        }
        mEnemyList.addInfoUnit(p_chara, 300.0f, 1000.0f, false);
    }
}

void cpPawnThink::updateAnimalList() {
    bool isAttackTargetCharacter(uDDOModel& owner, uDDOModel& target);
    bool isAIPawnAnimal(uDDOModel& target);
    
    uDDOModel* p_owner = static_cast<uDDOModel*>(this->getOwner());
    if (p_owner == nullptr) {
        return;
    }
    
    uDDOModel* p_master = getMasterUnit();
    if (p_master == nullptr) {
        return;
    }
    
    mAnimalList.moveAITargetInfoArray(p_owner->getDeltaTime());
    
    if (mIsPawnRotateNoEnableFrame) {
        cpAISensor* p_sensor = p_owner->getAISensorPtr();
        if (p_sensor == nullptr) {
            return;
        }
    
        cAISensorGetParam param;
        MtTypedArray<uDDOModel> enemys;
        param.setCategory(2);
        param.setOwnerDTI(&uCharacter::DTI);
        p_sensor->searchSensor(enemys, param);
    
        u32 num = enemys.length();
        for (u32 i = 0; i < num; i++) {
            uCharacter* p_chara = static_cast<uCharacter*>(enemys[i]);
            if (p_chara == nullptr) {
                continue;
            }
            if (!isAIPawnAnimal(*p_chara)) {
                continue;
            }
            if (!isAttackTargetCharacter(*p_owner, *p_chara)) {
                continue;
            }
            mAnimalList.addInfoUnit(p_chara, 300.0f, 1000.0f, false);
        }
    }
    if (!mIsEnableAnimalCoop) {
            uDDOModel* p_pl_target = sAIPawnSys::getInstance()->getPawnOwnerTarget();
            if (p_pl_target != nullptr && isAIPawnAnimal(*p_pl_target)) {
                mIsEnableAnimalCoop = true;
            }
    } else {
        if (mAnimalList.length() == 0) {
            mIsEnableAnimalCoop = false;
        }
    }
}

void cpPawnThink::updateOmList() {
    uDDOModel* p_owner = static_cast<uDDOModel*>(getOwner());
    if (p_owner == nullptr) {
        return;
    }
    
    mOmList.moveAITargetInfoArray(p_owner->getDeltaTime());
    
    if (!mIsPawnRotateNoEnableFrame) {
        return;
    }
    cpAISensor* p_sensor = p_owner->getAISensorPtr();
    if (p_sensor == nullptr) {
        return;
    }
    
    MtTypedArray<cGeneralPoint> om_array;
    cAISensorGetParam param;
    param.setCategory(3);
    param.setCheckOption(cAISensorGetParam::AISENSOR_CHECK_OPTION_IGNORE_TARGET_SCR_COLLITION);
    p_sensor->searchSensor(om_array, param);
    
    u32 num = om_array.length();
    for (u32 i = 0; i < num; i++) {
        cGeneralPoint* p_gp = om_array[i];
        mOmList.addInfoPoint(p_gp, 30.0f, 1000.0f, false);
    }
}

void cpPawnThink::updateBattleStatusThinkMode() {
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return;
    }
    if (!p_owner->isEnable()) {
        mcThink.setUserFlg(3, false);
        mcThink.setUserFlg(4, false);
        return;
    }
    moveThinkMgrThinkMode();
    u32 mode_st = p_owner->getThinkMode();
    u32 btl_st = mode_st != 0;
    mThinkBattleStatusOld = mThinkBattleStatus;
    mThinkBattleStatus = btl_st;
    mcThink.setUserFlg(0, btl_st == 0);
    mcThink.setUserFlg(2, btl_st != 0);
    p_owner->checkReturnTerritory(false);
    mcThink.setUserFlg(31, p_owner->isReturnTerritoryFlag());
    cpStateManager* p_stat = p_owner->getStateActionPtr();
    if (p_stat != nullptr) {
        u32 state_no = p_stat->getStateNo();
        mcThink.setUserFlg(3, state_no == 270);
        mcThink.setUserFlg(4, state_no == 271);
    }
}

void cpPawnThink::updateNoticeGrid() {
    bool searchAIPawnPartyShl(MtTypedArray<uShlBase>& dst, u32 shlId, cAITargetInfoArray* pPartyArray);
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return;
    }
    u32 my_hit_group = this->mCtrlFlag.check(CTRL_IS_TARGET_PL);
    cAIGrid* p_notice_grid = this->mpNoticeGrid;
    if (p_notice_grid == nullptr) {
        return;
    }
    p_notice_grid->clearGrid();
    p_notice_grid->moveGridCenter(p_owner->getWorldPos(), false);
    s32 num = sAIPawnNotice::getInstance()->getRefNodeNum();
    for (s32 i = 0; i < num; i++) {
        const cHitNode* p_node = sAIPawnNotice::getInstance()->getRefNode(i);
        if (p_node == nullptr) {
            continue;
        }
        cpObjCollisionBase* p_col = p_node->getObjCollision();
        if (p_col == nullptr) {
            continue;
        }
        u32 hit_gorup = p_col->getHitGroup();
        if (my_hit_group == hit_gorup) {
            continue;
        }
        const cCollNode* p_col_node = p_node->getCollNode();
        if (p_col_node == nullptr) {
            continue;
        }
        s32 node_flag = p_col_node->mColNodeFlag & 7;
        cNodeGeomIterator it_geom;
        for (it_geom.begin(p_node); !it_geom.isEnd(); it_geom.next()) {
            const cHitGeom* p_geom = it_geom.getGeom();
            if (p_geom == nullptr) {
                continue;
            }
            const MtSphere* p_sphere = p_geom->getSphere();
            if (p_sphere != nullptr) {
                p_notice_grid->setGridValue(node_flag, 0.0f, *p_sphere, 4);
                continue;
            }
            const MtCapsule* p_capsule = p_geom->getCapsule();
            if (p_capsule != nullptr) {
                p_notice_grid->setGridValue(node_flag, 0.0f, *p_capsule, 4);
            }
        }
    }
    MtTypedArray<uShlBase> shl_array;
    if (searchAIPawnPartyShl(shl_array, nShlBase::SHL_ID_JOB05_CS11, &this->mPartyList)) {
        for (u32 i = 0; i < shl_array.length(); i++) {
            uShlBase* pShl = shl_array.at(i);
            if (pShl == nullptr) {
                continue;
            }
            if (pShl->getOwner() == nullptr || !pShl->getOwner()->isHuman()) {
                continue;
            }
            uHuman* pHuman = static_cast<uHuman*>(pShl->getOwner());
            f32 radius = (pHuman->getCustomSkillLvJob(nHuman::JOB_ID_05, nHuman::CUSTOM_SKILL_ID_11) > nHuman::HM_SKILL_LV_05) ? 300.0f : 200.0f;
            p_notice_grid->setGridValue(0, 0.0f, MtSphere(pShl->getWorldPos(), radius), 0);
        }
    }
    if (this->mActInter.mActInterIO.mAiRetUseNoAvoidPos && this->mUseNoAvoidNum < 10) {
        this->mNoAvoidPos[this->mUseNoAvoidNum] = sWorldOffset::getInstance()->getRealPos(this->mActInter.mActInterIO.mAIRetNoAvoidPos);
        this->mUseNoAvoidNum++;
    }
    for (u32 i = 0; i < this->mUseNoAvoidNum; i++) {
        MtVector3 pos = sWorldOffset::getInstance()->getOffsetPos(this->mNoAvoidPos[i]);
        p_notice_grid->setGridValue(1, 0.0f, 100.0f, 0.0f, pos, 4);
    }
}

void cpPawnThink::updateGridDisableTrace() {
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return;
    }
    MtVector3 owner_pos = p_owner->getWorldPos();
    cAIGrid* p_trace_grid = mpTraceDisableGrid;
    if (p_trace_grid == nullptr) {
        return;
    }
    p_trace_grid->clearGrid();
    p_trace_grid->moveGridCenter(owner_pos, false);
    cGeneralPointIterator iter;
    iter.categoryFlag().set(2);
    for (iter.toBegin(); !iter.isEnd(); iter.toNext()) {
        cGeneralPoint* p_gp = iter.getGeneralPoint();
        if (p_gp == nullptr) {
            continue;
        }
        if (!nDDOMath::isInSideXZ(p_gp->mPos, owner_pos, 2000.0f + p_gp->mRadius, -1.0f)) {
            continue;
        }
        if (owner_pos.y < p_gp->mPos.y - p_gp->mRadius - 200.0f) {
            continue;
        }
        p_trace_grid->setGridValue(TRACE_DISABLE_EM, 0.0f, p_gp->mRadius, 0.0f, p_gp->mPos, 0);
    }
    cAIGrid* p_notice_grid = mpNoticeGrid;
    if (p_notice_grid != nullptr) {
        p_trace_grid->onGrid(*p_notice_grid, TRACE_DISABLE_EM);
    }
    u32 num = sOmManager::getInstance()->getAtkOmPosNum();
    for (u32 i = 0; i < num; i++) {
        const MtVector3 pos = sOmManager::getInstance()->getAtkOmPosNum(i);
        p_trace_grid->setGridValue(TRACE_DISABLE_OM, 0.0f, 150.0f, 0.0f, pos, 0);
    }
}

void cpPawnThink::updateDangerGrid() {
    bool isAIPawnOnActiveCircleSaint(uCharacter& target);
    bool isAIPawnOnActiveCircleShift(uCharacter& target);
    bool isAIPawnOnActiveField(uCharacter& target);
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return;
    }
    cAIGrid* p_danger_grid = mpDangerGrid;
    if (p_danger_grid == nullptr) {
        return;
    }
    p_danger_grid->clearGrid();
    p_danger_grid->moveGridCenter(p_owner->getWorldPos(), false);
    bool is_add_size = false;
    f32 add_size_20_xx;
    f32 add_size_00_12;
    f32 add_size_12_20;
    if (isAIPawnOnActiveCircleShift(*p_owner)) {
        add_size_20_xx = 0.0f;
        add_size_12_20 = 0.0f;
        add_size_00_12 = 0.0f;
    } else {
        is_add_size = isAIPawnOnActiveField(*p_owner) || isAIPawnOnActiveCircleSaint(*p_owner);
        add_size_20_xx = sAIPawnSys::getInstance()->getPawnPrmF32("DNG_ADD_00_12", 400.0f);
        add_size_00_12 = sAIPawnSys::getInstance()->getPawnPrmF32("DNG_ADD_12_20", 500.0f);
        add_size_12_20 = sAIPawnSys::getInstance()->getPawnPrmF32("DNG_ADD_20_XX", 750.0f);
    }
    u32 num = mEnemyList.length();
    for (u32 i = 0; i < num; i++) {
        uCharacter* p_chara = mEnemyList.getHitUnit<uCharacter>(i);
        if (p_chara == nullptr) {
            continue;
        }
        cpAIPawnEmChecker* p_cheker = p_chara->mpAIPawnEmChecker;
        if (p_cheker == nullptr) {
            continue;
        }
        f32 distance = p_cheker->getDistance();
        if (is_add_size) {
            if (distance > 20.0f) {
                distance += add_size_20_xx;
            } else if (distance < 12.0f) {
                distance += add_size_00_12;
            } else {
                distance += add_size_12_20;
            }
        }
        p_danger_grid->setGridValue(100, 0.0f, distance, 0.0f, p_chara->getWorldPos(), 2);
    }
}

void cpPawnThink::updateHealingArrowGrid() {
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return;
    }
    MtVector3 owner_pos = p_owner->getWorldPos();
    cAIGrid* p_trace_grid = mpHealingArrowGruid;
    if (p_trace_grid == nullptr) {
        return;
    }
    p_trace_grid->clearGrid();
    p_trace_grid->moveGridCenter(owner_pos, false);
    cGeneralPointIterator iter;
    iter.categoryFlag().set(1);
    for (iter.toBegin(); !iter.isEnd(); iter.toNext()) {
        cGeneralPoint* p_gp = iter.getGeneralPoint();
        if (p_gp == nullptr) {
            continue;
        }
        if (!nDDOMath::isInSideXZ(p_gp->mPos, owner_pos, p_gp->mRadius + 2000.0f, -1.0f)) {
            continue;
        }
        if (p_gp->getBaseModelOwner() == p_owner) {
            continue;
        }
        p_trace_grid->setGridValue(1, 0.0f, p_gp->mRadius + 20.0f, 0.0f, p_gp->mPos, 0);
    }
}

__attribute__((weak)) void cpPawnThink::updateStateCounter() {
    DDON_STUB("cpPawnThink::updateStateCounter")
    /* stub */
}

void cpPawnThink::updateNoMove() {
    u32 getAIOwnerActionNo(uDDOModel& owner);
    uDDOModel* p_owner = static_cast<uDDOModel*>(getOwner());
    if (p_owner == nullptr) {
        return;
    }
    cpPathFinding* p_path_finding = p_owner->getPathFindingPtr();
    if (p_path_finding == nullptr) {
        return;
    }
    cpInput* p_input = p_owner->getInputPtr();
    if (p_input == nullptr) {
        return;
    }
    cpInput::stMoveInfo mv_info = p_input->mMoveInfo;
    if (mv_info.type == cpInput::MV_NONE) {
        clearNoMoveParams();
        return;
    }
    bool no_move_exist = mActInter.mActInterIO.mAIRetUseTrace;
    if (!no_move_exist && mActInter.mActInterIO.mAIReqTraceRet != 3) {
        clearNoMoveParams();
        return;
    }
    if ((p_owner->mObjStatus & 1) == 0) {
        clearNoMoveParams();
        return;
    }
    if (mNoMoveOldUseTrace != no_move_exist) {
        clearNoMoveParams();
        return;
    }
    if (mNoUseMoveNoJump) {
        mNoUseMoveNoJump = false;
        clearNoMoveParams();
        return;
    }
    MtVector3 owner_real_pos = sWorldOffset::getInstance()->getRealPos(p_owner->getWorldPos());
    f32 no_move_distance_sq = mNoMoveDistance * mNoMoveDistance;
    f32 no_move_frame = mNoMoveInterval;
    MtVector3 no_move_target_real_pos = p_path_finding->mOldTargetRealPos;
    if (mNoMoveFrame <= 0.0f) {
        mNoMoveTgtRealPosOld = no_move_target_real_pos;
        mNoMoveOwnerAngleOld = mv_info.angle;
    } else {
        MtVector3 tgt_diff = mNoMoveTgtRealPosOld - no_move_target_real_pos;
        f32 angle_sub = fabsf(nDDOMath::getRadianDifference(mNoMoveOwnerAngleOld, mv_info.angle));
        if (angle_sub > 1.0471977f && tgt_diff.lengthSq() > no_move_distance_sq) {
            mNoMoveOwnerRealPosOld = owner_real_pos;
            mNoMoveFrame = 0.0f;
            mNoMoveTgtRealPosOld = no_move_target_real_pos;
            mNoMoveOwnerAngleOld = mv_info.angle;
        }
    }
    f32 rate = (mv_info.type == cpInput::MV_WALK) ? 0.5f : 1.0f;
    u32 act_no = getAIOwnerActionNo(*p_owner);
    if (act_no == nHuman::ACT_DASH_STOP) {
        rate = 0.0f;
    }
    mNoMoveFrame += p_owner->getDeltaTime() * rate;
    if (mNoMoveFrame > no_move_frame) {
        MtVector3 diff = owner_real_pos - mNoMoveOwnerRealPosOld;
        if (diff.lengthSq() < no_move_distance_sq) {
            mNoMoveCheckCnt++;
        } else {
            mNoMoveCheckCnt = 0;
        }
        mNoMoveOwnerRealPosOld = owner_real_pos;
        mNoMoveFrame = 0.0f;
    }
    if (mNoMoveCheckCnt >= mNoMoveCheckOnCnt) {
        mNoMoveOnFrame += p_owner->getDeltaTime();
    } else {
        mNoMoveOnFrame = 0.0f;
    }
}

void cpPawnThink::movePawnOrder() {
    mPawnTalkSituationOrderSuccess = false;
    mPawnTalkSituationOrderFailed = false;
    mAIPawnOrderCancel = false;
    
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return;
    }
    
    for (u32 i = 0; i < 3; i++) {
        f32 count = mAIPawnOrderArrayCounter[i];
        if (count <= 0.0f) {
            continue;
        }
        u32 order_id = mAIPawnOrderArray[i];
        cAIPawnOrderParam* p_req_order = sAIPawnSys::getInstance()->getPawnOrderFormId(order_id);
        if (p_req_order != nullptr && p_req_order->isOrderFlag(32768)) {
            if (mThinkBattleStatus == 1) {
                continue;
            }
        }
        count -= p_owner->getDeltaTime();
        if (count <= 0.0f) {
            count = 0.0f;
        }
        mAIPawnOrderArrayCounter[i] = count;
    }
    
    for (u32 i = 0; i < 3; i++) {
        u32 order_id = mAIPawnOrderArray[i];
        if (order_id == 0) {
            continue;
        }
        f32 count = mAIPawnOrderArrayCounter[i];
        if (!isPawnOrderEnd(order_id, count)) {
            continue;
        }
        clearPawnOrderGroup(i);
        if (i == 1) {
            mIsOrderActionEnd = false;
        }
        cAIPawnOrderParam* p_req_order = sAIPawnSys::getInstance()->getPawnOrderFormId(order_id);
        if (p_req_order == nullptr) {
            continue;
        }
        if (p_req_order->isOrderFlag(16)) {
            mReqActInterReset = true;
        }
        if (p_req_order->mOrderType == 2) {
            mpAIPawnOrderTarget = nullptr;
        }
    }
    
    bool order_success = false;
    bool order_failed = false;
    for (u32 i = 0; i < 3; i++) {
        u32 req_order = mAIPawnOrderArrayReq[i];
        if (req_order == 0) {
            continue;
        }
        cAIPawnOrderParam* p_req_order = sAIPawnSys::getInstance()->getPawnOrderFormId(req_order);
        if (p_req_order == nullptr) {
            continue;
        }
        u32 act_order = mAIPawnOrderArray[i];
        if (p_req_order->mOrderType != 2 && req_order == act_order) {
            mAIPawnOrderArrayCounter[i] = p_req_order->mEnableFrame;
            if (i == 1) {
                mIsOrderActionEnd = false;
            }
            continue;
        }
        if (p_req_order->mOrderType == 3 && act_order == 0) {
            continue;
        }
        if (isPawnOrderFailed(req_order, mpAIPawnOrderTargetReq)) {
            order_failed = true;
            continue;
        }
        if (p_req_order->mOrderType == 3) {
            clearPawnOrderGroup(i);
            mAIPawnOrderCancel = true;
        } else {
            mAIPawnOrderArray[i] = req_order;
            mAIPawnOrderArrayCounter[i] = p_req_order->mEnableFrame;
            if (p_req_order->mOrderType == 2) {
                mpAIPawnOrderTarget = mpAIPawnOrderTargetReq;
            }
        }
        if ((mActInter.mActInterIO.mInParam.mActionRequestFlag & 0x400) != 0) {
            if (p_req_order->mOrderType == 3 || p_req_order->isOrderFlag(64)) {
                mReqActInterReset = true;
            }
        }
        cAIPawnOrderParam* p_now_order = sAIPawnSys::getInstance()->getPawnOrderFormId(act_order);
        if (p_now_order != nullptr && p_now_order->isOrderFlag(16)) {
            mReqActInterReset = true;
        }
        if (isPawnOrderResetAction(req_order, mpAIPawnOrderTargetReq)) {
            f32 rnd = MtRandom::getInstance().randomF32();
            if (rnd < 0.3f) {
                mReqActInterReset = true;
            } else if (rnd < 0.7f) {
                mActInterResetYoyakuTimer = sAIPawnSys::getInstance()->getPawnPrmF32("ORDER_ACT_CANCEL_1", 15.0f);
            } else {
                mActInterResetYoyakuTimer = sAIPawnSys::getInstance()->getPawnPrmF32("ORDER_ACT_CANCEL_2", 30.0f);
            }
        }
        order_success = true;
        if (i == 1) {
            mIsOrderActionEnd = false;
        }
    }
    
    if (isPawnALiveStatus()) {
        mPawnTalkSituationOrderSuccess = order_success;
        mPawnTalkSituationOrderFailed = order_failed;
    }
}

void cpPawnThink::movePrioThink() {
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return;
    }
    if (mStandOffFrame > 0.0f) {
        if (::isAttackChanceToTargetEnemy(mPrioThinkIO)) {
            mStandOffFrame = 0.0f;
        } else {
            mStandOffFrame -= p_owner->getDeltaTime();
        }
    }
    movePrioThinkArrowChange(p_owner);
    movePrioThinkCureArrow(p_owner);
    movePrioThinkMedalChange(p_owner);
    movePrioThinkSpiritSupCoolDown(p_owner);
    movePrioThinkErosionRescue(p_owner);
    if (mActInter.isActInterEndOrBreak()) {
        if (mActInter.isActInterEnd() && mDoActEndStandOffFrame > 0.0f) {
            mStandOffFrame = mDoActEndStandOffFrame;
            if (::isAttackChanceToTargetEnemy(mPrioThinkIO)) {
                mStandOffFrame = 0.0f;
                mStandOffZeroCount++;
            } else {
                f32 rnd = MtRandom::getInstance().randomF32();
                bool flg = rnd > 0.8 - mStandOffZeroCount * 0.2;
                if (flg) {
                    mStandOffZeroCount = 0;
                } else {
                    mStandOffFrame = 0.0f;
                    mStandOffZeroCount++;
                }
            }
            if (mStandOffFrame > 1.1920929e-07f) {
                cpOcdCtrl* p_ocd_ctrl = p_owner->getOcdCtrl();
                if (p_ocd_ctrl != nullptr && p_ocd_ctrl->isOcdActive(0x1010)) {
                    mStandOffFrame += 60.0f;
                }
            }
        }
        mPrioThinkIO.resetResultNowThink();
    }
    rPriorityThink* p_res = mpPrioThink.getResPtr();
    if (p_res == nullptr) {
        return;
    }
    mPrioThinkIO.mAIActions.erase();
    u32 num = mActInterEnableArray.length();
    for (u32 i = 0; i < num; i++) {
        cPawnAIAction* p_act = mActInterEnableArray[i];
        if (p_act != nullptr) {
            mPrioThinkIO.mAIActions.add(p_act);
        }
    }
    for (u32 i = 0; i < 46; i++) {
        if (isPawnTalkSituation(i)) {
            mPrioThinkIO.mAIPawnTalkSituationFlag.set(i);
        } else {
            mPrioThinkIO.mAIPawnTalkSituationFlag.off(i);
        }
    }
    MtVector3 base_follow_real_pos;
    u32 follow_type = mThinkBattleStatus == 1 ? 2 : 1;
    calcFollowArea(&base_follow_real_pos, &mPrioThinkIO.mBaseFollowAreaAngle, &mPrioThinkIO.mBaseFollowAreaEnable, &mPrioThinkIO.mBaseFollowAreaTarget, follow_type);
    mPrioThinkIO.mBaseFollowAreaOfsPos = sWorldOffset::getInstance()->getOffsetPos(base_follow_real_pos);
    if (mThinkBattleStatus == 1) {
        ::setTargetEnemyWeakGroupFlg(mEnemyList, mTgtEnemyWeakGroupFlag);
    } else {
        mTgtEnemyWeakGroupFlag.clear();
    }
    mPrioThinkIO.mThinkBattleStatus = mThinkBattleStatus;
    mPrioThinkIO.mStandOffTime = mStandOffFrame;
    mPrioThinkIO.mpMasterCharacter = getMasterUnitChr();
    mPrioThinkIO.mpPartyInfoArray = &mPartyList;
    mPrioThinkIO.mpEnemyInfoArray = &mEnemyList;
    mPrioThinkIO.mpAnimalInfoArray = &mAnimalList;
    mPrioThinkIO.mpOmInfoArray = &mOmList;
    mPrioThinkIO.mpNpc = mpNpc;
    mPrioThinkIO.mpGridNotice = mpNoticeGrid;
    mPrioThinkIO.mpGridDanger = mpDangerGrid;
    mPrioThinkIO.mpCheckHitUnit = getCheckHitUnit();
    *mPrioThinkIO.mPrioThkOtherFlag.toArrayPtr() = 0;
    mPrioThinkIO.mPrioThkOtherFlag.onoff(2, mIsEnableAnimalCoop);
    mPrioThinkIO.mPrioThkOtherFlag.onoff(3, mActInter.mActInterIO.mAIRetUseTrace);
    mPrioThinkIO.mPrioThkOtherFlag.onoff(4, sAIPawnSys::getInstance()->isPartyInDeploy());
    mPrioThinkIO.mPrioThkOtherFlag.onoff(5, mNoFollowStep == 2);
    mPrioThinkIO.mNoMoveOnFrame = mNoMoveOnFrame;
    mPrioThinkIO.mActiveOrderId = mAIPawnOrderArray[1];
    mPrioThinkIO.mArrowChgIntervalTimer = mArrowChgIntervalTimer;
    mPrioThinkIO.mActionMedalChgWaitTimer = mMedalChgIntervalTimer;
    mPrioThinkIO.mActionCureArrowWaitTimer = mActionCureArrowWaitTimer;
    mPrioThinkIO.mActionSpiritStoneHealWaitTimer = mSpiritStoneHealIntervalTimer;
    mPrioThinkIO.mActionSpiritStoneSupWaitTimer = mSpiritStoneSupIntervalTimer;
    mPrioThinkIO.mErosionRescueCoolDownTimer = mErosionRescueCoolDownTimer;
    mPrioThinkIO.mReceiveErosionRescueCoolDownTimer = mReceiveErosionRescueCoolDownTimer;
    mPrioThinkIO.mDisableNotice = mDisableNotice;
    mPrioThinkIO.mAIPawnOaderID = mAIPawnOrderArray;
    mPrioThinkIO.mAIPawnStateCounter = mStateCounter;
    movePrioThinkSub(p_res, p_owner);
    mPrioThinkIO.mpCheckHitUnit = nullptr;
}

__attribute__((weak)) void cpPawnThink::moveThinkMgr() {
    DDON_STUB("cpPawnThink::moveThinkMgr")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::updateNoFollow() {
    DDON_STUB("cpPawnThink::updateNoFollow")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::updateWarp() {
    DDON_STUB("cpPawnThink::updateWarp")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::moveActInterfaceThink() {
    DDON_STUB("cpPawnThink::moveActInterfaceThink")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::updatePawnTalk() {
    DDON_STUB("cpPawnThink::updatePawnTalk")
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

void cpPawnThink::setModeOff() {
    if (mpOmBreakHitNode == nullptr) {
        return;
    }
    mpOmBreakHitNode->mKillReq = true;
    mpOmBreakHitNode = nullptr;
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

void cpPawnThink::moveEscapeThink() {
    uHuman* pMaster = getMasterUnitHm();
    if (pMaster == nullptr || mSysThinkBattleStatus != 1) {
        mFlgEscapeThink = false;
        return;
    }
    bool start_battle = mSysThinkBattleStatusOld != 1;
    if (start_battle || (mFlgEscapeThink && !checkInBattle(*pMaster))) {
        mFlgEscapeThink = false;
        resetEscapeInfo();
    }
    updateEscape(*pMaster);
}

void cpPawnThink::moveThinkMgrThinkMode() {
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return;
    }
    if (!mCtrlFlag.check(CTRL_IS_TARGET_PL)) {
        p_owner->setThinkMode(0);
        return;
    }
    if (mThinkModeHoldCounter > 0.0f) {
        mThinkModeHoldCounter -= p_owner->getDeltaTime();
        return;
    }
    if (p_owner->getThinkMode() == 0) {
        bool chg_mode = false;
        if (mEnemyList.length() != 0) {
            chg_mode = true;
            cContextInterface& context = p_owner->getContextInterface();
            if (sEnemyManager::getInstance()->isHumanEnemyBeginBattleVoice(context.getHmEmPresetId())) {
                cpMotionSe* p_mot_se = p_owner->mpMotionSe;
                if (p_mot_se != nullptr) {
                    p_mot_se->requestMotionSe(0x280);
                }
            }
        } else if (isThinkModePartyThinkModeBtl()) {
            chg_mode = true;
        }
        if (chg_mode) {
            if (p_owner->isMaster()) {
                p_owner->setThinkMode(1);
            }
            mThinkModeHoldCounter = 30.0f;
            mReqActInterReset = true;
        }
    } else {
        bool chg_mode = false;
        if (mEnemyList.length() == 0 && !isThinkModePartyThinkModeBtl()) {
            chg_mode = true;
        }
        if (chg_mode) {
            if (p_owner->isMaster()) {
                p_owner->setThinkMode(0);
            }
            mThinkModeHoldCounter = 30.0f;
        }
    }
}

void cpPawnThink::calcFollowArea(MtVector3* pDstRealPos, f32* pDstAngle, cPawnEnableArea* pDstEnableArea, cPawnEnableArea* pDstTargetArea, u32 type) {
    extern bool calcTargetPosAimScr(MtVector3*, const MtVector3&, uDDOModel&, u32);
    MtVector3 calcFrontPos(f32 angleY, const MtVector3& basePos, f32 len);
    bool isAIPawnIsInTarasukuSBCArea(uDDOModel& owner, f32 distance);
    uDDOModel* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return;
    }
    MtVector3 follow_pos = p_owner->getWorldPos();
    f32 follow_angle = p_owner->getAngle().y;
    u32 followtype = (type == 2) ? 2 : 1;
    uDDOModel* p_follow_target = getMasterUnit();
    if (p_follow_target != nullptr) {
        if (!calcTargetPosAimScr(&follow_pos, p_follow_target->getWorldPos(), *p_owner, followtype)) {
            follow_pos = p_follow_target->getWorldPos();
        }
        follow_angle = p_follow_target->getAngle().y;
    }
    switch (type) {
    case 2:
        *pDstRealPos = sWorldOffset::getInstance()->getRealPos(follow_pos);
        *pDstAngle = 0.0f;
        pDstEnableArea->mMinXZ = 0.0f;
        pDstEnableArea->mMaxXZ = 3500.0f;
        pDstEnableArea->mMinY = -700.0f;
        pDstEnableArea->mMaxY = 700.0f;
        pDstEnableArea->mRadius = 0.0f;
        pDstTargetArea->mMinXZ = 0.0f;
        pDstTargetArea->mMaxXZ = 2000.0f;
        pDstTargetArea->mMinY = -500.0f;
        pDstTargetArea->mMaxY = 500.0f;
        pDstTargetArea->mRadius = 0.0f;
        if (isAIPawnIsInTarasukuSBCArea(*p_owner, -1.0f)) {
            pDstEnableArea->mMinY = -1400.0f;
            pDstEnableArea->mMaxY = 1400.0f;
            pDstTargetArea->mMinY = -1000.0f;
            pDstTargetArea->mMaxY = 1000.0f;
        }
        if (p_owner->isHuman() && p_follow_target != nullptr && p_follow_target->isHuman()) {
            uHuman* p_hm = static_cast<uHuman*>(p_owner);
            uHuman* p_hm_master = static_cast<uHuman*>(p_follow_target);
            if (p_hm->checkZoneState(nHuman::HUMAN_ZONE_STATE_RASEN_KAIDAN) ||
                p_hm_master->checkZoneState(nHuman::HUMAN_ZONE_STATE_RASEN_KAIDAN)) {
                pDstTargetArea->mMinY = -sAIPawnSys::getInstance()->getPawnPrmF32("RASEN_TUIJU_HEIGHT", 6000.0f);
                pDstTargetArea->mMaxY = sAIPawnSys::getInstance()->getPawnPrmF32("RASEN_TUIJU_HEIGHT", 6000.0f);
            }
        }
        break;
    case 1: {
        MtVector3 ofs_pos = calcFrontPos(follow_angle, follow_pos, -200.0f);
        *pDstRealPos = sWorldOffset::getInstance()->getRealPos(ofs_pos);
        *pDstAngle = follow_angle;
        pDstEnableArea->mMinXZ = 0.0f;
        pDstEnableArea->mMaxXZ = 600.0f;
        pDstEnableArea->mMinY = -400.0f;
        pDstEnableArea->mMaxY = 400.0f;
        pDstEnableArea->mRadius = 0.0f;
        pDstTargetArea->mMinXZ = 0.0f;
        pDstTargetArea->mMaxXZ = 400.0f;
        pDstTargetArea->mMinY = -300.0f;
        pDstTargetArea->mMaxY = 300.0f;
        pDstTargetArea->mRadius = 0.0f;
        break;
    }
    case 3:
    case 4:
        *pDstRealPos = mReqFollowAreaRealPos;
        *pDstAngle = mReqFollowAreaAngle;
        *pDstEnableArea = mReqFollowAreaEnable;
        *pDstTargetArea = mReqFollowAreaTarget;
        break;
    }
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

__attribute__((weak)) void cpPawnThink::copyActInterInFromReqInterParam(cPawnActInterIn& dst, const cpPawnThink::cReqActInterParam& src) {
    DDON_STUB("cpPawnThink::copyActInterInFromReqInterParam")
    /* stub */
}

void cpPawnThink::reqActInterIDEmActNo(u32 emActNo, u32 targetUID, const MtVector3& ofsPos, REQ_ACTINTER_PRIO prio, const cpPawnThink::cReqActInterParam& param) {
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return;
    }
    u32 act_id = 0;
    u32 set_flag = param.mFlag;
    const cAIPawnActNoSwitch* p_node = getAIPawnActNoSwitch(emActNo);
    if (p_node != nullptr) {
        act_id = p_node->mPwActNo;
        set_flag |= 0x50e0;
        if (p_node->mTypeFlag.check(1)) {
            set_flag |= 0x8;
        } else if (p_node->mTypeFlag.check(0)) {
            set_flag |= 0x4;
        }
        if (p_node->mTypeFlag.check(2)) {
            set_flag |= 0x100;
        } else if (p_node->mTypeFlag.check(3)) {
            set_flag |= 0x200;
        }
        if (p_node->mTypeFlag.check(4)) {
            set_flag |= 0x2;
            if (!p_node->mTypeFlag.check(5)) {
                set_flag |= 0x2000;
            }
        }
    } else {
        act_id = cPawnAIAction::convPawnActID("WAIT");
        set_flag |= 0x42;
    }
    if (p_owner->isNpc() && mNoMoveOnFrame >= 90.0f && mNowActInterID != act_id) {
        act_id = cPawnAIAction::convPawnActID("JUMP");
    }
    cReqActInterParam tmp_param = param;
    tmp_param.mFlag = set_flag;
    if (targetUID != 0) {
        reqActInterID(act_id, targetUID, prio, tmp_param);
    } else {
        reqActInterID(act_id, ofsPos, prio, tmp_param);
    }
}

void cpPawnThink::requestPawnTalk(u32 situation) {
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return;
    }
    
    u32 req_situation = situation;
    if (situation == 13) {
        req_situation = (MtRandom::getInstance().randomU32() & 1) ? 13 : 11;
    }
    
    cContextInterface& context = p_owner->mContextInterface;
    context.setPawnTalkSituationFlag(situation, true);
    
    switch (situation) {
        case 19:
            context.setPawnTalkSituationFlag(18, true);
            context.setPawnTalkSituationFlag(17, true);
            break;
        case 18:
            context.setPawnTalkSituationFlag(17, true);
            break;
        case 32:
        case 33:
            sAIPawnTalkMgr::getInstance()->setIsSituationInBaseArea(true);
            break;
        case 45:
            sAIPawnTalkMgr::getInstance()->setIsSituationTargetCore(false);
            sAIPawnTalkMgr::getInstance()->setPawnTalknTargetCoreTimer(sAIPawnSys::getInstance()->getPawnPrmF32("TALK_CORE_INTERVAL", 17.4532948f));
            break;
        case 36:
            mPawnTalkSituationEmRage = true;
            break;
        case 37:
            mPawnTalkSituationEmSwayd = true;
            break;
        case 38:
            mPawnTalkSituationEmDown = true;
            break;
        default:
            break;
    }
    
    u32 msg_no = sAIPawnTalkMgr::getInstance()->lotAIPawnTalkWord(p_owner, req_situation);
    if (msg_no != 0) {
        s32 pl_idx = sGame::getInstance()->getPlayerMemberIndex(static_cast<uHuman*>(p_owner));
        sAIPawnTalkMgr::getInstance()->reqPawnTalk(pl_idx, msg_no);
        mMsgCounter = getMsgWaitTime();
    }
    
    switch (situation) {
        case 1:
            mPawnTalkSituationFindPartyTimer = 0.0f;
            endPawnTalkSituationFindParty();
            break;
        case 6:
            mPawnTalkSituationLvUpTimer = 0.0f;
            break;
        case 10:
            mPawnTalkSituationRescueTimer = 0.0f;
            break;
        default:
            break;
    }
}

bool cpPawnThink::moveActInterfaceSubSameActReq() {
    if (mNowActInterID != mReqActInterID) {
        return false;
    }
    cPawnActInterIn& now = mActInter.mActInterIO.mInParam;
    cPawnActInterIn& req = mReqActInterInParam;
    for (u32 i = 0; i < 4; i++) {
        if (req.mFreeParamF32.elems[i] != now.mFreeParamF32.elems[i]) {
            return false;
        }
    }
    u32 now_type = now.mTargetType;
    if (now_type != req.mTargetType) {
        return false;
    }
    u32 now_num = now.mTargetNum;
    if (now_num != req.mTargetNum) {
        return false;
    }
    if (now_type == 1) {
        for (u32 i = 0; i < now_num; i++) {
            if (!nDDOMath::isInSide(now.mTargetRealPos[i], req.mTargetRealPos[i], 10.0f, -1.0f)) {
                return false;
            }
        }
    } else if (now_type == 2) {
        for (u32 i = 0; i < now_num; i++) {
            if (now.mTargetUID[i] != req.mTargetUID[i]) {
                return false;
            }
        }
    } else if (now_type == 3) {
        for (u32 i = 0; i < now_num; i++) {
            if (req.mTargetGeneralPoint[i] != now.mTargetGeneralPoint[i]) {
                return false;
            }
        }
    }
    return true;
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

void cpPawnThink::movePrioThinkArrowChange(uCharacter* pOwner) {
    u32 getAIPawnActGroupFromUseArrow(uCharacter& owner);
    if (mThinkBattleStatus == 1) {
        if (mArrowChgOldBtlStatus != 1) {
            MtVector3 param = sAIPawnSys::getInstance()->getPawnPrmVec3("ARROWCHG_WAIT_BEGIN", MtVector3(1350.0f, 1800.0f, 2250.0f));
            u32 idx = MtRandom::getInstance().randomU32() % 3;
            f32 begin_wait = 0.0f;
            switch (idx) {
            case 0:
                begin_wait = param.x;
                break;
            case 1:
                begin_wait = param.y;
                break;
            default:
                begin_wait = param.z;
                break;
            }
            mArrowChgIntervalTimer = begin_wait;
            mArrowChgOldArrow = getAIPawnActGroupFromUseArrow(*pOwner);
        } else {
            u32 now_arrow = getAIPawnActGroupFromUseArrow(*pOwner);
            if (now_arrow != mArrowChgOldArrow || mActInter.mActInterIO.mAIRetForceChgArrowTime) {
                f32 wait_time = 0.0f;
                switch (now_arrow) {
                case 11:
                    wait_time = sAIPawnSys::getInstance()->getPawnPrmF32("ARROWCHG_WAIT_POI", 900.0f);
                    break;
                case 6:
                    wait_time = sAIPawnSys::getInstance()->getPawnPrmF32("ARROWCHG_WAIT_OIL", 900.0f);
                    break;
                case 13:
                    wait_time = sAIPawnSys::getInstance()->getPawnPrmF32("ARROWCHG_WAIT_SLE", 600.0f);
                    break;
                case 15:
                    wait_time = sAIPawnSys::getInstance()->getPawnPrmF32("ARROWCHG_WAIT_SIL", 600.0f);
                    break;
                case 12:
                    wait_time = sAIPawnSys::getInstance()->getPawnPrmF32("ARROWCHG_WAIT_SLO", 600.0f);
                    break;
                default: {
                    MtVector3 param = sAIPawnSys::getInstance()->getPawnPrmVec3("ARROWCHG_WAIT_NOR", MtVector3(900.0f, 1350.0f, 1800.0f));
                    u32 idx = MtRandom::getInstance().randomU32() % 3;
                    switch (idx) {
                    case 0:
                        wait_time = param.x;
                        break;
                    case 1:
                        wait_time = param.y;
                        break;
                    default:
                        wait_time = param.z;
                        break;
                    }
                    break;
                }
                }
                mArrowChgIntervalTimer = wait_time;
                mArrowChgOldArrow = now_arrow;
            } else {
                if (mArrowChgIntervalTimer > 0.0f) {
                    mArrowChgIntervalTimer -= pOwner->getDeltaTime();
                }
            }
        }
    } else {
        mArrowChgIntervalTimer = 0.0f;
    }
    mArrowChgOldBtlStatus = mThinkBattleStatus;
}

void cpPawnThink::movePrioThinkMedalChange(uCharacter* pOwner) {
    u32 getAIPawnActGroupFromUseMedal(uCharacter& owner);
    if (mThinkBattleStatus == 1) {
        if (mMedalChgOldBtlStatus != 1) {
            MtVector3 param = sAIPawnSys::getInstance()->getPawnPrmVec3("MEDALCHG_WAIT_BEGIN", MtVector3(1350.0f, 1800.0f, 2250.0f));
            u32 idx = MtRandom::getInstance().randomU32() % 3;
            f32 begin_wait = 0.0f;
            if (idx == 0) {
                begin_wait = param.x;
            } else if (idx == 1) {
                begin_wait = param.y;
            } else {
                begin_wait = param.z;
            }
            mMedalChgIntervalTimer = begin_wait;
            mMedalChgOldMedal = getAIPawnActGroupFromUseMedal(*pOwner);
        } else {
            u32 now_medal = getAIPawnActGroupFromUseMedal(*pOwner);
            if (now_medal != mMedalChgOldMedal || mActInter.mActInterIO.mAIRetForceChgArrowTime) {
                f32 wait_time = 0.0f;
                switch (now_medal) {
                case 15:
                    wait_time = sAIPawnSys::getInstance()->getPawnPrmF32("MEDALCHG_WAIT_SEA", 1200.0f);
                    break;
                case 17:
                    wait_time = sAIPawnSys::getInstance()->getPawnPrmF32("MEDALCHG_WAIT_STO", 1200.0f);
                    break;
                case 18:
                    wait_time = sAIPawnSys::getInstance()->getPawnPrmF32("MEDALCHG_WAIT_GOL", 1200.0f);
                    break;
                case 6:
                    wait_time = sAIPawnSys::getInstance()->getPawnPrmF32("MEDALCHG_WAIT_FIR", 1800.0f);
                    break;
                case 7:
                    wait_time = sAIPawnSys::getInstance()->getPawnPrmF32("MEDALCHG_WAIT_ICE", 1800.0f);
                    break;
                case 8:
                    wait_time = sAIPawnSys::getInstance()->getPawnPrmF32("MEDALCHG_WAIT_THU", 1800.0f);
                    break;
                case 9:
                    wait_time = sAIPawnSys::getInstance()->getPawnPrmF32("MEDALCHG_WAIT_HOL", 1800.0f);
                    break;
                case 10:
                    wait_time = sAIPawnSys::getInstance()->getPawnPrmF32("MEDALCHG_WAIT_DAR", 1800.0f);
                    break;
                case 11:
                    wait_time = sAIPawnSys::getInstance()->getPawnPrmF32("MEDALCHG_WAIT_POI", 1800.0f);
                    break;
                case 13:
                    wait_time = sAIPawnSys::getInstance()->getPawnPrmF32("MEDALCHG_WAIT_SLE", 1800.0f);
                    break;
                case 14:
                    wait_time = sAIPawnSys::getInstance()->getPawnPrmF32("MEDALCHG_WAIT_FAI", 1800.0f);
                    break;
                default: {
                    MtVector3 param = sAIPawnSys::getInstance()->getPawnPrmVec3("MEDALCHG_WAIT_NOR", MtVector3(900.0f, 1350.0f, 1800.0f));
                    u32 idx = MtRandom::getInstance().randomU32() % 3;
                    if (idx == 0) {
                        wait_time = param.x;
                    } else if (idx == 1) {
                        wait_time = param.y;
                    } else {
                        wait_time = param.z;
                    }
                    break;
                }
                }
                mMedalChgIntervalTimer = wait_time;
                mMedalChgOldMedal = now_medal;
            } else if (mMedalChgIntervalTimer > 0.0f) {
                mMedalChgIntervalTimer -= pOwner->getDeltaTime();
            }
        }
    } else {
        mMedalChgIntervalTimer = 0.0f;
    }
    mMedalChgOldBtlStatus = mThinkBattleStatus;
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

void cpPawnThink::movePrioThinkErosionRescue(uCharacter* pOwner) {
    if (pOwner == nullptr) {
        return;
    }
    if (mErosionRescueCoolDownTimer > 0.0f) {
        mErosionRescueCoolDownTimer -= pOwner->getDeltaTime();
    }
    if (sSoundManager::getInstance()->getBattleState() != sBattleState::SYS_STATE_BATTLE) {
        mErosionRescueCoolDownTimer = 0.0f;
    }
    if (mReceiveErosionRescueCoolDownTimer > 0.0f) {
        mReceiveErosionRescueCoolDownTimer -= pOwner->getDeltaTime();
    }
    for (u32 i = 0; i < mAIPawnOrderArrayReq.size(); i++) {
        u32 req_order = mAIPawnOrderArrayReq[i];
        if (req_order == 0) {
            continue;
        }
        cAIPawnOrderParam* p_req_order = sAIPawnSys::getInstance()->getPawnOrderFormId(req_order);
        if (p_req_order == nullptr) {
            continue;
        }
        if (p_req_order->mID == 8 || p_req_order->mID == 9) {
            mErosionRescueCoolDownTimer = 0.0f;
        }
    }
    {
        u32 act_id = cPawnAIAction::convPawnActID("EROSION_WAIT");
        if (mNowActInterID == act_id) {
            mReceiveErosionRescueCoolDownTimer = 0.0f;
        }
    }
    {
        u32 act_id = cPawnAIAction::convPawnActID("EROSION_WAIT_LV2");
        if (mNowActInterID == act_id) {
            mReceiveErosionRescueCoolDownTimer = 150.0f;
        }
    }
    {
        u32 act_id = cPawnAIAction::convPawnActID("EROSION_WAIT_LV3");
        if (mNowActInterID == act_id) {
            mReceiveErosionRescueCoolDownTimer = 0.0f;
        }
    }
    u32 num = mPartyList.length();
    for (u32 i = 0; i < num; i++) {
        uCharacter* p_char = mPartyList.getHitUnit<uCharacter>(i);
        if (p_char == nullptr) {
            continue;
        }
        if (!p_char->isHuman()) {
            continue;
        }
        uHuman* p_human = static_cast<uHuman*>(p_char);
        if (p_human->isNowErosion()) {
            if (nDDOMath::getLength(pOwner->getWorldPos(), p_human->getWorldPos()) <= 100.0f) {
                mErosionRescueCoolDownTimer = 0.0f;
            }
        }
    }
    if (pOwner->isHuman()) {
        u32 act_no = pOwner->getActMgrPtr()->getActionNo();
        if (act_no == nHuman::ACT_EROSION_RESCUE_00) {
            mErosionRescueCoolDownTimer = sAIPawnSys::getInstance()->getPawnPrmF32("EROSION_RESCUE_COOLDOWN_LEVEL_1", 1800.0f);
            if (pOwner->getTarget() != nullptr) {
                uDDOModel* pTgt = pOwner->getTarget();
                if (pTgt->getOcdCtrlPtr() != nullptr) {
                    if (pTgt->getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_EROSION_LV1)) {
                        mErosionRescueCoolDownTimer = sAIPawnSys::getInstance()->getPawnPrmF32("EROSION_RESCUE_COOLDOWN_LEVEL_1", 1800.0f);
                    }
                    else if (pTgt->getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_EROSION_LV2)) {
                        mErosionRescueCoolDownTimer = sAIPawnSys::getInstance()->getPawnPrmF32("EROSION_RESCUE_COOLDOWN_LEVEL_2", 1800.0f);
                    }
                    else if (pTgt->getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_EROSION_LV3)) {
                        mErosionRescueCoolDownTimer = sAIPawnSys::getInstance()->getPawnPrmF32("EROSION_RESCUE_COOLDOWN_LEVEL_3", 1800.0f);
                    }
                }
            }
        }
    }
}

__attribute__((weak)) bool cpPawnThink::isPawnTalkSituation(u32 situation) {
    DDON_STUB("cpPawnThink::isPawnTalkSituation")
    return {};
}

void cpPawnThink::movePrioThinkSub(rPriorityThink* pRes, uCharacter* pOwner) {
    bool execPrioThink(rPriorityThink* pRes, cPrioThkIO& io, uDDOModel& owner);
    if (execPrioThink(pRes, this->mPrioThinkIO, *pOwner)) {
        u32 req_flag = this->mPrioThinkIO.mResultReqFlag;
        if (this->mPrioThinkIO.mResultActEndOrderClear) {
            req_flag |= 0x800;
        }
        if (this->mPrioThinkIO.mResultOrderAction) {
            req_flag |= 0x400;
        }
        switch (this->mPrioThinkIO.mResultType) {
            case cPrioThkIO::RESULT_TYPE_TARGET_POINT:
                if (this->mPrioThinkIO.mResultTarget.length() > 0) {
                    cReqActInterParam param(this->mPrioThinkIO.mResultTargetFrame, req_flag, -1.0f, &this->mPrioThinkIO.mResultReqGroup, 0, 0.0f, 0.0f);
                    param.mFreeParamF32 = this->mPrioThinkIO.mResultFreeParamF32;
                    param.mActBreakDisableTime = this->mPrioThinkIO.mResultActBreakDisableTime;
                    this->reqActInterID(this->mPrioThinkIO.mResultActInterID, this->mPrioThinkIO.mResultTarget[0], REQ_ACTINTER_PRIO_PRIO_THINK_NML, param);
                    break;
                }
                this->mPrioThinkIO.resetResultNowThink();
                break;
            case cPrioThkIO::RESULT_TYPE_TARGET_POS: {
                cReqActInterParam param(this->mPrioThinkIO.mResultTargetFrame, req_flag, this->mPrioThinkIO.mResultRange, &this->mPrioThinkIO.mResultReqGroup, 0, 0.0f, 0.0f);
                param.mFreeParamF32 = this->mPrioThinkIO.mResultFreeParamF32;
                param.mActBreakDisableTime = this->mPrioThinkIO.mResultActBreakDisableTime;
                this->reqActInterID(this->mPrioThinkIO.mResultActInterID, sWorldOffset::getInstance()->getOffsetPos(this->mPrioThinkIO.mResultTargetRealPos), REQ_ACTINTER_PRIO_PRIO_THINK_NML, param);
                break;
            }
            case cPrioThkIO::RESULT_TYPE_TARGET_NONE: {
                cReqActInterParam param(this->mPrioThinkIO.mResultTargetFrame, req_flag, this->mPrioThinkIO.mResultRange, &this->mPrioThinkIO.mResultReqGroup, 0, 0.0f, 0.0f);
                param.mFreeParamF32 = this->mPrioThinkIO.mResultFreeParamF32;
                param.mActBreakDisableTime = this->mPrioThinkIO.mResultActBreakDisableTime;
                this->reqActInterID(this->mPrioThinkIO.mResultActInterID, REQ_ACTINTER_PRIO_PRIO_THINK_NML, param);
                break;
            }
            default:
                this->mPrioThinkIO.resetResultNowThink();
                break;
        }
    }
    if (this->mPrioThinkIO.mResultFollowType != 0) {
        this->mReqFollowAreaType = this->mPrioThinkIO.mResultFollowType;
        this->mReqFollowAreaEnable = this->mPrioThinkIO.mResultFollowAreaEnable;
        this->mReqFollowAreaTarget = this->mPrioThinkIO.mResultFollowAreaTarget;
        this->mReqFollowAreaRealPos = sWorldOffset::getInstance()->getRealPos(this->mPrioThinkIO.mResultFollowOfsPos);
        this->mReqFollowAreaAngle = this->mPrioThinkIO.mResultFollowAngle;
    }
}

uDDOModel* cpPawnThink::getThinkMgrNewTarget() {
    return mpThinkMgrTarget;
}

bool cpPawnThink::isUpdateThinkMgr(uDDOModel& owner) {
    bool isAIDeadCharacter(uDDOModel&);
    bool isAIPawnDamageAction(uDDOModel&);
    u32 getAIOwnerActionNo(uDDOModel&);
    cpActionManager* p_act_mgr = owner.getActMgrPtr();
    if (p_act_mgr == nullptr) {
        return false;
    }
    if (isAIDeadCharacter(owner)) {
        return false;
    }
    if (isAIPawnDamageAction(owner)) {
        return false;
    }
    if (mcThink.isActTrue()) {
        return true;
    }
    if (mActInter.isActInterEndOrBreak()) {
        return true;
    }
    u32 act_no = getAIOwnerActionNo(owner);
    uModel::Motion* p_mot = owner.getMotion(MOT_BASE);
    if (owner.isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(&owner);
        if (pHm->isFootWork()) {
            u32 frame = static_cast<u32>(p_mot->getFrame());
            if (frame != 0 && frame % 30 == 0) {
                return true;
            }
        }
    }
    return false;
}

__attribute__((weak)) void cpPawnThink::moveThinkMgrTargetListHmEm() {
    DDON_STUB("cpPawnThink::moveThinkMgrTargetListHmEm")
    /* stub */
}

__attribute__((weak)) void cpPawnThink::moveThinkMgrTargetListNpc() {
    DDON_STUB("cpPawnThink::moveThinkMgrTargetListNpc")
    /* stub */
}

bool cpPawnThink::isCharacterBadCondition(uCharacter* pChar) {
    cpOcdCtrl* p_ocd_ctrl = pChar->getOcdCtrl();
    if (p_ocd_ctrl != nullptr) {
        bool is_bat_ocd = false;
        is_bat_ocd =
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_POISON) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_SLOW) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_SLEEP) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_FAINT) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_WET) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_OIL) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_SEAL) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_CURSE) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_SOFT_BODY) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_STONE) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_GOLD) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_SPREAD) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_FREEZE) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_ELECTRIC) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_HOLY_ABSORP) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_BLIND) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_FIRE_DEF) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_ICE_DEF) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_ELECTRIC_DEF) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_HOLY_DEF) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_DARK_DEF) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_PHYS_ATK) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_PHYS_DEF) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_MGC_ATK) ||
            p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_MGC_DEF);
        return is_bat_ocd;
    }
    return false;
}

bool cpPawnThink::sortFuncCharacterHp(const uCharacter* pA, const uCharacter* pB, u32) {
    HP_DATATYPE t0 = cContextInterface::getHp(pA->mContextInterface.mpContextInstance, pA->mContextInterface.mpContextCharacter, 0u);
    HP_DATATYPE t1 = cContextInterface::getHp(pB->mContextInterface.mpContextInstance, pB->mContextInterface.mpContextCharacter, 0u);
    return t1 < t0;
}

bool cpPawnThink::isPawnOrderEnd(u32 orderId, f32 count) {
    extern u32 getAIPawnJob05GuardChargeStack(uDDOModel&);
    extern bool isAttackTargetCharacter(uDDOModel&, uDDOModel&);
    extern bool isAIPawnOnActiveFieldIron(uCharacter&);
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr || count <= 0.0f) { return true; }
    if (!isPawnALiveStatus()) { return true; }
    cAIPawnOrderParam* p_order = sAIPawnSys::getInstance()->getPawnOrderFormId(orderId);
    if (p_order == nullptr) { return true; }
    if (p_order->isOrderFlag(4) && mThinkBattleStatus == 1) { return true; }
    if (p_order->isOrderFlag(8) && mThinkBattleStatus != 1) { return true; }
    if (p_order->isOrderFlag(16384) && mThinkBattleStatus != 1 && mThinkBattleStatusOld == 1) { return true; }
    if (p_order->isOrderFlag(16)) {
        if (mThinkBattleStatus == 1) {
            if (mThinkBattleStatusOld != 1) { return true; }
        } else {
            if (mThinkBattleStatusOld == 1) { return true; }
        }
    }
    if (p_order->isOrderFlag(65536)) {
        uHuman* pHm = getOwnerUnitHm();
        if (pHm != nullptr && pHm->getJob() == nHuman::JOB_ID_05 && pHm->mpJob05 != nullptr && getAIPawnJob05GuardChargeStack(*pHm) == 0) { return true; }
    }
    if (p_order->isOrderFlag(2048) && mIsOrderActionEnd) {
        MtTypedArray<cPawnAIAction> use_act;
        cPawnAIAction::findActInterfaceFromGroup(&use_act, p_owner, mActInterEnableArray, p_order->mOrderAttrActGroup);
        if (use_act.length() == 0) { return true; }
        bool on_target = isPawnOrderTargetOn(use_act, p_order);
        if (!on_target) { return true; }
    }
    if (p_order->isOrderFlag(131072) && mIsOrderActionEnd) {
        if (p_order->isOrderFlag(64)) {
            cPawnAIAction* p_act = cPawnAIAction::findActInterfaceFromID(mActInterEnableArray, p_order->mOrderAttrActID);
            if (p_act == nullptr) { return true; }
        } else {
            MtTypedArray<cPawnAIAction> use_act;
            cPawnAIAction::findActInterfaceFromGroup(&use_act, p_owner, mActInterEnableArray, p_order->mOrderAttrActGroup);
            if (use_act.length() == 0) { return true; }
            bool on_target = isPawnOrderTargetOn(use_act, p_order);
            if (!on_target) { return true; }
        }
    }
    if (p_order->mOrderType == 2 && (mpAIPawnOrderTarget == nullptr || !isAttackTargetCharacter(*p_owner, *mpAIPawnOrderTarget))) { return true; }
    if (p_order->isOrderFlag(262144) && !isPawnOrderTargetIsAnger()) { return true; }
    if (p_order->mOrderAttrActGroup.check(38) && !isPawnOrderTargetHeal()) { return true; }
    if (p_order->mOrderSpID == 1 && isAIPawnOnActiveFieldIron(*p_owner)) { return true; }
    return false;
}

bool cpPawnThink::isPawnOrderFailed(u32 orderId, uDDOModel* pTarget) {
    f32 getAIPawnStaminaRate(uCharacter& target);
    u32 getAIPawnJob05GuardChargeStack(uDDOModel& owner);
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return true;
    }
    if (p_owner->mContextInterface.getStateLive() != cState::STATE_ALIVE) {
        return true;
    }
    cAIPawnOrderParam* p_order = sAIPawnSys::getInstance()->getPawnOrderFormId(orderId);
    if (p_order == nullptr) {
        return true;
    }
    if (p_order->isOrderFlag(4)) {
        if (mThinkBattleStatus == 1) {
            return true;
        }
    }
    if (p_order->isOrderFlag(8)) {
        if (mThinkBattleStatus != 1) {
            return true;
        }
    }
    if (p_order->isOrderFlag(65536)) {
        uHuman* pHm = getOwnerUnitHm();
        if (pHm != nullptr && pHm->getJob() == nHuman::JOB_ID_05 && pHm->mpJob05 != nullptr) {
            if (getAIPawnJob05GuardChargeStack(*pHm) == 0) {
                return true;
            }
        }
    }
    if (p_order->isOrderFlag(64)) {
        cPawnAIAction* p_act = cPawnAIAction::findActInterfaceFromID(mActInterEnableArray, p_order->mOrderAttrActID);
        if (p_act == nullptr) {
            return true;
        }
    } else if (p_order->isOrderFlag(1920)) {
        MtTypedArray<cPawnAIAction> use_act;
        cPawnAIAction::findActInterfaceFromGroup(&use_act, p_owner, mActInterEnableArray, p_order->mOrderAttrActGroup);
        if (use_act.size() == 0) {
            return true;
        }
        bool on_target = isPawnOrderTargetOn(use_act, p_order);
        if (!on_target) {
            return true;
        }
    }
    if (p_order->mOrderType == 2) {
        if (pTarget == nullptr) {
            return true;
        }
    }
    if (p_order->mOrderSpID == 2) {
        if (getAIPawnStaminaRate(*p_owner) < 0.2f) {
            return true;
        }
    }
    return false;
}

bool cpPawnThink::isPawnOrderResetAction(u32 orderId, uDDOModel* pTarget) {
    cAIPawnOrderParam* p_order = sAIPawnSys::getInstance()->getPawnOrderFormId(orderId);
    if (p_order == nullptr) {
        return false;
    }
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return false;
    }
    if (p_order->mActionCancelFlag & 16u) {
        return false;
    }
    cPawnAIAction* p_act = cPawnAIAction::findActInterfaceFromID(mActInterTable, mNowActInterID);
    if (p_act == nullptr) {
        return false;
    }
    if (p_order->isOrderActCancelFlag(2u)) {
        if (!p_act->isActInterGroup(p_owner, p_order->mOrderAttrActGroup)) {
            return true;
        }
    }
    if (p_order->isOrderActCancelFlag(4u)) {
        if (mNowActInterID != p_order->mOrderAttrActID) {
            return true;
        }
    }
    if (p_order->isOrderActCancelFlag(8u)) {
        if (!p_act->isActInterGroup(p_owner, cAIPawnActionGroupFlag(33u))) {
            return true;
        }
    }
    return false;
}

void cpPawnThink::reqPawnOrder(const cAIPawnOrderGroupArray& src) {
    mAIPawnOrderArrayReq = src;
}

void cpPawnThink::reqPawnOrderTarget(uDDOModel* pTarget) {
    mpAIPawnOrderTargetReq = pTarget;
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

__attribute__((weak)) bool cpPawnThink::isPawnOrderTargetPowerDnOcd(MtTypedArray<cPawnAIAction>& act, const cAIPawnActionGroupFlag& targetActGroup) {
    DDON_STUB("cpPawnThink::isPawnOrderTargetPowerDnOcd")
    return {};
}

bool cpPawnThink::isPawnOrderTargetCure(MtTypedArray<cPawnAIAction>& act) {
    bool isAIPawnStateCheckOcdOr(uCharacter& target, const cAIPawnOcdArray& ocdArray);
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return false;
    }
    cAIPawnOcdArray ocd;
    u32 num = act.length();
    for (u32 i = 0; i < num; i++) {
        cPawnAIAction* p_act = act[i];
        if (p_act == nullptr) {
            continue;
        }
        p_act->getActInterOcd(*p_owner, ocd);
        u32 num = mPartyList.length();
        for (u32 i = 0; i < num; i++) {
            uCharacter* p_char = mPartyList.getHitUnit<uCharacter>(i);
            if (p_char == nullptr) {
                continue;
            }
            if (isAIPawnStateCheckOcdOr(*p_char, ocd)) {
                return true;
            }
        }
    }
    return false;
}

bool cpPawnThink::isPawnOrderTargetEnchant(MtTypedArray<cPawnAIAction>& act) {
    bool isAIPawnStateCheckOcdOr(uCharacter& target, const cAIPawnOcdArray& ocdArray);
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return false;
    }
    cAIPawnOcdArray ocd;
    u32 num = act.length();
    for (u32 i = 0; i < num; i++) {
        cPawnAIAction* p_act = act[i];
        if (p_act == nullptr) {
            continue;
        }
        p_act->getActInterOcd(*p_owner, ocd);
        u32 num = mPartyList.length();
        for (u32 i = 0; i < num; i++) {
            uCharacter* p_char = mPartyList.getHitUnit<uCharacter>(i);
            if (p_char != nullptr && !isAIPawnStateCheckOcdOr(*p_char, ocd)) {
                return true;
            }
        }
    }
    return false;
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

bool cpPawnThink::isPawnJob10EnableSupCoolDown() {
    return !(mSpiritStoneSupIntervalTimer > 0.0f);
}

__attribute__((weak)) f32 cpPawnThink::getMsgWaitTime() {
    DDON_STUB("cpPawnThink::getMsgWaitTime")
    return {};
}

void cpPawnThink::endPawnTalkSituationFindParty() {
    extern bool isAIPawnTalkSituationFindPartyCharTarget(uCharacter&, uCharacter&);
    extern void onAIPawnTalkSituationFindPartyChar(uCharacter&, uCharacter&);
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return;
    }
    f32 angle = p_owner->getAngle().y;
    u32 num = mPartyList.length();
    for (u32 i = 0; i < num; i++) {
        uCharacter* p_char = mPartyList.getHitUnit<uCharacter>(i);
        if (p_char == nullptr) {
            continue;
        }
        if (!isAIPawnTalkSituationFindPartyCharTarget(*p_owner, *p_char)) {
            continue;
        }
        f32 range = sAIPawnSys::getInstance()->getPawnPrmF32("TALK_PL_ON_R", 2.0943954f);
        if (nDDOMath::isFront(p_owner->getWorldPos(), p_char->getWorldPos(), angle, range * 0.5f)) {
            onAIPawnTalkSituationFindPartyChar(*p_owner, *p_char);
        }
    }
}

void cpPawnThink::updatePawnTalkSituationFindParty() {
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return;
    }
    if (mPawnTalkSituationFindPartyWaitTimer > 0.0f) {
        mPawnTalkSituationFindPartyWaitTimer -= p_owner->getDeltaTime();
    }
    if (mPawnTalkSituationFindPartyWaitTimer > 0.0f) {
        return;
    }
    if (mPawnTalkSituationFindPartyTimer > 0.0f) {
        mPawnTalkSituationFindPartyTimer -= p_owner->getDeltaTime();
    }
    cContextInterface& own_context = p_owner->getContextInterface();
    for (u32 i = 0; i < 8; i++) {
        u32 fined_char_id = own_context.getPawnTalkCharId(i);
        if (fined_char_id == 0) {
            continue;
        }
        bool in_party = false;
        for (u32 j = 0; j < 8; j++) {
            const cContextInstHm* p_inst = sContextManager::getInstance()->getContextPartyPlayerIndex(j, true);
            if (p_inst != nullptr) {
                u32 char_id = cContextInterface::getPlCharacterId(p_inst);
                if (fined_char_id == char_id) {
                    in_party = true;
                    break;
                }
            }
        }
        if (!in_party) {
            own_context.setPawnTalkCharId(i, 0);
        }
    }
    u32 num = mPartyList.length();
    for (u32 i = 0; i < num; i++) {
        uCharacter* p_char = mPartyList.getHitUnit<uCharacter>(i);
        if (p_char == nullptr) {
            continue;
        }
        bool in_party = false;
        cContextInterface& context = p_char->getContextInterface();
        for (u32 j = 0; j < 8; j++) {
            const cContextInstHm* p_inst = sContextManager::getInstance()->getContextPartyPlayerIndex(j, true);
            if (p_inst != nullptr && context.checkId(p_inst)) {
                in_party = true;
                break;
            }
        }
        if (in_party && ::isAIPawnTalkSituationFindPartyCharTarget(*p_owner, *p_char)) {
            mPawnTalkSituationFindPartyTimer = 60.0f;
            break;
        }
    }
}

void cpPawnThink::updatePawnTalkSituationEnemy() {
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return;
    }
    if (!p_owner->isObjStatus(0x20)) {
        mPawnTalkSituationEmClimb = true;
    }
    cContextInterface& context = p_owner->getContextInterface();
    u32 now_num = mEnemyList.length();
    bool isRageEm = false;
    if (now_num != 0) {
        mPawnTalkSituationEm = true;
        if (mPawnTalkSituationEmTimer > 0.0f) {
            mPawnTalkSituationEmTimer -= p_owner->getDeltaTime();
        }
        uDDOModel* p_master = getMasterUnitChr();
        if (p_master != nullptr) {
            u32 em_num = mEnemyList.length();
            for (u32 i = 0; i < em_num; i++) {
                cAITargetInfo* p_info = mEnemyList.at(i);
                if (p_info == nullptr) {
                    continue;
                }
                uDDOModel* p_target = mEnemyList.getHitUnit<uDDOModel>(i);
                if (p_target == nullptr) {
                    continue;
                }
                if (p_target->isEnemy() && p_target->mIsEnemyLarge) {
                    uEnemy* p_enemy = static_cast<uEnemy*>(p_target);
                    if (p_enemy->isRageNow()) {
                        isRageEm = true;
                    }
                }
                if (p_master->getLv() + 5 <= p_target->getLv()) {
                    mPawnTalkSituationEmS = true;
                    if (mPawnTalkSituationEmSTimer > 0.0f) {
                        mPawnTalkSituationEmSTimer -= p_owner->getDeltaTime();
                    }
                }
            }
        }
    } else {
        mPawnTalkSituationEm = false;
        mPawnTalkSituationEmTimer = 300.0f;
        mPawnTalkSituationEmS = false;
        mPawnTalkSituationEmSTimer = 300.0f;
        context.setPawnTalkSituationFlag(8, false);
        context.setPawnTalkSituationFlag(9, false);
        mPawnTalkSituationEmRage = false;
        mPawnTalkSituationEmSwayd = false;
        mPawnTalkSituationEmDown = false;
        if (sAIPawnTalkMgr::getInstance()->isSituationTargetCore()) {
            sAIPawnTalkMgr::getInstance()->setIsSituationTargetCore(false);
        }
    }
    if (!isRageEm) {
        mPawnTalkSituationEmRage = false;
        if (sAIPawnTalkMgr::getInstance()->isSituationTargetCore()) {
            sAIPawnTalkMgr::getInstance()->setIsSituationTargetCore(false);
        }
    }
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

void cpPawnThink::updatePawnTalkSituationPinch() {
    uCharacter* p_owner = getOwnerUnitChr();
    if (p_owner == nullptr) {
        return;
    }
    cContextInterface& context = p_owner->getContextInterface();
    f32 down_time = mPawnTalkSituationDownResetTimer;
    if (down_time > 0.0f) {
        down_time -= p_owner->getDeltaTime();
        if (down_time <= 0.0f) {
            context.setPawnTalkSituationFlag(13, false);
            down_time = 0.0f;
        }
    } else {
        if (context.getPawnTalkSituationFlag(13)) {
            down_time = getMsgWaitTimePintch();
        }
    }
    mPawnTalkSituationDownResetTimer = down_time;
    u32 type = 0;
    u32 live_state = context.getStateLive();
    if (live_state != cState::STATE_INJURED && live_state != cState::STATE_LOST && live_state != cState::STATE_LOST_END) {
        if (checkUpdatePawnTalkSituationPinchH()) {
            type = 19;
        } else if (checkUpdatePawnTalkSituationPinchM()) {
            type = 18;
        } else if (checkUpdatePawnTalkSituationPinchL()) {
            type = 17;
        }
    }
    if (type != mPawnTalkSituationPinchType) {
        switch (type) {
        case 0:
            context.setPawnTalkSituationFlag(17, false);
        case 17:
            context.setPawnTalkSituationFlag(18, false);
        case 18:
            context.setPawnTalkSituationFlag(19, false);
            break;
        default:
            break;
        }
    }
    if (mPawnTalkSituationPinchOldBtlStatus != mThinkBattleStatus) {
        if (mThinkBattleStatus == 1 || mPawnTalkSituationPinchOldBtlStatus == 1) {
            context.setPawnTalkSituationFlag(17, false);
            context.setPawnTalkSituationFlag(18, false);
            context.setPawnTalkSituationFlag(19, false);
        }
        mPawnTalkSituationPinchOldBtlStatus = mThinkBattleStatus;
    }
    mPawnTalkSituationPinchType = type;
}

void cpPawnThink::updatePawnTalkSituationQuest() {
    cContextInterface& context = getOwnerContextInterface();
    if (context.getPawnTalkSituationFlag(3)) {
        if (!sAIPawnTalkMgr::getInstance()->isPawnTalkSituationQuestSuccess()) {
            context.setPawnTalkSituationFlag(3, false);
        }
    }
    if (context.getPawnTalkSituationFlag(4)) {
        if (!sAIPawnTalkMgr::getInstance()->isPawnTalkSituationQuestFailed()) {
            context.setPawnTalkSituationFlag(4, false);
        }
    }
}

void cpPawnThink::updatePawnTalkSituationRescue() {
    extern f32 getAIPawnHpRate(uCharacter&);
    uCharacter* p_owner = getOwnerUnitChr();
    bool is_help = isPawnTalkSituationHelp() || isPawnTalkSituationDownCore();
    if (p_owner != nullptr) {
        if (mPawnTalkSituationRescueTimer > 0.0f) {
            mPawnTalkSituationRescueTimer -= p_owner->getDeltaTime();
        } else {
            mPawnTalkSituationRescueTimer = 0.0f;
        }
        bool is_cure = !is_help && mPawnTalkSituationRescueHelpOld;
        if (is_cure && mPawnTalkSituationRescueReqTimer > 0.0f) {
            mPawnTalkSituationRescueReqTimer = 0.0f;
            mPawnTalkSituationRescueTimer = 900.0f;
        }
        if (mPawnTalkSituationRescueItemUseTimer < 0.0f && mPawnTalkSituationRescueOldHpRate <= 0.9f) {
            if (mPawnTalkSituationRescueItemUseReqType == 1) {
                mPawnTalkSituationRescueTimer = 900.0f;
            }
            mPawnTalkSituationRescueItemUseTimer = 0.0f;
            mPawnTalkSituationRescueItemUseReqType = 0;
        }
        if (mPawnTalkSituationRescueReqTimer > 0.0f) {
            mPawnTalkSituationRescueReqTimer -= p_owner->getDeltaTime();
        } else {
            mPawnTalkSituationRescueReqTimer = 0.0f;
        }
        if (mPawnTalkSituationRescueItemUseTimer > 0.0f) {
            mPawnTalkSituationRescueItemUseTimer -= p_owner->getDeltaTime();
        } else {
            mPawnTalkSituationRescueItemUseTimer = 0.0f;
            mPawnTalkSituationRescueItemUseReqType = 0;
        }
        mPawnTalkSituationRescueOldHpRate = getAIPawnHpRate(*p_owner);
    }
    mPawnTalkSituationRescueHelpOld = is_help;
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

bool cpPawnThink::isPawnTalkSituationRageEnemy() {
    if (!isPawnALiveStatus()) {
        return false;
    }
    if (mpOwner == nullptr || mpOwner->getDTI() != uDDOModel::DTI) {
        return false;
    }
    if (mPawnTalkSituationEmRage) {
        return false;
    }
    uDDOModel* pDDOMod = static_cast<uDDOModel*>(mpOwner);
    cpAISensor* p_sensor = pDDOMod->getAISensorPtr();
    if (p_sensor == nullptr) {
        return false;
    }
    if (mThinkBattleStatus == 1) {
        p_sensor->setActiveGroupOnly(2);
    } else {
        p_sensor->setActiveGroupOnly(1);
    }
    cAISensorGetParam param;
    MtTypedArray<uDDOModel> enemys;
    param.setCategory(2);
    param.setOwnerDTI(&uCharacter::DTI);
    p_sensor->searchSensor(enemys, param);
    u32 num = enemys.length();
    for (u32 i = 0; i < num; i++) {
        uCharacter* p_chara = static_cast<uCharacter*>(enemys[i]);
        if (p_chara == nullptr) {
            continue;
        }
        if (::isAIPawnAnimal(*p_chara)) {
            continue;
        }
        if (!::isAttackTargetCharacter(*pDDOMod, *p_chara)) {
            continue;
        }
        if (!p_chara->isEnemy() || !p_chara->isEnemyLarge()) {
            continue;
        }
        uEnemy* p_enemy = static_cast<uEnemy*>(p_chara);
        if (p_enemy->isRageNow()) {
            return true;
        }
    }
    return false;
}

bool cpPawnThink::isPawnTalkSituationTireEnemy() {
    if (!isPawnALiveStatus()) {
        return false;
    }
    if (mpOwner == nullptr || mpOwner->getDTI() != uDDOModel::DTI) {
        return false;
    }
    if (mPawnTalkSituationEmSwayd) {
        return false;
    }
    uDDOModel* pDDOMod = static_cast<uDDOModel*>(mpOwner);
    cpAISensor* p_sensor = pDDOMod->getAISensorPtr();
    if (p_sensor == nullptr) {
        return false;
    }
    if (mThinkBattleStatus == 1) {
        p_sensor->setActiveGroupOnly(2);
    } else {
        p_sensor->setActiveGroupOnly(1);
    }
    cAISensorGetParam param;
    MtTypedArray<uDDOModel> enemys;
    param.setCategory(2);
    param.setOwnerDTI(&uCharacter::DTI);
    p_sensor->searchSensor(enemys, param);
    u32 num = enemys.length();
    for (u32 i = 0; i < num; i++) {
        uCharacter* p_chara = static_cast<uCharacter*>(enemys[i]);
        if (p_chara == nullptr) {
            continue;
        }
        if (::isAIPawnAnimal(*p_chara)) {
            continue;
        }
        if (!::isAttackTargetCharacter(*pDDOMod, *p_chara)) {
            continue;
        }
        if (!p_chara->isEnemy() || !p_chara->isEnemyLarge()) {
            continue;
        }
        uEnemy* p_enemy = static_cast<uEnemy*>(p_chara);
        if (p_enemy->mObjStatus & 0x20000) {
            return true;
        }
    }
    return false;
}

bool cpPawnThink::isPawnTalkSituationDownEnemy() {
    if (!isPawnALiveStatus()) {
        return false;
    }
    if (mpOwner == nullptr || mpOwner->getDTI() != uDDOModel::DTI) {
        return false;
    }
    if (mPawnTalkSituationEmDown) {
        return false;
    }
    uDDOModel* pDDOMod = static_cast<uDDOModel*>(mpOwner);
    cpAISensor* p_sensor = pDDOMod->getAISensorPtr();
    if (p_sensor == nullptr) {
        return false;
    }
    if (mThinkBattleStatus == 1) {
        p_sensor->setActiveGroupOnly(2);
    } else {
        p_sensor->setActiveGroupOnly(1);
    }
    cAISensorGetParam param;
    MtTypedArray<uDDOModel> enemys;
    param.setCategory(2);
    param.setOwnerDTI(&uCharacter::DTI);
    p_sensor->searchSensor(enemys, param);
    u32 num = enemys.length();
    for (u32 i = 0; i < num; i++) {
        uCharacter* p_chara = static_cast<uCharacter*>(enemys[i]);
        if (p_chara == nullptr) {
            continue;
        }
        if (::isAIPawnAnimal(*p_chara)) {
            continue;
        }
        if (!::isAttackTargetCharacter(*pDDOMod, *p_chara)) {
            continue;
        }
        if (!p_chara->isEnemy() || !p_chara->isEnemyLarge()) {
            continue;
        }
        uEnemy* p_enemy = static_cast<uEnemy*>(p_chara);
        if (p_enemy->mObjStatus & 0x80000000) {
            return true;
        }
    }
    return false;
}

f32 cpPawnThink::getGacha() {
    return mGachaRate;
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

void cpPawnThink::updateEscape(uHuman& master) {
    bool checkSheathe = false;
    bool found_in_range = false;
    bool found_behind = false;
    if (!master.isBattleModel()) {
        checkSheathe = (master.mObjStatus & 0x20) == 0;
    }
    f32 behind_nearst_dist_sq = 3.40282347e+38f;
    for (u32 i = 0; i < mEnemyList.length(); i++) {
        cAITargetInfo* pInfo = mEnemyList.at(i);
        if (pInfo == nullptr) {
            continue;
        }
        uCharacter* pTarget = mEnemyList.getHitUnit<uCharacter>(i);
        if (pTarget == nullptr) {
            continue;
        }
        if (pTarget->getThinkMode() != 1) {
            continue;
        }
        const MtVector3 target_pos = pTarget->getWorldPos();
        const MtVector3 master_pos = master.getWorldPos();
        MtVector3 tmp;
        f32 lengthSq = getTargetNearDist(*pTarget, master);
        if (nDDOMath::isFront(master_pos, target_pos, master.getAngle().y, sAIPawnSys::getInstance()->getPawnPrmF32("ESCAPE_EM_ANG", 120.0f) * 0.0174532942f)) {
            if (lengthSq > nDDOMath::Sq(sAIPawnSys::getInstance()->getPawnPrmF32("ESCAPE_EM_DIST", 3000.0f))) {
                continue;
            }
            found_in_range = true;
            break;
        } else {
            if (behind_nearst_dist_sq > lengthSq) {
                behind_nearst_dist_sq = lengthSq;
            }
        }
    }
    f32 escape_range_sq = nDDOMath::Sq(sAIPawnSys::getInstance()->getPawnPrmF32("ESCAPE_NEAREST_DIST", 3000.0f));
    found_behind = (escape_range_sq >= behind_nearst_dist_sq);
    if (mFlgEscapeThink) {
        mFlgEscapeThink = !(found_in_range || found_behind);
        return;
    }
    if (checkSheathe) {
        if (master.checkEnableMenuUIAct()) {
            mSheatheTimer += sMain::getInstance()->getDeltaTime();
        }
    } else {
        mSheatheTimer = 0.0f;
    }
    if (found_in_range) {
        mEnemyInRangeTimer = 0.0f;
    } else {
        mEnemyInRangeTimer += sMain::getInstance()->getDeltaTime();
    }
    bool escape_theathe = (mSheatheTimer >= sAIPawnSys::getInstance()->getPawnPrmF32("ESCAPE_SHEATHE_TIMER", 10.0f) * 30.0f);
    bool escape_range_in = (mEnemyInRangeTimer >= sAIPawnSys::getInstance()->getPawnPrmF32("ESCAPE_NO_RANGE_IN_TIMER", 10.0f) * 30.0f);
    if (escape_theathe && escape_range_in && !found_behind) {
        mFlgEscapeThink = true;
    }
}

f32 cpPawnThink::getTargetNearDist(uDDOModel& target, uDDOModel& owner) {
    f32 return_length = 3.40282347e+38f;
    MtTypedArray<cGeneralPoint> gp_array;
    target.getGeneralPointAll(gp_array);
    u32 gp_num = gp_array.length();
    if (gp_num == 0) {
        MtVector3 tmp = target.getWorldPos() - owner.getWorldPos();
        tmp.y = 0.0f;
        return_length = tmp.lengthSq();
    } else {
        for (u32 i = 0; i < gp_num; i++) {
            cGeneralPoint* p_gp_i = gp_array[i];
            if (p_gp_i) {
                MtVector3 tmp = p_gp_i->mPos - owner.getWorldPos();
                tmp.y = 0.0f;
                f32 sq = tmp.lengthSq();
                if (return_length > sq) {
                    return_length = sq;
                }
            }
        }
    }
    return return_length;
}

const MtDTI& cpPawnThink::getDTI() const {
    return cpPawnThink::DTI;
}

template MtTypedArray<rAIPawnActNoSwitch>::~MtTypedArray();

template MtTypedArray<cPawnAIAction>::~MtTypedArray();

template MtTypedArray<rPawnAIAction>::~MtTypedArray();

template MtTypedArray<uCharacter>::~MtTypedArray();

