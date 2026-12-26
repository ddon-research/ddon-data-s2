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

const MtDTI& cTalkStateJobMaster::getDTI() const {
    return cTalkStateJobMaster::DTI;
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
    // Approximate from the ELF
    this->cTalkState::update();
    u8 t0 = getRno0();
    switch (t0) {
        case 0:
        {
            cJobMasterCtrl* t1 = (sQuestManagerExt::mpInstance)->sQuestManagerExt::getJobMasterCtrlData(mJobId);
            if (t1 != nullptr) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAreaMasterInfo(t1->mAreaId);
                static_cast<sGUIExt*>(sGUI::getInstance())->requestGetJobChangeList(true);
                setRno0(static_cast<u8>(1), static_cast<u8>(0));
            } else {
                talkEnd();
            }
            break;
        }
        case 1:
        {
            routineInitWait();
            break;
        }
        case 2:
        {
            if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getReportJobOrderProgress(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 32))) {
                setRno0(static_cast<u8>(3), static_cast<u8>(0));
            } else {
                setRno0(static_cast<u8>(4), static_cast<u8>(0));
            }
            break;
        }
        case 3:
        {
            if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[376] != sNetworkExt::NET_STAT_REQ) {
                setRno0(static_cast<u8>(4), static_cast<u8>(0));
            }
            break;
        }
        case 4:
        {
            routineCheckJobReleaseEnd();
            break;
        }
        case 5:
        {
            routineJobReleaseTalkInit();
            break;
        }
        case 6:
        {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                jobReleaseAnnounce(mJobId);
                setRno0(static_cast<u8>(7), static_cast<u8>(0));
            }
            break;
        }
        case 7:
        {
            cArcLoaderBase* const t2 = sArchiveManager::INVALID_TICKET;
            if (mTicket != t2) {
                sArchiveManager::getInstance()->returnTicket(mTicket);
                mTicket = t2;
                talkEnd();
            } else {
                talkEnd();
            }
            break;
        }
        case 8:
        {
            routineFirstTalkInit();
            break;
        }
        case 9:
        {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                setRno0(static_cast<u8>(10), static_cast<u8>(0));
            }
            break;
        }
        case 10:
        {
            setRno0(static_cast<u8>(11), static_cast<u8>(0));
            break;
        }
        case 11:
        {
            routineJobOrderInit();
            break;
        }
        case 12:
        {
            if ((sTalkManager::mpInstance)->sTalkManager::isEndGUISingleton()) {
                setRno0(static_cast<u8>(13), static_cast<u8>(0));
            }
            break;
        }
        case 13:
        {
            routineJobOrderEnd();
            break;
        }
        case 14:
        {
            routineTraningInit();
            break;
        }
        case 15:
        {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                setRno0(static_cast<u8>(16), static_cast<u8>(0));
            }
            break;
        }
        case 16:
        {
            talkEnd();
            break;
        }
        case 17:
        {
            routineJobLevelOverInit();
            break;
        }
        case 18:
        {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                setRno0(static_cast<u8>(19), static_cast<u8>(0));
            }
            break;
        }
        case 19:
        {
            talkEnd();
            break;
        }
        case 20:
        {
            routineMainStartInit();
            break;
        }
        case 21:
        {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                setRno0(static_cast<u8>(22), static_cast<u8>(0));
            }
            break;
        }
        case 22:
        {
            (sGame::mpInstance)->mCharData.mCharData.mJobMasterInfo.mJobMasterSkillTalked[mJobId >> 5] = static_cast<unsigned int>(static_cast<unsigned long>((sGame::mpInstance)->mCharData.mCharData.mJobMasterInfo.mJobMasterSkillTalked[mJobId >> 5]) | (1ul << static_cast<unsigned long>(static_cast<unsigned char>(mJobId) & 31)));
            setRno0(static_cast<u8>(32), static_cast<u8>(0));
            break;
        }
        case 23:
        {
            if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->getReportJobOrderProgress(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 32))) {
                setRno0(static_cast<u8>(24), static_cast<u8>(0));
            } else {
                setRno0(static_cast<u8>(25), static_cast<u8>(0));
            }
            break;
        }
        case 24:
        {
            if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[376] != sNetworkExt::NET_STAT_REQ) {
                setRno0(static_cast<u8>(25), static_cast<u8>(0));
            }
            break;
        }
        case 25:
        {
            routineReportEnd();
            break;
        }
        case 26:
        {
            routineReleaseTalkInit();
            break;
        }
        case 27:
        {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                setRno0(static_cast<u8>(28), static_cast<u8>(0));
            }
            break;
        }
        case 28:
        {
            setRno0(static_cast<u8>(29), static_cast<u8>(0));
            break;
        }
        case 29:
        {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->getCustomSkillData(mJobId) != nullptr) {
                if (sArchiveManager::getInstance()->isTicketLoadFinish(mTicket)) {
                    setRno0(static_cast<u8>(30), static_cast<u8>(0));
                }
            }
            break;
        }
        case 30:
        {
            routineReleaseDisp();
            break;
        }
        case 31:
        {
            cArcLoaderBase* const t3 = sArchiveManager::INVALID_TICKET;
            if (mTicket != t3) {
                sArchiveManager::getInstance()->returnTicket(mTicket);
                mTicket = t3;
                setRno0(static_cast<u8>(32), static_cast<u8>(0));
            } else {
                setRno0(static_cast<u8>(32), static_cast<u8>(0));
            }
            break;
        }
        case 32:
        {
            routineMainInit();
            break;
        }
        case 33:
        {
            if ((sTalkManager::mpInstance)->sTalkManager::isEndGUISingleton()) {
                setRno0(static_cast<u8>(34), static_cast<u8>(0));
            }
            break;
        }
        case 34:
        {
            static_cast<sGUIExt*>(sGUI::mpInstance)->deleteShopTitle();
            sTalkManager::getInstance()->deleteGUISingleton();
            talkEnd();
            break;
        }
        default:
        {
            break;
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

__attribute__((weak)) void cTalkStateJobMaster::routineCheckJobReleaseEnd() {
    DDON_STUB("cTalkStateJobMaster::routineCheckJobReleaseEnd")
    /* stub */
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
    // Approximate from the ELF
    if (((sGame::getInstance()->mCharData.mCharData.mJobMasterInfo.mJobMasterTalked[mJobId >> 5] >> (mJobId & 31u)) & 1u) == 0) {
        sGUI* t0 = sGUI::getInstance();
        MT_CTSTR t1 = static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t0)->getMsgCommonDialog(), 349u);
        static_cast<sGUIExt*>(t0)->requestAnnounce(t1, 0u, static_cast<sGUIExt*>(sGUI::getInstance())->getJobName(mJobId), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
        sChat* t2 = sChat::getInstance();
        MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 349u);
        t2->addMessage(t3, 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<sGUIExt*>(sGUI::getInstance())->getJobName(mJobId), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        sGame::getInstance()->mCharData.mCharData.mJobMasterInfo.mJobMasterTalked[mJobId >> 5] = static_cast<unsigned int>(static_cast<unsigned long>(sGame::getInstance()->mCharData.mCharData.mJobMasterInfo.mJobMasterTalked[mJobId >> 5]) | (1ul << static_cast<unsigned long>(static_cast<unsigned char>(mJobId) & 31)));
        static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
        sTalkManager::getInstance()->deleteGUISingleton();
        talkEnd();
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
        sTalkManager::getInstance()->deleteGUISingleton();
        talkEnd();
    }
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

__attribute__((weak)) void cTalkStateJobMaster::routineReportEnd() {
    DDON_STUB("cTalkStateJobMaster::routineReportEnd")
    /* stub */
}

__attribute__((weak)) void cTalkStateJobMaster::routineReleaseTalkInit() {
    DDON_STUB("cTalkStateJobMaster::routineReleaseTalkInit")
    /* stub */
}

__attribute__((weak)) void cTalkStateJobMaster::routineReleaseDisp() {
    DDON_STUB("cTalkStateJobMaster::routineReleaseDisp")
    /* stub */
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

__attribute__((weak)) void cTalkStateJobMaster::skillReleaseAnnounce(u32 job_id, const CReleaseElement* pElement) {
    DDON_STUB("cTalkStateJobMaster::skillReleaseAnnounce")
    /* stub */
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

inline cTalkStateJobMaster::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateJobMaster::MyDTI cTalkStateJobMaster::DTI("cTalkStateJobMaster", &::cTalkState::DTI, 40ul, 0u, 0u);

MtObject* cTalkStateJobMaster::MyDTI::newInstance() const {
    return new (16u) cTalkStateJobMaster;
}

