#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../XFramework/uShadow.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtVector3;
class cDraw;
class uPointLight;

// Declarations
class uLightSpaceShadowExt;
class uPointShadowExt;
class uSpotShadowExt;
class uStableShadowExt;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uLightSpaceShadowExt : public uLightSpaceShadow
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
    uLightSpaceShadowExt();
    virtual ~uLightSpaceShadowExt();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    virtual void sync();  // vtable slot 11
    virtual void draw(cDraw* pDraw);  // vtable slot 12
public:
    static MyDTI DTI;
};

class uPointShadowExt : public uPointShadow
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
    uPointShadowExt();
    virtual ~uPointShadowExt();
    virtual void move();  // vtable slot 9
    virtual void setup();  // vtable slot 6
    virtual void moveAfter();  // vtable slot 10
    virtual void sync();  // vtable slot 11
    virtual void draw(cDraw* pDraw);  // vtable slot 12
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setLightPosOffset(const MtVector3& offset);
protected:
    virtual MtVector3 getLightPos(uPointLight* pLight);  // vtable slot 39
private:
    bool mDisableZone;  // offset: 0x2f0
    MtVector3 mLightOffset;  // offset: 0x300
public:
    static MyDTI DTI;
};

class uSpotShadowExt : public uSpotShadow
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
    uSpotShadowExt();
    virtual ~uSpotShadowExt();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    virtual void sync();  // vtable slot 11
    virtual void draw(cDraw* pDraw);  // vtable slot 12
public:
    static MyDTI DTI;
};

class uStableShadowExt : public uStableShadow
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
    uStableShadowExt();
    virtual ~uStableShadowExt();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    virtual void sync();  // vtable slot 11
    virtual void draw(cDraw* pDraw);  // vtable slot 12
public:
    static MyDTI DTI;
};

inline void* uLightSpaceShadowExt::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uLightSpaceShadowExt::uLightSpaceShadowExt() {
}

inline void* uPointShadowExt::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uSpotShadowExt::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uSpotShadowExt::uSpotShadowExt() {
}

inline void* uStableShadowExt::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uStableShadowExt::uStableShadowExt() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void uPointShadowExt::setLightPosOffset(const MtVector3& offset) {
    mLightOffset = offset;
}

inline void* uLightSpaceShadowExt::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uLightSpaceShadowExt::DTI)->memAlloc(sz, align, ::uLightSpaceShadowExt::DTI.::MtDTI::getID());
}

inline void uLightSpaceShadowExt::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uLightSpaceShadowExt::DTI)->memFree(p_addr);
}

inline MtAllocator* uPointShadowExt::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uPointShadowExt::DTI);
}

inline void uPointShadowExt::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uPointShadowExt::DTI)->memFree(p_addr);
}

inline void* uSpotShadowExt::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uSpotShadowExt::DTI)->memAlloc(sz, align, ::uSpotShadowExt::DTI.::MtDTI::getID());
}

inline void uSpotShadowExt::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSpotShadowExt::DTI)->memFree(p_addr);
}

inline void* uStableShadowExt::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uStableShadowExt::DTI)->memAlloc(sz, align, ::uStableShadowExt::DTI.::MtDTI::getID());
}

inline void uStableShadowExt::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uStableShadowExt::DTI)->memFree(p_addr);
}
