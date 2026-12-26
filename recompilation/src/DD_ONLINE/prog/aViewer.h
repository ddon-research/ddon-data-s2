#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../XFramework/cArea.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class aViewer;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class aViewer : public cArea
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
    aViewer();
    virtual ~aViewer();
    virtual bool load();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

inline void* aViewer::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline aViewer::aViewer() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* aViewer::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::aViewer::DTI)->memAlloc(sz, align, ::aViewer::DTI.::MtDTI::getID());
}

inline void aViewer::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::aViewer::DTI)->memFree(p_addr);
}
