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
class cTalkStateInn;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cTalkStateInn : public cTalkState
{
public:
    enum
    {
        R0_GET_PRICE = 0,
        R0_GET_PRICE_WAIT = 1,
        R0_CREATE = 2,
        R0_DISP = 3,
        R0_STAY = 4,
        R0_STAY_WAIT = 5,
        R0_FADE_OUT_WAIT = 6,
        R0_FADE_IN_WAIT = 7,
        R0_ERROR = 8,
        R0_END = 9,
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
    void routinePrice();
    void routinePriceWait();
    void routineCreate();
    void routineDisp();
    void routineStay();
    void routineStayWait();
    void routineFadeOutWait();
    void routineFadeInWait();
    void routineError();
    void routineEnd();
public:
    cTalkStateInn();
    virtual ~cTalkStateInn();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    static MyDTI DTI;
};

inline void* cTalkStateInn::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* cTalkStateInn::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateInn::DTI);
}

inline void cTalkStateInn::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateInn::DTI)->memFree(p_addr);
}
