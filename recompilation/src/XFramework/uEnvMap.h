#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "cUnit.h"

// Forward declarations
class MtAllocator;
class MtColor;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class cDraw;
namespace nDraw { class Scene; }
namespace nDraw { class Texture; }
class rRenderTargetTexture;
class uCoord;

// Declarations
class uEnvMap;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uEnvMap : public cUnit
{
public:
    enum MSAA
    {
        MSAA_NONE = 0,
        MSAA_2X = 1,
        MSAA_4X = 2,
    };
public:
    class MyDTI;
    struct CUBIC_BLUR_VERTEX;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct CUBIC_BLUR_VERTEX
    {
    public:
        f32 x;  // offset: 0x0
        f32 y;  // offset: 0x4
        f32 tx;  // offset: 0x8
        f32 ty;  // offset: 0xc
        f32 tz;  // offset: 0x10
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
    uEnvMap();
    virtual ~uEnvMap();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void sync();  // vtable slot 11
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    void setCubeMap(rRenderTargetTexture* ptex);
    rRenderTargetTexture* getCubeMap();
    void setCameraTarget(bool);
    void setParent(uCoord*, u32);
    void setCenterPos(const MtVector3&);
    void setUpdateInterval(u32 i);
    u32 getUpdateInterval();
    void setTimeSharedRendering(bool v);
    bool getTimeSharedRendering() const;
    void setSceneEnable(bool enable);
    bool getSceneEnable() const;
private:
    void makeBaseCubeMap(cDraw* pdraw, u32 face);
    void makeBluredCubeMap(cDraw* pdraw, f32 blur_pow, s32 ml);
    void makeBlendedCubeMap(cDraw* pdraw);
    void setupScene();
private:
    rRenderTargetTexture* mpCubeMap;  // offset: 0x48
    nDraw::Texture* mpCubeMapSource[3];  // offset: 0x50
    nDraw::Texture* mpCubeMapFace;  // offset: 0x68
    nDraw::Texture* mpCubeMapDepth;  // offset: 0x70
    MtVector3 mCenterPos;  // offset: 0x80
    MtVector3 mCurrentPos;  // offset: 0x90
    f32 mNear;  // offset: 0xa0
    f32 mFar;  // offset: 0xa4
    MtColor mBkColor;  // offset: 0xa8
    u32 mMSAA;  // offset: 0xac
    bool mCameraTarget;  // offset: 0xb0
    bool mTimeSharedRendering;  // offset: 0xb1
    f32 mCubicBlurPow;  // offset: 0xb4
    u32 mUpdateInterval;  // offset: 0xb8
    u32 mInnerUpdateInterval;  // offset: 0xbc
    u32 mUpdateCount[2];  // offset: 0xc0
    u32 mCurrentTexture;  // offset: 0xc8
    u32 mCrossfadeTime;  // offset: 0xcc
    u32 mCrossfadeCount;  // offset: 0xd0
    u32 mCurrentFace[2];  // offset: 0xd4
    u32 mCurrentMipLevel[2];  // offset: 0xdc
    uCoord* mpParent;  // offset: 0xe8
    u32 mParentNo;  // offset: 0xf0
    bool mFogEnable;  // offset: 0xf4
    bool mFirstTime;  // offset: 0xf5
    nDraw::Scene* mpScene;  // offset: 0xf8
    bool mSceneEnable;  // offset: 0x100
public:
    static MyDTI DTI;
private:
    static const MtVector3 lookat[];
    static const MtVector3 up[];
    static const CUBIC_BLUR_VERTEX blur_vertices[];
};

inline void* uEnvMap::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rRenderTargetTexture* uEnvMap::getCubeMap() {
    return this->mpCubeMap;
}

inline u32 uEnvMap::getUpdateInterval() {
    return this->mUpdateInterval;
}

inline bool uEnvMap::getTimeSharedRendering() const {
    return this->mTimeSharedRendering;
}

inline bool uEnvMap::getSceneEnable() const {
    return this->mSceneEnable;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* uEnvMap::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uEnvMap::DTI);
}

inline void uEnvMap::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uEnvMap::DTI)->memFree(p_addr);
}
