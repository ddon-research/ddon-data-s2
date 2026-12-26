#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtPropertyList;
class cEfcHandle;
class uDDOModel;

// Declarations
class cLoopEffectCtrl;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cLoopEffectCtrl : public MtObject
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
    cLoopEffectCtrl();
    virtual ~cLoopEffectCtrl();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setup();
    void updatePtr();
    void updateEfcHandle();
    void init();
    void move();
    void final();
    void changeActive(bool active);
    void setEffParam(s32 epvIndex, s32 epvElement, f32 LoopTime);
    void setOwner(uDDOModel* pModel);
    bool isActive() const;
private:
    f32 mEffLoopTimer;  // offset: 0x8
    f32 mEffLoopTimerMax;  // offset: 0xc
    bool mIsActive;  // offset: 0x10
    cEfcHandle* mpEfcHandle;  // offset: 0x18
    s32 mEpvIndex;  // offset: 0x20
    s32 mEpvElement;  // offset: 0x24
    uDDOModel* mpModel;  // offset: 0x28
public:
    static MyDTI DTI;
};

inline void* cLoopEffectCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cLoopEffectCtrl::cLoopEffectCtrl() {
    this->mEffLoopTimer = 0.0f;
    this->mEffLoopTimerMax = 40.0f;
    this->mIsActive = false;
    this->mpEfcHandle = nullptr;
    this->mEpvIndex = -1;
    this->mEpvElement = -1;
    this->mpModel = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cLoopEffectCtrl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cLoopEffectCtrl::DTI)->memAlloc(sz, align, ::cLoopEffectCtrl::DTI.::MtDTI::getID());
}

inline void cLoopEffectCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cLoopEffectCtrl::DTI)->memFree(p_addr);
}
