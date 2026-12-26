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
namespace nDraw { class Texture; }
class rRenderTargetTexture;
class rTexture;

// Declarations
class uReflectionMap;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class uReflectionMap : public cUnit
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
    uReflectionMap();
    virtual ~uReflectionMap();
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    rTexture* getReflectionMap() const;
    void setReflectionMap(rRenderTargetTexture* ptex);
private:
    void drawBlur(cDraw* pdraw);
private:
    rRenderTargetTexture* mpReflectionMap;  // offset: 0x48
    nDraw::Texture* mpDepthStencil;  // offset: 0x50
    nDraw::Texture* mpTempTexture;  // offset: 0x58
    MtVector3 mPos;  // offset: 0x60
    MtVector3 mNormal;  // offset: 0x70
    u32 mBlurTap;  // offset: 0x80
    f32 mBlurDispersion;  // offset: 0x84
public:
    static MyDTI DTI;
};

inline void* uReflectionMap::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* uReflectionMap::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uReflectionMap::DTI)->memAlloc(sz, align, ::uReflectionMap::DTI.::MtDTI::mID);
}

inline void uReflectionMap::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uReflectionMap::DTI)->memFree(p_addr);
}

inline uReflectionMap::uReflectionMap() {
    this->mpTempTexture = nullptr;
    this->mpDepthStencil = nullptr;
    this->mpReflectionMap = nullptr;
    this->mPos.x = ::MtVector3::Zero.x;
    this->mPos.y = ::MtVector3::Zero.y;
    this->mPos.z = ::MtVector3::Zero.z;
    this->mPos.pad_ = 0.0f;
    this->mNormal.x = ::MtVector3::AxisY.x;
    this->mNormal.y = ::MtVector3::AxisY.y;
    this->mNormal.z = ::MtVector3::AxisY.z;
    this->mNormal.pad_ = 0.0f;
    this->mBlurTap = 1;
    this->mBlurDispersion = 2.0f;
    this->::cUnit::mDrawMode = 1;
}
