#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "uEffect.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class cDraw;

// Declarations
class uCameraEffect;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class uCameraEffect : public uEffect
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
    uCameraEffect();
    virtual ~uCameraEffect();
    virtual void moveAfter();  // vtable slot 10
    virtual void draw(cDraw* pDraw);  // vtable slot 12
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void updateWorldMatrix();  // vtable slot 26
    bool getRepeatFlag() const;
    void setRepeatFlag(bool);
    bool getYAngleFlag() const;
    void setYAngleFlag(bool);
private:
    f32 calcAngleLimit(f32 Angle);
    void repeatParticlePos();
private:
    bool mRepeatFlag;  // offset: 0x254
    bool mYAngleFlag;  // offset: 0x255
public:
    static MyDTI DTI;
};

inline void* uCameraEffect::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* uCameraEffect::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uCameraEffect::DTI);
}

inline void uCameraEffect::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCameraEffect::DTI)->memFree(p_addr);
}
