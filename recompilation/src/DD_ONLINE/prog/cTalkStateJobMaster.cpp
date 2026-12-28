// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateJobMaster.h"
#include "Protocol/PacketData/JobMaster.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "cAcquirementData.h"
#include "cCharacterData.h"
#include "cGUIExtNetMgr.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "cTalkMsgData.h"
#include "cTalkState.h"
#include "../../XFramework/cUnit.h"
#include "cpTalk.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUIMessage.h"
#include "rJobMasterCtrl.h"
#include "../../XFramework/rSoundRequest.h"
#include "sArchiveManager.h"
#include "sChat.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sTalkManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uGUIBase.h"
#include "uGUIJobActivateTask.h"
#include "uGUIJobMaster.h"
#include "uGUISkillLvUp.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkStateJobMaster::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateJobMaster::MyDTI cTalkStateJobMaster::DTI("cTalkStateJobMaster", &::cTalkState::DTI, 40ul, 0u, 0u);

MtObject* cTalkStateJobMaster::MyDTI::newInstance() const {
    return new (16u) cTalkStateJobMaster;
}

void* cTalkStateJobMaster::operator new(size_t sz, u32 align) {
    return cTalkStateJobMaster::getAllocator()->memAlloc(sz, align, cTalkStateJobMaster::DTI.getID());
}

nTalk::TALK_STATE cTalkStateJobMaster::getState() const {
    return nTalk::TALK_STATE_JOB_MASTER;
}

void cTalkStateJobMaster::initialize() {
    this->cTalkState::initialize();
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp != nullptr) {
        mJobId = sNpcManager::getInstance()->getFunctionParam(static_cast<u32>(pTalkCp->getNpcId()), 22u);
    } else {
        talkEnd();
    }
}

void cTalkStateJobMaster::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateJobMaster::update() {
    cTalkState::update();
    switch (getRno0()) {
    case 0: routineInit(); break;
    case 1: routineInitWait(); break;
    case 2: routineCheckJobReleaseInit(); break;
    case 3: routineCheckJobReleaseWait(); break;
    case 4: routineCheckJobReleaseEnd(); break;
    case 5: routineJobReleaseTalkInit(); break;
    case 6: routineJobReleaseTalkDisp(); break;
    case 7: routineJobReleaseTalkEnd(); break;
    case 8: routineFirstTalkInit(); break;
    case 9: routineFirstTalkDisp(); break;
    case 10: setRno0(11, 0); break;
    case 11: routineJobOrderInit(); break;
    case 12: routineJobOrderDisp(); break;
    case 13: routineJobOrderEnd(); break;
    case 14: routineTraningInit(); break;
    case 15: routineTraningDisp(); break;
    case 16: talkEnd(); break;
    case 17: routineJobLevelOverInit(); break;
    case 18: routineJobLevelOverDisp(); break;
    case 19: talkEnd(); break;
    case 20: routineMainStartInit(); break;
    case 21: routineMainStartDisp(); break;
    case 22: routineMainStartEnd(); break;
    case 23: routineReportInit(); break;
    case 24: routineReportWait(); break;
    case 25: routineReportEnd(); break;
    case 26: routineReleaseTalkInit(); break;
    case 27: routineReleaseTalkDisp(); break;
    case 28: setRno0(29, 0); break;
    case 29: routineReleaseInit(); break;
    case 30: routineReleaseDisp(); break;
    case 31: routineReleaseEnd(); break;
    case 32: routineMainInit(); break;
    case 33: routineMainDisp(); break;
    case 34: routineMainEnd(); talkEnd(); break;
    }
}

void cTalkStateJobMaster::routineInitWait() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->mNetMgr.mIsComplete) {
        return;
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[364] != sNetworkExt::NET_STAT_SUCCESS) {
        return;
    }
    switch (sNpcManager::getInstance()->getJobMasterState(mJobId) - 1u) {
        case 0:
        {
            setRno0(static_cast<u8>(2), static_cast<u8>(0));
            break;
        }
        case 1:
        {
            setRno0(static_cast<u8>(14), static_cast<u8>(0));
            break;
        }
        case 2:
        {
            setRno0(static_cast<u8>(17), static_cast<u8>(0));
            break;
        }
        case 4:
        {
            setRno0(static_cast<u8>(23), static_cast<u8>(0));
            break;
        }
        default:
        {
            talkEnd();
            break;
        }
    }
}

void cTalkStateJobMaster::routineCheckJobReleaseEnd() {
    const nUserSession::CPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getReportJobOrderProgressPacket();
    bool isReleaseJob = false;
    if (pData != nullptr) {
        const MtTypedArray<CReleaseElement>& list = pData->ReleaseElementList();
        for (u32 i = 0; i < list.length(); i++) {
            if (list[i] != nullptr) {
                if (list[i]->m_ucReleaseType == 3) {
                    if (list[i]->m_unReleaseID == mJobId) {
                        isReleaseJob = true;
                        break;
                    }
                }
            }
        }
    }
    if (isReleaseJob) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestGetJobChangeList(true);
        requestLoadArchive("se_id_job");
        setRno0(R0_JOB_RELEASE_TALK_INIT, 0);
    } else {
        if (sGame::getInstance()->getJobMasterInfo()->isJobMasterTalked(mJobId)) {
            setRno0(R0_JOB_ORDER_INIT, 0);
        } else {
            setRno0(R0_FIRST_TALK_INIT, 0);
        }
    }
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearReportJobOrderProgressPacket();
}

void cTalkStateJobMaster::routineJobReleaseTalkInit() {
    if (!sArchiveManager::getInstance()->isTicketLoadFinish(mTicket)) {
        return;
    }
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp != nullptr) {
        cTalkMsgData& MsgData = pTalkCp->getTalkMsgData();
        MsgData.setDispGrpNoFromGrpType(21u, false, true);
        sTalkManager::getInstance()->clearSelectData();
        static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
        sGUI* t0 = sGUI::getInstance();
        MtString::STRING* t1 = pTalkCp->mName.value;
        static_cast<sGUIExt*>(t0)->setNpcWindowInfo(pTalkCp->mName.ptr(), sTalkManager::getInstance()->getNpcSex(), 0u, false);
        sTalkManager::getInstance()->setNpcWindowText(MsgData);
        setRno0(static_cast<u8>(6), static_cast<u8>(0));
    } else {
        talkEnd();
    }
}

void cTalkStateJobMaster::routineFirstTalkInit() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp != nullptr) {
        cTalkMsgData& MsgData = pTalkCp->getTalkMsgData();
        MsgData.setDispGrpNoFromGrpType(44u, false, true);
        sTalkManager::getInstance()->clearSelectData();
        static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
        sGUI* t0 = sGUI::getInstance();
        MtString::STRING* t1 = pTalkCp->mName.value;
        static_cast<sGUIExt*>(t0)->setNpcWindowInfo(pTalkCp->mName.ptr(), sTalkManager::getInstance()->getNpcSex(), 0u, false);
        sTalkManager::getInstance()->setNpcWindowText(MsgData);
        setRno0(static_cast<u8>(9), static_cast<u8>(0));
    } else {
        talkEnd();
    }
}

void cTalkStateJobMaster::routineJobOrderInit() {
    static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::JOB_MASTER, sGUIExt::SHOPTITLE_TYPE::NODISP);
    sTalkManager* t0 = sTalkManager::getInstance();
    t0->setGUISingleton(static_cast<uGUIBase*>(new (16u) uGUIJobExam(mJobId)));
    if (!sTalkManager::getInstance()->isMoveGUISingleton()) {
        setRno0(static_cast<u8>(13), static_cast<u8>(0));
    }
    setRno0(static_cast<u8>(12), static_cast<u8>(0));
}

void cTalkStateJobMaster::routineJobOrderEnd() {
    if (!sGame::getInstance()->getJobMasterInfo()->isJobMasterTalked(mJobId)) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(
            static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 349), 0,
            static_cast<sGUIExt*>(sGUI::getInstance())->getJobName(mJobId), nullptr, 0, 0, true);
        sChat::getInstance()->addMessage(
            static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 349), 20, nullptr, true,
            static_cast<sGUIExt*>(sGUI::getInstance())->getJobName(mJobId), nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
        sGame::getInstance()->getJobMasterInfo()->onJobMasterTalked(mJobId);
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
    sTalkManager::getInstance()->deleteGUISingleton();
    talkEnd();
}

void cTalkStateJobMaster::routineTraningInit() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp != nullptr) {
        cTalkMsgData& MsgData = pTalkCp->getTalkMsgData();
        MsgData.setDispGrpNoFromGrpType(46u, false, true);
        sTalkManager::getInstance()->clearSelectData();
        static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
        sGUI* t0 = sGUI::getInstance();
        MtString::STRING* t1 = pTalkCp->mName.value;
        static_cast<sGUIExt*>(t0)->setNpcWindowInfo(pTalkCp->mName.ptr(), sTalkManager::getInstance()->getNpcSex(), 0u, false);
        sTalkManager::getInstance()->setNpcWindowText(MsgData);
        setRno0(static_cast<u8>(15), static_cast<u8>(0));
    } else {
        talkEnd();
    }
}

void cTalkStateJobMaster::routineJobLevelOverInit() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp != nullptr) {
        cTalkMsgData& MsgData = pTalkCp->getTalkMsgData();
        MsgData.setDispGrpNoFromGrpType(62u, false, true);
        sTalkManager::getInstance()->clearSelectData();
        static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
        sGUI* t0 = sGUI::getInstance();
        MtString::STRING* t1 = pTalkCp->mName.value;
        static_cast<sGUIExt*>(t0)->setNpcWindowInfo(pTalkCp->mName.ptr(), sTalkManager::getInstance()->getNpcSex(), 0u, false);
        sTalkManager::getInstance()->setNpcWindowText(MsgData);
        setRno0(static_cast<u8>(18), static_cast<u8>(0));
    } else {
        talkEnd();
    }
}

void cTalkStateJobMaster::routineMainStartInit() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp != nullptr) {
        cTalkMsgData& MsgData = pTalkCp->getTalkMsgData();
        MsgData.setDispGrpNoFromGrpType(43u, false, true);
        sTalkManager::getInstance()->clearSelectData();
        static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
        sGUI* t0 = sGUI::getInstance();
        MtString::STRING* t1 = pTalkCp->mName.value;
        static_cast<sGUIExt*>(t0)->setNpcWindowInfo(pTalkCp->mName.ptr(), sTalkManager::getInstance()->getNpcSex(), 0u, false);
        sTalkManager::getInstance()->setNpcWindowText(MsgData);
        setRno0(static_cast<u8>(21), static_cast<u8>(0));
    } else {
        talkEnd();
    }
}

void cTalkStateJobMaster::routineReportEnd() {
    const nUserSession::CPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getReportJobOrderProgressPacket();
    const MtTypedArray<CReleaseElement>& list = pData->ReleaseElementList();
    bool isGetSkill = false;
    for (u32 i = 0; i < list.length(); i++) {
        const CReleaseElement* pElement = list[i];
        if (pElement != nullptr && pElement->m_ucReleaseType != 3 && pElement->m_ucReleaseLv != 0) {
            isGetSkill = true;
            break;
        }
    }
    if (isGetSkill) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestGetCustomSkillParam(mJobId, true);
        static_cast<sGUIExt*>(sGUI::getInstance())->requestGetAbilityParam(mJobId, true);
        static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillData(mJobId);
        requestLoadArchive("se_id_job");
        setRno0(R0_RELEASE_TALK_INIT, 0);
    } else {
        if (sGame::getInstance()->getJobMasterInfo()->isJobMasterSkillTalked(mJobId)) {
            setRno0(R0_MAIN_INIT, 0);
        } else {
            setRno0(R0_MAIN_START_TALK_INIT, 0);
        }
    }
}

void cTalkStateJobMaster::routineReleaseTalkInit() {
    const nUserSession::CPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getReportJobOrderProgressPacket();
    const MtTypedArray<CReleaseElement>& list = pData->ReleaseElementList();
    bool isHigh = false;
    const u8 skill_high_level = 8;
    const u8 abi_high_level = 6;
    for (u32 i = 0; i < list.length(); i++) {
        const CReleaseElement* pElement = list[i];
        if (pElement != nullptr) {
            const bool isSkill = pElement->m_ucReleaseType == 1;
            const u8 high_level = isSkill ? skill_high_level : abi_high_level;
            if (pElement->m_ucReleaseLv >= high_level) {
                isHigh = true;
                break;
            }
        }
    }
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp == nullptr) {
        talkEnd();
        return;
    }
    cTalkMsgData& MsgData = pTalkCp->getTalkMsgData();
    const u32 grp_type = isHigh ? 23 : 22;
    MsgData.setDispGrpNoFromGrpType(grp_type, false, true);
    sTalkManager::getInstance()->clearSelectData();
    static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
    static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowInfo(pTalkCp->getName(), sTalkManager::getInstance()->getNpcSex(), 0, false);
    sTalkManager::getInstance()->setNpcWindowText(MsgData);
    setRno0(R0_RELEASE_TALK_DISP, 0);
}

void cTalkStateJobMaster::routineReleaseDisp() {
    if (mpGUISkillLvUp == nullptr) {
        const nUserSession::CPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getReportJobOrderProgressPacket();
        if (pData != nullptr) {
            const MtTypedArray<CReleaseElement>& list = pData->ReleaseElementList();
            bool isFind = false;
            for (u8 i = getRno1(); i < list.length(); i++) {
                const CReleaseElement* pElement = list[i];
                if (pElement != nullptr && pElement->m_ucReleaseType != 3 && pElement->m_ucReleaseLv != 0) {
                    isFind = true;
                    skillReleaseAnnounce(mJobId, pElement);
                    setRno1(i + 1);
                    break;
                }
            }
            if (!isFind) {
                setRno0(R0_RELEASE_END, 0);
            }
        }
    }
}

void cTalkStateJobMaster::routineMainInit() {
    const nUserSession::CPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getReportJobOrderProgressPacket();
    if (pData != nullptr) {
        if (pData->m_NewOrderIdList.mLength != 0) {
            sGUI* t0 = sGUI::getInstance();
            static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t0)->getMsgCommonDialog(), 390u), 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
            sChat* t1 = sChat::getInstance();
            t1->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 390u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearReportJobOrderProgressPacket();
            static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::JOB_MASTER, sGUIExt::SHOPTITLE_TYPE::NODISP);
            cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
            if (pTalkCp != nullptr) {
                u32 JobId = sNpcManager::getInstance()->getFunctionParam(static_cast<u32>(pTalkCp->getNpcId()), 22u);
                sTalkManager* t2 = sTalkManager::getInstance();
                t2->setGUISingleton(static_cast<uGUIBase*>(new (16u) uGUIJobMaster(JobId, false)));
                if (!sTalkManager::getInstance()->isMoveGUISingleton()) {
                    setRno0(static_cast<u8>(34), static_cast<u8>(0));
                }
                setRno0(static_cast<u8>(33), static_cast<u8>(0));
            } else {
                talkEnd();
            }
        } else {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearReportJobOrderProgressPacket();
            static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::JOB_MASTER, sGUIExt::SHOPTITLE_TYPE::NODISP);
            cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
            if (pTalkCp != nullptr) {
                u32 JobId = sNpcManager::getInstance()->getFunctionParam(static_cast<u32>(pTalkCp->getNpcId()), 22u);
                sTalkManager* t2 = sTalkManager::getInstance();
                t2->setGUISingleton(static_cast<uGUIBase*>(new (16u) uGUIJobMaster(JobId, false)));
                if (!sTalkManager::getInstance()->isMoveGUISingleton()) {
                    setRno0(static_cast<u8>(34), static_cast<u8>(0));
                }
                setRno0(static_cast<u8>(33), static_cast<u8>(0));
            } else {
                talkEnd();
            }
        }
    } else {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearReportJobOrderProgressPacket();
        static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::JOB_MASTER, sGUIExt::SHOPTITLE_TYPE::NODISP);
        cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
        if (pTalkCp != nullptr) {
            u32 JobId = sNpcManager::getInstance()->getFunctionParam(static_cast<u32>(pTalkCp->getNpcId()), 22u);
            sTalkManager* t2 = sTalkManager::getInstance();
            t2->setGUISingleton(static_cast<uGUIBase*>(new (16u) uGUIJobMaster(JobId, false)));
            if (!sTalkManager::getInstance()->isMoveGUISingleton()) {
                setRno0(static_cast<u8>(34), static_cast<u8>(0));
            }
            setRno0(static_cast<u8>(33), static_cast<u8>(0));
        } else {
            talkEnd();
        }
    }
}

void cTalkStateJobMaster::updateUnitPtr() {
    if (mpGUISkillLvUp == nullptr) {
        return;
    }
    if (mpGUISkillLvUp->isEnable()) {
        return;
    }
    mpGUISkillLvUp = nullptr;
}

void cTalkStateJobMaster::jobReleaseAnnounce(u32 job_id) {
    uGUISkillLvUp* t0 = new (16u) uGUISkillLvUp;
    mpGUISkillLvUp = t0;
    t0->setLvUpInfo(1u, job_id, 0u, 0u, 0u);
    sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(mpGUISkillLvUp), sUnitExt::GPT_UI_SUB);
    ARC_TAGID t1 = rArchiveListArray::convTagId("se_id_job");
    ARC_SEARCHID t2 = rArchiveListArray::convSearchId("RES_ID_ID_JOB_SRQR");
    cResource* t3 = sArchiveManager::getInstance()->createRes(t1, t2, 128u, false);
    if (t3 != nullptr) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(static_cast<rSoundRequest*>(t3), 6u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
        t3->release();
        sChat* t4 = sChat::getInstance();
        MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 66u);
        t4->addMessage(t5, 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<sGUIExt*>(sGUI::getInstance())->getJobName(job_id), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
    } else {
        sChat* t4 = sChat::getInstance();
        MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 66u);
        t4->addMessage(t5, 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<sGUIExt*>(sGUI::getInstance())->getJobName(job_id), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
    }
}

void cTalkStateJobMaster::skillReleaseAnnounce(u32 job_id, const CReleaseElement* pElement) {
    if (pElement == nullptr) {
        return;
    }
    const bool isSkill = pElement->m_ucReleaseType == 1;
    const u32 type = isSkill ? uGUISkillLvUp::TYPE_CUSTOM_SKILL_RELEASE : uGUISkillLvUp::TYPE_ABILITY_RELEASE;
    const u32 id = pElement->m_unReleaseID;
    const u32 icon_id = isSkill ? static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillData(job_id)->getIconId(id) : static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityParam(id).mIconId;
    mpGUISkillLvUp = new (16u) uGUISkillLvUp();
    mpGUISkillLvUp->setLvUpInfo(type, job_id, pElement->m_unReleaseID, icon_id, pElement->m_ucReleaseLv);
    sUnit::getInstance()->addBottom(LINE_18, mpGUISkillLvUp, sUnitExt::GPT_UI_SUB);
    requestSEJob(5);
    MT_CTSTR name = isSkill ? static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillName(job_id, id) : static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityName(id);
    sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 67), sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM, nullptr, true, name, nullptr, 0, pElement->m_ucReleaseLv, 0, 0, nullptr, nullptr, nullptr, 0);
}

cTalkStateJobMaster::cTalkStateJobMaster() {
    mTicket = sArchiveManager::INVALID_TICKET;
    mpGUISkillLvUp = nullptr;
    mJobId = 0;
}

cTalkStateJobMaster::~cTalkStateJobMaster() {
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mTicket == t0) {
        return;
    }
    sArchiveManager::getInstance()->returnTicket(mTicket);
    mTicket = t0;
}

void cTalkStateJobMaster::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStateJobMaster::getDTI() const {
    return cTalkStateJobMaster::DTI;
}

