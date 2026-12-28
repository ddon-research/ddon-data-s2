#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive3D.h"
#include "cResource.h"

// Forward declarations
class MtAABB;
class MtAllocator;
class MtColor;
class MtDTI;
class MtGeometry;
class MtMatrix;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtSphere;
class MtStream;
class MtUI;
class MtVector3;

// Declarations
class cGeomConvexHull;
class rConvexHull;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cGeomConvexHull : public MtGeomConvex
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
    cGeomConvexHull();
    virtual ~cGeomConvexHull();
    virtual MtVector3 getSupportConst(const MtVector3& v) const;  // vtable slot 51
    virtual MtVector3 getSupport(const MtVector3& v);  // vtable slot 52
    virtual void getBoundingAABB(MtAABB& aabb) const;  // vtable slot 8
    virtual void getBoundingSphere(MtSphere& sphere) const;  // vtable slot 9
    virtual void transform(const MtGeometry& input, const MtMatrix& transform_matrix);  // vtable slot 11
    virtual void copy(const MtGeometry& input);  // vtable slot 12
    void setMatrix(const MtMatrix& mat);
    MtMatrix getMatrixCopy();
    const MtMatrix& getMatrix();
    const MtMatrix& getMatrixInv();
    void drawConvexHull(MtColor c, u32 attr) const;
    const cGeomConvexHull& operator=(const cGeomConvexHull& convex_hull);
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    rConvexHull* getResource();
    void setResource(rConvexHull* resource);
public:
    MtVector3 pos;  // offset: 0x10
    MtMatrix mMat;  // offset: 0x20
    MtMatrix mInvMat;  // offset: 0x60
    rConvexHull* mpCH;  // offset: 0xa0
    static MyDTI DTI;
};

class rConvexHull : public cResource
{
public:
    class MyDTI;
    struct HEADER;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct HEADER
    {
    public:
        u32 magic;  // offset: 0x0
        u8 version;  // offset: 0x4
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
    rConvexHull();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    cGeomConvexHull* getGeomConvexHull();
    void getBoundingAABB(MtAABB& aabb);
    void getBoundingSphere(MtSphere& sphere);
protected:
    virtual ~rConvexHull();
    HEADER* getHeader();
    virtual void clear();  // vtable slot 15
public:
    HEADER mHeader;  // offset: 0x70
    u32 mNumberOfVertex;  // offset: 0x78
    MtVector3* mpPolygonVertex;  // offset: 0x80
    u32* mpNumberOfVertexNeighbors;  // offset: 0x88
    u32 mMaxNeighbors;  // offset: 0x90
    u32* mpVertexNeighbors;  // offset: 0x98
    MtAABB mBoundingAABB;  // offset: 0xa0
    MtSphere mBoundingSphere;  // offset: 0xc0
    static MyDTI DTI;
    static const s32 DATA_VERSION = 2;
};

inline void* cGeomConvexHull::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtMatrix cGeomConvexHull::getMatrixCopy() {
    return this->mMat;
}

inline rConvexHull* cGeomConvexHull::getResource() {
    return this->mpCH;
}

inline void* rConvexHull::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* rConvexHull::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rConvexHull::DTI);
}

inline void cGeomConvexHull::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGeomConvexHull::DTI)->memFree(p_addr);
}

inline void rConvexHull::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rConvexHull::DTI)->memFree(p_addr);
}
