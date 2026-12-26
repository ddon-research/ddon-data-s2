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
class cOcdErosionCancel;
class cOcdPhysMagicChange;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cOcdErosionCancel : public cOcdBase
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
    cOcdErosionCancel();
    virtual ~cOcdErosionCancel() {}
protected:
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void multiInit(bool initFlag);  // vtable slot 12
    void setCancelTime();
public:
    static MyDTI DTI;
};

class cOcdPhysMagicChange : public cOcdBase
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
    cOcdPhysMagicChange();
    virtual ~cOcdPhysMagicChange() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
protected:
    void callInitEffect();
    virtual void updateEfcHandle();  // vtable slot 8
public:
    static MyDTI DTI;
};

inline void* cOcdErosionCancel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdErosionCancel::cOcdErosionCancel() {
}

inline void* cOcdPhysMagicChange::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdPhysMagicChange::cOcdPhysMagicChange() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cOcdErosionCancel::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdErosionCancel::DTI)->memAlloc(sz, align, ::cOcdErosionCancel::DTI.::MtDTI::getID());
}

inline void cOcdErosionCancel::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdErosionCancel::DTI)->memFree(p_addr);
}

inline void* cOcdPhysMagicChange::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdPhysMagicChange::DTI)->memAlloc(sz, align, ::cOcdPhysMagicChange::DTI.::MtDTI::getID());
}

inline void cOcdPhysMagicChange::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdPhysMagicChange::DTI)->memFree(p_addr);
}
