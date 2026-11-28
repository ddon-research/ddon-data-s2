// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cZoneExtendObject.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "nZone.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cZoneExtendObject::getDTI() const {
    return cZoneExtendObject::DTI;
}

cZoneExtendObject::cZoneExtendObject() {
    mpOwner = nullptr;
}

cZoneExtendObject::~cZoneExtendObject() {
}

void cZoneExtendObject::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpOwner", reinterpret_cast<MtObject* *>(&mpOwner), 19u, 0u);
}

inline cZoneExtendObject::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cZoneExtendObject::MyDTI cZoneExtendObject::DTI("cZoneExtendObject", &::nZone::cAllocaterIntermediate::DTI, 16ul, 0u, 0u);

__attribute__((weak)) MtObject* cZoneExtendObject::MyDTI::newInstance() const {
    // workaround
    void* t1 = MtMemoryAllocator::getAllocator(cZoneExtendObject::DTI)->memAlloc(sizeof(cZoneExtendObject), 16, cZoneExtendObject::DTI.getID());
    return new (t1) cZoneExtendObject;
}

