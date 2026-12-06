// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cCaplinkObject.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cCaplinkObject::getDTI() const {
    return cCaplinkObject::DTI;
}

void* cCaplinkObject::operator new[](size_t sz, u32 align) {
    return cCaplinkObject::getAllocator()->memAlloc(sz, align, cCaplinkObject::DTI.getID());
}

__attribute__((weak)) void cCaplinkObject::operator delete(void* p_addr) {
    cCaplinkObject::getAllocator()->memFree(p_addr);
}

void cCaplinkObject::operator delete[](void* p_addr) {
    cCaplinkObject::getAllocator()->memFree(p_addr);
}

MtUI* cCaplinkObject::createUI(MtProperty& prop) {
    return nullptr;
}

__attribute__((weak)) void cCaplinkObject::createProperty(MtPropertyList& s) {
}

inline cCaplinkObject::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCaplinkObject::MyDTI cCaplinkObject::DTI("cCaplinkObject", &::MtObject::DTI, 8ul, 0u, 0u);

MtObject* cCaplinkObject::MyDTI::newInstance() const {
    return new (16u) cCaplinkObject;
}

