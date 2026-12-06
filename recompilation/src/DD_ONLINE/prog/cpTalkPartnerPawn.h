#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cpTalkPawn.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class uDDOModel;

// Declarations
class cpTalkPartnerPawn;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cpTalkPartnerPawn : public cpTalkPawn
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
    virtual void loadMsgData();  // vtable slot 16
    void loadSoundData();
    void requestPawnTalkVoice(u32 talk);
    bool isPlayVoice();
    virtual void callGreetingVoice();  // vtable slot 17
    cpTalkPartnerPawn();
    virtual ~cpTalkPartnerPawn();
    virtual void move();  // vtable slot 7
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 18
protected:
    u32 mVoiceHandle;  // offset: 0x414
public:
    static MyDTI DTI;
};

inline void* cpTalkPartnerPawn::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* cpTalkPartnerPawn::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpTalkPartnerPawn::DTI);
}

inline void cpTalkPartnerPawn::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpTalkPartnerPawn::DTI)->memFree(p_addr);
}
