#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cTalkState.h"
#include "nTalk.h"
#include "sNetworkExt.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class cTalkMsgData;
class cpActionManager;
class cpActionRequest;
class uGUIPawnExpedition;

// Declarations
class cTalkStatePawnExpeditionSally;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cTalkStatePawnExpeditionSally : public cTalkState
{
public:
    enum
    {
        R0_CREATE = 0,
        R0_CHECK = 1,
        R0_DISP = 2,
        R0_SALLY = 3,
        R0_SALLY_MOT = 4,
        R0_MOT_WAIT = 5,
        R0_END = 6,
        R0_ERROR = 7,
    };
    enum
    {
        MOT_KIAI = 0,
        MOT_RIDATU = 1,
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
    void routineCreate();
    void routineCheck();
    void routineDisp();
    void routineSally();
    void routineSallyMot();
    void routineSallyMotWait();
    void routineEnd();
    void routineError();
private:
    void reqPawnParty();
    sNetworkExt::NET_STAT checkRequest();
    bool isReleasePawnParty() const;
    bool isWaitPawn() const;
    bool hasSallyCost() const;
    bool updateGUI();
    bool isSally() const;
    void createWindowText(u32 groupType);
    void actMotion(u32 type);
    bool isEndMotion();
    void vanishPawn();
public:
    cTalkStatePawnExpeditionSally();
    virtual ~cTalkStatePawnExpeditionSally();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
private:
    bool mIsSally;  // offset: 0xf
    cTalkMsgData* mpMsgData;  // offset: 0x10
    cpActionRequest* mpActionRequest;  // offset: 0x18
    cpActionManager* mpActionManager;  // offset: 0x20
    uGUIPawnExpedition* mpGUIPawnExpedition;  // offset: 0x28
    u32 mMyPawnState;  // offset: 0x30
public:
    static MyDTI DTI;
private:
    static const u32 KIAI_MOT_CATE = 8;
    static const u32 KIAI_MOT_NO = 0;
    static const u32 RIDATU_MOT_CATE = 1;
    static const u32 RIDATU_MOT_NO = 25;
};

inline void* cTalkStatePawnExpeditionSally::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cNetGameServer.h"

inline void cTalkStatePawnExpeditionSally::reqPawnParty() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPawnExpeditionGetSallyInfo();
}

inline MtAllocator* cTalkStatePawnExpeditionSally::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStatePawnExpeditionSally::DTI);
}

inline void cTalkStatePawnExpeditionSally::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStatePawnExpeditionSally::DTI)->memFree(p_addr);
}
