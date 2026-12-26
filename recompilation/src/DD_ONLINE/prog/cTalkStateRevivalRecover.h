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
class cTalkStateRevivalRecover;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cTalkStateRevivalRecover : public cTalkState
{
public:
    enum
    {
        R0_STOCK_CHECK = 0,
        R0_TIME_CHECK = 1,
        R0_CHARGE = 2,
        R0_CHARGE_WAIT = 3,
        R0_MESSAGE = 4,
        R0_ERROR = 5,
        R0_EXIT = 6,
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
    void routineStockCheck();
    void routineTimeCheck();
    void routineCharge();
    void routineChargeWait();
    void routineMessage();
    void routineError();
    void routineExit();
public:
    cTalkStateRevivalRecover();
    virtual ~cTalkStateRevivalRecover();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    static MyDTI DTI;
};

inline void* cTalkStateRevivalRecover::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"

inline MtAllocator* cTalkStateRevivalRecover::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateRevivalRecover::DTI);
}

inline void cTalkStateRevivalRecover::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateRevivalRecover::DTI)->memFree(p_addr);
}

inline void cTalkStateRevivalRecover::routineExit() {
    static_cast<sGUIExt*>(::sGUI::mpInstance)->::sGUIExt::deleteShopTitle();
}
