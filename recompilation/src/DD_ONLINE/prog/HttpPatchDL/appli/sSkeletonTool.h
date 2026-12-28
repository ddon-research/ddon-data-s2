#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../../MT/MtDTI.h"
#include "../../../../XFramework/sTool.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class sSkeletonTool;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class sSkeletonTool : public sTool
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
    sSkeletonTool(u32 buf_size);
public:
    static MyDTI DTI;
};

inline void* sSkeletonTool::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline MtAllocator* sSkeletonTool::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::sSkeletonTool::DTI);
}

inline void* sSkeletonTool::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::sSkeletonTool::DTI.::MtDTI::getID());
}

inline sSkeletonTool::sSkeletonTool(u32 buf_size) : sTool(buf_size) {
}

inline void sSkeletonTool::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sSkeletonTool::DTI)->memFree(p_addr);
}
