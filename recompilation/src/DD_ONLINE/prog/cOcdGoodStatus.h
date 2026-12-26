#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cOcdBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class cOcdGoodDarkDef;
class cOcdGoodElectricDef;
class cOcdGoodEndurance;
class cOcdGoodExpLuck;
class cOcdGoodFireDef;
class cOcdGoodGuts;
class cOcdGoodHitPoint;
class cOcdGoodHolyDef;
class cOcdGoodIceDef;
class cOcdGoodMgcAtk;
class cOcdGoodMgcDef;
class cOcdGoodMoneyLuck;
class cOcdGoodPhysAtk;
class cOcdGoodPhysDef;
class cOcdGoodPower;
class cOcdGoodStamina;
class cOcdGoodStatusBase;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cOcdGoodStatusBase : public cOcdBase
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
    cOcdGoodStatusBase();
    virtual ~cOcdGoodStatusBase() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdGoodDarkDef : public cOcdGoodStatusBase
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
    cOcdGoodDarkDef();
    virtual ~cOcdGoodDarkDef() {}
public:
    static MyDTI DTI;
};

class cOcdGoodElectricDef : public cOcdGoodStatusBase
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
    cOcdGoodElectricDef();
    virtual ~cOcdGoodElectricDef() {}
public:
    static MyDTI DTI;
};

class cOcdGoodEndurance : public cOcdGoodStatusBase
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
    cOcdGoodEndurance();
    virtual ~cOcdGoodEndurance() {}
public:
    static MyDTI DTI;
};

class cOcdGoodExpLuck : public cOcdGoodStatusBase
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
    cOcdGoodExpLuck();
    virtual ~cOcdGoodExpLuck() {}
public:
    static MyDTI DTI;
};

class cOcdGoodFireDef : public cOcdGoodStatusBase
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
    cOcdGoodFireDef();
    virtual ~cOcdGoodFireDef() {}
public:
    static MyDTI DTI;
};

class cOcdGoodGuts : public cOcdGoodStatusBase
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
    cOcdGoodGuts();
    virtual ~cOcdGoodGuts() {}
public:
    static MyDTI DTI;
};

class cOcdGoodHitPoint : public cOcdGoodStatusBase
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
    cOcdGoodHitPoint();
    virtual ~cOcdGoodHitPoint() {}
public:
    static MyDTI DTI;
};

class cOcdGoodHolyDef : public cOcdGoodStatusBase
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
    cOcdGoodHolyDef();
    virtual ~cOcdGoodHolyDef() {}
public:
    static MyDTI DTI;
};

class cOcdGoodIceDef : public cOcdGoodStatusBase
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
    cOcdGoodIceDef();
    virtual ~cOcdGoodIceDef() {}
public:
    static MyDTI DTI;
};

class cOcdGoodMgcAtk : public cOcdGoodStatusBase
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
    cOcdGoodMgcAtk();
    virtual ~cOcdGoodMgcAtk() {}
public:
    static MyDTI DTI;
};

class cOcdGoodMgcDef : public cOcdGoodStatusBase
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
    cOcdGoodMgcDef();
    virtual ~cOcdGoodMgcDef() {}
public:
    static MyDTI DTI;
};

class cOcdGoodMoneyLuck : public cOcdGoodStatusBase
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
    cOcdGoodMoneyLuck();
    virtual ~cOcdGoodMoneyLuck() {}
public:
    static MyDTI DTI;
};

class cOcdGoodPhysAtk : public cOcdGoodStatusBase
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
    cOcdGoodPhysAtk();
    virtual ~cOcdGoodPhysAtk() {}
public:
    static MyDTI DTI;
};

class cOcdGoodPhysDef : public cOcdGoodStatusBase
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
    cOcdGoodPhysDef();
    virtual ~cOcdGoodPhysDef() {}
public:
    static MyDTI DTI;
};

class cOcdGoodPower : public cOcdGoodStatusBase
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
    cOcdGoodPower();
    virtual ~cOcdGoodPower() {}
public:
    static MyDTI DTI;
};

class cOcdGoodStamina : public cOcdGoodStatusBase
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
    cOcdGoodStamina();
    virtual ~cOcdGoodStamina() {}
public:
    static MyDTI DTI;
};

inline void* cOcdGoodDarkDef::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodDarkDef::cOcdGoodDarkDef() {
}

inline void* cOcdGoodElectricDef::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodElectricDef::cOcdGoodElectricDef() {
}

inline void* cOcdGoodEndurance::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodEndurance::cOcdGoodEndurance() {
}

inline void* cOcdGoodExpLuck::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodExpLuck::cOcdGoodExpLuck() {
}

inline void* cOcdGoodFireDef::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodFireDef::cOcdGoodFireDef() {
}

inline void* cOcdGoodGuts::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodGuts::cOcdGoodGuts() {
}

inline void* cOcdGoodHitPoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodHitPoint::cOcdGoodHitPoint() {
}

inline void* cOcdGoodHolyDef::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodHolyDef::cOcdGoodHolyDef() {
}

inline void* cOcdGoodIceDef::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodIceDef::cOcdGoodIceDef() {
}

inline void* cOcdGoodMgcAtk::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodMgcAtk::cOcdGoodMgcAtk() {
}

inline void* cOcdGoodMgcDef::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodMgcDef::cOcdGoodMgcDef() {
}

inline void* cOcdGoodMoneyLuck::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodMoneyLuck::cOcdGoodMoneyLuck() {
}

inline void* cOcdGoodPhysAtk::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodPhysAtk::cOcdGoodPhysAtk() {
}

inline void* cOcdGoodPhysDef::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodPhysDef::cOcdGoodPhysDef() {
}

inline void* cOcdGoodPower::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodPower::cOcdGoodPower() {
}

inline void* cOcdGoodStamina::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodStamina::cOcdGoodStamina() {
}

inline void* cOcdGoodStatusBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodStatusBase::cOcdGoodStatusBase() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cOcdGoodDarkDef::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodDarkDef::DTI)->memAlloc(sz, align, ::cOcdGoodDarkDef::DTI.::MtDTI::getID());
}

inline void cOcdGoodDarkDef::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodDarkDef::DTI)->memFree(p_addr);
}

inline void* cOcdGoodElectricDef::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodElectricDef::DTI)->memAlloc(sz, align, ::cOcdGoodElectricDef::DTI.::MtDTI::getID());
}

inline void cOcdGoodElectricDef::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodElectricDef::DTI)->memFree(p_addr);
}

inline void* cOcdGoodEndurance::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodEndurance::DTI)->memAlloc(sz, align, ::cOcdGoodEndurance::DTI.::MtDTI::getID());
}

inline void cOcdGoodEndurance::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodEndurance::DTI)->memFree(p_addr);
}

inline void* cOcdGoodExpLuck::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodExpLuck::DTI)->memAlloc(sz, align, ::cOcdGoodExpLuck::DTI.::MtDTI::getID());
}

inline void cOcdGoodExpLuck::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodExpLuck::DTI)->memFree(p_addr);
}

inline void* cOcdGoodFireDef::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodFireDef::DTI)->memAlloc(sz, align, ::cOcdGoodFireDef::DTI.::MtDTI::getID());
}

inline void cOcdGoodFireDef::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodFireDef::DTI)->memFree(p_addr);
}

inline void* cOcdGoodGuts::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodGuts::DTI)->memAlloc(sz, align, ::cOcdGoodGuts::DTI.::MtDTI::getID());
}

inline void cOcdGoodGuts::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodGuts::DTI)->memFree(p_addr);
}

inline void* cOcdGoodHitPoint::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodHitPoint::DTI)->memAlloc(sz, align, ::cOcdGoodHitPoint::DTI.::MtDTI::getID());
}

inline void cOcdGoodHitPoint::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodHitPoint::DTI)->memFree(p_addr);
}

inline void* cOcdGoodHolyDef::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodHolyDef::DTI)->memAlloc(sz, align, ::cOcdGoodHolyDef::DTI.::MtDTI::getID());
}

inline void cOcdGoodHolyDef::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodHolyDef::DTI)->memFree(p_addr);
}

inline void* cOcdGoodIceDef::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodIceDef::DTI)->memAlloc(sz, align, ::cOcdGoodIceDef::DTI.::MtDTI::getID());
}

inline void cOcdGoodIceDef::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodIceDef::DTI)->memFree(p_addr);
}

inline void* cOcdGoodMgcAtk::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodMgcAtk::DTI)->memAlloc(sz, align, ::cOcdGoodMgcAtk::DTI.::MtDTI::getID());
}

inline void cOcdGoodMgcAtk::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodMgcAtk::DTI)->memFree(p_addr);
}

inline void* cOcdGoodMgcDef::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodMgcDef::DTI)->memAlloc(sz, align, ::cOcdGoodMgcDef::DTI.::MtDTI::getID());
}

inline void cOcdGoodMgcDef::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodMgcDef::DTI)->memFree(p_addr);
}

inline void* cOcdGoodMoneyLuck::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodMoneyLuck::DTI)->memAlloc(sz, align, ::cOcdGoodMoneyLuck::DTI.::MtDTI::getID());
}

inline void cOcdGoodMoneyLuck::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodMoneyLuck::DTI)->memFree(p_addr);
}

inline void* cOcdGoodPhysAtk::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodPhysAtk::DTI)->memAlloc(sz, align, ::cOcdGoodPhysAtk::DTI.::MtDTI::getID());
}

inline void cOcdGoodPhysAtk::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodPhysAtk::DTI)->memFree(p_addr);
}

inline void* cOcdGoodPhysDef::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodPhysDef::DTI)->memAlloc(sz, align, ::cOcdGoodPhysDef::DTI.::MtDTI::getID());
}

inline void cOcdGoodPhysDef::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodPhysDef::DTI)->memFree(p_addr);
}

inline void* cOcdGoodPower::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodPower::DTI)->memAlloc(sz, align, ::cOcdGoodPower::DTI.::MtDTI::getID());
}

inline void cOcdGoodPower::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodPower::DTI)->memFree(p_addr);
}

inline void* cOcdGoodStamina::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodStamina::DTI)->memAlloc(sz, align, ::cOcdGoodStamina::DTI.::MtDTI::getID());
}

inline void cOcdGoodStamina::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodStamina::DTI)->memFree(p_addr);
}

inline void* cOcdGoodStatusBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodStatusBase::DTI)->memAlloc(sz, align, ::cOcdGoodStatusBase::DTI.::MtDTI::getID());
}

inline void cOcdGoodStatusBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodStatusBase::DTI)->memFree(p_addr);
}
