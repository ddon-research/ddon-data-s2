#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cEmActDamage.h"
#include "uEmWeak.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cHitInfo;

// Declarations
class cEm010820ActDead;
class uEm010820;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cEm010820ActDead : public cEmActDead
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
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class uEm010820 : public uEmWeak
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
    uEm010820();
    virtual ~uEm010820() {}
protected:
    virtual void setupActionList();  // vtable slot 199
    virtual void callbackGuarded(cHitInfo* pHitInfo);  // vtable slot 79
public:
    static MyDTI DTI;
};

inline void* cEm010820ActDead::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uEm010820::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uEm010820::uEm010820() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cEm010820ActDead::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEm010820ActDead::DTI)->memAlloc(sz, align, ::cEm010820ActDead::DTI.::MtDTI::getID());
}

inline void cEm010820ActDead::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEm010820ActDead::DTI)->memFree(p_addr);
}

inline void* uEm010820::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uEm010820::DTI)->memAlloc(sz, align, ::uEm010820::DTI.::MtDTI::getID());
}

inline void uEm010820::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uEm010820::DTI)->memFree(p_addr);
}
