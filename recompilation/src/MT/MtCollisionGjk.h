#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "MtCollisionSimplexSolver.h"
#include "MtDTI.h"
#include "MtMath.h"
#include "MtObject.h"

// Forward declarations
class MtAllocator;
namespace MtCollisionUtil { class MtSimplexSolver; }
class MtColor;
struct MtContact;
class MtDTI;
class MtGeomConvex;
class MtLineSegment;
class MtRay;
class MtVector3;

// Declarations
class MtCollisionGjk;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class MtCollisionGjk : public MtObject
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
    MtCollisionGjk(f32 GjkEpsilon, u32 GjkLoopMax, f32 EpaEpsilon, f32 SimplexSolverEpsilon);
    virtual ~MtCollisionGjk() {}
    bool intersectLegacy(const MtGeomConvex&, const MtGeomConvex&);
    bool closestLegacy(const MtGeomConvex&, const MtGeomConvex&, MtContact*, MtContact*);
    bool find(const MtRay& ray, const MtGeomConvex& Geom1, f32* pLsToi, MtContact* pContact1);
    bool find(const MtLineSegment& ls, const MtGeomConvex& Geom1, f32* pLsToi, MtContact* pContact1);
    bool findLegacy(const MtGeomConvex&, const MtGeomConvex&, const MtVector3&, MtContact*, MtContact*);
    bool contactLegacy(const MtGeomConvex&, const MtGeomConvex&, const MtVector3&, const MtVector3&, MtContact*, MtContact*);
    bool calcTOI(const MtGeomConvex& Geom0, const MtGeomConvex& Geom1, const MtVector3& v0, MtContact* pContact0, MtContact* pContact1);
    bool calcTOI(const MtGeomConvex& Geom0, const MtGeomConvex& Geom1, const MtVector3& v0, const MtVector3& v1, MtContact* pContact0, MtContact* pContact1);
    void setConvexA(MtGeomConvex*);
    void setConvexB(MtGeomConvex*);
    MtGeomConvex* getConvexA();
    MtGeomConvex* getConvexB();
    bool isEndGjkLoopFast(const MtVector3&, MtVector3&);
    bool isEndGjkLoop(const MtVector3& SeparateAxis, MtVector3& w, f32 epsilon);
    void testDrawPt(MtVector3&, MtColor);
    void testDrawLine(MtVector3&, MtVector3&, MtColor);
protected:
    void testDrawSolverVertex(MtCollisionUtil::MtSimplexSolver& solver, u32 LoopCount, const MtVector3& s);
public:
    template <typename MINKOWDKI_DIFF> bool calcTOICoreTemplate(MINKOWDKI_DIFF& convex, const MtVector3& RBase, MtContact* pContact0, MtContact* pContact1);
    template <typename MINKOWDKI_DIFF> bool calcTOICoreTemplate(MINKOWDKI_DIFF& convex, const MtVector3& RBase, MtCollisionUtil::MtSimplexSolver& solver, MtContact* pContact0, MtContact* pContact1);
    template <typename CONVEX0, typename CONVEX1> bool intersect(const CONVEX0& Geom0, const CONVEX1& Geom1);
    template <typename CONVEX0, typename CONVEX1> bool closest(const CONVEX0& Geom0, const CONVEX1& Geom1, MtContact* pContact0, MtContact* pContact1);
    template <typename CONVEX0, typename CONVEX1> bool find(const CONVEX0& Geom0, const CONVEX1& Geom1, const MtVector3& v0, MtContact* pContact0, MtContact* pContact1, bool FlgEnableNoHitClosest);
    template <typename CONVEX0, typename CONVEX1> bool contact(const CONVEX0& Geom0, const CONVEX1& Geom1, const MtVector3& v0, const MtVector3& v1, MtContact* pContact0, MtContact* pContact1);
    template <typename CONVEX0, typename CONVEX1> bool calcTOITemplateV2(const CONVEX0& Geom0, const CONVEX1& Geom1, const MtVector3& v0, const MtVector3& v1, MtContact* pContact0, MtContact* pContact1);
    template <typename CONVEX0, typename CONVEX1> bool calcTOITemplateV1(const CONVEX0& Geom0, const CONVEX1& Geom1, const MtVector3& v0, MtContact* pContact0, MtContact* pContact1);
public:
    MtCollisionUtil::MtSimplexSolver mSolver;  // offset: 0x10
    u32 mIteration;  // offset: 0x190
    f32 mEpsilon;  // offset: 0x194
    f32 mEpaEpsilon;  // offset: 0x198
    f32 mSimplexSolverEpsilon;  // offset: 0x19c
protected:
    MtGeomConvex* mpConvexA;  // offset: 0x1a0
    MtGeomConvex* mpConvexB;  // offset: 0x1a8
    MtVector3 mCachedSeparateAxis;  // offset: 0x1b0
public:
    static MyDTI DTI;
    static const f32 DEFAULT_EPSILON;
};

inline void* MtCollisionGjk::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "MtCollision.h"
#include "MtCollisionEpa.h"

template <typename MINKOWDKI_DIFF>
bool MtCollisionGjk::calcTOICoreTemplate(MINKOWDKI_DIFF& convex, const MtVector3& RBase, MtCollisionUtil::MtSimplexSolver& solver, MtContact* pContact0, MtContact* pContact1) {
    MtVector3 r = RBase;
    f32 rLenSq = r.lengthSq();
    solver.init();
    MtVector3 rn;
    if (rLenSq < mEpsilon) {
        rn = r = MtVector3::AxisX;
    } else {
        rn = r.normalizeFast();
    }
    MtVector3 s = MtVector3::Zero;
    f32 t = 0.0f;
    MtVector3 origin = MtVector3::Zero;
    MtVector3 v = s - convex.getSupportMargin(rn);
    MtVector3 vn = v.normalizeFast();
    MtVector3 p = convex.getSupportMargin(vn);
    MtVector3 w = s - p;
    f32 dot_v_w = w.innerProduct(v);
    f32 dot_v_r = v.innerProduct(r);
    f32 vLenSq = v.lengthSq();
    MtVector3 n = MtVector3::Zero;
    bool ret = true;
    if (vLenSq > mEpsilon) {
        for (u32 i = 0; i < mIteration; i++) {
            if (dot_v_w > 0.0f) {
                if (dot_v_r >= 0.0f) {
                    return false;
                }
                t -= dot_v_w / dot_v_r;
                s = r * t;
                solver.init();
                w = s - p;
                if (t > 1.0f) {
                    return false;
                }
                n = v;
            }
            if (!solver.addVertex(w, convex.getLastSupportA(), convex.getLastSupportB())) {
                break;
            }
            if (!solver.update(v, i)) {
                return false;
            }
            vLenSq = v.lengthSq();
            vn = v.normalize();
            if (vLenSq <= mEpsilon) {
                break;
            }
            p = convex.getSupportMargin(vn);
            w = s - p;
            dot_v_r = v.innerProduct(r);
            dot_v_w = v.innerProduct(w);
        }
    }
    n = n.normalize();
    if (pContact0 != nullptr) {
        pContact0->initialize(MtVector3::Zero, n, 0.0f, t, true);
    }
    if (pContact1 != nullptr) {
        pContact1->initialize(MtVector3::Zero, -n, 0.0f, t, true);
    }
    return ret;
}

template <typename CONVEX0, typename CONVEX1>
bool MtCollisionGjk::calcTOITemplateV1(const CONVEX0& Geom0, const CONVEX1& Geom1, const MtVector3& v0, MtContact* pContact0, MtContact* pContact1) {
    // unproven
    MtCollisionUtil::MtMinkowskiDiffBase<CONVEX0, CONVEX1> convex(&Geom0, &Geom1);
    const MtVector3 RBase = -v0;
    MtCollisionUtil::MtSimplexSolver solver(mSimplexSolverEpsilon);
    return calcTOICoreTemplate(convex, RBase, solver, pContact0, pContact1);
}

inline MtCollisionGjk::MtCollisionGjk(f32 GjkEpsilon, u32 GjkLoopMax, f32 EpaEpsilon, f32 SimplexSolverEpsilon) : mSolver(SimplexSolverEpsilon) {
    mpConvexA = nullptr;
    mpConvexB = nullptr;
    mCachedSeparateAxis = MtVector3::AxisZ;
    mEpsilon = GjkEpsilon;
    mEpaEpsilon = EpaEpsilon;
    mIteration = GjkLoopMax;
    mSimplexSolverEpsilon = SimplexSolverEpsilon;
}

inline bool MtCollisionGjk::isEndGjkLoop(const MtVector3& SeparateAxis, MtVector3& w, f32 epsilon) {
    // unproven
    return SeparateAxis.lengthSq() - SeparateAxis.innerProduct(w) <= SeparateAxis.lengthSq() * epsilon;
}
