// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cInterface.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cInterfaceBase::getDTI() const {
    return cInterfaceBase::DTI;
}

inline cInterfaceBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cInterfaceBase::MyDTI cInterfaceBase::DTI("cInterfaceBase", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* cInterfaceBase::MyDTI::newInstance() const {
    return new (16u) cInterfaceBase;
}

