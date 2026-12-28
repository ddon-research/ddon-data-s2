#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "nDrawScene.h"
#include "rTexture.h"

// Forward declarations
class MtAllocator;
class MtColor;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtStream;
class MtUI;
namespace nDraw { class Scene; }
class sCamera;

// Declarations
class rSceneTexture;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class rSceneTexture : public rTexture
{
    friend class sCamera;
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
    rSceneTexture();
    virtual void clear();  // vtable slot 15
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    nDraw::Scene* getScene();
protected:
    void createScene(u32 w, u32 h, nDraw::HDR_TYPE hdr, nDraw::ANTIALIAS_TYPE aa, u32 attr, MtColor clearcolor);
    virtual ~rSceneTexture();
    void apply();
protected:
    nDraw::HDR_TYPE mHDR;  // offset: 0x108
    nDraw::ANTIALIAS_TYPE mAntiAlias;  // offset: 0x10c
    u32 mAttributes;  // offset: 0x110
    u32 mWidth;  // offset: 0x114
    u32 mHeight;  // offset: 0x118
    f32 mWidthRate;  // offset: 0x11c
    f32 mHeightRate;  // offset: 0x120
    bool mAutoResize;  // offset: 0x124
    bool mAspectAdjust;  // offset: 0x125
    MtColor mClearColor;  // offset: 0x128
    nDraw::Scene* mpScene;  // offset: 0x130
public:
    static MyDTI DTI;
protected:
    static const u32 DATA_VERSION = 1;
};

inline void* rSceneTexture::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* rSceneTexture::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rSceneTexture::DTI);
}

inline void rSceneTexture::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rSceneTexture::DTI)->memFree(p_addr);
}
