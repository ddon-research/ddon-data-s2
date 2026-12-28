// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cQuestTask.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Quest.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cAreaHit.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cCycleQuestManagerBase.h"
#include "cEndContentsManager.h"
#include "cEquipData.h"
#include "cGUIExtNetMgr.h"
#include "cHumanAction.h"
#include "cItemParam.h"
#include "cLightQuestManager.h"
#include "cMainQuestManager.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cPRTManager.h"
#include "cPawnQuestManager.h"
#include "cPlayPointInfo.h"
#include "cQuestManagerBase.h"
#include "cQuestMarkerManager.h"
#include "cQuestMemoryPool.h"
#include "cQuestPhaseManager.h"
#include "cQuestPhaseState.h"
#include "cQuestSvRequest.h"
#include "cQuestSvRequestManager.h"
#include "cQuestSyncDataManager.h"
#include "cQuestTaskParam.h"
#include "cScenario.h"
#include "cTalkMsgData.h"
#include "../../XFramework/cUnit.h"
#include "cWorldSettingQuestManager.h"
#include "cpComponent.h"
#include "cpKeyCommand.h"
#include "cpLayout.h"
#include "cpOcdCtrl.h"
#include "cpRootComponent.h"
#include "nCastUtility.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEventParam.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sChat.h"
#include "sClanKyoten.h"
#include "sContextManager.h"
#include "sControlManager.h"
#include "sEnemyManager.h"
#include "sEventManager.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "sItemManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sScenario.h"
#include "sScreenShot.h"
#include "sSetManager.h"
#include "sTalkManager.h"
#include "sTutorialGuide.h"
#include "sUnitManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "uControl.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uNpc.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

uPlayer* getMyPlayerInit();
using u32 = unsigned int;
namespace nQuestScript { nQuest::MARKER_DISP_TYPE getMarkerTypeFromCheckCommand(u32 checkCmd); }

inline cQuestTask::cQuestProcess::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestTask::cQuestProcess::MyDTI cQuestTask::cQuestProcess::DTI("cQuestTask::cQuestProcess", &::MtObject::DTI, 192ul, 0u, 0u);

MtObject* cQuestTask::cQuestProcess::MyDTI::newInstance() const {
    return new (16u) cQuestProcess(nullptr);
}

void* cQuestTask::cQuestProcess::operator new(size_t sz, u32 align) {
    return cQuestTask::cQuestProcess::getAllocator()->memAlloc(sz, align, cQuestTask::cQuestProcess::DTI.getID());
}

const nQuest::cDeliverTargetInfo* cQuestTask::cQuestProcess::getDeliverTargetInfo() const {
    return mpDeliverTargetInfo;
}

void cQuestTask::cQuestProcess::notifyKilledTargetEnemySetGroup(u32 flagNo, u32 stageNo, u32 groupNo) {
    bool hasKilledTarget = removeKilledTargetEnemy(flagNo, stageNo, groupNo);
    if (hasKilledTarget) {
        return;
    }
    nQuest::TargetEnemyInfoArray* pFindArray = nullptr;
    const u32 infoArrayNum = mKilledTargetEnemyInfo.length();
    for (u32 i = 0; i < infoArrayNum; i++) {
        nQuest::TargetEnemyInfoArray* pArray = mKilledTargetEnemyInfo[i];
        if (pArray->getFlagNo() == flagNo) {
            pFindArray = pArray;
            break;
        }
    }
    if (pFindArray == nullptr) {
        pFindArray = new (16u) nQuest::TargetEnemyInfoArray();
        pFindArray->setFlagNo(flagNo);
        mKilledTargetEnemyInfo.add(pFindArray);
    }
    pFindArray->add(new (16u) nQuest::cTargetEnemyInfo(stageNo, groupNo));
}

bool cQuestTask::cQuestProcess::removeKilledTargetEnemy(u32 flagNo, u32 stageNo, u32 groupNo) {
    bool isResult = false;
    const u32 infoArrayNum = mTargetEnemyInfo.length();
    for (u32 i = 0; i < infoArrayNum; i++) {
        nQuest::TargetEnemyInfoArray* pInfoArray = mTargetEnemyInfo[i];
        if (pInfoArray->getFlagNo() != flagNo) {
            continue;
        }
        const u32 infoNum = pInfoArray->length();
        for (u32 j = 0; j < infoNum; j++) {
            nQuest::cTargetEnemyInfo* pInfo = pInfoArray->at(j);
            if (!pInfo->sameInfo(stageNo, groupNo)) {
                continue;
            }
            sQuestManagerExt::getInstance()->getQuestMarkerMgr()->removeMarkerAtReturnAreaPos(getQuestTask()->getScheduleId(), mProcessNo, pInfo->getStageNo(), pInfo->getGroupNo());
            pInfoArray->erase(pInfo);
            delete pInfo;
            break;
        }
        isResult = true;
        break;
    }
    return isResult;
}

void cQuestTask::cQuestProcess::notifyFulfillDeliverItem(u32 npcId) {
    if (mpDeliverTargetInfo == nullptr) {
        return;
    }
    if (mpDeliverTargetInfo->getMsgGroupSerial() == 0) {
        return;
    }
    cQuestTask* t0 = getQuestTask();
    t0->addTalkData(npcId, mpDeliverTargetInfo->getMsgGroupSerial());
}

bool cQuestTask::cQuestProcess::checkKeyItemPointEq(s32 idx, s32 num, s32 param03, s32 param04) {
    return num == static_cast<int>(getQuestTask()->getTaskParam().getKeyItemPoint(static_cast<u32>(idx)));
}

void cQuestTask::cQuestProcess::resetProgressParam() {
    getQuestTask()->mProgressProcessNo = -1;
    mStatus = 0;
}

u32 cQuestTask::cQuestProcess::getPrtUniqueId() const {
    return mPrtUniqueId;
}

void cQuestTask::cQuestProcess::move() {
    const bool progresses = getQuestTask()->mProgressProcessNo != -1;
    const bool sameProcess = getQuestTask()->mProgressProcessNo == mProcessNo;
    const bool isStatusError = mStatus == STATUS_ERROR;
    if (progresses && !sameProcess && !isStatusError) {
        mStatus = STATUS_EXECUTE_COMMAND;
        return;
    }
    switch (mStatus) {
    case STATUS_EXECUTE_COMMAND:
        moveExecuteCommand();
        break;
    case STATUS_QUEST_PROGRESS:
        moveQuestProgress();
        break;
    case STATUS_WAIT_PROGRESS:
        moveWaitProgress();
        break;
    case STATUS_PROCESS_END:
        break;
    case STATUS_ERROR:
        moveError();
        break;
    }
}

void cQuestTask::cQuestProcess::moveQuestProgress() {
    if (!sQuestManagerExt::getInstance()->isJoinLeader()) {
        mStatus = STATUS_EXECUTE_COMMAND;
        return;
    }
    const bool isSoloParty = static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getGameSessionPlayerMemberNum(true) == 1 && static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader();
    const bool isMainQuest = getQuestTask()->getQuestType() == nQuest::QUEST_TYPE_MAIN;
    const bool canProgress = isSoloParty ? true : (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader() || getQuestTask()->isSoloQuest());
    const bool canLeaderProgress = nQuest::isPartyQuest(getQuestTask()->getQuestType());
    const bool isProgressNow = getQuestTask()->mProgressProcessNo != -1 || !sQuestManagerExt::getInstance()->getQuestSvRequestMgr()->canReqQuestProgres();
    if (canProgress && !isProgressNow) {
        getQuestTask()->mProgressProcessNo = mProcessNo;
        cQuestSvReqQuestProgress* pQuestProgress = static_cast<cQuestSvReqQuestProgress*>(cQuestSvRequestManager::pushRequest(cQuestSvReqQuestProgress::DTI));
        if (!pQuestProgress) {
            return;
        }
        pQuestProgress->setFromClass(this).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&cQuestTask::cQuestProcess::callbackProgress));
        pQuestProgress->setScheduleId(getQuestTask()->getScheduleId()).setProcessNo(mProcessNo);
    } else if (canLeaderProgress && !isProgressNow) {
        cQuestSvReqLeaderQuestProgress* pLeaderQuestProgress = static_cast<cQuestSvReqLeaderQuestProgress*>(cQuestSvRequestManager::pushRequest(cQuestSvReqLeaderQuestProgress::DTI));
        if (!pLeaderQuestProgress) {
            return;
        }
        pLeaderQuestProgress->setFromClass(this);
        pLeaderQuestProgress->setScheduleId(getQuestTask()->getScheduleId()).setProcessNo(mProcessNo).setBlockNo(mCurrentBlockNo);
    }
    if ((canProgress || canLeaderProgress) && !isProgressNow) {
        mStatus = STATUS_WAIT_PROGRESS;
        getQuestTask()->mBoolMember.onoff(BOOL_IS_LOGIN, false);
    } else {
        mStatus = STATUS_EXECUTE_COMMAND;
    }
}

void cQuestTask::cQuestProcess::moveError() {
    f32 t0 = getQuestTask()->mNextProgressTime;
    f32 t1 = sMain::getInstance()->mDeltaTime;
    getQuestTask()->mNextProgressTime = t0 - t1;
    if (0.0f >= (t0 - t1)) {
        getQuestTask()->mNextProgressTime = 0.0f;
        cQuestManagerBase* t2 = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01);
        nQuest::CYCLE_CONTENTS_NOTICE_TYPE t4 = static_cast<cCycleQuestManagerBase*>(t2)->getNoticeType(getQuestTask()->getScheduleId());
        if (static_cast<unsigned int>(t4 - 1) > 4) {
            cQuestManagerBase* t5 = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_04);
            nQuest::CYCLE_CONTENTS_NOTICE_TYPE t7 = static_cast<cCycleQuestManagerBase*>(t5)->getNoticeType(getQuestTask()->getScheduleId());
            if (static_cast<unsigned int>(t7 - 1) > 4) {
                getQuestTask()->mErrorCode = 0;
                getQuestTask()->getTaskParam().offTaskState(cQuestTaskParam::TASK_STATE_ERROR);
                mStatus = 0;
            }
        }
    }
}

cQuestTask::cQuestProcess& cQuestTask::cQuestProcess::updateProcessState(const CQuestProcessState* pProcess) {
    setupProcessState(pProcess);
    return *this;
}

cQuestTask::cQuestProcess& cQuestTask::cQuestProcess::setupProcessState(const CQuestProcessState* pProcess) {
    setupProcessStateBefore();
    mCurrentBlockNo = pProcess->m_usBlockNo;
    copyResultCommandList(pProcess->m_ResultCommandList);
    copyCheckCommandList(pProcess->m_CheckCommandList);
    executeResultCommand();
    addMarker();
    const u32 workNum = pProcess->m_WorkList.length();
    for (u32 i = 0; i < workNum; i++) {
        const CDataQuestProgressWork* pWork = pProcess->m_WorkList[i];
        s32 param1 = pWork->m_nWork01;
        s32 param2 = pWork->m_nWork02;
        s32 param3 = pWork->m_nWork03;
        switch (pWork->m_unCommandNo) {
        case 6:
            getQuestTask()->overwriteEnemyDieNumForLight(param3);
            break;
        case 64:
            getQuestTask()->setKeyItemPoint(param1, param2);
            break;
        case 109:
            notifyKilledTargetEnemySetGroup(param1, param2, param3);
            break;
        case 110:
            notifyKilledTargetEnemySetGroup(param1, param2, param3);
            break;
        case 160:
            notifyKilledTargetEnemySetGroup(param1, param2, param3);
            break;
        case 161:
            notifyKilledTargetEnemySetGroup(param1, param2, param3);
            break;
        }
    }
    return *this;
}

void cQuestTask::cQuestProcess::setupProcessStateBefore() {
    if (sQuestManagerExt::getInstance()->getPRTMgr()->getAdvanceFlag() || sQuestManagerExt::getInstance()->getPRTMgr()->getFinalAnswer()) {
        u32 advanceType = sQuestManagerExt::getInstance()->getPRTMgr()->getAdvancePRTOMType();
        if (mPrtUniqueId != 0 || advanceType == 1) {
            sInputManager::getInstance()->setDisableInputGame(false);
            if (advanceType == 0) {
                sQuestManagerExt::getInstance()->getPRTMgr()->releasePRT(nullptr, 0);
            }
            sQuestManagerExt::getInstance()->getPRTMgr()->clearPRTInfo();
        }
    }
    mStatus = 0;
    mPrtUniqueId = 0;
    mIsFirst = true;
    mIsReturnCheckPoint = false;
    getQuestTask()->mBoolMember.onoff(BOOL_IS_DECIDE_DELIVER_ITEM, false);
    getQuestTask()->getTaskParam().offTaskState(cQuestTaskParam::TASK_STATE_WAIT_DELIVER);
    getQuestTask()->getTaskParam().offTaskState(cQuestTaskParam::TASK_STATE_CHECK_TOUCH_NPC);
    getQuestTask()->resetDispOrderUI();
    sQuestManagerExt::getInstance()->getQuestMarkerMgr()->removeMarker(getQuestTask()->getScheduleId(), mProcessNo);
    deleteCommandList(mResultCommandList);
    for (u32 i = 0; i < mCheckCommandGourpList.length(); i++) {
        const u32 cmdNum = mCheckCommandGourpList[i]->length();
        for (u32 j = 0; j < cmdNum; j++) {
            finalCommand(mCheckCommandGourpList[i]->at(j));
        }
    }
    deleteCommandList(mCheckCommandGourpList);
}

void cQuestTask::cQuestProcess::copyResultCommandList(const QuestCommandVec& resultCommandList) {
    const u32 commandNum = resultCommandList.length();
    for (u32 i = 0; i < commandNum; i++) {
        nQuest::cQuestCommand* pNewCmd = sQuestManagerExt::getInstance()->getQuestMemoryPool()->allocQuestCommand(mpParent);
        if (pNewCmd != nullptr) {
            pNewCmd->copy(resultCommandList[i]);
            mResultCommandList.add(pNewCmd);
        }
    }
}

void cQuestTask::cQuestProcess::copyCheckCommandList(const QuestCommandVecVec& checkCommandList) {
    const u32 groupNum = checkCommandList.length();
    for (u32 i = 0; i < groupNum; i++) {
        MtTypedArray<CDataQuestCommand>* pCmdList = checkCommandList[i];
        if (pCmdList == nullptr) {
            continue;
        }
        nQuest::QuestCommandList* pNewCmdList = new (16u) nQuest::QuestCommandList;
        if (pNewCmdList == nullptr) {
            continue;
        }
        u32 leaderOnlyCommand = 0;
        const u32 commandNum = pCmdList->length();
        for (u32 j = 0; j < commandNum; j++) {
            nQuest::cQuestCommand* pNewCmd = sQuestManagerExt::getInstance()->getQuestMemoryPool()->allocQuestCommand(mpParent);
            if (pNewCmd == nullptr) {
                continue;
            }
            pNewCmd->copy(pCmdList->at(j));
            pNewCmdList->add(pNewCmd);
            static const u32 LeaderOnlyCommand[] = {
                9, 10, 35, 37, 38, 39, 40, 41, 42, 61, 65, 66, 74, 84, 85, 109, 110, 124, 125, 160, 161,
            };
            const u32 tableLength = sizeof(LeaderOnlyCommand) / sizeof(LeaderOnlyCommand[0]);
            for (u32 idx = 0; idx < tableLength; idx++) {
                if (pNewCmd->m_usCommand == LeaderOnlyCommand[idx]) {
                    leaderOnlyCommand++;
                }
            }
            initCommand(pNewCmd);
        }
        if (leaderOnlyCommand != commandNum) {
            pNewCmdList->mIsNotLeaderOnly = false;
        }
        pNewCmdList->setAutoDelete(true);
        mCheckCommandGourpList.add(pNewCmdList);
    }
}

void cQuestTask::cQuestProcess::executeResultCommand() {
    if (getQuestTask()->isDelete()) {
        return;
    }
    if (mResultCommandList.length() == 0) {
        return;
    }
    executeCommandList(mResultCommandList, &cQuestTask::cQuestProcess::executeResultCommand);
    deleteCommandList(mResultCommandList);
}

void cQuestTask::cQuestProcess::addMarker() {
    const u32 grpNum = mCheckCommandGourpList.length();
    for (u32 i = 0; i < grpNum; i++) {
        nQuest::QuestCommandList* pCommands = mCheckCommandGourpList[i];
        if (pCommands != nullptr) {
            nQuest::QuestCommandList& commands = *pCommands;
            const u32 commandNum = commands.length();
            for (u32 j = 0; j < commandNum; j++) {
                nQuest::cQuestCommand* pCommand = commands[j];
                addMarker(pCommand);
            }
        }
    }
    const u32 infoArrayNum = mTargetEnemyInfo.length();
    for (u32 i = 0; i < infoArrayNum; i++) {
        nQuest::TargetEnemyInfoArray* pInfoArray = mTargetEnemyInfo[i];
        addMarkerAtTargetEnemyInfo(*pInfoArray);
    }
}

bool cQuestTask::cQuestProcess::createTargetEnemyInfo() {
    const u32 infoArrayNum = mTargetEnemyInfo.length();
    for (u32 i = 0; i < infoArrayNum; i++) {
        nQuest::TargetEnemyInfoArray* pInfoArray = mTargetEnemyInfo[i];
        pInfoArray->deleteAll(true);
        bool isFailed = !getQuestTask()->createTargetEnemyInfo(pInfoArray->getFlagNo(), *pInfoArray);
        if (isFailed) {
            break;
        }
    }
    const u32 preInfoArrayNum = mKilledTargetEnemyInfo.length();
    for (u32 i = 0; i < preInfoArrayNum; i++) {
        nQuest::TargetEnemyInfoArray* pInfoArray = mKilledTargetEnemyInfo[i];
        const u32 infoNum = pInfoArray->length();
        for (u32 j = 0; j < infoNum; j++) {
            nQuest::cTargetEnemyInfo* pInfo = pInfoArray->at(j);
            removeKilledTargetEnemy(pInfoArray->getFlagNo(), pInfo->getStageNo(), pInfo->getGroupNo());
        }
        pInfoArray->deleteAll(true);
    }
    mKilledTargetEnemyInfo.deleteAll(true);
    return true;
}

bool cQuestTask::cQuestProcess::executeProcess() {
    const bool isWorldSetting = getQuestTask()->getQuestType() == nQuest::QUEST_TYPE_WORLD_SETTING;
    if (isWorldSetting && !getQuestTask()->isSoloQuest() && !static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader()) {
        return false;
    }
    bool isSucceeded = executeCheckCommand();
    mIsFirst = false;
    return isSucceeded;
}

void cQuestTask::cQuestProcess::callbackProgress(u32 errorCode) {
    const bool isSucceeded = errorCode == nError::ERROR_CODE_SUCCESS;
    if (getQuestTask()->mWaitOrderProcessNo == mProcessNo) {
        getQuestTask()->mBoolMember.onoff(BOOL_IS_REQ_ORDER_WAIT_ORDER, false);
    }
    getQuestTask()->mProgressProcessNo = -1;
    if (isSucceeded) {
        mStatus = STATUS_PROCESS_END;
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getQuestProcessStateList()) {
            const u32 processNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getQuestProcessStateList()->length();
            for (u32 i = 0; i < processNum; i++) {
                CQuestProcessState* pProcess = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getQuestProcessStateList()->at(i);
                getQuestTask()->addProcessState(pProcess, false);
            }
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getQuestProcessStateList()->deleteAll(true);
            getQuestTask()->mErrorNum = 0;
            getQuestTask()->removeLeaderQuestProgress(mProcessNo, getCurrentBlockNo() - 1);
        }
    } else {
        getQuestTask()->mErrorCode = errorCode;
        getQuestTask()->getTaskParam().onTaskState(cQuestTaskParam::TASK_STATE_ERROR);
        mStatus = STATUS_ERROR;
        getQuestTask()->mErrorNum++;
        getQuestTask()->mNextProgressTime = static_cast<f32>(1 << getQuestTask()->mErrorNum) * sMain::getInstance()->getFps();
        getQuestTask()->removeLeaderQuestProgress(mProcessNo, getCurrentBlockNo());
        if (getQuestTask()->isOrder()) {
            sQuestManagerExt::getInstance()->addSystemLog(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 233), getQuestTask()->getQuestId(), "", "", false, 20, false);
        }
    }
}

__attribute__((weak)) void cQuestTask::cQuestProcess::finalCommand(const nQuest::cQuestCommand* pCommand) {
    DDON_STUB("cQuestTask::cQuestProcess::finalCommand")
    /* stub */
}

void cQuestTask::cQuestProcess::deleteCommandList(nQuest::QuestCommandGroupList& commandListVec) {
    const u32 cmdListNum = commandListVec.mLength;
    if (cmdListNum != 0) {
        unsigned int i0_8 = 0;
        unsigned int i1_8;
        MtObject* v3_3;
        for (;;) {
            MtObject* v1_3 = commandListVec.getBuffer()[static_cast<int>(i0_8)];
            u32 v1_9 = static_cast<nQuest::QuestCommandList*>(v1_3)->mLength;
            if (v1_9 != 0) {
                i1_8 = 0;
                for (;;) {
                    sQuestManagerExt::getInstance()->getQuestMemoryPool()->freeQuestCommand(static_cast<nQuest::cQuestCommand*>(static_cast<MtArray*>(v1_3)->getBuffer()[static_cast<int>(i1_8)]));
                    if (v1_9 != (i1_8 + 1u)) {
                        i1_8 += 1u;
                    } else {
                        break;
                    }
                }
                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_3) + 24)) != 0) {
                    MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(reinterpret_cast<void*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_3) + 24)));
                }
                *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_3) + 24) = 0;
                *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_3) + 8) = 0;
                v3_3 = commandListVec.getBuffer()[static_cast<int>(i0_8)];
            } else {
                v3_3 = v1_3;
            }
            if (v3_3 != nullptr) {
                delete v3_3;
                commandListVec.getBuffer()[static_cast<int>(i0_8)] = nullptr;
            }
            if (cmdListNum != (i0_8 + 1u)) {
                i0_8 += 1u;
            } else {
                break;
            }
        }
        if (commandListVec.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(commandListVec.mpArray));
        }
        commandListVec.mpArray = nullptr;
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&commandListVec) + 8) = 0;
    }
}

void cQuestTask::cQuestProcess::leaderQuestProgress(u32 characterId) {
    executeResultCommand();
    cQuestSvReqQuestProgress* pQuestProgress = static_cast<cQuestSvReqQuestProgress*>(cQuestSvRequestManager::pushRequest(cQuestSvReqQuestProgress::DTI));
    if (pQuestProgress != nullptr) {
        pQuestProgress->setFromClass(this).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&cQuestTask::cQuestProcess::callbackProgress));
        pQuestProgress->setScheduleId(mpParent->getScheduleId()).setProcessNo(mProcessNo).setCharacterId(characterId);
        mStatus = 2;
    }
}

__attribute__((weak)) void cQuestTask::cQuestProcess::initCommand(const nQuest::cQuestCommand* pCommand) {
    DDON_STUB("cQuestTask::cQuestProcess::initCommand")
    /* stub */
}

void cQuestTask::cQuestProcess::updateDeliverItemInfo(u32 itemId, u32 itemNum) {
    if (mpDeliverRequestInfo == nullptr) {
        mpDeliverRequestInfo = new (16u) nQuest::cQuestDeliverRequestInfo;
        if (mpDeliverRequestInfo != nullptr) {
            mpDeliverRequestInfo->mScheduleId = getQuestTask()->getScheduleId();
            nQuest::cDeliverRequestItemInfo* pInfo = new (16u) nQuest::cDeliverRequestItemInfo;
            if (pInfo != nullptr) {
                pInfo->mItemId = itemId;
                pInfo->mNeedItemNum = itemNum;
                mpDeliverRequestInfo->mItemList.add(pInfo);
            }
        }
    } else {
        if (mpDeliverRequestInfo->mItemList.length() > 0) {
            mpDeliverRequestInfo->mItemList[0]->mItemId = itemId;
            mpDeliverRequestInfo->mItemList[0]->mNeedItemNum = itemNum;
        }
    }
    switch (getQuestTask()->getQuestType()) {
    case nQuest::QUEST_TYPE_LIGHT: {
        cLightQuestManager::cLightQuestInfo* pInfo = static_cast<cLightQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_LIGHT))->getLightQuestInfo(getQuestTask()->getScheduleId());
        if (pInfo != nullptr) {
            pInfo->mEnemyGroupId = 0;
            pInfo->mEnemyLevel = 0;
            pInfo->mItemId = itemId;
            pInfo->mNum = itemNum;
        }
        break;
    }
    case nQuest::QUEST_TYPE_PAWN: {
        cPawnQuestManager::cPawnQuestInfo* pInfo = static_cast<cPawnQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN))->getPawnQuestInfo(getQuestTask()->getScheduleId());
        if (pInfo != nullptr) {
            pInfo->setDeliverInfo(itemId, itemNum);
        }
        break;
    }
    default: { break; }
    }
}

void cQuestTask::cQuestProcess::addMarkerAtTargetEnemyInfo(nQuest::TargetEnemyInfoArray& targetEnemeyInfoArray) {
    u32 markerDispType = 3;
    switch (mTargetEnemyMarkerType) {
    case 1:
        return;
    case 2:
        markerDispType = 13;
        break;
    case 3:
        markerDispType = 14;
        break;
    }
    const u32 infoNum = targetEnemeyInfoArray.length();
    for (u32 i = 0; i < infoNum; i++) {
        nQuest::cTargetEnemyInfo* pInfo = targetEnemeyInfoArray[i];
        sQuestManagerExt::getInstance()->getQuestMarkerMgr()->addMarkerAtReturnAreaPos(getQuestTask()->getQuestType(), getQuestTask()->getScheduleId(), mProcessNo, pInfo->getStageNo(), pInfo->getGroupNo(), markerDispType);
    }
}

bool cQuestTask::cQuestProcess::checkNewTalkNpcCore(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() != stageNo) {
        return false;
    }
    // workaround
    auto getNpcId = [](u32 stageNo, u32 groupNo, u32 setNo, u32 questId) -> u32 {
        u32 uniqueId = nLayout::createUniqueIDQuestSet(questId, stageNo, groupNo, setNo);
        uControl* pCtrl = sControlManager::getInstance()->getUnitFromUniqueId(uniqueId);
        if (pCtrl == nullptr) {
            return 0;
        }
        return pCtrl->getNpcId();
    };
    u32 npcId = getNpcId(stageNo, groupNo, setNo, questId == 0 ? static_cast<u32>(getQuestTask()->getQuestId()) : questId);
    if (npcId == 0) {
        return false;
    }
    const bool isTalkExit = sTalkManager::getInstance()->isQuestTalkExited(getQuestTask()->getScheduleId());
    if (!isTalkExit) {
        return false;
    }
    const uDDOModel* pModel = sTalkManager::getInstance()->getTalkTarget();
    if (pModel == nullptr) {
        return false;
    }
    cpComponent* pRootCp = pModel->getRootComponent();
    if (pRootCp == nullptr) {
        return false;
    }
    const u32 uniqueId = pModel->getUnitParam();
    if (nLayout::getUniqueIDKind(uniqueId) != nLayout::U_QUEST) {
        return false;
    }
    cpLayout* pLayoutCp = static_cast<cpLayout*>(pRootCp->find(cpLayout::DTI, true, true));
    if (pLayoutCp == nullptr) {
        return false;
    }
    if (questId == 0) {
        questId = getQuestTask()->getQuestId();
    }
    const bool isSameQuestSeq = pLayoutCp->getQuestId() == questId;
    if (!isSameQuestSeq) {
        return false;
    }
    const bool isSameStageNo = pLayoutCp->getLayoutIdArea() == stageNo;
    if (!isSameStageNo) {
        return false;
    }
    const bool isSameGroupNo = pLayoutCp->getLayoutIdGroup() == groupNo;
    if (!isSameGroupNo) {
        return false;
    }
    const bool isSameSetNo = pLayoutCp->getSetNo() == setNo;
    return isSameSetNo;
}

void cQuestTask::cQuestProcess::addMarker(const nQuest::cQuestCommand* pCommand) const {
    if (pCommand->m_usCommand == 5) {
        if (mpDeliverTargetInfo != nullptr) {
            if (mpDeliverTargetInfo->isQuestSet()) {
                sQuestManagerExt::getInstance()->getQuestMarkerMgr()->addMarkerAtNpcPosQuestSet(getQuestTask()->getQuestType(), getQuestTask()->getScheduleId(), mProcessNo, mpDeliverTargetInfo->getStageNo(), mpDeliverTargetInfo->getGroupNo(), mpDeliverTargetInfo->getSetNo(), getQuestTask()->getQuestId());
            } else {
                sQuestManagerExt::getInstance()->getQuestMarkerMgr()->addMarkerAtNpcPos(getQuestTask()->getQuestType(), getQuestTask()->getScheduleId(), mProcessNo, mpDeliverTargetInfo->getStageNo(), mpDeliverTargetInfo->getNpcId());
            }
        }
        return;
    }
    switch (::nQuestScript::getMarkerTypeFromCheckCommand(pCommand->m_usCommand)) {
    case nQuest::MARKER_DISP_TYPE_LAYOUT_NPC:
        addMarkerAtLayoutNpc(pCommand);
        break;
    case nQuest::MARKER_DISP_TYPE_QUEST_NPC:
        addMarkerAtQuestNpc(pCommand);
        break;
    case nQuest::MARKER_DISP_TYPE_NPC_UNIT:
        addMarkerAtNpcUnit(pCommand);
        break;
    case nQuest::MARKER_DISP_TYPE_ENEMY_ENCOUNT_AREA:
        addMarkerAtEnemyEncountArea(pCommand);
        break;
    case nQuest::MARKER_DISP_TYPE_ENEMY_ENCOUNT_AREA_GM_MAIN:
        addMarkerAtEnemyEncountAreaGmMain(pCommand);
        break;
    case nQuest::MARKER_DISP_TYPE_ENEMY_ENCOUNT_AREA_GM_SUB:
        addMarkerAtEnemyEncountAreaGmSub(pCommand);
        break;
    case nQuest::MARKER_DISP_TYPE_SCENARIO:
        addMarkerAtScenario(pCommand);
        break;
    case nQuest::MARKER_DISP_TYPE_QUEST_OM:
        addMarkerAtQuestOm(pCommand);
        break;
    case nQuest::MARKER_DISP_TYPE_LAYOUT_OM:
        addMarkerAtLayoutOm(pCommand);
        break;
    case nQuest::MARKER_DISP_TYPE_STAGE:
        addMarkerAtStage(pCommand);
        break;
    case nQuest::MARKER_DISP_TYPE_PRT:
    case nQuest::MARKER_DISP_TYPE_PHOTO:
        addMarkerAtPrt(pCommand);
        break;
    case nQuest::MARKER_DISP_TYPE_WHITE_DRAGON:
        addMarkerAtWhiteDragon(pCommand);
        break;
    case nQuest::MARKER_DISP_TYPE_QUEST_BOARD:
        addMarkerAtQuestBoard(pCommand);
        break;
    case nQuest::MARKER_DISP_TYPE_WARP_POINT:
        addMarkerAtWarpPoint(pCommand);
        break;
    case nQuest::MARKER_DISP_TYPE_ARCHIBALD:
        addMarkerAtArchibald(pCommand);
        break;
    case nQuest::MARKER_DISP_TYPE_WAREHOUSE:
        addMarkerAtWarehouse(pCommand);
        break;
    case nQuest::MARKER_DISP_TYPE_MYROOM_RIMSTONE:
        addMarkerAtMyRoomRimStone(pCommand);
        break;
    case nQuest::MARKER_DISP_TYPE_MYROOM_PARTERPAWN:
        addMarkerAtMyRoomPartner(pCommand);
        break;
    case nQuest::MARKER_DISP_TYPE_CLAN_QUEST_BOARD:
        addMarkerAtClanQuestBoard(pCommand);
        break;
    case nQuest::MARKER_DISP_TYPE_RENTEN:
        addMarkerAtRenten(pCommand);
        break;
    default:
        break;
    }
}

void cQuestTask::cQuestProcess::addMarkerAtLayoutNpc(const nQuest::cQuestCommand* pCommand) const {
    const bool isWhiteDragon = pCommand->m_nParam01 == 201 && pCommand->m_nParam02 == 1;
    if (isWhiteDragon) {
        addMarkerAtWhiteDragon(pCommand);
    } else {
        sQuestManagerExt::getInstance()->getQuestMarkerMgr()->addMarkerAtNpcPos(getQuestTask()->getQuestType(), getQuestTask()->getScheduleId(), mProcessNo, pCommand->m_nParam01, pCommand->m_nParam02);
    }
}

void cQuestTask::cQuestProcess::addMarkerAtWarpPoint(const nQuest::cQuestCommand* pCommand) const {
    u32 t0 = pCommand->m_usCommand;
    cQuestMarkerManager* t1 = sQuestManagerExt::getInstance()->getQuestMarkerMgr();
    nQuest::QUEST_TYPE t2 = mpParent->getQuestType();
    if (t0 == 153) {
        t1->addMarkerAtWarpPoint(t2, mpParent->getScheduleId(), mProcessNo, 2);
    } else {
        t1->addMarkerAtWarpPoint(t2, mpParent->getScheduleId(), mProcessNo, static_cast<u32>(pCommand->m_nParam01));
    }
}

cQuestTask::cQuestProcess::cQuestProcess(cQuestTask* pParent) : mpDeliverRequestInfo(nullptr), mpParent(pParent), mpDeliverTargetInfo(nullptr), mPrtUniqueId(0), mDieEmNum(0), mDeliverNpcId(0), mCurrentBlockNo(-1), mProcessNo(0), mStatus(STATUS_EXECUTE_COMMAND), mTargetEnemyMarkerType(TARGET_ENEMY_MARKER_TYPE_DEFAULT), mIsFirst(true), mNowSceHit(false), mIsReturnCheckPoint(false), mIsLeaderOnly(true) {
}

cQuestTask::cQuestProcess::cQuestProcess(const cQuestTask::cQuestProcess& obj) : mpDeliverRequestInfo(nullptr), mpParent(obj.mpParent), mpDeliverTargetInfo(nullptr), mPrtUniqueId(obj.mPrtUniqueId), mDieEmNum(obj.mDieEmNum), mDeliverNpcId(obj.mDeliverNpcId), mCurrentBlockNo(obj.mCurrentBlockNo), mProcessNo(obj.mProcessNo), mStatus(obj.mStatus), mTargetEnemyMarkerType(obj.mTargetEnemyMarkerType), mIsFirst(obj.mIsFirst), mNowSceHit(obj.mNowSceHit), mIsReturnCheckPoint(obj.mIsReturnCheckPoint), mIsLeaderOnly(obj.mIsLeaderOnly) {
    {
        const u32 num = obj.mTargetEnemyInfo.length();
        for (u32 i = 0; i < num; i++) {
            nQuest::TargetEnemyInfoArray* pSrc = obj.mTargetEnemyInfo[i];
            if (pSrc != nullptr) {
                nQuest::TargetEnemyInfoArray* pDest = new (16u) nQuest::TargetEnemyInfoArray(*pSrc);
                mTargetEnemyInfo.add(pDest);
            }
        }
        mTargetEnemyInfo.setAutoDelete(obj.mTargetEnemyInfo.isAutoDelete());
    }
    {
        const u32 num = obj.mKilledTargetEnemyInfo.length();
        for (u32 i = 0; i < num; i++) {
            nQuest::TargetEnemyInfoArray* pSrc = obj.mKilledTargetEnemyInfo[i];
            if (pSrc != nullptr) {
                nQuest::TargetEnemyInfoArray* pDest = new (16u) nQuest::TargetEnemyInfoArray(*pSrc);
                mKilledTargetEnemyInfo.add(pDest);
            }
        }
        mKilledTargetEnemyInfo.setAutoDelete(obj.mKilledTargetEnemyInfo.isAutoDelete());
    }
    {
        const u32 num = obj.mResultCommandList.length();
        for (u32 i = 0; i < num; i++) {
            nQuest::cQuestCommand* pSrc = obj.mResultCommandList[i];
            if (pSrc != nullptr) {
                nQuest::cQuestCommand* pDest = sQuestManagerExt::getInstance()->getQuestMemoryPool()->allocQuestCommand(mpParent);
                pDest->m_usCommand = pSrc->m_usCommand;
                pDest->m_nParam01 = pSrc->m_nParam01;
                pDest->m_nParam02 = pSrc->m_nParam02;
                pDest->m_nParam03 = pSrc->m_nParam03;
                pDest->m_nParam04 = pSrc->m_nParam04;
                mResultCommandList.add(pDest);
            }
        }
        mResultCommandList.setAutoDelete(obj.mResultCommandList.isAutoDelete());
    }
    {
        const u32 num = obj.mCheckCommandGourpList.length();
        for (u32 i = 0; i < num; i++) {
            nQuest::QuestCommandList* pSrc = obj.mCheckCommandGourpList[i];
            if (pSrc != nullptr) {
                nQuest::QuestCommandList* pDest = new (16u) nQuest::QuestCommandList(mpParent, *pSrc);
                mCheckCommandGourpList.add(pDest);
            }
        }
        mCheckCommandGourpList.setAutoDelete(obj.mCheckCommandGourpList.isAutoDelete());
    }
    if (obj.mpDeliverRequestInfo != nullptr) {
        mpDeliverRequestInfo = new (16u) nQuest::cQuestDeliverRequestInfo(*obj.mpDeliverRequestInfo);
    }
    if (obj.mpDeliverTargetInfo != nullptr) {
        mpDeliverTargetInfo = new (16u) nQuest::cDeliverTargetInfo(*obj.mpDeliverTargetInfo);
    }
}

cQuestTask::cQuestProcess::~cQuestProcess() {
    cQuestSvRequestManager::popRequest(this);
    if (getQuestTask()->mProgressProcessNo == mProcessNo) {
        getQuestTask()->mProgressProcessNo = -1;
    }
    deleteCommandList(mResultCommandList);
    deleteCommandList(mCheckCommandGourpList);
    {
        const u32 infoArrayNum = mTargetEnemyInfo.length();
        for (u32 i = 0; i < infoArrayNum; i++) {
            nQuest::TargetEnemyInfoArray* pInfoArray = mTargetEnemyInfo[i];
            pInfoArray->deleteAll(true);
        }
        mTargetEnemyInfo.deleteAll(true);
    }
    {
        const u32 infoArrayNum = mKilledTargetEnemyInfo.length();
        for (u32 i = 0; i < infoArrayNum; i++) {
            nQuest::TargetEnemyInfoArray* pInfoArray = mKilledTargetEnemyInfo[i];
            pInfoArray->deleteAll(true);
        }
        mKilledTargetEnemyInfo.deleteAll(true);
    }
    if (mpDeliverRequestInfo != nullptr) {
        delete mpDeliverRequestInfo;
        mpDeliverRequestInfo = nullptr;
    }
    if (mpDeliverTargetInfo != nullptr) {
        delete mpDeliverTargetInfo;
        mpDeliverTargetInfo = nullptr;
    }
    mpParent = nullptr;
}

void cQuestTask::cQuestProcess::createProperty(MtPropertyList& s) {
}

bool cQuestTask::cQuestProcess::checkTalkNpc(s32 stageNo, s32 npcId, s32 param03, s32 param04) {
    if (getQuestTask()->getQuestType() == nQuest::QUEST_TYPE_MAIN) {
        if (!static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->isSyncFlag()) {
            if (sQuestManagerExt::getInstance()->isAutoPartyProgress(getQuestTask()->getScheduleId())) {
                if (static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->checkSyncData(getQuestTask()->getScheduleIdU32(), mProcessNo, 0)) {
                    static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->onSyncFlag();
                    return false;
                }
            }
        } else if (!sTalkManager::getInstance()->isTalkNow() && static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader()) {
            return true;
        }
    }
    bool retDest = checkTalkNpcCore(stageNo, npcId);
    if (!retDest) {
        return false;
    }
    if (getQuestTask()->getQuestType() != nQuest::QUEST_TYPE_MAIN) {
        return true;
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartyPlayerMemberNum(nParty::JOIN_STATE_NONE) < 2) {
        return true;
    }
    nQuest::cTalkData* pTalkData = getQuestTask()->getTalkData(npcId);
    if (pTalkData == nullptr) {
        return false;
    }
    if (pTalkData->mIsDispOrderUI) {
        return false;
    }
    if (static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->checkSyncData(getQuestTask()->getScheduleIdU32(), mProcessNo, 0)) {
        static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->onSyncFlag();
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkDieEnemy(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 176)) != static_cast<unsigned int>(stageNo))) {
        return false;
    }
    if (setNo > -1) {
        return sSetManager::getInstance()->isKilledEnemy(static_cast<u32>(groupNo), static_cast<u32>(setNo));
    } else {
        return sSetManager::getInstance()->isKilledEnemyGroup(static_cast<u32>(groupNo));
    }
}

bool cQuestTask::cQuestProcess::checkSceHitIn(s32 stageNo, s32 sceNo, s32 param03, s32 param04) {
    sArea* t0 = sArea::getInstance();
    if (static_cast<sAreaExt*>(t0)->isStage()) {
        sArea* t2 = sArea::getInstance();
        cArea* t3 = t2->mpArea[2];
        unsigned int t4 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t3) + 176);
        if (t4 == static_cast<unsigned int>(stageNo)) {
            sScenario* t5 = sScenario::getInstance();
            cScenario* pSce = t5->getScenario(2u, static_cast<u32>(sceNo));
            if (pSce != nullptr) {
                cAreaHit* pArea = pSce->getArea();
                if (pArea != nullptr) {
                    uPlayer* pPl = getMyPlayerInit();
                    if (pPl != nullptr) {
                        unsigned long t8 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pArea) + 0);
                        bool t9 = pArea->collide(static_cast<uDDOModel*>(pPl));
                        return t9;
                    } else {
                        return false;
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
    } else {
        sScenario* t5 = sScenario::getInstance();
        cScenario* pSce = t5->getScenario(2u, static_cast<u32>(sceNo));
        if (pSce != nullptr) {
            cAreaHit* pArea = pSce->getArea();
            if (pArea != nullptr) {
                uPlayer* pPl = getMyPlayerInit();
                if (pPl != nullptr) {
                    unsigned long t8 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pArea) + 0);
                    bool t9 = pArea->collide(static_cast<uDDOModel*>(pPl));
                    return t9;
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
}

bool cQuestTask::cQuestProcess::checkHaveItem(s32 itemId, s32 itemNum, s32 param03, s32 param04) {
    updateDeliverItemInfo(itemId, itemNum);
    switch (getQuestTask()->getQuestType()) {
    case nQuest::QUEST_TYPE_LIGHT: {
        cLightQuestManager::cLightQuestInfo* pInfo = static_cast<cLightQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_LIGHT))->getLightQuestInfo(getQuestTask()->getScheduleId());
        if (pInfo != nullptr) {
            pInfo->mItemId = itemId;
            pInfo->mNum = itemNum;
        }
        getQuestTask()->getTaskParam().onTaskState(cQuestTaskParam::TASK_STATE_PRE_WAIT_DELIVER);
        break;
    }
    case nQuest::QUEST_TYPE_PAWN: {
        cPawnQuestManager::cPawnQuestInfo* pInfo = static_cast<cPawnQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN))->getPawnQuestInfo(getQuestTask()->getScheduleId());
        if (pInfo != nullptr) {
            pInfo->setDeliverInfo(itemId, itemNum);
        }
        break;
    }
    }
    uHuman* pHuman = ::getMyPlayerInit();
    if (pHuman != nullptr && pHuman->isEnable() && pHuman->mpItemBag != nullptr) {
        const u32 totalHaveNum = pHuman->mpItemBag->getItemTotalNum(itemId);
        return static_cast<s32>(totalHaveNum) >= itemNum;
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkDeliverItem(s32 itemId, s32 itemNum, s32 npcId, s32 msgNo) {
    updateDeliverItemInfo(itemId, itemNum);
    if (mpDeliverTargetInfo) {
        u32 targetNpcId = mpDeliverTargetInfo->getNpcId();
        if (mpDeliverTargetInfo->isQuestSet()) {
            u32 uniqueId = nLayout::createUniqueIDQuestSet(getQuestTask()->getQuestId(), mpDeliverTargetInfo->getStageNo(), mpDeliverTargetInfo->getGroupNo(), mpDeliverTargetInfo->getSetNo());
            const u32 stageNo = mpDeliverTargetInfo->getStageNo();
            if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() == stageNo) {
                const uDDOModel* pModel = sTalkManager::getInstance()->getTalkTarget();
                if (pModel && pModel->getUnitParam() == uniqueId) {
                    uControl* pCtrl = pModel->getCtrl();
                    if (pCtrl && pCtrl->getCtrlType() == 16) {
                        targetNpcId = pCtrl->getNpcId();
                    }
                }
            }
        }
        if (targetNpcId && !getQuestTask()->getTalkData(targetNpcId)) {
            getQuestTask()->addTalkData(targetNpcId, 0);
        }
    }
    mDeliverNpcId = npcId;
    const bool isSameNpcId = getQuestTask()->mDeliverDecideNpcId == npcId;
    bool isTargetNpc = false;
    if (mpDeliverTargetInfo) {
        if (mpDeliverTargetInfo->isQuestSet()) {
            u32 uniqueId = nLayout::createUniqueIDQuestSet(getQuestTask()->getQuestId(), mpDeliverTargetInfo->getStageNo(), mpDeliverTargetInfo->getGroupNo(), mpDeliverTargetInfo->getSetNo());
            uControl* pCtrl = sControlManager::getInstance()->getUnitFromUniqueId(uniqueId);
            if (pCtrl) {
                isTargetNpc = pCtrl->getNpcId() == getQuestTask()->mDeliverDecideNpcId;
            }
        } else {
            uControl* pCtrl;
            for (u32 i = 0; i < sControlManager::getInstance()->getUnitNum(); i++) {
                pCtrl = sControlManager::getInstance()->getUnitDirect(i);
                if (pCtrl && pCtrl->getNpcId() == mpDeliverTargetInfo->getNpcId()) {
                    isTargetNpc = true;
                    break;
                }
            }
        }
    }
    if (getQuestTask()->mBoolMember.check(cQuestTask::BOOL_IS_DECIDE_DELIVER_ITEM) && (isSameNpcId || isTargetNpc)) {
        mDeliverNpcId = 0;
        if (msgNo) {
            getQuestTask()->addTalkData(getQuestTask()->mDeliverDecideNpcId, msgNo);
        }
        if (mpDeliverTargetInfo && mpDeliverTargetInfo->getMsgGroupSerial()) {
            getQuestTask()->addTalkData(getQuestTask()->mDeliverDecideNpcId, mpDeliverTargetInfo->getMsgGroupSerial());
        }
        return true;
    }
    getQuestTask()->getTaskParam().onTaskState(cQuestTaskParam::TASK_STATE_WAIT_DELIVER);
    return false;
}

bool cQuestTask::cQuestProcess::checkEmDieLight(s32 enemyId, s32 enemyLv, s32 enemyNum, s32 param04) {
    switch (getQuestTask()->getQuestType()) {
    case nQuest::QUEST_TYPE_LIGHT: {
        cLightQuestManager::cLightQuestInfo* pInfo = static_cast<cLightQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_LIGHT))->getLightQuestInfo(getQuestTask()->getScheduleId());
        if (pInfo != nullptr) {
            pInfo->mEnemyGroupId = enemyId;
            pInfo->mEnemyLevel = enemyLv;
            pInfo->mNum = enemyNum;
        }
        break;
    }
    case nQuest::QUEST_TYPE_PAWN: {
        cPawnQuestManager::cPawnQuestInfo* pInfo = static_cast<cPawnQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN))->getPawnQuestInfo(getQuestTask()->getScheduleId());
        if (pInfo != nullptr) {
            pInfo->setEnemyInfo(enemyId, enemyLv, enemyNum);
        }
        break;
    }
    default:
        break;
    }
    return mDieEmNum >= static_cast<u32>(enemyNum);
}

bool cQuestTask::cQuestProcess::checkQstFlagOn(s32 questId, s32 flagNo, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkQstFlagOff(s32 questId, s32 flagNo, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkMyQstFlagOn(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (mIsLeaderOnly) {
                return false;
            }
        }
    }
    if (getQuestTask()->isSoloQuest()) {
        cQuestPersonalData* pData = getQuestTask()->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_MYSELF);
        if (pData != nullptr) {
            return pData->isFlag(static_cast<u32>(flagNo));
        } else {
            return false;
        }
    } else {
        cQuestPersonalData* pData = getQuestTask()->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_PARTY);
        if (pData != nullptr) {
            return pData->isFlag(static_cast<u32>(flagNo));
        } else {
            return false;
        }
    }
}

bool cQuestTask::cQuestProcess::checkMyQstFlagOff(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (mIsLeaderOnly) {
                return false;
            }
        }
    }
    if (getQuestTask()->isSoloQuest()) {
        cQuestPersonalData* pData = getQuestTask()->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_MYSELF);
        if (pData != nullptr) {
            bool t0 = pData->isFlag(static_cast<u32>(flagNo));
            return !t0;
        } else {
            return false;
        }
    } else {
        cQuestPersonalData* pData = getQuestTask()->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_PARTY);
        if (pData != nullptr) {
            bool t0 = pData->isFlag(static_cast<u32>(flagNo));
            return !t0;
        } else {
            return false;
        }
    }
}

bool cQuestTask::cQuestProcess::checkPadding00(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkPadding01(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkPadding02(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkStageNo(s32 stageNo, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        if (sArea::getInstance()->mpArea[2]->cArea::isInit() && ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 324)) == 0xFFFFFFFFu)) {
            return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 176)) == static_cast<unsigned int>(stageNo);
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkEventEnd(s32 stageNo, s32 eventNo, s32 param03, s32 param04) {
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader() && !getQuestTask()->isSoloQuest()) {
        return false;
    }
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isStage() || !sArea::getInstance()->getArea(2)->isInit()) {
        return false;
    }
    if (sEventManager::getInstance()->mLastPlayEventNo != sEventManager::getInstance()->getEventID(stageNo, eventNo)) {
        return false;
    }
    if (nQuest::isContents(getQuestTask()->getQuestType()) && getQuestTask()->getQuestType() != nQuest::QUEST_TYPE_END_CONTENTS) {
        cCycleQuestManagerBase* pMgr = static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(getQuestTask()->getQuestType()));
        if (pMgr->getRno0() == 2) {
            return false;
        }
        if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() != stageNo) {
            return false;
        }
    }
    const bool isPrologue = stageNo == 101 && eventNo == 0;
    const bool isPlayEnd = !sEventManager::getInstance()->mEventPlay && (getQuestTask()->playsEvent() || isPrologue || nQuest::isContents(getQuestTask()->getQuestType()));
    if (isPlayEnd) {
        sEventManager::getInstance()->clearFsmNpcList();
        return true;
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkPrt(s32 stageNo, s32 x, s32 y, s32 z) {
    u32 t0 = mPrtUniqueId;
    if (t0 == 0) {
        cQuestTask* t1 = getQuestTask();
        u32 t2 = t1->getQuestIdU32();
        s16 t4 = mCurrentBlockNo;
        unsigned char t5 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 182);
        u32 t6 = nLayout::createUniqueIDQuestProcess(t2, t4, stageNo, t5);
        mPrtUniqueId = t6;
        sNetwork* t8 = sNetwork::getInstance();
        cNetGameServer* t9 = static_cast<sNetworkExt*>(t8)->getGameServer();
        u32 t10 = t9->mLeaderCharacterId;
        u32 t11 = t9->mLobbyCharacterId;
        if (t10 == t11) {
            sQuestManagerExt* t12 = sQuestManagerExt::getInstance();
            cPRTManager* t13 = t12->getPRTMgr();
            bool t15 = t13->getAdvanceFlag();
            if (t15) {
                sQuestManagerExt* t16 = sQuestManagerExt::getInstance();
                cPRTManager* t17 = t16->getPRTMgr();
                u8 t19 = t17->mAdvancePRTOMType;
                if (t19 == 1) {
                    return false;
                } else {
                    sQuestManagerExt* t20 = sQuestManagerExt::getInstance();
                    cPRTManager* t21 = t20->getPRTMgr();
                    u16 t23 = t21->mAdvancePRT.questNo;
                    u8 t24 = t21->mAdvancePRT.blockNo;
                    u16 t25 = t21->mAdvancePRT.stageNo;
                    u8 t26 = t21->mAdvancePRT.processNo;
                    const u32 advancePrtUniqueId = nLayout::createUniqueIDQuestProcess(t23, t24, t25, t26);
                    return mPrtUniqueId == advancePrtUniqueId;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        sNetwork* t8 = sNetwork::getInstance();
        cNetGameServer* t9 = static_cast<sNetworkExt*>(t8)->getGameServer();
        u32 t10 = t9->mLeaderCharacterId;
        u32 t11 = t9->mLobbyCharacterId;
        if (t10 == t11) {
            sQuestManagerExt* t12 = sQuestManagerExt::getInstance();
            cPRTManager* t13 = t12->getPRTMgr();
            bool t15 = t13->getAdvanceFlag();
            if (t15) {
                sQuestManagerExt* t16 = sQuestManagerExt::getInstance();
                cPRTManager* t17 = t16->getPRTMgr();
                u8 t19 = t17->mAdvancePRTOMType;
                if (t19 == 1) {
                    return false;
                } else {
                    sQuestManagerExt* t20 = sQuestManagerExt::getInstance();
                    cPRTManager* t21 = t20->getPRTMgr();
                    u16 t23 = t21->mAdvancePRT.questNo;
                    u8 t24 = t21->mAdvancePRT.blockNo;
                    u16 t25 = t21->mAdvancePRT.stageNo;
                    u8 t26 = t21->mAdvancePRT.processNo;
                    const u32 advancePrtUniqueId = nLayout::createUniqueIDQuestProcess(t23, t24, t25, t26);
                    return mPrtUniqueId == advancePrtUniqueId;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    }
}

bool cQuestTask::cQuestProcess::checkClearcount(s32 minCount, s32 maxCount, s32 param03, s32 param04) {
    const s32 clearNum = getQuestTask()->getClearNum();
    return (maxCount >= clearNum) && (clearNum >= minCount);
}

bool cQuestTask::cQuestProcess::checkSceFlagOn(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkSceFlagOff(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkTouchActToNpc(s32 stageNo, s32 npcId, s32 param03, s32 param04) {
    if (getQuestTask()->getQuestType() == nQuest::QUEST_TYPE_MAIN) {
        if (static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->checkSyncData(getQuestTask()->getScheduleIdU32(), mProcessNo, 0)) {
            if (static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->isSyncFlag()) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader()) {
                    getQuestTask()->getTaskParam().offTaskState(cQuestTaskParam::TASK_STATE_CHECK_TOUCH_NPC);
                    return true;
                }
            }
        }
    }
    getQuestTask()->addTalkData(npcId, 0);
    getQuestTask()->getTaskParam().onTaskState(cQuestTaskParam::TASK_STATE_CHECK_TOUCH_NPC);
    if (getQuestTask()->getQuestType() == nQuest::QUEST_TYPE_MAIN) {
        if (sQuestManagerExt::getInstance()->isAutoPartyProgress(getQuestTask()->getScheduleId())) {
            if (static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->checkSyncData(getQuestTask()->getScheduleIdU32(), mProcessNo, 0)) {
                if (!static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->isSyncFlagMySelf()) {
                    static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->onSyncFlag();
                    return false;
                }
            }
        }
    }
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() != stageNo) {
        return false;
    }
    const bool sameStage = sGame::getInstance()->mStageNo == stageNo;
    if (!sameStage) {
        return false;
    }
    const bool isTargetNpc = sTalkManager::getInstance()->getNpcId() == npcId;
    if (!isTargetNpc) {
        return false;
    }
    const bool isTalkExit = sTalkManager::getInstance()->isQuestTalkExited(getQuestTask()->getScheduleId());
    if (!isTalkExit) {
        return false;
    }
    if (getQuestTask()->getQuestType() == nQuest::QUEST_TYPE_MAIN) {
        if (static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->checkSyncData(getQuestTask()->getScheduleIdU32(), mProcessNo, 0)) {
            static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->onSyncFlag();
        }
        return false;
    }
    getQuestTask()->getTaskParam().offTaskState(cQuestTaskParam::TASK_STATE_CHECK_TOUCH_NPC);
    return true;
}

bool cQuestTask::cQuestProcess::checkOrderDecide(s32 npcId, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkIsEndCycle(s32 param01, s32 param02, s32 param03, s32 param04) {
    bool t0 = static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01))->isClear();
    bool t1 = static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_04))->isClear();
    return t0 || t1;
}

bool cQuestTask::cQuestProcess::checkIsInterruptCycle(s32 param01, s32 param02, s32 param03, s32 param04) {
    bool t0 = static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01))->isInterrupt();
    bool t1 = static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_04))->isInterrupt();
    return t0 || t1;
}

bool cQuestTask::cQuestProcess::checkIsFailedCycle(s32 param01, s32 param02, s32 param03, s32 param04) {
    bool t0 = static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01))->isFailed();
    bool t1 = static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_04))->isFailed();
    return t0 || t1;
}

bool cQuestTask::cQuestProcess::checkIsEndResult(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkNpcTalkAndOrderUi(s32 stageNo, s32 npcId, s32 noOrderGroupSerial, s32 param04) {
    nQuest::cTalkData* pTalkData = getQuestTask()->getTalkData(npcId);
    if (pTalkData != nullptr) {
        pTalkData->mIsDispOrderUI = true;
        pTalkData->mNoOrderGroupSerial = noOrderGroupSerial;
    }
    const bool isTalkNpc = checkTalkNpc(stageNo, npcId, 0, 0);
    if (!isTalkNpc) {
        return false;
    }
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() != stageNo) {
        return false;
    }
    const bool isUIDecide = sQuestManagerExt::getInstance()->isOrderUIDecide(getQuestTask()->getScheduleId());
    if (!isUIDecide) {
        return false;
    }
    if (pTalkData != nullptr) {
        pTalkData->mIsDispOrderUI = false;
    }
    return sQuestManagerExt::getInstance()->isBlankLeaderOrder();
}

bool cQuestTask::cQuestProcess::checkNpcTouchAndOrderUi(s32 stageNo, s32 npcId, s32 noOrderGroupSerial, s32 param04) {
    if (getQuestTask()->getQuestType() == nQuest::QUEST_TYPE_MAIN) {
        if (static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->checkSyncData(getQuestTask()->getScheduleIdU32(), mProcessNo, 0)) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader()) {
                if (static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->isSyncFlag()) {
                    return sQuestManagerExt::getInstance()->isBlankLeaderOrder();
                }
            }
        }
    }
    getQuestTask()->addTalkData(npcId, 0);
    if (getQuestTask()->getQuestType() == nQuest::QUEST_TYPE_MAIN) {
        if (sQuestManagerExt::getInstance()->isAutoPartyProgress(getQuestTask()->getScheduleId())) {
            if (static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->checkSyncData(getQuestTask()->getScheduleIdU32(), mProcessNo, 0)) {
                if (!static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->isSyncFlagMySelf()) {
                    static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->onSyncFlag();
                    return false;
                }
            }
        }
    }
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() != stageNo) {
        return false;
    }
    nQuest::cTalkData* pTalkData = getQuestTask()->getTalkData(npcId);
    if (pTalkData != nullptr) {
        pTalkData->mIsDispOrderUI = true;
        pTalkData->mNoOrderGroupSerial = noOrderGroupSerial;
    }
    const bool sameStage = sGame::getInstance()->mStageNo == stageNo;
    if (!sameStage) {
        return false;
    }
    const bool isTargetNpc = sTalkManager::getInstance()->getNpcId() == npcId;
    if (!isTargetNpc) {
        return false;
    }
    const bool isUIDecide = sQuestManagerExt::getInstance()->isOrderUIDecide(getQuestTask()->getScheduleId());
    if (!isUIDecide) {
        return false;
    }
    if (getQuestTask()->getQuestType() == nQuest::QUEST_TYPE_MAIN) {
        if (static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->checkSyncData(getQuestTask()->getScheduleIdU32(), mProcessNo, 0)) {
            static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->onSyncFlag();
        }
        return false;
    }
    if (pTalkData != nullptr) {
        pTalkData->mIsDispOrderUI = false;
    }
    return sQuestManagerExt::getInstance()->isBlankLeaderOrder();
}

bool cQuestTask::cQuestProcess::checkStageNoNotEq(s32 stageNo, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        if (sArea::getInstance()->mpArea[2]->cArea::isInit() && ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 324)) == 0xFFFFFFFFu)) {
            return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 176)) != static_cast<unsigned int>(stageNo);
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkWarlevel(s32 warLevel, s32 param02, s32 param03, s32 param04) {
    if (mIsFirst) {
        const cQuestManagerBase* t1 = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01);
        const bool sameWarLevel = *reinterpret_cast<const s32*>(reinterpret_cast<const char*>(t1) + 0xe8) == warLevel;
        return sameWarLevel;
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkTalkNpcWithoutMarker(s32 stageNo, s32 npcId, s32 param03, s32 param04) {
    if (sGame::getInstance()->mStageNo == stageNo) {
        if (npcId == sTalkManager::getInstance()->getNpcId()) {
            sTalkManager* t1 = sTalkManager::getInstance();
            bool t2 = t1->isQuestTalkExited(getQuestTask()->getScheduleId());
            return t2;
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkHaveMoney(s32 gold, s32 type, s32 param03, s32 param04) {
    u32 have = sItemManager::mpInstance->mPoint[1];
    if (type == 1) {
        if (have < static_cast<u32>(gold)) {
            return true;
        }
    } else if (type == 0) {
        if (have >= static_cast<u32>(gold)) {
            return true;
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkSetQuestClearNum(s32 clearNum, s32 areaId, s32 param03, s32 param04) {
    cQuestTask* pTask = getQuestTask();
    if (pTask->mNoticeInfo.check(5)) {
        if (areaId > 0) {
            for (u32 i = 0; i < 4; i++) {
                if (pTask->mClearSetQuestAreaId[i] == areaId) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkMakeCraft(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkPlayEmotion(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkIsEndTimer(s32 timerNo, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->getTaskParam().getTimer(static_cast<u32>(timerNo)) == 0;
}

bool cQuestTask::cQuestProcess::checkIsEnemyFound(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() != stageNo) {
        return false;
    }
    for (u32 i = 0; i < sEnemyManager::getInstance()->getUnitNum(); i++) {
        estUnitType<uBaseModel, void> t1 = sEnemyManager::getInstance()->getUnitDirect(i);
        // workaround
        uCharacter* pModel = static_cast<uCharacter*>(reinterpret_cast<uBaseModel*&>(t1));
        if (pModel == nullptr) {
            continue;
        }
        s32 uniqueId = pModel->getUnitParam();
        s32 unitStageId = nLayout::getUniqueIDStageId(uniqueId);
        s32 unitGroupNo = nLayout::getUniqueIDLayoutGroup(uniqueId);
        s32 unitLayoutId = nLayout::getUniqueIDLayoutID(uniqueId);
        if (unitStageId != static_cast<sAreaExt*>(sArea::getInstance())->convertStageId(stageNo) || unitGroupNo != groupNo) {
            continue;
        }
        if (!(nQuest::QUEST_ID(pModel->getQuestId()) == getQuestTask()->getQuestId())) {
            continue;
        }
        if (pModel->getThinkMode() == 1 || pModel->isDead()) {
            if (setNo < 0 || unitLayoutId == setNo) {
                return true;
            }
        }
    }
    if (setNo >= 0) {
        nLayout::stUniqueID uniqueId(nLayout::U_ENEMY, groupNo, setNo, static_cast<sAreaExt*>(sArea::getInstance())->convertStageId(stageNo));
        cContextInstance* pInst = sContextManager::getInstance()->getContextInstFromUniqueId(uniqueId.mUniqueId);
        if (pInst != nullptr && sContextManager::getInstance()->isDeadEnemy(uniqueId.mUniqueId) && cContextInterface::getQuestId(pInst, nullptr) == getQuestTask()->getQuestIdU32()) {
            return true;
        }
    } else {
        for (u32 i = 0; i < 32; i++) {
            nLayout::stUniqueID uniqueId(nLayout::U_ENEMY, groupNo, i, static_cast<sAreaExt*>(sArea::getInstance())->convertStageId(stageNo));
            cContextInstance* pInst = sContextManager::getInstance()->getContextInstFromUniqueId(uniqueId.mUniqueId);
            if (pInst != nullptr && sContextManager::getInstance()->isDeadEnemy(uniqueId.mUniqueId) && cContextInterface::getQuestId(pInst, nullptr) == getQuestTask()->getQuestIdU32()) {
                return true;
            }
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkRandomEq(s32 randomNo, s32 value, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (!mIsLeaderOnly) {
                if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                    return value == getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
                }
            }
        } else {
            if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                return value == getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
            }
        }
    } else {
        if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
            return value == getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkRandomNotEq(s32 randomNo, s32 value, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (!mIsLeaderOnly) {
                if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                    return value != getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
                }
            }
        } else {
            if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                return value != getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
            }
        }
    } else {
        if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
            return value != getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkRandomLess(s32 randomNo, s32 value, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (!mIsLeaderOnly) {
                if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                    return getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo)) < value;
                }
            }
        } else {
            if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                return getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo)) < value;
            }
        }
    } else {
        if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
            return getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo)) < value;
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkRandomNotGreater(s32 randomNo, s32 value, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (!mIsLeaderOnly) {
                if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                    return value >= getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
                }
            }
        } else {
            if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                return value >= getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
            }
        }
    } else {
        if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
            return value >= getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkRandomGreater(s32 randomNo, s32 value, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (!mIsLeaderOnly) {
                if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                    return value < getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
                }
            }
        } else {
            if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                return value < getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
            }
        }
    } else {
        if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
            return value < getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo));
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkRandomNotLess(s32 randomNo, s32 value, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (!mIsLeaderOnly) {
                if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                    return getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo)) >= value;
                }
            }
        } else {
            if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
                return getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo)) >= value;
            }
        }
    } else {
        if (getQuestTask()->getTaskParam().hasRandom(static_cast<u32>(randomNo))) {
            return getQuestTask()->getTaskParam().getRandom(static_cast<u32>(randomNo)) >= value;
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkClearcount02(s32 div, s32 value, s32 param03, s32 param04) {
    const s32 clearNum = static_cast<s32>(mpParent->getClearNum());
    const s32 mod = clearNum % div;
    return mod == value;
}

bool cQuestTask::cQuestProcess::checkIngameTimeRangeEq(s32 minTime, s32 maxTime, s32 param03, s32 param04) {
    s32 hour = sGame::getInstance()->getGameHour();
    if (maxTime < minTime) {
        return (hour >= minTime) || (hour < maxTime);
    } else {
        return (hour >= minTime) && (hour < maxTime);
    }
}

bool cQuestTask::cQuestProcess::checkIngameTimeRangeNotEq(s32 minTime, s32 maxTime, s32 param03, s32 param04) {
    s32 hour = sGame::getInstance()->getGameHour();
    if (maxTime < minTime) {
        return ((hour >= minTime) || (hour < maxTime)) == false;
    } else {
        return ((hour >= minTime) && (hour < maxTime)) == false;
    }
}

bool cQuestTask::cQuestProcess::checkPlHp(s32 hpRate, s32 type, s32 param03, s32 param04) {
    extern uPlayer* getMyPlayerInit();
    uPlayer* pPlayer = getMyPlayerInit();
    if (pPlayer != nullptr) {
        u32 hp_rate = static_cast<u32>(pPlayer->getHpRate(0) * 100.0f);
        switch (type) {
        case 0:
            return static_cast<s32>(hp_rate) >= hpRate;
        case 1:
            return static_cast<s32>(hp_rate) < hpRate;
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkEmHpNotLess(s32 stageNo, s32 groupNo, s32 setNo, s32 hpRate) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() != stageNo) {
        return false;
    }
    uCharacter* pEnemy = static_cast<uCharacter*>(sEnemyManager::getInstance()->getLayoutUnit(nLayout::stLayoutID(stageNo, groupNo), setNo));
    if (pEnemy != nullptr) {
        if (!pEnemy->isSetupPassed()) {
            return false;
        }
        u32 hp_rate = static_cast<u32>(pEnemy->getHpRate(0) * 100.0f);
        return static_cast<s32>(hp_rate) >= hpRate;
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkEmHpLess(s32 stageNo, s32 groupNo, s32 setNo, s32 hpRate) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() != stageNo) {
        return false;
    }
    uCharacter* pEnemy = static_cast<uCharacter*>(sEnemyManager::getInstance()->getLayoutUnit(nLayout::stLayoutID(stageNo, groupNo), setNo));
    if (pEnemy != nullptr) {
        if (!pEnemy->isSetupPassed()) {
            return false;
        }
        u32 hp_rate = static_cast<u32>(pEnemy->getHpRate(0) * 100.0f);
        return static_cast<s32>(hp_rate) < hpRate;
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkWeatherEq(s32 weatherId, s32 param02, s32 param03, s32 param04) {
    return weatherId == static_cast<int>(sGame::getInstance()->getWeatherID());
}

bool cQuestTask::cQuestProcess::checkWeatherNotEq(s32 weatherId, s32 param02, s32 param03, s32 param04) {
    return weatherId != static_cast<int>(sGame::getInstance()->getWeatherID());
}

bool cQuestTask::cQuestProcess::checkPlJobEq(s32 jobId, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(392) == sNetworkExt::NET_STAT_REQ) {
        return false;
    }
    extern uPlayer* getMyPlayerInit();
    uPlayer* pPl = getMyPlayerInit();
    if (pPl != nullptr) {
        return pPl->getJob() == jobId;
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkPlJobNotEq(s32 jobId, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[392] == sNetworkExt::NET_STAT_REQ) {
        return false;
    } else {
        uPlayer* pPlayer = getMyPlayerInit();
        if (pPlayer != nullptr) {
            if (pPlayer->mpContextPlayerInfo != nullptr) {
                return static_cast<unsigned int>(pPlayer->mpContextPlayerInfo->mCurrentJob_pri) != static_cast<unsigned int>(jobId);
            } else {
                return jobId != 255;
            }
        } else {
            return false;
        }
    }
}

bool cQuestTask::cQuestProcess::checkPlSexEq(s32 sex, s32 param02, s32 param03, s32 param04) {
    uPlayer* pPlayer = getMyPlayerInit();
    if (pPlayer != nullptr) {
        u32 t0 = cContextInterface::getSex(pPlayer->mContextInterface.mpContextInstance);
        return sex == static_cast<int>(t0);
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkPlSexNotEq(s32 sex, s32 param02, s32 param03, s32 param04) {
    uPlayer* pPlayer = getMyPlayerInit();
    if (pPlayer != nullptr) {
        u32 t0 = cContextInterface::getSex(pPlayer->mContextInterface.mpContextInstance);
        return sex != static_cast<int>(t0);
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkSceHitOut(s32 stageNo, s32 sceNo, s32 param03, s32 param04) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() != stageNo) {
        return false;
    }
    cScenario* pSce = sScenario::getInstance()->getScenario(2, sceNo);
    if (pSce == nullptr) {
        return false;
    }
    cAreaHit* pArea = pSce->getArea();
    if (pArea == nullptr) {
        return false;
    }
    uPlayer* pPl = ::getMyPlayerInit();
    if (pPl == nullptr) {
        return false;
    }
    const bool oldSceHit = mNowSceHit;
    mNowSceHit = pArea->collide(pPl);
    const bool rlsSceHit = (oldSceHit != mNowSceHit) && oldSceHit;
    return rlsSceHit;
}

bool cQuestTask::cQuestProcess::checkWaitOrder(s32 param01, s32 param02, s32 param03, s32 param04) {
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader()) {
        return false;
    }
    sQuestManagerExt::getInstance()->csLock();
    bool isEnableOrder = getQuestTask()->getEnableOrderList() == nQuest::RET_DIS_ORDER_CONDITION_TYPE_NONE;
    if (!isEnableOrder) {
        sQuestManagerExt::getInstance()->csUnlock();
        return false;
    }
    sQuestManagerExt::getInstance()->csUnlock();
    if (!sQuestManagerExt::getInstance()->isWaitOrderQuest(getQuestTask()->getScheduleId()) && !sQuestManagerExt::getInstance()->isBlankLeaderOrder()) {
        sQuestManagerExt::getInstance()->addWaitOrder(getQuestTask()->getScheduleId());
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getGameSessionPlayerMemberNum(true) >= 2) {
            sQuestManagerExt::getInstance()->addSystemLog(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 209), getQuestTask()->getQuestId(), nullptr, nullptr, false, 20, false);
        } else {
            sQuestManagerExt::getInstance()->addSystemLog(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 50), getQuestTask()->getQuestId(), nullptr, nullptr, false, 20, false);
        }
        getQuestTask()->offProgressWaitOrder();
    }
    if (getQuestTask()->isProgressWaitOrder() && !sQuestManagerExt::getInstance()->isBlankLeaderOrder()) {
        getQuestTask()->callbackStartWaitOrder(mProcessNo);
    }
    return getQuestTask()->isProgressWaitOrder();
}

bool cQuestTask::cQuestProcess::checkOmSetTouch(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    if (getQuestTask()->mpTouchOmInfo != nullptr) {
        const u32 t0 = getQuestTask()->mpTouchOmInfo->getLayoutId().mLayoutID;
        u32 t1 = getQuestTask()->mpTouchOmInfo->getSetNo();
        if (t0 == static_cast<unsigned int>(static_cast<s32>(static_cast<unsigned int>(groupNo) * 1024) | (stageNo & 1023))) {
            if (setNo == static_cast<int>(t1)) {
                return getQuestTask()->mNoticeInfo.check(3u);
            }
        }
        return false;
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkOmReleaseTouch(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    if (getQuestTask()->mpTouchOmInfo != nullptr) {
        const u32 t0 = getQuestTask()->mpTouchOmInfo->getLayoutId().mLayoutID;
        u32 t1 = getQuestTask()->mpTouchOmInfo->getSetNo();
        if (t0 == static_cast<unsigned int>(static_cast<s32>(static_cast<unsigned int>(groupNo) * 1024) | (stageNo & 1023))) {
            if (setNo == static_cast<int>(t1)) {
                return getQuestTask()->mNoticeInfo.check(4u);
            }
        }
        return false;
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkJobLevelNotLess(s32 checkType, s32 level, s32 param03, s32 param04) {
    uPlayer* pPlayer = ::getMyPlayerInit();
    if (pPlayer == nullptr) {
        return false;
    }
    cContextPlayerInfo* pCtxtPlInfo = pPlayer->getContextPlayerInfo();
    if (pCtxtPlInfo == nullptr) {
        return false;
    }
    if (checkType == 1) {
        return pCtxtPlInfo->getLevel() >= level;
    }
    s32 maxJobLevel = 0;
    for (u32 i = nHuman::JOB_ID_TOP; i < nHuman::JOB_ID_END; i++) {
        s32 jobLevel = pCtxtPlInfo->getLevelJob(i);
        if (jobLevel > maxJobLevel) {
            maxJobLevel = jobLevel;
        }
    }
    return maxJobLevel >= level;
}

bool cQuestTask::cQuestProcess::checkJobLevelLess(s32 checkType, s32 level, s32 param03, s32 param04) {
    uPlayer* pPlayer = ::getMyPlayerInit();
    if (pPlayer == nullptr) {
        return false;
    }
    cContextPlayerInfo* pCtxtPlInfo = pPlayer->getContextPlayerInfo();
    if (pCtxtPlInfo == nullptr) {
        return false;
    }
    if (checkType == 1) {
        return pCtxtPlInfo->getLevel() < level;
    }
    s32 maxJobLevel = 0;
    for (u32 i = nHuman::JOB_ID_TOP; i < nHuman::JOB_ID_END; i++) {
        s32 jobLevel = pCtxtPlInfo->getLevelJob(i);
        if (jobLevel > maxJobLevel) {
            maxJobLevel = jobLevel;
        }
    }
    return maxJobLevel < level;
}

bool cQuestTask::cQuestProcess::checkMyQstFlagOnFromFsm(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (mIsLeaderOnly) {
                return false;
            }
        }
    }
    if (getQuestTask()->isSoloQuest()) {
        cQuestPersonalData* pData = getQuestTask()->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_MYSELF);
        if (pData != nullptr) {
            return pData->isFlagFsm(static_cast<u32>(flagNo));
        } else {
            return false;
        }
    } else {
        cQuestPersonalData* pData = getQuestTask()->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_PARTY);
        if (pData != nullptr) {
            return pData->isFlagFsm(static_cast<u32>(flagNo));
        } else {
            return false;
        }
    }
}

bool cQuestTask::cQuestProcess::checkSceHitInWithoutMarker(s32 stageNo, s32 sceNo, s32 param03, s32 param04) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 176)) != static_cast<unsigned int>(stageNo))) {
        return false;
    }
    cScenario* t0 = sScenario::getInstance()->getScenario(2u, static_cast<u32>(sceNo));
    if (t0 != nullptr) {
        cAreaHit* t1 = t0->getArea();
        if (t1 != nullptr) {
            uPlayer* t2 = getMyPlayerInit();
            if (t2 != nullptr) {
                return t1->collide(static_cast<uDDOModel*>(t2));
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

bool cQuestTask::cQuestProcess::checkSceHitOutWithoutMarker(s32 stageNo, s32 sceNo, s32 param03, s32 param04) {
    return checkSceHitOut(stageNo, sceNo, param03, param04);
}

bool cQuestTask::cQuestProcess::checkKeyItemPoint(s32 idx, s32 num, s32 param03, s32 param04) {
    return getQuestTask()->getTaskParam().getKeyItemPoint(static_cast<u32>(idx)) >= static_cast<unsigned int>(num);
}

bool cQuestTask::cQuestProcess::checkIsNotEndTimer(s32 timerNo, s32 param02, s32 param03, s32 param04) {
    return static_cast<unsigned int>(getQuestTask()->getTaskParam().getTimer(static_cast<u32>(timerNo)) + 1) > 1;
}

bool cQuestTask::cQuestProcess::checkIsMainQuestClear(s32 questId, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (mIsLeaderOnly) {
                return false;
            }
        }
    }
    return sQuestManagerExt::getInstance()->isClearedMainQuest(nQuest::QUEST_ID(static_cast<u32>(questId)));
}

bool cQuestTask::cQuestProcess::checkDogmaOrb(s32 param01, s32 param02, s32 param03, s32 param04) {
    bool isDogmaOrb = getQuestTask()->mNoticeInfo.check(8);
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isCompleteMaintenanceRequest()) {
        for (u32 i = 0; i < 4; i++) {
            if (static_cast<sGUIExt*>(sGUI::getInstance())->getDogmaOrbAllPageParcent(i) > 0) {
                isDogmaOrb = true;
                break;
            }
        }
    }
    if (getQuestTask()->getQuestType() == nQuest::QUEST_TYPE_MAIN) {
        if (static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->checkSyncData(getQuestTask()->getScheduleIdU32(), mProcessNo, 0)) {
            if (static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->isSyncFlag()) {
                return true;
            }
        }
        if (isDogmaOrb || sQuestManagerExt::getInstance()->isAutoPartyProgress(getQuestTask()->getScheduleId())) {
            static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->onSyncFlag();
        }
        return false;
    }
    return isDogmaOrb;
}

bool cQuestTask::cQuestProcess::checkIsEnemyFoundForOrder(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    sQuestManagerExt::getInstance()->csLock();
    bool isEnableOrder = getQuestTask()->getEnableOrderList() == nQuest::RET_DIS_ORDER_CONDITION_TYPE_NONE;
    if (!isEnableOrder) {
        sQuestManagerExt::getInstance()->csUnlock();
        return false;
    }
    sQuestManagerExt::getInstance()->csUnlock();
    return checkIsEnemyFound(stageNo, groupNo, setNo, param04);
}

bool cQuestTask::cQuestProcess::checkIsTutorialFlagOn(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    return sFlag::getInstance()->chkFlag_TutoTarget(flagNo);
}

bool cQuestTask::cQuestProcess::checkQuestOmSetTouch(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    if (!checkOmSetTouch(stageNo, groupNo, setNo, questId)) {
        return false;
    }
    nQuest::QUEST_ID checkQuestId(questId);
    if (checkQuestId == nQuest::INVALID_QUEST_ID) {
        checkQuestId = getQuestTask()->getQuestId();
    }
    return sQuestManagerExt::getInstance()->getQuestSeq(checkQuestId) == getQuestTask()->mpTouchOmInfo->getQuestSequence();
}

bool cQuestTask::cQuestProcess::checkQuestOmReleaseTouch(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    if (!checkOmReleaseTouch(stageNo, groupNo, setNo, param04)) {
        return false;
    }
    nQuest::QUEST_ID checkQuestId(param04);
    if (checkQuestId == nQuest::INVALID_QUEST_ID) {
        checkQuestId = getQuestTask()->getQuestId();
    }
    return sQuestManagerExt::getInstance()->getQuestSeq(checkQuestId) == getQuestTask()->mpTouchOmInfo->getQuestSequence();
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkNewTalkNpc(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    DDON_STUB("cQuestTask::cQuestProcess::checkNewTalkNpc")
    return {};
}

bool cQuestTask::cQuestProcess::checkNewTalkNpcWithoutMarker(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    return checkNewTalkNpcCore(stageNo, groupNo, setNo, questId);
}

bool cQuestTask::cQuestProcess::checkIsTutorialQuestClear(s32 questId, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (mIsLeaderOnly) {
                return false;
            }
        }
    }
    return sQuestManagerExt::getInstance()->isClearedTutorialQuest(nQuest::QUEST_ID(static_cast<u32>(questId)));
}

bool cQuestTask::cQuestProcess::checkIsMainQuestOrder(s32 questId, s32 param02, s32 param03, s32 param04) {
    sQuestManagerExt::getInstance()->csLock();
    cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN)->getQuestTask(nQuest::QUEST_ID(questId));
    if (pTask == nullptr) {
        sQuestManagerExt::getInstance()->csUnlock();
        return false;
    }
    sQuestManagerExt::getInstance()->csUnlock();
    return pTask->isMyOrder();
}

bool cQuestTask::cQuestProcess::checkIsTutorialQuestOrder(s32 questId, s32 param02, s32 param03, s32 param04) {
    sQuestManagerExt::getInstance()->csLock();
    cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_TUTORIAL)->getQuestTask(nQuest::QUEST_ID(questId));
    if (pTask == nullptr) {
        sQuestManagerExt::getInstance()->csUnlock();
        return false;
    }
    sQuestManagerExt::getInstance()->csUnlock();
    return pTask->isMyOrder();
}

bool cQuestTask::cQuestProcess::checkIsTouchPawnDungeonOm(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkIsOpenDoorOmQuestSet(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() != stageNo) {
        return false;
    }
    nQuest::QUEST_ID targetQuestId(questId);
    if (targetQuestId == nQuest::INVALID_QUEST_ID) {
        targetQuestId = getQuestTask()->getQuestId();
    }
    u32 uniqueId = nLayout::createUniqueIDQuestSet(targetQuestId, stageNo, groupNo, setNo);
    return sOmManager::getInstance()->isOpenEndDoor(uniqueId);
}

bool cQuestTask::cQuestProcess::checkEmDieForRandomDungeon(s32 stageNo, s32 enemyId, s32 enemyNum, s32 param04) {
    u32 t0 = sQuestManagerExt::getInstance()->getKilledEnemyNum(static_cast<u32>(stageNo), static_cast<u32>(enemyId));
    u32 t1 = mDieEmNum;
    mDieEmNum = t1 + t0;
    return (t1 + t0) >= static_cast<unsigned int>(enemyNum);
}

bool cQuestTask::cQuestProcess::checkNpcHpNotLess(s32 stageNo, s32 groupNo, s32 setNo, s32 hpRate) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() != stageNo) {
        return false;
    }
    u32 uniqueId = nLayout::createUniqueIDQuestSet(getQuestTask()->getQuestId(), stageNo, groupNo, setNo);
    uBaseModel* pModel = sSetManager::getInstance()->getLayoutUnit(uniqueId);
    if (pModel == nullptr) {
        return false;
    }
    uNpc* pNpc = static_cast<uNpc*>(pModel->cast(uNpc::DTI));
    if (pNpc == nullptr) {
        return false;
    }
    return pNpc->getHpRate(0) * 100.0f >= hpRate;
}

bool cQuestTask::cQuestProcess::checkNpcHpLess(s32 stageNo, s32 groupNo, s32 setNo, s32 hpRate) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() != stageNo) {
        return false;
    }
    u32 uniqueId = nLayout::createUniqueIDQuestSet(getQuestTask()->getQuestId(), stageNo, groupNo, setNo);
    uBaseModel* pModel = sSetManager::getInstance()->getLayoutUnit(uniqueId);
    if (pModel == nullptr) {
        return false;
    }
    uNpc* pNpc = static_cast<uNpc*>(pModel->cast(uNpc::DTI));
    if (pNpc == nullptr) {
        return false;
    }
    return pNpc->getHpRate(0) * 100.0f < hpRate;
}

bool cQuestTask::cQuestProcess::checkIsEnemyFoundWithoutMarker(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    return checkIsEnemyFound(stageNo, groupNo, setNo, param04);
}

bool cQuestTask::cQuestProcess::checkIsEventBoardAccepted(s32 param01, s32 param02, s32 param03, s32 param04) {
    if (getQuestTask()->mNoticeInfo.check(9u)) {
        nQuest::SCHEDULE_ID frame64(getQuestTask()->getScheduleId());
        bool t1 = frame64.nQuest::SCHEDULE_ID::operator==(sQuestManagerExt::getInstance()->getEventBoardQuestAcceptedScheduleId());
        return t1;
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkWorldManageQuestFlagOn(s32 flagNo, s32 questId, s32 param03, s32 param04) {
    if (isCheckLeaderOnly() && mIsLeaderOnly) {
        return false;
    }
    sQuestManagerExt::getInstance()->csLock();
    cQuestTask* pTask = sQuestManagerExt::getInstance()
        ->getQuestManager(nQuest::QUEST_TYPE_WORLD_SETTING)
        ->getQuestTask(nQuest::QUEST_ID(static_cast<u32>(questId)));
    if (pTask == nullptr) {
        sQuestManagerExt::getInstance()->csUnlock();
        return false;
    }
    cQuestPersonalData* pData;
    if (getQuestTask()->isSoloQuest()) {
        pData = pTask->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_MYSELF);
    } else {
        pData = pTask->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_PARTY);
    }
    sQuestManagerExt::getInstance()->csUnlock();
    if (pData != nullptr) {
        return pData->isFlag(static_cast<u32>(flagNo));
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkWorldManageQuestFlagOff(s32 flagNo, s32 questId, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId !=
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest() && mIsLeaderOnly) {
            return false;
        }
    }
    
    sQuestManagerExt::getInstance()->csLock();
    cQuestTask* pTask = sQuestManagerExt::getInstance()
        ->getQuestManager(nQuest::QUEST_TYPE_WORLD_SETTING)
        ->getQuestTask(nQuest::QUEST_ID(static_cast<u32>(questId)));
    if (pTask == nullptr) {
        sQuestManagerExt::getInstance()->csUnlock();
        return false;
    }
    
    cQuestPersonalData* pData;
    if (getQuestTask()->isSoloQuest()) {
        pData = pTask->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_MYSELF);
    } else {
        pData = pTask->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_PARTY);
    }
    sQuestManagerExt::getInstance()->csUnlock();
    if (pData != nullptr) {
        return !pData->isFlag(static_cast<u32>(flagNo));
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkTouchEventBoard(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(10u);
}

bool cQuestTask::cQuestProcess::checkOpenEntryRaidBoss(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(11u);
}

bool cQuestTask::cQuestProcess::checkOepnEntryFortDefense(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(12u);
}

bool cQuestTask::cQuestProcess::checkDiePlayer(s32 param01, s32 param02, s32 param03, s32 param04) {
    uPlayer* pPlayer = ::getMyPlayerInit();
    if (pPlayer != nullptr && pPlayer->isDead()) {
        return true;
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkPartyNumNotLessWtihoutPawn(s32 partyMemberNum, s32 param02, s32 param03, s32 param04) {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getGameSessionPlayerMemberNum(true) >= partyMemberNum;
}

bool cQuestTask::cQuestProcess::checkPartyNumNotLessWithPawn(s32 partyMemberNum, s32 param02, s32 param03, s32 param04) {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getGameSessionMemberNum(true) >= partyMemberNum;
}

bool cQuestTask::cQuestProcess::checkLostMainPawn(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkSpTalkNpc(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(16u);
}

bool cQuestTask::cQuestProcess::checkOepnJobMaster(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(13u);
}

bool cQuestTask::cQuestProcess::checkTouchRimStone(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(14u);
}

bool cQuestTask::cQuestProcess::checkGetAchievement(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(15u);
}

bool cQuestTask::cQuestProcess::checkDummyNotProgress(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkDieRaidBoss(s32 param01, s32 param02, s32 param03, s32 param04) {
    if (sQuestManagerExt::getInstance()->isCycleContentsTimerZero()) {
        return false;
    }
    u32 num = sEnemyManager::getInstance()->getUnitNum();
    for (u32 i = 0; i < num; i++) {
        estUnitType<uBaseModel, void> unit = sEnemyManager::getInstance()->getUnitDirect(i);
        // workaround
        uCharacter* pChara = static_cast<uCharacter*>(reinterpret_cast<uBaseModel*&>(unit));
        if (pChara != nullptr && pChara->isRaidBoss()) {
            if (pChara->isDead()) {
                return true;
            }
            break;
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkCycleTimerZero(s32 param01, s32 param02, s32 param03, s32 param04) {
    return sQuestManagerExt::getInstance()->isCycleContentsTimerZero();
}

bool cQuestTask::cQuestProcess::checkCycleTimer(s32 timeSec, s32 param02, s32 param03, s32 param04) {
    return sQuestManagerExt::getInstance()->getCycleContentsPlayTime() >= static_cast<float>(timeSec);
}

bool cQuestTask::cQuestProcess::checkQuestNpcTalkAndOrderUi(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    u32 chkQuestId = static_cast<u32>(questId);
    if (nQuest::QUEST_ID(chkQuestId) == nQuest::INVALID_QUEST_ID) {
        chkQuestId = getQuestTask()->getQuestIdU32();
    }
    
    const bool isTalkNpc = checkNewTalkNpc(stageNo, groupNo, setNo, questId);
    const u32 uniqueId = nLayout::createUniqueIDQuestSet(chkQuestId, stageNo, static_cast<u32>(groupNo), static_cast<u32>(setNo));
    uControl* pCtrl = sControlManager::getInstance()->getUnitFromUniqueId(uniqueId);
    if (pCtrl == nullptr) {
        return false;
    }
    
    const u32 npcId = static_cast<u32>(pCtrl->getNpcId());
    if (npcId == 0) {
        return false;
    }
    
    nQuest::cTalkData* pTalkData = getQuestTask()->getTalkData(npcId);
    if (pTalkData != nullptr) {
        pTalkData->mIsDispOrderUI = true;
    }
    
    if (!isTalkNpc) {
        return false;
    }
    
    const bool isUIDecide = sQuestManagerExt::getInstance()->isOrderUIDecide(getQuestTask()->getScheduleId());
    if (!isUIDecide) {
        return false;
    }
    
    if (pTalkData != nullptr) {
        pTalkData->mIsDispOrderUI = false;
    }
    return sQuestManagerExt::getInstance()->isBlankLeaderOrder();
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::checkQuestNpcTouchAndOrderUi(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    DDON_STUB("cQuestTask::cQuestProcess::checkQuestNpcTouchAndOrderUi")
    return {};
}

bool cQuestTask::cQuestProcess::checkIsFoundRaidBoss(s32 stageNo, s32 groupNo, s32 setNo, s32 enemyId) {
    return false;
}

bool cQuestTask::cQuestProcess::checkQuestOmSetTouchWithoutMarker(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    return checkQuestOmSetTouch(stageNo, groupNo, setNo, param04);
}

bool cQuestTask::cQuestProcess::checkQuestOmReleaseTouchWithoutMarker(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    return checkQuestOmReleaseTouch(stageNo, groupNo, setNo, param04);
}

bool cQuestTask::cQuestProcess::checkTutorialTalkNpc(s32 stageNo, s32 npcId, s32 param03, s32 param04) {
    nQuest::QUEST_TYPE t0 = getQuestTask()->getQuestType();
    nQuest::QUEST_TYPE t1 = getQuestTask()->getQuestType();
    if (t0 != nQuest::QUEST_TYPE_TUTORIAL) {
        if (t1 == nQuest::QUEST_TYPE_NUM) {
            if (sGame::getInstance()->mStageNo == stageNo) {
                if (npcId == static_cast<int>(sQuestManagerExt::getInstance()->getTalkEndNpcId())) {
                    return getQuestTask()->mNoticeInfo.check(0u);
                }
            }
        }
    } else {
        if (sGame::getInstance()->mStageNo == stageNo) {
            if (npcId == static_cast<int>(sQuestManagerExt::getInstance()->getTalkEndNpcId())) {
                return getQuestTask()->mNoticeInfo.check(0u);
            }
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkIsLogin(s32 param01, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        return getQuestTask()->mBoolMember.check(3u);
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkIsPlayEndFirstSeasonEndCredit(s32 param01, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        return static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isEndCreditGUI();
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkIsKilledTargetEnemySetGroup(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    if (nQuest::isContents(getQuestTask()->getQuestType()) && sQuestManagerExt::getInstance()->isCycleContentsTimerZero()) {
        return false;
    }
    const u32 targetEnemyGroupNum = mTargetEnemyInfo.length();
    for (u32 i = 0; i < targetEnemyGroupNum; i++) {
        nQuest::TargetEnemyInfoArray* pEmInfoArray = mTargetEnemyInfo[i];
        if (pEmInfoArray->getFlagNo() == static_cast<u32>(flagNo)) {
            return pEmInfoArray->isValid() && pEmInfoArray->length() == 0;
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkIsKilledTargetEmSetGrpNoMarker(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    unsigned int i0_3;
    u32 v0_11;
    unsigned long v2_3;
    if (nQuest::isContents(getQuestTask()->getQuestType())) {
        if (sQuestManagerExt::getInstance()->isCycleContentsTimerZero()) {
            v2_3 = 0;
            return static_cast<bool>(static_cast<unsigned char>(v2_3));
        } else {
            v0_11 = mTargetEnemyInfo.mLength;
            if (v0_11 == 0) {
                v2_3 = 0;
                return static_cast<bool>(static_cast<unsigned char>(v2_3));
            } else {
                i0_3 = 0;
            }
        }
    } else {
        v0_11 = mTargetEnemyInfo.mLength;
        if (v0_11 == 0) {
            v2_3 = 0;
            return static_cast<bool>(static_cast<unsigned char>(v2_3));
        } else {
            i0_3 = 0;
        }
    }
    for (;;) {
        MtObject* t0 = mTargetEnemyInfo.getBuffer()[static_cast<int>(i0_3)];
        if (flagNo != static_cast<int>(static_cast<nQuest::TargetEnemyInfoArray*>(t0)->getFlagNo())) {
            if ((i0_3 + 1u) < v0_11) {
                i0_3 += 1u;
            } else {
                break;
            }
        } else {
            if (static_cast<nQuest::TargetEnemyInfoArray*>(t0)->isValid()) {
                v2_3 = static_cast<unsigned long>(i0_3 & 0xFFFFFF00u) | static_cast<unsigned long>(static_cast<nQuest::TargetEnemyInfoArray*>(t0)->mLength == 0);
            } else {
                v2_3 = 0;
            }
            return static_cast<bool>(static_cast<unsigned char>(v2_3));
        }
    }
    v2_3 = 0;
    return static_cast<bool>(static_cast<unsigned char>(v2_3));
}

bool cQuestTask::cQuestProcess::checkIsLeftCycleTimer(s32 timeSec, s32 param02, s32 param03, s32 param04) {
    return sQuestManagerExt::getInstance()->isLeftCycleTimer(static_cast<float>(timeSec));
}

bool cQuestTask::cQuestProcess::checkOmEndText(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    if (sQuestManagerExt::getInstance()->isEndTextOm(static_cast<u32>(stageNo), static_cast<u32>(groupNo), setNo)) {
        return getQuestTask()->mNoticeInfo.check(18u);
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkQuestOmEndText(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    return sQuestManagerExt::getInstance()->isEndTextOm(stageNo, groupNo, setNo, sQuestManagerExt::getInstance()->getQuestSeq(getQuestTask()->getQuestId())) && getQuestTask()->mNoticeInfo.check(nQuest::NOTICE_TYPE_END_TEXT_OM);
}

bool cQuestTask::cQuestProcess::checkOpenAreaMaster(s32 areaId, s32 param02, s32 param03, s32 param04) {
    if ((areaId != 0) && (areaId != static_cast<int>(sQuestManagerExt::getInstance()->getAreaId()))) {
        return false;
    }
    return getQuestTask()->mNoticeInfo.check(20u);
}

bool cQuestTask::cQuestProcess::checkHaveItemAllBag(s32 itemId, s32 itemNum, s32 param03, s32 param04) {
    updateDeliverItemInfo(itemId, itemNum);
    if (getQuestTask()->getQuestType() == nQuest::QUEST_TYPE_LIGHT) {
        cLightQuestManager::cLightQuestInfo* pInfo = static_cast<cLightQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_LIGHT))->getLightQuestInfo(getQuestTask()->getScheduleId());
        if (pInfo != nullptr) {
            pInfo->mItemId = itemId;
            pInfo->mNum = itemNum;
        }
        getQuestTask()->getTaskParam().onTaskState(cQuestTaskParam::TASK_STATE_PRE_WAIT_DELIVER);
    }
    u32 totalHaveNum = sItemManager::getInstance()->getItemNumAllBag(sItemManager::STORAGE_FILLTER_TYPE_DELIVER, itemId);
    return totalHaveNum >= static_cast<u32>(itemNum);
}

bool cQuestTask::cQuestProcess::checkOpenNewspaper(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(21u);
}

bool cQuestTask::cQuestProcess::checkOpenQuestBoard(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(22u);
}

bool cQuestTask::cQuestProcess::checkStageNoWithoutMarker(s32 stageNo, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        if (sArea::getInstance()->mpArea[2]->cArea::isInit() && ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 324)) == 0xFFFFFFFFu)) {
            return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 176)) == static_cast<unsigned int>(stageNo);
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkTalkQuestNpcUnitMarker(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    return checkNewTalkNpcCore(stageNo, groupNo, setNo, questId);
}

bool cQuestTask::cQuestProcess::checkTouchQuestNpcUnitMarker(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    // workaround
    auto getNpcId = [](u32 stageNo, u32 groupNo, u32 setNo, u32 questId) -> u32 {
        u32 uniqueId = nLayout::createUniqueIDQuestSet(questId, stageNo, groupNo, setNo);
        uControl* pCtrl = sControlManager::getInstance()->getUnitFromUniqueId(uniqueId);
        if (pCtrl == nullptr) {
            return 0;
        }
        return pCtrl->getNpcId();
    };
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() != stageNo) {
        return false;
    }
    getQuestTask()->getTaskParam().onTaskState(cQuestTaskParam::TASK_STATE_CHECK_TOUCH_NPC);
    u32 npcId = getNpcId(stageNo, groupNo, setNo, questId == 0 ? static_cast<u32>(getQuestTask()->getQuestId()) : questId);
    if (npcId == 0) {
        return false;
    }
    getQuestTask()->addTalkData(npcId, 0);
    const bool isTalkNpc = checkNewTalkNpcCore(stageNo, groupNo, setNo, questId);
    if (!isTalkNpc) {
        return false;
    }
    getQuestTask()->getTaskParam().offTaskState(cQuestTaskParam::TASK_STATE_CHECK_TOUCH_NPC);
    return true;
}

bool cQuestTask::cQuestProcess::checkIsExistSecondPawn(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkIsOrderJobTutorialQuest(s32 param01, s32 param02, s32 param03, s32 param04) {
    sQuestManagerExt::getInstance()->csLock();
    switch (sQuestManagerExt::getInstance()->getJobTutorialQuestOrderNum()) {
    case 0:
        sQuestManagerExt::getInstance()->csUnlock();
        return true;
    case 1:
        sQuestManagerExt::getInstance()->csUnlock();
        return sQuestManagerExt::getInstance()->isOrderJobTutorialQuest(getQuestTask()->getQuestId());
    default:
        sQuestManagerExt::getInstance()->csUnlock();
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkIsOpenWarehouse(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(38u);
}

bool cQuestTask::cQuestProcess::checkIsMyquestLayoutFlagOn(s32 FlagNo, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (mIsLeaderOnly) {
                return false;
            }
        }
    }
    if (getQuestTask()->isSoloQuest()) {
        cQuestPersonalData* pData = getQuestTask()->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_MYSELF);
        if (pData != nullptr) {
            return pData->isLayoutFlag(static_cast<u32>(FlagNo));
        } else {
            return false;
        }
    } else {
        cQuestPersonalData* pData = getQuestTask()->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_PARTY);
        if (pData != nullptr) {
            return pData->isLayoutFlag(static_cast<u32>(FlagNo));
        } else {
            return false;
        }
    }
}

bool cQuestTask::cQuestProcess::checkIsMyquestLayoutFlagOff(s32 FlagNo, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mLobbyCharacterId) {
        if (!getQuestTask()->isSoloQuest()) {
            if (mIsLeaderOnly) {
                return false;
            }
        }
    }
    if (getQuestTask()->isSoloQuest()) {
        cQuestPersonalData* pData = getQuestTask()->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_MYSELF);
        if (pData != nullptr) {
            bool t0 = pData->isLayoutFlag(static_cast<u32>(FlagNo));
            return !t0;
        } else {
            return false;
        }
    } else {
        cQuestPersonalData* pData = getQuestTask()->getPersonalData(cQuestTask::PERSONAL_DATA_TYPE_PARTY);
        if (pData != nullptr) {
            bool t0 = pData->isLayoutFlag(static_cast<u32>(FlagNo));
            return !t0;
        } else {
            return false;
        }
    }
}

bool cQuestTask::cQuestProcess::checkIsOpenWarehouseReward(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(39u);
}

bool cQuestTask::cQuestProcess::checkIsOrderLightQuest(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(23u);
}

bool cQuestTask::cQuestProcess::checkIsOrderWorldQuest(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(24u);
}

bool cQuestTask::cQuestProcess::checkIsLostMainPawn(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(25u);
}

bool cQuestTask::cQuestProcess::checkIsFullOrderQuest(s32 param01, s32 param02, s32 param03, s32 param04) {
    return !sQuestManagerExt::getInstance()->isBlankMyOrder();
}

bool cQuestTask::cQuestProcess::checkIsBadStatus(s32 param01, s32 param02, s32 param03, s32 param04) {
    if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
        return sPlayerManager::getInstance()->getMyPlayer()->getOcdCtrlPtr()->mOcdActiveBit[1] != 0;
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkCheckAreaRank(s32 AreaId, s32 AreaRank, s32 param03, s32 param04) {
    return sQuestManagerExt::getInstance()->getAreaMasterRank(static_cast<u32>(AreaId)) >= static_cast<unsigned int>(AreaRank);
}

bool cQuestTask::cQuestProcess::checkPadding133(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::checkEnablePartyWarp(s32 param01, s32 param02, s32 param03, s32 param04) {
    return sGame::getInstance()->getPartyWarpLimit() != 0;
}

bool cQuestTask::cQuestProcess::checkIsHugeble(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(26u);
}

bool cQuestTask::cQuestProcess::checkIsDownEnemy(s32 param01, s32 param02, s32 param03, s32 param04) {
    u32 v0_1 = sEnemyManager::getInstance()->getUnitNum();
    bool b3_0;
    if (v0_1 == 0) {
        b3_0 = false;
    } else {
        MtObject* * v0_3 = sEnemyManager::getInstance()->mRefArray.getBuffer();
        for (unsigned int i0_2 = 0;;) {
            uDDOModel* pEm = static_cast<uDDOModel*>(v0_3[static_cast<int>(i0_2)]);
            if (pEm != nullptr) {
                if (pEm->isEnable()) {
                    if ((pEm->mObjStatus & 512ul) != 0) {
                        b3_0 = true;
                        return b3_0;
                    }
                }
            }
            if ((i0_2 + 1u) < v0_1) {
                i0_2 += 1u;
            } else {
                break;
            }
        }
        b3_0 = false;
    }
    return b3_0;
}

bool cQuestTask::cQuestProcess::checkOpenAreaMasterSupplies(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(27u);
}

bool cQuestTask::cQuestProcess::checkOpenEntryBoard(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(28u);
}

bool cQuestTask::cQuestProcess::checkNoticeInterruptContents(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(29u);
}

bool cQuestTask::cQuestProcess::checkOpenRetrySelect(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(30u);
}

bool cQuestTask::cQuestProcess::checkIsPlWeakening(s32 param01, s32 param02, s32 param03, s32 param04) {
    extern uPlayer* getMyPlayerInit();
    uPlayer* pPl = getMyPlayerInit();
    if (pPl != nullptr) {
        cpOcdCtrl* pOcd = pPl->getOcdCtrl();
        if (pOcd != nullptr) {
            return pOcd->isOcdActive(0x3006u);
        }
        return false;
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkNoticePartyInvite(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(31u);
}

bool cQuestTask::cQuestProcess::checkIsKilledAreaBoss(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(32u);
}

bool cQuestTask::cQuestProcess::checkIsPartyReward(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(33u);
}

bool cQuestTask::cQuestProcess::checkIsFullBag(s32 param01, s32 param02, s32 param03, s32 param04) {
    sItemManager::cItemBag* pItemBag = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_PL);
    u32 i = 1;
    if (pItemBag != nullptr) {
        do {
            u32 max = pItemBag->getSlotMaxNum(static_cast<sItemManager::cItemBag::ITEM_CATEGORY>(i));
            u32 use = pItemBag->getItemBagNum(static_cast<sItemManager::cItemBag::ITEM_CATEGORY>(i));
            if (use >= max) {
                return true;
            }
            i += 1u;
        } while (i <= 8u);
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkOpenCraftExam(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(34u);
}

bool cQuestTask::cQuestProcess::checkLevelUpCraft(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(35u);
}

bool cQuestTask::cQuestProcess::checkIsClearLightQuest(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(36u);
}

bool cQuestTask::cQuestProcess::checkOpenJobMasterReward(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(37u);
}

bool cQuestTask::cQuestProcess::checkTouchActQuestNpc(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    // workaround
    auto getNpcId = [](u32 stageNo, u32 groupNo, u32 setNo, u32 questId) -> u32 {
        u32 uniqueId = nLayout::createUniqueIDQuestSet(questId, stageNo, groupNo, setNo);
        uControl* pCtrl = sControlManager::getInstance()->getUnitFromUniqueId(uniqueId);
        if (pCtrl == nullptr) {
            return 0;
        }
        return pCtrl->getNpcId();
    };
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() != stageNo) {
        return false;
    }
    getQuestTask()->getTaskParam().onTaskState(cQuestTaskParam::TASK_STATE_CHECK_TOUCH_NPC);
    u32 npcId = getNpcId(stageNo, groupNo, setNo, questId == 0 ? static_cast<u32>(getQuestTask()->getQuestId()) : questId);
    if (npcId == 0) {
        return false;
    }
    getQuestTask()->addTalkData(npcId, 0);
    const bool isTalkNpc = checkNewTalkNpcCore(stageNo, groupNo, setNo, questId);
    if (!isTalkNpc) {
        return false;
    }
    getQuestTask()->getTaskParam().offTaskState(cQuestTaskParam::TASK_STATE_CHECK_TOUCH_NPC);
    return true;
}

bool cQuestTask::cQuestProcess::checkIsLeaderAndJoinPawn(s32 pawnNum, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getGameSessionPawnMemberNum(true) < pawnNum) {
        return false;
    } else {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId;
    }
}

bool cQuestTask::cQuestProcess::checkIsAcceptLightQuest(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(23u);
}

bool cQuestTask::cQuestProcess::checkIsReleaseWarpPoint(s32 param01, s32 param02, s32 param03, s32 param04) {
    const u32 CHECK_WARP_POINT_NO = 2;
    const cGUIExtNetMgr::WarpPoint& list = *reinterpret_cast<const cGUIExtNetMgr::WarpPoint*>(reinterpret_cast<const u8*>(static_cast<const sGUIExt*>(sGUI::getInstance())) + 0x9438);
    for (u32 i = 0; i < list.Num; i++) {
        if (list.Id[i] == CHECK_WARP_POINT_NO) {
            return true;
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkIsSetPlayerSkill(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(19u);
}

bool cQuestTask::cQuestProcess::checkIsOrderMyQuest(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->isOrder();
}

bool cQuestTask::cQuestProcess::checkIsNotOrderMyQuest(s32 param01, s32 param02, s32 param03, s32 param04) {
    return !getQuestTask()->isOrder();
}

bool cQuestTask::cQuestProcess::checkHasMypawn(s32 param01, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[61] == sNetworkExt::NET_STAT_REQ) {
        return false;
    } else {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength != 0;
    }
}

bool cQuestTask::cQuestProcess::checkIsFavoriteWarpPoint(s32 warpPointId, s32 param02, s32 param03, s32 param04) {
    return sQuestManagerExt::getInstance()->isFavoriteWarpPoint(static_cast<u32>(warpPointId));
}

bool cQuestTask::cQuestProcess::checkCraft(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::checkIsKilledTargetEnemySetGroupGmMain(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    unsigned int i0_3;
    u32 v0_11;
    unsigned long v2_3;
    if (nQuest::isContents(getQuestTask()->getQuestType())) {
        if (sQuestManagerExt::getInstance()->isCycleContentsTimerZero()) {
            v2_3 = 0;
            return static_cast<bool>(static_cast<unsigned char>(v2_3));
        } else {
            v0_11 = mTargetEnemyInfo.mLength;
            if (v0_11 == 0) {
                v2_3 = 0;
                return static_cast<bool>(static_cast<unsigned char>(v2_3));
            } else {
                i0_3 = 0;
            }
        }
    } else {
        v0_11 = mTargetEnemyInfo.mLength;
        if (v0_11 == 0) {
            v2_3 = 0;
            return static_cast<bool>(static_cast<unsigned char>(v2_3));
        } else {
            i0_3 = 0;
        }
    }
    for (;;) {
        MtObject* t0 = mTargetEnemyInfo.getBuffer()[static_cast<int>(i0_3)];
        if (flagNo != static_cast<int>(static_cast<nQuest::TargetEnemyInfoArray*>(t0)->getFlagNo())) {
            if ((i0_3 + 1u) < v0_11) {
                i0_3 += 1u;
            } else {
                break;
            }
        } else {
            if (static_cast<nQuest::TargetEnemyInfoArray*>(t0)->isValid()) {
                v2_3 = static_cast<unsigned long>(i0_3 & 0xFFFFFF00u) | static_cast<unsigned long>(static_cast<nQuest::TargetEnemyInfoArray*>(t0)->mLength == 0);
            } else {
                v2_3 = 0;
            }
            return static_cast<bool>(static_cast<unsigned char>(v2_3));
        }
    }
    v2_3 = 0;
    return static_cast<bool>(static_cast<unsigned char>(v2_3));
}

bool cQuestTask::cQuestProcess::checkIsKilledTargetEnemySetGroupGmSub(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    unsigned int i0_3;
    u32 v0_11;
    unsigned long v2_3;
    if (nQuest::isContents(getQuestTask()->getQuestType())) {
        if (sQuestManagerExt::getInstance()->isCycleContentsTimerZero()) {
            v2_3 = 0;
            return static_cast<bool>(static_cast<unsigned char>(v2_3));
        } else {
            v0_11 = mTargetEnemyInfo.mLength;
            if (v0_11 == 0) {
                v2_3 = 0;
                return static_cast<bool>(static_cast<unsigned char>(v2_3));
            } else {
                i0_3 = 0;
            }
        }
    } else {
        v0_11 = mTargetEnemyInfo.mLength;
        if (v0_11 == 0) {
            v2_3 = 0;
            return static_cast<bool>(static_cast<unsigned char>(v2_3));
        } else {
            i0_3 = 0;
        }
    }
    for (;;) {
        MtObject* t0 = mTargetEnemyInfo.getBuffer()[static_cast<int>(i0_3)];
        if (flagNo != static_cast<int>(static_cast<nQuest::TargetEnemyInfoArray*>(t0)->getFlagNo())) {
            if ((i0_3 + 1u) < v0_11) {
                i0_3 += 1u;
            } else {
                break;
            }
        } else {
            if (static_cast<nQuest::TargetEnemyInfoArray*>(t0)->isValid()) {
                v2_3 = static_cast<unsigned long>(i0_3 & 0xFFFFFF00u) | static_cast<unsigned long>(static_cast<nQuest::TargetEnemyInfoArray*>(t0)->mLength == 0);
            } else {
                v2_3 = 0;
            }
            return static_cast<bool>(static_cast<unsigned char>(v2_3));
        }
    }
    v2_3 = 0;
    return static_cast<bool>(static_cast<unsigned char>(v2_3));
}

bool cQuestTask::cQuestProcess::checkHasUsedKey(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() != stageNo) {
        return false;
    }
    nQuest::QUEST_ID targetQuestId(questId);
    if (targetQuestId == nQuest::INVALID_QUEST_ID) {
        targetQuestId = getQuestTask()->getQuestId();
    }
    u32 uniqueId = nLayout::createUniqueIDQuestSet(targetQuestId, stageNo, groupNo, setNo);
    return sOmManager::getInstance()->isUseItem(uniqueId);
}

bool cQuestTask::cQuestProcess::checkIsCycleFlagOffPeriod(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::checkIsEnemyFoundGmMain(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    return checkIsEnemyFound(stageNo, groupNo, setNo, param04);
}

bool cQuestTask::cQuestProcess::checkIsEnemyFoundGmSub(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    return checkIsEnemyFound(stageNo, groupNo, setNo, param04);
}

bool cQuestTask::cQuestProcess::checkIsLoginBugFixedOnly(s32 param01, s32 param02, s32 param03, s32 param04) {
    return this->getQuestTask()->mBoolMember.check(BOOL_IS_LOGIN) || this->getQuestTask()->mBoolMember.check(BOOL_IS_LOGIN_FIRST);
}

bool cQuestTask::cQuestProcess::checkIsSearchClan(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(40u);
}

bool cQuestTask::cQuestProcess::checkIsOpenAreaListUi(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(41u);
}

bool cQuestTask::cQuestProcess::checkIsReleaseWarpPointAnyone(s32 warpPointId, s32 param02, s32 param03, s32 param04) {
    const cGUIExtNetMgr::WarpPoint& list = static_cast<sGUIExt*>(sGUI::getInstance())->getWarpPointList();
    bool myDest = false;
    for (u32 i = 0; i < list.Num; i++) {
        if (list.Id[i] == warpPointId) {
            myDest = true;
            break;
        }
    }
    if (getQuestTask()->getQuestType() == nQuest::QUEST_TYPE_MAIN) {
        if (!static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->isSyncFlag()) {
            if (sQuestManagerExt::getInstance()->isAutoPartyProgress(getQuestTask()->getScheduleId()) || myDest) {
                if (static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->checkSyncData(getQuestTask()->getScheduleIdU32(), mProcessNo, 0)) {
                    static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->onSyncFlag();
                    return false;
                }
            }
        } else {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader()) {
                return true;
            }
        }
    }
    return myDest;
}

bool cQuestTask::cQuestProcess::checkDevidePlayer(s32 param01, s32 param02, s32 param03, s32 param04) {
    return sQuestManagerExt::getInstance()->isSucceededDevide();
}

bool cQuestTask::cQuestProcess::checkNowPhase(s32 phaseId, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        cQuestPhaseManager* pPhaseMgr = sQuestManagerExt::getInstance()->getQuestPhaseMgr();
        if (pPhaseMgr != nullptr) {
            if (phaseId > -1) {
                return pPhaseMgr->mPhaseId == static_cast<unsigned int>(phaseId);
            }
        }
        return false;
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkIsReleasePortal(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(43u);
}

bool cQuestTask::cQuestProcess::checkIsGetAppraiseItem(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(44u);
}

bool cQuestTask::cQuestProcess::checkIsSetPartnerPawn(s32 param01, s32 param02, s32 param03, s32 param04) {
    return sGame::getInstance()->mPartnerPawnId != 0;
}

bool cQuestTask::cQuestProcess::checkIsPresentPartnerPawn(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(42u);
}

bool cQuestTask::cQuestProcess::checkIsReleaseMyRoom(s32 param01, s32 param02, s32 param03, s32 param04) {
    return sQuestManagerExt::getInstance()->isEnableMyRoom();
}

bool cQuestTask::cQuestProcess::checkIsExistDividePlayer(s32 param01, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        return sQuestManagerExt::getInstance()->isExistDividePlayer();
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkNotDividePlayer(s32 param01, s32 param02, s32 param03, s32 param04) {
    return !sQuestManagerExt::getInstance()->isSucceededDevide();
}

bool cQuestTask::cQuestProcess::checkIsGatherPartyInStage(s32 stageNo, s32 param02, s32 param03, s32 param04) {
    if (stageNo < 0) {
        return false;
    }
    aStage* t0 = static_cast<aStage*>(sArea::getInstance()->getArea(2));
    if (t0 != nullptr && !t0->isInitFade()) {
        return false;
    }
    if (t0->getStageNo() != stageNo) {
        return false;
    }
    const u32 partyMemberNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartyPlayerMemberNum(nParty::JOIN_STATE_NONE);
    if (partyMemberNum == 0) {
        return false;
    }
    u32 inStageCount = 0;
    for (u32 i = 0; i < 8; i++) {
        cContextInstance* pInst = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
        if (pInst != nullptr) {
            if (!cContextInterface::isPawn(pInst)) {
                if (cContextInterface::getStageNo(pInst, nullptr) == stageNo) {
                    inStageCount++;
                }
            }
        }
    }
    return partyMemberNum == inStageCount;
}

bool cQuestTask::cQuestProcess::checkIsFinishedEnemyDivideAction(s32 param01, s32 param02, s32 param03, s32 param04) {
    return sQuestManagerExt::getInstance()->isFinishedEnemyDivideAction();
}

bool cQuestTask::cQuestProcess::checkIsOpenDoorOmQuestSetNoMarker(s32 stageNo, s32 groupNo, s32 setNo, s32 questId) {
    return checkIsOpenDoorOmQuestSet(stageNo, groupNo, setNo, questId);
}

bool cQuestTask::cQuestProcess::checkIsFinishedEventOrderNum(s32 stageNo, s32 eventNo, s32 param03, s32 param04) {
    if (this->checkEventEnd(stageNo, eventNo, param03, param04)) {
        this->getQuestTask()->mBoolMember.onoff(BOOL_IS_FINISHED_EVENT, true);
    }
    if (sQuestManagerExt::getInstance()->isBlankLeaderOrder()) {
        return this->getQuestTask()->mBoolMember.check(BOOL_IS_FINISHED_EVENT);
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkIsPresentPartnerPawnNoMarker(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(42u);
}

bool cQuestTask::cQuestProcess::checkIsOmBrokenLayout(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    u32 uId = nLayout::createUniqueID(nLayout::U_OM, static_cast<u32>(groupNo), static_cast<u32>(setNo), stageNo);
    if (uId != 0) {
        return sOmManager::getInstance()->isDoneGimmick(uId);
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkIsOmBrokenQuest(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    u32 qSeq = t0->getQuestSeq(getQuestTask()->getQuestId());
    if (qSeq != 0) {
        u32 uId = nLayout::createUniqueIDQuestSetSeq(qSeq, stageNo, static_cast<u32>(groupNo), static_cast<u32>(setNo));
        if (uId != 0) {
            return sOmManager::getInstance()->isDoneGimmick(uId);
        } else {
            return false;
        }
    } else {
        u32 t1 = nLayout::createUniqueID(nLayout::U_OM, static_cast<u32>(groupNo), static_cast<u32>(setNo), stageNo);
        if (t1 != 0) {
            return sOmManager::getInstance()->isDoneGimmick(t1);
        } else {
            return false;
        }
    }
}

bool cQuestTask::cQuestProcess::checkIsHoldingPeriodCycleContents(s32 param01, s32 param02, s32 param03, s32 param04) {
    return sQuestManagerExt::getInstance()->isHoldingAnyCycleContents();
}

bool cQuestTask::cQuestProcess::checkIsNotHoldingPeriodCycleContents(s32 param01, s32 param02, s32 param03, s32 param04) {
    return !sQuestManagerExt::getInstance()->isHoldingAnyCycleContents();
}

bool cQuestTask::cQuestProcess::checkIsResetInstanceArea(s32 param01, s32 param02, s32 param03, s32 param04) {
    return sQuestManagerExt::getInstance()->isResetInstanceArea();
}

bool cQuestTask::cQuestProcess::checkCheckMoonAge(s32 moonAgeStart, s32 moonAgeEnd, s32 param03, s32 param04) {
    s32 moonAge = sGame::getInstance()->getMoonAge();
    if (moonAgeStart == moonAgeEnd) {
        return moonAgeStart == moonAge;
    } else {
        if (moonAgeEnd < moonAgeStart) {
            if (moonAgeStart <= 30) {
                if (moonAgeEnd <= 30) {
                    return (moonAgeEnd >= moonAge) || (moonAge >= moonAgeStart);
                }
            }
            return false;
        } else {
            return (moonAgeEnd >= moonAge) && (moonAge >= moonAgeStart);
        }
    }
}

bool cQuestTask::cQuestProcess::checkIsOrderPawnQuest(s32 orderGroupSerial, s32 noOrderGroupSerial, s32 param03, s32 param04) {
    getQuestTask()->addTalkData(7100u, 0u);
    nQuest::cTalkData* pTalkData = getQuestTask()->getTalkData(7100u);
    if (pTalkData != nullptr) {
        pTalkData->mIsDispOrderUI = true;
        pTalkData->mNoOrderGroupSerial = static_cast<u32>(noOrderGroupSerial);
    }
    return getQuestTask()->mNoticeInfo.check(45u);
}

bool cQuestTask::cQuestProcess::checkIsTakePictures(s32 param01, s32 param02, s32 param03, s32 param04) {
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        return false;
    }
    if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() != param01) {
        return false;
    }
    if (!static_cast<sCameraExt*>(sCamera::getInstance())->isPhotoMode()) {
        return false;
    }
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl == nullptr) {
        return false;
    }
    uHuman* pPartnerPawn = sPlayerManager::getInstance()->getPlayerCharacterId(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId(), sGame::getInstance()->getPartnerPawnId());
    bool isCheckPawn = pPartnerPawn != nullptr;
    if (!isCheckPawn) {
        return false;
    }
    const f32 length = 5000.0f;
    MtVector3 targetPos = sWorldOffset::getInstance()->getOffsetPos(MtVector3(param02, param03, param04));
    MtVector3 pos[4] = {targetPos, targetPos, targetPos, targetPos};
    uModel::Joint* pJoint = pPl->getJointFromNo(4);
    if (pJoint != nullptr) {
        pos[1] = pJoint->getWorldPos();
    }
    uModel::Joint* pPartnerJoint = pPartnerPawn->getJointFromNo(4);
    if (pPartnerJoint != nullptr) {
        pos[2] = pPartnerJoint->getWorldPos();
    }
    const bool result = static_cast<sCameraExt*>(sCamera::getInstance())->isDispPoint4AndLength(length, pos);
    if (!sScreenShot::getInstance()->isRequest()) {
        return false;
    }
    return result;
}

bool cQuestTask::cQuestProcess::checkIsStageForMainQuest(s32 stageNo, s32 param02, s32 param03, s32 param04) {
    if (sQuestManagerExt::getInstance()->isBlankLeaderOrder()) {
        if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
            if (sArea::getInstance()->mpArea[2]->cArea::isInit() && ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 324)) == 0xFFFFFFFFu)) {
                return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 176)) == static_cast<unsigned int>(stageNo);
            }
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkIsReleasePawnExpedition(s32 param01, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        if (sArea::getInstance()->mpArea[2]->cArea::isInit()) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 324)) == 0xFFFFFFFFu) {
                if (static_cast<sAreaExt*>(sArea::getInstance())->isClanBaseArea(static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageNo())) {
                    return sClanKyoten::getInstance()->isReleasePawnExpedition();
                }
            }
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkOpenPpMode(s32 param01, s32 param02, s32 param03, s32 param04) {
    cPlayPointInfo* playPointInfo = sGame::getInstance()->getPlayPointInfo();
    if (playPointInfo != nullptr) {
        cPlayPointInfo::cPlayPoint* playPoint = playPointInfo->getMyPlayPoint();
        if (playPoint != nullptr) {
            return playPoint->mExpMode == 2;
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkPpNotLess(s32 point, s32 param02, s32 param03, s32 param04) {
    cPlayPointInfo* playPointInfo = sGame::getInstance()->getPlayPointInfo();
    if (playPointInfo != nullptr) {
        cPlayPointInfo::cPlayPoint* playPoint = playPointInfo->getMyPlayPoint();
        if (playPoint != nullptr) {
            return playPoint->mPlayPoint >= static_cast<unsigned int>(point);
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkOpenPpShop(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(46u);
}

bool cQuestTask::cQuestProcess::checkTouchClanBoard(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(47u);
}

bool cQuestTask::cQuestProcess::checkIsOneOffGather(s32 param01, s32 param02, s32 param03, s32 param04) {
    return getQuestTask()->mNoticeInfo.check(48u);
}

bool cQuestTask::cQuestProcess::checkIsOmBrokenLayoutNoMarker(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    u32 t0 = nLayout::createUniqueID(nLayout::U_OM, static_cast<u32>(groupNo), static_cast<u32>(setNo), stageNo);
    if (t0 != 0) {
        return sOmManager::getInstance()->isDoneGimmick(t0);
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkIsOmBrokenQuestNoMarker(s32 stageNo, s32 groupNo, s32 setNo, s32 param04) {
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    u32 t1 = t0->getQuestSeq(getQuestTask()->getQuestId());
    if (t1 != 0) {
        u32 t2 = nLayout::createUniqueIDQuestSetSeq(t1, stageNo, static_cast<u32>(groupNo), static_cast<u32>(setNo));
        if (t2 != 0) {
            return sOmManager::getInstance()->isDoneGimmick(t2);
        } else {
            return false;
        }
    } else {
        u32 t3 = nLayout::createUniqueID(nLayout::U_OM, static_cast<u32>(groupNo), static_cast<u32>(setNo), stageNo);
        if (t3 != 0) {
            return sOmManager::getInstance()->isDoneGimmick(t3);
        } else {
            return false;
        }
    }
}

bool cQuestTask::cQuestProcess::checkIsEmotion(s32 actNo, s32 param02, s32 param03, s32 param04) {
    static const u32 ACT_NO[1] = {
        352,
    };
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl != nullptr) {
        const unsigned int t0 = ACT_NO[actNo];
        u32 t1 = nHumanActUtility::getActionNo(*pPl);
        return t0 == t1;
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::checkIsEquipColor(s32 color, s32 param02, s32 param03, s32 param04) {
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl == nullptr) {
        return false;
    }
    if (pPl->getContextInst() == nullptr) {
        return false;
    }
    bool isFind = false;
    cEquipData& equip = cContextInterface::getContextEquip(pPl->getContextInst());
    const u32 max = cEquipData::getEquipCategoryNum();
    for (u32 i = 0; i < max; i++) {
        nCharacterData::EQUIP_SLOT_TYPE equipCate = cEquipData::convIndexToEquipCate(i);
        const cItemParam* pParam = equip.getEquipParam(equipCate, 0, false);
        if (pParam != nullptr) {
            if (*reinterpret_cast<const u8*>(reinterpret_cast<const char*>(pParam) + 0x67) == color) {
                isFind = true;
                break;
            }
        }
        pParam = equip.getEquipParam(equipCate, 1, false);
        if (pParam != nullptr) {
            if (*reinterpret_cast<const u8*>(reinterpret_cast<const char*>(pParam) + 0x67) == color) {
                isFind = true;
                break;
            }
        }
    }
    return isFind;
}

bool cQuestTask::cQuestProcess::checkIsEquip(s32 itemId, s32 param02, s32 param03, s32 param04) {
    uPlayer* t0 = sPlayerManager::getInstance()->getMyPlayer();
    if (t0 != nullptr) {
        if (t0->getContextInst() != nullptr) {
            cEquipData& equip = cContextInterface::getContextEquip(t0->getContextInst());
            const u32 max = cEquipData::getEquipCategoryNum();
            if (max == 0) {
                return false;
            } else {
                for (unsigned int i0_3 = 0;;) {
                    nCharacterData::EQUIP_SLOT_TYPE t1 = cEquipData::convIndexToEquipCate(i0_3);
                    const cItemParam* t2 = equip.getEquipParam(static_cast<unsigned char>(t1), static_cast<u8>(0), false);
                    if ((t2 != nullptr) && (t2->mItemParam.mItemNo == static_cast<unsigned int>(itemId))) {
                        return true;
                    }
                    const cItemParam* t3 = equip.getEquipParam(static_cast<unsigned char>(t1), static_cast<u8>(1), false);
                    if (t3 != nullptr) {
                        if (t3->mItemParam.mItemNo == static_cast<unsigned int>(itemId)) {
                            return true;
                        }
                    }
                    if ((i0_3 + 1u) < max) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        } else {
            return false;
        }
    }
    return false;
}

bool cQuestTask::cQuestProcess::checkIsTakePicturesNpc(s32 stageNo, s32 npcId01, s32 npcId02, s32 npcId03) {
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        return false;
    }
    if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() != stageNo) {
        return false;
    }
    if (!static_cast<sCameraExt*>(sCamera::getInstance())->isPhotoMode()) {
        return false;
    }
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl == nullptr) {
        return false;
    }
    const f32 length = 5000.0f;
    MtVector3 pos[4] = {MtVector3::Zero, MtVector3::Zero, MtVector3::Zero, MtVector3::Zero};
    for (u32 i = 0; i < 4; ++i) {
        uModel::Joint* pJoint = pPl->getJointFromNo(4);
        if (pJoint != nullptr) {
            pos[i] = pJoint->getWorldPos();
        }
    }
    s32 npcIdList[3] = {npcId01, npcId02, npcId03};
    for (u32 i = 0; i < 3; ++i) {
        uCharacter* pNpc = sNpcManager::getInstance()->getNpcUnit(npcIdList[i]);
        if (pNpc != nullptr) {
            uModel::Joint* pJoint = pNpc->getJointFromNo(4);
            if (pJoint != nullptr) {
                pos[i] = pJoint->getWorldPos();
            }
        }
    }
    const bool result = static_cast<sCameraExt*>(sCamera::getInstance())->isDispPoint4AndLength(length, pos);
    if (!sScreenShot::getInstance()->isRequest()) {
        return false;
    }
    return result;
}

bool cQuestTask::cQuestProcess::checkSayMessage(s32 param01, s32 param02, s32 param03, s32 param04) {
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    t0->addCheckSayMessage(getQuestTask()->getQuestId(), static_cast<u32>(param01));
    return getQuestTask()->mBoolMember.check(16u);
}

bool cQuestTask::cQuestProcess::checkIsTakePicturesWithoutPawn(s32 stageNo, s32 x, s32 y, s32 z) {
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        return false;
    }
    if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() != stageNo) {
        return false;
    }
    if (!static_cast<sCameraExt*>(sCamera::getInstance())->isPhotoMode()) {
        return false;
    }
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl == nullptr) {
        return false;
    }
    const f32 length = 5000.0f;
    MtVector3 targetPos = sWorldOffset::getInstance()->getOffsetPos(MtVector3(x, y, z));
    MtVector3 pos[4] = {targetPos, targetPos, targetPos, targetPos};
    uModel::Joint* pJoint = pPl->getJointFromNo(4);
    if (pJoint != nullptr) {
        pos[1] = pJoint->getWorldPos();
    }
    const bool result = static_cast<sCameraExt*>(sCamera::getInstance())->isDispPoint4AndLength(length, pos);
    if (!sScreenShot::getInstance()->isRequest()) {
        return false;
    }
    return result;
}

bool cQuestTask::cQuestProcess::checkIsLinkageEnemyFlag(s32 stageNo, s32 groupNo, s32 setNo, s32 flagNo) {
    return false;
}

bool cQuestTask::cQuestProcess::checkIsLinkageEnemyFlagOff(s32 stageNo, s32 groupNo, s32 setNo, s32 flagNo) {
    return false;
}

bool cQuestTask::cQuestProcess::checkIsReleaseSecretRoom(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::resultLotOn(s32 stageNo, s32 lotNo, s32 param03, s32 param04) {
    MtString error;
    error.format("LOT\xe7\xab\x8b\xe3\x81\xa6\xe3\x82\x8b\xe3\x82\xb3\xe3\x83\x9e\xe3\x83\xb3\xe3\x83\x89\xe3\x81\x8c\xe6\x9d\xa5\xe3\x81\xa6\xe3\x81\xbe\xe3\x81\x99\xe3\x80\x82"
                 "\xe3\x82\xaf\xe3\x82\xa8\xe3\x82\xb9\xe3\x83\x88\xe7\x8f\xad\xe3\x81\xab\xe9\x80\xa3\xe7\xb5\xa1\xe3\x82\x92\xe3\x81\x97\xe3\x81\xa6\xe3\x81\x8f\xe3\x81\xa0\xe3\x81\x95\xe3\x81\x84\xe3\x80\x82"
                 "QUEST_ID:%d\n",
                 static_cast<s32>(getQuestTask()->getQuestIdU32()));
    return true;
}

bool cQuestTask::cQuestProcess::resultLotOff(s32 stageNo, s32 lotNo, s32 param03, s32 param04) {
    MtString error;
    error.format("LOTを下すコマンドが来てます。クエスト班に連絡をしてください。QUEST_ID:%d\n", getQuestTask()->getQuestIdU32());
    return true;
}

bool cQuestTask::cQuestProcess::resultHandItem(s32 itemId, s32 itemNum, s32 param03, s32 param04) {
    return true;
}

__attribute__((weak)) bool cQuestTask::cQuestProcess::resultSetAnnounce(s32 announceType, s32 param02, s32 param03, s32 param04) {
    DDON_STUB("cQuestTask::cQuestProcess::resultSetAnnounce")
    return {};
}

bool cQuestTask::cQuestProcess::resultUpdateAnnounce(s32 type, s32 param02, s32 param03, s32 param04) {
    static s32 announceTypeTbl[3] = {nQuest::QUEST_ANNOUNCE_TYPE_UPDATE, nQuest::QUEST_ANNOUNCE_TYPE_EX_UPDATE, nQuest::QUEST_ANNOUNCE_TYPE_CAUTION};
    getQuestTask()->incrPurposeForParty();
    sQuestManagerExt::getInstance()->callQuestAnnounce(getQuestTask(), announceTypeTbl[type], getQuestTask()->getPurposeForParty(), false, 1);
    rGUIMessage* pGMD = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog();
    if (pGMD != nullptr) {
        bool isSkip = false;
        MT_CTSTR message;
        const bool sharesAnnounce = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartyPlayerMemberNum(nParty::JOIN_STATE_NONE) > 1 && !nQuest::isSoloQuest(getQuestTask()->getQuestType());
        if (sharesAnnounce) {
            message = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGMD, 343);
            isSkip = true;
        } else {
            message = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGMD, 346);
        }
        sQuestManagerExt::getInstance()->addSystemLog(message, getQuestTask()->getQuestId(), nullptr, nullptr, isSkip, sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM, false);
    }
    return true;
}

bool cQuestTask::cQuestProcess::resultChangeMessage(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::resultQstFlagOn(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::resultMyQstFlagOn(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    getQuestTask()->onFlag(static_cast<u32>(flagNo));
    return true;
}

bool cQuestTask::cQuestProcess::resultGlobalFlagOn(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::resultQstTalkChg(s32 npcId, s32 msgNo, s32 param03, s32 param04) {
    getQuestTask()->addTalkData(static_cast<u32>(npcId), static_cast<u32>(msgNo));
    return true;
}

bool cQuestTask::cQuestProcess::resultQstTalkDel(s32 npcId, s32 param02, s32 param03, s32 param04) {
    getQuestTask()->removeTalkData(static_cast<u32>(npcId));
    return true;
}

bool cQuestTask::cQuestProcess::resultStageJump(s32 stageNo, s32 startPos, s32 param03, s32 param04) {
    if (stageNo == 160) {
        sGame::getInstance()->jumpCharEdit(2u, 201u, 0u, 1u);
    } else {
        if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
            static_cast<aStage*>(sArea::getInstance()->mpArea[2])->requestStageJump(stageNo, static_cast<u32>(startPos), 0u, false);
        }
    }
    return true;
}

bool cQuestTask::cQuestProcess::resultEventExec(s32 stageNo, s32 eventNo, s32 jumpStageNo, s32 jumpStartPosNo) {
    sEventManager* t0 = sEventManager::getInstance();
    cEventParam* pParam = t0->getEventParam(t0->getEventID(stageNo, eventNo));
    if (pParam != nullptr) {
        if (pParam->mType != 1) {
            if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 176)) == static_cast<unsigned int>(stageNo)) {
                    if (jumpStageNo > 0) {
                        sEventManager::getInstance()->requestEvent(stageNo, eventNo, jumpStageNo, jumpStartPosNo);
                    } else {
                        sEventManager::getInstance()->requestEvent(stageNo, eventNo, -1, -1);
                    }
                    getQuestTask()->setPlaysEvent(true);
                }
            }
        } else {
            if (jumpStageNo > 0) {
                sEventManager::getInstance()->requestEvent(stageNo, eventNo, jumpStageNo, jumpStartPosNo);
            } else {
                sEventManager::getInstance()->requestEvent(stageNo, eventNo, -1, -1);
            }
            getQuestTask()->setPlaysEvent(true);
        }
    } else {
        if (jumpStageNo > 0) {
            sEventManager::getInstance()->requestEvent(stageNo, eventNo, jumpStageNo, jumpStartPosNo);
        } else {
            sEventManager::getInstance()->requestEvent(stageNo, eventNo, -1, -1);
        }
        getQuestTask()->setPlaysEvent(true);
    }
    return true;
}

bool cQuestTask::cQuestProcess::resultCallMessage(s32 param01, s32 param02, s32 param03, s32 param04) {
    const u8 MsgRandNum = 3;
    u32 useNum = 0;
    u32 useNo;
    u32 randSerial[MsgRandNum];
    randSerial[0] = param01;
    randSerial[1] = param02;
    randSerial[2] = param03;
    for (u32 i = 0; i < MsgRandNum; i++) {
        if (randSerial[i] != 0) {
            useNum++;
        }
    }
    if (useNum != 0) {
        useNo = randSerial[MtRandom::getInstance().randomU32() % useNum];
        sTalkManager::getInstance()->callFSMEventMsg(1, getQuestTask()->getQuestIdU32(), useNo, 0.0f, 0.0f, true, false);
    }
    return false;
}

bool cQuestTask::cQuestProcess::resultPrt(s32 stageNo, s32 x, s32 y, s32 z) {
    cPRTManager::PRTData data;
    data.stageNo = stageNo;
    data.questNo = getQuestTask()->getQuestId();
    data.blockNo = mCurrentBlockNo;
    data.pos = MtFloat3(x, y, z);
    data.scale = 1.0f;
    data.processNo = mProcessNo;
    bool isMySet = !getQuestTask()->isHelper();
    sQuestManagerExt::getInstance()->getPRTMgr()->requestPRT(data, isMySet);
    mPrtUniqueId = nLayout::createUniqueIDQuestProcess(data.questNo, data.blockNo, data.stageNo, data.processNo);
    return true;
}

bool cQuestTask::cQuestProcess::resultQstLayoutFlagOn(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    getQuestTask()->onLayoutFlag(static_cast<u32>(flagNo));
    return true;
}

bool cQuestTask::cQuestProcess::resultQstLayoutFlagOff(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    getQuestTask()->offLayoutFlag(static_cast<u32>(flagNo));
    return true;
}

bool cQuestTask::cQuestProcess::resultQstSceFlagOn(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::resultQstDogmaOrb(s32 orbNum, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultGotoMainPwanEdit(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::resultAddFsmNpcList(s32 npcId, s32 param02, s32 param03, s32 param04) {
    sQuestManagerExt::getInstance()->csLock();
    sEventManager::getInstance()->addFsmNpcId(static_cast<u32>(npcId));
    sQuestManagerExt::getInstance()->csUnlock();
    return true;
}

bool cQuestTask::cQuestProcess::resultEndCycle(s32 param01, s32 param02, s32 param03, s32 param04) {
    sQuestManagerExt::getInstance()->reqCycleContentsPlayEnd();
    if (static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01))->getRno0() != 0) {
        static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_01))->setRoutineEnd();
    }
    if (static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_04))->getRno0() != 0) {
        static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_CYCLE_04))->setRoutineEnd();
    }
    return true;
}

bool cQuestTask::cQuestProcess::resultAddCycleTimer(s32 sec, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultAddMarkerAtItem(s32 stageNo, s32 x, s32 y, s32 z) {
    return true;
}

bool cQuestTask::cQuestProcess::resultAddMarkerAtDest(s32 stageNo, s32 x, s32 y, s32 z) {
    return true;
}

bool cQuestTask::cQuestProcess::resultAddResultPoint(s32 tableIndex, s32 param02, s32 param03, s32 param04) {
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    cCycleQuestManagerBase* pCycleMgr = static_cast<cCycleQuestManagerBase*>(t0->getQuestManager(getQuestTask()->getQuestType()));
    if (pCycleMgr != nullptr) {
        pCycleMgr->addExtraPoint(static_cast<u32>(tableIndex));
    }
    return true;
}

bool cQuestTask::cQuestProcess::resultPushImteToPlBag(s32 itemId, s32 itemNum, s32 param03, s32 param04) {
    sItemManager::getInstance()->reqKeyItemGetAnnounce(static_cast<u32>(itemId));
    return true;
}

bool cQuestTask::cQuestProcess::resultStartTimer(s32 timerNo, s32 sec, s32 param03, s32 param04) {
    getQuestTask()->getTaskParam().setTimer(static_cast<u32>(timerNo), sec);
    return true;
}

bool cQuestTask::cQuestProcess::resultSetRandom(s32 randomNo, s32 minValue, s32 maxValue, s32 resultValue) {
    getQuestTask()->getTaskParam().setRandom(static_cast<u32>(randomNo), resultValue);
    return true;
}

bool cQuestTask::cQuestProcess::resultResetRandom(s32 randomNo, s32 param02, s32 param03, s32 param04) {
    getQuestTask()->getTaskParam().resetRandom(static_cast<u32>(randomNo));
    return true;
}

bool cQuestTask::cQuestProcess::resultBgmRequest(s32 type, s32 bgmId, s32 param03, s32 param04) {
    if (getQuestTask()->getQuestType() != nQuest::QUEST_TYPE_MAIN) {
        if (nQuest::isCycleContents(getQuestTask()->getQuestType())) {
            sQuestManagerExt::getInstance()->requestOverWriteBgm(type, bgmId, 1);
        } else {
            sQuestManagerExt::getInstance()->requestOverWriteBgm(type, bgmId, 0);
        }
    } else {
        sQuestManagerExt::getInstance()->requestOverWriteBgm(type, bgmId, 1);
    }
    return true;
}

bool cQuestTask::cQuestProcess::resultBgmStop(s32 param01, s32 param02, s32 param03, s32 param04) {
    sQuestManagerExt::getInstance()->requestRestoreBgm(sEventManager::getInstance()->mReqEventNo > -1);
    return true;
}

bool cQuestTask::cQuestProcess::resultSetWaypoint(s32 npcId, s32 waypointNo0, s32 waypointNo1, s32 waypointNo2) {
    sQuestManagerExt::getInstance()->setWaypointGoto(static_cast<u32>(npcId), waypointNo0, waypointNo1, waypointNo2);
    return true;
}

bool cQuestTask::cQuestProcess::resultForceTalkQuest(s32 npcId, s32 groupSerial, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultTutorialDialog(s32 guideNo, s32 param02, s32 param03, s32 param04) {
    sTutorialGuide::getInstance()->openGuide(static_cast<u32>(guideNo));
    return true;
}

bool cQuestTask::cQuestProcess::resultAddKeyItemPoint(s32 keyItemIdx, s32 pointNum, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultDontSaveProcess(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultInterruptCycleContents(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::resultQuestEvaluationPoint(s32 point, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultCheckOrderCondition(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultWorldManageLayoutFlagOn(s32 flagNo, s32 questId, s32 param03, s32 param04) {
    sQuestManagerExt::getInstance()->csLock();
    const nQuest::QUEST_TYPE type = getQuestTask()->getQuestType();
    if (nQuest::isSoloQuest(type)) {
        static_cast<cWorldSettingQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_WORLD_SETTING))->onMyQuestLayoutFlag(nQuest::QUEST_ID(questId), flagNo);
    } else if (nQuest::isCycleContents(type) || !getQuestTask()->isHelper()) {
        static_cast<cWorldSettingQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_WORLD_SETTING))->onMyQuestLayoutFlag(nQuest::QUEST_ID(questId), flagNo);
        static_cast<cWorldSettingQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_WORLD_SETTING))->onQuestLayoutFlag(nQuest::QUEST_ID(questId), flagNo);
    } else {
        static_cast<cWorldSettingQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_WORLD_SETTING))->onQuestLayoutFlag(nQuest::QUEST_ID(questId), flagNo);
    }
    sQuestManagerExt::getInstance()->csUnlock();
    return true;
}

bool cQuestTask::cQuestProcess::resultWorldManageLayoutFlagOff(s32 flagNo, s32 questId, s32 param03, s32 param04) {
    sQuestManagerExt::getInstance()->csLock();
    const nQuest::QUEST_TYPE type = getQuestTask()->getQuestType();
    if (nQuest::isSoloQuest(type)) {
        static_cast<cWorldSettingQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_WORLD_SETTING))->offMyQuestLayoutFlag(nQuest::QUEST_ID(questId), flagNo);
    } else if (nQuest::isCycleContents(type) || !getQuestTask()->isHelper()) {
        static_cast<cWorldSettingQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_WORLD_SETTING))->offMyQuestLayoutFlag(nQuest::QUEST_ID(questId), flagNo);
        static_cast<cWorldSettingQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_WORLD_SETTING))->offQuestLayoutFlag(nQuest::QUEST_ID(questId), flagNo);
    } else {
        static_cast<cWorldSettingQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_WORLD_SETTING))->offQuestLayoutFlag(nQuest::QUEST_ID(questId), flagNo);
    }
    sQuestManagerExt::getInstance()->csUnlock();
    return true;
}

bool cQuestTask::cQuestProcess::resultPlayEndingForFirstSeason(s32 param01, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        static_cast<aStage*>(sArea::getInstance()->mpArea[2])->requestStageJump(151, 0u, 0u, false);
    }
    return true;
}

bool cQuestTask::cQuestProcess::resultAddCyclePurpose(s32 announceNo, s32 type, s32 param03, s32 param04) {
    static s32 announceTypeTbl[4] = {
        3,
        -1,
        7,
        5,
    };
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    cCycleQuestManagerBase* pMgr = static_cast<cCycleQuestManagerBase*>(t0->getQuestManager(getQuestTask()->getQuestType()));
    if (pMgr != nullptr) {
        pMgr->addCyclePurposeNo(static_cast<u32>(announceNo));
        if (type != 1) {
            sQuestManagerExt::getInstance()->callQuestAnnounce(getQuestTask(), announceTypeTbl[type], announceNo, false, 1);
        }
        return true;
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::resultRemoveCyclePurpose(s32 announceNo, s32 param02, s32 param03, s32 param04) {
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    cCycleQuestManagerBase* pMgr = static_cast<cCycleQuestManagerBase*>(t0->getQuestManager(getQuestTask()->getQuestType()));
    if (pMgr != nullptr) {
        pMgr->removeCyclePurposeNo(static_cast<u32>(announceNo));
        return true;
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::resultUpdateAnnounceDirect(s32 announceNo, s32 type, s32 param03, s32 param04) {
    static s32 announceTypeTbl[3] = {nQuest::QUEST_ANNOUNCE_TYPE_UPDATE, nQuest::QUEST_ANNOUNCE_TYPE_EX_UPDATE, nQuest::QUEST_ANNOUNCE_TYPE_CAUTION};
    getQuestTask()->pushPurposeAuto(announceNo);
    sQuestManagerExt::getInstance()->callQuestAnnounce(getQuestTask(), announceTypeTbl[type], getQuestTask()->getPurposeForParty(), false, 1);
    rGUIMessage* pGMD = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog();
    if (pGMD != nullptr) {
        bool isSkip = false;
        MT_CTSTR message;
        const bool sharesAnnounce = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartyPlayerMemberNum(nParty::JOIN_STATE_NONE) > 1 && !nQuest::isSoloQuest(getQuestTask()->getQuestType());
        if (sharesAnnounce) {
            message = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGMD, 343);
            isSkip = true;
        } else {
            message = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGMD, 346);
        }
        sQuestManagerExt::getInstance()->addSystemLog(message, getQuestTask()->getQuestId(), nullptr, nullptr, isSkip, sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM, false);
    }
    return true;
}

bool cQuestTask::cQuestProcess::resultSetCheckPoint(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultReturnCheckPoint(s32 processNo, s32 param02, s32 param03, s32 param04) {
    if (static_cast<unsigned int>(mProcessNo) == static_cast<unsigned int>(processNo)) {
        mIsReturnCheckPoint = true;
        sQuestManagerExt::getInstance()->requestRestoreBgm(false);
    }
    return true;
}

bool cQuestTask::cQuestProcess::resultCallGeneralAnnounce(s32 type, s32 msgNo, s32 param03, s32 param04) {
    cTalkMsgData* pMsgData = nullptr;
    switch (type) {
    case 0:
        pMsgData = sGame::getInstance()->getExmineMsgData();
        break;
    case 1:
        pMsgData = sQuestManagerExt::getInstance()->getQuestExmineData(getQuestTask()->getQuestId());
        break;
    }
    if (pMsgData != nullptr) {
        pMsgData->setDispGrpSerialNo(msgNo);
        switch (param03) {
        case 0:
            if (pMsgData->getDispGrpType() == 3) {
                sChat::getInstance()->addMessage(pMsgData->getMessage(), 20, nullptr, true, nullptr, nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
            } else {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(pMsgData->getMessage(), 0, nullptr, nullptr, 0, 0, true);
            }
            break;
        case 1:
            sQuestManagerExt::getInstance()->addSystemLog(pMsgData->getMessage(), nQuest::INVALID_QUEST_ID, "", "", true, 20, false);
            break;
        }
    }
    return true;
}

bool cQuestTask::cQuestProcess::resultTutorialEnemyInvincibleOff(s32 param01, s32 param02, s32 param03, s32 param04) {
    sFlag::getInstance()->setFlag(4u, 3u, false, true, false);
    return true;
}

bool cQuestTask::cQuestProcess::resultSetDiePlayerReturnPos(s32 stageNo, s32 startPos, s32 outSceNo, s32 param04) {
    sQuestManagerExt::getInstance()->setBarricade(getQuestTask()->getScheduleId(), stageNo, startPos, outSceNo, param04);
    return true;
}

bool cQuestTask::cQuestProcess::resultWorldManageQuestFlagOn(s32 flagNo, s32 questId, s32 param03, s32 param04) {
    sQuestManagerExt::getInstance()->csLock();
    const nQuest::QUEST_TYPE type = getQuestTask()->getQuestType();
    if (nQuest::isSoloQuest(type)) {
        static_cast<cWorldSettingQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_WORLD_SETTING))->onMyQuestFlag(nQuest::QUEST_ID(questId), flagNo);
    } else if (nQuest::isCycleContents(type) || !getQuestTask()->isHelper()) {
        static_cast<cWorldSettingQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_WORLD_SETTING))->onMyQuestFlag(nQuest::QUEST_ID(questId), flagNo);
        static_cast<cWorldSettingQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_WORLD_SETTING))->onQuestFlag(nQuest::QUEST_ID(questId), flagNo);
    } else {
        static_cast<cWorldSettingQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_WORLD_SETTING))->onQuestFlag(nQuest::QUEST_ID(questId), flagNo);
    }
    sQuestManagerExt::getInstance()->csUnlock();
    return true;
}

bool cQuestTask::cQuestProcess::resultWorldManageQuestFlagOff(s32 flagNo, s32 questId, s32 param03, s32 param04) {
    sQuestManagerExt::getInstance()->csLock();
    const nQuest::QUEST_TYPE type = getQuestTask()->getQuestType();
    if (nQuest::isSoloQuest(type)) {
        static_cast<cWorldSettingQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_WORLD_SETTING))->offMyQuestFlag(nQuest::QUEST_ID(questId), flagNo);
    } else if (nQuest::isCycleContents(type) || !getQuestTask()->isHelper()) {
        static_cast<cWorldSettingQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_WORLD_SETTING))->offMyQuestFlag(nQuest::QUEST_ID(questId), flagNo);
        static_cast<cWorldSettingQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_WORLD_SETTING))->offQuestFlag(nQuest::QUEST_ID(questId), flagNo);
    } else {
        static_cast<cWorldSettingQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_WORLD_SETTING))->offQuestFlag(nQuest::QUEST_ID(questId), flagNo);
    }
    sQuestManagerExt::getInstance()->csUnlock();
    return true;
}

bool cQuestTask::cQuestProcess::resultReturnCheckPointEx(s32 processNo, s32 param02, s32 param03, s32 param04) {
    if (mProcessNo == processNo) {
        mIsReturnCheckPoint = true;
    }
    sQuestManagerExt::getInstance()->resetBarricade(mpParent->getScheduleId());
    return true;
}

bool cQuestTask::cQuestProcess::resultResetDiePlayerReturnPos(s32 stageNo, s32 startPos, s32 param03, s32 param04) {
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    t0->resetBarricade(getQuestTask()->getScheduleId());
    return true;
}

bool cQuestTask::cQuestProcess::resultResetBarricade(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultResetCheckPoint(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultSetBarricade(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultTutorialEnemyInvincibleOn(s32 param01, s32 param02, s32 param03, s32 param04) {
    sFlag::getInstance()->setFlag(4u, 3u, true, true, false);
    return true;
}

bool cQuestTask::cQuestProcess::resultResetTutorialFlag(s32 param01, s32 param02, s32 param03, s32 param04) {
    sQuestManagerExt::getInstance()->csLock();
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sFlag::getInstance()) + 868) = 0;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sFlag::getInstance()) + 860) = 0;
    sQuestManagerExt::getInstance()->csUnlock();
    return true;
}

bool cQuestTask::cQuestProcess::resultStartContentsTimer(s32 param01, s32 param02, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        cQuestSvRequest* pReq = cQuestSvRequestManager::pushRequest(cQuestSvReqStartQuestTime::DTI);
        if (pReq != nullptr) {
            pReq->setFromClass(static_cast<MtObject*>(this));
        }
        return true;
    } else {
        return true;
    }
}

bool cQuestTask::cQuestProcess::resultMyQstFlagOff(s32 flagNo, s32 param02, s32 param03, s32 param04) {
    getQuestTask()->offFlag(static_cast<u32>(flagNo));
    return true;
}

bool cQuestTask::cQuestProcess::resultPlayCameraEvent(s32 stageNo, s32 eventNo, s32 param03, s32 param04) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        static_cast<aStage*>(sArea::getInstance()->mpArea[2])->addFSMCamEvFromName(static_cast<u32>(stageNo), eventNo);
    }
    return false;
}

bool cQuestTask::cQuestProcess::resultEndEndQuest(s32 param01, s32 param02, s32 param03, s32 param04) {
    static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->clearEndContents();
    return true;
}

bool cQuestTask::cQuestProcess::resultReturnAnnounce(s32 param01, s32 param02, s32 param03, s32 param04) {
    getQuestTask()->popPurposeForParty();
    return true;
}

bool cQuestTask::cQuestProcess::resultAddEndContentsPurpose(s32 announceNo, s32 type, s32 param03, s32 param04) {
    static s32 announceTypeTbl[4] = {
        3,
        -1,
        7,
        5,
    };
    if (sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS) != nullptr) {
        static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->addEndContentsPurposeNo(static_cast<u32>(announceNo));
        if (type != 1) {
            sQuestManagerExt::getInstance()->callQuestAnnounce(getQuestTask(), announceTypeTbl[type], announceNo, false, 1);
        }
        return true;
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::resultRemoveEndContentsPurpose(s32 announceNo, s32 param02, s32 param03, s32 param04) {
    if (sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS) != nullptr) {
        static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->removeEndContentsPurposeNo(static_cast<u32>(announceNo));
        return true;
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::resultStopCycleTimer(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultRestartCycleTimer(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultAddAreaPoint(s32 AreaId, s32 AddPoint, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultLayoutFlagRandomOn(s32 FlanNo1, s32 FlanNo2, s32 FlanNo3, s32 ResultNo) {
    getQuestTask()->onLayoutFlag(static_cast<u32>(ResultNo));
    return false;
}

bool cQuestTask::cQuestProcess::resultSetDeliverInfo(s32 stageNo, s32 npcId, s32 groupSerial, s32 param04) {
    if (mpDeliverTargetInfo != nullptr) {
        delete mpDeliverTargetInfo;
        mpDeliverTargetInfo = nullptr;
    }
    mpDeliverTargetInfo = new (16u) nQuest::cDeliverTargetInfo(static_cast<u32>(stageNo), static_cast<u32>(npcId), static_cast<u32>(groupSerial));
    return true;
}

bool cQuestTask::cQuestProcess::resultSetDeliverInfoQuest(s32 stageNo, s32 groupNo, s32 setNo, s32 groupSerial) {
    if (mpDeliverTargetInfo != nullptr) {
        delete mpDeliverTargetInfo;
        mpDeliverTargetInfo = nullptr;
    }
    mpDeliverTargetInfo = new (16u) nQuest::cDeliverTargetInfo(static_cast<u32>(stageNo), static_cast<u32>(groupNo), static_cast<u32>(setNo), static_cast<u32>(groupSerial));
    return true;
}

bool cQuestTask::cQuestProcess::resultBgmRequestFix(s32 type, s32 bgmId, s32 param03, s32 param04) {
    sQuestManagerExt::getInstance()->requestOverWriteBgmFix(type, bgmId);
    return false;
}

bool cQuestTask::cQuestProcess::resultEventExecCont(s32 stageNo, s32 eventNo, s32 jumpStageNo, s32 jumpStartPosNo) {
    sEventManager::getInstance()->mIsContinuation = true;
    resultEventExec(stageNo, eventNo, jumpStageNo, jumpStartPosNo);
    return false;
}

bool cQuestTask::cQuestProcess::resultPlPadOff(s32 param01, s32 param02, s32 param03, s32 param04) {
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl != nullptr) {
        cpKeyCommand* pKeyCommand = static_cast<cpKeyCommand*>(pPl->mComponentMgr.getRootComponent()->find(cpKeyCommand::DTI, true, true));
        if (pKeyCommand != nullptr) {
            pKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_SYS);
        }
        sFlag::getInstance()->setFlag(4u, 11u, true, true, false);
        return false;
    } else {
        sFlag::getInstance()->setFlag(4u, 11u, true, true, false);
        return false;
    }
}

bool cQuestTask::cQuestProcess::resultPlPadOn(s32 param01, s32 param02, s32 param03, s32 param04) {
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl != nullptr) {
        cpKeyCommand* pKeyCommand = static_cast<cpKeyCommand*>(pPl->mComponentMgr.getRootComponent()->find(cpKeyCommand::DTI, true, true));
        if (pKeyCommand != nullptr) {
            pKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_SYS);
        }
        sFlag::getInstance()->setFlag(4u, 11u, false, true, false);
        return false;
    } else {
        sFlag::getInstance()->setFlag(4u, 11u, false, true, false);
        return false;
    }
}

bool cQuestTask::cQuestProcess::resultEnableGetSetQuestList(s32 param01, s32 param02, s32 param03, s32 param04) {
    sQuestManagerExt::getInstance()->forceGetSetQuestList();
    return false;
}

bool cQuestTask::cQuestProcess::resultStartMissionAnnounce(s32 param01, s32 param02, s32 param03, s32 param04) {
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    cQuestTask* t1 = getQuestTask();
    t0->callQuestAnnounce(t1, 6, t1->getPurposeForParty(), false, 1);
    return true;
}

bool cQuestTask::cQuestProcess::resultStageAnnounce(s32 type, s32 num, s32 param03, s32 param04) {
    static s32 announceTypeTbl[2] = {
        9,
        10,
    };
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    cQuestTask* t1 = getQuestTask();
    int t2 = announceTypeTbl[type];
    t0->callQuestAnnounce(t1, t2, t1->getPurposeForParty(), false, num);
    return true;
}

bool cQuestTask::cQuestProcess::resultReleaseAnnounce(s32 id, s32 param02, s32 param03, s32 param04) {
    if (getQuestTask()->isHelper()) {
        return true;
    }
    const bool isEnable = sQuestManagerExt::getInstance()->isEnableContents(id);
    sQuestManagerExt::getInstance()->addReleaseContents(id);
    if (isEnable) {
        return true;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog() == nullptr) {
        return false;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->getMsgReleaseContent() == nullptr) {
        return false;
    }
    MT_CTSTR pMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 251);
    if (pMsg == nullptr) {
        return false;
    }
    MtString str;
    str.format("RELEASE_CONTENT_%d", id);
    u32 chkId = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgReleaseContent()->getIndexFromName(str.ptr());
    if (chkId == 0xffffffff) {
        return false;
    }
    MT_CTSTR pAnalyzerMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgReleaseContent(), chkId);
    if (pAnalyzerMsg == nullptr) {
        return false;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(pMsg, 0, pAnalyzerMsg, nullptr, 0, 0, true);
    const u32 AREA_ID_KIREIMORI = 14;
    const u32 AREA_ID_HEIGEN = 15;
    if (id == 54) {
        if (sGame::getInstance()->getArea(nullptr) == AREA_ID_KIREIMORI) {
            sQuestManagerExt::getInstance()->forceGetSetQuestList();
        }
    } else if (id == 55) {
        if (sGame::getInstance()->getArea(nullptr) == AREA_ID_HEIGEN) {
            sQuestManagerExt::getInstance()->forceGetSetQuestList();
        }
    }
    return true;
}

bool cQuestTask::cQuestProcess::resultButtonGuideFlagOn(s32 buttonGuideNo, s32 param02, s32 param03, s32 param04) {
    switch (static_cast<unsigned int>(buttonGuideNo)) {
        case 0:
        {
            sFlag::getInstance()->setFlag(4u, 15u, true, true, false);
            return true;
        }
        case 1:
        {
            sFlag::getInstance()->setFlag(4u, 16u, true, true, false);
            return true;
        }
        case 2:
        {
            sFlag::getInstance()->setFlag(4u, 17u, true, true, false);
            return true;
        }
        case 3:
        {
            sFlag::getInstance()->setFlag(4u, 18u, true, true, false);
            return true;
        }
        default:
        {
            return true;
        }
    }
}

bool cQuestTask::cQuestProcess::resultButtonGuideFlagOff(s32 buttonGuideNo, s32 param02, s32 param03, s32 param04) {
    switch (static_cast<unsigned int>(buttonGuideNo)) {
        case 0:
        {
            sFlag::getInstance()->setFlag(4u, 15u, false, true, false);
            return true;
        }
        case 1:
        {
            sFlag::getInstance()->setFlag(4u, 16u, false, true, false);
            return true;
        }
        case 2:
        {
            sFlag::getInstance()->setFlag(4u, 17u, false, true, false);
            return true;
        }
        case 3:
        {
            sFlag::getInstance()->setFlag(4u, 18u, false, true, false);
            return true;
        }
        default:
        {
            return true;
        }
    }
}

bool cQuestTask::cQuestProcess::resultAreaJumpFadeContinue(s32 param01, s32 param02, s32 param03, s32 param04) {
    sFlag::getInstance()->setFlag(4u, 19u, true, true, false);
    return true;
}

bool cQuestTask::cQuestProcess::resultExeEventAfterStageJump(s32 stageNo, s32 eventNo, s32 startPos, s32 param04) {
    sEventManager::getInstance()->requestEventJumpStage(stageNo, eventNo, startPos);
    getQuestTask()->setPlaysEvent(true);
    return true;
}

bool cQuestTask::cQuestProcess::resultExeEventAfterStageJumpContinue(s32 stageNo, s32 eventNo, s32 startPos, s32 param04) {
    sEventManager::getInstance()->mIsContinuation = true;
    sEventManager::getInstance()->requestEventJumpStage(stageNo, eventNo, startPos);
    getQuestTask()->setPlaysEvent(true);
    return true;
}

bool cQuestTask::cQuestProcess::resultPlayMessage(s32 groupNo, s32 waitTime, s32 param03, s32 param04) {
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    cTalkMsgData* pMsgData = t0->getQuestMessageData(getQuestTask()->getQuestId());
    if (pMsgData != nullptr) {
        sTalkManager* t1 = sTalkManager::getInstance();
        u32 t2 = getQuestTask()->getQuestIdU32();
        u32 t3 = pMsgData->getDispTime();
        t1->callQuestEventMsg(1u, t2, static_cast<u32>(groupNo), static_cast<float>(t3), static_cast<float>(waitTime));
        return true;
    } else {
        return false;
    }
}

bool cQuestTask::cQuestProcess::resultStopMessage(s32 param01, s32 param02, s32 param03, s32 param04) {
    sTalkManager::getInstance()->stopQuestEventMsg();
    return true;
}

bool cQuestTask::cQuestProcess::resultDecideDivideArea(s32 stageNo, s32 startPosNo, s32 param03, s32 param04) {
    cQuestPhaseState::setWarpPlayerStageNoStartPos(sQuestManagerExt::getInstance()->getQuestPhaseMgr()->getQuestPhaseState(), static_cast<u32>(stageNo), static_cast<u32>(startPosNo));
    return false;
}

bool cQuestTask::cQuestProcess::resultShiftPhase(s32 phaseId, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultReleaseMyRoom(s32 param01, s32 param02, s32 param03, s32 param04) {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqMyRoomRelease();
    return true;
}

bool cQuestTask::cQuestProcess::resultDivideSuccess(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultDivideFailed(s32 param01, s32 param02, s32 param03, s32 param04) {
    return true;
}

bool cQuestTask::cQuestProcess::resultSetProgressBonus(s32 rewardRank, s32 param02, s32 param03, s32 param04) {
    MT_CTSTR pMessage;
    MT_CTSTR pQuestName = sQuestManagerExt::getInstance()->getQuestName(getQuestTask()->getQuestId());
    if (pQuestName == nullptr || pQuestName == "") {
        return false;
    }
    rGUIMessage* pGMD = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog();
    pMessage = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(pGMD, 244);
    if (pMessage == nullptr || pMessage == "") {
        return false;
    }
    sQuestManagerExt::getInstance()->addSystemLog(pMessage, getQuestTask()->getQuestId(), pQuestName, nullptr, true, 20, false);
    return true;
}

bool cQuestTask::cQuestProcess::resultRefreshOmKeyDisp(s32 param01, s32 param02, s32 param03, s32 param04) {
    return false;
}

bool cQuestTask::cQuestProcess::resultSwitchPawnQuestTalk(s32 type, s32 param02, s32 param03, s32 param04) {
    static_cast<cPawnQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_PAWN))->switchTalk(static_cast<signed char>(type));
    return false;
}

bool cQuestTask::cQuestProcess::resultLinkageEnemyFlagOn(s32 stageNo, s32 groupNo, s32 setNo, s32 flagId) {
    return false;
}

bool cQuestTask::cQuestProcess::resultLinkageEnemyFlagOff(s32 stageNo, s32 groupNo, s32 setNo, s32 flagId) {
    return false;
}

const MtDTI& cQuestTask::cQuestProcess::getDTI() const {
    return cQuestTask::cQuestProcess::DTI;
}

template MtTypedArray<nQuest::QuestCommandList>::~MtTypedArray();

template MtTypedArray<nQuest::TargetEnemyInfoArray>::~MtTypedArray();

