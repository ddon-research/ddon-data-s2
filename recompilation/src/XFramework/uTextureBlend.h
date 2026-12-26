#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "cUnit.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class cDraw;
class rRenderTargetTexture;
class rTexture;

// Declarations
class uTextureBlend;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class uTextureBlend : public cUnit
{
public:
    enum BLEND_MODE
    {
        RGBA = 0,
        RGBI = 1,
        RGBN = 2,
    };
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
    uTextureBlend();
    virtual ~uTextureBlend();
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    void setDestTexture(rRenderTargetTexture* ptex);
    rRenderTargetTexture* getDestTexture() const;
    void setSrcTexture0(rTexture* ptex);
    void setSrcTexture1(rTexture* ptex);
    rTexture* getSrcTexture0() const;
    rTexture* getSrcTexture1() const;
    u32 getBlendMode() const;
    void setBlendMode(u32 mode);
    f32 getBlendFactor() const;
    void setBlendFactor(f32 f);
private:
    rRenderTargetTexture* mpDestTex;  // offset: 0x48
    rTexture* mpSrcTex0;  // offset: 0x50
    rTexture* mpSrcTex1;  // offset: 0x58
    u32 mBlendMode;  // offset: 0x60
    f32 mBlendFactor;  // offset: 0x64
public:
    static MyDTI DTI;
private:
    static const CUBIC_VERTEX cubic_vertices[];
};

inline void* uTextureBlend::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uTextureBlend::uTextureBlend() {
    this->::cUnit::mDrawMode = 1;
    this->mBlendMode = 0;
    this->mBlendFactor = 0.5f;
    this->mpSrcTex1 = nullptr;
    this->mpSrcTex0 = nullptr;
    this->mpDestTex = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* uTextureBlend::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uTextureBlend::DTI)->memAlloc(sz, align, ::uTextureBlend::DTI.::MtDTI::mID);
}

inline void uTextureBlend::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uTextureBlend::DTI)->memFree(p_addr);
}
