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
class cTalkStateJobChange;
class cTalkStateSkillAbility;
class cTalkStateSkillShop;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cTalkStateSkillShop : public cTalkState
{
public:
    enum
    {
        R0_CREATE = 0,
        R0_DISP = 1,
        R0_END = 2,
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
    virtual void initialize();  // vtable slot 7
    virtual void finalize();  // vtable slot 8
    virtual void update();  // vtable slot 9
protected:
    void routineCreate();
    void routineDisp();
    void routineEnd();
public:
    cTalkStateSkillShop();
    virtual ~cTalkStateSkillShop();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    static MyDTI DTI;
};

class cTalkStateJobChange : public cTalkStateSkillShop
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
public:
    static MyDTI DTI;
};

class cTalkStateSkillAbility : public cTalkStateSkillShop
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
public:
    static MyDTI DTI;
};

inline void* cTalkStateJobChange::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cTalkStateSkillAbility::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cTalkStateSkillShop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* cTalkStateJobChange::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateJobChange::DTI);
}

inline void cTalkStateJobChange::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateJobChange::DTI)->memFree(p_addr);
}

inline MtAllocator* cTalkStateSkillAbility::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateSkillAbility::DTI);
}

inline void cTalkStateSkillAbility::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateSkillAbility::DTI)->memFree(p_addr);
}

inline void cTalkStateSkillShop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateSkillShop::DTI)->memFree(p_addr);
}
