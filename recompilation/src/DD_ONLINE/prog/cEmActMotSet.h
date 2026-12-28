#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cEnemyAction.h"
#include "nNpc.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
namespace nNpc { struct tActTurnParam; }

// Declarations
class cEmActMotSet;
class cEmActNpcTalk;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cEmActMotSet : public cEmActMotPlay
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
    cEmActMotSet();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    s32 mMotIndex;  // offset: 0x50
    f32 mMotTimer;  // offset: 0x54
    MtVector3 mInitPos;  // offset: 0x60
public:
    static MyDTI DTI;
};

class cEmActNpcTalk : public cEmActMotPlay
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
    void moveTurn_TurnInit();
    void moveTurn_TurnWait();
    void moveTurn_TurnEnd();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    nNpc::tActTurnParam mParam;  // offset: 0x50
public:
    static MyDTI DTI;
};

inline void* cEmActMotSet::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActMotSet::cEmActMotSet() {
    this->mMotIndex = 0;
    this->mMotTimer = -1.0f;
}

inline void* cEmActNpcTalk::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* cEmActNpcTalk::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cEmActNpcTalk::DTI);
}

inline void* cEmActNpcTalk::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cEmActNpcTalk::DTI.::MtDTI::getID());
}

inline void* cEmActMotSet::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActMotSet::DTI)->memAlloc(sz, align, ::cEmActMotSet::DTI.::MtDTI::getID());
}

inline void cEmActMotSet::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActMotSet::DTI)->memFree(p_addr);
}

inline void cEmActNpcTalk::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActNpcTalk::DTI)->memFree(p_addr);
}
