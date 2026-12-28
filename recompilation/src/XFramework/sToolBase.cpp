// Reconstructed from the game's DWARF debug information.
#include <new>
#include "sToolBase.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "cDraw.h"
#include "cSystem.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sToolBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sToolBase::MyDTI sToolBase::DTI("sToolBase", &::cSystem::DTI, 24ul, 0u, 0u);

sToolBase* sToolBase::mpInstance;

MtObject* sToolBase::MyDTI::newInstance() const {
    return new (16u) sToolBase(0u);
}

sToolBase::sToolBase(u32 buf_size) {
    sToolBase::mpInstance = this;
}

sToolBase::~sToolBase() {
    sToolBase::mpInstance = nullptr;
}

const MtDTI& sToolBase::getDTI() const {
    return sToolBase::DTI;
}

inline void* sToolBase::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::sToolBase::DTI)->memAlloc(sz, align, ::sToolBase::DTI.getID());
}

