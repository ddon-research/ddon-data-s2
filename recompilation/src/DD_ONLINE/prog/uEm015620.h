#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "uEmFloat.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class uEm015620;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uEm015620 : public uEmFloat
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
    uEm015620();
    virtual ~uEm015620() {}
protected:
    virtual void registOcdList(bool initSet);  // vtable slot 207
public:
    static MyDTI DTI;
};

inline void* uEm015620::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uEm015620::uEm015620() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* uEm015620::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uEm015620::DTI)->memAlloc(sz, align, ::uEm015620::DTI.::MtDTI::getID());
}

inline void uEm015620::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uEm015620::DTI)->memFree(p_addr);
}
