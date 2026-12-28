#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "MtCollisionMath.h"
#include "MtMath.h"

// Forward declarations
class MtAllocator;
namespace MtCollisionUtil { class MtRect3DC; }
namespace MtCollisionUtil { class MtSoaVector3; }
class MtColor;
struct MtFloat3;
struct MtFloat3A;
class MtMatrix;
class MtPoint;
class MtQuaternion;
class MtRect;
class MtVector2;
class MtVector3;
class MtVector4;
class cConeVolume;

// Declarations
class MtAABB;
class MtAABB4;
class MtCapsule;
class MtCone;
class MtCylinder;
class MtEllipsoid;
class MtFrustum;
class MtLine;
class MtLineSegment;
class MtLineSegment4;
class MtOBB;
class MtPlane;
class MtPlaneXZ;
class MtRay;
class MtRayY;
class MtRect3D;
class MtRect3D_XZ;
class MtSphere;
class MtTorus;
class MtTriangle;

// Type aliases from DWARF
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class MtAABB
{
public:
    MtAABB();
    MtAABB(const MtVector3& imin, const MtVector3& imax);
    MtAABB(const MtVector3* pvertex_list, u32 vertex_num);
    void setEmpty();
    void initialize(const MtVector3& _min, const MtVector3& _max);
    void getBoundingAABB(MtAABB& aabb) const;
    void getBoundingSphere(MtSphere& sphere) const;
    void getVertex(MtVector3* v) const;
    bool getVertex(MtVector3& vertex_out, u32 VoronoiID) const;
    bool setVertex(const MtVector3&, u32);
    bool getSurfaceVertex(MtVector3& p0, MtVector3& p1, MtVector3& p2, MtVector3& p3, u32 VoronoiID) const;
    void getEdge(MtLineSegment*) const;
    void getEdge(MtLineSegment*, MtVector3*) const;
    bool getEdge(MtLineSegment& edge_out, u32 VoronoiID) const;
    bool getEdge(MtVector3& p0, MtVector3& p1, u32 VoronoiID) const;
    MtVector3 getCenter() const;
    MtVector3 getExtent() const;
    MtVector3 getSize() const;
    MtPlane getSurfaceMinX() const;
    MtPlane getSurfaceMaxX() const;
    MtPlane getSurfaceMinY() const;
    MtPlane getSurfaceMaxY() const;
    MtPlane getSurfaceMinZ() const;
    MtPlane getSurfaceMaxZ() const;
    void getCandidateSurfaceAABB(const MtVector3& dir, MtVector3* SurfaceNormals, MtVector3& SurfaceDist) const;
    void getCandidateSurfaceAABBMirror(const MtVector3&, MtVector3*, MtVector3&) const;
    MtVector3 getSupport(const MtVector3& v) const;
    MtVector3 getSupportConst(const MtVector3& v) const;
    MtVector3 getInternalPos() const;
    void inflate(const MtVector3& v);
    void inflate(const MtAABB& a);
    void inflate(const MtSphere&);
    MtAABB getInflateAABB(const MtAABB& plus) const;
    void convertOBB(MtOBB& dest) const;
    MtAABB& operator=(const MtAABB& aabb);
    MtAABB operator+(const MtVector3& s) const;
    MtAABB& operator+=(const MtVector3& s);
    MtAABB operator-(const MtVector3& s) const;
    MtAABB& operator-=(const MtVector3& s);
    bool operator==(const MtAABB& other) const;
    bool operator!=(const MtAABB&) const;
    operator MtVector3 *();
    operator const MtVector3 *() const;
    void trace() const;
    void traceByWarning() const;
    void traceByError() const;
    void debugDraw(MtColor color, bool ztest) const;
    bool isSetIllegalValue() const;
    static MtAABB getMergeAABB(const MtAABB& aabbA, const MtAABB& aabbB);
    static void* operator new(size_t);
    static void* operator new[](size_t sz);
    static void operator delete(void*);
    static void operator delete[](void* padr);
    static void* operator new(size_t, void*);
    static void* operator new[](size_t, void*);
    void* memAlloc(u32);
    void memFree(void*);
    static MtAllocator* getAllocator();
public:
    MtVector3 minpos;  // offset: 0x0
    MtVector3 maxpos;  // offset: 0x10
    static const MtAABB Empty;
    static const MtAABB Zero;
    static const u32 VERTEX_NUM = 8;
    static const u32 EDGE_NUM = 12;
    static const u32 PLANE_NUM = 6;
};

class MtAABB4
{
public:
    MtAABB4();
    MtAABB4(const MtAABB&);
    MtAABB4(const MtAABB&, const MtAABB&, const MtAABB&, const MtAABB&);
    MtAABB4(const MtAABB4&, u32);
    void initialize(const MtAABB& aabb);
    void initialize(const MtAABB& aabb0, const MtAABB& aabb1, const MtAABB& aabb2, const MtAABB& aabb3);
    void initialize(const MtAABB4&, u32);
    void initialize(const MtAABB&, u32);
    void getBoundingAABB(MtAABB& aabb) const;
    void getBoundingSphere(MtSphere& sphere) const;
    void setAABB(const MtAABB&, u32);
    MtAABB getAABB(u32 id) const;
    void trace() const;
    void traceByWarning() const;
    void traceByError() const;
    void debugDraw(MtColor c0, MtColor c1, MtColor c2, MtColor c3, bool ztest) const;
    bool isSetIllegalValue() const;
    static void* operator new(size_t);
    static void* operator new[](size_t sz);
    static void operator delete(void*);
    static void operator delete[](void* padr);
    static void* operator new(size_t, void*);
    static void* operator new[](size_t, void*);
    void* memAlloc(u32);
    void memFree(void*);
    static MtAllocator* getAllocator();
public:
    MtCollisionUtil::MtSoaVector3 minpos4;  // offset: 0x0
    MtCollisionUtil::MtSoaVector3 maxpos4;  // offset: 0x30
};

class MtCapsule
{
public:
    MtCapsule();
    MtCapsule(const MtVector3& ip0, const MtVector3& ip1, const f32 ir);
    void initialize(const MtVector3& ip0, const MtVector3& ip1, const f32 ir);
    void getBoundingAABB(MtAABB& aabb) const;
    void getBoundingSphere(MtSphere& sphere) const;
    void getAxis(MtLineSegment&);
    const MtLineSegment& getAxisFast() const;
    MtSphere getSpherePoint0() const;
    MtSphere getSpherePoint1() const;
    f32 getRadiusByFloat() const;
    MtVector3 getRadiusByVector3() const;
    MtVector4 getRadiusByVector4() const;
    f32 getCapSurfaceAxisPos(const MtVector3& SurfacePos) const;
    MtVector3 getSupport(const MtVector3& v) const;
    MtVector3 getSupportConst(const MtVector3& v) const;
    MtVector3 getInternalPos() const;
    MtCapsule transform(const MtMatrix& mat) const;
    MtCapsule transformPos(const MtMatrix& mat) const;
    MtCapsule transformCoord(const MtMatrix&) const;
    MtCapsule& operator=(const MtCapsule& capsule);
    MtCapsule operator+(const MtVector3& s) const;
    MtCapsule& operator+=(const MtVector3& s);
    MtCapsule operator-(const MtVector3& s) const;
    MtCapsule& operator-=(const MtVector3&);
    MtCapsule operator*(f32) const;
    MtCapsule& operator*=(f32 scale);
    operator MtVector3 *();
    operator const MtVector3 *() const;
    void trace() const;
    void traceByWarning() const;
    void traceByError() const;
    void debugDraw(MtColor c, bool ztest, u32 div, u32 divu) const;
    bool isSetIllegalValue() const;
    static void* operator new(size_t);
    static void* operator new[](size_t sz);
    static void operator delete(void*);
    static void operator delete[](void* padr);
    static void* operator new(size_t, void*);
    static void* operator new[](size_t, void*);
    void* memAlloc(u32);
    void memFree(void*);
    static MtAllocator* getAllocator();
public:
    MtVector3 p0;  // offset: 0x0
    MtVector3 p1;  // offset: 0x10
    f32 r;  // offset: 0x20
};

class alignas(16) MtCone
{
public:
    MtCone();
    MtCone(const MtVector3& ip0, const f32 ir0, const MtVector3& ip1, const f32 ir1);
    MtCone(const MtVector3& top, const MtVector3& bottom, const f32 angle);
    void debugDraw(const MtColor c, bool ztest, const u32 div) const;
public:
    MtFloat3A p0;  // offset: 0x0
    f32 r0;  // offset: 0xc
    MtFloat3A p1;  // offset: 0x10
    f32 r1;  // offset: 0x1c
};

class MtCylinder
{
public:
    MtCylinder();
    MtCylinder(const MtCylinder& c);
    MtCylinder(const MtVector3& ip0, const MtVector3& ip1, const f32 ir);
    MtCylinder(const MtVector3& ip0, const f32 ir, const f32 ih);
    void initialize(const MtVector3& ip0, const MtVector3& ip1, const f32 ir);
    void getBoundingAABB(MtAABB& aabb) const;
    void getBoundingSphere(MtSphere& sphere) const;
    const MtLineSegment& getAxisFast() const;
    f32 getHeight() const;
    MtVector3 getSupport(const MtVector3& v) const;
    MtVector3 getSupportConst(const MtVector3& v) const;
    MtVector3 getInternalPos() const;
    MtCylinder transform(const MtMatrix& matrix) const;
    MtCylinder transformPos(const MtMatrix&) const;
    MtCylinder transformCoord(const MtMatrix&) const;
    MtCylinder transformNormal(const MtMatrix&) const;
    MtCylinder operator+(const MtVector3& s) const;
    MtCylinder& operator+=(const MtVector3& s);
    MtCylinder operator-(const MtVector3& s) const;
    MtCylinder& operator-=(const MtVector3&);
    MtCylinder operator*(f32) const;
    MtCylinder& operator*=(f32 scale);
    operator MtVector3 *();
    operator const MtVector3 *() const;
    void trace() const;
    void traceByWarning() const;
    void traceByError() const;
    void debugDraw(MtColor c, bool ztest, u32 div, u32 divSide) const;
    bool isSetIllegalValue() const;
    static void* operator new(size_t);
    static void* operator new[](size_t sz);
    static void operator delete(void*);
    static void operator delete[](void* padr);
    static void* operator new(size_t, void*);
    static void* operator new[](size_t, void*);
    void* memAlloc(u32);
    void memFree(void*);
    static MtAllocator* getAllocator();
public:
    MtVector3 p0;  // offset: 0x0
    MtVector3 p1;  // offset: 0x10
    f32 r;  // offset: 0x20
};

class MtEllipsoid
{
public:
    MtEllipsoid();
    MtEllipsoid(const MtVector3& ipos, const MtVector3& ir);
public:
    MtVector3 pos;  // offset: 0x0
    MtVector3 r;  // offset: 0x10
};

class MtLine
{
public:
    MtLine();
    MtLine(const MtLine& l);
    MtLine(const MtVector3& start, const MtVector3& end);
    void initialize(const MtVector3& start, const MtVector3& end);
    void initialize2(const MtVector3& start, const MtVector3& dirNormalized);
    MtVector3 getDir() const;
    MtVector3 getPos(const f32 t) const;
    MtVector3 getPos(const MtVector3&) const;
    MtLine& operator=(const MtLine& _line);
    void trace() const;
    void traceByWarning() const;
    void traceByError() const;
    void debugDraw(MtColor color, bool ztest, f32 dirLen, u32 div) const;
    bool isSetIllegalValue() const;
    static void* operator new(size_t);
    static void* operator new[](size_t sz);
    static void operator delete(void*);
    static void operator delete[](void* padr);
    static void* operator new(size_t, void*);
    static void* operator new[](size_t, void*);
    void* memAlloc(u32);
    void memFree(void*);
    static MtAllocator* getAllocator();
public:
    MtVector3 from;  // offset: 0x0
    MtVector3 dir;  // offset: 0x10
};

class MtLineSegment
{
public:
    MtLineSegment();
    MtLineSegment(const MtVector3& start, const MtVector3& end);
    MtLineSegment(const MtLineSegment& ls);
    void initialize(const MtVector3& start, const MtVector3& end);
    void getBoundingAABB(MtAABB& aabb) const;
    void getBoundingSphere(MtSphere& sphere) const;
    MtVector3 getDir() const;
    MtVector3 getDirNoNormalize() const;
    MtVector3 getPos(const f32 t) const;
    operator MtVector3 *();
    operator const MtVector3 *() const;
    MtVector3 getSupport(const MtVector3& v) const;
    MtVector3 getSupportConst(const MtVector3&) const;
    MtVector3 getInternalPos() const;
    MtLineSegment transform(const MtMatrix& matrix) const;
    MtLineSegment transformCoord(const MtMatrix&) const;
    MtLineSegment transformNormal(const MtMatrix&) const;
    MtLineSegment& operator=(const MtLineSegment& _ls);
    MtLineSegment operator+(const MtVector3& s) const;
    MtLineSegment& operator+=(const MtVector3& s);
    MtLineSegment operator-(const MtVector3& s) const;
    MtLineSegment& operator-=(const MtVector3& s);
    bool isDegeneracy(f32 epsilon) const;
    void trace() const;
    void traceByWarning() const;
    void traceByError() const;
    void debugDraw(MtColor color, bool ztest, u32 div) const;
    bool isSetIllegalValue() const;
    static void* operator new(size_t);
    static void* operator new[](size_t sz);
    static void operator delete(void*);
    static void operator delete[](void* padr);
    static void* operator new(size_t, void*);
    static void* operator new[](size_t, void*);
    void* memAlloc(u32);
    void memFree(void*);
    static MtAllocator* getAllocator();
public:
    MtVector3 p0;  // offset: 0x0
    MtVector3 p1;  // offset: 0x10
};

class MtLineSegment4
{
public:
    MtLineSegment4();
    MtLineSegment4(const MtLineSegment&);
    void getBoundingAABB(MtAABB& aabb) const;
    void getBoundingSphere(MtSphere& sphere) const;
    MtCollisionUtil::MtSoaVector3 getDirNoNormalize() const;
    MtLineSegment getLineSegment(u32 id) const;
    void setLineSegment(const MtLineSegment&, u32);
    void trace() const;
    void traceByWarning() const;
    void traceByError() const;
    void debugDraw(MtColor color0, MtColor color1, MtColor color2, MtColor color3, bool ztest, u32 div) const;
    bool isSetIllegalValue() const;
    static void* operator new(size_t);
    static void* operator new[](size_t sz);
    static void operator delete(void*);
    static void operator delete[](void* padr);
    static void* operator new(size_t, void*);
    static void* operator new[](size_t, void*);
    void* memAlloc(u32);
    void memFree(void*);
    static MtAllocator* getAllocator();
public:
    MtCollisionUtil::MtSoaVector3 p0_4;  // offset: 0x0
    MtCollisionUtil::MtSoaVector3 p1_4;  // offset: 0x30
};

class MtOBB
{
public:
    MtOBB();
    MtOBB(const MtVector3& iextent, const MtMatrix& icoord);
    MtOBB(MtVector3* pVertexList, const u32 num, bool optimize);
    void initialize(const MtOBB&);
    void initialize(const MtVector3& _extent, const MtMatrix& _coord);
    void initialize(const MtVector3&, const MtQuaternion&, const MtVector3&);
    void initialize(const MtVector3&, const MtVector3&, const MtVector3&);
    const MtMatrix& getMatrix() const;
    MtMatrix getMatrixInverse() const;
    const MtVector3& getPos() const;
    const MtVector3& getExtent() const;
    void getBoundingAABB(MtAABB& aabb) const;
    void getBoundingSphere(MtSphere& sphere) const;
    void getVertex(MtVector3* out) const;
    void getEdge(MtLineSegment*) const;
    void getEdge(MtLineSegment* edge_out, MtVector3* v) const;
    const MtVector3& getCenter() const;
    void getCandidateSurfaceOBB(const MtVector3& dir, MtVector3* SurfaceNormals, MtVector3& SurfaceDist) const;
    MtAABB getLocalAABB() const;
    MtVector3 getSupport(const MtVector3& v) const;
    MtVector3 getSupportConst(const MtVector3& v) const;
    MtVector3 getInternalPos() const;
    MtOBB transform(const MtMatrix& matrix) const;
    MtOBB transformFast(const MtMatrix& matrix) const;
    MtOBB& operator=(const MtOBB& obb);
    MtOBB operator+(const MtVector3& s) const;
    MtOBB& operator+=(const MtVector3& s);
    MtOBB operator-(const MtVector3& s) const;
    MtOBB& operator-=(const MtVector3&);
    MtOBB& operator*=(f32 scale);
    MtOBB operator*(f32) const;
    void trace() const;
    void traceByWarning() const;
    void traceByError() const;
    void debugDraw(MtColor color, bool ztest) const;
    bool isSetIllegalValue() const;
    static void* operator new(size_t);
    static void* operator new[](size_t sz);
    static void operator delete(void*);
    static void operator delete[](void* padr);
    static void* operator new(size_t, void*);
    static void* operator new[](size_t, void*);
    void* memAlloc(u32);
    void memFree(void*);
    static MtAllocator* getAllocator();
public:
    MtMatrix coord;  // offset: 0x0
    MtVector3 extent;  // offset: 0x40
};

class alignas(16) MtPlane
{
public:
    MtPlane();
    MtPlane(const MtVector3& inormal, const MtVector3& p0);
    MtPlane(const MtVector3& inormal, f32 distance);
    MtPlane(const MtVector3& p0, const MtVector3& p1, const MtVector3& p2);
    MtPlane(f32 a, f32 b, f32 c, f32 d);
    MtPlane(const MtVector4& iv);
    void initialize(const MtVector3& inormal, const MtVector3& p0);
    void initialize(const MtVector3& inormal, f32 distance);
    void initialize(const MtVector3& p0, const MtVector3& p1, const MtVector3& p2);
    void initialize(f32 a, f32 b, f32 c, f32 d);
    void initialize(const MtVector4& iv);
    MtVector3 getNormal() const;
    const MtVector3& getNormalFast() const;
    f32 getDist() const;
    MtVector3 getDistByVector3() const;
    MtVector4 getDistByVector4() const;
    const MtPlane& operator=(const MtPlane& plane);
    operator MtVector4() const;
    void trace() const;
    void traceByWarning() const;
    void traceByError() const;
    void debugDraw(MtColor color, bool ztest, f32 dirLen, u32 div) const;
    bool isSetIllegalValue() const;
    static void* operator new(size_t);
    static void* operator new[](size_t sz);
    static void operator delete(void*);
    static void operator delete[](void* padr);
    static void* operator new(size_t, void*);
    static void* operator new[](size_t, void*);
    void* memAlloc(u32);
    void memFree(void*);
    static MtAllocator* getAllocator();
public:
    MtFloat3A normal;  // offset: 0x0
    f32 dist;  // offset: 0xc
};

class MtPlaneXZ
{
public:
    MtPlaneXZ();
    MtPlaneXZ(const MtVector3&);
    MtPlaneXZ(f32 PlaneHeight);
    void initialize(const MtVector3&);
    void initialize(f32 PlaneHeight);
    MtVector3 getNormal() const;
    const MtVector3& getNormalFast() const;
    f32 getDist() const;
    static f32 calcDotWithNormal(const MtVector3& p);
    static f32 calcDotWithNormalMirror(const MtVector3& p);
    void trace() const;
    void traceByWarning() const;
    void traceByError() const;
    void debugDraw(MtColor color, bool ztest, f32 dirLen, u32 div) const;
    bool isSetIllegalValue() const;
    static void* operator new(size_t);
    static void* operator new[](size_t);
    static void operator delete(void*);
    static void operator delete[](void*);
    static void* operator new(size_t, void*);
    static void* operator new[](size_t, void*);
    void* memAlloc(u32);
    void memFree(void*);
    static MtAllocator* getAllocator();
public:
    f32 dist;  // offset: 0x0
};

class MtRay
{
public:
    MtRay();
    MtRay(const MtRay& r);
    MtRay(const MtVector3& ifrom, const MtVector3& idirNormalized);
    void initialize(const MtVector3& ifrom, const MtVector3& idir_normalized);
    void setPickRay(const MtPoint& scr_pos, const MtMatrix& matModelView, const MtMatrix& matProj, const MtRect& viewport);
    MtVector3 getDir() const;
    MtVector3 getPos(const f32 t) const;
    MtVector3 getPos(const MtVector3&) const;
    MtRay operator-() const;
    MtRay& operator=(const MtRay& ray);
    void trace() const;
    void traceByWarning() const;
    void traceByError() const;
    void debugDraw(MtColor color, bool ztest, f32 dirLen, u32 div) const;
    bool isSetIllegalValue() const;
    static void* operator new(size_t);
    static void* operator new[](size_t sz);
    static void operator delete(void*);
    static void operator delete[](void* padr);
    static void* operator new(size_t, void*);
    static void* operator new[](size_t, void*);
    void* memAlloc(u32);
    void memFree(void*);
    static MtAllocator* getAllocator();
public:
    MtVector3 from;  // offset: 0x0
    MtVector3 dir;  // offset: 0x10
};

class alignas(8) MtRayY
{
public:
    MtRayY();
    MtRayY(const MtRayY& r);
    MtRayY(const MtVector3& ifrom, f32 Direction);
    void initialize(const MtRayY& r);
    void initialize(const MtVector3& ifrom, f32 Direction);
    MtVector3 getDir() const;
    MtVector3 getPos(const f32 t) const;
    const MtVector3& getFrom() const;
    MtRayY operator-() const;
    MtRay convertRay(const MtMatrix* pTransformMatrix) const;
    void convertRay(MtRay& rayOutput, const MtMatrix* pTransformMatrix) const;
    MtRayY& operator=(const MtRayY& ray);
    void trace() const;
    void traceByWarning() const;
    void traceByError() const;
    void debugDraw(MtColor color, bool ztest, f32 dirLen, u32 div) const;
    bool isSetIllegalValue() const;
    static void* operator new(size_t);
    static void* operator new[](size_t);
    static void operator delete(void*);
    static void operator delete[](void*);
    static void* operator new(size_t, void*);
    static void* operator new[](size_t, void*);
    void* memAlloc(u32);
    void memFree(void*);
    static MtAllocator* getAllocator();
public:
    MtFloat3 from;  // offset: 0x0
    f32 dir;  // offset: 0xc
};

class alignas(16) MtRect3D
{
public:
    void initialize(const MtVector3& _normal, const MtVector3& _center, const MtVector2& _size);
    MtVector3 getVertexLT() const;
    MtVector3 getVertexLB() const;
    MtVector3 getVertexRT() const;
    MtVector3 getVertexRB() const;
    MtVector3 getEdgeDirectionLR() const;
    MtVector3 getEdgeDirectionTB() const;
    f32 getEdgeLengthLR() const;
    f32 getEdgeLengthTB() const;
    MtVector3 getEdgeNormalizedDirectionLR() const;
    MtVector3 getEdgeNormalizedDirectionTB() const;
    const MtVector3& getNormal() const;
    MtPlane getPlane() const;
    MtTriangle getTriangle0() const;
    MtTriangle getTriangle1() const;
    MtCollisionUtil::MtRect3DC convertRect3DCollision() const;
    const MtVector3& getCenter() const;
    const MtVector2 getSize() const;
    void trace() const;
    void traceByWarning() const;
    void traceByError() const;
    void debugDraw(MtColor color, bool ztest, f32 NormalLength) const;
    static void* operator new(size_t);
    static void* operator new[](size_t);
    static void operator delete(void*);
    static void operator delete[](void*);
    static void* operator new(size_t, void*);
    static void* operator new[](size_t, void*);
    void* memAlloc(u32);
    void memFree(void*);
    static MtAllocator* getAllocator();
protected:
    MtFloat3 normal;  // offset: 0x0
    f32 sizeW;  // offset: 0xc
    MtFloat3 center;  // offset: 0x10
    f32 sizeH;  // offset: 0x1c
};

class alignas(16) MtRect3D_XZ
{
public:
    void initialize(const MtVector2& center, const MtVector2& size, f32 _Height);
    void initialize(f32 l, f32 t, f32 r, f32 b, f32 _height);
    MtVector3 getSupport(const MtVector3& v) const;
    MtVector3 getSupportConst(const MtVector3& v) const;
    MtVector3 getInternalPos() const;
    operator MtVector2 *();
    operator const MtVector2 *() const;
    f32 getLeft() const;
    void setLeft(f32);
    f32 getTop() const;
    void setTop(f32);
    f32 getRight() const;
    void setRight(f32);
    f32 getBottom() const;
    void setBottom(f32);
    f32 getHeight() const;
    void setHeight(f32);
    const MtVector2& getLT() const;
    void setLT(const MtVector2&);
    const MtVector2& getLB() const;
    void setLB(const MtVector2&);
    const MtVector2& getRT() const;
    void setRT(const MtVector2&);
    const MtVector2& getRB() const;
    void setRB(const MtVector2&);
    MtVector3 getVertex3D_LT() const;
    MtVector3 getVertex3D_LB() const;
    MtVector3 getVertex3D_RT() const;
    MtVector3 getVertex3D_RB() const;
    const MtVector3& getNormal() const;
    MtPlane getPlane() const;
    MtTriangle getTriangle0() const;
    MtTriangle getTriangle1() const;
    MtVector2 getCenter() const;
    MtVector2 getSize() const;
    void trace() const;
    void traceByWarning() const;
    void traceByError() const;
    void debugDraw(MtColor color, bool ztest, f32 NormalLength) const;
    static void* operator new(size_t);
    static void* operator new[](size_t);
    static void operator delete(void*);
    static void operator delete[](void*);
    static void* operator new(size_t, void*);
    static void* operator new[](size_t, void*);
    void* memAlloc(u32);
    void memFree(void*);
    static MtAllocator* getAllocator();
protected:
    MtVector2 lt;  // offset: 0x0
    MtVector2 lb;  // offset: 0x8
    MtVector2 rt;  // offset: 0x10
    MtVector2 rb;  // offset: 0x18
    f32 height;  // offset: 0x20
};

class alignas(16) MtSphere
{
public:
    MtSphere();
    MtSphere(const MtVector3& ipos, f32 ir);
    MtSphere(const f32 ix, const f32 iy, const f32 iz, const f32 ir);
    MtSphere(const MtVector3*, const u32);
    void initialize(const MtVector3& ipos, const f32 ir);
    void initialize(const MtVector3&, const MtVector3&);
    void setPos(const MtVector3& ipos);
    void setRadius(f32 radius);
    void getBoundingAABB(MtAABB& aabb) const;
    void getBoundingSphere(MtSphere& sphere) const;
    MtVector3 getPos() const;
    const MtVector3& getPosFast() const;
    f32 getRadius() const;
    f32 getRadiusByFloat() const;
    MtVector3 getRadiusByVector3() const;
    MtVector4 getRadiusByVector4() const;
    MtVector3 getSupport(const MtVector3& v) const;
    MtVector3 getSupportConst(const MtVector3& v) const;
    MtVector3 getInternalPos() const;
    MtSphere transform(const MtMatrix& mat) const;
    MtSphere transformPos(const MtMatrix& mat) const;
    MtSphere transformCoord(const MtMatrix&) const;
    bool isDegeneracy() const;
    MtSphere& operator=(const MtVector3&);
    MtSphere& operator=(const MtSphere& s);
    MtSphere operator+(const MtVector3& add) const;
    MtSphere& operator+=(const MtVector3& add);
    MtSphere operator-(const MtVector3& sub) const;
    MtSphere& operator-=(const MtVector3&);
    MtSphere& operator*=(const f32 scale);
    MtSphere operator*(const f32) const;
    void trace() const;
    void traceByWarning() const;
    void traceByError() const;
    void debugDraw(MtColor color, bool ztest, u32 div) const;
    bool isSetIllegalValue() const;
    static void* operator new(size_t);
    static void* operator new[](size_t sz);
    static void operator delete(void*);
    static void operator delete[](void* padr);
    static void* operator new(size_t, void*);
    static void* operator new[](size_t, void*);
    void* memAlloc(u32);
    void memFree(void*);
    static MtAllocator* getAllocator();
public:
    MtFloat3A pos;  // offset: 0x0
    f32 r;  // offset: 0xc
};

class alignas(16) MtTorus
{
public:
    MtTorus();
    MtTorus(const MtVector3& ipos, const MtVector3& iaxis, const f32 ir, const f32 icr);
public:
    MtFloat3A pos;  // offset: 0x0
    f32 r;  // offset: 0xc
    MtFloat3A axis;  // offset: 0x10
    f32 cr;  // offset: 0x1c
};

class MtTriangle
{
public:
    MtTriangle();
    MtTriangle(const MtVector3& ip0, const MtVector3& ip1, const MtVector3& ip2);
    void initialize(const MtVector3& ip0, const MtVector3& ip1, const MtVector3& ip2);
    void getBoundingAABB(MtAABB& aabb) const;
    void getBoundingSphere(MtSphere& sphere) const;
    const MtVector3 getNormal() const;
    const MtVector3 getNormalFast() const;
    const MtVector3 getNormalReverse() const;
    const MtVector3 getNormalReverseFast() const;
    const MtVector3& getVertex(const u32) const;
    bool getVertexFromVID(MtVector3& vertex_out, const u32 vid) const;
    void getEdge(MtLineSegment& edge_out, u32 pt0, u32 pt1) const;
    void getEdge(MtLineSegment& edge_out, u32 EdgeID) const;
    bool getEdgeFromVID(MtLineSegment& edge_out, u32 vid) const;
    bool getEdgeFromVertexVID(MtLineSegment&, MtLineSegment&, u32) const;
    bool getNearestEdgeFromUVW(MtLineSegment& edge_out, MtVector3& NoEdgeVtxOut, u32 vid, f32 u, f32 v, f32 w) const;
    MtVector3 getPos(f32, f32, f32) const;
    MtVector3 getPos(const MtVector3& uvw) const;
    MtVector3 getCenterOfGravity() const;
    bool isDegeneracy() const;
    u32 getDegeneracyType(bool FlgDegenerateFoundEnd) const;
    MtVector3 getSupport(const MtVector3& v) const;
    MtVector3 getSupportConst(const MtVector3& v) const;
    MtVector3 getInternalPos() const;
    MtTriangle transform(const MtMatrix& matrix) const;
    MtTriangle transformCoord(const MtMatrix&) const;
    MtTriangle& operator=(const MtTriangle& tri);
    MtTriangle operator+(const MtVector3& s) const;
    MtTriangle& operator+=(const MtVector3& s);
    MtTriangle operator-(const MtVector3& s) const;
    MtTriangle& operator-=(const MtVector3&);
    MtTriangle& operator*=(const f32 scale);
    MtTriangle operator*(const f32) const;
    operator MtVector3 *();
    operator const MtVector3 *() const;
    void trace() const;
    void traceByWarning() const;
    void traceByError() const;
    void debugDraw(MtColor color, bool ztest) const;
    bool isSetIllegalValue() const;
    static void* operator new(size_t);
    static void* operator new[](size_t sz);
    static void operator delete(void*);
    static void operator delete[](void* padr);
    static void* operator new(size_t, void*);
    static void* operator new[](size_t, void*);
    void* memAlloc(u32);
    void memFree(void*);
    static MtAllocator* getAllocator();
public:
    MtVector3 p0;  // offset: 0x0
    MtVector3 p1;  // offset: 0x10
    MtVector3 p2;  // offset: 0x20
    static const f32 MAX_EDGE_LENGTH;
    static const u32 DEGENERACY_NONE = 0;
    static const u32 DEGENERACY_EDGE_TOO_LONG = 1;
    static const u32 DEGENERACY_EDGE_TOO_SHORT = 2;
    static const u32 DEGENERACY_POINT = 4;
    static const u32 DEGENERACY_LINE = 8;
    static const u32 DEGENERACY_OVERFLOW = 16;
};

class MtFrustum
{
    friend class cConeVolume;
public:
    enum HIT_TYPE
    {
        HIT_OUTSIDE = 0,
        HIT_INSIDE = 1,
        HIT_INTERSECT = 2,
    };
    enum PLANE_TYPE
    {
        PLANE_BOTTOM = 0,
        PLANE_TOP = 1,
        PLANE_LEFT = 2,
        PLANE_RIGHT = 3,
        PLANE_NEAR = 4,
        PLANE_FAR = 5,
    };
public:
    MtFrustum();
    MtFrustum(f32 fov, f32 aspect_ratio, f32 nearz, f32 farz);
    MtFrustum(f32 fov, f32 aspect_ratio, f32 nearz);
    MtFrustum(MtPlane* plane);
    void transform(const MtMatrix& mat);
    u32 getPlaneNum() const;
    MtPlane getPlane(u32 index) const;
    HIT_TYPE isIntersect(const MtVector3& pos) const;
    HIT_TYPE isIntersect(const MtVector3& pos, f32 radius) const;
    HIT_TYPE isIntersect(const MtSphere& sphere) const;
    HIT_TYPE isIntersect(const MtAABB& aabb) const;
    HIT_TYPE isIntersect(const MtOBB& obb) const;
    static void* operator new(size_t);
    static void* operator new[](size_t);
    static void operator delete(void*);
    static void operator delete[](void*);
    static void* operator new(size_t, void*);
    static void* operator new[](size_t, void*);
    void* memAlloc(u32);
    void memFree(void*);
    static MtAllocator* getAllocator();
protected:
    void init(f32 fov, f32 aspect_ratio, f32 nearz, f32 farz);
protected:
    MtPlane planes[6];  // offset: 0x0
    bool infinite;  // offset: 0x60
};

inline MtCapsule& MtCapsule::operator=(const MtCapsule& capsule) {
    this->p0 = capsule.p0;
    this->p1 = capsule.p1;
    this->r = capsule.r;
    return *this;
}

inline MtOBB& MtOBB::operator=(const MtOBB& obb) {
    this->extent = obb.extent;
    this->coord = obb.coord;
    return *this;
}

inline MtRay& MtRay::operator=(const MtRay& ray) {
    this->from = ray.from;
    this->dir = ray.dir;
    return *this;
}

inline MtRay::MtRay(const MtRay& r) {
    this->from = r.from;
    this->dir = r.dir;
}

inline MtRayY& MtRayY::operator=(const MtRayY& ray) {
    this->from = ray.from;
    this->dir = ray.dir;
    return *this;
}

inline MtRayY::MtRayY(const MtRayY& r) {
    this->from = r.from;
    this->dir = r.dir;
}

inline MtLine& MtLine::operator=(const MtLine& _line) {
    this->from = _line.from;
    this->dir = _line.dir;
    return *this;
}

inline MtLine::MtLine(const MtLine& l) {
    this->from = l.from;
    this->dir = l.dir;
}

inline MtLineSegment& MtLineSegment::operator=(const MtLineSegment& _ls) {
    this->p0 = _ls.p0;
    this->p1 = _ls.p1;
    return *this;
}

inline MtLineSegment::MtLineSegment(const MtLineSegment& ls) {
    this->p0 = ls.p0;
    this->p1 = ls.p1;
}

inline const MtPlane& MtPlane::operator=(const MtPlane& plane) {
    this->normal = plane.normal;
    this->dist = plane.dist;
    return *this;
}

inline MtTriangle& MtTriangle::operator=(const MtTriangle& tri) {
    this->p0 = tri.p0;
    this->p1 = tri.p1;
    this->p2 = tri.p2;
    return *this;
}

inline MtAABB::MtAABB() {
}

inline MtAABB4::MtAABB4() {
}

inline MtCapsule::MtCapsule() {
}

inline MtCylinder::MtCylinder() {
}

inline MtAABB::MtAABB(const MtVector3& imin, const MtVector3& imax)
    : minpos(imin), maxpos(imax) {
}

inline MtAABB& MtAABB::operator=(const MtAABB& aabb) {
    this->minpos = aabb.minpos;
    this->maxpos = aabb.maxpos;
    return *this;
}

inline void MtAABB::inflate(const MtVector3& v) {
    this->minpos = this->minpos.minimize(v);
    this->maxpos = this->maxpos.maximize(v);
}

inline MtCone::MtCone() {
}

inline MtFrustum::MtFrustum() {
}

inline MtLineSegment::MtLineSegment() {
}

inline MtVector3 MtLineSegment::getPos(const f32 t) const {
    return p0 + (p1 - p0).normalizeFast() * t;
}

inline MtLineSegment4::MtLineSegment4() {
}

inline MtOBB::MtOBB() {
}

inline MtPlane::MtPlane() {
}

inline MtPlaneXZ::MtPlaneXZ() {
}

inline MtRayY::MtRayY() {
}

inline MtSphere::MtSphere() {
}

inline MtTorus::MtTorus() {
}

inline MtTriangle::MtTriangle() {
}

inline MtTriangle::MtTriangle(const MtVector3& ip0, const MtVector3& ip1, const MtVector3& ip2)
    : p0(ip0), p1(ip1), p2(ip2) {}

inline bool MtTriangle::isDegeneracy() const {
    if (1.1920929e-7f > ((((this->p1.x - this->p0.x) * (this->p1.x - this->p0.x)) + ((this->p1.y - this->p0.y) * (this->p1.y - this->p0.y))) + ((this->p1.z - this->p0.z) * (this->p1.z - this->p0.z)))) {
        return true;
    } else {
        if (1.1920929e-7f > ((((this->p2.x - this->p1.x) * (this->p2.x - this->p1.x)) + ((this->p2.y - this->p1.y) * (this->p2.y - this->p1.y))) + ((this->p2.z - this->p1.z) * (this->p2.z - this->p1.z)))) {
            return true;
        } else {
            if (1.1920929e-7f > ((((this->p0.x - this->p2.x) * (this->p0.x - this->p2.x)) + ((this->p0.y - this->p2.y) * (this->p0.y - this->p2.y))) + ((this->p0.z - this->p2.z) * (this->p0.z - this->p2.z)))) {
                return true;
            } else {
                if (::__builtin_fabsf(((((this->p1.x - this->p0.x) * (1.0f / ::__builtin_sqrtf((((this->p1.x - this->p0.x) * (this->p1.x - this->p0.x)) + ((this->p1.y - this->p0.y) * (this->p1.y - this->p0.y))) + ((this->p1.z - this->p0.z) * (this->p1.z - this->p0.z))))) * ((this->p2.x - this->p1.x) * (1.0f / ::__builtin_sqrtf((((this->p2.x - this->p1.x) * (this->p2.x - this->p1.x)) + ((this->p2.y - this->p1.y) * (this->p2.y - this->p1.y))) + ((this->p2.z - this->p1.z) * (this->p2.z - this->p1.z)))))) + (((this->p1.y - this->p0.y) * (1.0f / ::__builtin_sqrtf((((this->p1.x - this->p0.x) * (this->p1.x - this->p0.x)) + ((this->p1.y - this->p0.y) * (this->p1.y - this->p0.y))) + ((this->p1.z - this->p0.z) * (this->p1.z - this->p0.z))))) * ((this->p2.y - this->p1.y) * (1.0f / ::__builtin_sqrtf((((this->p2.x - this->p1.x) * (this->p2.x - this->p1.x)) + ((this->p2.y - this->p1.y) * (this->p2.y - this->p1.y))) + ((this->p2.z - this->p1.z) * (this->p2.z - this->p1.z))))))) + (((this->p1.z - this->p0.z) * (1.0f / ::__builtin_sqrtf((((this->p1.x - this->p0.x) * (this->p1.x - this->p0.x)) + ((this->p1.y - this->p0.y) * (this->p1.y - this->p0.y))) + ((this->p1.z - this->p0.z) * (this->p1.z - this->p0.z))))) * ((this->p2.z - this->p1.z) * (1.0f / ::__builtin_sqrtf((((this->p2.x - this->p1.x) * (this->p2.x - this->p1.x)) + ((this->p2.y - this->p1.y) * (this->p2.y - this->p1.y))) + ((this->p2.z - this->p1.z) * (this->p2.z - this->p1.z))))))) >= 0.9999999f) {
                    return true;
                } else {
                    return 0.0001f > ((((((this->p1.x - this->p0.x) * (this->p2.z - this->p0.z)) - ((this->p1.z - this->p0.z) * (this->p2.x - this->p0.x))) * (((this->p1.x - this->p0.x) * (this->p2.z - this->p0.z)) - ((this->p1.z - this->p0.z) * (this->p2.x - this->p0.x)))) + ((((this->p1.z - this->p0.z) * (this->p2.y - this->p0.y)) - ((this->p1.y - this->p0.y) * (this->p2.z - this->p0.z))) * (((this->p1.z - this->p0.z) * (this->p2.y - this->p0.y)) - ((this->p1.y - this->p0.y) * (this->p2.z - this->p0.z))))) + ((((this->p1.y - this->p0.y) * (this->p2.x - this->p0.x)) - ((this->p1.x - this->p0.x) * (this->p2.y - this->p0.y))) * (((this->p1.y - this->p0.y) * (this->p2.x - this->p0.x)) - ((this->p1.x - this->p0.x) * (this->p2.y - this->p0.y)))));
                }
            }
        }
    }
}

#include <algorithm>
#include <math.h>
#include <xmmintrin.h>
inline MtAABB::MtAABB(const MtVector3* pvertex_list, u32 vertex_num) {
    // unproven
    minpos = MtVector3::Max;
    maxpos = MtVector3::Min;
    for (u32 i = 0; i < vertex_num; i++) {
        MtVector3 v = pvertex_list[i];
        *this = MtAABB(minpos.minimize(v), maxpos.maximize(v));
    }
}

inline void MtAABB::convertOBB(MtOBB& dest) const {
    dest.extent = getExtent();
    dest.coord.setTranslate(getCenter());
}

inline void MtAABB::getCandidateSurfaceAABB(const MtVector3& dir, MtVector3* SurfaceNormals, MtVector3& SurfaceDist) const {
    const MtVector3 axisX = MtVector3::AxisX;
    const MtVector3 axisY = MtVector3::AxisY;
    const MtVector3 axisZ = MtVector3::AxisZ;
    if (dir.x < 0.0f) {
        SurfaceNormals[0] = -axisX;
        SurfaceDist.x = minpos.x;
    } else {
        SurfaceNormals[0] = axisX;
        SurfaceDist.x = -maxpos.x;
    }
    if (dir.y < 0.0f) {
        SurfaceNormals[1] = -axisY;
        SurfaceDist.y = minpos.y;
    } else {
        SurfaceNormals[1] = axisY;
        SurfaceDist.y = -maxpos.y;
    }
    if (dir.z < 0.0f) {
        SurfaceNormals[2] = -axisZ;
        SurfaceDist.z = minpos.z;
    } else {
        SurfaceNormals[2] = axisZ;
        SurfaceDist.z = -maxpos.z;
    }
}

inline MtVector3 MtAABB::getCenter() const {
    // unproven
    const MtVector3 sum = minpos + maxpos;
    return MtVector3(sum.x * 0.5f, sum.y * 0.5f, sum.z * 0.5f);
}

inline MtVector3 MtAABB::getExtent() const {
    // unproven
    const MtVector3 sum = maxpos + minpos;
    return maxpos - MtVector3(sum.x * 0.5f, sum.y * 0.5f, sum.z * 0.5f);
}

inline MtAABB MtAABB::getInflateAABB(const MtAABB& plus) const {
    return MtAABB(minpos.minimize(plus.minpos), maxpos.maximize(plus.maxpos));
}

inline MtVector3 MtAABB::getInternalPos() const {
    // unproven
    return (minpos + maxpos) * 0.5f;
}

inline MtAABB MtAABB::getMergeAABB(const MtAABB& aabbA, const MtAABB& aabbB) {
    return MtAABB(aabbA.minpos.minimize(aabbB.minpos), aabbA.maxpos.maximize(aabbB.maxpos));
}

inline MtVector3 MtAABB::getSize() const {
    return maxpos - minpos;
}

inline MtVector3 MtAABB::getSupport(const MtVector3& v) const {
    MtVector3 support = minpos;
    if (v.x > 0.0f) {
        support.x = maxpos.x;
    }
    if (v.y > 0.0f) {
        support.y = maxpos.y;
    }
    if (v.z > 0.0f) {
        support.z = maxpos.z;
    }
    return support;
}

inline MtVector3 MtAABB::getSupportConst(const MtVector3& v) const {
    MtVector3 result = minpos;
    if (v.x > 0.0f) {
        result.x = maxpos.x;
    }
    if (v.y > 0.0f) {
        result.y = maxpos.y;
    }
    if (v.z > 0.0f) {
        result.z = maxpos.z;
    }
    return result;
}

inline void MtAABB::getVertex(MtVector3* v) const {
    v[0] = minpos;
    v[1] = MtVector3(minpos.x, minpos.y, maxpos.z);
    v[2] = MtVector3(maxpos.x, minpos.y, maxpos.z);
    v[3] = MtVector3(maxpos.x, minpos.y, minpos.z);
    v[4] = MtVector3(minpos.x, maxpos.y, minpos.z);
    v[5] = MtVector3(minpos.x, maxpos.y, maxpos.z);
    v[6] = maxpos;
    v[7] = MtVector3(maxpos.x, maxpos.y, minpos.z);
}

inline void MtAABB::inflate(const MtAABB& a) {
    // unproven
    minpos = minpos.minimize(a.minpos);
    maxpos = maxpos.maximize(a.maxpos);
}

inline void MtAABB::initialize(const MtVector3& _min, const MtVector3& _max) {
    // unproven
    minpos = _min;
    maxpos = _max;
}

inline MtAABB MtAABB::operator+(const MtVector3& s) const {
    // unproven
    return MtAABB(minpos + s, maxpos + s);
}

inline MtAABB& MtAABB::operator+=(const MtVector3& s) {
    // unproven
    minpos += s;
    maxpos += s;
    return *this;
}

inline MtAABB MtAABB::operator-(const MtVector3& s) const {
    // unproven
    return MtAABB(minpos - s, maxpos - s);
}

inline MtAABB& MtAABB::operator-=(const MtVector3& s) {
    // unproven
    minpos -= s;
    maxpos -= s;
    return *this;
}

inline bool MtAABB::operator==(const MtAABB& other) const {
    // unproven
    return minpos == other.minpos && maxpos == other.maxpos;
}

inline void MtAABB::setEmpty() {
    // unproven
    minpos = MtVector3::Max;
    maxpos = MtVector3::Min;
}

inline MtAABB MtAABB4::getAABB(u32 id) const {
    MtAABB aabb;
    aabb.minpos = minpos4.getColumn(id);
    aabb.maxpos = maxpos4.getColumn(id);
    return aabb;
}

inline void MtAABB4::getBoundingAABB(MtAABB& aabb) const {
    aabb.minpos.x = minpos4.x.getMinElement();
    aabb.minpos.y = minpos4.y.getMinElement();
    aabb.minpos.z = minpos4.z.getMinElement();
    aabb.maxpos.x = maxpos4.x.getMaxElement();
    aabb.maxpos.y = maxpos4.y.getMaxElement();
    aabb.maxpos.z = maxpos4.z.getMaxElement();
}

inline void MtAABB4::getBoundingSphere(MtSphere& sphere) const {
    MtVector3 minpos(minpos4.x.getMinElement(), minpos4.y.getMinElement(), minpos4.z.getMinElement());
    MtVector3 maxpos(maxpos4.x.getMaxElement(), maxpos4.y.getMaxElement(), maxpos4.z.getMaxElement());
    MtVector3 center = (minpos + maxpos) * 0.5f;
    sphere.pos = center;
    sphere.r = (maxpos - center).length();
}

inline MtCapsule::MtCapsule(const MtVector3& ip0, const MtVector3& ip1, const f32 ir) {
    // unproven
    p0 = ip0;
    p1 = ip1;
    r = ir;
}

inline const MtLineSegment& MtCapsule::getAxisFast() const {
    return *reinterpret_cast<const MtLineSegment*>(this);
}

inline void MtCapsule::getBoundingAABB(MtAABB& aabb) const {
    aabb.minpos = p0.minimize(p1);
    aabb.maxpos = p0.maximize(p1);
    aabb.minpos -= r;
    aabb.maxpos += r;
}

inline void MtCapsule::getBoundingSphere(MtSphere& sphere) const {
    const MtVector3 axis = p1 - p0;
    sphere.pos = p0 + axis * 0.5f;
    sphere.r = r + axis.length() * 0.5f;
}

inline MtVector3 MtCapsule::getRadiusByVector3() const {
    return MtVector3(r, r, r);
}

inline MtSphere MtCapsule::getSpherePoint0() const {
    return MtSphere(p0, r);
}

inline MtSphere MtCapsule::getSpherePoint1() const {
    return MtSphere(p1, r);
}

inline MtVector3 MtCapsule::getSupport(const MtVector3& v) const {
    MtVector3 p;
    if (v.innerProduct(p0) > v.innerProduct(p1)) {
        p = p0;
    } else {
        p = p1;
    }
    return v * r + p;
}

inline MtVector3 MtCapsule::getSupportConst(const MtVector3& v) const {
    // unproven
    return getSupport(v);
}

inline void MtCapsule::initialize(const MtVector3& ip0, const MtVector3& ip1, const f32 ir) {
    // unproven
    p0 = ip0;
    p1 = ip1;
    r = ir;
}

inline MtCapsule MtCapsule::operator+(const MtVector3& s) const {
    // unproven
    return MtCapsule(p0 + s, p1 + s, r);
}

inline MtCapsule& MtCapsule::operator+=(const MtVector3& s) {
    // unproven
    p0 += s;
    p1 += s;
    return *this;
}

inline MtCapsule MtCapsule::transformPos(const MtMatrix& mat) const {
    MtCapsule capsule;
    capsule.p0 = MtVector3(mat.m[0].x * p0.x + mat.m[1].x * p0.y + mat.m[2].x * p0.z + mat.m[3].x,
                           mat.m[0].y * p0.x + mat.m[1].y * p0.y + mat.m[2].y * p0.z + mat.m[3].y,
                           mat.m[0].z * p0.x + mat.m[1].z * p0.y + mat.m[2].z * p0.z + mat.m[3].z);
    capsule.p1 = MtVector3(mat.m[0].x * p1.x + mat.m[1].x * p1.y + mat.m[2].x * p1.z + mat.m[3].x,
                           mat.m[0].y * p1.x + mat.m[1].y * p1.y + mat.m[2].y * p1.z + mat.m[3].y,
                           mat.m[0].z * p1.x + mat.m[1].z * p1.y + mat.m[2].z * p1.z + mat.m[3].z);
    capsule.r = r;
    return capsule;
}

inline MtCylinder::MtCylinder(const MtCylinder& c) : p0(c.p0), p1(c.p1), r(c.r) {
    // unproven
}

inline MtCylinder::MtCylinder(const MtVector3& ip0, const MtVector3& ip1, const f32 ir) {
    p0 = ip0;
    p1 = ip1;
    r = ir;
}

inline MtCylinder::MtCylinder(const MtVector3& ip0, const f32 ir, const f32 ih) : p0(ip0), p1(ip0 + MtVector3(0.0f, ih, 0.0f)), r(ir) {
}

inline const MtLineSegment& MtCylinder::getAxisFast() const {
    return *reinterpret_cast<const MtLineSegment*>(this);
}

inline void MtCylinder::getBoundingSphere(MtSphere& sphere) const {
    const MtVector3 PosV0 = p0;
    const MtVector3 PosV1 = p1;
    const MtVector3 axis = PosV1 - PosV0;
    sphere.pos = PosV0 + axis * 0.5f;
    sphere.r = r + axis.length() * 0.5f;
}

inline MtVector3 MtCylinder::getInternalPos() const {
    // unproven
    return p0 + (p1 - p0) * 0.5f;
}

inline MtVector3 MtCylinder::getSupport(const MtVector3& v) const {
    // unproven
    f32 d0 = v.innerProduct(p0);
    f32 d1 = v.innerProduct(p1);
    MtVector3 p;
    if (d0 > d1) {
        p = p0;
    } else {
        p = p1;
    }
    MtVector3 a = (p1 - p0).normalize();
    a = v - a * a.innerProduct(v);
    return p + a.normalize() * r;
}

inline MtVector3 MtCylinder::getSupportConst(const MtVector3& v) const {
    // unproven
    return getSupport(v);
}

inline MtCylinder MtCylinder::operator+(const MtVector3& s) const {
    // unproven
    return MtCylinder(p0 + s, p1 + s, r);
}

inline MtCylinder& MtCylinder::operator+=(const MtVector3& s) {
    // unproven
    p0 = p0 + s;
    p1 = p1 + s;
    return *this;
}

inline MtLine::MtLine() {
    // unproven
}

inline MtLine::MtLine(const MtVector3& start, const MtVector3& end) {
    initialize(start, end);
}

inline MtVector3 MtLine::getPos(const f32 t) const {
    return from + dir * t;
}

inline void MtLine::initialize(const MtVector3& start, const MtVector3& end) {
    // unproven
    from = start;
    dir = (end - start).normalizeFast();
}

inline void MtLine::initialize2(const MtVector3& start, const MtVector3& dirNormalized) {
    from = start;
    dir = dirNormalized;
}

inline MtLineSegment::MtLineSegment(const MtVector3& start, const MtVector3& end) {
    p0 = start;
    p1 = end;
}

inline void MtLineSegment::getBoundingAABB(MtAABB& aabb) const {
    aabb.minpos = p0.minimize(p1);
    aabb.maxpos = p0.maximize(p1);
}

inline MtVector3 MtLineSegment::getDir() const {
    return (p1 - p0).normalizeFast();
}

inline MtVector3 MtLineSegment::getDirNoNormalize() const {
    return p1 - p0;
}

inline MtVector3 MtLineSegment::getSupport(const MtVector3& v) const {
    return v.innerProduct(p0) > v.innerProduct(p1) ? p0 : p1;
}

inline void MtLineSegment::initialize(const MtVector3& start, const MtVector3& end) {
    // unproven
    p0 = start;
    p1 = end;
}

inline bool MtLineSegment::isDegeneracy(f32 epsilon) const {
    // unproven
    return (p1 - p0).lengthSq() < epsilon;
}

inline MtLineSegment::operator const MtVector3 *() const {
    // unproven
    return &p0;
}

inline MtLineSegment MtLineSegment::operator+(const MtVector3& s) const {
    // unproven
    return MtLineSegment(p0 + s, p1 + s);
}

inline MtLineSegment& MtLineSegment::operator+=(const MtVector3& s) {
    // unproven
    p0 += s;
    p1 += s;
    return *this;
}

inline MtLineSegment MtLineSegment::operator-(const MtVector3& s) const {
    // unproven
    return MtLineSegment(p0 - s, p1 - s);
}

inline MtLineSegment MtLineSegment::transform(const MtMatrix& matrix) const {
    // unproven
    return MtLineSegment(MtVector3(p0.transform(matrix)), MtVector3(p1.transform(matrix)));
}

inline MtOBB::MtOBB(const MtVector3& iextent, const MtMatrix& icoord) {
    // unproven
    initialize(iextent, icoord);
}

inline void MtOBB::getBoundingSphere(MtSphere& sphere) const {
    f32 ScaleSqMax = coord.m[0].lengthSq();
    const f32 ScaleSqY = coord.m[1].lengthSq();
    const f32 ScaleSqZ = coord.m[2].lengthSq();
    if (ScaleSqMax < ScaleSqY) {
        ScaleSqMax = ScaleSqY;
    }
    if (ScaleSqMax < ScaleSqZ) {
        ScaleSqMax = ScaleSqZ;
    }
    const f32 ScaleMax = sqrtf(ScaleSqMax);
    sphere = MtSphere(coord.pos(), ScaleMax * extent.length());
}

inline void MtOBB::getEdge(MtLineSegment* edge_out, MtVector3* v) const {
    edge_out[0].p0 = v[0];
    edge_out[0].p1 = v[3];
    edge_out[1].p0 = v[1];
    edge_out[1].p1 = v[2];
    edge_out[2].p0 = v[4];
    edge_out[2].p1 = v[7];
    edge_out[3].p0 = v[5];
    edge_out[3].p1 = v[6];
    edge_out[4].p0 = v[0];
    edge_out[4].p1 = v[4];
    edge_out[5].p0 = v[1];
    edge_out[5].p1 = v[5];
    edge_out[6].p0 = v[2];
    edge_out[6].p1 = v[6];
    edge_out[7].p0 = v[3];
    edge_out[7].p1 = v[7];
    edge_out[8].p0 = v[0];
    edge_out[8].p1 = v[1];
    edge_out[9].p0 = v[3];
    edge_out[9].p1 = v[2];
    edge_out[10].p0 = v[4];
    edge_out[10].p1 = v[5];
    edge_out[11].p0 = v[7];
    edge_out[11].p1 = v[6];
}

inline const MtVector3& MtOBB::getExtent() const {
    return extent;
}

inline MtVector3 MtOBB::getInternalPos() const {
    // unproven
    return MtVector3(coord.m[3].x, coord.m[3].y, coord.m[3].z);
}

inline const MtMatrix& MtOBB::getMatrix() const {
    return coord;
}

inline const MtVector3& MtOBB::getPos() const {
    // unproven
    return *reinterpret_cast<const MtVector3*>(&coord.m[3]);
}

inline MtVector3 MtOBB::getSupportConst(const MtVector3& v) const {
    MtVector3 vec = v;
    if (vec.lengthSq() == 0.0f) {
        vec = MtVector3(1.0f);
    }
    vec = vec.transformNormal(coord.inverse());
    MtVector3 p = extent;
    if (vec.x <= 0.0f) {
        p.x = -p.x;
    }
    if (vec.y <= 0.0f) {
        p.y = -p.y;
    }
    if (vec.z <= 0.0f) {
        p.z = -p.z;
    }
    p = MtVector3(p.transform(coord));
    return p;
}

inline void MtOBB::initialize(const MtVector3& _extent, const MtMatrix& _coord) {
    extent = _extent;
    coord = _coord;
}

inline MtOBB MtOBB::operator+(const MtVector3& s) const {
    // unproven
    MtOBB obb;
    obb.extent = extent;
    obb.coord = coord;
    obb.coord.m[3] += MtVector4(s, 0.0f);
    return obb;
}

inline MtOBB& MtOBB::operator+=(const MtVector3& s) {
    // unproven
    coord.m[3] += MtVector4(s, 0.0f);
    return *this;
}

inline MtOBB MtOBB::transformFast(const MtMatrix& matrix) const {
    return MtOBB(this->extent, this->coord * matrix);
}

inline MtPlane::MtPlane(const MtVector3& inormal, const MtVector3& p0) {
    const f32 product = p0.innerProduct(inormal);
    normal = inormal;
    dist = -product;
}

inline MtPlane::MtPlane(const MtVector3& inormal, f32 distance) {
    // unproven
    normal = inormal;
    dist = distance;
}

inline MtPlane::MtPlane(const MtVector3& p0, const MtVector3& p1, const MtVector3& p2) {
    const MtVector3 inormal = (p1 - p0).outerProduct(p2 - p0).normalize();
    normal = inormal;
    dist = -inormal.innerProduct(p0);
}

inline MtPlane::MtPlane(const MtVector4& iv) {
    normal.x = iv.x;
    normal.y = iv.y;
    normal.z = iv.z;
    dist = iv.w;
}

inline MtVector3 MtPlane::getDistByVector3() const {
    return MtVector3(dist, dist, dist);
}

inline MtVector3 MtPlane::getNormal() const {
    return normal;
}

inline const MtVector3& MtPlane::getNormalFast() const {
    return *reinterpret_cast<const MtVector3*>(&normal);
}

inline void MtPlane::initialize(const MtVector3& inormal, const MtVector3& p0) {
    // unproven
    const f32 product = p0.innerProduct(inormal);
    normal = inormal;
    dist = -product;
}

inline void MtPlane::initialize(const MtVector3& p0, const MtVector3& p1, const MtVector3& p2) {
    // unproven
    const MtVector3 v1 = p1 - p0;
    const MtVector3 v2 = p2 - p0;
    const MtVector3 n = v1.outerProduct(v2).normalize();
    normal = n;
    dist = -n.innerProduct(p0);
}

inline MtPlane::operator MtVector4() const {
    // unproven
    return MtVector4(normal, dist);
}

inline const MtVector3& MtPlaneXZ::getNormalFast() const {
    return MtVector3::AxisY;
}

inline MtRay::MtRay() {
    // unproven
}

inline MtRay::MtRay(const MtVector3& ifrom, const MtVector3& idirNormalized) : from(ifrom), dir(idirNormalized) {
    // unproven
}

inline MtVector3 MtRay::getPos(const f32 t) const {
    return from + dir * t;
}

inline MtRayY::MtRayY(const MtVector3& ifrom, f32 Direction) {
    initialize(ifrom, Direction);
}

inline MtRay MtRayY::convertRay(const MtMatrix* pTransformMatrix) const {
    // unproven
    MtRay result;
    convertRay(result, pTransformMatrix);
    return result;
}

inline void MtRayY::convertRay(MtRay& rayOutput, const MtMatrix* pTransformMatrix) const {
    // unproven
    if (pTransformMatrix != nullptr) {
        const MtMatrix& m = *pTransformMatrix;
        rayOutput.from = from;
        rayOutput.from = MtVector3(rayOutput.from.x * m.m[0].x + rayOutput.from.y * m.m[1].x + rayOutput.from.z * m.m[2].x + m.m[3].x,
                                   rayOutput.from.x * m.m[0].y + rayOutput.from.y * m.m[1].y + rayOutput.from.z * m.m[2].y + m.m[3].y,
                                   rayOutput.from.x * m.m[0].z + rayOutput.from.y * m.m[1].z + rayOutput.from.z * m.m[2].z + m.m[3].z);
        rayOutput.dir = MtVector3(m.m[1].x, m.m[1].y, m.m[1].z) * dir;
    }
}

inline MtVector3 MtRayY::getDir() const {
    return MtVector3(0.0f, dir, 0.0f);
}

inline const MtVector3& MtRayY::getFrom() const {
    return *reinterpret_cast<const MtVector3*>(&from);
}

inline MtVector3 MtRayY::getPos(const f32 t) const {
    // unproven
    return MtVector3(from.x, from.y + dir * t, from.z);
}

inline void MtRayY::initialize(const MtVector3& ifrom, f32 Direction) {
    this->from = ifrom;
    this->dir = Direction;
}

inline f32 MtRect3D_XZ::getBottom() const {
    // unproven
    return rb.y;
}

inline f32 MtRect3D_XZ::getLeft() const {
    // unproven
    return lt.x;
}

inline const MtVector3& MtRect3D_XZ::getNormal() const {
    return MtVector3::AxisY;
}

inline MtPlane MtRect3D_XZ::getPlane() const {
    return MtPlane(getNormal(), -height);
}

inline f32 MtRect3D_XZ::getRight() const {
    // unproven
    return rt.x;
}

inline MtVector3 MtRect3D_XZ::getSupport(const MtVector3& v) const {
    // unproven
    MtVector2 p = lt;
    if (v.x > 0.0f) {
        p.x = rt.x;
    }
    if (v.z > 0.0f) {
        p.y = rb.y;
    }
    return MtVector3(p.x, height, p.y);
}

inline MtVector3 MtRect3D_XZ::getSupportConst(const MtVector3& v) const {
    // unproven
    return getSupport(v);
}

inline f32 MtRect3D_XZ::getTop() const {
    // unproven
    return lt.y;
}

inline MtVector3 MtRect3D_XZ::getVertex3D_LB() const {
    return MtVector3(lb.x, height, lb.y);
}

inline MtVector3 MtRect3D_XZ::getVertex3D_LT() const {
    return MtVector3(lt.x, height, lt.y);
}

inline MtVector3 MtRect3D_XZ::getVertex3D_RB() const {
    return MtVector3(rb.x, height, rb.y);
}

inline MtVector3 MtRect3D_XZ::getVertex3D_RT() const {
    return MtVector3(rt.x, height, rt.y);
}

inline void MtRect3D_XZ::initialize(f32 l, f32 t, f32 r, f32 b, f32 _height) {
    lt.x = l;
    lt.y = t;
    lb.x = l;
    lb.y = b;
    rt.x = r;
    rt.y = t;
    rb.x = r;
    rb.y = b;
    height = _height;
}

inline MtSphere::MtSphere(const MtVector3& ipos, f32 ir) {
    pos.x = ipos.x;
    pos.y = ipos.y;
    pos.z = ipos.z;
    r = ir;
}

inline void MtSphere::getBoundingAABB(MtAABB& aabb) const {
    // unproven
    const f32 radius = r;
    aabb.minpos = getPosFast() - radius;
    aabb.maxpos = getPosFast() + radius;
}

inline MtVector3 MtSphere::getPos() const {
    // unproven
    return MtVector3(this->pos.x, this->pos.y, this->pos.z);
}

inline const MtVector3& MtSphere::getPosFast() const {
    return *reinterpret_cast<const MtVector3*>(&pos);
}

inline MtVector3 MtSphere::getSupport(const MtVector3& v) const {
    // unproven
    const MtVector3 spos = pos;
    const MtVector3 r4(r, r, r);
    MtVector4 ret;
    _mm_storeu_ps(&ret.x, _mm_add_ps(_mm_loadu_ps(&spos.x), _mm_mul_ps(_mm_loadu_ps(&v.x), _mm_loadu_ps(&r4.x))));
    return MtVector3(ret);
}

inline MtVector3 MtSphere::getSupportConst(const MtVector3& v) const {
    // unproven
    return getSupport(v);
}

inline void MtSphere::initialize(const MtVector3& ipos, const f32 ir) {
    pos = ipos;
    r = ir;
}

inline MtSphere MtSphere::operator+(const MtVector3& add) const {
    // unproven
    return MtSphere(this->getPos() + add, this->r);
}

inline MtSphere& MtSphere::operator+=(const MtVector3& add) {
    // unproven
    pos = getPosFast() + add;
    return *this;
}

inline MtSphere MtSphere::operator-(const MtVector3& sub) const {
    // unproven
    return MtSphere(getPos() - sub, r);
}

inline MtSphere& MtSphere::operator=(const MtSphere& s) {
    __builtin_memcpy(this, &s, sizeof(MtSphere));
    return *this;
}

inline void MtSphere::setPos(const MtVector3& ipos) {
    pos = ipos;
}

inline MtSphere MtSphere::transform(const MtMatrix& mat) const {
    // unproven
    const f32 x = mat.m[0].lengthSq();
    const f32 y = mat.m[1].lengthSq();
    const f32 z = mat.m[2].lengthSq();
    const f32& scale = x > y ? (z > x ? z : x) : (z > y ? z : y);
    const f32 length = sqrtf(scale);
    return MtSphere(MtVector3(mat.m[0] * pos.x + mat.m[1] * pos.y + mat.m[2] * pos.z + mat.m[3]), r * length);
}

inline MtSphere MtSphere::transformPos(const MtMatrix& mat) const {
    return MtSphere(MtVector3(mat.m[0] * pos.x + mat.m[1] * pos.y + mat.m[2] * pos.z + mat.m[3]), r);
}

inline void MtTriangle::getBoundingAABB(MtAABB& aabb) const {
    aabb.minpos = p0.minimize(p1);
    aabb.maxpos = p0.maximize(p1);
    aabb.minpos = aabb.minpos.minimize(p2);
    aabb.maxpos = aabb.maxpos.maximize(p2);
}

inline void MtTriangle::getEdge(MtLineSegment& edge_out, u32 pt0, u32 pt1) const {
    // unproven
    edge_out.p0 = (&p0)[pt0];
    edge_out.p1 = (&p0)[pt1];
}

inline bool MtTriangle::getEdgeFromVID(MtLineSegment& edge_out, u32 vid) const {
    switch (vid) {
    case 1:
        edge_out.p0 = p0;
        edge_out.p1 = p1;
        return true;
    case 2:
        edge_out.p0 = p2;
        edge_out.p1 = p0;
        return true;
    case 4:
        edge_out.p0 = p1;
        edge_out.p1 = p2;
        return true;
    }
    return false;
}

inline const MtVector3 MtTriangle::getNormal() const {
    return (p1 - p0).outerProduct(p2 - p0).normalize();
}

inline MtVector3 MtTriangle::getSupport(const MtVector3& v) const {
    // unproven
    MtVector3 vec = v;
    if (vec.lengthSq() == 0.0f) {
        vec = MtVector3(1.0f);
    }
    const f32 d0 = vec.innerProduct(p0);
    const f32 d1 = vec.innerProduct(p1);
    const f32 d2 = vec.innerProduct(p2);
    MtVector3 p;
    f32 max_d;
    if (d0 > d1) {
        p = p0;
        max_d = d0;
    } else {
        p = p1;
        max_d = d1;
    }
    if (d2 > max_d) {
        p = p2;
    }
    return p;
}

inline MtVector3 MtTriangle::getSupportConst(const MtVector3& v) const {
    // unproven
    return getSupport(v);
}

inline bool MtTriangle::getVertexFromVID(MtVector3& vertex_out, const u32 vid) const {
    switch (vid) {
    case 3:
        vertex_out = p0;
        return true;
    case 5:
        vertex_out = p1;
        return true;
    case 6:
        vertex_out = p2;
        return true;
    }
    return false;
}

inline void MtTriangle::initialize(const MtVector3& ip0, const MtVector3& ip1, const MtVector3& ip2) {
    p0 = ip0;
    p1 = ip1;
    p2 = ip2;
}

inline MtTriangle::operator MtVector3 *() {
    // unproven
    return &p0;
}

inline MtTriangle MtTriangle::operator+(const MtVector3& s) const {
    // unproven
    return MtTriangle(p0 + s, p1 + s, p2 + s);
}

inline MtTriangle& MtTriangle::operator+=(const MtVector3& s) {
    // unproven
    p0 += s;
    p1 += s;
    p2 += s;
    return *this;
}

inline MtTriangle MtTriangle::operator-(const MtVector3& s) const {
    // unproven
    return MtTriangle(p0 - s, p1 - s, p2 - s);
}

inline MtTriangle MtTriangle::transform(const MtMatrix& matrix) const {
    MtTriangle tri;
    tri.p0 = p0.transform(matrix);
    tri.p1 = p1.transform(matrix);
    tri.p2 = p2.transform(matrix);
    return tri;
}
