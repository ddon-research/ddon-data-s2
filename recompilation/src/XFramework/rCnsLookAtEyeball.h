#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "rConstraint.h"

// Forward declarations
class MtAllocator;
class MtDTI;
struct MtFloat3;
class MtObject;
class MtPropertyList;
class MtStream;
class uCnsLookAtEyeball;

// Declarations
class rCnsLookAtEyeball;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class rCnsLookAtEyeball : public rConstraint
{
    friend class uCnsLookAtEyeball;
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
    rCnsLookAtEyeball();
    virtual ~rCnsLookAtEyeball();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual void clear();  // vtable slot 15
protected:
    MtFloat3 mTargetPos;  // offset: 0x78
    u32 mTargetJointNo;  // offset: 0x84
    u32 mREyeJointNo;  // offset: 0x88
    u32 mLEyeJointNo;  // offset: 0x8c
    f32 mRotLimitInside;  // offset: 0x90
    f32 mRotLimitOutside;  // offset: 0x94
    f32 mRotLimitUp;  // offset: 0x98
    f32 mRotLimitDown;  // offset: 0x9c
public:
    static MyDTI DTI;
    static const u32 DATA_VERSION = 0;
};

inline void* rCnsLookAtEyeball::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rCnsLookAtEyeball::rCnsLookAtEyeball() {
    this->::cResource::mAttr = 16;
    this->mTargetPos.x = 0.0f;
    this->mTargetPos.y = 0.0f;
    this->mTargetPos.z = 0.0f;
    this->mREyeJointNo = 0;
    this->mLEyeJointNo = 255;
    this->mRotLimitInside = 180.0f;
    this->mRotLimitOutside = 180.0f;
    this->mRotLimitUp = 180.0f;
    this->mRotLimitDown = 180.0f;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* rCnsLookAtEyeball::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rCnsLookAtEyeball::DTI)->memAlloc(sz, align, ::rCnsLookAtEyeball::DTI.::MtDTI::mID);
}

inline void rCnsLookAtEyeball::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rCnsLookAtEyeball::DTI)->memFree(p_addr);
}
