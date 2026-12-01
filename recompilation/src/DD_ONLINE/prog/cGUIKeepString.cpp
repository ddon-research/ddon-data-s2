// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cGUIKeepString.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cGUIKeepString::getDTI() const {
    return cGUIKeepString::DTI;
}

void* cGUIKeepString::operator new(size_t sz, u32 align) {
    return cGUIKeepString::getAllocator()->memAlloc(sz, align, cGUIKeepString::DTI.getID());
}

cGUIKeepString::cGUIKeepString() {
    // Approximate from the ELF
    mType = 0;
    mArg = 0;
}

cGUIKeepString::~cGUIKeepString() {
    // Approximate from the ELF
}

void cGUIKeepString::saveString(u32 Type, MT_CTSTR pString, u32 Arg) {
    mType = Type;
    mArg = Arg;
    mStr.format(pString);
}

inline cGUIKeepString::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIKeepString::MyDTI cGUIKeepString::DTI("cGUIKeepString", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* cGUIKeepString::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) cGUIKeepString;
}

