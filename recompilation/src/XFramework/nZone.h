#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "cDynamicBVHCollision.h"

#include <string.h>

// Forward declarations
class AreaHitShape;
class MtAABB;
class MtAllocator;
class MtArray;
class MtCapsule;
struct MtContact;
class MtCylinder;
class MtDTI;
class MtDataReader;
class MtDataWriter;
class MtGeomConvex;
class MtLineSegment;
class MtMatrix;
class MtOBB;
class MtObject;
class MtPropertyList;
class MtQuaternion;
class MtRay;
class MtSphere;
class MtTriangle;
class MtVector3;
class cSoundGeneratorListener;
class cSoundTriggerListener;
class cZoneContents;
class cZoneLayout;
class cZoneListenerEffectEFL;
namespace nCollisionUtil { struct LoadBuffer; }
class uSoundGenerator;
class uSoundTrigger;

// Declarations
namespace nZone { class ShapeInfoAABB; }
namespace nZone { class ShapeInfoArea; }
namespace nZone { class ShapeInfoBase; }
namespace nZone { class ShapeInfoCapsule; }
namespace nZone { class ShapeInfoCone; }
namespace nZone { class ShapeInfoCylinder; }
namespace nZone { class ShapeInfoGlobal; }
namespace nZone { class ShapeInfoLine; }
namespace nZone { class ShapeInfoOBB; }
namespace nZone { class ShapeInfoPanel; }
namespace nZone { class ShapeInfoPoint; }
namespace nZone { class ShapeInfoSphere; }
namespace nZone { class cAllocaterIntermediate; }
namespace nZone { class cContentsPool; }
namespace nZone { class cLayoutElement; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

// Functions the classes below befriend, declared first
namespace nSoundZone { nZone::ShapeInfoBase* getShapeFromZoneLayout(cZoneLayout* pZone, u32 index); }

namespace nZone {
    class ShapeInfoBase : public ::MtObject
    {
    public:
        enum SHAPE_TYPE
        {
            SHAPE_TYPE_NONE = 0,
            SHAPE_TYPE_AREA = 1,
            SHAPE_TYPE_AABB = 2,
            SHAPE_TYPE_OBB = 3,
            SHAPE_TYPE_SPHERE = 4,
            SHAPE_TYPE_CAPSULE = 5,
            SHAPE_TYPE_CYLINDER = 6,
            SHAPE_TYPE_POINT = 7,
            SHAPE_TYPE_LINE = 8,
            SHAPE_TYPE_PANEL = 9,
            SHAPE_TYPE_CONE = 10,
            SHAPE_TYPE_GLOBAL = 11,
            SHAPE_TYPE_NUM = 12,
            SHAPE_TYPE_INVALID = -1,
        };
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        ShapeInfoBase();
        virtual ~ShapeInfoBase();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual bool copy(const nZone::ShapeInfoBase& copyShape);  // vtable slot 6
        virtual void applyWorldOffset(const MtVector3& offset) {}  // vtable slot 7
        virtual SHAPE_TYPE getShapeType() const;  // vtable slot 8
        virtual bool isHit(const MtVector3& pos) const;  // vtable slot 9
        virtual bool isHitLineSegment(const MtLineSegment& ls) const;  // vtable slot 10
        virtual bool isHitConvex(const MtGeomConvex& convex) const;  // vtable slot 11
        virtual bool isIntersectAABB(const MtAABB& aabb) const;  // vtable slot 12
        virtual bool getClosest(const MtVector3& pos, MtContact& contact) const;  // vtable slot 13
        virtual void loadBinary(MtDataReader& r);  // vtable slot 14
        virtual void saveBinary(MtDataWriter& w);  // vtable slot 15
        virtual bool isGetAABB() const;  // vtable slot 16
        virtual MtAABB getAABB() const;  // vtable slot 17
        virtual bool isGetBoundingSphere() const;  // vtable slot 18
        virtual MtSphere getBoundingSphere() const;  // vtable slot 19
        virtual MtVector3 getCenterPos() const;  // vtable slot 20
        virtual void setCenterPos(const MtVector3& pos) {}  // vtable slot 21
        virtual void movePosition(const MtVector3& AddPos) {}  // vtable slot 22
        virtual void movePosition(nZone::ShapeInfoBase& OutputShape, const MtVector3& AddPos) const {}  // vtable slot 23
        virtual void rotation(const MtMatrix& RotateMatrix) {}  // vtable slot 24
        virtual void rotation(nZone::ShapeInfoBase& OutputShape, const MtMatrix& RotateMatrix) const {}  // vtable slot 25
        virtual void rotationAngle(const MtVector3& RotateRadian);  // vtable slot 26
        virtual void rotationAngle(nZone::ShapeInfoBase& OutputShape, const MtVector3& RotateRadian) const;  // vtable slot 27
        virtual void mulMatrix(const MtMatrix& MulMatrix) {}  // vtable slot 28
        virtual void mulMatrix(nZone::ShapeInfoBase& OutputShape, const MtMatrix& MulMatrix) const {}  // vtable slot 29
        virtual void mulMatrixByRotTransXYZ(const MtVector3& RotateRadianXYZ, const MtVector3& Translate);  // vtable slot 30
        virtual void mulMatrixByRotTransXYZ(nZone::ShapeInfoBase& OutputShape, const MtVector3& RotateRadianXYZ, const MtVector3& Translate) const;  // vtable slot 31
        virtual void mulMatrixByRotTransQuaternion(const MtQuaternion& qt, const MtVector3& Translate);  // vtable slot 32
        virtual void mulMatrixByRotTransQuaternion(nZone::ShapeInfoBase& OutputShape, const MtQuaternion& qt, const MtVector3& Translate) const;  // vtable slot 33
        virtual f32 calcWeight(const MtVector3& pos) const;  // vtable slot 34
        f32 getDecay() const;
        void setDecay(f32 decay);
        void moveCenterPos(const MtVector3&);
        void moveCenterPos(nZone::ShapeInfoBase&, const MtVector3&) const;
        void rotationCenterPos(const MtMatrix&);
        void rotationCenterPos(nZone::ShapeInfoBase&, const MtMatrix&) const;
        void mulMatrixCenterPos(const MtMatrix&);
        void mulMatrixCenterPos(nZone::ShapeInfoBase&, const MtMatrix&) const;
        bool isNativeData() const;
        void* memAlloc(size_t);
        void memFree(void*);
        size_t memSize(void*);
    public:
        f32 mDecay;  // offset: 0x8
        bool mIsNativeData;  // offset: 0xc
        static MyDTI DTI;
    };
}  // namespace nZone

namespace nZone {
    class ShapeInfoCapsule : public nZone::ShapeInfoBase
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        ShapeInfoCapsule();
        virtual ~ShapeInfoCapsule();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual bool copy(const nZone::ShapeInfoBase& copyShape);  // vtable slot 6
        virtual void applyWorldOffset(const MtVector3& offset);  // vtable slot 7
        virtual nZone::ShapeInfoBase::SHAPE_TYPE getShapeType() const;  // vtable slot 8
        virtual bool isHit(const MtVector3& pos) const;  // vtable slot 9
        virtual bool isHitLineSegment(const MtLineSegment& ls) const;  // vtable slot 10
        virtual bool isHitConvex(const MtGeomConvex& convex) const;  // vtable slot 11
        virtual bool isIntersectAABB(const MtAABB& aabb) const;  // vtable slot 12
        virtual bool getClosest(const MtVector3& pos, MtContact& contact) const;  // vtable slot 13
        virtual void loadBinary(MtDataReader& r);  // vtable slot 14
        virtual void saveBinary(MtDataWriter& w);  // vtable slot 15
        virtual bool isGetAABB() const;  // vtable slot 16
        virtual MtAABB getAABB() const;  // vtable slot 17
        virtual bool isGetBoundingSphere() const;  // vtable slot 18
        virtual MtSphere getBoundingSphere() const;  // vtable slot 19
        virtual MtVector3 getCenterPos() const;  // vtable slot 20
        virtual void setCenterPos(const MtVector3& pos);  // vtable slot 21
        virtual void movePosition(const MtVector3& AddPos);  // vtable slot 22
        virtual void movePosition(nZone::ShapeInfoBase& OutputShape, const MtVector3& AddPos) const;  // vtable slot 23
        virtual void rotation(const MtMatrix& RotateMatrix);  // vtable slot 24
        virtual void rotation(nZone::ShapeInfoBase& OutputShape, const MtMatrix& RotateMatrix) const;  // vtable slot 25
        virtual void mulMatrix(const MtMatrix& MulMatrix);  // vtable slot 28
        virtual void mulMatrix(nZone::ShapeInfoBase& OutputShape, const MtMatrix& MulMatrix) const;  // vtable slot 29
        virtual f32 calcWeight(const MtVector3& pos) const;  // vtable slot 34
        const MtCapsule& getShapeCapsule() const;
        void setShapeCapsule(const MtCapsule& capsule);
        MtVector3 getCapsulePoint0() const;
        void setCapsulePoint0(const MtVector3&);
        MtVector3 getCapsulePoint1() const;
        void setCapsulePoint1(const MtVector3&);
        f32 getCapsuleRadius() const;
        void setCapsuleRadius(f32);
        const MtCapsule& getParam() const;
        void setParam(const MtCapsule& c);
        void* memAlloc(size_t);
        void memFree(void*);
        size_t memSize(void*);
    protected:
        MtCapsule mCapsule;  // offset: 0x10
    public:
        static MyDTI DTI;
    };
}  // namespace nZone

namespace nZone {
    class ShapeInfoCone : public nZone::ShapeInfoBase
    {
        friend class ::AreaHitShape;
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        ShapeInfoCone();
        virtual ~ShapeInfoCone();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual bool copy(const nZone::ShapeInfoBase& copyShape);  // vtable slot 6
        virtual void applyWorldOffset(const MtVector3& offset);  // vtable slot 7
        virtual nZone::ShapeInfoBase::SHAPE_TYPE getShapeType() const;  // vtable slot 8
        virtual bool isHit(const MtVector3& pos) const;  // vtable slot 9
        virtual bool isHitLineSegment(const MtLineSegment& ls) const;  // vtable slot 10
        virtual bool isHitConvex(const MtGeomConvex& convex) const;  // vtable slot 11
        virtual bool isIntersectAABB(const MtAABB& aabb) const;  // vtable slot 12
        virtual bool getClosest(const MtVector3& pos, MtContact& contact) const;  // vtable slot 13
        virtual void loadBinary(MtDataReader& r);  // vtable slot 14
        virtual void saveBinary(MtDataWriter& w);  // vtable slot 15
        virtual bool isGetAABB() const;  // vtable slot 16
        virtual MtAABB getAABB() const;  // vtable slot 17
        virtual bool isGetBoundingSphere() const;  // vtable slot 18
        virtual MtSphere getBoundingSphere() const;  // vtable slot 19
        virtual MtVector3 getCenterPos() const;  // vtable slot 20
        virtual void setCenterPos(const MtVector3& pos);  // vtable slot 21
        virtual void movePosition(const MtVector3& AddPos);  // vtable slot 22
        virtual void movePosition(nZone::ShapeInfoBase& OutputShape, const MtVector3& AddPos) const;  // vtable slot 23
        virtual void mulMatrix(const MtMatrix& MulMatrix);  // vtable slot 28
        virtual void mulMatrix(nZone::ShapeInfoBase& OutputShape, const MtMatrix& MulMatrix) const;  // vtable slot 29
        virtual f32 calcWeight(const MtVector3& pos) const;  // vtable slot 34
        const MtVector3& getPos() const;
        MtVector3 getPosForProperty() const;
        void setPos(const MtVector3& pos);
        f32 getHeight() const;
        void setHeight(f32 height);
        f32 getTopRadius() const;
        void setTopRadius(f32 r);
        f32 getBottomRadius() const;
        void setBottomRadius(f32 r);
        void* memAlloc(size_t);
        void memFree(void*);
        size_t memSize(void*);
    protected:
        f32 mHeight;  // offset: 0x10
        f32 mTopRadius;  // offset: 0x14
        MtVector3 mPos;  // offset: 0x20
        f32 mBottomRadius;  // offset: 0x30
    public:
        static MyDTI DTI;
    };
}  // namespace nZone

namespace nZone {
    class ShapeInfoCylinder : public nZone::ShapeInfoBase
    {
        friend class ::AreaHitShape;
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        ShapeInfoCylinder();
        virtual ~ShapeInfoCylinder();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual bool copy(const nZone::ShapeInfoBase& copyShape);  // vtable slot 6
        virtual void applyWorldOffset(const MtVector3& offset);  // vtable slot 7
        virtual nZone::ShapeInfoBase::SHAPE_TYPE getShapeType() const;  // vtable slot 8
        virtual bool isHit(const MtVector3& pos) const;  // vtable slot 9
        virtual bool isHitLineSegment(const MtLineSegment& ls) const;  // vtable slot 10
        virtual bool isHitConvex(const MtGeomConvex& convex) const;  // vtable slot 11
        virtual bool isIntersectAABB(const MtAABB& aabb) const;  // vtable slot 12
        virtual bool getClosest(const MtVector3& pos, MtContact& contact) const;  // vtable slot 13
        virtual void loadBinary(MtDataReader& r);  // vtable slot 14
        virtual void saveBinary(MtDataWriter& w);  // vtable slot 15
        virtual bool isGetAABB() const;  // vtable slot 16
        virtual MtAABB getAABB() const;  // vtable slot 17
        virtual bool isGetBoundingSphere() const;  // vtable slot 18
        virtual MtSphere getBoundingSphere() const;  // vtable slot 19
        virtual MtVector3 getCenterPos() const;  // vtable slot 20
        virtual void setCenterPos(const MtVector3& pos);  // vtable slot 21
        virtual void movePosition(const MtVector3& AddPos);  // vtable slot 22
        virtual void movePosition(nZone::ShapeInfoBase& OutputShape, const MtVector3& AddPos) const;  // vtable slot 23
        virtual void rotation(const MtMatrix& RotateMatrix);  // vtable slot 24
        virtual void rotation(nZone::ShapeInfoBase& OutputShape, const MtMatrix& RotateMatrix) const;  // vtable slot 25
        virtual void mulMatrix(const MtMatrix& MulMatrix);  // vtable slot 28
        virtual void mulMatrix(nZone::ShapeInfoBase& OutputShape, const MtMatrix& MulMatrix) const;  // vtable slot 29
        virtual f32 calcWeight(const MtVector3& pos) const;  // vtable slot 34
        const MtCylinder& getShapeCylinder() const;
        void setShapeCylinder(const MtCylinder& c);
        MtVector3 getCylinderPoint0() const;
        void setCylinderPoint0(const MtVector3&);
        MtVector3 getCylinderPoint1() const;
        void setCylinderPoint1(const MtVector3&);
        f32 getCylinderRadius() const;
        void setCylinderRadius(f32);
        const MtCylinder& getParam() const;
        void setParam(const MtCylinder& c);
        void* memAlloc(size_t);
        void memFree(void*);
        size_t memSize(void*);
    protected:
        MtCylinder mCylinder;  // offset: 0x10
    public:
        static MyDTI DTI;
    };
}  // namespace nZone

namespace nZone {
    class ShapeInfoGlobal : public nZone::ShapeInfoBase
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        ShapeInfoGlobal();
        virtual ~ShapeInfoGlobal();
        virtual nZone::ShapeInfoBase::SHAPE_TYPE getShapeType() const;  // vtable slot 8
        virtual bool isHit(const MtVector3& pos) const;  // vtable slot 9
        virtual bool isHitLineSegment(const MtLineSegment& ls) const;  // vtable slot 10
        virtual bool isHitConvex(const MtGeomConvex& convex) const;  // vtable slot 11
        virtual bool isIntersectAABB(const MtAABB& aabb) const;  // vtable slot 12
        virtual bool getClosest(const MtVector3& pos, MtContact& contact) const;  // vtable slot 13
        virtual MtVector3 getCenterPos() const;  // vtable slot 20
        void* memAlloc(size_t);
        void memFree(void*);
        size_t memSize(void*);
    public:
        static MyDTI DTI;
    };
}  // namespace nZone

namespace nZone {
    class ShapeInfoLine : public nZone::ShapeInfoBase
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        ShapeInfoLine();
        virtual ~ShapeInfoLine();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual bool copy(const nZone::ShapeInfoBase& copyShape);  // vtable slot 6
        virtual void applyWorldOffset(const MtVector3& offset);  // vtable slot 7
        virtual nZone::ShapeInfoBase::SHAPE_TYPE getShapeType() const;  // vtable slot 8
        virtual bool isHit(const MtVector3& pos) const;  // vtable slot 9
        virtual bool isHitLineSegment(const MtLineSegment& ls) const;  // vtable slot 10
        virtual bool isHitConvex(const MtGeomConvex& convex) const;  // vtable slot 11
        virtual bool isIntersectAABB(const MtAABB& aabb) const;  // vtable slot 12
        virtual bool getClosest(const MtVector3& pos, MtContact& contact) const;  // vtable slot 13
        virtual void loadBinary(MtDataReader& r);  // vtable slot 14
        virtual void saveBinary(MtDataWriter& w);  // vtable slot 15
        virtual bool isGetAABB() const;  // vtable slot 16
        virtual MtAABB getAABB() const;  // vtable slot 17
        virtual bool isGetBoundingSphere() const;  // vtable slot 18
        virtual MtSphere getBoundingSphere() const;  // vtable slot 19
        virtual MtVector3 getCenterPos() const;  // vtable slot 20
        virtual void setCenterPos(const MtVector3& pos);  // vtable slot 21
        virtual void movePosition(const MtVector3& AddPos);  // vtable slot 22
        virtual void movePosition(nZone::ShapeInfoBase& OutputShape, const MtVector3& AddPos) const;  // vtable slot 23
        virtual void rotation(const MtMatrix& RotateMatrix);  // vtable slot 24
        virtual void rotation(nZone::ShapeInfoBase& OutputShape, const MtMatrix& RotateMatrix) const;  // vtable slot 25
        virtual void mulMatrix(const MtMatrix& MulMatrix);  // vtable slot 28
        virtual void mulMatrix(nZone::ShapeInfoBase& OutputShape, const MtMatrix& MulMatrix) const;  // vtable slot 29
        const MtLineSegment& getLineSegment() const;
        void setLineSegment(const MtLineSegment& ls);
        const MtLineSegment& getParam() const;
        void setParam(const MtLineSegment& ls);
        void* memAlloc(size_t);
        void memFree(void*);
        size_t memSize(void*);
    protected:
        MtLineSegment mLineSegment;  // offset: 0x10
    public:
        static MyDTI DTI;
        static const f32 DRAW_RANGE_CIRCLE;
    };
}  // namespace nZone

namespace nZone {
    class ShapeInfoOBB : public nZone::ShapeInfoBase
    {
        friend class ::AreaHitShape;
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        ShapeInfoOBB();
        virtual ~ShapeInfoOBB();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual bool copy(const nZone::ShapeInfoBase& copyShape);  // vtable slot 6
        virtual void applyWorldOffset(const MtVector3& offset);  // vtable slot 7
        virtual nZone::ShapeInfoBase::SHAPE_TYPE getShapeType() const;  // vtable slot 8
        virtual bool isHit(const MtVector3& pos) const;  // vtable slot 9
        virtual bool isHitLineSegment(const MtLineSegment& ls) const;  // vtable slot 10
        virtual bool isHitConvex(const MtGeomConvex& convex) const;  // vtable slot 11
        virtual bool isIntersectAABB(const MtAABB& aabb) const;  // vtable slot 12
        virtual bool getClosest(const MtVector3& pos, MtContact& contact) const;  // vtable slot 13
        virtual void loadBinary(MtDataReader& r);  // vtable slot 14
        virtual void saveBinary(MtDataWriter& w);  // vtable slot 15
        virtual bool isGetAABB() const;  // vtable slot 16
        virtual MtAABB getAABB() const;  // vtable slot 17
        virtual bool isGetBoundingSphere() const;  // vtable slot 18
        virtual MtSphere getBoundingSphere() const;  // vtable slot 19
        virtual MtVector3 getCenterPos() const;  // vtable slot 20
        virtual void setCenterPos(const MtVector3& pos);  // vtable slot 21
        virtual void movePosition(const MtVector3& AddPos);  // vtable slot 22
        virtual void movePosition(nZone::ShapeInfoBase& OutputShape, const MtVector3& AddPos) const;  // vtable slot 23
        virtual void rotation(const MtMatrix& RotateMatrix);  // vtable slot 24
        virtual void rotation(nZone::ShapeInfoBase& OutputShape, const MtMatrix& RotateMatrix) const;  // vtable slot 25
        virtual void mulMatrix(const MtMatrix& MulMatrix);  // vtable slot 28
        virtual void mulMatrix(nZone::ShapeInfoBase& OutputShape, const MtMatrix& MulMatrix) const;  // vtable slot 29
        virtual f32 calcWeight(const MtVector3& pos) const;  // vtable slot 34
        const MtOBB& getShapeOBB() const;
        void setShapeOBB(const MtOBB& o);
        f32 getHeight() const;
        void setHeight(f32 height);
        MtVector3 getVertexMin() const;
        void setVertexMin(const MtVector3& v);
        MtVector3 getVertexMax() const;
        void setVertexMax(const MtVector3& v);
        const MtOBB& getParam() const;
        void setParam(const MtOBB& o);
        bool isEnableExtendedDecay() const;
        void setEnableExtendedDecay(bool);
        f32 getDecayY() const;
        void setDecayY(f32);
        f32 getDecayZ() const;
        void setDecayZ(f32);
        void* memAlloc(size_t);
        void memFree(void*);
        size_t memSize(void*);
    protected:
        MtOBB mOBB;  // offset: 0x10
        f32 mDecayY;  // offset: 0x60
        f32 mDecayZ;  // offset: 0x64
        bool mIsEnableExtendedDecay;  // offset: 0x68
    public:
        static MyDTI DTI;
    };
}  // namespace nZone

namespace nZone {
    class ShapeInfoPanel : public nZone::ShapeInfoBase
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        ShapeInfoPanel();
        virtual ~ShapeInfoPanel();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual bool copy(const nZone::ShapeInfoBase& copyShape);  // vtable slot 6
        virtual void applyWorldOffset(const MtVector3& offset);  // vtable slot 7
        virtual nZone::ShapeInfoBase::SHAPE_TYPE getShapeType() const;  // vtable slot 8
        virtual bool isHit(const MtVector3& pos) const;  // vtable slot 9
        virtual bool isHitLineSegment(const MtLineSegment& ls) const;  // vtable slot 10
        virtual bool isHitConvex(const MtGeomConvex& convex) const;  // vtable slot 11
        virtual bool isIntersectAABB(const MtAABB& aabb) const;  // vtable slot 12
        virtual bool getClosest(const MtVector3& pos, MtContact& contact) const;  // vtable slot 13
        virtual void loadBinary(MtDataReader& r);  // vtable slot 14
        virtual void saveBinary(MtDataWriter& w);  // vtable slot 15
        virtual bool isGetAABB() const;  // vtable slot 16
        virtual MtAABB getAABB() const;  // vtable slot 17
        virtual bool isGetBoundingSphere() const;  // vtable slot 18
        virtual MtSphere getBoundingSphere() const;  // vtable slot 19
        virtual MtVector3 getCenterPos() const;  // vtable slot 20
        virtual void setCenterPos(const MtVector3& pos);  // vtable slot 21
        virtual void movePosition(const MtVector3& AddPos);  // vtable slot 22
        virtual void movePosition(nZone::ShapeInfoBase& OutputShape, const MtVector3& AddPos) const;  // vtable slot 23
        virtual void rotation(const MtMatrix& RotateMatrix);  // vtable slot 24
        virtual void rotation(nZone::ShapeInfoBase& OutputShape, const MtMatrix& RotateMatrix) const;  // vtable slot 25
        virtual void mulMatrix(const MtMatrix& MulMatrix);  // vtable slot 28
        virtual void mulMatrix(nZone::ShapeInfoBase& OutputShape, const MtMatrix& MulMatrix) const;  // vtable slot 29
        void shiftDiagonal();
        void reversePanelDirection();
        const MtVector3& getVertex(u32 index) const;
        void setVertex(const MtVector3& v, u32 index);
        MtTriangle getTriangle(u32 index) const;
        MtVector3 calcCenter() const;
        void* memAlloc(size_t);
        void memFree(void*);
        size_t memSize(void*);
    protected:
        MtVector3 mVertex[4];  // offset: 0x10
    public:
        static MyDTI DTI;
        static const u32 VERTEX_NUM = 4;
        static const u32 EDGE_VERTEX_INDEX[4][2];
        static const u32 EDGE_TRIANGLE_INDEX[4];
        static const f32 DEFAULT_RENDER_NORMAL_LENGTH;
    };
}  // namespace nZone

namespace nZone {
    class ShapeInfoPoint : public nZone::ShapeInfoBase
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        ShapeInfoPoint();
        virtual ~ShapeInfoPoint();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual bool copy(const nZone::ShapeInfoBase& copyShape);  // vtable slot 6
        virtual void applyWorldOffset(const MtVector3& offset);  // vtable slot 7
        virtual nZone::ShapeInfoBase::SHAPE_TYPE getShapeType() const;  // vtable slot 8
        virtual bool isHit(const MtVector3& pos) const;  // vtable slot 9
        virtual bool isHitLineSegment(const MtLineSegment& ls) const;  // vtable slot 10
        virtual bool isHitConvex(const MtGeomConvex& convex) const;  // vtable slot 11
        virtual bool isIntersectAABB(const MtAABB& aabb) const;  // vtable slot 12
        virtual bool getClosest(const MtVector3& pos, MtContact& contact) const;  // vtable slot 13
        virtual void loadBinary(MtDataReader& r);  // vtable slot 14
        virtual void saveBinary(MtDataWriter& w);  // vtable slot 15
        virtual bool isGetAABB() const;  // vtable slot 16
        virtual MtAABB getAABB() const;  // vtable slot 17
        virtual MtVector3 getCenterPos() const;  // vtable slot 20
        virtual void setCenterPos(const MtVector3& pos);  // vtable slot 21
        virtual void movePosition(const MtVector3& AddPos);  // vtable slot 22
        virtual void movePosition(nZone::ShapeInfoBase& OutputShape, const MtVector3& AddPos) const;  // vtable slot 23
        virtual void mulMatrix(const MtMatrix& MulMatrix);  // vtable slot 28
        virtual void mulMatrix(nZone::ShapeInfoBase& OutputShape, const MtMatrix& MulMatrix) const;  // vtable slot 29
        const MtVector3& getPos() const;
        void setPos(const MtVector3&);
        const MtVector3& getParam() const;
        void setParam(const MtVector3& pos);
        void* memAlloc(size_t);
        void memFree(void*);
        size_t memSize(void*);
    protected:
        MtVector3 mPos;  // offset: 0x10
    public:
        static MyDTI DTI;
        static const f32 AABB_SIZEADD_F32;
        static const f32 DEBUG_DRAW_SIZE;
    };
}  // namespace nZone

namespace nZone {
    class ShapeInfoSphere : public nZone::ShapeInfoBase
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        ShapeInfoSphere();
        virtual ~ShapeInfoSphere();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual bool copy(const nZone::ShapeInfoBase& copyShape);  // vtable slot 6
        virtual void applyWorldOffset(const MtVector3& offset);  // vtable slot 7
        virtual nZone::ShapeInfoBase::SHAPE_TYPE getShapeType() const;  // vtable slot 8
        virtual bool isHit(const MtVector3& pos) const;  // vtable slot 9
        virtual bool isHitLineSegment(const MtLineSegment& ls) const;  // vtable slot 10
        virtual bool isHitConvex(const MtGeomConvex& convex) const;  // vtable slot 11
        virtual bool isIntersectAABB(const MtAABB& aabb) const;  // vtable slot 12
        virtual bool getClosest(const MtVector3& pos, MtContact& contact) const;  // vtable slot 13
        virtual void loadBinary(MtDataReader& r);  // vtable slot 14
        virtual void saveBinary(MtDataWriter& w);  // vtable slot 15
        virtual bool isGetAABB() const;  // vtable slot 16
        virtual MtAABB getAABB() const;  // vtable slot 17
        virtual bool isGetBoundingSphere() const;  // vtable slot 18
        virtual MtSphere getBoundingSphere() const;  // vtable slot 19
        virtual MtVector3 getCenterPos() const;  // vtable slot 20
        virtual void setCenterPos(const MtVector3& pos);  // vtable slot 21
        virtual void movePosition(const MtVector3& AddPos);  // vtable slot 22
        virtual void movePosition(nZone::ShapeInfoBase& OutputShape, const MtVector3& AddPos) const;  // vtable slot 23
        virtual void mulMatrix(const MtMatrix& MulMatrix);  // vtable slot 28
        virtual void mulMatrix(nZone::ShapeInfoBase& OutputShape, const MtMatrix& MulMatrix) const;  // vtable slot 29
        virtual f32 calcWeight(const MtVector3& pos) const;  // vtable slot 34
        const MtSphere& getShapeSphere() const;
        void setShapeSphere(const MtSphere& s);
        const MtSphere& getParam() const;
        void setParam(const MtSphere& s);
        void* memAlloc(size_t);
        void memFree(void*);
        size_t memSize(void*);
    protected:
        MtSphere mSphere;  // offset: 0x10
    public:
        static MyDTI DTI;
    };
}  // namespace nZone

namespace nZone {
    class cAllocaterIntermediate : public ::MtObject
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        cAllocaterIntermediate();
        virtual ~cAllocaterIntermediate() {}
    public:
        static MyDTI DTI;
    };
}  // namespace nZone

namespace nZone {
    class cContentsPool : public ::MtObject
    {
    public:
        class MyDTI;
        class cContentsList;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        class cContentsList : public ::MtObject
        {
            friend class nZone::cContentsPool;
            friend class nZone::cLayoutElement;
        public:
            class MyDTI;
        public:
            class MyDTI : public ::MtDTI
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
            cContentsList(s32 DefaultGroupID);
            virtual ~cContentsList();
            virtual void createProperty(MtPropertyList& s);  // vtable slot 4
            void copyContentsArrayFromGame(nZone::cContentsPool::cContentsList& source);
            void copyGroupID(nZone::cContentsPool::cContentsList& source);
            s32 getContentsGroupID() const;
            void setContentsGroupID(s32);
            u32 getZoneContentsNum() const;
            cZoneContents* getZoneContents(u32 index);
            const cZoneContents* getZoneContentsConst(u32) const;
            const MtDTI* getZoneContentsDTI(u32 index) const;
            s32 searchZoneContentsDTI(const MtDTI& dti, s32 StartIndex) const;
            u32 getZoneContentsNumTargetDTI(const MtDTI& dti) const;
            cZoneContents* addContents(const MtDTI& ContentsClassDTI);
            cZoneContents* insertContents(const MtDTI& ContentsClassDTI, u32 index);
            bool removeContents(const MtDTI& ContentsClassDTI);
            bool removeContents(cZoneContents* pEraseObject);
            u32 getRunCounter(u32 ThreadIndex) const;
            void updateRunCounter(u32 counter, u32 ThreadIndex);
            bool isNativeMode() const;
            void* memAlloc(size_t);
            void memFree(void*);
            size_t memSize(void*);
        public:
            MtArray mZoneContentsArray;  // offset: 0x8
            s32 mGroupID;  // offset: 0x28
        private:
            u32 mRunCounter[19];  // offset: 0x2c
            bool mFlgNativeData;  // offset: 0x78
        public:
            static MyDTI DTI;
            static MT_CTSTR PROP_TITLE_GROUP_NAME;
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
        cContentsPool();
        virtual ~cContentsPool();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        const nZone::cContentsPool& operator=(const nZone::cContentsPool& src);
        bool loadBeforeAllocateAlign4(nCollisionUtil::LoadBuffer& buffer, u32 ContentsListNum);
        bool load(MtDataReader& r);
        bool save(MtDataWriter& w);
        cContentsList* getContentsList(u32 GroupIndex) const;
        const cContentsList* getContentsListConst(u32 GroupIndex) const;
        s32 getContentsListGroupID(u32 ContentsIndex) const;
        u32 getContentsNum() const;
        u32 getContentsListNum() const;
        void clearContents();
        void eraseContents(u32);
        bool isNativeMode() const;
        static void copyObjectProperty(MtObject* pDest, MtObject* pSrc);
        void* memAlloc(size_t);
        void memFree(void*);
        size_t memSize(void*);
    public:
        MtTypedArray<cContentsList> mContentsListArray;  // offset: 0x8
    protected:
        bool mFlgNativeData;  // offset: 0x28
    public:
        static MyDTI DTI;
    };
}  // namespace nZone

namespace nZone {
    class cLayoutElement : public ::MtObject
    {
        friend class ::cSoundGeneratorListener;
        friend class ::cSoundTriggerListener;
        friend class ::cZoneLayout;
        friend class ::cZoneListenerEffectEFL;
        friend nZone::ShapeInfoBase* nSoundZone::getShapeFromZoneLayout(cZoneLayout* pZone, u32 index);
        friend class ::uSoundGenerator;
        friend class ::uSoundTrigger;
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        cLayoutElement();
        virtual ~cLayoutElement();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual void copy(nZone::cLayoutElement* pE);  // vtable slot 6
        u32 getShapeType() const;
        MT_CTSTR getShapeTypeName() const;
        void setShapeType(u32 type);
        void createShape(u32 NewShapeType);
        void setContentsPoolGroupID(s32 groupID);
        s32 getContentsPoolGroupID() const;
        void copyFromSystem(cZoneLayout* pOwner, nZone::cLayoutElement& src, nZone::cContentsPool& ContentsPool, u32 LayoutIndex, bool FlgCopyShallow);
        bool loadBeforeAllocateAlign16(nCollisionUtil::LoadBuffer& buffer, u32 ShapeType);
        bool loadBinary(MtDataReader& r);
        bool saveBinary(MtDataWriter& w);
        s32 getPriority() const;
        void setPriority(s32 prio);
        nZone::ShapeInfoBase* getShapeInfo() const;
        const nZone::ShapeInfoBase* getShapeInfoConst() const;
        const nZone::ShapeInfoBase* getShapeInfoResource() const;
        MtVector3 getShapeInfoCenterPos() const;
        s32 getContentsPoolID() const;
        void setContentsPoolID(s32 id);
        nZone::cContentsPool::cContentsList* getUseContentsList() const;
        void setContentsPool(nZone::cContentsPool* pContentsPool);
        nZone::cContentsPool* getContentsPool();
        cZoneContents* getContents(u32 index) const;
        cZoneContents* getContents(const MtDTI& contentsDti, u32 SearchStartIndex) const;
        u32 getContentsIndex(const MtDTI& contentsDti, u32 SearchStartIndex) const;
        u32 getContentsNum() const;
        u32 getContentsSize() const;
        void setEnable(bool flag);
        bool isEnable() const;
        void setDynamic(bool flag);
        bool isDynamic() const;
        void setIndex(u32 index);
        u32 getIndex() const;
        void setLayoutGroupIndex(u32);
        u32 getLayoutGroupIndex() const;
        void setIndexOfLayoutGroup(u32);
        u32 getIndexOfLayoutGroup() const;
        void copyShape(nZone::cLayoutElement* pSourceElement, bool FlgShallowCopyShape);
        void copyContents(nZone::cLayoutElement* pSrcElement);
        void copyContents(nZone::cContentsPool::cContentsList* pSrcContentsList);
        void setShapeInfo(nZone::ShapeInfoBase* pShape);
        void repairShapeByResource();
        void runBackwardCompatible();
        void setExtendObj(MtObject* pObj);
        MtObject* getExtendObj() const;
        u32 getUniqueID() const;
        s32 getGroupID() const;
        bool isSetInvalidGroupID() const;
        cDynamicBVHCollision::Node* getDynamicBVHNode() const;
        void setDynamicBVHNode(cDynamicBVHCollision::Node* pNode);
        cZoneLayout* getOwner() const;
        void setOwner(cZoneLayout* pOwner);
        void* memAlloc(size_t);
        void memFree(void*);
        size_t memSize(void*);
    protected:
        nZone::cContentsPool::cContentsList* getContentsList() const;
        const nZone::cContentsPool::cContentsList* getContentsListConst() const;
        u32 getShapeTypeInterface() const;
        void setShapeTypeInterface(u32 type);
        void deleteShape();
        bool isEnableForUI() const;
        void setContentsPoolGroupIDForUI(s32 groupID);
        s32 getContentsPoolGroupIDForUI() const;
    public:
        template <typename CONTENTS_TYPE> CONTENTS_TYPE* getContentsEx(u32 SearchStartIndex) const;
        template <typename CONTENTS_TYPE> u32 getContentsIndexEx(u32 SearchStartIndex) const;
        template <typename CONTENTS_TYPE> CONTENTS_TYPE* getContentsOf(u32 index) const;
    protected:
        cZoneLayout* mpOwner;  // offset: 0x8
        s32 mPriority;  // offset: 0x10
        nZone::ShapeInfoBase* mpShapeInfo;  // offset: 0x18
        s32 mContentsPoolID;  // offset: 0x20
        s32 mContentsPoolGroupID;  // offset: 0x24
        bool mIsEnable;  // offset: 0x28
        bool mIsDynamic;  // offset: 0x29
        bool mFlgShallowCopyShape;  // offset: 0x2a
        u32 mIndex;  // offset: 0x2c
        u32 mLayoutGroupIndex;  // offset: 0x30
        u32 mIndexOfLayoutGroup;  // offset: 0x34
        MtObject* mpExtendObj;  // offset: 0x38
        u32 mUniqueID;  // offset: 0x40
        s32 mGroupID;  // offset: 0x44
        cDynamicBVHCollision::Node* mpDynamicBVHNode;  // offset: 0x48
        nZone::cContentsPool* mpContentsPool;  // offset: 0x50
    public:
        static MyDTI DTI;
        static const s32 MAX_PRIORITY = 1024;
        static const s32 INVALID_CONTENTS_POOL_ID = -1;
        static const s32 INVALID_CONTENTS_GROUP_ID = -1;
        static const u32 INVALID_INDEX = 4294967295;
        static const u32 INVALID_UNIQUE_ID = 4294967295;
        static const s32 INVALID_GROUP_ID = -1;
        static MT_CTSTR PROP_TITLE_CONTENTS_GROUP_ID;
        static MT_CTSTR PROP_TITLE_CONTENTS_GROUP_ID_DIRECT;
        static MT_CTSTR PROP_TITLE_SHAPE_TYPE;
        static MT_CTSTR PROP_TITLE_SHAPE_TYPE_TOOL;
    };
}  // namespace nZone

namespace nZone {
    class ShapeInfoAABB : public nZone::ShapeInfoBase
    {
        friend class ::AreaHitShape;
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        ShapeInfoAABB();
        virtual ~ShapeInfoAABB();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual bool copy(const nZone::ShapeInfoBase& copyShape);  // vtable slot 6
        virtual void applyWorldOffset(const MtVector3& offset);  // vtable slot 7
        virtual nZone::ShapeInfoBase::SHAPE_TYPE getShapeType() const;  // vtable slot 8
        virtual bool isHit(const MtVector3& pos) const;  // vtable slot 9
        virtual bool isHitLineSegment(const MtLineSegment& ls) const;  // vtable slot 10
        virtual bool isHitConvex(const MtGeomConvex& convex) const;  // vtable slot 11
        virtual bool isIntersectAABB(const MtAABB& aabb) const;  // vtable slot 12
        virtual bool getClosest(const MtVector3& pos, MtContact& contact) const;  // vtable slot 13
        virtual void loadBinary(MtDataReader& r);  // vtable slot 14
        virtual void saveBinary(MtDataWriter& w);  // vtable slot 15
        virtual bool isGetAABB() const;  // vtable slot 16
        virtual MtAABB getAABB() const;  // vtable slot 17
        virtual bool isGetBoundingSphere() const;  // vtable slot 18
        virtual MtSphere getBoundingSphere() const;  // vtable slot 19
        virtual MtVector3 getCenterPos() const;  // vtable slot 20
        virtual void setCenterPos(const MtVector3& pos);  // vtable slot 21
        virtual void movePosition(const MtVector3& AddPos);  // vtable slot 22
        virtual void movePosition(nZone::ShapeInfoBase& OutputShape, const MtVector3& AddPos) const;  // vtable slot 23
        virtual void mulMatrix(const MtMatrix& MulMatrix);  // vtable slot 28
        virtual void mulMatrix(nZone::ShapeInfoBase& OutputShape, const MtMatrix& MulMatrix) const;  // vtable slot 29
        virtual f32 calcWeight(const MtVector3& pos) const;  // vtable slot 34
        const MtAABB& getShapeAABB() const;
        void setShapeAABB(const MtAABB& a);
        MtAABB scaleAABB() const;
        MtVector3 getMinpos() const;
        void setMinpos(const MtVector3&);
        MtVector3 getMaxpos() const;
        void setMaxpos(const MtVector3&);
        const MtAABB& getParam() const;
        void setParam(const MtAABB& a);
        bool isEnableExtendedDecay() const;
        void setEnableExtendedDecay(bool);
        f32 getDecayY() const;
        void setDecayY(f32);
        f32 getDecayZ() const;
        void setDecayZ(f32);
        MtVector3 getVertex(u32 AABBVertexVoronoiID) const;
        void setVertex(const MtVector3& v, u32 AABBVertexVoronoiID);
        MtVector3 getVertex000() const;
        void setVertex000(const MtVector3& v);
        MtVector3 getVertex001() const;
        void setVertex001(const MtVector3& v);
        MtVector3 getVertex010() const;
        void setVertex010(const MtVector3& v);
        MtVector3 getVertex011() const;
        void setVertex011(const MtVector3& v);
        MtVector3 getVertex100() const;
        void setVertex100(const MtVector3& v);
        MtVector3 getVertex101() const;
        void setVertex101(const MtVector3& v);
        MtVector3 getVertex110() const;
        void setVertex110(const MtVector3& v);
        MtVector3 getVertex111() const;
        void setVertex111(const MtVector3& v);
        void* memAlloc(size_t);
        void memFree(void*);
        size_t memSize(void*);
    protected:
        MtAABB mAABB;  // offset: 0x10
        f32 mDecayY;  // offset: 0x30
        f32 mDecayZ;  // offset: 0x34
        bool mIsEnableExtendedDecay;  // offset: 0x38
    public:
        static MyDTI DTI;
    };
}  // namespace nZone

namespace nZone {
    class ShapeInfoArea : public nZone::ShapeInfoBase
    {
    public:
        enum CONCAVE_STATUS
        {
            CONCAVE_DEFAULT = 0,
            CONCAVE_VERTEX_ROLL_INVERSE = 1,
            CONCAVE_CROSS_0312 = 2,
            CONCAVE_CROSS_0123 = 3,
        };
    public:
        class MyDTI;
        class cTrianglePillar;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        class cTrianglePillar
        {
        public:
            cTrianglePillar();
            cTrianglePillar(const MtTriangle& BottomTriangle, f32 Height);
            MtVector3 getSupportConst(const MtVector3& v) const;
            MtVector3 getSupport(const MtVector3& v) const;
            MtVector3 getInternalPos() const;
            void trace() const;
        protected:
            MtTriangle mBottomTriangle;  // offset: 0x0
            MtVector3 mHeightOffset;  // offset: 0x30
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
        ShapeInfoArea();
        virtual ~ShapeInfoArea();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual bool copy(const nZone::ShapeInfoBase& copyShape);  // vtable slot 6
        virtual void applyWorldOffset(const MtVector3& offset);  // vtable slot 7
        virtual nZone::ShapeInfoBase::SHAPE_TYPE getShapeType() const;  // vtable slot 8
        virtual bool isHit(const MtVector3& pos) const;  // vtable slot 9
        virtual bool isHitLineSegment(const MtLineSegment& ls) const;  // vtable slot 10
        virtual bool isHitConvex(const MtGeomConvex& convex) const;  // vtable slot 11
        virtual bool isIntersectAABB(const MtAABB& aabb) const;  // vtable slot 12
        virtual bool getClosest(const MtVector3& pos, MtContact& contact) const;  // vtable slot 13
        virtual void loadBinary(MtDataReader& r);  // vtable slot 14
        virtual void saveBinary(MtDataWriter& w);  // vtable slot 15
        virtual bool isGetAABB() const;  // vtable slot 16
        virtual MtAABB getAABB() const;  // vtable slot 17
        virtual bool isGetBoundingSphere() const;  // vtable slot 18
        virtual MtSphere getBoundingSphere() const;  // vtable slot 19
        virtual MtVector3 getCenterPos() const;  // vtable slot 20
        virtual void setCenterPos(const MtVector3& pos);  // vtable slot 21
        virtual void movePosition(const MtVector3& AddPos);  // vtable slot 22
        virtual void movePosition(nZone::ShapeInfoBase& OutputShape, const MtVector3& AddPos) const;  // vtable slot 23
        virtual void rotation(const MtMatrix& RotateMatrix);  // vtable slot 24
        virtual void rotation(nZone::ShapeInfoBase& OutputShape, const MtMatrix& RotateMatrix) const;  // vtable slot 25
        virtual void rotationAngle(const MtVector3& RotateRadian);  // vtable slot 26
        virtual void rotationAngle(nZone::ShapeInfoBase& OutputShape, const MtVector3& RotateRadian) const;  // vtable slot 27
        virtual void mulMatrix(const MtMatrix& MulMatrix);  // vtable slot 28
        virtual void mulMatrix(nZone::ShapeInfoBase& OutputShape, const MtMatrix& MulMatrix) const;  // vtable slot 29
        virtual void mulMatrixByRotTransXYZ(const MtVector3& RotateRadianXYZ, const MtVector3& Translate);  // vtable slot 30
        virtual void mulMatrixByRotTransXYZ(nZone::ShapeInfoBase& OutputShape, const MtVector3& RotateRadianXYZ, const MtVector3& Translate) const;  // vtable slot 31
        virtual f32 calcWeight(const MtVector3& pos) const;  // vtable slot 34
        bool isHitArea(const nZone::ShapeInfoArea& area) const;
        bool isInnerY(const MtVector3& pos) const;
        bool isInnerXZ(const MtVector3& pos) const;
        bool isConvex() const;
        bool isConvexFromLog() const;
        void createWorldVertex(MtVector3* v, MtVector3* vh, u32 num) const;
        MtVector3 getVertex(u32 index) const;
        void setVertex(const MtVector3& v, u32 index);
        f32 getBottom() const;
        void setBottom(f32 bottom);
        f32 getHeight() const;
        void setHeight(f32 height);
        MtVector3 calcCenter() const;
        MtVector3 calcCenterNoRepairY() const;
        MtTriangle getBottomTriangle(u32 TriangleIndex) const;
        MtTriangle getSideTriangle(u32 SideIndex, u32 TriangleIndex) const;
        MtVector3 getSupportConst(const MtVector3& v) const;
        MtVector3 getSupport(const MtVector3& v) const;
        MtVector3 getInternalPos() const;
        void trace() const;
        void* memAlloc(size_t);
        void memFree(void*);
        size_t memSize(void*);
    protected:
        u32 getVertexNumForProperty() const;
        void setDummyU32(u32);
    private:
        bool isInnerXZ_Private(const MtVector3& pos) const;
        MtVector3 closestSub(const MtVector3& pos, const MtVector3& p0, const MtVector3& p0_, const MtVector3& p1, const MtVector3& p1_, f32& len) const;
        bool distanceSqSub(const MtRay& ray, const MtVector3& p0, const MtVector3& p0_, const MtVector3& p1, const MtVector3& p1_, MtVector3& pos) const;
        bool isConvex_Private() const;
        void updateConcaveParam();
        void updateConcaveCrossPos();
        MtTriangle getBottomTriangle_Private(u32 TriangleIndex) const;
        MtTriangle getSideTriangle_Private(u32 SideIndex, u32 TriangleIndex) const;
        void repairHeightAndBottom();
    protected:
        f32 mHeight;  // offset: 0x10
        f32 mBottom;  // offset: 0x14
        u32 mConcaveStatus;  // offset: 0x18
        bool mFlgConvex;  // offset: 0x1c
        MtVector3 mVertex[4];  // offset: 0x20
        MtVector3 mConcaveCrossPos;  // offset: 0x60
    public:
        static MyDTI DTI;
        static const u32 VERTEX_NUM = 4;
    };
}  // namespace nZone

inline MtVector3 nZone::ShapeInfoAABB::getVertex000() const {
    return this->mAABB.minpos;
}

inline MtVector3 nZone::ShapeInfoAABB::getVertex111() const {
    return this->mAABB.maxpos;
}

inline f32 nZone::ShapeInfoArea::getBottom() const {
    return this->mBottom;
}

inline f32 nZone::ShapeInfoArea::getHeight() const {
    return this->mHeight;
}

inline void* nZone::ShapeInfoBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nZone::ShapeInfoCapsule::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline f32 nZone::ShapeInfoCone::getHeight() const {
    return this->mHeight;
}

inline void nZone::ShapeInfoCylinder::setParam(const MtCylinder& c) {
    this->mCylinder = c;
}

inline nZone::ShapeInfoBase::ShapeInfoBase() : mDecay(1.0f), mIsNativeData(false) {
}

inline void nZone::ShapeInfoArea::repairHeightAndBottom() {
    if (!(this->mHeight >= 0.0f)) {
        this->mBottom += this->mHeight;
        this->mHeight = -this->mHeight;
        this->mVertex[0].y = this->mBottom;
        this->mVertex[1].y = this->mBottom;
        this->mVertex[2].y = this->mBottom;
        this->mVertex[3].y = this->mBottom;
    }
}

inline void nZone::ShapeInfoCone::setHeight(f32 height) {
    this->mHeight = !(height > 0.001f) ? 0.001f : height;
}

inline void* nZone::ShapeInfoGlobal::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nZone::ShapeInfoLine::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline f32 nZone::ShapeInfoOBB::getHeight() const {
    return this->mOBB.extent.y + this->mOBB.extent.y;
}

inline void* nZone::ShapeInfoPanel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nZone::ShapeInfoPoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nZone::cAllocaterIntermediate::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nZone::cAllocaterIntermediate::cAllocaterIntermediate() {
}

inline void* nZone::cContentsPool::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nZone::cContentsPool::cContentsList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nZone::cContentsPool::cContentsList::cContentsList(s32 DefaultGroupID) : mGroupID(DefaultGroupID), mFlgNativeData(false) {
    memset(mRunCounter, 0, sizeof(mRunCounter));
}

inline nZone::ShapeInfoGlobal::ShapeInfoGlobal() {
}

inline void nZone::cLayoutElement::deleteShape() {
    if (!mFlgShallowCopyShape) {
        if (mpShapeInfo != nullptr) {
            delete mpShapeInfo;
            mpShapeInfo = nullptr;
        }
    }
    mpShapeInfo = nullptr;
    mFlgShallowCopyShape = false;
}

inline u32 nZone::cContentsPool::cContentsList::getZoneContentsNum() const {
    return this->mZoneContentsArray.mLength;
}

inline s32 nZone::cLayoutElement::getPriority() const {
    return this->mPriority;
}

inline nZone::ShapeInfoBase* nZone::cLayoutElement::getShapeInfo() const {
    return this->mpShapeInfo;
}

inline s32 nZone::cLayoutElement::getContentsPoolID() const {
    return this->mContentsPoolID;
}

inline u32 nZone::cLayoutElement::getIndex() const {
    return this->mIndex;
}

inline MtObject* nZone::cLayoutElement::getExtendObj() const {
    return this->mpExtendObj;
}

inline u32 nZone::cLayoutElement::getUniqueID() const {
    return this->mUniqueID;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"
#include "cZoneContents.h"

template <typename CONTENTS_TYPE>
CONTENTS_TYPE* nZone::cLayoutElement::getContentsOf(u32 index) const {
    if (index >= getContentsNum()) {
        return nullptr;
    }
    nZone::cContentsPool::cContentsList* pContentsList = getContentsList();
    if (pContentsList == nullptr) {
        return nullptr;
    }
    cZoneContents* t0 = pContentsList->getZoneContents(index);
    if (t0 == nullptr) {
        return nullptr;
    }
    const MtDTI* pTargetContentsDTI = pContentsList->getZoneContentsDTI(index);
    if (pTargetContentsDTI->getID() == CONTENTS_TYPE::DTI.getID()) {
        return static_cast<CONTENTS_TYPE*>(t0);
    }
    return nullptr;
}

inline MtVector3 nZone::ShapeInfoArea::getInternalPos() const {
    // unproven
            MtVector3 pos = MtVector3::Zero;
            for (u32 i = 0; i < 4; i++) {
                pos += mVertex[i];
            }
            return pos * 0.25f + MtVector3(0.0f, mHeight * 0.5f, 0.0f);
}

inline MtVector3 nZone::ShapeInfoArea::getSupportConst(const MtVector3& v) const {
    // unproven
            return getSupport(v);
}

inline bool nZone::ShapeInfoArea::isInnerXZ_Private(const MtVector3& pos) const {
    const auto intersect2D = [](const MtVector2& pos2D, const MtVector2* v) -> bool {
        const MtVector2 edge0 = v[1] - v[0], edge1 = v[2] - v[1], edge2 = v[0] - v[2];
        const MtVector2 diff0 = pos2D - v[0], diff1 = pos2D - v[1], diff2 = pos2D - v[2];
        const f32 cross0 = edge0.y * diff0.x - edge0.x * diff0.y;
        const f32 cross1 = edge1.y * diff1.x - edge1.x * diff1.y;
        const f32 cross2 = edge2.y * diff2.x - edge2.x * diff2.y;
        if (0.0f > cross0 || 0.0f > cross1 || 0.0f > cross2) {
            return false;
        }
        return true;
    };
    const MtTriangle tri0 = getBottomTriangle_Private(0);
    const MtVector2 pos0(pos.x, pos.z);
    const MtVector2 tri2D0[3] = {MtVector2(tri0.p0.x, tri0.p0.z), MtVector2(tri0.p1.x, tri0.p1.z), MtVector2(tri0.p2.x, tri0.p2.z)};
    if (intersect2D(pos0, tri2D0)) {
        return true;
    }
    const MtTriangle tri1 = getBottomTriangle_Private(1);
    const MtVector2 pos1(pos.x, pos.z);
    const MtVector2 tri2D1[3] = {MtVector2(tri1.p0.x, tri1.p0.z), MtVector2(tri1.p1.x, tri1.p1.z), MtVector2(tri1.p2.x, tri1.p2.z)};
    return intersect2D(pos1, tri2D1);
}

inline const MtVector3& nZone::ShapeInfoPanel::getVertex(u32 index) const {
    return mVertex[index];
}

inline nZone::cContentsPool::cContentsList* nZone::cContentsPool::getContentsList(u32 GroupIndex) const {
    // unproven
    return static_cast<cContentsList*>(mContentsListArray.mpArray[GroupIndex]);
}

inline u32 nZone::cContentsPool::getContentsListNum() const {
    return mContentsListArray.mLength;
}

inline u32 nZone::cContentsPool::cContentsList::getRunCounter(u32 ThreadIndex) const {
    // unproven
    return mRunCounter[ThreadIndex];
}

inline cZoneContents* nZone::cContentsPool::cContentsList::getZoneContents(u32 index) {
    return static_cast<cZoneContents*>(mZoneContentsArray.at(index));
}

inline const MtDTI* nZone::cContentsPool::cContentsList::getZoneContentsDTI(u32 index) const {
    return &mZoneContentsArray.at(index)->getDTI();
}

inline void nZone::cContentsPool::cContentsList::updateRunCounter(u32 counter, u32 ThreadIndex) {
    // unproven
    mRunCounter[ThreadIndex] = counter;
}

inline u32 nZone::cLayoutElement::getContentsSize() const {
    return getContentsNum();
}

inline s32 nZone::cLayoutElement::getGroupID() const {
    return mGroupID;
}

inline u32 nZone::cLayoutElement::getIndexOfLayoutGroup() const {
    // unproven
    return mIndexOfLayoutGroup;
}

inline u32 nZone::cLayoutElement::getLayoutGroupIndex() const {
    return mLayoutGroupIndex;
}

inline const nZone::ShapeInfoBase* nZone::cLayoutElement::getShapeInfoConst() const {
    return mpShapeInfo;
}

inline nZone::cContentsPool::cContentsList* nZone::cLayoutElement::getUseContentsList() const {
    // unproven
    return mpContentsPool->getContentsList(mContentsPoolID);
}

inline bool nZone::cLayoutElement::isDynamic() const {
    return mIsDynamic;
}

inline void nZone::ShapeInfoAABB::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nZone::ShapeInfoAABB::DTI)->memFree(p_addr);
}

inline void nZone::ShapeInfoArea::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nZone::ShapeInfoArea::DTI)->memFree(p_addr);
}

inline void nZone::ShapeInfoBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nZone::ShapeInfoBase::DTI)->memFree(p_addr);
}

inline void nZone::ShapeInfoCapsule::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nZone::ShapeInfoCapsule::DTI)->memFree(p_addr);
}

inline void nZone::ShapeInfoCone::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nZone::ShapeInfoCone::DTI)->memFree(p_addr);
}

inline void nZone::ShapeInfoCylinder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nZone::ShapeInfoCylinder::DTI)->memFree(p_addr);
}

inline void nZone::ShapeInfoGlobal::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nZone::ShapeInfoGlobal::DTI)->memFree(p_addr);
}

inline void nZone::ShapeInfoLine::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nZone::ShapeInfoLine::DTI)->memFree(p_addr);
}

inline void nZone::ShapeInfoOBB::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nZone::ShapeInfoOBB::DTI)->memFree(p_addr);
}

inline void nZone::ShapeInfoPanel::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nZone::ShapeInfoPanel::DTI)->memFree(p_addr);
}

inline void nZone::ShapeInfoPoint::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nZone::ShapeInfoPoint::DTI)->memFree(p_addr);
}

inline void nZone::ShapeInfoSphere::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nZone::ShapeInfoSphere::DTI)->memFree(p_addr);
}

inline void nZone::cContentsPool::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nZone::cContentsPool::DTI)->memFree(p_addr);
}

inline void nZone::cContentsPool::cContentsList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nZone::cContentsPool::cContentsList::DTI)->memFree(p_addr);
}

inline void* nZone::cLayoutElement::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nZone::cLayoutElement::DTI)->memAlloc(sz, align, ::nZone::cLayoutElement::DTI.::MtDTI::mID);
}

inline void nZone::cLayoutElement::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nZone::cLayoutElement::DTI)->memFree(p_addr);
}
