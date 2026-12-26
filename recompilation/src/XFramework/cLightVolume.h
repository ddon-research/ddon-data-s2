#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive3D.h"

// Forward declarations
class MtFrustum;
class MtMatrix;
class MtOBB;
class MtSphere;
class MtVector3;
class cDraw;
class uLight;

// Declarations
class cConeVolume;
class cConvexBoundingVolume;
class cLightVolume;
class cLightVolumeAxisAlingedBox;
class cLightVolumeCapsule;
class cLightVolumeCuboid;
class cLightVolumePoint;
class cLightVolumePolyhedron;
class cLightVolumeRectangle;
class cLightVolumeSpot;
class cSphereVolume;

// Type aliases from DWARF
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;

class cConvexBoundingVolume
{
public:
    virtual const MtMatrix& getMatrix() const = 0;  // vtable slot 0
    virtual void draw(cDraw*) const = 0;  // vtable slot 1
    virtual bool isIntersect(const MtOBB&) const = 0;  // vtable slot 2
protected:
    virtual ~cConvexBoundingVolume() {}
};

class cLightVolume
{
public:
    cLightVolume();
    virtual ~cLightVolume() {}
    virtual void update(uLight*) = 0;  // vtable slot 2
    void draw(cDraw* pdraw, uLight* light);
    static cLightVolume* CreateLightVolume(uLight* light);
    void beginCBLightVolumeReduce(cDraw* pdraw, f32 Disable);
    static void* operator new(size_t s);
    static void operator delete(void* padr);
    static void* operator new[](size_t s);
    static void operator delete[](void* padr);
private:
    virtual bool isCulling(cDraw* pdraw, uLight* light);  // vtable slot 3
    virtual void drawVolume(cDraw*, uLight*, bool) = 0;  // vtable slot 4
};

class cLightVolumePolyhedron : public cLightVolume
{
public:
    cLightVolumePolyhedron();
    virtual ~cLightVolumePolyhedron() {}
    virtual void update(uLight* light);  // vtable slot 2
protected:
    const MtOBB& getNearClipOBB(cDraw* pdraw);
private:
    virtual bool isCulling(cDraw* pdraw, uLight* light);  // vtable slot 3
    virtual void drawVolume(cDraw* pdraw, uLight* light, bool transparent);  // vtable slot 4
    virtual void updateWorldMatrix(uLight*) = 0;  // vtable slot 5
    virtual const MtMatrix& getMatrix() const = 0;  // vtable slot 6
    virtual bool isIntersectNearClip(cDraw*, uLight*) = 0;  // vtable slot 7
    virtual void drawPolyhedron(cDraw*) = 0;  // vtable slot 8
    void getZMinMax(f32& zmin, f32& zmax, const MtSphere& sphere, cDraw* pdraw);
private:
    MtOBB mNearClipOBB;  // offset: 0x10
};

class cLightVolumeRectangle : public cLightVolume
{
public:
    cLightVolumeRectangle();
    virtual ~cLightVolumeRectangle();
    virtual void update(uLight* light);  // vtable slot 2
private:
    virtual void drawVolume(cDraw* pdraw, uLight* light, bool transparent);  // vtable slot 4
};

class cSphereVolume : public cConvexBoundingVolume
{
    friend class cLightVolumePoint;
public:
    cSphereVolume();
    virtual ~cSphereVolume() {}
    virtual const MtMatrix& getMatrix() const;  // vtable slot 0
    virtual void draw(cDraw* pdraw) const;  // vtable slot 1
    virtual bool isIntersect(const MtOBB& obb) const;  // vtable slot 2
    void updateMatrix(const MtVector3& pos, f32 radius);
    static void* operator new(size_t s);
    static void operator delete(void* padr);
    static void* operator new[](size_t s);
    static void operator delete[](void* padr);
private:
    MtMatrix mMat;  // offset: 0x10
    MtSphere mSphere;  // offset: 0x50
};

class cConeVolume : public cConvexBoundingVolume
{
    friend class cLightVolumeSpot;
public:
    cConeVolume();
    virtual ~cConeVolume() {}
    virtual const MtMatrix& getMatrix() const;  // vtable slot 0
    virtual void draw(cDraw* pdraw) const;  // vtable slot 1
    virtual bool isIntersect(const MtOBB& obb) const;  // vtable slot 2
    void updateMatrix(const MtVector3& pos, const MtVector3& dir, f32 degCone, f32 distanceEnd);
    static void* operator new(size_t s);
    static void operator delete(void* padr);
    static void* operator new[](size_t s);
    static void operator delete[](void* padr);
private:
    MtMatrix mMat;  // offset: 0x10
    MtFrustum mFrustum;  // offset: 0x50
};

class cLightVolumeAxisAlingedBox : public cLightVolumePolyhedron
{
public:
    cLightVolumeAxisAlingedBox();
    virtual ~cLightVolumeAxisAlingedBox();
private:
    virtual void updateWorldMatrix(uLight* light);  // vtable slot 5
    virtual const MtMatrix& getMatrix() const;  // vtable slot 6
    virtual bool isIntersectNearClip(cDraw* pdraw, uLight* light);  // vtable slot 7
    virtual void drawPolyhedron(cDraw* pdraw);  // vtable slot 8
private:
    MtMatrix mWmat;  // offset: 0x60
};

class cLightVolumeCapsule : public cLightVolumePolyhedron
{
public:
    cLightVolumeCapsule();
    virtual ~cLightVolumeCapsule();
private:
    virtual void updateWorldMatrix(uLight* light);  // vtable slot 5
    virtual const MtMatrix& getMatrix() const;  // vtable slot 6
    virtual bool isIntersectNearClip(cDraw* pdraw, uLight* light);  // vtable slot 7
    virtual void drawPolyhedron(cDraw* pdraw);  // vtable slot 8
private:
    MtOBB mObb;  // offset: 0x60
    MtMatrix mWmat;  // offset: 0xb0
};

class cLightVolumeCuboid : public cLightVolumePolyhedron
{
public:
    cLightVolumeCuboid();
    virtual ~cLightVolumeCuboid();
private:
    virtual void updateWorldMatrix(uLight* light);  // vtable slot 5
    virtual const MtMatrix& getMatrix() const;  // vtable slot 6
    virtual bool isIntersectNearClip(cDraw* pdraw, uLight* light);  // vtable slot 7
    virtual void drawPolyhedron(cDraw* pdraw);  // vtable slot 8
private:
    MtOBB mObb;  // offset: 0x60
    MtMatrix mWmat;  // offset: 0xb0
};

class cLightVolumePoint : public cLightVolumePolyhedron
{
public:
    cLightVolumePoint();
    virtual ~cLightVolumePoint();
private:
    virtual void updateWorldMatrix(uLight* light);  // vtable slot 5
    virtual const MtMatrix& getMatrix() const;  // vtable slot 6
    virtual bool isIntersectNearClip(cDraw* pdraw, uLight* light);  // vtable slot 7
    virtual void drawPolyhedron(cDraw* pdraw);  // vtable slot 8
private:
    cSphereVolume mVolume;  // offset: 0x60
};

class cLightVolumeSpot : public cLightVolumePolyhedron
{
public:
    cLightVolumeSpot();
    virtual ~cLightVolumeSpot();
private:
    virtual void updateWorldMatrix(uLight* light);  // vtable slot 5
    virtual const MtMatrix& getMatrix() const;  // vtable slot 6
    virtual bool isIntersectNearClip(cDraw* pdraw, uLight* light);  // vtable slot 7
    virtual void drawPolyhedron(cDraw* pdraw);  // vtable slot 8
private:
    cConeVolume mVolume;  // offset: 0x60
};

inline cLightVolume::cLightVolume() {
}

inline cLightVolumeAxisAlingedBox::~cLightVolumeAxisAlingedBox() {
}

inline cLightVolumeCapsule::~cLightVolumeCapsule() {
}

inline cLightVolumeCuboid::~cLightVolumeCuboid() {
}

inline cLightVolumePoint::~cLightVolumePoint() {
}

inline cLightVolumeSpot::~cLightVolumeSpot() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "cUnit.h"

inline void cConeVolume::operator delete(void* padr) {
    ::MtMemoryAllocator::getAllocator(::cUnit::DTI)->memFree(padr);
}

inline void cSphereVolume::operator delete(void* padr) {
    ::MtMemoryAllocator::getAllocator(::cUnit::DTI)->memFree(padr);
}
