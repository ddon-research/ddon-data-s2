#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"

// Forward declarations
class MtAllocator;
class MtCapsule;
class MtDTI;
class MtQuaternion;
class MtVector3;
class cHitGeom;
class cpJob09;
class uDDOModel;
class uShlAlchemy;
class uShlStateSurveillance;

// Declarations
namespace nShlStick { class cStickObjectCtrl; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

namespace nShlStick {
    class cStickObjectCtrl : public ::MtObject
    {
        friend class ::cpJob09;
        friend class ::uShlAlchemy;
        friend class ::uShlStateSurveillance;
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
        cStickObjectCtrl();
        virtual ~cStickObjectCtrl();
        virtual void updatePtr();  // vtable slot 6
        bool findStickCapsule(uDDOModel* pMod, const MtVector3& pos);
        void storeStickInfo(const cHitGeom* pGeom, uDDOModel* pDDOModel);
        bool calcHitPos(const MtCapsule& cap, const MtVector3& pos, MtVector3* pPos, MtVector3* pNormal, f32 offset);
        void setTargetUID(u32);
        void setJoint0(u32);
        void setOffset0(const MtVector3&);
        const uDDOModel* getStickModel() const;
        void copy(const nShlStick::cStickObjectCtrl& ctrl);
    public:
        u32 mTargetUID;  // offset: 0x8
        u32 mShape;  // offset: 0xc
        s32 mJoint0;  // offset: 0x10
        s32 mJoint1;  // offset: 0x14
        MtVector3 mOffset0;  // offset: 0x20
        MtVector3 mOffset1;  // offset: 0x30
        MtVector3 mStickPos;  // offset: 0x40
        MtQuaternion mTgtQuat;  // offset: 0x50
        uDDOModel* mpStickModel;  // offset: 0x60
        MtCapsule mCapsule;  // offset: 0x70
        bool mIsCalcOnce;  // offset: 0xa0
        static MyDTI DTI;
    };
}  // namespace nShlStick

inline void* nShlStick::cStickObjectCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nShlStick::cStickObjectCtrl::~cStickObjectCtrl() {
    return;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

__attribute__((used)) inline void nShlStick::cStickObjectCtrl::copy(const nShlStick::cStickObjectCtrl& ctrl) {
    mTargetUID = ctrl.mTargetUID;
    mShape = ctrl.mShape;
    mJoint0 = ctrl.mJoint0;
    mJoint1 = ctrl.mJoint1;
    mOffset0 = ctrl.mOffset0;
    mOffset1 = ctrl.mOffset1;
    mStickPos = ctrl.mStickPos;
    mTgtQuat = ctrl.mTgtQuat;
    mpStickModel = ctrl.mpStickModel;
    mCapsule = ctrl.mCapsule;
}

inline const uDDOModel* nShlStick::cStickObjectCtrl::getStickModel() const {
    // unproven
    return mpStickModel;
}

inline void* nShlStick::cStickObjectCtrl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nShlStick::cStickObjectCtrl::DTI)->memAlloc(sz, align, ::nShlStick::cStickObjectCtrl::DTI.::MtDTI::getID());
}

inline void nShlStick::cStickObjectCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nShlStick::cStickObjectCtrl::DTI)->memFree(p_addr);
}
