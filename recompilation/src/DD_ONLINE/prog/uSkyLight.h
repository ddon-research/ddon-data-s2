#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "nWeather.h"
#include "uLightExt.h"

// Forward declarations
class MtAllocator;
class MtDTI;
struct MtFloat2;
class MtObject;
class MtPropertyList;
class MtVector3;

// Declarations
class cDayNightLightParam;
class cLightParamBlink;
class cLightParamCtrl;
class cLightParamNightColor;
class cLightParamTimeCtrl;
class cLightUnitParam;
class cStateTransitionFromGameInfo;
class uDayNightInfiniteLight;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using __uintptr_t = __uint64_t;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;
using uintptr = __uintptr_t;

class cDayNightLightParam : public cWeatherObjectRes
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
    cDayNightLightParam();
    virtual ~cDayNightLightParam() {}
    void lerp(const cDayNightLightParam& a, const cDayNightLightParam& b, f32 rate);
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    MtVector3 mLightColor;  // offset: 0x10
    MtVector3 mRevColor;  // offset: 0x20
    MtVector3 mLightDir;  // offset: 0x30
    MtFloat2 mLightShadowAtten;  // offset: 0x40
    static MyDTI DTI;
};

class cLightUnitParam : public MtObject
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
    cLightUnitParam();
    virtual ~cLightUnitParam() {}
public:
    static MyDTI DTI;
};

class cStateTransitionFromGameInfo : public MtObject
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
    cStateTransitionFromGameInfo();
    virtual ~cStateTransitionFromGameInfo() {}
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void init();  // vtable slot 6
    virtual void update();  // vtable slot 7
    virtual void start();  // vtable slot 8
    virtual void reset();  // vtable slot 9
    virtual void startAfterInit() {}  // vtable slot 10
    virtual void forceEnd();  // vtable slot 11
    f32 getPassageFrame();
    void setPassageFrame(f32 set);
private:
    f32 mPassageFrame;  // offset: 0x8
    bool mStartAfterInit;  // offset: 0xc
public:
    static MyDTI DTI;
};

class cLightParamBlink : public cLightUnitParam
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
    cLightParamBlink();
    virtual ~cLightParamBlink() {}
    void updateBlinkTimer(f32 deltaTime);
    f32 calcBlinkIntensity() const;
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    f32 mBlinkIntensityMax;  // offset: 0x8
    f32 mBlinkIntensityMin;  // offset: 0xc
    f32 mBlinkSpeed;  // offset: 0x10
    f32 mBlinkAmpRandom;  // offset: 0x14
    f32 mBlinkSpeedRandom;  // offset: 0x18
    f32 mBlinkTimer;  // offset: 0x1c
    f32 mBlinkAmpScale;  // offset: 0x20
    f32 mBlinkSpeedScale;  // offset: 0x24
    static MyDTI DTI;
};

class cLightParamNightColor : public cLightUnitParam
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
    cLightParamNightColor();
    virtual ~cLightParamNightColor() {}
    MtVector3 calcBlendColor(const MtVector3& dayColor);
    MtVector3 calcBlendRevColor(const MtVector3& dayRevColor);
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    MtVector3 mNightColor;  // offset: 0x10
    MtVector3 mNightRevColor;  // offset: 0x20
    static MyDTI DTI;
};

class cLightParamTimeCtrl : public cLightUnitParam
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
    cLightParamTimeCtrl();
    virtual ~cLightParamTimeCtrl() {}
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setOnHour(u32 hour);
    void setOnMinute(u32 minute);
    u32 getOnHour();
    u32 getOnMinute() const;
    void setOnChgSec(u32 sec);
    u32 getOnChgSec() const;
    void setOffHour(u32 hour);
    void setOffMinute(u32 minute);
    u32 getOffHour() const;
    u32 getOffMinute() const;
    void setOffChgSec(u32 sec);
    u32 getOffChgSec() const;
    f32 calcLightRate() const;
private:
    u32 mOnTime;  // offset: 0x8
    u32 mOnChgMSec;  // offset: 0xc
    u32 mOffTime;  // offset: 0x10
    u32 mOffChgMSec;  // offset: 0x14
public:
    static MyDTI DTI;
};

class cLightParamCtrl : public cLightUnitParam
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
    cLightParamCtrl();
    virtual ~cLightParamCtrl() {}
    void update(f32 deltaTime);
    f32 calcIntensity();
    MtVector3 calcLightColor();
    MtVector3 calcRevColor();
    MtVector3 calcLightDir();
    MtFloat2 calcLightShadowAtten();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    bool mEnableTimeCtrl;  // offset: 0x8
    bool mEnableBlink;  // offset: 0x9
    bool mEnableNightColor;  // offset: 0xa
    cDayNightLightParam mBaseParam;  // offset: 0x10
    cLightParamTimeCtrl mTimeCtrl;  // offset: 0x60
    cLightParamBlink mBlinkCtrl;  // offset: 0x78
    cLightParamNightColor mNightColorCtrl;  // offset: 0xa0
    static MyDTI DTI;
};

class uDayNightInfiniteLight : public uInfiniteLightExt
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
    uDayNightInfiniteLight();
    virtual ~uDayNightInfiniteLight() {}
    virtual void move();  // vtable slot 9
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    cLightParamCtrl mLightParamCtrl;  // offset: 0x420
    f32 mBlendRate;  // offset: 0x4f0
    uintptr mOldInfiLight;  // offset: 0x4f8
    static MyDTI DTI;
};

inline void* cDayNightLightParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cLightParamBlink::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cLightParamBlink::cLightParamBlink() {
    this->mBlinkIntensityMax = 1.0f;
    this->mBlinkIntensityMin = 0.0f;
    this->mBlinkSpeed = 1.0f;
    this->mBlinkAmpRandom = 0.0f;
    this->mBlinkSpeedRandom = 0.0f;
    this->mBlinkTimer = 0.0f;
    this->mBlinkAmpScale = 1.0f;
    this->mBlinkSpeedScale = 1.0f;
}

inline void* cLightParamCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cLightParamNightColor::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cLightParamTimeCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cLightParamTimeCtrl::cLightParamTimeCtrl() {
    this->mOnTime = 0x3DCC500;
    this->mOnChgMSec = 30000;
    this->mOffTime = 0x4B87F00;
    this->mOffChgMSec = 30000;
}

inline void cLightParamTimeCtrl::setOnChgSec(u32 sec) {
    this->mOnChgMSec = sec * 1000u;
}

inline void cLightParamTimeCtrl::setOffChgSec(u32 sec) {
    this->mOffChgMSec = sec * 1000u;
}

inline void* cLightUnitParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cLightUnitParam::cLightUnitParam() {
}

inline void* cStateTransitionFromGameInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateTransitionFromGameInfo::cStateTransitionFromGameInfo() {
    this->mPassageFrame = 0.0f;
    this->mStartAfterInit = false;
}

inline void* uDayNightInfiniteLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cDayNightLightParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDayNightLightParam::DTI)->memFree(p_addr);
}

inline void* cLightParamBlink::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cLightParamBlink::DTI)->memAlloc(sz, align, ::cLightParamBlink::DTI.::MtDTI::getID());
}

inline void cLightParamBlink::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cLightParamBlink::DTI)->memFree(p_addr);
}

inline void cLightParamCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cLightParamCtrl::DTI)->memFree(p_addr);
}

inline void* cLightParamNightColor::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cLightParamNightColor::DTI)->memAlloc(sz, align, ::cLightParamNightColor::DTI.::MtDTI::getID());
}

inline void cLightParamNightColor::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cLightParamNightColor::DTI)->memFree(p_addr);
}

inline cLightParamNightColor::cLightParamNightColor() {
    this->mNightColor = ::MtVector3::One;
    this->mNightRevColor = ::MtVector3::Zero;
}

inline void* cLightParamTimeCtrl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cLightParamTimeCtrl::DTI)->memAlloc(sz, align, ::cLightParamTimeCtrl::DTI.::MtDTI::getID());
}

inline void cLightParamTimeCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cLightParamTimeCtrl::DTI)->memFree(p_addr);
}

inline void* cLightUnitParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cLightUnitParam::DTI)->memAlloc(sz, align, ::cLightUnitParam::DTI.::MtDTI::getID());
}

inline void cLightUnitParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cLightUnitParam::DTI)->memFree(p_addr);
}

inline void* cStateTransitionFromGameInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateTransitionFromGameInfo::DTI)->memAlloc(sz, align, ::cStateTransitionFromGameInfo::DTI.::MtDTI::getID());
}

inline void cStateTransitionFromGameInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateTransitionFromGameInfo::DTI)->memFree(p_addr);
}

inline MtAllocator* uDayNightInfiniteLight::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uDayNightInfiniteLight::DTI);
}

inline void uDayNightInfiniteLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uDayNightInfiniteLight::DTI)->memFree(p_addr);
}
