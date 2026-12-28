// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "sTalkManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cNetBase.h"
#include "cQuestTask.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "cTalkMsgData.h"
#include "cTalkState.h"
#include "cTalkStateStartFlow.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpKeyCommand.h"
#include "cpRootComponent.h"
#include "cpTalk.h"
#include "cpTalkPawn.h"
#include "nCastUtility.h"
#include "nCharacterData.h"
#include "nFsm.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rSoundStreamRequest.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sChat.h"
#include "sControlManager.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "sNpcManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "uDDOModel.h"
#include "uGUIBase.h"
#include "uHuman.h"
#include "uNpc.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sTalkManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sTalkManager::MyDTI sTalkManager::DTI("sTalkManager", &::cSystem::DTI, 248ul, 0u, 0u);

sTalkManager* sTalkManager::mpInstance;

inline sTalkManager::cTellQueueNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sTalkManager::cTellQueueNode::MyDTI sTalkManager::cTellQueueNode::DTI("sTalkManager::cTellQueueNode", &::MtObject::DTI, 40ul, 0u, 0u);

MtObject* sTalkManager::MyDTI::newInstance() const {
    return new (16u) sTalkManager;
}

void* sTalkManager::operator new(size_t sz, u32 align) {
    return sTalkManager::getAllocator()->memAlloc(sz, align, sTalkManager::DTI.getID());
}

void sTalkManager::setNpcWindowText(cTalkMsgData& MsgData) {
    if (MsgData.getDispPageNum() != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (MsgData.getMessage() != nullptr) {
                sGUI* t0 = sGUI::getInstance();
                static_cast<sGUIExt*>(t0)->addNpcWindowText(MsgData.getMessage());
            }
            if (MsgData.getDispMsgType() != 0) {
                if (MsgData.getDispMsgType() == 1) {
                    break;
                }
            }
            MsgData.addDispPageNo();
            if ((i0_3 + 1u) < MsgData.getDispPageNum()) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    mDispPageIdx = -1;
    static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowTimer(-1.0f);
}

MT_CTSTR sTalkManager::getTalkItemName(u32 Type) {
    if (mpTalkSelectItemName != nullptr) {
        if (Type < mpTalkSelectItemName->mMessageNum) {
            return mpTalkSelectItemName->getMessage(Type);
        }
    }
    return "";
}

void sTalkManager::notifyTalkStart(uDDOModel* pUnit) {
    mpTalkTarget = pUnit;
    mRno0 = 1;
}

__attribute__((weak)) void sTalkManager::updateDispPage() {
    DDON_STUB("sTalkManager::updateDispPage")
    /* stub */
}

cpTalk* sTalkManager::getTalkComponent() const {
    if (mpTalkTarget != nullptr) {
        return mpTalkTarget->mpTalk;
    } else {
        return nullptr;
    }
}

void sTalkManager::clearSelectData() {
    if (mSelectData.mLength != 0) {
        u32 v0_0 = mSelectData.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mSelectData.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mSelectData.mpArray[i0_3];
                v1_0 = mSelectData.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mSelectData.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSelectData.mpArray));
    }
    mSelectData.mpArray = nullptr;
    mSelectData.mBufsiz = 0;
    mSelectData.mLength = 0;
}

void sTalkManager::addSelectData(u32 type, u32 param0, u32 param1) {
    nTalk::cSelectData* pData = new (16u) nTalk::cSelectData(static_cast<nTalk::cSelectData::SELECT_TYPE>(type), param0, param1);
    if (pData != nullptr) {
        mSelectData.add(pData);
    }
}

void sTalkManager::requestVoice(cTalkMsgData& MsgData) {
    s32 voiceReqNo = MsgData.getVoiceReqNo();
    if (voiceReqNo < 0) {
        return;
    }
    uDDOModel* pCallUnit = nullptr;
    for (u32 i = 0; i < sNpcManager::getInstance()->getUnitNum(); i++) {
        // workaround
        uNpc* pNpc = static_cast<uNpc*>(sNpcManager::getInstance()->getUnitDirect(i).mpUnit);
        if (pNpc != nullptr) {
            if (pNpc->isDraw() && pNpc->getNpcId() == MsgData.getTalkNpcId()) {
                pCallUnit = pNpc;
            }
        }
    }
    rSoundStreamRequest* pVoiceRes = MsgData.getVoiceReqResource(MsgData.getTalkNpcId());
    mVoiceStreamHandle = static_cast<sSoundExt*>(sSound::getInstance())->requestVoice(1, pVoiceRes, voiceReqNo, reinterpret_cast<uintptr>(this), pCallUnit, -1, 0);
}

uGUIBase* sTalkManager::createGUISingleton(const MtDTI* pDTI) {
    mpGUISingletonMenu = static_cast<sGUIExt*>(sGUI::getInstance())->newSingletonMenu(pDTI);
    return mpGUISingletonMenu;
}

uGUIBase* sTalkManager::setGUISingleton(uGUIBase* pGUI) {
    static_cast<sGUIExt*>(sGUI::getInstance())->setSingletonMenu(pGUI);
    mpGUISingletonMenu = pGUI;
    return pGUI;
}

void sTalkManager::deleteGUISingleton() {
    if (mpGUISingletonMenu != nullptr) {
        if (mpGUISingletonMenu == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingletonMenu = nullptr;
}

bool sTalkManager::isMoveGUISingleton() {
    return (mpGUISingletonMenu != nullptr) && (mpGUISingletonMenu == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu);
}

bool sTalkManager::isEndGUISingleton() {
    if ((mpGUISingletonMenu != nullptr) && (mpGUISingletonMenu == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu)) {
        return mpGUISingletonMenu->mResult == uGUIBase::RESULT_EXIT;
    }
    return true;
}

void sTalkManager::notifyUpdatesQuestPurpose(nQuest::SCHEDULE_ID scheduleId) {
    if (scheduleId != mSelectQuestScheduleId) {
        return;
    }
    mSelectQuestScheduleId = nQuest::INVALID_SCHEDULE_ID;
}

void sTalkManager::notifyChangeLeader() {
    mSelectQuestScheduleId.mScheduleId = nQuest::INVALID_SCHEDULE_ID.mScheduleId;
}

uControl* sTalkManager::getNpcCtrl() const {
    if (mpTalkTarget != nullptr) {
        if ((mpTalkTarget->getCtrl() != nullptr) && mpTalkTarget->getCtrl()->isNpc()) {
            return mpTalkTarget->getCtrl();
        }
    }
    return nullptr;
}

uDDOModel* sTalkManager::getTalkTarget() const {
    return mpTalkTarget;
}

s32 sTalkManager::getNpcId() const {
    if (mpTalkTarget != nullptr) {
        if (mpTalkTarget->mpTalk != nullptr) {
            return mpTalkTarget->mpTalk->getNpcId();
        }
    }
    return 0;
}

u32 sTalkManager::getNpcSex() const {
    if (mpTalkTarget != nullptr) {
        uNpc* pNpc = static_cast<uNpc*>(mpTalkTarget->cast(uNpc::DTI));
        if (pNpc != nullptr) {
            return pNpc->getSex();
        }
    }
    return 0;
}

u32 sTalkManager::getStatus() const {
    if (mTalkType == 0) {
        switch (mRno0) {
            case 0:
            {
                return 0;
            }
            case 1:
            {
                return 1;
            }
            case 2:
            {
                return 1;
            }
            case 3:
            {
                return 2;
            }
            case 4:
            {
                return 2;
            }
            default:
            {
                return 0;
            }
        }
    } else {
        return 0;
    }
}

bool sTalkManager::isWait() const {
    if (mTalkType != 0) {
        return true;
    } else {
        return static_cast<unsigned char>(getRno() + 255) > 3;
    }
}

bool sTalkManager::isTalkNow() const {
    if (mTalkType == 0) {
        if (mRno0 <= 4) {
            return static_cast<unsigned long>(static_cast<long>(mRno0) - 1) <= 1;
        }
    }
    return false;
}

bool sTalkManager::isTalkExited() const {
    if (mTalkType == 0) {
        if (mRno0 <= 4) {
            return static_cast<unsigned long>(static_cast<long>(mRno0) - 3) <= 1;
        }
    }
    return false;
}

bool sTalkManager::isQuestTalkExited(nQuest::SCHEDULE_ID scheduleId) const {
    if (mTalkType == 0) {
        if (mRno0 <= 4) {
            if (static_cast<unsigned long>(static_cast<long>(mRno0) - 3) <= 1) {
                bool t0 = scheduleId.nQuest::SCHEDULE_ID::operator==(mSelectQuestScheduleId);
                return t0;
            }
        }
    }
    return false;
}

bool sTalkManager::isFuncTalkNow(u32 funcId) const {
    if (mpTalkState != nullptr) {
        return funcId == nTalk::talkState2FuncId(mpTalkState->getState());
    } else {
        return false;
    }
}

u8 sTalkManager::getInnRno0() const {
    if (mpTalkState != nullptr) {
        return mpTalkState->getRno0();
    } else {
        return 0;
    }
}

void sTalkManager::setScheduleId(nQuest::SCHEDULE_ID scheduleId) {
    mSelectQuestScheduleId.mScheduleId = scheduleId.mScheduleId;
}

void sTalkManager::forceInterrupt() {
    mSelectQuestScheduleId.mScheduleId = nQuest::INVALID_SCHEDULE_ID.mScheduleId;
    mRno0 = 4;
}

void sTalkManager::killAllNpcMessage() {
    static_cast<sGUIExt*>(sGUI::getInstance())->finishNpcWindow();
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteTelop();
    if (mpTalkTarget == nullptr) {
        return;
    }
    mpTalkTarget->requestReleaseTouch(static_cast<uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), nDDOModel::TOUCH_RELEASE_FINISH);
    mpTalkTarget = nullptr;
}

void sTalkManager::callFSMEventMsg(u32 MsgType, u32 QstNo, u32 GrpNo, f32 DispTime, f32 WaitTime, bool IsUseSerial, bool isHideMessage) {
    mEventMsgType = MsgType;
    mEventQstNo = nQuest::QUEST_ID(QstNo);
    mEventMsgGrpNo = GrpNo;
    mEventMsgDispTime = DispTime;
    mEventMsgWaitTime = WaitTime;
    mEventUseSerial = IsUseSerial;
    mIsHideMessage = isHideMessage;
    if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->isFsmEventPlay()) {
        mTalkType = TALK_TYPE_FSM_EVENT;
        mRno0 = 1;
    } else {
        mTellRno = 1;
    }
    mDispPageIdx = -1;
}

void sTalkManager::callQuestEventMsg(u32 msgType, u32 questId, u32 grSerialNo, f32 dispTime, f32 waitTime) {
    if (mTellRno == 0) {
        mEventMsgType = msgType;
        mEventQstNo = nQuest::QUEST_ID(questId);
        mEventMsgGrpNo = grSerialNo;
        mEventMsgDispTime = dispTime;
        mEventMsgWaitTime = waitTime;
        mEventUseSerial = true;
        mIsHideMessage = false;
        mTellRno = 1;
        resetDispPage();
    } else {
        cTellQueueNode* pNode = new (16u) cTellQueueNode(msgType, questId, grSerialNo, dispTime, waitTime);
        if (pNode != nullptr) {
            mTellQueue.add(pNode);
        }
    }
}

void sTalkManager::stopQuestEventMsg() {
    if (mTellQueue.mLength != 0) {
        u32 v0_0 = mTellQueue.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mTellQueue.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mTellQueue.mpArray[i0_3];
                v1_0 = mTellQueue.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mTellQueue.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mTellQueue.mpArray));
    }
    mTellQueue.mpArray = nullptr;
    mTellQueue.mBufsiz = 0;
    mTellQueue.mLength = 0;
}

bool sTalkManager::isNormalTalk() const {
    if (mpTalkState != nullptr) {
        return mpTalkState->getState() == nTalk::TALK_STATE_BASE;
    } else {
        return false;
    }
}

void sTalkManager::setSendEventMsg(bool flag) {
    mSendEventMsg = flag;
}

nQuest::QUEST_ID sTalkManager::getTargetQuestId() {
    if (mpTalkTarget != nullptr) {
        if (mpTalkTarget->mpTalk != nullptr) {
            if (mpTalkTarget->getCtrl() != nullptr) {
                if (mpTalkTarget->getCtrl()->mCtrlType == 16) {
                    if (static_cast<uControlNpc*>(sTalkManager::getInstance()->mpTalkTarget->getCtrl())->isDispElseQuestTalk()) {
                        return nQuest::INVALID_QUEST_ID;
                    }
                }
            }
            return nQuest::QUEST_ID(mpTalkTarget->mpTalk->getOwnerUnitQuestId());
        }
    }
    return nQuest::INVALID_QUEST_ID;
}

bool sTalkManager::isPawnTalk(uDDOModel* pUnit) {
    if (mTalkType == 0) {
        if (mRno0 <= 4) {
            if (static_cast<unsigned long>(static_cast<long>(mRno0) - 1) <= 1) {
                if (mpTalkTarget != nullptr) {
                    if (mpTalkTarget->mIsPawn) {
                        return (pUnit == nullptr) || (pUnit == mpTalkTarget);
                    }
                }
            }
        }
    }
    return false;
}

void sTalkManager::requestPawnTalk(uDDOModel* pUnit) {
    u32 t0 = mTalkType;
    if (t0 == 0) {
        u8 t1 = getRno();
        if (static_cast<unsigned char>(t1 + 255) > 3) {
            sGUI* t2 = sGUI::getInstance();
            bool t3 = static_cast<sGUIExt*>(t2)->isTelopFSMEnd();
            if (t3) {
                if (pUnit != nullptr) {
                    if (pUnit->mIsPawn) {
                        sPlayerManager* t6 = sPlayerManager::getInstance();
                        uPlayer* pPl = t6->getMyPlayer();
                        if (pPl != nullptr) {
                            cpComponent* pComp = pUnit->mComponentMgr.getRootComponent();
                            if (pComp != nullptr) {
                                cpTalkPawn* pCp = static_cast<cpTalkPawn*>(pComp->find(cpTalkPawn::DTI, true, true));
                                if (pCp != nullptr) {
                                    unsigned long t8 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pCp) + 0);
                                    unsigned long t9 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t8) + 144);
                                    pCp->setTouch(static_cast<uDDOModel*>(pPl));
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        sGUI* t2 = sGUI::getInstance();
        bool t3 = static_cast<sGUIExt*>(t2)->isTelopFSMEnd();
        if (t3) {
            if (pUnit != nullptr) {
                if (pUnit->mIsPawn) {
                    sPlayerManager* t6 = sPlayerManager::getInstance();
                    uPlayer* pPl = t6->getMyPlayer();
                    if (pPl != nullptr) {
                        cpComponent* pComp = pUnit->mComponentMgr.getRootComponent();
                        if (pComp != nullptr) {
                            cpTalkPawn* pCp = static_cast<cpTalkPawn*>(pComp->find(cpTalkPawn::DTI, true, true));
                            if (pCp != nullptr) {
                                unsigned long t8 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pCp) + 0);
                                unsigned long t9 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t8) + 144);
                                pCp->setTouch(static_cast<uDDOModel*>(pPl));
                            }
                        }
                    }
                }
            }
        }
    }
}

void sTalkManager::moveFSMEventMsg() {
    switch (static_cast<unsigned int>(mRno0 - 1)) {
        case 0:
        {
            moveFSMEventMsg_CreateWindow();
            break;
        }
        case 1:
        {
            updateDispPage();
            if (static_cast<sGUIExt*>(sGUI::getInstance())->isTelopFSMEnd()) {
                static_cast<sGUIExt*>(sGUI::getInstance())->setVisibleTelop(false);
                mEventMsgTimer = 0.0f;
                mRno0 = 3;
            }
            break;
        }
        case 2:
        {
            f32 t0 = nFsm::getDeltaSec();
            mEventMsgTimer = mEventMsgTimer + t0;
            if (mEventMsgTimer >= mEventMsgWaitTime) {
                mIsEndEventMsg = true;
                mRno0 = 4;
            }
            break;
        }
        case 3:
        {
            mTalkType = 0;
            mRno0 = 0;
            break;
        }
        default:
        {
            break;
        }
    }
}

void sTalkManager::moveFSMEventMsg_CreateWindow() {
    setTalkTarget(nullptr);
    
    cTalkMsgData* pMsgData = nullptr;
    if (sArea::getInstance()->getArea(sAreaExt::LV_STAGE) == nullptr) {
        return;
    }
    
    switch (mEventMsgType) {
    case 0:
        pMsgData = static_cast<aStage*>(sArea::getInstance()->getArea(sAreaExt::LV_STAGE))->getFSMEventMsgData();
        break;
    case 1: {
        cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestTask(mEventQstNo);
        if (pTask != nullptr) {
            pMsgData = sQuestManagerExt::getInstance()->getQuestMessageData(pTask->getQuestId());
        }
        break;
    }
    case 2:
        pMsgData = static_cast<aStage*>(sArea::getInstance()->getArea(sAreaExt::LV_STAGE))->getExmineMsgData();
        break;
    default:
        break;
    }
    
    if (pMsgData != nullptr) {
        if (mEventUseSerial) {
            pMsgData->setDispGrpSerialNo(mEventMsgGrpNo);
        } else {
            pMsgData->setDispGrpNo(mEventMsgGrpNo);
        }
    
        if (pMsgData->getTalkNpcId() != 0) {
            uNpc* pNpc = nullptr;
            for (u32 i = 0; i < sNpcManager::getInstance()->getUnitNum(); i++) {
                uNpc* pChkNpc = static_cast<uNpc*>(sNpcManager::getInstance()->getUnitDirect(i).mpUnit);
                if (pChkNpc->getNpcId() == pMsgData->getTalkNpcId()) {
                    u64 group = pChkNpc->getUnitGroup();
                    if (static_cast<aStage*>(sArea::getInstance()->getArea(sAreaExt::LV_STAGE))->isFsmEventPlay()) {
                        if (pChkNpc->isDDOModelFlag(1) && (group & (1ULL << sUnitExt::UG_STOP_FSM_EVENT)) == 0) {
                            pNpc = pChkNpc;
                            break;
                        }
                    } else {
                        if ((group & (1ULL << sUnitExt::UG_STOP_FSM_EVENT)) != 0) {
                            pNpc = pChkNpc;
                            break;
                        }
                    }
                }
            }
    
            if (pNpc != nullptr) {
                setTalkTarget(pNpc);
                cpTalk* pTalkCp = getTalkComponent();
                if (pTalkCp != nullptr) {
                    f32 dispTime = static_cast<s32>(mEventMsgDispTime * sMain::getInstance()->getFps() * 0.9f);
                    pTalkCp->startFaceMot(0, dispTime, 0);
                }
            }
        }
    
        bool bInitPage = false;
        for (u32 i = 0; i < pMsgData->getDispPageNum(); i++) {
            if (pMsgData->getMessage() != nullptr) {
                MT_CTSTR npcName = "";
                if (pMsgData->isDispNpcName()) {
                    npcName = sNpcManager::getInstance()->getNpcName(pMsgData->getTalkNpcId());
                }
                if (bInitPage) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->addTelopFSM(npcName, pMsgData->getMessage(), mEventMsgDispTime);
                } else {
                    static_cast<sGUIExt*>(sGUI::getInstance())->createTelopFSM(npcName, pMsgData->getMessage(), mEventMsgDispTime);
                    static_cast<sGUIExt*>(sGUI::getInstance())->setVisibleTelop(!mIsHideMessage);
                    bInitPage = true;
                }
            }
            pMsgData->addDispPageNo();
        }
    }
    
    mIsEndEventMsg = false;
    setRno(R0_DISP_MSG);
}

void sTalkManager::moveNormalMsg() {
    if (isNormalMsgInterrupt()) {
        forceInterrupt();
    }
    if (mSendEventMsg) {
        nNetBase::cNetBase* pNetRpc = sGame::getInstance()->getNetBase();
        pNetRpc->sendNetGameEasy(nNetMsgData::nGame::NET_MSG_ID_GAME_EASY_NPC_MESSAGE, 0);
        mSendEventMsg = false;
    }
    switch (mRno0) {
    case R0_TALK_START:
        moveTalkSTart();
        break;
    case R0_TALK_NOW:
        moveTalkNow();
        break;
    case R0_TALK_END:
        moveTalkEnd();
        break;
    case R0_TALK_EXIT:
        moveTalkExit();
        break;
    }
}

void sTalkManager::moveTalkExit() {
    if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
        if (sPlayerManager::getInstance()->getMyPlayer()->mpKeyCommand != nullptr) {
            if (sPlayerManager::getInstance()->getMyPlayer()->mpKeyCommand->isActive()) {
                sPlayerManager::getInstance()->getMyPlayer()->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_SYS);
            }
        }
    }
    sQuestManagerExt* v1_4 = sQuestManagerExt::getInstance();
    s32 v1_3;
    if (mpTalkTarget == nullptr) {
        v1_3 = 0;
    } else {
        if (mpTalkTarget->mpTalk == nullptr) {
            v1_3 = 0;
        } else {
            v1_3 = mpTalkTarget->mpTalk->getNpcId();
        }
    }
    v1_4->notifyTalkEnd(static_cast<u32>(v1_3));
    static_cast<sGUIExt*>(sGUI::getInstance())->finishNpcWindow();
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteTelop();
    if (mpTalkTarget != nullptr) {
        mpTalkTarget->requestReleaseTouch(static_cast<uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), nDDOModel::TOUCH_RELEASE_FINISH);
        mpTalkTarget = nullptr;
    }
    sControlManager::getInstance()->resetClanBaseManager();
    sFlag::getInstance()->setFlag(4u, 14u, false, true, false);
    if (mpTalkState != nullptr) {
        mpTalkState->finalize();
        if (mpTalkState != nullptr) {
            delete mpTalkState;
            mpTalkState = nullptr;
        }
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteQuestInfo();
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteDeliveryItem();
    if (mpGUISingletonMenu != nullptr) {
        if (mpGUISingletonMenu == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingletonMenu = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
    if (mSelectData.mLength != 0) {
        u32 v5_0 = mSelectData.mLength;
        unsigned int i5_3 = 0;
        u32 v6_0;
        for (;;) {
            if (mSelectData.mpArray[i5_3] == nullptr) {
                v6_0 = v5_0;
            } else {
                delete mSelectData.mpArray[i5_3];
                v6_0 = mSelectData.mLength;
            }
            if ((i5_3 + 1u) < v6_0) {
                v5_0 = v6_0;
                i5_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mSelectData.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSelectData.mpArray));
    }
    mSelectData.mpArray = nullptr;
    mSelectData.mBufsiz = 0;
    mSelectData.mLength = 0;
    if (mSelectMember.mLength != 0) {
        u32 v9_0 = mSelectMember.mLength;
        unsigned int i9_3 = 0;
        u32 v10_0;
        for (;;) {
            if (mSelectMember.mpArray[i9_3] == nullptr) {
                v10_0 = v9_0;
            } else {
                delete mSelectMember.mpArray[i9_3];
                v10_0 = mSelectMember.mLength;
            }
            if ((i9_3 + 1u) < v10_0) {
                v9_0 = v10_0;
                i9_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mSelectMember.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSelectMember.mpArray));
    }
    mSelectMember.mpArray = nullptr;
    mSelectMember.mBufsiz = 0;
    mSelectMember.mLength = 0;
    mRno0 = 0;
    mSelectQuestScheduleId.mScheduleId = nQuest::INVALID_SCHEDULE_ID.mScheduleId;
    mIsChangeClanManager = false;
}

void sTalkManager::clearSelectMember() {
    if (mSelectMember.mLength != 0) {
        u32 v0_0 = mSelectMember.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mSelectMember.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mSelectMember.mpArray[i0_3];
                v1_0 = mSelectMember.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mSelectMember.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSelectMember.mpArray));
    }
    mSelectMember.mpArray = nullptr;
    mSelectMember.mBufsiz = 0;
    mSelectMember.mLength = 0;
}

void sTalkManager::requestMessageFromGroupType(u32 group_type) {
    cpTalk* pTalkCp = getTalkComponent();
    if (pTalkCp == nullptr) {
        return;
    }
    cTalkMsgData& MsgData = pTalkCp->getTalkMsgData();
    if (!MsgData.isExistGrpType(group_type, false)) {
        return;
    }
    MsgData.setDispGrpNoFromGrpType(group_type, false, true);
    static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
    static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowInfo(pTalkCp->getName(), getNpcSex(), 0, false);
    setNpcWindowText(MsgData);
}

void sTalkManager::requestMessageFromGroupSerial(u32 group_serial) {
    cpTalk* pTalkCp = getTalkComponent();
    if (pTalkCp != nullptr) {
        cTalkMsgData& MsgData = pTalkCp->getTalkMsgData();
        MsgData.setDispGrpSerialNo(group_serial);
        static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
        static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowInfo(pTalkCp->getName(), getNpcSex(), 0, false);
        setNpcWindowText(MsgData);
    }
}

void sTalkManager::stopVoice() {
    if (mVoiceStreamHandle == 0) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->releaseRequestVoice(mVoiceStreamHandle);
    mVoiceStreamHandle = 0;
}

void sTalkManager::loadCommonResource() {
    if (mpTalkSelectItemName != nullptr) {
        mpTalkSelectItemName->release();
        mpTalkSelectItemName = nullptr;
    }
    mpTalkSelectItemName = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_TALK_SELECT_NAME", 1u, false));
    if (mpFuncSelectItemName != nullptr) {
        mpFuncSelectItemName->release();
        mpFuncSelectItemName = nullptr;
    }
    mpFuncSelectItemName = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_FUNC_SELECT_NAME", 1u, false));
}

void sTalkManager::releaseCommonResource() {
    if (mpFuncSelectItemName != nullptr) {
        mpFuncSelectItemName->release();
        mpFuncSelectItemName = nullptr;
    }
    if (mpTalkSelectItemName == nullptr) {
        return;
    }
    mpTalkSelectItemName->release();
    mpTalkSelectItemName = nullptr;
}

void sTalkManager::releaseTalkState() {
    if (mpTalkState == nullptr) {
        return;
    }
    mpTalkState->finalize();
    if (mpTalkState == nullptr) {
        return;
    }
    delete mpTalkState;
    mpTalkState = nullptr;
}

bool sTalkManager::isEndTellMsg() const {
    if (mTellRno != 0) {
        if (mTellRno != 3) {
            return false;
        }
    }
    return true;
}

void sTalkManager::moveTellMsg_Init() {
    mTellMsgTimer = mEventMsgDispTime * sMain::getInstance()->mFps;
    if (mEventMsgType != 2) {
        if (mEventMsgType == 1) {
            cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestTask(mEventQstNo);
            if (pTask != nullptr) {
                sQuestManagerExt* t1 = sQuestManagerExt::getInstance();
                cTalkMsgData* t2 = t1->getQuestMessageData(pTask->getQuestId());
                if (t2 != nullptr) {
                    if (mEventUseSerial) {
                        t2->setDispGrpSerialNo(mEventMsgGrpNo);
                    } else {
                        t2->setDispGrpNo(mEventMsgGrpNo);
                    }
                    if (t2->isDispNpcName()) {
                        sNpcManager* t5 = sNpcManager::getInstance();
                        MT_CTSTR t6 = t5->getNpcName(t2->getTalkNpcId());
                        sChat* t7 = sChat::getInstance();
                        t7->addMessage(t2->getMessage(), 21, t6, true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                        t2->addDispPageNo();
                    } else {
                        sChat* t7 = sChat::getInstance();
                        t7->addMessage(t2->getMessage(), 21, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                        t2->addDispPageNo();
                    }
                    mTellMsgTimer = mEventMsgDispTime * sMain::getInstance()->mFps;
                    requestVoice(*t2);
                    mTellRno = 2;
                }
            }
        } else {
            if (mEventMsgType == 0) {
                cTalkMsgData* t4 = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getFSMEventMsgData();
                if (t4 != nullptr) {
                    if (mEventUseSerial) {
                        t4->setDispGrpSerialNo(mEventMsgGrpNo);
                    } else {
                        t4->setDispGrpNo(mEventMsgGrpNo);
                    }
                    if (t4->isDispNpcName()) {
                        sNpcManager* t5 = sNpcManager::getInstance();
                        MT_CTSTR t6 = t5->getNpcName(t4->getTalkNpcId());
                        sChat* t7 = sChat::getInstance();
                        t7->addMessage(t4->getMessage(), 21, t6, true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                        t4->addDispPageNo();
                    } else {
                        sChat* t7 = sChat::getInstance();
                        t7->addMessage(t4->getMessage(), 21, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                        t4->addDispPageNo();
                    }
                    mTellMsgTimer = mEventMsgDispTime * sMain::getInstance()->mFps;
                    requestVoice(*t4);
                    mTellRno = 2;
                }
            }
        }
    } else {
        cTalkMsgData* t3 = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getExmineMsgData();
        if (t3 != nullptr) {
            if (mEventUseSerial) {
                t3->setDispGrpSerialNo(mEventMsgGrpNo);
            } else {
                t3->setDispGrpNo(mEventMsgGrpNo);
            }
            if (t3->isDispNpcName()) {
                sNpcManager* t5 = sNpcManager::getInstance();
                MT_CTSTR t6 = t5->getNpcName(t3->getTalkNpcId());
                sChat* t7 = sChat::getInstance();
                t7->addMessage(t3->getMessage(), 21, t6, true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                t3->addDispPageNo();
            } else {
                sChat* t7 = sChat::getInstance();
                t7->addMessage(t3->getMessage(), 21, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                t3->addDispPageNo();
            }
            mTellMsgTimer = mEventMsgDispTime * sMain::getInstance()->mFps;
            requestVoice(*t3);
            mTellRno = 2;
        }
    }
}

void sTalkManager::moveTellMsg_Move() {
    mTellMsgTimer -= sMain::getInstance()->mDeltaTime;
    if (mTellMsgTimer <= 0.0f) {
        cTalkMsgData* pMsgData = nullptr;
        switch (mEventMsgType) {
        case 0:
            pMsgData = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getFSMEventMsgData();
            break;
        case 1: {
            cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestTask(mEventQstNo);
            if (pTask != nullptr) {
                pMsgData = sQuestManagerExt::getInstance()->getQuestMessageData(pTask->getQuestId());
            }
            break;
        }
        case 2:
            pMsgData = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getExmineMsgData();
            break;
        }
        if (pMsgData != nullptr) {
            if (pMsgData->getDispPageNo() >= pMsgData->getDispPageNum()) {
                mTellRno = sTalkManager::R0_FSM_TELL_END;
                mEventMsgTimer = 0.0f;
            } else {
                MT_CTSTR npcName = nullptr;
                if (pMsgData->isDispNpcName()) {
                    npcName = sNpcManager::getInstance()->getNpcName(pMsgData->getTalkNpcId());
                }
                sChat::getInstance()->addMessage(pMsgData->getMessage(), 21, npcName, true, nullptr, nullptr, 0, 0, 0u, 0u, nullptr, nullptr, nullptr, 0);
                pMsgData->addDispPageNo();
                mTellMsgTimer = mEventMsgDispTime * sMain::getInstance()->mFps;
                requestVoice(*pMsgData);
            }
        }
    }
}

void sTalkManager::moveTellMsg_End() {
    if (mTellQueue.length() != 0) {
        mEventMsgTimer += nFsm::getDeltaSec();
        if (mEventMsgTimer >= mEventMsgWaitTime) {
            cTellQueueNode* pNode = mTellQueue[0];
            mTellQueue.erase(pNode);
            mEventMsgType = pNode->getMsgType();
            mEventQstNo = pNode->getQuestId();
            mEventMsgGrpNo = pNode->getGroupSerialNo();
            mEventMsgDispTime = pNode->getDispTime();
            mEventMsgWaitTime = pNode->getWaitTime();
            mEventUseSerial = true;
            mIsHideMessage = false;
            delete pNode;
            mTellRno = 1;
            resetDispPage();
        }
    } else {
        mTellRno = 0;
    }
}

const nTalk::cSelectData* sTalkManager::getSelectData(s32 index) const {
    if (index < static_cast<int>(mSelectData.mLength)) {
        if (index > -1) {
            return static_cast<const nTalk::cSelectData*>(mSelectData.mpArray[static_cast<unsigned int>(index)]);
        }
    }
    return nullptr;
}

const nTalk::cSelectMember* sTalkManager::getSelectMember(s32 index) const {
    if (index < static_cast<int>(mSelectMember.mLength)) {
        if (index > -1) {
            return static_cast<const nTalk::cSelectMember*>(mSelectMember.mpArray[static_cast<unsigned int>(index)]);
        }
    }
    return nullptr;
}

u32 sTalkManager::getSelectMemberNum() const {
    return mSelectMember.mLength;
}

MT_CTSTR sTalkManager::getFuncName(MT_CTSTR indexName) const {
    rGUIMessage* t0 = mpFuncSelectItemName;
    return t0->getMessage(t0->getIndexFromName(indexName));
}

void sTalkManager::addSelectMember(u32 slot, CHAR_NAME name, u32 pawnId) {
    nTalk::cSelectMember* pMember = new (16u) nTalk::cSelectMember(slot, pawnId, name);
    if (pMember == nullptr) {
        return;
    }
    mSelectMember.add(pMember);
}

sTalkManager::sTalkManager() : mpTalkSelectItemName(static_cast<rGUIMessage*>(nullptr)), mpFuncSelectItemName(static_cast<rGUIMessage*>(nullptr)), mpGUISingletonMenu(static_cast<uGUIBase*>(nullptr)), mpTalkTarget(static_cast<uDDOModel*>(nullptr)), mpTalkState(static_cast<cTalkState*>(nullptr)) {
    mTellMsgTimer = 0.0f;
    mTalkType = 0;
    mDispPageIdx = -1;
    mVoiceStreamHandle = 0;
    mCheckCylinderHeight = 400.0f;
    mCheckCylinderRadius = 1400.0f;
    mEventMsgTimer = 0.0f;
    mRno0 = 0;
    mTellRno = 0;
    mEventUseSerial = false;
    mIsHideMessage = false;
    mEventMsgDispTime = 0.0f;
    mEventMsgWaitTime = 0.0f;
    mEventMsgType = 0;
    mEventMsgGrpNo = 0;
    mIsEndEventMsg = true;
    mSendEventMsg = false;
    mIsChangeClanManager = false;
    sTalkManager::mpInstance = this;
}

sTalkManager::~sTalkManager() {
    sTalkManager::mpInstance = nullptr;
    if (mpTalkState != nullptr) {
        delete mpTalkState;
        mpTalkState = nullptr;
    }
    if (mSelectData.mLength != 0) {
        u32 v0_0 = mSelectData.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mSelectData.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mSelectData.mpArray[i0_3];
                v1_0 = mSelectData.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mSelectData.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSelectData.mpArray));
    }
    mSelectData.mpArray = nullptr;
    mSelectData.mBufsiz = 0;
    mSelectData.mLength = 0;
    if (mSelectMember.mLength != 0) {
        u32 v3_0 = mSelectMember.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mSelectMember.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mSelectMember.mpArray[i3_3];
                v4_0 = mSelectMember.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mSelectMember.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSelectMember.mpArray));
    }
    mSelectMember.mpArray = nullptr;
    mSelectMember.mBufsiz = 0;
    mSelectMember.mLength = 0;
    if (mTellQueue.mLength != 0) {
        u32 v6_0 = mTellQueue.mLength;
        unsigned int i6_3 = 0;
        u32 v7_0;
        for (;;) {
            if (mTellQueue.mpArray[i6_3] == nullptr) {
                v7_0 = v6_0;
            } else {
                delete mTellQueue.mpArray[i6_3];
                v7_0 = mTellQueue.mLength;
            }
            if ((i6_3 + 1u) < v7_0) {
                v6_0 = v7_0;
                i6_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mTellQueue.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mTellQueue.mpArray));
    }
    mTellQueue.mpArray = nullptr;
    mTellQueue.mBufsiz = 0;
    mTellQueue.mLength = 0;
}

void sTalkManager::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
}

MtUI* sTalkManager::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sTalkManager::move() {
    if (mpGUISingletonMenu != nullptr) {
        if (!mpGUISingletonMenu->isEnable()) {
            mpGUISingletonMenu = nullptr;
        }
    }
    if (mpTalkTarget != nullptr) {
        if (!mpTalkTarget->isEnable()) {
            mpTalkTarget = nullptr;
        }
    }
    if (mpTalkState != nullptr) {
        mpTalkState->updateUnitPtr();
    }
    if (mTalkType == 1) {
        moveFSMEventMsg();
    } else {
        if (mTellRno != 3) {
            if (mTellRno == 2) {
                moveTellMsg_Move();
            } else {
                if (mTellRno == 1) {
                    moveTellMsg_Init();
                }
            }
        } else {
            moveTellMsg_End();
        }
        moveNormalMsg();
    }
}

void sTalkManager::finalGame() {
    mIsChangeClanManager = false;
    mTellRno = 0;
    mTalkType = 0;
    if (mTellQueue.mLength != 0) {
        u32 v0_0 = mTellQueue.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mTellQueue.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mTellQueue.mpArray[i0_3];
                v1_0 = mTellQueue.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mTellQueue.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mTellQueue.mpArray));
    }
    mTellQueue.mpArray = nullptr;
    mTellQueue.mBufsiz = 0;
    mTellQueue.mLength = 0;
}

ARC_TAGID sTalkManager::createPawnTalkArcTag(u32 type, u32 personality) {
    MtString tag_name;
    switch (type) {
    case 0:
        tag_name.format("pt_common_persona%02d", personality);
        break;
    case 1:
        tag_name.format("pt_feature%04d_persona%02d", 1001, personality);
        break;
    case 2:
        tag_name.format("pt_feature%04d_persona%02d", sGame::getInstance()->getArea(nullptr), personality);
        break;
    default:
        return 0;
    }
    if (!sArchiveManager::getInstance()->isEnableArcTag(rArchiveListArray::convTagId(tag_name))) {
        return 0;
    }
    return rArchiveListArray::convTagId(tag_name);
}

MtObject* sTalkManager::cTellQueueNode::MyDTI::newInstance() const {
    return new (16u) sTalkManager::cTellQueueNode;
}

sTalkManager::cTellQueueNode::~cTellQueueNode() {
}

void sTalkManager::cTellQueueNode::createProperty(MtPropertyList& s) {
}

const MtDTI& sTalkManager::cTellQueueNode::getDTI() const {
    return sTalkManager::cTellQueueNode::DTI;
}

const MtDTI& sTalkManager::getDTI() const {
    return sTalkManager::DTI;
}

template MtTypedArray<sTalkManager::cTellQueueNode>::~MtTypedArray();

template MtTypedArray<nTalk::cSelectMember>::~MtTypedArray();

template MtTypedArray<nTalk::cSelectData>::~MtTypedArray();

