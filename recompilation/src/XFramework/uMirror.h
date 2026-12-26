#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive3D.h"
#include "cUnit.h"
#include "nDrawInputLayout.h"

// Forward declarations
class MtAllocator;
class MtColor;
class MtDTI;
struct MtFloat2;
class MtMatrix;
class MtObject;
class MtPlane;
class MtProperty;
class MtPropertyList;
class MtQuaternion;
class MtUI;
class MtVector3;
class MtVector4;
class cDraw;
namespace nDraw { struct INPUT_ELEMENT; }
namespace nDraw { class Texture; }
class rRenderTargetTexture;
class uCoord;

// Declarations
class uMirror;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uMirror : public cUnit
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
    uMirror();
    virtual ~uMirror();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void move();  // vtable slot 9
    virtual void sync();  // vtable slot 11
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    const MtMatrix getReflectionMatrix() const;
    void setPos(const MtVector3&);
    void setAngle(const MtVector3& agl);
    void setAngleZXY(const MtVector3& agl);
    void setAngle(f32 a);
    void setScale(const MtVector3&);
    const MtVector3& getPos() const;
    MtVector3 getAngle() const;
    const MtVector3& getScale() const;
    MtFloat2 getRectSize();
    void setRectSize(const MtFloat2& v);
    f32 getFar();
    void setFar(f32 f);
    MtColor getClearColor();
    void setClearColor(const MtColor& c);
    rRenderTargetTexture* getRenderTargetTexture();
    void setRenderTargetTexture(rRenderTargetTexture* pRTTex);
    void setParent(uCoord*, s32);
    void setBlur(f32);
    f32 getBlur();
    u32 getMSAAMode();
    void setMSAAMode(u32);
    f32 getDrawDist();
    void setDrawDist(f32 d);
protected:
    void createTempTex();
    void initRT(u32);
    virtual void drawMirrorSetup(cDraw* pdraw);  // vtable slot 24
    void drawMirror(cDraw* pdraw);
    void drawBlur(cDraw* pdraw);
    void setupBlurParam(cDraw* pdraw, const f32* weights, u32 w);
protected:
    uCoord* mpParent;  // offset: 0x48
    s32 mParentNo;  // offset: 0x50
    MtVector3 mPos;  // offset: 0x60
    MtVector3 mWPos;  // offset: 0x70
    MtQuaternion mQuat;  // offset: 0x80
    MtVector3 mScale;  // offset: 0x90
    MtMatrix mWmat;  // offset: 0xa0
    MtPlane mPlane;  // offset: 0xe0
    MtMatrix mReflection;  // offset: 0xf0
    MtFloat2 mRectSize;  // offset: 0x130
    f32 mFar;  // offset: 0x138
    MtColor mClearColor;  // offset: 0x13c
    u32 mMSAA;  // offset: 0x140
    f32 mDrawDist;  // offset: 0x144
    nDraw::INPUT_ELEMENT mIE;  // offset: 0x148
    rRenderTargetTexture* mpRTTex;  // offset: 0x158
    nDraw::Texture* mpRTarget;  // offset: 0x160
    nDraw::Texture* mpTempTex;  // offset: 0x168
    bool mUpdate;  // offset: 0x170
    nDraw::Texture* mpDepthStencil;  // offset: 0x178
    f32 mBlur;  // offset: 0x180
    bool mInit;  // offset: 0x184
    bool mDisp;  // offset: 0x185
public:
    static MyDTI DTI;
protected:
    static MtVector4 mGaussianWeights[9];
};

inline void* uMirror::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline f32 uMirror::getDrawDist() {
    return this->mDrawDist;
}

inline void uMirror::setDrawDist(f32 d) {
    this->mDrawDist = d;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* uMirror::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uMirror::DTI)->memAlloc(sz, align, ::uMirror::DTI.::MtDTI::mID);
}

inline void uMirror::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uMirror::DTI)->memFree(p_addr);
}
