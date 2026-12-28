#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "MtDTI.h"
#include "MtObject.h"

// Forward declarations
class MtAllocator;
struct MtContact;
class MtDTI;
class MtVector3;

// Declarations
class MtCollisionMpr;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class MtCollisionMpr : public MtObject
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
    MtCollisionMpr(f32 MprEpsilon, u32 MprLoopMax);
    virtual ~MtCollisionMpr() {}
    template <typename CONVEX0, typename CONVEX1> bool findEx(const CONVEX0& shape0, const CONVEX1& shape1, const MtVector3& v0, MtContact& contact0, MtContact& contact1);
    template <typename CONVEX0, typename CONVEX1> bool contactEx(const CONVEX0& shape0, const CONVEX1& shape1, const MtVector3& v0, const MtVector3& v1, MtContact& contact0, MtContact& contact1);
protected:
    f32 mEpsilon;  // offset: 0x8
    u32 mIterator;  // offset: 0xc
public:
    static MyDTI DTI;
};

inline void* MtCollisionMpr::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "MtMemoryAllocator.h"

inline MtCollisionMpr::MtCollisionMpr(f32 MprEpsilon, u32 MprLoopMax) {
    mEpsilon = MprEpsilon;
    mIterator = MprLoopMax;
}

inline MtAllocator* MtCollisionMpr::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::MtCollisionMpr::DTI);
}
