#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../XFramework/uShadow.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class cDraw;

// Declarations
class uSkyStableShadow;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class uSkyStableShadow : public uStableShadow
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
    uSkyStableShadow();
    virtual ~uSkyStableShadow();
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    void setShadowViewDistanceEx(f32);
    void setShadowDepthBiasEx(f32);
    void setShadowSlopeScaledDepthBiasEx(f32);
    void setShadowDistanceScaledDepthBiasEx(f32);
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
private:
    f32 mShadowViewDistanceEx;  // offset: 0x1dc
    f32 mShadowDepthBiasEx;  // offset: 0x1e0
    f32 mShadowSlopeScaledDepthBiasEx;  // offset: 0x1e4
    f32 mShadowDistanceScaledDepthBiasEx;  // offset: 0x1e8
public:
    static MyDTI DTI;
};

inline void* uSkyStableShadow::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uSkyStableShadow::uSkyStableShadow() {
    this->mShadowViewDistanceEx = 8192.0f;
    this->mShadowDepthBiasEx = 0.0f;
    this->mShadowSlopeScaledDepthBiasEx = 0.0f;
    this->mShadowDistanceScaledDepthBiasEx = 0.0f;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* uSkyStableShadow::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uSkyStableShadow::DTI)->memAlloc(sz, align, ::uSkyStableShadow::DTI.::MtDTI::getID());
}

inline void uSkyStableShadow::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSkyStableShadow::DTI)->memFree(p_addr);
}
