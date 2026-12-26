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
class uGUIPopTopSel;

// Declarations
class cTalkStatePartyMake;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cTalkStatePartyMake : public cTalkState
{
public:
    enum
    {
        R0_INIT = 0,
        R0_MAIN = 1,
        R0_PARTYMAKE_MAIN = 2,
        R0_QUICKPARTY_MAIN = 3,
        R0_GUI_WAKEUP = 4,
        R0_EXIT = 5,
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
    void routineMain();
    void routinePartyMakeMain();
    void routineQuickPartyMain();
    void routineGUIWakeUp();
    void routineExit();
public:
    cTalkStatePartyMake();
    virtual ~cTalkStatePartyMake();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    uGUIPopTopSel* mpGUIPopTopSel;  // offset: 0x10
public:
    static MyDTI DTI;
};

inline void* cTalkStatePartyMake::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* cTalkStatePartyMake::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStatePartyMake::DTI);
}

inline void cTalkStatePartyMake::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStatePartyMake::DTI)->memFree(p_addr);
}
