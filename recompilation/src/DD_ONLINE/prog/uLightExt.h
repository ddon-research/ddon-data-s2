#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cZoneUnitCtrl.h"
#include "../../XFramework/uLight.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class cZoneUnitCtrl;
class uCoord;
class uDDOModel;
class uLight;

// Declarations
class Bind;
class uBlinkPointLight;
class uBlinkSpotLight;
class uEventPrioInfiniteLight;
class uHemiSphereLightExt;
class uInfiniteLightExt;
class uLanternLight;
class uPointLightExt;
class uSpotLightExt;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class Bind : public MtObject
{
public:
    enum
    {
        TYPE_NONE = 0,
        TYPE_CAMERA_TARGET = 1,
        TYPE_CAMERA_LANTERN = 2,
        TYPE_CAMERA_SCARE = 3,
        TYPE_MODEL_EM = 4,
        TYPE_MODEL_SM = 5,
        TYPE_MODEL_IT = 6,
        TYPE_MODEL_PL = 7,
        TYPE_MODEL_PL_CAM = 8,
        TYPE_MODEL_CHR_CAM = 9,
        TYPE_NUM = 10,
    };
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
    Bind();
    virtual ~Bind();
    const Bind& operator=(const Bind& other);
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    void applyUnit(uLight* pul, u32 type);
    uDDOModel* getTarget();
public:
    s32 mBindType;  // offset: 0x8
    u8 mLayoutNo0;  // offset: 0xc
    u16 mLayoutNo1;  // offset: 0xe
    s32 mJointNo;  // offset: 0x10
    MtVector3 mFakeAngle;  // offset: 0x20
    static MyDTI DTI;
};

class uHemiSphereLightExt : public uHemiSphereLight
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
    uHemiSphereLightExt();
    virtual ~uHemiSphereLightExt();
    virtual void moveAfter();  // vtable slot 10
public:
    static MyDTI DTI;
};

class uInfiniteLightExt : public uInfiniteLight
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
    uInfiniteLightExt();
    virtual ~uInfiniteLightExt();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
public:
    Bind mBind;  // offset: 0x3f0
    static MyDTI DTI;
};

class uLanternLight : public uPointLight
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
    uLanternLight();
    virtual ~uLanternLight();
    uCoord* getParent();
    u32 getParentNo();
public:
    static MyDTI DTI;
};

class uPointLightExt : public uPointLight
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
    uPointLightExt();
    virtual ~uPointLightExt();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    bool isDisableZone() const;
    void setDisableZone(bool v);
    const MtVector3& getOffset() const;
    void setOffset(const MtVector3& ofs);
    void setEnableSchedulerWorldOffset(bool f);
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
    void resetZoneUnitCtrl();
    const MtVector3& getBaseLightColor() const;
    void setBaseLightColor(const MtVector3& v);
private:
    void setColor(const MtVector3&);
public:
    Bind mBind;  // offset: 0x480
protected:
    cZoneUnitCtrl mZoneUnitCtrl;  // offset: 0x4b0
    bool mDisableZone;  // offset: 0x4d0
    bool mEnableSchedulerWorldOffset;  // offset: 0x4d1
    bool mEnableMoveDraw;  // offset: 0x4d2
    bool mRnoPLE;  // offset: 0x4d3
    bool mMoveSkip;  // offset: 0x4d4
    f32 mZoneIntensityBlend;  // offset: 0x4d8
    MtVector3 mOffset;  // offset: 0x4e0
    MtVector3 mBaseLightColor;  // offset: 0x4f0
public:
    static MyDTI DTI;
};

class uSpotLightExt : public uSpotLight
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
    uSpotLightExt();
    virtual ~uSpotLightExt();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    bool isDisableZone() const;
    const MtVector3& getOffset() const;
    void setOffset(const MtVector3& ofs);
    void setEnableSchedulerWorldOffset(bool f);
    void resetZoneUnitCtrl();
    const MtVector3& getBaseLightColor() const;
    void setBaseLightColor(const MtVector3& v);
private:
    void setColor(const MtVector3&);
public:
    Bind mBind;  // offset: 0x4c0
protected:
    cZoneUnitCtrl mZoneUnitCtrl;  // offset: 0x4f0
    bool mDisableZone;  // offset: 0x510
    bool mEnableSchedulerWorldOffset;  // offset: 0x511
    bool mEnableMoveDraw;  // offset: 0x512
    bool mRnoSLE;  // offset: 0x513
    bool mMoveSkip;  // offset: 0x514
    f32 mZoneIntensityBlend;  // offset: 0x518
    MtVector3 mOffset;  // offset: 0x520
    MtVector3 mBaseLightColor;  // offset: 0x530
public:
    static MyDTI DTI;
};

class uBlinkPointLight : public uPointLightExt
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
    uBlinkPointLight();
    virtual ~uBlinkPointLight();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void move();  // vtable slot 9
    MtVector3 getLightColor() const;
    void setLightColor(const MtVector3& v);
    void setBlinkEnable(bool);
    void setBlinkIntensityMax(f32);
    f32 getBlinkIntensityMax();
    void setBlinkIntensityMin(f32);
    f32 getBlinkIntensityMin();
    void setBlinkSpeed(f32);
    f32 getBlinkSpeed();
    void setBlinkAmpRandom(f32);
    f32 getBlinkAmpRandom();
    void setBlinkSpeedRandom(f32);
    f32 getBlinkSpeedRandom();
protected:
    bool isBlinkEnable();
private:
    bool mBlinkEnable;  // offset: 0x500
    MtVector3 mLightColor;  // offset: 0x510
    f32 mBlinkIntensityMax;  // offset: 0x520
    f32 mBlinkIntensityMin;  // offset: 0x524
    f32 mBlinkSpeed;  // offset: 0x528
    f32 mBlinkAmpRandom;  // offset: 0x52c
    f32 mBlinkSpeedRandom;  // offset: 0x530
    f32 mBlinkTimer;  // offset: 0x534
    f32 mBlinkAmpScale;  // offset: 0x538
    f32 mBlinkSpeedScale;  // offset: 0x53c
public:
    static MyDTI DTI;
};

class uBlinkSpotLight : public uSpotLightExt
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
    uBlinkSpotLight();
    virtual ~uBlinkSpotLight();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void move();  // vtable slot 9
    MtVector3 getLightColor() const;
    void setLightColor(const MtVector3& v);
protected:
    bool isBlinkEnable();
private:
    bool mBlinkEnable;  // offset: 0x540
    MtVector3 mLightColor;  // offset: 0x550
    f32 mBlinkIntensityMax;  // offset: 0x560
    f32 mBlinkIntensityMin;  // offset: 0x564
    f32 mBlinkSpeed;  // offset: 0x568
    f32 mBlinkAmpRandom;  // offset: 0x56c
    f32 mBlinkSpeedRandom;  // offset: 0x570
    f32 mBlinkTimer;  // offset: 0x574
    f32 mBlinkAmpScale;  // offset: 0x578
    f32 mBlinkSpeedScale;  // offset: 0x57c
public:
    static MyDTI DTI;
};

class uEventPrioInfiniteLight : public uInfiniteLightExt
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
    uEventPrioInfiniteLight();
public:
    static MyDTI DTI;
};

inline void* Bind::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uBlinkPointLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtVector3 uBlinkPointLight::getLightColor() const {
    return this->mLightColor;
}

inline void* uBlinkSpotLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtVector3 uBlinkSpotLight::getLightColor() const {
    return this->mLightColor;
}

inline void* uEventPrioInfiniteLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uEventPrioInfiniteLight::uEventPrioInfiniteLight() {
    this->::uLight::mPriority = 220;
}

inline void* uHemiSphereLightExt::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uInfiniteLightExt::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uLanternLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uPointLightExt::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uSpotLightExt::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* Bind::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::Bind::DTI)->memAlloc(sz, align, ::Bind::DTI.::MtDTI::getID());
}

inline uCoord* uLanternLight::getParent() {
    return mpParent;
}

inline u32 uLanternLight::getParentNo() {
    return mParentNo;
}

inline void uPointLightExt::setBaseLightColor(const MtVector3& v) {
    mBaseLightColor = v;
}

inline void uPointLightExt::setDisableZone(bool v) {
    mDisableZone = v;
}

inline void uPointLightExt::setEnableSchedulerWorldOffset(bool f) {
    mEnableSchedulerWorldOffset = f;
}

inline void* uSpotLightExt::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uSpotLightExt::DTI)->memAlloc(sz, align, ::uSpotLightExt::DTI.::MtDTI::getID());
}

inline void uSpotLightExt::setBaseLightColor(const MtVector3& v) {
    mBaseLightColor = v;
}

inline void uSpotLightExt::setEnableSchedulerWorldOffset(bool f) {
    mEnableSchedulerWorldOffset = f;
}

inline void Bind::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::Bind::DTI)->memFree(p_addr);
}

inline Bind::Bind() {
    this->mBindType = 0;
    this->mLayoutNo0 = 0;
    this->mLayoutNo1 = 0;
    this->mJointNo = -1;
    this->mFakeAngle = ::MtVector3::Zero;
}

inline void* uBlinkPointLight::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uBlinkPointLight::DTI)->memAlloc(sz, align, ::uBlinkPointLight::DTI.::MtDTI::getID());
}

inline void uBlinkPointLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uBlinkPointLight::DTI)->memFree(p_addr);
}

inline uBlinkPointLight::uBlinkPointLight() {
    this->mBlinkEnable = false;
    this->mLightColor = ::MtVector3::One;
    this->mBlinkIntensityMax = 1.0f;
    this->mBlinkIntensityMin = 0.0f;
    this->mBlinkSpeed = 1.0f;
    this->mBlinkTimer = 0.0f;
    this->mBlinkAmpScale = 1.0f;
    this->mBlinkSpeedScale = 1.0f;
    this->mBlinkAmpRandom = 0.0f;
    this->mBlinkSpeedRandom = 0.0f;
}

inline void* uBlinkSpotLight::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uBlinkSpotLight::DTI)->memAlloc(sz, align, ::uBlinkSpotLight::DTI.::MtDTI::getID());
}

inline void uBlinkSpotLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uBlinkSpotLight::DTI)->memFree(p_addr);
}

inline uBlinkSpotLight::uBlinkSpotLight() {
    this->mBlinkEnable = false;
    this->mLightColor = ::MtVector3::One;
    this->mBlinkIntensityMax = 1.0f;
    this->mBlinkIntensityMin = 0.0f;
    this->mBlinkSpeed = 1.0f;
    this->mBlinkTimer = 0.0f;
    this->mBlinkAmpScale = 1.0f;
    this->mBlinkSpeedScale = 1.0f;
    this->mBlinkAmpRandom = 0.0f;
    this->mBlinkSpeedRandom = 0.0f;
}

inline void* uEventPrioInfiniteLight::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uEventPrioInfiniteLight::DTI)->memAlloc(sz, align, ::uEventPrioInfiniteLight::DTI.::MtDTI::getID());
}

inline void uEventPrioInfiniteLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uEventPrioInfiniteLight::DTI)->memFree(p_addr);
}

inline void* uHemiSphereLightExt::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uHemiSphereLightExt::DTI)->memAlloc(sz, align, ::uHemiSphereLightExt::DTI.::MtDTI::getID());
}

inline void uHemiSphereLightExt::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uHemiSphereLightExt::DTI)->memFree(p_addr);
}

inline MtAllocator* uInfiniteLightExt::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uInfiniteLightExt::DTI);
}

inline void uInfiniteLightExt::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uInfiniteLightExt::DTI)->memFree(p_addr);
}

inline MtAllocator* uLanternLight::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uLanternLight::DTI);
}

inline void uLanternLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uLanternLight::DTI)->memFree(p_addr);
}

inline MtAllocator* uPointLightExt::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uPointLightExt::DTI);
}

inline void uPointLightExt::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uPointLightExt::DTI)->memFree(p_addr);
}

inline void uSpotLightExt::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSpotLightExt::DTI)->memFree(p_addr);
}
