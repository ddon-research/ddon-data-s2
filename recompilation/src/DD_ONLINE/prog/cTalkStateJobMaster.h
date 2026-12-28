#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cTalkState.h"
#include "nTalk.h"

// Forward declarations
class CDataReleaseElement;
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class cArcLoaderBase;
class uGUISkillLvUp;

// Declarations
class cTalkStateJobMaster;

// Type aliases from DWARF
using CReleaseElement = CDataReleaseElement;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using TICKET = cArcLoaderBase*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cTalkStateJobMaster : public cTalkState
{
public:
    enum
    {
        R0_INIT = 0,
        R0_INIT_WAIT = 1,
        R0_CHECK_JOB_RELEASE_INIT = 2,
        R0_CHECK_JOB_RELEASE_WAIT = 3,
        R0_CHECK_JOB_RELEASE_END = 4,
        R0_JOB_RELEASE_TALK_INIT = 5,
        R0_JOB_RELEASE_TALK_DISP = 6,
        R0_JOB_RELEASE_TALK_END = 7,
        R0_FIRST_TALK_INIT = 8,
        R0_FIRST_TALK_DISP = 9,
        R0_FIRST_TALK_END = 10,
        R0_JOB_ORDER_INIT = 11,
        R0_JOB_ORDER_DISP = 12,
        R0_JOB_ORDER_END = 13,
        R0_TRANING_INIT = 14,
        R0_TRANING_DISP = 15,
        R0_TRANING_END = 16,
        R0_JOBLEVEL_OVER_INIT = 17,
        R0_JOBLEVEL_OVER_DISP = 18,
        R0_JOBLEVEL_OVER_END = 19,
        R0_MAIN_START_TALK_INIT = 20,
        R0_MAIN_START_TALK_DISP = 21,
        R0_MAIN_START_TALK_END = 22,
        R0_REPORT_INIT = 23,
        R0_REPORT_WAIT = 24,
        R0_REPORT_END = 25,
        R0_RELEASE_TALK_INIT = 26,
        R0_RELEASE_TALK_DISP = 27,
        R0_RELEASE_TALK_END = 28,
        R0_RELEASE_INIT = 29,
        R0_RELEASE_DISP = 30,
        R0_RELEASE_END = 31,
        R0_MAIN_INIT = 32,
        R0_MAIN_DISP = 33,
        R0_MAIN_END = 34,
    };
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    virtual nTalk::TALK_STATE getState() const;  // vtable slot 6
    virtual void initialize();  // vtable slot 7
    virtual void finalize();  // vtable slot 8
    virtual void update();  // vtable slot 9
    virtual void updateUnitPtr();  // vtable slot 10
protected:
    void routineInit();
    void routineInitWait();
    void routineCheckJobReleaseInit();
    void routineCheckJobReleaseWait();
    void routineCheckJobReleaseEnd();
    void routineJobReleaseTalkInit();
    void routineJobReleaseTalkDisp();
    void routineJobReleaseTalkEnd();
    void routineFirstTalkInit();
    void routineFirstTalkDisp();
    void routineFirstTalkEnd();
    void routineJobOrderInit();
    void routineJobOrderDisp();
    void routineJobOrderEnd();
    void routineTraningInit();
    void routineTraningDisp();
    void routineTraningEnd();
    void routineJobLevelOverInit();
    void routineJobLevelOverDisp();
    void routineJobLevelOverEnd();
    void routineMainStartInit();
    void routineMainStartDisp();
    void routineMainStartEnd();
    void routineReportInit();
    void routineReportWait();
    void routineReportEnd();
    void routineReleaseTalkInit();
    void routineReleaseTalkDisp();
    void routineReleaseTalkEnd();
    void routineReleaseInit();
    void routineReleaseDisp();
    void routineReleaseEnd();
    void routineMainInit();
    void routineMainDisp();
    void routineMainEnd();
    void requestLoadArchive(MT_CTSTR arc_name);
    void jobReleaseAnnounce(u32 job_id);
    void skillReleaseAnnounce(u32 job_id, const CReleaseElement* pElement);
    void requestSEJob(u32 se_id);
public:
    cTalkStateJobMaster();
    virtual ~cTalkStateJobMaster();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    TICKET mTicket;  // offset: 0x10
    uGUISkillLvUp* mpGUISkillLvUp;  // offset: 0x18
    u32 mJobId;  // offset: 0x20
public:
    static MyDTI DTI;
};

inline void* cTalkStateJobMaster::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cNetGameServer.h"
#include "rArchiveListArray.h"
#include "rJobMasterCtrl.h"
#include "sArchiveManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sTalkManager.h"

inline void cTalkStateJobMaster::requestLoadArchive(MT_CTSTR arc_name) {
    if (mTicket != sArchiveManager::INVALID_TICKET) {
        sArchiveManager::getInstance()->returnTicket(mTicket);
        mTicket = sArchiveManager::INVALID_TICKET;
    }
    mTicket = sArchiveManager::getInstance()->IssueTicket();
    if (mTicket != sArchiveManager::INVALID_TICKET) {
        sArchiveManager::getInstance()->addTagEx(mTicket, rArchiveListArray::convTagId(arc_name));
        sArchiveManager::getInstance()->attestationTicket(mTicket);
    }
}

inline void cTalkStateJobMaster::requestSEJob(u32 se_id) {
    const ARC_TAGID arc_tag = rArchiveListArray::convTagId("se_id_job");
    const ARC_SEARCHID search_id = rArchiveListArray::convSearchId("RES_ID_ID_JOB_SRQR");
    rSoundRequest* pSeRes = static_cast<rSoundRequest*>(sArchiveManager::getInstance()->createRes(arc_tag, search_id, 128, false));
    if (pSeRes != nullptr) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(pSeRes, se_id, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
        pSeRes->release();
    }
}

inline void cTalkStateJobMaster::routineCheckJobReleaseInit() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getReportJobOrderProgress(static_cast<u8>(mJobId))) {
        setRno0(3, 0);
    } else {
        setRno0(4, 0);
    }
}

inline void cTalkStateJobMaster::routineCheckJobReleaseWait() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_REPORT_JOB_ORDER_PROGRESS) != sNetworkExt::NET_STAT_REQ) {
        setRno0(4, 0);
    }
}

inline void cTalkStateJobMaster::routineFirstTalkDisp() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) { setRno0(10, 0); }
}

inline void cTalkStateJobMaster::routineInit() {
    cJobMasterCtrl* pData = sQuestManagerExt::getInstance()->getJobMasterCtrlData(mJobId);
    if (pData == nullptr) {
        talkEnd();
        return;
    }
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAreaMasterInfo(pData->mAreaId);
    static_cast<sGUIExt*>(sGUI::getInstance())->requestGetJobChangeList(true);
    setRno0(1, 0);
}

inline void cTalkStateJobMaster::routineJobLevelOverDisp() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) { setRno0(19, 0); }
}

inline void cTalkStateJobMaster::routineJobOrderDisp() {
    if (sTalkManager::getInstance()->isEndGUISingleton()) { setRno0(13, 0); }
}

inline void cTalkStateJobMaster::routineJobReleaseTalkDisp() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
        jobReleaseAnnounce(mJobId);
        setRno0(7, 0);
    }
}

inline void cTalkStateJobMaster::routineJobReleaseTalkEnd() {
    if (mTicket != sArchiveManager::INVALID_TICKET) {
        sArchiveManager::getInstance()->returnTicket(mTicket);
        mTicket = sArchiveManager::INVALID_TICKET;
    }
    talkEnd();
}

inline void cTalkStateJobMaster::routineMainDisp() {
    if (sTalkManager::getInstance()->isEndGUISingleton()) { setRno0(34, 0); }
}

inline void cTalkStateJobMaster::routineMainStartDisp() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) { setRno0(22, 0); }
}

inline void cTalkStateJobMaster::routineMainStartEnd() {
    sGame::getInstance()->getJobMasterInfo()->onJobMasterSkillTalked(mJobId);
    setRno0(32, 0);
}

inline void cTalkStateJobMaster::routineReleaseEnd() {
    if (mTicket != sArchiveManager::INVALID_TICKET) {
        sArchiveManager::getInstance()->returnTicket(mTicket);
        mTicket = sArchiveManager::INVALID_TICKET;
    }
    setRno0(32, 0);
}

inline void cTalkStateJobMaster::routineReleaseInit() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillData(mJobId) != nullptr) {
        if (sArchiveManager::getInstance()->isTicketLoadFinish(mTicket)) { setRno0(30, 0); }
    }
}

inline void cTalkStateJobMaster::routineReleaseTalkDisp() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) { setRno0(28, 0); }
}

inline void cTalkStateJobMaster::routineReportInit() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getReportJobOrderProgress(static_cast<u8>(mJobId))) { setRno0(24, 0); } else { setRno0(25, 0); }
}

inline void cTalkStateJobMaster::routineReportWait() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_REPORT_JOB_ORDER_PROGRESS) != sNetworkExt::NET_STAT_REQ) { setRno0(25, 0); }
}

inline void cTalkStateJobMaster::routineTraningDisp() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) { setRno0(16, 0); }
}

inline MtAllocator* cTalkStateJobMaster::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateJobMaster::DTI);
}

inline void cTalkStateJobMaster::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateJobMaster::DTI)->memFree(p_addr);
}

inline void cTalkStateJobMaster::routineMainEnd() {
    static_cast<sGUIExt*>(::sGUI::mpInstance)->::sGUIExt::deleteShopTitle();
    (::sTalkManager::mpInstance)->::sTalkManager::deleteGUISingleton();
}
