#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive3D.h"
#include "uGrassEffect.h"

// Forward declarations
class MtAABB;
class MtAllocator;
class MtDTI;
struct MtFloat3;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtSphere;
class MtUI;
class MtVector3;
class MtVector4;
class uCoord;

// Declarations
class uGrassMark;
class uGrassMarkLine;
class uGrassMarkPoint;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGrassMark : public uGrassEffect
{
public:
    enum GRASSMARKTYPE
    {
        GMT_UNKNOWN = 16,
        GMT_DIRECTION = 17,
        GMT_POINT = 18,
        GMT_LINE = 20,
    };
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
    uGrassMark(f32 Mark, f32 Freeze, f32 ColorTeak, u32 Priority);
    virtual ~uGrassMark();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void getAABB(MtAABB& aabb) {}  // vtable slot 24
    MtVector4 getParams();
    virtual MtVector4 getInfo();  // vtable slot 25
    virtual MtVector4 getInfo2();  // vtable slot 26
    u32 getType();
    void setMark(f32);
    void setFreeze(f32);
    void setColorTeak(f32);
protected:
    u32 mType;  // offset: 0xf7c
    f32 mMark;  // offset: 0xf80
    f32 mFreeze;  // offset: 0xf84
    f32 mColorTeak;  // offset: 0xf88
public:
    static MyDTI DTI;
};

class uGrassMarkLine : public uGrassMark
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
    uGrassMarkLine(MtFloat3 Tail, MtFloat3 Head, f32 Attenuation);
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
    virtual bool getBoundary(MtSphere* sphere);  // vtable slot 13
    virtual void getAABB(MtAABB& aabb);  // vtable slot 24
    virtual MtVector4 getInfo();  // vtable slot 25
    virtual MtVector4 getInfo2();  // vtable slot 26
    void setParent(uCoord*, s32, s32);
    void setHeadPoint(const MtVector3&);
    void setTailPoint(const MtVector3&);
    MtVector3 getHeadPoint();
    MtVector3 getTailPoint();
    void setHeadAttenuation(f32);
    void setTailAttenuation(f32);
    f32 getHeadAttenuation(f32) const;
    f32 getTailAttenuation(f32) const;
protected:
    MtAABB mAABB;  // offset: 0xf90
    MtVector3 mOrigin;  // offset: 0xfb0
    MtVector3 mAxis;  // offset: 0xfc0
    MtVector3 mHeadPoint;  // offset: 0xfd0
    MtVector3 mTailPoint;  // offset: 0xfe0
    f32 mHeadAttenuation;  // offset: 0xff0
    f32 mTailAttenuation;  // offset: 0xff4
    uCoord* mpParent;  // offset: 0xff8
    s32 mHeadParentNo;  // offset: 0x1000
    s32 mTailParentNo;  // offset: 0x1004
public:
    static MyDTI DTI;
};

class uGrassMarkPoint : public uGrassMark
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
    uGrassMarkPoint(MtFloat3 point, f32 attenuation);
    virtual ~uGrassMarkPoint();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
    virtual bool getBoundary(MtSphere* sphere);  // vtable slot 13
    virtual void getAABB(MtAABB& aabb);  // vtable slot 24
    virtual MtVector4 getInfo();  // vtable slot 25
protected:
    MtAABB mAABB;  // offset: 0xf90
    MtVector3 mWorldPos;  // offset: 0xfb0
    MtVector3 mPoint;  // offset: 0xfc0
    f32 mAttenuation;  // offset: 0xfd0
    uCoord* mpParent;  // offset: 0xfd8
    s32 mParentNo;  // offset: 0xfe0
public:
    static MyDTI DTI;
};

inline void* uGrassMark::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGrassMarkLine::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGrassMarkPoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGrassMarkPoint::~uGrassMarkPoint() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* uGrassMarkLine::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uGrassMarkLine::DTI);
}

inline MtAllocator* uGrassMarkPoint::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uGrassMarkPoint::DTI);
}

inline uGrassMarkPoint::uGrassMarkPoint(MtFloat3 point, f32 attenuation) : uGrassMark(1.0f, 0.0f, 0.0f, 127), mPoint(point), mAttenuation(attenuation), mpParent(nullptr), mParentNo(-1) {
    mType = GMT_POINT;
}

inline void uGrassMark::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGrassMark::DTI)->memFree(p_addr);
}

inline void uGrassMarkLine::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGrassMarkLine::DTI)->memFree(p_addr);
}

inline void uGrassMarkPoint::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGrassMarkPoint::DTI)->memFree(p_addr);
}
