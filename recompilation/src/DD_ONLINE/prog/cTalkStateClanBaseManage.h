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
class cArcLoaderBase;
class rGUIMessage;
class uGUIClanShop;
class uGUIPopTopSel;
class uGUISystemMsg;

// Declarations
class cTalkStateClanBaseManage;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using TICKET = cArcLoaderBase*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cTalkStateClanBaseManage : public cTalkState
{
public:
    enum
    {
        R0_CREATE = 0,
        R0_TALK_WAIT = 1,
        R0_TOP_MENU = 2,
        R0_BASE_SHOP = 3,
        R0_PAWN_EXPEDITION_SHOP = 4,
        R0_CHANGE_MANAGER = 5,
        R0_PAWN_EXPEDITION_STATE = 6,
        R0_END = 7,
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
    void routineTalkWait();
    void routineTopMenu();
    void routineBaseShop();
    void routinePawnExpeditionShop();
    void routineChangeManager();
    void routinePawnExpeditionState();
    void routineEnd();
    void setupNotice(MT_CTSTR msg);
    MT_CTSTR getMsg(u32 index);
public:
    cTalkStateClanBaseManage();
    virtual ~cTalkStateClanBaseManage();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
private:
    TICKET mTicket;  // offset: 0x10
    rGUIMessage* mpGMDRes;  // offset: 0x18
    uGUIPopTopSel* mpGUIPopTopSel;  // offset: 0x20
    uGUIClanShop* mpGUIClanShop;  // offset: 0x28
    uGUISystemMsg* mpGUISystemMsg;  // offset: 0x30
public:
    static MyDTI DTI;
};

inline void* cTalkStateClanBaseManage::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* cTalkStateClanBaseManage::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateClanBaseManage::DTI);
}

inline void cTalkStateClanBaseManage::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateClanBaseManage::DTI)->memFree(p_addr);
}
