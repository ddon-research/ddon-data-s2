#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cEmActDamage.h"
#include "cEnemyAction.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class cEmAct015720ActDead;
class cEmAct015720ChanceDown;
class cEmAct015720ChanceDownPreGetup;
class cEmAct015720CrushLandingToDown;
class cEmAct015720FallToDown;
class cEmAct015720GetupFromChanceDown;
class cEmAct015720ToDown;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cEmAct015720ActDead : public cEmActDead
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
public:
    static MyDTI DTI;
};

class cEmAct015720ChanceDown : public cEmActChanceDown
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
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cEmAct015720ChanceDownPreGetup : public cEmActDamageBase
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

class cEmAct015720CrushLandingToDown : public cEmActCrushLandingToDown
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
public:
    static MyDTI DTI;
};

class cEmAct015720FallToDown : public cEmActFallToDown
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
public:
    static MyDTI DTI;
};

class cEmAct015720GetupFromChanceDown : public cEmActGetupFromChanceDown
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
public:
    static MyDTI DTI;
};

class cEmAct015720ToDown : public cEmActToDown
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

inline void* cEmAct015720ActDead::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmAct015720ChanceDown::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmAct015720ChanceDownPreGetup::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmAct015720CrushLandingToDown::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmAct015720FallToDown::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmAct015720GetupFromChanceDown::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmAct015720ToDown::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cEmAct015720ActDead::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmAct015720ActDead::DTI)->memAlloc(sz, align, ::cEmAct015720ActDead::DTI.::MtDTI::getID());
}

inline void cEmAct015720ActDead::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmAct015720ActDead::DTI)->memFree(p_addr);
}

inline void* cEmAct015720ChanceDown::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmAct015720ChanceDown::DTI)->memAlloc(sz, align, ::cEmAct015720ChanceDown::DTI.::MtDTI::getID());
}

inline void cEmAct015720ChanceDown::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmAct015720ChanceDown::DTI)->memFree(p_addr);
}

inline void* cEmAct015720ChanceDownPreGetup::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmAct015720ChanceDownPreGetup::DTI)->memAlloc(sz, align, ::cEmAct015720ChanceDownPreGetup::DTI.::MtDTI::getID());
}

inline void cEmAct015720ChanceDownPreGetup::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmAct015720ChanceDownPreGetup::DTI)->memFree(p_addr);
}

inline void* cEmAct015720CrushLandingToDown::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmAct015720CrushLandingToDown::DTI)->memAlloc(sz, align, ::cEmAct015720CrushLandingToDown::DTI.::MtDTI::getID());
}

inline void cEmAct015720CrushLandingToDown::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmAct015720CrushLandingToDown::DTI)->memFree(p_addr);
}

inline void* cEmAct015720FallToDown::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmAct015720FallToDown::DTI)->memAlloc(sz, align, ::cEmAct015720FallToDown::DTI.::MtDTI::getID());
}

inline void cEmAct015720FallToDown::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmAct015720FallToDown::DTI)->memFree(p_addr);
}

inline void* cEmAct015720GetupFromChanceDown::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmAct015720GetupFromChanceDown::DTI)->memAlloc(sz, align, ::cEmAct015720GetupFromChanceDown::DTI.::MtDTI::getID());
}

inline void cEmAct015720GetupFromChanceDown::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmAct015720GetupFromChanceDown::DTI)->memFree(p_addr);
}

inline void* cEmAct015720ToDown::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmAct015720ToDown::DTI)->memAlloc(sz, align, ::cEmAct015720ToDown::DTI.::MtDTI::getID());
}

inline void cEmAct015720ToDown::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmAct015720ToDown::DTI)->memFree(p_addr);
}
