#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "uEffect.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class MtVector4;
class cDraw;
namespace nDraw { class Texture; }
class rRenderTargetTexture;
class uProjectionTexture;

// Declarations
class uProjectionEffect;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class uProjectionEffect : public uEffect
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
    uProjectionEffect();
    virtual ~uProjectionEffect();
    virtual void sync();  // vtable slot 11
    virtual void draw(cDraw* pDraw);  // vtable slot 12
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    rRenderTargetTexture* getRTTexture() const;
    void setRTTexture(rRenderTargetTexture* pRTTexture);
    MtVector3 getViewPos() const;
    void setViewPos(const MtVector3& ViewPos);
    MtVector3 getViewOfs() const;
    void setViewOfs(const MtVector3& ViewOfs);
    MtVector3 getViewDir() const;
    void setViewDir(const MtVector3& ViewDir);
    MtVector3 getViewUpVec() const;
    void setViewUpVec(const MtVector3& ViewUpVec);
    f32 getViewWidth() const;
    void setViewWidth(f32 ViewWidth);
    f32 getViewHeight() const;
    void setViewHeight(f32 ViewHeight);
    f32 getViewNear() const;
    void setViewNear(f32 ViewNear);
    f32 getViewFar() const;
    void setViewFar(f32 ViewFar);
    bool isDrawEffect() const;
    void setDrawEffect(bool Mode);
    bool isDrawProjection() const;
    void setDrawProjection(bool Mode);
    bool isCalcViewPos() const;
    void setCalcViewPos(bool Mode);
    f32 getViewDirDist() const;
    void setViewDirDist(f32 ViewDirDist);
    bool getProjectionTexture() const;
    void setProjectionTexture(bool Mode);
    MtVector4 getColor() const;
    void setColor(const MtVector4& Color);
    u32 getDrawPass() const;
    void setDrawPass(u32 DrawPass);
    u32 getBlendMode() const;
    void setBlendMode(u32 BlendMode);
    u32 getProjectionMode() const;
    void setProjectionMode(u32 ProjectionMode);
    f32 getFov() const;
    void setFov(f32 Fov);
    f32 getAspectRatio() const;
    void setAspectRatio(f32 AspectRatio);
    f32 getUVWrap() const;
    void setUVWrap(f32 UVWrap);
    f32 getFadeInEnd() const;
    void setFadeInEnd(f32 FadeInEnd);
    f32 getFadeOutStart() const;
    void setFadeOutStart(f32 FadeOutStart);
private:
    void drawProjectionTexture(cDraw* pDraw);
private:
    MtVector3 mViewPos;  // offset: 0x260
    MtVector3 mViewOfs;  // offset: 0x270
    MtVector3 mViewDir;  // offset: 0x280
    MtVector3 mViewUpVec;  // offset: 0x290
    f32 mViewWidth;  // offset: 0x2a0
    f32 mViewHeight;  // offset: 0x2a4
    f32 mViewNear;  // offset: 0x2a8
    f32 mViewFar;  // offset: 0x2ac
    rRenderTargetTexture* mpRTTexture;  // offset: 0x2b0
    nDraw::Texture* mpTempTexture;  // offset: 0x2b8
    f32 mViewDirDist;  // offset: 0x2c0
    u32 mDrawEffect : 1;  // offset: 0x2c4
    u32 mDrawProjection : 1;  // offset: 0x2c4
    u32 mCalcViewPos : 1;  // offset: 0x2c4
    u32 mProjectionEffect055c : 5;  // offset: 0x2c4
    u32 mDrawPass : 8;  // offset: 0x2c4
    u32 mBlendMode : 8;  // offset: 0x2c4
    u32 mProjectionMode : 8;  // offset: 0x2c4
    uProjectionTexture* mpProjectionTexture;  // offset: 0x2c8
    f32 mFov;  // offset: 0x2d0
    f32 mAspectRatio;  // offset: 0x2d4
    f32 mUVWrap;  // offset: 0x2d8
    MtVector4 mColor;  // offset: 0x2e0
    f32 mFadeInEnd;  // offset: 0x2f0
    f32 mFadeOutStart;  // offset: 0x2f4
    u32 mProjectionEffect3288;  // offset: 0x2f8
    u32 mProjectionEffect328c;  // offset: 0x2fc
public:
    static MyDTI DTI;
};

inline void* uProjectionEffect::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rRenderTargetTexture* uProjectionEffect::getRTTexture() const {
    return this->mpRTTexture;
}

inline MtVector3 uProjectionEffect::getViewPos() const {
    return this->mViewPos;
}

inline MtVector3 uProjectionEffect::getViewOfs() const {
    return this->mViewOfs;
}

inline MtVector3 uProjectionEffect::getViewDir() const {
    return this->mViewDir;
}

inline MtVector3 uProjectionEffect::getViewUpVec() const {
    return this->mViewUpVec;
}

inline f32 uProjectionEffect::getViewWidth() const {
    return this->mViewWidth;
}

inline f32 uProjectionEffect::getViewHeight() const {
    return this->mViewHeight;
}

inline f32 uProjectionEffect::getViewNear() const {
    return this->mViewNear;
}

inline f32 uProjectionEffect::getViewFar() const {
    return this->mViewFar;
}

inline bool uProjectionEffect::isDrawEffect() const {
    return this->mDrawEffect;
}

inline void uProjectionEffect::setDrawEffect(bool Mode) {
    this->mDrawEffect = Mode;
}

inline bool uProjectionEffect::isDrawProjection() const {
    return this->mDrawProjection;
}

inline void uProjectionEffect::setDrawProjection(bool Mode) {
    this->mDrawProjection = Mode;
}

inline bool uProjectionEffect::isCalcViewPos() const {
    return this->mCalcViewPos;
}

inline void uProjectionEffect::setCalcViewPos(bool Mode) {
    this->mCalcViewPos = Mode;
}

inline f32 uProjectionEffect::getViewDirDist() const {
    return this->mViewDirDist;
}

inline void uProjectionEffect::setViewDirDist(f32 ViewDirDist) {
    this->mViewDirDist = ViewDirDist;
}

inline MtVector4 uProjectionEffect::getColor() const {
    return this->mColor;
}

inline u32 uProjectionEffect::getDrawPass() const {
    return this->mDrawPass;
}

inline u32 uProjectionEffect::getBlendMode() const {
    return this->mBlendMode;
}

inline u32 uProjectionEffect::getProjectionMode() const {
    return this->mProjectionMode;
}

inline f32 uProjectionEffect::getFov() const {
    return this->mFov;
}

inline f32 uProjectionEffect::getAspectRatio() const {
    return this->mAspectRatio;
}

inline f32 uProjectionEffect::getUVWrap() const {
    return this->mUVWrap;
}

inline f32 uProjectionEffect::getFadeInEnd() const {
    return this->mFadeInEnd;
}

inline f32 uProjectionEffect::getFadeOutStart() const {
    return this->mFadeOutStart;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* uProjectionEffect::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uProjectionEffect::DTI);
}

inline void uProjectionEffect::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uProjectionEffect::DTI)->memFree(p_addr);
}
