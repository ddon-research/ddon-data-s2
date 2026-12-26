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
class cOcdParamChangeEnemy;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cOcdParamChangeEnemy : public cOcdBase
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
    cOcdParamChangeEnemy();
    virtual ~cOcdParamChangeEnemy() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

inline void* cOcdParamChangeEnemy::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdParamChangeEnemy::cOcdParamChangeEnemy() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cOcdParamChangeEnemy::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdParamChangeEnemy::DTI)->memAlloc(sz, align, ::cOcdParamChangeEnemy::DTI.::MtDTI::getID());
}

inline void cOcdParamChangeEnemy::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdParamChangeEnemy::DTI)->memFree(p_addr);
}
