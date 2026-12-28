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

// Declarations
class cTalkStateCreateMyPawn;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cTalkStateCreateMyPawn : public cTalkState
{
public:
    enum
    {
        R0_INIT = 0,
        R0_CHECK = 1,
        R0_MESSAGE = 2,
        R0_SELECT = 3,
        R0_END = 4,
        R0_ERROR = 5,
        R0_NET_ERR = 6,
    };
    enum
    {
        R1_NO_FRAME = 0,
        R1_NO_RIM = 1,
        R1_END = 2,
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
    void routineInit();
    void routineCheck();
    void routineMessage();
    void routineSelect();
    void routineEnd();
    void routineError();
    void routineNetErr();
public:
    cTalkStateCreateMyPawn();
    virtual ~cTalkStateCreateMyPawn();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    static MyDTI DTI;
};

inline void* cTalkStateCreateMyPawn::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cNetGameServer.h"
#include "sGame.h"
#include "sNetworkExt.h"

inline void cTalkStateCreateMyPawn::routineEnd() {
    const cPawnListVec& param_list = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyPawnListRef();
    u32 slotNo = 0;
    for (u32 idx = 0; idx < static_cast<sNetworkExt*>(sNetwork::getInstance())->getMyPawnMaxNum(); idx++) {
        bool isUsed = false;
        for (u32 i = 0; i < param_list.size(); i++) {
            if (param_list[i]->m_unSlotNo == idx + 1) {
                isUsed = true;
                break;
            }
        }
        if (!isUsed) {
            slotNo = idx + 1;
            sGame::getInstance()->jumpCharEdit(2, 201, 2, slotNo);
            talkEnd();
            break;
        }
    }
    setRno0(R0_ERROR, R1_NO_RIM);
}

inline void cTalkStateCreateMyPawn::routineInit() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyPawnList()) {
        setRno0(R0_CHECK, 0);
    } else {
        setRno0(R0_ERROR, R1_NO_FRAME);
    }
}

inline void cTalkStateCreateMyPawn::routineNetErr() {
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
        talkEnd();
    }
}

inline MtAllocator* cTalkStateCreateMyPawn::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateCreateMyPawn::DTI);
}

inline void cTalkStateCreateMyPawn::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateCreateMyPawn::DTI)->memFree(p_addr);
}
