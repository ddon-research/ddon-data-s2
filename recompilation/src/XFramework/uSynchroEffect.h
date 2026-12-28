#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "cEffect.h"
#include "uAdhesion.h"
#include "uGrassWind.h"
#include "uModelEx.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cDraw;
class cEffectTransparency;
class cSynchronization;
class cUnit;
namespace nDraw { class Material; }
class rModel;

// Declarations
class uSynchroAdhesion;
class uSynchroGrassWindDirection;
class uSynchroGrassWindLine;
class uSynchroGrassWindPoint;
class uSynchroModel;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uSynchroAdhesion : public uAdhesion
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
    uSynchroAdhesion();
    uSynchroAdhesion(cUnit* pParent, bool LimitFlag);
    virtual ~uSynchroAdhesion();
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual void moveAfter();  // vtable slot 10
    void update(cUnit* pParent);
    void setTransparency(const cEffectTransparency& Param);
    void enableCulling(const MtVector3& Pos, f32 DistSq);
    void disableCulling();
    void enableBoundary(const cSynchronization::BoundaryParam& Param);
    void disableBoundary();
private:
    cSynchronization mSynchronization;  // offset: 0xb0
    cEffectTransparency mTransparencyParam;  // offset: 0x120
    bool mLimitFlag;  // offset: 0x140
public:
    static MyDTI DTI;
};

class uSynchroGrassWindDirection : public uGrassWindDirection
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
    uSynchroGrassWindDirection();
    uSynchroGrassWindDirection(cUnit* pParent);
    virtual ~uSynchroGrassWindDirection();
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
private:
    cSynchronization mSynchronization;  // offset: 0x1050
public:
    static MyDTI DTI;
};

class uSynchroGrassWindLine : public uGrassWindLine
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
    uSynchroGrassWindLine();
    uSynchroGrassWindLine(cUnit* pParent);
    virtual ~uSynchroGrassWindLine() {}
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
private:
    cSynchronization mSynchronization;  // offset: 0x1030
public:
    static MyDTI DTI;
};

class uSynchroGrassWindPoint : public uGrassWindPoint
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
    uSynchroGrassWindPoint();
    uSynchroGrassWindPoint(cUnit* pParent);
    virtual ~uSynchroGrassWindPoint() {}
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
private:
    cSynchronization mSynchronization;  // offset: 0x10c0
public:
    static MyDTI DTI;
};

class uSynchroModel : public uModelSymmetry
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
    uSynchroModel();
    uSynchroModel(cUnit* pParent);
    virtual ~uSynchroModel() {}
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    virtual void draw(cDraw* pDraw);  // vtable slot 12
    void update(u32 DrawMode, u32 DrawView, const cEffectTransparency& Param);
    void enableCulling(const MtVector3& Pos, f32 DistSq);
    void disableCulling();
    void enableBoundary(const cSynchronization::BoundaryParam& Param);
    void disableBoundary();
    void setSymmetryFlag(bool Flag);
protected:
    virtual void drawModel(cDraw* pdraw, rModel* pmod, nDraw::Material* * pmaterials, const MtVector3& cpos, s32 basecullmask, s32 shadow_cullmask);  // vtable slot 33
private:
    cSynchronization mSynchronization;  // offset: 0x11b0
    cEffectTransparency mTransparencyParam;  // offset: 0x1220
    bool mSymmetryFlag;  // offset: 0x1240
public:
    static MyDTI DTI;
};

inline void* uSynchroAdhesion::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uSynchroGrassWindDirection::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uSynchroGrassWindDirection::~uSynchroGrassWindDirection() {
}

inline void* uSynchroGrassWindLine::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uSynchroGrassWindPoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uSynchroModel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* uSynchroAdhesion::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uSynchroAdhesion::DTI);
}

inline uSynchroGrassWindDirection::uSynchroGrassWindDirection() : uGrassWindDirection(MtFloat3(0.0f, 0.0f, 1.0f)) {
}

inline uSynchroGrassWindDirection::uSynchroGrassWindDirection(cUnit* pParent) : uGrassWindDirection(MtFloat3(0.0f, 0.0f, 1.0f)) {
    // unproven
    mSynchronization.init(pParent);
}

inline MtAllocator* uSynchroGrassWindLine::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uSynchroGrassWindLine::DTI);
}

inline uSynchroGrassWindLine::uSynchroGrassWindLine() : uGrassWindLine(MtFloat3(0.0f, 0.0f, 0.0f), MtFloat3(0.0f, 0.0f, 0.0f), 100.0f) {
}

inline uSynchroGrassWindLine::uSynchroGrassWindLine(cUnit* pParent) : uGrassWindLine(MtFloat3(0.0f, 0.0f, 0.0f), MtFloat3(0.0f, 0.0f, 0.0f), 100.0f) {
    // unproven
    mSynchronization.init(pParent);
}

inline MtAllocator* uSynchroGrassWindPoint::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uSynchroGrassWindPoint::DTI);
}

inline uSynchroGrassWindPoint::uSynchroGrassWindPoint() : uGrassWindPoint(MtFloat3(0.0f, 0.0f, 0.0f), 100.0f) {
}

inline uSynchroGrassWindPoint::uSynchroGrassWindPoint(cUnit* pParent) : uGrassWindPoint(MtFloat3(0.0f, 0.0f, 0.0f), 100.0f) {
    // unproven
    mSynchronization.init(pParent);
}

inline MtAllocator* uSynchroModel::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uSynchroModel::DTI);
}

inline void uSynchroModel::setSymmetryFlag(bool Flag) {
    mSymmetryFlag = Flag;
}

inline void uSynchroAdhesion::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSynchroAdhesion::DTI)->memFree(p_addr);
}

inline void uSynchroGrassWindDirection::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSynchroGrassWindDirection::DTI)->memFree(p_addr);
}

inline void uSynchroGrassWindLine::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSynchroGrassWindLine::DTI)->memFree(p_addr);
}

inline void uSynchroGrassWindPoint::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSynchroGrassWindPoint::DTI)->memFree(p_addr);
}

inline void uSynchroModel::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSynchroModel::DTI)->memFree(p_addr);
}
