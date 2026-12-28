#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "rRigidBody.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtDataWriter;
struct MtFloat3A;
class MtObject;
class MtQuaternion;
class MtStream;
class uRagdoll;

// Declarations
class rRagdoll;

// Type aliases from DWARF
using BYTE = unsigned char;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class rRagdoll : public rRigidBody
{
    friend class uRagdoll;
public:
    class MyDTI;
    struct HEADER;
    struct SUPPORT_POLYGON;
    struct RIGID_BODY;
    struct JOINT;
    struct LIMIT;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct SUPPORT_POLYGON
    {
    public:
        struct VERTEX;
    public:
        struct VERTEX
        {
        public:
            MtFloat3A Position;  // offset: 0x0
            s32 RigidBodyIndex;  // offset: 0xc
        };
    public:
        VERTEX* Vertex;  // offset: 0x0
        u32 NumVertex;  // offset: 0x8
    };
public:
    struct RIGID_BODY
    {
    public:
        enum ATTRIBUTE
        {
            ATTRIBUTE_ROOT = 0,
            ATTRIBUTE_FOOT = 1,
        };
    public:
        bool isRoot() const;
        bool isFoot() const;
    public:
        u32 Attribute;  // offset: 0x0
        u32 Parent : 8;  // offset: 0x4
        u32 Child : 8;  // offset: 0x4
        u32 Sibling : 8;  // offset: 0x4
        u32 Reserve : 8;  // offset: 0x4
        f32 RateOfMass;  // offset: 0x8
        u32 reserve1;  // offset: 0xc
    };
public:
    struct JOINT
    {
    public:
        enum ATTRIBUTE
        {
            ATTRIBUTE_LEG = 0,
            ATTRIBUTE_CONE_TWIST = 1,
            ATTRIBUTE_HINGE = 2,
            ATTRIBUTE_MAX = 3,
        };
    public:
        bool isLeg() const;
    public:
        MtFloat3A Position;  // offset: 0x0
        u32 ParentIndex;  // offset: 0xc
        u32 ChildIndex;  // offset: 0x10
        u32 JointNo;  // offset: 0x14
        u32 DirectionJointNo;  // offset: 0x18
        f32 Stiffness;  // offset: 0x1c
        MtQuaternion LocalRotation;  // offset: 0x20
        MtFloat3A ParentLocalPosition;  // offset: 0x30
        u32 Attribute;  // offset: 0x3c
        MtFloat3A ChildLocalPosition;  // offset: 0x40
        u32 Parent : 8;  // offset: 0x4c
        u32 Child : 8;  // offset: 0x4c
        u32 Sibling : 8;  // offset: 0x4c
        u32 Reserve : 8;  // offset: 0x4c
    };
public:
    struct LIMIT
    {
    public:
        MtQuaternion AdditionalRotation;  // offset: 0x0
        MtFloat3A MinLimit;  // offset: 0x10
        u32 Attribute;  // offset: 0x1c
        MtFloat3A MaxLimit;  // offset: 0x20
        u32 reserve;  // offset: 0x2c
    };
public:
    struct alignas(16) HEADER
    {
    public:
        u32 Magic;  // offset: 0x0
        u32 Version;  // offset: 0x4
        u32 NumRigidBody : 16;  // offset: 0x8
        u32 NumJoint : 8;  // offset: 0x8
        u32 NumLimitGroup : 8;  // offset: 0x8
        u32 NumGeometry : 16;  // offset: 0xc
        u32 NumParameter : 16;  // offset: 0xc
        f32 TotalMass;  // offset: 0x10
        u32 RootRigidBodyIndex;  // offset: 0x14
        rRagdoll::SUPPORT_POLYGON SupportPolygon;  // offset: 0x18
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
    rRagdoll();
    virtual ~rRagdoll();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual bool save(MtStream& output);  // vtable slot 12
    virtual bool load(MtStream& input);  // vtable slot 11
protected:
    bool saveCore(MtDataWriter& writer);
    bool loadCore(MtDataReader& reader);
public:
    virtual void clear();  // vtable slot 15
protected:
    u32 getNumRigidBody() const;
    u32 getNumJoint() const;
    u32 getNumLimitGroup() const;
    f32 getTotalMass() const;
public:
    const RIGID_BODY* getRigidBody(const u32 index) const;
    const JOINT* getJoint(const u32 index) const;
    const LIMIT* getLimit() const;
protected:
    const SUPPORT_POLYGON& getSupportPolygon();
    u32 getRootRigidBodyIndex();
    rRigidBody* getRigidBodyResource();
private:
    HEADER mHeader;  // offset: 0xb0
    BYTE* mBuffer;  // offset: 0xe0
    RIGID_BODY* mRigidBody;  // offset: 0xe8
    JOINT* mJoint;  // offset: 0xf0
    LIMIT* mLimit;  // offset: 0xf8
public:
    static const u32 INVALID_RIGID_BODY_INDEX = 255;
    static const u32 INVALID_JOINT_INDEX = 255;
    static MyDTI DTI;
};

inline void* rRagdoll::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* rRagdoll::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rRagdoll::DTI);
}

inline const rRagdoll::JOINT* rRagdoll::getJoint(const u32 index) const {
    return &mJoint[index];
}

inline u32 rRagdoll::getNumJoint() const {
    return mHeader.NumJoint;
}

inline const rRagdoll::RIGID_BODY* rRagdoll::getRigidBody(const u32 index) const {
    return &mRigidBody[index];
}

inline bool rRagdoll::RIGID_BODY::isRoot() const {
    return (Attribute & (1 << ATTRIBUTE_ROOT)) != 0;
}

inline void rRagdoll::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rRagdoll::DTI)->memFree(p_addr);
}
