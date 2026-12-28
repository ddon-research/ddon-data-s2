#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../XFramework/cZoneListener.h"
#include "../../XFramework/uFilter.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtVector3;
class MtVector4;
namespace nZone { class cLayoutElement; }

// Declarations
class uSkyGodRaysFilter;
class uTimeCtrlGodRaysFilter;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class uSkyGodRaysFilter : public uGodRaysFilter
{
public:
    class MyDTI;
    struct stSkyGodRayFilterParam;
    class cZoneListenerEffectGodRaysControl;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stSkyGodRayFilterParam
    {
    public:
        u32 time;  // offset: 0x0
        MtVector4 color;  // offset: 0x10
        f32 intensity;  // offset: 0x20
        f32 gammaO;  // offset: 0x24
        f32 gammaI;  // offset: 0x28
    };
public:
    class cZoneListenerEffectGodRaysControl : public cZoneListener
    {
        friend class uSkyGodRaysFilter;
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
        cZoneListenerEffectGodRaysControl();
        virtual ~cZoneListenerEffectGodRaysControl();
        virtual void notified(const nZone::cLayoutElement& e);  // vtable slot 6
        virtual MtVector3 myPos();  // vtable slot 7
        bool isHit();
        void setCheckPos(const MtVector3&);
        bool isInside();
    private:
        bool mbHited;  // offset: 0x2b
        MtVector3 mCheckPos;  // offset: 0x30
        bool mbInside;  // offset: 0x40
    public:
        static MyDTI DTI;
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
    uSkyGodRaysFilter();
    virtual ~uSkyGodRaysFilter();
    virtual void move();  // vtable slot 9
private:
    void checkZone();
    void calcGodRayFilterParam(stSkyGodRayFilterParam* pDst, u32 weatherTime);
public:
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
private:
    bool mInsideFlag;  // offset: 0x141
    f32 mInsideRate;  // offset: 0x144
    f32 mZoneTimer;  // offset: 0x148
    f32 mZoneUpdateTime;  // offset: 0x14c
public:
    static MyDTI DTI;
};

class uTimeCtrlGodRaysFilter : public uGodRaysFilter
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
    uTimeCtrlGodRaysFilter();
    virtual ~uTimeCtrlGodRaysFilter() {}
    virtual void move();  // vtable slot 9
public:
    static MyDTI DTI;
};

inline void* uSkyGodRaysFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uSkyGodRaysFilter::uSkyGodRaysFilter() {
    this->mInsideFlag = false;
    this->mInsideRate = 0.0f;
    this->mZoneUpdateTime = 30.0f;
    this->mZoneTimer = 30.0f;
    this->::uGodRaysFilter::mParam.mDirectionLength = 300000.0f;
}

inline void* uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uTimeCtrlGodRaysFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uTimeCtrlGodRaysFilter::uTimeCtrlGodRaysFilter() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* uSkyGodRaysFilter::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uSkyGodRaysFilter::DTI)->memAlloc(sz, align, ::uSkyGodRaysFilter::DTI.::MtDTI::getID());
}

inline void uSkyGodRaysFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSkyGodRaysFilter::DTI)->memFree(p_addr);
}

inline void* uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::DTI)->memAlloc(sz, align, ::uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::DTI.::MtDTI::getID());
}

inline void uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::DTI)->memFree(p_addr);
}

inline uSkyGodRaysFilter::cZoneListenerEffectGodRaysControl::cZoneListenerEffectGodRaysControl() {
    this->mbHited = false;
    this->mCheckPos = ::MtVector3::Zero;
    this->mbInside = false;
}

inline void* uTimeCtrlGodRaysFilter::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uTimeCtrlGodRaysFilter::DTI)->memAlloc(sz, align, ::uTimeCtrlGodRaysFilter::DTI.::MtDTI::getID());
}

inline void uTimeCtrlGodRaysFilter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uTimeCtrlGodRaysFilter::DTI)->memFree(p_addr);
}
