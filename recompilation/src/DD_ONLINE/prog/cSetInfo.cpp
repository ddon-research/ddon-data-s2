// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cSetInfo.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void cSetInfo::createProperty(MtPropertyList& s) {
}

bool cSetInfo::applyInfo(cUnit* pu) const {
    return pu != nullptr;
}

__attribute__((weak)) void cSetInfo::move() {
}

inline cSetInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfo::MyDTI cSetInfo::DTI("cSetInfo", &::MtObject::DTI, 8ul, 0u, 1u);

MtObject* cSetInfo::MyDTI::newInstance() const {
    return nullptr;
}

