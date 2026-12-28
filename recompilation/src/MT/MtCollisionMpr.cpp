// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtCollisionMpr.h"
#include "MtAllocator.h"
#include "MtDTI.h"
#include "MtMemoryAllocator.h"
#include "MtObject.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline MtCollisionMpr::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtCollisionMpr::MyDTI MtCollisionMpr::DTI("MtCollisionMpr", &::MtObject::DTI, 16ul, 0u, 0u);

const MtDTI& MtCollisionMpr::getDTI() const {
    return MtCollisionMpr::DTI;
}

MtObject* MtCollisionMpr::MyDTI::newInstance() const {
    return new (16u) MtCollisionMpr(0.001f, 64u);
}

void MtCollisionMpr::operator delete(void* p_addr) {
    MtMemoryAllocator::getAllocator(MtCollisionMpr::DTI)->memFree(p_addr);
}

inline void* MtCollisionMpr::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::MtCollisionMpr::DTI.::MtDTI::getID());
}

