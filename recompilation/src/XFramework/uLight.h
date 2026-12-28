#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive3D.h"
#include "cUnit.h"
#include "sScene.h"

// Forward declarations
class MtAABB;
class MtAllocator;
class MtDTI;
struct MtFloat2;
struct MtFloat3;
struct MtFloat3x4;
struct MtFloat4;
struct MtFloat4x4;
class MtMatrix;
class MtOBB;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtQuaternion;
class MtSphere;
class MtUI;
class MtVector3;
class MtVector4;
class cDraw;
class cLightVolume;
class cLightVolumePoint;
class cLightVolumePolyhedron;
class cLightVolumeRectangle;
class cLightVolumeSpot;
class cSTFInfLEnemyActionSpritDragon;
class cSTFSpotLEnemyActionSpritDragon;
class rTexture;
class sScene;
class uCoord;
class uDNInfLightStateTransSpritDragon;
class uLightSpaceShadow;
class uPointShadow;
class uPointShadowExt;
class uProjectionShadow;
class uReflectiveShadowMap;
class uSkyInfiniteLight;
class uSkySpotLight;
class uStableShadow;
class uUniformShadow;
class uWeather;

// Declarations
class uAmbientLight;
class uBackLight;
class uCapsuleCubeMapLight;
class uCapsuleLight;
class uCubeMapLight;
class uCuboidCubeMapLight;
class uCuboidLight;
class uHemiSphereLight;
class uInfiniteLight;
class uLight;
class uPointCubeMapLight;
class uPointLight;
class uSpotLight;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using u32 = unsigned int;
using SO_HANDLE = u32;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u64 = __uint64_t;

class uLight : public cUnit
{
    friend class cLightVolumePolyhedron;
    friend class cLightVolumeRectangle;
    friend class cSTFInfLEnemyActionSpritDragon;
    friend class cSTFSpotLEnemyActionSpritDragon;
    friend class sScene;
    friend class uDNInfLightStateTransSpritDragon;
    friend class uReflectiveShadowMap;
    friend class uSkyInfiniteLight;
    friend class uSkySpotLight;
    friend class uWeather;
public:
    enum MODE
    {
        MODE_DEFAULT = 0,
        MODE_DIFFUSE = 1,
        MODE_SPECULAR = 2,
        MODE_BALANCE = 3,
        __MODE__U32 = -1,
    };
    enum GROUP
    {
        GROUP_0 = 1,
        GROUP_1 = 2,
        GROUP_2 = 4,
        GROUP_3 = 8,
        GROUP_4 = 16,
        GROUP_5 = 32,
        GROUP_6 = 64,
        GROUP_7 = 128,
        GROUP_8 = 256,
        GROUP_9 = 512,
        GROUP_10 = 1024,
        GROUP_11 = 2048,
        GROUP_12 = 4096,
        GROUP_13 = 8192,
        GROUP_14 = 16384,
        GROUP_15 = 32768,
        GROUP_16 = 65536,
        GROUP_17 = 131072,
        GROUP_18 = 262144,
        GROUP_19 = 524288,
        GROUP_20 = 1048576,
        GROUP_21 = 2097152,
        GROUP_22 = 4194304,
        GROUP_23 = 8388608,
        GROUP_24 = 16777216,
        GROUP_25 = 33554432,
        GROUP_26 = 67108864,
        GROUP_27 = 134217728,
        GROUP_28 = 268435456,
        GROUP_29 = 536870912,
        GROUP_30 = 1073741824,
        GROUP_31 = -2147483648,
        GROUP_ALL = -1,
    };
    enum TYPE
    {
        TYPE_NONE = 0,
        TYPE_INFINITE = 1,
        TYPE_POINT = 2,
        TYPE_SPOT = 3,
        TYPE_AMBIENT = 4,
        TYPE_CAPSULE = 5,
        TYPE_CUBOID = 6,
        MAX_TYPE = 7,
    };
    enum ATTR
    {
        ATTR_FADEOUT = 1,
        ATTR_SH = 2,
        ATTR_SUBTRACT = 4,
        ATTR_PERPIXEL = 8,
        ATTR_VIEWCOORD = 16,
        ATTR_DISP = 32,
        ATTR_RANGE = 64,
        ATTR_OBB_RANGE = 128,
    };
public:
    class MyDTI;
    struct DYNAMIC_LIGHT_PARAM;
    struct KEY;
    struct SHFACTOR;
    class cHardwareDispCtrlLight;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct DYNAMIC_LIGHT_PARAM
    {
    public:
        MtFloat3 LightPos;  // offset: 0x0
        f32 LightMask0;  // offset: 0xc
        MtFloat3 LightDir;  // offset: 0x10
        f32 LightMask1;  // offset: 0x1c
        MtFloat3 LightColor;  // offset: 0x20
        f32 LightBalance;  // offset: 0x2c
        MtFloat4 LightAttn;  // offset: 0x30
        MtFloat4 LightAttn2;  // offset: 0x40
        MtFloat3x4 RangeMat;  // offset: 0x50
        MtFloat4x4 ProjMat;  // offset: 0x80
    };
public:
    struct KEY
    {
    public:
        union
        {
        public:
            struct
            {
            public:
                u32 texture_type : 8;  // offset: 0x0
                u32 decode_type : 8;  // offset: 0x0
                u32 shader_index : 16;  // offset: 0x0
            };  // offset: 0x0
            u32 key;  // offset: 0x0
        };  // offset: 0x0
    };
public:
    struct SHFACTOR
    {
    public:
        MtVector4 r[3];  // offset: 0x0
        MtVector4 g[3];  // offset: 0x30
        MtVector4 b[3];  // offset: 0x60
    };
public:
    class cHardwareDispCtrlLight : public cUnit::cHardwareDispCtrl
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
        cHardwareDispCtrlLight();
        cHardwareDispCtrlLight(cUnit* pOwner);
        virtual void update();  // vtable slot 7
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
    uLight();
    virtual ~uLight();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual u64 getSystemUnitGroup() const;  // vtable slot 8
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    MtVector3 getColor() const;
    void setColor(const MtVector3& v);
    f32 getBalance() const;
    void setBalance(f32 v);
    virtual bool getSHFactor(cDraw* pdraw, const MtSphere& sphere, SHFACTOR* pfactor) const;  // vtable slot 24
    virtual void setState(cDraw* pdraw, u32 slot, bool approx_enable);  // vtable slot 25
    SO_HANDLE getFunction();
    SO_HANDLE getApproxFunction();
    rTexture* getProjectionTexture();
    void setProjectionTexture(rTexture* ptex);
    u32 getGroup() const;
    void setGroup(u32 group);
    bool getApproximateDisable();
    void setApproximateDisable(bool diable);
    u32 getAttr() const;
    void setAttr(u32 attr);
    u32 getPriority() const;
    void setPriority(u32 v);
    u32 getType() const;
    void setShadowAtten(const MtFloat2& se);
    MtFloat2 getShadowAtten() const;
    bool isLighted(const MtSphere& sphere) const;
    bool isLighted(const MtAABB&) const;
    bool isBound() const;
    bool isSH() const;
    const MtSphere& getBoundingSphere() const;
    const MtAABB& getBoundingBox() const;
    virtual bool getBoundary(MtSphere* pdst);  // vtable slot 13
    bool isLimitRangeEnable() const;
    void setLimitRangeEnable(bool enable);
    virtual bool getLimitRangeOBB(MtOBB* obb) const;  // vtable slot 26
    virtual void setLimitRangeOBB(const MtOBB& obb) {}  // vtable slot 27
    bool isFadeOut() const;
    sScene::Node* getSceneNode();
    virtual void getDrawUnitState(u32& type, u32& priority) const;  // vtable slot 18
    void setMode(MODE mode);
    u32 getMode();
    u32 getSortingKey() const;
    u32 getApproxSortingKey() const;
protected:
    void setBalanceSimulatedLightParam(DYNAMIC_LIGHT_PARAM* pparam);
public:
    virtual cUnit::cHardwareDispCtrl* createHardwareDispCtrl();  // vtable slot 23
    void setPS3DisableMode(bool set);
    void setPS4DisableMode(bool set);
    void setPCDisableMode(bool set);
    bool getPS3DisableMode();
    bool getPS4DisableMode();
    bool getPCDisableMode();
protected:
    u32 mAttr : 8;  // offset: 0x48
    u32 mType : 6;  // offset: 0x48
    u32 mBound : 1;  // offset: 0x48
    u32 mWbFlag : 1;  // offset: 0x48
    u32 mApproximateDisable : 1;  // offset: 0x48
    u32 mPriority : 15;  // offset: 0x48
    u32 mGroup;  // offset: 0x4c
    f32 mBalance;  // offset: 0x50
    MtFloat2 mShadowAtten;  // offset: 0x54
    u32 mMode;  // offset: 0x5c
    MtVector3 mColor;  // offset: 0x60
    DYNAMIC_LIGHT_PARAM mLightParam[2];  // offset: 0x70
    DYNAMIC_LIGHT_PARAM mApproxLightParam[2];  // offset: 0x1f0
    SO_HANDLE mLightFunction;  // offset: 0x370
    SO_HANDLE mApproxLightFunction;  // offset: 0x374
    MtAABB mBoundingBox;  // offset: 0x380
    MtSphere mBoundingSphere;  // offset: 0x3a0
    rTexture* mpProjectionTexture;  // offset: 0x3b0
    cLightVolume* mplightVolume;  // offset: 0x3b8
    KEY mDefault;  // offset: 0x3c0
    KEY mApproximate;  // offset: 0x3c4
private:
    sScene::Node mNode;  // offset: 0x3c8
    bool mIsPS3Disable;  // offset: 0x3d8
    bool mIsPS4Disable;  // offset: 0x3d9
    bool mIsPCDisable;  // offset: 0x3da
public:
    static MyDTI DTI;
};

class uPointLight : public uLight
{
    friend class cLightVolumePoint;
    friend class uPointShadow;
    friend class uPointShadowExt;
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
    uPointLight();
    virtual ~uPointLight();
    virtual void moveAfter();  // vtable slot 10
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
    virtual bool getSHFactor(cDraw* pdraw, const MtSphere& sphere, uLight::SHFACTOR* pfactor) const;  // vtable slot 24
    const MtVector3& getPos() const;
    void setPos(const MtVector3& pos);
    f32 getStart();
    f32 getEnd();
    void setAttenuation(f32 start, f32 end);
    void setParent(uCoord* pcoord, s32 no = -1);
    const MtVector3& getWorldPos() const;
    void setProjectionAngle(const MtVector3& ang);
    MtVector3 getProjectionAngle() const;
    virtual bool getLimitRangeOBB(MtOBB* obb) const;  // vtable slot 26
    virtual void setLimitRangeOBB(const MtOBB& obb);  // vtable slot 27
protected:
    MtVector3 mPos;  // offset: 0x3e0
    MtVector3 mWPos;  // offset: 0x3f0
    MtVector3 mProjectionAngle;  // offset: 0x400
    f32 mStart;  // offset: 0x410
    f32 mEnd;  // offset: 0x414
    uCoord* mpParent;  // offset: 0x418
    s32 mParentNo;  // offset: 0x420
    MtOBB mRangeOBB;  // offset: 0x430
public:
    static MyDTI DTI;
};

class uSpotLight : public uLight
{
    friend class cLightVolumeSpot;
    friend class cSTFSpotLEnemyActionSpritDragon;
    friend class uProjectionShadow;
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
    uSpotLight();
    virtual ~uSpotLight();
    virtual void moveAfter();  // vtable slot 10
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
    virtual bool getSHFactor(cDraw* pdraw, const MtSphere& sphere, uLight::SHFACTOR* pfactor) const;  // vtable slot 24
    const MtVector3& getDir() const;
    void setDir(const MtVector3& dir);
    void setTargetPos(const MtVector3&);
    const MtVector3& getTargetPos();
    void setTargetMode(bool);
    bool isTargetMode();
    const MtVector3& getPos() const;
    void setPos(const MtVector3& pos);
    f32 getStart();
    f32 getEnd();
    f32 getCone();
    f32 getSpread();
    void setAttenuation(f32 start, f32 end, f32 cone, f32 spread, f32 falloff);
    void setParent(uCoord*, s32);
    void setTarget(uCoord*, s32);
    const MtVector3& getWorldPos() const;
    const MtVector3& getWorldDir() const;
    void setProjectionWrap(f32);
    f32 getProjectionWrap() const;
    virtual bool getLimitRangeOBB(MtOBB* obb) const;  // vtable slot 26
    virtual void setLimitRangeOBB(const MtOBB& obb);  // vtable slot 27
    f32 getFalloff();
    void setStart(f32 set);
    void setEnd(f32 set);
    void setCone(f32 set);
    void setSpread(f32 set);
    void setFalloff(f32 set);
    void setShadowGroup0(f32);
protected:
    MtVector3 mPos;  // offset: 0x3e0
    MtVector3 mDir;  // offset: 0x3f0
    MtVector3 mTargetPos;  // offset: 0x400
    MtVector3 mWPos;  // offset: 0x410
    MtVector3 mWDir;  // offset: 0x420
    f32 mStart;  // offset: 0x430
    f32 mEnd;  // offset: 0x434
    f32 mCone;  // offset: 0x438
    f32 mSpread;  // offset: 0x43c
    bool mTargetMode;  // offset: 0x440
    uCoord* mpParent;  // offset: 0x448
    uCoord* mpTarget;  // offset: 0x450
    s32 mParentNo;  // offset: 0x458
    s32 mTargetNo;  // offset: 0x45c
    f32 mProjectionWrap;  // offset: 0x460
    f32 mFalloff;  // offset: 0x464
    MtOBB mRangeOBB;  // offset: 0x470
public:
    static MyDTI DTI;
};

class uAmbientLight : public uLight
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
    uAmbientLight();
    virtual ~uAmbientLight();
    virtual void moveAfter();  // vtable slot 10
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual bool getSHFactor(cDraw* pdraw, const MtSphere& sphere, uLight::SHFACTOR* pfactor) const;  // vtable slot 24
    f32 getLightMapAtten() const;
    void setLightMapAtten(f32);
    f32 getEnvMapAtten() const;
    void setEnvMapAtten(f32);
    rTexture* getEnvCubeTexture() const;
    void setEnvCubeTexture(rTexture* ptex);
    virtual void getDrawUnitState(u32& type, u32& priority) const;  // vtable slot 18
protected:
    f32 mLightMapAtten;  // offset: 0x3dc
    f32 mEnvMapAtten;  // offset: 0x3e0
    rTexture* mpEnvCubeTexture;  // offset: 0x3e8
public:
    static MyDTI DTI;
};

class uBackLight : public uLight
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
    uBackLight();
    virtual ~uBackLight();
    virtual void move();  // vtable slot 9
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual bool getSHFactor(cDraw* pdraw, const MtSphere& sphere, uLight::SHFACTOR* pfactor) const;  // vtable slot 24
protected:
    uLight::SHFACTOR mFactor;  // offset: 0x3e0
public:
    static MyDTI DTI;
};

class uCapsuleLight : public uLight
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
    uCapsuleLight();
    virtual ~uCapsuleLight();
    virtual void moveAfter();  // vtable slot 10
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
    virtual bool getSHFactor(cDraw* pdraw, const MtSphere& sphere, uLight::SHFACTOR* pfactor) const;  // vtable slot 24
    const MtVector3& getPos0() const;
    const MtVector3& getPos1() const;
    void setPos0(const MtVector3&);
    void setPos1(const MtVector3&);
    f32 getStart();
    f32 getEnd();
    void setAttenuation(f32, f32);
    void setParent(uCoord*, s32);
    const MtVector3& getWorldPos0() const;
    const MtVector3& getWorldPos1() const;
protected:
    MtVector3 mPos0;  // offset: 0x3e0
    MtVector3 mPos1;  // offset: 0x3f0
    MtVector3 mWPos0;  // offset: 0x400
    MtVector3 mWPos1;  // offset: 0x410
    f32 mStart;  // offset: 0x420
    f32 mEnd;  // offset: 0x424
    uCoord* mpParent;  // offset: 0x428
    s32 mParentNo;  // offset: 0x430
public:
    static MyDTI DTI;
};

class uCubeMapLight : public uLight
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
    uCubeMapLight();
    virtual ~uCubeMapLight();
    virtual void move();  // vtable slot 9
    virtual void sync();  // vtable slot 11
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual bool getSHFactor(cDraw* pdraw, const MtSphere& sphere, uLight::SHFACTOR* pfactor) const;  // vtable slot 24
    void setCubeMap(rTexture* ptex);
    rTexture* getCubeMap();
protected:
    uLight::SHFACTOR mFactor;  // offset: 0x3e0
    rTexture* mpCubeMap;  // offset: 0x470
public:
    static MyDTI DTI;
};

class uCuboidCubeMapLight : public uCubeMapLight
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
    uCuboidCubeMapLight();
    virtual ~uCuboidCubeMapLight();
    virtual void moveAfter();  // vtable slot 10
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
    virtual bool getSHFactor(cDraw* pdraw, const MtSphere& sphere, uLight::SHFACTOR* pfactor) const;  // vtable slot 24
    const MtVector3& getDecayStart() const;
    void setDecayStart(const MtVector3& vec);
protected:
    MtVector3 calcScaling() const;
    MtVector3 calcCenter() const;
    void adjustCenter();
    MtVector3 getAngle() const;
    void setAngle(const MtVector3& ang);
private:
    f32 mTopFace;  // offset: 0x478
    f32 mBottomFace;  // offset: 0x47c
    f32 mFrontFace;  // offset: 0x480
    f32 mBackFace;  // offset: 0x484
    f32 mLeftFace;  // offset: 0x488
    f32 mRightFace;  // offset: 0x48c
    MtVector3 mCenter;  // offset: 0x490
    MtQuaternion mQuat;  // offset: 0x4a0
    MtMatrix mWmat;  // offset: 0x4b0
    MtMatrix mGlobalMat;  // offset: 0x4f0
    MtMatrix mIWmat;  // offset: 0x530
    MtVector3 mDecayStart;  // offset: 0x570
    MtVector3 mInvDecay;  // offset: 0x580
public:
    static MyDTI DTI;
};

class uCuboidLight : public uLight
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
    uCuboidLight();
    virtual ~uCuboidLight();
    virtual void moveAfter();  // vtable slot 10
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
    virtual bool calcSHFactor(const MtSphere& sphere, uLight::SHFACTOR* pfactor) const;  // vtable slot 28
    const MtVector3& getDir() const;
    void setDir(const MtVector3&);
    const MtVector3& getUpDir() const;
    void setUpDir(const MtVector3&);
    const MtVector3& getPos() const;
    void setPos(const MtVector3&);
    f32 getWidth() const;
    f32 getHeight() const;
    f32 getIncreaseStart();
    f32 getIncreaseEnd();
    f32 getDecreaseStart();
    f32 getDecreaseEnd();
    void setProjectionWrap(f32);
    f32 getProjectionWrap() const;
private:
    MtVector3 mPos;  // offset: 0x3e0
    MtVector3 mDir;  // offset: 0x3f0
    MtVector3 mUpDir;  // offset: 0x400
    MtMatrix mWmat;  // offset: 0x410
    f32 mWidth;  // offset: 0x450
    f32 mHeight;  // offset: 0x454
    f32 mIncreaseStart;  // offset: 0x458
    f32 mIncreaseEnd;  // offset: 0x45c
    f32 mDecreaseStart;  // offset: 0x460
    f32 mDecreaseEnd;  // offset: 0x464
    f32 mSpread;  // offset: 0x468
    f32 mProjectionWrap;  // offset: 0x46c
public:
    static MyDTI DTI;
};

class uHemiSphereLight : public uLight
{
    friend class uWeather;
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
    uHemiSphereLight();
    virtual ~uHemiSphereLight();
    virtual void move();  // vtable slot 9
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual bool getSHFactor(cDraw* pdraw, const MtSphere& sphere, uLight::SHFACTOR* pfactor) const;  // vtable slot 24
    MtVector3 getRevDiffuse() const;
    void setRevDiffuse(const MtVector3& v);
    const MtVector3& getDir() const;
    void setDir(const MtVector3& dir);
protected:
    MtVector3 mRevColor;  // offset: 0x3e0
    MtVector3 mDir;  // offset: 0x3f0
public:
    static MyDTI DTI;
};

class uInfiniteLight : public uLight
{
    friend class uLightSpaceShadow;
    friend class uProjectionShadow;
    friend class uReflectiveShadowMap;
    friend class uStableShadow;
    friend class uUniformShadow;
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
    uInfiniteLight();
    virtual ~uInfiniteLight();
    virtual void moveAfter();  // vtable slot 10
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual bool getSHFactor(cDraw* pdraw, const MtSphere& sphere, uLight::SHFACTOR* pfactor) const;  // vtable slot 24
    virtual void setState(cDraw* pdraw, u32 slot, bool approx_enable);  // vtable slot 25
    const MtVector3& getDir() const;
    void setDir(const MtVector3& dir);
protected:
    MtVector3 mDir;  // offset: 0x3e0
public:
    static MyDTI DTI;
};

class uPointCubeMapLight : public uCubeMapLight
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
    uPointCubeMapLight();
    virtual ~uPointCubeMapLight();
    virtual void moveAfter();  // vtable slot 10
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
    virtual bool getSHFactor(cDraw* pdraw, const MtSphere& sphere, uLight::SHFACTOR* pfactor) const;  // vtable slot 24
    const MtVector3& getPos() const;
    void setPos(const MtVector3&);
    f32 getStart();
    f32 getEnd();
    void setAttenuation(f32, f32);
protected:
    MtVector3 mPos;  // offset: 0x480
    f32 mStart;  // offset: 0x490
    f32 mEnd;  // offset: 0x494
public:
    static MyDTI DTI;
};

class uCapsuleCubeMapLight : public uCubeMapLight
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
    uCapsuleCubeMapLight();
    virtual ~uCapsuleCubeMapLight();
    virtual void moveAfter();  // vtable slot 10
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
    virtual bool getSHFactor(cDraw* pdraw, const MtSphere& sphere, uLight::SHFACTOR* pfactor) const;  // vtable slot 24
    const MtVector3& getPosA() const;
    const MtVector3& getPosB() const;
    void setPosA(const MtVector3&);
    void setPosB(const MtVector3&);
    f32 getStart();
    f32 getEnd();
    void setAttenuation(f32, f32);
protected:
    MtVector3 mPosA;  // offset: 0x480
    MtVector3 mPosB;  // offset: 0x490
    f32 mStart;  // offset: 0x4a0
    f32 mEnd;  // offset: 0x4a4
public:
    static MyDTI DTI;
};

inline void* uAmbientLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uBackLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uCapsuleCubeMapLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uCapsuleLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uCubeMapLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uCuboidCubeMapLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uCuboidLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uHemiSphereLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uInfiniteLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtVector3 uLight::getColor() const {
    return this->mColor;
}

inline bool uLight::getApproximateDisable() {
    return this->mApproximateDisable;
}

inline void uLight::setApproximateDisable(bool diable) {
    this->mApproximateDisable = diable;
}

inline u32 uLight::getAttr() const {
    return this->mAttr;
}

inline u32 uLight::getPriority() const {
    return this->mPriority;
}

inline void uLight::setPriority(u32 v) {
    this->mPriority = v;
}

inline bool uLight::getPS3DisableMode() {
    return this->mIsPS3Disable;
}

inline bool uLight::getPS4DisableMode() {
    return this->mIsPS4Disable;
}

inline bool uLight::getPCDisableMode() {
    return this->mIsPCDisable;
}

inline void* uLight::cHardwareDispCtrlLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uPointCubeMapLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uPointLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void uPointLight::setParent(uCoord* pcoord, s32 no) {
    this->mpParent = pcoord;
    this->mParentNo = -1;
}

inline void* uSpotLight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline f32 uSpotLight::getFalloff() {
    return this->mFalloff;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtCollision.h"
#include "../MT/MtMemoryAllocator.h"

inline void uHemiSphereLight::setDir(const MtVector3& dir) {
    mDir = dir;
}

inline void uHemiSphereLight::setRevDiffuse(const MtVector3& v) {
    mRevColor = v;
}

inline const MtVector3& uInfiniteLight::getDir() const {
    return mDir;
}

inline void uInfiniteLight::setDir(const MtVector3& dir) {
    mDir = dir;
}

inline const MtAABB& uLight::getBoundingBox() const {
    return mBoundingBox;
}

inline const MtSphere& uLight::getBoundingSphere() const {
    return mBoundingSphere;
}

inline SO_HANDLE uLight::getFunction() {
    return mLightFunction;
}

inline u32 uLight::getGroup() const {
    return mGroup;
}

inline MtFloat2 uLight::getShadowAtten() const {
    // unproven
    return mShadowAtten;
}

inline bool uLight::isBound() const {
    return mBound != 0;
}

inline bool uLight::isLighted(const MtSphere& sphere) const {
    return MtCollision::intersect(mBoundingSphere, sphere);
}

inline void uLight::setBalance(f32 v) {
    mBalance = v;
}

__attribute__((used)) inline void uLight::setColor(const MtVector3& v) {
    mColor = v;
}

inline void uLight::setGroup(u32 group) {
    mGroup = group;
}

inline void uLight::setMode(uLight::MODE mode) {
    mMode = mode;
}

inline void uLight::setShadowAtten(const MtFloat2& se) {
    // unproven
    mShadowAtten = se;
}

inline uLight::cHardwareDispCtrlLight::cHardwareDispCtrlLight() {
    // unproven
}

inline uLight::cHardwareDispCtrlLight::cHardwareDispCtrlLight(cUnit* pOwner) : cUnit::cHardwareDispCtrl(pOwner) {
}

inline f32 uPointLight::getEnd() {
    // unproven
    return mEnd;
}

inline void uPointLight::setAttenuation(f32 start, f32 end) {
    mStart = start;
    mEnd = end;
}

inline void uPointLight::setPos(const MtVector3& pos) {
    mPos = pos;
}

inline f32 uSpotLight::getCone() {
    return mCone;
}

inline f32 uSpotLight::getEnd() {
    // unproven
    return mEnd;
}

inline f32 uSpotLight::getSpread() {
    return mSpread;
}

inline const MtVector3& uSpotLight::getWorldDir() const {
    return mWDir;
}

inline const MtVector3& uSpotLight::getWorldPos() const {
    // unproven
    return mWPos;
}

inline void uSpotLight::setAttenuation(f32 start, f32 end, f32 cone, f32 spread, f32 falloff) {
    mStart = start;
    mEnd = end;
    mCone = cone;
    mSpread = spread;
    mFalloff = falloff;
}

inline void uSpotLight::setCone(f32 set) {
    mCone = set;
}

inline void uSpotLight::setDir(const MtVector3& dir) {
    mDir = dir;
}

inline void uSpotLight::setEnd(f32 set) {
    mEnd = set;
}

inline void uSpotLight::setFalloff(f32 set) {
    mFalloff = set;
}

inline void uSpotLight::setSpread(f32 set) {
    mSpread = set;
}

inline void uSpotLight::setStart(f32 set) {
    mStart = set;
}

inline void uAmbientLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uAmbientLight::DTI)->memFree(p_addr);
}

inline void uBackLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uBackLight::DTI)->memFree(p_addr);
}

inline void uCapsuleCubeMapLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCapsuleCubeMapLight::DTI)->memFree(p_addr);
}

inline void* uCapsuleLight::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uCapsuleLight::DTI)->memAlloc(sz, align, ::uCapsuleLight::DTI.::MtDTI::mID);
}

inline void uCapsuleLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCapsuleLight::DTI)->memFree(p_addr);
}

inline void uCubeMapLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCubeMapLight::DTI)->memFree(p_addr);
}

inline void* uCuboidCubeMapLight::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uCuboidCubeMapLight::DTI)->memAlloc(sz, align, ::uCuboidCubeMapLight::DTI.::MtDTI::mID);
}

inline void uCuboidCubeMapLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCuboidCubeMapLight::DTI)->memFree(p_addr);
}

inline void* uCuboidLight::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uCuboidLight::DTI)->memAlloc(sz, align, ::uCuboidLight::DTI.::MtDTI::mID);
}

inline void uCuboidLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCuboidLight::DTI)->memFree(p_addr);
}

inline void uHemiSphereLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uHemiSphereLight::DTI)->memFree(p_addr);
}

inline void uInfiniteLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uInfiniteLight::DTI)->memFree(p_addr);
}

inline void uLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uLight::DTI)->memFree(p_addr);
}

inline void uLight::cHardwareDispCtrlLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uLight::cHardwareDispCtrlLight::DTI)->memFree(p_addr);
}

inline void uPointCubeMapLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uPointCubeMapLight::DTI)->memFree(p_addr);
}

inline void* uPointLight::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uPointLight::DTI)->memAlloc(sz, align, ::uPointLight::DTI.::MtDTI::mID);
}

inline void uPointLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uPointLight::DTI)->memFree(p_addr);
}

inline void* uSpotLight::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uSpotLight::DTI)->memAlloc(sz, align, ::uSpotLight::DTI.::MtDTI::mID);
}

inline void uSpotLight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSpotLight::DTI)->memFree(p_addr);
}
