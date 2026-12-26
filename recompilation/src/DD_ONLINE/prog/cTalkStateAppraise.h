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
class uGUIItemAppraise;

// Declarations
class cTalkStateAppraise;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cTalkStateAppraise : public cTalkState
{
public:
    enum
    {
        R0_INIT = 0,
        R0_FIRST_TALK = 1,
        R0_APPRAISE_MENU = 2,
        R0_END = 3,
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
    void routineInitInit();
    void routineInit();
    void routineFirstTalkInit();
    void routineFirstTalk();
    void routineAppraiseMenuInit();
    void routineAppraiseMenu();
    void routineEndInit();
    void routineEnd();
    void setRoutineNo(u8 no);
public:
    cTalkStateAppraise();
    virtual ~cTalkStateAppraise();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    uGUIItemAppraise* mpGUIItemAppraise;  // offset: 0x10
public:
    static MyDTI DTI;
};

inline void* cTalkStateAppraise::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* cTalkStateAppraise::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateAppraise::DTI);
}

inline void cTalkStateAppraise::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateAppraise::DTI)->memFree(p_addr);
}
