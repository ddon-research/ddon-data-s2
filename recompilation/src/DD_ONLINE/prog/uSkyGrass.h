#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../XFramework/uGrass.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;

// Declarations
class uSkyGrass;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uSkyGrass : public uGrass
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
    uSkyGrass();
    virtual ~uSkyGrass();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    bool isDisableZone() const;
    void setFixedBillboardEnable(bool);
    virtual u32 getHitLightToModel();  // vtable slot 26
protected:
    void setAmbientOcclusionScale(f32 value);
    f32 getAmbientOcclusionScale();
    void setAmbientOcclusionOffset(f32 value);
    f32 getAmbientOcclusionOffset();
    void setLightMapScale(f32 value);
    f32 getLightMapScale();
    void setLightMapOffset(f32 value);
    f32 getLightMapOffset();
    virtual void setFadeBeginDistance(f32 NewFadeBeginDistance);  // vtable slot 24
    virtual void setFadeEndDistance(f32 NewFadeEndDistance);  // vtable slot 25
private:
    s32 mRnoSG;  // offset: 0x194
    bool mDisableZone;  // offset: 0x198
public:
    static MyDTI DTI;
};

inline void* uSkyGrass::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* uSkyGrass::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uSkyGrass::DTI);
}

inline void* uSkyGrass::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uSkyGrass::DTI.::MtDTI::getID());
}

inline uSkyGrass::uSkyGrass() : uGrass(nullptr) {
    mRnoSG = 0;
    mDisableZone = true;
}

inline void uSkyGrass::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSkyGrass::DTI)->memFree(p_addr);
}
