#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtPropertyList;
class cQuestPhaseState;

// Declarations
class cQuestPhaseEvent;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cQuestPhaseEvent : public MtObject
{
public:
    class MyDTI;
    class cParam;
public:
    using ParamArray = MtTypedArray<cQuestPhaseEvent::cParam>;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cParam : public MtObject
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
        u32 getType() const;
        u32 getIndex() const;
        u32 getValue() const;
        cParam();
        cParam(u32 type, u32 idx, u32 value);
        virtual ~cParam();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    protected:
        u32 mType;  // offset: 0x8
        u32 mIdx;  // offset: 0xc
        u32 mValue;  // offset: 0x10
    public:
        static MyDTI DTI;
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
    static u32 getParamValue(const ParamArray& paramList, u32 type, u32 index);
    static bool isValidParam(const ParamArray& paramList, u32 type, u32 index);
    static bool callPhaseEvent(cQuestPhaseState* pState, cQuestPhaseEvent* pEvent, const ParamArray& paramList);
    static void callPhaseEventCancel(cQuestPhaseState* pState, cQuestPhaseEvent* pEvent, const ParamArray& paramList);
    static bool phaseEventSetupDividePlayer(cQuestPhaseState* pState, const ParamArray& paramList);
    static bool phaseEventDicideDividePlayer(cQuestPhaseState* pState, const ParamArray& paramList);
    static void phaseEventCancelDicideDividePlayer(cQuestPhaseState* pState, const ParamArray& paramList);
    static bool phaseEventDicideDividePlayerEx(cQuestPhaseState* pState, const ParamArray& paramList);
    static bool phaseEventEnemyAddGoodOcd(cQuestPhaseState* pState, const ParamArray& paramList);
    static bool phaseEventEnemyResetGoodOcd(cQuestPhaseState* pState, const ParamArray& paramList);
    static bool phaseEventReturnPlayer(cQuestPhaseState* pState, const ParamArray& paramList);
    static void phaseEventCancelReturnPlayer(cQuestPhaseState* pState, const ParamArray& paramList);
    static bool phaseEventExistDividePlayer(cQuestPhaseState* pState, const ParamArray& paramList);
    const ParamArray& getParamList() const;
    void addParam(u32 type, u32 idx, u32 value);
    u32 getEventId() const;
    cQuestPhaseEvent();
    cQuestPhaseEvent(u32 eventId);
    virtual ~cQuestPhaseEvent();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    ParamArray mParamList;  // offset: 0x8
    u32 mEventId;  // offset: 0x28
public:
    static MyDTI DTI;
};

inline void* cQuestPhaseEvent::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cQuestPhaseEvent::getEventId() const {
    return this->mEventId;
}

inline cQuestPhaseEvent::cQuestPhaseEvent() {
    this->mEventId = 0;
}

inline void* cQuestPhaseEvent::cParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cQuestPhaseEvent::cParam::getValue() const {
    return this->mValue;
}

inline cQuestPhaseEvent::cParam::cParam() {
    this->mType = 0;
    this->mIdx = 0;
    this->mValue = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cQuestPhaseState.h"

inline u32 cQuestPhaseEvent::getParamValue(const cQuestPhaseEvent::ParamArray& paramList, u32 type, u32 index) {
    const u32 num = paramList.length();
    for (u32 i = 0; i < num; i++) {
        if (paramList[i]->getType() == type && paramList[i]->getIndex() == index) {
            return paramList[i]->getValue();
        }
    }
    return 0;
}

inline bool cQuestPhaseEvent::isValidParam(const cQuestPhaseEvent::ParamArray& paramList, u32 type, u32 index) {
    const u32 num = paramList.length();
    for (u32 i = 0; i < num; i++) {
        if (paramList[i]->getType() == type && paramList[i]->getIndex() == index) {
            return true;
        }
    }
    return false;
}

inline bool cQuestPhaseEvent::phaseEventEnemyAddGoodOcd(cQuestPhaseState* pState, const cQuestPhaseEvent::ParamArray& paramList) {
    bool isComplete = true;
    cQuestPhaseState::setAddEnemyGcd(pState);
    return isComplete;
}

inline bool cQuestPhaseEvent::phaseEventEnemyResetGoodOcd(cQuestPhaseState* pState, const cQuestPhaseEvent::ParamArray& paramList) {
    bool isComplete = true;
    cQuestPhaseState::resetAddEnemyGcd(pState);
    return isComplete;
}

inline bool cQuestPhaseEvent::phaseEventExistDividePlayer(cQuestPhaseState* pState, const cQuestPhaseEvent::ParamArray& paramList) {
    bool isComplete = false;
    if (isValidParam(paramList, 2, 0)) {
        cQuestPhaseState::setExistDividePlayer(pState, getParamValue(paramList, 2, 0) == 1);
        isComplete = true;
    }
    return isComplete;
}

inline bool cQuestPhaseEvent::phaseEventSetupDividePlayer(cQuestPhaseState* pState, const cQuestPhaseEvent::ParamArray& paramList) {
    bool isComplete = true;
    cQuestPhaseState::setDivideSetup(pState);
    return isComplete;
}

inline cQuestPhaseEvent::cParam::cParam(u32 type, u32 idx, u32 value) : mType(type), mIdx(idx), mValue(value) {
}

inline MtAllocator* cQuestPhaseEvent::cParam::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cQuestPhaseEvent::cParam::DTI);
}

inline MtAllocator* cQuestPhaseEvent::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cQuestPhaseEvent::DTI);
}

inline void cQuestPhaseEvent::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestPhaseEvent::DTI)->memFree(p_addr);
}

inline void* cQuestPhaseEvent::cParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestPhaseEvent::cParam::DTI)->memAlloc(sz, align, ::cQuestPhaseEvent::cParam::DTI.::MtDTI::getID());
}

inline void cQuestPhaseEvent::cParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestPhaseEvent::cParam::DTI)->memFree(p_addr);
}
