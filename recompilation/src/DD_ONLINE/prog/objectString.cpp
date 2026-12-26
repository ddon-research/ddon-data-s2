// Reconstructed from the game's DWARF debug information.
#include <new>
#include "objectString.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& ObjectString::getDTI() const {
    return ObjectString::DTI;
}

void ObjectString::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mString", &mString, 0u, 0u);
}

inline ObjectString::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

ObjectString::MyDTI ObjectString::DTI("ObjectString", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* ObjectString::MyDTI::newInstance() const {
    return new (16u) ObjectString;
}

