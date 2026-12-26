#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "uHuman.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cEfcHandle;
class uGUIGaugeNpc;

// Declarations
class uPlayer;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uPlayer : public uHuman
{
    friend class uGUIGaugeNpc;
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
    uPlayer();
    virtual ~uPlayer();
    virtual void setup();  // vtable slot 6
    virtual void createComponent();  // vtable slot 43
    virtual void setupComponentPtr();  // vtable slot 44
    void before();
    void update();
    virtual void kill();  // vtable slot 16
    virtual const MtVector3 getDefaultTargetPos();  // vtable slot 67
    void setIsTargetIconOff(bool flg);
    bool isTargetIconOff() const;
    virtual void updateEfcHandle();  // vtable slot 58
private:
    bool mIsDying;  // offset: 0x376c
    cEfcHandle* mpDyingEfcHandle;  // offset: 0x3770
    bool mIsTargetIconOff;  // offset: 0x3778
public:
    static MyDTI DTI;
};

inline void* uPlayer::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uPlayer::uPlayer() {
    this->::uHuman::mpKeyCommand = nullptr;
    this->::uDDOModel::mUnitId = this->::uDDOModel::mUnitId | 8u;
    this->mpDyingEfcHandle = nullptr;
    this->mIsDying = false;
    this->::uHuman::mIsUpdateAbility = true;
    this->mIsTargetIconOff = false;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void uPlayer::setIsTargetIconOff(bool flg) {
    mIsTargetIconOff = flg;
}

inline void* uPlayer::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uPlayer::DTI)->memAlloc(sz, align, ::uPlayer::DTI.::MtDTI::getID());
}

inline void uPlayer::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uPlayer::DTI)->memFree(p_addr);
}
