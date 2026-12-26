#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "cFSMOrder.h"
#include "cFSMOrderParam.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class cFSMOrderParamSetDispUnit;

// Declarations
class cFSMEvent;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cFSMEvent : public cFSMOrder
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
    virtual void callbackFinish();  // vtable slot 8
    u32 stateUpdateStartFsmEv(MtObject* pParam, MtObject* pCaller);
    u32 stateStartFsmEv(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateFinishFsmEv(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetDispUnit(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetCallSe(MtObject* pParam, MtObject* pCaller);
    u32 stateSetCallSe(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetCallStreamSe(MtObject* pParam, MtObject* pCaller);
    u32 stateSetCallStreamSe(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetVib(MtObject* pParam, MtObject* pCaller);
    u32 stateSetVib(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateCtrlSubSdl(MtObject* pParam, MtObject* pCaller);
    virtual void move();  // vtable slot 6
    bool isEventStarted() const;
    bool isFadeBlack() const;
    bool isCancelFsmEvent() const;
    bool isEndVib() const;
    cFSMEvent();
    virtual ~cFSMEvent();
protected:
    virtual void createPropertyFSM(MtPropertyList& s);  // vtable slot 9
    void checkDispUnitOM();
protected:
    bool mIsEndVib;  // offset: 0xec
    f32 mWaitTimer;  // offset: 0xf0
    u32 mCounter;  // offset: 0xf4
    u32 mStartFrame;  // offset: 0xf8
    u32 mRnoSE;  // offset: 0xfc
    u32 mStartFrameStreamSE;  // offset: 0x100
    u32 mRnoStreamSE;  // offset: 0x104
    MtTypedArray<cFSMOrderParamSetDispUnit> mSetDispUnitOM;  // offset: 0x108
public:
    static MyDTI DTI;
};

inline void* cFSMEvent::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline bool cFSMEvent::isEndVib() const {
    return this->mIsEndVib;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* cFSMEvent::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cFSMEvent::DTI);
}

inline void cFSMEvent::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMEvent::DTI)->memFree(p_addr);
}
