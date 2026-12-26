#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "cUnit.h"

// Forward declarations
class MtAllocator;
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
class uCamera;
class uCoord;

// Declarations
class uDPEnvMap;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class uDPEnvMap : public cUnit
{
public:
    class MyDTI;
    struct CUBIC_VERTEX;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct CUBIC_VERTEX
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
    uDPEnvMap();
    virtual ~uDPEnvMap();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void sync();  // vtable slot 11
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    void setCubeMap(rRenderTargetTexture* ptex);
    rRenderTargetTexture* getCubeMap();
    void setCamera(uCamera*);
    void setParent(uCoord*, u32);
    void setCenterPos(const MtVector3&);
    void setParaboloidMapSize(u32 size);
    u32 getParaboloidMapSize() const;
    void setSceneEnable(bool enable);
    bool getSceneEnable() const;
private:
    void createParaboloidMap();
    void drawParaboloidMap(cDraw* pdraw, nDraw::Texture* ptex, const MtVector3& dir);
    void drawCubeMap(cDraw* pdraw);
    void setupScene();
private:
    rRenderTargetTexture* mpCubeMap;  // offset: 0x48
    nDraw::Texture* mpParaboloidMap[2];  // offset: 0x50
    nDraw::Texture* mpTempMap;  // offset: 0x60
    nDraw::Texture* mpDepthStencil;  // offset: 0x68
    MtVector3 mCenterPos;  // offset: 0x70
    MtVector3 mCurrentPos;  // offset: 0x80
    uCamera* mpCamera;  // offset: 0x90
    f32 mNear;  // offset: 0x98
    f32 mFar;  // offset: 0x9c
    u32 mMSAA;  // offset: 0xa0
    bool mFogEnable;  // offset: 0xa4
    uCoord* mpParent;  // offset: 0xa8
    u32 mParentNo;  // offset: 0xb0
    u32 mParaboloidMapSize;  // offset: 0xb4
    nDraw::Scene* mpScene;  // offset: 0xb8
    bool mSceneEnable;  // offset: 0xc0
public:
    static MyDTI DTI;
private:
    static const CUBIC_VERTEX cubic_vertices[];
};

inline void* uDPEnvMap::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rRenderTargetTexture* uDPEnvMap::getCubeMap() {
    return this->mpCubeMap;
}

inline u32 uDPEnvMap::getParaboloidMapSize() const {
    return this->mParaboloidMapSize;
}

inline bool uDPEnvMap::getSceneEnable() const {
    return this->mSceneEnable;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* uDPEnvMap::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uDPEnvMap::DTI)->memAlloc(sz, align, ::uDPEnvMap::DTI.::MtDTI::mID);
}

inline void uDPEnvMap::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uDPEnvMap::DTI)->memFree(p_addr);
}

inline uDPEnvMap::uDPEnvMap() {
    this->::cUnit::mDrawMode = 1;
    this->mpCubeMap = nullptr;
    this->mParaboloidMapSize = 256;
    this->mCenterPos.x = ::MtVector3::Zero.x;
    this->mCenterPos.y = ::MtVector3::Zero.y;
    this->mCenterPos.z = ::MtVector3::Zero.z;
    this->mCenterPos.pad_ = 0.0f;
    this->mNear = 1.0f;
    this->mFar = 500000.0f;
    this->mFogEnable = false;
    this->mpCamera = nullptr;
    this->mpParent = nullptr;
    this->mParentNo = 0;
    this->mMSAA = 0;
    this->mpScene = nullptr;
    this->mSceneEnable = false;
    this->mpDepthStencil = nullptr;
    this->mpTempMap = nullptr;
    this->mpParaboloidMap[1] = nullptr;
    this->mpParaboloidMap[0] = nullptr;
}
