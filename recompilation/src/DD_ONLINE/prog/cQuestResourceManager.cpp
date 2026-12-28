// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cQuestResourceManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
#include "cCycleQuestManagerBase.h"
#include "cQuestFunctionManagerBAse.h"
#include "cQuestTask.h"
#include "../../XFramework/cResource.h"
#include "cTalkMsgData.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "nQuest.h"
#include "rArchiveListArray.h"
#include "rCycleQuestInfo.h"
#include "../../XFramework/rGUIMessage.h"
#include "rJobMasterCtrl.h"
#include "rJobTutorialQuestList.h"
#include "rMsgSet.h"
#include "rPawnQuestTalk.h"
#include "rQuestSequenceList.h"
#include "rQuestTextData.h"
#include "rTutorialQuestGroup.h"
#include "sArchiveManager.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cQuestResourceManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestResourceManager::MyDTI cQuestResourceManager::DTI("cQuestResourceManager", &::cQuestFunctionManagerBase::DTI, 1744ul, 0u, 0u);

inline cQuestResourceManager::cQuestResource::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestResourceManager::cQuestResource::MyDTI cQuestResourceManager::cQuestResource::DTI("cQuestResourceManager::cQuestResource", &::MtObject::DTI, 88ul, 0u, 0u);

inline cQuestResourceManager::cQuestContentResource::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestResourceManager::cQuestContentResource::MyDTI cQuestResourceManager::cQuestContentResource::DTI("cQuestResourceManager::cQuestContentResource", &::MtObject::DTI, 40ul, 0u, 0u);

MtObject* cQuestResourceManager::MyDTI::newInstance() const {
    return new (16u) cQuestResourceManager;
}

void* cQuestResourceManager::operator new(size_t sz, u32 align) {
    return cQuestResourceManager::getAllocator()->memAlloc(sz, align, cQuestResourceManager::DTI.getID());
}

cJobMasterCtrl* cQuestResourceManager::getJobMasterCtrlData(u32 JobId) const {
    cJobMasterCtrl* v2_8;
    if (mpJobMasterCtrl == nullptr) {
        v2_8 = nullptr;
    } else {
        if (mpJobMasterCtrl->getDataNum() == 0) {
            v2_8 = nullptr;
        } else {
            for (unsigned int i0_3 = 0;;) {
                if (mpJobMasterCtrl->mpData[i0_3].mJobId != JobId) {
                    if ((i0_3 + 1u) < mpJobMasterCtrl->getDataNum()) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                } else {
                    v2_8 = &mpJobMasterCtrl->mpData[i0_3];
                    return v2_8;
                }
            }
            v2_8 = nullptr;
        }
    }
    return v2_8;
}

MT_CTSTR cQuestResourceManager::getQuestName(nQuest::QUEST_ID questId) const {
    cQuestResource* pRes = getQuestResource(questId);
    if (pRes == nullptr) {
        return "";
    }
    return pRes->getQuestName();
}

MT_CTSTR cQuestResourceManager::getRewardBoxQuestName(nQuest::QUEST_ID questId) const {
    cQuestResource* pRes = getQuestResourceRewardBox(questId);
    if (pRes == nullptr) {
        return "";
    }
    return pRes->getRewardName();
}

MT_CTSTR cQuestResourceManager::cQuestResource::getRewardName() const {
    if (!isFinishedLoading()) {
        return "";
    }
    s32 gmdIdx = getGmdIdx(nQuest::QUEST_TEXT_TYPE_REWARD_NAME);
    if (gmdIdx == -1) {
        return getQuestName();
    }
    MT_CTSTR rewardName = mpQuestText->getMessage(gmdIdx);
    if (rewardName[0] == '\0') {
        return getQuestName();
    }
    return rewardName;
}

MT_CTSTR cQuestResourceManager::getOrderMsg(nQuest::QUEST_ID questId) const {
    cQuestResource* pRes = getQuestResource(questId);
    if (pRes == nullptr) {
        return "";
    }
    return pRes->getOrderMsg();
}

MT_CTSTR cQuestResourceManager::cQuestResource::getOrderMsg() const {
    if (!isFinishedLoading()) {
        return "";
    }
    if (mpPawnQuestTalk == nullptr) {
        s32 gmdIdx = getGmdIdx(nQuest::QUEST_TEXT_TYPE_ORDER);
        if (gmdIdx != -1) {
            return mpQuestText->getMessage(gmdIdx);
        }
    } else if (mpQuestMessageData != nullptr) {
        u32 groupSerial = 0;
        rPawnQuestTalk::RESTYPE resType = rPawnQuestTalk::RESTYPE_QUEST;
        mpPawnQuestTalk->getTalkData(rPawnQuestTalk::MSGTYPE_BATTLE_ORDER_UI, sGame::getInstance()->getPartnerPawnPersonality(), groupSerial, resType);
        mpQuestMessageData->setDispGrpSerialNo(groupSerial);
        return mpQuestMessageData->getMessage();
    }
    return "";
}

MT_CTSTR cQuestResourceManager::getPurposeMsg(nQuest::QUEST_ID questId, s32 purposeNo) const {
    if (purposeNo == -1) {
        return "";
    }
    
    cQuestResource* pRes = getQuestResource(questId);
    if (pRes == nullptr) {
        return "";
    }
    return pRes->getPurposeMsg(purposeNo);
}

MT_CTSTR cQuestResourceManager::getFindInfoMsg(nQuest::QUEST_ID questId) const {
    cQuestResource* pRes = getQuestResource(questId);
    if (pRes == nullptr) {
        return "";
    }
    return pRes->getFindInfoMsg();
}

MT_CTSTR cQuestResourceManager::getFindInfoDetailMsg(nQuest::QUEST_ID questId) const {
    cQuestResource* pRes = getQuestResource(questId);
    if (pRes == nullptr) {
        return "";
    }
    return pRes->getFindInfoDetailMsg();
}

MT_CTSTR cQuestResourceManager::getSayPatternMsg(nQuest::QUEST_ID questId, s32 msgIdx) const {
    cQuestResource* pRes = getQuestResource(questId);
    if (pRes == nullptr) {
        return "";
    }
    return pRes->getSayPatternMsg(msgIdx);
}

MT_CTSTR cQuestResourceManager::getContentsDetailMsg(nQuest::QUEST_ID questId) const {
    cQuestResource* pRes = getQuestResource(questId);
    if (pRes == nullptr) {
        return "";
    }
    return pRes->getContentsDetailMsg();
}

MT_CTSTR cQuestResourceManager::getCycleContentsDetailMsg(nQuest::QUEST_ID questId) const {
    cQuestResource* pRes = getQuestResource(questId);
    if (pRes == nullptr) {
        return "";
    }
    return pRes->getCycleContentsDetailMsg();
}

cTalkMsgData* cQuestResourceManager::getMessageData(nQuest::QUEST_ID questId) const {
    cQuestResource* pRes = getQuestResource(questId);
    if (pRes == nullptr) {
        return nullptr;
    }
    return pRes->getMessageData();
}

cTalkMsgData* cQuestResourceManager::getExmineData(nQuest::QUEST_ID questId) const {
    cQuestResource* pRes = getQuestResource(questId);
    if (pRes == nullptr) {
        return nullptr;
    }
    return pRes->getExmineData();
}

rPawnQuestTalk* cQuestResourceManager::getPawnQuestTalk(nQuest::QUEST_ID questId) const {
    cQuestResource* pRes = getQuestResource(questId);
    if (pRes == nullptr) {
        return nullptr;
    }
    return pRes->getPawnQuestTalk();
}

u32 cQuestResourceManager::getQuestSequence(nQuest::QUEST_ID questId) const {
    u32 b2_0;
    if (mpQuestSequence == nullptr) {
        b2_0 = 0;
    } else {
        const u32 num = mpQuestSequence->getDataNum();
        if (num == 0) {
            b2_0 = 0;
        } else {
            for (unsigned int i0_3 = 0;;) {
                cQuestSequence* pSeq = mpQuestSequence->getData(i0_3);
                u32 t0 = pSeq->mQstId;
                if (t0 != questId.nQuest::QUEST_ID::operator unsigned int()) {
                    if ((i0_3 + 1u) < num) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                } else {
                    b2_0 = pSeq->mSeqNo;
                    return b2_0;
                }
            }
            b2_0 = 0;
        }
    }
    return b2_0;
}

MT_CTSTR cQuestResourceManager::getOrderCondition(u32 Idx) const {
    if (mpOrderCondition != nullptr) {
        if (Idx < mpOrderCondition->mMessageNum) {
            return mpOrderCondition->getMessage(Idx);
        }
    }
    return "";
}

MT_CTSTR cQuestResourceManager::getLightQuestPurpose(u32 Idx) const {
    if (mpLightQuestText != nullptr) {
        if (Idx < mpLightQuestText->mMessageNum) {
            return mpLightQuestText->getMessage(Idx);
        }
    }
    return "";
}

u32 cQuestResourceManager::getJobTutorialQuestNum() const {
    if (mpJobTutoQuestList != nullptr) {
        return mpJobTutoQuestList->getJobTutorialQuestNum();
    } else {
        return 0;
    }
}

nQuest::QUEST_ID cQuestResourceManager::getJobTutorialQuestId(u32 idx) const {
    if (mpJobTutoQuestList != nullptr) {
        return mpJobTutoQuestList->getJobTutorialQuestId(idx);
    } else {
        return nQuest::INVALID_QUEST_ID;
    }
}

const rTutorialQuestGroup::cGroup* cQuestResourceManager::getTutorialQuestGroup(u32 groupId) const {
    if (mpTutoQuestGroup != nullptr) {
        return mpTutoQuestGroup->getGroup(groupId);
    } else {
        return nullptr;
    }
}

bool cQuestResourceManager::isFinishedLoading(nQuest::QUEST_ID questId) const {
    cQuestResource* pRes = getQuestResource(questId);
    if (pRes != nullptr) {
        return pRes->isFinishedLoading();
    }
    return false;
}

bool cQuestResourceManager::isFinishedLoadingRewardBox(nQuest::QUEST_ID questId) const {
    cQuestResource* pRes = getQuestResourceRewardBox(questId);
    if (pRes != nullptr) {
        return pRes->isFinishedLoading();
    }
    return false;
}

bool cQuestResourceManager::hasRequest(nQuest::QUEST_ID questId) const {
    return getQuestResource(questId) != nullptr;
}

void cQuestResourceManager::setFlagContentRelease(u32 ContentCategory, u32 ContentSubCategory, bool isContentRelease) {
    cQuestContentResource* pRes = getQuestContentResource(ContentCategory, ContentSubCategory);
    if (pRes == nullptr) {
        return;
    }
    pRes->setIsContentRelease(isContentRelease);
    releaseContentResource();
}

void cQuestResourceManager::setFlagOpenNewspaper(bool isOpen) {
    mIsOpenNews = isOpen;
    releaseContentResource();
}

void cQuestResourceManager::requestLoadResource(nQuest::QUEST_ID questId) {
    cQuestResource* pRes = getQuestResource(questId);
    if (pRes != nullptr) {
        pRes->setTimeStamp(static_cast<sNetworkExt*>(sNetwork::getInstance())->getWorldServerTime().getTime());
        return;
    }
    while (mQuestResourceNum >= 200) {
        releaseQuestResource();
    }
    pRes = newInstanceQuestResource(questId);
    if (pRes != nullptr) {
        for (u32 i = 0; i < 200; i++) {
            if (mpQuestResource[i] == nullptr) {
                mpQuestResource[i] = pRes;
                break;
            }
        }
    }
}

void cQuestResourceManager::releaseQuestResource() {
    s32 deleteTargetIdx = -1;
    for (u32 i = 0; i < QUEST_RESOURCE_NUM; i++) {
        cQuestResource* pRes = mpQuestResource[i];
        if (pRes == nullptr) {
            continue;
        }
        if (deleteTargetIdx == -1) {
            deleteTargetIdx = i;
            continue;
        }
        cQuestResource* pDeleteTarget = mpQuestResource[deleteTargetIdx];
        if (pDeleteTarget->getPriority() < pRes->getPriority()) {
            continue;
        }
        if (pDeleteTarget->getPriority() == pRes->getPriority()) {
            if (pDeleteTarget->getTimeStamp() < pRes->getTimeStamp()) {
                continue;
            }
        }
        deleteTargetIdx = i;
    }
    if (deleteTargetIdx != -1) {
        deleteInstanceQuestResource(&mpQuestResource[deleteTargetIdx]);
    }
}

void cQuestResourceManager::requestLoadResourceRewardBox(nQuest::QUEST_ID questId) {
    if (getQuestResourceRewardBox(questId) != nullptr) {
        return;
    }
    cQuestResource* pRes = new (16u) cQuestResource();
    if (pRes == nullptr) {
        return;
    }
    pRes->init(questId);
    mRewardBoxResource.add(pRes);
}

void cQuestResourceManager::cQuestResource::init(nQuest::QUEST_ID questId) {
    mQuestId = questId;
    MtString archiveName;
    archiveName.format("q%08d", mQuestId.toU32());
    mArcTicket = sArchiveManager::getInstance()->IssueTicket();
    sArchiveManager::getInstance()->addTagEx(mArcTicket, rArchiveListArray::convTagId(archiveName));
    sArchiveManager::getInstance()->attestationTicket(mArcTicket);
}

void cQuestResourceManager::initContentCategory(u32 ContentCategory, u32 ContentSubCategory) {
    cQuestContentResource* pRes = getQuestContentResource(ContentCategory, ContentSubCategory);
    if (pRes == nullptr) {
        pRes = new (16) cQuestContentResource;
        if (pRes != nullptr) {
            mContentResource.add(pRes);
            pRes->initContentCategory(ContentCategory, ContentSubCategory);
        }
    } else {
        pRes->setIsContentRelease(false);
    }
}

void cQuestResourceManager::cQuestContentResource::initContentCategory(u32 ContentCategory, u32 ContentSubCategory) {
    mContentCategory = ContentCategory;
    mContentSubCategory = ContentSubCategory;
    mIsContentRelease = false;
    MtString archiveName;
    archiveName.format("qci_%02d_%04d", ContentCategory, ContentSubCategory);
    mArcTicket = sArchiveManager::getInstance()->IssueTicket();
    sArchiveManager::getInstance()->addTagEx(mArcTicket, rArchiveListArray::convTagId(archiveName));
    sArchiveManager::getInstance()->attestationTicket(mArcTicket);
}

void cQuestResourceManager::move() {
    for (u32 i = 0; i < QUEST_RESOURCE_NUM; i++) {
        if (mpQuestResource[i] != nullptr) {
            mpQuestResource[i]->move();
        }
    }
    const u32 rewardQuestNum = mRewardBoxResource.length();
    for (u32 i = 0; i < rewardQuestNum; i++) {
        cQuestResource* pRes = mRewardBoxResource[i];
        if (pRes != nullptr) {
            pRes->move();
        }
    }
    const u32 contentQuestNum = mContentResource.length();
    for (u32 i = 0; i < contentQuestNum; i++) {
        cQuestContentResource* pRes = mContentResource[i];
        if (pRes != nullptr) {
            pRes->move();
        }
    }
}

void cQuestResourceManager::release() {
    for (u32 i = 0; i < QUEST_RESOURCE_NUM; i++) {
        deleteInstanceQuestResource(&mpQuestResource[i]);
    }
    if (mpQuestSequence != nullptr) {
        mpQuestSequence->release();
        mpQuestSequence = nullptr;
    }
    if (mpJobTutoQuestList != nullptr) {
        mpJobTutoQuestList->release();
        mpJobTutoQuestList = nullptr;
    }
    if (mpOrderCondition != nullptr) {
        mpOrderCondition->release();
        mpOrderCondition = nullptr;
    }
    if (mpLightQuestText != nullptr) {
        mpLightQuestText->release();
        mpLightQuestText = nullptr;
    }
    if (mpJobMasterCtrl != nullptr) {
        mpJobMasterCtrl->release();
        mpJobMasterCtrl = nullptr;
    }
    if (mpCycleQuestInfo != nullptr) {
        mpCycleQuestInfo->release();
        mpCycleQuestInfo = nullptr;
    }
    if (mpTutoQuestGroup != nullptr) {
        mpTutoQuestGroup->release();
        mpTutoQuestGroup = nullptr;
    }
}

void cQuestResourceManager::releaseRewardBox() {
    if (mRewardBoxResource.mLength != 0) {
        u32 v0_0 = mRewardBoxResource.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mRewardBoxResource.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mRewardBoxResource.mpArray[i0_3];
                v1_0 = mRewardBoxResource.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mRewardBoxResource.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mRewardBoxResource.mpArray));
    }
    mRewardBoxResource.mpArray = nullptr;
    mRewardBoxResource.mBufsiz = 0;
    mRewardBoxResource.mLength = 0;
}

void cQuestResourceManager::initGame() {
    if (mpQuestSequence != nullptr) {
        mpQuestSequence->release();
        mpQuestSequence = nullptr;
    }
    cResource* t0 = sArchiveManager::getInstance()->createRes("game_common", "RES_ID_QST_SEQ", 1u, false);
    if (t0 != nullptr) {
        mpQuestSequence = static_cast<rQuestSequenceList*>(t0);
        t0->addRef();
        t0->release();
    }
    if (mpJobTutoQuestList != nullptr) {
        mpJobTutoQuestList->release();
        mpJobTutoQuestList = nullptr;
    }
    cResource* t1 = sArchiveManager::getInstance()->createRes("game_common", "RES_ID_JOB_TUTORIAL_QUEST_LIST", 1u, false);
    if (t1 != nullptr) {
        mpJobTutoQuestList = static_cast<rJobTutorialQuestList*>(t1);
        t1->addRef();
        t1->release();
    }
    if (mpOrderCondition != nullptr) {
        mpOrderCondition->release();
        mpOrderCondition = nullptr;
    }
    cResource* t2 = sArchiveManager::getInstance()->createRes("game_common", "RES_ID_ORDER_CONDITION_TEXT", 1u, false);
    if (t2 != nullptr) {
        mpOrderCondition = static_cast<rGUIMessage*>(t2);
        t2->addRef();
        t2->release();
    }
    if (mpLightQuestText != nullptr) {
        mpLightQuestText->release();
        mpLightQuestText = nullptr;
    }
    cResource* t3 = sArchiveManager::getInstance()->createRes("game_common", "RES_ID_LIGHT_QUEST_TEXT", 1u, false);
    if (t3 != nullptr) {
        mpLightQuestText = static_cast<rGUIMessage*>(t3);
        t3->addRef();
        t3->release();
    }
    if (mpJobMasterCtrl != nullptr) {
        mpJobMasterCtrl->release();
        mpJobMasterCtrl = nullptr;
    }
    cResource* t4 = sArchiveManager::getInstance()->createRes("game_common", "RES_ID_JOBMASTER_CTRL", 1u, false);
    if (t4 != nullptr) {
        mpJobMasterCtrl = static_cast<rJobMasterCtrl*>(t4);
        t4->addRef();
        t4->release();
    }
    if (mpCycleQuestInfo != nullptr) {
        mpCycleQuestInfo->release();
        mpCycleQuestInfo = nullptr;
    }
    cResource* t5 = sArchiveManager::getInstance()->createRes("game_common", "RES_ID_CYCLE_QUEST_INFO", 1u, false);
    if (t5 != nullptr) {
        mpCycleQuestInfo = static_cast<rCycleQuestInfo*>(t5);
        t5->addRef();
        t5->release();
    }
    if (mpTutoQuestGroup != nullptr) {
        mpTutoQuestGroup->release();
        mpTutoQuestGroup = nullptr;
    }
    cResource* t6 = sArchiveManager::getInstance()->createRes("game_common", "RES_ID_TUTO_QUEST_GROUP", 1u, false);
    if (t6 != nullptr) {
        mpTutoQuestGroup = static_cast<rTutorialQuestGroup*>(t6);
        t6->addRef();
        t6->release();
        return;
    }
}

u32 cQuestResourceManager::cQuestResource::getPriority() const {
    // workaround
    extern const nQuest::QUEST_TYPE cycleContentTypeTbl[2] __asm__("_ZN6nQuest19cycleContentTypeTblE");
    u32 prio = 0;
    const bool isMainQuest = sQuestManagerExt::getInstance()->getQuestType(getQuestId()) == nQuest::QUEST_TYPE_MAIN;
    const bool isWorldSettingQuest = sQuestManagerExt::getInstance()->getQuestType(getQuestId()) == nQuest::QUEST_TYPE_WORLD_SETTING;
    if (isMainQuest || isWorldSettingQuest) {
        prio = 1;
    }
    for (u32 i = 0; i < 2; i++) {
        cCycleQuestManagerBase* pMgr = static_cast<cCycleQuestManagerBase*>(sQuestManagerExt::getInstance()->getQuestManager(cycleContentTypeTbl[i]));
        if (pMgr != nullptr && pMgr->getCycleContentsPeriodFromQuestId(getQuestId()) != nQuest::CYCLE_CONTENTS_PERIOD_NONE) {
            prio = 3;
        }
    }
    const cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestTask(getQuestId());
    if (pTask != nullptr) {
        prio++;
        if (pTask->isOrder() || pTask->isMyOrder()) {
            prio++;
        }
    }
    return prio;
}

MT_CTSTR cQuestResourceManager::getCycleContentsName(u32 ContentType, u32 ContentSubType) {
    if (mpCycleQuestInfo != nullptr) {
        u32 v0_2 = mpCycleQuestInfo->mCycleQuestInfo.mLength;
        if (v0_2 != 0) {
            MtObject* * v0_3 = mpCycleQuestInfo->mCycleQuestInfo.getBuffer();
            unsigned int i0_0 = 0;
            unsigned int i3_0;
            for (;;) {
                rCycleQuestInfo::cCycleQuestInfo* pInfo = static_cast<rCycleQuestInfo::cCycleQuestInfo*>(v0_3[static_cast<int>(i0_0)]);
                if (pInfo->mCycleNo == ContentType) {
                    if (pInfo->mCycleSubNo == ContentSubType) {
                        if (pInfo != nullptr) {
                            u32 v2_3 = mContentResource.mLength;
                            if (v2_3 == 0) {
                                break;
                            } else {
                                u32 v3_3 = pInfo->mContentNameIdx;
                                MtObject* * v3_2 = mContentResource.mpArray;
                                i3_0 = 0;
                                for (;;) {
                                    if (v3_2[i3_0] != nullptr) {
                                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_2[i3_0]) + 24)) == ContentType) {
                                            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_2[i3_0]) + 28)) == ContentSubType) {
                                                rGUIMessage* v4_2 = static_cast<cQuestResourceManager::cQuestContentResource*>(v3_2[i3_0])->getContentTextRes();
                                                if (v4_2 == nullptr) {
                                                    goto loop_1ba8f0_end;
                                                } else {
                                                    if (v3_3 < v4_2->mMessageNum) {
                                                        return v4_2->getMessage(v3_3);
                                                    } else {
                                                        break;
                                                    }
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                    if ((i3_0 + 1u) < v2_3) {
                                        i3_0 = i3_0 + 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                        break;
                    }
                }
                if ((i0_0 + 1u) < v0_2) {
                    i0_0 += 1u;
                } else {
                    break;
                }
            }
            loop_1ba8f0_end:;
        }
    }
    return "";
}

MT_CTSTR cQuestResourceManager::getCycleContentsInfo(u32 ContentType, u32 ContentSubType) {
    if (mpCycleQuestInfo != nullptr) {
        u32 v0_2 = mpCycleQuestInfo->mCycleQuestInfo.mLength;
        if (v0_2 != 0) {
            MtObject* * v0_3 = mpCycleQuestInfo->mCycleQuestInfo.getBuffer();
            unsigned int i0_0 = 0;
            unsigned int i3_0;
            for (;;) {
                rCycleQuestInfo::cCycleQuestInfo* pInfo = static_cast<rCycleQuestInfo::cCycleQuestInfo*>(v0_3[static_cast<int>(i0_0)]);
                if (pInfo->mCycleNo == ContentType) {
                    if (pInfo->mCycleSubNo == ContentSubType) {
                        if (pInfo != nullptr) {
                            u32 v2_3 = mContentResource.mLength;
                            if (v2_3 == 0) {
                                break;
                            } else {
                                u32 v3_3 = pInfo->mContentInfoIdx;
                                MtObject* * v3_2 = mContentResource.mpArray;
                                i3_0 = 0;
                                for (;;) {
                                    if (v3_2[i3_0] != nullptr) {
                                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_2[i3_0]) + 24)) == ContentType) {
                                            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_2[i3_0]) + 28)) == ContentSubType) {
                                                rGUIMessage* v4_2 = static_cast<cQuestResourceManager::cQuestContentResource*>(v3_2[i3_0])->getContentTextRes();
                                                if (v4_2 == nullptr) {
                                                    goto loop_1ba9a0_end;
                                                } else {
                                                    if (v3_3 < v4_2->mMessageNum) {
                                                        return v4_2->getMessage(v3_3);
                                                    } else {
                                                        break;
                                                    }
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                    if ((i3_0 + 1u) < v2_3) {
                                        i3_0 = i3_0 + 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                        break;
                    }
                }
                if ((i0_0 + 1u) < v0_2) {
                    i0_0 += 1u;
                } else {
                    break;
                }
            }
            loop_1ba9a0_end:;
        }
    }
    return "";
}

MT_CTSTR cQuestResourceManager::getCycleContentsOrderPlace(u32 ContentType, u32 ContentSubType) {
    if (mpCycleQuestInfo != nullptr) {
        u32 v0_2 = mpCycleQuestInfo->mCycleQuestInfo.mLength;
        if (v0_2 != 0) {
            MtObject* * v0_3 = mpCycleQuestInfo->mCycleQuestInfo.getBuffer();
            unsigned int i0_0 = 0;
            unsigned int i3_0;
            for (;;) {
                rCycleQuestInfo::cCycleQuestInfo* pInfo = static_cast<rCycleQuestInfo::cCycleQuestInfo*>(v0_3[static_cast<int>(i0_0)]);
                if (pInfo->mCycleNo == ContentType) {
                    if (pInfo->mCycleSubNo == ContentSubType) {
                        if (pInfo != nullptr) {
                            u32 v2_3 = mContentResource.mLength;
                            if (v2_3 == 0) {
                                break;
                            } else {
                                u32 v3_3 = pInfo->mGatherInfoIdx;
                                MtObject* * v3_2 = mContentResource.mpArray;
                                i3_0 = 0;
                                for (;;) {
                                    if (v3_2[i3_0] != nullptr) {
                                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_2[i3_0]) + 24)) == ContentType) {
                                            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_2[i3_0]) + 28)) == ContentSubType) {
                                                rGUIMessage* v4_2 = static_cast<cQuestResourceManager::cQuestContentResource*>(v3_2[i3_0])->getContentTextRes();
                                                if (v4_2 == nullptr) {
                                                    goto loop_1baa50_end;
                                                } else {
                                                    if (v3_3 < v4_2->mMessageNum) {
                                                        return v4_2->getMessage(v3_3);
                                                    } else {
                                                        break;
                                                    }
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                    if ((i3_0 + 1u) < v2_3) {
                                        i3_0 = i3_0 + 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                        break;
                    }
                }
                if ((i0_0 + 1u) < v0_2) {
                    i0_0 += 1u;
                } else {
                    break;
                }
            }
            loop_1baa50_end:;
        }
    }
    return "";
}

u32 cQuestResourceManager::getCycleContentsGatherStageNo(u32 ContentType, u32 ContentSubType) {
    unsigned int v3_0;
    if (mpCycleQuestInfo == nullptr) {
        v3_0 = 0;
    } else {
        u32 v0_2 = mpCycleQuestInfo->mCycleQuestInfo.mLength;
        if (v0_2 == 0) {
            v3_0 = 0;
        } else {
            MtObject* * v0_3 = mpCycleQuestInfo->mCycleQuestInfo.getBuffer();
            for (unsigned int i0_0 = 0;;) {
                rCycleQuestInfo::cCycleQuestInfo* pInfo = static_cast<rCycleQuestInfo::cCycleQuestInfo*>(v0_3[static_cast<int>(i0_0)]);
                if (pInfo->mCycleNo == ContentType) {
                    if (pInfo->mCycleSubNo == ContentSubType) {
                        if (pInfo == nullptr) {
                            v3_0 = 0;
                        } else {
                            v3_0 = pInfo->mGatherStageNo;
                        }
                        return v3_0;
                    }
                }
                if ((i0_0 + 1u) < v0_2) {
                    i0_0 += 1u;
                } else {
                    break;
                }
            }
            v3_0 = 0;
        }
    }
    return v3_0;
}

u32 cQuestResourceManager::getCycleContentsGatherStartPos(u32 ContentType, u32 ContentSubType) {
    unsigned int v3_0;
    if (mpCycleQuestInfo == nullptr) {
        v3_0 = 0;
    } else {
        u32 v0_2 = mpCycleQuestInfo->mCycleQuestInfo.mLength;
        if (v0_2 == 0) {
            v3_0 = 0;
        } else {
            MtObject* * v0_3 = mpCycleQuestInfo->mCycleQuestInfo.getBuffer();
            for (unsigned int i0_0 = 0;;) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3[static_cast<int>(i0_0)]) + 8)) == ContentType) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3[static_cast<int>(i0_0)]) + 12)) == ContentSubType) {
                        if (v0_3[static_cast<int>(i0_0)] == nullptr) {
                            v3_0 = 0;
                        } else {
                            v3_0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3[static_cast<int>(i0_0)]) + 72);
                        }
                        return v3_0;
                    }
                }
                if ((i0_0 + 1u) < v0_2) {
                    i0_0 += 1u;
                } else {
                    break;
                }
            }
            v3_0 = 0;
        }
    }
    return v3_0;
}

u32 cQuestResourceManager::getCycleContentsGatherNpcId(u32 ContentType, u32 ContentSubType) {
    unsigned int v3_0;
    if (mpCycleQuestInfo == nullptr) {
        v3_0 = 0;
    } else {
        u32 v0_2 = mpCycleQuestInfo->mCycleQuestInfo.mLength;
        if (v0_2 == 0) {
            v3_0 = 0;
        } else {
            MtObject* * v0_3 = mpCycleQuestInfo->mCycleQuestInfo.getBuffer();
            for (unsigned int i0_0 = 0;;) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3[static_cast<int>(i0_0)]) + 8)) == ContentType) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3[static_cast<int>(i0_0)]) + 12)) == ContentSubType) {
                        if (v0_3[static_cast<int>(i0_0)] == nullptr) {
                            v3_0 = 0;
                        } else {
                            v3_0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3[static_cast<int>(i0_0)]) + 64);
                        }
                        return v3_0;
                    }
                }
                if ((i0_0 + 1u) < v0_2) {
                    i0_0 += 1u;
                } else {
                    break;
                }
            }
            v3_0 = 0;
        }
    }
    return v3_0;
}

u32 cQuestResourceManager::getCycleContentsCategory(u32 NpcId) {
    unsigned int v2_0;
    if (mpCycleQuestInfo == nullptr) {
        v2_0 = 0;
    } else {
        u32 v0_0 = mpCycleQuestInfo->mCycleQuestInfo.mLength;
        if (v0_0 == 0) {
            v2_0 = 0;
        } else {
            MtObject* * v0_1 = mpCycleQuestInfo->mCycleQuestInfo.getBuffer();
            for (unsigned int i0_2 = 0;;) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 64)) != NpcId) {
                    if ((i0_2 + 1u) < v0_0) {
                        i0_2 += 1u;
                    } else {
                        break;
                    }
                } else {
                    v2_0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 8);
                    return v2_0;
                }
            }
            v2_0 = 0;
        }
    }
    return v2_0;
}

u32 cQuestResourceManager::getCycleContentsSubCategory(u32 NpcId) {
    unsigned int v2_0;
    if (mpCycleQuestInfo == nullptr) {
        v2_0 = 0;
    } else {
        u32 v0_0 = mpCycleQuestInfo->mCycleQuestInfo.mLength;
        if (v0_0 == 0) {
            v2_0 = 0;
        } else {
            MtObject* * v0_1 = mpCycleQuestInfo->mCycleQuestInfo.getBuffer();
            for (unsigned int i0_2 = 0;;) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 64)) != NpcId) {
                    if ((i0_2 + 1u) < v0_0) {
                        i0_2 += 1u;
                    } else {
                        break;
                    }
                } else {
                    v2_0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 12);
                    return v2_0;
                }
            }
            v2_0 = 0;
        }
    }
    return v2_0;
}

u32 cQuestResourceManager::getCycleContentsSubCategoryNum(u32 NpcId) {
    u32 num = 0;
    if (mpCycleQuestInfo == nullptr) {
        return num;
    }
    for (u32 i = 0; i < mpCycleQuestInfo->mCycleQuestInfo.length(); i++) {
        if (mpCycleQuestInfo->mCycleQuestInfo[i]->mGatherNpcId == NpcId) {
            num++;
        }
    }
    return num;
}

u32 cQuestResourceManager::getCycleContentsSubCategory(u32 NpcId, u32 Id) {
    if (mpCycleQuestInfo != nullptr) {
        u32 v0_2 = mpCycleQuestInfo->mCycleQuestInfo.mLength;
        if (v0_2 != 0) {
            MtObject* * v0_3 = mpCycleQuestInfo->mCycleQuestInfo.getBuffer();
            unsigned int i0_0 = 0;
            unsigned int i0_1 = 0;
            unsigned int v1_1;
            for (;;) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3[static_cast<int>(i0_0)]) + 64)) == NpcId) {
                    if (Id == i0_1) {
                        return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3[static_cast<int>(i0_0)]) + 12);
                    } else {
                        v1_1 = i0_1 + 1u;
                    }
                } else {
                    v1_1 = i0_1;
                }
                if ((i0_0 + 1u) < v0_2) {
                    i0_0 += 1u;
                    i0_1 = v1_1;
                } else {
                    break;
                }
            }
        }
    }
    return 0;
}

cQuestResourceManager::cQuestResourceManager() : mpQuestSequence(nullptr), mpJobTutoQuestList(nullptr), mpOrderCondition(nullptr), mpLightQuestText(nullptr), mpJobMasterCtrl(nullptr), mpCycleQuestInfo(nullptr), mpTutoQuestGroup(nullptr), mQuestResourceNum(0) {
    mIsOpenNews = false;
    mpQuestResource[0] = nullptr;
    mpQuestResource[1] = nullptr;
    mpQuestResource[2] = nullptr;
    mpQuestResource[3] = nullptr;
    mpQuestResource[4] = nullptr;
    mpQuestResource[5] = nullptr;
    mpQuestResource[6] = nullptr;
    mpQuestResource[7] = nullptr;
    mpQuestResource[8] = nullptr;
    mpQuestResource[9] = nullptr;
    mpQuestResource[10] = nullptr;
    mpQuestResource[11] = nullptr;
    mpQuestResource[12] = nullptr;
    mpQuestResource[13] = nullptr;
    mpQuestResource[14] = nullptr;
    mpQuestResource[15] = nullptr;
    mpQuestResource[16] = nullptr;
    mpQuestResource[17] = nullptr;
    mpQuestResource[18] = nullptr;
    mpQuestResource[19] = nullptr;
    mpQuestResource[20] = nullptr;
    mpQuestResource[21] = nullptr;
    mpQuestResource[22] = nullptr;
    mpQuestResource[23] = nullptr;
    mpQuestResource[24] = nullptr;
    mpQuestResource[25] = nullptr;
    mpQuestResource[26] = nullptr;
    mpQuestResource[27] = nullptr;
    mpQuestResource[28] = nullptr;
    mpQuestResource[29] = nullptr;
    mpQuestResource[30] = nullptr;
    mpQuestResource[31] = nullptr;
    mpQuestResource[32] = nullptr;
    mpQuestResource[33] = nullptr;
    mpQuestResource[34] = nullptr;
    mpQuestResource[35] = nullptr;
    mpQuestResource[36] = nullptr;
    mpQuestResource[37] = nullptr;
    mpQuestResource[38] = nullptr;
    mpQuestResource[39] = nullptr;
    mpQuestResource[40] = nullptr;
    mpQuestResource[41] = nullptr;
    mpQuestResource[42] = nullptr;
    mpQuestResource[43] = nullptr;
    mpQuestResource[44] = nullptr;
    mpQuestResource[45] = nullptr;
    mpQuestResource[46] = nullptr;
    mpQuestResource[47] = nullptr;
    mpQuestResource[48] = nullptr;
    mpQuestResource[49] = nullptr;
    mpQuestResource[50] = nullptr;
    mpQuestResource[51] = nullptr;
    mpQuestResource[52] = nullptr;
    mpQuestResource[53] = nullptr;
    mpQuestResource[54] = nullptr;
    mpQuestResource[55] = nullptr;
    mpQuestResource[56] = nullptr;
    mpQuestResource[57] = nullptr;
    mpQuestResource[58] = nullptr;
    mpQuestResource[59] = nullptr;
    mpQuestResource[60] = nullptr;
    mpQuestResource[61] = nullptr;
    mpQuestResource[62] = nullptr;
    mpQuestResource[63] = nullptr;
    mpQuestResource[64] = nullptr;
    mpQuestResource[65] = nullptr;
    mpQuestResource[66] = nullptr;
    mpQuestResource[67] = nullptr;
    mpQuestResource[68] = nullptr;
    mpQuestResource[69] = nullptr;
    mpQuestResource[70] = nullptr;
    mpQuestResource[71] = nullptr;
    mpQuestResource[72] = nullptr;
    mpQuestResource[73] = nullptr;
    mpQuestResource[74] = nullptr;
    mpQuestResource[75] = nullptr;
    mpQuestResource[76] = nullptr;
    mpQuestResource[77] = nullptr;
    mpQuestResource[78] = nullptr;
    mpQuestResource[79] = nullptr;
    mpQuestResource[80] = nullptr;
    mpQuestResource[81] = nullptr;
    mpQuestResource[82] = nullptr;
    mpQuestResource[83] = nullptr;
    mpQuestResource[84] = nullptr;
    mpQuestResource[85] = nullptr;
    mpQuestResource[86] = nullptr;
    mpQuestResource[87] = nullptr;
    mpQuestResource[88] = nullptr;
    mpQuestResource[89] = nullptr;
    mpQuestResource[90] = nullptr;
    mpQuestResource[91] = nullptr;
    mpQuestResource[92] = nullptr;
    mpQuestResource[93] = nullptr;
    mpQuestResource[94] = nullptr;
    mpQuestResource[95] = nullptr;
    mpQuestResource[96] = nullptr;
    mpQuestResource[97] = nullptr;
    mpQuestResource[98] = nullptr;
    mpQuestResource[99] = nullptr;
    mpQuestResource[100] = nullptr;
    mpQuestResource[101] = nullptr;
    mpQuestResource[102] = nullptr;
    mpQuestResource[103] = nullptr;
    mpQuestResource[104] = nullptr;
    mpQuestResource[105] = nullptr;
    mpQuestResource[106] = nullptr;
    mpQuestResource[107] = nullptr;
    mpQuestResource[108] = nullptr;
    mpQuestResource[109] = nullptr;
    mpQuestResource[110] = nullptr;
    mpQuestResource[111] = nullptr;
    mpQuestResource[112] = nullptr;
    mpQuestResource[113] = nullptr;
    mpQuestResource[114] = nullptr;
    mpQuestResource[115] = nullptr;
    mpQuestResource[116] = nullptr;
    mpQuestResource[117] = nullptr;
    mpQuestResource[118] = nullptr;
    mpQuestResource[119] = nullptr;
    mpQuestResource[120] = nullptr;
    mpQuestResource[121] = nullptr;
    mpQuestResource[122] = nullptr;
    mpQuestResource[123] = nullptr;
    mpQuestResource[124] = nullptr;
    mpQuestResource[125] = nullptr;
    mpQuestResource[126] = nullptr;
    mpQuestResource[127] = nullptr;
    mpQuestResource[128] = nullptr;
    mpQuestResource[129] = nullptr;
    mpQuestResource[130] = nullptr;
    mpQuestResource[131] = nullptr;
    mpQuestResource[132] = nullptr;
    mpQuestResource[133] = nullptr;
    mpQuestResource[134] = nullptr;
    mpQuestResource[135] = nullptr;
    mpQuestResource[136] = nullptr;
    mpQuestResource[137] = nullptr;
    mpQuestResource[138] = nullptr;
    mpQuestResource[139] = nullptr;
    mpQuestResource[140] = nullptr;
    mpQuestResource[141] = nullptr;
    mpQuestResource[142] = nullptr;
    mpQuestResource[143] = nullptr;
    mpQuestResource[144] = nullptr;
    mpQuestResource[145] = nullptr;
    mpQuestResource[146] = nullptr;
    mpQuestResource[147] = nullptr;
    mpQuestResource[148] = nullptr;
    mpQuestResource[149] = nullptr;
    mpQuestResource[150] = nullptr;
    mpQuestResource[151] = nullptr;
    mpQuestResource[152] = nullptr;
    mpQuestResource[153] = nullptr;
    mpQuestResource[154] = nullptr;
    mpQuestResource[155] = nullptr;
    mpQuestResource[156] = nullptr;
    mpQuestResource[157] = nullptr;
    mpQuestResource[158] = nullptr;
    mpQuestResource[159] = nullptr;
    mpQuestResource[160] = nullptr;
    mpQuestResource[161] = nullptr;
    mpQuestResource[162] = nullptr;
    mpQuestResource[163] = nullptr;
    mpQuestResource[164] = nullptr;
    mpQuestResource[165] = nullptr;
    mpQuestResource[166] = nullptr;
    mpQuestResource[167] = nullptr;
    mpQuestResource[168] = nullptr;
    mpQuestResource[169] = nullptr;
    mpQuestResource[170] = nullptr;
    mpQuestResource[171] = nullptr;
    mpQuestResource[172] = nullptr;
    mpQuestResource[173] = nullptr;
    mpQuestResource[174] = nullptr;
    mpQuestResource[175] = nullptr;
    mpQuestResource[176] = nullptr;
    mpQuestResource[177] = nullptr;
    mpQuestResource[178] = nullptr;
    mpQuestResource[179] = nullptr;
    mpQuestResource[180] = nullptr;
    mpQuestResource[181] = nullptr;
    mpQuestResource[182] = nullptr;
    mpQuestResource[183] = nullptr;
    mpQuestResource[184] = nullptr;
    mpQuestResource[185] = nullptr;
    mpQuestResource[186] = nullptr;
    mpQuestResource[187] = nullptr;
    mpQuestResource[188] = nullptr;
    mpQuestResource[189] = nullptr;
    mpQuestResource[190] = nullptr;
    mpQuestResource[191] = nullptr;
    mpQuestResource[192] = nullptr;
    mpQuestResource[193] = nullptr;
    mpQuestResource[194] = nullptr;
    mpQuestResource[195] = nullptr;
    mpQuestResource[196] = nullptr;
    mpQuestResource[197] = nullptr;
    mpQuestResource[198] = nullptr;
    mpQuestResource[199] = nullptr;
}

cQuestResourceManager::~cQuestResourceManager() {
    if (mpCycleQuestInfo != nullptr) {
        mpCycleQuestInfo->release();
        mpCycleQuestInfo = nullptr;
    }
    if (mpJobMasterCtrl != nullptr) {
        mpJobMasterCtrl->release();
        mpJobMasterCtrl = nullptr;
    }
    if (mpLightQuestText != nullptr) {
        mpLightQuestText->release();
        mpLightQuestText = nullptr;
    }
    if (mpOrderCondition != nullptr) {
        mpOrderCondition->release();
        mpOrderCondition = nullptr;
    }
    if (mpQuestSequence != nullptr) {
        mpQuestSequence->release();
        mpQuestSequence = nullptr;
    }
    if (mpJobTutoQuestList != nullptr) {
        mpJobTutoQuestList->release();
        mpJobTutoQuestList = nullptr;
    }
    if (mpTutoQuestGroup != nullptr) {
        mpTutoQuestGroup->release();
        mpTutoQuestGroup = nullptr;
    }
    for (u32 i = 0; i < QUEST_RESOURCE_NUM; i++) {
        deleteInstanceQuestResource(&mpQuestResource[i]);
    }
    mRewardBoxResource.deleteAll(true);
    mContentResource.deleteAll(true);
}

void cQuestResourceManager::createProperty(MtPropertyList& s) {
}

MtObject* cQuestResourceManager::cQuestResource::MyDTI::newInstance() const {
    return new (16u) cQuestResourceManager::cQuestResource;
}

void cQuestResourceManager::cQuestResource::loadResource() {
    MtString archiveName;
    archiveName.format("q%08d", mQuestId.toU32());
    MtString resourceName;
    resourceName.format("RES_ID_INFO_TEXT_00");
    if (mpQuestText != nullptr) {
        mpQuestText->release();
        mpQuestText = nullptr;
    }
    mpQuestText = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(archiveName.ptr(), resourceName.ptr(), 128, false));
    resourceName.format("RES_ID_INFO_DETAIL_00");
    if (mpQuestTextDetail != nullptr) {
        mpQuestTextDetail->release();
        mpQuestTextDetail = nullptr;
    }
    mpQuestTextDetail = static_cast<rQuestTextData*>(sArchiveManager::getInstance()->createRes(archiveName.ptr(), resourceName.ptr(), 128, false));
    resourceName.format("RES_ID_PAWN_QUEST_TALK");
    if (mpPawnQuestTalk != nullptr) {
        mpPawnQuestTalk->release();
        mpPawnQuestTalk = nullptr;
    }
    mpPawnQuestTalk = static_cast<rPawnQuestTalk*>(sArchiveManager::getInstance()->createRes(archiveName.ptr(), resourceName.ptr(), 128, false));
    loadMessageData();
    loadExmineData();
}

void cQuestResourceManager::cQuestResource::loadMessageData() {
    mpQuestMessageData = new (16u) cTalkMsgData;
    if (mpQuestMessageData == nullptr) {
        return;
    }
    MtString archiveName;
    archiveName.format("q%08d", mQuestId.toU32());
    rGUIMessage* pGMD = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(archiveName.ptr(), "RES_ID_GMD", 128, false));
    mpQuestMessageData->setMsgData(pGMD);
    if (pGMD != nullptr) {
        pGMD->release();
    }
    rMsgSet* pMsgSet = static_cast<rMsgSet*>(sArchiveManager::getInstance()->createRes(archiveName.ptr(), "RES_ID_MSS", 128, false));
    mpQuestMessageData->setMsgSetData(pMsgSet);
    if (pMsgSet != nullptr) {
        pMsgSet->release();
    }
    mpQuestMessageData->setVoiceReqTblFromQuest(mQuestId);
}

void cQuestResourceManager::cQuestResource::loadExmineData() {
    mpQuestExmineData = new (16u) cTalkMsgData;
    if (mpQuestExmineData == nullptr) {
        return;
    }
    MtString archiveName;
    archiveName.format("q%08d", mQuestId.toU32());
    rGUIMessage* pGMD = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(archiveName.ptr(), "RES_ID_EXAMINE_GMD", 128, false));
    mpQuestExmineData->setMsgData(pGMD);
    if (pGMD != nullptr) {
        pGMD->release();
    }
    rMsgSet* pMsgSet = static_cast<rMsgSet*>(sArchiveManager::getInstance()->createRes(archiveName.ptr(), "RES_ID_EXAMINE_MSS", 128, false));
    mpQuestExmineData->setMsgSetData(pMsgSet);
    if (pMsgSet != nullptr) {
        pMsgSet->release();
    }
}

cQuestResourceManager::cQuestResource::~cQuestResource() {
    if (mpQuestText != nullptr) {
        mpQuestText->release();
        mpQuestText = nullptr;
    }
    if (mpQuestTextDetail != nullptr) {
        mpQuestTextDetail->release();
        mpQuestTextDetail = nullptr;
    }
    if (mpPawnQuestTalk != nullptr) {
        mpPawnQuestTalk->release();
        mpPawnQuestTalk = nullptr;
    }
    if (mpQuestMessageData != nullptr) {
        delete mpQuestMessageData;
        mpQuestMessageData = nullptr;
    }
    if (mpQuestExmineData != nullptr) {
        delete mpQuestExmineData;
        mpQuestExmineData = nullptr;
        cArcLoaderBase* const t4 = sArchiveManager::INVALID_TICKET;
        if (mArcTicket != t4) {
            sArchiveManager::getInstance()->returnTicket(mArcTicket);
            mArcTicket = t4;
        }
    } else {
        cArcLoaderBase* const t4 = sArchiveManager::INVALID_TICKET;
        if (mArcTicket != t4) {
            sArchiveManager::getInstance()->returnTicket(mArcTicket);
            mArcTicket = t4;
        }
    }
}

void cQuestResourceManager::cQuestResource::createProperty(MtPropertyList& s) {
}

MtObject* cQuestResourceManager::cQuestContentResource::MyDTI::newInstance() const {
    return new (16u) cQuestResourceManager::cQuestContentResource;
}

void cQuestResourceManager::cQuestContentResource::loadResource() {
    MtString archiveName;
    archiveName.format("qci_%02d_%04d", getContentCategory(), getContentSubCategory());
    MtString resourceName;
    resourceName.format("RES_ID_CYCLE_QUEST_%d_%d_GMD", mContentCategory, mContentSubCategory);
    if (mpCycleQuestInfo != nullptr) {
        mpCycleQuestInfo->release();
        mpCycleQuestInfo = nullptr;
    }
    mpCycleQuestInfo = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(archiveName.ptr(), resourceName.ptr(), 1, false));
}

cQuestResourceManager::cQuestContentResource::~cQuestContentResource() {
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mArcTicket != t0) {
        sArchiveManager::getInstance()->returnTicket(mArcTicket);
        mArcTicket = t0;
    }
    if (mpCycleQuestInfo == nullptr) {
        return;
    }
    mpCycleQuestInfo->release();
    mpCycleQuestInfo = nullptr;
}

void cQuestResourceManager::cQuestContentResource::createProperty(MtPropertyList& s) {
}

const MtDTI& cQuestResourceManager::cQuestContentResource::getDTI() const {
    return cQuestResourceManager::cQuestContentResource::DTI;
}

const MtDTI& cQuestResourceManager::cQuestResource::getDTI() const {
    return cQuestResourceManager::cQuestResource::DTI;
}

const MtDTI& cQuestResourceManager::getDTI() const {
    return cQuestResourceManager::DTI;
}

template MtTypedArray<cQuestResourceManager::cQuestContentResource>::~MtTypedArray();

template MtTypedArray<cQuestResourceManager::cQuestResource>::~MtTypedArray();

