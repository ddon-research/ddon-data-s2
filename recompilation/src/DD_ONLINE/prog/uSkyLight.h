#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "nWeather.h"
#include "../../XFramework/uLight.h"
#include "uLightExt.h"

// Forward declarations
class MtAllocator;
class MtDTI;
struct MtFloat2;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class cDraw;
class uInfiniteLightExt;
class uLight;
class uSpotLightExt;

// Declarations
class cDayNightLightParam;
class cLightParamBlink;
class cLightParamCtrl;
class cLightParamNightColor;
class cLightParamTimeCtrl;
class cLightUnitParam;
class cSTFInfLEnemyActionSpritDragon;
class cSTFLight;
class cSTFSpotLEnemyActionSpritDragon;
class cStateTransitionFromGameInfo;
class uDNInfLightStateTransSpritDragon;
class uDNSpotLightStateTransSpritDragon;
class uDayNightHemiSphereLight;
class uDayNightInfiniteLight;
class uDayNightPointLight;
class uDayNightSpotLight;
class uSkyHemiSphereLight;
class uSkyInfiniteLight;
class uSkySpotLight;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using __uintptr_t = __uint64_t;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;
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
    friend class cSTFInfLEnemyActionSpritDragon;
    friend class cSTFSpotLEnemyActionSpritDragon;
    friend class uDNInfLightStateTransSpritDragon;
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

class uSkyHemiSphereLight : public uHemiSphereLight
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
    uSkyHemiSphereLight();
    virtual ~uSkyHemiSphereLight();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void move();  // vtable slot 9
    MtVector3 getNightColor() const;
    void setNightColor(const MtVector3& v);
    MtVector3 getNightRevColor() const;
    void setNightRevColor(const MtVector3& v);
    const MtVector3& getLightDir() const;
    void setLightDir(const MtVector3&);
private:
    MtVector3 mLightColorNight;  // offset: 0x400
    MtVector3 mLightRevColorNight;  // offset: 0x410
    MtVector3 mLightDir;  // offset: 0x420
    bool mEnableRev;  // offset: 0x430
public:
    static MyDTI DTI;
};

class uSkyInfiniteLight : public uInfiniteLight
{
public:
    enum
    {
        LIGHT_TYPE_MAIN = 0,
        LIGHT_TYPE_SUB = 1,
        LIGHT_TYPE_WATER = 2,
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
    uSkyInfiniteLight();
    virtual ~uSkyInfiniteLight();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void move();  // vtable slot 9
    virtual void kill();  // vtable slot 16
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    MtVector3 getNightColor() const;
    void setNightColor(const MtVector3& v);
    const MtVector3& getLightDir() const;
    void setLightDir(const MtVector3&);
    f32 getLightScale();
    void setLightScale(f32);
    u8 getLightType();
    void setLightType(u8);
    void setShadowAttenEx(const MtFloat2& v);
    void updateShadowAtten(f32 scale);
private:
    void moveMain();
    void moveSub();
private:
    u8 mLightType;  // offset: 0x3f0
    bool mEnableNight;  // offset: 0x3f1
    f32 mLightScale;  // offset: 0x3f4
    MtVector3 mLightColorNight;  // offset: 0x400
    MtVector3 mLightDir;  // offset: 0x410
    MtFloat2 mShadowAttenEx;  // offset: 0x420
    MtFloat2 mDayShadowAttenEx;  // offset: 0x428
    MtFloat2 mNightShadowAttenEx;  // offset: 0x430
    f32 mColorScale;  // offset: 0x438
public:
    static MyDTI DTI;
};

class uSkySpotLight : public uSpotLightExt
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
    uSkySpotLight();
    virtual ~uSkySpotLight();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    MtVector3 getLightColor() const;
    void setLightColor(const MtVector3& v);
    MtVector3 getLightOffset() const;
    void setLightOffset(const MtVector3& v);
    void setShadowAttenEx(const MtFloat2& v);
    void updateShadowAtten(f32 scale);
private:
    MtVector3 mLightColor;  // offset: 0x540
    MtVector3 mLightOffset;  // offset: 0x550
    MtFloat2 mShadowAttenEx;  // offset: 0x560
    f32 mColorScale;  // offset: 0x568
    f32 mMax;  // offset: 0x56c
    f32 mMin;  // offset: 0x570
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

class cSTFLight : public cStateTransitionFromGameInfo
{
    friend class cSTFSpotLEnemyActionSpritDragon;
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
    cSTFLight();
    virtual ~cSTFLight() {}
    virtual void reflect() {}  // vtable slot 12
    virtual void setOwner(uLight* set);  // vtable slot 13
    virtual uLight* getOwner();  // vtable slot 14
private:
    uLight* mpOwner;  // offset: 0x10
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

class cSTFInfLEnemyActionSpritDragon : public cSTFLight
{
    friend class cSTFSpotLEnemyActionSpritDragon;
    friend class uDNInfLightStateTransSpritDragon;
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
    cSTFInfLEnemyActionSpritDragon();
    virtual ~cSTFInfLEnemyActionSpritDragon();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void init();  // vtable slot 6
    virtual void start();  // vtable slot 8
    virtual void update();  // vtable slot 7
    virtual void reflect();  // vtable slot 12
    virtual void startAfterInit();  // vtable slot 10
    virtual void forceEnd();  // vtable slot 11
    uInfiniteLightExt* getOwnerInf();
    f32 getReflectRate();
    MtVector3 getReflectColor();
private:
    f32 mWaitFrame_SP;  // offset: 0x18
    f32 mInterpolationFrame_SP;  // offset: 0x1c
    MtVector3 mDayColor_SP;  // offset: 0x20
    MtVector3 mNightColor_SP;  // offset: 0x30
    MtVector3 mDefaultColor_SP;  // offset: 0x40
    MtVector3 mReflectColor_SP;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cSTFSpotLEnemyActionSpritDragon : public cSTFInfLEnemyActionSpritDragon
{
public:
    class MyDTI;
    struct Param;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct Param
    {
    public:
        Param();
    public:
        f32 mStart;  // offset: 0x0
        f32 mEnd;  // offset: 0x4
        f32 mCone;  // offset: 0x8
        f32 mSpread;  // offset: 0xc
        f32 mFalloff;  // offset: 0x10
        f32 mShadowGroup0;  // offset: 0x14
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
    cSTFSpotLEnemyActionSpritDragon();
    virtual ~cSTFSpotLEnemyActionSpritDragon();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void init();  // vtable slot 6
    virtual void start();  // vtable slot 8
    virtual void update();  // vtable slot 7
    virtual void reflect();  // vtable slot 12
    uSpotLightExt* getOwnerSpot();
private:
    Param lerp(Param* p0, Param* p1, f32 rate);
private:
    Param mResource;  // offset: 0x60
    Param mReflect;  // offset: 0x78
    Param mDefault;  // offset: 0x90
public:
    static MyDTI DTI;
};

class uDayNightHemiSphereLight : public uHemiSphereLightExt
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
    uDayNightHemiSphereLight();
    virtual ~uDayNightHemiSphereLight() {}
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
private:
    cLightParamCtrl mLightParamCtrl;  // offset: 0x400
    f32 mBlendRate;  // offset: 0x4d0
    s32 mOldCustomId;  // offset: 0x4d4
    uintptr mOldHemiSphLight;  // offset: 0x4d8
    f32 mChgSpeed;  // offset: 0x4e0
public:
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

class uDayNightPointLight : public uPointLightExt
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
    uDayNightPointLight();
    virtual ~uDayNightPointLight() {}
    virtual void move();  // vtable slot 9
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    cLightParamCtrl mLightParamCtrl;  // offset: 0x500
    static MyDTI DTI;
};

class uDayNightSpotLight : public uSpotLightExt
{
    friend class uDNSpotLightStateTransSpritDragon;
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
    uDayNightSpotLight();
    virtual ~uDayNightSpotLight() {}
    virtual void move();  // vtable slot 9
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
private:
    cLightParamCtrl mLightParamCtrl;  // offset: 0x540
public:
    static MyDTI DTI;
};

class uDNInfLightStateTransSpritDragon : public uDayNightInfiniteLight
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
    uDNInfLightStateTransSpritDragon();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void move();  // vtable slot 9
private:
    cSTFInfLEnemyActionSpritDragon mStateTransSpritDragon;  // offset: 0x500
public:
    static MyDTI DTI;
};

class uDNSpotLightStateTransSpritDragon : public uDayNightSpotLight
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
    uDNSpotLightStateTransSpritDragon();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void move();  // vtable slot 9
private:
    cSTFSpotLEnemyActionSpritDragon mStateTransSpritDragon;  // offset: 0x610
public:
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

inline void cLightParamTimeCtrl::setOnHour(u32 hour) {
    this->mOnTime = (hour * 0x36EE80u) + (((((((this->mOnTime / 1000u) % 0x15180u) / 3600u) * 0xFFFFF1F0u) + ((this->mOnTime / 1000u) % 0x15180u)) / 60u) * 60000u);
}

inline void cLightParamTimeCtrl::setOnMinute(u32 minute) {
    this->mOnTime = (minute * 60000u) + ((((this->mOnTime / 1000u) % 0x15180u) / 3600u) * 0x36EE80u);
}

inline u32 cLightParamTimeCtrl::getOnHour() {
    return ((this->mOnTime / 1000u) % 0x15180u) / 3600u;
}

inline u32 cLightParamTimeCtrl::getOnMinute() const {
    return (((((this->mOnTime / 1000u) % 0x15180u) / 3600u) * 0xFFFFF1F0u) + ((this->mOnTime / 1000u) % 0x15180u)) / 60u;
}

inline void cLightParamTimeCtrl::setOnChgSec(u32 sec) {
    this->mOnChgMSec = sec * 1000u;
}

inline u32 cLightParamTimeCtrl::getOnChgSec() const {
    return this->mOnChgMSec / 1000u;
}

inline void cLightParamTimeCtrl::setOffHour(u32 hour) {
    this->mOffTime = (hour * 0x36EE80u) + (((((((this->mOffTime / 1000u) % 0x15180u) / 3600u) * 0xFFFFF1F0u) + ((this->mOffTime / 1000u) % 0x15180u)) / 60u) * 60000u);
}

inline void cLightParamTimeCtrl::setOffMinute(u32 minute) {
    this->mOffTime = (minute * 60000u) + ((((this->mOffTime / 1000u) % 0x15180u) / 3600u) * 0x36EE80u);
}

inline u32 cLightParamTimeCtrl::getOffHour() const {
    return ((this->mOffTime / 1000u) % 0x15180u) / 3600u;
}

inline u32 cLightParamTimeCtrl::getOffMinute() const {
    return (((((this->mOffTime / 1000u) % 0x15180u) / 3600u) * 0xFFFFF1F0u) + ((this->mOffTime / 1000u) % 0x15180u)) / 60u;
}

inline void cLightParamTimeCtrl::setOffChgSec(u32 sec) {
    this->mOffChgMSec = sec * 1000u;
}

inline u32 cLightParamTimeCtrl::getOffChgSec() const {
    return this->mOffChgMSec / 1000u;
}

inline void* cLightUnitParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cLightUnitParam::cLightUnitParam() {
}

inline void* cSTFInfLEnemyActionSpritDragon::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cSTFLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cSTFLight::cSTFLight() {
    this->mpOwner = nullptr;
}

inline void* cSTFSpotLEnemyActionSpritDragon::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cSTFSpotLEnemyActionSpritDragon::~cSTFSpotLEnemyActionSpritDragon() {
}

inline void* cStateTransitionFromGameInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateTransitionFromGameInfo::cStateTransitionFromGameInfo() {
    this->mPassageFrame = 0.0f;
    this->mStartAfterInit = false;
}

inline void cStateTransitionFromGameInfo::setPassageFrame(f32 set) {
    this->mPassageFrame = set;
}

inline void* uDNInfLightStateTransSpritDragon::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uDNSpotLightStateTransSpritDragon::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uDayNightHemiSphereLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uDayNightInfiniteLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uDayNightPointLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uDayNightSpotLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uSkyHemiSphereLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtVector3 uSkyHemiSphereLight::getNightColor() const {
    return this->mLightColorNight;
}

inline MtVector3 uSkyHemiSphereLight::getNightRevColor() const {
    return this->mLightRevColorNight;
}

inline void* uSkyInfiniteLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtVector3 uSkyInfiniteLight::getNightColor() const {
    return this->mLightColorNight;
}

inline f32 uSkyInfiniteLight::getLightScale() {
    return this->mLightScale;
}

inline void* uSkySpotLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtVector3 uSkySpotLight::getLightColor() const {
    return this->mLightColor;
}

inline MtVector3 uSkySpotLight::getLightOffset() const {
    return this->mLightOffset;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtRandom.h"

#include <math.h>
inline f32 cLightParamBlink::calcBlinkIntensity() const {
    f32 amp = (mBlinkIntensityMax - mBlinkIntensityMin) * 0.5f;
    amp *= mBlinkAmpScale;
    f32 intensity = amp * sinf(mBlinkTimer * 0.0174532942f) + (mBlinkIntensityMin + amp);
    if (intensity > mBlinkIntensityMax) {
        intensity = mBlinkIntensityMax;
    }
    if (intensity < mBlinkIntensityMin) {
        intensity = mBlinkIntensityMin;
    }
    return intensity;
}

inline void cLightParamBlink::updateBlinkTimer(f32 deltaTime) {
    f32 spd = mBlinkSpeed * mBlinkSpeedScale;
    mBlinkTimer += spd * deltaTime;
    if (mBlinkTimer > 360.0f) {
        mBlinkTimer -= 360.0f;
        mBlinkAmpScale = 1.0f - MtRandom::getInstance().randomF32() * mBlinkAmpRandom;
        mBlinkSpeedScale = 1.0f - MtRandom::getInstance().randomF32() * mBlinkSpeedRandom;
    }
}

inline cLightParamCtrl::cLightParamCtrl() {
    mEnableTimeCtrl = false;
    mEnableBlink = false;
    mEnableNightColor = false;
}

inline f32 cLightParamCtrl::calcIntensity() {
    f32 intensity = 1.0f;
    if (mEnableTimeCtrl) {
        intensity *= mTimeCtrl.calcLightRate();
    }
    if (mEnableBlink) {
        intensity *= mBlinkCtrl.calcBlinkIntensity();
    }
    return intensity;
}

inline MtVector3 cLightParamCtrl::calcLightDir() {
    return mBaseParam.mLightDir;
}

inline MtFloat2 cLightParamCtrl::calcLightShadowAtten() {
    return mBaseParam.mLightShadowAtten;
}

inline MtAllocator* cLightParamCtrl::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cLightParamCtrl::DTI);
}

inline void* cLightParamCtrl::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cLightParamCtrl::DTI.getID());
}

inline void cLightParamCtrl::update(f32 deltaTime) {
    mBlinkCtrl.updateBlinkTimer(deltaTime);
}

inline MtAllocator* cSTFInfLEnemyActionSpritDragon::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cSTFInfLEnemyActionSpritDragon::DTI);
}

inline MtVector3 cSTFInfLEnemyActionSpritDragon::getReflectColor() {
    return mReflectColor_SP;
}

inline f32 cSTFInfLEnemyActionSpritDragon::getReflectRate() {
    f32 RefInterpolationFrame = getPassageFrame();
    if (RefInterpolationFrame > mWaitFrame_SP) {
        RefInterpolationFrame -= mWaitFrame_SP;
        if (mInterpolationFrame_SP > 0.0f) {
            f32 ReflectRate = RefInterpolationFrame / mInterpolationFrame_SP;
            return ReflectRate > 1.0f ? 1.0f : ReflectRate;
        }
    }
    return 0.0f;
}

inline void* cSTFInfLEnemyActionSpritDragon::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cSTFInfLEnemyActionSpritDragon::DTI.::MtDTI::getID());
}

inline cSTFSpotLEnemyActionSpritDragon::Param::Param() : mStart(100.0f) {
    // unproven
    mEnd = 3000.0f;
    mCone = 30.0f;
    mSpread = 10.0f;
    mFalloff = 1.0f;
    mShadowGroup0 = 1.0f;
}

inline f32 cStateTransitionFromGameInfo::getPassageFrame() {
    return mPassageFrame;
}

inline MtAllocator* uDNSpotLightStateTransSpritDragon::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uDNSpotLightStateTransSpritDragon::DTI);
}

inline void* uDNSpotLightStateTransSpritDragon::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uDNSpotLightStateTransSpritDragon::DTI.::MtDTI::getID());
}

inline uDNSpotLightStateTransSpritDragon::uDNSpotLightStateTransSpritDragon() {
    mStateTransSpritDragon.setOwner(this);
}

inline MtAllocator* uDayNightHemiSphereLight::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uDayNightHemiSphereLight::DTI);
}

inline void* uDayNightHemiSphereLight::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uDayNightHemiSphereLight::DTI.::MtDTI::getID());
}

inline uDayNightHemiSphereLight::uDayNightHemiSphereLight() {
    mBlendRate = 1.0f;
    mOldCustomId = -1;
    mOldHemiSphLight = 0;
    mChgSpeed = 0.05f;
}

inline MtAllocator* uDayNightPointLight::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uDayNightPointLight::DTI);
}

inline void* uDayNightPointLight::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uDayNightPointLight::DTI.::MtDTI::getID());
}

inline uDayNightPointLight::uDayNightPointLight() {
    // unproven
}

inline MtAllocator* uDayNightSpotLight::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uDayNightSpotLight::DTI);
}

inline void* uDayNightSpotLight::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uDayNightSpotLight::DTI.::MtDTI::getID());
}

inline uDayNightSpotLight::uDayNightSpotLight() {
    // unproven
}

inline MtAllocator* uSkyInfiniteLight::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uSkyInfiniteLight::DTI);
}

inline void* uSkyInfiniteLight::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uSkyInfiniteLight::DTI.::MtDTI::getID());
}

inline void uSkyInfiniteLight::setShadowAttenEx(const MtFloat2& v) {
    mShadowAttenEx = v;
}

inline uSkyInfiniteLight::uSkyInfiniteLight() {
    mLightType = LIGHT_TYPE_MAIN;
    mEnableNight = false;
    mLightScale = 1.0f;
    mLightColorNight = MtVector3::One;
    mLightDir = MtVector3::AxisZ;
    mShadowAttenEx = MtFloat2(1.0f, 0.0f);
    mDayShadowAttenEx = MtFloat2(1.0f, 0.0f);
    mNightShadowAttenEx = MtFloat2(0.5f, 0.0f);
    mColorScale = 1.0f;
}

inline void uSkyInfiniteLight::updateShadowAtten(f32 scale) {
    mShadowAtten.x = mShadowAttenEx.x;
    mShadowAtten.y = mShadowAttenEx.y;
}

inline MtAllocator* uSkySpotLight::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uSkySpotLight::DTI);
}

inline void* uSkySpotLight::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uSkySpotLight::DTI.::MtDTI::getID());
}

inline void uSkySpotLight::setShadowAttenEx(const MtFloat2& v) {
    mShadowAttenEx = v;
}

inline uSkySpotLight::uSkySpotLight() {
    setGroup(GROUP_0 | GROUP_1 | GROUP_2 | GROUP_6);
    MtColorHLS hls(3.61f, 0.14f, 0.56f);
    MtColorF rgb = hls.toRGB();
    setLightColor(MtVector3(rgb.r, rgb.g, rgb.b));
    setLightOffset(MtVector3(0.0f, 10000.0f, 0.1f));
    setShadowAttenEx(MtFloat2(0.5f, 0.0f));
    setDir(-MtVector3::AxisY);
    setAttenuation(10000.0f, 45000.0f, 120.0f, 3.0f, 1.0f);
    setPriority(48);
    mColorScale = 1.0f;
    mMax = 0.55f;
    mMin = 0.35f;
}

inline void uSkySpotLight::updateShadowAtten(f32 scale) {
    mShadowAtten.x = mShadowAttenEx.x;
    mShadowAtten.y = mShadowAttenEx.y;
}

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

inline void cSTFInfLEnemyActionSpritDragon::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cSTFInfLEnemyActionSpritDragon::DTI)->memFree(p_addr);
}

inline void* cSTFLight::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cSTFLight::DTI)->memAlloc(sz, align, ::cSTFLight::DTI.::MtDTI::getID());
}

inline void cSTFLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cSTFLight::DTI)->memFree(p_addr);
}

inline void* cSTFSpotLEnemyActionSpritDragon::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cSTFSpotLEnemyActionSpritDragon::DTI)->memAlloc(sz, align, ::cSTFSpotLEnemyActionSpritDragon::DTI.::MtDTI::getID());
}

inline void cSTFSpotLEnemyActionSpritDragon::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cSTFSpotLEnemyActionSpritDragon::DTI)->memFree(p_addr);
}

inline uSpotLightExt* cSTFSpotLEnemyActionSpritDragon::getOwnerSpot() {
    return static_cast<uSpotLightExt*>(this->::cSTFLight::mpOwner);
}

inline void* cStateTransitionFromGameInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateTransitionFromGameInfo::DTI)->memAlloc(sz, align, ::cStateTransitionFromGameInfo::DTI.::MtDTI::getID());
}

inline void cStateTransitionFromGameInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateTransitionFromGameInfo::DTI)->memFree(p_addr);
}

inline void* uDNInfLightStateTransSpritDragon::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uDNInfLightStateTransSpritDragon::DTI)->memAlloc(sz, align, ::uDNInfLightStateTransSpritDragon::DTI.::MtDTI::getID());
}

inline void uDNInfLightStateTransSpritDragon::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uDNInfLightStateTransSpritDragon::DTI)->memFree(p_addr);
}

inline void uDNSpotLightStateTransSpritDragon::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uDNSpotLightStateTransSpritDragon::DTI)->memFree(p_addr);
}

inline void uDayNightHemiSphereLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uDayNightHemiSphereLight::DTI)->memFree(p_addr);
}

inline MtAllocator* uDayNightInfiniteLight::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uDayNightInfiniteLight::DTI);
}

inline void uDayNightInfiniteLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uDayNightInfiniteLight::DTI)->memFree(p_addr);
}

inline void uDayNightPointLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uDayNightPointLight::DTI)->memFree(p_addr);
}

inline void uDayNightSpotLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uDayNightSpotLight::DTI)->memFree(p_addr);
}

inline void* uSkyHemiSphereLight::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uSkyHemiSphereLight::DTI)->memAlloc(sz, align, ::uSkyHemiSphereLight::DTI.::MtDTI::getID());
}

inline void uSkyHemiSphereLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSkyHemiSphereLight::DTI)->memFree(p_addr);
}

inline uSkyHemiSphereLight::uSkyHemiSphereLight() {
    this->mLightColorNight = ::MtVector3::One;
    this->mLightRevColorNight = ::MtVector3::One;
    this->mLightDir = ::MtVector3::AxisZ;
    this->mEnableRev = false;
}

inline void uSkyInfiniteLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSkyInfiniteLight::DTI)->memFree(p_addr);
}

inline void uSkySpotLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSkySpotLight::DTI)->memFree(p_addr);
}
