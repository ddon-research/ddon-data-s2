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

const MtDTI& MtCollisionMpr::getDTI() const {
    return MtCollisionMpr::DTI;
}

void MtCollisionMpr::operator delete(void* p_addr) {
    MtMemoryAllocator::getAllocator(MtCollisionMpr::DTI)->memFree(p_addr);
}

inline MtCollisionMpr::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtCollisionMpr::MyDTI MtCollisionMpr::DTI("MtCollisionMpr", &::MtObject::DTI, 16ul, 0u, 0u);

__attribute__((weak)) MtObject* MtCollisionMpr::MyDTI::newInstance() const {
    DDON_STUB("MtCollisionMpr::MyDTI::newInstance")
    return nullptr;
}

