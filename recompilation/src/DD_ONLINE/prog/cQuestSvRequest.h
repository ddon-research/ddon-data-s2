#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "Protocol/PacketData/Common.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "Protocol/PacketData/Quest.h"
#include "nQuest.h"

// Forward declarations
class CDataCommonU32;
class CDataOrderConditionInfo;
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class cLightQuestManager;
class cSetQuestManager;
class cTutorialQuestManager;
namespace nQuest { class SCHEDULE_ID; }
class sQuestManagerExt;
class uGUINewspaper;

// Declarations
class cQuestSvReqCancelActiveQuest;
class cQuestSvReqCheckQuestDistribution;
class cQuestSvReqCycleContentsPlayEnd;
class cQuestSvReqDebugMainQuestJump;
class cQuestSvReqDebugQuestForceProgress;
class cQuestSvReqDebugQuestReset;
class cQuestSvReqDebugQuestResetAll;
class cQuestSvReqDecideDeliveryItem;
class cQuestSvReqEndContentsPlayEnd;
class cQuestSvReqEndDistributionQuestCancel;
class cQuestSvReqGetActiveQuest;
class cQuestSvReqGetAreaBonusList;
class cQuestSvReqGetAreaInfoList;
class cQuestSvReqGetAreaMasterInfo;
class cQuestSvReqGetAreaQuestInfoList;
class cQuestSvReqGetClanQuestList;
class cQuestSvReqGetCycleContentsBorderRewardList;
class cQuestSvReqGetCycleContentsNewsList;
class cQuestSvReqGetCycleContentsNowPointList;
class cQuestSvReqGetCycleContentsPointList;
class cQuestSvReqGetCycleContentsRankingList;
class cQuestSvReqGetCycleContentsRankingRewardList;
class cQuestSvReqGetCycleContentsStateList;
class cQuestSvReqGetEndContentsGroup;
class cQuestSvReqGetLightQuestList;
class cQuestSvReqGetMainQuestCompleteInfo;
class cQuestSvReqGetMainQuestList;
class cQuestSvReqGetPartyQuestProgressInfo;
class cQuestSvReqGetPawnQuestList;
class cQuestSvReqGetQuestCompleteList;
class cQuestSvReqGetQuestDetailList;
class cQuestSvReqGetQuestLayoutFlag;
class cQuestSvReqGetQuestListInfo;
class cQuestSvReqGetQuestPartyBonusList;
class cQuestSvReqGetRankingDataRankByQuestScheduleId;
class cQuestSvReqGetRecommendedQuestInfoList;
class cQuestSvReqGetSetQuestInfoList;
class cQuestSvReqGetSetQuestList;
class cQuestSvReqGetSetQuestOpenDateList;
class cQuestSvReqGetTimeLimitedQuestList;
class cQuestSvReqGetTutorialQuestList;
class cQuestSvReqGetWorldManageQuestList;
class cQuestSvReqGpCompleteLightQuestList;
class cQuestSvReqLeaderQuestProgress;
class cQuestSvReqQuestCancel;
class cQuestSvReqQuestCompleteFlagClear;
class cQuestSvReqQuestOrder;
class cQuestSvReqQuestProgress;
class cQuestSvReqSendLeaderQuestOrderConditionInfo;
class cQuestSvReqSendLeaderWaitOrderQuestList;
class cQuestSvReqSetActiveQuest;
class cQuestSvReqStartQuestTime;
class cQuestSvRequest;

// Type aliases from DWARF
using CommonU32Vec = MtTypedArray<CDataCommonU32>;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using OrderConditionInfoVec = MtTypedArray<CDataOrderConditionInfo>;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class cQuestSvRequest : public MtObject
{
public:
    enum R0
    {
        R0_NONE = 0,
        R0_REQUEST = 1,
        R0_WAIT_RESULT = 2,
        R0_END = 3,
    };
public:
    class MyDTI;
public:
    using PCallbackFunc = void(MtObject::*)(u32);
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
    virtual u32 getComId() const = 0;  // vtable slot 6
    cQuestSvRequest& setFromClass(MtObject* pFrom);
    const MtObject* getFromClass() const;
    cQuestSvRequest& setCallbackFunc(PCallbackFunc pCallbackFunc);
    bool isDelete() const;
    virtual bool isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const;  // vtable slot 7
    bool waitsResult() const;
protected:
    u8 getRno() const;
    cQuestSvRequest& setRno(u8 rno0);
    bool hasFromClass() const;
    bool hasCallbackFunc() const;
    MT_CTSTR getRequestName() const;
public:
    virtual bool serverRequest() const = 0;  // vtable slot 8
    void forceDelete();
    void executeCallbackFuncError();
    virtual void resetParam();  // vtable slot 9
protected:
    virtual void executeCallbackFunc(u32 errorCode);  // vtable slot 10
    void executeRequest();
    void waitResult();
public:
    cQuestSvRequest();
    virtual ~cQuestSvRequest() {}
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void move();  // vtable slot 11
protected:
    u8 mRno0;  // offset: 0x8
    MtObject* mpFromClass;  // offset: 0x10
    PCallbackFunc mpCallbackFunc;  // offset: 0x18
public:
    static MyDTI DTI;
};

class cQuestSvReqCancelActiveQuest : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    nQuest::SCHEDULE_ID getScheduleId() const;
    cQuestSvReqCancelActiveQuest& setScheduleId(nQuest::SCHEDULE_ID scheduleId);
    virtual bool isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const;  // vtable slot 7
    cQuestSvReqCancelActiveQuest();
protected:
    nQuest::SCHEDULE_ID mScheduleId;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqCheckQuestDistribution : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    nQuest::SCHEDULE_ID getScheduleId() const;
    cQuestSvReqCheckQuestDistribution& setScheduleId(nQuest::SCHEDULE_ID);
    virtual bool isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const;  // vtable slot 7
    cQuestSvReqCheckQuestDistribution();
protected:
    nQuest::SCHEDULE_ID mScheduleId;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqCycleContentsPlayEnd : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
public:
    static MyDTI DTI;
};

class cQuestSvReqDebugMainQuestJump : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    u32 getQuestId() const;
    cQuestSvReqDebugMainQuestJump& setQuestId(u32);
    cQuestSvReqDebugMainQuestJump();
protected:
    u32 mQuestId;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqDebugQuestForceProgress : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    nQuest::SCHEDULE_ID getScheduleId() const;
    cQuestSvReqDebugQuestForceProgress& setScheduleId(nQuest::SCHEDULE_ID);
    virtual bool isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const;  // vtable slot 7
    u32 getProcessNo() const;
    cQuestSvReqDebugQuestForceProgress& setProcessNo(u32);
    cQuestSvReqDebugQuestForceProgress();
protected:
    nQuest::SCHEDULE_ID mScheduleId;  // offset: 0x28
    u32 mProcessNo;  // offset: 0x38
public:
    static MyDTI DTI;
};

class cQuestSvReqDebugQuestReset : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    u32 getQuestId() const;
    cQuestSvReqDebugQuestReset& setQuestId(u32);
    cQuestSvReqDebugQuestReset();
protected:
    u32 mQuestId;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqDebugQuestResetAll : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    nQuest::SV_QUEST_TYPE getQuestType() const;
    cQuestSvReqDebugQuestResetAll& setQuestType(nQuest::SV_QUEST_TYPE);
    cQuestSvReqDebugQuestResetAll();
protected:
    nQuest::SV_QUEST_TYPE mQuestType;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqDecideDeliveryItem : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    nQuest::SCHEDULE_ID getScheduleId() const;
    cQuestSvReqDecideDeliveryItem& setScheduleId(nQuest::SCHEDULE_ID scheduleId);
    virtual bool isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const;  // vtable slot 7
    cQuestSvReqDecideDeliveryItem();
protected:
    nQuest::SCHEDULE_ID mScheduleId;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqEndContentsPlayEnd : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
public:
    static MyDTI DTI;
};

class cQuestSvReqEndDistributionQuestCancel : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
public:
    static MyDTI DTI;
};

class cQuestSvReqGetActiveQuest : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
public:
    static MyDTI DTI;
};

class cQuestSvReqGetAreaBonusList : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
public:
    static MyDTI DTI;
};

class cQuestSvReqGetAreaInfoList : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
public:
    static MyDTI DTI;
};

class cQuestSvReqGetAreaMasterInfo : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    u32 getAreaNo() const;
    cQuestSvReqGetAreaMasterInfo& setAreaNo(u32);
    cQuestSvReqGetAreaMasterInfo();
protected:
    u32 mAreaNo;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqGetAreaQuestInfoList : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    u32 getAreaNo() const;
    cQuestSvReqGetAreaQuestInfoList& setAreaNo(u32 x);
    cQuestSvReqGetAreaQuestInfoList();
protected:
    u32 mAreaNo;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqGetClanQuestList : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    u32 getBoardId() const;
    cQuestSvReqGetClanQuestList& setBoardId(u32);
    cQuestSvReqGetClanQuestList();
protected:
    u32 mBoardId;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqGetCycleContentsBorderRewardList : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    nQuest::SCHEDULE_ID getScheduleId() const;
    cQuestSvReqGetCycleContentsBorderRewardList& setScheduleId(nQuest::SCHEDULE_ID scheduleId);
    virtual bool isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const;  // vtable slot 7
protected:
    virtual void executeCallbackFunc(u32 errorCode);  // vtable slot 10
public:
    cQuestSvReqGetCycleContentsBorderRewardList();
protected:
    nQuest::SCHEDULE_ID mScheduleId;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqGetCycleContentsNewsList : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
protected:
    virtual void executeCallbackFunc(u32 errorCode);  // vtable slot 10
public:
    static MyDTI DTI;
};

class cQuestSvReqGetCycleContentsNowPointList : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    nQuest::SCHEDULE_ID getScheduleId() const;
    cQuestSvReqGetCycleContentsNowPointList& setScheduleId(nQuest::SCHEDULE_ID);
    virtual bool isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const;  // vtable slot 7
    cQuestSvReqGetCycleContentsNowPointList();
protected:
    nQuest::SCHEDULE_ID mScheduleId;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqGetCycleContentsPointList : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    nQuest::SCHEDULE_ID getScheduleId() const;
    cQuestSvReqGetCycleContentsPointList& setScheduleId(nQuest::SCHEDULE_ID scheduleId);
    virtual bool isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const;  // vtable slot 7
    cQuestSvReqGetCycleContentsPointList();
protected:
    nQuest::SCHEDULE_ID mScheduleId;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqGetCycleContentsRankingList : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    u32 getId() const;
    cQuestSvReqGetCycleContentsRankingList& setId(u32);
    u32 getRank() const;
    cQuestSvReqGetCycleContentsRankingList& setRank(u32);
    u16 getNum() const;
    cQuestSvReqGetCycleContentsRankingList& setNum(u16);
protected:
    virtual void executeCallbackFunc(u32 errorCode);  // vtable slot 10
public:
    cQuestSvReqGetCycleContentsRankingList();
protected:
    u32 mId;  // offset: 0x28
    u32 mRank;  // offset: 0x2c
    u16 mNum;  // offset: 0x30
public:
    static MyDTI DTI;
};

class cQuestSvReqGetCycleContentsRankingRewardList : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    nQuest::SCHEDULE_ID getScheduleId() const;
    cQuestSvReqGetCycleContentsRankingRewardList& setScheduleId(nQuest::SCHEDULE_ID scheduleId);
    virtual bool isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const;  // vtable slot 7
protected:
    virtual void executeCallbackFunc(u32 errorCode);  // vtable slot 10
public:
    cQuestSvReqGetCycleContentsRankingRewardList();
protected:
    nQuest::SCHEDULE_ID mScheduleId;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqGetCycleContentsStateList : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
public:
    static MyDTI DTI;
};

class cQuestSvReqGetEndContentsGroup : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
public:
    static MyDTI DTI;
};

class cQuestSvReqGetLightQuestList : public cQuestSvRequest
{
    friend class cLightQuestManager;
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    u32 getBoardId() const;
    cQuestSvReqGetLightQuestList& setBoardId(u32 x);
    cQuestSvReqGetLightQuestList();
protected:
    u32 mBoardId;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqGetMainQuestCompleteInfo : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
public:
    static MyDTI DTI;
};

class cQuestSvReqGetMainQuestList : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
public:
    static MyDTI DTI;
};

class cQuestSvReqGetPartyQuestProgressInfo : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
public:
    static MyDTI DTI;
};

class cQuestSvReqGetPawnQuestList : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
public:
    static MyDTI DTI;
};

class cQuestSvReqGetQuestCompleteList : public cQuestSvRequest
{
    friend class sQuestManagerExt;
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    nQuest::SV_QUEST_TYPE getQuestType() const;
    cQuestSvReqGetQuestCompleteList& setQuestType(nQuest::SV_QUEST_TYPE x);
    cQuestSvReqGetQuestCompleteList();
protected:
    nQuest::SV_QUEST_TYPE mQuestType;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqGetQuestDetailList : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    nQuest::SCHEDULE_ID getScheduleId() const;
    cQuestSvReqGetQuestDetailList& setScheduleId(nQuest::SCHEDULE_ID);
    virtual bool isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const;  // vtable slot 7
    cQuestSvReqGetQuestDetailList();
protected:
    nQuest::SCHEDULE_ID mScheduleId;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqGetQuestLayoutFlag : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    u32 getQuestLayoutFlagNo() const;
    cQuestSvReqGetQuestLayoutFlag& setQuestLayoutFlagNo(u32);
    cQuestSvReqGetQuestLayoutFlag();
protected:
    u32 mQuestLayoutFlagNo;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqGetQuestListInfo : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
public:
    static MyDTI DTI;
};

class cQuestSvReqGetQuestPartyBonusList : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
protected:
    virtual void executeCallbackFunc(u32 errorCode);  // vtable slot 10
public:
    static MyDTI DTI;
};

class cQuestSvReqGetRankingDataRankByQuestScheduleId : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    nQuest::SCHEDULE_ID getScheduleId() const;
    cQuestSvReqGetRankingDataRankByQuestScheduleId& setScheduleId(nQuest::SCHEDULE_ID scheduleId);
    virtual bool isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const;  // vtable slot 7
    u32 getRank() const;
    cQuestSvReqGetRankingDataRankByQuestScheduleId& setRank(u32);
    u16 getNum() const;
    cQuestSvReqGetRankingDataRankByQuestScheduleId& setNum(u16);
protected:
    virtual void executeCallbackFunc(u32 errorCode);  // vtable slot 10
public:
    cQuestSvReqGetRankingDataRankByQuestScheduleId();
protected:
    nQuest::SCHEDULE_ID mScheduleId;  // offset: 0x28
    u32 mRank;  // offset: 0x38
    u16 mNum;  // offset: 0x3c
public:
    static MyDTI DTI;
};

class cQuestSvReqGetRecommendedQuestInfoList : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
protected:
    virtual void executeCallbackFunc(u32 errorCode);  // vtable slot 10
public:
    static MyDTI DTI;
};

class cQuestSvReqGetSetQuestInfoList : public cQuestSvRequest
{
    friend class uGUINewspaper;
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    u32 getAreaNo() const;
    cQuestSvReqGetSetQuestInfoList& setAreaNo(u32 x);
    cQuestSvReqGetSetQuestInfoList();
protected:
    virtual void executeCallbackFunc(u32 errorCode);  // vtable slot 10
protected:
    u32 mAreaNo;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqGetSetQuestList : public cQuestSvRequest
{
    friend class cSetQuestManager;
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    u32 getAreaNo() const;
    cQuestSvReqGetSetQuestList& setAreaNo(u32 x);
    cQuestSvReqGetSetQuestList();
protected:
    u32 mAreaNo;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqGetSetQuestOpenDateList : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
protected:
    virtual void executeCallbackFunc(u32 errorCode);  // vtable slot 10
public:
    static MyDTI DTI;
};

class cQuestSvReqGetTimeLimitedQuestList : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
public:
    static MyDTI DTI;
};

class cQuestSvReqGetTutorialQuestList : public cQuestSvRequest
{
    friend class cTutorialQuestManager;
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    u32 getStageNo() const;
    cQuestSvReqGetTutorialQuestList& setStageNo(u32 x);
    cQuestSvReqGetTutorialQuestList();
protected:
    u32 mStageNo;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqGetWorldManageQuestList : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
public:
    static MyDTI DTI;
};

class cQuestSvReqGpCompleteLightQuestList : public cQuestSvRequest
{
    friend class cLightQuestManager;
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    u32 getBoardId() const;
    cQuestSvReqGpCompleteLightQuestList& setBoardId(u32 x);
    cQuestSvReqGpCompleteLightQuestList();
protected:
    u32 mBoardId;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqLeaderQuestProgress : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    nQuest::SCHEDULE_ID getScheduleId() const;
    cQuestSvReqLeaderQuestProgress& setScheduleId(nQuest::SCHEDULE_ID scheduleId);
    virtual bool isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const;  // vtable slot 7
    u16 getProcessNo() const;
    cQuestSvReqLeaderQuestProgress& setProcessNo(u16 x);
    u16 getBlockNo() const;
    cQuestSvReqLeaderQuestProgress& setBlockNo(u16 x);
    cQuestSvReqLeaderQuestProgress();
protected:
    nQuest::SCHEDULE_ID mScheduleId;  // offset: 0x28
    u16 mProcessNo;  // offset: 0x38
    u16 mBlockNo;  // offset: 0x3a
public:
    static MyDTI DTI;
};

class cQuestSvReqQuestCancel : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    nQuest::SCHEDULE_ID getScheduleId() const;
    cQuestSvReqQuestCancel& setScheduleId(nQuest::SCHEDULE_ID scheduleId);
    virtual bool isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const;  // vtable slot 7
    virtual void resetParam();  // vtable slot 9
    cQuestSvReqQuestCancel();
protected:
    nQuest::SCHEDULE_ID mScheduleId;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqQuestCompleteFlagClear : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    nQuest::SCHEDULE_ID getScheduleId() const;
    cQuestSvReqQuestCompleteFlagClear& setScheduleId(nQuest::SCHEDULE_ID scheduleId);
    virtual bool isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const;  // vtable slot 7
protected:
    nQuest::SCHEDULE_ID mScheduleId;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqQuestOrder : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    nQuest::SCHEDULE_ID getScheduleId() const;
    cQuestSvReqQuestOrder& setScheduleId(nQuest::SCHEDULE_ID scheduleId);
    virtual bool isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const;  // vtable slot 7
    cQuestSvReqQuestOrder();
protected:
    nQuest::SCHEDULE_ID mScheduleId;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqQuestProgress : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    nQuest::SCHEDULE_ID getScheduleId() const;
    cQuestSvReqQuestProgress& setScheduleId(nQuest::SCHEDULE_ID scheduleId);
    virtual bool isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const;  // vtable slot 7
    u32 getProcessNo() const;
    cQuestSvReqQuestProgress& setProcessNo(u32 x);
    u32 getCharacterId() const;
    cQuestSvReqQuestProgress& setCharacterId(u32 x);
    virtual void resetParam();  // vtable slot 9
    cQuestSvReqQuestProgress();
protected:
    nQuest::SCHEDULE_ID mScheduleId;  // offset: 0x28
    u32 mProcessNo;  // offset: 0x38
    u32 mCharacterId;  // offset: 0x3c
public:
    static MyDTI DTI;
};

class cQuestSvReqSendLeaderQuestOrderConditionInfo : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    OrderConditionInfoVec& getOrderConditionInfoList();
    virtual ~cQuestSvReqSendLeaderQuestOrderConditionInfo();
private:
    OrderConditionInfoVec mOrderConditionInfoList;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqSendLeaderWaitOrderQuestList : public cQuestSvRequest
{
    friend class sQuestManagerExt;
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    CommonU32Vec& getScheduleIdList();
    virtual ~cQuestSvReqSendLeaderWaitOrderQuestList();
private:
    CommonU32Vec mScheduleIdList;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqSetActiveQuest : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
    nQuest::SCHEDULE_ID getScheduleId() const;
    cQuestSvReqSetActiveQuest& setScheduleId(nQuest::SCHEDULE_ID scheduleId);
    virtual bool isScheduleIdSame(nQuest::SCHEDULE_ID scheduleId) const;  // vtable slot 7
    cQuestSvReqSetActiveQuest();
protected:
    nQuest::SCHEDULE_ID mScheduleId;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cQuestSvReqStartQuestTime : public cQuestSvRequest
{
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
    virtual u32 getComId() const;  // vtable slot 6
    virtual bool serverRequest() const;  // vtable slot 8
public:
    static MyDTI DTI;
};

inline void* cQuestSvReqCancelActiveQuest::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqCheckQuestDistribution::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqCycleContentsPlayEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqDebugMainQuestJump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqDebugQuestForceProgress::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqDebugQuestReset::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqDebugQuestResetAll::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvReqDebugQuestResetAll::cQuestSvReqDebugQuestResetAll() {
    this->mQuestType = static_cast<nQuest::SV_QUEST_TYPE>(0);
}

inline void* cQuestSvReqDecideDeliveryItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqEndContentsPlayEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqEndDistributionQuestCancel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqGetActiveQuest::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqGetAreaBonusList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqGetAreaInfoList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqGetAreaMasterInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvReqGetAreaMasterInfo::cQuestSvReqGetAreaMasterInfo() {
    this->mAreaNo = 0;
}

inline void* cQuestSvReqGetAreaQuestInfoList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvReqGetAreaQuestInfoList::cQuestSvReqGetAreaQuestInfoList() {
    this->mAreaNo = 0;
}

inline void* cQuestSvReqGetClanQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvReqGetClanQuestList::cQuestSvReqGetClanQuestList() {
    this->mBoardId = 0;
}

inline void* cQuestSvReqGetCycleContentsBorderRewardList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqGetCycleContentsNewsList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqGetCycleContentsNowPointList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqGetCycleContentsPointList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqGetCycleContentsRankingList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvReqGetCycleContentsRankingList::cQuestSvReqGetCycleContentsRankingList() {
    this->mId = 1;
    this->mRank = 1;
    this->mNum = 50;
}

inline void* cQuestSvReqGetCycleContentsRankingRewardList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqGetCycleContentsStateList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqGetEndContentsGroup::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqGetLightQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvReqGetLightQuestList::cQuestSvReqGetLightQuestList() {
    this->mBoardId = 0;
}

inline void* cQuestSvReqGetMainQuestCompleteInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqGetMainQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqGetPartyQuestProgressInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqGetPawnQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqGetQuestCompleteList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvReqGetQuestCompleteList::cQuestSvReqGetQuestCompleteList() {
    this->mQuestType = static_cast<nQuest::SV_QUEST_TYPE>(0);
}

inline void* cQuestSvReqGetQuestDetailList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqGetQuestLayoutFlag::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvReqGetQuestLayoutFlag::cQuestSvReqGetQuestLayoutFlag() {
    this->mQuestLayoutFlagNo = 0;
}

inline void* cQuestSvReqGetQuestListInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqGetQuestPartyBonusList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqGetRankingDataRankByQuestScheduleId::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqGetRecommendedQuestInfoList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqGetSetQuestInfoList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvReqGetSetQuestInfoList::cQuestSvReqGetSetQuestInfoList() {
    this->mAreaNo = 0;
}

inline void* cQuestSvReqGetSetQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvReqGetSetQuestList::cQuestSvReqGetSetQuestList() {
    this->mAreaNo = 0;
}

inline void* cQuestSvReqGetSetQuestOpenDateList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqGetTimeLimitedQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqGetTutorialQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvReqGetTutorialQuestList::cQuestSvReqGetTutorialQuestList() {
    this->mStageNo = 0;
}

inline void* cQuestSvReqGetWorldManageQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqGpCompleteLightQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvReqGpCompleteLightQuestList::cQuestSvReqGpCompleteLightQuestList() {
    this->mBoardId = 0;
}

inline void* cQuestSvReqLeaderQuestProgress::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqQuestCancel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqQuestCompleteFlagClear::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqQuestOrder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqQuestProgress::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqSendLeaderQuestOrderConditionInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqSendLeaderWaitOrderQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqSetActiveQuest::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvReqStartQuestTime::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestSvRequest::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvRequest::cQuestSvRequest() {
    this->mRno0 = 0;
    this->mpCallbackFunc = static_cast<cQuestSvRequest::PCallbackFunc>(0);
    this->mpFromClass = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline cQuestSvReqCancelActiveQuest::cQuestSvReqCancelActiveQuest() : mScheduleId(nQuest::INVALID_SCHEDULE_ID) {
}

inline void* cQuestSvReqCancelActiveQuest::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqCancelActiveQuest::DTI)->memAlloc(sz, align, ::cQuestSvReqCancelActiveQuest::DTI.getID());
}

inline cQuestSvReqCancelActiveQuest& cQuestSvReqCancelActiveQuest::setScheduleId(nQuest::SCHEDULE_ID scheduleId) {
    mScheduleId = scheduleId;
    return *this;
}

inline cQuestSvReqCheckQuestDistribution::cQuestSvReqCheckQuestDistribution() : mScheduleId(nQuest::INVALID_SCHEDULE_ID) {
}

inline MtAllocator* cQuestSvReqCheckQuestDistribution::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqCheckQuestDistribution::DTI);
}

inline void* cQuestSvReqCheckQuestDistribution::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cQuestSvReqCheckQuestDistribution::DTI.::MtDTI::getID());
}

inline cQuestSvReqDebugMainQuestJump::cQuestSvReqDebugMainQuestJump() : mQuestId(nQuest::INVALID_QUEST_ID) {
}

inline MtAllocator* cQuestSvReqDebugMainQuestJump::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqDebugMainQuestJump::DTI);
}

inline void* cQuestSvReqDebugMainQuestJump::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cQuestSvReqDebugMainQuestJump::DTI.::MtDTI::getID());
}

inline cQuestSvReqDebugQuestForceProgress::cQuestSvReqDebugQuestForceProgress() : mScheduleId(nQuest::INVALID_SCHEDULE_ID), mProcessNo(0) {
}

inline MtAllocator* cQuestSvReqDebugQuestForceProgress::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqDebugQuestForceProgress::DTI);
}

inline void* cQuestSvReqDebugQuestForceProgress::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cQuestSvReqDebugQuestForceProgress::DTI.::MtDTI::getID());
}

inline cQuestSvReqDebugQuestReset::cQuestSvReqDebugQuestReset() : mQuestId(nQuest::INVALID_QUEST_ID) {
}

inline MtAllocator* cQuestSvReqDebugQuestReset::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqDebugQuestReset::DTI);
}

inline void* cQuestSvReqDebugQuestReset::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cQuestSvReqDebugQuestReset::DTI.::MtDTI::getID());
}

inline cQuestSvReqDecideDeliveryItem::cQuestSvReqDecideDeliveryItem() : mScheduleId(nQuest::INVALID_SCHEDULE_ID) {
}

inline void* cQuestSvReqDecideDeliveryItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqDecideDeliveryItem::DTI)->memAlloc(sz, align, ::cQuestSvReqDecideDeliveryItem::DTI.getID());
}

inline cQuestSvReqGetCycleContentsBorderRewardList::cQuestSvReqGetCycleContentsBorderRewardList() : mScheduleId(0u) {
}

inline void* cQuestSvReqGetCycleContentsBorderRewardList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetCycleContentsBorderRewardList::DTI)->memAlloc(sz, align, ::cQuestSvReqGetCycleContentsBorderRewardList::DTI.::MtDTI::getID());
}

inline cQuestSvReqGetCycleContentsBorderRewardList& cQuestSvReqGetCycleContentsBorderRewardList::setScheduleId(nQuest::SCHEDULE_ID scheduleId) {
    mScheduleId = scheduleId;
    return *this;
}

inline cQuestSvReqGetCycleContentsNowPointList::cQuestSvReqGetCycleContentsNowPointList() : mScheduleId(nQuest::INVALID_SCHEDULE_ID) {
}

inline MtAllocator* cQuestSvReqGetCycleContentsNowPointList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetCycleContentsNowPointList::DTI);
}

inline void* cQuestSvReqGetCycleContentsNowPointList::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cQuestSvReqGetCycleContentsNowPointList::DTI.::MtDTI::getID());
}

inline cQuestSvReqGetCycleContentsPointList::cQuestSvReqGetCycleContentsPointList() : mScheduleId(nQuest::INVALID_SCHEDULE_ID) {
}

inline void* cQuestSvReqGetCycleContentsPointList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetCycleContentsPointList::DTI)->memAlloc(sz, align, ::cQuestSvReqGetCycleContentsPointList::DTI.getID());
}

inline cQuestSvReqGetCycleContentsPointList& cQuestSvReqGetCycleContentsPointList::setScheduleId(nQuest::SCHEDULE_ID scheduleId) {
    mScheduleId = scheduleId;
    return *this;
}

inline cQuestSvReqGetCycleContentsRankingRewardList::cQuestSvReqGetCycleContentsRankingRewardList() : mScheduleId(0u) {
}

inline void* cQuestSvReqGetCycleContentsRankingRewardList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetCycleContentsRankingRewardList::DTI)->memAlloc(sz, align, ::cQuestSvReqGetCycleContentsRankingRewardList::DTI.::MtDTI::getID());
}

inline cQuestSvReqGetCycleContentsRankingRewardList& cQuestSvReqGetCycleContentsRankingRewardList::setScheduleId(nQuest::SCHEDULE_ID scheduleId) {
    mScheduleId = scheduleId;
    return *this;
}

inline cQuestSvReqGetQuestDetailList::cQuestSvReqGetQuestDetailList() : mScheduleId(nQuest::INVALID_SCHEDULE_ID) {
}

inline MtAllocator* cQuestSvReqGetQuestDetailList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetQuestDetailList::DTI);
}

inline void* cQuestSvReqGetQuestDetailList::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cQuestSvReqGetQuestDetailList::DTI.::MtDTI::getID());
}

inline cQuestSvReqGetRankingDataRankByQuestScheduleId::cQuestSvReqGetRankingDataRankByQuestScheduleId() : mScheduleId(nQuest::INVALID_SCHEDULE_ID), mRank(1u), mNum(50u) {
}

inline void* cQuestSvReqGetRankingDataRankByQuestScheduleId::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetRankingDataRankByQuestScheduleId::DTI)->memAlloc(sz, align, ::cQuestSvReqGetRankingDataRankByQuestScheduleId::DTI.getID());
}

inline cQuestSvReqGetRankingDataRankByQuestScheduleId& cQuestSvReqGetRankingDataRankByQuestScheduleId::setScheduleId(nQuest::SCHEDULE_ID scheduleId) {
    mScheduleId = scheduleId;
    return *this;
}

inline cQuestSvReqLeaderQuestProgress::cQuestSvReqLeaderQuestProgress() : mScheduleId(0u), mProcessNo(0), mBlockNo(0) {
}

inline void* cQuestSvReqLeaderQuestProgress::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqLeaderQuestProgress::DTI)->memAlloc(sz, align, ::cQuestSvReqLeaderQuestProgress::DTI.::MtDTI::getID());
}

inline cQuestSvReqLeaderQuestProgress& cQuestSvReqLeaderQuestProgress::setBlockNo(u16 x) {
    mBlockNo = x;
    return *this;
}

inline cQuestSvReqLeaderQuestProgress& cQuestSvReqLeaderQuestProgress::setProcessNo(u16 x) {
    mProcessNo = x;
    return *this;
}

inline cQuestSvReqLeaderQuestProgress& cQuestSvReqLeaderQuestProgress::setScheduleId(nQuest::SCHEDULE_ID scheduleId) {
    mScheduleId = scheduleId;
    return *this;
}

inline cQuestSvReqQuestCancel::cQuestSvReqQuestCancel() : mScheduleId(nQuest::INVALID_SCHEDULE_ID) {
}

inline void* cQuestSvReqQuestCancel::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqQuestCancel::DTI)->memAlloc(sz, align, ::cQuestSvReqQuestCancel::DTI.getID());
}

inline cQuestSvReqQuestCancel& cQuestSvReqQuestCancel::setScheduleId(nQuest::SCHEDULE_ID scheduleId) {
    mScheduleId = scheduleId;
    return *this;
}

inline cQuestSvReqQuestCompleteFlagClear& cQuestSvReqQuestCompleteFlagClear::setScheduleId(nQuest::SCHEDULE_ID scheduleId) {
    mScheduleId = scheduleId;
    return *this;
}

inline cQuestSvReqQuestOrder::cQuestSvReqQuestOrder() : mScheduleId(nQuest::INVALID_SCHEDULE_ID) {
}

inline void* cQuestSvReqQuestOrder::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqQuestOrder::DTI)->memAlloc(sz, align, ::cQuestSvReqQuestOrder::DTI.getID());
}

inline cQuestSvReqQuestOrder& cQuestSvReqQuestOrder::setScheduleId(nQuest::SCHEDULE_ID scheduleId) {
    mScheduleId = scheduleId;
    return *this;
}

inline cQuestSvReqQuestProgress::cQuestSvReqQuestProgress() : mScheduleId(nQuest::INVALID_SCHEDULE_ID), mProcessNo(0u), mCharacterId(0u) {
}

inline void* cQuestSvReqQuestProgress::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqQuestProgress::DTI)->memAlloc(sz, align, ::cQuestSvReqQuestProgress::DTI.getID());
}

inline cQuestSvReqQuestProgress& cQuestSvReqQuestProgress::setCharacterId(u32 x) {
    mCharacterId = x;
    return *this;
}

inline cQuestSvReqQuestProgress& cQuestSvReqQuestProgress::setProcessNo(u32 x) {
    mProcessNo = x;
    return *this;
}

inline cQuestSvReqQuestProgress& cQuestSvReqQuestProgress::setScheduleId(nQuest::SCHEDULE_ID scheduleId) {
    mScheduleId = scheduleId;
    return *this;
}

inline OrderConditionInfoVec& cQuestSvReqSendLeaderQuestOrderConditionInfo::getOrderConditionInfoList() {
    return mOrderConditionInfoList;
}

inline cQuestSvReqSetActiveQuest::cQuestSvReqSetActiveQuest() : mScheduleId(nQuest::INVALID_SCHEDULE_ID) {
}

inline void* cQuestSvReqSetActiveQuest::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqSetActiveQuest::DTI)->memAlloc(sz, align, ::cQuestSvReqSetActiveQuest::DTI.getID());
}

inline cQuestSvReqSetActiveQuest& cQuestSvReqSetActiveQuest::setScheduleId(nQuest::SCHEDULE_ID scheduleId) {
    mScheduleId = scheduleId;
    return *this;
}

inline bool cQuestSvRequest::hasCallbackFunc() const {
    return mpCallbackFunc != nullptr;
}

inline bool cQuestSvRequest::hasFromClass() const {
    return mpFromClass != nullptr;
}

inline void cQuestSvReqCancelActiveQuest::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqCancelActiveQuest::DTI)->memFree(p_addr);
}

inline void cQuestSvReqCheckQuestDistribution::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqCheckQuestDistribution::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqCycleContentsPlayEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqCycleContentsPlayEnd::DTI)->memAlloc(sz, align, ::cQuestSvReqCycleContentsPlayEnd::DTI.::MtDTI::getID());
}

inline void cQuestSvReqCycleContentsPlayEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqCycleContentsPlayEnd::DTI)->memFree(p_addr);
}

inline void cQuestSvReqDebugMainQuestJump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqDebugMainQuestJump::DTI)->memFree(p_addr);
}

inline void cQuestSvReqDebugQuestForceProgress::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqDebugQuestForceProgress::DTI)->memFree(p_addr);
}

inline void cQuestSvReqDebugQuestReset::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqDebugQuestReset::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqDebugQuestResetAll::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqDebugQuestResetAll::DTI)->memAlloc(sz, align, ::cQuestSvReqDebugQuestResetAll::DTI.::MtDTI::getID());
}

inline void cQuestSvReqDebugQuestResetAll::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqDebugQuestResetAll::DTI)->memFree(p_addr);
}

inline void cQuestSvReqDecideDeliveryItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqDecideDeliveryItem::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqEndContentsPlayEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqEndContentsPlayEnd::DTI)->memAlloc(sz, align, ::cQuestSvReqEndContentsPlayEnd::DTI.::MtDTI::getID());
}

inline void cQuestSvReqEndContentsPlayEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqEndContentsPlayEnd::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqEndDistributionQuestCancel::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqEndDistributionQuestCancel::DTI)->memAlloc(sz, align, ::cQuestSvReqEndDistributionQuestCancel::DTI.::MtDTI::getID());
}

inline void cQuestSvReqEndDistributionQuestCancel::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqEndDistributionQuestCancel::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetActiveQuest::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetActiveQuest::DTI)->memAlloc(sz, align, ::cQuestSvReqGetActiveQuest::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetActiveQuest::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetActiveQuest::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetAreaBonusList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetAreaBonusList::DTI)->memAlloc(sz, align, ::cQuestSvReqGetAreaBonusList::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetAreaBonusList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetAreaBonusList::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetAreaInfoList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetAreaInfoList::DTI)->memAlloc(sz, align, ::cQuestSvReqGetAreaInfoList::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetAreaInfoList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetAreaInfoList::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetAreaMasterInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetAreaMasterInfo::DTI)->memAlloc(sz, align, ::cQuestSvReqGetAreaMasterInfo::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetAreaMasterInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetAreaMasterInfo::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetAreaQuestInfoList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetAreaQuestInfoList::DTI)->memAlloc(sz, align, ::cQuestSvReqGetAreaQuestInfoList::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetAreaQuestInfoList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetAreaQuestInfoList::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetClanQuestList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetClanQuestList::DTI)->memAlloc(sz, align, ::cQuestSvReqGetClanQuestList::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetClanQuestList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetClanQuestList::DTI)->memFree(p_addr);
}

inline void cQuestSvReqGetCycleContentsBorderRewardList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetCycleContentsBorderRewardList::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetCycleContentsNewsList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetCycleContentsNewsList::DTI)->memAlloc(sz, align, ::cQuestSvReqGetCycleContentsNewsList::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetCycleContentsNewsList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetCycleContentsNewsList::DTI)->memFree(p_addr);
}

inline void cQuestSvReqGetCycleContentsNowPointList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetCycleContentsNowPointList::DTI)->memFree(p_addr);
}

inline void cQuestSvReqGetCycleContentsPointList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetCycleContentsPointList::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetCycleContentsRankingList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetCycleContentsRankingList::DTI)->memAlloc(sz, align, ::cQuestSvReqGetCycleContentsRankingList::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetCycleContentsRankingList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetCycleContentsRankingList::DTI)->memFree(p_addr);
}

inline void cQuestSvReqGetCycleContentsRankingRewardList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetCycleContentsRankingRewardList::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetCycleContentsStateList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetCycleContentsStateList::DTI)->memAlloc(sz, align, ::cQuestSvReqGetCycleContentsStateList::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetCycleContentsStateList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetCycleContentsStateList::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetEndContentsGroup::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetEndContentsGroup::DTI)->memAlloc(sz, align, ::cQuestSvReqGetEndContentsGroup::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetEndContentsGroup::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetEndContentsGroup::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetLightQuestList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetLightQuestList::DTI)->memAlloc(sz, align, ::cQuestSvReqGetLightQuestList::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetLightQuestList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetLightQuestList::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetMainQuestCompleteInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetMainQuestCompleteInfo::DTI)->memAlloc(sz, align, ::cQuestSvReqGetMainQuestCompleteInfo::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetMainQuestCompleteInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetMainQuestCompleteInfo::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetMainQuestList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetMainQuestList::DTI)->memAlloc(sz, align, ::cQuestSvReqGetMainQuestList::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetMainQuestList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetMainQuestList::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetPartyQuestProgressInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetPartyQuestProgressInfo::DTI)->memAlloc(sz, align, ::cQuestSvReqGetPartyQuestProgressInfo::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetPartyQuestProgressInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetPartyQuestProgressInfo::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetPawnQuestList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetPawnQuestList::DTI)->memAlloc(sz, align, ::cQuestSvReqGetPawnQuestList::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetPawnQuestList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetPawnQuestList::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetQuestCompleteList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetQuestCompleteList::DTI)->memAlloc(sz, align, ::cQuestSvReqGetQuestCompleteList::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetQuestCompleteList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetQuestCompleteList::DTI)->memFree(p_addr);
}

inline void cQuestSvReqGetQuestDetailList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetQuestDetailList::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetQuestLayoutFlag::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetQuestLayoutFlag::DTI)->memAlloc(sz, align, ::cQuestSvReqGetQuestLayoutFlag::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetQuestLayoutFlag::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetQuestLayoutFlag::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetQuestListInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetQuestListInfo::DTI)->memAlloc(sz, align, ::cQuestSvReqGetQuestListInfo::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetQuestListInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetQuestListInfo::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetQuestPartyBonusList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetQuestPartyBonusList::DTI)->memAlloc(sz, align, ::cQuestSvReqGetQuestPartyBonusList::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetQuestPartyBonusList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetQuestPartyBonusList::DTI)->memFree(p_addr);
}

inline void cQuestSvReqGetRankingDataRankByQuestScheduleId::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetRankingDataRankByQuestScheduleId::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetRecommendedQuestInfoList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetRecommendedQuestInfoList::DTI)->memAlloc(sz, align, ::cQuestSvReqGetRecommendedQuestInfoList::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetRecommendedQuestInfoList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetRecommendedQuestInfoList::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetSetQuestInfoList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetSetQuestInfoList::DTI)->memAlloc(sz, align, ::cQuestSvReqGetSetQuestInfoList::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetSetQuestInfoList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetSetQuestInfoList::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetSetQuestList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetSetQuestList::DTI)->memAlloc(sz, align, ::cQuestSvReqGetSetQuestList::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetSetQuestList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetSetQuestList::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetSetQuestOpenDateList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetSetQuestOpenDateList::DTI)->memAlloc(sz, align, ::cQuestSvReqGetSetQuestOpenDateList::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetSetQuestOpenDateList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetSetQuestOpenDateList::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetTimeLimitedQuestList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetTimeLimitedQuestList::DTI)->memAlloc(sz, align, ::cQuestSvReqGetTimeLimitedQuestList::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetTimeLimitedQuestList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetTimeLimitedQuestList::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetTutorialQuestList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetTutorialQuestList::DTI)->memAlloc(sz, align, ::cQuestSvReqGetTutorialQuestList::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetTutorialQuestList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetTutorialQuestList::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGetWorldManageQuestList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetWorldManageQuestList::DTI)->memAlloc(sz, align, ::cQuestSvReqGetWorldManageQuestList::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGetWorldManageQuestList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGetWorldManageQuestList::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqGpCompleteLightQuestList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqGpCompleteLightQuestList::DTI)->memAlloc(sz, align, ::cQuestSvReqGpCompleteLightQuestList::DTI.::MtDTI::getID());
}

inline void cQuestSvReqGpCompleteLightQuestList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqGpCompleteLightQuestList::DTI)->memFree(p_addr);
}

inline void cQuestSvReqLeaderQuestProgress::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqLeaderQuestProgress::DTI)->memFree(p_addr);
}

inline void cQuestSvReqQuestCancel::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqQuestCancel::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqQuestCompleteFlagClear::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqQuestCompleteFlagClear::DTI)->memAlloc(sz, align, ::cQuestSvReqQuestCompleteFlagClear::DTI.::MtDTI::getID());
}

inline void cQuestSvReqQuestCompleteFlagClear::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqQuestCompleteFlagClear::DTI)->memFree(p_addr);
}

inline void cQuestSvReqQuestOrder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqQuestOrder::DTI)->memFree(p_addr);
}

inline void cQuestSvReqQuestProgress::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqQuestProgress::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqSendLeaderQuestOrderConditionInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqSendLeaderQuestOrderConditionInfo::DTI)->memAlloc(sz, align, ::cQuestSvReqSendLeaderQuestOrderConditionInfo::DTI.::MtDTI::getID());
}

inline void cQuestSvReqSendLeaderQuestOrderConditionInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqSendLeaderQuestOrderConditionInfo::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqSendLeaderWaitOrderQuestList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqSendLeaderWaitOrderQuestList::DTI)->memAlloc(sz, align, ::cQuestSvReqSendLeaderWaitOrderQuestList::DTI.::MtDTI::getID());
}

inline void cQuestSvReqSendLeaderWaitOrderQuestList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqSendLeaderWaitOrderQuestList::DTI)->memFree(p_addr);
}

inline void cQuestSvReqSetActiveQuest::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqSetActiveQuest::DTI)->memFree(p_addr);
}

inline void* cQuestSvReqStartQuestTime::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvReqStartQuestTime::DTI)->memAlloc(sz, align, ::cQuestSvReqStartQuestTime::DTI.::MtDTI::getID());
}

inline void cQuestSvReqStartQuestTime::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvReqStartQuestTime::DTI)->memFree(p_addr);
}
