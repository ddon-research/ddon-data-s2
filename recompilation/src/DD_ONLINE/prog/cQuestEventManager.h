#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cQuestFunctionManagerBAse.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class cQuestEventArg;

// Declarations
class cQuestEventManager;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cQuestEventManager : public cQuestFunctionManagerBase
{
public:
    class MyDTI;
    class cEventListener;
    class cEvent;
public:
    using EventListenerArray = MtTypedArray<cQuestEventManager::cEventListener>;
    using PFUNC = void(MtObject::*)(cQuestEventArg*);
    using EventQueue = MtTypedArray<cQuestEventManager::cEvent>;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cEventListener : public MtObject
    {
        friend class cQuestEventManager;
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
        MtObject* getClass() const;
        cQuestEventManager::cEventListener& setClass(MtObject* pClass);
        cQuestEventManager::cEventListener& setFunc(cQuestEventManager::PFUNC pFunc);
        u32 getEventNo() const;
        cQuestEventManager::cEventListener& setEventNo(u32 eventNo);
        void callSubRoutine(cQuestEventArg* pArg);
        cEventListener();
        virtual ~cEventListener();
    protected:
        MtObject* mpClass;  // offset: 0x8
        cQuestEventManager::PFUNC mpFunc;  // offset: 0x10
        u32 mEventNo;  // offset: 0x20
    public:
        static MyDTI DTI;
    };
public:
    class cEvent : public MtObject
    {
        friend class cQuestEventManager;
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
        cQuestEventArg* getArg() const;
        cQuestEventManager::cEvent& setArg(cQuestEventArg* pArg);
        u32 getEventNo() const;
        cQuestEventManager::cEvent& setEventNo(u32 eventNo);
        cEvent();
        virtual ~cEvent();
    protected:
        cQuestEventArg* mpEventArg;  // offset: 0x8
        u32 mEventNo;  // offset: 0x10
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
    void dispatch();
    void addListener(u32 eventNo, MtObject* pClass, PFUNC pFunc);
    void removeListener(const MtObject* pClass);
    cEvent* newInstanceEvent(u32 eventNo, cQuestEventArg* pArg);
    void pushQueue(cEvent* pEvent);
    cQuestEventManager();
    virtual ~cQuestEventManager();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    template <typename _Tx> void pushEvent(u32 eventNo, const _Tx& arg);
protected:
    EventListenerArray mListenerArray;  // offset: 0x8
    EventQueue mQueue;  // offset: 0x28
public:
    static MyDTI DTI;
};

inline void* cQuestEventManager::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestEventManager::cEventListener::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestEventManager::cEventListener::cEventListener() {
    this->mEventNo = 0;
    this->mpFunc = static_cast<cQuestEventManager::PFUNC>(0);
    this->mpClass = nullptr;
}

inline void* cQuestEventManager::cEvent::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestEventManager::cEvent& cQuestEventManager::cEvent::setArg(cQuestEventArg* pArg) {
    this->mpEventArg = pArg;
    return *this;
}

inline cQuestEventManager::cEvent::cEvent() {
    this->mpEventArg = nullptr;
    this->mEventNo = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

template <typename _Tx>
void cQuestEventManager::pushEvent(u32 eventNo, const _Tx& arg) {
    _Tx* pArg = static_cast<_Tx*>(_Tx::DTI.newInstance());
    if (pArg != nullptr) {
        *pArg = arg;
        cEvent* pEvent = newInstanceEvent(eventNo, pArg);
        if (pEvent == nullptr) {
            delete pArg;
        } else {
            pushQueue(pEvent);
        }
    }
}

inline cQuestEventArg* cQuestEventManager::cEvent::getArg() const {
    return mpEventArg;
}

inline void cQuestEventManager::cEventListener::callSubRoutine(cQuestEventArg* pArg) {
    if (mpClass != nullptr && mpFunc != nullptr) {
        (mpClass->*mpFunc)(pArg);
    }
}

inline u32 cQuestEventManager::cEventListener::getEventNo() const {
    return mEventNo;
}

inline MtAllocator* cQuestEventManager::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cQuestEventManager::DTI);
}

inline void cQuestEventManager::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestEventManager::DTI)->memFree(p_addr);
}

inline void* cQuestEventManager::cEventListener::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestEventManager::cEventListener::DTI)->memAlloc(sz, align, ::cQuestEventManager::cEventListener::DTI.::MtDTI::getID());
}

inline void cQuestEventManager::cEventListener::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestEventManager::cEventListener::DTI)->memFree(p_addr);
}

inline void* cQuestEventManager::cEvent::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestEventManager::cEvent::DTI)->memAlloc(sz, align, ::cQuestEventManager::cEvent::DTI.::MtDTI::getID());
}

inline void cQuestEventManager::cEvent::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestEventManager::cEvent::DTI)->memFree(p_addr);
}
