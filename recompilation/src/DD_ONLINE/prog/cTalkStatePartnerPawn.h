#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cTalkState.h"
#include "nTalk.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class rGUIMessage;
class rSoundRequest;

// Declarations
class cTalkStatePartnerPawn;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cTalkStatePartnerPawn : public cTalkState
{
public:
    enum
    {
        R0_MENU = 0,
        R0_SELECT = 1,
        R0_TALK = 2,
        R0_PAWN = 3,
        R0_ROOM = 4,
        R0_PRESENT = 5,
        R0_DISMISSAL = 6,
        R0_MESSAGE = 7,
        R0_REWARD = 8,
        R0_GET_REWARD = 9,
        R0_GET_REWARD_EDIT = 10,
        R0_ERROR = 11,
        R1_ROOM_INIT = 0,
        R1_ROOM_MAIN = 1,
        R1_PRESENT_INIT = 0,
        R1_PRESENT_CHECK = 1,
        R1_PRESENT_MAIN = 2,
        R1_PRESENT_SELECT = 3,
        R1_PRESENT_WAIT = 4,
        R1_PRESENT_SUCCESS = 5,
        R1_PRESENT_MESSAGE = 6,
        R1_PRESENT_MOTION = 7,
        R1_PRESENT_GET_LIST = 8,
        R1_GET_REWARD_INIT = 0,
        R1_GET_REWARD_RECEIVE = 1,
        R1_GET_REWARD_MESSAGE = 2,
        R1_GET_REWARD_EDIT_INIT = 0,
        R1_GET_REWARD_EDIT_SELECT = 1,
        R1_GET_REWARD_EDIT_GOOD = 2,
        R1_GET_REWARD_EDIT_NOGOOD = 3,
        R1_GET_REWARD_EDIT_WAIT = 4,
        R1_DISMISSAL_INIT = 0,
        R1_DISMISSAL_SELECT = 1,
        R1_DISMISSAL_WAIT = 2,
    };
    enum
    {
        SELECT_TALK = 0,
        SELECT_PAWN = 1,
        SELECT_ROOM = 2,
        SELECT_PRESENT = 3,
        SELECT_DISMISSAL = 4,
        SELECT_QUEST = 5,
        SELECT_YES = 0,
        SELECT_NO = 1,
    };
    enum
    {
        MES_GREETING = 80,
        MES_TALK = 68,
        MES_PRESENT_FAILED = 0,
        MES_PRESENT_SUCCESS = 1,
        MES_GET_REWARD = 3,
        MES_SELECT_EDIT = 4,
        MES_EDIT_CHANGE_OK = 5,
        MES_EDIT_CHANGE_NG = 6,
        MES_PLEASE_PRESENT = 7,
        MES_PRESENT_OK = 8,
        MES_PRESENT_NG = 9,
        MES_PRESENT_SHORTAGE = 10,
        MES_PREPARE_EDIT = 11,
        MES_SELECT_DISMISSAL = 12,
        MES_GREETING_TOP_FAVOR_1 = 13,
        MES_GREETING_END_FAVOR_1 = 14,
        MES_GREETING_TOP_FAVOR_2 = 15,
        MES_GREETING_END_FAVOR_2 = 15,
        MES_GREETING_TOP_FAVOR_3 = 16,
        MES_GREETING_END_FAVOR_3 = 16,
        MES_GREETING_TOP_FAVOR_4 = 17,
        MES_GREETING_END_FAVOR_4 = 17,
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
protected:
    void routineMenu();
    void routineSelect();
    void routineTalk();
    void routinePawn();
    void routineRoom();
    void routinePresent();
    void routineDismissal();
    void routineMessage();
    void routineReward();
    void routineGetReward();
    void routineGetRewardEdit();
    void routineError();
    void requestMessage(u32 no);
    void requestMessageStage(u32 no);
public:
    cTalkStatePartnerPawn();
    virtual ~cTalkStatePartnerPawn();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void receiveReward();
    void receivePresent();
protected:
    rGUIMessage* mpMessage;  // offset: 0x10
    rSoundRequest* mpSndReq;  // offset: 0x18
    u32 mRewardType;  // offset: 0x20
    u32 mRewardNo;  // offset: 0x24
    s32 mGreetingMesNo;  // offset: 0x28
public:
    static MyDTI DTI;
};

inline void* cTalkStatePartnerPawn::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* cTalkStatePartnerPawn::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStatePartnerPawn::DTI);
}

inline void cTalkStatePartnerPawn::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStatePartnerPawn::DTI)->memFree(p_addr);
}
