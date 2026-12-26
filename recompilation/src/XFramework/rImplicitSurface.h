#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtPrimitive3D.h"
#include "cResource.h"

// Forward declarations
class MtAABB;
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtStream;
class MtUI;
namespace nDraw { class IndexBuffer; }
namespace nDraw { class VertexBuffer; }

// Declarations
class rImplicitSurface;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using u32 = unsigned int;
using SO_HANDLE = u32;
using _Sizet = long unsigned int;
using size_t = _Sizet;

class rImplicitSurface : public cResource
{
public:
    class MyDTI;
    struct PRIMITIVE_INFO;
    struct HEADER;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct PRIMITIVE_INFO
    {
    public:
        u32 vertex_stride;  // offset: 0x0
        u32 vertex_base;  // offset: 0x4
        u32 index_base;  // offset: 0x8
        u32 index_count;  // offset: 0xc
        MtAABB aabb;  // offset: 0x10
        SO_HANDLE inputlayout;  // offset: 0x30
    };
public:
    struct HEADER
    {
    public:
        u32 magic;  // offset: 0x0
        u32 version;  // offset: 0x4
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
    rImplicitSurface();
    virtual ~rImplicitSurface();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    const PRIMITIVE_INFO* getPrimitiveInfo() const;
    u32 getPrimitiveInfoNum() const;
    nDraw::VertexBuffer* getVB() const;
    nDraw::IndexBuffer* getIB() const;
protected:
    nDraw::VertexBuffer* mpVB;  // offset: 0x70
    nDraw::IndexBuffer* mpIB;  // offset: 0x78
    u32 mPrimitiveInfoNum;  // offset: 0x80
    PRIMITIVE_INFO* mpPrimitiveInfo;  // offset: 0x88
public:
    static MyDTI DTI;
protected:
    static const u32 MAGIC = 1851741001;
    static const u32 VERSION = 0;
};

inline void* rImplicitSurface::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rImplicitSurface::rImplicitSurface() {
    this->::cResource::mAttr = 16;
    this->mpPrimitiveInfo = nullptr;
    this->mPrimitiveInfoNum = 0;
    this->mpIB = nullptr;
    this->mpVB = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline nDraw::IndexBuffer* rImplicitSurface::getIB() const {
    return mpIB;
}

inline const rImplicitSurface::PRIMITIVE_INFO* rImplicitSurface::getPrimitiveInfo() const {
    return mpPrimitiveInfo;
}

inline u32 rImplicitSurface::getPrimitiveInfoNum() const {
    return mPrimitiveInfoNum;
}

inline nDraw::VertexBuffer* rImplicitSurface::getVB() const {
    return mpVB;
}

inline void* rImplicitSurface::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rImplicitSurface::DTI)->memAlloc(sz, align, ::rImplicitSurface::DTI.::MtDTI::mID);
}

inline void rImplicitSurface::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rImplicitSurface::DTI)->memFree(p_addr);
}
