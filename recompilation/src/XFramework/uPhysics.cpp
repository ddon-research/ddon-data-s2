// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uPhysics.h"
#include "../MT/MtDTI.h"
#include "cUnit.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uPhysics::getDTI() const {
    return uPhysics::DTI;
}

uPhysics::uPhysics() {
}

uPhysics::~uPhysics() {
}

inline uPhysics::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uPhysics::MyDTI uPhysics::DTI("uPhysics", &::cUnit::DTI, 72ul, 0u, 1u);

MtObject* uPhysics::MyDTI::newInstance() const {
    return nullptr;
}

