#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cControl.h"
#include "uGUIBase.h"

// Forward declarations
class CDataActiveJobOrder;
class CDataJobOrderProgress;
class MtAllocator;
class MtDTI;
class MtObject;
class cControl;
class cGUIInstAnimation;
namespace nUserSession { class CPacket_S2C_ACTIVATE_JOB_ORDER_RES; }
namespace nUserSession { class CPacket_S2C_GET_JOB_MASTER_ORDER_PROGRESS_RES; }
class rGUI;
class rGUIMessage;

// Declarations
class uGUIJobExam;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class uGUIJobExam : public uGUIBase
{
public:
    enum ROUTINE_NO
    {
        R_NO_COM_WAIT = 0,
        R_NO_MAIN_LOOP = 1,
        R_NO_MAX = 2,
    };
    enum COM_SUCCESS_BIT
    {
        JM_ORDER_PROG = 1,
        ACTIVATE_JOB = 2,
    };
public:
    class MyDTI;
    class cDispData;
    class cTaskData;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cTaskData
    {
        friend class uGUIJobExam;
    public:
        cTaskData();
        ~cTaskData();
        void setInstancePtr(cGUIInstAnimation* set);
        void setJobOrderProgData(CDataJobOrderProgress* djop);
        void updateDisp(uGUIJobExam* pOwner);
        void setExecuteFlag(bool set);
        void setDispFlag(bool set);
        void setOwner(uGUIJobExam* set);
        MT_CTSTR getGMDJobMasMessage(u32 GmdIdx);
    private:
        uGUIJobExam* mpOwner;  // offset: 0x0
        bool mComplateFlag;  // offset: 0x8
        u32 mProgressNum;  // offset: 0xc
        u32 mComplateNum;  // offset: 0x10
        u32 mTargetID;  // offset: 0x14
        u32 mTargetRank;  // offset: 0x18
        u8 mConditionType;  // offset: 0x1c
        cGUIInstAnimation* mpInstFixTaskCheck;  // offset: 0x20
    };
public:
    class cDispData
    {
        friend class uGUIJobExam;
    public:
        cDispData();
        ~cDispData();
        void setOwner(uGUIJobExam* set);
        void setInstancePtr(u32 index, cGUIInstAnimation* set);
        void setJobOrderProgData(CDataActiveJobOrder* dajo);
        void updateDisp();
        MT_CTSTR getGMDJobMasMessage(u32);
    private:
        uGUIJobExam* mpOwner;  // offset: 0x0
        u32 mTaskNum;  // offset: 0x8
        uGUIJobExam::cTaskData mTaskData[3];  // offset: 0x10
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
    uGUIJobExam(u32 JobId);
    virtual ~uGUIJobExam();
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    void getPacketData(nUserSession::CPacket_S2C_GET_JOB_MASTER_ORDER_PROGRESS_RES* pPacket);
    void getJobMasOrderProg();
    bool requestGetJobMasOrderProg();
    void callbackGetJobMasOrderProg();
    void getPacketData(nUserSession::CPacket_S2C_ACTIVATE_JOB_ORDER_RES* pPacket);
    void activateJobOrder();
    bool requestActivateJobOrder();
    void callbackActivateJobOrder();
    u32 getJobId();
private:
    u32 evCtrlDecide(cControl::Message* msg);
    void createDisplay();
    void createCtrl();
    void setFixedMessage();
    void setJobName(bool isSetup);
    void loop();
    rGUIMessage* getJobMasMessageRes();
    MT_CTSTR getGMDJobMasMessage(u32 GmdIdx);
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    rGUIMessage* mpGMDJobInfo;  // offset: 0x8d0
    rGUIMessage* mpGMDJobMas;  // offset: 0x8d8
    cControl* mpButton;  // offset: 0x8e0
    uGUIBase::cReferenceUIIconJob mJobIcon;  // offset: 0x8e8
    uGUIBase::cReferenceUIButton mDecideButton;  // offset: 0x940
    u32 mJobId;  // offset: 0xad0
    cDispData mDispData;  // offset: 0xad8
    u32 mRoNo;  // offset: 0xb60
    u32 mComSuccessBit;  // offset: 0xb64
public:
    static const u32 STR_MAX = 256;
    static const u32 ACTIVATE_TASK_MAX = 3;
    static const f32 COM_LIMIT_FRAME;
    static MyDTI DTI;
};

inline void* uGUIJobExam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rGUIMessage* uGUIJobExam::getJobMasMessageRes() {
    return this->mpGMDJobMas;
}

inline uGUIJobExam::cDispData::~cDispData() {
}

inline uGUIJobExam::cTaskData::~cTaskData() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void uGUIJobExam::activateJobOrder() {
    mRoNo = 0;
    mComSuccessBit = mComSuccessBit | 2u;
    if (isRequestServerMove()) {
        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIJobExam::requestActivateJobOrder);
        mServerCommandStatusRsv = 377;
        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIJobExam::callbackActivateJobOrder);
        mpServerFailedFuncRsv = static_cast<ServerFailedCallBack>(0);
    } else {
        mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIJobExam::requestActivateJobOrder);
        mServerCommandStatus = 377;
        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIJobExam::callbackActivateJobOrder);
        mpServerFailedFunc = static_cast<ServerFailedCallBack>(0);
        mServerRno = 0;
        mServerResult = 0;
    }
}

inline uGUIJobExam::cDispData::cDispData() {
    mpOwner = nullptr;
    mTaskNum = 0u;
}

inline void uGUIJobExam::cDispData::setJobOrderProgData(CDataActiveJobOrder* dajo) {
    mTaskNum = dajo->m_JobOrderProgressList.length();
    for (u32 i = 0; i < mTaskNum; i++) {
        mTaskData[i].setJobOrderProgData(dajo->m_JobOrderProgressList.at(i));
    }
}

inline uGUIJobExam::cTaskData::cTaskData() : mpOwner(nullptr), mComplateFlag(false), mProgressNum(0u), mComplateNum(1u), mTargetID(0u), mTargetRank(0u), mConditionType(0), mpInstFixTaskCheck(nullptr) {
}

inline MT_CTSTR uGUIJobExam::cTaskData::getGMDJobMasMessage(u32 GmdIdx) {
    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpOwner->getJobMasMessageRes(), GmdIdx);
}

inline void uGUIJobExam::cTaskData::setDispFlag(bool set) {
    mpInstFixTaskCheck->setVisible(set);
}

inline void uGUIJobExam::cTaskData::setExecuteFlag(bool set) {
    mpInstFixTaskCheck->setExecute(set);
}

inline void uGUIJobExam::cTaskData::setJobOrderProgData(CDataJobOrderProgress* djop) {
    mProgressNum = djop->m_unCurrentNum;
    mComplateNum = djop->m_unTargetNum;
    mConditionType = djop->m_ucConditionType;
    mTargetID = djop->m_unTargetID;
    mTargetRank = djop->m_unTargetRank;
}

inline MtAllocator* uGUIJobExam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIJobExam::DTI);
}

inline void uGUIJobExam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIJobExam::DTI)->memFree(p_addr);
}
