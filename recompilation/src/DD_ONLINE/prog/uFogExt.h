#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../XFramework/uFog.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class uColorFogExt;
class uLightScatteringFogExt;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uColorFogExt : public uColorFog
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
    uColorFogExt();
    virtual ~uColorFogExt();
public:
    static MyDTI DTI;
};

class uLightScatteringFogExt : public uLightScatteringFog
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
    uLightScatteringFogExt();
    virtual ~uLightScatteringFogExt();
public:
    static MyDTI DTI;
};

inline void* uColorFogExt::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uLightScatteringFogExt::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uLightScatteringFogExt::uLightScatteringFogExt() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* uColorFogExt::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uColorFogExt::DTI)->memAlloc(sz, align, ::uColorFogExt::DTI.::MtDTI::getID());
}

inline void uColorFogExt::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uColorFogExt::DTI)->memFree(p_addr);
}

inline void* uLightScatteringFogExt::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uLightScatteringFogExt::DTI)->memAlloc(sz, align, ::uLightScatteringFogExt::DTI.::MtDTI::getID());
}

inline void uLightScatteringFogExt::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uLightScatteringFogExt::DTI)->memFree(p_addr);
}
