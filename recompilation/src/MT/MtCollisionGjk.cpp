// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtCollisionGjk.h"
#include "MtAllocator.h"
#include "MtCollisionSimplexSolver.h"
#include "MtColor.h"
#include "MtDTI.h"
#include "MtMath.h"
#include "MtMemoryAllocator.h"
#include "MtObject.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& MtCollisionGjk::getDTI() const {
    return MtCollisionGjk::DTI;
}

void MtCollisionGjk::operator delete(void* p_addr) {
    MtMemoryAllocator::getAllocator(MtCollisionGjk::DTI)->memFree(p_addr);
}

void MtCollisionGjk::testDrawSolverVertex(MtCollisionUtil::MtSimplexSolver& solver, u32 LoopCount, const MtVector3& s) {
}

inline MtCollisionGjk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtCollisionGjk::MyDTI MtCollisionGjk::DTI("MtCollisionGjk", &::MtObject::DTI, 448ul, 0u, 0u);

MtObject* MtCollisionGjk::MyDTI::newInstance() const {
    return new (16u) MtCollisionGjk(0.002f, 64u, 0.001f, 0.001f);
}

inline void* MtCollisionGjk::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::MtCollisionGjk::DTI)->memAlloc(sz, align, ::MtCollisionGjk::DTI.getID());
}

