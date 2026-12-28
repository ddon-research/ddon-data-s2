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
struct MtFloat2;
class MtMatrix;
class MtOBB;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class MtVector4;
class cDraw;
class rTexture;
class uCamera;

// Declarations
class uProjectionTexture;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class uProjectionTexture : public cUnit
{
public:
    enum BlendMode
    {
        BM_MODULATE = 0,
        BM_ADD = 1,
    };
    enum ProjectionMode
    {
        PM_ORTHO = 0,
        PM_PROJECTION = 1,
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
    uProjectionTexture();
    virtual ~uProjectionTexture();
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    u32 getDrawPass() const;
    void setDrawPass(u32 pass);
    rTexture* getTexture() const;
    void setTexture(rTexture* ptex);
    MtVector4 getColor() const;
    void setColor(const MtVector4& col);
    u32 getProjectionMode() const;
    void setProjectionMode(u32 mode);
    u32 getBlendMode() const;
    void setBlendMode(u32 mode);
    f32 getNear() const;
    void setNear(f32 n);
    f32 getFar() const;
    void setFar(f32 f);
    f32 getWidth() const;
    void setWidth(f32 w);
    f32 getHeight() const;
    void setHeight(f32 h);
    f32 getFov() const;
    void setFov(f32 f);
    f32 getAspectRatio() const;
    void setAspectRatio(f32 r);
    f32 getUVWrap() const;
    void setUVWrap(f32 w);
    MtFloat2 getUVOffset() const;
    void setUVOffset(const MtFloat2& offset);
    f32 getFadeInEnd() const;
    void setFadeInEnd(f32 i);
    f32 getFadeOutStart() const;
    void setFadeOutStart(f32 o);
    MtVector3 getCameraPos() const;
    void setCameraPos(const MtVector3& pos);
    MtVector3 getCameraDir() const;
    void setCameraDir(const MtVector3& dir);
    MtVector3 getUpVector() const;
    void setUpVector(const MtVector3& up);
    MtMatrix getProjectionTextureMat() const;
    bool setupProjection(cDraw* pdraw);
protected:
    virtual void setDrawPass(cDraw* pdraw);  // vtable slot 24
    virtual void setBlendState(cDraw* pdraw);  // vtable slot 25
    virtual void setProjectionColorSelector(cDraw* pdraw);  // vtable slot 26
private:
    MtOBB calcOBB() const;
private:
    rTexture* mpTexture;  // offset: 0x48
    MtVector4 mColor;  // offset: 0x50
    u32 mDrawPass;  // offset: 0x60
    u32 mBlendMode;  // offset: 0x64
    u32 mProjectionMode;  // offset: 0x68
    f32 mNear;  // offset: 0x6c
    f32 mFar;  // offset: 0x70
    f32 mWidth;  // offset: 0x74
    f32 mHeight;  // offset: 0x78
    f32 mFov;  // offset: 0x7c
    f32 mAspectRatio;  // offset: 0x80
    f32 mFadeInEnd;  // offset: 0x84
    f32 mFadeOutStart;  // offset: 0x88
    f32 mUVWrap;  // offset: 0x8c
    MtFloat2 mUVOffset;  // offset: 0x90
    MtVector3 mCameraPos;  // offset: 0xa0
    MtVector3 mCameraDir;  // offset: 0xb0
    MtVector3 mUpVector;  // offset: 0xc0
    uCamera* mpCamera;  // offset: 0xd0
public:
    static MyDTI DTI;
};

inline void* uProjectionTexture::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* uProjectionTexture::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uProjectionTexture::DTI);
}

inline void uProjectionTexture::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uProjectionTexture::DTI)->memFree(p_addr);
}
