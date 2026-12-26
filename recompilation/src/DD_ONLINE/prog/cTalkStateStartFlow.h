#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cTalkState.h"
#include "nQuest.h"
#include "nTalk.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
namespace nQuest { class SCHEDULE_ID; }

// Declarations
class cTalkStateStartFlow;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cTalkStateStartFlow : public cTalkState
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
    virtual nTalk::TALK_STATE getState() const;  // vtable slot 6
    nQuest::SCHEDULE_ID getScheduleId() const;
    virtual void initialize();  // vtable slot 7
    virtual void finalize();  // vtable slot 8
    virtual void update();  // vtable slot 9
    cTalkStateStartFlow();
    virtual ~cTalkStateStartFlow();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    nQuest::SCHEDULE_ID mScheduleId;  // offset: 0x10
public:
    static MyDTI DTI;
};

inline void* cTalkStateStartFlow::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* cTalkStateStartFlow::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateStartFlow::DTI);
}

inline void cTalkStateStartFlow::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateStartFlow::DTI)->memFree(p_addr);
}
