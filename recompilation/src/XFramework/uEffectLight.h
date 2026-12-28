#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "cEffect.h"
#include "uLight.h"
#include "uLightShaft.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cSynchronization;
class cUnit;

// Declarations
class uSynchroLightShaft;
class uSynchroPointLight;
class uSynchroSpotLight;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class uSynchroLightShaft : public uLightShaft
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
    uSynchroLightShaft();
    uSynchroLightShaft(cUnit* pParent);
    virtual ~uSynchroLightShaft() {}
    virtual void move();  // vtable slot 9
    virtual void sync();  // vtable slot 11
    virtual void moveAfter();  // vtable slot 10
    void update(u32 DrawMode, u32 DrawView);
    void enableCulling(const MtVector3& Pos, f32 DistSq);
    void disableCulling();
    void enableBoundary(const cSynchronization::BoundaryParam& Param);
    void disableBoundary();
private:
    cSynchronization mSynchronization;  // offset: 0xe0
public:
    static MyDTI DTI;
};

class uSynchroPointLight : public uPointLight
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
    uSynchroPointLight();
    uSynchroPointLight(cUnit* pParent);
    virtual ~uSynchroPointLight() {}
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    void update(u32 DrawMode, u32 DrawView);
    void enableCulling(const MtVector3& Pos, f32 DistSq);
    void disableCulling();
    void enableBoundary(const cSynchronization::BoundaryParam& Param);
    void disableBoundary();
    void updateAttenuation(f32 Start, f32 End);
    bool isRevisionEffectColor();
    void setIsRevisionEffectColor(bool set);
private:
    cSynchronization mSynchronization;  // offset: 0x480
    bool mIsRevisionEffectColor;  // offset: 0x4f0
public:
    static MyDTI DTI;
};

class uSynchroSpotLight : public uSpotLight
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
    uSynchroSpotLight();
    uSynchroSpotLight(cUnit* pParent);
    virtual ~uSynchroSpotLight() {}
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    void update(u32 DrawMode, u32 DrawView);
    void enableCulling(const MtVector3& Pos, f32 DistSq);
    void disableCulling();
    void enableBoundary(const cSynchronization::BoundaryParam& Param);
    void disableBoundary();
    void updateAttenuation(f32 Start, f32 End, f32 Cone, f32 Spread);
private:
    cSynchronization mSynchronization;  // offset: 0x4c0
public:
    static MyDTI DTI;
};

inline void* uSynchroLightShaft::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uSynchroPointLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uSynchroSpotLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* uSynchroLightShaft::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uSynchroLightShaft::DTI);
}

inline bool uSynchroPointLight::isRevisionEffectColor() {
    return mIsRevisionEffectColor;
}

inline void uSynchroPointLight::setIsRevisionEffectColor(bool set) {
    mIsRevisionEffectColor = set;
}

inline void uSynchroLightShaft::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSynchroLightShaft::DTI)->memFree(p_addr);
}

inline void uSynchroPointLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSynchroPointLight::DTI)->memFree(p_addr);
}

inline void uSynchroSpotLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSynchroSpotLight::DTI)->memFree(p_addr);
}
