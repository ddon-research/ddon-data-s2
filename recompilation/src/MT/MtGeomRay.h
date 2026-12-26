#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "MtDTI.h"
#include "MtGeometry3D.h"
#include "MtPrimitive3D.h"

// Forward declarations
class MtAABB;
class MtAllocator;
class MtCapsule;
struct MtContact;
class MtCylinder;
class MtDTI;
class MtDataReader;
class MtDataWriter;
class MtLine;
class MtLineSegment;
class MtOBB;
class MtObject;
class MtPlane;
class MtPlaneXZ;
class MtProperty;
class MtPropertyList;
class MtRay;
class MtRayY;
class MtSphere;
class MtTriangle;
class MtUI;
class MtVector3;

// Declarations
class MtGeomRay;
class MtGeomRayY;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class MtGeomRay : public MtGeometry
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
    MtGeomRay();
    MtGeomRay(const MtRay&);
    MtGeomRay(const MtVector3&, const MtVector3&);
    virtual ~MtGeomRay() {}
    virtual void load(MtDataReader& fin);  // vtable slot 6
    virtual void save(MtDataWriter& fout);  // vtable slot 7
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void copy(const MtGeometry& input);  // vtable slot 12
    virtual bool isIntersect(const MtVector3& pos) const;  // vtable slot 13
    virtual bool isIntersect(const MtLine& line) const;  // vtable slot 14
    virtual bool isIntersect(const MtRay& ray) const;  // vtable slot 15
    virtual bool isIntersect(const MtLineSegment& ls) const;  // vtable slot 16
    virtual bool isIntersect(const MtSphere& sphere) const;  // vtable slot 17
    virtual bool isIntersect(const MtCapsule& capsule) const;  // vtable slot 18
    virtual bool isIntersect(const MtAABB& aabb) const;  // vtable slot 19
    virtual bool isIntersect(const MtOBB& obb) const;  // vtable slot 20
    virtual bool isIntersect(const MtPlane& plane) const;  // vtable slot 21
    virtual bool isIntersect(const MtPlaneXZ& planeXZ) const;  // vtable slot 22
    virtual bool isIntersect(const MtTriangle& tri) const;  // vtable slot 23
    virtual bool isIntersect(const MtCylinder& cylinder) const;  // vtable slot 24
    virtual bool getClosest(const MtVector3& pos, MtContact* pContact) const;  // vtable slot 25
    virtual bool getClosest(const MtLine& line, MtContact* pContact) const;  // vtable slot 26
    virtual bool getClosest(const MtRay& ray, MtContact* pContact) const;  // vtable slot 27
    virtual bool getClosest(const MtLineSegment& ls, MtContact* pContact) const;  // vtable slot 28
    virtual bool getClosest(const MtSphere& sphere, MtContact* pContact) const;  // vtable slot 29
    virtual bool getClosest(const MtCapsule& capsule, MtContact* pContact) const;  // vtable slot 30
    virtual bool getClosest(const MtAABB& aabb, MtContact* pContact) const;  // vtable slot 31
    virtual bool getClosest(const MtOBB& obb, MtContact* pContact) const;  // vtable slot 32
    virtual bool getClosest(const MtPlane& plane, MtContact* pContact) const;  // vtable slot 33
    virtual bool getClosest(const MtPlaneXZ& planeXZ, MtContact* pContact) const;  // vtable slot 34
    virtual bool getClosest(const MtTriangle& tri, MtContact* pContact) const;  // vtable slot 35
    virtual bool isFind(const MtSphere& sphere, const MtVector3& v, MtContact* pContact) const;  // vtable slot 40
    virtual bool isFind(const MtCapsule& capsule, const MtVector3& v, MtContact* pContact) const;  // vtable slot 41
    virtual bool isFind(const MtAABB& aabb, const MtVector3& v, MtContact* pContact) const;  // vtable slot 42
    virtual bool isFind(const MtOBB& obb, const MtVector3& v, MtContact* pContact) const;  // vtable slot 43
    virtual bool isFind(const MtPlane& plane, const MtVector3& v, MtContact* pContact) const;  // vtable slot 44
    virtual bool isFind(const MtPlaneXZ& planeXZ, const MtVector3& v, MtContact* pContact) const;  // vtable slot 45
    virtual bool isFind(const MtTriangle& tri, const MtVector3& v, MtContact* pContact) const;  // vtable slot 46
    static f32 sqrDistance(const MtRay&, const MtVector3&, f32*);
    static f32 sqrDistance(const MtRay&, const MtLine&, f32*, f32*);
    static f32 sqrDistance(const MtRay&, const MtRay&, f32*, f32*);
    static f32 sqrDistance(const MtRay&, const MtLineSegment&, f32*, f32*);
    static bool closest(const MtRay&, const MtPlane&, f32*, MtContact*);
    static bool find(const MtRay&, const MtPlane&, f32*, MtContact*, MtContact*);
    static bool find(const MtRay&, const MtSphere&, f32*, MtContact*, MtContact*);
    static bool find(const MtRay&, const MtCapsule&, f32*, MtContact*, MtContact*);
    static bool find(const MtRay&, const MtAABB&, f32*, MtContact*, MtContact*);
    static bool find(const MtRay&, const MtOBB&, f32*, MtContact*, MtContact*);
    static bool find(const MtRay&, const MtTriangle&, f32*, MtContact*, MtContact*);
    static f32 getLineRatio(const MtRay&, const MtVector3&);
public:
    MtRay mRay;  // offset: 0x10
    static MyDTI DTI;
};

class MtGeomRayY : public MtGeometry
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
    MtGeomRayY();
    MtGeomRayY(const MtRayY& _rayY);
    MtGeomRayY(const MtVector3&, f32);
    virtual ~MtGeomRayY() {}
    virtual void load(MtDataReader& fin);  // vtable slot 6
    virtual void save(MtDataWriter& fout);  // vtable slot 7
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void copy(const MtGeometry& input);  // vtable slot 12
    virtual bool isIntersect(const MtVector3& pos) const;  // vtable slot 13
    virtual bool isIntersect(const MtLine& line) const;  // vtable slot 14
    virtual bool isIntersect(const MtRay& ray) const;  // vtable slot 15
    virtual bool isIntersect(const MtLineSegment& ls) const;  // vtable slot 16
    virtual bool isIntersect(const MtSphere& sphere) const;  // vtable slot 17
    virtual bool isIntersect(const MtCapsule& capsule) const;  // vtable slot 18
    virtual bool isIntersect(const MtAABB& aabb) const;  // vtable slot 19
    virtual bool isIntersect(const MtOBB& obb) const;  // vtable slot 20
    virtual bool isIntersect(const MtPlane& plane) const;  // vtable slot 21
    virtual bool isIntersect(const MtPlaneXZ& planeXZ) const;  // vtable slot 22
    virtual bool isIntersect(const MtTriangle& tri) const;  // vtable slot 23
    virtual bool isIntersect(const MtCylinder& cylinder) const;  // vtable slot 24
    virtual bool isFind(const MtSphere& sphere, const MtVector3& v, MtContact* pContact) const;  // vtable slot 40
    virtual bool isFind(const MtCapsule& capsule, const MtVector3& v, MtContact* pContact) const;  // vtable slot 41
    virtual bool isFind(const MtAABB& aabb, const MtVector3& v, MtContact* pContact) const;  // vtable slot 42
    virtual bool isFind(const MtOBB& obb, const MtVector3& v, MtContact* pContact) const;  // vtable slot 43
    virtual bool isFind(const MtPlane& plane, const MtVector3& v, MtContact* pContact) const;  // vtable slot 44
    virtual bool isFind(const MtPlaneXZ& planeXZ, const MtVector3& v, MtContact* pContact) const;  // vtable slot 45
    virtual bool isFind(const MtTriangle& tri, const MtVector3& v, MtContact* pContact) const;  // vtable slot 46
public:
    MtRayY mRayY;  // offset: 0x10
    static MyDTI DTI;
};

inline void* MtGeomRay::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* MtGeomRayY::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "MtAllocator.h"
#include "MtMemoryAllocator.h"

inline MtGeomRay::MtGeomRay() : MtGeometry(MtGeometry::TYPE_RAY) {
}

inline MtGeomRayY::MtGeomRayY() : MtGeometry(MtGeometry::TYPE_RAY_Y) {
}

inline MtGeomRayY::MtGeomRayY(const MtRayY& _rayY) : MtGeometry(MtGeometry::TYPE_RAY_Y), mRayY(_rayY) {
}

inline void MtGeomRay::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::MtGeomRay::DTI)->memFree(p_addr);
}

inline void MtGeomRayY::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::MtGeomRayY::DTI)->memFree(p_addr);
}
