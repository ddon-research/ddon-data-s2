#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../XFramework/sApp.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;

// Declarations
class sAppExt;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class sAppExt : public sApp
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
    sAppExt();
    virtual ~sAppExt();
    static sAppExt* getInstance();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    static MyDTI DTI;
    static const u32 ArgMax = 256;
protected:
    static sAppExt* mpInstance;
};

inline void* sAppExt::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* sAppExt::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::sAppExt::DTI);
}

inline void* sAppExt::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::sAppExt::DTI.::MtDTI::getID());
}

inline sAppExt::sAppExt() : sApp(nullptr) {
    // unproven
    mpInstance = this;
}

inline void sAppExt::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sAppExt::DTI)->memFree(p_addr);
}
