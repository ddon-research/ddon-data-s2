#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "cUnit.h"
#include "uCloud.h"
#include "uSky.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class cDraw;
class uCloudControl;
class uHemiSphereLight;
class uInfiniteLight;
class uSky;

// Declarations
class uWeather;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class uWeather : public cUnit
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
    uWeather();
    virtual ~uWeather();
    virtual void setup();  // vtable slot 6
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    u32 getLightUnitLine() const;
    void setLightUnitLine(u32 l);
    uInfiniteLight* getInfiniteLight() const;
    uHemiSphereLight* getHemiSphereLight() const;
    f32 getInfiniteLightScale() const;
    void setInfiniteLightScale(f32 s);
    f32 getHemiSphereLightScale() const;
    void setHemiSphereLightScale(f32 s);
    f32 getCloudSunColorScale() const;
    void setCloudSunColorScale(f32 s);
    f32 getCloudAmbientColorScale() const;
    void setCloudAmbientColorScale(f32 s);
private:
    uSky mSkyUnit;  // offset: 0x50
    uCloudControl mCloudUnit[4];  // offset: 0x550
    uInfiniteLight* mpInfiniteLight;  // offset: 0x990
    uHemiSphereLight* mpHemiSphereLight;  // offset: 0x998
    f32 mInfiniteLightScale;  // offset: 0x9a0
    f32 mHemiSphereLightScale;  // offset: 0x9a4
    f32 mCloudSunColorScale;  // offset: 0x9a8
    f32 mCloudAmbientColorScale;  // offset: 0x9ac
    u32 mLightUnitLine;  // offset: 0x9b0
    bool mStandBy;  // offset: 0x9b4
public:
    static MyDTI DTI;
private:
    static const u32 mCloudControlNum = 4;
};

inline void* uWeather::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* uWeather::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uWeather::DTI);
}

inline void uWeather::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uWeather::DTI)->memFree(p_addr);
}
