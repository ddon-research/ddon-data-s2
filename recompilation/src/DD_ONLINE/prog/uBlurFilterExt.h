#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../XFramework/uFilter.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class uBlurFilterExt;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uBlurFilterExt : public uBlurFilter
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
    uBlurFilterExt();
    virtual ~uBlurFilterExt() {}
    void setBlurCount(u32);
    u32 getBlurCount();
    void setBlurParam(f32);
    f32 getBlurParam();
    void setStencilID(s32);
    s32 getStencilID();
public:
    static MyDTI DTI;
};

inline void* uBlurFilterExt::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uBlurFilterExt::uBlurFilterExt() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* uBlurFilterExt::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uBlurFilterExt::DTI)->memAlloc(sz, align, ::uBlurFilterExt::DTI.::MtDTI::getID());
}

inline void uBlurFilterExt::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uBlurFilterExt::DTI)->memFree(p_addr);
}
