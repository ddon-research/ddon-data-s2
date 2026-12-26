#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "uHuman.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;

// Declarations
class uPawn;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uPawn : public uHuman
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
    uPawn();
    virtual ~uPawn();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void kill();  // vtable slot 16
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
private:
    virtual void createComponent();  // vtable slot 43
    virtual void setupComponentPtr();  // vtable slot 44
public:
    const MtVector3& getWarpBeforeOfsPos() const;
    void callbackRespawnItem(void* param);
    virtual void callbackOcdRescue(u32 ocdType);  // vtable slot 138
    virtual void callbackRespawn(bool setupFlag);  // vtable slot 139
    void requestTalkVoice();
public:
    MtVector3 mWarpBeforeOfsPos;  // offset: 0x3770
    static MyDTI DTI;
};

inline void* uPawn::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline const MtVector3& uPawn::getWarpBeforeOfsPos() const {
    return mWarpBeforeOfsPos;
}

inline void* uPawn::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uPawn::DTI)->memAlloc(sz, align, ::uPawn::DTI.::MtDTI::getID());
}

inline void uPawn::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uPawn::DTI)->memFree(p_addr);
}

inline uPawn::uPawn() {
    this->::uDDOModel::mUnitId = this->::uDDOModel::mUnitId | 64u;
    this->::uHuman::mVanishEffectType = static_cast<nHuman::VANISH_EFFECT>(1);
    this->mWarpBeforeOfsPos = ::MtVector3::Zero;
    this->::uHuman::mIsUpdateAbility = true;
}
