#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "cSystem.h"

// Forward declarations
class MtAABB;
class MtAllocator;
class MtColor;
class MtDTI;
struct MtFloat2;
class MtMatrix;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtRect;
class MtSphere;
class MtUI;
class MtVector4;
class aLogo;
class aMenu;
class cDraw;
class cFSMCamEv;
class cHmFreeMagic;
class cOpeningMovie;
namespace nDraw { class Scene; }
class rSceneTexture;
class sCameraExt;
class sCapture;
class sGrass;
class sShadow;
class uCamera;
class uCameraGame;
class uCharacterEdit;
class uDOFFilter;
class uShlAlchemyObj;

// Declarations
class sCamera;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class sCamera : public cSystem
{
    friend class aLogo;
    friend class aMenu;
    friend class cFSMCamEv;
    friend class cHmFreeMagic;
    friend class cOpeningMovie;
    friend class sCameraExt;
    friend class sCapture;
    friend class sGrass;
    friend class sShadow;
    friend class uCamera;
    friend class uCameraGame;
    friend class uCharacterEdit;
    friend class uDOFFilter;
    friend class uShlAlchemyObj;
public:
    enum VIEWPORT_NO
    {
        VIEWPORT_0 = 0,
        VIEWPORT_1 = 1,
        VIEWPORT_2 = 2,
        VIEWPORT_3 = 3,
        VIEWPORT_4 = 4,
        VIEWPORT_5 = 5,
        VIEWPORT_6 = 6,
        VIEWPORT_7 = 7,
        MAX_VIEWPORT = 8,
    };
    enum REGION_MODE
    {
        REGION_FULLSCREEN = 0,
        REGION_FREE = 1,
        REGION_TOP = 2,
        REGION_BOTTOM = 3,
        REGION_LEFT = 4,
        REGION_RIGHT = 5,
        REGION_TOPLEFT = 6,
        REGION_BOTTOMLEFT = 7,
        REGION_TOPRIGHT = 8,
        REGION_BOTTOMRIGHT = 9,
        REGION_VIRTUAL = 10,
    };
    enum INSTANCING_DISSOLVE_PRIO
    {
        IDP_DEFAULT = 0,
        IDP_EM_LARGE = 1,
        IDP_EVENT = 2,
        IDP_MAX = 3,
    };
public:
    class MyDTI;
    class Viewport;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class Viewport : public MtObject
    {
        friend class sCamera;
        friend class sCameraExt;
        friend class sGrass;
        friend class sShadow;
        friend class uCameraGame;
        friend class uDOFFilter;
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
        Viewport();
        virtual ~Viewport();
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        bool setup(cDraw* pdraw);
        void updateRegion();
        uCamera* getCamera();
        void detachCamera();
        void attachCamera(uCamera* pcam);
        u32 getPriority();
        void setPriority(u32 pri);
        u32 getMode();
        void setMode(u32 mode);
        void setVisible(bool a);
        bool isVisible();
        const MtRect& getRegion() const;
        void setRegion(const MtRect& r);
        u32 getDisplay();
        void setDisplay(u32);
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        const MtVector4* getFrustum();
        const MtMatrix& getViewMat();
        const MtMatrix& getProjMat();
        void setSceneTexture(rSceneTexture* ptex);
        rSceneTexture* getSceneTexture();
        u32 getNo() const;
    private:
        void updateFrustum();
    private:
        uCamera* mpCamera;  // offset: 0x8
        uCamera* mpTestCamera;  // offset: 0x10
        rSceneTexture* mpSceneTexture;  // offset: 0x18
        bool mVisible;  // offset: 0x20
        u8 mNo;  // offset: 0x21
        u8 mPriority;  // offset: 0x22
        u8 mMode;  // offset: 0x23
        u8 mDisplay;  // offset: 0x24
        MtRect mRegion;  // offset: 0x28
        MtVector4 mFrustum[6];  // offset: 0x40
        MtMatrix mViewMat;  // offset: 0xa0
        MtMatrix mProjMat;  // offset: 0xe0
        MtMatrix mPrevViewMat;  // offset: 0x120
        MtMatrix mPrevProjMat;  // offset: 0x160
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
    sCamera();
    virtual ~sCamera();
    virtual void reset();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void draw(cDraw* pdraw, nDraw::Scene* pscene, u32 display_no);  // vtable slot 10
    static sCamera* getInstance();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    void clearBlank(cDraw* pdraw, const MtRect& srect);
    Viewport* getViewport(VIEWPORT_NO vp);
    void setCamera(VIEWPORT_NO vp, uCamera* pcam);
    uCamera* getCamera(VIEWPORT_NO vp);
    void setRegion(VIEWPORT_NO vp, const MtRect& r);
    void setRegion(VIEWPORT_NO, REGION_MODE);
    void setVisible(VIEWPORT_NO, bool);
    bool isVisible(VIEWPORT_NO vp);
    const MtRect& getRegion(VIEWPORT_NO vp) const;
    void setScreenRect(const MtRect& r);
    MtRect getScreenRect();
    void setSubPixelOffset(f32 x, f32 y);
    MtFloat2 getSubPixelOffset();
    void setViewSubFrame(f32 ofs);
    void setWorldSubFrame(f32 ofs);
    f32 getViewSubFrame();
    f32 getWorldSubFrame();
    bool isPause();
    void setPause(bool);
    void setBlankColor(MtColor);
    MtColor getBlankColor();
    void setBGColor(MtColor color);
    MtColor getBGColor();
    void setVirtualRect(const MtRect&);
    const MtRect& getVirtualRect();
    void updateViewportFrustum(uCamera* pCamera);
    bool isDispAABB(VIEWPORT_NO vp, const MtAABB& a);
    bool isDispSphere(VIEWPORT_NO vp, const MtSphere& a);
    f32 getInstancingDissolveStartDistance();
    f32 getInstancingDissolveEndDistance();
    f32 getInstancingDissolveAlpha();
    void setInstancingDissolveStartDistance(f32 set);
    void setInstancingDissolveEndDistance(f32 set);
    void setInstancingDissolveAlpha(f32 set);
    void setInstancingDissolveParam(u32 set);
    void setInstancingDissolveDefaultParam();
    void setInstancingDissolveEmLargeParam();
    void setInstancingDissolveEventParam();
protected:
    f32 mSubPixelOfsX;  // offset: 0x14
    f32 mSubPixelOfsY;  // offset: 0x18
    f32 mViewSubFrame;  // offset: 0x1c
    f32 mWorldSubFrame;  // offset: 0x20
    Viewport mViewport[8];  // offset: 0x30
    MtRect mScreenRect;  // offset: 0xd30
    MtRect mVirtualRect;  // offset: 0xd40
    MtColor mBlankColor;  // offset: 0xd50
    MtColor mBGColor;  // offset: 0xd54
    bool mPause;  // offset: 0xd58
private:
    f32 mInstancingDissolveStartDistance;  // offset: 0xd5c
    f32 mInstancingDissolveEndDistance;  // offset: 0xd60
    f32 mInstancingDissolveAlpha;  // offset: 0xd64
public:
    static MyDTI DTI;
protected:
    static sCamera* mpInstance;
};

inline void* sCamera::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline sCamera* sCamera::getInstance() {
    return ::sCamera::mpInstance;
}

inline void* sCamera::Viewport::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline sCamera::Viewport::Viewport() {
    this->mDisplay = 0;
    this->mVisible = false;
    this->mNo = 0;
    this->mPriority = 0;
    this->mMode = 0;
    this->mpSceneTexture = nullptr;
    this->mpTestCamera = nullptr;
    this->mpCamera = nullptr;
    this->mRegion.r = 0;
    this->mRegion.b = 0;
    this->mRegion.l = 0;
    this->mRegion.t = 0;
}

inline uCamera* sCamera::Viewport::getCamera() {
    return this->mpCamera;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtColor sCamera::getBGColor() {
    return mBGColor;
}

inline uCamera* sCamera::getCamera(sCamera::VIEWPORT_NO vp) {
    // unproven
    return mViewport[vp].mpCamera;
}

inline const MtRect& sCamera::getRegion(sCamera::VIEWPORT_NO vp) const {
    return mViewport[vp].getRegion();
}

inline MtRect sCamera::getScreenRect() {
    return mScreenRect;
}

inline sCamera::Viewport* sCamera::getViewport(sCamera::VIEWPORT_NO vp) {
    return &this->mViewport[vp];
}

inline f32 sCamera::getWorldSubFrame() {
    return mWorldSubFrame;
}

inline bool sCamera::isPause() {
    return mPause;
}

inline void sCamera::setBGColor(MtColor color) {
    this->mBGColor = color;
}

inline void sCamera::setCamera(sCamera::VIEWPORT_NO vp, uCamera* pcam) {
    // unproven
    lock();
    mViewport[vp].attachCamera(pcam);
    unlock();
}

inline void sCamera::setRegion(sCamera::VIEWPORT_NO vp, const MtRect& r) {
    lock();
    mViewport[vp].setMode(REGION_FREE);
    mViewport[vp].setRegion(r);
    unlock();
}

inline void sCamera::setScreenRect(const MtRect& r) {
    mScreenRect = r;
}

inline void sCamera::setSubPixelOffset(f32 x, f32 y) {
    mSubPixelOfsX = x;
    mSubPixelOfsY = y;
}

inline void sCamera::setViewSubFrame(f32 ofs) {
    mViewSubFrame = ofs;
}

inline void sCamera::setWorldSubFrame(f32 ofs) {
    mWorldSubFrame = ofs;
}

inline void sCamera::Viewport::attachCamera(uCamera* pcam) {
    // unproven
    mpCamera = pcam;
}

inline const MtVector4* sCamera::Viewport::getFrustum() {
    // unproven
    return mFrustum;
}

inline const MtMatrix& sCamera::Viewport::getProjMat() {
    return mProjMat;
}

inline const MtRect& sCamera::Viewport::getRegion() const {
    // unproven
    return mRegion;
}

inline const MtMatrix& sCamera::Viewport::getViewMat() {
    return mViewMat;
}

inline bool sCamera::Viewport::isVisible() {
    // unproven
    return this->mVisible;
}

inline void sCamera::Viewport::setMode(u32 mode) {
    mMode = mode;
}

inline void sCamera::Viewport::setRegion(const MtRect& r) {
    mRegion = r;
}

inline void sCamera::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sCamera::DTI)->memFree(p_addr);
}

inline void* sCamera::Viewport::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::sCamera::Viewport::DTI)->memAlloc(sz, align, ::sCamera::Viewport::DTI.::MtDTI::mID);
}

inline void sCamera::Viewport::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sCamera::Viewport::DTI)->memFree(p_addr);
}
