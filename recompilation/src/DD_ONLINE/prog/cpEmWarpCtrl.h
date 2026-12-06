#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cpComponent.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class rEmWarpParam;
class uDDOModel;

// Declarations
class cpEmWarpCtrl;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cpEmWarpCtrl : public cpComponent
{
public:
    enum POS_COND
    {
        POS_COND_UNKNOWN = 0,
        POS_COND_SELECTED = 1,
        POS_COND_OUT_TERRITORY = 2,
        POS_COND_NO_NAVI_MESH = 3,
        POS_COND_NO_GROUND = 4,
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
    cpEmWarpCtrl();
    virtual ~cpEmWarpCtrl();
    virtual void setOwner(MtObject* pOwner);  // vtable slot 14
    void setResource(rEmWarpParam* pRes);
    virtual void setup();  // vtable slot 6
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 11
    MtVector3 searchWarpPoint(u32 index, u32 range);
    MtVector3 getWarpTargetPos() const;
    MtVector3 getCandidatePos(u32) const;
public:
    uDDOModel* mpModel;  // offset: 0x50
private:
    rEmWarpParam* mprEmWarpParam;  // offset: 0x58
    MtVector3 mWarpTargetPos;  // offset: 0x60
    MtVector3 mCandidatePos[8];  // offset: 0x70
    POS_COND mCandidatePosCond[8];  // offset: 0xf0
public:
    static MyDTI DTI;
    static const u32 EM_ACT_WARP_POINT_MAX = 8;
};

inline void* cpEmWarpCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* cpEmWarpCtrl::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpEmWarpCtrl::DTI);
}

inline void cpEmWarpCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpEmWarpCtrl::DTI)->memFree(p_addr);
}
