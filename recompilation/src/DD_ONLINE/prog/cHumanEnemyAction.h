#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cHumanAction.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class cHumanActAtkHerald;
class cHumanActEm011040Kick;
class cHumanActEm011040Summon;
class cHumanActEm011041Magic;
class cHumanActEm011041Summon;
class cHumanActEm011041SummonPre;
class cHumanActReturnTerritoryWarp;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cHumanActAtkHerald : public cHumanActBase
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    u32 getMotCm() const;
    u32 getMotAt() const;
    u32 getMotWire() const;
    u32 getMotIris00() const;
    u32 getMotIris01() const;
public:
    static MyDTI DTI;
};

class cHumanActEm011040Kick : public cHumanActBase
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActEm011040Summon : public cHumanActBase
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
private:
    f32 mTimer;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cHumanActEm011041Magic : public cHumanActBase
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    f32 mChantTime;  // offset: 0x44
    static MyDTI DTI;
};

class cHumanActEm011041Summon : public cHumanActBase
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActEm011041SummonPre : public cHumanActBase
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActReturnTerritoryWarp : public cHumanActBase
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
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

inline void* cHumanActAtkHerald::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEm011040Kick::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEm011040Summon::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEm011041Magic::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEm011041Summon::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEm011041SummonPre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActReturnTerritoryWarp::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline u32 cHumanActAtkHerald::getMotAt() const {
    switch (mpHuman->getContextInterface().getJob()) {
    case nHuman::JOB_ID_01:
        return nHuman::MOT_HUMAN_ENEMY_JOB01_ATK_HERALD_AT;
    case nHuman::JOB_ID_02:
        return nHuman::MOT_HUMAN_ENEMY_JOB02_ATK_HERALD_AT;
    case nHuman::JOB_ID_03:
        return nHuman::MOT_HUMAN_ENEMY_JOB03_ATK_HERALD_AT;
    case nHuman::JOB_ID_04:
        return nHuman::MOT_HUMAN_ENEMY_JOB04_ATK_HERALD_AT;
    case nHuman::JOB_ID_05:
        return nHuman::MOT_HUMAN_ENEMY_JOB05_ATK_HERALD_AT;
    case nHuman::JOB_ID_06:
        return nHuman::MOT_HUMAN_ENEMY_JOB06_ATK_HERALD_AT;
    case nHuman::JOB_ID_07:
        return nHuman::MOT_HUMAN_ENEMY_JOB07_ATK_HERALD_AT;
    case nHuman::JOB_ID_08:
        return nHuman::MOT_HUMAN_ENEMY_JOB08_ATK_HERALD_AT;
    case nHuman::JOB_ID_09:
        return nHuman::MOT_HUMAN_ENEMY_JOB09_ATK_HERALD_AT;
    }
    return nHuman::MOT_HUMAN_ENEMY_JOB01_ATK_HERALD_AT;
}

inline u32 cHumanActAtkHerald::getMotCm() const {
    switch (mpHuman->getContextInterface().getJob()) {
    case nHuman::JOB_ID_01:
        return nHuman::MOT_HUMAN_ENEMY_JOB01_ATK_HERALD_CM;
    case nHuman::JOB_ID_02:
        return nHuman::MOT_HUMAN_ENEMY_JOB02_ATK_HERALD_CM;
    case nHuman::JOB_ID_03:
        return nHuman::MOT_HUMAN_ENEMY_JOB03_ATK_HERALD_CM;
    case nHuman::JOB_ID_04:
        return nHuman::MOT_HUMAN_ENEMY_JOB04_ATK_HERALD_CM;
    case nHuman::JOB_ID_05:
        return nHuman::MOT_HUMAN_ENEMY_JOB05_ATK_HERALD_CM;
    case nHuman::JOB_ID_06:
        return nHuman::MOT_HUMAN_ENEMY_JOB06_ATK_HERALD_CM;
    case nHuman::JOB_ID_07:
        return nHuman::MOT_HUMAN_ENEMY_JOB07_ATK_HERALD_CM;
    case nHuman::JOB_ID_08:
        return nHuman::MOT_HUMAN_ENEMY_JOB08_ATK_HERALD_CM;
    case nHuman::JOB_ID_09:
        return nHuman::MOT_HUMAN_ENEMY_JOB09_ATK_HERALD_CM;
    }
    return nHuman::MOT_HUMAN_ENEMY_JOB01_ATK_HERALD_CM;
}

inline void* cHumanActAtkHerald::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActAtkHerald::DTI)->memAlloc(sz, align, ::cHumanActAtkHerald::DTI.::MtDTI::getID());
}

inline void cHumanActAtkHerald::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActAtkHerald::DTI)->memFree(p_addr);
}

inline void* cHumanActEm011040Kick::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEm011040Kick::DTI)->memAlloc(sz, align, ::cHumanActEm011040Kick::DTI.::MtDTI::getID());
}

inline void cHumanActEm011040Kick::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEm011040Kick::DTI)->memFree(p_addr);
}

inline void* cHumanActEm011040Summon::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEm011040Summon::DTI)->memAlloc(sz, align, ::cHumanActEm011040Summon::DTI.::MtDTI::getID());
}

inline void cHumanActEm011040Summon::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEm011040Summon::DTI)->memFree(p_addr);
}

inline void* cHumanActEm011041Magic::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEm011041Magic::DTI)->memAlloc(sz, align, ::cHumanActEm011041Magic::DTI.::MtDTI::getID());
}

inline void cHumanActEm011041Magic::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEm011041Magic::DTI)->memFree(p_addr);
}

inline void* cHumanActEm011041Summon::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEm011041Summon::DTI)->memAlloc(sz, align, ::cHumanActEm011041Summon::DTI.::MtDTI::getID());
}

inline void cHumanActEm011041Summon::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEm011041Summon::DTI)->memFree(p_addr);
}

inline void* cHumanActEm011041SummonPre::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEm011041SummonPre::DTI)->memAlloc(sz, align, ::cHumanActEm011041SummonPre::DTI.::MtDTI::getID());
}

inline void cHumanActEm011041SummonPre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEm011041SummonPre::DTI)->memFree(p_addr);
}

inline void* cHumanActReturnTerritoryWarp::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActReturnTerritoryWarp::DTI)->memAlloc(sz, align, ::cHumanActReturnTerritoryWarp::DTI.::MtDTI::getID());
}

inline void cHumanActReturnTerritoryWarp::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActReturnTerritoryWarp::DTI)->memFree(p_addr);
}
