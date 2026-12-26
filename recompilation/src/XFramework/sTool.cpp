// Reconstructed from the game's DWARF debug information.
#include <new>
#include "sTool.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "sToolBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sTool::getDTI() const {
    return sTool::DTI;
}

void sTool::load(MT_CTSTR path, MtPoint spt) {
}

MT_CTSTR sTool::getPageGroupName(u32 page) {
    return "";
}

MT_CTSTR sTool::getPageName(u32 page) {
    return "";
}

inline sTool::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sTool::MyDTI sTool::DTI("sTool", &::sToolBase::DTI, 24ul, 0u, 0u);

MtObject* sTool::MyDTI::newInstance() const {
    return new (16u) sTool(0x10000u);
}

inline void* sTool::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::sTool::DTI)->memAlloc(sz, align, ::sTool::DTI.getID());
}

